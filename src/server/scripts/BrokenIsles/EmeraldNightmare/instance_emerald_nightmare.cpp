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

#include "AreaBoundary.h"
#include "Conversation.h"
#include "Creature.h"
#include "CreatureAI.h"
#include "GameTime.h"
#include "InstanceScript.h"
#include "Map.h"
#include "Player.h"
#include "ScriptMgr.h"
#include "TaskScheduler.h"
#include "World.h"
#include "emerald_nightmare.h"
#include <array>
#include <chrono>
#include <vector>

// Elerethe Renferal: fitted 2026-10-20 to a trail walked as a GM (one closed loop per
// platform and per bridge web, 3 yd margin; fitter: ~/emerald-nightmare/fit_boundary.py).
// A union of seven pieces, each a polygon (vertices relative to its origin) cut to a z band:
// the band is the loop's lowest z - 10 (falling below the webs still counts as leaving) up to
// its highest walked z + ElereteBoundaryHeadroom. The headroom covers the flight over a web
// (20 yd up) and a Shimmering Feather leap (212986), whose peak went 1.6 yd over P1's old
// +15 yd top and made her evade. The five loops are convex hulls of the walked points (the loops
// overlapped themselves). Two more pieces are 20 yd wide strips along walked paths: the
// alternate way P2 to P3 and the bridge P3 to P1 (three readings each, ends extended 5 yd into
// the platforms).
namespace
{
    struct BoundaryPiece
    {
        float originX, originY;
        float minZ, topZ;  // the loop's lowest z - 10, and its highest walked z
        std::vector<Position> vertices;
    };

    // Yards of air allowed above each piece's highest walked point.
    constexpr float ElereteBoundaryHeadroom = 40.0f;
}

// The first three pieces are the platforms, the other four the bridge webs.
static constexpr size_t EleretePlatformPieces = 3;

static std::array<BoundaryPiece, 7> const& GetElerethePieces()
{
    static std::array<BoundaryPiece, 7> const pieces =
    {{
        // P1, 21 vertices
        { 11405.62f, 11389.69f, -100.21f, -81.70f,
          { Position(-59.44f, -3.99f), Position(-59.18f, -12.96f), Position(-51.45f, -26.41f),
            Position(-46.62f, -32.91f), Position(-5.03f, -35.08f), Position(1.74f, -35.30f),
            Position(8.85f, -35.22f), Position(15.11f, -34.96f), Position(23.71f, -32.04f),
            Position(28.98f, -28.15f), Position(36.04f, -22.58f), Position(58.48f, 4.40f),
            Position(62.35f, 9.59f), Position(65.73f, 17.74f), Position(17.51f, 46.84f),
            Position(11.08f, 48.09f), Position(5.05f, 48.86f), Position(-3.31f, 48.66f),
            Position(-31.33f, 29.35f), Position(-36.81f, 25.03f), Position(-41.44f, 21.04f) } },
        // P2, 22 vertices
        { 11375.87f, 11227.80f, -111.99f, -97.34f,
          { Position(-50.58f, 5.36f), Position(-49.53f, -4.73f), Position(-38.15f, -28.45f),
            Position(-35.12f, -34.76f), Position(-31.80f, -41.66f), Position(-12.05f, -57.94f),
            Position(1.95f, -49.78f), Position(11.69f, -44.08f), Position(33.51f, -27.17f),
            Position(36.88f, -20.15f), Position(40.47f, -12.65f), Position(44.79f, 8.11f),
            Position(45.76f, 14.22f), Position(45.87f, 30.48f), Position(41.48f, 36.49f),
            Position(32.87f, 41.44f), Position(27.02f, 44.45f), Position(13.10f, 45.75f),
            Position(-30.58f, 32.01f), Position(-35.10f, 28.54f), Position(-42.83f, 22.26f),
            Position(-49.66f, 12.28f) } },
        // P3, 19 vertices
        { 11532.66f, 11289.11f, -103.87f, -76.63f,
          { Position(-46.29f, 1.68f), Position(-43.72f, -34.06f), Position(-41.30f, -38.47f),
            Position(-33.33f, -45.03f), Position(-24.12f, -50.38f), Position(-17.24f, -53.35f),
            Position(-2.89f, -56.37f), Position(5.60f, -56.10f), Position(11.39f, -51.60f),
            Position(53.49f, -3.08f), Position(58.06f, 4.88f), Position(56.21f, 11.87f),
            Position(44.43f, 40.66f), Position(38.92f, 46.97f), Position(26.79f, 53.54f),
            Position(18.80f, 55.74f), Position(-27.09f, 62.47f), Position(-35.88f, 59.11f),
            Position(-41.82f, 51.51f) } },
        // B12, 11 vertices
        { 11362.71f, 11308.93f, -112.93f, -90.86f,
          { Position(-21.63f, -46.95f), Position(-19.30f, -54.43f), Position(-11.77f, -56.70f),
            Position(-5.00f, -54.78f), Position(15.70f, -7.51f), Position(21.38f, 5.52f),
            Position(22.92f, 11.17f), Position(7.87f, 48.85f), Position(2.88f, 50.65f),
            Position(-2.92f, 51.73f), Position(-10.11f, 52.46f) } },
        // B23, 8 vertices
        { 11454.98f, 11237.07f, -110.70f, -90.97f,
          { Position(-40.31f, 5.11f), Position(-40.30f, -7.01f), Position(-9.77f, -15.68f),
            Position(-2.52f, -17.42f), Position(5.97f, -17.24f), Position(10.61f, -13.12f),
            Position(36.40f, 24.36f), Position(39.93f, 41.00f) } },
        // S23, 6 vertices
        { 11451.25f, 11262.16f, -109.65f, -93.00f,
          { Position(-39.77f, 0.98f), Position(-5.36f, 8.64f), Position(38.23f, 19.57f),
            Position(43.09f, 0.17f), Position(-0.75f, -10.82f), Position(-35.43f, -18.54f) } },
        // S31, 6 vertices
        { 11478.71f, 11365.47f, -104.10f, -87.30f,
          { Position(11.98f, -31.18f), Position(-5.03f, -8.51f), Position(-30.33f, 20.90f),
            Position(-15.16f, 33.94f), Position(10.57f, 4.03f), Position(27.98f, -19.17f) } }
    }};
    return pieces;
}

