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
 * Map 1579, the Ulduar of the Beast Mastery hunter's The Creator's Workshop (42158). Grif runs ahead to Mimiron, and Mimiron calls up
 * XR9-47's memory of Titanstrike. Three things go wrong on the way: the Fusion Press catches fire (two control panels), the Storm
 * Leviathan loses its target recognition (four matrix nodes), and the lab is about to fail (the button nobody is to push).
 *
 * The data decides who says what and which object sends which event (ConversationLine.db2, the conversation spells, the goobers'
 * events). The walks, the fusion cores, the timing of the conversations and of the fire stage follow LegionCore 7.3.5
 * (github.com/dufernst/LegionCore-7.3.5, GPL 2.0: its world database of 2020-04-25), which has nothing after the fire. The two later
 * stages and the moments between the stages follow a Wowhead recording of the quest (youtube.com/watch?v=7zRh7JGlwag, 20:40-24:45).
 */

#include "titanstrike.h"
#include "GameObject.h"
#include "InstanceScript.h"
#include "Map.h"
#include "MotionMaster.h"
#include "ObjectAccessor.h"
#include "QuestDef.h"
#include "ScriptMgr.h"
#include "ScriptedCreature.h"
#include "ScriptedGossip.h"
#include "TaskScheduler.h"
#include "TemporarySummon.h"
#include "WaypointDefines.h"

namespace Titanstrike::Workshop
{
enum Misc
{
    SPAWN_GROUP_HUNTER                  = 14617,
    WORLD_SAFE_LOC_WORKSHOP             = 5491, // "7.0 Artifacts - Hunter - Beast - Acquisition - Ulduar - Default GY"

    NPC_XR9_47                          = 106574,
    NPC_FUSION_CORE_1                   = 106613,
    NPC_FUSION_CORE_2                   = 106925,

    GO_BUTTON                           = 249749,
    GO_LIGHTNING_FX                     = 249760,
    GO_ALARM                            = 249762,
    GO_RETURN_PAD                       = 249788,

    CONVERSATION_MADE_IT_THROUGH        = 2073,
    SPELL_CONVERSATION_RIGHT_ON_TIME    = 211220, // 2074
    SPELL_CONVERSATION_RECALL_XR9       = 211354, // 2083
    SPELL_CONVERSATION_DOWNLOAD         = 211256, // 2075
    SPELL_CONVERSATION_FUSION_PRESS     = 211420, // 2100
    SPELL_CONVERSATION_FIRE_OUT         = 211456, // 2103
    SPELL_CONVERSATION_LEVIATHAN        = 211463, // 2104
    CONVERSATION_LEVIATHAN_STABLE       = 2112,   // no spell creates it
    SPELL_CONVERSATION_COMPLETE         = 211564, // 2113
    SPELL_CONVERSATION_TEMPLE           = 211566, // 2114
    CONVERSATION_USE_MY_PAD             = 2207,
    SPELL_KILL_CREDIT_MIMIRON_ASSISTED  = 211567,

    SPELL_FUSION_PRESS                  = 211342,
    SPELL_STATIC_ELECTRICITY            = 212190,

    EVENT_PANEL_ENTRANCE_SIDE           = 50864, // 249773
    EVENT_PANEL_FAR_SIDE                = 50861, // 249765
    EVENT_MATRIX_NODE                   = 50866, // 249766-249769
    EVENT_BUTTON                        = 50883, // 249749

    DATA_GOSSIP                         = 1,
    DATA_QUEST_TAKEN                    = 2,
    DATA_WAITING                        = 3,
};

// Spawn ids of 2026_12_19_05_world.sql and, for Mimiron, 2026_12_19_04_world.sql
enum Spawns : ObjectGuid::LowType
{
    SPAWN_MIMIRON                       = 14950070,
    SPAWN_GRIF                          = 15790001,
    SPAWN_STORM_CANNON                  = 15790003,

