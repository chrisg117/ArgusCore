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

#include "AreaTrigger.h"
#include "AreaTriggerAI.h"
#include "InstanceScript.h"
#include "Map.h"
#include "ObjectAccessor.h"
#include "Player.h"
#include "ScriptedCreature.h"
#include "ScriptMgr.h"
#include "SpellAuraEffects.h"
#include "SpellAuras.h"
#include "SpellScript.h"
#include "emerald_nightmare.h"

enum UrsocSpells
{
    // Tank swap
    SPELL_OVERWHELM                 = 197943,
    SPELL_REND_FLESH                = 197942, // 2 s cast, DBM keys on its start
    SPELL_REND_FLESH_HIT            = 204859,

    // Focused Gaze and the charge
    SPELL_FOCUSED_GAZE              = 198006,
    SPELL_BARRELING_MOMENTUM        = 198009, // CHARGE_DEST, triggers 198109 on arrival, burns 100 energy
    SPELL_BARRELING_MOMENTUM_AT     = 198093, // 3 s aura creating the attached hitbox 5415
    SPELL_MOMENTUM_MARKER           = 198102,
    SPELL_MOMENTUM                  = 198099,
    SPELL_MOMENTUM_DEBUFF           = 198108,
    SPELL_BARRELING_IMPACT          = 198109,
    SPELL_TRAMPLING_SLAM            = 199237,

    // Roars and Nightmare Images
    SPELL_ROARING_CACOPHONY         = 197969,
    SPELL_SUMMON_NIGHTMARE_IMAGE    = 197982,
    SPELL_NIGHTMARE_IMAGE           = 197960,
    SPELL_NIGHTMARISH_CACOPHONY     = 197980,
    SPELL_HORRIFIED                 = 208642, // stands in for 197980's NYI MOD_FEAR_2
    SPELL_ECHOING_DISCHORD          = 198392,
    SPELL_MIASMA                    = 205611,

    SPELL_BLOOD_FRENZY              = 198388,
    SPELL_BERSERK                   = 26662,
};

enum UrsocTalks
{
    TALK_AGGRO                      = 0,
    TALK_GAZE                       = 1,
    TALK_ROAR                       = 2,
    TALK_KILL                       = 3,
    TALK_WIPE                       = 4,
    TALK_DEATH                      = 5,
};

enum UrsocEvents
{
    EVENT_OVERWHELM                 = 1,
    EVENT_REND_FLESH,
    EVENT_FOCUSED_GAZE,
    EVENT_ROAR,
    EVENT_BERSERK,
    EVENT_ENERGY,
    EVENT_START_CHARGE,
    EVENT_CHARGE_TIMEOUT,
    EVENT_ZONE_PULSE,
};

enum UrsocMisc
{
    ACTION_CHARGE                   = 1,
    ACTION_ECHO                     = 2,
    ACTION_ARRIVED                  = 3,

    DATA_MOMENTUM_HITS              = 1,
    DATA_CHARGE_DISTANCE            = 2,
    DATA_GAZE_TARGET                = 3,
};

static constexpr uint32 UrsocMaxEnergy = 100;
static constexpr float MiasmaRadius = 20.0f;

// 100497 - Ursoc
// Timers follow the retail Normal timers in Deadly Boss Mods 7.3.31
// (DBM-EmeraldNightmare/Ursok.lua).
struct boss_ursoc : public BossAI
{
    boss_ursoc(Creature* creature) : BossAI(creature, DATA_URSOC) { }

    void JustAppeared() override
    {
        me->SetMaxPower(POWER_ENERGY, UrsocMaxEnergy); // power is set to 0 in Creature::UpdateMaxPower
        me->SetPower(POWER_ENERGY, 0);
    }

