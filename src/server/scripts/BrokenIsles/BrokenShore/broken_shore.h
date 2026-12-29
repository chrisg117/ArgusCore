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

#ifndef DEF_BROKEN_SHORE_H_
#define DEF_BROKEN_SHORE_H_

#include "CreatureAIImpl.h"

#define DataHeader "BrokenShoreScenario"
#define BrokenShoreScriptName "instance_broken_shore_scenario"

enum BrokenShoreMisc
{
    MAP_BROKEN_SHORE_SCENARIO           = 1460,

    // Scenario.db2, both named "The Battle for Broken Shore"
    SCENARIO_BROKEN_SHORE_ALLIANCE      = 786,
    SCENARIO_BROKEN_SHORE_HORDE         = 1189,

    QUEST_THE_BATTLE_FOR_BROKEN_SHORE   = 42740
};

// ScenarioStep.OrderIndex. Both factions' scenarios have nine steps in this order;
// the Horde names differ for steps 3 ("Find The Others") and 8 ("Hold The Ridge").
enum BrokenShoreStages : uint8
{
    STAGE_THE_BROKEN_SHORE              = 0,
    STAGE_STORM_THE_BEACH               = 1,
    STAGE_DEFEAT_THE_COMMANDER          = 2,
    STAGE_FIND_VARIAN                   = 3,
    STAGE_DESTROY_THE_PORTAL            = 4,
    STAGE_RAZE_THE_BLACK_CITY           = 5,
    STAGE_THE_HIGHLORD                  = 6,
    STAGE_KROSUS                        = 7,
    STAGE_STOP_GULDAN                   = 8
};

// Game events counted by the Alliance scenario's criteria (CriteriaType::AnyoneTriggerGameEventScenario).
// The amount each step needs is noted where it is more than one.
enum BrokenShoreGameEvents
{
    GAME_EVENT_ARRIVED_AT_BROKEN_SHORE  = 44060,
    GAME_EVENT_BEACH_DEMON_SLAIN        = 44095, // 33
    GAME_EVENT_FEL_LORD_SLAIN           = 52643, // 3
    GAME_EVENT_SPIRE_OF_WOE_DESTROYED   = 44077, // 3
    GAME_EVENT_ARGANOTH_SLAIN           = 45131,
    GAME_EVENT_VARIAN_FOUND             = 45228,
    GAME_EVENT_ANCHOR_SHATTERED         = 45288, // 4
    // "Raze the Black City" is a progress bar ("Black City razed") that fills at 300 points.
    // Its four criteria have no description in the client; each event is worth the points noted
    // and is sent for a demon slain in the city, the stronger the demon the more points.
    GAME_EVENT_BLACK_CITY_1             = 44384, // 1 point
    GAME_EVENT_BLACK_CITY_2             = 53062, // 2 points
    GAME_EVENT_BLACK_CITY_3             = 53063, // 5 points
    GAME_EVENT_BLACK_CITY_4             = 53064, // 10 points
    GAME_EVENT_TIRION_FOUND             = 50027,
    GAME_EVENT_KROSUS_SLAIN             = 44669,
    GAME_EVENT_GULDAN_CONFRONTED        = 44826
};

enum BrokenShoreCreatureIds
{
    // The Alliance's leaders, who fight alongside players
    NPC_LADY_JAINA_PROUDMOORE           = 90714,
    NPC_GENN_GREYMANE                   = 90717,

    // Gelbin Mekkatorque and the forces that are with King Varian Wrynn, along with more of those that land
    NPC_GELBIN_MEKKATORQUE              = 90716,
    NPC_ALLIANCE_PRIEST                 = 92074,
    NPC_GNOMEREGAN_TINKERER             = 92122,
    NPC_GNOMEREGAN_TINKERER_2           = 91949,
    NPC_GNOMEREGAN_TINKERER_3           = 110631,
    NPC_GNOMEREGAN_TINKERER_4           = 110632,
    NPC_STORMWIND_KNIGHT_1              = 94209,
    NPC_STORMWIND_KNIGHT_2              = 97503,
    NPC_STORMWIND_KNIGHT_3              = 110633,
    NPC_STORMWIND_KNIGHT_4              = 110634,
    NPC_STORMWIND_PRIEST                = 110628,
    NPC_VINDICATOR                      = 114469,
    NPC_STORMWIND_GUARD                 = 92123,

    // Raze the Black City: what players can drive and fire through the city
    NPC_UNATTENDED_CANNON               = 100959,
    NPC_GENERAL_PURPOSE_BUNNY           = 55091,

    // Raze the Black City: caged in the city
    NPC_ARGENT_DAWNBRINGER_1            = 94223,
    NPC_ARGENT_DAWNBRINGER_2            = 97502,

    // The forces that land with them
    NPC_KIRIN_TOR_BATTLE_MAGE_1         = 91353,
    NPC_KIRIN_TOR_BATTLE_MAGE_2         = 97496,
    NPC_KIRIN_TOR_BATTLE_MAGE_3         = 110629,
    NPC_KIRIN_TOR_BATTLE_MAGE_4         = 110630,
    NPC_GILNEAN_ROYAL_GUARD             = 97486,
    NPC_GILNEAN_ROYAL_GUARD_2           = 93219,
    NPC_GILNEAN_ROYAL_GUARD_WORGEN_1    = 101056, // these two are worgen from the start
    NPC_GILNEAN_ROYAL_GUARD_WORGEN_2    = 101057,
    NPC_IRONFORGE_CANNONEER             = 92586,
    NPC_ALLIANCE_CANNON                 = 92061,
    NPC_GILNEAN_DRUID                   = 110627,
    NPC_DARNASSUS_SENTINEL              = 114466,

