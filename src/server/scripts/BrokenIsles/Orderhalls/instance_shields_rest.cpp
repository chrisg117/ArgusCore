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
 * Map 1495, Shield's Rest: the warrior's Legacy of the Icebreaker (39191), scenario 909.
 *
 * The places Hruthnir stops at, his and Pillik's spells and timers follow LegionCore 7.3.5 (github.com/dufernst/LegionCore-7.3.5,
 * commit 9222216e, src/server/scripts/Scenario/Artifacts/Warrior/EarthWarder/EarthWarder.cpp and its world database, GPL 2.0).
 * 2026-12-15: written anew as an instance script that sends the scenario's steps itself, with the client's lines in the order of
 * their sound kits. The hunter (1068) and the paladin (1082) share the map; only the warrior's scenario is built.
 */

#include "Creature.h"
#include "GameEventSender.h"
#include "GameObject.h"
#include "InstanceScenario.h"
#include "InstanceScript.h"
#include "Map.h"
#include "MotionMaster.h"
#include "ObjectAccessor.h"
#include "Player.h"
#include "ScriptMgr.h"
#include "ScriptedCreature.h"
#include "TaskScheduler.h"

#define DataHeader "ShieldsRest"

namespace ShieldsRest
{
enum Data
{
    DATA_PILLIK_ENGAGED                 = 1,
    DATA_LEGION_FORCE_DIED              = 2,

    STEP_THE_SEALED_TOMB                = 1856,
    STEP_THE_DISTURBANCE                = 1828,
    STEP_CRYPT_CRAWL                    = 1829,

    EVENT_FOUND_MAGNARS_TOMB            = 46288,
    EVENT_DEFEATED_PILLIK               = 46289,

    WORLD_SAFE_LOC_SHIELDS_REST_ISLAND  = 5124,

    NPC_HRUTHNIR                        = 96468,
    NPC_RATTLING_DEAD                   = 96571,
    NPC_PILLIK                          = 94714,
    NPC_LESSER_IMP                      = 94713,
    GO_TOMBS_DOOR                       = 243522,

    SPELL_WARRIOR_SKYJUMPED             = 247860, // 187803's 30 s stun, the leap from Skyhold: over once the player has landed
};

// Spawn ids of 2026_12_15_00_world.sql
enum Spawns : ObjectGuid::LowType
{
    SPAWN_HRUTHNIR      = 12206159,
    SPAWN_PILLIK        = 12206142,
    SPAWN_IMP_FIRST     = 12206134,
    SPAWN_IMP_LAST      = 12206141,
    SPAWN_TOMBS_DOOR    = 12206100,
};

// Hruthnir's way from the landing to Pillik. The first stop is LegionCore's; the others stand by the Rattling Dead on the way down
// (estimated, LegionCore's path 9859004 is not in its dump)
Position const FirstDeadPosition    = { 4864.44f, -33.53f, 48.68f };
Position const SecondDeadPosition   = { 4873.0f, 30.0f, 28.0f };
Position const ThirdDeadPosition    = { 4872.0f, 78.0f, 18.5f };
Position const PillikPosition       = { 4835.0f, 110.0f, -3.5f };
Position const TombsDoorPosition    = { 4809.14f, 164.68f, -11.20f };
Position const PillikSpawnPosition  = { 4807.08f, 142.04f, -9.11f };

class instance_shields_rest : public InstanceMapScript
{
public:
    instance_shields_rest() : InstanceMapScript("instance_shields_rest", 1495) { }

    struct instance_shields_rest_InstanceMapScript : public InstanceScript
    {
        instance_shields_rest_InstanceMapScript(InstanceMap* map) : InstanceScript(map)
        {
            SetHeaders(DataHeader);
            SetEntranceLocation(WORLD_SAFE_LOC_SHIELDS_REST_ISLAND);
        }

        void OnPlayerEnter(Player* player) override
        {
            player->RemoveAurasDueToSpell(SPELL_WARRIOR_SKYJUMPED);
        }

