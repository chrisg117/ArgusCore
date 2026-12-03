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

#include "Containers.h"
#include "InstanceScript.h"
#include "Map.h"
#include "MotionMaster.h"
#include "MoveSplineInit.h"
#include "ObjectAccessor.h"
#include "Player.h"
#include "ScriptedCreature.h"
#include "ScriptMgr.h"
#include "SpellAuraEffects.h"
#include "SpellAuras.h"
#include "SpellScript.h"
#include "TemporarySummon.h"
#include "emerald_nightmare.h"
#include <array>

enum DragonsSpells
{
    // Every dragon
    SPELL_CORRUPTED_BREATH          = 203028,
    SPELL_TAIL_LASH                 = 204122,
    SPELL_MARK_OF_YSONDRE           = 203102,
    SPELL_MARK_OF_EMERISS           = 203125,
    SPELL_MARK_OF_LETHON            = 203124,
    SPELL_MARK_OF_TAERAR            = 203121,
    SPELL_SLUMBERING_NIGHTMARE      = 203110,
    SPELL_AERIAL                    = 204720,

    // Ysondre
    SPELL_NIGHTMARE_BLAST_PICK      = 203147,
    SPELL_NIGHTMARE_BLAST           = 203153,
    SPELL_NIGHTMARE_BLOOM_DAMAGE    = 203690,
    SPELL_NIGHTMARE_BLOOM_HORROR    = 203667,
    SPELL_UNRELENTING               = 221419,
    SPELL_CALL_DEFILED_SPIRIT_PICK  = 207573,
    SPELL_CALL_DEFILED_SPIRIT       = 203766,
    SPELL_DEFILED_SPIRIT            = 203768,
    SPELL_DEFILED_VINES             = 203770,
    SPELL_DEFILED_ERUPTION          = 203771,

    // Emeriss
    SPELL_VOLATILE_INFECTION        = 203787,
    SPELL_ESSENCE_OF_CORRUPTION     = 205298,
    SPELL_CORRUPTION                = 205300,

    // Lethon
    SPELL_SIPHON_SPIRIT             = 203888,
    SPELL_SIPHON_SPIRIT_SUMMON      = 203837,
    SPELL_DARK_OFFERING             = 203897,
    SPELL_GLOOM_PICK                = 205329,
    SPELL_GLOOM_MISSILE             = 205866,

    // Taerar
    SPELL_SHADES_OF_TAERAR          = 204100,
    SPELL_SHADE_CORRUPTED_BREATH    = 204767,
    SPELL_SEEPING_FOG_PICK          = 205331,
    SPELL_SEEPING_FOG_MISSILE       = 205332, // lands 2-5 yd from the target, summons 103697 (205334)
    SPELL_SEEPING_FOG_CLOUD         = 205337, // on the cloud: area trigger 6108 and its visual
    SPELL_SEEPING_FOG_SLEEP         = 205341,
    SPELL_SEEPING_FOG_IMMUNE        = 205342,
};

enum DragonsTalks
{
    // Ysondre
    TALK_AGGRO                      = 0,
    TALK_DEFILED_SPIRIT             = 1,
    TALK_KILL                       = 2,
    TALK_WIPE                       = 3,
    TALK_DEATH                      = 4,

    // Cohorts
    TALK_COHORT_ARRIVE              = 0,
    TALK_COHORT_ABILITY             = 1, // Lethon's Siphon Spirit, Taerar's Shades
};

enum DragonsEvents
{
    EVENT_BREATH                    = 1,
    EVENT_MARK,
    EVENT_TAIL_LASH,
    EVENT_ENERGY,
    EVENT_ZONE_PULSE,
    EVENT_NIGHTMARE_BLAST,
    EVENT_DEFILED_SPIRIT,
    EVENT_VOLATILE_INFECTION,
    EVENT_ESSENCE,
    EVENT_SIPHON_SPIRIT,
    EVENT_GLOOM,
    EVENT_SHADES,
    EVENT_SEEPING_FOG,
};

enum DragonsMisc
{
    ACTION_LAND                     = 1,
    ACTION_TAKE_OFF                 = 2,

    POINT_LANDING                   = 1,
    POINT_HOVER                     = 2,

    DATA_GROUNDED                   = 1,
};

namespace
{
    // The three cohorts, in roster index order.
    constexpr std::array<uint32, 3> CohortEntries = { BOSS_EMERISS, BOSS_LETHON, BOSS_TAERAR };
    constexpr std::array<uint32, 3> CohortDataIds = { DATA_DRAGON_EMERISS, DATA_DRAGON_LETHON, DATA_DRAGON_TAERAR };

    // Each cohort's portal (where it waits hidden, 10 yd over the user's .gps reading of
    // the portal, 2026-12-02; its DB spawn) and where it lands: calibrate, for now 25 yd
    // from the portal towards Ysondre's spot, floor z from the navmesh. Which cohort takes
    // which portal is a calibrate choice too (the fourth, Duskwood, only has the visual).
    // It hovers HoverHeight above its portal while in the air.
    struct CohortSpots { Position portal; Position landing; };
    std::array<CohortSpots, 3> const CohortRoom =
    {{
        { Position(557.36f, -12755.63f, 18.98f), Position(563.9f, -12779.8f, 8.0f) },  // Emeriss, Ashenvale
        { Position(700.47f, -12791.12f, 18.54f), Position(677.7f, -12801.5f, 8.9f) },  // Lethon, Feralas
        { Position(574.26f, -12925.40f, 19.64f), Position(576.6f, -12900.5f, 8.7f) },  // Taerar, Hinterlands
    }};

    constexpr float HoverHeight = 20.0f;        // calibrate item 7
    constexpr float FlightSpeed = 10.0f;        // yd/s, calibrate item 7
    constexpr uint32 MarkStun = 10;
    constexpr float TailLashRange = 25.0f;
    constexpr float TailLashArc = float(M_PI) * 50.0f / 180.0f;
    constexpr float BloomRadius = 5.0f;
    constexpr float FogRadius = 4.0f;           // calibrate item 5
    constexpr float FogSpeed = 1.0f;            // yd/s, calibrate item 5
    constexpr float SpiritShadeSpeed = 1.5f;    // yd/s, calibrate item 4
    constexpr uint32 DragonMaxEnergy = 100;