    // Storm the Beach (Alliance)
    NPC_FELSTALKER_DREADHOUND           = 90686,
    NPC_FEL_LORD_KURDUZ                 = 91588,
    NPC_ANCHORING_CRYSTAL               = 91704, // circles a Spire of Woe; three of them hold it in place
    NPC_FEL_LORD_RAKKAN                 = 109586,
    NPC_FEL_LORD_ZARDAK                 = 109587,
    NPC_FELGUARD_LEGIONNAIRE_1          = 109591,
    NPC_FELGUARD_LEGIONNAIRE_2          = 109592,
    NPC_FELGUARD_LEGIONNAIRE_3          = 109604,

    // Defeat the Commander (Alliance)
    NPC_DREAD_COMMANDER_ARGANOTH        = 90705,
    NPC_FELBLAZE_INFERNAL               = 93060, // called down by him

    // Find Varian (Alliance)
    NPC_KING_VARIAN_WRYNN               = 90713,
    NPC_COMMAND_SHIP                    = 101103, // fires the Hellfire Cannons, and is there at the end

    // Destroy the Portal (Alliance)
    NPC_EREDAR_CHAOS_GUARD              = 90525, // one at each Shielded Anchor, which it shields
    NPC_MOARG_PAINBRINGER_PORTAL        = 92564, // comes out of the portal
    NPC_SHIELDED_ANCHOR                 = 101667,

    // Raze the Black City (Alliance)
    NPC_INFERNAL_SIEGEBREAKER           = 91967,
    NPC_FELGUARD_INVADER                = 91970,
    NPC_LIVING_FELBLAZE                 = 94189,
    NPC_BURNING_SENTRY                  = 94190,
    NPC_BURNING_TERRORHOUND             = 94191,
    NPC_SOULBOUND_DESTRUCTOR            = 97510,
    NPC_MOTHER_VIRILA                   = 100621,
    NPC_MOARG_PAINBRINGER               = 102701,
    NPC_WRATHGUARD_DREADBLADE           = 102702,
    NPC_FEL_LORD_DUKAZ                  = 102703,
    NPC_FEL_LORD_ZARNOZ                 = 102704,
    NPC_FEL_LORD_RAKAZ                  = 102705,
    NPC_GRINNING_SHADOWSTALKER          = 102706,
    NPC_FELFIRE_IMP                     = 103896,
    NPC_FIERY_TRICKSTER                 = 103897,
    NPC_SHADOWFLAME_IMP                 = 103899,
    NPC_MALIFICUS                       = 110614,
    NPC_FELFIRE_IMP_2                   = 90506,
    NPC_FELSLAG_IMP                     = 102696,
    NPC_ANCHORING_CRYSTAL_CITY          = 110618, // three of them hold a cannon of the Legion's
    NPC_DARK_WORSHIPPER                 = 110616,
    NPC_SHADOWSWORN_HARBINGER           = 110617,

    // The Highlord (Alliance). The Horde's leaders watch from a ledge of their own across the pool.
    NPC_HIGHLORD_TIRION_FORDRING        = 91951,
    NPC_LADY_SYLVANAS_WINDRUNNER        = 90709,
    NPC_THRALL                          = 90711,
    NPC_BAINE_BLOODHOOF                 = 90710,
    NPC_VOLJIN                          = 90708,

    // The Horde's own landing, on the beach south of the Alliance's, and those who storm it
    NPC_DARKSPEAR_HEADHUNTER            = 93704,
    NPC_BILGEWATER_BLASTMASTER          = 112921,
    NPC_SILVERMOON_BLOOD_KNIGHT         = 114479,
    NPC_EARTHEN_RING_SHAMAN_1           = 90712,
    NPC_EARTHEN_RING_SHAMAN_2           = 97521,
    NPC_HORDE_PRIEST                    = 112879,
    NPC_FEL_COMMANDER_AZGALOR           = 93719,

    // Krosus (Alliance)
    NPC_KROSUS                          = 90544,
    NPC_FEL_LAVA                        = 113129, // in the pool, sends demons to the Alliance's ledge

    // Stop Gul'dan (Alliance). His demons are in creature_summon_groups; these are those who speak.
    NPC_GULDAN                          = 94276,
    NPC_LORD_JARAXXUS                   = 105179,
    NPC_BRUTALLUS                       = 91902,
    NPC_TICHONDRIUS_THE_DARKENER        = 90688,

    NPC_FINALE_KILL_CREDIT              = 90918, // quest objective "Broken Shore assaulted"
    NPC_CAPTAIN_ANGELICA                = 108920 // Stormwind Harbor, quest objective "Ship taken to the Broken Shore"
};

enum BrokenShoreGameObjectIds
{
    // The Broken Shore: the ships that bring both sides to the beach
    GO_ALLIANCE_BATTLESHIP              = 251513,
    GO_HORDE_BATTLESHIP                 = 254124,

    // Storm the Beach. Which of the templates of that name Blizzard spawns is not known
    GO_SPIRE_OF_WOE                     = 240194,

    GO_LEGION_SIEGE_CANNON              = 240214,

    // The Black City's portals, each of which a Shielded Anchor keeps open
    GO_LEGION_PORTAL_1                  = 254015,
    GO_LEGION_PORTAL_2                  = 254016,
    GO_LEGION_PORTAL_3                  = 254017,
    GO_LEGION_PORTAL_4                  = 254018,

    // The bridges over the gaps: Jaina's of ice and Thrall's of earth. The model of either draws nothing, what is
    // seen is a spell visual.
    GO_BRIDGE_JAINA                     = 242549,
    GO_BRIDGE_THRALL                    = 254234
};

enum BrokenShoreSpells
{
    // Genn Greymane's: every ally within 300 yards deals and heals more and has more health, more
    // so each time he casts it
    SPELL_FOR_THE_ALLIANCE              = 185265,

    // "Felsoul Inferno": the beam that a Spire of Woe channels at its target on the ground. The other is what
    // it does there every second.
    SPELL_FELSOUL_INFERNO               = 183673,

    SPELL_ATTACK_ME_COSMETIC            = 182424, // the arrow over an Anchoring Crystal
    SPELL_SPIRE_VISUAL                  = 217980, // the runes around a Spire of Woe
    SPELL_RIDE_ANCHOR_VEHICLE           = 218009,
    SPELL_CANNONBALL                    = 198935, // the Alliance's cannons on the beach
    SPELL_HOLY_CHANNELING               = 51361,  // the Alliance Priests who do not fight

