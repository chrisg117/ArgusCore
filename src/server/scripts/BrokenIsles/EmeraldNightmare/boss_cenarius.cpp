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
#include "GameObject.h"
#include "GameObjectAI.h"
#include "CellImpl.h"
#include "Containers.h"
#include "GridNotifiersImpl.h"
#include "InstanceScript.h"
#include "Map.h"
#include "MotionMaster.h"
#include "ObjectAccessor.h"
#include "Player.h"
#include "ScriptedCreature.h"
#include "ScriptedGossip.h"
#include "ScriptMgr.h"
#include "SpellAuraEffects.h"
#include "SpellAuras.h"
#include "SpellScript.h"
#include "TemporarySummon.h"
#include "emerald_nightmare.h"
#include <array>

enum CenariusSpells
{
    // Cenarius, Phase 1
    SPELL_FORCES_OF_NIGHTMARE       = 212726, // 3 s cast, 100 energy; DBM keys its cast start
    SPELL_CREEPING_NIGHTMARES       = 210279,
    SPELL_NIGHTMARE_BRAMBLES        = 210290, // 2.5 s cast; missile -> 210302 summons the swarm
    SPELL_BRAMBLE_PATCH_AURA        = 210312, // on the swarm: 210311 every 2 s creates area trigger 6766
    SPELL_BRAMBLE_HIT               = 214308, // both target the caster: cast by the player
    SPELL_BRAMBLE_ROOT              = 210315,
    SPELL_BRAMBLE_TOUCH             = 210337,
    SPELL_AURA_OF_DREAD_THORNS      = 210346, // 45 s, attached area trigger 8801
    SPELL_DREAD_THORNS              = 210340,
    SPELL_DREAD_THORNS_REFLECT      = 210342,

    // Cenarius, Phase 2
    SPELL_OVERWHELMING_NIGHTMARE    = 217368, // DBM's Phase 2 key
    SPELL_SPEAR_OF_NIGHTMARES       = 214529,
    SPELL_ENTANGLING_NIGHTMARES     = 214454, // 100 energy; summons 108040 at Malfurion
    SPELL_ENTANGLING_ROOTS          = 214505, // stun + 3% per second on Malfurion

    // Malfurion
    SPELL_CLEANSING_GROUND          = 212630, // Phase 1, 8 s cast
    SPELL_CLEANSED_GROUND           = 212639, // creates area trigger 7013 (70 s)
    SPELL_CLEANSED_GROUND_IMMUNITY  = 212681,
    SPELL_CLEANSED_GROUND_MARKER    = 212170, // on the cleansed seed
    SPELL_CLEANSING_GROUND_P2       = 214249, // Phase 2, 3 s cast at the largest clump

    // Seed state auras (10 s)
    SPELL_TORMENTED                 = 212178,
    SPELL_GERMINATING               = 210861,
    SPELL_INCUBATING                = 212231,
    SPELL_SUMMONING                 = 212241,

    // Hostile adds
    SPELL_DESTRUCTIVE_NIGHTMARES    = 210617,
    SPELL_DESICCATING_STOMP         = 211073, // 3 s cast, 100 energy; DBM keys its cast start
    SPELL_DESICCATION               = 211156,
    SPELL_ROTTEN_BREATH_PICK        = 211189, // 100 energy; DBM keys UNIT_SPELLCAST_SUCCEEDED
    SPELL_ROTTEN_BREATH_TARGET      = 211188, // summons 106562 at the pick for 6 s
    SPELL_ROTTEN_BREATH             = 211192, // 1.5 s cast, 4 s channel
    SPELL_ROTTEN_BREATH_TICK        = 211196,
    SPELL_NIGHTMARE_BUFFET          = 211180,
    SPELL_TWISTED_TOUCH_OF_LIFE     = 211368, // 3.5 s cast on Normal; DBM keys its cast start
    SPELL_NIGHTMARE_JAVELIN         = 211498,
    SPELL_NIGHTMARE_JAVELIN_DOT     = 211507,
    SPELL_SCORNED_TOUCH             = 211471, // DBM keys its cast success
    SPELL_SCORNED_TOUCH_SPREAD      = 211472,

    // Allied adds
    SPELL_CLEANSING_DETONATE        = 211878, // 3 s cast, creates area trigger 6928 (60 s)
    SPELL_REPLENISHING_ROOTS        = 211619, // 2 s cast, attached area trigger 6895
    SPELL_REPLENISHING_ROOTS_BUFF   = 211612, // targets the caster: cast by the player
    SPELL_ANCIENT_DREAM             = 211939,
    SPELL_UNBOUND_TOUCH             = 211989, // 2 s cast, 100 energy
};

enum CenariusCreatures
{
    NPC_MALFURION                   = 106482,
    NPC_SEED_TORMENTED_SOULS        = 106895,
    NPC_SEED_NIGHTMARE_SAPLING      = 106427,
    NPC_SEED_CORRUPTED_EGG          = 106898,
    NPC_SEED_CORRUPTED_NATURE       = 106899,
    NPC_CORRUPTED_WISP              = 106304,
    NPC_NIGHTMARE_ANCIENT           = 105468,
    NPC_ROTTEN_DRAKE                = 105494,
    NPC_TWISTED_SISTER              = 105495,
    NPC_WISP                        = 106659,
    NPC_CLEANSED_ANCIENT            = 106667,
    NPC_EMERALD_DRAKE               = 106809,
    NPC_REDEEMED_SISTER             = 106831,
    NPC_BRAMBLE_SWARM               = 106167,
    NPC_ENTANGLING_ROOTS            = 108040,
    NPC_ROTTEN_BREATH_TARGET        = 106562,
};

enum CenariusTalks
{
    // Cenarius
    TALK_AGGRO                      = 0,
    TALK_FORCES                     = 1,
    TALK_FORCES_EMOTE               = 2,
    TALK_ALLY_WISPS                 = 3,
    TALK_ALLY_ANCIENT               = 4,
    TALK_ALLY_DRAKE                 = 5,
    TALK_ALLY_SISTER                = 6,
    TALK_BRAMBLES                   = 7,
    TALK_CLEANSED                   = 8,
    TALK_PHASE_TWO                  = 9,
    TALK_KILL                       = 10,
    TALK_WIPE                       = 11,
    TALK_DEATH                      = 12,
    TALK_DEATH_2                    = 13,

    // Malfurion
    TALK_MALFURION_GREET            = 0,
    TALK_MALFURION_AGGRO            = 1,
    TALK_MALFURION_CLEANSED         = 2,
    TALK_MALFURION_PHASE_TWO        = 3,
    TALK_MALFURION_OUTRO_1          = 4,
    TALK_MALFURION_OUTRO_2          = 5,
    TALK_MALFURION_OUTRO_3          = 6,
    TALK_MALFURION_HUB_IRIS_SEALED  = 7, // the hub Malfurion (npc_en_hub_malfurion)
    TALK_MALFURION_HUB_IRIS_OPENS   = 8,
};

enum CenariusEvents
{
    EVENT_CREEPING                  = 1,
    EVENT_FORCES,
    EVENT_THORNS,
    EVENT_BRAMBLES,
    EVENT_SPEAR,
    EVENT_ENTANGLE,
    EVENT_ENERGY,
    EVENT_ZONE_PULSE,

    // adds
    EVENT_STOMP,
    EVENT_BREATH,
    EVENT_TOUCH_OF_LIFE,
    EVENT_JAVELIN,
    EVENT_SCORNED_TOUCH,
};

enum CenariusActions
{
    ACTION_ENGAGE                   = 1,
    ACTION_CLEANSE_WAVE,
    ACTION_CLEANSED,
    ACTION_PHASE_TWO,
    ACTION_RESET,
    ACTION_OUTRO,
};

enum CenariusPhases
{
    PHASE_ONE                       = 1,
    PHASE_TWO                       = 2,
};

enum CenariusSeedKind : uint32
{
    KIND_WISPS                      = 0,
    KIND_ANCIENT,
    KIND_DRAKE,
    KIND_SISTER,
    KIND_MAX
};

namespace CenariusData
{
    struct SeedKindInfo
    {
        uint32 seed;
        uint32 stateAura;
        uint32 hostile;
        uint32 ally;
        uint8 allyTalk;
        uint32 count;   // creatures per hatch (wisps come in fives)
        uint32 display; // the visible one of the template's two models (the other is invisible)
    };

