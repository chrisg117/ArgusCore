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

// Map 1522, the warlock's Dreadscar Rift scenario map. It carries two scenarios: 962 "Into the Mouth of the Nether"
// (The New Blood, 40729: Jagganoth's prison and the escape) and 998 "The Heart of the Dreadscar" (40731, the hall's
// claiming). The `scenarios` table holds one per map and difficulty (962); the instance script swaps in 998 for a
// warlock on The Heart of the Dreadscar.
// No spawn data exists for this map: every place is from its doodads (the prison's cages, the fel pits, the finale
// gateway) on the navigation mesh, staged after Wowhead's Destruction acquisition video (3:25-13:10) as the watcher's
// timeline gives it row by row (warlock re-do, 2026-11-10). The layout (the cell, the council's pillars, the archive, Calydus's
// stations) and the cage and release mechanics follow a live realm recording of The New Blood with a map-coordinate
// readout, calibrated against this map (2026-11-15).

#include "ScriptMgr.h"
#include "ConditionMgr.h"
#include "AreaTrigger.h"
#include "AreaTriggerAI.h"
#include "Conversation.h"
#include "Creature.h"
#include "DB2Stores.h"
#include "GameEventSender.h"
#include "GameObject.h"
#include "GameObjectAI.h"
#include "InstanceScenario.h"
#include "Item.h"
#include "InstanceScript.h"
#include "Loot.h"
#include "LootMgr.h"
#include "GameTime.h"
#include "Map.h"
#include "MotionMaster.h"
#include "MoveSplineInit.h"
#include "MoveSplineInitArgs.h"
#include "ObjectAccessor.h"
#include "PhasingHandler.h"
#include "Player.h"
#include <functional>
#include "ScenarioMgr.h"
#include "ScriptedCreature.h"
#include "SpellScript.h"
#include "Random.h"
#include "TaskScheduler.h"
#include "TemporarySummon.h"
#include <algorithm>

#define DataHeader "DreadscarRiftScenario"

namespace DreadscarRiftScenario
{
enum Data
{
    MAP_DREADSCAR_RIFT_SCENARIO         = 1522,

    QUEST_THE_NEW_BLOOD                 = 40729,
    QUEST_THE_HEART_OF_THE_DREADSCAR    = 40731,

    SCENARIO_INTO_THE_MOUTH_OF_THE_NETHER = 962,
    SCENARIO_THE_HEART_OF_THE_DREADSCAR = 998,

    STEP_FAR_FROM_HOME                  = 1944,
    STEP_THE_DREAD_WARDEN               = 1945,
    STEP_THE_SHATTERED_COUNCIL          = 1949,
    STEP_JAILBREAK                      = 1953,
    STEP_THE_PIT_LORDS_SECRETS          = 1950,
    STEP_TO_FIGHT_ANOTHER_DAY           = 1952,

    EVENT_LISTEN_TO_RITSSYN             = 47152,
    EVENT_BESHTAL_ENSLAVED              = 47179,
    EVENT_ESCAPE_THE_JAILER             = 47333,
    EVENT_JUBEKA_FREED                  = 47181,
    EVENT_ZINNIN_FREED                  = 47182,
    EVENT_SHINFEL_FREED                 = 47183,
    EVENT_MEET_WITH_CALYDUS             = 47234,
    EVENT_ESCAPE_FROM_JAGGANOTHS_LAIR   = 47404,

    NPC_RITSSYN_PRISONER                = 98771,
    NPC_BESHTAL                         = 98836,
    NPC_CALYDUS_PRISON                  = 101050,
    NPC_JUBEKA_CAPTIVE                  = 99147,
    NPC_ZINNIN_CAPTIVE                  = 99145,
    NPC_SHINFEL_CAPTIVE                 = 99146,
    NPC_CHAIN_ANCHOR                    = 23837,  // ELM General Purpose Bunny, invisible
    NPC_DREADSCAR_SUNDERER              = 99397,
    NPC_DREADSCAR_TORTURER              = 98878,
    NPC_NELACH                          = 99516,
    NPC_XELTOTH                         = 98834,
    NPC_JAGGANOTH                       = 98831,
    NPC_NETHER_PORTAL                   = 74974,   // the vortex in the exit gateway's arch, as on the ritual's gateway

    GO_FEL_WALL                         = 243492,
    ITEM_TOME_OF_BLIGHTED_IMPLEMENTS    = 132512,  // step 1950's criterion 29142 (AcquireItem), looted off Calydus
    LOOT_CALYDUS_TOME                   = 1522001, // fork creature loot: the tome
    GO_ARCHIVE_FEL_WALL_NORTH           = 1522006, // fork: the fel wall that closes the archive behind the group
    SPELL_COLLECTING                    = 86855,   // the click on Calydus (2 s "Collecting" cast)

    SUMMON_PROPERTIES_COUNCIL           = 3738,    // the data's follower summon (195044/195065/195067): ally, follows

    SPELL_ENSLAVE_BESHTAL               = 199336,
    SPELL_CHAINS_LEFT_HAND              = 146013, // Cosmetic - Chains (Above Base -> Left Hand, Thinner, Straight)
    SPELL_CHAINS_RIGHT_HAND             = 146014, // Cosmetic - Chains (Above Base -> Right Hand, Thinner, Straight)
    SPELL_CHAINS_LEFT_FOOT              = 157893, // Fel Chain to Left Foot
    SPELL_CHAINS_RIGHT_FOOT             = 157892, // Fel Chain to Right Foot
    SPELL_RITSSYN_IMMOLATE              = 79937,  // Ritssyn's cast in combat (the data's only one for him)
    SPELL_RITSSYN_CHAOS_BOLT            = 211571, // an NPC Chaos Bolt (3 s), as he casts in the video
    SPELL_ENSLAVE_DEMON_BUTTON          = 199338, // override-spells aura (OverrideSpellData 643): 199336 on the extra action button
    SPELL_RELEASING                     = 192217, // the captives' click (npc_spellclick_spells)
    SPELL_EXIT_TELEPORT                 = 196340, // to the Circle of Wills (spell_target_position); credits 101150
    SPELL_WOUNDED                       = 200536, // Jubeka, left behind on the escape
    SPELL_VISUAL_JAGGANOTH_LEAP         = 29765,  // 199150 Jagganoth Smash: his leap (JUMP_DEST)
    SPELL_VISUAL_JAGGANOTH_SMASH        = 51736,  // 199154 Jagganoth Smash: the landing, which throws everyone (199156-199192)
    SPELL_FEL_FIRE_WALL                 = 199231,  // aura: areatrigger 5517, the fel fire itself
    SPELL_FEL_FIRE_WALL_BURN            = 199229,  // its touch: Fire damage and a throw backwards, once in 3 s
    SPELL_VISUAL_FEL_BOMBARDMENT        = 48723,  // 193507's impact; played, not cast (193507 knocks back 100 yd)
    SPELL_VISUAL_FEL_BOMBARDMENT_MISSILE = 50142, // 193506's, the missile that lands as 193507

    WORLD_SAFE_LOC_SCENARIO_GRAVEYARD   = 5342,
    SUMMON_GROUP_FEL_FIRES              = 1,       // creature_summon_groups of the map: the fires along the way out
    SUMMON_GROUP_HEART_FEL_FIRES        = 2,       // 998: the fires left burning either side of the way from the gateway

    // Ritssyn 98771
    SAY_RITSSYN_NEW_BLOOD_WAKES         = 0,  // 100640
    SAY_RITSSYN_PRISONERS               = 1,  // 100641
    SAY_RITSSYN_SKIP_TORMENT            = 2,  // 100642
    SAY_RITSSYN_BARELY_FOCUS            = 3,  // 100673
    SAY_RITSSYN_CONTROL_THE_JAILER      = 4,  // 100674
    EMOTE_RITSSYN_SCREAM                = 5,  // 100680 (raid boss emote)
    SAY_RITSSYN_THAT_WAS_JUBEKA         = 6,  // 100681
    SAY_RITSSYN_FIND_THE_OTHERS         = 7,  // 100682
    SAY_RITSSYN_LEAVE_ME                = 8,  // 100683
    // Beshtal 98836
    SAY_BESHTAL_OBEYS                   = 0,  // 101101
    SAY_BESHTAL_FURIOUS                 = 1,  // 100678
    SAY_BESHTAL_DYING                   = 2,  // 122631
    // Calydus 101050
    SAY_CALYDUS_DONT_HURT               = 0,  // 100800
    SAY_CALYDUS_SERVANT                 = 1,  // 100802
    SAY_CALYDUS_DISTRACT                = 2,  // 100803
    SAY_CALYDUS_THIS_WAY                = 3,  // 100907
    SAY_CALYDUS_FRIEND                  = 4,  // 100909
    SAY_CALYDUS_ARCHIVES                = 5,  // 100913
    SAY_CALYDUS_TOME                    = 6,  // 103457
    SAY_CALYDUS_TAKE_IT                 = 7,  // 103458
    SAY_CALYDUS_FLEE                    = 8,  // 103429
    SAY_CALYDUS_WAY_OPEN                = 9,  // 103433
    SAY_CALYDUS_TAKE_HIS_HEART          = 10, // 103857 (998)
    SAY_CALYDUS_TO_THE_ALTAR            = 11, // 103882 (998)
    SAY_CALYDUS_COME_TO_SERVE           = 12, // 103868 (998): the Dreadscar have come to serve
    // guards
    SAY_SUNDERER_ESCAPED                = 0,  // 100804
    SAY_TORTURER_SILENT_WORGEN          = 0,  // 100868 (Zinnin's)
    SAY_TORTURER_HER_MIND               = 1,  // 100866 (Shinfel's)
    // Jubeka 99147
    SAY_JUBEKA_HOUND_FOOD               = 0,  // 100871
    SAY_JUBEKA_WHERE_IS_RITSSYN         = 1,  // 100893
    SAY_JUBEKA_KEEP_MOVING              = 2,  // 100897
    SAY_JUBEKA_TRUST_IT                 = 3,  // 100912
    SAY_JUBEKA_BAD_FEELING              = 4,  // 100969
    SAY_JUBEKA_TOMES                    = 5,  // 103455
    SAY_JUBEKA_SHINFEL                  = 6,  // 103359
    SAY_JUBEKA_WARNS_ZINNIN             = 7,  // 103422
    SAY_JUBEKA_ZINNIN                   = 8,  // 103431
    SAY_JUBEKA_DISMAY                   = 9,  // 103440
    SAY_JUBEKA_CLOSE_THE_PORTAL         = 10, // 103364
    // Zinnin 99145
    SAY_ZINNIN_SILENCE_1                = 0,  // 100869
    SAY_ZINNIN_SILENCE_2                = 1,  // 100895
    // Shinfel 99146
    SAY_SHINFEL_WEAK_TORTURE            = 0,  // 100865
    SAY_SHINFEL_THANKS                  = 1,  // 100867
    SAY_SHINFEL_ORC_TOO_HURT            = 2,  // 100894
    SAY_SHINFEL_ENSLAVE_HIM             = 3,  // 100896
    SAY_SHINFEL_WRETCHED_THING          = 4,  // 100908
    SAY_SHINFEL_RULING                  = 5,  // 100911
    SAY_SHINFEL_POWER                   = 6,  // 103456
    SAY_SHINFEL_DISCOVERED              = 7,  // 103355
    SAY_SHINFEL_STRUGGLES               = 8,  // 103357
    // Nelach 99516
    SAY_NELACH_INTRUDERS                = 0,  // 103453
    SAY_NELACH_DEATH                    = 1,  // 103454
    // Jagganoth 98831 (map-wide yells: the video carries the later ones by talking head)
    SAY_JAGGANOTH_INSOLENT              = 0,  // 103354
    SAY_JAGGANOTH_SLIP_AWAY             = 1,  // 103356
    SAY_JAGGANOTH_COMMAND_MY_KIND       = 2,  // 103358
    SAY_JAGGANOTH_GNATS                 = 3,  // 103360
    SAY_JAGGANOTH_FEL_FIRE              = 4,  // 103361
    SAY_JAGGANOTH_TROPHY                = 5,  // 103363
    SAY_JAGGANOTH_ASH                   = 6,  // 103365
    SAY_JAGGANOTH_NOT_OVER              = 7,  // 103366
    // his talking-head lines on the way out (the video's portrait at 12:13 / 12:30 / 13:03): one-line conversations with
    // the client's own ConversationLine ids (2238 / 2240 / 2241) and a TalkingHead actor
    CONVERSATION_JAGGANOTH_TROPHY       = 15220001,
    CONVERSATION_JAGGANOTH_ASH          = 15220002,
    CONVERSATION_JAGGANOTH_NOT_OVER     = 15220003,