    // "Worgen Transform": Genn Greymane and the Gilnean Royal Guards take their other form before the charge
    SPELL_WORGEN_TRANSFORM_GENN         = 199256,
    SPELL_WORGEN_TRANSFORM_GUARD_1      = 199240,
    SPELL_WORGEN_TRANSFORM_GUARD_2      = 199241,

    // Dread Commander Arganoth
    SPELL_SUMMON_FELBLAZE_INFERNAL      = 183956,
    SPELL_FEL_CRACK                     = 200465,
    SPELL_BIG_BOSS_LAND                 = 200460, // what is seen where he lands

    // Find Varian, which these spells call stage 2. A player has the stage's cutscene for as long as
    // "Stage 2 Scene" is on them. The other two are what the cutscene asks for while it plays: a look at
    // Varian's forces, and to be taken to the hilltop it looks out from. Where that look goes and where the
    // hilltop is, is in spell_target_position.
    SPELL_STAGE_2_SCENE                 = 218626,
    SPELL_STAGE_2_FAR_SIGHT             = 218636,
    SPELL_STAGE_2_TELEPORT              = 227791,

    // The cutscene of the ship leaving Stormwind Harbor, for as long as the aura is on a player
    SPELL_LEAVE_FOR_BROKEN_SHORE_SCENE  = 216356,

    // The ride on that ship: the cutscene of the Legion firing at the fleet. The cutscene of the landing asks for
    // the other two: a player who has "Phase Update" does not see the ships from then on, and "Stage 1 Port" takes
    // the player to the ship's wreck on the beach.
    SPELL_CANNONBALLS_SCENE             = 183341,
    SPELL_LANDED_PHASE_UPDATE           = 217781,
    SPELL_STAGE_1_PORT                  = 199358,

    // The cutscene that plays when the Black City has been razed, for as long as the aura is on a player
    SPELL_STAGE_3_SCENE                 = 181926,

    SPELL_SUMMON_ICE                    = 220571, // Jaina, as her bridges of ice form
    SPELL_SUMMON_EARTH                  = 224826, // Thrall, as his bridges of earth form

    // Gul'dan holds Tirion over the pool with the first, over and over
    SPELL_FEL_CHAINS                    = 186589,

    // Krosus rises from the pool with the first and breathes on Tirion with the second, whose own part in it is
    // the third. He sinks back with the last.
    SPELL_KROSUS_EMERGE                 = 208495,
    SPELL_BAD_BREATH_KROSUS             = 184464,
    SPELL_BAD_BREATH_TIRION             = 208504,
    SPELL_KROSUS_SUBMERGE               = 224051,

    SPELL_KROSUS_SLAM                   = 183393,
    SPELL_KROSUS_FEL_BEAM               = 221090,
    SPELL_KROSUS_FEL_STORM              = 221080, // where it comes down is in spell_target_position
    SPELL_ORB_OF_DESTRUCTION            = 183498,

    // What the Fel Lava in the pool sends at the ledge. Where they land is in spell_target_position.
    SPELL_SUMMON_FIRE_DOGS              = 225164,
    SPELL_SUMMON_FIRE_ELEMENTALS        = 225170,
    SPELL_SUMMON_FIRE_LORD              = 225172,

    // The Command Ship over the way to Varian fires with these three for as long as they last. Where the shots
    // go is in spell_target_position.
    SPELL_HELLFIRE_CANNONS_PERIODIC_1   = 183675,
    SPELL_HELLFIRE_CANNONS_PERIODIC_2   = 200462,
    SPELL_HELLFIRE_CANNONS_PERIODIC_3   = 200464,

    // Destroy the Portal. An Eredar Chaos Guard channels it on its Shielded Anchor, which nothing harms
    // while it lasts. The spell was made with the scenario's others; that the guards are who casts it,
    // and that they fight once they are attacked, is from videos of the retail scenario.
    SPELL_CHAOS_SHIELD                  = 181545,
    SPELL_CHAOS_BOLT                    = 211571,
    SPELL_PORTAL_SPAWNED_DEMON_VISUAL   = 200312, // how demons appear

    // Raze the Black City
    SPELL_GATEWAY_DESTRUCTION_VISUAL    = 185595, // where the demons' portal is, as it falls
    SPELL_SIEGE_CANNON                  = 183699,
    SPELL_CHARM_RESCUE                  = 199815, // an Argent Dawnbringer who has been freed, on the player to follow
    SPELL_LEGION_BYE                    = 208511, // the demons who are left when the city has been razed

    // Stop Gul'dan
    SPELL_GAZE_OF_SARGERAS              = 181559, // kills a player who comes too near to the portal
    SPELL_SUMMONING_VISUAL              = 182742, // Gul'dan, as his demons come
    SPELL_FINALE_SHIP_VFX               = 181979, // the Command Ships that come
    SPELL_LASER_FROM_SPACE              = 183746, // and what they fire

    // "Broken Shore Complete": how the scenario ends for a player. It gives the credit for the quest's
    // objective "Broken Shore assaulted", plays the cinematic of Varian's fall, takes the player out of
    // combat and lets nothing harm them for five minutes.
    SPELL_BROKEN_SHORE_COMPLETE         = 208513,

    // The Alliance's forces: what their casters cast all the time
    SPELL_WRATH                         = 171773, // Gilnean Druid
    SPELL_FROSTFIRE_BOLT                = 199219, // Kirin Tor Battle-Mage
    SPELL_SHOOT                         = 185857, // Ironforge Cannoneer
    SPELL_ZAPMASTER_9000                = 183621, // Gnomeregan Tinkerer
    SPELL_HOLY_SMITE                    = 172673, // Alliance Priest

