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

/*
 * The Beast Mastery hunter's Stolen Thunder (41574): Huey's flight from Krasus' Landing, and scenario 1068 "Thunder of the Titans"
 * on Shield's Rest (map 1495), which the instance in instance_shields_rest.cpp hands to this file for a hunter.
 *
 * The data decides who says what and in which order (ConversationLine.db2, the conversation spells), the spells and the spawns
 * (the client's DB2 data; LegionCore 7.3.5, github.com/dufernst/LegionCore-7.3.5, GPL 2.0: its world database of 2020-04-25 for
 * the hunter's spawns on the map, Grif's gossip, the conversations' timing, Ingrida's and the tombguards' spells and their timers).
 * When each beat comes and the flight's way follow a Wowhead recording of the quest (youtube.com/watch?v=7zRh7JGlwag); the
 * positions of the flight and of the meeting are estimated from it.
 */

#include "Conversation.h"
#include "Creature.h"
#include "GameObject.h"
#include "InstanceScript.h"
#include "Map.h"
#include "MotionMaster.h"
#include "MoveSplineInit.h"
#include "ObjectAccessor.h"
#include "Player.h"
#include "QuestDef.h"
#include "ScriptMgr.h"
#include "ScriptedCreature.h"
#include "ScriptedGossip.h"
#include "SpellAuras.h"
#include "SpellMgr.h"
#include "SpellScript.h"
#include "TaskScheduler.h"
#include "TemporarySummon.h"
#include "Vehicle.h"
#include "shields_rest.h"
#include "titanstrike.h"

namespace ShieldsRest::Hunter
{
enum Misc
{
    QUEST_STOLEN_THUNDER                = 41574,
    OBJECTIVE_FLY_TO_SHIELDS_REST       = 282920,

    NPC_HUEY_RIDDEN                     = 106236,
    NPC_GRIF_RIDING                     = 106240,
    NPC_KILL_CREDIT_FLY_TO_SHIELDS_REST = 104993,

    SPELL_FLY_TO_STORMHEIM              = 210411, // the click on Huey: summons the ridden Huey, its trigger Grif (210433)
    SPELL_RIDE_HUEY_FRONT_SEAT          = VEHICLE_SPELL_RIDE_HARDCODED,

    SPELL_OVERHEAD_SLASH                = 186488,
    SPELL_CRACKLING_LIGHTNING           = 191213,
    SPELL_INGRIDA_AGGRO                 = 212250, // her conversations 2188-2192
    SPELL_INGRIDA_70                    = 212251,
    SPELL_INGRIDA_50                    = 212252,
    SPELL_INGRIDA_35                    = 212253,
    SPELL_INGRIDA_DEATH                 = 212254,

    CONVERSATION_HOP_ON                 = 2002,
    CONVERSATION_TO_SHIELDS_REST        = 2003,
    CONVERSATION_OVER_STORMHEIM         = 2004,
    CONVERSATION_INTRODUCE_YE           = 2012,
    CONVERSATION_MEETING                = 2013,
    CONVERSATION_PIPE_DOWN              = 2014,
    CONVERSATION_VOLUND_DEFILER         = 1703, // talking head
    CONVERSATION_DOOR_UP_AHEAD          = 2037,

    WORLD_SAFE_LOC_HUNTER_STAGES_4_TO_6 = 5493, // past the sealed door

    // The steps and the events that end them
    STEP_MAKING_INTRODUCTIONS           = 2291,
    STEP_TOMB_RAIDER                    = 2300,
    STEP_VOLUNDS_HOARD                  = 2301,
    STEP_EVERY_NOOK_AND_CRANNY          = 2298,
    STEP_VOLUNDS_LAST_STAND             = 2423,
    EVENT_MET_PRUSTAGA                  = 49879,
    EVENT_FOUND_VOLUNDS_TOMB            = 50630,
    EVENT_SEALED_DOOR_OPEN              = 49992,
    EVENT_FOUND_TITANSTRIKE             = 49889,
    EVENT_VOLUND_DEFEATED               = 50631,

    NPC_GRIF                            = 104904,
    NPC_PRUSTAGA                        = 104949,
    NPC_XR9_47                          = 105016,
    NPC_IMAGE_OF_MIMIRON                = 106376,
    NPC_TITANSTRIKE                     = 106428,
    NPC_WARLORD_VOLUND                  = 104956,
    NPC_RESTLESS_TOMBGUARD_WAVE         = 106335,
    NPC_DISTURBED_WORG                  = 106344,
    NPC_DISTURBED_TRACKER               = 106341,
    NPC_HOARD_GUNNER                    = 106352,

    // Prustaga's Ritual of Unbinding, one cast per rune; each wave's look and blow; the hoard's machines; Volund
    SPELL_RITUAL_OF_UNBINDING_1         = 210724,
    SPELL_RITUAL_OF_UNBINDING_2         = 210763,
    SPELL_RITUAL_OF_UNBINDING_3         = 210768,
    SPELL_TRANSFORM_TOMBGUARD           = 210758,
    SPELL_TRANSFORM_WORG                = 210777,
    SPELL_TRANSFORM_TRACKER             = 210772,
    SPELL_RAVAGING_SLICE                = 214430,
    SPELL_CRIPPLING_SLASH               = 194584,
    SPELL_REROUTE_COMMANDS              = 210845, // XR9-47's call to the machines ("Swirling Storms")
    SPELL_MACHINE_GUN                   = 211733,
    SPELL_SAW_BLADE                     = 211736,
    SPELL_VOLUND_SPAWN                  = 211008,
    SPELL_FLURRY_OF_STEEL               = 186476,
    SPELL_RENDING_THROW                 = 214433,

    // The conversation spells; their conversations' speakers are spawns (2026_12_19_03_world.sql)
    SPELL_CONVERSATION_AT_THE_RUNES     = 210720, // 2038
    SPELL_CONVERSATION_ONE_DOWN         = 210789, // 2042
    SPELL_CONVERSATION_GROW_IN_STRENGTH = 210790, // 2043
    SPELL_CONVERSATION_DOOR_OPENING     = 210791, // 2044
    SPELL_CONVERSATION_INTO_THE_HOARD   = 210825, // 2049
    SPELL_CONVERSATION_WAKE_XR9         = 210831, // 2050
    SPELL_CONVERSATION_THERE_IT_IS      = 211016, // 2062
    // These have a summoned speaker, put in by the script
    CONVERSATION_IMAGE_OF_MIMIRON       = 2055,   // the Image of Mimiron is speaker 2
    CONVERSATION_VOLUND_RISES           = 2063,
    CONVERSATION_VOLUND_AGGRO           = 2064,
    CONVERSATION_VOLUND_75              = 2065,
    CONVERSATION_VOLUND_50              = 2066,
    CONVERSATION_VOLUND_25              = 2068,
    CONVERSATION_VOLUND_DEATH           = 2069,
    CONVERSATION_ULDUAR_AT_ONCE         = 2071,   // the Image of Mimiron is speaker 0

    // After Volund (LegionCore's Prustaga): her betrayal, Titanstrike taken, her portal; the Image's teleportation pad
    SPELL_CONVERSATION_PLAYED_YOUR_PART = 211046, // 2070
    SPELL_THUNDEROUS_CRASH              = 211083,
    SPELL_ARCANE_CAST_DIRECTED          = 196978,
    GO_PRUSTAGAS_PORTAL                 = 249736,
    GO_TELEPORTATION_PAD                = 249741,