// The union of pieces [first, last), each a polygon cut to its z band.
static AreaBoundary const* MakeElereteBoundary(size_t first = 0, size_t last = 7)
{
    std::array<BoundaryPiece, 7> const& pieces = GetElerethePieces();
    AreaBoundary const* result = nullptr;
    for (size_t i = first; i < last; ++i)
    {
        BoundaryPiece const& piece = pieces[i];
        AreaBoundary const* part = new BoundaryIntersectionBoundary(
            new PolygonBoundary(Position(piece.originX, piece.originY), std::vector<Position>(piece.vertices)),
            new ZRangeBoundary(piece.minZ, piece.topZ + ElereteBoundaryHeadroom));
        result = result ? new BoundaryUnionBoundary(result, part) : part;
    }

    return result;
}

AreaBoundary const* EleretheRoom::GetPlatformBoundary()
{
    static AreaBoundary const* const platforms = MakeElereteBoundary(0, EleretePlatformPieces);
    return platforms;
}

AreaBoundary const* EleretheRoom::GetBridgeBoundary()
{
    static AreaBoundary const* const bridges = MakeElereteBoundary(EleretePlatformPieces, 7);
    return bridges;
}

// Nythendra: the room is a circle fitted through three points on its edge
// (measured in game, 2026-10-17). The check is 3D, so the centre needs the
// floor height. The radius is widened past the fitted 55 yd to 90 yd so it
// reaches the entrance, where the root wall stands (1842.2, 1387.2).
BossBoundaryData const boundaries =
{
    { DATA_NYTHENDRA, new CircleBoundary(Position(1881.5f, 1311.0f, 369.5f), 90.0f) },
    // Il'gynoth: the four room-edge readings fit no single circle (triples of
    // them give 65-87 yd), so the centre is their centroid and the radius reaches
    // the farthest reading (88.4 yd) plus a margin. The check is 3D, so the
    // centre carries the floor height.
    { DATA_ILGYNOTH, new CircleBoundary(Position(-12837.2f, 12314.2f, -248.0f), 95.0f) },
    { DATA_ELERETHE_RENFERAL, MakeElereteBoundary() },
    // Ursoc: a 1 s position trail walked along the lair's edge (2026-12-02),
    // pushed out 15 yd so no walked point lies closer than 10 yd to the edge.
    // Offsets from his spawn; 2D, the lair is one floor.
    { DATA_URSOC, new PolygonBoundary(Position(-12164.86f, -13101.71f), {
      Position(-128.59f, 4.01f), Position(-127.91f, 21.65f), Position(-116.83f, 32.03f), Position(-104.99f, 38.05f),
      Position(-97.59f, 40.42f), Position(-94.85f, 41.85f), Position(-93.41f, 43.29f), Position(-88.85f, 51.60f),
      Position(-85.61f, 56.12f), Position(-83.17f, 65.93f), Position(-74.96f, 72.43f), Position(-67.98f, 81.41f),
      Position(-54.21f, 84.28f), Position(-41.74f, 83.73f), Position(-30.27f, 81.10f), Position(-21.32f, 79.06f),
      Position(-15.24f, 78.65f), Position(-10.59f, 79.76f), Position(7.39f, 83.35f), Position(20.85f, 81.42f),
      Position(35.87f, 72.31f), Position(45.19f, 62.52f), Position(51.97f, 41.98f), Position(50.24f, 23.64f),
      Position(47.55f, 13.12f), Position(54.45f, 2.35f), Position(54.71f, -13.29f), Position(52.32f, -22.82f),
      Position(50.10f, -29.45f), Position(47.80f, -42.72f), Position(36.67f, -54.54f), Position(34.36f, -60.09f),
      Position(31.24f, -68.12f), Position(29.74f, -70.27f), Position(30.28f, -75.90f), Position(27.46f, -91.00f),
      Position(16.18f, -99.13f), Position(-0.27f, -106.11f), Position(-9.30f, -99.88f), Position(-15.68f, -99.12f),
      Position(-17.25f, -98.53f), Position(-17.53f, -98.66f), Position(-34.16f, -111.34f), Position(-50.61f, -106.13f),
      Position(-63.33f, -100.73f), Position(-72.29f, -95.39f), Position(-83.01f, -81.71f), Position(-83.30f, -75.17f),
      Position(-86.01f, -73.03f), Position(-91.82f, -60.03f), Position(-91.94f, -55.19f), Position(-95.28f, -50.31f),
      Position(-103.28f, -42.26f), Position(-109.55f, -35.23f), Position(-114.16f, -29.96f), Position(-133.38f, -13.92f) }) },
    // Dragons of Nightmare: the convex hull of a 1 s trail walked along the Dreamway
    // room's edge, water included (2026-12-02), pushed out 15 yd. Offsets from
    // Ysondre's spawn; 2D, so the cohorts' hover points above the portals count as inside.
    { DATA_DRAGONS_OF_NIGHTMARE, new PolygonBoundary(Position(581.80f, -12845.45f), {
      Position(-97.52f, 56.11f), Position(-93.72f, 10.36f), Position(-92.51f, 3.83f), Position(-89.50f, -0.98f),
      Position(-85.48f, -7.37f), Position(-29.71f, -81.99f), Position(-19.57f, -92.34f), Position(-9.82f, -94.88f),
      Position(-1.54f, -96.76f), Position(22.73f, -98.85f), Position(30.46f, -99.17f), Position(84.45f, -68.89f),
      Position(91.40f, -64.89f), Position(134.72f, 4.39f), Position(138.58f, 12.23f), Position(136.34f, 52.71f),
      Position(131.91f, 61.41f), Position(124.33f, 72.39f), Position(64.10f, 106.39f), Position(57.37f, 106.49f),
      Position(-32.02f, 105.09f), Position(-81.27f, 92.82f), Position(-89.20f, 82.24f), Position(-93.33f, 71.29f) }) },
    // Cenarius: the convex hull of a 1 s trail walked along the Moonglade grove's edge,
    // entrance included (2026-12-03), pushed out 15 yd. Offsets from his spawn; 2D.
    { DATA_CENARIUS, new PolygonBoundary(Position(11366.60f, -12742.70f), {
      Position(-61.00f, 47.08f), Position(-57.94f, 4.84f), Position(-50.14f, -10.26f), Position(-2.61f, -20.49f),
      Position(38.67f, -18.61f), Position(51.76f, -10.59f), Position(59.98f, 2.10f), Position(61.93f, 13.75f),
      Position(63.91f, 74.45f), Position(63.59f, 89.44f), Position(47.46f, 100.15f), Position(28.23f, 104.66f),
      Position(-12.26f, 109.89f), Position(-23.07f, 106.82f), Position(-50.49f, 96.71f), Position(-57.48f, 80.96f),
      Position(-59.41f, 71.51f) }) },
    // Xavius: placeholder until the user's room readings: a circle around his spot in the
    // Rift of Aln (flat floor). The check is 3D, so the centre carries the floor height.
    { DATA_XAVIUS, new CircleBoundary(Position(-3018.3f, -5054.9f, XaviusRoom::FloorZ), 90.0f) }
};

