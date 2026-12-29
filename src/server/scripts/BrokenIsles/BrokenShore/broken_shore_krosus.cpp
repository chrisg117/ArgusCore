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
#include "Containers.h"
#include "InstanceScript.h"
#include "Map.h"
#include "MotionMaster.h"
#include "ObjectAccessor.h"
#include "PassiveAI.h"
#include "Random.h"
#include "ScriptedCreature.h"
#include "TaskScheduler.h"
#include "broken_shore.h"
#include <vector>

// How much of his health he has left when he leaves the Alliance for the Horde, comes back, and leaves again
static constexpr int32 KrosusToTheHordeHealth = 75;
static constexpr int32 KrosusToTheAllianceHealth = 50;
static constexpr int32 KrosusToTheHordeAgainHealth = 25;

// Where he fights the Alliance and the Horde, before the ledge of each, the place in the pool he goes from one to
// the other by, and how fast. All of it is from a retail sniff (12.1.7.71586).
Position const KrosusAlliancePosition = { 1494.57f, 1780.34f, 36.87f, 1.48f };
Position const KrosusHordePosition    = { 1449.76f, 1745.96f, 34.11f, 3.29f };
Position const KrosusMiddlePosition   = { 1485.25f, 1745.67f, 33.89f, 0.0f };
static constexpr float KrosusSpeed = 14.0f;

static constexpr float KrosusArriveDistance = 3.0f;
static constexpr uint32 KrosusMoveCheckInterval = 1 * IN_MILLISECONDS;

// How much of his health the Horde takes from him, and how often. In the sniff a quarter of it took the Horde 16
// seconds the first time and 10 the second.
static constexpr int32 KrosusHordeDamage = 2;
static constexpr uint32 KrosusHordeDamageInterval = 1 * IN_MILLISECONDS;

// How far from him the Horde's leaders are looked for, and how often they strike
static constexpr float KrosusHordeLeaderDistance = 100.0f;
static constexpr uint32 KrosusHordeStrikeInterval = 2 * IN_MILLISECONDS;

// How long after he dies he starts to sink, and how long he has for it
static constexpr Milliseconds KrosusSubmergeDelay = 3600ms;
static constexpr Milliseconds KrosusCorpseTime = 11s;

// How far from him the Fel Lava is looked for
static constexpr float KrosusFelLavaDistance = 200.0f;

// What the Fel Lava sends at the Alliance's ledge each time Krosus goes to the Horde: from when he leaves, how
// long until the first of each kind, how far apart they are and how many. The times are from the same sniff.
struct FelLavaDemons
{
    uint32 SpellId;
    Milliseconds Delay;
    Milliseconds Interval;
    uint32 Count;
};

static constexpr FelLavaDemons FelLavaWave[] =
{
    { SPELL_SUMMON_FIRE_DOGS,        8400ms, 1000ms, 10 },
    { SPELL_SUMMON_FIRE_ELEMENTALS, 14200ms, 2000ms,  4 },
    { SPELL_SUMMON_FIRE_LORD,       17100ms, 2400ms,  2 }
};

enum KrosusEvents
{
    EVENT_ABILITY                       = 1
};

// What he casts, and how long after he starts on it he starts on the next. In two retail sniffs (12.1.7.71586) the first
// came 4 seconds after he got to the Alliance's ledge from the pool, and 2.4 seconds after he got to a ledge later on.
// Which one it was, and which came next, was never the same.
struct KrosusAbility
{
    uint32 SpellId;
    Milliseconds NextMin;
    Milliseconds NextMax;
};

static constexpr KrosusAbility KrosusAbilities[] =
{
    { SPELL_KROSUS_SLAM,         5s,  7500ms },
    { SPELL_KROSUS_FEL_BEAM,     5s,  7s     },
    { SPELL_KROSUS_FEL_STORM,   10s, 11s     },
    { SPELL_ORB_OF_DESTRUCTION,  6s,  6500ms }
};

static constexpr Milliseconds KrosusFirstAbilityDelay = 4s;
static constexpr Milliseconds KrosusAbilityDelay = 2400ms;

enum KrosusPoints
{
    POINT_LEDGE                         = 1
};

enum KrosusPhases
{
    PHASE_WAITING,
    PHASE_ALLIANCE,
    PHASE_HORDE,
    PHASE_ALLIANCE_AGAIN,
    PHASE_HORDE_AGAIN,
    PHASE_DYING
};