    void JustEngagedWith(Unit* who) override
    {
        BossAI::JustEngagedWith(who);
        // The whole raid joins the fight: Focused Gaze picks among everyone but the tank.
        DoZoneInCombat();
        instance->SendEncounterUnit(ENCOUNTER_FRAME_ENGAGE, me, 1);
        Talk(TALK_AGGRO);

        ResetState();
        events.ScheduleEvent(EVENT_OVERWHELM, 10s);
        events.ScheduleEvent(EVENT_REND_FLESH, 13s);
        events.ScheduleEvent(EVENT_FOCUSED_GAZE, 19s);
        events.ScheduleEvent(EVENT_ROAR, 37s);
        events.ScheduleEvent(EVENT_BERSERK, 5min);
        events.ScheduleEvent(EVENT_ENERGY, 1s);
        events.ScheduleEvent(EVENT_ZONE_PULSE, 5s);
        RestartEnergy(19.0f);
    }

    void ResetState()
    {
        _roarCount = 0;
        _frenzied = false;
        _charging = false;
        _momentumHits = 0;
        _chargeDistance = 0;
        _gazeTarget.Clear();
        _killYellReady = true;
    }

    // Cosmetic: the bar fills so it reads full when the next Focused Gaze comes.
    void RestartEnergy(float secondsToGaze)
    {
        _energy = 0.0f;
        _energyPerSecond = float(UrsocMaxEnergy) / std::max(secondsToGaze, 1.0f);
        me->SetPower(POWER_ENERGY, 0);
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
        // Not BossAI::JustSummoned: the images must not join the fight.
        summons.Summon(summon);
    }

    void DoAction(int32 action) override
    {
        switch (action)
        {
            case ACTION_CHARGE:
                // The gaze target died under the gaze: charge now instead of at 6 s.
                if (me->IsEngaged() && !_charging)
                    events.RescheduleEvent(EVENT_START_CHARGE, 0s);
                break;
            case ACTION_ARRIVED:
                Arrived();
                break;
            default:
                break;
        }
    }

    uint32 GetData(uint32 type) const override
    {
        switch (type)
        {
            case DATA_MOMENTUM_HITS:
                return _momentumHits;
            case DATA_CHARGE_DISTANCE:
                return _chargeDistance;
            default:
                return 0;
        }
    }

    void SetData(uint32 type, uint32 /*value*/) override
    {
        if (type == DATA_MOMENTUM_HITS)
            ++_momentumHits;
    }

    ObjectGuid GetGUID(int32 type) const override
    {
        return type == DATA_GAZE_TARGET ? _gazeTarget : ObjectGuid::Empty;
    }

    // Only players in his lair: the zone-in-combat pulse puts everyone in the
    // instance on his threat list, hub and other wings included.
    Player* PickPlayer(bool skipTank)
    {
        Unit* victim = me->GetVictim();
        auto inLair = [this](Unit* unit)
        {
            Player* player = unit->ToPlayer();
            return player && player->IsAlive() && !player->IsGameMaster() && IsInBoundary(player);
        };

        Unit* target = nullptr;
        if (skipTank)
            target = SelectTarget(SelectTargetMethod::Random, 0, [&](Unit* unit) { return unit != victim && inLair(unit); });
        if (!target)
            target = SelectTarget(SelectTargetMethod::Random, 0, inLair);
        return target ? target->ToPlayer() : nullptr;
    }

    void StartCharge()
    {
        // The charge never cuts a roar short: it waits for the cast to end.
        if (me->HasUnitState(UNIT_STATE_CASTING))
        {
            events.ScheduleEvent(EVENT_START_CHARGE, 200ms);
            return;
        }

        Player* target = ObjectAccessor::GetPlayer(*me, _gazeTarget);
        if (!target || !target->IsAlive() || !IsInBoundary(target))
            target = PickPlayer(true);
        if (!target)
            return;

        _gazeTarget = target->GetGUID();
        _momentumHits = 0;
        _chargeDistance = uint32(me->GetExactDist2d(target));
        _charging = true;

        me->CastSpell(me, SPELL_BARRELING_MOMENTUM_AT, true);
        me->CastSpell(target, SPELL_BARRELING_MOMENTUM, true);
        RestartEnergy(float(events.GetTimeUntilEvent(EVENT_FOCUSED_GAZE).count()) / 1000.0f);
        events.ScheduleEvent(EVENT_CHARGE_TIMEOUT, 10s); // 198009 has no speed: SPEED_CHARGE 42 yd/s, the lair is ~190 yd
    }