    DATA_SEND_EVENT                     = 1,
    DATA_CAPTIVE_FREED                  = 3,
    DATA_MET_CALYDUS                    = 4,
    DATA_NELACH_DEAD                    = 5,
    DATA_XELTOTH_DEAD                   = 6,
    DATA_BARRIER_CONTROL_USED           = 7, // value: which Barrier Control, 1 or 2
    DATA_HEART_JAGGANOTH_DEAD           = 8, // 998: Jagganoth died in the rune circle; Calydus comes
    DATA_HEART_PLACED                   = 9, // 998: the heart is on the Seat; a warlock who comes back gets the ending again

    ACTION_KNEEL                        = 1,
    ACTION_RELEASE                      = 2,
    ACTION_WAIT_PAST_THE_BARRIER        = 3,
    ACTION_LEAVE_THE_CAGE               = 4,
    ACTION_HAND_OVER_THE_TOME           = 5,

    POINT_CALYDUS_RUNS_OFF              = 1,
    POINT_CALYDUS_ARCHIVE               = 2,
    POINT_CALYDUS_RUNE_CIRCLE           = 3,
    POINT_CALYDUS_GATEWAY               = 4,
    POINT_CALYDUS_SEAT                  = 5,

    PATH_CALYDUS_FLEES                  = 15220100 // waypoint_path: from the north wall round to Xel'toth (paced 2026-12-10)
};

// Map 1522: the Jailer Cage on the pit's rim (the landing), the round dais beside it, the ramp out of the pit, the three
// spike pillars to the north, west and south of the dais (the captives' spawns), the fel barrier, the walled rune circle
// on the upper level (the archive, the Tome on its centre) and the exit gateway (7Lg_Legion_Gatewaysmall01). Positions
// are the recording's player stops (the NPC within a few yards) on the ground heights measured in the client
Position const WarlockCell        = { 2961.20f, 1126.80f, 206.60f, 0.60f }; // the warlock's Jailer Cage (242987)
Position const DaisRim            = { 2964.78f, 1128.12f, 206.68f, 0.00f }; // the map's safe location, past the fel strip
Position const RitssynOnTheRim    = { 2966.95f, 1124.56f, 206.70f, 0.96f }; // out of his own cage, beside the warlock's
// Hidden marker auras, one per Barrier Control: the scenario map dots read them (hotfixed PlayerConditions 55566-55568),
// so each crystal's dot goes when it is destroyed, and Calydus's shows once both are
uint32 const SPELL_BARRIER_CONTROL_MARKER[2] = { 223211, 223212 };
uint64 const SPAWN_BARRIER_CONTROL[2] = { 15220005, 15220006 };
uint64 const SPAWN_ARCHIVE_TOME = 15220002; // the glowing tome at the rune circle's centre; fades once taken

Position const CalydusRampTop     = { 2987.50f, 1155.50f, 211.52f, 3.90f };
Position const CalydusRunsOff     = { 3018.13f, 1163.20f, 221.35f, 0.00f };
Position const CalydusBarrier     = { 3075.00f, 1069.00f, 239.71f, 2.70f };
Position const FelWallEndA        = { 3042.95f, 1103.36f, 223.56f, 0.00f }; // the fel wall's two frames
Position const FelWallEndB        = { 3033.00f, 1075.31f, 222.94f, 0.00f };
Position const CalydusToTheArchive = { 3090.00f, 1000.00f, 254.89f, 1.57f }; // short of the archive, before Nelach
Position const CalydusArchive     = { 3098.50f,  969.00f, 257.74f, 3.85f };
// the archive's north wall, raised once the tome is taken (the video doesn't show when; the walls paced 2026-12-10)
Position const ArchiveFelWallNorth = { 3090.06f,  991.76f, 257.20f, 5.0795f };
QuaternionData const ArchiveFelWallNorthRot = { 0.0f, 0.0f, 0.566100f, -0.824337f };
// Jagganoth Smash: he leaps to where the tome floated, and the landing throws the group past the north wall
Position const JagganothSmash     = { 3095.99f,  965.00f, 257.74f, 1.34f };
Position const SmashLandingWarlock = { 3091.00f, 1004.00f, 255.00f, 0.00f };
// where bombardments strike Zinnin, then Jubeka, as they follow the warlock (user-placed from the video)
Position const ZinninFalls = { 3140.30f, 1000.91f, 247.23f, 0.0f };
Position const JubekaFalls = { 3140.32f, 921.83f, 247.14f, 0.0f };
float constexpr STRIKE_RADIUS = 6.0f;
Position const SmashLandingOthers[3] = { { 3085.50f, 1002.50f, 255.00f, 0.00f }, { 3096.50f, 1006.00f, 255.00f, 0.00f },
                                         { 3089.00f, 1009.00f, 255.00f, 0.00f } };
Position const JagganothArchive   = { 3093.20f,  956.00f, 257.74f, 1.34f };
Position const CalydusGatewayMouth = { 3086.50f,  840.00f, 245.00f, 1.57f };

enum HeartOfTheDreadscar
{
    STEP_BECOMING_THE_OVERLORD          = 2059,

    EVENT_JAGGANOTH_DEFEATED            = 48186,
    EVENT_HEART_PLACED                  = 48182,
    EVENT_ARMIES_COMMANDED              = 48187,

    ITEM_HEART_OF_THE_OVERLORD          = 132880,
    GO_HEART_OF_THE_RULER_PLACED        = 246325,
    SPELL_VISUAL_HEART_OUTLINE_FADE     = 15719,  // the model faded to 10% (kit 14518: a lone alpha procedural effect)
    SPELL_VISUAL_HEART_OUTLINE_GLOW     = 70933,  // a yellow shimmer (kit 89285, ShadowyEffect 781); the pair picked live in the client
    GO_LEGION_CHAIN                     = 246150,
    NPC_MEPHISTROTH_IMAGE               = 101477,
    DISPLAY_MEPHISTROTH_IMAGE           = 63653,
    NPC_DREADSCAR_RAIDER                = 101491,
    NPC_BULZAN                          = 99702,
    SAY_MEPHISTROTH_SLAIN               = 0,    // 103858 So, mortal, you have slain one of my generals...
    SAY_MEPHISTROTH_SAVOR               = 1,    // 103859 Savor your victory while you can, warlock...
    SAY_MEPHISTROTH_MEET_AGAIN          = 2,    // 103860 We will meet again...
    SPELL_ORDER_HALL_TRANSITION         = 201205  // TELEPORT_UNITS (spell_target_position: the hall by Calydus) + credit 101524
};


// The Heart of the Dreadscar (998): the rune circle's centre, where Jagganoth crawls to die; Calydus comes up from the
// archive's east side and stands by the body, and leads the way out west past the open wall to the Seat of the Overlord
Position const HeartArenaCentre      = { 3095.99f,  965.00f, 257.74f, 0.0f };
Position const HeartCalydusArrival   = { 3122.00f,  962.00f, 257.50f, 3.14f };
Position const HeartCalydusByTheBody = { 3106.00f,  963.00f, 257.74f, 3.14f };
// out through the archive's open west side, round and up the ramp to the Seat of the Overlord (the route as walked in
// the client, 2026-12-13); he stops at the top of the hill, short of the Seat
std::array<Position, 30> const HeartCalydusToTheSeat =
{ {
    { 3106.00f, 963.00f, 257.74f }, { 3096.69f, 953.22f, 257.74f }, { 3087.32f, 953.22f, 257.38f },
    { 3079.13f, 957.98f, 257.38f }, { 3072.09f, 963.15f, 257.38f }, { 3066.48f, 965.93f, 257.38f },
    { 3058.60f, 966.42f, 257.94f }, { 3045.63f, 967.52f, 257.08f }, { 3039.01f, 972.31f, 256.94f },
    { 3036.74f, 980.39f, 259.00f }, { 3036.68f, 988.14f, 260.62f }, { 3038.15f, 996.80f, 261.54f },
    { 3041.46f, 1002.88f, 262.26f }, { 3045.78f, 1010.09f, 263.29f }, { 3051.28f, 1019.02f, 265.46f },
    { 3055.22f, 1024.82f, 266.87f }, { 3059.13f, 1030.62f, 268.20f }, { 3064.98f, 1039.33f, 270.14f },
    { 3069.47f, 1046.44f, 271.55f }, { 3073.22f, 1052.35f, 272.84f }, { 3078.85f, 1061.21f, 275.02f },
    { 3083.46f, 1067.89f, 276.76f }, { 3088.25f, 1074.18f, 278.43f }, { 3092.43f, 1079.17f, 279.78f },
    { 3098.50f, 1085.94f, 282.02f }, { 3106.13f, 1092.03f, 284.67f }, { 3111.86f, 1094.96f, 285.55f },
    { 3119.59f, 1098.92f, 286.17f }, { 3124.49f, 1103.07f, 286.35f }, { 3125.29f, 1105.08f, 286.45f, 1.12f },
} };

static bool RunsScenario(Map const* map, uint32 scenarioId)
{
    InstanceMap const* instance = map->ToInstanceMap();
    InstanceScenario const* scenario = instance ? instance->GetInstanceScenario() : nullptr;
    return scenario && scenario->GetEntry()->ID == scenarioId;
}

static bool IsOnStep(Map const* map, uint32 stepId)
{
    InstanceMap const* instance = map->ToInstanceMap();
    InstanceScenario const* scenario = instance ? instance->GetInstanceScenario() : nullptr;
    return scenario && scenario->GetStep() && scenario->GetStep()->ID == stepId;
}

static void SendEvent(WorldObject* source, uint32 eventId)
{
    if (InstanceScript* instance = source->GetInstanceScript())
        instance->SetData(DATA_SEND_EVENT, eventId);
}

// A warlock on The New Blood or on The Heart of the Dreadscar belongs here; anyone else is sent back to the Circle
static bool BelongsInTheScenario(Player const* player)
{
    if (player->GetClass() != CLASS_WARLOCK)
        return false;
    QuestStatus const newBlood = player->GetQuestStatus(QUEST_THE_NEW_BLOOD);
    QuestStatus const heart = player->GetQuestStatus(QUEST_THE_HEART_OF_THE_DREADSCAR);
    return newBlood == QUEST_STATUS_INCOMPLETE || newBlood == QUEST_STATUS_COMPLETE || heart == QUEST_STATUS_INCOMPLETE;
}

// 998's ending, from the placed heart to the hall (with go_seat_of_the_overlord_altar)
static void TheDreadscarAnswer(Player* player);

// The staging of scenario 962 follows Wowhead's video (3:25-13:10), row by row as warlock-s1s2-timeline.md gives it:
// the instance watches the step and drives what spans several actors (the freed council, Calydus's stations, the
// archive and the escape); each actor's own reactions are in its AI below
class instance_dreadscar_rift_scenario : public InstanceMapScript
{
public:
    instance_dreadscar_rift_scenario() : InstanceMapScript("instance_dreadscar_rift_scenario", MAP_DREADSCAR_RIFT_SCENARIO) { }

    struct instance_dreadscar_rift_scenario_InstanceMapScript : public InstanceScript
    {
        instance_dreadscar_rift_scenario_InstanceMapScript(InstanceMap* map) : InstanceScript(map)
        {
            SetHeaders(DataHeader);
            SetEntranceLocation(WORLD_SAFE_LOC_SCENARIO_GRAVEYARD);
        }

