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
#include "Containers.h"
#include "InstanceScript.h"
#include "Map.h"
#include "MotionMaster.h"
#include "ObjectAccessor.h"
#include "Player.h"
#include "ScriptedCreature.h"
#include "ScriptMgr.h"
#include "SpellAuraEffects.h"
#include "SpellAuras.h"
#include "SpellInfo.h"
#include "SpellScript.h"
#include "TemporarySummon.h"
#include "emerald_nightmare.h"

enum XaviusSpells
{
    // Encounter markers (DBM keys on 226193 / 226185)
    SPELL_ENERGIZE_START            = 226192,
    SPELL_ENERGIZE_PHASE_1          = 226184,
    SPELL_ENERGIZE_PHASE_2          = 226193,
    SPELL_ENERGIZE_PHASE_3          = 226185,

    // The Corruption bar and its thresholds
    SPELL_NIGHTMARE_TORMENT         = 189960, // bar 354; Normal triggers 226227 (-1 per 6 s)
    SPELL_NIGHTMARE_TORMENT_DECAY   = 226227,
    SPELL_INSANITY_LEVEL_1          = 210203,
    SPELL_INSANITY_LEVEL_2          = 210204,
    SPELL_CRUSHING_SHADOWS          = 208860,
    SPELL_UNFATHOMABLE_REALITY      = 206879,
    SPELL_DESCENT_INTO_MADNESS      = 208431,
    SPELL_CORRUPTION_MADNESS        = 207409, // charm + transform to 110732

    // The Dream
    SPELL_DREAMING_APPEARANCE       = 206002, // player -> body: clone; triggers 206005 on the player
    SPELL_DREAM_SIMULACRUM          = 206005,
    SPELL_AWAKENING_CHARGE          = 206103, // charge to the body -> 207634
    SPELL_AWAKENING_FROM_THE_DREAM  = 207634, // teleport to the body, removes 206005, Hypnophobia
    SPELL_HYPNOPHOBIA               = 206242,

    // Phase 1
    SPELL_DARKENING_SOUL            = 206651,
    SPELL_DARKENED_DISCHARGE        = 207859,
    SPELL_DARKENED_TAINTING         = 206652,
    SPELL_NIGHTMARE_BLADES_PICK     = 209000,
    SPELL_NIGHTMARE_BLADES_MARK     = 211802,
    SPELL_NIGHTMARE_BLADES_HIT      = 206656,
    SPELL_MANIFEST_CORRUPTION       = 210264,
    SPELL_CORRUPTING_NOVA           = 207830,
    SPELL_TORMENTING_SWIPE          = 224649,
    SPELL_LURKING_ERUPTION_PICK     = 208322,
    SPELL_LURKING_ERUPTION          = 205741, // summons 103694 at the target + 6 yd hit
    SPELL_TORMENTING_FIXATION       = 205771,
    SPELL_TORMENTING_INFECTION      = 217990,

    // Phase 2
    SPELL_BLACKENING_SOUL           = 209158,
    SPELL_BLACKENED                 = 205612,
    SPELL_BLACKENED_TAINTING        = 207853,
    SPELL_BONDS_OF_TERROR           = 209034,
    SPELL_BONDS_OF_TERROR_PICK      = 210449,
    SPELL_BONDS_OF_TERROR_PARTNER   = 210451,
    SPELL_CORRUPTION_METEOR_PICK    = 206308,
    SPELL_CORRUPTION_METEOR         = 206341, // missile -> 206369 + 207849
    SPELL_CORRUPTION_METEOR_MARK    = 224508,
    SPELL_NIGHTMARE_INFUSION        = 209443,
    SPELL_CALL_OF_NIGHTMARES        = 205588, // 100 energy
    SPELL_DARK_RUINATION            = 209288,
    SPELL_TAINTED_DISCHARGE_POOL    = 208363,
    SPELL_TAINTED_DISCHARGE         = 208385,
    SPELL_TAINTED_DISCHARGE_REFORM  = 212124,

    // Phase 3
    SPELL_WRITHING_DEEP             = 226194, // 100 energy
    SPELL_NIGHTMARE_BOLT            = 206920,

    // Outro
    SPELL_TELEPORT_TO_THE_EMERALD_DREAM = 225949, // loading-screen teleport to WorldSafeLocs 5859
};

enum XaviusTalks
{
    TALK_AGGRO                      = 0,
    TALK_DREAM                      = 1,
    TALK_WAKE                       = 2,
    TALK_BLADES                     = 3,
    TALK_METEOR                     = 4,
    TALK_KILL                       = 5,
    TALK_WIPE                       = 6,
    TALK_DEATH                      = 7,
    TALK_DEATH_2                    = 8,
    WHISPER_BLADES                  = 9,
    WHISPER_LURKING                 = 10,

    // Dream of Ysera
    TALK_YSERA_DREAM                = 0,

    // Cenarius in the Emerald Dream (the outro)
    TALK_CENARIUS_HEROES            = 0,
    TALK_CENARIUS_CANCER            = 1,
    TALK_CENARIUS_TRIUMPH           = 2,
    TALK_CENARIUS_PASSAGE           = 3,
};

enum XaviusEvents
{
    EVENT_ZONE_PULSE                = 1,
    EVENT_TORMENT_CHECK,
    EVENT_ENERGY,
    EVENT_ABOMINATION,
    EVENT_UNFATHOMABLE,

    // Phase 1
    EVENT_DARKENING_SOUL,
    EVENT_LURKING_ERUPTION,
    EVENT_NIGHTMARE_BLADES,
    EVENT_BLADES_HIT,
    EVENT_MANIFEST_CORRUPTION,

    // Phase 2
    EVENT_BLACKENING_SOUL,
    EVENT_BONDS_OF_TERROR,
    EVENT_CORRUPTION_METEOR,
    EVENT_CALL_OF_NIGHTMARES,
    EVENT_NIGHTMARE_INFUSION,

    // Phase 3
    EVENT_WRITHING_DEEP,
};

enum XaviusPhases
{
    PHASE_ONE                       = 1,
    PHASE_TWO                       = 2,
    PHASE_THREE                     = 3,
};

enum XaviusMisc
{
    NPC_CORRUPTION_HORROR           = 103695,
    NPC_LURKING_TERROR              = 103694,
    NPC_INCONCEIVABLE_HORROR        = 105611,
    NPC_NIGHTMARE_TENTACLE          = 104592,
    NPC_DREAD_ABOMINATION           = 105343,
    NPC_DREAMING_BODY               = 1520050, // custom: the sleeping body a dreamer leaves behind

    ACTION_DREAM                    = 1,
    ACTION_RESET                    = 2,
    ACTION_OUTRO                    = 3,

    DATA_BODY_OWNER                 = 1,
    DATA_TERROR_TARGET              = 2,
};

static constexpr uint32 XaviusMaxEnergy = 100;
static constexpr int32 MaxCorruption = 100;
static constexpr float AbominationRadius = 15.0f;   // calibrate 1: Crushing Shadows' fall-off reaches 0 here
static constexpr float BladesLength = 30.0f;        // calibrate 3
static constexpr float BladesStep = 5.0f;
static constexpr float TerrorSpeed = 2.0f;          // calibrate 8 (yd/s)
static constexpr float TerrorReach = 3.0f;
static constexpr float HorrorWalkSpeed = 1.0f;      // calibrate 5 (yd/s)
static constexpr float HorrorChannelReach = 5.0f;
static constexpr float BondsBreakDistance = 3.0f;
static constexpr uint32 PoolDissipateTicks = 5;     // calibrate 6

// Lurking Eruption after the first (DBM 7.3.31 reads lurkingTimers[count + 1]).
static constexpr std::array<Milliseconds, 4> LurkingTimers = { 20500ms, 41000ms, 20500ms, 20500ms };

static Creature* GetXavius(WorldObject* obj)
{
    InstanceScript* instance = obj->GetInstanceScript();
    return instance ? instance->GetCreature(DATA_XAVIUS) : nullptr;
}

static bool IsValidPlayer(Unit* unit, Creature* boss)
{
    Player* player = unit ? unit->ToPlayer() : nullptr;
    if (!player || !player->IsAlive() || player->IsGameMaster() || player->IsCharmed())
        return false;
    return !boss || !boss->IsAIEnabled() || boss->AI()->IsInBoundary(player);
}

static void AddCorruption(Player* player, int32 amount)
{
    int32 value = std::clamp(player->GetPower(POWER_ALTERNATE_POWER) + amount, 0, MaxCorruption);
    player->SetPower(POWER_ALTERNATE_POWER, value);
}