    // Barreling Impact (198109) landed: the data casts it at the end of the charge.
    void Arrived()
    {
        if (!_charging)
            return;

        _charging = false;
        events.CancelEvent(EVENT_CHARGE_TIMEOUT);
        if (Player* target = ObjectAccessor::GetPlayer(*me, _gazeTarget))
            if (target->IsAlive())
                me->CastSpell(target, SPELL_TRAMPLING_SLAM, true);
    }

    void OnSpellCast(SpellInfo const* spell) override
    {
        switch (spell->Id)
        {
            case SPELL_REND_FLESH:
                if (Unit* victim = me->GetVictim())
                    me->CastSpell(victim, SPELL_REND_FLESH_HIT, true);
                break;
            case SPELL_ROARING_CACOPHONY:
                me->CastSpell(me, SPELL_ECHOING_DISCHORD, true);
                // Images are Heroic and up: Icy Veins (Sep 2016) has none on Normal.
                if (me->GetMap()->IsHeroicOrHigher())
                    me->CastSpell(me->GetPosition(), SPELL_SUMMON_NIGHTMARE_IMAGE, true);
                break;
            default:
                break;
        }
    }

    void DamageTaken(Unit* /*attacker*/, uint32& damage, DamageEffectType /*damageType*/, SpellInfo const* /*spellInfo = nullptr*/) override
    {
        if (!_frenzied && me->HealthBelowPctDamaged(30, damage))
        {
            _frenzied = true;
            me->CastSpell(me, SPELL_BLOOD_FRENZY, true);
        }
    }

    void CleanUp()
    {
        instance->SendEncounterUnit(ENCOUNTER_FRAME_DISENGAGE, me);
        summons.DespawnAll();
        me->RemoveAllAreaTriggers();
        _charging = false;
        for (uint32 spellId : { SPELL_FOCUSED_GAZE, SPELL_OVERWHELM, SPELL_REND_FLESH_HIT, SPELL_MOMENTUM_DEBUFF,
            SPELL_MOMENTUM_MARKER, SPELL_MIASMA, SPELL_HORRIFIED })
            instance->DoRemoveAurasDueToSpellOnPlayers(spellId);
    }

    void EnterEvadeMode(EvadeReason /*why*/) override
    {
        Talk(TALK_WIPE);
        CleanUp();
        _EnterEvadeMode();
        me->SetPower(POWER_ENERGY, 0);
        _DespawnAtEvade();
    }

    void JustDied(Unit* /*killer*/) override
    {
        Talk(TALK_DEATH);
        CleanUp();
        _JustDied();
    }