    SEAT_GRIF                           = 0,
    SEAT_RIDER                          = 1,

    POINT_TAKEN_OFF                     = 1,
    POINT_LANDED                        = 2,
    POINT_MEETING                       = 3,
    POINT_AT_THE_RUNES                  = 4,
    POINT_IN_THE_HOARD                  = 5,
    POINT_AT_THE_RELAY                  = 6,

    ACTION_WAKE                         = 1,
};

// Spawn ids of 2026_12_19_01_world.sql
enum Spawns : ObjectGuid::LowType
{
    SPAWN_GRIF                  = 14950038,
    SPAWN_PRUSTAGA              = 14950039,
    SPAWN_DOOR_TOMBGUARD_1      = 14950045,
    SPAWN_DOOR_TOMBGUARD_2      = 14950046,
    SPAWN_TOMBS_SHRINE_DOOR     = 14950004,
    SPAWN_SEALED_DOOR           = 14950003,
    SPAWN_XR9_47                = 14950040,
    SPAWN_RUNE_FIRST            = 14950057, // 106324
    SPAWN_RUNE_SECOND           = 14950055, // 106322
    SPAWN_RUNE_THIRD            = 14950056, // 106323
    SPAWN_MACHINE_1             = 14950058,
    SPAWN_MACHINE_2             = 14950059,
    SPAWN_MACHINE_3             = 14950060,
    SPAWN_RELAY_DEVICE          = 14950013,
    SPAWN_TITAN_CHEST           = 14950014,
};

// Krasus' Landing: Huey goes over the landing, turns east to the sea and holds his height until the hunter is in Stormheim (the
// recording's minimap from frame to frame, 4:11-4:25, gives the way and the speed; the heights are estimated)
Position const KrasusClimb[] =
{
    { -848.0f, 4280.0f, 753.0f },
    { -834.0f, 4264.0f, 759.0f },
    { -831.0f, 4243.0f, 763.0f },
    { -827.0f, 4223.0f, 765.0f },
    { -821.0f, 4182.0f, 766.0f },
    { -817.0f, 4166.0f, 766.0f },
};
Position const KrasusLanding = { -861.0f, 4290.0f, 746.4f, 2.93f };

// Shield's Rest: Huey comes in from the sea in the south, climbs over the hills, turns west above the tomb road and sets down by
// Grif's fire (the way and the speed from the recording's minimap, 4:33-5:09; the heights are estimated above the map's ground)
Position const ShieldsRestFlight[] =
{
    { 4646.0f, 87.0f, 45.0f },
    { 4693.0f, 54.0f, 44.0f },
    { 4740.0f, 23.0f, 44.0f },
    { 4791.0f, 0.0f, 52.0f },
    { 4818.0f, -11.0f, 66.0f },
    { 4845.0f, -11.0f, 64.0f },
    { 4869.0f, 3.0f, 58.0f },
    { 4876.0f, 30.0f, 47.0f },
    { 4879.0f, 57.0f, 41.0f },
    { 4872.0f, 81.0f, 33.0f },
    { 4852.0f, 94.0f, 25.0f },
    { 4828.0f, 91.0f, 13.0f },
    { 4813.0f, 76.0f, 3.0f },
    { 4808.0f, 65.0f, -1.6f },
};
Position const ShieldsRestFlightStart = { 4598.0f, 121.0f, 45.0f, 5.67f };
Position const CampLanding = { 4808.0f, 65.0f, -1.6f, 4.3f };
constexpr float HUEY_KRASUS_SPEED = 10.3f;
constexpr float HUEY_STORMHEIM_SPEED = 14.5f;

// Prustaga comes over from the tomb road while Grif speaks of her (recording 5:20-5:40)
Position const PrustagaAtCamp = { 4805.5f, 84.5f, -2.6f, 4.0f };
// The hall before the sealed door: whoever reaches it has found Volund's tomb (recording 10:50)
Position const SealedDoorHall = { 4874.0f, 315.0f, -36.4f };

// From the sealed door to Volund's throne. Every position here is LegionCore's (waypoints and summons of its world database)
Position const PrustagaAtRunes = { 4880.67f, 317.193f, -37.238f, 6.15f };
struct WaveSpawn { uint32 Entry; std::vector<Position> Positions; };
WaveSpawn const SealedDoorWaves[3] =
{
    { NPC_RESTLESS_TOMBGUARD_WAVE, { { 4888.34f, 315.806f, -36.3445f, float(M_PI) }, { 4888.94f, 318.653f, -36.3437f, float(M_PI) } } },
    { NPC_DISTURBED_WORG,          { { 4887.54f, 312.818f, -36.3468f, float(M_PI) }, { 4888.9f, 318.578f, -36.3436f, float(M_PI) },
                                     { 4889.26f, 319.826f, -36.3442f, float(M_PI) } } },
    { NPC_DISTURBED_TRACKER,       { { 4888.34f, 315.806f, -36.3445f, float(M_PI) }, { 4887.52f, 312.828f, -36.3467f, float(M_PI) } } },
};
Position const PrustagaInTheHoard = { 4954.82f, 300.945f, -37.6891f };
WaypointPath const GrifIntoTheHoard(0, { { 0, 4909.16f, 311.695f, -37.1915f }, { 1, 4969.62f, 302.918f, -37.4935f } });
Position const XR9AtTheRelay = { 4970.87f, 300.082f, -37.4936f };
Position const ImageOfMimironSpawn = { 4970.32f, 297.495f, -36.7847f, 1.7f };
WaypointPath const ImageOfMimironToTheThrone(0, { { 0, 4965.26f, 291.123f, -37.8037f }, { 1, 4973.76f, 281.723f, -32.3746f },
    { 2, 4977.41f, 280.085f, -32.3879f }, { 3, 4990.49f, 282.629f, -27.1145f }, { 4, 4990.08f, 291.564f, -27.1085f } });
WaypointPath const GrifToTheThrone(0, { { 0, 4969.91f, 310.333f, -37.8036f }, { 1, 4980.12f, 314.811f, -32.3794f },
    { 2, 4983.51f, 314.282f, -32.3929f }, { 3, 4992.92f, 309.336f, -27.1125f }, { 4, 4996.59f, 306.22f, -27.1123f } });
WaypointPath const PrustagaToTheThrone(0, { { 0, 4968.43f, 290.394f, -37.6573f }, { 1, 4976.8f, 284.246f, -32.3996f },
    { 2, 4994.06f, 282.679f, -27.1128f }, { 3, 4996.1f, 284.441f, -27.1123f } });
Position const TitanstrikeSpawn = { 5003.82f, 293.604f, -25.4856f, 0.0f };
Position const VolundSpawn = { 5012.2f, 292.137f, -27.1968f, float(M_PI) };
Position const PrustagaAtTitanstrike = { 5001.9f, 291.247f, -26.9571f };
Position const PrustagaAtHerPortal = { 5004.96f, 280.042f, -27.1116f };
Position const PrustagasPortal = { 5005.75f, 277.273f, -25.5572f, 1.6f };
Position const ImageOfMimironAtThePad = { 5000.4f, 293.089f, -26.9572f };
Position const TeleportationPad = { 5003.88f, 293.568f, -26.929f, 0.0f };

// A conversation everyone near sees, with summoned speakers put in by their index
void StartConversation(uint32 conversationId, Unit* creator, std::initializer_list<std::pair<uint32, Unit*>> summonedActors = {})
{
    Conversation* conversation = Conversation::CreateConversation(conversationId, creator, *creator, ObjectGuid::Empty, nullptr, false);
    if (!conversation)
        return;
    for (auto const& [index, actor] : summonedActors)
        if (actor)
            conversation->AddActor(0, index, actor->GetGUID());
    if (!conversation->Start())
        delete conversation;
}

// Who walks for the scenario tells the instance where they got to
void ReportWalk(Creature* me, uint32 type, uint32 data)
{
    if (InstanceScript* instance = me->GetInstanceScript())
        instance->SetData(type, data);
}

bool HasFlownToShieldsRest(Player const* player)
{
    return player->GetQuestStatus(QUEST_STOLEN_THUNDER) != QUEST_STATUS_INCOMPLETE
        || player->IsQuestObjectiveComplete(QUEST_STOLEN_THUNDER, OBJECTIVE_FLY_TO_SHIELDS_REST);
}

// A conversation only this player sees, its actor the given creature
void StartConversationWith(Player* player, uint32 conversationId, Creature* actor)
{
    Conversation* conversation = Conversation::CreateConversation(conversationId, player, *player, player->GetGUID(), nullptr, false);
    if (!conversation)
        return;
    if (actor)
        conversation->AddActor(0, 0, actor->GetGUID());
    if (!conversation->Start())
        delete conversation;
}

class ThunderOfTheTitans : public HunterScenario
{
public:
    explicit ThunderOfTheTitans(InstanceScript* instance) : _instance(instance), _credits(instance->instance) { }

