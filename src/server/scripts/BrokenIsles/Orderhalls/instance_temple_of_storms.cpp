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
 * Map 1609, scenario 1099: the Temple of Storms of the Beast Mastery hunter's Never Hunt Alone (42185). Thorim and Hati stand with the
 * hunter against Prustaga's stormriders and then Prustaga, whom Titanstrike's power overwhelms; it strikes Hati down, the hunter binds
 * her spirit and takes the rifle, and Huey takes everyone home.
 *
 * The data gives the steps' events (50895, 50910, 50921 and 50997, 50922, 50923, 50924), the conversations and the spells. Where
 * everyone stands and appears, the timing up to Hati's fall, and the creatures' spells and timers follow LegionCore 7.3.5
 * (github.com/dufernst/LegionCore-7.3.5, GPL 2.0: its world database of 2020-04-25). The riders who fight on when their drakes fall,
 * Hati's binding and what follows it come from a Wowhead recording of the quest (youtube.com/watch?v=7zRh7JGlwag, 25:45-31:45).
 * Estimated: the riders' timers, how often a Stormborn circle strikes, where the Image of Mimiron appears.
 */

#include "titanstrike.h"
#include "AreaTrigger.h"
#include "AreaTriggerAI.h"
#include "GameEventSender.h"
#include "GameObject.h"
#include "GameObjectAI.h"
#include "InstanceScript.h"
#include "Item.h"
#include "Map.h"
#include "MotionMaster.h"
#include "QuestDef.h"
#include "ScriptMgr.h"
#include "ScriptedCreature.h"
#include "SpellAuraEffects.h"
#include "SpellScript.h"
#include "TaskScheduler.h"
#include "TemporarySummon.h"

namespace Titanstrike::Temple
{
enum Misc
{
    WORLD_SAFE_LOC_TEMPLE               = 5494, // "7.0 Artifacts - Hunter - Beast - Acquisition - Temple - Start"

    NPC_KILL_CREDIT_AT_THE_GATE         = 106671,
    NPC_KILL_CREDIT_FLY_TO_THE_TEMPLE   = 106672,

    NPC_PROTO_DRAKE_WAVE_1              = 106736,
    NPC_PROTO_DRAKE_WAVE_2              = 106738,
    NPC_RAGING_STORMRIDER               = 106735,
    NPC_FERVENT_STORMCALLER             = 106737,
    NPC_PRUSTAGA                        = 106730,
    NPC_TITANSTRIKE                     = 106745,
    NPC_IMAGE_OF_MIMIRON                = 106713,
    NPC_HUEY                            = 106854,
    GO_TITANSTRIKE                      = 249812,
    ITEM_TITANSTRIKE                    = 128861,

    EVENT_PREPARED                      = 50895, // step 2452 "Thorim, Lord of Thunder"
    EVENT_STORMRIDERS_DEFEATED          = 50910, // step 2474 "Battle is Joined"
    EVENT_PRUSTAGA_OVERWHELMED          = 50921, // step 2480 "Madness of the Usurper"
    EVENT_HATI_FALLEN                   = 50997, // the same step
    EVENT_HATI_BOUND                    = 50922, // step 2481 "Heart of Thunder"
    EVENT_FLYING_HOME                   = 50924, // step 2483 "Odyssey's End"

    CONVERSATION_THORIM                 = 2135,
    CONVERSATION_SHE_COMES              = 2136,
    CONVERSATION_PRUSTAGA_COMES         = 2144,
    CONVERSATION_ASCENSION              = 2145,
    CONVERSATION_OVERWHELMING           = 2147,
    CONVERSATION_ASCENDED               = 2149,
    CONVERSATION_STAND_DOWN             = 2150,
    CONVERSATION_FIGHT_1                = 2152,
    CONVERSATION_FIGHT_2                = 2153,
    CONVERSATION_FIGHT_3                = 2154,
    CONVERSATION_BIND_HER_SPIRIT        = 2167,
    CONVERSATION_FAREWELL               = 2173,