    void UpdateAI(uint32 diff) override
    {
        if (!UpdateVictim())
            return;

        scheduler.Update(diff);
        events.Update(diff);

        while (uint32 eventId = events.ExecuteEvent())
        {
            switch (eventId)
            {
                case EVENT_ENERGY:
                    if (!_charging)
                    {
                        _energy = std::min(_energy + _energyPerSecond, float(UrsocMaxEnergy));
                        me->SetPower(POWER_ENERGY, int32(_energy));
                    }
                    events.Repeat(1s);
                    break;
                case EVENT_OVERWHELM:
                    // Castable while casting (data), so it never waits for a roar.
                    if (Unit* victim = me->GetVictim())
                        me->CastSpell(victim, SPELL_OVERWHELM, false);
                    events.Repeat(10s);
                    break;
                case EVENT_REND_FLESH:
                    if (_charging || me->HasUnitState(UNIT_STATE_CASTING))
                    {
                        events.Repeat(200ms);
                        break;
                    }
                    if (Unit* victim = me->GetVictim())
                        me->CastSpell(victim, SPELL_REND_FLESH, false);
                    events.Repeat(20s);
                    break;
                case EVENT_FOCUSED_GAZE:
                    if (Player* target = PickPlayer(true))
                    {
                        _gazeTarget = target->GetGUID();
                        Talk(TALK_GAZE, target);
                        me->CastSpell(target, SPELL_FOCUSED_GAZE, false);
                    }
                    // The charge follows 6 s later whatever happens to the gaze target
                    // (logout, hearth, death): StartCharge picks another if needed.
                    events.ScheduleEvent(EVENT_START_CHARGE, 6s);
                    events.Repeat(40s);
                    break;
                case EVENT_ROAR:
                    if (_charging || me->HasUnitState(UNIT_STATE_CASTING))
                    {
                        events.Repeat(200ms);
                        break;
                    }
                    Talk(TALK_ROAR);
                    summons.DoAction(ACTION_ECHO, [](ObjectGuid const&) { return true; });
                    me->CastSpell(me, SPELL_ROARING_CACOPHONY, false);
                    // Roars come in pairs: 10 s after the first of a pair, 30 s after the second.
                    events.Repeat(++_roarCount % 2 ? 10s : 30s);
                    break;
                case EVENT_BERSERK:
                    me->CastSpell(me, SPELL_BERSERK, true);
                    break;
                case EVENT_START_CHARGE:
                    StartCharge();
                    break;
                case EVENT_ZONE_PULSE:
                    // Players who left his threat list mid-fight (a battle res, a feign
                    // death, a late arrival) join it again, as on retail.
                    DoZoneInCombat();
                    events.Repeat(5s);
                    break;
                case EVENT_CHARGE_TIMEOUT:
                    // Barreling Impact never came (the charge was cut short): resume.
                    _charging = false;
                    break;
                default:
                    break;
            }
        }
    }

private:
    uint32 _roarCount = 0;
    bool _frenzied = false;
    bool _charging = false;
    bool _killYellReady = true;
    uint32 _momentumHits = 0;
    uint32 _chargeDistance = 0;
    ObjectGuid _gazeTarget;
    float _energy = 0.0f;
    float _energyPerSecond = 0.0f;
};

// 100576 - Nightmare Image
// Left behind by each roar: rooted, unattackable, roars with Ursoc, and keeps a
// 20 yd Miasma zone around itself for the rest of the fight.
struct npc_ursoc_nightmare_image : public ScriptedAI
{
    npc_ursoc_nightmare_image(Creature* creature) : ScriptedAI(creature) { }

    void JustAppeared() override
    {
        me->SetReactState(REACT_PASSIVE);
        me->SetControlled(true, UNIT_STATE_ROOT);
        me->SetUnitFlag(UNIT_FLAG_UNINTERACTIBLE);
        me->CastSpell(me, SPELL_NIGHTMARE_IMAGE, true);

        _scheduler.Schedule(500ms, [this](TaskContext task)
        {
            UpdateMiasma();
            task.Repeat(500ms);
        });
    }

    void UpdateMiasma()
    {
        for (MapReference const& ref : me->GetMap()->GetPlayers())
        {
            Player* player = ref.GetSource();
            if (!player)
                continue;

            bool inside = player->IsAlive() && !player->IsGameMaster() && me->GetExactDist2d(player) <= MiasmaRadius;
            bool has = player->HasAura(SPELL_MIASMA, me->GetGUID());
            if (inside && !has)
                me->CastSpell(player, SPELL_MIASMA, true);
            else if (!inside && has)
                player->RemoveAurasDueToSpell(SPELL_MIASMA, me->GetGUID());
        }
    }

    void DoAction(int32 action) override
    {
        if (action == ACTION_ECHO)
            me->CastSpell(me, SPELL_NIGHTMARISH_CACOPHONY, false);
    }

    void UpdateAI(uint32 diff) override
    {
        _scheduler.Update(diff);
    }

private:
    TaskScheduler _scheduler;
};