        // The dead around Pillik lie still until Hruthnir comes; then they fall (LegionCore). They must not be pulled with him
        void OnCreatureCreate(Creature* creature) override
        {
            InstanceScript::OnCreatureCreate(creature);
            if (creature->GetEntry() == NPC_RATTLING_DEAD && !_tombFound && creature->GetHomePosition().GetExactDist2d(PillikSpawnPosition) < 40.0f)
            {
                creature->SetReactState(REACT_PASSIVE);
                creature->SetImmuneToAll(true);
            }
        }

        void SetData(uint32 type, uint32 /*data*/) override
        {
            switch (type)
            {
                case DATA_PILLIK_ENGAGED:
                    if (_tombFound)
                        return;
                    _tombFound = true;
                    SendScenarioEvent(EVENT_FOUND_MAGNARS_TOMB);
                    break;
                case DATA_LEGION_FORCE_DIED:
                    if (_pillikDefeated || !LegionForcesDefeated())
                        return;
                    if (!_tombFound) // Pillik was pulled before Hruthnir got there: the steps in order
                    {
                        _tombFound = true;
                        SendScenarioEvent(EVENT_FOUND_MAGNARS_TOMB);
                    }
                    _pillikDefeated = true;
                    SendScenarioEvent(EVENT_DEFEATED_PILLIK);
                    if (Creature* hruthnir = GetSpawn(SPAWN_HRUTHNIR))
                        if (hruthnir->IsAIEnabled())
                            hruthnir->AI()->DoAction(DATA_LEGION_FORCE_DIED);
                    break;
                default:
                    break;
            }
        }

        uint32 GetData(uint32 type) const override
        {
            switch (type)
            {
                case DATA_PILLIK_ENGAGED:
                    return _tombFound ? 1 : 0;
                case DATA_LEGION_FORCE_DIED:
                    return _pillikDefeated ? 1 : 0;
                default:
                    return 0;
            }
        }

        void OpenTombsDoor()
        {
            auto itr = instance->GetGameObjectBySpawnIdStore().find(SPAWN_TOMBS_DOOR);
            if (itr != instance->GetGameObjectBySpawnIdStore().end())
                itr->second->SetGoState(GO_STATE_ACTIVE);
        }

    private:
        // The core only passes a game event on to the scenario when a player is its source, and never for a player in GM mode
        Player* FindScenarioPlayer() const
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
            if (Player* player = FindScenarioPlayer())
                GameEvents::Trigger(gameEventId, player, nullptr);
        }

        Creature* GetSpawn(ObjectGuid::LowType spawnId) const
        {
            auto itr = instance->GetCreatureBySpawnIdStore().find(spawnId);
            return itr != instance->GetCreatureBySpawnIdStore().end() ? itr->second : nullptr;
        }

        // Pillik and his imps. A corpse that has decayed is gone from the store: only a living one counts against the step
        bool LegionForcesDefeated() const
        {
            for (ObjectGuid::LowType spawnId = SPAWN_IMP_FIRST; spawnId <= SPAWN_IMP_LAST; ++spawnId)
                if (Creature* imp = GetSpawn(spawnId))
                    if (imp->IsAlive())
                        return false;
            Creature* pillik = GetSpawn(SPAWN_PILLIK);
            return !pillik || !pillik->IsAlive();
        }

        bool _tombFound = false;
        bool _pillikDefeated = false;
    };

    InstanceScript* GetInstanceScript(InstanceMap* map) const override
    {
        return new instance_shields_rest_InstanceMapScript(map);
    }
};

// 96468 - Hruthnir. Leads the way down to the tomb, fights what stands on it and cannot die
struct npc_hruthnir_tomb : public ScriptedAI
{
    npc_hruthnir_tomb(Creature* creature) : ScriptedAI(creature) { }

    enum Stage
    {
        STAGE_WAITING,          // at the landing, until the warrior comes near
        STAGE_TO_FIRST_DEAD,
        STAGE_FIRST_DEAD,       // the first Rattling Dead rise
        STAGE_TO_SECOND_DEAD,
        STAGE_TO_THIRD_DEAD,
        STAGE_TO_PILLIK,
        STAGE_PILLIK,           // until the Legion forces are dead
        STAGE_TO_TOMBS_DOOR,
        STAGE_AT_TOMBS_DOOR
    };