        void OnPlayerEnter(Player* player) override
        {
            if (player->IsGameMaster())
                return;

            if (!BelongsInTheScenario(player))
            {
                // A teleport during the enter would strand the player on the loading screen
                player->m_Events.AddEventAtOffset([player]
                {
                    if (player->GetMapId() == MAP_DREADSCAR_RIFT_SCENARIO && !player->IsBeingTeleported() && !BelongsInTheScenario(player))
                        player->CastSpell(player, SPELL_EXIT_TELEPORT, CastSpellExtraArgsInit{ .TriggerFlags = TRIGGERED_FULL_MASK });
                }, 2s);
                return;
            }

            MarkBarrierControls(player);

            // The Heart of the Dreadscar (S6) runs on this map too
            if (player->GetQuestStatus(QUEST_THE_HEART_OF_THE_DREADSCAR) == QUEST_STATUS_INCOMPLETE)
            {
                InstanceScenario* scenario = instance->GetInstanceScenario();
                if (!scenario || scenario->GetEntry()->ID != SCENARIO_THE_HEART_OF_THE_DREADSCAR)
                    instance->SetInstanceScenario(sScenarioMgr->CreateInstanceScenario(instance, SCENARIO_THE_HEART_OF_THE_DREADSCAR));
                StageTheHeart(player);
                // The ending runs on the warlock's own events, which a logout drops, and the altar is gone by then
                if (_heartPlaced)
                    player->m_Events.AddEventAtOffset([player]
                    {
                        if (player->GetMapId() == MAP_DREADSCAR_RIFT_SCENARIO && !player->IsBeingTeleported())
                            TheDreadscarAnswer(player);
                    }, 3s);
                return;
            }

            _player = player->GetGUID();

            // The cell: the client does not collide with the cage's bars, so the warlock is held in it until Beshtal is
            // enslaved. A relog in the cage loses the button aura (removed on leaving the world): it comes back here
            if (!_outOfTheCage && (IsOnStep(instance, STEP_FAR_FROM_HOME) || IsOnStep(instance, STEP_THE_DREAD_WARDEN)))
            {
                ObjectGuid const p = player->GetGUID();
                player->m_Events.AddEventAtOffset([this, p]
                {
                    Player* warlock = ObjectAccessor::GetPlayer(instance, p);
                    if (!warlock || _outOfTheCage || warlock->IsBeingTeleported())
                        return;
                    // back into the cell if the warlock logged in elsewhere on the map (a new copy after a restart);
                    // whatever pulled them there in the meantime lets go
                    if (warlock->GetExactDist2d(WarlockCell) > 2.0f)
                    {
                        warlock->CombatStop(true);
                        warlock->NearTeleportTo(WarlockCell);
                    }
                    warlock->SetControlled(true, UNIT_STATE_ROOT);
                    if (IsOnStep(instance, STEP_THE_DREAD_WARDEN))
                        warlock->CastSpell(warlock, SPELL_ENSLAVE_DEMON_BUTTON, CastSpellExtraArgsInit{ .TriggerFlags = TRIGGERED_FULL_MASK });
                }, 1s);
            }

            // Far From Home: Ritssyn wakes the warlock from his own cage beside theirs (3:29-4:03)
            if (IsOnStep(instance, STEP_FAR_FROM_HOME) && !_monologue)
            {
                _monologue = true;
                _scheduler.Schedule(4s, [this](TaskContext) { RitssynSays(SAY_RITSSYN_NEW_BLOOD_WAKES); })
                    .Schedule(15s, [this](TaskContext) { RitssynSays(SAY_RITSSYN_PRISONERS); })
                    .Schedule(25s, [this](TaskContext) { RitssynSays(SAY_RITSSYN_SKIP_TORMENT); })
                    .Schedule(34s, [this](TaskContext) { RitssynSays(SAY_RITSSYN_BARELY_FOCUS); })
                    .Schedule(38s, [this](TaskContext) { RitssynSays(SAY_RITSSYN_CONTROL_THE_JAILER); })
                    .Schedule(40s, [this](TaskContext)
                    {
                        if (IsOnStep(instance, STEP_FAR_FROM_HOME))
                            SendScenarioEvent(EVENT_LISTEN_TO_RITSSYN);
                    });
            }
        }

        void SetData(uint32 type, uint32 data) override
        {
            switch (type)
            {
                case DATA_HEART_JAGGANOTH_DEAD:
                    HeartCalydusComes();
                    break;
                case DATA_HEART_PLACED:
                    _heartPlaced = true;
                    break;
                case DATA_SEND_EVENT:
                    SendScenarioEvent(data);
                    if (data == EVENT_BESHTAL_ENSLAVED)
                        LeaveTheCage();
                    break;
                case DATA_MET_CALYDUS:
                    // only once the wall is down: walking through its flames does not count
                    if (_barrierControlsUsed >= 2)
                        MetCalydus();
                    break;
                case DATA_NELACH_DEAD:
                    NelachDead();
                    break;
                case DATA_XELTOTH_DEAD:
                    _xeltothDead = true;
                    XeltothDead();
                    break;
                case DATA_BARRIER_CONTROL_USED:
                    if (data < 1 || data > 2 || (_barrierControlMask & (1 << (data - 1))))
                        break;
                    _barrierControlMask |= 1 << (data - 1);
                    for (MapReference const& ref : instance->GetPlayers())
                        if (Player* player = ref.GetSource())
                            MarkBarrierControls(player);
                    // both Barrier Controls used: the fel wall drops
                    if (++_barrierControlsUsed == 2)
                        if (GameObject* wall = instance->GetGameObject(_felWall))
                            wall->SetGoState(GO_STATE_ACTIVE);
                    break;
                default:
                    break;
            }
        }

        // The fel wall's flames have no collision in the client: while it burns, whoever walks into it is thrown back to
        // the side they came from
        void HoldTheWall(uint32 diff)
        {
            if (_barrierControlsUsed >= 2 || _felWall.IsEmpty())
                return;
            if (_wallCheck > diff)
            {
                _wallCheck -= diff;
                return;
            }
            _wallCheck = 250;

            float const ax = FelWallEndA.GetPositionX(), ay = FelWallEndA.GetPositionY();
            float const dx = FelWallEndB.GetPositionX() - ax, dy = FelWallEndB.GetPositionY() - ay;
            float const lengthSq = dx * dx + dy * dy;
            for (MapReference const& ref : instance->GetPlayers())
            {
                Player* player = ref.GetSource();
                if (!player || player->IsGameMaster() || !player->IsAlive() || player->IsBeingTeleported() || player->IsFalling())
                    continue;
                // one throw per touch: none while still in the air from the last, nor again within the next 1.5 s
                auto const thrown = _thrownAt.find(player->GetGUID());
                if (thrown != _thrownAt.end() && GameTime::GetGameTimeMS() - thrown->second < 1500)
                    continue;
                float const px = player->GetPositionX() - ax, py = player->GetPositionY() - ay;
                float const t = (px * dx + py * dy) / lengthSq;
                if (t < 0.0f || t > 1.0f)
                    continue;
                // signed distance from the wall's line: its sign is the side the player is on
                float const side = (dx * py - dy * px) / std::sqrt(lengthSq);
                if (std::fabs(side) > 1.5f || std::fabs(player->GetPositionZ() - FelWallEndA.GetPositionZ()) > 8.0f)
                    continue;
                // thrown away from a point on the far side of the wall
                float const nx = -dy / std::sqrt(lengthSq), ny = dx / std::sqrt(lengthSq);
                float const away = side >= 0.0f ? -3.0f : 3.0f;
                Position const origin = { player->GetPositionX() + nx * away, player->GetPositionY() + ny * away, player->GetPositionZ() };
                player->KnockbackFrom(origin, 12.0f, 6.0f);
                _thrownAt[player->GetGUID()] = GameTime::GetGameTimeMS();
            }
        }

        void MarkBarrierControls(Player* player)
        {
            for (uint8 i = 0; i < 2; ++i)
                if ((_barrierControlMask & (1 << i)) && !player->HasAura(SPELL_BARRIER_CONTROL_MARKER[i]))
                    player->CastSpell(player, SPELL_BARRIER_CONTROL_MARKER[i], CastSpellExtraArgsInit{ .TriggerFlags = TRIGGERED_FULL_MASK });
        }

        void OnPlayerLeave(Player* player) override
        {
            InstanceScript::OnPlayerLeave(player);
            for (uint32 spell : SPELL_BARRIER_CONTROL_MARKER)
                player->RemoveAurasDueToSpell(spell);
        }

        // The fel wall burns until both Barrier Controls are used (Jailbreak)
        void OnCreatureCreate(Creature* creature) override
        {
            InstanceScript::OnCreatureCreate(creature);

            // 998: what loads after the staging goes as it comes in, like the rest (StageTheHeart)
            if (_heartStaged && creature->GetSpawnId())
            {
                Player* warlock = ObjectAccessor::GetPlayer(instance, _heartWarlock);
                if (creature->GetEntry() == NPC_NETHER_PORTAL
                    || (warlock && !sConditionMgr->IsObjectMeetingVisibilityByObjectIdConditions(creature, warlock)))
                {
                    creature->m_Events.AddEventAtOffset([creature] { creature->DespawnOrUnsummon(0s, Seconds(WEEK)); }, 1ms);
                    return;
                }
            }

            if (creature->GetEntry() != NPC_NETHER_PORTAL)
                return;
            _exitVortex = creature->GetGUID();
            // the exit gateway is live: the ritual's vortex (zone_orderhall_warlock.cpp) hangs in its arch
            creature->SetDisableGravity(true);
            creature->SetObjectScale(5.4f); // matched by eye in game: this gateway is far larger than the ritual portal
            creature->SetUninteractible(true);
            creature->SetImmuneToAll(true);
        }

        void OnGameObjectCreate(GameObject* go) override
        {
            InstanceScript::OnGameObjectCreate(go);
            if (go->GetEntry() != GO_FEL_WALL)
                return;
            _felWall = go->GetGUID();
            go->SetGoState(_barrierControlsUsed >= 2 ? GO_STATE_ACTIVE : GO_STATE_READY);
        }

        // The Heart of the Dreadscar comes back to a rift after the escape: the exit gateway (where Xel'toth stood) is
        // dead and the warlock arrives through it; fel fires still
        // burn either side of the way up to the archive
        void StageTheHeart(Player* warlock)
        {
            if (_heartStaged)
                return;
            _heartStaged = true;
            _heartWarlock = warlock->GetGUID();
            // 962's spawns are only hidden from a warlock on 40731 (conditions), and a hidden one still fights: in 998
            // they go
            std::vector<Creature*> unseen;
            for (auto const& [spawnId, creature] : instance->GetCreatureBySpawnIdStore())
                if (!sConditionMgr->IsObjectMeetingVisibilityByObjectIdConditions(creature, warlock))
                    unseen.push_back(creature);
            for (Creature* creature : unseen)
                creature->DespawnOrUnsummon(0s, Seconds(WEEK));
            if (Creature* vortex = instance->GetCreature(_exitVortex))
                vortex->DespawnOrUnsummon(0s, Seconds(WEEK));
            instance->SummonCreatureGroup(SUMMON_GROUP_HEART_FEL_FIRES);
            // the archive: the wall Jagganoth faces is down (its spawn is not seen on 40731), the north one behind him
            // still burns as it did after the escape
            if (GameObject* wall = GameObject::CreateGameObject(GO_ARCHIVE_FEL_WALL_NORTH, instance, ArchiveFelWallNorth,
                ArchiveFelWallNorthRot, 255, GO_STATE_READY))
                if (!instance->AddToMap(wall))
                    delete wall;
        }

        // Jagganoth is dead in the rune circle: Calydus comes up beside him (the video, 1:45-1:52), and once the heart is
        // out he leads the way to the Seat of the Overlord, out past the archive's open west side
        void HeartCalydusComes()
        {
            if (!_heartCalydus.IsEmpty())
                return;
            Creature* calydus = instance->SummonCreature(NPC_CALYDUS_PRISON, HeartCalydusArrival);
            if (!calydus)
                return;
            _heartCalydus = calydus->GetGUID();
            calydus->SetWalk(true);
            calydus->GetMotionMaster()->MovePoint(0, HeartCalydusByTheBody);
            ObjectGuid const c = _heartCalydus;
            calydus->m_Events.AddEventAtOffset([this, c]
            {
                if (Creature* calydus = instance->GetCreature(c))
                    calydus->AI()->Talk(SAY_CALYDUS_TAKE_HIS_HEART, ObjectAccessor::GetPlayer(instance, _heartWarlock));
            }, 3s);
        }

        void HeartCalydusLeads(uint32 diff)
        {
            if (_heartCalydus.IsEmpty() || _heartCalydusLeads)
                return;
            if (_heartCheck > diff)
            {
                _heartCheck -= diff;
                return;
            }
            _heartCheck = 500;
            Creature* calydus = instance->GetCreature(_heartCalydus);
            if (!calydus)
                return;
            for (MapReference const& ref : instance->GetPlayers())
            {
                Player* player = ref.GetSource();
                if (!player->HasItemCount(ITEM_HEART_OF_THE_OVERLORD, 1, true))
                    continue;
                _heartCalydusLeads = true;
                calydus->AI()->Talk(SAY_CALYDUS_TO_THE_ALTAR, player);
                calydus->GetMotionMaster()->LaunchMoveSpline([](Movement::MoveSplineInit& init)
                {
                    Movement::PointsArray path;
                    for (Position const& point : HeartCalydusToTheSeat)
                        path.emplace_back(point.GetPositionX(), point.GetPositionY(), point.GetPositionZ());
                    init.MovebyPath(path);
                    init.SetWalk(true);
                    init.SetVelocity(3.5f); // a little quicker than his walk
                    init.SetFacing(HeartCalydusToTheSeat.back().GetOrientation());
                }, POINT_CALYDUS_SEAT, MOTION_PRIORITY_NORMAL, POINT_MOTION_TYPE);
                return;
            }
        }

        uint32 GetData(uint32 type) const override
        {
            return type == DATA_XELTOTH_DEAD ? uint32(_xeltothDead) : 0;
        }

        void SetGuidData(uint32 type, ObjectGuid guid) override
        {
            if (type == DATA_CAPTIVE_FREED)
                CaptiveFreed(guid);
        }

        void Update(uint32 diff) override
        {
            _scheduler.Update(diff);
            HoldTheWall(diff);
            HeartCalydusLeads(diff);

            InstanceScenario const* scenario = instance->GetInstanceScenario();
            uint32 const step = scenario && scenario->GetStep() ? scenario->GetStep()->ID : 0;
            if (step != _step)
            {
                _step = step;
                OnStepStart(step);
            }
        }