    constexpr std::array<SeedKindInfo, KIND_MAX> Kinds =
    {{
        { NPC_SEED_TORMENTED_SOULS,   SPELL_TORMENTED,   NPC_CORRUPTED_WISP,    NPC_WISP,             TALK_ALLY_WISPS,   5, 69554 },
        { NPC_SEED_NIGHTMARE_SAPLING, SPELL_GERMINATING, NPC_NIGHTMARE_ANCIENT, NPC_CLEANSED_ANCIENT, TALK_ALLY_ANCIENT, 1, 69595 },
        { NPC_SEED_CORRUPTED_EGG,     SPELL_INCUBATING,  NPC_ROTTEN_DRAKE,      NPC_EMERALD_DRAKE,    TALK_ALLY_DRAKE,   1, 72845 },
        { NPC_SEED_CORRUPTED_NATURE,  SPELL_SUMMONING,   NPC_TWISTED_SISTER,    NPC_REDEEMED_SISTER,  TALK_ALLY_SISTER,  1, 69817 },
    }};

    inline SeedKindInfo const* KindForSeed(uint32 entry)
    {
        for (SeedKindInfo const& kind : Kinds)
            if (kind.seed == entry)
                return &kind;
        return nullptr;
    }

    // The seed areas: the room's four corners, read by the user from retail videos
    // (2026-12-03). Each wave uses three different corners; a seed lands at a random
    // point within SeedScatter yards of its corner.
    std::array<Position, 4> const SeedCorners =
    {{
        { 11342.368f, -12667.054f, 487.41467f }, // north-west
        { 11397.745f, -12670.577f, 487.0932f },  // north-east
        { 11396.026f, -12726.623f, 487.0055f },  // south-east
        { 11338.709f, -12723.489f, 487.064f },   // south-west
    }};
    constexpr float SeedScatter = 5.0f;

    constexpr uint32 MaxEnergy = 100;
    constexpr uint32 SeedsPerWave = 3;
    constexpr float CleanseRadius = 12.0f;       // 212639's own radius
    constexpr float ClumpRadius = 6.0f;          // 214249
    constexpr float CleansedGroundRadius = 12.0f;
    constexpr float SpearZoneBaseRadius = 4.0f;  // calibrate 6: + 1 yd per 500,000 damage
    constexpr int32 SpearZoneTick = 69600;       // calibrate 6: no source names the zone's damage spell
    constexpr uint32 PhaseTwoPct = 35;           // the journal (user ruling 2026-12-02)
    constexpr uint32 FactionAlly = 1719;         // friendly to players, hostile to monsters
    constexpr uint32 FactionHostile = 16;
    constexpr uint32 EggCleansedDisplay = 70536; // 108424 Cleansed Emerald Egg

    inline bool IsHostileAdd(uint32 entry)
    {
        return entry == NPC_CORRUPTED_WISP || entry == NPC_NIGHTMARE_ANCIENT || entry == NPC_ROTTEN_DRAKE || entry == NPC_TWISTED_SISTER;
    }

    inline bool IsFramedAdd(uint32 entry)
    {
        return entry == NPC_NIGHTMARE_ANCIENT || entry == NPC_ROTTEN_DRAKE || entry == NPC_TWISTED_SISTER;
    }

    // Area triggers that must go at a reset: the swarm's bramble patches and the wisps'
    // patches outlive their creators (DontDespawnWithCreator).
    struct EncounterAreaTriggerCheck
    {
        bool operator()(AreaTrigger* at) const
        {
            uint32 id = at->GetCreateProperties() ? at->GetCreateProperties()->Id.Id : 0;
            return id == 6766 || id == 6928 || id == 7013 || id == 152014;
        }
    };

    // Living players in the encounter area: the zone pulse reaches the whole map.
    inline bool IsValidPlayer(Unit* unit, Creature* boss)
    {
        Player* player = unit ? unit->ToPlayer() : nullptr;
        return player && player->IsAlive() && !player->IsGameMaster() && (!boss || !boss->IsAIEnabled()
            || boss->AI()->IsInBoundary(player));
    }
}

using namespace CenariusData;

// A cosmetic energy bar that reads full when the next costly cast comes; the cast itself
// is topped up first, so a late event never fails for lack of energy.
struct CenariusEnergy
{
    void Restart(Creature* me, float secondsToCast)
    {
        _value = 0.0f;
        _perSecond = float(MaxEnergy) / std::max(secondsToCast, 1.0f);
        me->SetPower(POWER_ENERGY, 0);
    }

    void Tick(Creature* me)
    {
        _value = std::min(_value + _perSecond, float(MaxEnergy));
        me->SetPower(POWER_ENERGY, int32(_value));
    }

    // Full until Restart: the per-second tick must not lower it while the cast runs.
    void Fill(Creature* me)
    {
        _value = float(MaxEnergy);
        me->SetMaxPower(POWER_ENERGY, MaxEnergy);
        me->SetPower(POWER_ENERGY, MaxEnergy);
    }

private:
    float _value = 0.0f;
    float _perSecond = 0.0f;
};

static Creature* GetCenarius(WorldObject* obj)
{
    InstanceScript* instance = obj->GetInstanceScript();
    return instance ? instance->GetCreature(DATA_CENARIUS) : nullptr;
}

static Creature* GetMalfurion(WorldObject* obj)
{
    InstanceScript* instance = obj->GetInstanceScript();
    return instance ? instance->GetCreature(DATA_CENARIUS_MALFURION) : nullptr;
}

// 104636 - Cenarius
// Timers follow the retail Normal timers in Deadly Boss Mods 7.3.31
// (DBM-EmeraldNightmare/Cenarius.lua).
struct boss_cenarius : public BossAI
{
    boss_cenarius(Creature* creature) : BossAI(creature, DATA_CENARIUS) { }

    void JustAppeared() override
    {
        me->SetMaxPower(POWER_ENERGY, MaxEnergy); // power is set to 0 in Creature::UpdateMaxPower
        me->SetPower(POWER_ENERGY, 0);
    }

    void JustEngagedWith(Unit* who) override
    {
        BossAI::JustEngagedWith(who);
        DoZoneInCombat();
        instance->SendEncounterUnit(ENCOUNTER_FRAME_ENGAGE, me, 1);
        Talk(TALK_AGGRO);
        if (Creature* malfurion = GetMalfurion(me))
            malfurion->AI()->DoAction(ACTION_ENGAGE);

        _phaseTwo = false;
        _killYellReady = true;
        _seeds.fill(ObjectGuid::Empty);
        events.SetPhase(PHASE_ONE);
        events.ScheduleEvent(EVENT_CREEPING, 2s);
        events.ScheduleEvent(EVENT_FORCES, 7200ms, 0, PHASE_ONE);
        events.ScheduleEvent(EVENT_THORNS, 14s, 0, PHASE_ONE);
        events.ScheduleEvent(EVENT_BRAMBLES, 25s); // the 2.5 s cast ends at DBM's 27.5 s
        events.ScheduleEvent(EVENT_ENERGY, 1s);
        events.ScheduleEvent(EVENT_ZONE_PULSE, 5s);
        _energy.Restart(me, 7.2f);
    }

    void JustSummoned(Creature* summon) override
    {
        // Not BossAI::JustSummoned: seeds, allies, the swarm and the breath target
        // must not join the fight against the players.
        summons.Summon(summon);
        if (me->IsEngaged() && (IsHostileAdd(summon->GetEntry()) || summon->GetEntry() == NPC_ENTANGLING_ROOTS))
            DoZoneInCombat(summon);
    }

    void KilledUnit(Unit* victim) override
    {
        if (!victim->IsPlayer() || !_killYellReady)
            return;

        Talk(TALK_KILL);
        _killYellReady = false;
        scheduler.Schedule(5s, [this](TaskContext) { _killYellReady = true; });
    }

    ObjectGuid GetGUID(int32 index) const override
    {
        return index >= 0 && index < int32(SeedsPerWave) ? _seeds[index] : ObjectGuid::Empty;
    }

    uint32 GetData(uint32 type) const override
    {
        return type == PHASE_TWO ? uint32(_phaseTwo) : 0;
    }

    Player* PickPlayer(Unit* except = nullptr)
    {
        Unit* target = SelectTarget(SelectTargetMethod::Random, 0, [&](Unit* unit) { return unit != except && IsValidPlayer(unit, me); });
        if (!target && except)
            target = SelectTarget(SelectTargetMethod::Random, 0, [&](Unit* unit) { return IsValidPlayer(unit, me); });
        return target ? target->ToPlayer() : nullptr;
    }