    SPAWN_GO_ELEVATOR                   = 15790018,
    SPAWN_GO_CONSOLE                    = 15790020,
    SPAWN_GO_FUSION_PRESS               = 15790021,
    SPAWN_GO_REPAIR_BAY                 = 15790022,
    SPAWN_GO_STABILIZATION_CORE         = 15790023,
    SPAWN_GO_BUTTON                     = 15790025,
    SPAWN_GO_ALARM_FIRST                = 15790026,
    SPAWN_GO_ALARM_LAST                 = 15790031,
    SPAWN_GO_NODE_FIRST                 = 15790032,
    SPAWN_GO_NODE_LAST                  = 15790035,
    SPAWN_GO_PANEL_ENTRANCE_SIDE        = 15790036,
    SPAWN_GO_PANEL_FAR_SIDE             = 15790037,
};

// LegionCore's waypoints and places
WaypointPath const GrifToMimiron(0, { { 0, 2362.64f, 2570.48f, 419.44f }, { 1, 2537.73f, 2569.67f, 412.306f }, { 2, 2620.92f, 2568.79f, 372.043f },
    { 3, 2649.4f, 2568.83f, 372.361f }, { 4, 2675.43f, 2567.03f, 364.313f }, { 5, 2714.72f, 2560.36f, 364.313f }, { 6, 2747.53f, 2553.15f, 364.313f },
    { 7, 2763.35f, 2552.36f, 364.313f } }, WaypointMoveType::Run);
WaypointPath const MimironToTheConsole(0, { { 0, 2767.11f, 2569.45f, 364.314f }, { 1, 2762.21f, 2569.29f, 364.314f } });
Position const GrifAtMimiron = { 2763.35f, 2552.36f, 364.313f, 5.9f };
Position const MimironAtTheConsole = { 2762.21f, 2569.29f, 364.314f, float(M_PI) };
Position const FusionCore1 = { 2714.18f, 2589.43f, 367.223f };
Position const FusionCore2 = { 2742.38f, 2604.97f, 367.223f };
Position const LightningFx = { 2744.32f, 2568.99f, 376.07f, 5.96506f };
// The middle of the workshop (recording 21:45)
Position const XR9InTheMiddle = { 2744.8f, 2568.9f, 364.4f, 0.0f };

enum class Stage : uint8
{
    Waiting,        // for the hunter to speak to Mimiron
    Demonstration,
    FusionPress,
    Leviathan,
    Button,
    Done
};

class instance_mimirons_workshop : public InstanceMapScript
{
public:
    instance_mimirons_workshop() : InstanceMapScript("instance_mimirons_workshop", MAP_ULDUAR_WORKSHOP) { }

    struct instance_mimirons_workshop_InstanceMapScript : public InstanceScript
    {
        instance_mimirons_workshop_InstanceMapScript(InstanceMap* map) : InstanceScript(map)
        {
            SetHeaders("TSW");
            SetEntranceLocation(WORLD_SAFE_LOC_WORKSHOP);
        }

        void OnPlayerEnter(Player* player) override
        {
            // The map is the warrior's Ulduar too
            if (player->GetClass() != CLASS_HUNTER)
                return;

            if (_hunter)
            {
                // The hunter was gone in the moment between the button and its credit
                if (_stage == Stage::Done && player->GetQuestStatus(QUEST_THE_CREATORS_WORKSHOP) == QUEST_STATUS_INCOMPLETE)
                    _scheduler.Schedule(2s, [this](TaskContext) { MimironCasts(SPELL_KILL_CREDIT_MIMIRON_ASSISTED); });
                return;
            }

            _hunter = true;
            if (player->GetQuestStatus(QUEST_THE_CREATORS_WORKSHOP) == QUEST_STATUS_COMPLETE || player->GetQuestRewardStatus(QUEST_THE_CREATORS_WORKSHOP))
                _stage = Stage::Done;
            // Whoever comes back after Stolen Thunder finds Grif with Mimiron already
            _grifArrived = player->GetQuestRewardStatus(QUEST_STOLEN_THUNDER);
            instance->SpawnGroupSpawn(SPAWN_GROUP_HUNTER, true);
        }

        void OnCreatureCreate(Creature* creature) override
        {
            InstanceScript::OnCreatureCreate(creature);
            if (creature->GetSpawnId() == SPAWN_MIMIRON && _stage == Stage::Done)
                SettleAt(creature, MimironAtTheConsole);
            else if (creature->GetSpawnId() == SPAWN_GRIF && _grifArrived)
                SettleAt(creature, GrifAtMimiron);
        }