    // And what they and the leaders cast now and then
    SPELL_ARCANE_MISSILES               = 191293,
    SPELL_REJUVENATION                  = 172819,
    SPELL_HEAL                          = 172816,
    SPELL_LEAPING_RUSH                  = 200396,
    SPELL_SWIPE                         = 200397,
    SPELL_CRUSADER_STRIKE               = 171919,
    SPELL_SHIELD_BLOCK                  = 32587,
    SPELL_GLACIAL_SPIKE                 = 199509, // Lady Jaina Proudmoore
    SPELL_WHIRLWIND                     = 41056,  // King Varian Wrynn
    SPELL_THUNDERCLAP                   = 84622,  // Gelbin Mekkatorque and Baine Bloodhoof

    // The same for the Horde's
    SPELL_LIGHTNING_BOLT                = 224721, // Thrall and the Earthen Ring Shaman
    SPELL_LAVA_BURST                    = 224722,
    SPELL_COMMAND_LIGHTNING             = 167014, // Thrall
    SPELL_COMMAND_EARTH                 = 199207,
    SPELL_CLEAVE                        = 178532, // Vol'jin
    SPELL_DARK_SHOT                     = 224782, // Lady Sylvanas Windrunner

    SPELL_AZGALOR_FEL_CRACK             = 224907,
    SPELL_SIEGE_CANNON_HORDE            = 224969  // the Legion's cannons in the Horde's part of the Black City
};

// What the leaders and their enemies say to each other. The lines and who speaks them are in the database.
enum BrokenShoreConversations
{
    // The Broken Shore, on the ship
    CONVERSATION_SHIP_1                 = 923,
    CONVERSATION_SHIP_2                 = 924,
    CONVERSATION_SHIP_3                 = 925,

    // Storm the Beach
    CONVERSATION_CHARGE                 = 951,
    CONVERSATION_CRYSTALS               = 949,
    CONVERSATION_FIRST_SPIRE            = 950,
    CONVERSATION_FIRST_SPIRE_ARGANOTH   = 2864,
    CONVERSATION_SECOND_SPIRE           = 952,
    CONVERSATION_SECOND_SPIRE_ARGANOTH  = 2865,

    // Defeat the Commander
    CONVERSATION_ARGANOTH_COMES         = 953,
    CONVERSATION_ARGANOTH_LANDS         = 954,

    // Find Varian
    CONVERSATION_ARGANOTH_SLAIN         = 958,
    CONVERSATION_AROUND_THIS_HILL       = 959,
    CONVERSATION_ON_THE_HILLTOP         = 960,

    // Destroy the Portal
    CONVERSATION_VARIAN_FOUND           = 1042,
    CONVERSATION_FOCUS_ON_THE_CRYSTALS  = 1043,

    // Raze the Black City
    CONVERSATION_PORTAL_DESTROYED       = 1751,
    CONVERSATION_AT_THE_GATE            = 1750,

    // The Highlord
    CONVERSATION_TIRION                 = 1788,
    CONVERSATION_TIRION_FALLS           = 1794,

    // Krosus: as he leaves the Alliance, leaves the Horde, leaves the Alliance again and dies
    CONVERSATION_KROSUS_TO_THE_HORDE    = 3581,
    CONVERSATION_KROSUS_TO_THE_ALLIANCE = 3582,
    CONVERSATION_KROSUS_TO_THE_HORDE_2  = 3583,
    CONVERSATION_KROSUS_SLAIN           = 3584,

    // Stop Gul'dan
    CONVERSATION_ACROSS_THE_CHASM       = 3585,
    CONVERSATION_FIRST_ROW_FALLEN       = 3591
};

// CreatureDisplayInfo.db2
enum BrokenShoreDisplays
{
    DISPLAY_INVISIBLE                   = 11686
};

// Spawn IDs
enum BrokenShoreSpawnIds
{
    SPAWN_ID_LEGION_GATEWAY             = 14600409,
    SPAWN_ID_LEGION_GATEWAY_HORDE       = 14601503,

    // The Horde's beach. The spires are in the order in which they fall, each with three crystals of its own.
    SPAWN_ID_BEACH_THRALL               = 14601500,
    SPAWN_ID_BEACH_VOLJIN               = 14601501,
    SPAWN_ID_AZGALOR                    = 14601502,
    SPAWN_ID_HORDE_SPIRE                = 14601500,
    SPAWN_ID_HORDE_CRYSTAL              = 14601540,

    // Inland, where the Horde's other two leaders are, and the cannons in the order in which they fall
    SPAWN_ID_INLAND_SYLVANAS            = 14601640,
    SPAWN_ID_INLAND_BAINE               = 14601641,
    SPAWN_ID_HORDE_SIEGE_CANNON         = 14601510,

    // The Alliance's ship, in the transports table, where an id has to fit in 20 bits, and those of its crew who do
    // something during the ride
    SPAWN_ID_ALLIANCE_BATTLESHIP        = 1460,
    SPAWN_ID_SHIP_CAPTAIN_ANGELICA      = 14600710,
    SPAWN_ID_SHIP_FIRST_MATE_TIDESONG   = 14600711,
    SPAWN_ID_SHIP_LORCAN_FLINTEDGE      = 14600712,
    SPAWN_ID_SHIP_DECK_HAND             = 14600713
};

// scene_template
enum BrokenShoreScenes
{
    // "Broken Shore Scenario - Alliance - Intro", the landing. The ID is made up: no spell of the client's plays it.
    SCENE_BROKEN_SHORE_ALLIANCE_INTRO   = 14800002
};

// Movie.db2
enum BrokenShoreMovies
{
    MOVIE_BROKEN_SHORE_ALLIANCE         = 487 // what "Broken Shore Complete" plays
};

// creature_text groups of the Alliance's leaders. Group 0 is the same for both.
enum BrokenShoreLeaderTexts
{
    SAY_LEADER_IN_A_FIGHT               = 0,

    SAY_JAINA_REINFORCEMENTS            = 1,
    SAY_JAINA_NOW_OR_NEVER              = 2,
    SAY_JAINA_IVE_GOT_THIS              = 14,