        void SendScenarioEvent(uint32 eventId)
        {
            for (MapReference const& ref : instance->GetPlayers())
                if (Player* player = ref.GetSource())
                    if (!player->IsGameMaster())
                    {
                        GameEvents::Trigger(eventId, player, nullptr);
                        return;
                    }
        }

    private:
        Player* GetWarlock() const { return ObjectAccessor::GetPlayer(instance, _player); }

        Creature* Find(uint32 entry, float range = 200.0f) const
        {
            Player* player = GetWarlock();
            return player ? player->FindNearestCreature(entry, range) : nullptr;
        }

        Creature* Follower(uint32 entry) const
        {
            auto itr = _followers.find(entry);
            return itr != _followers.end() ? instance->GetCreature(itr->second) : nullptr;
        }

        void RitssynSays(uint8 group)
        {
            if (Creature* ritssyn = Find(NPC_RITSSYN_PRISONER))
                ritssyn->AI()->Talk(group, GetWarlock());
        }

        void Say(uint32 entry, uint8 group)
        {
            Creature* speaker = Follower(entry);
            if (!speaker)
                speaker = Find(entry, 250.0f);
            if (speaker && speaker->IsAlive() && speaker->IsAIEnabled())
                speaker->AI()->Talk(group, GetWarlock());
        }

        void JagganothTalkingHead(uint32 conversationId)
        {
            if (Player* player = GetWarlock())
                Conversation::CreateConversation(conversationId, player, *player, player->GetGUID());
        }

        void JagganothSays(uint8 group)
        {
            if (Creature* jagganoth = instance->GetCreature(_jagganoth))
                jagganoth->AI()->Talk(group, GetWarlock());
        }

        Creature* SummonCalydus(Position const& pos)
        {
            if (Creature* old = instance->GetCreature(_calydus))
                old->DespawnOrUnsummon();
            Creature* calydus = instance->SummonCreature(NPC_CALYDUS_PRISON, pos);
            _calydus = calydus ? calydus->GetGUID() : ObjectGuid::Empty;
            return calydus;
        }

        void OnStepStart(uint32 step)
        {
            switch (step)
            {
                case STEP_THE_DREAD_WARDEN:
                    // the extra action button comes with the stage banner (3:26): Enslave Beshtal from inside the cage
                    if (Player* player = GetWarlock())
                        player->CastSpell(player, SPELL_ENSLAVE_DEMON_BUTTON, CastSpellExtraArgsInit{ .TriggerFlags = TRIGGERED_FULL_MASK });
                    break;
                case STEP_THE_SHATTERED_COUNCIL:
                    // Calydus waits at the top of the ramp out of the pit; Ritssyn's lines come from his kneel (ACTION_KNEEL)
                    SummonCalydus(CalydusRampTop);
                    break;
                case STEP_JAILBREAK:
                    // the four stand and talk at the start of the passage (8:44-9:07), after Shinfel's thanks (her release
                    // starts this step, and her thanks come 7 s later); Calydus is already past the barrier
                    _scheduler.Schedule(9s, [this](TaskContext) { Say(NPC_JUBEKA_CAPTIVE, SAY_JUBEKA_WHERE_IS_RITSSYN); })
                        .Schedule(13s, [this](TaskContext) { Say(NPC_SHINFEL_CAPTIVE, SAY_SHINFEL_ORC_TOO_HURT); })
                        .Schedule(19s, [this](TaskContext) { Say(NPC_ZINNIN_CAPTIVE, SAY_ZINNIN_SILENCE_2); })
                        .Schedule(24s, [this](TaskContext) { Say(NPC_SHINFEL_CAPTIVE, SAY_SHINFEL_ENSLAVE_HIM); })
                        .Schedule(31s, [this](TaskContext) { Say(NPC_JUBEKA_CAPTIVE, SAY_JUBEKA_KEEP_MOVING); });
                    if (Creature* calydus = SummonCalydus(CalydusBarrier))
                        calydus->AI()->DoAction(ACTION_WAIT_PAST_THE_BARRIER);
                    break;
                case STEP_THE_PIT_LORDS_SECRETS:
                    // Calydus leads to the archive (10:05) and stops short of it; Nelach waits at its entrance, and his
                    // death puts Calydus in the rune circle (NelachDead)
                    _scheduler.Schedule(3s, [this](TaskContext) { Say(NPC_JUBEKA_CAPTIVE, SAY_JUBEKA_BAD_FEELING); });
                    if (Creature* calydus = instance->GetCreature(_calydus))
                    {
                        calydus->SetWalk(false);
                        calydus->GetMotionMaster()->MovePoint(POINT_CALYDUS_ARCHIVE, CalydusToTheArchive);
                    }
                    break;
                case STEP_TO_FIGHT_ANOTHER_DAY:
                    if (Creature* calydus = instance->GetCreature(_calydus))
                    {
                        calydus->RemoveNpcFlag(UNIT_NPC_FLAG_SPELLCLICK);
                        calydus->SummonGameObject(GO_ARCHIVE_FEL_WALL_NORTH, ArchiveFelWallNorth, ArchiveFelWallNorthRot, 0s,
                            GO_SUMMON_TIMED_DESPAWN);
                    }
                    {
                        auto tomes = instance->GetGameObjectBySpawnIdStore().equal_range(SPAWN_ARCHIVE_TOME);
                        for (auto itr = tomes.first; itr != tomes.second; ++itr)
                            itr->second->DespawnOrUnsummon(0ms, 1h);
                    }
                    TheEscape();
                    break;
                default:
                    break;
            }
        }

        // Beshtal is enslaved: the button goes, and about 8 s later the warlock and Ritssyn are out of the cage on the
        // dais's rim (the cast lands about 3:32, still caged at 3:39, out at 3:41). The cage stays standing and closed;
        // the short jump carries them over the damaging fel strip between its floor and the rim
        void LeaveTheCage()
        {
            if (_outOfTheCage)
                return;
            _outOfTheCage = true;
            if (Player* player = GetWarlock())
                player->RemoveAurasDueToSpell(SPELL_ENSLAVE_DEMON_BUTTON);
            _scheduler.Schedule(8s, [this](TaskContext)
            {
                if (Player* player = GetWarlock())
                {
                    player->SetControlled(false, UNIT_STATE_ROOT);
                    player->GetMotionMaster()->MoveJump(DaisRim, 12.0f, 6.0f);
                }
                if (Creature* ritssyn = Find(NPC_RITSSYN_PRISONER))
                    ritssyn->AI()->DoAction(ACTION_LEAVE_THE_CAGE);
            });
        }

        // The hanging captive has dropped: she joins the warlock as the data's follower summon (an ally that follows and
        // fights) and the pillar's copy goes
        void CaptiveFreed(ObjectGuid captiveGuid)
        {
            Creature* captive = instance->GetCreature(captiveGuid);
            Player* player = GetWarlock();
            if (!captive || !player || _followers.count(captive->GetEntry()))
                return;
            uint32 const entry = captive->GetEntry();
            SummonPropertiesEntry const* properties = sSummonPropertiesStore.LookupEntry(SUMMON_PROPERTIES_COUNCIL);
            if (TempSummon* follower = instance->SummonCreature(entry, captive->GetPosition(), properties, 0ms, player))
            {
                _followers[entry] = follower->GetGUID();
            }
            captive->DespawnOrUnsummon();

            if (entry == NPC_JUBEKA_CAPTIVE)
                _scheduler.Schedule(1s, [this](TaskContext) { Say(NPC_JUBEKA_CAPTIVE, SAY_JUBEKA_HOUND_FOOD); });
            else if (entry == NPC_SHINFEL_CAPTIVE)
                _scheduler.Schedule(5s, [this](TaskContext) { Say(NPC_SHINFEL_CAPTIVE, SAY_SHINFEL_THANKS); });
        }

        // Jailbreak: the group reaches Calydus past the barrier (9:32-10:01), then the step ends
        void MetCalydus()
        {
            if (_metCalydus)
                return;
            _metCalydus = true;
            _scheduler.Schedule(1s, [this](TaskContext) { Say(NPC_SHINFEL_CAPTIVE, SAY_SHINFEL_WRETCHED_THING); })
                .Schedule(3s, [this](TaskContext) { Say(NPC_CALYDUS_PRISON, SAY_CALYDUS_FRIEND); })
                .Schedule(17s, [this](TaskContext) { Say(NPC_SHINFEL_CAPTIVE, SAY_SHINFEL_RULING); })
                .Schedule(21s, [this](TaskContext) { Say(NPC_JUBEKA_CAPTIVE, SAY_JUBEKA_TRUST_IT); })
                .Schedule(27s, [this](TaskContext) { Say(NPC_CALYDUS_PRISON, SAY_CALYDUS_ARCHIVES); })
                .Schedule(30s, [this](TaskContext)
                {
                    if (IsOnStep(instance, STEP_JAILBREAK))
                        SendScenarioEvent(EVENT_MEET_WITH_CALYDUS);
                });
        }

        // Nelach is dead: the freed council and Calydus talk in the archive, and once Calydus has said to take it he
        // hands over the Tome that floats at the rune circle's centre (10:46-11:08). The tome itself only glows: it is
        // never used
        void NelachDead()
        {
            if (Creature* calydus = instance->GetCreature(_calydus))
            {
                calydus->SetWalk(false);
                calydus->GetMotionMaster()->MovePoint(POINT_CALYDUS_RUNE_CIRCLE, CalydusArchive, true, CalydusArchive.GetOrientation());
            }
            _scheduler.Schedule(6s, [this](TaskContext) { Say(NPC_JUBEKA_CAPTIVE, SAY_JUBEKA_TOMES); })
                .Schedule(14s, [this](TaskContext) { Say(NPC_SHINFEL_CAPTIVE, SAY_SHINFEL_POWER); })
                .Schedule(21s, [this](TaskContext) { Say(NPC_CALYDUS_PRISON, SAY_CALYDUS_TOME); })
                .Schedule(26s, [this](TaskContext)
                {
                    Say(NPC_CALYDUS_PRISON, SAY_CALYDUS_TAKE_IT);
                    if (Creature* calydus = instance->GetCreature(_calydus))
                        calydus->AI()->DoAction(ACTION_HAND_OVER_THE_TOME);
                });
        }

        // To Fight Another Day (11:16-13:10): Jagganoth at the far side of the archive takes Shinfel; the rest run for the
        // exit gateway under fel bombardment; Zinnin falls, Jubeka stops wounded; Xel'toth bars the gateway
        void TheEscape()
        {
            if (Creature* jagganoth = instance->SummonCreature(NPC_JAGGANOTH, JagganothArchive))
            {
                _jagganoth = jagganoth->GetGUID();
                jagganoth->SetImmuneToAll(true);
            }
            _scheduler.Schedule(1s, [this](TaskContext) { JagganothSays(SAY_JAGGANOTH_INSOLENT); })
                .Schedule(4s, [this](TaskContext) { Say(NPC_SHINFEL_CAPTIVE, SAY_SHINFEL_DISCOVERED); })
                .Schedule(8s, [this](TaskContext) { JagganothSays(SAY_JAGGANOTH_SLIP_AWAY); })
                .Schedule(13s, [this](TaskContext)
                {
                    // he seizes Shinfel: she is pulled out of the group to him
                    Creature* shinfel = Follower(NPC_SHINFEL_CAPTIVE);
                    Creature* jagganoth = instance->GetCreature(_jagganoth);
                    if (!shinfel || !jagganoth)
                        return;
                    _followers.erase(NPC_SHINFEL_CAPTIVE);
                    shinfel->GetMotionMaster()->Clear();
                    shinfel->SetImmuneToAll(true);
                    shinfel->GetMotionMaster()->MoveJump(jagganoth->GetNearPosition(4.0f, 0.0f), 20.0f, 10.0f);
                    _shinfelTaken = shinfel->GetGUID();
                })
                .Schedule(15s, [this](TaskContext)
                {
                    if (Creature* shinfel = instance->GetCreature(_shinfelTaken))
                        shinfel->AI()->Talk(SAY_SHINFEL_STRUGGLES, GetWarlock());
                })
                .Schedule(19s, [this](TaskContext) { JagganothSays(SAY_JAGGANOTH_COMMAND_MY_KIND); })
                .Schedule(28s, [this](TaskContext) { Say(NPC_JUBEKA_CAPTIVE, SAY_JUBEKA_SHINFEL); })
                .Schedule(34s, [this](TaskContext) { JagganothSays(SAY_JAGGANOTH_GNATS); })
                .Schedule(37s, [this](TaskContext)
                {
                    // Jagganoth Smash (199150): he leaps into the rune circle with Shinfel gone from his side
                    if (Creature* shinfel = instance->GetCreature(_shinfelTaken))
                        shinfel->DespawnOrUnsummon();
                    if (Creature* jagganoth = instance->GetCreature(_jagganoth))
                    {
                        Movement::SpellEffectExtraData leap;
                        leap.SpellVisualId = SPELL_VISUAL_JAGGANOTH_LEAP;
                        jagganoth->GetMotionMaster()->MoveJump(JagganothSmash, 12.0f, 12.0f, EVENT_JUMP, {}, false, nullptr, &leap);
                    }
                })
                .Schedule(39s, [this](TaskContext) { JagganothSmashes(); })
                .Schedule(40s, [this](TaskContext)
                {
                    JagganothSays(SAY_JAGGANOTH_FEL_FIRE);
                    // "Burn in fel fire!": the way out burns on both sides (the live recording, 9:40-10:06)
                    instance->SummonCreatureGroup(SUMMON_GROUP_FEL_FIRES);
                    if (Creature* shinfel = instance->GetCreature(_shinfelTaken))
                        shinfel->DespawnOrUnsummon();
                    Bombard();
                })
                .Schedule(45s, [this](TaskContext)
                {
                    // Calydus runs ahead to the gateway; he is next seen at its mouth
                    if (Creature* calydus = instance->GetCreature(_calydus))
                    {
                        calydus->AI()->Talk(SAY_CALYDUS_FLEE, GetWarlock());
                        calydus->SetWalk(false);
                        calydus->GetMotionMaster()->Clear();
                        calydus->GetMotionMaster()->MovePath(PATH_CALYDUS_FLEES, false);
                    }
                })
                .Schedule(48s, [this](TaskContext) { Say(NPC_JUBEKA_CAPTIVE, SAY_JUBEKA_WARNS_ZINNIN); })
                .Schedule(55s, [this](TaskContext) { JagganothTalkingHead(CONVERSATION_JAGGANOTH_TROPHY); })
                .Schedule(41s, [this](TaskContext) { WatchForStrike(NPC_ZINNIN_CAPTIVE, ZinninFalls, [this] { ZinninStruck(); }); })
                .Schedule(73s, [this](TaskContext) { JagganothTalkingHead(CONVERSATION_JAGGANOTH_ASH); });
        }

