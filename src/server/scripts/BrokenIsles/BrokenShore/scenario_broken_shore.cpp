/*
 * This file is part of the TrinityCore Project. See AUTHORS file for Copyright information
 *
 * This program is free software; you can redistribute it and/or modify it
 * under the terms of the GNU General Public License as published by the
 * Free Software Foundation; either version 2 of the License, or (at your
 * option) any later version.
 *
 * This program is distributed in the hope that it will be useful, but WITHOUT
 * ANY WARRANTY; without even the implied warranty of MERCHANTABILITY or
 * FITNESS FOR A PARTICULAR PURPOSE. See the GNU General Public License for
 * more details.
 *
 * You should have received a copy of the GNU General Public License along
 * with this program. If not, see <http://www.gnu.org/licenses/>.
 */

#include "ScriptMgr.h"
#include "CellImpl.h"
#include "ChatPackets.h"
#include "Containers.h"
#include "Conversation.h"
#include "DB2Stores.h"
#include "DynamicObject.h"
#include "GameEventSender.h"
#include "GameObject.h"
#include "GameObjectAI.h"
#include "GenericMovementGenerator.h"
#include "GridNotifiersImpl.h"
#include "InstanceScenario.h"
#include "InstanceScript.h"
#include "Log.h"
#include "Map.h"
#include "MotionMaster.h"
#include "MoveSplineInit.h"
#include "ObjectAccessor.h"
#include "PassiveAI.h"
#include "PhasingHandler.h"
#include "Player.h"
#include "Random.h"
#include "ScriptedCreature.h"
#include "ScriptedGossip.h"
#include "SpellInfo.h"
#include "SpellMgr.h"
#include "SpellScript.h"
#include "TaskScheduler.h"
#include "TemporarySummon.h"
#include "Transport.h"
#include "Vehicle.h"
#include "WorldSession.h"
#include "broken_shore.h"
#include <algorithm>
#include <array>
#include <cmath>
#include <functional>
#include <span>

ObjectData const creatureData[] =
{
    { NPC_KING_VARIAN_WRYNN,        DATA_KING_VARIAN_WRYNN        },
    { NPC_HIGHLORD_TIRION_FORDRING, DATA_HIGHLORD_TIRION_FORDRING },
    { NPC_GULDAN,                   DATA_GULDAN                   },
    { NPC_LADY_JAINA_PROUDMOORE,    DATA_LADY_JAINA_PROUDMOORE    },
    { NPC_GENN_GREYMANE,            DATA_GENN_GREYMANE            },
    { NPC_DREAD_COMMANDER_ARGANOTH, DATA_DREAD_COMMANDER_ARGANOTH },
    { NPC_GELBIN_MEKKATORQUE,       DATA_GELBIN_MEKKATORQUE       },
    { NPC_LADY_SYLVANAS_WINDRUNNER, DATA_LADY_SYLVANAS_WINDRUNNER },
    { NPC_THRALL,                   DATA_THRALL                   },
    { NPC_KROSUS,                   DATA_KROSUS                   },
    { 0,                            0                             }  // END
};

// How close a player has to come to King Varian Wrynn to have found him
static constexpr float VarianFoundDistance = 30.0f;

// How near to where the cutscene of "Find Varian" takes players one of them has to come for it to start. A
// retail sniff (12.1.7.71586) has it start as the player gets to that hilltop.
static constexpr float FindVarianSceneDistance = 20.0f;

// How long after "Find Varian" starts the leaders set off for the hilltop, and what happens there from when the
// first player has been taken to it. The times here and below are from the same sniff.
static constexpr Milliseconds LeadersSetOffDelay = 22s;
static constexpr Milliseconds HellfireCannonsDelay = 2s;
static constexpr Milliseconds HilltopTalkDelay = 5s;
static constexpr Milliseconds LeadersGoOnDelay = 9s;
static constexpr Milliseconds PainbringerFirstDelay = 10500ms;

// Where players are when the ship has landed: on its wreck, at the south end of the beach
Position const LandingPosition = { 441.2f, 2023.75f, 4.44f, 0.46f };

// Where the Command Ship that fires the Hellfire Cannons is spawned
Position const CommandShipPosition = { 1075.8f, 2291.6f, 150.1f, 0.0f };

// A leader who is farther than this from where the others are by then has been held up and is put there
static constexpr float LeaderLostDistance = 40.0f;

// The cutscene lasts 20 seconds. A player whose client has not said by then that it is over is taken out of it.
static constexpr Seconds FindVarianSceneTimeout = 30s;


// How far from an Eredar Chaos Guard the Shielded Anchor it shields is at most. They are spawned four yards
// apart, and the next anchor is more than seven yards away.
static constexpr float ChaosGuardAnchorDistance = 6.0f;

// How long the cutscene after "Raze the Black City" may take before players are moved on without it having
// said so. How long it is, is not known.
static constexpr Seconds BlackCitySceneTimeout = 120s;

// The longest that a player sees from where a cutscene is. The end of the cutscene ends it.
static constexpr Seconds FarSightTimeout = 120s;

// The cutscene of the landing starts by fading to black, and then its camera flies past where the players are
static constexpr Milliseconds LandingSceneFadeDelay = 900ms;
static constexpr uint32 DisplayIdInvisible = 11686;
static constexpr float LandedDistance = 30.0f;

// How long after a player has come back into the scenario out at sea they are taken to the wreck
static constexpr Seconds SeaReturnDelay = 2s;

static constexpr uint32 LandingScenePackageId = 1531;

// How long after the cutscene of the ship that leaves Stormwind Harbor players are on their way to the ship at sea
static constexpr Milliseconds BoardingDelay = 200ms;

// Where on that ship they are then
Position const ShipDeckPosition = { 2.39f, 1.69f, 5.21f, 3.16f };

// The ride. The ship sets sail as the first player gets there: on retail it first lies still for three seconds, but
// this client shows a ship that waits where its path begins at its next stop instead. The times are from when it sets
// sail. They are from a retail sniff (12.1.7.71586), as is where on the ship its crew goes. It stops off the beach,
// and a while later the cutscene of the landing plays.
static constexpr Milliseconds ShipFirstTalkDelay = 6500ms;
static constexpr Milliseconds ShipSecondTalkDelay = 16600ms;
static constexpr Milliseconds ShipTidesongGoesDelay = 21500ms;
static constexpr Milliseconds ShipUnderFireDelay = 63900ms;
static constexpr Milliseconds ShipAngelicaRunsDelay = 85800ms;
static constexpr Milliseconds ShipLandingDelay = 96700ms;

Position const ShipAngelicaPath[] = { { 0.42f, -0.78f, 5.37f }, { -3.58f, 3.22f, 5.37f }, { -4.06f, 8.44f, 5.10f } };
Position const ShipAngelicaLastPath[] = { { -6.15f, 2.72f, 5.34f }, { -14.75f, 2.50f, 5.58f } };
Position const ShipTidesongPath[] = { { -4.23f, -0.37f, 5.47f }, { -9.57f, 8.53f, 5.20f } };
Position const ShipLorcanPath[] = { { 8.58f, 3.45f, 5.39f }, { 5.38f, 8.16f, 5.03f } };

// A Deck Hand goes back and forth between two places and works a while at each
Position const ShipDeckHandPathThere[] = { { -12.19f, -1.92f, 5.53f }, { -12.44f, 4.08f, 5.53f }, { -14.80f, 5.68f, 5.50f } };
Position const ShipDeckHandPathBack[] = { { -12.69f, 2.83f, 5.53f }, { -13.44f, -2.92f, 5.78f }, { -15.08f, -4.03f, 5.55f } };
static constexpr Milliseconds ShipDeckHandWalkTime = 5s;
static constexpr Milliseconds ShipDeckHandPeriodMin = 15800ms;
static constexpr Milliseconds ShipDeckHandPeriodMax = 19400ms;

// Players who have landed have reached the Broken Shore when one of them leaves the wreck for the beach, which
// is east of this
static constexpr float ShipwreckEndX = 460.0f;

// How long after that cutscene has started the leaders and the forces are at the edge of the city, a moment before it
// asks for the player to be taken there. From a retail sniff (12.1.7.71586).
static constexpr Milliseconds ForcesAtTheBridgeDelay = 21500ms;

// Where the leaders are when players come out of that cutscene
Position const VarianBridgePosition = { 1410.5f, 2152.0f, 21.5f, 4.78f };
Position const GennBridgePosition   = { 1417.0f, 2150.0f, 21.5f, 4.78f };
Position const GelbinBridgePosition = { 1414.0f, 2145.0f, 21.5f, 4.78f };

// Where Jaina stands as she makes each of her bridges of ice, facing the gap it goes over. From a retail sniff
// (12.1.7.71586).
Position const JainaFirstIcePosition  = { 1413.35f, 2137.95f, 21.84f, 4.974f };
Position const JainaSecondIcePosition = { 1522.84f, 1802.42f, 37.33f, 5.393f };
static constexpr float JainaIceTolerance = 1.0f;

// Where Thrall stands as he makes the Horde's second bridge
Position const ThrallEarthPosition = { 1434.56f, 1718.61f, 34.22f, 5.498f };
static constexpr Milliseconds JainaPlacedDelay = 200ms;

// Varian's forces stand in rows behind them: where the middle of the first row is, and how far apart the
// fighters of a row and the rows are
Position const ForcesBridgePosition = { 1411.0f, 2156.0f, 21.5f, 4.78f };
static constexpr float ForcesBridgeSpacing = 4.0f;
static constexpr std::size_t ForcesBridgeRowSize = 6;

// The beach is west of this
static constexpr float BeachEndX = 650.0f;

// How long after the first player has come out of the cutscene Gelbin asks how to get across, the bridge that Jaina
// has started on by then is there, and the forces cross it
static constexpr Milliseconds GelbinAsksDelay = 11500ms;
static constexpr Milliseconds JainaBridgeDelay = 17200ms;
static constexpr Milliseconds ForcesCrossDelay = 24s;

// How near to the middle of the ledge before the pool a player has to come for what happens there to start
static constexpr float TirionFoundDistance = 25.0f;

// What happens there, from then on: Krosus rises, Gul'dan has him destroy Tirion, Krosus breathes on Tirion, who
// falls into the pool two seconds after he last speaks and lies there, unseen, until he is gone. Krosus is sent at
// the leaders, and that ends the stage.
static constexpr Milliseconds KrosusEmergeDelay = 35200ms;
static constexpr Milliseconds GuldanDestroyHimDelay = 41500ms;
static constexpr Milliseconds KrosusBreathDelay = 43700ms;
static constexpr Milliseconds TirionLastWordsDelay = 48700ms;
static constexpr Milliseconds TirionFallDelay = 54600ms;
static constexpr Milliseconds TirionFallsTalkDelay = 56200ms;
static constexpr Milliseconds TirionGoneDelay = 67200ms;
static constexpr Milliseconds GuldanDestroyThemDelay = 73s;
static constexpr Milliseconds TirionStageEndDelay = 75300ms;

// How often Gul'dan casts what holds Tirion
static constexpr uint32 GuldanChannelInterval = 10900;

// How far and how fast Tirion falls
static constexpr float TirionFallDistance = 37.8f;
static constexpr float TirionFallSpeed = 19.0f;

// "Krosus": when he goes to the Alliance's ledge, and when Gul'dan leaves for the tomb
static constexpr Milliseconds KrosusWalkDelay = 3500ms;
static constexpr Milliseconds GuldanLeavesDelay = 3600ms;

// How far from a Legion Cage the Argent Dawnbringer inside it is at most
static constexpr float LegionCageDistance = 3.0f;

// How near to where the forces gather before the gate of the Black City Varian has to be for the talk
// there to start
static constexpr float VarianAtTheGateDistance = 14.0f;

// "Destroy the Portal": when the forces charge the anchors, and when Jaina tells them what to go for
static constexpr Milliseconds PortalChargeDelay = 20s;
static constexpr Milliseconds JainaCrystalsDelay = 32s;

// "Raze the Black City": when the talk where the portal was starts, and when they leave for the gate. From when
// the talk at the gate starts, when they go into the city.
static constexpr Milliseconds PortalDestroyedTalkDelay = 6500ms;
static constexpr Milliseconds LeaveForTheGateDelay = 35s;
static constexpr Milliseconds IntoTheCityDelay = 24700ms;

// How many of the Black City's 300 points make Varian say that it is halfway done
static constexpr uint32 BlackCityHalfwayPoints = 150;

// The Horde razes its own side of the city, which is not here, and that counts as well: this many points, this often,
// for as long as the assault takes. In a retail sniff (12.1.7.71586) 157 of the 300 points came from what the player could not see, over
// the three minutes that the assault took.
static constexpr Milliseconds HordeAssaultPeriod = 2400ms;
static constexpr uint32 HordeAssaultPoints = 2;

// How long what the blast of the falling portal comes from stays
static constexpr Seconds GatewayBlastTime = 10s;

// When the wreck of an Unattended Cannon is hidden, and when it is gone. From a retail sniff (12.1.7.71586).
static constexpr Milliseconds CannonHideDelay = 1200ms;
static constexpr Milliseconds CannonWreckTime = 2500ms;

// How long a stage's demons take to be gone when it has ended
static constexpr Milliseconds LegionByeTime = 2s;

// The Mo'arg Painbringers come out of the portal one after the other: where, how long one lies dead, and how long
// after that the next comes. In a retail sniff (12.1.7.71586) the next came 2.6 to 4.3 seconds after the death of the last.
Position const PainbringerPosition = { 1254.5f, 2438.9f, 47.1f, 2.95f };
static constexpr Seconds PainbringerCorpseTime = 3s;
static constexpr Milliseconds PainbringerNextDelay = 500ms;

// Around the demons' portal at the tomb a player dies, from just before Gul'dan on. The circle is what fits the five
// deaths and the way around them in a retail sniff (12.1.7.71586), to within four yards.
Position const GazeOfSargerasPosition = { 1715.0f, 1580.0f, 77.5f, 0.0f };
static constexpr float GazeOfSargerasDistance = 98.0f;

// What the player is told then
static constexpr uint32 BROADCAST_TEXT_STAGGERING_PRESENCE = 123033;

// What is seen of the bridges, which form as they appear. From a retail sniff (12.1.7.71586).
static constexpr uint32 IceBridgeSpellVisual   = 60487;
static constexpr uint32 EarthBridgeSpellVisual = 60510;

// "Stop Gul'dan". When Jaina walks to where she makes her second bridge of ice, when she starts on it, when it is
// there, and the Horde's with it, when the Horde leaves its ledge over that and when the forces cross Jaina's.
// Thrall makes the Horde's: when he runs to where he makes it and how fast, when he starts on it, when he goes back to
// the others and how long after the first of them he leaves, as the last.
// Varian and Sylvanas talk once more when he is this near to its far end.
static constexpr Milliseconds HordeLeavesDelay = 10900ms;
static constexpr Milliseconds JainaToSecondIceDelay = 1200ms;
static constexpr Milliseconds JainaSecondIceDelay = 4s;
static constexpr Milliseconds ThrallToEarthDelay = 400ms;
static constexpr float ThrallToEarthSpeed = 10.5f;
static constexpr Milliseconds ThrallEarthDelay = 4500ms;
static constexpr Milliseconds ThrallBackDelay = 12500ms;
static constexpr Milliseconds ThrallLeavesDelay = 10100ms;
static constexpr Milliseconds SecondBridgeDelay = 10100ms;
static constexpr Milliseconds SecondCrossDelay = 13s;
static constexpr float VarianAtTheChasmDistance = 15.0f;

// How far around Sylvanas those of the Horde are looked for, and how long after one another they set off at most
static constexpr float HordeForcesDistance = 80.0f;
static constexpr Milliseconds HordeSetOffSpread = 4s;

// Which way the Alliance faces where it gathers before Gul'dan: towards him. Varian speaks to him once a
// player is this near to that place and Varian this near to it. When the player has waited this many
// seconds for Varian, he and the forces are put there.
static constexpr float GuldanGatherOrientation = 5.31f;
static constexpr float GuldanConfrontDistance = 45.0f;
static constexpr float VarianConfrontDistance = 15.0f;
static constexpr uint32 VarianConfrontWait = 20;
static constexpr float GuldanForcesSpacing = 3.5f;

// Where Gul'dan is spawned, over the pool
Position const GuldanPoolPosition = { 1537.4f, 1743.3f, 53.0f, 2.7f };

// Where Gul'dan stands before the tomb, and how far from it he may be without being put there
Position const GuldanTombPosition = { 1660.16f, 1655.85f, 79.33f, 2.3387f };
static constexpr float GuldanTombDistance = 60.0f;

// Where what he summons his demons with goes
Position const GuldanSummonPosition = { 1782.2f, 1483.3f, 103.5f, 0.0f };

// Where his demons run when they are sent, all of them to the same place: into the middle of the Alliance. From a retail
// sniff (12.1.7.71586).
Position const GuldanRowDestination = { 1617.0f, 1711.0f, 77.5f, 0.0f };

// How many seconds a row is fought before what follows it starts anyway
static constexpr uint32 GuldanRowTimeout = 120;

// And how many it takes at least before what follows it is said, however fast it falls: those who spoke before have
// finished by then. In the sniff the rows lasted 24 and 21 seconds.
static constexpr uint32 GuldanRowMinTime = 15;

// How far a demon of the row that is fought looks for somebody to fight when it has nobody
static constexpr float GuldanDemonFightDistance = 80.0f;

// What happens from when Varian speaks to Gul'dan
static constexpr Milliseconds GuldanAnswersDelay = 5700ms;
static constexpr Milliseconds GuldanFirstRowDelay = 19700ms;
static constexpr Milliseconds VarianHoldSteadyDelay = 22700ms;
static constexpr Milliseconds GuldanSecondRowDelay = 23300ms;
static constexpr Milliseconds GuldanFirstChargeDelay = 26100ms;

// From when the first row has fallen
static constexpr Milliseconds GuldanLegionDelay = 13700ms;
static constexpr Milliseconds GuldanSecondChargeDelay = 16200ms;
static constexpr Milliseconds CommandShipsDelay = 18s;
static constexpr Milliseconds CommandShipsFireDelay = 30500ms;
static constexpr Milliseconds CommandShipsFireAgainDelay = 53600ms;

// From when the second row has fallen: when the Legion comes at the Alliance, as Gul'dan has said his last
static constexpr Milliseconds GuldanLegionChargeDelay = 38800ms;

// The Command Ships that come then, behind the tomb. In the sniff they are 620 to 680 yards from where the forces
// gather, and nothing is seen farther away than 533 here, so they are nearer, in the same directions.
Position const FinaleShipPositions[] =
{
    { 1721.2f, 1230.6f, 172.9f, 2.2f },
    { 1602.5f, 1220.6f, 168.9f, 1.7f },
    { 1476.5f, 1240.2f, 166.7f, 1.2f }
};