    // A hunter who has not landed yet comes in on Huey, and hangs in the air until Huey is there: a client that falls meanwhile
    // boards with the depth of its fall, and the server then keeps the rider that far below Huey, among the drakes on the ground
    void OnPlayerEnter(Player* player) override
    {
        if (HasFlownToShieldsRest(player))
        {
            // Whoever followed the hunter stopped when the hunter left
            _scheduler.Schedule(1s, [this, guid = player->GetGUID()](TaskContext)
            {
                if (Player* hunter = _instance->instance->GetPlayer(guid))
                    FollowHunter(hunter);
            });
            return;
        }

        player->SetDisableGravity(true);
        player->m_Events.AddEventAtOffset([player]()
        {
            if (!player->IsInWorld() || player->GetMapId() != 1495 || player->GetVehicle() || HasFlownToShieldsRest(player))
                return;
            player->SummonCreature(NPC_HUEY_RIDDEN, ShieldsRestFlightStart, TEMPSUMMON_MANUAL_DESPAWN);
        }, 500ms);
    }

    void OnCreatureCreate(Creature* /*creature*/) override { }

    void SetData(uint32 type, uint32 data) override
    {
        switch (type)
        {
            case DATA_HUNTER_MEET_PRUSTAGA:
                StartMeeting();
                break;
            case DATA_HUNTER_DOOR_GUARD_DIED:
                if (_tombDoorOpen || !SpawnsDead({ SPAWN_DOOR_TOMBGUARD_1, SPAWN_DOOR_TOMBGUARD_2 }))
                    return;
                _tombDoorOpen = true;
                if (GameObject* door = GetGameObjectSpawn(SPAWN_TOMBS_SHRINE_DOOR))
                    door->SetGoState(GO_STATE_ACTIVE);
                break;
            case DATA_HUNTER_WAVE_DIED:
                if (_waveLeft && !--_waveLeft)
                    WaveCleared();
                break;
            case DATA_HUNTER_VOLUND_DIED:
                _credits.Credit(STEP_VOLUNDS_LAST_STAND, { EVENT_VOLUND_DEFEATED });
                StartBetrayal();
                break;
            case DATA_HUNTER_ARRIVED:
                Arrived(data);
                break;
            case DATA_HUNTER_WAYPOINT:
                // Grif's first stop in the hoard
                if (data == NPC_GRIF * 100 + 0 && _sealedDoorOpen && !_xr9Woken)
                    if (Creature* grif = GetSpawn(SPAWN_GRIF))
                        grif->CastSpell(grif, SPELL_CONVERSATION_INTO_THE_HOARD, true);
                break;
            default:
                break;
        }
    }

    uint32 GetData(uint32 type) const override
    {
        switch (type)
        {
            case DATA_HUNTER_MEET_PRUSTAGA:
                return _meetingStarted ? 1 : 0;
            default:
                return 0;
        }
    }

    void Update(uint32 diff) override
    {
        _scheduler.Update(diff);
        _credits.Update(diff);

        if (!_introduced || _tombFound)
            return;

        _checkTimer += diff;
        if (_checkTimer < 1000)
            return;
        _checkTimer = 0;

        for (MapReference const& ref : _instance->instance->GetPlayers())
        {
            Player* player = ref.GetSource();
            if (!player || !player->IsAlive() || player->GetExactDist2d(SealedDoorHall) > 18.0f || player->GetPositionZ() > SealedDoorHall.GetPositionZ() + 6.0f)
                continue;

            _tombFound = true;
            _credits.Credit(STEP_TOMB_RAIDER, { EVENT_FOUND_VOLUNDS_TOMB });
            StartConversationWith(player, CONVERSATION_DOOR_UP_AHEAD, nullptr);
            StartUnbinding();
            break;
        }
    }

private:
    // The sealed door (LegionCore's Prustaga): she goes to the runes and unbinds them one by one, and each rune lets a wave of
    // Volund's dead out of the door. When the last wave falls the door opens
    void StartUnbinding()
    {
        Creature* prustaga = GetSpawn(SPAWN_PRUSTAGA);
        if (!prustaga)
            return;
        prustaga->GetMotionMaster()->MovePoint(POINT_AT_THE_RUNES, PrustagaAtRunes, true, PrustagaAtRunes.GetOrientation());
        prustaga->CastSpell(prustaga, SPELL_CONVERSATION_AT_THE_RUNES, true);
        _scheduler.Schedule(6s, [this](TaskContext)
        {
            if (Creature* prustaga = GetSpawn(SPAWN_PRUSTAGA))
                prustaga->CastSpell(prustaga, SPELL_RITUAL_OF_UNBINDING_1, true);
        });
        _scheduler.Schedule(11s, [this](TaskContext) { SpawnWave(0); });
    }

    void SpawnWave(uint8 wave)
    {
        _wave = wave;
        _waveLeft = 0;
        Player* target = FindScenarioPlayer();
        for (Position const& position : SealedDoorWaves[wave].Positions)
        {
            Creature* prustaga = GetSpawn(SPAWN_PRUSTAGA);
            if (!prustaga)
                return;
            if (TempSummon* summon = prustaga->SummonCreature(SealedDoorWaves[wave].Entry, position, TEMPSUMMON_CORPSE_TIMED_DESPAWN, 30s))
            {
                ++_waveLeft;
                if (target && target->IsAlive() && !target->IsGameMaster())
                    summon->AI()->AttackStart(target);
            }
        }
    }