// 103769 - Xavius
// Timers follow the retail Normal timers in Deadly Boss Mods 7.3.31
// (DBM-EmeraldNightmare/Xavius.lua).
struct boss_xavius : public BossAI
{
    boss_xavius(Creature* creature) : BossAI(creature, DATA_XAVIUS) { }

    void JustAppeared() override
    {
        me->SetMaxPower(POWER_ENERGY, XaviusMaxEnergy); // power is set to 0 in Creature::UpdateMaxPower
        me->SetPower(POWER_ENERGY, 0);
    }

    void ResetState()
    {
        _phase = PHASE_ONE;
        _dream95 = false;
        _dream60 = false;
        _lurkingCount = 0;
        _killYellReady = true;
        _bladeTargets.clear();
        _energy = 0.0f;
        _energyPerSecond = 0.0f;
    }

    void JustEngagedWith(Unit* who) override
    {
        BossAI::JustEngagedWith(who);
        DoZoneInCombat();
        instance->SendEncounterUnit(ENCOUNTER_FRAME_ENGAGE, me, 1);
        Talk(TALK_AGGRO);

        ResetState();
        CastMarker(SPELL_ENERGIZE_START);
        CastMarker(SPELL_ENERGIZE_PHASE_1);
        ApplyTormentToRaid();

        events.SetPhase(PHASE_ONE);
        events.ScheduleEvent(EVENT_ZONE_PULSE, 5s);
        events.ScheduleEvent(EVENT_TORMENT_CHECK, 5s);
        events.ScheduleEvent(EVENT_ENERGY, 1s);
        events.ScheduleEvent(EVENT_ABOMINATION, 10s);
        events.ScheduleEvent(EVENT_UNFATHOMABLE, 5s);
        events.ScheduleEvent(EVENT_DARKENING_SOUL, 7s, 0, PHASE_ONE);
        events.ScheduleEvent(EVENT_LURKING_ERUPTION, 13600ms, 0, PHASE_ONE);
        events.ScheduleEvent(EVENT_NIGHTMARE_BLADES, 18500ms, 0, PHASE_ONE);
        events.ScheduleEvent(EVENT_MANIFEST_CORRUPTION, 58400ms, 0, PHASE_ONE);
    }

    // The hidden casts DBM listens for must reach the client: not "triggered" by the
    // core's definition (TRIGGERED_IGNORE_POWER_COST is not), so SMSG_SPELL_GO goes out.
    void CastMarker(uint32 spellId, Unit* target = nullptr)
    {
        me->CastSpell(target ? target : me, spellId, CastSpellExtraArgs(TRIGGERED_IGNORE_POWER_COST));
    }

    // Cosmetic energy: the bar reads full when the next 100-energy cast comes.
    void RestartEnergy(float secondsToCast)
    {
        _energy = 0.0f;
        _energyPerSecond = float(XaviusMaxEnergy) / std::max(secondsToCast, 1.0f);
        me->SetPower(POWER_ENERGY, 0);
    }

    void ApplyTormentToRaid()
    {
        for (MapReference const& ref : me->GetMap()->GetPlayers())
            if (Player* player = ref.GetSource())
                if (!player->IsGameMaster() && IsInBoundary(player) && !player->HasAura(SPELL_NIGHTMARE_TORMENT))
                    player->CastSpell(player, SPELL_NIGHTMARE_TORMENT, CastSpellExtraArgs(true).SetOriginalCaster(me->GetGUID()));
    }

    void CleanUp()
    {
        instance->SendEncounterUnit(ENCOUNTER_FRAME_DISENGAGE, me);
        me->RemoveAllAreaTriggers();

        // Encounter frames of live Corruption Horrors go before they are despawned.
        for (ObjectGuid const& guid : summons)
            if (Creature* summon = ObjectAccessor::GetCreature(*me, guid))
                if (summon->GetEntry() == NPC_CORRUPTION_HORROR && summon->IsAlive())
                    instance->SendEncounterUnit(ENCOUNTER_FRAME_DISENGAGE, summon);
        summons.DespawnAll();

        // A charmed player is released first (the charm aura's removal does it); the bar goes
        // before Dream Simulacrum so no dreamer's wake-up yells at the end.
        for (uint32 spellId : { SPELL_CORRUPTION_MADNESS, SPELL_DESCENT_INTO_MADNESS, SPELL_NIGHTMARE_TORMENT, SPELL_DREAM_SIMULACRUM,
            SPELL_AWAKENING_CHARGE, SPELL_NIGHTMARE_TORMENT_DECAY, SPELL_INSANITY_LEVEL_1, SPELL_INSANITY_LEVEL_2, SPELL_HYPNOPHOBIA,
            SPELL_DARKENING_SOUL, SPELL_BLACKENING_SOUL, SPELL_BLACKENED, SPELL_NIGHTMARE_BLADES_MARK, SPELL_BONDS_OF_TERROR,
            SPELL_BONDS_OF_TERROR_PARTNER, SPELL_CORRUPTION_METEOR_MARK, SPELL_TAINTED_DISCHARGE, SPELL_TORMENTING_FIXATION })
            instance->DoRemoveAurasDueToSpellOnPlayers(spellId);

        for (MapReference const& ref : me->GetMap()->GetPlayers())
            if (Player* player = ref.GetSource())
                player->SetPower(POWER_ALTERNATE_POWER, 0);
    }

    void EnterEvadeMode(EvadeReason /*why*/) override
    {
        Talk(TALK_WIPE);
        CleanUp();
        if (Creature* ysera = instance->GetCreature(DATA_XAVIUS_DREAM_OF_YSERA))
            ysera->AI()->DoAction(ACTION_RESET);
        _EnterEvadeMode();
        me->SetPower(POWER_ENERGY, 0);
        _DespawnAtEvade();
    }

    void JustDied(Unit* /*killer*/) override
    {
        Talk(TALK_DEATH);
        CleanUp();
        if (Creature* ysera = instance->GetCreature(DATA_XAVIUS_DREAM_OF_YSERA))
            ysera->AI()->DoAction(ACTION_RESET);
        _JustDied();
        // A dead creature's AI is not updated: the second line and the outro go through its
        // event queue.
        Creature* self = me;
        me->m_Events.AddEventAtOffset([self]() { if (self->IsAIEnabled()) self->AI()->Talk(TALK_DEATH_2); }, 4s);

        // The outro (retail kill video, 2026-12-04): 6 s after the kill the raid is sent into the
        // Emerald Dream, where Xavius' corpse lies near the landing and Cenarius speaks.
        GuidVector raid;
        for (MapReference const& ref : me->GetMap()->GetPlayers())
            if (Player* player = ref.GetSource())
                if (!player->IsGameMaster() && IsInBoundary(player))
                    raid.push_back(player->GetGUID());
        me->m_Events.AddEventAtOffset([self, raid]()
        {
            for (ObjectGuid const& guid : raid)
                if (Player* player = ObjectAccessor::GetPlayer(*self, guid))
                {
                    if (player->IsAlive())
                        player->CastSpell(player, SPELL_TELEPORT_TO_THE_EMERALD_DREAM, true);
                    else
                        player->NearTeleportTo(XaviusRoom::DreamLandingX, XaviusRoom::DreamLandingY, XaviusRoom::DreamLandingZ, XaviusRoom::DreamLandingO);
                }
            if (InstanceScript* instance = self->GetInstanceScript())
                if (Creature* cenarius = instance->GetCreature(DATA_XAVIUS_CENARIUS))
                    cenarius->AI()->DoAction(ACTION_OUTRO);
        }, 6s);

        // The corpse follows once the raid has landed (225949 has a 4 s loading delay). A corpse
        // moved into a grid nobody has loaded is put back at its spawn, so the grid is loaded first.
        me->m_Events.AddEventAtOffset([self]()
        {
            self->GetMap()->LoadGrid(XaviusRoom::DreamCorpseX, XaviusRoom::DreamCorpseY);
            self->NearTeleportTo(XaviusRoom::DreamCorpseX, XaviusRoom::DreamCorpseY, XaviusRoom::DreamCorpseZ, self->GetOrientation());
        }, 11s);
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
        summons.Summon(summon);
        switch (summon->GetEntry())
        {
            case NPC_CORRUPTION_HORROR:
                _horrorSummoned = true;
                [[fallthrough]];
            case NPC_INCONCEIVABLE_HORROR:
            case NPC_NIGHTMARE_TENTACLE:
                if (me->IsEngaged())
                    DoZoneInCombat(summon);
                break;
            default:
                break;
        }
    }