        // Zinnin, then Jubeka, follow the warlock out until a bombardment strikes each at her spot from the video;
        // a warlock who never leads her there loses her anyway after a minute, so the scene still plays
        void WatchForStrike(uint32 entry, Position spot, std::function<void()> struck)
        {
            _scheduler.Schedule(500ms, [this, entry, spot, struck, waited = 0ms](TaskContext context) mutable
            {
                Creature* follower = Follower(entry);
                if (!follower || !follower->IsAlive())
                    return;
                waited += 500ms;
                if (follower->GetExactDist2d(spot) > STRIKE_RADIUS && waited < 60s)
                {
                    context.Repeat(500ms);
                    return;
                }
                struck();
            });
        }

        // the impact falls on the follower, who stops where it lands, on the floor: struck mid-stride she can be on
        // the straight line between two path points, under a rise in the floor
        // one bombardment: the missile falls from the sky for a second, then bursts at the target
        void FelImpact(Position const& target)
        {
            Player* player = GetWarlock();
            if (!player)
                return;
            Position const source(target.GetPositionX(), target.GetPositionY(), target.GetPositionZ() + 40.0f);
            player->SendPlayOrphanSpellVisual(source, target, SPELL_VISUAL_FEL_BOMBARDMENT_MISSILE, 1.0f, true);
            _scheduler.Schedule(1s, [this, target](TaskContext)
            {
                if (Player* warlock = GetWarlock())
                    warlock->SendPlayOrphanSpellVisual(target, SPELL_VISUAL_FEL_BOMBARDMENT, 0.0f);
            });
        }

        Creature* Strike(uint32 entry)
        {
            Creature* follower = Follower(entry);
            if (!follower)
                return nullptr;
            _followers.erase(entry);
            follower->GetMotionMaster()->Clear();
            follower->StopMoving();
            float const floor = follower->GetMapHeight(follower->GetPositionX(), follower->GetPositionY(), follower->GetPositionZ() + 3.0f);
            if (floor > follower->GetPositionZ())
                follower->NearTeleportTo(follower->GetPositionX(), follower->GetPositionY(), floor, follower->GetOrientation());
            FelImpact(follower->GetPosition());
            return follower;
        }

        void ZinninStruck()
        {
            Creature* zinnin = Strike(NPC_ZINNIN_CAPTIVE);
            if (!zinnin)
                return;
            _scheduler.Schedule(1s, [this, guid = zinnin->GetGUID()](TaskContext)
            {
                if (Creature* struck = instance->GetCreature(guid))
                    if (struck->IsAlive())
                        struck->KillSelf();
            })
                .Schedule(3s, [this](TaskContext) { Say(NPC_JUBEKA_CAPTIVE, SAY_JUBEKA_ZINNIN); })
                .Schedule(7s, [this](TaskContext)
                {
                    Say(NPC_JUBEKA_CAPTIVE, SAY_JUBEKA_DISMAY);
                    WatchForStrike(NPC_JUBEKA_CAPTIVE, JubekaFalls, [this] { JubekaStruck(); });
                });
        }

        // Jubeka is struck down wounded; she kneels where she fell and sends the warlock on
        void JubekaStruck()
        {
            Creature* jubeka = Strike(NPC_JUBEKA_CAPTIVE);
            if (!jubeka)
                return;
            _scheduler.Schedule(1s, [this, guid = jubeka->GetGUID()](TaskContext)
            {
                Creature* struck = instance->GetCreature(guid);
                if (!struck || !struck->IsAlive())
                    return;
                struck->GetMotionMaster()->MoveIdle();
                struck->CastSpell(struck, SPELL_WOUNDED, CastSpellExtraArgsInit{ .TriggerFlags = TRIGGERED_FULL_MASK });
                struck->SetStandState(UNIT_STAND_STATE_KNEEL);
                struck->AI()->Talk(SAY_JUBEKA_CLOSE_THE_PORTAL, GetWarlock());
            });
        }

        // The Smash's landing (199154) throws the warlock and whoever is with them out over the north fel wall
        void JagganothSmashes()
        {
            Creature* jagganoth = instance->GetCreature(_jagganoth);
            if (!jagganoth)
                return;
            jagganoth->SendPlaySpellVisual(jagganoth->GetPosition(), SPELL_VISUAL_JAGGANOTH_SMASH, 0, 0, 0.0f);

            auto throwOut = [](Unit* unit, Position landing)
            {
                unit->UpdateAllowedPositionZ(landing.m_positionX, landing.m_positionY, landing.m_positionZ);
                unit->GetMotionMaster()->MoveJump(landing, 20.0f, 14.0f);
            };
            if (Player* player = GetWarlock())
                throwOut(player, SmashLandingWarlock);
            uint8 i = 0;
            for (Creature* other : { Follower(NPC_JUBEKA_CAPTIVE), Follower(NPC_ZINNIN_CAPTIVE), instance->GetCreature(_calydus) })
            {
                if (other && other->IsAlive())
                    throwOut(other, SmashLandingOthers[i]);
                ++i;
            }
            if (Player* player = GetWarlock())
                jagganoth->SetFacingToObject(player);
        }

        // Fel impacts around the warlock on the way out, until Xel'toth falls (12:06)
        void Bombard()
        {
            _scheduler.Schedule(2500ms, [this](TaskContext context)
            {
                if (_xeltothDead || !IsOnStep(instance, STEP_TO_FIGHT_ANOTHER_DAY))
                    return;
                if (Player* player = GetWarlock())
                {
                    Position target = player->GetNearPosition(frand(6.0f, 14.0f), frand(0.0f, float(2 * M_PI)));
                    player->UpdateAllowedPositionZ(target.m_positionX, target.m_positionY, target.m_positionZ);
                    FelImpact(target);
                }
                context.Repeat(2500ms);
            });
        }

        // Xel'toth is dead before the exit gateway: Calydus at its mouth, Jagganoth's last word (12:57-13:03)
        void XeltothDead()
        {
            _scheduler.Schedule(2s, [this](TaskContext)
            {
                Creature* calydus = instance->GetCreature(_calydus);
                if (calydus && calydus->IsAlive())
                {
                    // he waited out the fight where the group met Xel'toth; now he runs on to the gateway
                    calydus->GetMotionMaster()->Clear();
                    calydus->GetMotionMaster()->MovePoint(POINT_CALYDUS_GATEWAY, CalydusGatewayMouth, true,
                        CalydusGatewayMouth.GetOrientation());
                }
                else
                    calydus = SummonCalydus(CalydusGatewayMouth);
                if (calydus)
                    calydus->AI()->Talk(SAY_CALYDUS_WAY_OPEN, GetWarlock());
            })
                .Schedule(7s, [this](TaskContext) { JagganothTalkingHead(CONVERSATION_JAGGANOTH_NOT_OVER); });
        }

        TaskScheduler _scheduler;
        ObjectGuid _player;
        ObjectGuid _calydus;
        ObjectGuid _felWall;
        uint8 _barrierControlsUsed = 0;
        uint8 _barrierControlMask = 0;
        uint32 _wallCheck = 0;
        std::unordered_map<ObjectGuid, uint32> _thrownAt;
        ObjectGuid _jagganoth;
        ObjectGuid _shinfelTaken;
        std::unordered_map<uint32, ObjectGuid> _followers;
        uint32 _step = 0;
        bool _monologue = false;
        bool _outOfTheCage = false;
        bool _metCalydus = false;
        bool _xeltothDead = false;
        ObjectGuid _exitVortex;
        ObjectGuid _heartWarlock;
        ObjectGuid _heartCalydus;
        bool _heartCalydusLeads = false;
        uint32 _heartCheck = 0;
        bool _heartStaged = false;
        bool _heartPlaced = false;
    };

    InstanceScript* GetInstanceScript(InstanceMap* map) const override
    {
        return new instance_dreadscar_rift_scenario_InstanceMapScript(map);
    }
};

// Scenario spawns that fight the warlock: the template's faction is a placeholder (35), so they turn hostile here
struct npc_dreadscar_scenario_hostile : public ScriptedAI
{
    using ScriptedAI::ScriptedAI;

    void JustAppeared() override
    {
        me->SetFaction(FACTION_MONSTER);
    }
};

// 98771 - Ritssyn Flamescowl, Jagganoth's prisoner: caged with the warlock, out with them onto the dais's rim once
// Beshtal is enslaved (beside the player at 3:46), helps against Beshtal from there, then kneels, wounded, and stays
// (he does not follow; 5:00-5:15). He fights from the rim with his staff: Chaos Bolt, Immolate between
struct npc_ritssyn_flamescowl_prisoner : public ScriptedAI
{
    npc_ritssyn_flamescowl_prisoner(Creature* creature) : ScriptedAI(creature)
    {
        SetCombatMovement(false);
    }

    void SetGUID(ObjectGuid const& guid, int32 /*id*/) override
    {
        if (Creature* beshtal = ObjectAccessor::GetCreature(*me, guid))
            AttackStart(beshtal);
    }

    void DoAction(int32 action) override
    {
        if (action == ACTION_LEAVE_THE_CAGE)
        {
            Position rim = RitssynOnTheRim;
            me->UpdateAllowedPositionZ(rim.m_positionX, rim.m_positionY, rim.m_positionZ);
            me->GetMotionMaster()->MoveJump(rim, 12.0f, 6.0f);
            me->SetHomePosition(rim);
            return;
        }
        if (action != ACTION_KNEEL)
            return;
        me->CombatStop(true);
        me->SetReactState(REACT_PASSIVE);
        me->GetMotionMaster()->Clear();
        me->SetStandState(UNIT_STAND_STATE_KNEEL);
        Player* player = me->SelectNearestPlayer(100.0f);
        ObjectGuid const p = player ? player->GetGUID() : ObjectGuid::Empty;
        _scheduler.Schedule(5s, [this, p](TaskContext) { Talk(EMOTE_RITSSYN_SCREAM, ObjectAccessor::GetPlayer(*me, p)); })
            .Schedule(6s, [this, p](TaskContext) { Talk(SAY_RITSSYN_THAT_WAS_JUBEKA, ObjectAccessor::GetPlayer(*me, p)); })
            .Schedule(10s, [this, p](TaskContext) { Talk(SAY_RITSSYN_FIND_THE_OTHERS, ObjectAccessor::GetPlayer(*me, p)); })
            .Schedule(20s, [this, p](TaskContext) { Talk(SAY_RITSSYN_LEAVE_ME, ObjectAccessor::GetPlayer(*me, p)); });
    }

    void UpdateAI(uint32 diff) override
    {
        _scheduler.Update(diff);
        if (!UpdateVictim() || me->HasUnitState(UNIT_STATE_CASTING))
            return;
        if (_chaosBoltReady)
        {
            _chaosBoltReady = false;
            DoCastVictim(SPELL_RITSSYN_CHAOS_BOLT);
            _scheduler.Schedule(9s, [this](TaskContext) { _chaosBoltReady = true; });
        }
        else
            DoCastVictim(SPELL_RITSSYN_IMMOLATE);
    }

private:
    TaskScheduler _scheduler;
    bool _chaosBoltReady = true;
};

// 98836 - Beshtal, Jagganoth's Jailer, on the dais. 199336 Enslave Beshtal, cast from inside the cage through the extra
// action button (199338), binds him: he obeys and the warlock is let out of the cage onto the dais's rim (step 1945,
// event 47179); there the enslavement breaks and he is fought with Ritssyn's help (event 47333 on his death, 4:13-4:55)
struct npc_beshtal : public ScriptedAI
{
    using ScriptedAI::ScriptedAI;