    void WaveCleared()
    {
        Creature* prustaga = GetSpawn(SPAWN_PRUSTAGA);
        if (!prustaga)
            return;

        switch (_wave)
        {
            case 0:
                prustaga->CastSpell(prustaga, SPELL_CONVERSATION_ONE_DOWN, true);
                KillRune(SPAWN_RUNE_FIRST);
                _scheduler.Schedule(6s, [this](TaskContext)
                {
                    if (Creature* prustaga = GetSpawn(SPAWN_PRUSTAGA))
                        prustaga->CastSpell(prustaga, SPELL_RITUAL_OF_UNBINDING_2, true);
                });
                _scheduler.Schedule(9s, [this](TaskContext) { SpawnWave(1); });
                break;
            case 1:
                KillRune(SPAWN_RUNE_SECOND);
                _scheduler.Schedule(2s, [this](TaskContext)
                {
                    if (Creature* prustaga = GetSpawn(SPAWN_PRUSTAGA))
                        prustaga->CastSpell(prustaga, SPELL_CONVERSATION_GROW_IN_STRENGTH, true);
                });
                _scheduler.Schedule(5s, [this](TaskContext)
                {
                    if (Creature* prustaga = GetSpawn(SPAWN_PRUSTAGA))
                        prustaga->CastSpell(prustaga, SPELL_RITUAL_OF_UNBINDING_3, true);
                });
                _scheduler.Schedule(8s, [this](TaskContext) { SpawnWave(2); });
                break;
            default:
                OpenSealedDoor();
                break;
        }
    }

    void KillRune(ObjectGuid::LowType spawnId)
    {
        if (Creature* rune = GetSpawn(spawnId))
            if (rune->IsAlive())
                rune->KillSelf();
    }

    // Into the hoard: Prustaga goes ahead, Grif stops by XR9-47 and wakes it, the machines come to life and the Image of Mimiron
    // answers XR9-47's call
    void OpenSealedDoor()
    {
        _sealedDoorOpen = true;
        _instance->SetEntranceLocation(WORLD_SAFE_LOC_HUNTER_STAGES_4_TO_6);
        if (Creature* grif = GetSpawn(SPAWN_GRIF))
        {
            grif->CastSpell(grif, SPELL_CONVERSATION_DOOR_OPENING, true);
            grif->GetMotionMaster()->Clear();
            grif->GetMotionMaster()->MovePath(GrifIntoTheHoard, false);
        }
        KillRune(SPAWN_RUNE_THIRD);
        if (GameObject* door = GetGameObjectSpawn(SPAWN_SEALED_DOOR))
            door->SetGoState(GO_STATE_ACTIVE);
        _credits.Credit(STEP_VOLUNDS_HOARD, { EVENT_SEALED_DOOR_OPEN });
        if (Creature* prustaga = GetSpawn(SPAWN_PRUSTAGA))
            prustaga->GetMotionMaster()->MovePoint(POINT_IN_THE_HOARD, PrustagaInTheHoard);
    }

    void Arrived(uint32 entry)
    {
        switch (entry)
        {
            case NPC_GRIF:
                if (!_sealedDoorOpen || _xr9Woken)
                    return;
                _xr9Woken = true;
                _scheduler.Schedule(6s, [this](TaskContext)
                {
                    if (Creature* grif = GetSpawn(SPAWN_GRIF))
                        grif->CastSpell(grif, SPELL_CONVERSATION_WAKE_XR9, true);
                });
                // "They're coming to life!" 20 s into Grif's tinkering
                _scheduler.Schedule(26s, [this](TaskContext) { WakeXR9(); });
                break;
            case NPC_XR9_47:
                if (Creature* xr9 = GetSpawn(SPAWN_XR9_47))
                {
                    if (GameObject* relay = GetGameObjectSpawn(SPAWN_RELAY_DEVICE))
                        relay->SetGoState(GO_STATE_ACTIVE);
                    if (TempSummon* image = _instance->instance->SummonCreature(NPC_IMAGE_OF_MIMIRON, ImageOfMimironSpawn))
                    {
                        _imageOfMimiron = image->GetGUID();
                        StartConversation(CONVERSATION_IMAGE_OF_MIMIRON, xr9, { { 2, image } });
                        // the Image speaks for a minute, then goes to Volund's throne
                        _scheduler.Schedule(60s, [this](TaskContext)
                        {
                            if (Creature* image = _instance->instance->GetCreature(_imageOfMimiron))
                            {
                                image->GetMotionMaster()->Clear();
                                image->GetMotionMaster()->MovePath(ImageOfMimironToTheThrone, false);
                            }
                        });
                    }
                }
                break;
            case NPC_IMAGE_OF_MIMIRON:
                FindTitanstrike();
                break;
            default:
                break;
        }
    }

    void WakeXR9()
    {
        Creature* xr9 = GetSpawn(SPAWN_XR9_47);
        if (!xr9)
            return;
        xr9->CastSpell(xr9, SPELL_REROUTE_COMMANDS, true);
        for (ObjectGuid::LowType spawnId : { SPAWN_MACHINE_1, SPAWN_MACHINE_2, SPAWN_MACHINE_3 })
            if (Creature* machine = GetSpawn(spawnId))
                if (machine->IsAlive() && machine->IsAIEnabled())
                    machine->AI()->DoAction(ACTION_WAKE);
        xr9->GetMotionMaster()->MovePoint(POINT_AT_THE_RELAY, XR9AtTheRelay);
    }

    // The Image of Mimiron opens the titan chest by the throne: Titanstrike rises from it and Volund comes for it
    void FindTitanstrike()
    {
        if (_titanstrikeFound)
            return;
        _titanstrikeFound = true;
        if (GameObject* chest = GetGameObjectSpawn(SPAWN_TITAN_CHEST))
            chest->SetGoState(GO_STATE_ACTIVE);
        if (Creature* grif = GetSpawn(SPAWN_GRIF))
        {
            grif->GetMotionMaster()->Clear();
            grif->GetMotionMaster()->MovePath(GrifToTheThrone, false);
        }
        if (Creature* prustaga = GetSpawn(SPAWN_PRUSTAGA))
        {
            prustaga->GetMotionMaster()->Clear();
            prustaga->GetMotionMaster()->MovePath(PrustagaToTheThrone, false);
        }
        if (TempSummon* titanstrike = _instance->instance->SummonCreature(NPC_TITANSTRIKE, TitanstrikeSpawn))
        {
            _titanstrike = titanstrike->GetGUID();
            titanstrike->CastSpell(titanstrike, SPELL_CONVERSATION_THERE_IT_IS, true);
        }
        _scheduler.Schedule(5s, [this](TaskContext)
        {
            _instance->instance->SummonCreature(NPC_WARLORD_VOLUND, VolundSpawn);
            _credits.Credit(STEP_EVERY_NOOK_AND_CRANNY, { EVENT_FOUND_TITANSTRIKE });
        });
    }