    void SummonedCreatureDies(Creature* summon, Unit* /*killer*/) override
    {
        if (summon->GetEntry() == NPC_CORRUPTION_HORROR)
            instance->SendEncounterUnit(ENCOUNTER_FRAME_DISENGAGE, summon);
    }

    Player* PickPlayer(bool skipTank, GuidSet const& except = {})
    {
        Unit* victim = me->GetVictim();
        auto valid = [&](Unit* unit) { return IsValidPlayer(unit, me) && !except.count(unit->GetGUID()); };
        Unit* target = nullptr;
        if (skipTank)
            target = SelectTarget(SelectTargetMethod::Random, 0, [&](Unit* unit) { return unit != victim && valid(unit); });
        if (!target)
            target = SelectTarget(SelectTargetMethod::Random, 0, valid);
        return target ? target->ToPlayer() : nullptr;
    }

    std::vector<Player*> PlayersWith(uint32 auraId)
    {
        std::vector<Player*> players;
        for (MapReference const& ref : me->GetMap()->GetPlayers())
            if (Player* player = ref.GetSource())
                if (IsValidPlayer(player, me) && player->HasAura(auraId))
                    players.push_back(player);
        return players;
    }

    void DamageTaken(Unit* /*attacker*/, uint32& damage, DamageEffectType /*damageType*/, SpellInfo const* /*spellInfo = nullptr*/) override
    {
        if (!me->IsEngaged())
            return;

        // In order when one hit crosses several.
        if (!_dream95 && me->HealthBelowPctDamaged(95, damage))
        {
            _dream95 = true;
            StartDream();
        }
        if (_phase == PHASE_ONE && me->HealthBelowPctDamaged(65, damage))
            StartPhaseTwo();
        if (!_dream60 && me->HealthBelowPctDamaged(60, damage))
        {
            _dream60 = true;
            StartDream();
        }
        if (_phase == PHASE_TWO && me->HealthBelowPctDamaged(30, damage))
            StartPhaseThree();
    }

    void StartDream()
    {
        Talk(TALK_DREAM);
        if (Creature* ysera = instance->GetCreature(DATA_XAVIUS_DREAM_OF_YSERA))
            ysera->AI()->DoAction(ACTION_DREAM);
    }

    void StartPhaseTwo()
    {
        _phase = PHASE_TWO;
        events.SetPhase(PHASE_TWO);
        for (uint32 eventId : { EVENT_DARKENING_SOUL, EVENT_LURKING_ERUPTION, EVENT_NIGHTMARE_BLADES, EVENT_MANIFEST_CORRUPTION })
            events.CancelEvent(eventId);
        me->RemoveAurasDueToSpell(SPELL_ENERGIZE_PHASE_1);
        CastMarker(SPELL_ENERGIZE_PHASE_2);

        events.ScheduleEvent(EVENT_BLACKENING_SOUL, 7s, 0, PHASE_TWO);
        events.ScheduleEvent(EVENT_BONDS_OF_TERROR, 14s, 0, PHASE_TWO);
        events.ScheduleEvent(EVENT_CORRUPTION_METEOR, 21s, 0, PHASE_TWO);
        events.ScheduleEvent(EVENT_CALL_OF_NIGHTMARES, 23s, 0, PHASE_TWO);
        events.ScheduleEvent(EVENT_NIGHTMARE_INFUSION, 30s, 0, PHASE_TWO);
        RestartEnergy(23.0f);
    }

    void StartPhaseThree()
    {
        _phase = PHASE_THREE;
        events.SetPhase(PHASE_THREE);
        for (uint32 eventId : { EVENT_BLACKENING_SOUL, EVENT_BONDS_OF_TERROR, EVENT_CORRUPTION_METEOR, EVENT_CALL_OF_NIGHTMARES, EVENT_NIGHTMARE_INFUSION })
            events.CancelEvent(eventId);
        me->RemoveAurasDueToSpell(SPELL_ENERGIZE_PHASE_2);
        CastMarker(SPELL_ENERGIZE_PHASE_3);

        events.ScheduleEvent(EVENT_NIGHTMARE_INFUSION, 11s, 0, PHASE_THREE);
        events.ScheduleEvent(EVENT_BLACKENING_SOUL, 15s, 0, PHASE_THREE);
        events.ScheduleEvent(EVENT_CORRUPTION_METEOR, 20500ms, 0, PHASE_THREE);
        events.ScheduleEvent(EVENT_NIGHTMARE_BLADES, 30s, 0, PHASE_THREE);
        events.ScheduleEvent(EVENT_WRITHING_DEEP, 20s, 0, PHASE_THREE);
        RestartEnergy(20.0f);
    }

    // Nightmare Blades: two players marked; 4 s later a 30 yd line of hits through both.
    void MarkBlades()
    {
        _bladeTargets.clear();
        CastMarker(SPELL_NIGHTMARE_BLADES_PICK);
        GuidSet picked;
        for (int i = 0; i < 2; ++i)
            if (Player* target = PickPlayer(true, picked))
            {
                picked.insert(target->GetGUID());
                _bladeTargets.push_back(target->GetGUID());
                me->CastSpell(target, SPELL_NIGHTMARE_BLADES_MARK, true);
                Talk(WHISPER_BLADES, target);
            }
        if (!_bladeTargets.empty())
        {
            Talk(TALK_BLADES);
            events.ScheduleEvent(EVENT_BLADES_HIT, 4s);
        }
    }

    void StrikeBlades()
    {
        std::vector<Position> marks;
        for (ObjectGuid const& guid : _bladeTargets)
            if (Player* player = ObjectAccessor::GetPlayer(*me, guid))
                marks.push_back(player->GetPosition());
        _bladeTargets.clear();
        if (marks.empty())
            return;

        // Centred between the two marks along the line through both; one mark: from Xavius through it.
        Position centre = marks[0];
        float angle = me->GetAbsoluteAngle(&marks[0]);
        if (marks.size() > 1)
        {
            centre = Position((marks[0].GetPositionX() + marks[1].GetPositionX()) / 2.0f,
                (marks[0].GetPositionY() + marks[1].GetPositionY()) / 2.0f, marks[0].GetPositionZ());
            if (marks[0].GetExactDist2d(marks[1]) > 0.5f)
                angle = marks[0].GetAbsoluteAngle(&marks[1]);
        }

        for (float offset = -BladesLength / 2.0f; offset <= BladesLength / 2.0f + 0.01f; offset += BladesStep)
        {
            Position spot(centre.GetPositionX() + offset * std::cos(angle), centre.GetPositionY() + offset * std::sin(angle), XaviusRoom::FloorZ);
            me->CastSpell(spot, SPELL_NIGHTMARE_BLADES_HIT, true);
        }
    }

    void LurkingEruption()
    {
        CastMarker(SPELL_LURKING_ERUPTION_PICK);
        if (Player* target = PickPlayer(false))
        {
            Talk(WHISPER_LURKING, target);
            // The data's missile (208237, 2 yd/s from Xavius) is skipped: the eruption lands on the
            // player at once (calibrate).
            me->CastSpell(target, SPELL_LURKING_ERUPTION, true);
        }
    }

    void ManifestCorruption()
    {
        _horrorSummoned = false;
        me->CastSpell(me, SPELL_MANIFEST_CORRUPTION, CastSpellExtraArgs(TRIGGERED_IGNORE_POWER_COST));
        // 210264 summons at DEST_NEARBY_ENTRY (conditions: Xavius). If that finds nothing on this
        // core, the Horror is summoned by hand at the same spot.
        scheduler.Schedule(1s, [this](TaskContext)
        {
            if (!_horrorSummoned && me->IsEngaged())
                me->SummonCreature(NPC_CORRUPTION_HORROR, me->GetNearPosition(XaviusRoom::CorruptionHorrorDistance, 0.0f), TEMPSUMMON_MANUAL_DESPAWN);
        });
    }

    void BondsOfTerror()
    {
        // Nobody already bound (as the first player or the partner) is picked again.
        GuidSet bound;
        for (uint32 spellId : { SPELL_BONDS_OF_TERROR, SPELL_BONDS_OF_TERROR_PARTNER })
            for (Player* player : PlayersWith(spellId))
                bound.insert(player->GetGUID());
        Player* first = PickPlayer(true, bound);
        if (!first)
            return;
        // 209034 force-casts 210449 on the target, which picks the partner (spell script).
        me->CastSpell(first, SPELL_BONDS_OF_TERROR, false);
    }