// 90544 - Krosus
// "Krosus". The instance script has him rise from the pool and sends him at the Alliance's ledge. With 75% of his
// health left he goes to the Horde's ledge across the pool, with 50% he comes back to the Alliance's, and with 25%
// he goes to the Horde again, which finishes him off; players can hit him from afar while he is with the Horde. He
// sinks into the pool as he dies. What he casts and when is from two retail sniffs (12.1.7.71586), in which he was
// never at a ledge for more than about 20 seconds: how he goes on after that is a guess.
// Each time he goes to the Horde the Fel Lava in the pool sends demons at the Alliance's ledge.
// The Horde's leaders are not fought by anything: what they take from him is taken by this script.
struct npc_broken_shore_krosus : public ScriptedAI
{
    npc_broken_shore_krosus(Creature* creature) : ScriptedAI(creature), _phase(PHASE_WAITING), _moving(false), _onTheWay(false),
        _reachedFloor(false), _moveCheckTimer(0), _hordeDamageTimer(0), _hordeStrikeTimer(0), _lastAbility(0) { }

    // A creature that fights swims where there is water, and the pool is that: he would swim from ledge to
    // ledge instead of running as he does when he first comes
    void JustAppeared() override
    {
        me->SetUnitFlag(UNIT_FLAG_CANT_SWIM);
    }

    void DoAction(int32 action) override
    {
        if (action != ACTION_KROSUS_ADVANCE || _phase != PHASE_WAITING)
            return;

        _phase = PHASE_ALLIANCE;
        MoveTo(KrosusAlliancePosition, false);
    }

    // He does not give up, wherever those he fights are
    void EnterEvadeMode(EvadeReason why) override
    {
        if (_phase == PHASE_WAITING)
            ScriptedAI::EnterEvadeMode(why);
    }

    void DamageTaken(Unit* attacker, uint32& damage, DamageEffectType /*damageType*/, SpellInfo const* /*spellInfo = nullptr*/) override
    {
        if (_phase == PHASE_WAITING || _phase == PHASE_DYING || _reachedFloor)
        {
            damage = 0;
            return;
        }

        uint64 floor = std::max<uint64>(me->CountPctFromMaxHealth(FloorHealth()), 1);
        if (me->GetHealth() > floor + damage)
            return;

        // He goes no lower than where he leaves, and does not die before he has sunk into the pool
        damage = me->GetHealth() > floor ? uint32(me->GetHealth() - floor) : 0;
        _reachedFloor = true;
        if (attacker)
            _killer = attacker->GetGUID();
    }

    void UpdateAI(uint32 diff) override
    {
        if (_reachedFloor)
        {
            _reachedFloor = false;
            LeaveOrDie();
            if (!me->IsAlive())
                return;
        }

        if (_moving)
        {
            UpdateMove(diff);
            return;
        }

        switch (_phase)
        {
            case PHASE_ALLIANCE:
            case PHASE_ALLIANCE_AGAIN:
                break;
            case PHASE_HORDE:
            case PHASE_HORDE_AGAIN:
                UpdateHorde(diff);
                if (me->IsAlive())
                    UpdateEvents(diff);
                return;
            default:
                return;
        }

        if (UpdateVictim())
            UpdateEvents(diff);
    }

private:
    void UpdateEvents(uint32 diff)
    {
        _events.Update(diff);

        if (me->HasUnitState(UNIT_STATE_CASTING))
            return;

        while (uint32 eventId = _events.ExecuteEvent())
        {
            switch (eventId)
            {
                case EVENT_ABILITY:
                    _events.Repeat(UseAbility());
                    break;
                default:
                    break;
            }

            if (me->HasUnitState(UNIT_STATE_CASTING))
                return;
        }
    }

    // Casts something, but nothing other than the Slam twice in a row. Returns when to cast the next.
    Milliseconds UseAbility()
    {
        std::vector<KrosusAbility const*> abilities;
        for (KrosusAbility const& ability : KrosusAbilities)
        {
            // He throws no orbs before he has been with the Horde
            if (ability.SpellId == SPELL_ORB_OF_DESTRUCTION && _phase == PHASE_ALLIANCE)
                continue;

            if (ability.SpellId != _lastAbility || ability.SpellId == SPELL_KROSUS_SLAM)
                abilities.push_back(&ability);
        }

        KrosusAbility const* ability = Trinity::Containers::SelectRandomContainerElement(abilities);
        _lastAbility = ability->SpellId;

        // Some of them share a cooldown that is longer than the time between them on retail
        CastSpellExtraArgs const args(TRIGGERED_IGNORE_SPELL_AND_CATEGORY_CD);
        switch (ability->SpellId)
        {
            case SPELL_KROSUS_FEL_BEAM:
                DoCastVictim(ability->SpellId, args);
                break;
            case SPELL_ORB_OF_DESTRUCTION:
            {
                Unit* target = SelectTarget(SelectTargetMethod::Random, 0, 150.0f, true);
                if (!target)
                    target = me->GetVictim();
                if (target)
                    me->CastSpell(target->GetPosition(), ability->SpellId, args);
                break;
            }
            default:
                DoCastSelf(ability->SpellId, args);
                break;
        }

        return randtime(ability->NextMin, ability->NextMax);
    }