    // Health thresholds of the two swaps (journal).
    constexpr std::array<uint32, 2> SwapPct = { 70, 40 };

    int32 CohortIndex(uint32 entry)
    {
        for (size_t i = 0; i < CohortEntries.size(); ++i)
            if (CohortEntries[i] == entry)
                return int32(i);
        return -1;
    }

    uint32 MarkOf(uint32 entry)
    {
        switch (entry)
        {
            case BOSS_EMERISS: return SPELL_MARK_OF_EMERISS;
            case BOSS_LETHON:  return SPELL_MARK_OF_LETHON;
            case BOSS_TAERAR:  return SPELL_MARK_OF_TAERAR;
            default:           return SPELL_MARK_OF_YSONDRE;
        }
    }

    // A real (not triggered) cast: DBM keys on most of these, and only a real cast of a
    // spell without a visual sends SMSG_SPELL_GO. False while busy or when the cast is
    // refused (category 1152's shared 5 s cooldown): the caller retries shortly.
    bool TryCast(Creature* me, WorldObject* target, uint32 spellId)
    {
        if (me->HasUnitState(UNIT_STATE_CASTING))
            return false;
        return me->CastSpell(target, spellId, false) == SPELL_CAST_OK;
    }

    // A player taking part in the fight: alive, not a GM, inside the room.
    bool IsDragonsTarget(Creature* dragon, WorldObject* target)
    {
        Player* player = target ? target->ToPlayer() : nullptr;
        if (!player || !player->IsAlive() || player->IsGameMaster())
            return false;
        return !dragon->IsAIEnabled() || dragon->AI()->IsInBoundary(player);
    }

    Creature* GetYsondre(WorldObject* obj)
    {
        InstanceScript* instance = obj->GetInstanceScript();
        return instance ? instance->GetCreature(DATA_DRAGONS_OF_NIGHTMARE) : nullptr;
    }

    // Adds made by a cohort, a bloom or a player (Spirit Shade) go on Ysondre's summon
    // list, so her evade and death clear them.
    void RegisterAdd(Creature* add)
    {
        if (Creature* ysondre = GetYsondre(add))
            if (ysondre->IsAIEnabled())
                ysondre->AI()->JustSummoned(add);
    }
}

// Breath, marks, Tail Lash and the energy bar: shared by Ysondre and the cohorts.
class DragonCommon
{
public:
    explicit DragonCommon(Creature* me) : _me(me) { }

    // Breathes where its victim stands and does not turn during the 2 s cast.
    bool Breath()
    {
        Unit* victim = _me->GetVictim();
        if (!victim || _me->HasUnitState(UNIT_STATE_CASTING))
            return false;
        _me->SetFacingToObject(victim);
        if (_me->CastSpell(_me, SPELL_CORRUPTED_BREATH, false) != SPELL_CAST_OK)
            return false;
        _me->SetUnitFlag2(UNIT_FLAG2_CANNOT_TURN);
        return true;
    }

    void Mark()
    {
        _me->CastSpell(_me, MarkOf(_me->GetEntry()), true);
    }

    // Swept when a player stands behind within 25 yd; the spell's 15 s GCD is the rate.
    bool TailLash()
    {
        if (_me->HasUnitState(UNIT_STATE_CASTING))
            return false;
        for (MapReference const& ref : _me->GetMap()->GetPlayers())
        {
            Player* player = ref.GetSource();
            if (!IsDragonsTarget(_me, player) || _me->GetExactDist2d(player) > TailLashRange + _me->GetCombatReach())
                continue;
            if (_me->isInBack(player, TailLashArc))
                return _me->CastSpell(_me, SPELL_TAIL_LASH, false) == SPELL_CAST_OK;
        }
        return false;
    }

    // Cosmetic: the bar reads full when the dragon's main ability comes.
    void RestartEnergy(Milliseconds untilMain)
    {
        _energy = 0.0f;
        _energyPerSecond = float(DragonMaxEnergy) * 1000.0f / float(std::max<int64>(untilMain.count(), 1000));
        _me->SetPower(POWER_ENERGY, 0);
    }

    void TickEnergy()
    {
        _energy = std::min(_energy + _energyPerSecond, float(DragonMaxEnergy));
        _me->SetPower(POWER_ENERGY, int32(_energy));
    }

    // The breath's no-turn hold ends with the cast.
    void Update()
    {
        if (_me->HasUnitFlag2(UNIT_FLAG2_CANNOT_TURN) && !_me->HasUnitState(UNIT_STATE_CASTING))
            _me->RemoveUnitFlag2(UNIT_FLAG2_CANNOT_TURN);
    }

private:
    Creature* _me;
    float _energy = 0.0f;
    float _energyPerSecond = 0.0f;
};

// 102679 - Ysondre
// The encounter's controller: the roster, the shared health pool, the swaps at 70% and
// 40%, the frames, every add, the reset. Timers follow Deadly Boss Mods 7.3.31
// (DBM-EmeraldNightmare/NightmareDragons.lua), Normal.
struct boss_ysondre_nightmare : public BossAI
{
    boss_ysondre_nightmare(Creature* creature) : BossAI(creature, DATA_DRAGONS_OF_NIGHTMARE), _common(creature) { }

    void JustAppeared() override
    {
        me->SetMaxPower(POWER_ENERGY, DragonMaxEnergy); // power is set to 0 in Creature::UpdateMaxPower
        me->SetPower(POWER_ENERGY, 0);
        // Two of the three cohorts, kept in the instance data until the raid resets.
        instance->SetData(DATA_DRAGON_ROSTER, DragonsRoster::Roll);
    }

    // slot 0 lands at the pull and again at 40%, slot 1 at 70%.
    Creature* Cohort(uint32 slot) const
    {
        int32 index = DragonsRoster::Cohort(instance->GetData(DATA_DRAGON_ROSTER), slot);
        return index >= 0 ? instance->GetCreature(CohortDataIds[index]) : nullptr;
    }

    std::array<Creature*, 3> Pool() const
    {
        return { me, Cohort(0), Cohort(1) };
    }