    enum Lines
    {
        SAY_LANDING             = 0,
        SAY_TOMB_NOT_FAR        = 1,
        SAY_THE_DEAD_ARE_RISING = 2,
        SAY_RESTLESS            = 3,
        SAY_ONWARD              = 4,
        SAY_DEAD_EVERYWHERE     = 5,
        SAY_BURIED_HERE         = 6,
        SAY_DESECRATORS         = 7,
        SAY_A_GOOD_FIGHT        = 8
    };

    enum Spells
    {
        SPELL_TAUNTED           = 193571,
        SPELL_HEROIC_STRIKE     = 57846,
        SPELL_MORTAL_STRIKE     = 32736,
        SPELL_DEMORALIZING_SHOUT = 13730,
        SPELL_HAMSTRING         = 9080
    };

    void InitializeAI() override
    {
        me->setActive(true); // he walks ahead of the warrior, and the scenario waits on him
        me->SetReactState(REACT_DEFENSIVE);
        ScriptedAI::InitializeAI();
    }

    void Reset() override
    {
        _combat.CancelAll();
    }

    // He is the scenario's guide: wounded, never killed
    void DamageTaken(Unit* /*attacker*/, uint32& damage, DamageEffectType /*damageType*/, SpellInfo const* /*spellInfo*/) override
    {
        if (damage >= me->GetHealth())
            damage = me->GetHealth() - 1;
    }

    // A fight on the way ends where it began, not back at his last stop
    void JustEngagedWith(Unit* /*who*/) override
    {
        _moving = false;
        me->SetHomePosition(me->GetPosition());
        _combat.Schedule(6s, [this](TaskContext context) { DoCastVictim(SPELL_HEROIC_STRIKE); context.Repeat(6s); });
        _combat.Schedule(18s, [this](TaskContext context) { DoCastVictim(SPELL_MORTAL_STRIKE); context.Repeat(18s); });
        _combat.Schedule(20s, [this](TaskContext context) { DoCastSelf(SPELL_DEMORALIZING_SHOUT); context.Repeat(20s); });
        _combat.Schedule(24s, [this](TaskContext context) { DoCastVictim(SPELL_HAMSTRING); context.Repeat(24s); });
    }

    // After a fight, on his way again
    void JustReachedHome() override
    {
        ScriptedAI::JustReachedHome();
        _moving = false;
        _combat.CancelAll();
    }

    void MovementInform(uint32 type, uint32 id) override
    {
        if (type != POINT_MOTION_TYPE)
            return;

        _moving = false;
        me->SetHomePosition(me->GetPosition());
        switch (id)
        {
            case STAGE_TO_FIRST_DEAD:
                _stage = STAGE_FIRST_DEAD;
                DoCastSelf(SPELL_TAUNTED);
                Talk(SAY_THE_DEAD_ARE_RISING);
                AttackNearestDead();
                break;
            case STAGE_TO_SECOND_DEAD:
                Talk(SAY_DEAD_EVERYWHERE);
                _stage = STAGE_TO_THIRD_DEAD;
                AttackNearestDead();
                break;
            case STAGE_TO_THIRD_DEAD:
                Talk(SAY_BURIED_HERE);
                _stage = STAGE_TO_PILLIK;
                AttackNearestDead();
                break;
            case STAGE_TO_PILLIK:
                _stage = STAGE_PILLIK;
                FacePillik();
                break;
            case STAGE_TO_TOMBS_DOOR:
                _stage = STAGE_AT_TOMBS_DOOR;
                if (InstanceScript* instance = me->GetInstanceScript())
                    static_cast<instance_shields_rest::instance_shields_rest_InstanceMapScript*>(instance)->OpenTombsDoor();
                break;
            default:
                break;
        }
    }