    void Reset() override
    {
        _enslaved = false;
        _dyingLine = false;
        _scheduler.CancelAll();
    }

    void SetGUID(ObjectGuid const& playerGuid, int32 /*id*/) override
    {
        if (_enslaved || !IsOnStep(me->GetMap(), STEP_THE_DREAD_WARDEN))
            return;

        _enslaved = true;
        SendEvent(me, EVENT_BESHTAL_ENSLAVED);
        if (Player* player = ObjectAccessor::GetPlayer(*me, playerGuid))
            me->SetFacingToObject(player);
        _scheduler.Schedule(3s, [this, playerGuid](TaskContext) { Talk(SAY_BESHTAL_OBEYS, ObjectAccessor::GetPlayer(*me, playerGuid)); })
            .Schedule(23s, [this, playerGuid](TaskContext)
            {
                Player* player = ObjectAccessor::GetPlayer(*me, playerGuid);
                if (!player)
                    return;
                Talk(SAY_BESHTAL_FURIOUS, player);
                me->SetFaction(FACTION_MONSTER);
                me->SetImmuneToPC(false);
                AttackStart(player);
                if (Creature* ritssyn = me->FindNearestCreature(NPC_RITSSYN_PRISONER, 60.0f))
                    ritssyn->AI()->SetGUID(me->GetGUID(), 0);
            });
    }

    void DamageTaken(Unit* /*attacker*/, uint32& damage, DamageEffectType /*damageType*/, SpellInfo const* /*spellInfo*/) override
    {
        if (!_dyingLine && me->HealthBelowPctDamaged(15, damage))
        {
            _dyingLine = true;
            Talk(SAY_BESHTAL_DYING);
        }
    }

    void JustDied(Unit* /*killer*/) override
    {
        SendEvent(me, EVENT_ESCAPE_THE_JAILER);
        if (Creature* ritssyn = me->FindNearestCreature(NPC_RITSSYN_PRISONER, 60.0f))
            ritssyn->AI()->DoAction(ACTION_KNEEL);
    }

    void UpdateAI(uint32 diff) override
    {
        _scheduler.Update(diff);
        UpdateVictim();
    }

private:
    TaskScheduler _scheduler;
    bool _enslaved = false;
    bool _dyingLine = false;
};

// 199336 - Enslave Beshtal
class spell_warlock_enslave_beshtal : public SpellScript
{
    void HandleDummy(SpellEffIndex /*effIndex*/) const
    {
        Creature* beshtal = GetHitCreature();
        Unit* caster = GetCaster();
        if (beshtal && caster && beshtal->IsAIEnabled())
            beshtal->AI()->SetGUID(caster->GetGUID(), 0);
    }

    void Register() override
    {
        OnEffectHitTarget += SpellEffectFn(spell_warlock_enslave_beshtal::HandleDummy, EFFECT_0, SPELL_EFFECT_DUMMY);
    }
};

// 192217 - Releasing: the click on a hanging captive (her spawn's npc_spellclick_spells), 1.5 s; she drops whatever
// state her guards are in (the live recording, 5:22: "Releasing" on Jubeka mid-fight)
// 86855 - Collecting, the click on Calydus in the archive (npc_spellclick_spells): its own effects (an unrelated item and
// two casts) are kept off, and Calydus opens his loot. Elsewhere the spell is left alone
class spell_dreadscar_collecting : public SpellScript
{
    // The spell targets only its caster, so the clicked Calydus is not kept as its target: he is the one in reach
    Creature* Calydus() const
    {
        Unit* caster = GetCaster();
        if (!caster->GetInstanceScript() || !IsOnStep(caster->GetMap(), STEP_THE_PIT_LORDS_SECRETS))
            return nullptr;
        return caster->FindNearestCreature(NPC_CALYDUS_PRISON, 40.0f);
    }

    bool OnCalydus() const { return Calydus() != nullptr; }

    void PreventOnCalydus(SpellEffIndex effIndex)
    {
        if (OnCalydus())
            PreventHitDefaultEffect(effIndex);
    }

    void HandleAfterCast()
    {
        if (Creature* calydus = Calydus())
            if (calydus->IsAIEnabled())
                calydus->AI()->SetGUID(GetCaster()->GetGUID(), 0);
    }

    void Register() override
    {
        OnEffectHitTarget += SpellEffectFn(spell_dreadscar_collecting::PreventOnCalydus, EFFECT_ALL, SPELL_EFFECT_ANY);
        AfterCast += SpellCastFn(spell_dreadscar_collecting::HandleAfterCast);
    }
};

class spell_dreadscar_releasing : public SpellScript
{
    void HandleDummy(SpellEffIndex /*effIndex*/) const
    {
        if (Creature* captive = GetHitCreature())
            if (captive->IsAIEnabled())
                captive->AI()->DoAction(ACTION_RELEASE);
    }

    void Register() override
    {
        OnEffectHitTarget += SpellEffectFn(spell_dreadscar_releasing::HandleDummy, EFFECT_0, SPELL_EFFECT_DUMMY);
    }
};

// 101050 - Calydus, in Jagganoth's prison. Never seen walking between his stations: the instance places him at each.
// At the ramp top he begs, offers his help and runs off (5:26-5:52); past the barrier he calls the group over (9:27);
// in the archive, after Nelach, a click on him (86855 Collecting) opens his loot, the Tome of Blighted Implements, which
// ends step 1950
struct npc_calydus_prison : public ScriptedAI
{
    using ScriptedAI::ScriptedAI;

    void DoAction(int32 action) override
    {
        if (action == ACTION_WAIT_PAST_THE_BARRIER)
            _waitingPastTheBarrier = true;
        else if (action == ACTION_HAND_OVER_THE_TOME)
            me->SetNpcFlag(UNIT_NPC_FLAG_SPELLCLICK);
    }

    // The Collecting cast is done: each player loots his own tome off Calydus
    void SetGUID(ObjectGuid const& guid, int32 /*id*/) override
    {
        Player* player = ObjectAccessor::GetPlayer(*me, guid);
        if (!player || !IsOnStep(me->GetMap(), STEP_THE_PIT_LORDS_SECRETS))
            return;
        std::unique_ptr<Loot>& loot = me->m_personalLoot[player->GetGUID()];
        if (!loot || (loot->isLooted() && !player->HasItemCount(ITEM_TOME_OF_BLIGHTED_IMPLEMENTS, 1, true)))
        {
            loot.reset(new Loot(me->GetMap(), me->GetGUID(), LOOT_CORPSE, nullptr));
            loot->FillLoot(LOOT_CALYDUS_TOME, LootTemplates_Creature, player, true);
        }
        if (!loot->isLooted())
            player->SendLoot(*loot);
    }

    void MoveInLineOfSight(Unit* who) override
    {
        Player* player = who->ToPlayer();
        if (!player || player->IsGameMaster())
            return;

        if (!_rampDone && IsOnStep(me->GetMap(), STEP_THE_SHATTERED_COUNCIL) && me->IsWithinDist(player, 15.0f))
        {
            _rampDone = true;
            ObjectGuid const p = player->GetGUID();
            me->SetFacingToObject(player);
            _scheduler.Schedule(0s, [this, p](TaskContext) { Talk(SAY_CALYDUS_DONT_HURT, ObjectAccessor::GetPlayer(*me, p)); })
                .Schedule(5s, [this, p](TaskContext) { Talk(SAY_CALYDUS_SERVANT, ObjectAccessor::GetPlayer(*me, p)); })
                .Schedule(20s, [this, p](TaskContext) { Talk(SAY_CALYDUS_DISTRACT, ObjectAccessor::GetPlayer(*me, p)); })
                .Schedule(26s, [this](TaskContext)
                {
                    me->SetWalk(false);
                    me->GetMotionMaster()->MovePoint(POINT_CALYDUS_RUNS_OFF, CalydusRunsOff);
                    me->DespawnOrUnsummon(4s);
                });
        }
        else if (_waitingPastTheBarrier && me->IsWithinDist(player, 35.0f))
        {
            _waitingPastTheBarrier = false;
            Talk(SAY_CALYDUS_THIS_WAY, player);
        }
    }

    void UpdateAI(uint32 diff) override
    {
        _scheduler.Update(diff);
    }

private:
    TaskScheduler _scheduler;
    bool _rampDone = false;
    bool _waitingPastTheBarrier = false;
};

// 99147 Jubeka, 99145 Zinnin, 99146 Shinfel: the shattered council, hanging chained on three spike pillars around the
// dais (the live recording's 5:22, 6:06, 6:26). Each drops at the warlock's click (192217 Releasing), whatever state her
// guards are in, and joins the warlock (the instance's CaptiveFreed)
struct npc_dreadscar_scenario_captive : public ScriptedAI
{
    using ScriptedAI::ScriptedAI;

    void JustAppeared() override
    {
        // held up by the chains, not flying: the ground tier keeps their poses the standing ones
        me->SetDisableGravity(true, false);
        me->SetImmuneToAll(true);
        // arms raised to the chains: the overhead channel stands in for each captive's own pose in the recording
        me->SetEmoteState(EMOTE_STATE_SPELL_CHANNEL_OMNI);
        ChainToThePillar();
    }

    // Chained by the wrists and ankles to the pillar at the captive's back: an invisible anchor on the pillar face for
    // each limb, holding a cosmetic chain beam to it
    void ChainToThePillar()
    {
        struct Link { float side, back, up; uint32 spell; };
        static Link const links[] =
        {
            { -1.3f, 0.8f, 2.8f, SPELL_CHAINS_LEFT_HAND  },
            {  1.3f, 0.8f, 2.8f, SPELL_CHAINS_RIGHT_HAND },
            { -2.4f, -2.4f, -2.0f, SPELL_CHAINS_LEFT_FOOT  }, // ankles: down and out to the flared pillar base
            {  2.4f, -2.4f, -2.0f, SPELL_CHAINS_RIGHT_FOOT },
        };
        float const o = me->GetOrientation();
        for (Link const& link : links)
        {
            // the captive faces away from the pillar: back is behind it, side is to its left (negative) or right
            float const x = me->GetPositionX() - std::cos(o) * link.back + std::cos(o - float(M_PI) / 2) * link.side;
            float const y = me->GetPositionY() - std::sin(o) * link.back + std::sin(o - float(M_PI) / 2) * link.side;
            Position const at = { x, y, me->GetPositionZ() + link.up, o };
            if (TempSummon* anchor = me->SummonCreature(NPC_CHAIN_ANCHOR, at, TEMPSUMMON_MANUAL_DESPAWN))
            {
                anchor->SetDisableGravity(true);
                anchor->CastSpell(me, link.spell, CastSpellExtraArgsInit{ .TriggerFlags = TRIGGERED_FULL_MASK });
                _anchors.push_back(anchor->GetGUID());
            }
        }
    }

    void BreakChains()
    {
        for (ObjectGuid const& guid : _anchors)
            if (Creature* anchor = ObjectAccessor::GetCreature(*me, guid))
                anchor->DespawnOrUnsummon();
        _anchors.clear();
    }

    void MoveInLineOfSight(Unit* who) override
    {
        Player* player = who->ToPlayer();
        if (_spoke || !player || player->IsGameMaster() || !me->IsWithinDist(player, 30.0f))
            return;
        _spoke = true;
        if (me->GetEntry() == NPC_SHINFEL_CAPTIVE)
            Talk(SAY_SHINFEL_WEAK_TORTURE, player);
    }

    void DoAction(int32 action) override
    {
        if (action != ACTION_RELEASE || _freed || !IsOnStep(me->GetMap(), STEP_THE_SHATTERED_COUNCIL))
            return;
        _freed = true;
        me->RemoveNpcFlag(UNIT_NPC_FLAG_SPELLCLICK);
        uint32 eventId = EVENT_JUBEKA_FREED;
        if (me->GetEntry() == NPC_ZINNIN_CAPTIVE)
            eventId = EVENT_ZINNIN_FREED;
        else if (me->GetEntry() == NPC_SHINFEL_CAPTIVE)
            eventId = EVENT_SHINFEL_FREED;
        SendEvent(me, eventId);
        BreakChains();
        me->SetEmoteState(EMOTE_ONESHOT_NONE);
        me->SetDisableGravity(false);
        me->GetMotionMaster()->MoveFall();
        me->m_Events.AddEventAtOffset([this]
        {
            if (InstanceScript* instance = me->GetInstanceScript())
                instance->SetGuidData(DATA_CAPTIVE_FREED, me->GetGUID());
        }, 2s);
    }

private:
    bool _spoke = false;
    bool _freed = false;
    GuidVector _anchors;
};

// 99397 Dreadscar Sunderer, 98813 Bloodscent Felhound, 98878 Dreadscar Torturer: hostiles by the captives' pillars,
// with their lines; their deaths free nobody
struct npc_dreadscar_captive_guard : public ScriptedAI
{
    using ScriptedAI::ScriptedAI;