        void OnGameObjectCreate(GameObject* go) override
        {
            InstanceScript::OnGameObjectCreate(go);
            // The pad of the way back in (211593) is where it sets the hunter down
            if (go->GetEntry() == GO_RETURN_PAD)
                go->SetFlag(GO_FLAG_NOT_SELECTABLE);
        }

        void SetData(uint32 type, uint32 /*data*/) override
        {
            if (type == DATA_GOSSIP && _stage == Stage::Waiting)
                StartDemonstration();
            // The quest dropped after its end and taken again
            else if (type == DATA_QUEST_TAKEN && _stage == Stage::Done)
                SetUpAgain();
        }

        uint32 GetData(uint32 type) const override
        {
            return type == DATA_WAITING && _stage == Stage::Waiting;
        }

        void ProcessEvent(WorldObject* object, uint32 eventId, WorldObject* /*invoker*/) override
        {
            GameObject* go = object ? object->ToGameObject() : nullptr;
            if (!go || go->HasFlag(GO_FLAG_NOT_SELECTABLE))
                return;

            switch (eventId)
            {
                case EVENT_PANEL_ENTRANCE_SIDE:
                case EVENT_PANEL_FAR_SIDE:
                    if (_stage == Stage::FusionPress)
                        PanelOff(go, eventId == EVENT_PANEL_ENTRANCE_SIDE ? _core1 : _core2);
                    break;
                case EVENT_MATRIX_NODE:
                    if (_stage == Stage::Leviathan)
                        NodeOn(go);
                    break;
                case EVENT_BUTTON:
                    if (_stage == Stage::Button)
                        ButtonPushed(go);
                    break;
                default:
                    break;
            }
        }

        void Update(uint32 diff) override
        {
            _scheduler.Update(diff);
        }

    private:
        static void SettleAt(Creature* creature, Position const& position)
        {
            creature->m_Events.AddEventAtOffset([creature, &position]()
            {
                creature->SetHomePosition(position);
                creature->NearTeleportTo(position);
            }, 100ms);
        }

        // Recording 21:29-22:20; LegionCore's timers
        void StartDemonstration()
        {
            _stage = Stage::Demonstration;
            if (Creature* mimiron = GetSpawn(SPAWN_MIMIRON))
            {
                mimiron->RemoveNpcFlag(UNIT_NPC_FLAG_GOSSIP);
                mimiron->CastSpell(mimiron, SPELL_CONVERSATION_RECALL_XR9, true);
                mimiron->GetMotionMaster()->MovePath(MimironToTheConsole, false);
            }
            _scheduler.Schedule(10s, [this](TaskContext) { SetActive(SPAWN_GO_CONSOLE, true); });
            _scheduler.Schedule(12s, [this](TaskContext)
            {
                if (Creature* mimiron = GetSpawn(SPAWN_MIMIRON))
                    if (TempSummon* xr9 = mimiron->SummonCreature(NPC_XR9_47, XR9InTheMiddle, TEMPSUMMON_MANUAL_DESPAWN))
                        _xr9 = xr9->GetGUID();
            });
            _scheduler.Schedule(15s, [this](TaskContext) { MimironCasts(SPELL_CONVERSATION_DOWNLOAD); });
            _scheduler.Schedule(31s, [this](TaskContext) { SetActive(SPAWN_GO_ELEVATOR, true); });
            _scheduler.Schedule(36s, [this](TaskContext)
            {
                if (Creature* mimiron = GetSpawn(SPAWN_MIMIRON))
                    if (GameObject* fx = mimiron->SummonGameObject(GO_LIGHTNING_FX, LightningFx, QuaternionData::fromEulerAnglesZYX(LightningFx.GetOrientation(), 0.0f, 0.0f), 0s))
                        _lightning = fx->GetGUID();
            });
            _scheduler.Schedule(43s, [this](TaskContext)
            {
                SetAlarms(true);
                HunterCasts(SPELL_CONVERSATION_FUSION_PRESS);
            });
            _scheduler.Schedule(51s, [this](TaskContext)
            {
                _stage = Stage::FusionPress;
                SetActive(SPAWN_GO_FUSION_PRESS, true);
                if (Creature* mimiron = GetSpawn(SPAWN_MIMIRON))
                {
                    if (TempSummon* core = mimiron->SummonCreature(NPC_FUSION_CORE_1, FusionCore1, TEMPSUMMON_MANUAL_DESPAWN))
                        _core1 = core->GetGUID();
                    if (TempSummon* core = mimiron->SummonCreature(NPC_FUSION_CORE_2, FusionCore2, TEMPSUMMON_MANUAL_DESPAWN))
                        _core2 = core->GetGUID();
                }
                SetUsable(SPAWN_GO_PANEL_ENTRANCE_SIDE, true);
                SetUsable(SPAWN_GO_PANEL_FAR_SIDE, true);
            });
        }