// Where Lady Sylvanas Windrunner and Baine Bloodhoof are until they go for the Horde's portal, and the Legion's cannons in the
// Horde's part of the Black City. From the same sniff.
Position const InlandHordePosition = { 995.7f, 1877.5f, 24.8f };
Position const HordeSiegeCannonPositions[] = { { 1072.94f, 1737.33f, 26.75f }, { 1133.39f, 1729.31f, 26.33f }, { 1196.35f, 1692.68f, 27.07f } };

// Where a player is taken when the cinematic is over: the deck of the gunship over Stormwind Harbor. The
// place is where the spell after "Broken Shore Complete" (208514) teleports to. The client has that spell's
// effect and not the spell itself, so the core does not know it and the script does what it would.
WorldLocation const GunshipDeckLocation(0, -8400.18f, 1383.11f, 135.12f, 4.68f);

// How long after a player has come back into a scenario that has ended they are taken there
static constexpr Seconds GunshipReturnDelay = 2s;

static void TakeToTheGunship(Player* player)
{
    player->TeleportTo(GunshipDeckLocation);
}

// Which row of Gul'dan's demons is being fought
enum GuldanFight
{
    GULDAN_FIGHT_NONE                   = 0,
    GULDAN_FIGHT_FIRST_ROW              = 1,
    GULDAN_FIGHT_SECOND_ROW             = 2
};

// How long a Spire of Woe or a cannon of the Legion's takes to fall, after which it is gone, how long a portal of
// the Black City takes to close, and how far from its portal a Shielded Anchor is at most
static constexpr Milliseconds SpireFallTime = 3s;
static constexpr Milliseconds SiegeCannonFallTime = 2s;
static constexpr Milliseconds PortalCloseTime = 2s;
static constexpr float PortalAnchorDistance = 25.0f;

// How far from a Spire of Woe its Anchoring Crystals are at most, and the other way round. They circle it
// about 15 yards out, and the spires stand more than 50 yards apart.
static constexpr float SpireCrystalDistance = 30.0f;

// The vehicle that carries the Anchoring Crystals goes round a circle this small, so that they go round the spire.
// Radius, points and times are from a retail sniff (12.1.7.71586). Most of them take the longer time for a lap.
static constexpr float AnchorVehicleRadius = 0.5f;
static constexpr uint8 AnchorVehicleSteps = 8;
static constexpr float AnchorVehicleLapTime = 33.0f;
static constexpr float AnchorVehicleFastLapTime = 16.5f;
static constexpr std::array<ObjectGuid::LowType, 4> FastAnchorVehicleSpawns = { 14600151, 14600153, 14601617, 14601618 };
static constexpr uint8 AnchorVehicleSeats = 3;

// The core ends a circle after one lap unless it is told how long the circling is to last
static constexpr Milliseconds AnchorVehicleTurningTime = 12h;

// "Storm the Beach": when what is said and done happens, counted from when the stage starts. These times and
// those of the next stage are from a retail sniff (12.1.7.71586) of one run.
static constexpr Milliseconds GennWorgenFormDelay = 18s;
static constexpr Milliseconds GuardsWorgenFormDelay = 20s;
static constexpr Milliseconds BeachChargeDelay = 29s;
static constexpr Milliseconds BeachCrystalsDelay = 41800ms;
static constexpr Milliseconds CrystalArrowsRepeatDelay = 4300ms;

// "Defeat the Commander": the same for Dread Commander Arganoth. He is heard, flies to where he comes down,
// drops and is there to be fought.
static constexpr Milliseconds ArganothFlyDelay = 6s;
static constexpr Milliseconds ArganothLandDelay = 11500ms;
static constexpr Milliseconds ArganothFightDelay = 14s;

// A Spire of Woe fires its beam this often. The beam takes three seconds to cast and lasts five. The sniff has
// it every 14.5 to 18 seconds for all three spires.
static constexpr Milliseconds SpireBeamPeriodMin = 14500ms;
static constexpr Milliseconds SpireBeamPeriodMax = 18s;

// How often a cannon of the Legion's in the Black City fires, and where to
static constexpr Milliseconds SiegeCannonFirstMin = 9s;
static constexpr Milliseconds SiegeCannonPeriodMin = 11s;
static constexpr Milliseconds SiegeCannonPeriodMax = 19s;
Position const SiegeCannonTarget = { 749.02f, 2158.18f, 116.26f, 0.0f };
Position const SiegeCannonTargetHorde = { 765.92f, 1782.78f, 100.23f, 0.0f };

// The Horde's part of the island as the Alliance sees it. When what happens there is from the same sniff: the Horde charges
// a little after the Alliance and its spires fall this long after those of the Alliance, with their crystals before them.
// Its commander comes when the last has fallen, and when he is dead Thrall and Vol'jin leave the beach.
static constexpr Milliseconds HordeChargeDelay = 35500ms;
static constexpr Milliseconds HordeCrystalArrowsDelay = 46s;
static constexpr Milliseconds HordeSpireDelay = 12s;
static constexpr std::array<Milliseconds, 3> HordeCrystalDelays = { 2s, 7s, 12s };
static constexpr std::size_t HordeSpires = 3;
static constexpr Milliseconds AzgalorDelay = 5s;
static constexpr Milliseconds HordeLeavesTheBeachDelay = 34s;

// Lady Sylvanas Windrunner and Baine Bloodhoof go for the Horde's portal in the stage in which the Alliance goes for its own,
// which falls a little after that, and then for the Legion's cannons in the Black City
static constexpr Milliseconds HordePortalDelay = 30s;
static constexpr Milliseconds HordeGatewayDelay = 4s;
static constexpr Milliseconds HordeIntoTheCityDelay = 20s;
static constexpr std::array<Milliseconds, 2> HordeSiegeCannonDelays = { 100s, 207s };
static constexpr Milliseconds HordeAnchorDelay = 3s;
static constexpr float HordeAnchorDistance = 15.0f;

// How far around Jaina the cannons and the demons they fire at are looked for
static constexpr float CannonSearchDistance = 150.0f;

// The spawn of what a spire's beam comes from and that of what it is aimed at are this far apart (creature.guid)
static constexpr ObjectGuid::LowType SpireBeamTargetSpawnOffset = 3;

// How far the creature at the top of a Spire of Woe is from the spire at most
static constexpr float SpireTopDistance = 40.0f;

// Where players are taken when the Black City has been razed: the edge of the city, facing the gap to the crevasse
Position const BlackCityRazedPosition = { 1408.14f, 2159.62f, 21.48f, 4.92f };

// Takes a player to the deck of the Alliance's ship at sea
static void BoardTheShip(Player* player)
{
    player->TeleportTo({ .Location = WorldLocation(MAP_BROKEN_SHORE_SCENARIO, ShipDeckPosition),
        .TransportGuid = ObjectGuid::Create<HighGuid::Transport>(SPAWN_ID_ALLIANCE_BATTLESHIP) });
}

// Shows a text to one player the way a boss's emotes are shown. Player::Whisper has no such way of its own.
static void SendBossEmote(Player* player, uint32 broadcastTextId)
{
    BroadcastTextEntry const* text = sBroadcastTextStore.LookupEntry(broadcastTextId);
    if (!text)
        return;

    WorldPackets::Chat::Chat packet;
    packet.Initialize(CHAT_MSG_RAID_BOSS_EMOTE, LANG_UNIVERSAL, player, player,
        DB2Manager::GetBroadcastTextValue(text, player->GetSession()->GetSessionDbLocaleIndex(), player->GetGender()));
    player->SendDirectMessage(packet.Write());
}

// Has the player see what is to be seen from somewhere else, for a cutscene there. "Stage 2 Far Sight" does the same for
// the cutscene of "Find Varian". It is not cast, as it would look at Varian's camp and end before others do.
static void LookFrom(Player* player, Position const& where)
{
    SpellInfo const* farSight = sSpellMgr->GetSpellInfo(SPELL_STAGE_2_FAR_SIGHT, DIFFICULTY_NONE);
    if (!farSight || !player->IsInWorld())
        return;

    player->RemoveDynObject(SPELL_STAGE_2_FAR_SIGHT);

    DynamicObject* view = new DynamicObject(true);
    if (!view->CreateDynamicObject(player->GetMap()->GenerateLowGuid<HighGuid::DynamicObject>(), player, farSight,
        where, 0.0f, DYNAMIC_OBJECT_FARSIGHT_FOCUS, {}))
    {
        delete view;
        return;
    }

    view->SetDuration(int32(Milliseconds(FarSightTimeout).count()));
    view->SetCasterViewpoint();

    // Otherwise only the client's answer has the core look again at what the player sees
    player->UpdateVisibilityForPlayer();
}

// Starts the cutscene of the landing: the Legion fires at the ship and the beach comes into sight. Before it ends it
// has the player taken there (scene_broken_shore_alliance_intro).
// It is the client's own, and a video from 2016 has it. The client's "Intro Scene" (199357) plays a movie of the landing
// instead, as retail does now, but a 7.3.5 client may not have that movie's files.
static void LandOnTheBeach(Player* player)
{
    if (!player->GetSceneMgr().PlayScene(SCENE_BROKEN_SHORE_ALLIANCE_INTRO))
        player->CastSpell(player, SPELL_STAGE_1_PORT, true);
}

// The scheduled tasks that can be called off
enum BrokenShoreTaskGroups
{
    TASK_GROUP_SHIP                     = 14, // the ride to the Broken Shore
    TASK_GROUP_BEACH                    = 1, // what the leaders say and do on the beach
    TASK_GROUP_CRYSTALS                 = 2, // what they make of the Anchoring Crystals, which is late once a spire has fallen
    TASK_GROUP_COMMANDER                = 4, // how Dread Commander Arganoth arrives
    TASK_GROUP_FIND_VARIAN              = 6, // the way over the hill to King Varian Wrynn, and its cutscene
    TASK_GROUP_DESTROY_THE_PORTAL       = 8, // what is said and done at the portal
    TASK_GROUP_RAZE_THE_BLACK_CITY      = 9, // what is said before the forces go into the Black City
    TASK_GROUP_BLACK_CITY_SCENE         = 10, // the end of the cutscene after it, which nothing calls off
    TASK_GROUP_TIRION                   = 11, // what is said before the pool, Tirion's fall and Krosus rising
    TASK_GROUP_PAINBRINGERS             = 13, // the Mo'arg Painbringers coming out of the portal
    TASK_GROUP_STOP_GULDAN              = 12, // what is said when Krosus has fallen and before Gul'dan, and Jaina's second bridge
    TASK_GROUP_HORDE                    = 15  // what the Horde does on its own side of the island
};

// "The Battle for Broken Shore". The scenario itself is attached to the map by the `scenarios` table
// and advances when its criteria receive the game events listed in broken_shore.h.
// The stages are being filled in one at a time; those that are still stubs say what they need.
class instance_broken_shore_scenario : public InstanceMapScript
{
public:
    instance_broken_shore_scenario() : InstanceMapScript(BrokenShoreScriptName, MAP_BROKEN_SHORE_SCENARIO) { }

    struct instance_broken_shore_scenario_InstanceMapScript : public InstanceScript
    {
        instance_broken_shore_scenario_InstanceMapScript(InstanceMap* map) : InstanceScript(map), _currentStep(nullptr), _checkTimer(0),
            _spiresDestroyed(0), _allianceRallyPoint(RALLY_POINT_NONE), _blackCityPoints(0),
            _allianceForcesCharging(false), _commanderArrived(false),
            _varianCanBeFound(false), _shipLanded(false), _deckHandIsThere(false), _painbringerSlain(false), _varianFound(false)
        {
            SetHeaders(DataHeader);
            LoadObjectData(creatureData, nullptr);

            // Where players go when they release after dying; without one the core falls back to the
            // default graveyard in Westfall.
            // TODO: the Horde's locations.
            SetEntranceLocation(WORLD_SAFE_LOC_ALLIANCE_BEACH);
        }

        // The core has no script hook for scenario step changes, so the current step is polled.
        void Update(uint32 diff) override
        {
            _conversationTime -= std::min(_conversationTime, Milliseconds(diff));
            _scheduler.Update(diff);

            ResurrectReleasedPlayers();

            InstanceScenario const* scenario = instance->GetInstanceScenario();
            if (!scenario)
                return;

            ScenarioStepEntry const* step = scenario->GetStep();
            if (step != _currentStep)
            {
                if (_currentStep)
                    EndStage(BrokenShoreStages(_currentStep->OrderIndex));

                _currentStep = step;
                if (step)
                    StartStage(BrokenShoreStages(step->OrderIndex));
                else if (scenario->IsComplete())
                    CompleteScenario();
            }

            if (!step)
                return;

            switch (step->OrderIndex)
            {
                case STAGE_THE_BROKEN_SHORE:
                    UpdateTheBrokenShore(diff);
                    break;
                case STAGE_FIND_VARIAN:
                    UpdateFindVarian(diff);
                    break;
                case STAGE_RAZE_THE_BLACK_CITY:
                    UpdateGuldanHoldsTirion(diff);
                    break;
                case STAGE_THE_HIGHLORD:
                    UpdateTheHighlord(diff);
                    break;
                case STAGE_STOP_GULDAN:
                    UpdateStopGuldan(diff);
                    break;
                default:
                    break;
            }
        }

        void OnUnitDeath(Unit* unit) override
        {
            Creature* creature = unit->ToCreature();
            if (!creature)
                return;

            // Where it is from counts, not where a player has led it
            Position home = creature->GetHomePosition();
            if (IsOnTheHordesSide(&home))
            {
                HordeSideDeath(creature);
                return;
            }

            switch (creature->GetEntry())
            {
                case NPC_FELSTALKER_DREADHOUND:
                case NPC_FELGUARD_LEGIONNAIRE_1:
                case NPC_FELGUARD_LEGIONNAIRE_2:
                case NPC_FELGUARD_LEGIONNAIRE_3:
                    SendScenarioEvent(GAME_EVENT_BEACH_DEMON_SLAIN);
                    break;
                case NPC_FEL_LORD_KURDUZ:
                case NPC_FEL_LORD_RAKKAN:
                case NPC_FEL_LORD_ZARDAK:
                    SendScenarioEvent(GAME_EVENT_FEL_LORD_SLAIN);
                    break;
                case NPC_ANCHORING_CRYSTAL:
                    CrystalDestroyed(creature);
                    break;
                case NPC_UNATTENDED_CANNON:
                    CannonDestroyed(creature);
                    break;
                case NPC_DREAD_COMMANDER_ARGANOTH:
                    SendScenarioEvent(GAME_EVENT_ARGANOTH_SLAIN);
                    break;
                case NPC_SHIELDED_ANCHOR:
                    // There are more of them in the Black City
                    if (_currentStep && _currentStep->OrderIndex == STAGE_RAZE_THE_BLACK_CITY)
                    {
                        AddBlackCityPoints(2);
                        ClosePortal(creature);
                    }
                    else
                        SendScenarioEvent(GAME_EVENT_ANCHOR_SHATTERED);
                    break;
                // The Black City. What each is worth is from a retail sniff (12.1.7.71586), but for Mother Virila,
                // the Fiery Trickster and the Shadowflame Imp, whose deaths are not in it.
                case NPC_ANCHORING_CRYSTAL_CITY:
                    CityCrystalDestroyed(creature);
                    [[fallthrough]];
                case NPC_FELFIRE_IMP:
                case NPC_FELFIRE_IMP_2:
                case NPC_FELSLAG_IMP:
                case NPC_FIERY_TRICKSTER:
                case NPC_SHADOWFLAME_IMP:
                case NPC_GRINNING_SHADOWSTALKER:
                case NPC_FELGUARD_INVADER:
                case NPC_BURNING_TERRORHOUND:
                case NPC_WRATHGUARD_DREADBLADE:
                    AddBlackCityPoints(1);
                    break;
                case NPC_EREDAR_CHAOS_GUARD:
                    if (_currentStep && _currentStep->OrderIndex == STAGE_RAZE_THE_BLACK_CITY)
                        AddBlackCityPoints(1);
                    break;
                case NPC_LIVING_FELBLAZE:
                case NPC_SOULBOUND_DESTRUCTOR:
                case NPC_DARK_WORSHIPPER:
                case NPC_SHADOWSWORN_HARBINGER:
                    AddBlackCityPoints(2);
                    break;
                case NPC_BURNING_SENTRY:
                case NPC_MOARG_PAINBRINGER:
                    AddBlackCityPoints(5);
                    break;
                case NPC_INFERNAL_SIEGEBREAKER:
                case NPC_MOTHER_VIRILA:
                case NPC_FEL_LORD_DUKAZ:
                case NPC_FEL_LORD_ZARNOZ:
                case NPC_FEL_LORD_RAKAZ:
                case NPC_MALIFICUS:
                    AddBlackCityPoints(10);
                    break;
                case NPC_KROSUS:
                    SendScenarioEvent(GAME_EVENT_KROSUS_SLAIN);
                    break;
                default:
                    break;
            }
        }

        uint32 GetData(uint32 type) const override
        {
            switch (type)
            {
                case DATA_ALLIANCE_FORCES_CHARGING:
                    return _allianceForcesCharging ? 1 : 0;
                case DATA_COMMANDER_ARRIVED:
                    return _commanderArrived ? 1 : 0;
                case DATA_ALLIANCE_RALLY_POINT:
                    return _allianceRallyPoint;
                case DATA_WORGEN_FORM:
                    return _worgenForm ? 1 : 0;
                case DATA_CONVERSATION_PLAYING:
                    return _conversationTime > 0ms ? 1 : 0;
                case DATA_HORDE_BEACH_FRONT:
                    return _hordeBeachFront;
                case DATA_HORDE_INLAND_FRONT:
                    return _hordeInlandFront;
                default:
                    return 0;
            }
        }

        // A freed Argent Dawnbringer is worth two of the Black City's points, from the same sniff
        void SetData(uint32 type, uint32 data) override
        {
            switch (type)
            {
                case DATA_DAWNBRINGER_FREED:
                    AddBlackCityPoints(2);
                    break;
                case DATA_START_CONVERSATION:
                    StartConversation(data);
                    break;
                // Somebody speaks this long without one
                case DATA_CONVERSATION_PLAYING:
                    _conversationTime = Milliseconds(data);
                    break;
                default:
                    break;
            }
        }

        void SetGuidData(uint32 type, ObjectGuid data) override
        {
            Player* player = instance->GetPlayer(data);
            if (!player)
                return;

            switch (type)
            {
                case DATA_PLAYER_LEFT_FIND_VARIAN_SCENE:
                    LeaveFindVarianScene(player);
                    break;
                case DATA_PLAYER_LEFT_BLACK_CITY_SCENE:
                    LeaveBlackCityScene(player);
                    break;
                default:
                    break;
            }
        }