    SPELL_TITANIC_ASCENSION             = 211739,
    SPELL_TITANIC_POWER                 = 211740,
    SPELL_LIGHTNING_WHIP                = 212015,
    SPELL_STORMBORN                     = 212020,
    SPELL_STORMBORN_DAMAGE              = 212025,
    SPELL_CAMERA_SHAKE                  = 208447,
    SPELL_OVERWHELMING_POWER            = 211848,
    SPELL_OVERWHELMING_POWER_SCREEN     = 211934,
    SPELL_OVERCHARGED                   = 211970,
    SPELL_TITANSTRIKE                   = 212010, // the rifle's own: the credit and the weapon in hand
    SPELL_TITANSTRIKE_EVENT             = 212013, // sends event 50923, step 2482 "The Power of the Titans"
    SPELL_LIGHTNING_BREATH              = 212085,
    SPELL_LIGHTNING_BLAST               = 212026,
    SPELL_CALL_LIGHTNING                = 212104,

    ANIM_KIT_HATI_FALLEN                = 8631,

    ACTION_ASCENDED                     = 1,
    ACTION_OVERWHELMED                  = 2,
    ACTION_DIE                          = 3,
    ACTION_FALL                         = 4,
    ACTION_LET_BIND                     = 5,
    ACTION_RISE                         = 6,

    TASK_GROUP_FIGHT                    = 1,
};

enum Spawns : ObjectGuid::LowType
{
    SPAWN_GRIF                          = 16090001,
    SPAWN_HATI                          = 16090003,
};

// LegionCore's places
Position const DrakeSpawns[2] = { { 7384.05f, -557.07f, 1901.93f, 0.511148f }, { 7377.58f, -540.305f, 1901.93f, 6.20505f } };
Position const PrustagaSpawn = { 7438.09f, -533.983f, 1896.93f, 6.10221f };
Position const TitanstrikeSpawn = { 7446.84f, -534.826f, 1901.7f, 2.97574f };
Position const TitanstrikeObject = { 7446.77f, -535.773f, 1896.98f, 1.47948f };
Position const HueySpawn = { 7437.39f, -557.033f, 1896.9f, 1.56884f };
// Estimated, beside the throne
Position const ImageOfMimironSpawn = { 7446.5f, -528.0f, 1896.93f, 4.2f };

class instance_temple_of_storms : public InstanceMapScript
{
public:
    instance_temple_of_storms() : InstanceMapScript("instance_temple_of_storms", MAP_TEMPLE_OF_STORMS) { }

    struct instance_temple_of_storms_InstanceMapScript : public InstanceScript
    {
        instance_temple_of_storms_InstanceMapScript(InstanceMap* map) : InstanceScript(map)
        {
            SetHeaders("TST");
            SetEntranceLocation(WORLD_SAFE_LOC_TEMPLE);
        }

        void OnPlayerEnter(Player* player) override
        {
            player->m_Events.AddEventAtOffset([player]()
            {
                if (!player->IsInWorld() || player->GetMapId() != MAP_TEMPLE_OF_STORMS)
                    return;
                player->KilledMonsterCredit(NPC_KILL_CREDIT_AT_THE_GATE);
                player->KilledMonsterCredit(NPC_KILL_CREDIT_FLY_TO_THE_TEMPLE);
            }, 1s);
            if (_started)
                return;
            _started = true;
            _scheduler.Schedule(2s, [this](TaskContext) { StartWithThorim(); });
        }

        void OnUnitDeath(Unit* unit) override
        {
            switch (unit->GetEntry())
            {
                case NPC_PROTO_DRAKE_WAVE_1:
                case NPC_PROTO_DRAKE_WAVE_2:
                case NPC_RAGING_STORMRIDER:
                case NPC_FERVENT_STORMCALLER:
                    if (!_waveLeft || --_waveLeft)
                        return;
                    if (_wave == 1)
                        StartWave(2, 1s, 1s);
                    else
                        StartAscension();
                    break;
                default:
                    break;
            }
        }