    // Volund is down. Grif sends the hunter for Titanstrike, but Prustaga stuns him, takes it and leaves through a portal of her own
    // (the order and the waits are LegionCore's); then the Image of Mimiron calls them to Ulduar and powers the teleportation pad
    void StartBetrayal()
    {
        if (_betrayed)
            return;
        _betrayed = true;
        _scheduler.Schedule(5s, [this](TaskContext)
        {
            if (Creature* prustaga = GetSpawn(SPAWN_PRUSTAGA))
                prustaga->CastSpell(prustaga, SPELL_CONVERSATION_PLAYED_YOUR_PART, true);
        });
        _scheduler.Schedule(15s, [this](TaskContext)
        {
            Creature* prustaga = GetSpawn(SPAWN_PRUSTAGA);
            if (!prustaga)
                return;
            prustaga->CastSpell(prustaga, SPELL_THUNDEROUS_CRASH, true);
            prustaga->GetMotionMaster()->Clear();
            prustaga->GetMotionMaster()->MovePoint(POINT_IN_THE_HOARD, PrustagaAtTitanstrike);
        });
        _scheduler.Schedule(21s, [this](TaskContext)
        {
            if (Creature* prustaga = GetSpawn(SPAWN_PRUSTAGA))
                prustaga->CastSpell(prustaga, SPELL_ARCANE_CAST_DIRECTED, true);
        });
        _scheduler.Schedule(22500ms, [this](TaskContext)
        {
            if (Creature* titanstrike = _instance->instance->GetCreature(_titanstrike))
                titanstrike->DespawnOrUnsummon();
            if (Creature* prustaga = GetSpawn(SPAWN_PRUSTAGA))
                prustaga->GetMotionMaster()->MovePoint(POINT_IN_THE_HOARD, PrustagaAtHerPortal);
        });
        _scheduler.Schedule(27500ms, [this](TaskContext)
        {
            if (Creature* prustaga = GetSpawn(SPAWN_PRUSTAGA))
                prustaga->CastSpell(prustaga, SPELL_ARCANE_CAST_DIRECTED, true);
        });
        _scheduler.Schedule(28500ms, [this](TaskContext)
        {
            if (Creature* prustaga = GetSpawn(SPAWN_PRUSTAGA))
                prustaga->SummonGameObject(GO_PRUSTAGAS_PORTAL, PrustagasPortal, QuaternionData::fromEulerAnglesZYX(PrustagasPortal.GetOrientation(), 0.0f, 0.0f), 1h, GO_SUMMON_TIMED_DESPAWN);
        });
        _scheduler.Schedule(31500ms, [this](TaskContext)
        {
            if (Creature* prustaga = GetSpawn(SPAWN_PRUSTAGA))
                prustaga->DespawnOrUnsummon(0s, 7 * 24h);
            Creature* image = _instance->instance->GetCreature(_imageOfMimiron);
            if (!image)
                return;
            StartConversation(CONVERSATION_ULDUAR_AT_ONCE, image, { { 0, image } });
            image->GetMotionMaster()->Clear();
            image->GetMotionMaster()->MovePoint(POINT_AT_THE_RELAY, ImageOfMimironAtThePad);
        });
        _scheduler.Schedule(46500ms, [this](TaskContext)
        {
            if (Creature* image = _instance->instance->GetCreature(_imageOfMimiron))
                image->SummonGameObject(GO_TELEPORTATION_PAD, TeleportationPad, QuaternionData::fromEulerAnglesZYX(TeleportationPad.GetOrientation(), 0.0f, 0.0f), 0s, GO_SUMMON_TIMED_DESPAWN);
        });
    }

    // Grif's gossip. Prustaga walks over, the three talk, Volund's spirit is heard, and she sets off with Grif behind the hunter
    // (the recording: 5:18 the gossip, 5:58 Volund, 6:16 "Pipe down!", 6:27 the next step)
    void StartMeeting()
    {
        if (_meetingStarted)
            return;
        Player* player = FindScenarioPlayer();
        if (!player)
            return;

        _meetingStarted = true;
        _hunterGuid = player->GetGUID();

        if (Creature* grif = GetSpawn(SPAWN_GRIF))
            grif->ReplaceAllNpcFlags(UNIT_NPC_FLAG_NONE);
        if (Creature* prustaga = GetSpawn(SPAWN_PRUSTAGA))
            prustaga->GetMotionMaster()->MovePoint(POINT_MEETING, PrustagaAtCamp, true, PrustagaAtCamp.GetOrientation());

        Conversation::CreateConversation(CONVERSATION_MEETING, player, *player, player->GetGUID());

        _scheduler.Schedule(40s, [this](TaskContext)
        {
            if (Player* hunter = _instance->instance->GetPlayer(_hunterGuid))
                Conversation::CreateConversation(CONVERSATION_VOLUND_DEFILER, hunter, *hunter, hunter->GetGUID());
        });
        _scheduler.Schedule(56s, [this](TaskContext)
        {
            if (Player* hunter = _instance->instance->GetPlayer(_hunterGuid))
                Conversation::CreateConversation(CONVERSATION_PIPE_DOWN, hunter, *hunter, hunter->GetGUID());
        });
        _scheduler.Schedule(66s, [this](TaskContext)
        {
            _introduced = true;
            _credits.Credit(STEP_MAKING_INTRODUCTIONS, { EVENT_MET_PRUSTAGA });
            Player* hunter = _instance->instance->GetPlayer(_hunterGuid);
            if (!hunter)
                hunter = FindScenarioPlayer();
            if (hunter)
                FollowHunter(hunter);
        });
    }

    // From the camp to the sealed door: Prustaga goes to its runes, Grif waits until it opens
    void FollowHunter(Player* hunter)
    {
        if (!_introduced || _sealedDoorOpen)
            return;
        if (!_tombFound)
            if (Creature* prustaga = GetSpawn(SPAWN_PRUSTAGA))
                prustaga->GetMotionMaster()->MoveFollow(hunter, 3.0f, float(M_PI) * 0.75f);
        if (Creature* grif = GetSpawn(SPAWN_GRIF))
            grif->GetMotionMaster()->MoveFollow(hunter, 3.0f, float(M_PI) * 1.25f);
    }

    Player* FindScenarioPlayer() const
    {
        return Titanstrike::FindScenarioPlayer(_instance->instance);
    }

    Creature* GetSpawn(ObjectGuid::LowType spawnId) const
    {
        auto itr = _instance->instance->GetCreatureBySpawnIdStore().find(spawnId);
        return itr != _instance->instance->GetCreatureBySpawnIdStore().end() ? itr->second : nullptr;
    }

    GameObject* GetGameObjectSpawn(ObjectGuid::LowType spawnId) const
    {
        auto itr = _instance->instance->GetGameObjectBySpawnIdStore().find(spawnId);
        return itr != _instance->instance->GetGameObjectBySpawnIdStore().end() ? itr->second : nullptr;
    }

    bool SpawnsDead(std::initializer_list<ObjectGuid::LowType> spawnIds) const
    {
        for (ObjectGuid::LowType spawnId : spawnIds)
            if (Creature* creature = GetSpawn(spawnId))
                if (creature->IsAlive())
                    return false;
        return true;
    }

    InstanceScript* _instance;
    Titanstrike::StepCredits _credits;
    TaskScheduler _scheduler;
    ObjectGuid _hunterGuid;
    bool _meetingStarted = false;
    bool _introduced = false;
    bool _tombDoorOpen = false;
    bool _tombFound = false;
    uint8 _wave = 0;
    uint8 _waveLeft = 0;
    bool _sealedDoorOpen = false;
    bool _xr9Woken = false;
    bool _titanstrikeFound = false;
    ObjectGuid _imageOfMimiron;
    ObjectGuid _titanstrike;
    bool _betrayed = false;
    uint32 _checkTimer = 0;
};

// 106236 - Huey, the one that is ridden. At Krasus' Landing (summoned by "Fly to Stormheim") he climbs away and the hunter is
// in Stormheim; on Shield's Rest (summoned by the instance) he flies to Grif's camp and sets the hunter down there
struct npc_huey_stolen_thunder : public ScriptedAI
{
    using ScriptedAI::ScriptedAI;