        // An Unattended Cannon can neither strafe nor jump, as a video of the retail scenario shows. Its
        // vehicle (4585) does not say so.
        void OnCreatureCreate(Creature* creature) override
        {
            InstanceScript::OnCreatureCreate(creature);

            if (creature->GetEntry() == NPC_UNATTENDED_CANNON)
                creature->AddExtraUnitMovementFlag(MOVEMENTFLAG2_NO_STRAFE | MOVEMENTFLAG2_NO_JUMPING);

            // Those who go with the leaders from stage to stage
            if (CreatureData const* data = creature->GetCreatureData())
                if (data->spawnGroupData->groupId == SPAWN_GROUP_FIND_VARIAN || data->spawnGroupData->groupId == SPAWN_GROUP_ALLIANCE_LANDING_FORCE)
                    if (creature->GetEntry() != NPC_KING_VARIAN_WRYNN && creature->GetEntry() != NPC_GELBIN_MEKKATORQUE)
                        _allianceForces.push_back(creature->GetGUID());

            // Krosus fights nobody until Gul'dan sends him
            if (creature->GetEntry() == NPC_KROSUS)
            {
                creature->SetImmuneToAll(true);
                creature->SetReactState(REACT_PASSIVE);
            }
        }

        void OnGameObjectCreate(GameObject* go) override
        {
            InstanceScript::OnGameObjectCreate(go);

            switch (go->GetEntry())
            {
                case GO_ALLIANCE_BATTLESHIP:
                case GO_HORDE_BATTLESHIP:
                    // It sails on to the end of its path, on the beach, unless it is told to stop where it can next,
                    // which is off the beach
                    if (Transport* ship = dynamic_cast<Transport*>(go))
                        ship->EnableMovement(false);
                    if (go->GetEntry() == GO_ALLIANCE_BATTLESHIP)
                        StartTheRide();
                    break;
                // A fallen spire that is loaded again, as happens when players leave the scenario and come
                // back, would stand
                case GO_SPIRE_OF_WOE:
                    _spireGUIDs.push_back(go->GetGUID());
                    if (_fallenSpires.contains(go->GetSpawnId()))
                    {
                        go->SetGoState(GO_STATE_DESTROYED);
                        go->DespawnOrUnsummon(SpireFallTime);
                    }
                    break;
                case GO_BRIDGE_JAINA:
                    go->SetUInt32Value(GAMEOBJECT_SPELL_VISUAL_ID, IceBridgeSpellVisual);
                    break;
                case GO_BRIDGE_THRALL:
                    go->SetUInt32Value(GAMEOBJECT_SPELL_VISUAL_ID, EarthBridgeSpellVisual);
                    break;
                default:
                    break;
            }
        }

        // The core only passes a game event on to the scenario when a player is its source,
        // and never for a player in GM mode.
        void SendScenarioEvent(uint32 gameEventId)
        {
            for (MapReference const& ref : instance->GetPlayers())
            {
                Player* player = ref.GetSource();
                if (!player || player->IsGameMaster())
                    continue;

                GameEvents::Trigger(gameEventId, player, nullptr);
                return;
            }
        }

        // A player who releases is taken to the graveyard of the stage, which is the entrance location,
        // as a ghost. The scenario has no running back to a corpse: the player comes back to life there.
        void ResurrectReleasedPlayers()
        {
            for (MapReference const& ref : instance->GetPlayers())
            {
                Player* player = ref.GetSource();
                if (!player || !player->HasPlayerFlag(PLAYER_FLAGS_GHOST) || player->IsBeingTeleported())
                    continue;

                player->ResurrectPlayer(1.0f);
                player->SpawnCorpseBones();
            }
        }

        // The stages that wait for players to get somewhere look for them once a second
        bool IsTimeToCheckPlayers(uint32 diff)
        {
            if (_checkTimer > diff)
            {
                _checkTimer -= diff;
                return false;
            }

            _checkTimer = 1 * IN_MILLISECONDS;
            return true;
        }

        // Sends the game event once a living player who is not in GM mode is close enough to the creature
        void SendScenarioEventWhenFound(uint32 diff, uint32 creatureDataType, float distance, uint32 gameEventId)
        {
            if (!IsTimeToCheckPlayers(diff))
                return;

            Creature* creature = GetCreature(creatureDataType);
            if (!creature)
                return;

            for (MapReference const& ref : instance->GetPlayers())
            {
                Player* player = ref.GetSource();
                if (!player || player->IsGameMaster() || !player->IsAlive() || !player->IsWithinDist(creature, distance))
                    continue;

                GameEvents::Trigger(gameEventId, player, nullptr);
                return;
            }
        }

        // Gives points of the Black City's, which the scenario's criteria count for themselves
        void AddBlackCityPoints(uint32 points)
        {
            SendScenarioEvent(points >= 10 ? GAME_EVENT_BLACK_CITY_4 : points >= 5 ? GAME_EVENT_BLACK_CITY_3 : points >= 2 ? GAME_EVENT_BLACK_CITY_2 : GAME_EVENT_BLACK_CITY_1);

            _blackCityPoints += points;
            if (_blackCityPoints >= BlackCityHalfwayPoints && _blackCityPoints - points < BlackCityHalfwayPoints)
                if (Creature* varian = GetCreature(DATA_KING_VARIAN_WRYNN))
                    varian->AI()->Talk(SAY_VARIAN_HALFWAY_THERE);
        }

        // A cannon of the Legion's in the Black City is lost with the last of the three crystals that hold it
        void CityCrystalDestroyed(Creature const* crystal)
        {
            std::vector<Creature*> crystals;
            crystal->GetCreatureListWithEntryInGrid(crystals, NPC_ANCHORING_CRYSTAL_CITY, SpireCrystalDistance);
            for (Creature const* other : crystals)
                if (other != crystal && other->IsAlive())
                    return;

            AddBlackCityPoints(5);

            if (GameObject* cannon = crystal->FindNearestGameObject(GO_LEGION_SIEGE_CANNON, SpireCrystalDistance))
            {
                cannon->SetGoState(GO_STATE_DESTROYED);
                cannon->DespawnOrUnsummon(SiegeCannonFallTime);
            }
        }

        // The portal that a Shielded Anchor in the Black City keeps open closes when the anchor is destroyed
        void ClosePortal(Creature const* anchor)
        {
            for (uint32 entry : { GO_LEGION_PORTAL_1, GO_LEGION_PORTAL_2, GO_LEGION_PORTAL_3, GO_LEGION_PORTAL_4 })
            {
                GameObject* portal = anchor->FindNearestGameObject(entry, PortalAnchorDistance);
                if (!portal || portal->GetGoState() != GO_STATE_ACTIVE)
                    continue;

                portal->SetGoState(GO_STATE_READY);
                _scheduler.Schedule(PortalCloseTime, [this, guid = portal->GetGUID()](TaskContext /*context*/)
                {
                    if (GameObject* closed = instance->GetGameObject(guid))
                        closed->SetGoState(GO_STATE_DESTROYED);
                });
                return;
            }
        }

        // Has one of the creatures the script keeps track of say a line after a delay
        void TalkLater(Milliseconds delay, uint32 taskGroup, uint32 creatureDataType, uint8 textGroup)
        {
            _scheduler.Schedule(delay, taskGroup, [this, creatureDataType, textGroup](TaskContext /*context*/)
            {
                if (Creature* creature = GetCreature(creatureDataType))
                    creature->AI()->Talk(textGroup);
            });
        }

        // Every player hears a conversation
        void StartConversation(uint32 conversationId)
        {
            _conversations.clear();
            instance->DoOnPlayers([this, conversationId](Player* player)
            {
                if (Conversation* conversation = Conversation::CreateConversation(conversationId, player, *player, player->GetGUID()))
                {
                    _conversations.push_back(conversation->GetGUID());
                    _conversationTime = conversation->GetLastLineEndTime(player->GetSession()->GetSessionDbcLocale());
                }
            });
        }

        // Cuts the last conversation short
        void EndConversation()
        {
            for (ObjectGuid const& guid : _conversations)
                if (Conversation* conversation = instance->GetConversation(guid))
                    conversation->Remove();

            _conversations.clear();
            _conversationTime = 0ms;
        }

        void StartConversationLater(Milliseconds delay, uint32 taskGroup, uint32 conversationId)
        {
            _scheduler.Schedule(delay, taskGroup, [this, conversationId](TaskContext /*context*/)
            {
                StartConversation(conversationId);
            });
        }

        // Has one of the creatures the script keeps track of do something
        void DoCreatureAction(uint32 creatureDataType, int32 action)
        {
            if (Creature* creature = GetCreature(creatureDataType))
                creature->AI()->DoAction(action);
        }

        // Puts a leader where the forces gather if something has held the leader up on the way there
        void FetchLeader(uint32 creatureDataType, BrokenShoreRallyPoints rallyPoint)
        {
            Creature* leader = GetCreature(creatureDataType);
            if (!leader)
                return;

            for (BrokenShoreLeaderPlace const& place : AllianceLeaderPlaces)
                if (place.RallyPoint == uint32(rallyPoint) && place.Entry == leader->GetEntry() && leader->GetExactDist2d(place.X, place.Y) > LeaderLostDistance)
                    PlaceAt(leader, Position(place.X, place.Y, place.Z, leader->GetOrientation()));
        }

        // The Anchoring Crystals that circle a Spire of Woe. A gameobject measures a distance from the edges
        // of its model's box, which lets a search around a spire reach the crystals of the next one, so
        // every crystal found is measured again from the spire's centre.
        std::vector<Creature*> GetCrystals(GameObject const* spire) const
        {
            std::vector<Creature*> crystals;
            spire->GetCreatureListWithEntryInGrid(crystals, NPC_ANCHORING_CRYSTAL, SpireCrystalDistance);
            std::erase_if(crystals, [spire](Creature const* crystal) { return spire->GetExactDist2d(crystal) > SpireCrystalDistance; });
            return crystals;
        }

        // Puts an arrow over every Anchoring Crystal on one side's beach for ten seconds
        void ShowCrystalArrows(bool horde)
        {
            for (ObjectGuid const& guid : _spireGUIDs)
                if (GameObject const* spire = instance->GetGameObject(guid); spire && IsOnTheHordesSide(spire) == horde)
                    for (Creature* crystal : GetCrystals(spire))
                        if (crystal->IsAlive())
                            crystal->CastSpell(crystal, SPELL_ATTACK_ME_COSMETIC, true);
        }

        // A Spire of Woe is held in place by the Anchoring Crystals that circle it and falls with the last
        // of them: its model has an animation of that, which a client plays for a destroyed gameobject. When it
        // lies there it is taken away, or what is left of it would still be in the way.
        // A crystal without a spire counts as one, so that the stage can still be finished.
        void CrystalDestroyed(Creature* crystal)
        {
            if (GameObject* spire = crystal->FindNearestGameObject(GO_SPIRE_OF_WOE, SpireCrystalDistance))
            {
                for (Creature const* other : GetCrystals(spire))
                    if (other != crystal && other->IsAlive())
                        return;

                DestroySpire(spire);
            }

            SendScenarioEvent(GAME_EVENT_SPIRE_OF_WOE_DESTROYED);
            SpireDestroyed();
        }

        void DestroySpire(GameObject* spire)
        {
            _fallenSpires.insert(spire->GetSpawnId());
            spire->SetGoState(GO_STATE_DESTROYED);
            spire->DespawnOrUnsummon(SpireFallTime);
        }

        // What the leaders and Dread Commander Arganoth say as the Spires of Woe fall
        void SpireDestroyed()
        {
            _scheduler.CancelGroup(TASK_GROUP_CRYSTALS);

            HordeSpireFallsLater();

            switch (++_spiresDestroyed)
            {
                case 1:
                    StartConversation(CONVERSATION_FIRST_SPIRE);
                    StartConversationLater(7s, TASK_GROUP_BEACH, CONVERSATION_FIRST_SPIRE_ARGANOTH);
                    break;
                case 2:
                    StartConversation(CONVERSATION_SECOND_SPIRE);
                    StartConversationLater(5s, TASK_GROUP_BEACH, CONVERSATION_SECOND_SPIRE_ARGANOTH);
                    break;
                default:
                    break;
            }
        }

        void StartHordeTask(Milliseconds delay, std::function<void()> task)
        {
            _scheduler.Schedule(delay, TASK_GROUP_HORDE, [task = std::move(task)](TaskContext /*context*/) { task(); });
        }

        // The next Spire of Woe on the Horde's beach falls, and its Anchoring Crystals before it. The Horde then goes for
        // the one after it, and has to deal with its demons' commander when there is none.
        void HordeSpireFallsLater()
        {
            if (_hordeSpiresFalling >= HordeSpires)
                return;

            uint32 index = _hordeSpiresFalling++;
            for (std::size_t i = 0; i < HordeCrystalDelays.size(); ++i)
            {
                StartHordeTask(HordeCrystalDelays[i], [this, spawnId = SPAWN_ID_HORDE_CRYSTAL + index * HordeCrystalDelays.size() + i]
                {
                    if (Creature* crystal = instance->GetCreatureBySpawnId(spawnId))
                        crystal->KillSelf();
                });
            }

            StartHordeTask(HordeSpireDelay, [this, index]
            {
                if (GameObject* spire = instance->GetGameObjectBySpawnId(SPAWN_ID_HORDE_SPIRE + index))
                    DestroySpire(spire);

                _hordeBeachFront = std::max<uint8>(_hordeBeachFront, HORDE_FRONT_SECOND_SPIRE + index);
            });

            if (_hordeSpiresFalling == HordeSpires)
            {
                StartHordeTask(HordeSpireDelay + AzgalorDelay, [this]
                {
                    // Until then others came for those who had died
                    instance->SetSpawnGroupInactive(SPAWN_GROUP_HORDE_BEACH);

                    if (Creature* azgalor = instance->GetCreatureBySpawnId(SPAWN_ID_AZGALOR))
                        azgalor->AI()->DoAction(ACTION_AZGALOR_ADVANCE);
                });
            }
        }

        // What dies on the Horde's side is none of the Alliance's business, but the Horde goes on with it
        void HordeSideDeath(Creature* creature)
        {
            switch (creature->GetEntry())
            {
                case NPC_FEL_COMMANDER_AZGALOR:
                    StartHordeTask(HordeLeavesTheBeachDelay, [this]
                    {
                        SendAlong(SPAWN_ID_BEACH_THRALL, PATH_THRALL_TO_PORTAL);
                    });
                    StartHordeTask(HordeLeavesTheBeachDelay + 2s, [this]
                    {
                        SendAlong(SPAWN_ID_BEACH_VOLJIN, PATH_VOLJIN_TO_PORTAL);
                    });
                    break;
                // Without its guard a Shielded Anchor does not last
                case NPC_EREDAR_CHAOS_GUARD:
                    if (Creature* anchor = creature->FindNearestCreature(NPC_SHIELDED_ANCHOR, HordeAnchorDistance))
                    {
                        StartHordeTask(HordeAnchorDelay, [this, guid = anchor->GetGUID()]
                        {
                            if (Creature* anchor = instance->GetCreature(guid))
                                anchor->KillSelf();
                        });
                    }
                    break;
                default:
                    break;
            }
        }

        // Has one of the Horde's leaders run along a path
        void SendAlong(ObjectGuid::LowType spawnId, uint32 pathId)
        {
            Creature* creature = instance->GetCreatureBySpawnId(spawnId);
            if (!creature || !creature->IsAlive())
                return;

            creature->CombatStop(true);
            creature->SetEmoteState(EMOTE_ONESHOT_NONE);
            creature->SetWalk(false);
            creature->GetMotionMaster()->Clear();
            creature->GetMotionMaster()->MovePath(pathId, false);
        }

        void DestroyHordeSiegeCannon(uint32 index)
        {
            if (GameObject* cannon = instance->GetGameObjectBySpawnId(SPAWN_ID_HORDE_SIEGE_CANNON + index))
            {
                cannon->SetGoState(GO_STATE_DESTROYED);
                cannon->DespawnOrUnsummon(SiegeCannonFallTime);
            }
        }

        void StartStage(BrokenShoreStages stage)
        {
            TC_LOG_DEBUG("scripts", "Broken Shore scenario: stage {} started (instance {})", uint32(stage), instance->GetInstanceId());

            switch (stage)
            {
                case STAGE_THE_BROKEN_SHORE:
                    StartTheBrokenShore();
                    break;
                case STAGE_STORM_THE_BEACH:
                    StartStormTheBeach();
                    break;
                case STAGE_DEFEAT_THE_COMMANDER:
                    StartDefeatTheCommander();
                    break;
                case STAGE_FIND_VARIAN:
                    StartFindVarian();
                    break;
                case STAGE_DESTROY_THE_PORTAL:
                    StartDestroyThePortal();
                    break;
                case STAGE_RAZE_THE_BLACK_CITY:
                    StartRazeTheBlackCity();
                    break;
                case STAGE_THE_HIGHLORD:
                    StartTheHighlord();
                    break;
                case STAGE_KROSUS:
                    StartKrosus();
                    break;
                case STAGE_STOP_GULDAN:
                    StartStopGuldan();
                    break;
                default:
                    break;
            }
        }

        void EndStage(BrokenShoreStages stage)
        {
            switch (stage)
            {
                // The Alliance's forces stay where they are
                case STAGE_STORM_THE_BEACH:
                    instance->SpawnGroupDespawn(SPAWN_GROUP_STORM_THE_BEACH, true);
                    _scheduler.CancelGroup(TASK_GROUP_BEACH);
                    _scheduler.CancelGroup(TASK_GROUP_CRYSTALS);
                    _allianceForcesCharging = false;

                    // A spire that still stands, which takes a GM skipping the stage, falls with the rest
                    for (ObjectGuid const& guid : _spireGUIDs)
                        if (GameObject* spire = instance->GetGameObject(guid))
                            if (spire->GetGoState() == GO_STATE_READY && !IsOnTheHordesSide(spire))
                                DestroySpire(spire);

                    while (_hordeSpiresFalling < HordeSpires)
                        HordeSpireFallsLater();
                    break;
                // His death ends the stage, so only respawning is stopped and his corpse stays
                case STAGE_DEFEAT_THE_COMMANDER:
                    instance->SetSpawnGroupInactive(SPAWN_GROUP_DEFEAT_THE_COMMANDER);
                    _scheduler.CancelGroup(TASK_GROUP_COMMANDER);
                    break;
                case STAGE_FIND_VARIAN:
                    _scheduler.CancelGroup(TASK_GROUP_FIND_VARIAN);
                    FetchLeader(DATA_LADY_JAINA_PROUDMOORE, RALLY_POINT_VARIAN);
                    FetchLeader(DATA_GENN_GREYMANE, RALLY_POINT_VARIAN);
                    break;
                // The forces fall back from the anchors
                case STAGE_DESTROY_THE_PORTAL:
                    CollapseTheGateway(SPAWN_ID_LEGION_GATEWAY);
                    StartHordeTask(HordeGatewayDelay, [this]
                    {
                        CollapseTheGateway(SPAWN_ID_LEGION_GATEWAY_HORDE);
                    });
                    instance->SpawnGroupDespawn(SPAWN_GROUP_DESTROY_THE_PORTAL, true);
                    instance->SpawnGroupDespawn(SPAWN_GROUP_COMMAND_SHIP, true);
                    _scheduler.CancelGroup(TASK_GROUP_DESTROY_THE_PORTAL);
                    _scheduler.CancelGroup(TASK_GROUP_PAINBRINGERS);
                    if (Creature* painbringer = instance->GetCreature(_painbringer))
                        painbringer->DespawnOrUnsummon();
                    _allianceForcesCharging = true;
                    _allianceRallyPoint = RALLY_POINT_PORTAL_DESTROYED;
                    break;
                case STAGE_RAZE_THE_BLACK_CITY:
                    ClearTheBlackCity();
                    _scheduler.CancelGroup(TASK_GROUP_RAZE_THE_BLACK_CITY);
                    _allianceRallyPoint = RALLY_POINT_NONE;
                    break;
                // As with the commander, his death ends the stage; his script takes his corpse away. What
                // is left of the talk before him, which takes a GM skipping the stage, is called off.
                case STAGE_KROSUS:
                    _scheduler.CancelGroup(TASK_GROUP_TIRION);
                    instance->SetSpawnGroupInactive(SPAWN_GROUP_KROSUS);
                    break;
                // Gul'dan stays, as do his demons
                case STAGE_STOP_GULDAN:
                    _scheduler.CancelGroup(TASK_GROUP_STOP_GULDAN);
                    instance->SetSpawnGroupInactive(SPAWN_GROUP_STOP_GULDAN);
                    break;
                default:
                    break;
            }
        }