        // Each control panel ends one fusion core's fire
        void PanelOff(GameObject* panel, ObjectGuid& core)
        {
            panel->SetFlag(GO_FLAG_NOT_SELECTABLE);
            Despawn(core);
            if (!_core1.IsEmpty() || !_core2.IsEmpty())
                return;

            _stage = Stage::Demonstration;
            SetActive(SPAWN_GO_FUSION_PRESS, false);
            HunterCasts(SPELL_CONVERSATION_FIRE_OUT);
            _scheduler.Schedule(17s, [this](TaskContext)
            {
                _stage = Stage::Leviathan;
                _nodesLeft = 4;
                HunterCasts(SPELL_CONVERSATION_LEVIATHAN);
                SetActive(SPAWN_GO_REPAIR_BAY, true);
                if (Creature* cannon = GetSpawn(SPAWN_STORM_CANNON))
                    cannon->CastSpell(cannon, SPELL_STATIC_ELECTRICITY, true);
                for (ObjectGuid::LowType node = SPAWN_GO_NODE_FIRST; node <= SPAWN_GO_NODE_LAST; ++node)
                    SetUsable(node, true);
            });
        }

        // A node that is on stays lit (recording 23:10-23:40)
        void NodeOn(GameObject* node)
        {
            node->SetFlag(GO_FLAG_NOT_SELECTABLE);
            // the core sets an object without a closing time back as soon as it is used
            _scheduler.Schedule(500ms, [this, guid = node->GetGUID()](TaskContext)
            {
                if (GameObject* used = instance->GetGameObject(guid))
                    used->SetGoState(GO_STATE_ACTIVE);
            });
            if (--_nodesLeft)
                return;

            _stage = Stage::Demonstration;
            SetActive(SPAWN_GO_STABILIZATION_CORE, true);
            if (Creature* cannon = GetSpawn(SPAWN_STORM_CANNON))
                cannon->RemoveAurasDueToSpell(SPELL_STATIC_ELECTRICITY);
            if (Player* hunter = FindHunter())
                StartConversationFor(hunter, CONVERSATION_LEVIATHAN_STABLE);
            _scheduler.Schedule(12s, [this](TaskContext)
            {
                _stage = Stage::Button;
                SetUsable(SPAWN_GO_BUTTON, true);
            });
        }

        void ButtonPushed(GameObject* button)
        {
            button->SetFlag(GO_FLAG_NOT_SELECTABLE);
            _stage = Stage::Done;
            HunterCasts(SPELL_CONVERSATION_COMPLETE);
            SetAlarms(false);
            Despawn(_lightning);
            SetActive(SPAWN_GO_REPAIR_BAY, false);
            _scheduler.Schedule(4s + 500ms, [this](TaskContext) { MimironCasts(SPELL_KILL_CREDIT_MIMIRON_ASSISTED); });
        }

        void SetUpAgain()
        {
            _stage = Stage::Waiting;
            _scheduler.CancelAll();
            Despawn(_xr9);
            Despawn(_core1);
            Despawn(_core2);
            Despawn(_lightning);
            SetAlarms(false);
            for (ObjectGuid::LowType spawnId : { SPAWN_GO_ELEVATOR, SPAWN_GO_CONSOLE, SPAWN_GO_FUSION_PRESS, SPAWN_GO_REPAIR_BAY, SPAWN_GO_STABILIZATION_CORE })
                SetActive(spawnId, false);
            for (ObjectGuid::LowType spawnId = SPAWN_GO_NODE_FIRST; spawnId <= SPAWN_GO_PANEL_FAR_SIDE; ++spawnId)
                SetUsable(spawnId, false);
            SetUsable(SPAWN_GO_BUTTON, false);
            if (Creature* mimiron = GetSpawn(SPAWN_MIMIRON))
                mimiron->SetNpcFlag(UNIT_NPC_FLAG_GOSSIP);
        }