        void SetData(uint32 type, uint32 /*data*/) override
        {
            switch (type)
            {
                case DATA_PRUSTAGA_OVERWHELMED:
                    StartOverwhelming();
                    break;
                case DATA_HATI_BOUND:
                    HatiBound();
                    break;
                case DATA_TITANSTRIKE_TAKEN:
                    TitanstrikeTaken();
                    break;
                case DATA_FLYING_HOME:
                    SendScenarioEvent(EVENT_FLYING_HOME);
                    Despawn(_huey);
                    if (Creature* grif = GetSpawn(SPAWN_GRIF))
                        grif->DespawnOrUnsummon();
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
        // LegionCore's timers up to the end of the fight
        void StartWithThorim()
        {
            HunterHears(CONVERSATION_THORIM);
            _scheduler.Schedule(30s, [this](TaskContext) { HunterHears(CONVERSATION_SHE_COMES); });
            _scheduler.Schedule(35s, [this](TaskContext) { SendScenarioEvent(EVENT_PREPARED); });
            _scheduler.Schedule(40s, [this](TaskContext) { StartWave(1, 0s, 5s); });
        }

        // Two drakes, a rider on each
        void StartWave(uint8 wave, Milliseconds first, Milliseconds second)
        {
            _wave = wave;
            _waveLeft = 4;
            uint32 const entry = wave == 1 ? NPC_PROTO_DRAKE_WAVE_1 : NPC_PROTO_DRAKE_WAVE_2;
            _scheduler.Schedule(first, [this, entry](TaskContext) { Summon(entry, DrakeSpawns[0]); });
            _scheduler.Schedule(second, [this, entry](TaskContext) { Summon(entry, DrakeSpawns[1]); });
        }

        void StartAscension()
        {
            SendScenarioEvent(EVENT_STORMRIDERS_DEFEATED);
            HunterHears(CONVERSATION_PRUSTAGA_COMES);
            _titanstrike = Summon(NPC_TITANSTRIKE, TitanstrikeSpawn);
            if (Creature* titanstrike = instance->GetCreature(_titanstrike))
                titanstrike->SetDisableGravity(true);
            _prustaga = Summon(NPC_PRUSTAGA, PrustagaSpawn);
            if (Creature* prustaga = instance->GetCreature(_prustaga))
                prustaga->CastSpell(prustaga, SPELL_TITANIC_ASCENSION);

            _scheduler.Schedule(13s, [this](TaskContext) { HunterHears(CONVERSATION_ASCENSION); });
            _scheduler.Schedule(26s, [this](TaskContext)
            {
                HunterHears(CONVERSATION_ASCENDED);
                Despawn(_titanstrike);
                Act(_prustaga, ACTION_ASCENDED);
            });
            _scheduler.Schedule(29s, TASK_GROUP_FIGHT, [this](TaskContext) { HunterHears(CONVERSATION_STAND_DOWN); });
            _scheduler.Schedule(44s, TASK_GROUP_FIGHT, [this](TaskContext) { HunterHears(CONVERSATION_FIGHT_1); });
            _scheduler.Schedule(57s, TASK_GROUP_FIGHT, [this](TaskContext) { HunterHears(CONVERSATION_FIGHT_2); });
            _scheduler.Schedule(77s, TASK_GROUP_FIGHT, [this](TaskContext) { HunterHears(CONVERSATION_FIGHT_3); });
        }

        void StartOverwhelming()
        {
            _scheduler.CancelGroup(TASK_GROUP_FIGHT);
            SendScenarioEvent(EVENT_PRUSTAGA_OVERWHELMED);
            HunterHears(CONVERSATION_OVERWHELMING);
            _scheduler.Schedule(5s, [this](TaskContext) { Act(_prustaga, ACTION_OVERWHELMED); });
            _scheduler.Schedule(10s, [this](TaskContext)
            {
                Act(_prustaga, ACTION_DIE);
                if (Creature* hati = GetSpawn(SPAWN_HATI))
                    hati->AI()->DoAction(ACTION_FALL);
                SendScenarioEvent(EVENT_HATI_FALLEN);
            });
            // Once the three have said their lines over Prustaga's end
            _scheduler.Schedule(20s, [this](TaskContext)
            {
                Summon(NPC_IMAGE_OF_MIMIRON, ImageOfMimironSpawn);
                HunterHears(CONVERSATION_BIND_HER_SPIRIT);
            });
            // "You must bind Hati's spirit to your own", the conversation's last line
            _scheduler.Schedule(64s, [this](TaskContext)
            {
                if (Creature* hati = GetSpawn(SPAWN_HATI))
                    hati->AI()->DoAction(ACTION_LET_BIND);
            });
        }

        void HatiBound()
        {
            SendScenarioEvent(EVENT_HATI_BOUND);
            Creature* hati = GetSpawn(SPAWN_HATI);
            if (!hati)
                return;
            hati->AI()->DoAction(ACTION_RISE);
            _titanstrike = Summon(NPC_TITANSTRIKE, TitanstrikeSpawn);
            if (Creature* titanstrike = instance->GetCreature(_titanstrike))
                titanstrike->SetDisableGravity(true);
            hati->SummonGameObject(GO_TITANSTRIKE, TitanstrikeObject, QuaternionData::fromEulerAnglesZYX(TitanstrikeObject.GetOrientation(), 0.0f, 0.0f), 0s);
        }

        void TitanstrikeTaken()
        {
            Despawn(_titanstrike);
            if (Player* hunter = FindHunter())
                hunter->CastSpell(hunter, SPELL_TITANSTRIKE_EVENT, true);
            HunterHears(CONVERSATION_FAREWELL);
            // "Oh, Huey!", 38.55 s into it
            _scheduler.Schedule(40s, [this](TaskContext) { _huey = Summon(NPC_HUEY, HueySpawn); });
        }

        // The core only passes a game event on to the scenario when a player is its source, and never for a player in GM mode
        Player* FindHunter() const
        {
            Player* gameMaster = nullptr;
            for (MapReference const& ref : instance->GetPlayers())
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
            if (Player* hunter = FindHunter())
                GameEvents::Trigger(gameEventId, hunter, nullptr);
        }

        void HunterHears(uint32 conversationId) const
        {
            if (Player* hunter = FindHunter())
                StartConversationFor(hunter, conversationId);
        }

        ObjectGuid Summon(uint32 entry, Position const& position) const
        {
            TempSummon* summon = instance->SummonCreature(entry, position);
            return summon ? summon->GetGUID() : ObjectGuid::Empty;
        }

        void Act(ObjectGuid const& guid, int32 action) const
        {
            if (Creature* creature = instance->GetCreature(guid))
                creature->AI()->DoAction(action);
        }

        void Despawn(ObjectGuid& guid) const
        {
            if (Creature* creature = instance->GetCreature(guid))
                creature->DespawnOrUnsummon();
            guid.Clear();
        }

        Creature* GetSpawn(ObjectGuid::LowType spawnId) const
        {
            auto itr = instance->GetCreatureBySpawnIdStore().find(spawnId);
            return itr != instance->GetCreatureBySpawnIdStore().end() ? itr->second : nullptr;
        }

        TaskScheduler _scheduler;
        bool _started = false;
        uint8 _wave = 0;
        uint8 _waveLeft = 0;
        ObjectGuid _prustaga;
        ObjectGuid _titanstrike;
        ObjectGuid _huey;
    };

    InstanceScript* GetInstanceScript(InstanceMap* map) const override
    {
        return new instance_temple_of_storms_InstanceMapScript(map);
    }
};

// 106714 Thorim, 106715 Grif Wildheart: they fight beside the hunter and do not fall
struct npc_temple_of_storms_ally : public ScriptedAI
{
    using ScriptedAI::ScriptedAI;