    // Three seeds at three different corners, each a random kind (duplicates allowed,
    // user ruling 2026-12-02); then Malfurion starts his cleanse.
    void SummonSeeds()
    {
        std::array<Position, 4> corners = SeedCorners;
        Trinity::Containers::RandomShuffle(corners);
        _seeds.fill(ObjectGuid::Empty);
        for (uint32 i = 0; i < SeedsPerWave; ++i)
        {
            SeedKindInfo const& kind = Kinds[urand(0, KIND_MAX - 1)];
            float angle = frand(0.0f, 2.0f * float(M_PI));
            float dist = frand(0.0f, SeedScatter);
            Position spot(corners[i].GetPositionX() + dist * std::cos(angle), corners[i].GetPositionY() + dist * std::sin(angle), corners[i].GetPositionZ());
            me->UpdateAllowedPositionZ(spot.m_positionX, spot.m_positionY, spot.m_positionZ);
            spot.SetOrientation(spot.GetAbsoluteAngle(me));
            if (Creature* seed = me->SummonCreature(kind.seed, spot, TEMPSUMMON_MANUAL_DESPAWN))
                _seeds[i] = seed->GetGUID();
        }

        if (Creature* malfurion = GetMalfurion(me))
            malfurion->AI()->DoAction(ACTION_CLEANSE_WAVE);
    }

    void OnSpellCast(SpellInfo const* spell) override
    {
        // The bar restarts only once the cast has taken its 100 energy: emptied earlier,
        // the cast fails its power check at the end and is cancelled.
        if (spell->Id == SPELL_FORCES_OF_NIGHTMARE && !_phaseTwo)
        {
            _energy.Restart(me, 74.6f);
            SummonSeeds();
        }
    }

    void DamageTaken(Unit* /*attacker*/, uint32& damage, DamageEffectType /*damageType*/, SpellInfo const* /*spellInfo = nullptr*/) override
    {
        if (!_phaseTwo && me->HealthBelowPctDamaged(PhaseTwoPct, damage))
            StartPhaseTwo();
    }

    void StartPhaseTwo()
    {
        _phaseTwo = true;
        events.SetPhase(PHASE_TWO);
        events.CancelEvent(EVENT_FORCES);
        events.CancelEvent(EVENT_THORNS);
        events.CancelEvent(EVENT_BRAMBLES);

        // A Forces or Brambles cast in progress is cut short so 217368 always goes out.
        me->InterruptNonMeleeSpells(false);
        me->RemoveAurasDueToSpell(SPELL_AURA_OF_DREAD_THORNS);

        // Seeds that have not hatched yet die with the phase; live adds stay.
        for (ObjectGuid const& guid : _seeds)
            if (Creature* seed = ObjectAccessor::GetCreature(*me, guid))
                seed->DespawnOrUnsummon();
        _seeds.fill(ObjectGuid::Empty);

        me->CastSpell(me, SPELL_OVERWHELMING_NIGHTMARE, false);
        Talk(TALK_PHASE_TWO);
        if (Creature* malfurion = GetMalfurion(me))
            malfurion->AI()->DoAction(ACTION_PHASE_TWO);

        events.ScheduleEvent(EVENT_BRAMBLES, 10500ms); // cast end at DBM's 13 s
        events.ScheduleEvent(EVENT_SPEAR, 20s, 0, PHASE_TWO);
        events.ScheduleEvent(EVENT_ENTANGLE, 35s, 0, PHASE_TWO);
        _energy.Restart(me, 35.0f);
    }

    void RemoveEncounterAreaTriggers()
    {
        std::list<AreaTrigger*> triggers;
        EncounterAreaTriggerCheck check;
        Trinity::AreaTriggerListSearcher<EncounterAreaTriggerCheck> searcher(me, triggers, check);
        Cell::VisitAllObjects(me, searcher, 300.0f);
        for (AreaTrigger* at : triggers)
            at->Remove();
    }

    void CleanUp()
    {
        instance->SendEncounterUnit(ENCOUNTER_FRAME_DISENGAGE, me);
        summons.DespawnAll();
        me->RemoveAllAreaTriggers();
        RemoveEncounterAreaTriggers();
        _seeds.fill(ObjectGuid::Empty);
        for (uint32 spellId : { SPELL_CREEPING_NIGHTMARES, SPELL_CLEANSED_GROUND_IMMUNITY, SPELL_BRAMBLE_ROOT, SPELL_SPEAR_OF_NIGHTMARES,
            SPELL_SCORNED_TOUCH, SPELL_NIGHTMARE_JAVELIN_DOT, SPELL_ANCIENT_DREAM, SPELL_UNBOUND_TOUCH, SPELL_REPLENISHING_ROOTS_BUFF })
            instance->DoRemoveAurasDueToSpellOnPlayers(spellId);
    }

    void EnterEvadeMode(EvadeReason /*why*/) override
    {
        Talk(TALK_WIPE);
        CleanUp();
        if (Creature* malfurion = GetMalfurion(me))
            malfurion->AI()->DoAction(ACTION_RESET);
        _EnterEvadeMode();
        me->SetPower(POWER_ENERGY, 0);
        _DespawnAtEvade();
    }

    void JustDied(Unit* /*killer*/) override
    {
        Talk(TALK_DEATH);
        CleanUp();
        _JustDied();
        if (Creature* malfurion = GetMalfurion(me))
        {
            malfurion->AI()->DoAction(ACTION_RESET);
            malfurion->AI()->DoAction(ACTION_OUTRO);
        }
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
                    _energy.Tick(me);
                    events.Repeat(1s);
                    break;
                case EVENT_ZONE_PULSE:
                    DoZoneInCombat();
                    events.Repeat(5s);
                    break;
                case EVENT_CREEPING:
                    me->CastSpell(me, SPELL_CREEPING_NIGHTMARES, true);
                    events.Repeat(2s);
                    break;
                case EVENT_FORCES:
                    if (me->HasUnitState(UNIT_STATE_CASTING))
                    {
                        events.Repeat(200ms);
                        break;
                    }
                    Talk(TALK_FORCES);
                    Talk(TALK_FORCES_EMOTE);
                    _energy.Fill(me);
                    me->CastSpell(me, SPELL_FORCES_OF_NIGHTMARE, false);
                    events.Repeat(77600ms);
                    break;
                case EVENT_THORNS:
                    // 45 s up, back 34 s after it fades
                    me->CastSpell(me, SPELL_AURA_OF_DREAD_THORNS, true);
                    events.Repeat(79s);
                    break;
                case EVENT_BRAMBLES:
                    if (me->HasUnitState(UNIT_STATE_CASTING))
                    {
                        events.Repeat(200ms);
                        break;
                    }
                    if (Player* target = PickPlayer())
                    {
                        Talk(TALK_BRAMBLES);
                        me->CastSpell(target, SPELL_NIGHTMARE_BRAMBLES, false);
                    }
                    events.Repeat(30s);
                    break;
                case EVENT_SPEAR:
                    if (me->HasUnitState(UNIT_STATE_CASTING))
                    {
                        events.Repeat(200ms);
                        break;
                    }
                    if (Unit* victim = me->GetVictim())
                        me->CastSpell(victim, SPELL_SPEAR_OF_NIGHTMARES, false);
                    events.Repeat(18200ms);
                    break;
                case EVENT_ENTANGLE:
                {
                    if (me->HasUnitState(UNIT_STATE_CASTING))
                    {
                        events.Repeat(200ms);
                        break;
                    }
                    Creature* malfurion = GetMalfurion(me);
                    if (malfurion && malfurion->IsAlive() && !malfurion->HasAura(SPELL_ENTANGLING_ROOTS))
                    {
                        _energy.Fill(me);
                        me->CastSpell(malfurion, SPELL_ENTANGLING_NIGHTMARES, false);
                    }
                    _energy.Restart(me, 51.0f);
                    events.Repeat(51s);
                    break;
                }
                default:
                    break;
            }
        }
    }

private:
    std::array<ObjectGuid, SeedsPerWave> _seeds;
    CenariusEnergy _energy;
    bool _phaseTwo = false;
    bool _killYellReady = true;
};

// 106482 - Malfurion Stormrage
// Friendly and passive: he never melees. He cleanses one seed per wave in Phase 1 and
// the largest clump of players in Phase 2 unless the Entangling Roots hold him.
struct npc_cenarius_malfurion : public ScriptedAI
{
    npc_cenarius_malfurion(Creature* creature) : ScriptedAI(creature) { }

    void JustAppeared() override
    {
        me->SetReactState(REACT_PASSIVE);
    }

    void Reset() override
    {
        _scheduler.CancelAll();
        _phaseTwo = false;
    }

    void MoveInLineOfSight(Unit* who) override
    {
        if (!_greetReady || !who->IsPlayer() || who->ToPlayer()->IsGameMaster() || !me->IsWithinDist(who, 40.0f))
            return;

        InstanceScript* instance = me->GetInstanceScript();
        if (!instance || instance->GetBossState(DATA_CENARIUS) == DONE || instance->GetBossState(DATA_CENARIUS) == IN_PROGRESS)
            return;

        Talk(TALK_MALFURION_GREET);
        _greetReady = false;
        _scheduler.Schedule(60s, [this](TaskContext) { _greetReady = true; });
    }

    bool IsRooted() const
    {
        return me->HasAura(SPELL_ENTANGLING_ROOTS) || !me->IsAlive();
    }