// 197969 - Roaring Cacophony
// 197980 - Nightmarish Cacophony
// "Divided evenly among all players": the core has no damage split, so the
// hit count is taken at target selection and each hit divided by it.
template<Targets TargetType>
class spell_ursoc_split_roar : public SpellScript
{
    void CountTargets(std::list<WorldObject*>& targets)
    {
        targets.remove_if([](WorldObject* target) { return !target->IsPlayer(); });
        _count = std::max<uint32>(uint32(targets.size()), 1);
    }

    void SplitDamage(SpellEffIndex /*effIndex*/)
    {
        SetHitDamage(GetHitDamage() / int32(_count));
    }

    void Register() override
    {
        OnObjectAreaTargetSelect += SpellObjectAreaTargetSelectFn(spell_ursoc_split_roar::CountTargets, EFFECT_0, TargetType);
        OnEffectHitTarget += SpellEffectFn(spell_ursoc_split_roar::SplitDamage, EFFECT_0, SPELL_EFFECT_SCHOOL_DAMAGE);
    }

    uint32 _count = 1;
};

// 197980 - Nightmarish Cacophony, effect 1
// SPELL_AURA_MOD_FEAR_2 has no handler here; 208642 (Horrified, a 3 s stun with
// spell mechanic fear) is put on each player hit instead.
class spell_ursoc_nightmarish_cacophony_fear : public SpellScript
{
    bool Validate(SpellInfo const* /*spellInfo*/) override
    {
        return ValidateSpellInfo({ SPELL_HORRIFIED });
    }

    void ApplyHorrified(SpellEffIndex /*effIndex*/)
    {
        if (Unit* caster = GetCaster())
            if (Unit* target = GetHitUnit())
                caster->AddAura(SPELL_HORRIFIED, target);
    }

    void Register() override
    {
        OnEffectHitTarget += SpellEffectFn(spell_ursoc_nightmarish_cacophony_fear::ApplyHorrified, EFFECT_1, SPELL_EFFECT_APPLY_AURA);
    }
};

// 198006 - Focused Gaze
// Ursoc schedules the charge himself 6 s after the gaze; a target dying under
// the gaze makes him charge at once (he picks someone else).
class spell_ursoc_focused_gaze : public AuraScript
{
    void HandleRemove(AuraEffect const* /*aurEff*/, AuraEffectHandleModes /*mode*/)
    {
        if (GetTargetApplication()->GetRemoveMode() != AURA_REMOVE_BY_DEATH)
            return;

        if (Creature* caster = Object::ToCreature(GetCaster()))
            if (caster->IsAIEnabled())
                caster->AI()->DoAction(ACTION_CHARGE);
    }

    void Register() override
    {
        AfterEffectRemove += AuraEffectRemoveFn(spell_ursoc_focused_gaze::HandleRemove, EFFECT_0, SPELL_AURA_PERIODIC_TRIGGER_SPELL, AURA_EFFECT_HANDLE_REAL);
    }
};

// 198109 - Barreling Impact
// "Reduced by each player Ursoc has charged through": calibrate item 1, the
// damage is divided by one plus the players the charge hit. Its cast marks the
// end of the charge.
class spell_ursoc_barreling_impact : public SpellScript
{
    void ReduceDamage(SpellEffIndex /*effIndex*/)
    {
        Creature* caster = Object::ToCreature(GetCaster());
        if (!caster || !caster->IsAIEnabled())
            return;

        // The charge's arrival is delayed until the spline ends: nothing lands
        // if Ursoc died or the fight reset while he was charging.
        if (!caster->IsAlive() || !caster->IsEngaged())
        {
            PreventHitDamage();
            return;
        }

        SetHitDamage(GetHitDamage() / int32(1 + caster->AI()->GetData(DATA_MOMENTUM_HITS)));
    }

    void HandleAfterCast()
    {
        if (Creature* caster = Object::ToCreature(GetCaster()))
            if (caster->IsAIEnabled())
                caster->AI()->DoAction(ACTION_ARRIVED);
    }