    void InitializeAI() override
    {
        me->SetReactState(REACT_PASSIVE);
        me->SetDisableGravity(true);
    }

    void IsSummonedBy(WorldObject* summoner) override
    {
        Player* player = summoner->ToPlayer();
        if (!player)
        {
            me->DespawnOrUnsummon();
            return;
        }

        _rider = player->GetGUID();
        _scheduler.Schedule(200ms, [this](TaskContext)
        {
            Player* rider = ObjectAccessor::GetPlayer(*me, _rider);
            if (rider && rider->IsAlive() && me->GetVehicleKit())
            {
                CastSpellExtraArgs args(TRIGGERED_FULL_MASK);
                args.AddSpellMod(SPELLVALUE_BASE_POINT0, SEAT_RIDER + 1);
                rider->CastSpell(me, SPELL_RIDE_HUEY_FRONT_SEAT, args);
            }
            else
                Leave();
        });
        // Grif, in the front seat. "Fly to Stormheim" triggers his summon (210433), but that spell's range is the caster's own spot,
        // where no clicked Huey stands, so it finds no place for him: Huey brings him
        _scheduler.Schedule(400ms, [this](TaskContext)
        {
            if (!_grif.IsEmpty() || !me->GetVehicleKit() || !me->GetVehicleKit()->HasEmptySeat(SEAT_GRIF))
                return;
            if (TempSummon* grif = me->SummonCreature(NPC_GRIF_RIDING, me->GetPosition(), TEMPSUMMON_MANUAL_DESPAWN))
                grif->EnterVehicle(me, SEAT_GRIF);
        });
    }

    void PassengerBoarded(Unit* passenger, int8 /*seatId*/, bool apply) override
    {
        if (apply && passenger->GetEntry() == NPC_GRIF_RIDING)
            _grif = passenger->GetGUID();
        if (passenger->GetGUID() != _rider)
            return;

        if (apply)
        {
            bool const inStormheim = me->GetMapId() == 1495;
            _scheduler.Schedule(1s, [this, inStormheim](TaskContext)
            {
                Player* rider = ObjectAccessor::GetPlayer(*me, _rider);
                if (rider)
                    StartConversationWith(rider, inStormheim ? CONVERSATION_OVER_STORMHEIM : CONVERSATION_TO_SHIELDS_REST,
                        ObjectAccessor::GetCreature(*me, _grif));
                Fly(inStormheim);
            });
            return;
        }

        // the seat gives back the gravity it found, which was off if the hunter waited for Huey in the air
        passenger->SetDisableGravity(false);

        // the far teleport takes the hunter off; anything else broke the ride
        if (_done)
            return;
        _scheduler.CancelAll();
        if (Player* rider = passenger->ToPlayer())
        {
            if (rider->IsAlive() && rider->GetMapId() == 1495)
            {
                rider->NearTeleportTo(CampLanding);
                rider->KilledMonsterCredit(NPC_KILL_CREDIT_FLY_TO_SHIELDS_REST, me->GetGUID());
            }
            else if (rider->IsAlive())
                rider->NearTeleportTo(KrasusLanding);
        }
        Leave();
    }

    void MovementInform(uint32 type, uint32 id) override
    {
        if (type != EFFECT_MOTION_TYPE || _done)
            return;

        Player* rider = ObjectAccessor::GetPlayer(*me, _rider);
        if (id == POINT_TAKEN_OFF)
        {
            _done = true;
            if (rider && rider->IsAlive())
            {
                // back to the camp if the flight in was already made (a hunter who left the scenario and comes back)
                Position const& destination = HasFlownToShieldsRest(rider) ? CampLanding : ShieldsRestFlightStart;
                rider->TeleportTo(1495, destination.GetPositionX(), destination.GetPositionY(), destination.GetPositionZ(), destination.GetOrientation());
            }
            Leave();
        }
        else if (id == POINT_LANDED)
        {
            _done = true;
            if (rider)
                rider->KilledMonsterCredit(NPC_KILL_CREDIT_FLY_TO_SHIELDS_REST, me->GetGUID());
            if (Vehicle* vehicle = me->GetVehicleKit())
                vehicle->RemoveAllPassengers();
            _scheduler.Schedule(3s, [this](TaskContext) { Leave(); });
        }
    }

    void UpdateAI(uint32 diff) override
    {
        _scheduler.Update(diff);
    }

private:
    void Fly(bool inStormheim)
    {
        me->GetMotionMaster()->LaunchMoveSpline([this, inStormheim](Movement::MoveSplineInit& init)
        {
            Movement::PointsArray path;
            path.emplace_back(me->GetPositionX(), me->GetPositionY(), me->GetPositionZ());
            if (inStormheim)
                for (Position const& point : ShieldsRestFlight)
                    path.emplace_back(point.GetPositionX(), point.GetPositionY(), point.GetPositionZ());
            else
                for (Position const& point : KrasusClimb)
                    path.emplace_back(point.GetPositionX(), point.GetPositionY(), point.GetPositionZ());
            init.MovebyPath(path);
            init.SetFly();
            init.SetSmooth();
            init.SetUncompressed();
            init.SetVelocity(inStormheim ? HUEY_STORMHEIM_SPEED : HUEY_KRASUS_SPEED);
        }, inStormheim ? POINT_LANDED : POINT_TAKEN_OFF);
    }

    // Grif rides with him and goes with him
    void Leave()
    {
        if (Creature* grif = ObjectAccessor::GetCreature(*me, _grif))
            grif->DespawnOrUnsummon();
        if (Player* rider = ObjectAccessor::GetPlayer(*me, _rider))
            rider->RemoveAurasDueToSpell(SPELL_FLY_TO_STORMHEIM);
        me->DespawnOrUnsummon();
    }

    TaskScheduler _scheduler;
    ObjectGuid _rider;
    ObjectGuid _grif;
    bool _done = false;
};

// 106240 - Grif Wildheart, in Huey's front seat
struct npc_grif_wildheart_rider : public ScriptedAI
{
    using ScriptedAI::ScriptedAI;

    void InitializeAI() override
    {
        me->SetReactState(REACT_PASSIVE);
    }

    void IsSummonedBy(WorldObject* summoner) override
    {
        // Huey's own (he boards Grif himself)
        if (summoner->GetEntry() == NPC_HUEY_RIDDEN)
            return;

        _summoner = summoner->GetGUID();
        _scheduler.Schedule(300ms, [this](TaskContext)
        {
            std::list<Creature*> hueys;
            me->GetCreatureListWithEntryInGrid(hueys, NPC_HUEY_RIDDEN, 20.0f);
            for (Creature* huey : hueys)
            {
                TempSummon* summon = huey->ToTempSummon();
                if (summon && summon->GetSummonerGUID() == _summoner && huey->GetVehicleKit() && huey->GetVehicleKit()->HasEmptySeat(SEAT_GRIF))
                {
                    me->EnterVehicle(huey, SEAT_GRIF);
                    return;
                }
            }
            me->DespawnOrUnsummon();
        });
    }