    void CorruptionMeteor()
    {
        CastMarker(SPELL_CORRUPTION_METEOR_PICK);
        if (Player* target = PickPlayer(true))
        {
            Talk(TALK_METEOR);
            me->CastSpell(target, SPELL_CORRUPTION_METEOR_MARK, true);
            CastMarker(SPELL_CORRUPTION_METEOR, target);
        }
    }

    Position EdgeSpot(float angleOffset, float distance) const
    {
        Position home = me->GetHomePosition();
        float angle = home.GetOrientation() + angleOffset;
        return Position(home.GetPositionX() + distance * std::cos(angle), home.GetPositionY() + distance * std::sin(angle),
            XaviusRoom::FloorZ, Position::NormalizeOrientation(angle + float(M_PI)));
    }

    void CallOfNightmares()
    {
        me->SetPower(POWER_ENERGY, XaviusMaxEnergy);
        CastMarker(SPELL_CALL_OF_NIGHTMARES);
        RestartEnergy(40.0f);
        // Two Inconceivable Horrors from two of four edge spots (calibrate 5).
        std::array<float, 4> angles = { float(M_PI) / 2.0f, -float(M_PI) / 2.0f, float(M_PI) * 0.75f, -float(M_PI) * 0.75f };
        Trinity::Containers::RandomShuffle(angles);
        for (int i = 0; i < 2; ++i)
            me->SummonCreature(NPC_INCONCEIVABLE_HORROR, EdgeSpot(angles[i], XaviusRoom::HorrorEdgeDistance), TEMPSUMMON_MANUAL_DESPAWN);
    }

    void WrithingDeep()
    {
        me->SetPower(POWER_ENERGY, XaviusMaxEnergy);
        CastMarker(SPELL_WRITHING_DEEP); // its four 209464 triggers are replaced by the summons below
        RestartEnergy(20.0f);
        for (int i = 0; i < 4; ++i)
        {
            float angle = float(M_PI) / 4.0f + i * float(M_PI) / 2.0f;
            scheduler.Schedule(Milliseconds(200 * i), [this, angle](TaskContext)
            {
                if (me->IsEngaged())
                    me->SummonCreature(NPC_NIGHTMARE_TENTACLE, EdgeSpot(angle, XaviusRoom::TentacleDistance), TEMPSUMMON_MANUAL_DESPAWN);
            });
        }
    }

    // 33+: a Dread Abomination's zone under a random player with Insanity Level 1.
    void SpawnAbomination()
    {
        std::vector<Player*> players = PlayersWith(SPELL_INSANITY_LEVEL_1);
        if (players.empty())
            return;
        Player* target = Trinity::Containers::SelectRandomContainerElement(players);
        me->SummonCreature(NPC_DREAD_ABOMINATION, target->GetPosition(), TEMPSUMMON_TIMED_DESPAWN, 6s);
    }

    // 66+: a small zone near each player with Insanity Level 2, erupting after 2 s.
    void SpawnUnfathomable()
    {
        for (Player* player : PlayersWith(SPELL_INSANITY_LEVEL_2))
        {
            float angle = frand(0.0f, 2.0f * float(M_PI));
            float dist = frand(0.0f, 20.0f);
            Position spot(player->GetPositionX() + dist * std::cos(angle), player->GetPositionY() + dist * std::sin(angle), XaviusRoom::FloorZ);
            scheduler.Schedule(2s, [this, spot](TaskContext)
            {
                if (me->IsEngaged())
                    me->CastSpell(spot, SPELL_UNFATHOMABLE_REALITY, true);
            });
        }
    }

    // Corruption: Madness at the end of Descent into Madness. Fallback (user ruling
    // 2026-12-03): a player the charm does not take dies instead.
    void Madden(Player* player)
    {
        if (!player->IsAlive() || !me->IsEngaged())
            return;
        me->CastSpell(player, SPELL_CORRUPTION_MADNESS, true);
        ObjectGuid guid = player->GetGUID();
        scheduler.Schedule(500ms, [this, guid](TaskContext)
        {
            Player* target = ObjectAccessor::GetPlayer(*me, guid);
            if (target && target->IsAlive() && !target->IsCharmed())
            {
                target->RemoveAurasDueToSpell(SPELL_CORRUPTION_MADNESS);
                Unit::Kill(me, target);
            }
        });
    }

    void SetGUID(ObjectGuid const& guid, int32 id) override
    {
        if (id != SPELL_DESCENT_INTO_MADNESS)
            return;
        if (Player* player = ObjectAccessor::GetPlayer(*me, guid))
            Madden(player);
    }

    void UpdateAI(uint32 diff) override
    {
        scheduler.Update(diff);

        if (!UpdateVictim())
            return;

        events.Update(diff);

        while (uint32 eventId = events.ExecuteEvent())
        {
            // Xavius' own casts wait out Nightmare Infusion's 1.5 s cast (a non-triggered
            // cast would fail with "spell in progress"); the bookkeeping events do not.
            switch (eventId)
            {
                case EVENT_ZONE_PULSE:
                case EVENT_TORMENT_CHECK:
                case EVENT_ENERGY:
                case EVENT_ABOMINATION:
                case EVENT_UNFATHOMABLE:
                case EVENT_BLADES_HIT:
                    break;
                default:
                    if (me->HasUnitState(UNIT_STATE_CASTING))
                    {
                        events.Repeat(200ms);
                        continue;
                    }
                    break;
            }

            switch (eventId)
            {
                case EVENT_ZONE_PULSE:
                    DoZoneInCombat();
                    events.Repeat(5s);
                    break;
                case EVENT_TORMENT_CHECK:
                    // Players who arrive late or run back after a release get the bar again.
                    ApplyTormentToRaid();
                    events.Repeat(5s);
                    break;
                case EVENT_ENERGY:
                    if (_phase != PHASE_ONE)
                    {
                        _energy = std::min(_energy + _energyPerSecond, float(XaviusMaxEnergy));
                        me->SetPower(POWER_ENERGY, int32(_energy));
                    }
                    events.Repeat(1s);
                    break;
                case EVENT_ABOMINATION:
                    SpawnAbomination();
                    events.Repeat(10s);
                    break;
                case EVENT_UNFATHOMABLE:
                    SpawnUnfathomable();
                    events.Repeat(5s);
                    break;
                case EVENT_DARKENING_SOUL:
                    if (Unit* victim = me->GetVictim())
                        me->CastSpell(victim, SPELL_DARKENING_SOUL, false);
                    events.Repeat(7s);
                    break;
                case EVENT_LURKING_ERUPTION:
                    LurkingEruption();
                    events.Repeat(LurkingTimers[std::min<size_t>(_lurkingCount++, LurkingTimers.size() - 1)]);
                    break;
                case EVENT_NIGHTMARE_BLADES:
                    MarkBlades();
                    events.Repeat(_phase == PHASE_THREE ? 30s : 15700ms);
                    break;
                case EVENT_BLADES_HIT:
                    StrikeBlades();
                    break;
                case EVENT_MANIFEST_CORRUPTION:
                    ManifestCorruption();
                    events.Repeat(82500ms);
                    break;
                case EVENT_BLACKENING_SOUL:
                    if (Unit* victim = me->GetVictim())
                        me->CastSpell(victim, SPELL_BLACKENING_SOUL, false);
                    events.Repeat(7200ms);
                    break;
                case EVENT_BONDS_OF_TERROR:
                    BondsOfTerror();
                    events.Repeat(14100ms);
                    break;
                case EVENT_CORRUPTION_METEOR:
                    CorruptionMeteor();
                    events.Repeat(_phase == PHASE_THREE ? 35s : 28s);
                    break;
                case EVENT_CALL_OF_NIGHTMARES:
                    CallOfNightmares();
                    events.Repeat(40s);
                    break;
                case EVENT_NIGHTMARE_INFUSION:
                    me->CastSpell(me, SPELL_NIGHTMARE_INFUSION, false);
                    events.Repeat(_phase == PHASE_THREE ? 31500ms : 61500ms);
                    break;
                case EVENT_WRITHING_DEEP:
                    WrithingDeep();
                    events.Repeat(20s);
                    break;
                default:
                    break;
            }
        }
    }

private:
    uint8 _phase = PHASE_ONE;
    bool _dream95 = false;
    bool _dream60 = false;
    bool _killYellReady = true;
    bool _horrorSummoned = false;
    size_t _lurkingCount = 0;
    GuidVector _bladeTargets;
    float _energy = 0.0f;
    float _energyPerSecond = 0.0f;
};