    void DoAction(int32 action) override
    {
        switch (action)
        {
            case ACTION_ENGAGE:
                _phaseTwo = false;
                Talk(TALK_MALFURION_AGGRO);
                break;
            case ACTION_CLEANSE_WAVE:
                if (!IsRooted() && !_phaseTwo)
                    me->CastSpell(me, SPELL_CLEANSING_GROUND, false);
                break;
            case ACTION_PHASE_TWO:
                _phaseTwo = true;
                me->InterruptNonMeleeSpells(false);
                Talk(TALK_MALFURION_PHASE_TWO);
                _scheduler.Schedule(30500ms, [this](TaskContext task)
                {
                    if (IsRooted() || me->HasUnitState(UNIT_STATE_CASTING))
                    {
                        task.Repeat(1s);
                        return;
                    }
                    CastClumpCleanse();
                    task.Repeat(77s); // calibrate: DBM never restarts this bar
                });
                break;
            case ACTION_RESET:
                _scheduler.CancelAll();
                _phaseTwo = false;
                _greetReady = true;
                me->InterruptNonMeleeSpells(false);
                me->RemoveAurasDueToSpell(SPELL_ENTANGLING_ROOTS);
                me->RemoveAllAreaTriggers();
                if (!me->IsAlive())
                    me->Respawn(true);
                else
                {
                    me->SetFullHealth();
                    me->GetMotionMaster()->MoveTargetedHome();
                }
                break;
            case ACTION_OUTRO:
                _scheduler.Schedule(5s, [this](TaskContext)
                {
                    if (Creature* cenarius = GetCenarius(me))
                        cenarius->AI()->Talk(TALK_DEATH_2);
                });
                _scheduler.Schedule(10s, [this](TaskContext) { Talk(TALK_MALFURION_OUTRO_1); });
                _scheduler.Schedule(20s, [this](TaskContext) { Talk(TALK_MALFURION_OUTRO_2); });
                _scheduler.Schedule(32s, [this](TaskContext) { Talk(TALK_MALFURION_OUTRO_3); });
                break;
            default:
                break;
        }
    }

    // The player with the most players within 6 yd (214249's clump radius).
    Player* FindClump()
    {
        Creature* cenarius = GetCenarius(me);
        std::vector<Player*> players;
        for (MapReference const& ref : me->GetMap()->GetPlayers())
            if (Player* player = ref.GetSource())
                if (IsValidPlayer(player, cenarius))
                    players.push_back(player);

        Player* best = nullptr;
        size_t bestCount = 0;
        Trinity::Containers::RandomShuffle(players);
        for (Player* player : players)
        {
            size_t count = std::count_if(players.begin(), players.end(), [player](Player* other) { return player->GetExactDist2d(other) <= ClumpRadius; });
            if (count > bestCount)
            {
                best = player;
                bestCount = count;
            }
        }
        return best;
    }

    void CastClumpCleanse()
    {
        Player* clump = FindClump();
        if (!clump)
            return;

        // 214249's TARGET_DEST_CASTER_CLUMP_CENTROID is NYI here: aim it ourselves.
        _clumpTarget = clump->GetGUID();
        me->CastSpell(clump->GetPosition(), SPELL_CLEANSING_GROUND_P2, false);
    }

    // The seed with the most players within 12 yd (ties and nobody near: random).
    void CleanseSeed()
    {
        Creature* cenarius = GetCenarius(me);
        if (!cenarius || !cenarius->IsAIEnabled())
            return;

        std::vector<std::pair<Creature*, size_t>> seeds;
        for (int32 i = 0; i < int32(SeedsPerWave); ++i)
            if (Creature* seed = ObjectAccessor::GetCreature(*me, cenarius->AI()->GetGUID(i)))
            {
                size_t count = 0;
                for (MapReference const& ref : me->GetMap()->GetPlayers())
                    if (Player* player = ref.GetSource())
                        if (IsValidPlayer(player, cenarius) && seed->GetExactDist2d(player) <= CleanseRadius)
                            ++count;
                seeds.emplace_back(seed, count);
            }

        if (seeds.empty())
            return;

        Trinity::Containers::RandomShuffle(seeds);
        auto best = std::max_element(seeds.begin(), seeds.end(), [](auto const& a, auto const& b) { return a.second < b.second; });
        Creature* seed = best->first;
        seed->AI()->DoAction(ACTION_CLEANSED);
        me->CastSpell(seed, SPELL_CLEANSED_GROUND, true);
        Talk(TALK_MALFURION_CLEANSED);
        _scheduler.Schedule(4s, [this](TaskContext)
        {
            if (Creature* cenarius = GetCenarius(me))
                if (cenarius->IsAlive() && cenarius->IsEngaged())
                    cenarius->AI()->Talk(TALK_CLEANSED);
        });
    }

    // After Cenarius, "Send me to the Rift of Aln!" (gossip 120678/120679; a condition on
    // Cenarius' state shows the option) takes the player to Xavius.
    bool OnGossipSelect(Player* player, uint32 /*menuId*/, uint32 /*gossipListId*/) override
    {
        CloseGossipMenuFor(player);
        InstanceScript* instance = me->GetInstanceScript();
        if (instance && instance->GetBossState(DATA_CENARIUS) == DONE)
            player->NearTeleportTo(XaviusRoom::ArrivalX, XaviusRoom::ArrivalY, XaviusRoom::FloorZ, XaviusRoom::ArrivalO);
        return true;
    }

    void OnSpellCast(SpellInfo const* spell) override
    {
        switch (spell->Id)
        {
            case SPELL_CLEANSING_GROUND:
                if (!_phaseTwo)
                    CleanseSeed();
                break;
            case SPELL_CLEANSING_GROUND_P2:
                if (Player* target = ObjectAccessor::GetPlayer(*me, _clumpTarget))
                    me->CastSpell(target, SPELL_CLEANSED_GROUND, true);
                break;
            default:
                break;
        }
    }

    void UpdateAI(uint32 diff) override
    {
        _scheduler.Update(diff);
    }

private:
    TaskScheduler _scheduler;
    ObjectGuid _clumpTarget;
    bool _greetReady = true;
    bool _phaseTwo = false;
};

// 106895, 106427, 106898, 106899 - the four Nightmare seeds
// Each sits in its 10 s state aura, then hatches its hostile creature, or its allied
// one if Malfurion cleansed it. The hatchlings are Cenarius' summons.
struct npc_cenarius_nightmare_seed : public ScriptedAI
{
    npc_cenarius_nightmare_seed(Creature* creature) : ScriptedAI(creature) { }

    void JustAppeared() override
    {
        me->SetReactState(REACT_PASSIVE);
        me->SetControlled(true, UNIT_STATE_ROOT);
        me->SetUnitFlag(UNIT_FLAG_UNINTERACTIBLE);
        if (SeedKindInfo const* kind = KindForSeed(me->GetEntry()))
        {
            me->SetDisplayId(kind->display);
            me->CastSpell(me, kind->stateAura, true);
        }

        _scheduler.Schedule(10s, [this](TaskContext) { Hatch(); });
    }

    void DoAction(int32 action) override
    {
        if (action != ACTION_CLEANSED || _cleansed)
            return;

        _cleansed = true;
        me->CastSpell(me, SPELL_CLEANSED_GROUND_MARKER, true);
        if (me->GetEntry() == NPC_SEED_CORRUPTED_EGG)
            me->SetDisplayId(EggCleansedDisplay);
    }

    void Hatch()
    {
        SeedKindInfo const* kind = KindForSeed(me->GetEntry());
        Creature* cenarius = GetCenarius(me);
        if (kind && cenarius && cenarius->IsAlive() && cenarius->IsEngaged() && !cenarius->AI()->GetData(PHASE_TWO))
        {
            uint32 entry = _cleansed ? kind->ally : kind->hostile;
            for (uint32 i = 0; i < kind->count; ++i)
            {
                Position pos = me->GetPosition();
                if (kind->count > 1)
                    pos = me->GetNearPosition(3.0f, float(i) * 2.0f * float(M_PI) / float(kind->count));
                pos.SetOrientation(me->GetOrientation());
                // Allies live a minute; hostile adds fight until killed.
                if (_cleansed)
                    cenarius->SummonCreature(entry, pos, TEMPSUMMON_TIMED_DESPAWN, 60s);
                else
                    cenarius->SummonCreature(entry, pos, TEMPSUMMON_CORPSE_TIMED_DESPAWN, 10s);
            }

            if (_cleansed)
                cenarius->AI()->Talk(kind->allyTalk);
        }

        me->DespawnOrUnsummon(500ms);
    }

    void UpdateAI(uint32 diff) override
    {
        _scheduler.Update(diff);
    }

private:
    TaskScheduler _scheduler;
    bool _cleansed = false;
};