        // "Travel to the Broken Shore." Needs GAME_EVENT_ARRIVED_AT_BROKEN_SHORE.
        // TODO: the faction ship and its arrival; players currently land straight on the beach.
        void StartTheBrokenShore() { }

        // Players who fall off the ship are put back on it, but not during the cutscene of the landing: the ship is out of
        // sight then, and a client does not answer being taken to a ship that it does not have. Once one who has landed
        // leaves the wreck for the beach the stage is over.
        void UpdateTheBrokenShore(uint32 diff)
        {
            if (!IsTimeToCheckPlayers(diff))
                return;

            bool arrived = false;
            instance->DoOnPlayers([&arrived](Player* player)
            {
                if (player->HasAura(SPELL_LANDED_PHASE_UPDATE))
                    arrived = arrived || (player->IsAlive() && player->GetPositionX() > ShipwreckEndX);
                else if (!player->GetTransport() && player->IsInWater() && !player->IsBeingTeleported()
                    && !player->GetSceneMgr().GetActiveSceneCount(LandingScenePackageId))
                    BoardTheShip(player);
            });

            if (arrived)
                SendScenarioEvent(GAME_EVENT_ARRIVED_AT_BROKEN_SHORE);
        }

        // What happens on the Alliance's ship
        void StartTheRide()
        {
            _scheduler.Schedule(ShipFirstTalkDelay, TASK_GROUP_SHIP, [this](TaskContext /*context*/)
            {
                StartShipConversation(CONVERSATION_SHIP_1);
            });

            _scheduler.Schedule(ShipSecondTalkDelay, TASK_GROUP_SHIP, [this](TaskContext /*context*/)
            {
                StartShipConversation(CONVERSATION_SHIP_2);
                MoveOnShip(SPAWN_ID_SHIP_CAPTAIN_ANGELICA, ShipAngelicaPath, true);
                SetShipCrewEmote(SPAWN_ID_SHIP_FIRST_MATE_TIDESONG, EMOTE_ONESHOT_NONE);
            });

            _scheduler.Schedule(ShipTidesongGoesDelay, TASK_GROUP_SHIP, [this](TaskContext /*context*/)
            {
                MoveOnShip(SPAWN_ID_SHIP_FIRST_MATE_TIDESONG, ShipTidesongPath, true);
            });

            _scheduler.Schedule(ShipUnderFireDelay, TASK_GROUP_SHIP, [this](TaskContext /*context*/)
            {
                StartShipConversation(CONVERSATION_SHIP_3);
                DoOnRiders([](Player* player) { player->CastSpell(player, SPELL_CANNONBALLS_SCENE, true); });
                MoveOnShip(SPAWN_ID_SHIP_LORCAN_FLINTEDGE, ShipLorcanPath, false);
                SetShipCrewEmote(SPAWN_ID_SHIP_CAPTAIN_ANGELICA, EMOTE_STATE_READY1H);
                SetShipCrewEmote(SPAWN_ID_SHIP_FIRST_MATE_TIDESONG, EMOTE_STATE_READY1H);
            });

            _scheduler.Schedule(ShipAngelicaRunsDelay, TASK_GROUP_SHIP, [this](TaskContext /*context*/)
            {
                MoveOnShip(SPAWN_ID_SHIP_CAPTAIN_ANGELICA, ShipAngelicaLastPath, false);
            });

            _scheduler.Schedule(ShipLandingDelay, TASK_GROUP_SHIP, [this](TaskContext /*context*/)
            {
                _shipLanded = true;
                _scheduler.CancelGroup(TASK_GROUP_SHIP);
                SpawnTheBeach();
                DoOnRiders([](Player* player) { LandOnTheBeach(player); });
            });

            _scheduler.Schedule(1s, TASK_GROUP_SHIP, [this](TaskContext context)
            {
                if (_deckHandIsThere)
                    MoveOnShip(SPAWN_ID_SHIP_DECK_HAND, ShipDeckHandPathBack, true);
                else
                    MoveOnShip(SPAWN_ID_SHIP_DECK_HAND, ShipDeckHandPathThere, true);

                _deckHandIsThere = !_deckHandIsThere;
                SetShipCrewEmote(SPAWN_ID_SHIP_DECK_HAND, EMOTE_ONESHOT_NONE);

                context.Schedule(ShipDeckHandWalkTime, TASK_GROUP_SHIP, [this](TaskContext /*context*/)
                {
                    SetShipCrewEmote(SPAWN_ID_SHIP_DECK_HAND, EMOTE_STATE_USE_STANDING);
                });

                context.Repeat(ShipDeckHandPeriodMin, ShipDeckHandPeriodMax);
            });
        }

        // The players who have not landed yet
        template<typename Do>
        void DoOnRiders(Do&& action)
        {
            instance->DoOnPlayers([&action](Player* player)
            {
                if (!player->HasAura(SPELL_LANDED_PHASE_UPDATE))
                    action(player);
            });
        }

        void StartShipConversation(uint32 conversationId)
        {
            DoOnRiders([conversationId](Player* player)
            {
                Conversation::CreateConversation(conversationId, player, *player, player->GetGUID());
            });
        }

        void SetShipCrewEmote(ObjectGuid::LowType spawnId, Emote emote)
        {
            if (Creature* creature = instance->GetCreatureBySpawnId(spawnId))
                creature->SetEmoteState(emote);
        }

        // Has one of the crew go somewhere on the ship. The path is relative to the ship, which sails meanwhile.
        void MoveOnShip(ObjectGuid::LowType spawnId, std::span<Position const> path, bool walk)
        {
            Creature* creature = instance->GetCreatureBySpawnId(spawnId);
            if (!creature || !creature->GetTransport())
                return;

            creature->GetMotionMaster()->LaunchMoveSpline([creature, path, walk](Movement::MoveSplineInit& init)
            {
                Movement::PointsArray points;
                points.emplace_back(creature->GetTransOffsetX(), creature->GetTransOffsetY(), creature->GetTransOffsetZ());
                for (Position const& point : path)
                    points.emplace_back(point.GetPositionX(), point.GetPositionY(), point.GetPositionZ());

                init.DisableTransportPathTransformations();
                init.MovebyPath(points);
                init.SetWalk(walk);
            });
        }

        // The wreck that players land on, and all who are on the beach. They are there before the stage begins: on retail
        // (12.1.7.71586) they come as the landing starts, so that players have a deck to land on.
        void SpawnTheBeach()
        {
            if (_beachSpawned)
                return;

            _beachSpawned = true;
            instance->SpawnGroupSpawn(SPAWN_GROUP_SPIRES_OF_WOE, true);
            instance->SpawnGroupSpawn(SPAWN_GROUP_STORM_THE_BEACH, true);
            instance->SpawnGroupSpawn(SPAWN_GROUP_BEACH_SCENERY, true);
            instance->SpawnGroupSpawn(SPAWN_GROUP_HORDE_BEACH, true);
            instance->SpawnGroupSpawn(SPAWN_GROUP_ALLIANCE_LEADERS, true);
            instance->SpawnGroupSpawn(SPAWN_GROUP_ALLIANCE_LANDING_FORCE, true);
            instance->SpawnGroupSpawn(SPAWN_GROUP_DEFEAT_THE_COMMANDER, true);
        }

        // "Destroy all demons and structures on the beach." Needs 33 GAME_EVENT_BEACH_DEMON_SLAIN,
        // 3 GAME_EVENT_FEL_LORD_SLAIN and 3 GAME_EVENT_SPIRE_OF_WOE_DESTROYED, sent from OnUnitDeath.
        // Jaina and Genn greet the players and then charge the spires with the forces they landed with, as the
        // cannons fire. Dread Commander Arganoth flies over the beach meanwhile. The beach demons respawn in
        // place of the reinforcements that should keep arriving.
        void StartStormTheBeach()
        {
            SpawnTheBeach();

            TalkLater(2600ms, TASK_GROUP_BEACH, DATA_LADY_JAINA_PROUDMOORE, SAY_JAINA_REINFORCEMENTS);
            TalkLater(6300ms, TASK_GROUP_BEACH, DATA_GENN_GREYMANE, SAY_GENN_JUST_IN_TIME);
            TalkLater(13600ms, TASK_GROUP_BEACH, DATA_LADY_JAINA_PROUDMOORE, SAY_JAINA_NOW_OR_NEVER);
            TalkLater(18400ms, TASK_GROUP_BEACH, DATA_GENN_GREYMANE, SAY_GENN_CHARGE);
            _scheduler.Schedule(GennWorgenFormDelay, TASK_GROUP_BEACH, [this](TaskContext /*context*/)
            {
                DoCreatureAction(DATA_GENN_GREYMANE, ACTION_WORGEN_FORM);
            });
            _scheduler.Schedule(GuardsWorgenFormDelay, TASK_GROUP_BEACH, [this](TaskContext /*context*/)
            {
                _worgenForm = true;
            });
            _scheduler.Schedule(BeachChargeDelay, TASK_GROUP_BEACH, [this](TaskContext /*context*/)
            {
                StartConversation(CONVERSATION_CHARGE);
                FireTheCannons();
                _allianceForcesCharging = true;
            });

            // By then they are among the spires. As Jaina speaks of the crystals, arrows point them out.
            _scheduler.Schedule(BeachCrystalsDelay, TASK_GROUP_CRYSTALS, [this](TaskContext /*context*/)
            {
                StartConversation(CONVERSATION_CRYSTALS);
                ShowCrystalArrows(false);
            });
            _scheduler.Schedule(BeachCrystalsDelay + CrystalArrowsRepeatDelay, TASK_GROUP_CRYSTALS, [this](TaskContext /*context*/)
            {
                ShowCrystalArrows(false);
            });

            // The Horde charges on its beach
            StartHordeTask(HordeChargeDelay, [this]
            {
                _hordeBeachFront = std::max<uint8>(_hordeBeachFront, HORDE_FRONT_FIRST_SPIRE);
            });
            StartHordeTask(HordeCrystalArrowsDelay, [this]
            {
                ShowCrystalArrows(true);
            });
        }

        // The cannons on the beach fire once, each at one of the demons before it
        void FireTheCannons()
        {
            Creature const* jaina = GetCreature(DATA_LADY_JAINA_PROUDMOORE);
            if (!jaina)
                return;

            std::vector<Creature*> cannons;
            std::vector<Creature*> demons;
            jaina->GetCreatureListWithEntryInGrid(cannons, NPC_ALLIANCE_CANNON, CannonSearchDistance);
            jaina->GetCreatureListWithEntryInGrid(demons, NPC_FELSTALKER_DREADHOUND, CannonSearchDistance);
            std::erase_if(demons, [](Creature const* demon) { return !demon->IsAlive(); });
            for (Creature* cannon : cannons)
                if (!demons.empty())
                    cannon->CastSpell(Trinity::Containers::SelectRandomContainerElement(demons), SPELL_CANNONBALL, true);
        }

        // "Slay Dread Commander Arganoth." Needs GAME_EVENT_ARGANOTH_SLAIN, sent from OnUnitDeath.
        // He speaks from the air as he flies to the middle of the beach, drops down on it, and can be fought
        // as Genn answers him.
        void StartDefeatTheCommander()
        {
            StartConversation(CONVERSATION_ARGANOTH_COMES);
            _scheduler.Schedule(ArganothFlyDelay, TASK_GROUP_COMMANDER, [this](TaskContext /*context*/)
            {
                DoCreatureAction(DATA_DREAD_COMMANDER_ARGANOTH, ACTION_ARGANOTH_FLY_TO_THE_BEACH);
            });
            _scheduler.Schedule(ArganothLandDelay, TASK_GROUP_COMMANDER, [this](TaskContext /*context*/)
            {
                DoCreatureAction(DATA_DREAD_COMMANDER_ARGANOTH, ACTION_ARGANOTH_LAND);
                StartConversation(CONVERSATION_ARGANOTH_LANDS);
            });
            _scheduler.Schedule(ArganothFightDelay, TASK_GROUP_COMMANDER, [this](TaskContext /*context*/)
            {
                _commanderArrived = true;
                _allianceForcesCharging = true;
                DoCreatureAction(DATA_DREAD_COMMANDER_ARGANOTH, ACTION_ARGANOTH_FIGHT);
            });
        }

        // "Locate King Varian Wrynn." Needs GAME_EVENT_VARIAN_FOUND, sent when a player reaches him once the
        // stage's cutscene has been seen. He stays where he is afterwards, because the next stage opens with him.
        // The leaders have their say over the fallen commander and lead the way over the hill. The cutscene starts
        // when a player gets to the hilltop, or to Varian by another way, and leaves players on the hilltop. From
        // then on a Command Ship fires at the way ahead, demons come out of the portal at Varian's forces, and the
        // leaders run on to him. All of that is from a retail sniff (12.1.7.71586).
        // TODO: the Horde's "Find The Others".
        void StartFindVarian()
        {
            instance->SpawnGroupSpawn(SPAWN_GROUP_FIND_VARIAN, true);
            instance->SpawnGroupSpawn(SPAWN_GROUP_CAMP_SCENERY, true);

            // Far from players, where nothing is loaded until something has it
            BrokenShoreRallyPoint const& portal = HordeFronts[HORDE_FRONT_PORTAL];
            instance->LoadGrid(portal.X, portal.Y);
            instance->LoadGrid(InlandHordePosition.GetPositionX(), InlandHordePosition.GetPositionY());
            instance->SpawnGroupSpawn(SPAWN_GROUP_HORDE_INLAND, true);

            // They go on with it whether players are near or not
            for (ObjectGuid::LowType spawnId : { SPAWN_ID_INLAND_SYLVANAS, SPAWN_ID_INLAND_BAINE })
                if (Creature* leader = instance->GetCreatureBySpawnId(spawnId))
                    leader->setActive(true);

            // Nobody lands any more
            instance->SetSpawnGroupInactive(SPAWN_GROUP_ALLIANCE_LANDING_FORCE);

            // The commander may have died in the middle of a line, and has his last words now
            EndConversation();
            StartConversation(CONVERSATION_ARGANOTH_SLAIN);
            _scheduler.Schedule(LeadersSetOffDelay, TASK_GROUP_FIND_VARIAN, [this](TaskContext /*context*/)
            {
                _allianceForcesCharging = true;
                _allianceRallyPoint = RALLY_POINT_HILLTOP;
            });
            StartConversationLater(36900ms, TASK_GROUP_FIND_VARIAN, CONVERSATION_AROUND_THIS_HILL);
        }

        // Whether a player has come far enough for the cutscene
        bool HasPlayerReachedTheHilltop() const
        {
            SpellTargetPosition const* hilltop = sSpellMgr->GetSpellTargetPosition(SPELL_STAGE_2_TELEPORT, EFFECT_0);
            Creature const* varian = instance->GetCreature(GetObjectGuid(DATA_KING_VARIAN_WRYNN));
            for (MapReference const& ref : instance->GetPlayers())
            {
                Player const* player = ref.GetSource();
                if (!player || player->IsGameMaster() || !player->IsAlive())
                    continue;

                if ((hilltop && player->GetExactDist2d(hilltop) <= FindVarianSceneDistance) || (varian && player->IsWithinDist(varian, VarianFoundDistance)))
                    return true;
            }

            return false;
        }

        void PlayFindVarianScene()
        {
            _findVarianScenePlayed = true;
            instance->DoOnPlayers([](Player* player)
            {
                player->CastSpell(player, SPELL_STAGE_2_SCENE, true);
            });

            _scheduler.Schedule(FindVarianSceneTimeout, TASK_GROUP_FIND_VARIAN, [this](TaskContext /*context*/)
            {
                instance->DoOnPlayers([this](Player* player)
                {
                    player->RemoveAurasDueToSpell(SPELL_STAGE_2_SCENE);
                    LeaveFindVarianScene(player);
                });
            });
        }

        // The cutscene is over for the player, who is taken to the hilltop. With the first of them the
        // leaders are there too, and Varian can be found.
        void LeaveFindVarianScene(Player* player)
        {
            if (!_playersOnTheHilltop.insert(player->GetGUID()).second)
                return;

            if (!_varianCanBeFound)
            {
                _varianCanBeFound = true;
                FetchLeader(DATA_LADY_JAINA_PROUDMOORE, RALLY_POINT_HILLTOP);
                FetchLeader(DATA_GENN_GREYMANE, RALLY_POINT_HILLTOP);

                _scheduler.Schedule(HellfireCannonsDelay, TASK_GROUP_FIND_VARIAN, [this](TaskContext /*context*/)
                {
                    // It is seen from the hilltop, from where nothing has loaded the place it is at
                    instance->LoadGrid(CommandShipPosition.GetPositionX(), CommandShipPosition.GetPositionY());
                    instance->SpawnGroupSpawn(SPAWN_GROUP_COMMAND_SHIP, true);
                });
                StartConversationLater(HilltopTalkDelay, TASK_GROUP_FIND_VARIAN, CONVERSATION_ON_THE_HILLTOP);

                // Not while the cutscene plays: it shows Varian at his post, which he would leave to fight them
                _scheduler.Schedule(PainbringerFirstDelay, TASK_GROUP_PAINBRINGERS, [this](TaskContext context)
                {
                    context.Repeat(UpdatePainbringers());
                });
                _scheduler.Schedule(LeadersGoOnDelay, TASK_GROUP_FIND_VARIAN, [this](TaskContext /*context*/)
                {
                    _allianceRallyPoint = RALLY_POINT_VARIAN;
                });
            }

            player->CastSpell(player, SPELL_STAGE_2_TELEPORT, true);
        }