    void Register() override
    {
        OnEffectHitTarget += SpellEffectFn(spell_ursoc_barreling_impact::ReduceDamage, EFFECT_0, SPELL_EFFECT_SCHOOL_DAMAGE);
        AfterCast += SpellCastFn(spell_ursoc_barreling_impact::HandleAfterCast);
    }
};

// 199237 - Trampling Slam
// "Reduced the further away the target is from Ursoc": calibrate item 2, full
// damage for a charge of 10 yd or less, falling linearly to 25% at 60 yd.
class spell_ursoc_trampling_slam : public SpellScript
{
    void ReduceDamage(SpellEffIndex /*effIndex*/)
    {
        Creature* caster = Object::ToCreature(GetCaster());
        if (!caster || !caster->IsAIEnabled())
            return;

        float distance = float(caster->AI()->GetData(DATA_CHARGE_DISTANCE));
        float factor = 1.0f - 0.75f * std::clamp((distance - 10.0f) / 50.0f, 0.0f, 1.0f);
        SetHitDamage(int32(GetHitDamage() * factor));
    }

    void Register() override
    {
        OnEffectHitTarget += SpellEffectFn(spell_ursoc_trampling_slam::ReduceDamage, EFFECT_0, SPELL_EFFECT_SCHOOL_DAMAGE);
    }
};

// 5415 - Barreling Momentum (created by 198093, attached to Ursoc)
// Players in the charge's path take Momentum and its debuff once; the marker
// 198102 that keeps them from being hit again goes on after the debuff's
// 0.5 s missile has landed, since both spells require its absence.
struct at_ursoc_barreling_momentum : AreaTriggerAI
{
    at_ursoc_barreling_momentum(AreaTrigger* at) : AreaTriggerAI(at) { }

    void OnUnitEnter(Unit* unit) override
    {
        Player* player = unit->ToPlayer();
        Creature* caster = Object::ToCreature(at->GetCaster());
        if (!player || !caster || !player->IsAlive() || player->IsGameMaster() || !caster->IsAIEnabled())
            return;

        if (player->HasAura(SPELL_MOMENTUM_MARKER) || !_hit.insert(player->GetGUID()).second)
            return;

        // The gaze target is the charge's destination, not someone in its path.
        if (player->GetGUID() == caster->AI()->GetGUID(DATA_GAZE_TARGET))
            return;

        caster->CastSpell(player, SPELL_MOMENTUM, true);
        caster->CastSpell(player, SPELL_MOMENTUM_DEBUFF, true);
        caster->AI()->SetData(DATA_MOMENTUM_HITS, 1);

        ObjectGuid casterGuid = caster->GetGUID();
        player->m_Events.AddEventAtOffset([player, casterGuid]()
        {
            if (Unit* ursoc = ObjectAccessor::GetUnit(*player, casterGuid))
                ursoc->CastSpell(player, SPELL_MOMENTUM_MARKER, true);
        }, 1s);
    }

private:
    GuidUnorderedSet _hit;
};

void AddSC_boss_ursoc()
{
    RegisterEmeraldNightmareCreatureAI(boss_ursoc);
    RegisterEmeraldNightmareCreatureAI(npc_ursoc_nightmare_image);
    RegisterSpellScriptWithArgs((spell_ursoc_split_roar<TARGET_UNIT_SRC_AREA_ENEMY>), "spell_ursoc_roaring_cacophony");
    RegisterSpellScriptWithArgs((spell_ursoc_split_roar<TARGET_UNIT_SRC_AREA_ENTRY>), "spell_ursoc_nightmarish_cacophony");
    RegisterSpellScript(spell_ursoc_nightmarish_cacophony_fear);
    RegisterSpellScript(spell_ursoc_focused_gaze);
    RegisterSpellScript(spell_ursoc_barreling_impact);
    RegisterSpellScript(spell_ursoc_trampling_slam);
    RegisterAreaTriggerAI(at_ursoc_barreling_momentum);
}