// A root wall grows across the entrance while Nythendra is fought; the one
// on the way to Il'gynoth stands until she is dead.
DoorData const doorData[] =
{
    { GO_NYTHENDRA_ROOT_WALL,       DATA_NYTHENDRA, EncounterDoorBehavior::OpenWhenNotInProgress },
    { GO_NYTHENDRA_EXIT_ROOT_WALL,  DATA_NYTHENDRA, EncounterDoorBehavior::OpenWhenDone          },
    { 0,                            0,              EncounterDoorBehavior::OpenWhenNotInProgress }  // END
};

// Dragons of Nightmare: Ysondre carries the encounter; the cohorts are found
// through their own data ids.
ObjectData const creatureData[] =
{
    { BOSS_NYTHENDRA,           DATA_NYTHENDRA          },
    { BOSS_ILGYNOTH,            DATA_ILGYNOTH           },
    { BOSS_ELERETHE_RENFERAL,   DATA_ELERETHE_RENFERAL  },
    { BOSS_URSOC,               DATA_URSOC              },
    { BOSS_YSONDRE,             DATA_DRAGONS_OF_NIGHTMARE },
    { BOSS_EMERISS,             DATA_DRAGON_EMERISS     },
    { BOSS_LETHON,              DATA_DRAGON_LETHON      },
    { BOSS_TAERAR,              DATA_DRAGON_TAERAR      },
    { BOSS_CENARIUS,            DATA_CENARIUS           },
    { NPC_CENARIUS_MALFURION,   DATA_CENARIUS_MALFURION },
    { BOSS_XAVIUS,              DATA_XAVIUS             },
    { NPC_XAVIUS_DREAM_OF_YSERA, DATA_XAVIUS_DREAM_OF_YSERA },
    { NPC_XAVIUS_CENARIUS,      DATA_XAVIUS_CENARIUS    },
    { NPC_EYE_OF_ILGYNOTH,      DATA_EYE_OF_ILGYNOTH    },
    { 0,                        0                       }  // END
};