    void JustAppeared() override
    {
        me->SetFaction(FACTION_MONSTER);
    }

    void MoveInLineOfSight(Unit* who) override
    {
        Player* player = who->ToPlayer();
        if (!_spoke && player && !player->IsGameMaster() && me->IsWithinDist(player, 30.0f))
        {
            _spoke = true;
            ObjectGuid const p = player->GetGUID();
            if (me->GetEntry() == NPC_DREADSCAR_SUNDERER)
                Talk(SAY_SUNDERER_ESCAPED, player);
            else if (me->GetEntry() == NPC_DREADSCAR_TORTURER)
            {
                if (Creature* zinnin = me->FindNearestCreature(NPC_ZINNIN_CAPTIVE, 25.0f))
                {
                    Talk(SAY_TORTURER_SILENT_WORGEN, player);
                    ObjectGuid const z = zinnin->GetGUID();
                    _scheduler.Schedule(2s, [this, z, p](TaskContext)
                    {
                        if (Creature* captive = ObjectAccessor::GetCreature(*me, z))
                            captive->AI()->Talk(SAY_ZINNIN_SILENCE_1, ObjectAccessor::GetPlayer(*me, p));
                    });
                }
                else
                    _scheduler.Schedule(4s, [this, p](TaskContext) { Talk(SAY_TORTURER_HER_MIND, ObjectAccessor::GetPlayer(*me, p)); });
            }
        }
        ScriptedAI::MoveInLineOfSight(who);
    }

    void UpdateAI(uint32 diff) override
    {
        _scheduler.Update(diff);
        if (!UpdateVictim())
            return;
    }

private:
    TaskScheduler _scheduler;
    bool _spoke = false;
};

// 99516 - Nelach, the All-Seeing, Keeper of the Archives: the archive's fight (10:30-10:40)
struct npc_nelach_the_all_seeing : public ScriptedAI
{
    using ScriptedAI::ScriptedAI;

    void JustAppeared() override
    {
        me->SetFaction(FACTION_MONSTER);
    }

    void JustEngagedWith(Unit* who) override
    {
        Talk(SAY_NELACH_INTRUDERS, who);
    }

    void JustDied(Unit* /*killer*/) override
    {
        Talk(SAY_NELACH_DEATH);
        if (InstanceScript* instance = me->GetInstanceScript())
            instance->SetData(DATA_NELACH_DEAD, 1);
    }
};

// 98834 - Xel'toth, fought before the exit gateway at the end of the escape (12:35)
struct npc_xeltoth : public ScriptedAI
{
    using ScriptedAI::ScriptedAI;

    void JustAppeared() override
    {
        me->SetFaction(FACTION_MONSTER);
    }

    void JustDied(Unit* /*killer*/) override
    {
        if (InstanceScript* instance = me->GetInstanceScript())
            instance->SetData(DATA_XELTOTH_DEAD, 1);
    }
};

// Past the fel barrier, where Calydus waits: the group reaches him, talks, and Jailbreak ends (step 1953)
struct at_dreadscar_scenario_jailbreak : AreaTriggerAI
{
    using AreaTriggerAI::AreaTriggerAI;

    void OnUnitEnter(Unit* unit) override
    {
        Player* player = unit->ToPlayer();
        if (!player || player->IsGameMaster() || !IsOnStep(at->GetMap(), STEP_JAILBREAK))
            return;
        if (InstanceScript* instance = at->GetInstanceScript())
            instance->SetData(DATA_MET_CALYDUS, 1);
    }
};

// The way out through the gateway, once Xel'toth is dead: To Fight Another Day (step 1952). The step's reward is The
// New Blood itself (Scenario::CompleteStep rewards ScenarioStep.RewardQuestID); then Exit Teleport takes the warlock to
// the Circle
struct at_dreadscar_scenario_way_out : AreaTriggerAI
{
    using AreaTriggerAI::AreaTriggerAI;

    void OnUnitEnter(Unit* unit) override
    {
        Player* player = unit->ToPlayer();
        InstanceScript* instance = at->GetInstanceScript();
        if (!player || player->IsGameMaster() || !instance || !IsOnStep(at->GetMap(), STEP_TO_FIGHT_ANOTHER_DAY)
            || !instance->GetData(DATA_XELTOTH_DEAD))
            return;
        SendEvent(at, EVENT_ESCAPE_FROM_JAGGANOTHS_LAIR);
        player->m_Events.AddEventAtOffset([player]
        {
            if (player->GetMapId() == MAP_DREADSCAR_RIFT_SCENARIO && !player->IsBeingTeleported())
                player->CastSpell(player, SPELL_EXIT_TELEPORT, CastSpellExtraArgsInit{ .TriggerFlags = TRIGGERED_FULL_MASK });
        }, 3s);
    }
};

// ---------------------------------------------------------------------------------------------------------------------
// The Heart of the Dreadscar (40731), scenario 998 on this map (video 44:10-47:40). Nothing in the data sends its events:
// Jagganoth's death sends 48186 and gives the heart (2058 is the data's AcquireItem); the altar in the Seat of the
// Overlord takes the heart (48182), the armies answer after a wait (48187), and the Order Hall Transition (201205) takes the
// warlock to the hall and credits Dreadscar Rift claimed

// 101892 - Jagganoth, Overlord of the Dreadscar, 998's boss (98831 is 962's, hidden from a warlock on 40731). The
// template's spell list is empty and his one named spell (199150 Smash) is a jump to a marker, so he fights in melee
// for now; his abilities are for the combat-log pass
struct boss_jagganoth_heart_of_the_dreadscar : public ScriptedAI
{
    using ScriptedAI::ScriptedAI;

    // His yells reach the whole map: from the gateway up to the archive the warlock is taunted as they come
    enum
    {
        SAY_LITTLE_WARLOCK_RETURNS      = 0, // 103851, the warlock steps off the gateway
        SAY_FRIENDS_AMUSE_MEPHISTROTH   = 1, // 103852, between the fires
        SAY_A_GIFT_FOR_HIM              = 2, // 103853, past the fires
        SAY_YOU_WILL_BE_BROKEN          = 3, // 103854, at the archive
        SAY_NOT_POSSIBLE                = 4, // 103855, at half health
        SAY_CANNOT_BE                   = 5, // 103856, at a fifth
        SAY_MEPHISTROTH_WILL_TAKE_YOU   = 6  // 103861, his death
    };

    struct Taunt
    {
        uint8 group;
        bool (*reached)(Player const* player, Creature const* me);
    };

    static constexpr Position Arrival = { 3088.24f, 832.72f, 244.97f, 0.0f };

    static bool OffTheGateway(Player const* player, Creature const*) { return player->GetExactDist2d(Arrival) > 8.0f; }
    static bool AmongTheFires(Player const* player, Creature const*) { return player->GetPositionY() > 880.0f; }
    static bool PastTheFires(Player const* player, Creature const*) { return player->GetPositionY() > 912.0f; }
    static bool AtTheArchive(Player const* player, Creature const* me) { return player->GetExactDist2d(me) < 30.0f; }

    static constexpr Taunt Taunts[] =
    {
        { SAY_LITTLE_WARLOCK_RETURNS,    &OffTheGateway },
        { SAY_FRIENDS_AMUSE_MEPHISTROTH, &AmongTheFires },
        { SAY_A_GIFT_FOR_HIM,            &PastTheFires },
        { SAY_YOU_WILL_BE_BROKEN,        &AtTheArchive }
    };

    static constexpr uint32 POINT_CRAWL_CENTRE = 1;

    void JustAppeared() override
    {
        me->SetFaction(FACTION_MONSTER);
        // the heart is only to be had from his corpse: it lies there for as long as the instance does
        me->SetCorpseDelay(WEEK, true);
        // not to be fought before "Come, warlock! You will be broken!" (the video, 0:47)
        me->SetImmuneToPC(true);
    }

    void EnterEvadeMode(EvadeReason why) override
    {
        if (_crawling)
            return;
        ScriptedAI::EnterEvadeMode(why);
    }

    // The killing blow does not kill him: he crawls back to the rune circle's centre and dies there (the video, 1:38-1:45)
    void Crawl()
    {
        _crawling = true;
        me->SetReactState(REACT_PASSIVE);
        me->AttackStop();
        me->SetImmuneToPC(true);
        me->GetMotionMaster()->Clear();
        if (me->GetExactDist2d(HeartArenaCentre) < 2.0f)
        {
            me->KillSelf();
            return;
        }
        me->SetWalk(true);
        me->GetMotionMaster()->MovePoint(POINT_CRAWL_CENTRE, HeartArenaCentre);
    }

    void MovementInform(uint32 type, uint32 id) override
    {
        if (type == POINT_MOTION_TYPE && id == POINT_CRAWL_CENTRE)
            me->KillSelf();
    }

    // He stands in the archive's rune circle, where 962's tome is: in 962 he is hidden from the warlock (40731), and he
    // must not fight there either
    bool CanAIAttack(Unit const* /*who*/) const override
    {
        return RunsScenario(me->GetMap(), SCENARIO_THE_HEART_OF_THE_DREADSCAR);
    }

    void MoveInLineOfSight(Unit* who) override
    {
        if (RunsScenario(me->GetMap(), SCENARIO_THE_HEART_OF_THE_DREADSCAR))
            ScriptedAI::MoveInLineOfSight(who);
    }

    void DamageTaken(Unit* attacker, uint32& damage, DamageEffectType /*damageType*/, SpellInfo const* /*spellInfo*/) override
    {
        if (_crawling)
        {
            if (attacker != me)
                damage = 0;
            return;
        }
        if (damage >= me->GetHealth())
        {
            damage = me->GetHealth() - 1;
            Crawl();
        }
        if (!_half && me->HealthBelowPctDamaged(50, damage))
        {
            _half = true;
            Talk(SAY_NOT_POSSIBLE);
        }
        if (!_fifth && me->HealthBelowPctDamaged(20, damage))
        {
            _fifth = true;
            Talk(SAY_CANNOT_BE);
        }
    }

    void JustDied(Unit* /*killer*/) override
    {
        Talk(SAY_MEPHISTROTH_WILL_TAKE_YOU);
        SendEvent(me, EVENT_JAGGANOTH_DEFEATED);
        // the heart is cut out of the body: a quest click on the corpse (spellclick 200095 Extracting Heart,
        // spell_dreadscar_extracting_heart; the template's INTERACT_WHILE_DEAD type flag lets the client offer it).
        // Death clears the npcflags, so the click comes back once he is a corpse. He is still of a hostile faction, and
        // the client offers no click on a hostile unit without INTERACT_WHILE_HOSTILE; the crawl's immunity comes off too
        Creature* self = me;
        me->m_Events.AddEventAtOffset([self]
        {
            self->SetImmuneToPC(false);
            self->SetUnitFlag2(UNIT_FLAG2_INTERACT_WHILE_HOSTILE);
            self->SetNpcFlag(UNIT_NPC_FLAG_SPELLCLICK);
        }, 500ms);
        if (InstanceScript* instance = me->GetInstanceScript())
            instance->SetData(DATA_HEART_JAGGANOTH_DEAD, 1);
    }

    void UpdateAI(uint32 diff) override
    {
        if (!RunsScenario(me->GetMap(), SCENARIO_THE_HEART_OF_THE_DREADSCAR))
        {
            if (me->IsEngaged())
                EnterEvadeMode(EvadeReason::Other);
            return;
        }
        Taunt(diff);
        if (_crawling)
            return;
        UpdateVictim();
    }

private:
    // One taunt at a time, each once, a few seconds apart so a quick warlock does not hear them over each other
    void Taunt(uint32 diff)
    {
        if (_nextTaunt >= std::size(Taunts))
            return;
        if (_tauntWait > diff)
        {
            _tauntWait -= diff;
            return;
        }
        _tauntWait = 500;

        for (MapReference const& ref : me->GetMap()->GetPlayers())
        {
            Player const* player = ref.GetSource();
            if (!player->IsAlive() || player->IsGameMaster() || !Taunts[_nextTaunt].reached(player, me))
                continue;
            Talk(Taunts[_nextTaunt].group);
            if (Taunts[_nextTaunt].group == SAY_YOU_WILL_BE_BROKEN)
            {
                me->SetImmuneToPC(false);
                AttackStart(const_cast<Player*>(player));
            }
            ++_nextTaunt;
            _tauntWait = 6000;
            return;
        }
    }