        // Sees to it that a Mo'arg Painbringer comes out of the portal when the last one is gone. Returns when to
        // look again.
        Milliseconds UpdatePainbringers()
        {
            if (instance->GetCreature(_painbringer))
                return 500ms;

            if (!_painbringer.IsEmpty())
            {
                _painbringer.Clear();
                _painbringerSlain = true;
                return PainbringerNextDelay;
            }

            // The first is dead sooner than on retail, where the second is on its way as players find Varian and his
            // forces are back at their posts
            if (_painbringerSlain && !_varianFound)
                return 500ms;

            instance->LoadGrid(PainbringerPosition.GetPositionX(), PainbringerPosition.GetPositionY());
            if (TempSummon* painbringer = instance->SummonCreature(NPC_MOARG_PAINBRINGER_PORTAL, PainbringerPosition))
            {
                painbringer->SetCorpseDelay(uint32(PainbringerCorpseTime.count()), true);
                painbringer->setActive(true);
                painbringer->CastSpell(painbringer, SPELL_PORTAL_SPAWNED_DEMON_VISUAL, true);
                painbringer->SetWalk(false);
                painbringer->GetMotionMaster()->MovePath(PATH_PAINBRINGER, false);
                _painbringer = painbringer->GetGUID();
            }

            return 500ms;
        }

        void UpdateFindVarian(uint32 diff)
        {
            if (_varianCanBeFound)
                SendScenarioEventWhenFound(diff, DATA_KING_VARIAN_WRYNN, VarianFoundDistance, GAME_EVENT_VARIAN_FOUND);
            else if (!_findVarianScenePlayed && IsTimeToCheckPlayers(diff) && HasPlayerReachedTheHilltop())
                PlayFindVarianScene();
        }

        // "Destroy the demon portal to stop reinforcements." Needs 4 GAME_EVENT_ANCHOR_SHATTERED,
        // sent from OnUnitDeath.
        // Each Shielded Anchor has an Eredar Chaos Guard that shields it, which the guard's script sees to.
        // Varian greets those who have come and has them form up, and with that they charge. The Mo'arg
        // Painbringers and the Hellfire Cannons go on until the portal is destroyed, and then the forces fall back.
        void StartDestroyThePortal()
        {
            _varianFound = true;
            instance->SpawnGroupSpawn(SPAWN_GROUP_DESTROY_THE_PORTAL, true);

            // Players who release from here on go to the graveyard at Varian's camp. Until he was found it
            // was still the one on the beach: his camp is where the way under the Hellfire Cannons leads.
            SetEntranceLocation(WORLD_SAFE_LOC_ALLIANCE_PORTAL);

            StartConversation(CONVERSATION_VARIAN_FOUND);
            _scheduler.Schedule(PortalChargeDelay, TASK_GROUP_DESTROY_THE_PORTAL, [this](TaskContext /*context*/)
            {
                _allianceForcesCharging = true;
                _allianceRallyPoint = RALLY_POINT_ANCHORS;
            });
            StartConversationLater(JainaCrystalsDelay, TASK_GROUP_DESTROY_THE_PORTAL, CONVERSATION_FOCUS_ON_THE_CRYSTALS);
            StartHordeTask(HordePortalDelay, [this]
            {
                _hordeInlandFront = HORDE_FRONT_PORTAL;
            });
        }

        // "Assault the demon city." A progress bar: 300 points from GAME_EVENT_BLACK_CITY_1 to _4,
        // worth 1, 2, 5 and 10 points each and sent from OnUnitDeath. The city's demons respawn,
        // though slowly, so that the bar can always be filled. The Unattended Cannons that players
        // can fight from are spawned with them and need no scripting.
        // The leaders talk where the forces fell back to when the portal was destroyed. With Varian's last
        // line there the forces go to the city's gate, where an Argent Dawnbringer is caged. Varian talks
        // with her, and then the forces go into the city. The cannons of the Legion's in the city, each held by
        // three Anchoring Crystals, fire at the fleet meanwhile.
        void StartRazeTheBlackCity()
        {
            instance->SpawnGroupSpawn(SPAWN_GROUP_RAZE_THE_BLACK_CITY, true);
            instance->SpawnGroupSpawn(SPAWN_GROUP_BLACK_CITY_PRISONERS, true);
            SpawnGuldanAndTirion();
            StartTheHordesWayThroughTheCity();

            _blackCityPoints = 0;

            StartConversationLater(PortalDestroyedTalkDelay, TASK_GROUP_RAZE_THE_BLACK_CITY, CONVERSATION_PORTAL_DESTROYED);
            _scheduler.Schedule(LeaveForTheGateDelay, TASK_GROUP_RAZE_THE_BLACK_CITY, [this](TaskContext /*context*/)
            {
                _allianceForcesCharging = true;
                _allianceRallyPoint = RALLY_POINT_BLACK_CITY_GATE;
            });
            _scheduler.Schedule(LeaveForTheGateDelay + 1s, TASK_GROUP_RAZE_THE_BLACK_CITY, [this](TaskContext context)
            {
                BrokenShoreRallyPoint const& gate = AllianceRallyPoints[RALLY_POINT_BLACK_CITY_GATE];
                Creature* varian = GetCreature(DATA_KING_VARIAN_WRYNN);
                if (!varian || !varian->IsAlive() || varian->GetExactDist2d(gate.X, gate.Y) > VarianAtTheGateDistance)
                {
                    context.Repeat(1s);
                    return;
                }

                StartConversation(CONVERSATION_AT_THE_GATE);
                _scheduler.Schedule(IntoTheCityDelay, TASK_GROUP_RAZE_THE_BLACK_CITY, [this](TaskContext /*context*/)
                {
                    _allianceRallyPoint = RALLY_POINT_BLACK_CITY;
                    StartTheHordesAssault();
                });
            });

            // Players who release from here on go to the graveyard at the edge of the city
            SetEntranceLocation(WORLD_SAFE_LOC_ALLIANCE_CITY);
        }

        // The Horde's leaders are done with their portal and make their way through their own part of the city, where the
        // Legion's cannons fall one after the other. Nobody is left on the Horde's beach by then.
        void StartTheHordesWayThroughTheCity()
        {
            instance->SpawnGroupDespawn(SPAWN_GROUP_HORDE_BEACH, true);

            for (Position const& cannon : HordeSiegeCannonPositions)
                instance->LoadGrid(cannon.GetPositionX(), cannon.GetPositionY());
            instance->SpawnGroupSpawn(SPAWN_GROUP_HORDE_BLACK_CITY, true);

            StartHordeTask(HordeIntoTheCityDelay, [this]
            {
                _hordeInlandFront = HORDE_FRONT_NONE;
                SendAlong(SPAWN_ID_INLAND_BAINE, PATH_BAINE_BLACK_CITY);
            });
            StartHordeTask(HordeIntoTheCityDelay + 1500ms, [this]
            {
                SendAlong(SPAWN_ID_INLAND_SYLVANAS, PATH_SYLVANAS_BLACK_CITY);
            });

            for (std::size_t i = 0; i < HordeSiegeCannonDelays.size(); ++i)
                StartHordeTask(HordeSiegeCannonDelays[i], [this, i] { DestroyHordeSiegeCannon(i); });
        }

        // The Horde's share of the Black City
        void StartTheHordesAssault()
        {
            _scheduler.Schedule(HordeAssaultPeriod, TASK_GROUP_RAZE_THE_BLACK_CITY, [this](TaskContext context)
            {
                // There is nobody to count it for while players are away
                if (instance->HavePlayers())
                    AddBlackCityPoints(HordeAssaultPoints);

                context.Repeat(HordeAssaultPeriod);
            });
        }

        // The demons' portal goes down with a blast, and does so for the client as well: an object that is only removed
        // is gone at once
        void CollapseTheGateway(ObjectGuid::LowType spawnId)
        {
            GameObject* gateway = instance->GetGameObjectBySpawnId(spawnId);
            if (!gateway)
                return;

            if (Creature* blast = instance->SummonCreature(NPC_GENERAL_PURPOSE_BUNNY, gateway->GetPosition(), nullptr, GatewayBlastTime))
                blast->CastSpell(blast, SPELL_GATEWAY_DESTRUCTION_VISUAL, true);

            gateway->Delete();
        }

        // The wreck of an Unattended Cannon is hidden a moment after it is destroyed, and then gone
        void CannonDestroyed(Creature* cannon)
        {
            cannon->DespawnOrUnsummon(CannonWreckTime);
            _scheduler.Schedule(CannonHideDelay, [this, guid = cannon->GetGUID()](TaskContext /*context*/)
            {
                if (Creature* wreck = instance->GetCreature(guid))
                    wreck->SetDisplayId(DISPLAY_INVISIBLE);
            });
        }

        // The demons who are left in the Black City are taken away, and everything else in it is gone after them
        void ClearTheBlackCity()
        {
            for (auto const& [spawnId, creature] : instance->GetCreatureBySpawnIdStore())
            {
                CreatureData const* data = creature->GetCreatureData();
                if (data && data->spawnGroupData->groupId == SPAWN_GROUP_RAZE_THE_BLACK_CITY && creature->IsAlive() && creature->GetFaction() == FACTION_BROKEN_SHORE_DEMONS)
                    creature->CastSpell(creature, SPELL_LEGION_BYE, true);
            }

            _scheduler.Schedule(LegionByeTime, [this](TaskContext /*context*/)
            {
                instance->SpawnGroupDespawn(SPAWN_GROUP_RAZE_THE_BLACK_CITY, true);

                // Those who follow a player go on with them
                instance->SetSpawnGroupInactive(SPAWN_GROUP_BLACK_CITY_PRISONERS);
                std::vector<Creature*> prisoners;
                for (auto const& [spawnId, creature] : instance->GetCreatureBySpawnIdStore())
                {
                    CreatureData const* data = creature->GetCreatureData();
                    if (data && data->spawnGroupData->groupId == SPAWN_GROUP_BLACK_CITY_PRISONERS && creature->AI()
                        && creature->AI()->GetGUID(DATA_DAWNBRINGER_FREED).IsEmpty())
                        prisoners.push_back(creature);
                }

                for (Creature* prisoner : prisoners)
                    prisoner->DespawnOrUnsummon();
            });
        }

        // Gul'dan holds Tirion over the pool from before players see them there: the cutscene that ends the Black
        // City shows them, and has nobody of its own to show
        void SpawnGuldanAndTirion()
        {
            // Those who are far from players are not loaded until something has them
            instance->LoadGrid(GuldanPoolPosition.GetPositionX(), GuldanPoolPosition.GetPositionY());
            instance->SpawnGroupSpawn(SPAWN_GROUP_THE_HIGHLORD, true);
            instance->SpawnGroupSpawn(SPAWN_GROUP_STOP_GULDAN, true);

            for (uint32 creatureDataType : { DATA_GULDAN, DATA_HIGHLORD_TIRION_FORDRING })
                if (Creature* creature = GetCreature(creatureDataType))
                    creature->setActive(true);

            _tirionFallen = false;
        }

        // "Get to Tirion." Needs GAME_EVENT_TIRION_FOUND, sent when what happens on the ledge he hangs in front of
        // is over.
        // A cutscene plays first, "Stage 3 Scene", in which Jaina finds Tirion across the chasm. Players stay where they
        // are in the city until it asks for them to be taken to the edge, or they would stand in the picture. Most of the
        // city is too far from Tirion for the core to let a client see him, so until then they have the view from the
        // edge, the way the cutscene of "Find Varian" has them look at his forces. The leaders and the forces stay until
        // the cutscene is nearly over, or they would be seen in it at the edge while Jaina is still up in the city. Then
        // Jaina makes a bridge of ice across the gap to the crevasse. Gul'dan holds Tirion over the pool behind it.
        // When players get to the ledge before the pool Tirion warns them, Krosus rises and breathes on him, and
        // he falls. Gul'dan sends Krosus at the leaders of both factions, and that ends the stage.
        void StartTheHighlord()
        {
            // Those who are far from players are not loaded until something has them
            instance->LoadGrid(GuldanTombPosition.GetPositionX(), GuldanTombPosition.GetPositionY());

            SpawnGuldanAndTirion();

            // The Horde's leaders are on their ledge when they are seen next
            _scheduler.CancelGroup(TASK_GROUP_HORDE);
            instance->SpawnGroupDespawn(SPAWN_GROUP_HORDE_BEACH, true);
            instance->SpawnGroupDespawn(SPAWN_GROUP_HORDE_INLAND, true);
            instance->SpawnGroupDespawn(SPAWN_GROUP_HORDE_BLACK_CITY, true);
            instance->SpawnGroupSpawn(SPAWN_GROUP_HORDE_LEADERS, true);
            instance->SpawnGroupSpawn(SPAWN_GROUP_CREVASSE_SCENERY, true);

            // Players who release from here on go to the graveyard at the crevasse
            SetEntranceLocation(WORLD_SAFE_LOC_ALLIANCE_CREVASSE);

            _playersAtTheCityEdge.clear();
            _tirionFound = false;
            instance->LoadGrid(BlackCityRazedPosition.GetPositionX(), BlackCityRazedPosition.GetPositionY());
            instance->DoOnPlayers([](Player* player)
            {
                player->ExitVehicle();
                LookFrom(player, BlackCityRazedPosition);
                player->CastSpell(player, SPELL_STAGE_3_SCENE, true);
            });

            _allianceForcesCharging = false;
            _allianceRallyPoint = RALLY_POINT_NONE;
            _forcesAtTheBridge = false;
            _scheduler.Schedule(ForcesAtTheBridgeDelay, TASK_GROUP_BLACK_CITY_SCENE, [this](TaskContext /*context*/)
            {
                PlaceForcesAtTheBridge();
            });

            _scheduler.Schedule(BlackCitySceneTimeout, TASK_GROUP_BLACK_CITY_SCENE, [this](TaskContext /*context*/)
            {
                // Those who joined the scenario after the cutscene have not left it, and are not taken back for that
                if (!_currentStep || _currentStep->OrderIndex != STAGE_THE_HIGHLORD)
                    return;

                instance->DoOnPlayers([this](Player* player)
                {
                    player->RemoveAurasDueToSpell(SPELL_STAGE_3_SCENE);
                    LeaveBlackCityScene(player);
                });
            });
        }

        // Puts the leaders and those of the forces that still live at the edge of the city, to stay until the bridge
        // is there, which Jaina starts on. They would run back into the city after demons that others there summoned.
        void PlaceForcesAtTheBridge()
        {
            if (_forcesAtTheBridge)
                return;

            _forcesAtTheBridge = true;
            _allianceForcesCharging = false;
            _allianceRallyPoint = RALLY_POINT_NONE;

            PlaceAt(GetCreature(DATA_KING_VARIAN_WRYNN), VarianBridgePosition);
            PlaceAt(GetCreature(DATA_GENN_GREYMANE), GennBridgePosition);
            PlaceAt(GetCreature(DATA_GELBIN_MEKKATORQUE), GelbinBridgePosition);

            PlaceForcesInRows(ForcesBridgePosition, ForcesBridgeSpacing);
            MakeIce(JainaFirstIcePosition, TASK_GROUP_BLACK_CITY_SCENE);
        }

        // Puts the leaders in a row that runs from north to south, with its middle at the given place, and
        // those of the forces that still live in rows to the west of them
        void PlaceForcesBehindTheLeaders(Position const& where)
        {
            static constexpr uint32 Leaders[] = { DATA_KING_VARIAN_WRYNN, DATA_LADY_JAINA_PROUDMOORE, DATA_GENN_GREYMANE, DATA_GELBIN_MEKKATORQUE };
            for (std::size_t i = 0; i < std::size(Leaders); ++i)
            {
                float side = (float(i) - float(std::size(Leaders) - 1) / 2.0f) * GuldanForcesSpacing;
                PlaceAt(GetCreature(Leaders[i]), Position(where.GetPositionX() + side, where.GetPositionY(),
                    where.GetPositionZ(), where.GetOrientation()));
            }

            Position rows(where.GetPositionX(), where.GetPositionY() + GuldanForcesSpacing, where.GetPositionZ(), where.GetOrientation());
            PlaceForcesInRows(rows, GuldanForcesSpacing);
        }

        // Puts those of the forces that still live in rows that run from east to west. The first row's middle is at
        // the given place, and each further one is further north. Those who have stayed on the beach stay there.
        void PlaceForcesInRows(Position const& first, float spacing)
        {
            std::size_t placed = 0;
            for (ObjectGuid const& guid : _allianceForces)
            {
                Creature* fighter = instance->GetCreature(guid);
                if (!fighter || fighter->GetPositionX() < BeachEndX)
                    continue;

                float side = (float(placed % ForcesBridgeRowSize) - float(ForcesBridgeRowSize - 1) / 2.0f) * spacing;
                float back = float(placed / ForcesBridgeRowSize) * spacing;
                if (PlaceAt(fighter, Position(first.GetPositionX() + side, first.GetPositionY() + back,
                    first.GetPositionZ(), first.GetOrientation())))
                    ++placed;
            }
        }

        // Puts a living creature on the ground at a place, to stay. Returns whether it did.
        bool PlaceAt(Creature* creature, Position const& where)
        {
            if (!creature || !creature->IsAlive())
                return false;

            // A creature that is moved to where nothing is loaded is put back where it spawned
            instance->LoadGrid(where.GetPositionX(), where.GetPositionY());

            Position place(where.GetPositionX(), where.GetPositionY(),
                creature->GetMapHeight(where.GetPositionX(), where.GetPositionY(), where.GetPositionZ() + 5.0f), where.GetOrientation());
            creature->CombatStop(true);
            creature->GetMotionMaster()->Clear();
            creature->NearTeleportTo(place);
            creature->SetHomePosition(place);
            return true;
        }

        // The cutscene is over for the player, who is taken to the edge of the city. The first one to get
        // there has Gelbin ask how to get across, and the bridge of ice appear. One who skips the cutscene gets there
        // before the leaders do, who then come at once.
        void LeaveBlackCityScene(Player* player)
        {
            player->RemoveDynObject(SPELL_STAGE_2_FAR_SIGHT);
            if (!_playersAtTheCityEdge.insert(player->GetGUID()).second)
                return;

            player->ExitVehicle();
            player->NearTeleportTo(BlackCityRazedPosition);

            if (_playersAtTheCityEdge.size() > 1)
                return;

            PlaceForcesAtTheBridge();
            TalkLater(GelbinAsksDelay, TASK_GROUP_BLACK_CITY_SCENE, DATA_GELBIN_MEKKATORQUE, SAY_GELBIN_HOW_TO_GET_ACROSS);
            TalkLater(GelbinAsksDelay + 1500ms, TASK_GROUP_BLACK_CITY_SCENE, DATA_LADY_JAINA_PROUDMOORE, SAY_JAINA_IVE_GOT_THIS);
            _scheduler.Schedule(JainaBridgeDelay, TASK_GROUP_BLACK_CITY_SCENE, [this](TaskContext /*context*/)
            {
                EndIceSpell();
                instance->SpawnGroupSpawn(SPAWN_GROUP_BRIDGE_TO_THE_HIGHLORD, true);
            });

            _scheduler.Schedule(ForcesCrossDelay, TASK_GROUP_BLACK_CITY_SCENE, [this](TaskContext /*context*/)
            {
                StopIce();
                _allianceForcesCharging = true;
                _allianceRallyPoint = RALLY_POINT_TIRION;
            });
        }