    SAY_GENN_JUST_IN_TIME               = 1,
    SAY_GENN_CHARGE                     = 2
};

// creature_text groups of King Varian Wrynn
enum BrokenShoreVarianTexts
{
    SAY_VARIAN_HALFWAY_THERE            = 5,
    SAY_VARIAN_IN_A_FIGHT               = 6,
    SAY_VARIAN_BRACE_YOURSELVES         = 12,
    SAY_VARIAN_NOWHERE_TO_RUN           = 21,
    SAY_VARIAN_HOLD_STEADY              = 22,
    SAY_VARIAN_CUT_YOU_DOWN             = 24
};

// creature_text groups of Highlord Tirion Fordring, Gul'dan and Krosus
enum BrokenShoreTirionTexts
{
    SAY_TIRION_THE_LIGHT_WILL           = 1,

    SAY_GULDAN_DESTROY_HIM              = 1,
    SAY_GULDAN_DESTROY_THEM             = 3,
    SAY_GULDAN_WITNESS_THE_MIGHT        = 4,
    SAY_GULDAN_DO_YOU_SEE_NOW           = 6,
    SAY_GULDAN_NOW_YOU_WILL_FALL        = 7,

    SAY_KROSUS_YOU_WILL_KNOW_FEAR       = 0,

    // Lord Jaraxxus, Brutallus and Tichondrius each have one line, before Gul'dan
    SAY_LEGION_LORD_RETURNS             = 0
};

// creature_text groups of Gelbin Mekkatorque. Group 0 is SAY_LEADER_IN_A_FIGHT.
enum BrokenShoreGelbinTexts
{
    SAY_GELBIN_HOW_TO_GET_ACROSS        = 2
};

// What the instance script and others have creatures do; the first three are Dread Commander Arganoth's
enum BrokenShoreActions
{
    ACTION_ARGANOTH_FLY_TO_THE_BEACH    = 1,
    ACTION_ARGANOTH_LAND                = 2,
    ACTION_ARGANOTH_FIGHT               = 5,

    // What a Legion Cage has the Argent Dawnbringer inside it do when a player opens it
    ACTION_DAWNBRINGER_FREED            = 3,

    // What the instance script has Krosus do when Gul'dan has sent him: go to the Alliance's ledge and fight
    ACTION_KROSUS_ADVANCE               = 4,

    // What the instance script has Genn Greymane and the Gilnean Royal Guards do before the charge
    ACTION_WORGEN_FORM                  = 6,

    // What Krosus has the Fel Lava do as he goes to the Horde and when he dies
    ACTION_FEL_LAVA_SEND_DEMONS         = 7,
    ACTION_FEL_LAVA_END                 = 8,

    // What the instance script has Fel Commander Azgalor do: come down to the Horde's beach and fight
    ACTION_AZGALOR_ADVANCE              = 9
};

// The faction of the scenario's demons
enum BrokenShoreFactions
{
    FACTION_BROKEN_SHORE_DEMONS         = 2780
};

// Creatures the instance script keeps track of (ObjectData), what it can be asked with GetData and what it can
// be told with SetGuidData
enum BrokenShoreDataTypes
{
    DATA_KING_VARIAN_WRYNN              = 0,
    DATA_HIGHLORD_TIRION_FORDRING       = 1,
    DATA_GULDAN                         = 2,
    DATA_LADY_JAINA_PROUDMOORE          = 3,
    DATA_GENN_GREYMANE                  = 4,
    DATA_DREAD_COMMANDER_ARGANOTH       = 5,

    // Whether the Alliance's forces are to charge (1) or to stay where they are (0)
    DATA_ALLIANCE_FORCES_CHARGING       = 6,

    // Whether Dread Commander Arganoth has come down on the beach and can be fought (1) or not yet (0)
    DATA_COMMANDER_ARRIVED              = 7,

    // Told with a player's GUID: the cutscene of "Find Varian" is over for that player
    DATA_PLAYER_LEFT_FIND_VARIAN_SCENE  = 8,

    // Where the Alliance's forces gather while they charge and have no one to fight (BrokenShoreRallyPoints)
    DATA_ALLIANCE_RALLY_POINT           = 9,

    DATA_GELBIN_MEKKATORQUE             = 10,

    // Told by a Legion Cage: a player has opened it and freed the Argent Dawnbringer inside. The Dawnbringer is told
    // with the player's GUID, and asked whether it has been freed (GetData) and which player it follows (GetGUID).
    DATA_DAWNBRINGER_FREED              = 11,

    // Told with a player's GUID: the cutscene after "Raze the Black City" is over for that player
    DATA_PLAYER_LEFT_BLACK_CITY_SCENE   = 12,

    DATA_LADY_SYLVANAS_WINDRUNNER       = 13,
    DATA_THRALL                         = 14,
    DATA_KROSUS                         = 15,

    // Set to the ID of a conversation: every player hears it
    DATA_START_CONVERSATION             = 16,

    // Whether those that land have taken their worgen form (1) or not yet (0)
    DATA_WORGEN_FORM                    = 17,

    // Whether the last conversation is still being spoken (1) or not (0)
    DATA_CONVERSATION_PLAYING           = 18,

    // Where the Horde fights on its beach and inland (BrokenShoreHordeFronts)
    DATA_HORDE_BEACH_FRONT              = 19,
    DATA_HORDE_INLAND_FRONT             = 20
};

enum BrokenShoreRallyPoints
{
    RALLY_POINT_NONE                    = 0,
    RALLY_POINT_HILLTOP                 = 1, // between the beach and King Varian Wrynn
    RALLY_POINT_VARIAN                  = 2, // where Varian fights before the portal
    RALLY_POINT_ANCHORS                 = 3, // among the Shielded Anchors of "Destroy the Portal"
    RALLY_POINT_PORTAL_DESTROYED        = 4, // where they fall back to when the portal is destroyed
    RALLY_POINT_BLACK_CITY_GATE         = 5, // before the gate of the Black City
    RALLY_POINT_BLACK_CITY              = 6, // the same place, but they go for the demons all over the city
    RALLY_POINT_TIRION                  = 7, // the ledge before the pool that Tirion hangs over
    RALLY_POINT_GULDAN                  = 8, // before Gul'dan, on the height above the pool
    RALLY_POINT_MAX
};