    size_t _nextTaunt = 0;
    uint32 _tauntWait = 0;
    bool _half = false;
    bool _fifth = false;
    bool _crawling = false;
};

// 246148 The Heart of the Ruler, the outline on the Seat of the Overlord: a use with the heart (the Placing cast) places it; the armies then answer on their
// own (the walkthrough of the time: the last criterion completes by waiting), and the transition follows
// Mephistroth's image, behind the heart
Position const HeartMephistroth = { 3168.53f, 1163.59f, 289.585f, 3.97236f };

// the Dreadscar come up the hill: where each one appears on the slope below the Seat and where it stands
struct DreadscarArmyMember
{
    uint32 Entry;
    Position Start;
    Position Stand;
};

std::array<DreadscarArmyMember, 10> const HeartDreadscarArmy =
{ {
    { NPC_BULZAN,           { 3086.72f, 1074.75f, 278.60f }, { 3130.0f, 1120.0f, 287.5f, 0.85f } },
    { NPC_DREADSCAR_RAIDER, { 3071.07f, 1061.13f, 274.83f }, { 3118.0f, 1112.0f, 286.0f, 0.85f } },
    { NPC_DREADSCAR_RAIDER, { 3078.33f, 1048.94f, 273.06f }, { 3125.0f, 1102.0f, 286.4f, 0.85f } },
    { NPC_DREADSCAR_RAIDER, { 3074.32f, 1066.96f, 276.09f }, { 3121.0f, 1118.0f, 286.6f, 0.85f } },
    { NPC_DREADSCAR_RAIDER, { 3076.68f, 1058.00f, 274.31f }, { 3122.0f, 1109.0f, 286.2f, 0.85f } },
    { NPC_DREADSCAR_RAIDER, { 3080.09f, 1063.70f, 275.69f }, { 3127.0f, 1113.0f, 286.8f, 0.85f } },
    { NPC_DREADSCAR_RAIDER, { 3082.26f, 1054.68f, 274.42f }, { 3130.0f, 1106.0f, 286.6f, 0.85f } },
    { NPC_DREADSCAR_RAIDER, { 3073.47f, 1051.81f, 272.88f }, { 3119.0f, 1104.0f, 286.0f, 0.85f } },
    { NPC_DREADSCAR_RAIDER, { 3086.09f, 1060.36f, 275.89f }, { 3133.0f, 1111.0f, 287.2f, 0.85f } },
    { NPC_DREADSCAR_RAIDER, { 3067.66f, 1055.55f, 273.55f }, { 3115.0f, 1108.0f, 285.8f, 0.85f } },
} };

// the Legion chains that form on the placed heart
std::array<Position, 4> const HeartChains =
{ {
    { 3158.31f, 1141.19f, 299.588f, 1.12326f }, { 3141.82f, 1156.67f, 293.389f, 3.69949f },
    { 3158.88f, 1140.16f, 293.232f, 1.05329f }, { 3142.78f, 1156.07f, 299.581f, 3.61868f },
} };

// Mephistroth's image behind the heart and his three lines, then the Dreadscar come up the hill to their new lord,
// Calydus speaks for them, the armies are commanded and the transition takes the warlock to the hall
static void TheDreadscarAnswer(Player* player)
{
    Map* map = player->GetMap();
    auto inScene = [player] { return player->GetMapId() == MAP_DREADSCAR_RIFT_SCENARIO && !player->IsBeingTeleported(); };
    // he speaks from the image itself (the video shows no talking head)
    ObjectGuid imageGuid;
    if (Creature* image = map->SummonCreature(NPC_MEPHISTROTH_IMAGE, HeartMephistroth, nullptr, 21s))
    {
        image->SetDisplayId(DISPLAY_MEPHISTROTH_IMAGE); // the scene's own model (his conversation actor's), not the template's
        imageGuid = image->GetGUID();
    }
    auto speak = [player, map, imageGuid, inScene](uint8 group)
    {
        if (inScene())
            if (Creature* image = map->GetCreature(imageGuid))
                image->AI()->Talk(group, player);
    };
    speak(SAY_MEPHISTROTH_SLAIN);
    player->m_Events.AddEventAtOffset([speak] { speak(SAY_MEPHISTROTH_SAVOR); }, 8s);
    player->m_Events.AddEventAtOffset([player, map, speak]
    {
        speak(SAY_MEPHISTROTH_MEET_AGAIN);
        if (player->GetMapId() != MAP_DREADSCAR_RIFT_SCENARIO)
            return;
        for (DreadscarArmyMember const& member : HeartDreadscarArmy)
            if (Creature* demon = map->SummonCreature(member.Entry, member.Start, nullptr, 40s))
            {
                demon->SetWalk(true);
                demon->GetMotionMaster()->MovePoint(0, member.Stand);
            }
    }, 16s);
    player->m_Events.AddEventAtOffset([player, inScene]
    {
        if (!inScene())
            return;
        if (Creature* calydus = player->FindNearestCreature(NPC_CALYDUS_PRISON, 60.0f))
        {
            calydus->SetFacingToObject(player);
            calydus->AI()->Talk(SAY_CALYDUS_COME_TO_SERVE, player);
        }
    }, 32s);
    player->m_Events.AddEventAtOffset([player, inScene]
    {
        if (!inScene())
            return;
        SendEvent(player, EVENT_ARMIES_COMMANDED);
        player->m_Events.AddEventAtOffset([player, inScene]
        {
            if (inScene())
                player->CastSpell(player, SPELL_ORDER_HALL_TRANSITION, CastSpellExtraArgsInit{ .TriggerFlags = TRIGGERED_FULL_MASK });
        }, 3s);
    }, 37s);
}

struct go_seat_of_the_overlord_altar : public GameObjectAI
{
    go_seat_of_the_overlord_altar(GameObject* go) : GameObjectAI(go) { }

    void InitializeAI() override
    {
        // the outline look: the object's two visual fields carry one effect each, the fade and the yellow
        me->SetUInt32Value(GAMEOBJECT_SPELL_VISUAL_ID, SPELL_VISUAL_HEART_OUTLINE_FADE);
        me->SetUInt32Value(GAMEOBJECT_STATE_SPELL_VISUAL_ID, SPELL_VISUAL_HEART_OUTLINE_GLOW);
    }

    bool OnGossipHello(Player* player) override
    {
        if (!IsOnStep(me->GetMap(), STEP_BECOMING_THE_OVERLORD))
            return true;

        if (_heartPlaced || !player->HasItemCount(ITEM_HEART_OF_THE_OVERLORD, 1))
            return true;

        player->DestroyItemCount(ITEM_HEART_OF_THE_OVERLORD, 1, true);
        _heartPlaced = true;
        SendEvent(me, EVENT_HEART_PLACED);
        // a warlock who leaves during the ending gets it again on the way back in
        if (InstanceScript* instance = me->GetInstanceScript())
            instance->SetData(DATA_HEART_PLACED, 1);
        PlaceTheHeart();
        TheDreadscarAnswer(player);
        return true;
    }

private:
    // the outline gives way to the heart itself, and the Legion chains form on it
    void PlaceTheHeart()
    {
        Map* map = me->GetMap();
        auto place = [map](uint32 entry, Position const& pos)
        {
            QuaternionData const rot = QuaternionData::fromEulerAnglesZYX(pos.GetOrientation(), 0.0f, 0.0f);
            if (GameObject* go = GameObject::CreateGameObject(entry, map, pos, rot, 255, GO_STATE_READY))
            {
                PhasingHandler::InitDbPhaseShift(go->GetPhaseShift(), PHASE_USE_FLAGS_ALWAYS_VISIBLE, 0, 0);
                map->AddToMap(go);
            }
        };
        place(GO_HEART_OF_THE_RULER_PLACED, *me);
        for (Position const& chain : HeartChains)
            place(GO_LEGION_CHAIN, chain);
        me->SetFlag(GO_FLAG_NOT_SELECTABLE);
        me->DespawnOrUnsummon(1s, Seconds(WEEK));
    }

    bool _heartPlaced = false;
};

// 200095 - Extracting Heart, the click on Jagganoth's corpse: the heart (the AcquireItem criterion completes on it), and
// its loot toast a moment later
class spell_dreadscar_extracting_heart : public SpellScript
{
    void GiveTheHeart()
    {
        Player* player = GetCaster()->ToPlayer();
        if (!player || player->HasItemCount(ITEM_HEART_OF_THE_OVERLORD, 1, true))
            return;
        ItemPosCountVec dest;
        InventoryResult const result = player->CanStoreNewItem(NULL_BAG, NULL_SLOT, dest, ITEM_HEART_OF_THE_OVERLORD, 1);
        if (result != EQUIP_ERR_OK)
        {
            player->SendEquipError(result, nullptr, nullptr, ITEM_HEART_OF_THE_OVERLORD);
            return;
        }
        Item* heart = player->StoreNewItem(dest, ITEM_HEART_OF_THE_OVERLORD, true);
        if (!heart)
            return;
        player->SendNewItem(heart, 1, false, false);
        ObjectGuid const heartGuid = heart->GetGUID();
        player->m_Events.AddEventAtOffset([player, heartGuid]
        {
            if (Item* item = player->GetItemByGuid(heartGuid))
                player->SendDisplayToast(ITEM_HEART_OF_THE_OVERLORD, DisplayToastType::NewItem, false, 1, DisplayToastMethod::Loot, 0, item);
        }, 1500ms);
    }

    void Register() override
    {
        AfterCast += SpellCastFn(spell_dreadscar_extracting_heart::GiveTheHeart);
    }
};

// 101052 - Fire Wall Bunny: one of the escape's fel fires
struct npc_dreadscar_fel_fire : public ScriptedAI
{
    using ScriptedAI::ScriptedAI;

    void JustAppeared() override
    {
        me->SetReactState(REACT_PASSIVE);
        DoCastSelf(SPELL_FEL_FIRE_WALL, true);
    }
};

// Areatrigger 5517, the fel fire: a warlock who runs into it is burned and thrown back, again after the burn's 3 s for
// as long as they stay in it
struct at_dreadscar_fel_fire : AreaTriggerAI
{
    using AreaTriggerAI::AreaTriggerAI;

    void OnUnitEnter(Unit* unit) override
    {
        Burn(unit->ToPlayer());
    }

    void OnUpdate(uint32 diff) override
    {
        _check += diff;
        if (_check < 500)
            return;
        _check = 0;
        GuidUnorderedSet const inside = at->GetInsideUnits();
        for (ObjectGuid const& guid : inside)
            Burn(ObjectAccessor::GetPlayer(*at, guid));
    }

private:
    static void Burn(Player* player)
    {
        if (player && !player->IsGameMaster() && player->IsAlive() && !player->HasAura(SPELL_FEL_FIRE_WALL_BURN))
            player->CastSpell(player, SPELL_FEL_FIRE_WALL_BURN, true);
    }

    uint32 _check = 0;
};

// 246565 Barrier Control: the two crystals at the ends of the fel wall (Jailbreak). Each is used once; the instance drops
// the wall when both are
struct go_dreadscar_barrier_control : public GameObjectAI
{
    go_dreadscar_barrier_control(GameObject* go) : GameObjectAI(go) { }

    bool OnGossipHello(Player* /*player*/) override
    {
        if (_used || !IsOnStep(me->GetMap(), STEP_JAILBREAK))
            return true;
        _used = true;
        me->SetFlag(GO_FLAG_NOT_SELECTABLE);
        me->SetGoState(GO_STATE_DESTROYED); // its crumble; the open state only sinks it
        if (InstanceScript* instance = me->GetInstanceScript())
            instance->SetData(DATA_BARRIER_CONTROL_USED, me->GetSpawnId() == SPAWN_BARRIER_CONTROL[1] ? 2 : 1);
        return true;
    }

private:
    bool _used = false;
};
} // namespace DreadscarRiftScenario

void AddSC_instance_dreadscar_rift_scenario()
{
    using namespace DreadscarRiftScenario;
    new instance_dreadscar_rift_scenario();
    RegisterCreatureAI(boss_jagganoth_heart_of_the_dreadscar);
    RegisterGameObjectAI(go_seat_of_the_overlord_altar);
    RegisterSpellScript(spell_dreadscar_extracting_heart);
    RegisterGameObjectAI(go_dreadscar_barrier_control);
    RegisterCreatureAI(npc_dreadscar_scenario_hostile);
    RegisterCreatureAI(npc_ritssyn_flamescowl_prisoner);
    RegisterCreatureAI(npc_beshtal);
    RegisterSpellScript(spell_warlock_enslave_beshtal);
    RegisterSpellScript(spell_dreadscar_releasing);
    RegisterSpellScript(spell_dreadscar_collecting);
    RegisterCreatureAI(npc_calydus_prison);
    RegisterCreatureAI(npc_dreadscar_scenario_captive);
    RegisterCreatureAI(npc_dreadscar_captive_guard);
    RegisterCreatureAI(npc_nelach_the_all_seeing);
    RegisterCreatureAI(npc_xeltoth);
    RegisterCreatureAI(npc_dreadscar_fel_fire);
    RegisterAreaTriggerAI(at_dreadscar_fel_fire);
    RegisterAreaTriggerAI(at_dreadscar_scenario_jailbreak);
    RegisterAreaTriggerAI(at_dreadscar_scenario_way_out);
}
