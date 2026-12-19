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
#include "GameEventSender.h"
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
#include "TaskScheduler.h"
#include "TemporarySummon.h"
#include "Vehicle.h"
#include "shields_rest.h"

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

    EVENT_MET_PRUSTAGA                  = 49879, // step 2291 "Making Introductions"
    EVENT_FOUND_VOLUNDS_TOMB            = 50630, // step 2300 "Tomb Raider"

    SEAT_GRIF                           = 0,
    SEAT_RIDER                          = 1,

    POINT_TAKEN_OFF                     = 1,
    POINT_LANDED                        = 2,
    POINT_MEETING                       = 3,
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
};

// Krasus' Landing: Huey climbs away to the north-east, and the hunter is in Stormheim (estimated from the recording, 4:15-4:25)
Position const KrasusClimb[] =
{
    { -860.0f, 4300.0f, 760.0f },
    { -842.0f, 4328.0f, 785.0f },
    { -815.0f, 4366.0f, 815.0f },
};
Position const KrasusLanding = { -861.0f, 4290.0f, 746.4f, 2.93f };

// Shield's Rest: Huey comes in over the cliffs above the tomb and sets down by Grif's fire (estimated: the recording shows half a
// minute of flight, 4:35-5:08, ending a few yards from the fire, which LegionCore places at 4807.5, 78.0)
Position const ShieldsRestFlight[] =
{
    { 4940.0f, -140.0f, 110.0f },
    { 4905.0f, -75.0f, 95.0f },
    { 4870.0f, -10.0f, 70.0f },
    { 4840.0f, 35.0f, 40.0f },
    { 4818.0f, 60.0f, 12.0f },
    { 4811.0f, 70.0f, -1.5f },
};
Position const ShieldsRestFlightStart = { 4940.0f, -140.0f, 110.0f, 2.1f };
Position const CampLanding = { 4811.0f, 70.0f, -1.5f, 2.1f };
constexpr float HUEY_KRASUS_SPEED = 14.0f;
constexpr float HUEY_STORMHEIM_SPEED = 9.0f;

// Prustaga comes over from the tomb road while Grif speaks of her (recording 5:20-5:40)
Position const PrustagaAtCamp = { 4805.5f, 84.5f, -2.6f, 4.0f };
// The hall before the sealed door: whoever reaches it has found Volund's tomb (recording 10:50)
Position const SealedDoorHall = { 4874.0f, 315.0f, -36.4f };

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
    explicit ThunderOfTheTitans(InstanceScript* instance) : _instance(instance) { }

    // A hunter who has not landed yet comes in on Huey. The client has not loaded the map at this point; it gets the hunter
    // already in the saddle
    void OnPlayerEnter(Player* player) override
    {
        if (HasFlownToShieldsRest(player))
            return;

        player->m_Events.AddEventAtOffset([player]()
        {
            if (!player->IsInWorld() || player->GetMapId() != 1495 || player->GetVehicle() || HasFlownToShieldsRest(player))
                return;
            player->SummonCreature(NPC_HUEY_RIDDEN, ShieldsRestFlightStart, TEMPSUMMON_MANUAL_DESPAWN);
        }, 500ms);
    }

    void OnCreatureCreate(Creature* /*creature*/) override { }

    void SetData(uint32 type, uint32 /*data*/) override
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
            SendScenarioEvent(EVENT_FOUND_VOLUNDS_TOMB);
            StartConversationWith(player, CONVERSATION_DOOR_UP_AHEAD, nullptr);
            break;
        }
    }

private:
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
            SendScenarioEvent(EVENT_MET_PRUSTAGA);
            Player* hunter = _instance->instance->GetPlayer(_hunterGuid);
            if (!hunter)
                hunter = FindScenarioPlayer();
            if (!hunter)
                return;
            if (Creature* prustaga = GetSpawn(SPAWN_PRUSTAGA))
                prustaga->GetMotionMaster()->MoveFollow(hunter, 3.0f, float(M_PI) * 0.75f);
            if (Creature* grif = GetSpawn(SPAWN_GRIF))
                grif->GetMotionMaster()->MoveFollow(hunter, 3.0f, float(M_PI) * 1.25f);
        });
    }

    // The core only passes a game event on to the scenario when a player is its source, and never for a player in GM mode
    Player* FindScenarioPlayer() const
    {
        Player* gameMaster = nullptr;
        for (MapReference const& ref : _instance->instance->GetPlayers())
        {
            if (Player* player = ref.GetSource())
            {
                if (!player->IsGameMaster())
                    return player;
                gameMaster = player;
            }
        }
        return gameMaster;
    }

    void SendScenarioEvent(uint32 gameEventId) const
    {
        if (Player* player = FindScenarioPlayer())
            GameEvents::Trigger(gameEventId, player, nullptr);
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
    TaskScheduler _scheduler;
    ObjectGuid _hunterGuid;
    bool _meetingStarted = false;
    bool _introduced = false;
    bool _tombDoorOpen = false;
    bool _tombFound = false;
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

// A logout ends the ride where it is, with "Fly to Stormheim" still on, which would keep the next click on Huey from working. The
// aura goes at the login; whoever is high above Dalaran starts again from Krasus' Landing
class player_hunter_huey_ride : public PlayerScript
{
public:
    player_hunter_huey_ride() : PlayerScript("player_hunter_huey_ride") { }

    void OnLogin(Player* player, bool /*firstLogin*/) override
    {
        if (!player->HasAura(SPELL_FLY_TO_STORMHEIM))
            return;

        player->RemoveAurasDueToSpell(SPELL_FLY_TO_STORMHEIM);
        if (player->GetMapId() != 1220)
            return;
        float const floor = player->GetMap()->GetHeight(player->GetPhaseShift(), player->GetPositionX(), player->GetPositionY(), player->GetPositionZ());
        if (player->IsAlive() && player->GetPositionZ() - floor > 30.0f)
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
    new quest_stolen_thunder();
    new player_hunter_huey_ride();
}