    void DamageTaken(Unit* /*attacker*/, uint32& damage, DamageEffectType /*damageType*/, SpellInfo const* /*spellInfo*/) override
    {
        if (damage >= me->GetHealth())
            damage = me->GetHealth() - 1;
    }

    void UpdateAI(uint32 diff) override
    {
        if (UpdateVictim() || me->HasReactState(REACT_PASSIVE))
            return;

        _checkTimer += diff;
        if (_checkTimer < 1000)
            return;

        _checkTimer = 0;
        Creature* nearest = nullptr;
        for (uint32 entry : { NPC_PROTO_DRAKE_WAVE_1, NPC_PROTO_DRAKE_WAVE_2, NPC_RAGING_STORMRIDER, NPC_FERVENT_STORMCALLER, NPC_PRUSTAGA })
            if (Creature* foe = me->FindNearestCreature(entry, 100.0f))
                if (me->IsValidAttackTarget(foe) && (!nearest || me->GetDistance(foe) < me->GetDistance(nearest)))
                    nearest = foe;
        if (nearest)
            AttackStart(nearest);
    }

private:
    uint32 _checkTimer = 0;
};

// 103154 - Hati
struct npc_hati_temple_of_storms : public npc_temple_of_storms_ally
{
    using npc_temple_of_storms_ally::npc_temple_of_storms_ally;