        void SetAlarms(bool on)
        {
            for (ObjectGuid::LowType alarm = SPAWN_GO_ALARM_FIRST; alarm <= SPAWN_GO_ALARM_LAST; ++alarm)
                SetActive(alarm, on);
        }

        void SetActive(ObjectGuid::LowType spawnId, bool active)
        {
            if (GameObject* go = GetGameObjectSpawn(spawnId))
                go->SetGoState(active ? GO_STATE_ACTIVE : GO_STATE_READY);
        }

        void SetUsable(ObjectGuid::LowType spawnId, bool usable)
        {
            GameObject* go = GetGameObjectSpawn(spawnId);
            if (!go)
                return;
            go->RemoveFlag(GO_FLAG_IN_USE);
            go->SetGoState(GO_STATE_READY);
            go->SetLootState(GO_READY);
            if (usable)
                go->RemoveFlag(GO_FLAG_NOT_SELECTABLE);
            else
                go->SetFlag(GO_FLAG_NOT_SELECTABLE);
        }

        void Despawn(ObjectGuid& guid)
        {
            if (Creature* creature = instance->GetCreature(guid))
                creature->DespawnOrUnsummon();
            else if (GameObject* go = instance->GetGameObject(guid))
                go->Delete();
            guid.Clear();
        }

        void MimironCasts(uint32 spellId)
        {
            if (Creature* mimiron = GetSpawn(SPAWN_MIMIRON))
                mimiron->CastSpell(mimiron, spellId, true);
        }

        void HunterCasts(uint32 spellId)
        {
            if (Player* hunter = FindHunter())
                hunter->CastSpell(hunter, spellId, true);
        }

        Player* FindHunter() const
        {
            for (MapReference const& ref : instance->GetPlayers())
                if (Player* player = ref.GetSource())
                    return player;
            return nullptr;
        }

        Creature* GetSpawn(ObjectGuid::LowType spawnId) const
        {
            auto itr = instance->GetCreatureBySpawnIdStore().find(spawnId);
            return itr != instance->GetCreatureBySpawnIdStore().end() ? itr->second : nullptr;
        }

        GameObject* GetGameObjectSpawn(ObjectGuid::LowType spawnId) const
        {
            auto itr = instance->GetGameObjectBySpawnIdStore().find(spawnId);
            return itr != instance->GetGameObjectBySpawnIdStore().end() ? itr->second : nullptr;
        }

        TaskScheduler _scheduler;
        Stage _stage = Stage::Waiting;
        bool _hunter = false;
        bool _grifArrived = false;
        uint8 _nodesLeft = 0;
        ObjectGuid _xr9;
        ObjectGuid _core1;
        ObjectGuid _core2;
        ObjectGuid _lightning;
    };

    InstanceScript* GetInstanceScript(InstanceMap* map) const override
    {
        return new instance_mimirons_workshop_InstanceMapScript(map);
    }
};

// 106558 - Mimiron
struct npc_mimiron_creators_workshop : public ScriptedAI
{
    using ScriptedAI::ScriptedAI;

    void MoveInLineOfSight(Unit* who) override
    {
        Player* player = who->ToPlayer();
        if (_greeted || !player || !me->IsWithinDist(player, 13.0f))
            return;

        _greeted = true;
        if (player->GetQuestStatus(QUEST_STOLEN_THUNDER) == QUEST_STATUS_COMPLETE)
            DoCastSelf(SPELL_CONVERSATION_RIGHT_ON_TIME, true);
    }

    void WaypointPathEnded(uint32 /*nodeId*/, uint32 /*pathId*/) override
    {
        me->SetHomePosition(MimironAtTheConsole);
        me->SetFacingTo(MimironAtTheConsole.GetOrientation());
    }

    bool OnGossipSelect(Player* player, uint32 /*menuId*/, uint32 /*gossipListId*/) override
    {
        CloseGossipMenuFor(player);
        if (InstanceScript* instance = me->GetInstanceScript())
            instance->SetData(DATA_GOSSIP, 1);
        return true;
    }