    void DoAction(int32 action) override
    {
        if (action != DATA_LEGION_FORCE_DIED || _stage >= STAGE_TO_TOMBS_DOOR)
            return;

        _stage = STAGE_TO_TOMBS_DOOR;
        _pausing = true;
        _scheduler.Schedule(3s, [this](TaskContext /*context*/)
        {
            _pausing = false;
            Talk(SAY_A_GOOD_FIGHT);
        });
    }

    void UpdateAI(uint32 diff) override
    {
        _scheduler.Update(diff);
        _checkTimer += diff;
        if (_checkTimer >= 1000)
        {
            _checkTimer = 0;
            CheckProgress();
        }

        if (!UpdateVictim())
            return;

        _combat.Update(diff);
    }

private:
    void CheckProgress()
    {
        if (me->IsInCombat() || me->IsInEvadeMode() || _moving || _pausing)
            return;

        switch (_stage)
        {
            case STAGE_WAITING:
                if (!me->SelectNearestPlayer(20.0f))
                    return;
                Talk(SAY_LANDING);
                _pausing = true;
                _scheduler.Schedule(5s, [this](TaskContext /*context*/)
                {
                    _pausing = false;
                    Talk(SAY_TOMB_NOT_FAR);
                    MoveTo(STAGE_TO_FIRST_DEAD, FirstDeadPosition);
                });
                break;
            case STAGE_TO_FIRST_DEAD:
            case STAGE_TO_SECOND_DEAD:
            case STAGE_TO_THIRD_DEAD:
            case STAGE_TO_PILLIK:
                if (!WarriorNearby())
                    return;
                MoveTo(_stage, _stage == STAGE_TO_FIRST_DEAD ? FirstDeadPosition : _stage == STAGE_TO_SECOND_DEAD ? SecondDeadPosition
                    : _stage == STAGE_TO_THIRD_DEAD ? ThirdDeadPosition : PillikPosition);
                break;
            case STAGE_FIRST_DEAD:
                if (AttackNearestDead())
                    return;
                _stage = STAGE_TO_SECOND_DEAD;
                Talk(SAY_RESTLESS);
                _pausing = true;
                _scheduler.Schedule(5s, [this](TaskContext /*context*/)
                {
                    _pausing = false;
                    Talk(SAY_ONWARD);
                });
                break;
            case STAGE_PILLIK:
                if (Creature* pillik = me->FindNearestCreature(NPC_PILLIK, 60.0f))
                    if (pillik->IsAlive())
                        AttackStart(pillik);
                break;
            case STAGE_TO_TOMBS_DOOR:
                if (!WarriorNearby())
                    return;
                MoveTo(STAGE_TO_TOMBS_DOOR, TombsDoorPosition);
                break;
            default:
                break;
        }
    }

    void MoveTo(uint32 stage, Position const& position)
    {
        _stage = Stage(stage);
        _moving = true;
        me->GetMotionMaster()->MovePoint(stage, position);
    }

    // He waits for the warrior who has fallen behind, or died
    bool WarriorNearby() const
    {
        Player* player = me->SelectNearestPlayer(50.0f);
        return player && player->IsAlive();
    }

    bool AttackNearestDead()
    {
        Creature* dead = me->FindNearestCreature(NPC_RATTLING_DEAD, 30.0f);
        if (!dead)
            return false;
        AttackStart(dead);
        return true;
    }

    // Pillik's Rattling Dead fall when the demons turn on the intruders (LegionCore); the step is over when the demons are dead
    void FacePillik()
    {
        std::list<Creature*> dead;
        me->GetCreatureListWithEntryInGrid(dead, NPC_RATTLING_DEAD, 70.0f);
        for (Creature* corpse : dead)
            if (corpse->IsAlive() && !corpse->IsInCombat() && corpse->GetHomePosition().GetExactDist2d(PillikSpawnPosition) < 40.0f)
                corpse->KillSelf();

        Talk(SAY_DESECRATORS);
        InstanceScript* instance = me->GetInstanceScript();
        if (instance)
            instance->SetData(DATA_PILLIK_ENGAGED, 1);

        Creature* pillik = me->FindNearestCreature(NPC_PILLIK, 60.0f);
        if (!pillik || !pillik->IsAlive())
        {
            if (instance) // already dealt with
                instance->SetData(DATA_LEGION_FORCE_DIED, 1);
            return;
        }
        if (pillik->IsAIEnabled())
            pillik->AI()->DoAction(DATA_PILLIK_ENGAGED);
        AttackStart(pillik);
    }