    void JustEngagedWith(Unit* who) override
    {
        BossAI::JustEngagedWith(who);
        DoZoneInCombat();
        instance->SendEncounterUnit(ENCOUNTER_FRAME_ENGAGE, me, 1);
        Talk(TALK_AGGRO);

        _swapsWanted = 0;
        _swapsDone = 0;
        _killPending = false;
        _killYellReady = true;

        events.ScheduleEvent(EVENT_BREATH, 15500ms);
        events.ScheduleEvent(EVENT_MARK, 1s);
        events.ScheduleEvent(EVENT_TAIL_LASH, 1s);
        events.ScheduleEvent(EVENT_DEFILED_SPIRIT, 30s);
        events.ScheduleEvent(EVENT_NIGHTMARE_BLAST, 40s);
        events.ScheduleEvent(EVENT_ENERGY, 1s);
        events.ScheduleEvent(EVENT_ZONE_PULSE, 5s);
        _common.RestartEnergy(30s);

        if (Creature* first = Cohort(0))
            first->AI()->DoAction(ACTION_LAND);
    }

    // Called from every dragon's DamageTaken: the struck dragon takes the hit through
    // the core, the others are set to the same health. A killing blow on a cohort is
    // moved to Ysondre (next update) so the encounter ends once, on her.
    void PoolDamage(Creature* struck, Unit* attacker, uint32& damage)
    {
        if (!me->IsEngaged() || !damage)
            return;

        if (damage >= struck->GetHealth())
        {
            if (struck == me)
                return; // she dies through the core; JustDied takes the cohorts with her

            damage = 0;
            _killPending = true;
            _killer = attacker ? attacker->GetGUID() : ObjectGuid::Empty;
            return;
        }

        SyncHealth(struck, struck->GetHealth() - damage);
    }

    void PoolHeal(Creature* healed, uint32 heal)
    {
        if (!me->IsEngaged() || !heal)
            return;
        SyncHealth(healed, std::min<uint64>(healed->GetHealth() + heal, healed->GetMaxHealth()));
    }

    void SyncHealth(Creature* source, uint64 health)
    {
        for (Creature* dragon : Pool())
            if (dragon && dragon != source && dragon->IsAlive())
                dragon->SetHealth(std::max<uint64>(health, 1));

        // 70% and 40%: the swaps run in UpdateAI, in order, even when one hit crosses both.
        uint64 maxHealth = std::max<uint64>(source->GetMaxHealth(), 1);
        while (_swapsWanted < SwapPct.size() && health * 100 < maxHealth * SwapPct[_swapsWanted])
            ++_swapsWanted;
    }

    void DamageTaken(Unit* attacker, uint32& damage, DamageEffectType /*damageType*/, SpellInfo const* /*spellInfo = nullptr*/) override
    {
        PoolDamage(me, attacker, damage);
    }

    void HealReceived(Unit* /*healer*/, uint32& heal) override
    {
        PoolHeal(me, heal);
    }

    void ProcessSwaps()
    {
        while (_swapsDone < _swapsWanted)
        {
            ++_swapsDone;
            // First swap: slot 0 up, slot 1 down. Second: the reverse.
            Creature* up = Cohort(_swapsDone % 2 ? 0 : 1);
            Creature* down = Cohort(_swapsDone % 2 ? 1 : 0);
            if (up && up->IsAlive())
                up->AI()->DoAction(ACTION_TAKE_OFF);
            if (down && down->IsAlive())
                down->AI()->DoAction(ACTION_LAND);
        }
    }

    void KilledUnit(Unit* victim) override
    {
        if (!victim->IsPlayer() || !_killYellReady)
            return;

        Talk(TALK_KILL);
        _killYellReady = false;
        scheduler.Schedule(5s, [this](TaskContext) { _killYellReady = true; });
    }

    void JustSummoned(Creature* summon) override
    {
        // Not BossAI::JustSummoned: blooms and spirits must not join the fight.
        summons.Summon(summon);
    }

    void OnSpellCast(SpellInfo const* spell) override
    {
        if (spell->Id == SPELL_CALL_DEFILED_SPIRIT_PICK)
            _common.RestartEnergy(33200ms);
    }

    void CleanUp()
    {
        instance->SendEncounterUnit(ENCOUNTER_FRAME_DISENGAGE, me);
        for (uint32 slot : { 0u, 1u })
            if (Creature* cohort = Cohort(slot))
                instance->SendEncounterUnit(ENCOUNTER_FRAME_DISENGAGE, cohort);
        summons.DespawnAll();
        for (uint32 spellId : { SPELL_MARK_OF_YSONDRE, SPELL_MARK_OF_EMERISS, SPELL_MARK_OF_LETHON, SPELL_MARK_OF_TAERAR,
            SPELL_SLUMBERING_NIGHTMARE, SPELL_DEFILED_VINES, SPELL_VOLATILE_INFECTION, SPELL_SEEPING_FOG_SLEEP, SPELL_SEEPING_FOG_IMMUNE })
            instance->DoRemoveAurasDueToSpellOnPlayers(spellId);
    }

    void EnterEvadeMode(EvadeReason /*why*/) override
    {
        if (_evading)
            return;
        _evading = true;

        Talk(TALK_WIPE);
        CleanUp();
        // The cohorts go back to their portals, hidden, through a respawn; the roster is kept.
        for (uint32 slot : { 0u, 1u })
            if (Creature* cohort = Cohort(slot))
                cohort->DespawnOrUnsummon(0s, 30s);
        _EnterEvadeMode();
        me->SetPower(POWER_ENERGY, 0);
        _DespawnAtEvade();
        _evading = false;
    }

    void JustDied(Unit* /*killer*/) override
    {
        Talk(TALK_DEATH);
        for (uint32 slot : { 0u, 1u })
            if (Creature* cohort = Cohort(slot))
                if (cohort->IsAlive())
                    Unit::Kill(me, cohort);
        CleanUp();
        _JustDied();
    }