ObjectData const gameObjectData[] =
{
    { GO_EYE_OF_ILGYNOTH_FORCEFIELD,    DATA_ILGYNOTH_FORCEFIELD    },
    { GO_NIGHTMARE_IRIS,                DATA_NIGHTMARE_IRIS         },
    { 0,                                0                           }  // END
};

DungeonEncounterData const encounters[] =
{
    { DATA_NYTHENDRA,               {{ 1853 }} },
    { DATA_ILGYNOTH,                {{ 1873 }} },
    { DATA_ELERETHE_RENFERAL,       {{ 1876 }} },
    { DATA_URSOC,                   {{ 1841 }} },
    { DATA_DRAGONS_OF_NIGHTMARE,    {{ 1854 }} },
    { DATA_CENARIUS,                {{ 1877 }} },
    { DATA_XAVIUS,                  {{ 1864 }} },
};

class instance_emerald_nightmare : public InstanceMapScript
{
    public:
        instance_emerald_nightmare() : InstanceMapScript(ENScriptName, 1520) { }

        struct instance_emerald_nightmare_InstanceMapScript: public InstanceScript
        {
            instance_emerald_nightmare_InstanceMapScript(InstanceMap* map) : InstanceScript(map),
                _nythendraAwake(*this, "NythendraAwake", 0)
            {
                SetHeaders(DataHeader);
                SetBossNumber(EncounterCount);
                LoadObjectData(creatureData, gameObjectData);
                LoadDoorData(doorData);
                LoadBossBoundaries(boundaries);
                LoadDungeonEncounterData(encounters);
            }