    void UpdateAI(uint32 /*diff*/) override { }

private:
    bool _greeted = false;
};

// 106570 - Grif Wildheart: he runs to Mimiron while Mimiron's voice carries through the halls
struct npc_grif_creators_workshop : public ScriptedAI
{
    using ScriptedAI::ScriptedAI;

    void MoveInLineOfSight(Unit* who) override
    {
        Player* player = who->ToPlayer();
        if (_running || !player || player->GetQuestStatus(QUEST_STOLEN_THUNDER) != QUEST_STATUS_COMPLETE || !me->IsWithinDist(player, 5.0f))
            return;

        _running = true;
        // Not while the hunter's client still loads the map
        _scheduler.Schedule(2s, [this, guid = player->GetGUID()](TaskContext)
        {
            if (Player* hunter = ObjectAccessor::GetPlayer(*me, guid))
                StartConversationFor(hunter, CONVERSATION_MADE_IT_THROUGH);
            me->GetMotionMaster()->MovePath(GrifToMimiron, false);
        });
    }

    void WaypointPathEnded(uint32 /*nodeId*/, uint32 /*pathId*/) override
    {
        me->SetHomePosition(GrifAtMimiron);
        me->SetFacingTo(GrifAtMimiron.GetOrientation());
    }

    void UpdateAI(uint32 diff) override
    {
        _scheduler.Update(diff);
    }

private:
    TaskScheduler _scheduler;
    bool _running = false;
};

// 106613, 106925 - the fusion cores beside the press: a ring of fire every six seconds
struct npc_fusion_core_creators_workshop : public ScriptedAI
{
    using ScriptedAI::ScriptedAI;

    void InitializeAI() override
    {
        me->SetReactState(REACT_PASSIVE);
        me->SetDisableGravity(true);
        _scheduler.Schedule(1s, [this](TaskContext context)
        {
            DoCastSelf(SPELL_FUSION_PRESS, true);
            context.Repeat(6s);
        });
    }

    void UpdateAI(uint32 diff) override
    {
        _scheduler.Update(diff);
    }

private:
    TaskScheduler _scheduler;
};

// 42158 - The Creator's Workshop: the download tells where Prustaga went
class quest_the_creators_workshop : public QuestScript
{
public:
    quest_the_creators_workshop() : QuestScript("quest_the_creators_workshop") { }

    void OnQuestStatusChange(Player* player, Quest const* /*quest*/, QuestStatus oldStatus, QuestStatus newStatus) override
    {
        if (player->GetMapId() != MAP_ULDUAR_WORKSHOP)
            return;

        if (newStatus == QUEST_STATUS_REWARDED)
            player->CastSpell(player, SPELL_CONVERSATION_TEMPLE, true);
        else if (oldStatus == QUEST_STATUS_NONE && newStatus == QUEST_STATUS_INCOMPLETE)
            if (InstanceScript* instance = player->GetInstanceScript())
                instance->SetData(DATA_QUEST_TAKEN, 1);
    }
};

// 42185 - Never Hunt Alone: Mimiron's pad, which the quest shows (its visibility condition)
class quest_never_hunt_alone : public QuestScript
{
public:
    quest_never_hunt_alone() : QuestScript("quest_never_hunt_alone") { }

    void OnQuestStatusChange(Player* player, Quest const* /*quest*/, QuestStatus oldStatus, QuestStatus newStatus) override
    {
        if (player->GetMapId() == MAP_ULDUAR_WORKSHOP && oldStatus == QUEST_STATUS_NONE && newStatus == QUEST_STATUS_INCOMPLETE)
            StartConversation(CONVERSATION_USE_MY_PAD, player);
    }
};
}

void AddSC_instance_mimirons_workshop()
{
    using namespace Titanstrike::Workshop;
    new instance_mimirons_workshop();
    RegisterCreatureAI(npc_mimiron_creators_workshop);
    RegisterCreatureAI(npc_grif_creators_workshop);
    RegisterCreatureAI(npc_fusion_core_creators_workshop);
    new quest_the_creators_workshop();
    new quest_never_hunt_alone();
}