    void UpdateAI(uint32 diff) override
    {
        _scheduler.Update(diff);
    }

private:
    TaskScheduler _scheduler;
    ObjectGuid _summoner;
};

// 104904 - Grif Wildheart, at his camp on Shield's Rest
struct npc_grif_wildheart_shields_rest : public ScriptedAI
{
    using ScriptedAI::ScriptedAI;

    void MoveInLineOfSight(Unit* who) override
    {
        if (_greeted || !who->IsPlayer() || !me->IsWithinDist(who, 15.0f) || who->GetVehicle())
            return;
        InstanceScript* instance = me->GetInstanceScript();
        if (!instance || instance->GetData(DATA_HUNTER_MEET_PRUSTAGA))
            return;

        _greeted = true;
        Conversation::CreateConversation(CONVERSATION_INTRODUCE_YE, who->ToUnit(), *who, who->GetGUID());
    }

    void WaypointReached(uint32 nodeId, uint32 /*pathId*/) override
    {
        ReportWalk(me, DATA_HUNTER_WAYPOINT, NPC_GRIF * 100 + nodeId);
    }

    void WaypointPathEnded(uint32 /*nodeId*/, uint32 /*pathId*/) override
    {
        ReportWalk(me, DATA_HUNTER_ARRIVED, NPC_GRIF);
    }

    bool OnGossipSelect(Player* player, uint32 /*menuId*/, uint32 /*gossipListId*/) override
    {
        CloseGossipMenuFor(player);
        if (InstanceScript* instance = me->GetInstanceScript())
            instance->SetData(DATA_HUNTER_MEET_PRUSTAGA, 1);
        return true;
    }

private:
    bool _greeted = false;
};

// 106302 - Restless Tombguard (LegionCore's SmartAI: Overhead Slash every 6-10 s; the two at the tomb's door hold it shut)
struct npc_restless_tombguard : public ScriptedAI
{
    using ScriptedAI::ScriptedAI;

    void Reset() override
    {
        _scheduler.CancelAll();
    }

    void JustEngagedWith(Unit* /*who*/) override
    {
        _scheduler.Schedule(3s, 8s, [this](TaskContext context)
        {
            DoCastVictim(SPELL_OVERHEAD_SLASH);
            context.Repeat(6s, 10s);
        });
    }

    void JustDied(Unit* /*killer*/) override
    {
        if (InstanceScript* instance = me->GetInstanceScript())
            instance->SetData(DATA_HUNTER_DOOR_GUARD_DIED, 1);
    }

    void UpdateAI(uint32 diff) override
    {
        if (!UpdateVictim())
            return;

        _scheduler.Update(diff);
    }

private:
    TaskScheduler _scheduler;
};

// 105122 - Stormweaver Ingrida, Keeper of the Tombs (LegionCore's SmartAI: Crackling Lightning every 6-10 s, her lines at aggro,
// 70%, 35% and death; the line at 50% is estimated)
struct npc_stormweaver_ingrida : public ScriptedAI
{
    using ScriptedAI::ScriptedAI;

    void Reset() override
    {
        _scheduler.CancelAll();
        _nextLine = 0;
    }

    void JustEngagedWith(Unit* /*who*/) override
    {
        DoCastSelf(SPELL_INGRIDA_AGGRO, true);
        _scheduler.Schedule(3s, 8s, [this](TaskContext context)
        {
            DoCastVictim(SPELL_CRACKLING_LIGHTNING);
            context.Repeat(6s, 10s);
        });
    }

    void DamageTaken(Unit* /*attacker*/, uint32& damage, DamageEffectType /*damageType*/, SpellInfo const* /*spellInfo*/) override
    {
        static constexpr std::pair<int32, uint32> Lines[] = { { 70, SPELL_INGRIDA_70 }, { 50, SPELL_INGRIDA_50 }, { 35, SPELL_INGRIDA_35 } };
        if (_nextLine >= 3 || !me->HealthBelowPctDamaged(Lines[_nextLine].first, damage))
            return;
        DoCastSelf(Lines[_nextLine].second, true);
        ++_nextLine;
    }

    void JustDied(Unit* /*killer*/) override
    {
        DoCastSelf(SPELL_INGRIDA_DEATH, true);
    }

    void UpdateAI(uint32 diff) override
    {
        if (!UpdateVictim())
            return;

        _scheduler.Update(diff);
    }

private:
    TaskScheduler _scheduler;
    size_t _nextLine = 0;
};

// 104949 Prustaga, 105016 XR9-47, 106376 Image of Mimiron, 106428 Titanstrike: they walk where the scenario sends them and say
// when they get there
struct npc_thunder_of_the_titans_actor : public ScriptedAI
{
    using ScriptedAI::ScriptedAI;

    void InitializeAI() override
    {
        me->SetReactState(REACT_PASSIVE);
    }

    void MovementInform(uint32 type, uint32 /*id*/) override
    {
        if (type == POINT_MOTION_TYPE)
            ReportWalk(me, DATA_HUNTER_ARRIVED, me->GetEntry());
    }

    void WaypointPathEnded(uint32 /*nodeId*/, uint32 /*pathId*/) override
    {
        ReportWalk(me, DATA_HUNTER_ARRIVED, me->GetEntry());
    }

    void UpdateAI(uint32 /*diff*/) override { }
};

// 106335 Restless Tombguard, 106344 Disturbed Worg, 106341 Disturbed Tracker: Volund's dead, out of the sealed door as Prustaga
// unbinds each rune (LegionCore: their look as they come, one blow every 6-10 s)
struct npc_volunds_restless_dead : public ScriptedAI
{
    using ScriptedAI::ScriptedAI;

    void JustAppeared() override
    {
        switch (me->GetEntry())
        {
            case NPC_RESTLESS_TOMBGUARD_WAVE: DoCastSelf(SPELL_TRANSFORM_TOMBGUARD, true); break;
            case NPC_DISTURBED_WORG:          DoCastSelf(SPELL_TRANSFORM_WORG, true); break;
            case NPC_DISTURBED_TRACKER:       DoCastSelf(SPELL_TRANSFORM_TRACKER, true); break;
            default: break;
        }
    }

    void Reset() override
    {
        _scheduler.CancelAll();
    }

    void JustEngagedWith(Unit* /*who*/) override
    {
        uint32 spellId = SPELL_OVERHEAD_SLASH;
        if (me->GetEntry() == NPC_DISTURBED_WORG)
            spellId = SPELL_RAVAGING_SLICE;
        else if (me->GetEntry() == NPC_DISTURBED_TRACKER)
            spellId = SPELL_CRIPPLING_SLASH;
        _scheduler.Schedule(3s, 8s, [this, spellId](TaskContext context)
        {
            DoCastVictim(spellId);
            context.Repeat(6s, 10s);
        });
    }

    void JustDied(Unit* /*killer*/) override
    {
        ReportWalk(me, DATA_HUNTER_WAVE_DIED, 0);
    }

    void UpdateAI(uint32 diff) override
    {
        if (!UpdateVictim())
            return;

        _scheduler.Update(diff);
    }

private:
    TaskScheduler _scheduler;
};

// 106352, 106354: the hoard's machines, asleep until XR9-47 reroutes their commands (LegionCore: Machine Gun or Saw Blade every
// 6-10 s)
struct npc_volunds_hoard_machine : public ScriptedAI
{
    using ScriptedAI::ScriptedAI;