            void OnGameObjectCreate(GameObject* go) override
            {
                InstanceScript::OnGameObjectCreate(go);

                // Once Il'gynoth is dead the hollow stays open.
                if (go->GetEntry() == GO_EYE_OF_ILGYNOTH_FORCEFIELD && GetBossState(DATA_ILGYNOTH) == DONE)
                    HandleGameObject(ObjectGuid::Empty, true, go);

                // The Iris stays sealed (not clickable) until the four wing bosses are dead.
                if (go->GetEntry() == GO_NIGHTMARE_IRIS)
                {
                    if (IsIrisOpen())
                        go->RemoveFlag(GO_FLAG_NOT_SELECTABLE);
                    else
                        go->SetFlag(GO_FLAG_NOT_SELECTABLE);
                }
            }

            // The hub Malfurion shares entry 106482 with the one at Cenarius, whom the Cenarius fight
            // asks for through DATA_CENARIUS_MALFURION: he gets a slot of his own.
            void OnCreatureCreate(Creature* creature) override
            {
                if (creature->HasStringId(HubMalfurionStringId))
                {
                    AddObject(creature, DATA_HUB_MALFURION, true);
                    return;
                }

                InstanceScript::OnCreatureCreate(creature);
            }

            void OnCreatureRemove(Creature* creature) override
            {
                if (creature->HasStringId(HubMalfurionStringId))
                {
                    AddObject(creature, DATA_HUB_MALFURION, false);
                    return;
                }

                InstanceScript::OnCreatureRemove(creature);
            }

            // The way to Cenarius: Il'gynoth, Elerethe, Ursoc and the Dragons all dead (the user's
            // memory of retail: the centre portal appears once the wing bosses are dead).
            bool IsIrisOpen() const
            {
                for (uint32 boss : { DATA_ILGYNOTH, DATA_ELERETHE_RENFERAL, DATA_URSOC, DATA_DRAGONS_OF_NIGHTMARE })
                    if (GetBossState(boss) != DONE)
                        return false;
                return true;
            }

            bool SetBossState(uint32 type, EncounterState state) override
            {
                if (!InstanceScript::SetBossState(type, state))
                    return false;

                if (state != DONE || !IsIrisOpen())
                    return true;

                // Only the kill that opens it finds a sealed Iris on the map. Saved states load
                // before anything spawns, and OnGameObjectCreate opens the Iris for those.
                if (GameObject* iris = GetGameObject(DATA_NIGHTMARE_IRIS))
                {
                    if (iris->HasFlag(GO_FLAG_NOT_SELECTABLE))
                    {
                        iris->RemoveFlag(GO_FLAG_NOT_SELECTABLE);
                        if (Creature* malfurion = GetCreature(DATA_HUB_MALFURION))
                            if (malfurion->IsAIEnabled())
                                malfurion->AI()->DoAction(ACTION_IRIS_OPEN);
                    }
                }
                return true;
            }

            // Elerethe auras the data does not end on a login or a map change: a player who logs out or leaves
            // mid-fight must not bring them back (pool damage, the poison, the web spiderlings, the mark).
            static void StripEleretheAuras(Player* player)
            {
                for (uint32 spell : { 213124u /*Venomous Pool*/, 215449u /*Necrotic Venom mark*/, 215460u /*Necrotic Venom*/,
                                      210327u /*Web Crawlers*/, 221913u /*Feather dive*/, 210863u /*Twisting Shadows mark*/ })
                    player->RemoveAurasDueToSpell(spell);
            }

            // The Gathering Clouds push is a movement force, not an aura; its id is built from Elerethe as in her script.
            void StripCloudsForce(Player* player)
            {
                if (Creature* elerethe = GetCreature(DATA_ELERETHE_RENFERAL))
                    player->RemoveMovementForce(ObjectGuid::Create<HighGuid::AreaTrigger>(elerethe->GetMapId(), 212708, elerethe->GetGUID().GetCounter()));
            }

            void OnPlayerEnter(Player* player) override
            {
                StripEleretheAuras(player);
            }

            // By where the Decay spawned: one chased to the entrance and killed there still counts.
            static bool IsInNythendraRoom(Creature const* decay)
            {
                return decay->GetHomePosition().GetExactDist2d(NythendraRoom::CenterX, NythendraRoom::CenterY) <= NythendraRoom::Radius;
            }