    void DoAction(int32 action) override
    {
        switch (action)
        {
            case ACTION_FALL:
                me->SetReactState(REACT_PASSIVE);
                me->CombatStop(true);
                me->GetMotionMaster()->Clear();
                me->StopMoving();
                me->SetUnitFlag(UnitFlags(UNIT_FLAG_IMMUNE_TO_PC | UNIT_FLAG_IMMUNE_TO_NPC));
                me->SetAIAnimKitId(ANIM_KIT_HATI_FALLEN);
                DoCastSelf(SPELL_OVERCHARGED, true);
                break;
            case ACTION_LET_BIND:
                me->SetNpcFlag(UNIT_NPC_FLAG_SPELLCLICK);
                break;
            case ACTION_RISE:
                me->RemoveNpcFlag(UNIT_NPC_FLAG_SPELLCLICK);
                me->RemoveAurasDueToSpell(SPELL_OVERCHARGED);
                me->SetAIAnimKitId(0);
                if (Player* hunter = me->SelectNearestPlayer(100.0f))
                    me->GetMotionMaster()->MoveFollow(hunter, PET_FOLLOW_DIST, float(M_PI) / 2.0f);
                break;
            default:
                break;
        }
    }
};

// 106724 - the Thunderous Proto-Drakes that circle the temple with their riders (how wide is estimated)
struct npc_thunderous_proto_drake_circling : public ScriptedAI
{
    using ScriptedAI::ScriptedAI;

    void JustAppeared() override
    {
        me->SetReactState(REACT_PASSIVE);
        me->SetDisableGravity(true);
        me->GetMotionMaster()->MoveCirclePath(me->GetPositionX(), me->GetPositionY(), me->GetPositionZ(), 14.0f, me->GetSpawnId() % 2, 12);
    }

    void UpdateAI(uint32 /*diff*/) override { }
};

// 106736, 106738 - Thunderous Proto-Drake: Lightning Breath first after 5-9 s, then every 9-13 s (LegionCore)
struct npc_thunderous_proto_drake : public ScriptedAI
{
    using ScriptedAI::ScriptedAI;

    void InitializeAI() override
    {
        me->SetDisableGravity(true);
        ScriptedAI::InitializeAI();
    }

    void JustAppeared() override
    {
        if (Player* player = me->SelectNearestPlayer(150.0f))
            AttackStart(player);
    }

    void Reset() override
    {
        _scheduler.CancelAll();
    }