// Shared by the hostile adds: boss frames (DBM's INSTANCE_ENCOUNTER_ENGAGE_UNIT starts
// their timers) and a cosmetic energy bar for the framed ones.
struct npc_cenarius_hostile_add : public ScriptedAI
{
    npc_cenarius_hostile_add(Creature* creature) : ScriptedAI(creature), _instance(creature->GetInstanceScript()) { }

    void JustAppeared() override
    {
        if (IsFramedAdd(me->GetEntry()) && _instance)
            _instance->SendEncounterUnit(ENCOUNTER_FRAME_ENGAGE, me, 2);
        me->SetMaxPower(POWER_ENERGY, MaxEnergy);
        me->SetPower(POWER_ENERGY, 0);
        _events.ScheduleEvent(EVENT_ENERGY, 1s);
        OnAppeared();
    }

    virtual void OnAppeared() { }
    virtual void ExecuteEvent(uint32 /*eventId*/) { }

    void JustDied(Unit* /*killer*/) override
    {
        if (IsFramedAdd(me->GetEntry()) && _instance)
            _instance->SendEncounterUnit(ENCOUNTER_FRAME_DISENGAGE, me);
    }

    Player* PickPlayer(float range, std::function<bool(Player*)> extra = nullptr)
    {
        Creature* cenarius = GetCenarius(me);
        Unit* target = SelectTarget(SelectTargetMethod::Random, 0, [&](Unit* unit)
        {
            return IsValidPlayer(unit, cenarius) && me->IsWithinDist(unit, range) && (!extra || extra(unit->ToPlayer()));
        });
        return target ? target->ToPlayer() : nullptr;
    }

    void UpdateAI(uint32 diff) override
    {
        if (!UpdateVictim())
            return;

        _events.Update(diff);
        while (uint32 eventId = _events.ExecuteEvent())
        {
            if (eventId == EVENT_ENERGY)
            {
                _energy.Tick(me);
                _events.Repeat(1s);
                continue;
            }
            ExecuteEvent(eventId);
        }
    }

protected:
    InstanceScript* _instance;
    EventMap _events;
    CenariusEnergy _energy;
};

// 106304 - Corrupted Wisp: its melee is Destructive Nightmares (210617 -> 210619).
struct npc_cenarius_corrupted_wisp : public npc_cenarius_hostile_add
{
    using npc_cenarius_hostile_add::npc_cenarius_hostile_add;

    void OnAppeared() override
    {
        me->SetDisplayId(69844); // not 169, the template's invisible model
        me->CastSpell(me, SPELL_DESTRUCTIVE_NIGHTMARES, true);
    }
};

// 105468 - Nightmare Ancient: Desiccating Stomp at 18.1 s, then every 32 s.
struct npc_cenarius_nightmare_ancient : public npc_cenarius_hostile_add
{
    using npc_cenarius_hostile_add::npc_cenarius_hostile_add;

    void OnAppeared() override
    {
        _events.ScheduleEvent(EVENT_STOMP, 18100ms);
        _energy.Restart(me, 18.1f);
    }

    void ExecuteEvent(uint32 eventId) override
    {
        if (eventId != EVENT_STOMP)
            return;

        if (me->HasUnitState(UNIT_STATE_CASTING))
        {
            _events.Repeat(200ms);
            return;
        }

        _energy.Fill(me);
        me->CastSpell(me, SPELL_DESICCATING_STOMP, false);
        _events.Repeat(32s);
    }

    void OnSpellCast(SpellInfo const* spell) override
    {
        if (spell->Id == SPELL_DESICCATING_STOMP)
            _energy.Restart(me, 29.0f);
    }
};

// 105494 - Rotten Drake: Rotten Breath at 18.1 s, then every 24.3 s; Nightmare Buffet
// below 50% (Icy Veins).
struct npc_cenarius_rotten_drake : public npc_cenarius_hostile_add
{
    using npc_cenarius_hostile_add::npc_cenarius_hostile_add;

    void OnAppeared() override
    {
        _events.ScheduleEvent(EVENT_BREATH, 18100ms);
        _energy.Restart(me, 18.1f);
    }

    void ExecuteEvent(uint32 eventId) override
    {
        if (eventId != EVENT_BREATH)
            return;

        if (me->HasUnitState(UNIT_STATE_CASTING))
        {
            _events.Repeat(200ms);
            return;
        }

        // 211189 picks a player; its script puts 211188's target there (JustSummoned).
        _energy.Fill(me);
        me->CastSpell(me, SPELL_ROTTEN_BREATH_PICK, false);
        _energy.Restart(me, 24.3f);
        _events.Repeat(24300ms);
    }

    void JustSummoned(Creature* summon) override
    {
        if (summon->GetEntry() != NPC_ROTTEN_BREATH_TARGET)
            return;

        summon->SetReactState(REACT_PASSIVE);
        summon->SetUnitFlag(UNIT_FLAG_UNINTERACTIBLE);
        me->StopMoving();
        me->SetFacingToObject(summon);
        me->CastSpell(summon, SPELL_ROTTEN_BREATH, false);
        // The channel must not follow the tank (the Nythendra lesson).
        me->SetUnitFlag2(UNIT_FLAG2_CANNOT_TURN);
        _scheduler.Schedule(6s, [this](TaskContext) { me->RemoveUnitFlag2(UNIT_FLAG2_CANNOT_TURN); });
    }

    void DamageTaken(Unit* /*attacker*/, uint32& damage, DamageEffectType /*damageType*/, SpellInfo const* /*spellInfo = nullptr*/) override
    {
        if (!_buffet && me->HealthBelowPctDamaged(50, damage))
        {
            _buffet = true;
            me->CastSpell(me, SPELL_NIGHTMARE_BUFFET, true);
        }
    }

    void UpdateAI(uint32 diff) override
    {
        _scheduler.Update(diff);
        npc_cenarius_hostile_add::UpdateAI(diff);
    }

private:
    TaskScheduler _scheduler;
    bool _buffet = false;
};

// 105495 - Twisted Sister: Scorned Touch at 4.5 s then 20.7 s, Twisted Touch of Life at
// 6 s then 15 s, Nightmare Javelin every 5 s (Icy Veins).
struct npc_cenarius_twisted_sister : public npc_cenarius_hostile_add
{
    using npc_cenarius_hostile_add::npc_cenarius_hostile_add;

    void OnAppeared() override
    {
        _events.ScheduleEvent(EVENT_SCORNED_TOUCH, 4500ms);
        _events.ScheduleEvent(EVENT_TOUCH_OF_LIFE, 6s);
        _events.ScheduleEvent(EVENT_JAVELIN, 5s);
    }

    void ExecuteEvent(uint32 eventId) override
    {
        switch (eventId)
        {
            case EVENT_SCORNED_TOUCH:
            {
                if (me->HasUnitState(UNIT_STATE_CASTING))
                {
                    _events.Repeat(200ms);
                    return;
                }
                // 211487 picks up to 3 players without the debuff; the AI picks them so
                // each 211471 is a real cast (DBM keys its cast success).
                std::list<Unit*> targets;
                Creature* cenarius = GetCenarius(me);
                SelectTargetList(targets, 3, SelectTargetMethod::Random, 0, [&](Unit* unit)
                {
                    return IsValidPlayer(unit, cenarius) && me->IsWithinDist(unit, 100.0f) && !unit->HasAura(SPELL_SCORNED_TOUCH);
                });
                for (Unit* target : targets)
                    me->CastSpell(target, SPELL_SCORNED_TOUCH, false);
                _events.Repeat(20700ms);
                break;
            }
            case EVENT_TOUCH_OF_LIFE:
            {
                if (me->HasUnitState(UNIT_STATE_CASTING))
                {
                    _events.Repeat(200ms);
                    return;
                }
                // 211462 picks a wounded ally within 100 yd; Cenarius if nobody is hurt.
                Unit* target = DoSelectLowestHpFriendly(100.0f, 1);
                if (!target)
                    target = GetCenarius(me);
                if (target)
                    me->CastSpell(target, SPELL_TWISTED_TOUCH_OF_LIFE, false);
                _events.Repeat(15s);
                break;
            }
            case EVENT_JAVELIN:
                if (Player* target = PickPlayer(60.0f, [](Player* player) { return !player->HasAura(SPELL_NIGHTMARE_JAVELIN_DOT); }))
                    me->CastSpell(target, SPELL_NIGHTMARE_JAVELIN, true);
                _events.Repeat(5s);
                break;
            default:
                break;
        }
    }
};

// Shared by the allies: they fight for the raid (FactionTemplate 1719 is friendly to
// players and hostile to monsters), live 60 s (the summon) and act on a schedule.
struct npc_cenarius_ally : public ScriptedAI
{
    npc_cenarius_ally(Creature* creature) : ScriptedAI(creature) { }