    int32 FloorHealth() const
    {
        switch (_phase)
        {
            case PHASE_ALLIANCE:
                return KrosusToTheHordeHealth;
            case PHASE_HORDE:
                return KrosusToTheAllianceHealth;
            case PHASE_ALLIANCE_AGAIN:
                return KrosusToTheHordeAgainHealth;
            default:
                return 0;
        }
    }

    void LeaderTalk(uint32 creatureDataType, uint8 textGroup)
    {
        if (InstanceScript* instance = me->GetInstanceScript())
            if (Creature* leader = instance->GetCreature(creatureDataType))
                if (leader->IsAlive())
                    leader->AI()->Talk(textGroup);
    }

    void StartConversation(uint32 conversationId)
    {
        if (InstanceScript* instance = me->GetInstanceScript())
            instance->SetData(DATA_START_CONVERSATION, conversationId);
    }

    void FelLavaAction(int32 action)
    {
        if (Creature* felLava = me->FindNearestCreature(NPC_FEL_LAVA, KrosusFelLavaDistance))
            felLava->AI()->DoAction(action);
    }

    // He is rooted where he fights (creature_static_flags_override), which is lifted while he goes
    void MoveTo(Position const& destination, bool throughTheMiddle)
    {
        _destination = throughTheMiddle ? KrosusMiddlePosition : destination;
        _finalDestination = destination;
        _onTheWay = throughTheMiddle;
        _moving = true;
        _moveCheckTimer = KrosusMoveCheckInterval;
        _events.Reset();

        me->InterruptNonMeleeSpells(false);
        me->AttackStop();
        me->SetReactState(REACT_PASSIVE);
        me->SetSessile(false);
        me->SetWalk(false);
        me->GetMotionMaster()->MovePoint(POINT_LEDGE, _destination, false, {}, KrosusSpeed);
    }

    void UpdateMove(uint32 diff)
    {
        if (_moveCheckTimer > diff)
        {
            _moveCheckTimer -= diff;
            return;
        }

        _moveCheckTimer = KrosusMoveCheckInterval;
        if (me->GetExactDist2d(_destination) <= KrosusArriveDistance)
        {
            if (_onTheWay)
            {
                _onTheWay = false;
                _destination = _finalDestination;
                me->GetMotionMaster()->MovePoint(POINT_LEDGE, _destination, false, {}, KrosusSpeed);
                return;
            }

            _moving = false;
            me->SetSessile(true);
            me->SetHomePosition(_destination);
            me->SetFacingTo(_destination.GetOrientation());
            Arrive();
        }
        else if (me->GetMotionMaster()->GetCurrentMovementGeneratorType() != POINT_MOTION_TYPE)
            me->GetMotionMaster()->MovePoint(POINT_LEDGE, _destination, false, {}, KrosusSpeed);
    }

    void Arrive()
    {
        switch (_phase)
        {
            case PHASE_ALLIANCE:
            case PHASE_ALLIANCE_AGAIN:
                me->SetImmuneToAll(false);
                me->SetReactState(REACT_AGGRESSIVE);
                DoZoneInCombat();
                if (_phase == PHASE_ALLIANCE)
                {
                    LeaderTalk(DATA_KING_VARIAN_WRYNN, SAY_VARIAN_BRACE_YOURSELVES);
                    _events.ScheduleEvent(EVENT_ABILITY, KrosusFirstAbilityDelay);
                }
                else
                    _events.ScheduleEvent(EVENT_ABILITY, KrosusAbilityDelay);
                break;
            case PHASE_HORDE:
            case PHASE_HORDE_AGAIN:
                _hordeDamageTimer = KrosusHordeDamageInterval;
                _hordeStrikeTimer = 0;
                _events.ScheduleEvent(EVENT_ABILITY, KrosusAbilityDelay);
                break;
            default:
                break;
        }
    }