struct BrokenShoreRallyPoint
{
    float X;
    float Y;
    float Z;
    float JoinDistance;  // how far from it a fighter may be to belong to it; those left on the beach do not cross the island
    float FightDistance; // how far around itself a fighter that belongs to it looks for demons
};

// The places are from a retail sniff (12.1.7.71586): the middle of where the leaders go at each stage. Before
// the gate of the Black City it is a few yards back from that, to keep them off the cage there, and they do not
// look far for demons from it: the city's first are 50 yards on. Where they fight in the city is in
// BlackCityFronts.
static constexpr BrokenShoreRallyPoint AllianceRallyPoints[RALLY_POINT_MAX] =
{
    {    0.0f,    0.0f,  0.0f,   0.0f,   0.0f },
    {  820.0f, 2165.0f, 86.0f, 400.0f,  30.0f },
    { 1115.0f, 2472.0f, 37.5f, 480.0f,  45.0f },
    { 1188.6f, 2454.1f, 36.2f, 200.0f,  45.0f },
    { 1162.1f, 2427.0f, 34.0f, 200.0f,  45.0f },
    { 1110.8f, 2336.7f, 20.2f, 250.0f,  30.0f },
    { 1108.1f, 2332.5f, 20.1f, 400.0f, 250.0f },
    { 1500.0f, 1815.0f, 37.4f, 500.0f,  60.0f },
    { 1616.0f, 1712.0f, 77.5f, 350.0f,  60.0f }
};

// Where each of the leaders stands at those places, from the same sniff
struct BrokenShoreLeaderPlace
{
    uint32 RallyPoint;
    uint32 Entry;
    float X;
    float Y;
    float Z;
};

static constexpr BrokenShoreLeaderPlace AllianceLeaderPlaces[] =
{
    { RALLY_POINT_HILLTOP,          NPC_LADY_JAINA_PROUDMOORE,  827.0f, 2167.0f, 86.0f },
    { RALLY_POINT_HILLTOP,          NPC_GENN_GREYMANE,          823.0f, 2178.0f, 86.0f },
    { RALLY_POINT_VARIAN,           NPC_LADY_JAINA_PROUDMOORE, 1112.0f, 2467.0f, 36.5f },
    { RALLY_POINT_VARIAN,           NPC_GENN_GREYMANE,         1118.0f, 2478.0f, 38.0f },
    { RALLY_POINT_PORTAL_DESTROYED, NPC_KING_VARIAN_WRYNN,     1166.0f, 2424.0f, 34.0f },
    { RALLY_POINT_PORTAL_DESTROYED, NPC_LADY_JAINA_PROUDMOORE, 1159.0f, 2425.0f, 34.0f },
    { RALLY_POINT_PORTAL_DESTROYED, NPC_GENN_GREYMANE,         1162.0f, 2428.5f, 34.0f },
    { RALLY_POINT_PORTAL_DESTROYED, NPC_GELBIN_MEKKATORQUE,    1158.5f, 2431.0f, 34.0f },
    { RALLY_POINT_BLACK_CITY_GATE,  NPC_KING_VARIAN_WRYNN,     1104.0f, 2329.5f, 20.2f },
    { RALLY_POINT_BLACK_CITY_GATE,  NPC_LADY_JAINA_PROUDMOORE, 1105.0f, 2340.0f, 20.2f },
    { RALLY_POINT_BLACK_CITY_GATE,  NPC_GENN_GREYMANE,         1108.0f, 2336.0f, 20.2f },
    { RALLY_POINT_BLACK_CITY_GATE,  NPC_GELBIN_MEKKATORQUE,    1111.0f, 2345.0f, 20.5f },
    { RALLY_POINT_TIRION,           NPC_KING_VARIAN_WRYNN,     1494.0f, 1812.0f, 37.4f },
    { RALLY_POINT_TIRION,           NPC_LADY_JAINA_PROUDMOORE, 1499.0f, 1816.0f, 37.4f },
    { RALLY_POINT_TIRION,           NPC_GENN_GREYMANE,         1508.0f, 1814.0f, 37.4f },
    { RALLY_POINT_TIRION,           NPC_GELBIN_MEKKATORQUE,    1505.0f, 1809.0f, 37.4f },
    { RALLY_POINT_GULDAN,           NPC_KING_VARIAN_WRYNN,     1609.0f, 1710.0f, 77.5f },
    { RALLY_POINT_GULDAN,           NPC_LADY_JAINA_PROUDMOORE, 1621.0f, 1717.0f, 77.5f },
    { RALLY_POINT_GULDAN,           NPC_GENN_GREYMANE,         1618.0f, 1714.5f, 77.5f },
    { RALLY_POINT_GULDAN,           NPC_GELBIN_MEKKATORQUE,    1617.0f, 1709.0f, 77.5f }
};

// The Alliance sees the Horde storm its own beach and its leaders make their way inland. They do so by themselves:
// nothing that dies there counts for the scenario of the Alliance.
enum BrokenShoreHordeFronts
{
    HORDE_FRONT_NONE                    = 0, // they stay where they are
    HORDE_FRONT_FIRST_SPIRE             = 1,
    HORDE_FRONT_SECOND_SPIRE            = 2,
    HORDE_FRONT_THIRD_SPIRE             = 3,
    HORDE_FRONT_BEACH                   = 4, // when no spire stands any more
    HORDE_FRONT_PORTAL                  = 5, // among the Shielded Anchors of the Horde's portal
    HORDE_FRONT_MAX
};