        // Jaina leaves whatever she is fighting, and fights nothing until the bridge of ice she is to make is there.
        // Returns her if she lives.
        Creature* CallJainaFromFight()
        {
            Creature* jaina = GetCreature(DATA_LADY_JAINA_PROUDMOORE);
            if (!jaina || !jaina->IsAlive())
                return nullptr;

            jaina->SetReactState(REACT_PASSIVE);
            jaina->InterruptNonMeleeSpells(false);
            jaina->CombatStop(true);
            jaina->GetMotionMaster()->Clear();
            return jaina;
        }

        // What Jaina casts as she makes a bridge of ice, until it is there. She does it at the gap, facing it.
        // When she is not there yet she is put there first. The core only moves her in its next update, and what turns
        // her before that would show her to clients where she was.
        void MakeIce(Position const& where, uint32 taskGroup)
        {
            Creature* jaina = CallJainaFromFight();
            if (!jaina)
                return;

            if (jaina->GetExactDist2d(where) > JainaIceTolerance)
            {
                PlaceAt(jaina, where);
                _scheduler.Schedule(JainaPlacedDelay, taskGroup, [this, where, taskGroup](TaskContext /*context*/)
                {
                    MakeIce(where, taskGroup);
                });
                return;
            }

            jaina->SetFacingTo(where.GetOrientation());
            jaina->CastSpell(jaina, SPELL_SUMMON_ICE, true);
        }

        // The bridge forms as she ends the spell
        void EndIceSpell()
        {
            if (Creature* jaina = GetCreature(DATA_LADY_JAINA_PROUDMOORE))
                jaina->RemoveAurasDueToSpell(SPELL_SUMMON_ICE);
        }

        // She fights again
        void StopIce()
        {
            EndIceSpell();
            if (Creature* jaina = GetCreature(DATA_LADY_JAINA_PROUDMOORE))
                jaina->SetReactState(REACT_AGGRESSIVE);
        }

        void UpdateTheHighlord(uint32 diff)
        {
            if (!_tirionFound && IsTimeToCheckPlayers(diff))
            {
                BrokenShoreRallyPoint const& ledge = AllianceRallyPoints[RALLY_POINT_TIRION];
                for (MapReference const& ref : instance->GetPlayers())
                {
                    Player const* player = ref.GetSource();
                    if (!player || player->IsGameMaster() || !player->IsAlive() || player->GetExactDist2d(ledge.X, ledge.Y) > TirionFoundDistance)
                        continue;

                    TirionFound();
                    break;
                }
            }

            UpdateGuldanHoldsTirion(diff);
        }

        void UpdateGuldanHoldsTirion(uint32 diff)
        {
            if (_guldanChannelTimer > diff)
                _guldanChannelTimer -= diff;
            else if (HoldTirion())
                _guldanChannelTimer = GuldanChannelInterval;
        }

        // Gul'dan holds Tirion over the pool until Krosus breathes on him. Returns whether they are there.
        bool HoldTirion()
        {
            Creature* guldan = GetCreature(DATA_GULDAN);
            Creature* tirion = GetCreature(DATA_HIGHLORD_TIRION_FORDRING);
            if (!guldan || !tirion)
                return false;

            if (!_tirionFallen && !tirion->HasAura(SPELL_BAD_BREATH_TIRION))
                guldan->CastSpell(tirion, SPELL_FEL_CHAINS, true);

            return true;
        }

        // What happens on the ledge before the pool, from when a player gets there
        void TirionFound()
        {
            _tirionFound = true;

            StartConversation(CONVERSATION_TIRION);
            _scheduler.Schedule(KrosusEmergeDelay, TASK_GROUP_TIRION, [this](TaskContext /*context*/)
            {
                instance->SpawnGroupSpawn(SPAWN_GROUP_KROSUS, true);
                if (Creature* krosus = GetCreature(DATA_KROSUS))
                    krosus->CastSpell(krosus, SPELL_KROSUS_EMERGE, true);
            });
            TalkLater(GuldanDestroyHimDelay, TASK_GROUP_TIRION, DATA_GULDAN, SAY_GULDAN_DESTROY_HIM);
            _scheduler.Schedule(KrosusBreathDelay, TASK_GROUP_TIRION, [this](TaskContext /*context*/)
            {
                if (Creature* krosus = GetCreature(DATA_KROSUS))
                    krosus->CastSpell(krosus, SPELL_BAD_BREATH_KROSUS, true);
                if (Creature* tirion = GetCreature(DATA_HIGHLORD_TIRION_FORDRING))
                    tirion->CastSpell(tirion, SPELL_BAD_BREATH_TIRION, true);
            });
            TalkLater(TirionLastWordsDelay, TASK_GROUP_TIRION, DATA_HIGHLORD_TIRION_FORDRING, SAY_TIRION_THE_LIGHT_WILL);
            _scheduler.Schedule(TirionFallDelay, TASK_GROUP_TIRION, [this](TaskContext /*context*/)
            {
                DropTirion();
            });
            StartConversationLater(TirionFallsTalkDelay, TASK_GROUP_TIRION, CONVERSATION_TIRION_FALLS);
            _scheduler.Schedule(TirionGoneDelay, TASK_GROUP_TIRION, [this](TaskContext /*context*/)
            {
                instance->SpawnGroupDespawn(SPAWN_GROUP_THE_HIGHLORD, true);
            });
            TalkLater(GuldanDestroyThemDelay, TASK_GROUP_TIRION, DATA_GULDAN, SAY_GULDAN_DESTROY_THEM);
            _scheduler.Schedule(TirionStageEndDelay, TASK_GROUP_TIRION, [this](TaskContext context)
            {
                SendScenarioEvent(GAME_EVENT_TIRION_FOUND);

                // There is nobody to send it for while players are away
                context.Repeat(5s);
            });
        }

        // Gul'dan's channel and Krosus's breath have no end of their own, and end as Tirion falls
        void EndTheHoldOnTirion()
        {
            _tirionFallen = true;

            if (Creature* guldan = GetCreature(DATA_GULDAN))
                guldan->InterruptNonMeleeSpells(true);
            if (Creature* krosus = GetCreature(DATA_KROSUS))
                krosus->RemoveAurasDueToSpell(SPELL_BAD_BREATH_KROSUS);
        }

        // Gul'dan lets go of Tirion, who falls into the pool
        void DropTirion()
        {
            EndTheHoldOnTirion();

            Creature* tirion = GetCreature(DATA_HIGHLORD_TIRION_FORDRING);
            if (!tirion)
                return;

            tirion->RemoveAurasDueToSpell(SPELL_FEL_CHAINS);
            tirion->GetMotionMaster()->MovePoint(0, tirion->GetPositionX(), tirion->GetPositionY(), tirion->GetPositionZ() - TirionFallDistance,
                false, {}, TirionFallSpeed);
        }

        // "Kill Krosus." Needs GAME_EVENT_KROSUS_SLAIN, sent from OnUnitDeath.
        // Krosus speaks and goes to the Alliance's ledge, and Gul'dan walks up to the tomb. The rest is Krosus's own
        // script's.
        void StartKrosus()
        {
            // What is left of the stage before, which takes a GM skipping it
            _scheduler.CancelGroup(TASK_GROUP_TIRION);
            instance->SpawnGroupDespawn(SPAWN_GROUP_THE_HIGHLORD, true);
            instance->SpawnGroupSpawn(SPAWN_GROUP_KROSUS, true);
            EndTheHoldOnTirion();

            TalkLater(200ms, TASK_GROUP_TIRION, DATA_KROSUS, SAY_KROSUS_YOU_WILL_KNOW_FEAR);
            _scheduler.Schedule(GuldanLeavesDelay, TASK_GROUP_TIRION, [this](TaskContext /*context*/)
            {
                if (Creature* guldan = GetCreature(DATA_GULDAN))
                {
                    guldan->setActive(true);
                    guldan->GetMotionMaster()->MovePath(PATH_GULDAN, false);
                }
            });
            _scheduler.Schedule(KrosusWalkDelay, TASK_GROUP_TIRION, [this](TaskContext context)
            {
                // He is not there while nobody is near enough for the map to have him
                Creature* krosus = GetCreature(DATA_KROSUS);
                if (!krosus)
                {
                    context.Repeat(1s);
                    return;
                }

                if (krosus->IsAlive())
                    krosus->AI()->DoAction(ACTION_KROSUS_ADVANCE);
            });
        }

        // "Stop Gul'dan from summoning the Legion." Needs GAME_EVENT_GULDAN_CONFRONTED, which is sent when
        // Gul'dan has said his last. It is the last stage of the scenario.
        // Varian and Sylvanas talk across the pool, and the Horde leaves for the ridge. Jaina makes a bridge of ice
        // from the ledge where Krosus was fought to the slope below the height that Gul'dan stands on; the Alliance
        // crosses it and gathers before him, and Varian and he have their words. Thrall makes a bridge of earth for the
        // Horde at the same time. Gul'dan brings two rows of demons
        // before him, which are fought one after the other, and then the Legion, which is not.
        // TODO: what the Horde does on the ridge.
        void StartStopGuldan()
        {
            // Gul'dan is on his way here from the pool unless something held him up
            instance->LoadGrid(GuldanTombPosition.GetPositionX(), GuldanTombPosition.GetPositionY());
            instance->LoadGrid(GuldanPoolPosition.GetPositionX(), GuldanPoolPosition.GetPositionY());
            instance->SpawnGroupSpawn(SPAWN_GROUP_STOP_GULDAN, true);
            if (Creature* guldan = GetCreature(DATA_GULDAN))
                if (guldan->GetExactDist2d(GuldanTombPosition) > GuldanTombDistance)
                    PlaceAt(guldan, GuldanTombPosition);

            // Players who release from here on go to the graveyard before the tomb
            SetEntranceLocation(WORLD_SAFE_LOC_ALLIANCE_TOMB);

            _guldanConfronted = false;
            _varianConfrontWait = 0;
            _guldanFight = GULDAN_FIGHT_NONE;

            StartConversation(CONVERSATION_KROSUS_SLAIN);
            _scheduler.Schedule(HordeLeavesDelay, TASK_GROUP_STOP_GULDAN, [this](TaskContext /*context*/)
            {
                HordeLeaves();
            });
            _scheduler.Schedule(JainaToSecondIceDelay, TASK_GROUP_STOP_GULDAN, [this](TaskContext /*context*/)
            {
                _allianceRallyPoint = RALLY_POINT_NONE;
                if (Creature* jaina = CallJainaFromFight())
                {
                    jaina->SetWalk(false);
                    jaina->GetMotionMaster()->MovePoint(0, JainaSecondIcePosition);
                }
            });
            _scheduler.Schedule(JainaSecondIceDelay, TASK_GROUP_STOP_GULDAN, [this](TaskContext /*context*/)
            {
                MakeIce(JainaSecondIcePosition, TASK_GROUP_STOP_GULDAN);
            });
            _scheduler.Schedule(ThrallToEarthDelay, TASK_GROUP_STOP_GULDAN, [this](TaskContext /*context*/)
            {
                if (Creature* thrall = GetCreature(DATA_THRALL))
                {
                    thrall->SetEmoteState(EMOTE_ONESHOT_NONE);
                    thrall->SetWalk(false);
                    thrall->GetMotionMaster()->MovePoint(0, ThrallEarthPosition, true, ThrallEarthPosition.GetOrientation(), ThrallToEarthSpeed);
                }
            });
            _scheduler.Schedule(ThrallEarthDelay, TASK_GROUP_STOP_GULDAN, [this](TaskContext /*context*/)
            {
                if (Creature* thrall = GetCreature(DATA_THRALL))
                    thrall->CastSpell(thrall, SPELL_SUMMON_EARTH, true);
            });
            _scheduler.Schedule(SecondBridgeDelay, TASK_GROUP_STOP_GULDAN, [this](TaskContext /*context*/)
            {
                EndIceSpell();
                if (Creature* thrall = GetCreature(DATA_THRALL))
                    thrall->RemoveAurasDueToSpell(SPELL_SUMMON_EARTH);
                instance->SpawnGroupSpawn(SPAWN_GROUP_BRIDGE_TO_GULDAN, true);
            });
            _scheduler.Schedule(ThrallBackDelay, TASK_GROUP_STOP_GULDAN, [this](TaskContext /*context*/)
            {
                if (Creature* thrall = GetCreature(DATA_THRALL))
                    thrall->GetMotionMaster()->MovePoint(0, thrall->GetHomePosition());
            });
            _scheduler.Schedule(SecondCrossDelay, TASK_GROUP_STOP_GULDAN, [this](TaskContext /*context*/)
            {
                StopIce();
                _allianceForcesCharging = true;
                _allianceRallyPoint = RALLY_POINT_GULDAN;
            });
            _scheduler.Schedule(SecondCrossDelay + 1s, TASK_GROUP_STOP_GULDAN, [this](TaskContext context)
            {
                BrokenShoreRallyPoint const& end = GuldanBridgeWay[std::size(GuldanBridgeWay) - 1];
                Creature const* varian = GetCreature(DATA_KING_VARIAN_WRYNN);
                if (varian && varian->GetExactDist2d(end.X, end.Y) <= VarianAtTheChasmDistance)
                    StartConversation(CONVERSATION_ACROSS_THE_CHASM);
                else if (!_guldanConfronted)
                    context.Repeat(1s);
            });
        }

        // The Horde's leaders and those with them run from their ledge over Thrall's bridge of earth and up to the ridge,
        // where they stay
        void HordeLeaves()
        {
            Creature* sylvanas = GetCreature(DATA_LADY_SYLVANAS_WINDRUNNER);
            if (!sylvanas)
                return;

            for (auto const& [spawnId, creature] : instance->GetCreatureBySpawnIdStore())
            {
                CreatureData const* data = creature->GetCreatureData();
                if (!data || data->spawnGroupData->groupId != SPAWN_GROUP_HORDE_LEADERS || creature->HasUnitFlag2(UNIT_FLAG2_FEIGN_DEATH)
                    || creature->GetExactDist2d(sylvanas) > HordeForcesDistance)
                    continue;

                Milliseconds const setOffDelay = creature->GetEntry() == NPC_THRALL ? ThrallLeavesDelay : randtime(0ms, HordeSetOffSpread);
                _scheduler.Schedule(setOffDelay, [this, guid = creature->GetGUID()](TaskContext /*context*/)
                {
                    Creature* creature = instance->GetCreature(guid);
                    if (!creature)
                        return;

                    creature->setActive(true);
                    creature->SetEmoteState(EMOTE_ONESHOT_NONE);
                    creature->SetWalk(false);
                    creature->GetMotionMaster()->MovePath(PATH_HORDE, false);
                });
            }
        }

        void UpdateStopGuldan(uint32 diff)
        {
            if (!IsTimeToCheckPlayers(diff))
                return;

            BrokenShoreRallyPoint const& gather = AllianceRallyPoints[RALLY_POINT_GULDAN];

            bool playerHasCome = false;
            for (MapReference const& ref : instance->GetPlayers())
            {
                Player* player = ref.GetSource();
                if (!player || player->IsGameMaster() || !player->IsAlive())
                    continue;

                // Nobody gets to Gul'dan or the portal
                if (player->GetExactDist2d(GazeOfSargerasPosition) <= GazeOfSargerasDistance)
                {
                    player->CastSpell(player, SPELL_GAZE_OF_SARGERAS, true);
                    if (!player->IsAlive())
                        SendBossEmote(player, BROADCAST_TEXT_STAGGERING_PRESENCE);
                }
                else if (player->GetExactDist2d(gather.X, gather.Y) <= GuldanConfrontDistance)
                    playerHasCome = true;
            }

            UpdateGuldanFight();

            if (!playerHasCome || _guldanConfronted || _allianceRallyPoint != RALLY_POINT_GULDAN)
                return;

            Creature* varian = GetCreature(DATA_KING_VARIAN_WRYNN);
            if (varian && varian->IsAlive() && varian->GetExactDist2d(gather.X, gather.Y) > VarianConfrontDistance)
            {
                if (++_varianConfrontWait < VarianConfrontWait)
                    return;

                PlaceForcesBehindTheLeaders(Position(gather.X, gather.Y, gather.Z, GuldanGatherOrientation));
            }

            ConfrontGuldan();
        }

        // Varian and Gul'dan have their words. Gul'dan brings two rows of demons before him, Varian has his
        // forces charge, and the first row comes at them.
        void ConfrontGuldan()
        {
            _guldanConfronted = true;

            Creature* guldan = GetCreature(DATA_GULDAN);
            Creature* varian = GetCreature(DATA_KING_VARIAN_WRYNN);
            if (guldan && varian)
                varian->SetFacingToObject(guldan);

            TalkLater(0s, TASK_GROUP_STOP_GULDAN, DATA_KING_VARIAN_WRYNN, SAY_VARIAN_NOWHERE_TO_RUN);
            TalkLater(GuldanAnswersDelay, TASK_GROUP_STOP_GULDAN, DATA_GULDAN, SAY_GULDAN_WITNESS_THE_MIGHT);
            SummonGuldansDemonsLater(GuldanFirstRowDelay, SUMMON_GROUP_FIRST_ROW, &_guldanFirstRow);
            TalkLater(VarianHoldSteadyDelay, TASK_GROUP_STOP_GULDAN, DATA_KING_VARIAN_WRYNN, SAY_VARIAN_HOLD_STEADY);
            SummonGuldansDemonsLater(GuldanSecondRowDelay, SUMMON_GROUP_SECOND_ROW, &_guldanSecondRow);
            _scheduler.Schedule(GuldanFirstChargeDelay, TASK_GROUP_STOP_GULDAN, [this](TaskContext /*context*/)
            {
                SendGuldansDemons(_guldanFirstRow);
                _guldanFight = GULDAN_FIGHT_FIRST_ROW;
                _guldanFightTime = 0;
            });
        }

        // Gul'dan brings a group of demons before him. Nothing can fight them, and they fight nothing, until they
        // are sent. Gul'dan starts on the spell he does it with, which takes him three seconds, before that.
        void SummonGuldansDemonsLater(Milliseconds delay, BrokenShoreSummonGroups group, GuidVector* guids)
        {
            _scheduler.Schedule(delay - 1s, TASK_GROUP_STOP_GULDAN, [this](TaskContext /*context*/)
            {
                Creature* guldan = GetCreature(DATA_GULDAN);
                if (guldan && !guldan->HasUnitState(UNIT_STATE_CASTING))
                    guldan->CastSpell(GuldanSummonPosition, SPELL_SUMMONING_VISUAL, false);
            });
            _scheduler.Schedule(delay, TASK_GROUP_STOP_GULDAN, [this, group, guids](TaskContext /*context*/)
            {
                std::list<TempSummon*> demons;
                instance->SummonCreatureGroup(uint8(group), &demons);
                for (TempSummon* demon : demons)
                {
                    demon->SetImmuneToAll(true);
                    demon->SetReactState(REACT_PASSIVE);
                    demon->CastSpell(demon, SPELL_PORTAL_SPAWNED_DEMON_VISUAL, true);
                    guids->push_back(demon->GetGUID());
                }
            });
        }