    void UpdateAI(uint32 diff) override
    {
        if (_killPending)
        {
            _killPending = false;
            Unit* killer = ObjectAccessor::GetUnit(*me, _killer);
            Unit::Kill(killer ? killer : me, me);
            return;
        }

        if (!UpdateVictim())
            return;

        ProcessSwaps();
        _common.Update();
        scheduler.Update(diff);
        events.Update(diff);

        while (uint32 eventId = events.ExecuteEvent())
        {
            switch (eventId)
            {
                case EVENT_BREATH:
                    events.Repeat(_common.Breath() ? 27s : 200ms);
                    break;
                case EVENT_MARK:
                    _common.Mark();
                    events.Repeat(10s);
                    break;
                case EVENT_TAIL_LASH:
                    events.Repeat(_common.TailLash() ? 15s : 1s);
                    break;
                case EVENT_NIGHTMARE_BLAST:
                    events.Repeat(TryCast(me, me, SPELL_NIGHTMARE_BLAST_PICK) ? 15s : 200ms);
                    break;
                case EVENT_DEFILED_SPIRIT:
                    if (TryCast(me, me, SPELL_CALL_DEFILED_SPIRIT_PICK))
                    {
                        Talk(TALK_DEFILED_SPIRIT);
                        events.Repeat(33200ms);
                    }
                    else
                        events.Repeat(200ms);
                    break;
                case EVENT_ENERGY:
                    _common.TickEnergy();
                    events.Repeat(1s);
                    break;
                case EVENT_ZONE_PULSE:
                    // Players who left her threat list mid-fight (a battle res, a late
                    // arrival) join it again, as on retail.
                    DoZoneInCombat();
                    events.Repeat(5s);
                    break;
                default:
                    break;
            }
        }
    }

private:
    DragonCommon _common;
    uint32 _swapsWanted = 0;
    uint32 _swapsDone = 0;
    bool _killPending = false;
    bool _killYellReady = true;
    bool _evading = false;
    ObjectGuid _killer;
};

namespace
{
    boss_ysondre_nightmare* GetYsondreAI(WorldObject* obj)
    {
        Creature* ysondre = GetYsondre(obj);
        return ysondre && ysondre->IsAIEnabled() ? CAST_AI(boss_ysondre_nightmare, ysondre->AI()) : nullptr;
    }
}

// 102683 - Emeriss, 102682 - Lethon, 102681 - Taerar
// The first lander of the roster stands at its landing spot with Ysondre before the pull
// (retail kill videos); pulling either pulls both. The others wait hidden at their portals
// until Ysondre sends ACTION_LAND; they fly in, fight on the ground with their own
// abilities, and fly up to hover over their portal on ACTION_TAKE_OFF.
// On Normal the dragon in the air does nothing.
struct npc_nightmare_dragon : public ScriptedAI
{
    npc_nightmare_dragon(Creature* creature) : ScriptedAI(creature), _common(creature), _instance(creature->GetInstanceScript())
    {
        if (_instance)
            SetBoundary(_instance->GetBossBoundary(DATA_DRAGONS_OF_NIGHTMARE));
    }

    enum class State { Hidden, Standby, Landing, Grounded, Rising, Hovering };

    CohortSpots const& Spots() const
    {
        int32 index = CohortIndex(me->GetEntry());
        return CohortRoom[index >= 0 ? index : 0];
    }

    void JustAppeared() override
    {
        me->SetMaxPower(POWER_ENERGY, DragonMaxEnergy);
        me->SetPower(POWER_ENERGY, 0);
        // Out of combat (hidden, waiting) the core would regenerate it away from the pool.
        me->SetRegenerateHealth(false);
        _landings = 0;

        int32 first = -1;
        if (_instance)
        {
            _instance->SetData(DATA_DRAGON_ROSTER, DragonsRoster::Roll);
            first = DragonsRoster::Cohort(_instance->GetData(DATA_DRAGON_ROSTER), 0);
        }

        if (first >= 0 && first == CohortIndex(me->GetEntry()) && _instance->GetBossState(DATA_DRAGONS_OF_NIGHTMARE) != DONE)
            Standby();
        else
            Hide();
    }

    // The first lander waits on the ground at its landing spot, facing Ysondre's spot.
    void Standby()
    {
        _state = State::Standby;
        events.Reset();
        me->SetVisible(true);
        me->SetDisableGravity(false);
        me->SetCanFly(false);
        SetUnreachable(false);

        Position spot = Spots().landing;
        if (Creature* ysondre = GetYsondre(me))
            spot.SetOrientation(spot.GetAbsoluteAngle(ysondre->GetHomePosition()));
        me->SetHomePosition(spot);
        me->NearTeleportTo(spot);
    }

    // Pulled before Ysondre: she joins, and her pull lands this cohort (ACTION_LAND).
    void JustEngagedWith(Unit* /*who*/) override
    {
        if (_state != State::Standby)
            return;
        if (Creature* ysondre = GetYsondre(me))
            if (ysondre->IsAlive() && !ysondre->IsEngaged())
                DoZoneInCombat(ysondre);
    }

    void Hide()
    {
        _state = State::Hidden;
        events.Reset();
        me->SetVisible(false);
        SetUnreachable(true);
        me->SetCanFly(true);
        me->SetDisableGravity(true);
    }

    // Not attackable, not selectable, no melee: hidden, flying in, flying up, hovering.
    void SetUnreachable(bool apply)
    {
        if (apply)
        {
            me->AttackStop();
            me->SetReactState(REACT_PASSIVE);
            me->SetUnitFlag(UnitFlags(UNIT_FLAG_NON_ATTACKABLE | UNIT_FLAG_UNINTERACTIBLE));
            me->SetImmuneToPC(true, true);
        }
        else
        {
            me->RemoveUnitFlag(UnitFlags(UNIT_FLAG_NON_ATTACKABLE | UNIT_FLAG_UNINTERACTIBLE));
            me->SetImmuneToPC(false);
            me->SetReactState(REACT_AGGRESSIVE);
        }
    }