// 105245 - Dream of Ysera
// Friendly and passive. At 95% and 60% she puts half of the living players (rounded up)
// to sleep: each leaves a body with their look and fights on as a Dream Simulacrum.
struct npc_xavius_dream_of_ysera : public ScriptedAI
{
    npc_xavius_dream_of_ysera(Creature* creature) : ScriptedAI(creature) { }

    void JustAppeared() override
    {
        me->SetReactState(REACT_PASSIVE);
        me->SetUnitFlag(UNIT_FLAG_UNINTERACTIBLE);
    }

    void DoAction(int32 action) override
    {
        switch (action)
        {
            case ACTION_DREAM:
                Dream();
                break;
            case ACTION_RESET:
                _summons.DespawnAll();
                _dreamed.clear();
                break;
            default:
                break;
        }
    }

    void Dream()
    {
        Creature* xavius = GetXavius(me);
        std::vector<Player*> candidates;
        uint32 living = 0;
        for (MapReference const& ref : me->GetMap()->GetPlayers())
            if (Player* player = ref.GetSource())
                if (IsValidPlayer(player, xavius))
                {
                    ++living;
                    // Each player dreams once (Hypnophobia); _dreamed also covers a second Dream in
                    // the same tick, before the first one's auras have landed.
                    if (!_dreamed.count(player->GetGUID()) && !player->HasAura(SPELL_HYPNOPHOBIA) && !player->HasAura(SPELL_DREAM_SIMULACRUM))
                        candidates.push_back(player);
                }

        if (candidates.empty())
            return;

        Talk(TALK_YSERA_DREAM);
        Trinity::Containers::RandomShuffle(candidates);
        size_t count = std::min<size_t>(candidates.size(), (living + 1) / 2);
        for (size_t i = 0; i < count; ++i)
        {
            Player* player = candidates[i];
            _dreamed.insert(player->GetGUID());
            if (Creature* body = me->SummonCreature(NPC_DREAMING_BODY, player->GetPosition(), TEMPSUMMON_MANUAL_DESPAWN))
            {
                _summons.Summon(body);
                body->AI()->SetGUID(player->GetGUID(), DATA_BODY_OWNER);
                player->CastSpell(body, SPELL_DREAMING_APPEARANCE, true);
            }
        }
    }

    void SummonedCreatureDespawn(Creature* summon) override
    {
        _summons.Despawn(summon);
    }

    void UpdateAI(uint32 /*diff*/) override { }

private:
    SummonList _summons{ me };
    GuidSet _dreamed;
};

// 106912 - Cenarius (cleansed, in the Emerald Dream)
// The outro: once the raid lands in the Dream he speaks from his dais, at the times of the
// retail kill video (lines at 20, 28, 45 and 54 s after the port). Once per instance.
struct npc_xavius_cenarius : public ScriptedAI
{
    npc_xavius_cenarius(Creature* creature) : ScriptedAI(creature) { }

    void JustAppeared() override
    {
        me->SetReactState(REACT_PASSIVE);
    }

    void DoAction(int32 action) override
    {
        if (action != ACTION_OUTRO || _outroDone)
            return;

        _outroDone = true;
        _scheduler.Schedule(20s, [this](TaskContext) { Talk(TALK_CENARIUS_HEROES); });
        _scheduler.Schedule(28s, [this](TaskContext) { Talk(TALK_CENARIUS_CANCER); });
        _scheduler.Schedule(45s, [this](TaskContext) { Talk(TALK_CENARIUS_TRIUMPH); });
        _scheduler.Schedule(54s, [this](TaskContext) { Talk(TALK_CENARIUS_PASSAGE); });
    }

    void UpdateAI(uint32 diff) override
    {
        _scheduler.Update(diff);
    }

private:
    TaskScheduler _scheduler;
    bool _outroDone = false;
};

// 1520050 - Dreaming Body (custom)
// Wears its dreamer's look (206002) and stays until the dreamer wakes (Dream Simulacrum gone).
struct npc_xavius_dreaming_body : public ScriptedAI
{
    npc_xavius_dreaming_body(Creature* creature) : ScriptedAI(creature) { }

    void JustAppeared() override
    {
        me->SetReactState(REACT_PASSIVE);
        me->SetUnitFlag(UNIT_FLAG_UNINTERACTIBLE);
        me->SetStandState(UNIT_STAND_STATE_SLEEP);
        _scheduler.Schedule(1s, [this](TaskContext task)
        {
            Player* owner = ObjectAccessor::GetPlayer(*me, _owner);
            if (!owner || (!owner->HasAura(SPELL_DREAM_SIMULACRUM) && !owner->HasAura(SPELL_AWAKENING_CHARGE)))
            {
                me->DespawnOrUnsummon(1s);
                return;
            }
            task.Repeat(1s);
        });
    }

    void SetGUID(ObjectGuid const& guid, int32 id) override
    {
        if (id == DATA_BODY_OWNER)
            _owner = guid;
    }

    void UpdateAI(uint32 diff) override
    {
        _scheduler.Update(diff);
    }

private:
    TaskScheduler _scheduler;
    ObjectGuid _owner;
};

static Creature* FindBody(Player* player)
{
    std::list<Creature*> bodies;
    player->GetCreatureListWithEntryInGrid(bodies, NPC_DREAMING_BODY, 500.0f);
    for (Creature* body : bodies)
        if (body->IsAIEnabled() && body->HasAura(SPELL_DREAMING_APPEARANCE, player->GetGUID()))
            return body;
    return nullptr;
}

// Wakes a dreaming player: the charge to the body (206103 -> 207634), Corruption to 0.
static void WakeDreamer(Player* player)
{
    if (player->HasAura(SPELL_AWAKENING_CHARGE))
        return;

    Creature* body = FindBody(player);
    if (!body)
    {
        // No body (gone or never made): the player wakes where they stand. Deferred, since this
        // may run inside Dream Simulacrum's own absorb handler.
        player->m_Events.AddEventAtOffset([player]()
        {
            if (!player->HasAura(SPELL_DREAM_SIMULACRUM))
                return;
            player->RemoveAurasDueToSpell(SPELL_DREAM_SIMULACRUM);
            player->CastSpell(player, SPELL_HYPNOPHOBIA, true);
        }, 1ms);
        return;
    }

    player->CastSpell(body, SPELL_AWAKENING_CHARGE, true);

    // Without a navmesh in the Rift the charge may not arrive: the wake-up lands anyway.
    // (206103's 5 s aura guards against a second wake-up meanwhile.)
    ObjectGuid bodyGuid = body->GetGUID();
    player->m_Events.AddEventAtOffset([player, bodyGuid]()
    {
        if (!player->HasAura(SPELL_DREAM_SIMULACRUM))
            return;
        if (Creature* target = ObjectAccessor::GetCreature(*player, bodyGuid))
            player->CastSpell(target, SPELL_AWAKENING_FROM_THE_DREAM, true);
        else
        {
            player->RemoveAurasDueToSpell(SPELL_DREAM_SIMULACRUM);
            player->RemoveAurasDueToSpell(SPELL_AWAKENING_CHARGE);
            player->CastSpell(player, SPELL_HYPNOPHOBIA, true);
        }
    }, 3s);
}

// 189960 - Nightmare Torment
// The 0.25 s tick applies the thresholds: 33 Insanity Level 1, 66 Insanity Level 2,
// 100 Descent into Madness (a dreaming player wakes instead).
class spell_xavius_nightmare_torment : public AuraScript
{
    void HandleTick(AuraEffect const* /*aurEff*/)
    {
        Player* player = GetTarget()->ToPlayer();
        if (!player)
            return;

        // The aura is saved with the character: one that outlives the fight (a logout during
        // the pull, the wipe or the kill) goes at the first tick outside it.
        Creature* xavius = GetXavius(player);
        if (!xavius || !xavius->IsAlive() || !xavius->IsEngaged())
        {
            Remove();
            return;
        }

        if (!player->IsAlive())
            return;

        // The Normal decay (226227) is removed on leaving and entering the world.
        if (!player->HasAura(SPELL_NIGHTMARE_TORMENT_DECAY))
            player->CastSpell(player, SPELL_NIGHTMARE_TORMENT_DECAY, CastSpellExtraArgs(true).SetOriginalCaster(xavius->GetGUID()));

        int32 corruption = player->GetPower(POWER_ALTERNATE_POWER);
        Toggle(player, SPELL_INSANITY_LEVEL_1, corruption >= 33);
        Toggle(player, SPELL_INSANITY_LEVEL_2, corruption >= 66);

        if (corruption >= MaxCorruption && !player->HasAura(SPELL_DESCENT_INTO_MADNESS) && !player->HasAura(SPELL_CORRUPTION_MADNESS))
        {
            if (player->HasAura(SPELL_DREAM_SIMULACRUM))
                WakeDreamer(player);
            else
                player->CastSpell(player, SPELL_DESCENT_INTO_MADNESS, true);
        }
    }