    void DoAction(int32 action) override
    {
        if (action != ACTION_WAKE)
            return;
        me->RemoveUnitFlag(UnitFlags(UNIT_FLAG_UNINTERACTIBLE | UNIT_FLAG_IMMUNE_TO_PC | UNIT_FLAG_IMMUNE_TO_NPC));
        if (Player* player = me->SelectNearestPlayer(60.0f))
            AttackStart(player);
    }

    void Reset() override
    {
        _scheduler.CancelAll();
    }

    void JustEngagedWith(Unit* /*who*/) override
    {
        uint32 const spellId = me->GetEntry() == NPC_HOARD_GUNNER ? SPELL_MACHINE_GUN : SPELL_SAW_BLADE;
        _scheduler.Schedule(3s, 8s, [this, spellId](TaskContext context)
        {
            DoCastVictim(spellId);
            context.Repeat(6s, 10s);
        });
    }

    void UpdateAI(uint32 diff) override
    {
        if (!UpdateVictim())
            return;

        _scheduler.Update(diff);
    }

private:
    TaskScheduler _scheduler;
};

// 104956 - Warlord Volund (LegionCore: his lines at his rise, aggro, 75, 50 and 25 per cent and his death; Flurry of Steel every
// 7-12 s, Rending Throw every 4-8 s). The client has one more line, "Aid me, brothers and sisters" (conversation 2067, spell
// 211029), that no source places
struct npc_warlord_volund : public ScriptedAI
{
    using ScriptedAI::ScriptedAI;

    void JustAppeared() override
    {
        DoCastSelf(SPELL_VOLUND_SPAWN, true);
        StartConversation(CONVERSATION_VOLUND_RISES, me, { { 0, me } });
    }

    void Reset() override
    {
        _scheduler.CancelAll();
        _nextLine = 0;
    }

    void JustEngagedWith(Unit* /*who*/) override
    {
        StartConversation(CONVERSATION_VOLUND_AGGRO, me, { { 0, me } });
        _scheduler.Schedule(5s, 9s, [this](TaskContext context)
        {
            DoCastSelf(SPELL_FLURRY_OF_STEEL);
            context.Repeat(7s, 12s);
        });
        _scheduler.Schedule(2s, 4s, [this](TaskContext context)
        {
            DoCastVictim(SPELL_RENDING_THROW);
            context.Repeat(4s, 8s);
        });
    }

    void DamageTaken(Unit* /*attacker*/, uint32& damage, DamageEffectType /*damageType*/, SpellInfo const* /*spellInfo*/) override
    {
        static constexpr std::pair<int32, uint32> Lines[] = { { 75, CONVERSATION_VOLUND_75 }, { 50, CONVERSATION_VOLUND_50 }, { 25, CONVERSATION_VOLUND_25 } };
        if (_nextLine >= 3 || !me->HealthBelowPctDamaged(Lines[_nextLine].first, damage))
            return;
        StartConversation(Lines[_nextLine].second, me, { { 0, me } });
        ++_nextLine;
    }

    void JustDied(Unit* /*killer*/) override
    {
        StartConversation(CONVERSATION_VOLUND_DEATH, me, { { 0, me } });
        ReportWalk(me, DATA_HUNTER_VOLUND_DIED, 0);
    }

    void UpdateAI(uint32 diff) override
    {
        if (!UpdateVictim())
            return;

        _scheduler.Update(diff);
    }

private:
    TaskScheduler _scheduler;
    size_t _nextLine = 0;
};

// 41574 - Stolen Thunder: Grif tells the hunter to hop on as the quest is taken
class quest_stolen_thunder : public QuestScript
{
public:
    quest_stolen_thunder() : QuestScript("quest_stolen_thunder") { }

    void OnQuestStatusChange(Player* player, Quest const* /*quest*/, QuestStatus oldStatus, QuestStatus newStatus) override
    {
        if (oldStatus == QUEST_STATUS_NONE && newStatus == QUEST_STATUS_INCOMPLETE)
            Conversation::CreateConversation(CONVERSATION_HOP_ON, player, *player, player->GetGUID());
    }
};

// 211120 - Teleporting (the teleportation pad's, after 211121 Teleporting sends the scenario's last event): into dungeon 1251, the
// Ulduar of the hunter's scenario. The core does not take a player into a dungeon of the dungeon finder; the place is the spell's
// `spell_target_position`
class spell_hunter_teleporting_to_ulduar : public SpellScript
{
    void HandleTeleport(SpellEffIndex effIndex)
    {
        Player* player = GetHitPlayer();
        if (!player)
            return;
        if (SpellTargetPosition const* destination = sSpellMgr->GetSpellTargetPosition(GetSpellInfo()->Id, effIndex))
            player->TeleportTo(*destination);
    }

    void Register() override
    {
        OnEffectHitTarget += SpellEffectFn(spell_hunter_teleporting_to_ulduar::HandleTeleport, EFFECT_0, SPELL_EFFECT_TELEPORT_TO_LFG_DUNGEON);
    }
};

// A logout ends the ride where it is: whoever is high above Dalaran at the login starts again from Krasus' Landing. The aura of "Fly
// to Stormheim" cannot tell who was flying, the core takes it off earlier in the login
class player_hunter_huey_ride : public PlayerScript
{
public:
    player_hunter_huey_ride() : PlayerScript("player_hunter_huey_ride") { }

    void OnLogin(Player* player, bool /*firstLogin*/) override
    {
        if (player->GetMapId() != 1220 || player->GetQuestStatus(QUEST_STOLEN_THUNDER) != QUEST_STATUS_INCOMPLETE || player->IsInFlight()
            || player->IsMounted() || player->GetExactDist2d(KrasusLanding) > 200.0f)
            return;
        float const floor = player->GetMap()->GetHeight(player->GetPhaseShift(), player->GetPositionX(), player->GetPositionY(), player->GetPositionZ());
        if (player->IsAlive() && player->GetPositionZ() - floor > 5.0f)
            player->m_Events.AddEventAtOffset([player] { player->NearTeleportTo(KrasusLanding); }, 500ms);
    }
};
}

namespace ShieldsRest
{
std::unique_ptr<HunterScenario> CreateHunterScenario(InstanceScript* instance)
{
    return std::make_unique<Hunter::ThunderOfTheTitans>(instance);
}
}

void AddSC_shields_rest_hunter()
{
    using namespace ShieldsRest::Hunter;
    RegisterCreatureAI(npc_huey_stolen_thunder);
    RegisterCreatureAI(npc_grif_wildheart_rider);
    RegisterCreatureAI(npc_grif_wildheart_shields_rest);
    RegisterCreatureAI(npc_restless_tombguard);
    RegisterCreatureAI(npc_stormweaver_ingrida);
    RegisterCreatureAI(npc_thunder_of_the_titans_actor);
    RegisterCreatureAI(npc_volunds_restless_dead);
    RegisterCreatureAI(npc_volunds_hoard_machine);
    RegisterCreatureAI(npc_warlord_volund);
    new quest_stolen_thunder();
    RegisterSpellScript(spell_hunter_teleporting_to_ulduar);
    new player_hunter_huey_ride();
}