    void FlyTo(Position const& dest, uint32 pointId)
    {
        me->GetMotionMaster()->Clear();
        Position const from = me->GetPosition();
        float const velocity = FlightSpeed;
        std::function<void(Movement::MoveSplineInit&)> initializer = [from, dest, velocity](Movement::MoveSplineInit& init)
        {
            Movement::PointsArray points;
            points.emplace_back(from.GetPositionX(), from.GetPositionY(), from.GetPositionZ());
            points.emplace_back(dest.GetPositionX(), dest.GetPositionY(), dest.GetPositionZ());
            init.MovebyPath(points);
            init.SetFly();
            init.SetVelocity(velocity);
        };
        me->GetMotionMaster()->LaunchMoveSpline(std::move(initializer), pointId, MOTION_PRIORITY_NORMAL, POINT_MOTION_TYPE);

        // A flight that never reports its arrival still ends.
        uint32 const ms = uint32(from.GetExactDist(dest) / velocity * 1000.0f) + 3000;
        _scheduler.CancelGroup(1);
        _scheduler.Schedule(Milliseconds(ms), 1, [this, pointId](TaskContext) { Arrived(pointId); });
    }

    void DoAction(int32 action) override
    {
        if (!me->IsAlive())
            return;

        switch (action)
        {
            case ACTION_LAND:
                if (_state == State::Landing || _state == State::Grounded)
                    break;
                if (_state == State::Standby)
                {
                    Land(); // already on the ground: the pull
                    break;
                }
                _state = State::Landing;
                me->SetVisible(true);
                me->SetCanFly(true);
                me->SetDisableGravity(true);
                FlyTo(Spots().landing, POINT_LANDING);
                break;
            case ACTION_TAKE_OFF:
                if (_state != State::Landing && _state != State::Grounded)
                    break;
                TakeOff();
                break;
            default:
                break;
        }
    }

    uint32 GetData(uint32 type) const override
    {
        return type == DATA_GROUNDED && _state == State::Grounded ? 1 : 0;
    }

    void MovementInform(uint32 type, uint32 id) override
    {
        if (type == POINT_MOTION_TYPE && (id == POINT_LANDING || id == POINT_HOVER))
            Arrived(id);
    }

    void Arrived(uint32 pointId)
    {
        _scheduler.CancelGroup(1);
        if (pointId == POINT_LANDING && _state == State::Landing)
            Land();
        else if (pointId == POINT_HOVER && _state == State::Rising)
            _state = State::Hovering;
    }

    void Land()
    {
        _state = State::Grounded;
        // It lands with the pool's health, whatever happened while it was away.
        if (Creature* ysondre = GetYsondre(me))
            if (ysondre->IsAlive())
                me->SetHealth(ysondre->GetHealth());
        me->RemoveAurasDueToSpell(SPELL_AERIAL);
        me->SetDisableGravity(false);
        me->SetCanFly(false);
        SetUnreachable(false);
        DoZoneInCombat();
        if (_instance)
            _instance->SendEncounterUnit(ENCOUNTER_FRAME_ENGAGE, me, 2);
        if (!_landings)
            Talk(TALK_COHORT_ARRIVE);

        // DBM restarts a cohort's timers when it is framed (landing values).
        events.Reset();
        events.ScheduleEvent(EVENT_MARK, 1s);
        events.ScheduleEvent(EVENT_TAIL_LASH, 1s);
        events.ScheduleEvent(EVENT_ENERGY, 1s);
        events.ScheduleEvent(EVENT_ZONE_PULSE, 5s);
        switch (me->GetEntry())
        {
            case BOSS_EMERISS:
                events.ScheduleEvent(EVENT_BREATH, _landings ? 17s : 15500ms);
                events.ScheduleEvent(EVENT_VOLATILE_INFECTION, 19500ms);
                events.ScheduleEvent(EVENT_ESSENCE, 29500ms);
                _common.RestartEnergy(19500ms);
                break;
            case BOSS_LETHON:
                events.ScheduleEvent(EVENT_BREATH, 13s);
                events.ScheduleEvent(EVENT_SIPHON_SPIRIT, 20500ms);
                events.ScheduleEvent(EVENT_GLOOM, 3s);
                _common.RestartEnergy(20500ms);
                break;
            case BOSS_TAERAR:
                events.ScheduleEvent(EVENT_BREATH, 17s);
                events.ScheduleEvent(EVENT_SHADES, 19500ms);
                events.ScheduleEvent(EVENT_SEEPING_FOG, 25s);
                _common.RestartEnergy(19500ms);
                break;
            default:
                break;
        }
        ++_landings;
    }

    void TakeOff()
    {
        _state = State::Rising;
        events.Reset();
        me->InterruptNonMeleeSpells(false);
        SetUnreachable(true);
        // A real cast: DBM stops the dragon's timers on 204720's UNIT_SPELLCAST_SUCCEEDED.
        me->CastSpell(me, SPELL_AERIAL, false);
        if (_instance)
            _instance->SendEncounterUnit(ENCOUNTER_FRAME_DISENGAGE, me);
        me->SetPower(POWER_ENERGY, 0);
        me->SetCanFly(true);
        me->SetDisableGravity(true);
        Position hover = Spots().portal;
        hover.m_positionZ += HoverHeight;
        FlyTo(hover, POINT_HOVER);
    }

    void DamageTaken(Unit* attacker, uint32& damage, DamageEffectType /*damageType*/, SpellInfo const* /*spellInfo = nullptr*/) override
    {
        if (boss_ysondre_nightmare* ysondre = GetYsondreAI(me))
            ysondre->PoolDamage(me, attacker, damage);
    }

    void HealReceived(Unit* /*healer*/, uint32& heal) override
    {
        if (boss_ysondre_nightmare* ysondre = GetYsondreAI(me))
            ysondre->PoolHeal(me, heal);
    }

    void JustSummoned(Creature* summon) override
    {
        RegisterAdd(summon);
    }

    void OnSpellCast(SpellInfo const* spell) override
    {
        switch (spell->Id)
        {
            case SPELL_VOLATILE_INFECTION:
                _common.RestartEnergy(45400ms);
                break;
            case SPELL_SIPHON_SPIRIT:
                _common.RestartEnergy(49900ms);
                break;
            case SPELL_SHADES_OF_TAERAR:
                _common.RestartEnergy(48500ms);
                break;
            default:
                break;
        }
    }