    static void Toggle(Player* player, uint32 spellId, bool on)
    {
        bool has = player->HasAura(spellId);
        if (on && !has)
            player->CastSpell(player, spellId, true);
        else if (!on && has)
            player->RemoveAurasDueToSpell(spellId);
    }

    void HandleRemove(AuraEffect const* /*aurEff*/, AuraEffectHandleModes /*mode*/)
    {
        Unit* target = GetTarget();
        for (uint32 spellId : { SPELL_INSANITY_LEVEL_1, SPELL_INSANITY_LEVEL_2, SPELL_NIGHTMARE_TORMENT_DECAY })
            target->RemoveAurasDueToSpell(spellId);
        target->SetPower(POWER_ALTERNATE_POWER, 0);
    }

    // Effect 2 is a 2,147,000,064 heal absorb in the data; taken as is it would block every
    // heal on the raid for the whole fight. Nothing is absorbed.
    void HandleHealAbsorb(AuraEffect* /*aurEff*/, HealInfo& /*healInfo*/, uint32& absorbAmount)
    {
        absorbAmount = 0;
    }

    void Register() override
    {
        OnEffectAbsorbHeal += AuraEffectAbsorbHealFn(spell_xavius_nightmare_torment::HandleHealAbsorb, EFFECT_2);
        OnEffectPeriodic += AuraEffectPeriodicFn(spell_xavius_nightmare_torment::HandleTick, EFFECT_1, SPELL_AURA_PERIODIC_DUMMY);
        AfterEffectRemove += AuraEffectRemoveFn(spell_xavius_nightmare_torment::HandleRemove, EFFECT_0, SPELL_AURA_ENABLE_ALT_POWER, AURA_EFFECT_HANDLE_REAL);
    }
};

// 208431 - Corruption: Descent into Madness
// On expiry Xavius charms the player (Corruption: Madness).
class spell_xavius_descent_into_madness : public AuraScript
{
    void HandleRemove(AuraEffect const* /*aurEff*/, AuraEffectHandleModes /*mode*/)
    {
        if (GetTargetApplication()->GetRemoveMode() != AURA_REMOVE_BY_EXPIRE)
            return;
        if (Creature* xavius = GetXavius(GetTarget()))
            if (xavius->IsAIEnabled())
                xavius->AI()->SetGUID(GetTarget()->GetGUID(), SPELL_DESCENT_INTO_MADNESS);
    }

    void Register() override
    {
        AfterEffectRemove += AuraEffectRemoveFn(spell_xavius_descent_into_madness::HandleRemove, EFFECT_0, SPELL_AURA_MOD_DAMAGE_PERCENT_DONE, AURA_EFFECT_HANDLE_REAL);
    }
};

// 206005 - Dream Simulacrum
// The simulacrum "dies" once it has absorbed the player's maximum health; then, or at
// the 180 s expiry, the player wakes at the body.
class spell_xavius_dream_simulacrum : public AuraScript
{
    void HandleAbsorb(AuraEffect* /*aurEff*/, DamageInfo& dmgInfo, uint32& absorbAmount)
    {
        Player* player = GetTarget()->ToPlayer();
        if (!player)
            return;
        absorbAmount = dmgInfo.GetDamage();
        _absorbed += absorbAmount;
        if (_absorbed >= player->GetMaxHealth())
            WakeDreamer(player);
    }

    void HandleRemove(AuraEffect const* /*aurEff*/, AuraEffectHandleModes /*mode*/)
    {
        Player* player = GetTarget()->ToPlayer();
        if (!player)
            return;

        AuraRemoveMode mode = GetTargetApplication()->GetRemoveMode();
        if (mode == AURA_REMOVE_BY_EXPIRE)
        {
            // The aura is already gone: the wake-up teleports straight to the body.
            if (Creature* body = FindBody(player))
                player->CastSpell(body, SPELL_AWAKENING_FROM_THE_DREAM, true);
            else
                player->CastSpell(player, SPELL_HYPNOPHOBIA, true);
        }

        if (mode == AURA_REMOVE_BY_EXPIRE || mode == AURA_REMOVE_BY_DEFAULT)
        {
            // Waking clears the Corruption (the encounter's end removes the bar anyway).
            if (player->HasAura(SPELL_NIGHTMARE_TORMENT))
            {
                player->SetPower(POWER_ALTERNATE_POWER, 0);
                player->RemoveAurasDueToSpell(SPELL_DESCENT_INTO_MADNESS);
                if (Creature* xavius = GetXavius(player))
                    if (xavius->IsAlive() && xavius->IsEngaged())
                        xavius->AI()->Talk(TALK_WAKE);
            }
        }
    }

    void Register() override
    {
        OnEffectAbsorb += AuraEffectAbsorbFn(spell_xavius_dream_simulacrum::HandleAbsorb, EFFECT_0);
        AfterEffectRemove += AuraEffectRemoveFn(spell_xavius_dream_simulacrum::HandleRemove, EFFECT_0, SPELL_AURA_SCHOOL_ABSORB, AURA_EFFECT_HANDLE_REAL);
    }

    uint64 _absorbed = 0;
};

// 206651 - Darkening Soul, 209158 - Blackening Soul
// A dispel: the dispelled player blasts nearby allies, the dispeller gains 25 Corruption;
// Blackening also leaves the player Blackened.
template<uint32 TaintingSpell, bool Blackening>
class spell_xavius_soul : public AuraScript
{
    void HandleDispel(DispelInfo* dispelInfo)
    {
        Unit* target = GetUnitOwner();
        target->CastSpell(target, SPELL_DARKENED_DISCHARGE, true);
        if (Blackening)
            target->CastSpell(target, SPELL_BLACKENED, true);
        if (Unit* dispeller = Object::ToUnit(dispelInfo->GetDispeller()))
            dispeller->CastSpell(dispeller, TaintingSpell, true);
    }

    void Register() override
    {
        AfterDispel += AuraDispelFn(spell_xavius_soul::HandleDispel);
    }
};

// 209000 - Nightmare Blades, 208322 - Lurking Eruption, 206308 - Corruption Meteor
// The pick dummies DBM keys on: Xavius picks the players himself, the casts hit nobody.
class spell_xavius_pick_dummy : public SpellScript
{
    void ClearTargets(std::list<WorldObject*>& targets)
    {
        targets.clear();
    }

    void Register() override
    {
        OnObjectAreaTargetSelect += SpellObjectAreaTargetSelectFn(spell_xavius_pick_dummy::ClearTargets, EFFECT_ALL, TARGET_UNIT_SRC_AREA_ENEMY);
    }
};

// 226194 - Writhing Deep
// The tentacles are summoned by Xavius at their spots; the four DB-position triggers are not used.
class spell_xavius_writhing_deep : public SpellScript
{
    void PreventTrigger(SpellEffIndex effIndex)
    {
        PreventHitDefaultEffect(effIndex);
    }

    void Register() override
    {
        OnEffectHit += SpellEffectFn(spell_xavius_writhing_deep::PreventTrigger, EFFECT_ALL, SPELL_EFFECT_TRIGGER_SPELL);
    }
};

// 208860 - Corruption: Crushing Shadows
// "Less damage further from the centre": linear to 0 at 15 yd (calibrate 1).
class spell_xavius_crushing_shadows : public SpellScript
{
    void FilterTargets(std::list<WorldObject*>& targets)
    {
        WorldLocation const* dest = GetExplTargetDest();
        if (!dest)
            return;
        targets.remove_if([dest](WorldObject* target) { return target->GetExactDist2d(dest) > AbominationRadius; });
    }

    void ReduceDamage(SpellEffIndex /*effIndex*/)
    {
        WorldLocation const* dest = GetExplTargetDest();
        Unit* target = GetHitUnit();
        if (!dest || !target)
            return;
        float factor = 1.0f - std::clamp(target->GetExactDist2d(dest) / AbominationRadius, 0.0f, 1.0f);
        SetHitDamage(int32(GetHitDamage() * factor));
    }