    void JustEngagedWith(Unit* /*who*/) override
    {
        _scheduler.Schedule(5s, 9s, [this](TaskContext context)
        {
            DoCastVictim(SPELL_LIGHTNING_BREATH);
            context.Repeat(9s, 13s);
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

// 106735 Raging Stormrider, 106737 Fervent Stormcaller: they cast from the saddle, and fight on when the drake falls
struct npc_prustagas_stormrider : public ScriptedAI
{
    using ScriptedAI::ScriptedAI;

    void JustAppeared() override
    {
        if (Player* player = me->SelectNearestPlayer(150.0f))
            AttackStart(player);
    }

    void Reset() override
    {
        _scheduler.CancelAll();
    }

    void JustEngagedWith(Unit* /*who*/) override
    {
        bool const caller = me->GetEntry() == NPC_FERVENT_STORMCALLER;
        _scheduler.Schedule(2s, 5s, [this, caller](TaskContext context)
        {
            DoCastVictim(caller ? SPELL_CALL_LIGHTNING : SPELL_LIGHTNING_BLAST);
            if (caller)
                context.Repeat(4s, 6s);
            else
                context.Repeat(8s, 12s);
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

// 106730 - Prustaga: Lightning Whip first after 5-9 s, then every 9-13 s; Stormborn after 10-15 s, then every 15-20 s (LegionCore).
// Titanstrike's power ends her, not the hunter
struct npc_prustaga_temple_of_storms : public ScriptedAI
{
    using ScriptedAI::ScriptedAI;

    void InitializeAI() override
    {
        me->SetReactState(REACT_PASSIVE);
        ScriptedAI::InitializeAI();
    }

    void Reset() override
    {
        _scheduler.CancelAll();
    }

    void DoAction(int32 action) override
    {
        switch (action)
        {
            case ACTION_ASCENDED:
                me->InterruptNonMeleeSpells(false);
                DoCastSelf(SPELL_TITANIC_POWER, true);
                me->RemoveUnitFlag(UnitFlags(UNIT_FLAG_IMMUNE_TO_PC | UNIT_FLAG_IMMUNE_TO_NPC));
                me->SetReactState(REACT_AGGRESSIVE);
                if (Player* player = me->SelectNearestPlayer(150.0f))
                    AttackStart(player);
                break;
            case ACTION_OVERWHELMED:
                DoCastSelf(SPELL_CAMERA_SHAKE, true);
                DoCastSelf(SPELL_OVERWHELMING_POWER, true);
                break;
            case ACTION_DIE:
                DoCastSelf(SPELL_OVERWHELMING_POWER_SCREEN, true);
                me->KillSelf();
                break;
            default:
                break;
        }
    }

    void JustEngagedWith(Unit* /*who*/) override
    {
        _scheduler.Schedule(5s, 9s, [this](TaskContext context)
        {
            DoCastVictim(SPELL_LIGHTNING_WHIP);
            context.Repeat(9s, 13s);
        });
        _scheduler.Schedule(10s, 15s, [this](TaskContext context)
        {
            DoCastSelf(SPELL_STORMBORN);
            context.Repeat(15s, 20s);
        });
    }

    void DamageTaken(Unit* attacker, uint32& damage, DamageEffectType /*damageType*/, SpellInfo const* /*spellInfo*/) override
    {
        if (attacker == me)
            return;
        if (_overwhelmed)
        {
            damage = 0;
            return;
        }
        if (!me->HealthBelowPctDamaged(1, damage))
            return;

        _overwhelmed = true;
        uint64 const left = me->CountPctFromMaxHealth(1);
        damage = me->GetHealth() > left ? me->GetHealth() - left : 0;
        _scheduler.CancelAll();
        me->InterruptNonMeleeSpells(true);
        me->SetReactState(REACT_PASSIVE);
        me->SetUnitFlag(UnitFlags(UNIT_FLAG_IMMUNE_TO_PC | UNIT_FLAG_IMMUNE_TO_NPC | UNIT_FLAG_NON_ATTACKABLE));
        me->AttackStop();
        me->GetMotionMaster()->Clear();
        me->StopMoving();
        if (InstanceScript* instance = me->GetInstanceScript())
            instance->SetData(DATA_PRUSTAGA_OVERWHELMED, 1);
    }

    void EnterEvadeMode(EvadeReason why) override
    {
        if (!_overwhelmed)
            ScriptedAI::EnterEvadeMode(why);
    }

    void UpdateAI(uint32 diff) override
    {
        if (_overwhelmed || !UpdateVictim())
            return;

        _scheduler.Update(diff);
    }

private:
    TaskScheduler _scheduler;
    bool _overwhelmed = false;
};

// 6938 - a circle of Stormborn: lightning falls somewhere in it once a second (estimated)
struct at_prustaga_stormborn : AreaTriggerAI
{
    using AreaTriggerAI::AreaTriggerAI;

    void OnUpdate(uint32 diff) override
    {
        _timer += diff;
        if (_timer < 1000)
            return;

        _timer = 0;
        if (Unit* caster = at->GetCaster())
            if (caster->IsAlive())
                caster->CastSpell(at->GetPosition(), SPELL_STORMBORN_DAMAGE, true);
    }

private:
    uint32 _timer = 0;
};

// 249812 - Titanstrike
struct go_titanstrike : public GameObjectAI
{
    using GameObjectAI::GameObjectAI;

    bool OnGossipHello(Player* player) override
    {
        if (_taken)
            return true;
        if (!player->HasItemCount(ITEM_TITANSTRIKE, 1, true) && !player->AddItem(ITEM_TITANSTRIKE, 1))
            return true;

        _taken = true;
        player->CastSpell(player, SPELL_TITANSTRIKE, true);
        if (InstanceScript* instance = me->GetInstanceScript())
            instance->SetData(DATA_TITANSTRIKE_TAKEN, 1);
        me->DespawnOrUnsummon();
        return true;
    }

private:
    bool _taken = false;
};

// 212010 - Titanstrike. SPELL_EFFECT_FORCE_EQUIP_ITEM does nothing in the core
class spell_hunter_wield_titanstrike : public SpellScript
{
    // Once the cast that opened the object is over: nothing is equipped while a spell is being cast
    void HandleEquip()
    {
        Player* player = GetCaster()->ToPlayer();
        if (!player)
            return;

        player->m_Events.AddEventAtOffset([player]()
        {
            Item* item = player->GetItemByEntry(ITEM_TITANSTRIKE);
            if (item && !item->IsEquipped())
                player->SwapItem(item->GetPos(), (INVENTORY_SLOT_BAG_0 << 8) | EQUIPMENT_SLOT_MAINHAND);
        }, 100ms);
    }

    void Register() override
    {
        AfterCast += SpellCastFn(spell_hunter_wield_titanstrike::HandleEquip);
    }
};

// 211967 - Bind Spirit: channelled to its end, Hati's spirit is bound
class spell_hunter_bind_spirit : public AuraScript
{
    void HandleRemove(AuraEffect const* /*aurEff*/, AuraEffectHandleModes /*mode*/)
    {
        if (GetTargetApplication()->GetRemoveMode() != AURA_REMOVE_BY_EXPIRE)
            return;
        if (InstanceScript* instance = GetTarget()->GetInstanceScript())
            instance->SetData(DATA_HATI_BOUND, 1);
    }

    void Register() override
    {
        AfterEffectRemove += AuraEffectRemoveFn(spell_hunter_bind_spirit::HandleRemove, EFFECT_0, SPELL_AURA_DUMMY, AURA_EFFECT_HANDLE_REAL);
    }
};
}

void AddSC_instance_temple_of_storms()
{
    using namespace Titanstrike::Temple;
    new instance_temple_of_storms();
    RegisterCreatureAI(npc_temple_of_storms_ally);
    RegisterCreatureAI(npc_hati_temple_of_storms);
    RegisterCreatureAI(npc_thunderous_proto_drake_circling);
    RegisterCreatureAI(npc_thunderous_proto_drake);
    RegisterCreatureAI(npc_prustagas_stormrider);
    RegisterCreatureAI(npc_prustaga_temple_of_storms);
    RegisterAreaTriggerAI(at_prustaga_stormborn);
    RegisterGameObjectAI(go_titanstrike);
    RegisterSpellScript(spell_hunter_wield_titanstrike);
    RegisterSpellScript(spell_hunter_bind_spirit);
}