    // The fight resets through Ysondre.
    void EnterEvadeMode(EvadeReason why) override
    {
        if (Creature* ysondre = GetYsondre(me))
            if (ysondre->IsAIEnabled() && ysondre->IsEngaged())
                ysondre->AI()->EnterEvadeMode(why);
    }

    void UpdateAI(uint32 diff) override
    {
        _scheduler.Update(diff);

        if (_state != State::Grounded || !UpdateVictim())
            return;

        _common.Update();
        events.Update(diff);

        while (uint32 eventId = events.ExecuteEvent())
        {
            switch (eventId)
            {
                case EVENT_BREATH:
                    events.Repeat(_common.Breath() ? 27s : 200ms);
                    break;
                case EVENT_MARK:
                    _common.Mark();
                    events.Repeat(10s);
                    break;
                case EVENT_TAIL_LASH:
                    events.Repeat(_common.TailLash() ? 15s : 1s);
                    break;
                case EVENT_ENERGY:
                    _common.TickEnergy();
                    events.Repeat(1s);
                    break;
                case EVENT_ZONE_PULSE:
                    DoZoneInCombat();
                    events.Repeat(5s);
                    break;
                case EVENT_VOLATILE_INFECTION:
                    events.Repeat(TryCast(me, me, SPELL_VOLATILE_INFECTION) ? 45400ms : 200ms);
                    break;
                case EVENT_ESSENCE:
                    events.Repeat(TryCast(me, me, SPELL_ESSENCE_OF_CORRUPTION) ? 30s : 200ms);
                    break;
                case EVENT_SIPHON_SPIRIT:
                    if (TryCast(me, me, SPELL_SIPHON_SPIRIT))
                    {
                        Talk(TALK_COHORT_ABILITY);
                        events.Repeat(49900ms);
                    }
                    else
                        events.Repeat(200ms);
                    break;
                case EVENT_GLOOM:
                    events.Repeat(TryCast(me, me, SPELL_GLOOM_PICK) ? 3s : 500ms);
                    break;
                case EVENT_SHADES:
                    if (TryCast(me, me, SPELL_SHADES_OF_TAERAR))
                    {
                        Talk(TALK_COHORT_ABILITY);
                        events.Repeat(48500ms);
                    }
                    else
                        events.Repeat(200ms);
                    break;
                case EVENT_SEEPING_FOG:
                    events.Repeat(TryCast(me, me, SPELL_SEEPING_FOG_PICK) ? 15500ms : 200ms);
                    break;
                default:
                    break;
            }
        }
    }

private:
    DragonCommon _common;
    InstanceScript* _instance;
    EventMap events;
    TaskScheduler _scheduler;
    State _state = State::Hidden;
    uint32 _landings = 0;
};

// 102804 - Nightmare Bloom
// Every 3 s: players within 5 yd take 203690; with nobody on it, it releases a Dread
// Horror (203667). Gone after 60 s (the summon's duration).
struct npc_dragons_nightmare_bloom : public ScriptedAI
{
    npc_dragons_nightmare_bloom(Creature* creature) : ScriptedAI(creature) { }

    void JustAppeared() override
    {
        me->SetReactState(REACT_PASSIVE);
        me->SetControlled(true, UNIT_STATE_ROOT);
        me->SetUnitFlag(UnitFlags(UNIT_FLAG_NON_ATTACKABLE | UNIT_FLAG_UNINTERACTIBLE));

        _scheduler.Schedule(3s, [this](TaskContext task)
        {
            Tick();
            task.Repeat(3s);
        });
    }

    void Tick()
    {
        Creature* ysondre = GetYsondre(me);
        if (!ysondre || !ysondre->IsEngaged())
            return;

        bool anyone = false;
        for (MapReference const& ref : me->GetMap()->GetPlayers())
        {
            Player* player = ref.GetSource();
            if (player && player->IsAlive() && !player->IsGameMaster() && me->GetExactDist2d(player) <= BloomRadius)
            {
                anyone = true;
                me->CastSpell(player, SPELL_NIGHTMARE_BLOOM_DAMAGE, true);
            }
        }

        if (!anyone)
            me->CastSpell(me, SPELL_NIGHTMARE_BLOOM_HORROR, true);
    }

    void JustSummoned(Creature* summon) override
    {
        RegisterAdd(summon);
    }

    void UpdateAI(uint32 diff) override
    {
        _scheduler.Update(diff);
    }

private:
    TaskScheduler _scheduler;
};

// 103044 - Dread Horror
// Goes for the nearest player and grows faster and stronger every 10 s (Unrelenting).
// Wasting Dread is left out on Normal (user ruling).
struct npc_dragons_dread_horror : public ScriptedAI
{
    npc_dragons_dread_horror(Creature* creature) : ScriptedAI(creature) { }