    void Register() override
    {
        OnObjectAreaTargetSelect += SpellObjectAreaTargetSelectFn(spell_xavius_crushing_shadows::FilterTargets, EFFECT_0, TARGET_UNIT_DEST_AREA_ENEMY);
        OnEffectHitTarget += SpellEffectFn(spell_xavius_crushing_shadows::ReduceDamage, EFFECT_0, SPELL_EFFECT_SCHOOL_DAMAGE);
    }
};

// 206369 - Corruption Meteor (damage), 207849 - Corruption Meteor (40 Corruption)
// Both are split among the players hit.
class spell_xavius_corruption_meteor_split : public SpellScript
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

    void SplitCorruption(SpellEffIndex effIndex)
    {
        PreventHitDefaultEffect(effIndex);
        if (Player* player = Object::ToPlayer(GetHitUnit()))
            AddCorruption(player, int32(std::ceil(float(GetEffectValue()) / float(_count))));
    }

    void Register() override
    {
        if (m_scriptSpellId == 206369)
        {
            OnObjectAreaTargetSelect += SpellObjectAreaTargetSelectFn(spell_xavius_corruption_meteor_split::CountTargets, EFFECT_0, TARGET_UNIT_DEST_AREA_ENEMY);
            OnEffectHitTarget += SpellEffectFn(spell_xavius_corruption_meteor_split::SplitDamage, EFFECT_0, SPELL_EFFECT_SCHOOL_DAMAGE);
        }
        else
        {
            OnObjectAreaTargetSelect += SpellObjectAreaTargetSelectFn(spell_xavius_corruption_meteor_split::CountTargets, EFFECT_0, TARGET_UNIT_DEST_AREA_ENEMY);
            OnEffectHitTarget += SpellEffectFn(spell_xavius_corruption_meteor_split::SplitCorruption, EFFECT_0, SPELL_EFFECT_ENERGIZE);
        }
    }

    uint32 _count = 1;
};

// 210449 - Bonds of Terror (partner pick)
// The tethered player's partner: one other player, never the player themself.
class spell_xavius_bonds_of_terror_pick : public SpellScript
{
    void FilterTargets(std::list<WorldObject*>& targets)
    {
        Unit* caster = GetCaster();
        Creature* xavius = caster ? GetXavius(caster) : nullptr;
        targets.remove_if([caster, xavius](WorldObject* target)
        {
            return target == caster || !IsValidPlayer(target->ToUnit(), xavius)
                || target->ToUnit()->HasAura(SPELL_BONDS_OF_TERROR_PARTNER) || target->ToUnit()->HasAura(SPELL_BONDS_OF_TERROR);
        });
        if (targets.size() > 1)
            Trinity::Containers::RandomResize(targets, 1);
        if (targets.empty() && caster)
            caster->RemoveAurasDueToSpell(SPELL_BONDS_OF_TERROR); // nobody to be bound to
    }

    void HandleDummy(SpellEffIndex /*effIndex*/)
    {
        if (Unit* caster = GetCaster())
            if (Unit* target = GetHitUnit())
                caster->CastSpell(target, SPELL_BONDS_OF_TERROR_PARTNER, true);
    }

    void Register() override
    {
        OnObjectAreaTargetSelect += SpellObjectAreaTargetSelectFn(spell_xavius_bonds_of_terror_pick::FilterTargets, EFFECT_0, TARGET_UNIT_SRC_AREA_ALLY);
        OnEffectHitTarget += SpellEffectFn(spell_xavius_bonds_of_terror_pick::HandleDummy, EFFECT_0, SPELL_EFFECT_DUMMY);
    }
};

// 210451 - Bonds of Terror (on the partner; its caster carries 209034)
// Both bonds break once the two stand within 3 yd, or when either is gone.
class spell_xavius_bonds_of_terror_partner : public AuraScript
{
    void HandleTick(AuraEffect const* /*aurEff*/)
    {
        Unit* partner = GetTarget();
        Unit* first = GetCaster();
        if (!first || !first->IsAlive() || !partner->IsAlive() || !first->HasAura(SPELL_BONDS_OF_TERROR)
            || first->GetExactDist2d(partner) <= BondsBreakDistance)
        {
            if (first)
                first->RemoveAurasDueToSpell(SPELL_BONDS_OF_TERROR);
            Remove();
        }
    }

    void HandleRemove(AuraEffect const* /*aurEff*/, AuraEffectHandleModes /*mode*/)
    {
        if (Unit* first = GetCaster())
            first->RemoveAurasDueToSpell(SPELL_BONDS_OF_TERROR);
    }

    void Register() override
    {
        OnEffectPeriodic += AuraEffectPeriodicFn(spell_xavius_bonds_of_terror_partner::HandleTick, EFFECT_0, SPELL_AURA_PERIODIC_DAMAGE);
        AfterEffectRemove += AuraEffectRemoveFn(spell_xavius_bonds_of_terror_partner::HandleRemove, EFFECT_0, SPELL_AURA_PERIODIC_DAMAGE, AURA_EFFECT_HANDLE_REAL);
    }
};

// 209034 - Bonds of Terror (on the first player)
// Without a partner (alone in the room) the bond goes at the first tick.
class spell_xavius_bonds_of_terror : public AuraScript
{
    void HandleTick(AuraEffect const* /*aurEff*/)
    {
        Unit* target = GetTarget();
        bool bound = false;
        for (MapReference const& ref : target->GetMap()->GetPlayers())
            if (Player* player = ref.GetSource())
                if (player->HasAura(SPELL_BONDS_OF_TERROR_PARTNER, target->GetGUID()))
                    bound = true;
        if (!bound)
            Remove();
    }

    void Register() override
    {
        OnEffectPeriodic += AuraEffectPeriodicFn(spell_xavius_bonds_of_terror::HandleTick, EFFECT_0, SPELL_AURA_PERIODIC_DAMAGE);
    }
};

// 103695 - Corruption Horror
// Framed; Tormenting Swipe 10 s then every 10 s, Corrupting Nova 14.5 s then every 20 s.
struct npc_xavius_corruption_horror : public ScriptedAI
{
    npc_xavius_corruption_horror(Creature* creature) : ScriptedAI(creature) { }

    void JustAppeared() override
    {
        if (InstanceScript* instance = me->GetInstanceScript())
            instance->SendEncounterUnit(ENCOUNTER_FRAME_ENGAGE, me, 2);
        _events.ScheduleEvent(EVENT_MANIFEST_CORRUPTION, 10s);   // Swipe
        _events.ScheduleEvent(EVENT_DARKENING_SOUL, 14500ms);    // Nova
    }

    void JustDied(Unit* /*killer*/) override
    {
        if (InstanceScript* instance = me->GetInstanceScript())
            instance->SendEncounterUnit(ENCOUNTER_FRAME_DISENGAGE, me);
    }

    void UpdateAI(uint32 diff) override
    {
        if (!UpdateVictim())
            return;

        _events.Update(diff);
        if (me->HasUnitState(UNIT_STATE_CASTING))
            return;

        while (uint32 eventId = _events.ExecuteEvent())
        {
            switch (eventId)
            {
                case EVENT_MANIFEST_CORRUPTION:
                    if (Unit* victim = me->GetVictim())
                        me->CastSpell(victim, SPELL_TORMENTING_SWIPE, false);
                    _events.Repeat(10s);
                    break;
                case EVENT_DARKENING_SOUL:
                    me->CastSpell(me, SPELL_CORRUPTING_NOVA, false);
                    _events.Repeat(20s);
                    break;
                default:
                    break;
            }
        }
    }

private:
    EventMap _events;
};

// 103694 - Lurking Terror
// Unkillable; fixates a random player and walks to them; on contact 20 Corruption and a hit.
struct npc_xavius_lurking_terror : public ScriptedAI
{
    npc_xavius_lurking_terror(Creature* creature) : ScriptedAI(creature) { }