            void OnUnitDeath(Unit* unit) override
            {
                Creature* creature = unit->ToCreature();
                if (!creature)
                    return;

                switch (creature->GetEntry())
                {
                    case NPC_GELATINIZED_DECAY:
                        // Nythendra gets up when the last Decay in her room dies. Asked of the map
                        // each time, so no count can drift from what is really alive.
                        if (_nythendraAwake || !IsInNythendraRoom(creature))
                            break;
                        {
                            std::list<Creature*> decays;
                            creature->GetCreatureListWithEntryInGrid(decays, NPC_GELATINIZED_DECAY);
                            for (Creature* decay : decays)
                                if (decay != creature && decay->IsAlive() && IsInNythendraRoom(decay))
                                    return;
                        }
                        _nythendraAwake = 1;
                        if (Creature* nythendra = GetCreature(DATA_NYTHENDRA))
                            if (nythendra->IsAlive() && nythendra->IsAIEnabled())
                                nythendra->AI()->DoAction(ACTION_NYTHENDRA_WAKE);
                        break;
                    case BOSS_NYTHENDRA:
                        // About 10 s after her death (retail Normal video) Malfurion speaks to each
                        // player in a talking head of their own.
                        _scheduler.Schedule(10s, [this](TaskContext)
                        {
                            instance->DoOnPlayers([](Player* player)
                            {
                                Conversation::CreateConversation(CONVERSATION_MALFURION_NYTHENDRA, player, *player, player->GetGUID(), nullptr, true);
                            });
                        });
                        break;
                    default:
                        break;
                }
            }

            void Update(uint32 diff) override
            {
                _scheduler.Update(diff);
            }

            void OnPlayerLeave(Player* player) override
            {
                StripEleretheAuras(player);
                StripCloudsForce(player);
            }

            // The Dragons of Nightmare roster: the same pair for every raid on the realm,
            // changing at each weekly raid reset (ResetSchedule.WeekDay / .Hour), as on retail.
            uint32 GetData(uint32 type) const override
            {
                switch (type)
                {
                    case DATA_DRAGON_ROSTER:
                        return _dragonRoster;
                    case DATA_NYTHENDRA_AWAKE:
                        return _nythendraAwake;
                    case DATA_NIGHTMARE_IRIS:
                        return IsIrisOpen() ? 1 : 0;
                    default:
                        return 0;
                }
            }

            // Roll: this week's pair, the first lander first, fixed for the life of this
            // instance so a reset passing mid-fight changes nothing. Asked for by whichever
            // dragon appears first, so the order of spawning does not matter. Any other
            // value sets the pair directly.
            void SetData(uint32 type, uint32 value) override
            {
                if (type != DATA_DRAGON_ROSTER)
                    return;

                if (value != DragonsRoster::Roll)
                {
                    _dragonRoster = value;
                    return;
                }

                if (!_dragonRoster)
                    _dragonRoster = DragonsRoster::ForWeek(WeeklyResetIndex());
            }

            // Counts weekly raid resets: the date of the most recent one, in weeks since the
            // epoch. Consecutive resets are exactly seven days apart, so the count goes up by
            // one at each reset whatever the time zone or daylight saving does.
            static uint32 WeeklyResetIndex()
            {
                tm date = *GameTime::GetDateAndTime();
                int32 const resetDay = int32(sWorld->getIntConfig(CONFIG_RESET_SCHEDULE_WEEK_DAY));
                int32 const resetHour = int32(sWorld->getIntConfig(CONFIG_RESET_SCHEDULE_HOUR));
                int32 daysBack = date.tm_wday - resetDay;
                if (daysBack < 0 || (daysBack == 0 && date.tm_hour < resetHour))
                    daysBack += 7;

                date.tm_mday -= daysBack;
                date.tm_hour = 12; // no daylight saving shift moves noon to another day
                date.tm_min = 0;
                date.tm_sec = 0;
                date.tm_isdst = -1;
                mktime(&date); // normalizes the day of the month

                std::chrono::sys_days const day = std::chrono::year(date.tm_year + 1900) / std::chrono::month(date.tm_mon + 1)
                    / std::chrono::day(date.tm_mday);
                return uint32(day.time_since_epoch().count() / 7);
            }

        private:
            uint32 _dragonRoster = 0;
            PersistentInstanceScriptValue<uint32> _nythendraAwake;
            TaskScheduler _scheduler;
        };

        InstanceScript* GetInstanceScript(InstanceMap* map) const override
        {
            return new instance_emerald_nightmare_InstanceMapScript(map);
        }
};

void AddSC_instance_emerald_nightmare()
{
    new instance_emerald_nightmare();
}