        // Demons of Gul'dan's come at the Alliance and fight whom they meet
        void SendGuldansDemons(GuidVector const& guids)
        {
            for (ObjectGuid const& guid : guids)
            {
                Creature* demon = instance->GetCreature(guid);
                if (!demon || !demon->IsAlive())
                    continue;

                demon->SetImmuneToAll(false);
                demon->SetReactState(REACT_AGGRESSIVE);
                demon->SetWalk(false);
                demon->SetHomePosition(GuldanRowDestination);
                demon->GetMotionMaster()->MovePoint(0, GuldanRowDestination);
            }
        }

        // The demons of a row that is fought who have nobody to fight, and are not on their way to it, go for the nearest
        // of the Alliance
        void FindFightsForGuldansDemons(GuidVector const& guids)
        {
            for (ObjectGuid const& guid : guids)
            {
                Creature* demon = instance->GetCreature(guid);
                if (!demon || !demon->IsAlive() || demon->GetVictim() || demon->GetMotionMaster()->GetCurrentMovementGeneratorType() == POINT_MOTION_TYPE)
                    continue;

                if (Unit* enemy = demon->SelectNearestTarget(GuldanDemonFightDistance))
                    demon->AI()->AttackStart(enemy);
            }
        }

        bool HaveAllFallen(GuidVector const& guids) const
        {
            for (ObjectGuid const& guid : guids)
                if (Creature const* demon = instance->GetCreature(guid))
                    if (demon->IsAlive())
                        return false;

            return true;
        }

        // Called every second. When the row that is fought has fallen, what follows it starts.
        void UpdateGuldanFight()
        {
            if (_guldanFight == GULDAN_FIGHT_NONE)
                return;

            GuidVector const& row = _guldanFight == GULDAN_FIGHT_FIRST_ROW ? _guldanFirstRow : _guldanSecondRow;
            FindFightsForGuldansDemons(row);

            ++_guldanFightTime;
            if (_guldanFightTime < GuldanRowMinTime || (_guldanFightTime < GuldanRowTimeout && !HaveAllFallen(row)))
                return;

            if (_guldanFight == GULDAN_FIGHT_FIRST_ROW)
                FirstRowFallen();
            else
                SecondRowFallen();
        }

        // Varian, Sylvanas and Gul'dan have more words, the Legion appears behind the second row, that row comes at
        // the Alliance, and Command Ships come to its help from behind the tomb
        void FirstRowFallen()
        {
            _guldanFight = GULDAN_FIGHT_NONE;

            StartConversation(CONVERSATION_FIRST_ROW_FALLEN);
            SummonGuldansDemonsLater(GuldanLegionDelay, SUMMON_GROUP_LEGION, &_guldansLegion);
            _scheduler.Schedule(GuldanSecondChargeDelay, TASK_GROUP_STOP_GULDAN, [this](TaskContext /*context*/)
            {
                SendGuldansDemons(_guldanSecondRow);
                _guldanFight = GULDAN_FIGHT_SECOND_ROW;
                _guldanFightTime = 0;
            });
            _scheduler.Schedule(CommandShipsDelay, TASK_GROUP_STOP_GULDAN, [this](TaskContext /*context*/)
            {
                for (Position const& position : FinaleShipPositions)
                {
                    instance->LoadGrid(position.GetPositionX(), position.GetPositionY());
                    if (TempSummon* ship = instance->SummonCreature(NPC_COMMAND_SHIP, position))
                    {
                        ship->setActive(true);
                        ship->CastSpell(ship, SPELL_FINALE_SHIP_VFX, true);
                        _finaleShips.push_back(ship->GetGUID());
                    }
                }
            });
            for (Milliseconds delay : { CommandShipsFireDelay, CommandShipsFireAgainDelay })
            {
                _scheduler.Schedule(delay, TASK_GROUP_STOP_GULDAN, [this](TaskContext /*context*/)
                {
                    for (ObjectGuid const& guid : _finaleShips)
                        if (Creature* ship = instance->GetCreature(guid))
                            ship->CastSpell(ship, SPELL_LASER_FROM_SPACE, false);
                });
            }
        }

        // Varian speaks once more, and the lords of the Legion appear in four groups. Three of them speak in turn,
        // and then Gul'dan, the Legion charges, and that ends the stage and the scenario.
        void SecondRowFallen()
        {
            _guldanFight = GULDAN_FIGHT_NONE;

            TalkLater(0s, TASK_GROUP_STOP_GULDAN, DATA_KING_VARIAN_WRYNN, SAY_VARIAN_CUT_YOU_DOWN);
            SummonGuldansDemonsLater(5500ms, SUMMON_GROUP_LORDS_1, &_guldansLords);
            LegionLordTalksLater(8100ms, NPC_LORD_JARAXXUS);
            SummonGuldansDemonsLater(11600ms, SUMMON_GROUP_LORDS_2, &_guldansLords);
            LegionLordTalksLater(14200ms, NPC_BRUTALLUS);
            SummonGuldansDemonsLater(17700ms, SUMMON_GROUP_LORDS_3, &_guldansLords);
            LegionLordTalksLater(20300ms, NPC_TICHONDRIUS_THE_DARKENER);
            SummonGuldansDemonsLater(23400ms, SUMMON_GROUP_LORDS_4, &_guldansLords);
            TalkLater(24s, TASK_GROUP_STOP_GULDAN, DATA_GULDAN, SAY_GULDAN_DO_YOU_SEE_NOW);
            TalkLater(36100ms, TASK_GROUP_STOP_GULDAN, DATA_GULDAN, SAY_GULDAN_NOW_YOU_WILL_FALL);
            _scheduler.Schedule(GuldanLegionChargeDelay, TASK_GROUP_STOP_GULDAN, [this](TaskContext /*context*/)
            {
                SendGuldansDemons(_guldansLegion);
            });
            _scheduler.Schedule(42s, TASK_GROUP_STOP_GULDAN, [this](TaskContext context)
            {
                SendScenarioEvent(GAME_EVENT_GULDAN_CONFRONTED);

                // There is nobody to send it for while players are away
                context.Repeat(5s);
            });
        }

        void LegionLordTalksLater(Milliseconds delay, uint32 entry)
        {
            _scheduler.Schedule(delay, TASK_GROUP_STOP_GULDAN, [this, entry](TaskContext /*context*/)
            {
                for (ObjectGuid const& guid : _guldansLords)
                {
                    Creature* lord = instance->GetCreature(guid);
                    if (lord && lord->GetEntry() == entry)
                        lord->AI()->Talk(SAY_LEGION_LORD_RETURNS);
                }
            });
        }

        // The scenario ends for each player as Blizzard's spell for it has it end: with the credit for the
        // quest and the cinematic of Varian's fall, which can be skipped. When the cinematic is over for a
        // player, they are taken to the gunship (player_broken_shore_finale). The spell does nothing for the
        // dead, so they are raised first.
        void CompleteScenario()
        {
            _scenarioCompleted = true;

            instance->DoOnPlayers([](Player* player)
            {
                if (!player->IsAlive())
                {
                    player->ResurrectPlayer(1.0f);
                    player->SpawnCorpseBones();
                }

                player->CastSpell(player, SPELL_BROKEN_SHORE_COMPLETE, true);
            });
        }

        // A player who comes back when the scenario has ended, as one does who left the game during the
        // cinematic, is taken to the gunship as well
        void OnPlayerEnter(Player* player) override
        {
            // One who comes by another way than the ship has nothing to do with it, and one who gets there after the
            // others have landed lands at once
            if (!player->GetTransport())
            {
                if (!player->HasAura(SPELL_LANDED_PHASE_UPDATE))
                    player->CastSpell(player, SPELL_LANDED_PHASE_UPDATE, true);
                PhasingHandler::OnConditionChange(player);
                SpawnTheBeach();

                // One who left the game during the cutscene of the landing is in the water where the ship was
                if (_shipLanded && player->GetPositionX() < LandingPosition.GetPositionX() - LandedDistance)
                {
                    _scheduler.Schedule(SeaReturnDelay, [this, guid = player->GetGUID()](TaskContext /*context*/)
                    {
                        if (Player* returned = ObjectAccessor::GetPlayer(instance, guid))
                            returned->CastSpell(returned, SPELL_STAGE_1_PORT, true);
                    });
                }
            }
            else if (_shipLanded)
                LandOnTheBeach(player);

            if (!_scenarioCompleted)
                return;

            _scheduler.Schedule(GunshipReturnDelay, [this, guid = player->GetGUID()](TaskContext /*context*/)
            {
                if (Player* returned = ObjectAccessor::GetPlayer(instance, guid))
                    TakeToTheGunship(returned);
            });
        }

    private:
        ScenarioStepEntry const* _currentStep;
        uint32 _checkTimer;
        TaskScheduler _scheduler;
        uint8 _spiresDestroyed;
        uint8 _hordeSpiresFalling = 0;
        uint8 _hordeBeachFront = HORDE_FRONT_NONE;
        uint8 _hordeInlandFront = HORDE_FRONT_NONE;
        uint8 _allianceRallyPoint;
        uint32 _blackCityPoints;
        GuidVector _conversations;
        Milliseconds _conversationTime = 0ms;
        bool _allianceForcesCharging;
        bool _commanderArrived;
        bool _worgenForm = false;
        bool _varianCanBeFound;
        bool _shipLanded;
        bool _beachSpawned = false;
        bool _deckHandIsThere;
        GuidUnorderedSet _playersOnTheHilltop;
        GuidUnorderedSet _playersAtTheCityEdge;
        bool _forcesAtTheBridge = false;
        uint32 _guldanChannelTimer = 0;
        bool _guldanConfronted = false;
        uint32 _varianConfrontWait = 0;
        GuldanFight _guldanFight = GULDAN_FIGHT_NONE;
        uint32 _guldanFightTime = 0;
        GuidVector _guldanFirstRow;
        GuidVector _guldanSecondRow;
        GuidVector _guldansLegion;
        GuidVector _guldansLords;
        GuidVector _finaleShips;
        bool _scenarioCompleted = false;
        GuidVector _allianceForces;
        ObjectGuid _painbringer;
        bool _painbringerSlain;
        bool _varianFound;
        bool _findVarianScenePlayed = false;
        bool _tirionFound = false;
        bool _tirionFallen = false;
        GuidVector _spireGUIDs;
        std::unordered_set<ObjectGuid::LowType> _fallenSpires;
    };

    InstanceScript* GetInstanceScript(InstanceMap* map) const override
    {
        return new instance_broken_shore_scenario_InstanceMapScript(map);
    }
};

// 108920 - Captain Angelica
struct npc_captain_angelica_broken_shore : public ScriptedAI
{
    npc_captain_angelica_broken_shore(Creature* creature) : ScriptedAI(creature) { }

    // Her gossip menu has a single option, shown while the quest is in the log
    bool OnGossipSelect(Player* player, uint32 /*menuId*/, uint32 /*gossipListId*/) override
    {
        CloseGossipMenuFor(player);
        if (player->GetQuestStatus(QUEST_THE_BATTLE_FOR_BROKEN_SHORE) != QUEST_STATUS_INCOMPLETE)
            return true;

        // Players see the ship leave and are then on it at sea (scene_broken_shore_leave_stormwind). The ships that
        // lie in the harbor are not there meanwhile, as the cutscene has its own, which sail where they lie.
        player->RemoveAurasDueToSpell(SPELL_LEAVE_FOR_BROKEN_SHORE_SCENE);
        player->CastSpell(player, SPELL_LEAVE_FOR_BROKEN_SHORE_SCENE, true);
        PhasingHandler::OnConditionChange(player);
        return true;
    }
};

// 101084 - Captain Angelica, 101086 - First Mate Tidesong
// On the ship, where the scenario tells them what to do. On the beach they put out fires instead.
struct npc_broken_shore_ship_crew : public NullCreatureAI
{
    npc_broken_shore_ship_crew(Creature* creature) : NullCreatureAI(creature) { }
};

// 91704, 110618 - Anchoring Crystal
// Rides round the Spire of Woe or the Legion's cannon that it holds, and does nothing else
struct npc_broken_shore_anchoring_crystal : public NullCreatureAI
{
    npc_broken_shore_anchoring_crystal(Creature* creature) : NullCreatureAI(creature) { }
};

// 109494 - Anchor Vehicle
// Stands unseen in the middle of a Spire of Woe or a cannon of the Legion's, turns, and has the Anchoring Crystals as
// passengers. The runes around the spire are its aura, which is gone with the last crystal.
struct npc_broken_shore_anchor_vehicle : public NullCreatureAI
{
    npc_broken_shore_anchor_vehicle(Creature* creature) : NullCreatureAI(creature) { }

    void JustAppeared() override
    {
        DoCastSelf(SPELL_SPIRE_VISUAL);

        // The crystals may appear after it
        _scheduler.Schedule(0s, [this](TaskContext context)
        {
            if (!TakeCrystals())
                context.Repeat(500ms);
        });
    }

    void PassengerBoarded(Unit* /*passenger*/, int8 /*seatId*/, bool apply) override
    {
        if (apply || !me->GetVehicleKit())
            return;

        for (uint8 seat = 0; seat < AnchorVehicleSeats; ++seat)
            if (Unit* crystal = me->GetVehicleKit()->GetPassenger(seat); crystal && crystal->IsAlive())
                return;

        me->RemoveAurasDueToSpell(SPELL_SPIRE_VISUAL);
    }

    void UpdateAI(uint32 diff) override
    {
        _scheduler.Update(diff);

        if (me->GetMotionMaster()->GetCurrentMovementGeneratorType() == EFFECT_MOTION_TYPE)
            return;

        me->GetMotionMaster()->Add(new GenericMovementGenerator([this](Movement::MoveSplineInit& init) { InitCircle(init); },
            EFFECT_MOTION_TYPE, 0, { .Duration = AnchorVehicleTurningTime }));
    }

private:
    // As smooth as on retail. MotionMaster::MoveCirclePath goes straight from point to point, and a vehicle that does turns
    // in jerks, which are yards for its passengers.
    void InitCircle(Movement::MoveSplineInit& init) const
    {
        // It is on the circle, and looks along it
        Position const& start = me->GetHomePosition();
        float angle = start.GetOrientation() - float(M_PI_2);
        float centreX = start.GetPositionX() - AnchorVehicleRadius * std::cos(angle);
        float centreY = start.GetPositionY() - AnchorVehicleRadius * std::sin(angle);

        init.Path().emplace_back(start.GetPositionX(), start.GetPositionY(), start.GetPositionZ());
        for (uint8 i = 0; i < AnchorVehicleSteps; ++i)
        {
            angle += 2.0f * float(M_PI) / AnchorVehicleSteps;
            init.Path().emplace_back(centreX + AnchorVehicleRadius * std::cos(angle), centreY + AnchorVehicleRadius * std::sin(angle), start.GetPositionZ());
        }

        // On retail the path has the steering flags as well. With them a 7.3.5 client has the vehicle stutter or not turn at all.
        init.SetFly();
        init.SetSmooth();
        init.SetCyclic();
        init.SetUncompressed();

        // The first lap goes on to the second point, and every lap after it takes as long as the first
        bool fast = std::ranges::find(FastAnchorVehicleSpawns, me->GetSpawnId()) != FastAnchorVehicleSpawns.end();
        float length = 2.0f * float(M_PI) * AnchorVehicleRadius * (AnchorVehicleSteps + 1) / AnchorVehicleSteps;
        init.SetVelocity(length / (fast ? AnchorVehicleFastLapTime : AnchorVehicleLapTime));
    }

    // Returns whether every seat is taken
    bool TakeCrystals()
    {
        for (uint32 entry : { NPC_ANCHORING_CRYSTAL, NPC_ANCHORING_CRYSTAL_CITY })
        {
            std::vector<Creature*> crystals;
            me->GetCreatureListWithEntryInGrid(crystals, entry, SpireCrystalDistance);
            for (Creature* crystal : crystals)
            {
                if (_seatsTaken >= AnchorVehicleSeats)
                    return true;

                if (!crystal->IsAlive() || crystal->GetVehicle() || !_crystals.insert(crystal->GetGUID()).second)
                    continue;

                crystal->CastSpell(me, SPELL_RIDE_ANCHOR_VEHICLE, CastSpellExtraArgs(TRIGGERED_FULL_MASK)
                    .AddSpellMod(SPELLVALUE_BASE_POINT0, ++_seatsTaken));
            }
        }

        return _seatsTaken >= AnchorVehicleSeats;
    }

    TaskScheduler _scheduler;
    GuidSet _crystals;
    uint8 _seatsTaken = 0;
};

// 114863 - Spire of Woe
// The creature at the top of a Spire of Woe, which itself is a gameobject. It fires the spire's beam at a
// target of its own on the ground, which wanders about before the spire. A retail sniff (12.1.7.71586) has it so.
struct npc_broken_shore_spire_of_woe : public NullCreatureAI
{
    npc_broken_shore_spire_of_woe(Creature* creature) : NullCreatureAI(creature) { }

    void JustAppeared() override
    {
        me->SetDisableGravity(true);

        _scheduler.Schedule(1s, SpireBeamPeriodMax, [this](TaskContext context)
        {
            if (Creature* target = GetBeamTarget())
                DoCast(target, SPELL_FELSOUL_INFERNO);

            context.Repeat(SpireBeamPeriodMin, SpireBeamPeriodMax);
        });

        // A spire that has fallen fires no more
        _scheduler.Schedule(500ms, [this](TaskContext context)
        {
            GameObject const* spire = me->FindNearestGameObject(GO_SPIRE_OF_WOE, SpireTopDistance);
            if (!spire || spire->GetGoState() == GO_STATE_READY)
            {
                context.Repeat();
                return;
            }

            me->InterruptNonMeleeSpells(true);
            if (Creature* target = GetBeamTarget())
                target->DespawnOrUnsummon();

            me->DespawnOrUnsummon();
        });
    }

    void UpdateAI(uint32 diff) override
    {
        _scheduler.Update(diff);
    }

private:
    Creature* GetBeamTarget() const
    {
        return me->GetMap()->GetCreatureBySpawnId(me->GetSpawnId() + SpireBeamTargetSpawnOffset);
    }

    TaskScheduler _scheduler;
};

// 183623 - Felsoul Inferno
// The spell takes everything around the end of the beam. Whom Blizzard has it take is not known; here it is
// players.
class spell_broken_shore_felsoul_inferno : public SpellScript
{
    void FilterTargets(std::list<WorldObject*>& targets)
    {
        targets.remove_if([](WorldObject const* target) { return !target->IsPlayer(); });
    }