// From a retail sniff (12.1.7.71586), as are the others
static constexpr BrokenShoreRallyPoint HordeFronts[HORDE_FRONT_MAX] =
{
    {    0.0f,    0.0f,  0.0f,   0.0f,  0.0f },
    {  640.0f, 1897.0f,  2.2f, 150.0f, 35.0f },
    {  640.0f, 1946.0f,  2.6f, 150.0f, 35.0f },
    {  630.0f, 1858.0f,  1.9f, 150.0f, 40.0f },
    {  620.0f, 1914.0f,  1.9f, 150.0f, 90.0f },
    { 1057.0f, 1848.0f, 28.0f, 100.0f, 45.0f }
};

// Whether something is on the Horde's side of the island, up to the end of the Black City
inline bool IsOnTheHordesSide(Position const* where)
{
    return where->GetPositionX() < 1300.0f && where->GetPositionY() < 2000.0f;
}

// The middle of the gateway into the Black City, from the same videos. The forces that gathered before the
// gate go through it when they are sent into the city; the nearest demon is over a hill otherwise.
static constexpr BrokenShoreRallyPoint BlackCityGateway = { 1093.4f, 2325.3f, 20.2f, 0.0f, 0.0f };

// Where the forces fight in the Black City, one after the other, and how far around each. From a retail sniff
// (12.1.7.71586): the middle of where the leaders were for a while each time. They go to the first that still has demons.
static constexpr BrokenShoreRallyPoint BlackCityFronts[] =
{
    { 1055.0f, 2247.0f, 11.0f, 0.0f, 32.0f },
    { 1045.0f, 2210.0f,  6.0f, 0.0f, 32.0f },
    { 1080.0f, 2188.0f,  6.0f, 0.0f, 32.0f },
    { 1114.0f, 2242.0f, 11.0f, 0.0f, 32.0f },
    { 1132.0f, 2222.0f,  9.0f, 0.0f, 35.0f },
    { 1180.0f, 2212.0f, 10.0f, 0.0f, 35.0f },
    { 1217.0f, 2212.0f, 12.0f, 0.0f, 32.0f },
    { 1255.0f, 2212.0f, 12.0f, 0.0f, 40.0f },
    { 1300.0f, 2215.0f, 14.0f, 0.0f, 40.0f }
};

// The ways the leaders take from place to place, from the same sniff. A fighter joins one at the first place on
// it that is nearer to where it goes than the fighter itself, so every place is nearer than the one before.
static constexpr BrokenShoreRallyPoint HilltopWay[] =
{
    { 567.0f, 2059.0f,  3.0f, 0.0f, 0.0f },
    { 588.0f, 2047.0f,  8.0f, 0.0f, 0.0f },
    { 606.0f, 2050.0f, 10.0f, 0.0f, 0.0f },
    { 677.0f, 2052.0f, 36.0f, 0.0f, 0.0f },
    { 716.0f, 2065.0f, 49.0f, 0.0f, 0.0f },
    { 760.0f, 2062.0f, 60.0f, 0.0f, 0.0f },
    { 786.0f, 2085.0f, 64.0f, 0.0f, 0.0f },
    { 802.0f, 2125.0f, 73.0f, 0.0f, 0.0f }
};

static constexpr BrokenShoreRallyPoint VarianWay[] =
{
    {  860.0f, 2227.0f, 74.0f, 0.0f, 0.0f },
    {  879.0f, 2255.0f, 68.0f, 0.0f, 0.0f },
    {  895.0f, 2279.0f, 62.0f, 0.0f, 0.0f },
    {  899.0f, 2306.0f, 59.0f, 0.0f, 0.0f },
    {  924.0f, 2336.0f, 53.0f, 0.0f, 0.0f },
    {  925.0f, 2365.0f, 50.0f, 0.0f, 0.0f },
    {  955.0f, 2381.0f, 47.0f, 0.0f, 0.0f },
    {  989.0f, 2389.0f, 41.0f, 0.0f, 0.0f },
    { 1020.0f, 2396.0f, 35.0f, 0.0f, 0.0f },
    { 1051.0f, 2419.0f, 30.0f, 0.0f, 0.0f },
    { 1083.0f, 2436.0f, 31.0f, 0.0f, 0.0f }
};

static constexpr BrokenShoreRallyPoint BlackCityGateWay[] =
{
    { 1159.8f, 2403.9f, 31.1f, 0.0f, 0.0f },
    { 1145.0f, 2377.0f, 25.0f, 0.0f, 0.0f },
    { 1124.1f, 2357.8f, 20.9f, 0.0f, 0.0f }
};

// From the far end of Jaina's first bridge through the crevasse
static constexpr BrokenShoreRallyPoint TirionWay[] =
{
    { 1414.0f, 2041.0f, 29.0f, 0.0f, 0.0f },
    { 1423.0f, 2001.0f, 26.0f, 0.0f, 0.0f },
    { 1446.0f, 1955.0f, 29.0f, 0.0f, 0.0f },
    { 1492.0f, 1920.0f, 35.0f, 0.0f, 0.0f },
    { 1502.0f, 1887.0f, 39.0f, 0.0f, 0.0f },
    { 1494.0f, 1848.0f, 37.0f, 0.0f, 0.0f }
};

// From the far end of the second up to the tomb
static constexpr BrokenShoreRallyPoint GuldanWay[] =
{
    { 1572.0f, 1756.0f, 62.0f, 0.0f, 0.0f },
    { 1593.0f, 1744.0f, 74.0f, 0.0f, 0.0f }
};

// The ways the forces take over Jaina's bridges of ice: the foot of the bridge, and the middle of its deck
// every ten yards along it. The deck rises in a curve; its heights are those of the model. The first bridge
// leads from the edge of the Black City to the crevasse.
static constexpr BrokenShoreRallyPoint HighlordBridgeWay[] =
{
    { 1412.9f, 2138.0f, 21.8f, 0.0f, 0.0f },
    { 1416.4f, 2127.0f, 22.9f, 0.0f, 0.0f },
    { 1419.3f, 2117.4f, 27.9f, 0.0f, 0.0f },
    { 1422.2f, 2107.9f, 32.4f, 0.0f, 0.0f },
    { 1425.0f, 2098.8f, 35.0f, 0.0f, 0.0f },
    { 1426.0f, 2090.5f, 36.9f, 0.0f, 0.0f },
    { 1421.0f, 2081.0f, 37.0f, 0.0f, 0.0f }
};