    void JustAppeared() override
    {
        me->SetFaction(FactionAlly);
        me->SetReactState(REACT_AGGRESSIVE);
        OnAppeared();
    }

    virtual void OnAppeared() { }

    void FindFoe()
    {
        Creature* cenarius = GetCenarius(me);
        Unit* foe = nullptr;
        float best = 100.0f;
        std::list<Creature*> adds;
        for (uint32 entry : { NPC_NIGHTMARE_ANCIENT, NPC_ROTTEN_DRAKE, NPC_TWISTED_SISTER, NPC_CORRUPTED_WISP })
            me->GetCreatureListWithEntryInGrid(adds, entry, 100.0f);
        for (Creature* add : adds)
            if (add->IsAlive() && me->GetDistance(add) < best)
            {
                best = me->GetDistance(add);
                foe = add;
            }
        if (!foe && cenarius && cenarius->IsAlive() && cenarius->IsEngaged())
            foe = cenarius;
        if (foe)
            AttackStart(foe);
    }

    void UpdateAI(uint32 diff) override
    {
        _scheduler.Update(diff);
        if (!me->IsInCombat() || !me->GetVictim() || !me->GetVictim()->IsAlive())
        {
            if (_foeCheck <= diff)
            {
                FindFoe();
                _foeCheck = 2000;
            }
            else
                _foeCheck -= diff;
        }
        UpdateVictim();
    }

protected:
    TaskScheduler _scheduler;
    uint32 _foeCheck = 0;
};

// 106659 - Wisp: walks to a nearby spot and detonates into a small Cleansed Ground.
struct npc_cenarius_wisp : public ScriptedAI
{
    npc_cenarius_wisp(Creature* creature) : ScriptedAI(creature) { }

    void JustAppeared() override
    {
        me->SetFaction(FactionAlly);
        me->SetReactState(REACT_PASSIVE);
        me->SetDisplayId(70142); // not 169, the template's invisible model
        Position dest = me->GetRandomNearPosition(15.0f);
        me->GetMotionMaster()->MovePoint(1, dest);
    }

    void MovementInform(uint32 type, uint32 id) override
    {
        if (type == POINT_MOTION_TYPE && id == 1)
            _scheduler.Schedule(500ms, [this](TaskContext) { me->CastSpell(me, SPELL_CLEANSING_DETONATE, false); });
    }

    void OnSpellCast(SpellInfo const* spell) override
    {
        // The patch keeps its 60 s (DontDespawnWithCreator); the wisp is spent.
        if (spell->Id == SPELL_CLEANSING_DETONATE)
            me->DespawnOrUnsummon(500ms);
    }

    void UpdateAI(uint32 diff) override
    {
        _scheduler.Update(diff);
    }

private:
    TaskScheduler _scheduler;
};

// 106667 - Cleansed Ancient: Replenishing Roots twice in its minute (Icy Veins).
struct npc_cenarius_cleansed_ancient : public npc_cenarius_ally
{
    using npc_cenarius_ally::npc_cenarius_ally;

    void OnAppeared() override
    {
        _scheduler.Schedule(10s, [this](TaskContext task)
        {
            me->CastSpell(me, SPELL_REPLENISHING_ROOTS, false);
            if (task.GetRepeatCounter() == 0)
                task.Repeat(30s);
        });
    }
};

// 106809 - Emerald Drake: Ancient Dream on a tank every 30 s (Icy Veins).
struct npc_cenarius_emerald_drake : public npc_cenarius_ally
{
    using npc_cenarius_ally::npc_cenarius_ally;

    void OnAppeared() override
    {
        _scheduler.Schedule(5s, [this](TaskContext task)
        {
            Creature* cenarius = GetCenarius(me);
            Unit* tank = cenarius ? cenarius->GetVictim() : nullptr;
            if (!tank || !tank->IsPlayer())
                tank = SelectTarget(SelectTargetMethod::Random, 0, [cenarius](Unit* unit) { return IsValidPlayer(unit, cenarius); });
            if (!tank && cenarius)
                for (MapReference const& ref : me->GetMap()->GetPlayers())
                    if (Player* player = ref.GetSource())
                        if (IsValidPlayer(player, cenarius))
                        {
                            tank = player;
                            break;
                        }
            if (tank)
                me->CastSpell(tank, SPELL_ANCIENT_DREAM, true);
            task.Repeat(30s);
        });
    }
};

// 106831 - Redeemed Sister: Unbound Touch twice in her minute (Icy Veins).
struct npc_cenarius_redeemed_sister : public npc_cenarius_ally
{
    using npc_cenarius_ally::npc_cenarius_ally;

    void OnAppeared() override
    {
        _scheduler.Schedule(10s, [this](TaskContext task)
        {
            Creature* cenarius = GetCenarius(me);
            std::vector<Player*> players;
            for (MapReference const& ref : me->GetMap()->GetPlayers())
                if (Player* player = ref.GetSource())
                    if (IsValidPlayer(player, cenarius) && me->IsWithinDist(player, 100.0f))
                        players.push_back(player);
            if (!players.empty())
                me->CastSpell(Trinity::Containers::SelectRandomContainerElement(players), SPELL_UNBOUND_TOUCH,
                    CastSpellExtraArgs(TRIGGERED_IGNORE_POWER_COST));
            if (task.GetRepeatCounter() == 0)
                task.Repeat(30s);
        });
    }
};

// 106167 - Nightmare Brambles (the swarm)
// Follows a random player for its 20 s and drops a patch every 2 s (210312); touching
// the fixated player hurts (210337).
struct npc_cenarius_bramble_swarm : public ScriptedAI
{
    npc_cenarius_bramble_swarm(Creature* creature) : ScriptedAI(creature) { }

    void JustAppeared() override
    {
        me->SetFaction(FactionHostile);
        me->SetReactState(REACT_PASSIVE);
        me->SetUnitFlag(UNIT_FLAG_UNINTERACTIBLE);
        me->SetSpeedRate(MOVE_RUN, 0.6f); // calibrate 4: players outrun it
        me->CastSpell(me, SPELL_BRAMBLE_PATCH_AURA, true);

        Creature* cenarius = GetCenarius(me);
        std::vector<Player*> players;
        for (MapReference const& ref : me->GetMap()->GetPlayers())
            if (Player* player = ref.GetSource())
                if (IsValidPlayer(player, cenarius))
                    players.push_back(player);
        if (players.empty())
            return;

        Player* target = Trinity::Containers::SelectRandomContainerElement(players);
        _target = target->GetGUID();
        me->GetMotionMaster()->MoveFollow(target, 0.0f, 0.0f);

        _scheduler.Schedule(500ms, [this](TaskContext task)
        {
            Player* player = ObjectAccessor::GetPlayer(*me, _target);
            if (!player || !player->IsAlive())
                return;
            if (me->IsWithinDist(player, 2.0f) && !player->HasAura(SPELL_BRAMBLE_ROOT))
            {
                me->CastSpell(player, SPELL_BRAMBLE_TOUCH, true);
                task.Repeat(2s);
                return;
            }
            task.Repeat(500ms);
        });
    }

    void UpdateAI(uint32 diff) override
    {
        _scheduler.Update(diff);
    }

private:
    TaskScheduler _scheduler;
    ObjectGuid _target;
};

// 108040 - Entangling Roots: holds Malfurion (214505) while alive.
struct npc_cenarius_entangling_roots : public ScriptedAI
{
    npc_cenarius_entangling_roots(Creature* creature) : ScriptedAI(creature) { }

    void JustAppeared() override
    {
        me->SetFaction(FactionHostile);
        me->SetReactState(REACT_PASSIVE);
        me->SetControlled(true, UNIT_STATE_ROOT);
        if (Creature* malfurion = GetMalfurion(me))
            me->CastSpell(malfurion, SPELL_ENTANGLING_ROOTS, true);
    }

    void Release()
    {
        if (Creature* malfurion = GetMalfurion(me))
            malfurion->RemoveAurasDueToSpell(SPELL_ENTANGLING_ROOTS, me->GetGUID());
    }

    void JustDied(Unit* /*killer*/) override
    {
        Release();
    }

    void OnDespawn() override
    {
        Release();
    }

    void UpdateAI(uint32 /*diff*/) override { }
};

// 210290 - Nightmare Brambles: the swarm's 20 s comes from 210302; nothing to script.

// 210340 - Dread Thorns
// PROC_TRIGGER_SPELL 50 with no trigger spell: reflect 50% of the damage taken (210342).
class spell_cenarius_dread_thorns : public AuraScript
{
    bool Validate(SpellInfo const* /*spellInfo*/) override
    {
        return ValidateSpellInfo({ SPELL_DREAD_THORNS_REFLECT });
    }