    TaskScheduler _scheduler;
    TaskScheduler _combat;
    Stage _stage = STAGE_WAITING;
    uint32 _checkTimer = 0;
    bool _moving = false;
    bool _pausing = false; // a line before he goes on
};

// 94714 - Pillik, Legion Scoutleader. Fire bolts and short teleports, a joke for each (LegionCore's timers)
struct npc_pillik : public ScriptedAI
{
    npc_pillik(Creature* creature) : ScriptedAI(creature) { }

    enum
    {
        SAY_COME_TO_ME      = 0,
        SAY_FIRST_JOKE      = 1,
        SAY_LAST_JOKE       = 4,
        SPELL_FEL_FIREBOLT  = 191434,
        SPELL_RETREAT       = 191441
    };

    void Reset() override
    {
        _scheduler.CancelAll();
    }

    void DoAction(int32 action) override
    {
        if (action != DATA_PILLIK_ENGAGED || _called)
            return;

        _called = true;
        Talk(SAY_COME_TO_ME);
        std::list<Creature*> imps;
        me->GetCreatureListWithEntryInGrid(imps, NPC_LESSER_IMP, 60.0f);
        for (Creature* imp : imps)
            if (imp->IsAlive() && imp->IsAIEnabled())
                if (Unit* target = me->SelectNearestPlayer(80.0f))
                    imp->AI()->AttackStart(target);
    }

    void JustEngagedWith(Unit* /*who*/) override
    {
        if (InstanceScript* instance = me->GetInstanceScript())
            instance->SetData(DATA_PILLIK_ENGAGED, 1);
        _scheduler.Schedule(3s, [this](TaskContext context)
        {
            if (Unit* target = SelectTarget(SelectTargetMethod::Random, 0, 60.0f, true))
                DoCast(target, SPELL_FEL_FIREBOLT);
            context.Repeat(3s);
        });
        _scheduler.Schedule(15s, 16s, [this](TaskContext context)
        {
            DoCastSelf(SPELL_RETREAT);
            context.Repeat(15s, 16s);
        });
        for (uint8 line = SAY_FIRST_JOKE; line <= SAY_LAST_JOKE; ++line)
        {
            Seconds const at[] = { 5s, 12s, 18s, 24s };
            _scheduler.Schedule(at[line - SAY_FIRST_JOKE], [this, line](TaskContext /*context*/) { Talk(line); });
        }
    }

    void JustDied(Unit* /*killer*/) override
    {
        if (InstanceScript* instance = me->GetInstanceScript())
            instance->SetData(DATA_LEGION_FORCE_DIED, 1);
    }

    void UpdateAI(uint32 diff) override
    {
        if (!UpdateVictim())
            return;

        _scheduler.Update(diff);
    }

private:
    TaskScheduler _scheduler;
    bool _called = false;
};

// 94713 - Lesser Imp: the step waits on them too
struct npc_shields_rest_lesser_imp : public ScriptedAI
{
    npc_shields_rest_lesser_imp(Creature* creature) : ScriptedAI(creature) { }

    void JustDied(Unit* /*killer*/) override
    {
        if (InstanceScript* instance = me->GetInstanceScript())
            instance->SetData(DATA_LEGION_FORCE_DIED, 1);
    }
};
}

void AddSC_instance_shields_rest()
{
    using namespace ShieldsRest;
    new instance_shields_rest();
    RegisterCreatureAI(npc_hruthnir_tomb);
    RegisterCreatureAI(npc_pillik);
    RegisterCreatureAI(npc_shields_rest_lesser_imp);
}