// The second leads from the ledge before the pool to the slope below the height Gul'dan stands on
static constexpr BrokenShoreRallyPoint GuldanBridgeWay[] =
{
    { 1523.3f, 1806.2f, 37.3f, 0.0f, 0.0f },
    { 1528.6f, 1795.5f, 38.4f, 0.0f, 0.0f },
    { 1533.2f, 1786.6f, 43.4f, 0.0f, 0.0f },
    { 1537.6f, 1777.7f, 47.9f, 0.0f, 0.0f },
    { 1542.1f, 1768.7f, 50.6f, 0.0f, 0.0f },
    { 1546.5f, 1759.8f, 52.6f, 0.0f, 0.0f },
    { 1549.9f, 1753.0f, 53.0f, 0.0f, 0.0f }
};

// spawn_group_template. Each stage's spawns are one group, spawned when the stage starts.
enum BrokenShoreSpawnGroups
{
    SPAWN_GROUP_STORM_THE_BEACH         = 14601,
    SPAWN_GROUP_DEFEAT_THE_COMMANDER    = 14602,
    SPAWN_GROUP_FIND_VARIAN             = 14603,
    SPAWN_GROUP_DESTROY_THE_PORTAL      = 14604,
    SPAWN_GROUP_RAZE_THE_BLACK_CITY     = 14605,
    SPAWN_GROUP_BLACK_CITY_PRISONERS    = 14625, // of whom those who follow a player outlast the stage
    SPAWN_GROUP_THE_HIGHLORD            = 14606,
    SPAWN_GROUP_KROSUS                  = 14607,
    SPAWN_GROUP_STOP_GULDAN             = 14608,

    // The bridges that Jaina makes are groups of their own, because they stay when their stage ends
    SPAWN_GROUP_BRIDGE_TO_THE_HIGHLORD  = 14609,
    SPAWN_GROUP_BRIDGE_TO_GULDAN        = 14610,

    // So are the Alliance's leaders and the forces that land with them, who go on from stage to stage
    SPAWN_GROUP_ALLIANCE_LEADERS        = 14611,
    SPAWN_GROUP_ALLIANCE_LANDING_FORCE  = 14612,

    // And the Spires of Woe, whose wreckage stays
    SPAWN_GROUP_SPIRES_OF_WOE           = 14613,

    // The Horde's leaders, who are there from "The Highlord" on
    SPAWN_GROUP_HORDE_LEADERS           = 14614,

    // What is on the beach for show and stays there
    SPAWN_GROUP_BEACH_SCENERY           = 14618,

    // The same at Varian's camp and in the crevasse
    SPAWN_GROUP_CAMP_SCENERY            = 14619,
    SPAWN_GROUP_CREVASSE_SCENERY        = 14621,

    // The Command Ship that fires the Hellfire Cannons
    SPAWN_GROUP_COMMAND_SHIP            = 14620,

    // The Horde's landing as the Alliance sees it, Lady Sylvanas Windrunner and Baine Bloodhoof at the Horde's
    // portal, and the Legion's cannons that they destroy in the Black City
    SPAWN_GROUP_HORDE_BEACH             = 14622,
    SPAWN_GROUP_HORDE_INLAND            = 14623,
    SPAWN_GROUP_HORDE_BLACK_CITY        = 14624
};

// creature_summon_groups of the map: the demons that Gul'dan brings before him
enum BrokenShoreSummonGroups
{
    SUMMON_GROUP_FIRST_ROW              = 1,
    SUMMON_GROUP_SECOND_ROW             = 2,
    SUMMON_GROUP_LEGION                 = 3,
    SUMMON_GROUP_LORDS_1                = 4,
    SUMMON_GROUP_LORDS_2                = 5,
    SUMMON_GROUP_LORDS_3                = 6,
    SUMMON_GROUP_LORDS_4                = 7
};

// waypoint_path
enum BrokenShorePaths
{
    PATH_ARGANOTH                       = 14600200,
    PATH_PAINBRINGER                    = 14600408,
    PATH_GULDAN                         = 14600601,
    PATH_HORDE                          = 14601400,
    PATH_THRALL_TO_PORTAL               = 14601500,
    PATH_BAINE_BLACK_CITY               = 14601501,
    PATH_VOLJIN_TO_PORTAL               = 14601502,
    PATH_SYLVANAS_BLACK_CITY            = 14601503
};

// WorldSafeLocs.db2. The "Start" locations are relative to the faction's ship, not to the map.
enum BrokenShoreWorldSafeLocs
{
    WORLD_SAFE_LOC_ALLIANCE_START       = 4981,
    WORLD_SAFE_LOC_ALLIANCE_BEACH       = 5021,
    WORLD_SAFE_LOC_ALLIANCE_PORTAL      = 5024,
    WORLD_SAFE_LOC_ALLIANCE_CITY        = 5025,
    WORLD_SAFE_LOC_ALLIANCE_CREVASSE    = 5026,
    WORLD_SAFE_LOC_ALLIANCE_TOMB        = 5027,

    WORLD_SAFE_LOC_HORDE_START          = 5456,
    WORLD_SAFE_LOC_HORDE_BEACH          = 5682,
    WORLD_SAFE_LOC_HORDE_PORTAL         = 5683,
    WORLD_SAFE_LOC_HORDE_CITY           = 5684,
    WORLD_SAFE_LOC_HORDE_CREVASSE       = 5685,
    WORLD_SAFE_LOC_HORDE_TOMB           = 5686
};

template <class AI, class T>
inline AI* GetBrokenShoreAI(T* obj)
{
    return GetInstanceAI<AI>(obj, BrokenShoreScriptName);
}

#define RegisterBrokenShoreCreatureAI(ai_name) RegisterCreatureAIWithFactory(ai_name, GetBrokenShoreAI)

#endif