    void HandleProc(AuraEffect const* aurEff, ProcEventInfo& eventInfo)
    {
        PreventDefaultAction();
        DamageInfo* damageInfo = eventInfo.GetDamageInfo();
        Unit* attacker = eventInfo.GetActor();
        if (!damageInfo || !damageInfo->GetDamage() || !attacker || attacker == GetTarget())
            return;

        int32 amount = int32(CalculatePct(damageInfo->GetDamage(), aurEff->GetAmount()));
        GetTarget()->CastSpell(attacker, SPELL_DREAD_THORNS_REFLECT, CastSpellExtraArgs(aurEff).AddSpellBP0(amount));
    }

    void Register() override
    {
        OnEffectProc += AuraEffectProcFn(spell_cenarius_dread_thorns::HandleProc, EFFECT_0, SPELL_AURA_PROC_TRIGGER_SPELL);
    }
};

// 211073 - Desiccating Stomp
// 2,500,000 split among the players within 8 yd; nobody hit means Desiccation on everyone.
class spell_cenarius_desiccating_stomp : public SpellScript
{
    bool Validate(SpellInfo const* /*spellInfo*/) override
    {
        return ValidateSpellInfo({ SPELL_DESICCATION });
    }

    void CountTargets(std::list<WorldObject*>& targets)
    {
        _count = uint32(targets.size());
    }

    void SplitDamage(SpellEffIndex /*effIndex*/)
    {
        SetHitDamage(GetHitDamage() / int32(std::max<uint32>(_count, 1)));
    }

    void HandleAfterCast()
    {
        if (_count == 0)
            GetCaster()->CastSpell(GetCaster(), SPELL_DESICCATION, true);
    }

    void Register() override
    {
        OnObjectAreaTargetSelect += SpellObjectAreaTargetSelectFn(spell_cenarius_desiccating_stomp::CountTargets, EFFECT_1, TARGET_UNIT_SRC_AREA_ENEMY);
        OnEffectHitTarget += SpellEffectFn(spell_cenarius_desiccating_stomp::SplitDamage, EFFECT_1, SPELL_EFFECT_SCHOOL_DAMAGE);
        AfterCast += SpellCastFn(spell_cenarius_desiccating_stomp::HandleAfterCast);
    }

    uint32 _count = 0;
};

// 211189 - Rotten Breath (pick)
// One player within 50 yd; 211188 puts the breath's target creature at them.
class spell_cenarius_rotten_breath_pick : public SpellScript
{
    bool Validate(SpellInfo const* /*spellInfo*/) override
    {
        return ValidateSpellInfo({ SPELL_ROTTEN_BREATH_TARGET });
    }

    void FilterTargets(std::list<WorldObject*>& targets)
    {
        targets.remove_if([](WorldObject* target) { return !target->IsPlayer(); });
        if (targets.size() > 1)
            Trinity::Containers::RandomResize(targets, 1);
    }

    void HandleDummy(SpellEffIndex /*effIndex*/)
    {
        if (Unit* target = GetHitUnit())
            GetCaster()->CastSpell(target, SPELL_ROTTEN_BREATH_TARGET, true);
    }

    void Register() override
    {
        OnObjectAreaTargetSelect += SpellObjectAreaTargetSelectFn(spell_cenarius_rotten_breath_pick::FilterTargets, EFFECT_0, TARGET_UNIT_SRC_AREA_ENEMY);
        OnEffectHitTarget += SpellEffectFn(spell_cenarius_rotten_breath_pick::HandleDummy, EFFECT_0, SPELL_EFFECT_DUMMY);
    }
};

// 211192 - Rotten Breath (channel)
// Each tick is the drake's cone towards the breath target (211196).
class spell_cenarius_rotten_breath : public AuraScript
{
    bool Validate(SpellInfo const* /*spellInfo*/) override
    {
        return ValidateSpellInfo({ SPELL_ROTTEN_BREATH_TICK });
    }

    void HandlePeriodic(AuraEffect const* aurEff)
    {
        PreventDefaultAction();
        if (Unit* caster = GetCaster())
            caster->CastSpell(GetTarget()->GetPosition(), SPELL_ROTTEN_BREATH_TICK, CastSpellExtraArgs(aurEff));
    }

    void Register() override
    {
        OnEffectPeriodic += AuraEffectPeriodicFn(spell_cenarius_rotten_breath::HandlePeriodic, EFFECT_0, SPELL_AURA_PERIODIC_TRIGGER_SPELL);
    }
};

// 211471 - Scorned Touch
// When it ends (expiry, or a freedom effect that removes the snare) the player bursts:
// 211472 hits within 8 yd and spreads the touch to those hit.
class spell_cenarius_scorned_touch : public AuraScript
{
    bool Validate(SpellInfo const* /*spellInfo*/) override
    {
        return ValidateSpellInfo({ SPELL_SCORNED_TOUCH_SPREAD });
    }

    void HandleRemove(AuraEffect const* /*aurEff*/, AuraEffectHandleModes /*mode*/)
    {
        AuraRemoveMode mode = GetTargetApplication()->GetRemoveMode();
        if (mode == AURA_REMOVE_BY_DEATH || mode == AURA_REMOVE_BY_DEFAULT)
            return;

        Unit* target = GetTarget();
        Unit* caster = GetCaster();
        if (!caster || !caster->IsAlive())
            caster = GetCenarius(target);
        if (caster && caster->IsAlive() && caster->IsInCombat())
            caster->CastSpell(target, SPELL_SCORNED_TOUCH_SPREAD, true);
    }

    void Register() override
    {
        AfterEffectRemove += AuraEffectRemoveFn(spell_cenarius_scorned_touch::HandleRemove, EFFECT_0, SPELL_AURA_PERIODIC_DUMMY, AURA_EFFECT_HANDLE_REAL);
    }
};

// 211472 - Scorned Touch (burst): the players hit, but not the one who burst, take the touch.
class spell_cenarius_scorned_touch_spread : public SpellScript
{
    bool Validate(SpellInfo const* /*spellInfo*/) override
    {
        return ValidateSpellInfo({ SPELL_SCORNED_TOUCH });
    }

    void HandleSpread(SpellEffIndex /*effIndex*/)
    {
        Unit* target = GetHitUnit();
        if (!target || !target->IsPlayer() || target == GetExplTargetUnit() || target->HasAura(SPELL_SCORNED_TOUCH))
            return;

        GetCaster()->CastSpell(target, SPELL_SCORNED_TOUCH, true);
    }

    void Register() override
    {
        OnEffectHitTarget += SpellEffectFn(spell_cenarius_scorned_touch_spread::HandleSpread, EFFECT_1, SPELL_EFFECT_SCHOOL_DAMAGE);
    }
};

// 214529 - Spear of Nightmares
// Leaves a void zone at the victim that grows with the hit (Icy Veins): custom area
// trigger 152014, 4 yd + 1 yd per 500,000 damage (calibrate 6), for the rest of the fight.
class spell_cenarius_spear_of_nightmares : public SpellScript
{
    void HandleHit(SpellEffIndex /*effIndex*/)
    {
        Unit* caster = GetCaster();
        Unit* target = GetHitUnit();
        if (!caster || !target)
            return;

        float radius = SpearZoneBaseRadius + float(GetHitDamage()) / 500000.0f;
        if (AreaTrigger* zone = AreaTrigger::CreateAreaTrigger({ 152014, true }, target->GetPosition(), -1, caster, nullptr))
            zone->SetOverrideScaleCurve(radius / SpearZoneBaseRadius);
    }

    void Register() override
    {
        OnEffectHitTarget += SpellEffectFn(spell_cenarius_spear_of_nightmares::HandleHit, EFFECT_0, SPELL_EFFECT_SCHOOL_DAMAGE);
    }
};

// 6766 - Nightmare Brambles (patch, created by 210311)
// The first player to step in is hit and rooted (both spells target their caster, so the
// player casts them) and the patch is gone.
struct at_cenarius_bramble_patch : AreaTriggerAI
{
    using AreaTriggerAI::AreaTriggerAI;

    void OnUnitEnter(Unit* unit) override
    {
        Player* player = unit->ToPlayer();
        if (_used || !player || !player->IsAlive() || player->IsGameMaster() || player->HasAura(SPELL_BRAMBLE_ROOT))
            return;

        _used = true;
        player->CastSpell(player, SPELL_BRAMBLE_HIT, true);
        player->CastSpell(player, SPELL_BRAMBLE_ROOT, true);
        at->Remove();
    }

private:
    bool _used = false;
};

// 8801 - Aura of Dread Thorns (attached to Cenarius)
// Hostile adds within its 20 yd reflect half the damage they take.
struct at_cenarius_dread_thorns : AreaTriggerAI
{
    using AreaTriggerAI::AreaTriggerAI;

    void OnUnitEnter(Unit* unit) override
    {
        if (unit->IsCreature() && IsHostileAdd(unit->GetEntry()) && unit->IsAlive())
            unit->CastSpell(unit, SPELL_DREAD_THORNS, true);
    }