    void JustAppeared() override
    {
        me->SetReactState(REACT_PASSIVE);
        me->SetUnitFlag(UNIT_FLAG_UNINTERACTIBLE);
        me->SetSpeedRate(MOVE_RUN, TerrorSpeed / baseMoveSpeed[MOVE_RUN]);
        me->SetSpeedRate(MOVE_WALK, TerrorSpeed / baseMoveSpeed[MOVE_WALK]);

        Creature* xavius = GetXavius(me);
        std::vector<Player*> players;
        for (MapReference const& ref : me->GetMap()->GetPlayers())
            if (Player* player = ref.GetSource())
                if (IsValidPlayer(player, xavius))
                    players.push_back(player);
        if (players.empty())
        {
            me->DespawnOrUnsummon();
            return;
        }

        Player* target = Trinity::Containers::SelectRandomContainerElement(players);
        _target = target->GetGUID();
        me->CastSpell(target, SPELL_TORMENTING_FIXATION, true);

        _scheduler.Schedule(1s, [this](TaskContext task) // rises, then walks
        {
            Player* target = ObjectAccessor::GetPlayer(*me, _target);
            if (!target || !target->IsAlive())
            {
                me->DespawnOrUnsummon();
                return;
            }
            if (me->GetExactDist2d(target) <= TerrorReach)
            {
                target->RemoveAurasDueToSpell(SPELL_TORMENTING_FIXATION, me->GetGUID());
                me->CastSpell(target, SPELL_TORMENTING_INFECTION, true);
                me->DespawnOrUnsummon(1s);
                return;
            }
            // Straight line: the Rift has no navmesh.
            me->GetMotionMaster()->MovePoint(1, target->GetPosition(), false);
            task.Repeat(250ms);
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

// 105611 - Inconceivable Horror
// Walks from the edge to Xavius; there it channels Dark Ruination. Its death leaves a
// Tainted Discharge pool.
struct npc_xavius_inconceivable_horror : public ScriptedAI
{
    npc_xavius_inconceivable_horror(Creature* creature) : ScriptedAI(creature) { }

    void JustAppeared() override
    {
        me->SetReactState(REACT_PASSIVE);
        me->SetSpeedRate(MOVE_WALK, HorrorWalkSpeed / baseMoveSpeed[MOVE_WALK]);
        me->SetSpeedRate(MOVE_RUN, HorrorWalkSpeed / baseMoveSpeed[MOVE_RUN]);
        _scheduler.Schedule(500ms, [this](TaskContext task)
        {
            Creature* xavius = GetXavius(me);
            if (!xavius || !xavius->IsAlive())
                return;
            if (me->HasUnitState(UNIT_STATE_CASTING))
            {
                task.Repeat(500ms);
                return;
            }
            if (me->GetExactDist2d(xavius) <= HorrorChannelReach + xavius->GetCombatReach())
            {
                me->StopMoving();
                me->CastSpell(xavius, SPELL_DARK_RUINATION, false);
                task.Repeat(7s);
                return;
            }
            me->GetMotionMaster()->MovePoint(1, xavius->GetPosition(), false);
            task.Repeat(500ms);
        });
    }

    void JustDied(Unit* /*killer*/) override
    {
        if (Creature* xavius = GetXavius(me))
            if (xavius->IsAlive() && xavius->IsEngaged())
                xavius->CastSpell(me->GetPosition(), SPELL_TAINTED_DISCHARGE_POOL, true);
        me->DespawnOrUnsummon(2s);
    }

    void UpdateAI(uint32 diff) override
    {
        _scheduler.Update(diff);
    }

private:
    TaskScheduler _scheduler;
};

// 104592 - Nightmare Tentacle
// Rooted; Nightmare Bolt at a random player every 5 s.
struct npc_xavius_nightmare_tentacle : public ScriptedAI
{
    npc_xavius_nightmare_tentacle(Creature* creature) : ScriptedAI(creature) { }

    void JustAppeared() override
    {
        me->SetControlled(true, UNIT_STATE_ROOT);
        _scheduler.Schedule(2s, [this](TaskContext task)
        {
            if (!me->HasUnitState(UNIT_STATE_CASTING))
            {
                Creature* xavius = GetXavius(me);
                if (Unit* target = SelectTarget(SelectTargetMethod::Random, 0, [xavius](Unit* unit) { return IsValidPlayer(unit, xavius); }))
                    me->CastSpell(target, SPELL_NIGHTMARE_BOLT, false);
            }
            task.Repeat(5s);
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

// 105343 - Dread Abomination
// The 33-Corruption void zone: it stands 4 s (the warning), then Crushing Shadows.
struct npc_xavius_dread_abomination : public ScriptedAI
{
    npc_xavius_dread_abomination(Creature* creature) : ScriptedAI(creature) { }

    void JustAppeared() override
    {
        me->SetReactState(REACT_PASSIVE);
        me->SetUnitFlag(UNIT_FLAG_UNINTERACTIBLE);
        me->SetControlled(true, UNIT_STATE_ROOT);
        _scheduler.Schedule(4s, [this](TaskContext)
        {
            me->CastSpell(me->GetPosition(), SPELL_CRUSHING_SHADOWS, true);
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

// 6452 - Tainted Discharge (208363)
// Players inside take 208385; five player-seconds dissipate it; untouched for its 15 s it
// reforms into an Inconceivable Horror.
struct at_xavius_tainted_discharge : AreaTriggerAI
{
    at_xavius_tainted_discharge(AreaTrigger* at) : AreaTriggerAI(at) { }

    void OnUnitEnter(Unit* unit) override
    {
        if (Player* player = unit->ToPlayer())
            if (player->IsAlive() && !player->IsGameMaster())
                player->CastSpell(player, SPELL_TAINTED_DISCHARGE, true);
    }

    void OnUnitExit(Unit* unit) override
    {
        unit->RemoveAurasDueToSpell(SPELL_TAINTED_DISCHARGE);
    }

    void OnUpdate(uint32 diff) override
    {
        _tick += diff;
        if (_tick < 1000)
            return;
        _tick -= 1000;

        for (ObjectGuid const& guid : at->GetInsideUnits())
            if (Player* player = ObjectAccessor::GetPlayer(*at, guid))
                if (player->IsAlive() && !player->IsGameMaster())
                    ++_ticks;

        if (_ticks >= PoolDissipateTicks)
        {
            _dissipated = true;
            at->Remove();
        }
    }

    void OnRemove() override
    {
        for (ObjectGuid const& guid : at->GetInsideUnits())
            if (Unit* unit = ObjectAccessor::GetUnit(*at, guid))
                unit->RemoveAurasDueToSpell(SPELL_TAINTED_DISCHARGE);

        if (_dissipated)
            return;
        if (Creature* xavius = GetXavius(at))
            if (xavius->IsAlive() && xavius->IsEngaged())
                xavius->CastSpell(at->GetPosition(), SPELL_TAINTED_DISCHARGE_REFORM, true);
    }

private:
    uint32 _tick = 0;
    uint32 _ticks = 0;
    bool _dissipated = false;
};

void AddSC_boss_xavius()
{
    RegisterEmeraldNightmareCreatureAI(boss_xavius);
    RegisterEmeraldNightmareCreatureAI(npc_xavius_dream_of_ysera);
    RegisterEmeraldNightmareCreatureAI(npc_xavius_dreaming_body);
    RegisterEmeraldNightmareCreatureAI(npc_xavius_cenarius);
    RegisterEmeraldNightmareCreatureAI(npc_xavius_corruption_horror);
    RegisterEmeraldNightmareCreatureAI(npc_xavius_lurking_terror);
    RegisterEmeraldNightmareCreatureAI(npc_xavius_inconceivable_horror);
    RegisterEmeraldNightmareCreatureAI(npc_xavius_nightmare_tentacle);
    RegisterEmeraldNightmareCreatureAI(npc_xavius_dread_abomination);
    RegisterSpellScript(spell_xavius_nightmare_torment);
    RegisterSpellScript(spell_xavius_descent_into_madness);
    RegisterSpellScript(spell_xavius_dream_simulacrum);
    RegisterSpellScriptWithArgs((spell_xavius_soul<SPELL_DARKENED_TAINTING, false>), "spell_xavius_darkening_soul");
    RegisterSpellScriptWithArgs((spell_xavius_soul<SPELL_BLACKENED_TAINTING, true>), "spell_xavius_blackening_soul");
    RegisterSpellScript(spell_xavius_pick_dummy);
    RegisterSpellScript(spell_xavius_writhing_deep);
    RegisterSpellScript(spell_xavius_crushing_shadows);
    RegisterSpellScript(spell_xavius_corruption_meteor_split);
    RegisterSpellScript(spell_xavius_bonds_of_terror_pick);
    RegisterSpellScript(spell_xavius_bonds_of_terror_partner);
    RegisterSpellScript(spell_xavius_bonds_of_terror);
    RegisterAreaTriggerAI(at_xavius_tainted_discharge);
}