    void Register() override
    {
        OnObjectAreaTargetSelect += SpellObjectAreaTargetSelectFn(spell_broken_shore_felsoul_inferno::FilterTargets, EFFECT_0, TARGET_UNIT_DEST_AREA_ENTRY);
    }
};

// 182643 - Cannonball
// What the Alliance's cannons on the beach do where they hit, which is meant for demons
class spell_broken_shore_cannonball : public SpellScript
{
    void FilterTargets(std::list<WorldObject*>& targets)
    {
        targets.remove_if([](WorldObject const* target)
        {
            switch (target->GetEntry())
            {
                case NPC_FELSTALKER_DREADHOUND:
                case NPC_FELGUARD_LEGIONNAIRE_1:
                case NPC_FELGUARD_LEGIONNAIRE_2:
                case NPC_FELGUARD_LEGIONNAIRE_3:
                    return !target->IsCreature();
                default:
                    return true;
            }
        });
    }

    void Register() override
    {
        OnObjectAreaTargetSelect += SpellObjectAreaTargetSelectFn(spell_broken_shore_cannonball::FilterTargets, EFFECT_ALL, TARGET_UNIT_DEST_AREA_ENTRY);
    }
};

// What a player is told who gains it
static constexpr uint32 BROADCAST_TEXT_GAIN_FOR_THE_ALLIANCE = 115911;

// 185265 - For the Alliance!
class spell_broken_shore_for_the_alliance : public SpellScript
{
    bool Validate(SpellInfo const* /*spellInfo*/) override
    {
        return sBroadcastTextStore.HasRecord(BROADCAST_TEXT_GAIN_FOR_THE_ALLIANCE);
    }

    void Tell()
    {
        if (Player* player = GetHitPlayer())
            GetCaster()->Whisper(BROADCAST_TEXT_GAIN_FOR_THE_ALLIANCE, player, true);
    }

    void Register() override
    {
        AfterHit += SpellHitFn(spell_broken_shore_for_the_alliance::Tell);
    }
};

// 92074 - Alliance Priest
// 112879 - Horde Priest
// and the dead. They are for show: the priests stand and channel where they do not fight.
struct npc_broken_shore_scenery : public NullCreatureAI
{
    npc_broken_shore_scenery(Creature* creature) : NullCreatureAI(creature) { }

    void JustAppeared() override
    {
        if (me->GetEntry() == NPC_ALLIANCE_PRIEST || me->GetEntry() == NPC_HORDE_PRIEST)
            DoCastSelf(SPELL_HOLY_CHANNELING);
    }
};

// 90525 - Eredar Chaos Guard
// Stands at a Shielded Anchor and channels "Chaos Shield" on it, which nothing harms meanwhile. Once it is
// in combat it drops the channel and fights, and takes the channel up again if it gets out of combat.
struct npc_broken_shore_eredar_chaos_guard : public ScriptedAI
{
    npc_broken_shore_eredar_chaos_guard(Creature* creature) : ScriptedAI(creature), _shieldTimer(0) { }

    void JustEngagedWith(Unit* /*who*/) override
    {
        me->InterruptNonMeleeSpells(false);
    }

    void UpdateAI(uint32 diff) override
    {
        if (UpdateVictim())
        {
            DoSpellAttackIfReady(SPELL_CHAOS_BOLT);
            return;
        }

        if (_shieldTimer > diff)
            _shieldTimer -= diff;
        else
        {
            _shieldTimer = 1 * IN_MILLISECONDS;
            ShieldAnchor();
        }
    }

private:
    void ShieldAnchor()
    {
        if (me->HasUnitState(UNIT_STATE_CASTING))
            return;

        Creature* anchor = me->FindNearestCreature(NPC_SHIELDED_ANCHOR, ChaosGuardAnchorDistance);
        if (anchor && !anchor->HasAura(SPELL_CHAOS_SHIELD))
            DoCast(anchor, SPELL_CHAOS_SHIELD);
    }

    uint32 _shieldTimer;
};

// 101103 - Command Ship
// The one that is spawned fires the Hellfire Cannons at the way to Varian. Those at the end are summoned.
struct npc_broken_shore_command_ship : public NullCreatureAI
{
    npc_broken_shore_command_ship(Creature* creature) : NullCreatureAI(creature) { }

    void JustAppeared() override
    {
        me->SetDisableGravity(true);
        if (me->IsSummon())
            return;

        me->setActive(true);
        DoCastSelf(SPELL_FINALE_SHIP_VFX, true);
        DoCastSelf(SPELL_HELLFIRE_CANNONS_PERIODIC_1, true);
        DoCastSelf(SPELL_HELLFIRE_CANNONS_PERIODIC_2, true);
        DoCastSelf(SPELL_HELLFIRE_CANNONS_PERIODIC_3, true);
    }
};

// 55091 - General Purpose Bunny JMF (Look 2 - Flying, Infinite AOI)
// Where a cannon of the Legion's in the Black City fires from, at the fleet, while its Anchoring Crystals hold it. Those on the
// Horde's side have none here and fire for as long as they stand.
struct npc_broken_shore_siege_cannon : public NullCreatureAI
{
    npc_broken_shore_siege_cannon(Creature* creature) : NullCreatureAI(creature) { }

    void JustAppeared() override
    {
        _scheduler.Schedule(SiegeCannonFirstMin, SiegeCannonPeriodMax, [this](TaskContext context)
        {
            if (IsOnTheHordesSide(me))
            {
                GameObject const* cannon = me->FindNearestGameObject(GO_LEGION_SIEGE_CANNON, SpireCrystalDistance);
                if (!cannon || cannon->GetGoState() != GO_STATE_READY)
                    return;

                me->CastSpell(SiegeCannonTargetHorde, SPELL_SIEGE_CANNON_HORDE, true);
            }
            else if (me->FindNearestCreature(NPC_ANCHORING_CRYSTAL_CITY, SpireCrystalDistance))
                me->CastSpell(SiegeCannonTarget, SPELL_SIEGE_CANNON, true);
            else
                return;

            context.Repeat(SiegeCannonPeriodMin, SiegeCannonPeriodMax);
        });
    }

    void UpdateAI(uint32 diff) override
    {
        _scheduler.Update(diff);
    }

private:
    TaskScheduler _scheduler;
};

// 185595 - Gateway Destruction Visual
// It would throw back and kill whatever its conditions let through. Whom that is on retail is not known; here it
// is for show.
class spell_broken_shore_gateway_destruction : public SpellScript
{
    void FilterTargets(std::list<WorldObject*>& targets)
    {
        targets.clear();
    }

    void Register() override
    {
        OnObjectAreaTargetSelect += SpellObjectAreaTargetSelectFn(spell_broken_shore_gateway_destruction::FilterTargets, EFFECT_1, TARGET_UNIT_SRC_AREA_ENTRY);
        OnObjectAreaTargetSelect += SpellObjectAreaTargetSelectFn(spell_broken_shore_gateway_destruction::FilterTargets, EFFECT_2, TARGET_UNIT_SRC_AREA_ENTRY);
    }
};

// 240535 - Legion Cage
// Holds an Argent Dawnbringer. A player who opens it frees the Dawnbringer, once.
struct go_broken_shore_legion_cage : public GameObjectAI
{
    go_broken_shore_legion_cage(GameObject* go) : GameObjectAI(go) { }

    bool OnGossipHello(Player* player) override
    {
        std::vector<Creature*> dawnbringers;
        for (uint32 entry : { NPC_ARGENT_DAWNBRINGER_1, NPC_ARGENT_DAWNBRINGER_2 })
        {
            std::vector<Creature*> found;
            me->GetCreatureListWithEntryInGrid(found, entry, LegionCageDistance);
            dawnbringers.insert(dawnbringers.end(), found.begin(), found.end());
        }

        for (Creature* dawnbringer : dawnbringers)
        {
            // Those who have been freed before may stand by the cage
            if (!dawnbringer->IsAlive() || !dawnbringer->AI() || dawnbringer->AI()->GetData(DATA_DAWNBRINGER_FREED))
                continue;

            dawnbringer->AI()->SetGUID(player->GetGUID(), DATA_DAWNBRINGER_FREED);
            dawnbringer->AI()->DoAction(ACTION_DAWNBRINGER_FREED);

            me->SetFlag(GO_FLAG_NOT_SELECTABLE);
            if (InstanceScript* instance = me->GetInstanceScript())
                instance->SetData(DATA_DAWNBRINGER_FREED, 1);

            break;
        }

        return false;
    }
};

// 185597 - Hellfire Cannons
// What a shot of the Command Ship's does where it lands. The spell takes whatever is around; whom Blizzard has it
// take is not known, and here it is players, but for those who are watching the stage's cutscene: they may have
// ridden on towards Varian before it started.
class spell_broken_shore_hellfire_cannons : public SpellScript
{
    void FilterTargets(std::list<WorldObject*>& targets)
    {
        targets.remove_if([](WorldObject const* target)
        {
            Player const* player = target->ToPlayer();
            return !player || player->HasAura(SPELL_STAGE_2_SCENE);
        });
    }

    void Register() override
    {
        OnObjectAreaTargetSelect += SpellObjectAreaTargetSelectFn(spell_broken_shore_hellfire_cannons::FilterTargets, EFFECT_0, TARGET_UNIT_DEST_AREA_ENTRY);
    }
};

// 1335 - Leave for Broken Shore Client Scene
// The ship leaves Stormwind Harbor. When that is over players are on the ship at sea, however it ends. The core only
// closes the scene after these hooks.
class scene_broken_shore_leave_stormwind : public SceneScript
{
public:
    scene_broken_shore_leave_stormwind() : SceneScript("scene_broken_shore_leave_stormwind") { }

    void OnSceneComplete(Player* player, uint32 /*sceneInstanceID*/, SceneTemplate const* /*sceneTemplate*/) override
    {
        Land(player);
    }

    void OnSceneCancel(Player* player, uint32 /*sceneInstanceID*/, SceneTemplate const* /*sceneTemplate*/) override
    {
        Land(player);
    }

private:
    static void Land(Player* player)
    {
        player->RemoveAurasDueToSpell(SPELL_LEAVE_FOR_BROKEN_SHORE_SCENE);
        PhasingHandler::OnConditionChange(player);

        if (player->GetQuestStatus(QUEST_THE_BATTLE_FOR_BROKEN_SHORE) != QUEST_STATUS_INCOMPLETE)
            return;

        player->KilledMonsterCredit(NPC_CAPTAIN_ANGELICA);
        player->RemoveAurasDueToSpell(SPELL_LANDED_PHASE_UPDATE); // from a scenario left before its end
        player->m_Events.AddEventAtOffset([player]() { BoardTheShip(player); }, BoardingDelay);
    }
};

// 14800002 - Broken Shore Scenario - Alliance - Intro
// The landing. The client's script of it asks for a look at the beach ("farsight"), and once the picture is black for the
// player to have landed ("phaseupdate") and to be taken there ("port").
// Its camera flies through the place where the ship comes to rest. A video from 2016 has no ship there, so the phase of the
// ships is off while the cutscene plays (conditions, 6967), and players, whom that leaves in the water, are not seen.
class scene_broken_shore_alliance_intro : public SceneScript
{
public:
    scene_broken_shore_alliance_intro() : SceneScript("scene_broken_shore_alliance_intro") { }

    void OnSceneStart(Player* player, uint32 sceneInstanceID, SceneTemplate const* /*sceneTemplate*/) override
    {
        player->m_Events.AddEventAtOffset([player, sceneInstanceID]()
        {
            if (!player->GetSceneMgr().HasScene(sceneInstanceID))
                return;

            player->UnsummonPetTemporaryIfAny();
            player->SetDisplayId(DisplayIdInvisible);
            PhasingHandler::OnConditionChange(player);
        }, LandingSceneFadeDelay);
    }

    void OnSceneTriggerEvent(Player* player, uint32 /*sceneInstanceID*/, SceneTemplate const* /*sceneTemplate*/, std::string const& triggerName) override
    {
        if (player->GetMapId() != MAP_BROKEN_SHORE_SCENARIO)
            return;

        if (triggerName == "farsight")
            LookFrom(player, LandingPosition);
        else if (triggerName == "phaseupdate")
            Arrive(player);
        else if (triggerName == "port")
            Land(player);
    }

    // A cutscene that ends without having asked is over all the same
    void OnSceneComplete(Player* player, uint32 /*sceneInstanceID*/, SceneTemplate const* /*sceneTemplate*/) override
    {
        Land(player);
    }

    void OnSceneCancel(Player* player, uint32 /*sceneInstanceID*/, SceneTemplate const* /*sceneTemplate*/) override
    {
        Land(player);
    }

private:
    static void Arrive(Player* player)
    {
        if (player->HasAura(SPELL_LANDED_PHASE_UPDATE))
            return;

        player->CastSpell(player, SPELL_LANDED_PHASE_UPDATE, true);
        PhasingHandler::OnConditionChange(player);
    }

    static void Land(Player* player)
    {
        player->RemoveDynObject(SPELL_STAGE_2_FAR_SIGHT);
        if (player->GetDisplayId() == DisplayIdInvisible)
            player->RestoreDisplayId();

        // This is asked for more than once. Whether the player is still on the ship says nothing, as the client has them
        // leave it when it goes out of sight.
        if (player->GetMapId() != MAP_BROKEN_SHORE_SCENARIO || player->IsBeingTeleportedFar())
            return;

        // Being on the way to somewhere else, such as back to the ship, is no reason not to land
        Position const& whereabouts = player->IsBeingTeleportedNear() ? player->GetTeleportDest().Location : *player;
        if (whereabouts.IsInDist(LandingPosition, LandedDistance))
            return;

        Arrive(player);
        player->CastSpell(player, SPELL_STAGE_1_PORT, true);
    }
};

// 1356 - Broken Shore Scenario - Alliance - Stage 2
// The cutscene of "Find Varian", which "Stage 2 Scene" (218626) plays: from the hill behind the beach the
// leaders see Varian's forces beset at the demons' portal. As it starts it asks for a look at them, and
// before it ends for the player to be taken to that hill.
class scene_broken_shore_alliance_stage_2 : public SceneScript
{
public:
    scene_broken_shore_alliance_stage_2() : SceneScript("scene_broken_shore_alliance_stage_2") { }

    void OnSceneTriggerEvent(Player* player, uint32 /*sceneInstanceID*/, SceneTemplate const* /*sceneTemplate*/, std::string const& triggerName) override
    {
        if (triggerName == "farsight")
            player->CastSpell(player, SPELL_STAGE_2_FAR_SIGHT, true);
        else if (triggerName == "teleport")
            Leave(player);
    }

    // A cutscene that ends without having asked is over all the same
    void OnSceneComplete(Player* player, uint32 /*sceneInstanceID*/, SceneTemplate const* /*sceneTemplate*/) override
    {
        Leave(player);
    }

    void OnSceneCancel(Player* player, uint32 /*sceneInstanceID*/, SceneTemplate const* /*sceneTemplate*/) override
    {
        Leave(player);
    }

private:
    static void Leave(Player* player)
    {
        // The look at Varian's forces ends with the cutscene
        player->RemoveAurasDueToSpell(SPELL_STAGE_2_FAR_SIGHT);
        player->RemoveDynObject(SPELL_STAGE_2_FAR_SIGHT);

        if (player->GetMapId() != MAP_BROKEN_SHORE_SCENARIO)
            return;

        if (InstanceScript* instance = player->GetInstanceScript())
            instance->SetGuidData(DATA_PLAYER_LEFT_FIND_VARIAN_SCENE, player->GetGUID());
    }
};

// 1373 - the cutscene that "Stage 3 Scene" (181926) plays when the Black City has been razed. The player is
// taken to the edge of the city when it asks for that ("port") or when it ends, however it ends.
class scene_broken_shore_alliance_stage_3 : public SceneScript
{
public:
    scene_broken_shore_alliance_stage_3() : SceneScript("scene_broken_shore_alliance_stage_3") { }

    void OnSceneTriggerEvent(Player* player, uint32 /*sceneInstanceID*/, SceneTemplate const* /*sceneTemplate*/, std::string const& triggerName) override
    {
        if (triggerName == "port")
            Leave(player);
    }

    void OnSceneComplete(Player* player, uint32 /*sceneInstanceID*/, SceneTemplate const* /*sceneTemplate*/) override
    {
        Leave(player);
    }

    void OnSceneCancel(Player* player, uint32 /*sceneInstanceID*/, SceneTemplate const* /*sceneTemplate*/) override
    {
        Leave(player);
    }

private:
    static void Leave(Player* player)
    {
        if (player->GetMapId() != MAP_BROKEN_SHORE_SCENARIO)
            return;

        if (InstanceScript* instance = player->GetInstanceScript())
            instance->SetGuidData(DATA_PLAYER_LEFT_BLACK_CITY_SCENE, player->GetGUID());
    }
};

// When the cinematic that ends the scenario is over for a player, or the player has skipped it, they are
// taken out of the scenario to the gunship over Stormwind Harbor
class player_broken_shore_movies : public PlayerScript
{
public:
    player_broken_shore_movies() : PlayerScript("player_broken_shore_movies") { }

    void OnMovieComplete(Player* player, uint32 movieId) override
    {
        if (movieId == MOVIE_BROKEN_SHORE_ALLIANCE && player->GetMapId() == MAP_BROKEN_SHORE_SCENARIO)
            TakeToTheGunship(player);
    }
};

void AddSC_scenario_broken_shore()
{
    new instance_broken_shore_scenario();
    new player_broken_shore_movies();
    new scene_broken_shore_leave_stormwind();
    new scene_broken_shore_alliance_intro();
    new scene_broken_shore_alliance_stage_2();
    new scene_broken_shore_alliance_stage_3();
    RegisterCreatureAI(npc_captain_angelica_broken_shore);
    RegisterCreatureAI(npc_broken_shore_ship_crew);
    RegisterBrokenShoreCreatureAI(npc_broken_shore_anchoring_crystal);
    RegisterBrokenShoreCreatureAI(npc_broken_shore_anchor_vehicle);
    RegisterBrokenShoreCreatureAI(npc_broken_shore_spire_of_woe);
    RegisterBrokenShoreCreatureAI(npc_broken_shore_eredar_chaos_guard);
    RegisterBrokenShoreCreatureAI(npc_broken_shore_command_ship);
    RegisterBrokenShoreCreatureAI(npc_broken_shore_siege_cannon);
    RegisterGameObjectAIWithFactory(go_broken_shore_legion_cage, GetBrokenShoreAI);
    RegisterBrokenShoreCreatureAI(npc_broken_shore_scenery);
    RegisterSpellScript(spell_broken_shore_felsoul_inferno);
    RegisterSpellScript(spell_broken_shore_cannonball);
    RegisterSpellScript(spell_broken_shore_for_the_alliance);
    RegisterSpellScript(spell_broken_shore_gateway_destruction);
    RegisterSpellScript(spell_broken_shore_hellfire_cannons);
}