    void OnUnitExit(Unit* unit) override
    {
        if (unit->IsCreature() && IsHostileAdd(unit->GetEntry()))
            unit->RemoveAurasDueToSpell(SPELL_DREAD_THORNS);
    }
};

// 7013 - Cleansed Ground (Malfurion, 212639), 6928 - Cleansing Detonate (a wisp, 211878)
// Players inside lose Creeping Nightmares and are immune to it (212681). Malfurion's patch
// shrinks by 1 yd for each player stepping in, 2 yd if they carried stacks (calibrate 2);
// those inside when it appears clear without shrinking it (Icy Veins).
struct at_cenarius_cleansed_ground : AreaTriggerAI
{
    using AreaTriggerAI::AreaTriggerAI;

    void OnInitialize() override
    {
        _shrinks = at->GetCreateProperties() && at->GetCreateProperties()->Id.Id == 7013;
        _radius = CleansedGroundRadius;
    }

    void OnUnitEnter(Unit* unit) override
    {
        Player* player = unit->ToPlayer();
        if (!player || !player->IsAlive())
            return;

        bool stacked = player->HasAura(SPELL_CREEPING_NIGHTMARES);
        player->RemoveAurasDueToSpell(SPELL_CREEPING_NIGHTMARES);
        player->CastSpell(player, SPELL_CLEANSED_GROUND_IMMUNITY, true);

        if (_shrinks && at->GetTimeSinceCreated() > 1000 && !player->IsGameMaster())
            Shrink(stacked ? 2.0f : 1.0f);
    }

    void OnUnitExit(Unit* unit) override
    {
        if (unit->IsPlayer())
            unit->RemoveAurasDueToSpell(SPELL_CLEANSED_GROUND_IMMUNITY);
    }

    void OnRemove() override
    {
        for (ObjectGuid const& guid : at->GetInsideUnits())
            if (Player* player = ObjectAccessor::GetPlayer(*at, guid))
                player->RemoveAurasDueToSpell(SPELL_CLEANSED_GROUND_IMMUNITY);
    }

    void Shrink(float yards)
    {
        _radius -= yards;
        if (_radius < 1.0f)
        {
            at->Remove();
            return;
        }
        at->SetOverrideScaleCurve(_radius / CleansedGroundRadius);
    }

private:
    float _radius = CleansedGroundRadius;
    bool _shrinks = false;
};

// 6895 - Replenishing Roots (attached to a Cleansed Ancient, 211619)
// Players who step in regain mana (211612 targets its caster).
struct at_cenarius_replenishing_roots : AreaTriggerAI
{
    using AreaTriggerAI::AreaTriggerAI;

    void OnUnitEnter(Unit* unit) override
    {
        if (Player* player = unit->ToPlayer())
            if (player->IsAlive())
                player->CastSpell(player, SPELL_REPLENISHING_ROOTS_BUFF, true);
    }
};

// 152014 - Spear of Nightmares void zone (custom)
// Players inside take damage every second (calibrate 6: no source names the zone's
// spell; 210342 carries the amount).
struct at_cenarius_spear_zone : AreaTriggerAI
{
    using AreaTriggerAI::AreaTriggerAI;

    void OnUpdate(uint32 diff) override
    {
        if (_tick > diff)
        {
            _tick -= diff;
            return;
        }
        _tick = 1000;

        Unit* caster = at->GetCaster();
        if (!caster || !caster->IsAlive())
            return;

        for (ObjectGuid const& guid : at->GetInsideUnits())
            if (Player* player = ObjectAccessor::GetPlayer(*at, guid))
                if (player->IsAlive() && !player->IsGameMaster())
                    caster->CastSpell(player, SPELL_DREAD_THORNS_REFLECT, CastSpellExtraArgs(true).AddSpellBP0(SpearZoneTick));
    }

private:
    uint32 _tick = 1000;
};

// 106482 - Malfurion Stormrage, in the hub (the spawn tagged HubMalfurionStringId)
// Channels Iris Cosmetic at the Iris while it is sealed, tells the first player who comes near
// what it is, and announces it when the last wing boss dies. Gives Piercing the Veil (data).
struct npc_en_hub_malfurion : public ScriptedAI
{
    npc_en_hub_malfurion(Creature* creature) : ScriptedAI(creature) { }

    static constexpr uint32 SPELL_IRIS_COSMETIC = 225937;

    bool IsIrisOpen() const
    {
        InstanceScript* instance = me->GetInstanceScript();
        return instance && instance->GetData(DATA_NIGHTMARE_IRIS);
    }

    void JustAppeared() override
    {
        me->SetReactState(REACT_PASSIVE);

        // The Iris target may spawn after him; keep the channel up until the Iris opens.
        _scheduler.Schedule(1s, [this](TaskContext task)
        {
            if (!IsIrisOpen() && !me->HasUnitState(UNIT_STATE_CASTING))
                if (Creature* iris = me->FindNearestCreature(NPC_IRIS, 30.0f))
                    me->CastSpell(iris, SPELL_IRIS_COSMETIC, false);
            task.Repeat(5s);
        });
    }

    void MoveInLineOfSight(Unit* who) override
    {
        if (_greeted || !who->IsPlayer() || who->ToPlayer()->IsGameMaster() || !me->IsWithinDist(who, 25.0f) || IsIrisOpen())
            return;

        _greeted = true;
        Talk(TALK_MALFURION_HUB_IRIS_SEALED);
    }

    void DoAction(int32 action) override
    {
        if (action != ACTION_IRIS_OPEN)
            return;

        me->InterruptNonMeleeSpells(false);
        Talk(TALK_MALFURION_HUB_IRIS_OPENS);
    }

    void UpdateAI(uint32 diff) override
    {
        _scheduler.Update(diff);
    }

private:
    TaskScheduler _scheduler;
    bool _greeted = false;
};

// 251980 - Nightmare Iris, at the hub centre (the spawn's ScriptName)
// While sealed the client cannot click it (the instance sets GO_FLAG_NOT_SELECTABLE), but the server
// would still run a use that reaches it: refuse it until the four wing bosses are dead.
struct go_en_nightmare_iris : public GameObjectAI
{
    go_en_nightmare_iris(GameObject* go) : GameObjectAI(go) { }

    bool OnGossipHello(Player* /*player*/) override
    {
        InstanceScript* instance = me->GetInstanceScript();
        return !instance || !instance->GetData(DATA_NIGHTMARE_IRIS);
    }
};

void AddSC_boss_cenarius()
{
    RegisterEmeraldNightmareCreatureAI(npc_en_hub_malfurion);
    RegisterGameObjectAIWithFactory(go_en_nightmare_iris, GetEmeraldNightmareAI);
    RegisterEmeraldNightmareCreatureAI(boss_cenarius);
    RegisterEmeraldNightmareCreatureAI(npc_cenarius_malfurion);
    RegisterEmeraldNightmareCreatureAI(npc_cenarius_nightmare_seed);
    RegisterEmeraldNightmareCreatureAI(npc_cenarius_corrupted_wisp);
    RegisterEmeraldNightmareCreatureAI(npc_cenarius_nightmare_ancient);
    RegisterEmeraldNightmareCreatureAI(npc_cenarius_rotten_drake);
    RegisterEmeraldNightmareCreatureAI(npc_cenarius_twisted_sister);
    RegisterEmeraldNightmareCreatureAI(npc_cenarius_wisp);
    RegisterEmeraldNightmareCreatureAI(npc_cenarius_cleansed_ancient);
    RegisterEmeraldNightmareCreatureAI(npc_cenarius_emerald_drake);
    RegisterEmeraldNightmareCreatureAI(npc_cenarius_redeemed_sister);
    RegisterEmeraldNightmareCreatureAI(npc_cenarius_bramble_swarm);
    RegisterEmeraldNightmareCreatureAI(npc_cenarius_entangling_roots);
    RegisterSpellScript(spell_cenarius_dread_thorns);
    RegisterSpellScript(spell_cenarius_desiccating_stomp);
    RegisterSpellScript(spell_cenarius_rotten_breath_pick);
    RegisterSpellScript(spell_cenarius_rotten_breath);
    RegisterSpellScript(spell_cenarius_scorned_touch);
    RegisterSpellScript(spell_cenarius_scorned_touch_spread);
    RegisterSpellScript(spell_cenarius_spear_of_nightmares);
    RegisterAreaTriggerAI(at_cenarius_bramble_patch);
    RegisterAreaTriggerAI(at_cenarius_dread_thorns);
    RegisterAreaTriggerAI(at_cenarius_cleansed_ground);
    RegisterAreaTriggerAI(at_cenarius_replenishing_roots);
    RegisterAreaTriggerAI(at_cenarius_spear_zone);
}