    void JustAppeared() override
    {
        DoZoneInCombat();
        if (Unit* nearest = SelectTarget(SelectTargetMethod::MinDistance, 0, [this](Unit* unit)
            {
                Creature* ysondre = GetYsondre(me);
                return ysondre && IsDragonsTarget(ysondre, unit);
            }))
        {
            AddThreat(nearest, 1000000.0f);
            AttackStart(nearest);
        }

        _scheduler.Schedule(10s, [this](TaskContext task)
        {
            me->CastSpell(me, SPELL_UNRELENTING, true);
            task.Repeat(10s); // calibrate item 3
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

// 103080 - Defiled Druid Spirit
// Grows and roots everyone within 6 yd (203768 -> 203770), then erupts after a 6 s cast.
struct npc_dragons_defiled_spirit : public ScriptedAI
{
    npc_dragons_defiled_spirit(Creature* creature) : ScriptedAI(creature) { }

    void JustAppeared() override
    {
        me->SetReactState(REACT_PASSIVE);
        me->SetControlled(true, UNIT_STATE_ROOT);
        me->SetUnitFlag(UnitFlags(UNIT_FLAG_NON_ATTACKABLE | UNIT_FLAG_UNINTERACTIBLE));
        me->CastSpell(me, SPELL_DEFILED_SPIRIT, true);

        _scheduler.Schedule(200ms, [this](TaskContext)
        {
            me->CastSpell(me, SPELL_DEFILED_ERUPTION, false);
        });
        _scheduler.Schedule(7s, [this](TaskContext)
        {
            me->DespawnOrUnsummon(1s);
        });
    }

    void UpdateAI(uint32 diff) override
    {
        _scheduler.Update(diff);
    }

private:
    TaskScheduler _scheduler;
};

// 103691 - Essence of Corruption
// Stands where it landed and casts Corruption (4 s, interruptible) again and again.
struct npc_dragons_essence_of_corruption : public ScriptedAI
{
    npc_dragons_essence_of_corruption(Creature* creature) : ScriptedAI(creature) { }

    void JustAppeared() override
    {
        me->SetReactState(REACT_PASSIVE);
        me->SetControlled(true, UNIT_STATE_ROOT);
        DoZoneInCombat();

        _scheduler.Schedule(500ms, [this](TaskContext task)
        {
            // After an interrupt the school lockout refuses the cast: try again.
            if (!me->HasUnitState(UNIT_STATE_CASTING))
                me->CastSpell(me, SPELL_CORRUPTION, false);
            task.Repeat(500ms);
        });
    }

    void UpdateAI(uint32 diff) override
    {
        _scheduler.Update(diff);
    }

private:
    TaskScheduler _scheduler;
};

// 103100 - Spirit Shade
// Pulled out of a player by Siphon Spirit; walks to Lethon and heals the pool with Dark
// Offering when it reaches him. Killing it stops the heal. If Lethon has taken off, it fades.
struct npc_dragons_spirit_shade : public ScriptedAI
{
    npc_dragons_spirit_shade(Creature* creature) : ScriptedAI(creature) { }

    void JustAppeared() override
    {
        RegisterAdd(me);
        me->SetReactState(REACT_PASSIVE);
        me->SetWalk(true);
        me->SetSpeed(MOVE_WALK, SpiritShadeSpeed);

        _scheduler.Schedule(500ms, [this](TaskContext task)
        {
            if (Check())
                task.Repeat(500ms);
        });
    }

    // False once the shade is done.
    bool Check()
    {
        InstanceScript* instance = me->GetInstanceScript();
        Creature* lethon = instance ? instance->GetCreature(DATA_DRAGON_LETHON) : nullptr;
        Creature* ysondre = GetYsondre(me);
        if (!lethon || !lethon->IsAlive() || !lethon->IsAIEnabled() || !lethon->AI()->GetData(DATA_GROUNDED)
            || !ysondre || !ysondre->IsEngaged())
        {
            me->DespawnOrUnsummon();
            return false;
        }

        if (me->GetExactDist2d(lethon) <= lethon->GetCombatReach() + 2.0f)
        {
            me->CastSpell(lethon, SPELL_DARK_OFFERING, true);
            me->DespawnOrUnsummon(500ms);
            return false;
        }

        if (!_following)
        {
            _following = true;
            me->GetMotionMaster()->MoveFollow(lethon, 0.0f);
        }
        return true;
    }

    void UpdateAI(uint32 diff) override
    {
        _scheduler.Update(diff);
    }

private:
    TaskScheduler _scheduler;
    bool _following = false;
};

// 103145 - Shade of Taerar
// Melee and Corrupted Breath (204767) every 27 s (calibrate item 6); no marks.
struct npc_dragons_shade_of_taerar : public ScriptedAI
{
    npc_dragons_shade_of_taerar(Creature* creature) : ScriptedAI(creature) { }

    void JustAppeared() override
    {
        DoZoneInCombat();
        _events.ScheduleEvent(EVENT_BREATH, 10s);
    }

    void UpdateAI(uint32 diff) override
    {
        if (!UpdateVictim())
            return;

        if (me->HasUnitFlag2(UNIT_FLAG2_CANNOT_TURN) && !me->HasUnitState(UNIT_STATE_CASTING))
            me->RemoveUnitFlag2(UNIT_FLAG2_CANNOT_TURN);

        _events.Update(diff);
        if (_events.ExecuteEvent() == EVENT_BREATH)
        {
            Unit* victim = me->GetVictim();
            if (victim && !me->HasUnitState(UNIT_STATE_CASTING))
            {
                me->SetFacingToObject(victim);
                if (me->CastSpell(me, SPELL_SHADE_CORRUPTED_BREATH, false) == SPELL_CAST_OK)
                {
                    me->SetUnitFlag2(UNIT_FLAG2_CANNOT_TURN);
                    _events.ScheduleEvent(EVENT_BREATH, 27s);
                    return;
                }
            }
            _events.ScheduleEvent(EVENT_BREATH, 200ms);
        }
    }

private:
    EventMap _events;
};

// 103697 - Seeping Fog
// Lies still for 2 s, then drifts in a random direction for the rest of its 60 s. A player
// it touches sleeps 6 s (205341), then is immune for 6 s (205342, required absent by 205341).
struct npc_dragons_seeping_fog : public ScriptedAI
{
    npc_dragons_seeping_fog(Creature* creature) : ScriptedAI(creature) { }

    void JustAppeared() override
    {
        me->SetReactState(REACT_PASSIVE);
        me->SetUnitFlag(UnitFlags(UNIT_FLAG_NON_ATTACKABLE | UNIT_FLAG_UNINTERACTIBLE));
        me->CastSpell(me, SPELL_SEEPING_FOG_CLOUD, true);

        _scheduler.Schedule(2s, [this](TaskContext)
        {
            float const angle = frand(0.0f, 2.0f * float(M_PI));
            Position dest = me->GetPosition();
            me->MovePositionToFirstCollision(dest, 60.0f * FogSpeed, angle - me->GetOrientation());
            me->SetWalk(true);
            me->SetSpeed(MOVE_WALK, FogSpeed);
            me->GetMotionMaster()->MovePoint(0, dest, false);
        });

        _scheduler.Schedule(500ms, [this](TaskContext task)
        {
            Touch();
            task.Repeat(500ms);
        });
    }

    void Touch()
    {
        for (MapReference const& ref : me->GetMap()->GetPlayers())
        {
            Player* player = ref.GetSource();
            if (!player || !player->IsAlive() || player->IsGameMaster() || me->GetExactDist2d(player) > FogRadius)
                continue;
            if (player->HasAura(SPELL_SEEPING_FOG_SLEEP) || player->HasAura(SPELL_SEEPING_FOG_IMMUNE))
                continue;
            me->CastSpell(player, SPELL_SEEPING_FOG_SLEEP, true);
        }
    }

    void UpdateAI(uint32 diff) override
    {
        _scheduler.Update(diff);
    }

private:
    TaskScheduler _scheduler;
};

// 203147 - Nightmare Blast, 207573 - Call Defiled Spirit, 205329 - Gloom,
// 205331 - Seeping Fog, 203888 - Siphon Spirit, 203787 - Volatile Infection
// Players in the room only, then each pick's follow-up.
class spell_dragons_target_pick : public SpellScript
{
    void FilterTargets(std::list<WorldObject*>& targets)
    {
        Creature* caster = Object::ToCreature(GetCaster());
        Creature* ysondre = caster ? GetYsondre(caster) : nullptr;
        targets.remove_if([ysondre](WorldObject* target) { return !ysondre || !IsDragonsTarget(ysondre, target); });
    }

    void HandleHit(SpellEffIndex /*effIndex*/)
    {
        Unit* caster = GetCaster();
        Unit* target = GetHitUnit();
        if (!caster || !target)
            return;

        switch (GetSpellInfo()->Id)
        {
            case SPELL_NIGHTMARE_BLAST_PICK:
                caster->CastSpell(target->GetPosition(), SPELL_NIGHTMARE_BLAST, true);
                break;
            case SPELL_CALL_DEFILED_SPIRIT_PICK:
                caster->CastSpell(target, SPELL_CALL_DEFILED_SPIRIT, true);
                break;
            case SPELL_GLOOM_PICK:
                caster->CastSpell(target, SPELL_GLOOM_MISSILE, true);
                break;
            case SPELL_SEEPING_FOG_PICK:
                caster->CastSpell(target, SPELL_SEEPING_FOG_MISSILE, true);
                break;
            case SPELL_SIPHON_SPIRIT:
                // The shade comes out of the player: the player casts the summon.
                target->CastSpell(target, SPELL_SIPHON_SPIRIT_SUMMON, CastSpellExtraArgs(true).SetOriginalCaster(caster->GetGUID()));
                break;
            default:
                break;
        }
    }

    void Register() override
    {
        OnObjectAreaTargetSelect += SpellObjectAreaTargetSelectFn(spell_dragons_target_pick::FilterTargets, EFFECT_0, TARGET_UNIT_SRC_AREA_ENEMY);
        if (m_scriptSpellId != SPELL_VOLATILE_INFECTION)
            OnEffectHitTarget += SpellEffectFn(spell_dragons_target_pick::HandleHit, EFFECT_0, SPELL_EFFECT_DUMMY);
    }
};

// 203102 - Mark of Ysondre, 203125 - Mark of Emeriss, 203124 - Mark of Lethon, 203121 - Mark of Taerar
// At 10 stacks the player falls into Slumbering Nightmare (30 s stun, all marks removed).
// Stacking reapplies the effects, so the hook listens to reapplies too.
class spell_dragons_mark : public AuraScript
{
    bool Validate(SpellInfo const* /*spellInfo*/) override
    {
        return ValidateSpellInfo({ SPELL_SLUMBERING_NIGHTMARE });
    }

    void AfterApply(AuraEffect const* /*aurEff*/, AuraEffectHandleModes /*mode*/)
    {
        if (GetStackAmount() < MarkStun)
            return;

        Unit* target = GetTarget();
        if (!target->IsPlayer())
            return;

        // Not from inside the mark's own handler: 203110 removes the mark.
        ObjectGuid casterGuid = GetCasterGUID();
        target->m_Events.AddEventAtOffset([target, casterGuid]()
        {
            if (target->IsAlive())
                target->CastSpell(target, SPELL_SLUMBERING_NIGHTMARE, CastSpellExtraArgs(true).SetOriginalCaster(casterGuid));
        }, 0ms);
    }

    void Register() override
    {
        AfterEffectApply += AuraEffectApplyFn(spell_dragons_mark::AfterApply, EFFECT_0, SPELL_AURA_DUMMY, AURA_EFFECT_HANDLE_REAL_OR_REAPPLY_MASK);
    }
};

// 205341 - Seeping Fog (sleep)
// When the sleep ends the player is immune to the fog for 6 s (205342).
class spell_dragons_seeping_fog_sleep : public AuraScript
{
    bool Validate(SpellInfo const* /*spellInfo*/) override
    {
        return ValidateSpellInfo({ SPELL_SEEPING_FOG_IMMUNE });
    }

    void AfterRemove(AuraEffect const* /*aurEff*/, AuraEffectHandleModes /*mode*/)
    {
        if (GetTarget()->IsAlive())
            GetTarget()->CastSpell(GetTarget(), SPELL_SEEPING_FOG_IMMUNE, true);
    }

    void Register() override
    {
        AfterEffectRemove += AuraEffectRemoveFn(spell_dragons_seeping_fog_sleep::AfterRemove, EFFECT_0, SPELL_AURA_MOD_STUN, AURA_EFFECT_HANDLE_REAL);
    }
};

void AddSC_boss_dragons_of_nightmare()
{
    RegisterEmeraldNightmareCreatureAI(boss_ysondre_nightmare);
    RegisterEmeraldNightmareCreatureAI(npc_nightmare_dragon);
    RegisterEmeraldNightmareCreatureAI(npc_dragons_nightmare_bloom);
    RegisterEmeraldNightmareCreatureAI(npc_dragons_dread_horror);
    RegisterEmeraldNightmareCreatureAI(npc_dragons_defiled_spirit);
    RegisterEmeraldNightmareCreatureAI(npc_dragons_essence_of_corruption);
    RegisterEmeraldNightmareCreatureAI(npc_dragons_spirit_shade);
    RegisterEmeraldNightmareCreatureAI(npc_dragons_shade_of_taerar);
    RegisterEmeraldNightmareCreatureAI(npc_dragons_seeping_fog);
    RegisterSpellScript(spell_dragons_target_pick);
    RegisterSpellScript(spell_dragons_mark);
    RegisterSpellScript(spell_dragons_seeping_fog_sleep);
}