    // With the Horde he loses health without anything hitting him, while its leaders make as if they did
    void UpdateHorde(uint32 diff)
    {
        if (_hordeStrikeTimer > diff)
            _hordeStrikeTimer -= diff;
        else
        {
            _hordeStrikeTimer = KrosusHordeStrikeInterval;
            for (uint32 entry : { NPC_LADY_SYLVANAS_WINDRUNNER, NPC_THRALL, NPC_BAINE_BLOODHOOF, NPC_VOLJIN })
            {
                Creature* leader = me->FindNearestCreature(entry, KrosusHordeLeaderDistance);
                if (!leader)
                    continue;

                leader->SetFacingToObject(me);
                leader->HandleEmoteCommand(entry == NPC_LADY_SYLVANAS_WINDRUNNER ? EMOTE_ONESHOT_ATTACK_BOW : EMOTE_ONESHOT_ATTACK1H);
            }
        }

        if (_hordeDamageTimer > diff)
        {
            _hordeDamageTimer -= diff;
            return;
        }

        _hordeDamageTimer = KrosusHordeDamageInterval;

        uint64 floor = std::max<uint64>(me->CountPctFromMaxHealth(FloorHealth()), 1);
        uint64 damage = me->CountPctFromMaxHealth(KrosusHordeDamage);
        if (me->GetHealth() > floor + damage)
        {
            me->SetHealth(me->GetHealth() - damage);
            return;
        }

        me->SetHealth(floor);
        LeaveOrDie();
    }

    void LeaveOrDie()
    {
        switch (_phase)
        {
            case PHASE_ALLIANCE:
            case PHASE_ALLIANCE_AGAIN:
                StartConversation(_phase == PHASE_ALLIANCE ? CONVERSATION_KROSUS_TO_THE_HORDE : CONVERSATION_KROSUS_TO_THE_HORDE_2);
                FelLavaAction(ACTION_FEL_LAVA_SEND_DEMONS);
                _phase = _phase == PHASE_ALLIANCE ? PHASE_HORDE : PHASE_HORDE_AGAIN;

                // The Alliance's forces do not follow him into the pool; players can still hit him
                me->Unit::SetImmuneToNPC(true, false);
                MoveTo(KrosusHordePosition, true);
                break;
            case PHASE_HORDE:
                StartConversation(CONVERSATION_KROSUS_TO_THE_ALLIANCE);
                _phase = PHASE_ALLIANCE_AGAIN;
                MoveTo(KrosusAlliancePosition, true);
                break;
            case PHASE_HORDE_AGAIN:
            {
                _phase = PHASE_DYING;
                _events.Reset();
                FelLavaAction(ACTION_FEL_LAVA_END);
                me->InterruptNonMeleeSpells(false);

                Unit* killer = ObjectAccessor::GetUnit(*me, _killer);
                Unit::Kill(killer ? killer : me, me);
                me->m_Events.AddEventAtOffset([me = me]()
                {
                    me->CastSpell(me, SPELL_KROSUS_SUBMERGE, true);
                }, KrosusSubmergeDelay);
                me->DespawnOrUnsummon(KrosusCorpseTime);
                break;
            }
            default:
                break;
        }
    }

    EventMap _events;
    KrosusPhases _phase;
    Position _destination;
    Position _finalDestination;
    ObjectGuid _killer;
    bool _moving;
    bool _onTheWay;
    bool _reachedFloor;
    uint32 _moveCheckTimer;
    uint32 _hordeDamageTimer;
    uint32 _hordeStrikeTimer;
    uint32 _lastAbility;
};

// 113129 - Fel Lava
// In the pool. Sends demons at the Alliance's ledge each time Krosus goes to the Horde, until he is dead.
struct npc_broken_shore_fel_lava : public NullCreatureAI
{
    npc_broken_shore_fel_lava(Creature* creature) : NullCreatureAI(creature), _summons(creature), _krosusIsDead(false) { }

    void DoAction(int32 action) override
    {
        _scheduler.CancelAll();
        if (action == ACTION_FEL_LAVA_END)
        {
            _krosusIsDead = true;
            _summons.DespawnAll();
            return;
        }

        for (FelLavaDemons const& demons : FelLavaWave)
        {
            _scheduler.Schedule(demons.Delay, [this, &demons](TaskContext context)
            {
                me->CastSpell(nullptr, demons.SpellId, true);
                if (context.GetRepeatCounter() + 1 < demons.Count)
                    context.Repeat(demons.Interval);
            });
        }
    }

    void JustSummoned(Creature* summon) override
    {
        // One that was still in the air when he died
        if (_krosusIsDead)
        {
            summon->DespawnOrUnsummon(1ms);
            return;
        }

        _summons.Summon(summon);
        summon->SetCorpseDelay(uint32((10s).count()), true);
        summon->AI()->DoZoneInCombat();
    }

    void SummonedCreatureDespawn(Creature* summon) override
    {
        _summons.Despawn(summon);
    }

    void UpdateAI(uint32 diff) override
    {
        _scheduler.Update(diff);
    }

private:
    TaskScheduler _scheduler;
    SummonList _summons;
    bool _krosusIsDead;
};

void AddSC_broken_shore_krosus()
{
    RegisterBrokenShoreCreatureAI(npc_broken_shore_krosus);
    RegisterBrokenShoreCreatureAI(npc_broken_shore_fel_lava);
}
