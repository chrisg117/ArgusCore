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
 * The mage's The Dreadlord's Prize (41036): Meryl Felstorm leads the way through Dalaran to the Violet Hold, scenario 1034 "The Forge
 * of the Guardian" on map 1494, and the first talk in the Hall of the Guardian (map 1513).
 * Sources: the client's DB2 data (spells, steps, conversations) and a retail sniff (12.1.7.71586) for places, times and order. One run of
 * one player: every time below is one sample.
 * Map 1494 is also the hold of the demon hunter's By Any Means (zone_orderhall_demon_hunter.cpp): the first player in decides.
 */

#include "ScriptMgr.h"
#include "Containers.h"
#include "CreatureAIImpl.h"
#include "DB2Stores.h"
#include "InstanceScenario.h"
#include "InstanceScript.h"
#include "MotionMaster.h"
#include "MoveSpline.h"
#include "MoveSplineInit.h"
#include "ObjectAccessor.h"
#include "PhasingHandler.h"
#include "ScenarioMgr.h"
#include "ScriptedCreature.h"
#include "SpellInfo.h"
#include "SpellScript.h"
#include "TaskScheduler.h"
#include "TemporarySummon.h"
#include "ThreatManager.h"
#include "Vehicle.h"
#include "titanstrike.h"

namespace ForgeOfTheGuardian
{
using Titanstrike::FindScenarioPlayer;
using Titanstrike::StartConversation;
using Titanstrike::StartConversationFor;
using Titanstrike::StepCredits;

enum Misc
{
    QUEST_FELSTORMS_PLEA                = 41035,
    QUEST_THE_DREADLORDS_PRIZE          = 41036,
    QUEST_ALUNETH_GREATSTAFF            = 42001,
    OBJECTIVE_LISTEN_TO_MERYL           = 282135,

    MAP_VIOLET_HOLD                     = 1494,

    SCENARIO_THE_FORGE_OF_THE_GUARDIAN  = 1034,
    STEP_ENGAGE_THE_ENEMY               = 2175,
    STEP_THE_FORGE_RESTRAINED           = 2176,
    STEP_THE_POWER_OF_THE_GUARDIANS     = 2177,
    STEP_THE_DREADLORDS_DOWNFALL        = 2178,
    STEP_A_SMALL_VICTORY                = 2181,
    STEP_KEEP_IT_SECRET                 = 2179,

    GAME_EVENT_FIRST_BATTLE_OVER        = 48801,
    GAME_EVENT_VOID_BARRIER_PASSED      = 48802,
    GAME_EVENT_KATHRANATIR_DEFEATED     = 48804,
    GAME_EVENT_LISTENED_TO_MERYL        = 48805,
    GAME_EVENT_FORGE_TRANSPORTED        = 48861,

    SPAWN_GROUP_MAGE                    = 14940,
    SPAWN_GROUP_DEMON_HUNTER            = 14941,

    SAFE_LOC_MAGE                       = 5294,
    SAFE_LOC_EXIT                       = 5716,

    CREDIT_LISTEN_TO_MERYL              = 103032,

    NPC_MERYL_FELSTORM                  = 102700,
    NPC_MERYL_VIOLET_HOLD               = 102850,
    NPC_KATHRANATIR                     = 102785,
    NPC_FORGE_OF_THE_GUARDIAN           = 102786,
    NPC_SIPHONING_RIFT                  = 102787,
    NPC_ALODI                           = 102846,
    NPC_ENCHANTED_BROOM                 = 103033,
    NPC_BARRIER_BUNNY                   = 35845,

    CONVERSATION_MERYL_IN_DALARAN       = 1264,
    CONVERSATION_ON_THE_WAY             = 3364,
    CONVERSATION_KATHRANATIR_WAITS      = 1418,
    CONVERSATION_KATHRANATIR_ENGAGED    = 1419,
    CONVERSATION_THE_FORGE_FEEDS_HIM    = 1240,
    CONVERSATION_DESTROY_THE_RIFTS      = 1247,
    CONVERSATION_USE_THE_FORGE          = 1248,
    CONVERSATION_ALODI_SPEAKS           = 1249,
    CONVERSATION_KATHRANATIR_THAWED     = 1422,
    CONVERSATION_MERYL_CHOKED           = 1255,
    CONVERSATION_KATHRANATIR_BEATEN     = 1423,
    CONVERSATION_KATHRANATIR_GONE       = 1424,
    CONVERSATION_VICTORY                = 1359,
    CONVERSATION_ALODI_APPEARS          = 1258,
    CONVERSATION_MOVE_THE_FORGE         = 1286,
    CONVERSATION_HALL_OF_THE_GUARDIAN   = 1281,

    SAY_MERYL_DREADLORD_INSIDE          = 0, // 102700
    SAY_MERYL_TAKE_THESE_SCROLLS        = 1,
    SAY_MERYL_TIDYING_UP                = 2,
    SAY_MERYL_REIGN_ENDS                = 0, // 102850
    SAY_KATHRANATIR_PATHETIC            = 0, // conversations 1420 and 1421 are these lines, which the 7.3.5 client lacks
    SAY_KATHRANATIR_NOT_ESCAPE          = 1,
};

enum Spells
{
    SPELL_VAMPIRIC_AURA                 = 207647,
    SPELL_DRAIN_LIFE                    = 207639,
    SPELL_BLINK                         = 207644,
    SPELL_BLINK_TELEPORT                = 207645,
    SPELL_CARRION_BURST                 = 211656,
    SPELL_CHOKE_MERYL                   = 203440,
    SPELL_DREADLORD_DEATH               = 223141,

    SPELL_FROST_ARMOR                   = 211582,
    SPELL_FROSTBOLT                     = 227382,
    SPELL_ICE_LANCE                     = 211581,
    SPELL_TOMB_OF_ICE                   = 211589,
    SPELL_ARCANE_CHANNELING             = 182938,

    SPELL_VOID_SIPHON                   = 203215,
    SPELL_VOID_SIPHON_FORGE             = 203246, // on the Forge until the last rift dies
    SPELL_VOID_BOLT                     = 211666,

    SPELL_VOID_BLAST                    = 223147,
    SPELL_VOID_WISPY_STATE              = 223145,

    SPELL_MARK_OF_THE_GUARDIAN_ROOT     = 203363,
    SPELL_MARK_OF_THE_GUARDIAN          = 203390,
    SPELL_MARK_DISPEL                   = 203458,
    SPELL_MARK_DISPEL_ROOT              = 203461,
    SPELL_REVERSE_CAST_RIDE_SEAT_1      = 88885,
};

enum Data
{
    DATA_ENGAGED                        = 1,
    DATA_DEFEATED                       = 2,

    // The Meryl who runs through Dalaran
    DATA_ARRIVED                        = 1,
};

enum Actions
{
    ACTION_GO_IN                        = 1, // Meryl
    ACTION_FIGHT                        = 2, // Meryl, and Kathra'natir against Meryl
    ACTION_FREEZE                       = 3, // Meryl
    ACTION_THAW                         = 4, // Kathra'natir
    ACTION_STOP                         = 5, // Meryl
    ACTION_TO_THE_FORGE                 = 6, // Meryl
};

enum Points
{
    POINT_NONE                          = 0,
    POINT_BEFORE_KATHRANATIR            = 1,
    POINT_THE_BRIDGE                    = 2,
    POINT_THE_GATE                      = 3,
    POINT_ABOVE_THE_FORGE               = 4,
    POINT_TALK_WALK_OUT                 = 5,
    POINT_TALK_WALK_BACK                = 6,
};

// Dalaran
static std::array<Position, 16> const MerylsWay =
{{
    { -840.14f, 4419.10f, 740.35f }, { -839.50f, 4410.92f, 740.46f }, { -839.69f, 4403.46f, 740.65f }, { -839.47f, 4396.15f, 738.40f },
    { -849.04f, 4393.92f, 738.23f }, { -857.12f, 4396.82f, 737.80f }, { -862.57f, 4400.69f, 737.73f }, { -875.77f, 4409.23f, 737.76f },
    { -882.55f, 4411.23f, 737.43f }, { -887.14f, 4411.56f, 737.21f }, { -900.35f, 4399.34f, 738.85f }, { -910.18f, 4387.30f, 739.57f },
    { -919.27f, 4375.61f, 740.39f }, { -929.10f, 4363.18f, 740.90f }, { -935.90f, 4355.02f, 737.80f }, { -951.08f, 4336.30f, 740.84f }
}};
constexpr Position MerylAtTheGate = { -961.21f, 4328.76f, 740.32f };

// The Violet Hold
constexpr Position MerylBeforeKathranatir = { 1303.22f, -264.68f, 44.39f, 0.13f };
constexpr Position MerylAtTheForge = { 1353.75f, -268.82f, 38.79f };
constexpr Position AlodiAppears = { 1303.27f, -260.02f, 44.33f, 0.0f };
constexpr Position AlodiAtTheForge = { 1354.20f, -257.86f, 38.79f };

// The barrier: an arc of bunnies on the steps behind Kathra'natir. Who touches it is thrown back to this place
constexpr Position VoidBlastPlace = { 1320.2118f, -264.27084f, 44.072563f };
constexpr float BarrierTouchRange = 2.0f;
constexpr float BehindTheBarrierX = 1328.0f;
constexpr float BelowThePlatformZ = 41.5f;

// Where his nine Blinks ended
static std::array<Position, 9> const BlinkPlaces =
{{
    { 1299.78f, -250.23f, 44.35f }, { 1302.94f, -278.91f, 44.35f }, { 1303.50f, -247.09f, 44.27f }, { 1302.98f, -274.05f, 44.36f },
    { 1301.23f, -250.72f, 44.34f }, { 1311.13f, -279.20f, 44.24f }, { 1295.77f, -257.55f, 44.39f }, { 1309.51f, -276.16f, 44.27f },
    { 1300.78f, -254.80f, 44.38f }
}};

// The hall
constexpr Position MerylWalksOut = { -817.54f, 4706.36f, 939.83f };
constexpr Position MerylWalksBack = { -816.66f, 4695.00f, 939.84f, 3.35f };
constexpr Position MerylTidiesUp = { -813.28f, 4697.70f, 939.66f, 0.458f };
static std::array<Position, 4> const BroomPlaces =
{{
    { -816.198f, 4699.627f, 939.747f, 2.011f }, { -815.498f, 4684.328f, 939.747f, 5.102f },
    { -801.686f, 4689.356f, 939.972f, 5.102f }, { -831.194f, 4683.199f, 940.076f, 2.159f }
}};

class instance_violet_hold_acquisition : public InstanceMapScript
{
public:
    instance_violet_hold_acquisition() : InstanceMapScript("instance_violet_hold_acquisition", MAP_VIOLET_HOLD) { }

    struct instance_violet_hold_acquisition_InstanceMapScript : public InstanceScript
    {
        instance_violet_hold_acquisition_InstanceMapScript(InstanceMap* map) : InstanceScript(map), _credits(map)
        {
            SetHeaders("VHA");
        }

        void OnPlayerEnter(Player* player) override
        {
            if (_chosen)
                return;

            _chosen = true;
            if (player->GetClass() != CLASS_MAGE)
            {
                instance->SpawnGroupSpawn(SPAWN_GROUP_DEMON_HUNTER, true);
                return;
            }

            SetEntranceLocation(SAFE_LOC_MAGE);
            instance->SpawnGroupSpawn(SPAWN_GROUP_MAGE, true);
            if (InstanceScenario* scenario = sScenarioMgr->CreateInstanceScenario(instance, SCENARIO_THE_FORGE_OF_THE_GUARDIAN))
                instance->SetInstanceScenario(scenario);
            _barrierUp = true;

            _scheduler.Schedule(1ms, [this](TaskContext) { Act(NPC_MERYL_VIOLET_HOLD, ACTION_GO_IN); });
            _scheduler.Schedule(5500ms, [this](TaskContext)
            {
                Talk(NPC_MERYL_VIOLET_HOLD, SAY_MERYL_REIGN_ENDS);
                // He turns from the Forge to who has come
                Creature* kathranatir = Get(NPC_KATHRANATIR);
                Creature* meryl = Get(NPC_MERYL_VIOLET_HOLD);
                if (kathranatir && meryl && !_engaged)
                    kathranatir->SetFacingToObject(meryl);
            });
            _scheduler.Schedule(10600ms, [this](TaskContext)
            {
                if (!_engaged)
                    MageHears(CONVERSATION_KATHRANATIR_WAITS);
            });
        }

        void OnCreatureCreate(Creature* creature) override
        {
            switch (creature->GetEntry())
            {
                case NPC_MERYL_VIOLET_HOLD:
                case NPC_KATHRANATIR:
                case NPC_FORGE_OF_THE_GUARDIAN:
                    _creatures[creature->GetEntry()] = creature->GetGUID();
                    break;
                case NPC_SIPHONING_RIFT:
                    _rifts.push_back(creature->GetGUID());
                    break;
                case NPC_BARRIER_BUNNY:
                    // Two more stand elsewhere on the platform
                    if (creature->GetPositionX() > 1320.0f && creature->GetPositionX() < 1328.0f)
                        _barrier.push_back(creature->GetGUID());
                    break;
                default:
                    break;
            }
        }

        void SetData(uint32 type, uint32 /*data*/) override
        {
            switch (type)
            {
                case DATA_ENGAGED:
                    FirstBattle();
                    break;
                case DATA_DEFEATED:
                    Defeated();
                    break;
                default:
                    break;
            }
        }

        ObjectGuid GetGuidData(uint32 entry) const override
        {
            auto itr = _creatures.find(entry);
            return itr != _creatures.end() ? itr->second : ObjectGuid::Empty;
        }

        void Update(uint32 diff) override
        {
            _scheduler.Update(diff);
            _credits.Update(diff);

            InstanceScenario const* scenario = instance->GetInstanceScenario();
            ScenarioStepEntry const* step = scenario ? scenario->GetStep() : nullptr;
            uint32 const stepId = step ? step->ID : 0;
            if (stepId != _stepId)
            {
                _stepId = stepId;
                StepStarted();
            }

            if (_barrierUp)
                UpdateBarrier(diff);
            if (_markReady && !_defeated)
                GiveMark();
        }

    private:
        // The first fight has its length, whatever his health (retail: he was unhurt when it ended)
        void FirstBattle()
        {
            if (_engaged)
                return;

            _engaged = true;
            MageHears(CONVERSATION_KATHRANATIR_ENGAGED);
            Act(NPC_MERYL_VIOLET_HOLD, ACTION_FIGHT);
            _scheduler.Schedule(15900ms, [this](TaskContext) { Talk(NPC_KATHRANATIR, SAY_KATHRANATIR_PATHETIC); });
            _scheduler.Schedule(21900ms, [this](TaskContext) { MageHears(CONVERSATION_THE_FORGE_FEEDS_HIM); });
            _scheduler.Schedule(28s, [this](TaskContext)
            {
                Act(NPC_MERYL_VIOLET_HOLD, ACTION_FREEZE);
                _credits.Credit(STEP_ENGAGE_THE_ENEMY, { GAME_EVENT_FIRST_BATTLE_OVER });
            });
        }

        void StepStarted()
        {
            switch (_stepId)
            {
                case STEP_THE_FORGE_RESTRAINED:
                    for (ObjectGuid const& guid : _rifts)
                        if (Creature* rift = instance->GetCreature(guid))
                            rift->SetImmuneToAll(false);
                    break;
                case STEP_THE_POWER_OF_THE_GUARDIANS:
                    MageHears(CONVERSATION_USE_THE_FORGE);
                    if (Creature* forge = Get(NPC_FORGE_OF_THE_GUARDIAN))
                        forge->RemoveAurasDueToSpell(SPELL_VOID_SIPHON_FORGE);
                    SetForgeUsable(true);
                    break;
                case STEP_THE_DREADLORDS_DOWNFALL:
                    // Spell 203356 has sent the event and called what lifts the mage
                    MageHears(CONVERSATION_ALODI_SPEAKS);
                    _scheduler.Schedule(8100ms, [this](TaskContext)
                    {
                        MageHears(CONVERSATION_KATHRANATIR_THAWED);
                        Act(NPC_KATHRANATIR, ACTION_THAW);
                    });
                    _scheduler.Schedule(9s, [this](TaskContext) { _markReady = true; });
                    _scheduler.Schedule(10200ms, [this](TaskContext) { SetForgeUsable(false); });
                    _scheduler.Schedule(15400ms, [this](TaskContext) { MageHears(CONVERSATION_MERYL_CHOKED); });
                    break;
                case STEP_A_SMALL_VICTORY:
                    MageHears(CONVERSATION_VICTORY);
                    if (Creature* kathranatir = Get(NPC_KATHRANATIR))
                        kathranatir->DespawnOrUnsummon();
                    _scheduler.Schedule(4100ms, [this](TaskContext)
                    {
                        if (Player* mage = FindScenarioPlayer(instance))
                        {
                            mage->CastSpell(mage, SPELL_MARK_DISPEL, true);
                            mage->RemoveAurasDueToSpell(SPELL_MARK_OF_THE_GUARDIAN);
                        }
                    });
                    _scheduler.Schedule(9200ms, [this](TaskContext) { AlodiComes(); });
                    _scheduler.Schedule(40300ms, [this](TaskContext) { _credits.Credit(STEP_A_SMALL_VICTORY, { GAME_EVENT_LISTENED_TO_MERYL }); });
                    break;
                case STEP_KEEP_IT_SECRET:
                    SetForgeUsable(true);
                    Act(NPC_MERYL_VIOLET_HOLD, ACTION_TO_THE_FORGE);
                    if (Creature* alodi = Get(NPC_ALODI))
                    {
                        alodi->SetWalk(false);
                        alodi->GetMotionMaster()->MovePoint(POINT_NONE, AlodiAtTheForge);
                    }
                    _scheduler.Schedule(6100ms, [this](TaskContext) { MageHears(CONVERSATION_MOVE_THE_FORGE); });
                    _scheduler.Schedule(6900ms, [this](TaskContext)
                    {
                        for (uint32 entry : { NPC_MERYL_VIOLET_HOLD, NPC_ALODI })
                            if (Creature* mage = Get(entry))
                            {
                                if (Creature* forge = Get(NPC_FORGE_OF_THE_GUARDIAN))
                                    mage->SetFacingToObject(forge);
                                mage->CastSpell(mage, SPELL_ARCANE_CHANNELING);
                            }
                    });
                    break;
                default:
                    break;
            }
        }

        void Defeated()
        {
            _defeated = true;
            Act(NPC_MERYL_VIOLET_HOLD, ACTION_STOP);
            for (MapReference const& ref : instance->GetPlayers())
                if (Player* player = ref.GetSource())
                    player->KilledMonsterCredit(NPC_KATHRANATIR, GetGuidData(NPC_KATHRANATIR));
            MageHears(CONVERSATION_KATHRANATIR_BEATEN);
            _scheduler.Schedule(6100ms, [this](TaskContext) { MageHears(CONVERSATION_KATHRANATIR_GONE); });
            _scheduler.Schedule(13400ms, [this](TaskContext) { _credits.Credit(STEP_THE_DREADLORDS_DOWNFALL, { GAME_EVENT_KATHRANATIR_DEFEATED }); });
        }

        void AlodiComes()
        {
            Creature* alodi = instance->SummonCreature(NPC_ALODI, AlodiAppears);
            if (!alodi)
                return;

            _creatures[NPC_ALODI] = alodi->GetGUID();
            if (Player* mage = FindScenarioPlayer(instance))
                StartConversation(CONVERSATION_ALODI_APPEARS, mage, { { 0, Get(NPC_MERYL_VIOLET_HOLD) }, { 1, alodi } }, mage->GetGUID());
        }

        // The mark comes when the Forge lets go. It is given again to a mage who lost it by leaving
        void GiveMark()
        {
            for (MapReference const& ref : instance->GetPlayers())
                if (Player* player = ref.GetSource())
                    if (player->IsAlive() && !player->HasAura(SPELL_MARK_OF_THE_GUARDIAN) && !player->HasAura(SPELL_MARK_OF_THE_GUARDIAN_ROOT))
                        player->CastSpell(player, SPELL_MARK_OF_THE_GUARDIAN, true);
        }

        // It stops who runs into it, not who blinks over it
        void UpdateBarrier(uint32 diff)
        {
            _blastCooldown = _blastCooldown > diff ? _blastCooldown - diff : 0;
            for (MapReference const& ref : instance->GetPlayers())
            {
                Player* player = ref.GetSource();
                if (!player || !player->IsAlive())
                    continue;

                if (player->GetPositionX() > BehindTheBarrierX || player->GetPositionZ() < BelowThePlatformZ)
                {
                    if (_stepId == STEP_THE_FORGE_RESTRAINED)
                    {
                        BarrierPassed();
                        return;
                    }
                    continue;
                }

                if (_blastCooldown)
                    continue;
                for (ObjectGuid const& guid : _barrier)
                {
                    Creature* bunny = instance->GetCreature(guid);
                    if (bunny && bunny->GetExactDist(player) <= BarrierTouchRange)
                    {
                        _blastCooldown = 600;
                        player->CastSpell(player, SPELL_VOID_BLAST, true);
                        break;
                    }
                }
            }
        }

        void BarrierPassed()
        {
            _barrierUp = false;
            for (ObjectGuid const& guid : _barrier)
                if (Creature* bunny = instance->GetCreature(guid))
                    bunny->RemoveAurasDueToSpell(SPELL_VOID_WISPY_STATE);
            Talk(NPC_KATHRANATIR, SAY_KATHRANATIR_NOT_ESCAPE);
            _credits.Trigger(GAME_EVENT_VOID_BARRIER_PASSED);
            _scheduler.Schedule(5600ms, [this](TaskContext) { MageHears(CONVERSATION_DESTROY_THE_RIFTS); });
        }

        void SetForgeUsable(bool usable) const
        {
            if (Creature* forge = Get(NPC_FORGE_OF_THE_GUARDIAN))
                forge->SetUninteractible(!usable);
        }

        void MageHears(uint32 conversationId) const
        {
            if (Player* mage = FindScenarioPlayer(instance))
                StartConversationFor(mage, conversationId);
        }

        Creature* Get(uint32 entry) const { return instance->GetCreature(GetGuidData(entry)); }

        void Act(uint32 entry, int32 action) const
        {
            if (Creature* creature = Get(entry))
                creature->AI()->DoAction(action);
        }

        void Talk(uint32 entry, uint8 text) const
        {
            if (Creature* creature = Get(entry))
                creature->AI()->Talk(text);
        }

        StepCredits _credits;
        TaskScheduler _scheduler;
        std::unordered_map<uint32, ObjectGuid> _creatures;
        GuidVector _rifts;
        GuidVector _barrier;
        uint32 _stepId = 0;
        uint32 _blastCooldown = 0;
        bool _chosen = false;
        bool _barrierUp = false;
        bool _engaged = false;
        bool _markReady = false;
        bool _defeated = false;
    };

    InstanceScript* GetInstanceScript(InstanceMap* map) const override
    {
        return new instance_violet_hold_acquisition_InstanceMapScript(map);
    }
};

// 102785 - Kathra'natir. He never dies: the fight ends at 1 health
struct npc_kathranatir_violet_hold : public ScriptedAI
{
    npc_kathranatir_violet_hold(Creature* creature) : ScriptedAI(creature) { }

    void JustAppeared() override
    {
        me->SetReactState(REACT_DEFENSIVE);
        DoCastSelf(SPELL_VAMPIRIC_AURA);
    }

    void JustEngagedWith(Unit* /*who*/) override
    {
        if (_stage != Stage::Waiting)
            return;

        _stage = Stage::FirstBattle;
        me->SetEmoteState(EMOTE_ONESHOT_NONE);
        if (InstanceScript* instance = me->GetInstanceScript())
            instance->SetData(DATA_ENGAGED, 1);
        _scheduler.Schedule(3300ms, [this](TaskContext) { FightMeryl(); });
        _scheduler.Schedule(8600ms, [this](TaskContext) { DoCastSelf(SPELL_DRAIN_LIFE); });
    }

    void DoAction(int32 action) override
    {
        if (action != ACTION_THAW)
            return;

        _stage = Stage::LastBattle;
        _scheduler.CancelAll();
        me->RemoveAurasDueToSpell(SPELL_TOMB_OF_ICE);
        // The last battle is a whole one, whatever the first has cost him
        me->SetFullHealth();
        // He holds Meryl until somebody hurts him
        me->GetMotionMaster()->Clear();
        me->AttackStop();
        _choking = true;
        DoCastSelf(SPELL_CHOKE_MERYL);
        _scheduler.Schedule(11700ms, [this](TaskContext blink)
        {
            Blink();
            blink.Repeat(20600ms, 26600ms);
        });
        _scheduler.Schedule(82s, [this](TaskContext drain)
        {
            if (!_choking)
                DoCastSelf(SPELL_DRAIN_LIFE);
            drain.Repeat(25400ms, 27800ms);
        });
    }

    void SpellHit(WorldObject* /*caster*/, SpellInfo const* spellInfo) override
    {
        if (spellInfo->Id != SPELL_TOMB_OF_ICE || _stage != Stage::FirstBattle)
            return;

        _stage = Stage::Frozen;
        _scheduler.CancelAll();
        me->InterruptNonMeleeSpells(false);
    }

    void DamageTaken(Unit* attacker, uint32& damage, DamageEffectType /*damageType*/, SpellInfo const* /*spellInfo = nullptr*/) override
    {
        // A bolt Meryl sent off before he thawed does not free Meryl
        if (_choking && attacker && attacker->GetEntry() == NPC_MERYL_VIOLET_HOLD)
        {
            damage = 0;
            return;
        }

        if (damage >= me->GetHealth())
        {
            damage = me->GetHealth() - 1;
            if (_stage == Stage::LastBattle)
            {
                _stage = Stage::Defeated;
                _scheduler.CancelAll();
                _scheduler.Schedule(1ms, [this](TaskContext) { Defeated(); });
                return;
            }
        }
        if (_choking && attacker && attacker != me)
        {
            _choking = false;
            _scheduler.Schedule(1ms, [this](TaskContext)
            {
                me->InterruptNonMeleeSpells(false);
                FightMeryl();
            });
        }
    }

    // Meryl holds him here, whatever becomes of the mage
    void EnterEvadeMode(EvadeReason /*why*/) override
    {
        if ((_stage == Stage::FirstBattle || _stage == Stage::LastBattle) && !_choking)
            FightMeryl();
    }

    void UpdateAI(uint32 diff) override
    {
        _scheduler.Update(diff);
        if (_stage == Stage::FirstBattle || (_stage == Stage::LastBattle && !_choking))
            UpdateVictim();
    }

private:
    enum class Stage { Waiting, FirstBattle, Frozen, LastBattle, Defeated };

    Creature* GetMeryl() const
    {
        InstanceScript* instance = me->GetInstanceScript();
        return instance ? ObjectAccessor::GetCreature(*me, instance->GetGuidData(NPC_MERYL_VIOLET_HOLD)) : nullptr;
    }

    void FightMeryl()
    {
        Creature* meryl = GetMeryl();
        if (!meryl)
            return;
        AddThreat(meryl, 1.0f);
        AttackStart(meryl);
        me->GetThreatManager().FixateTarget(meryl);
    }

    void Blink()
    {
        Creature* meryl = GetMeryl();
        if (_choking || !meryl)
            return;

        me->InterruptNonMeleeSpells(false);
        DoCast(meryl, SPELL_BLINK);
        _scheduler.Schedule(1s, [this](TaskContext)
        {
            me->CastSpell(Trinity::Containers::SelectRandomContainerElement(BlinkPlaces), SPELL_BLINK_TELEPORT, true);
        });
        // Three of the nine were followed by one, 6 to 10 s later
        if (roll_chance_i(33))
            _scheduler.Schedule(6s, 10s, [this](TaskContext)
            {
                Player* player = me->SelectNearestPlayer(100.0f);
                if (player && !me->HasUnitState(UNIT_STATE_CASTING))
                    DoCast(player, SPELL_CARRION_BURST);
            });
    }

    void Defeated()
    {
        me->InterruptNonMeleeSpells(false);
        me->RemoveAurasDueToSpell(SPELL_VAMPIRIC_AURA);
        me->RemoveAurasDueToSpell(SPELL_BLINK);
        me->SetReactState(REACT_PASSIVE);
        me->CombatStop(true);
        me->GetMotionMaster()->Clear();
        me->StopMoving();
        me->SetRegenerateHealth(false);
        me->SetImmuneToAll(true);
        me->SetUninteractible(true);
        DoCastSelf(SPELL_DREADLORD_DEATH, true);
        if (InstanceScript* instance = me->GetInstanceScript())
            instance->SetData(DATA_DEFEATED, 1);
    }

    TaskScheduler _scheduler;
    Stage _stage = Stage::Waiting;
    bool _choking = false;
};

// 102850 - Meryl Felstorm in the Violet Hold
struct npc_meryl_violet_hold : public ScriptedAI
{
    npc_meryl_violet_hold(Creature* creature) : ScriptedAI(creature) { }

    void JustAppeared() override
    {
        me->SetReactState(REACT_PASSIVE);
        DoCastSelf(SPELL_FROST_ARMOR);
    }

    void DoAction(int32 action) override
    {
        switch (action)
        {
            case ACTION_GO_IN:
                // Straight on: the navigation mesh breaks off in the doorway
                me->SetWalk(false);
                me->GetMotionMaster()->MovePoint(POINT_BEFORE_KATHRANATIR, MerylBeforeKathranatir, false, MerylBeforeKathranatir.GetOrientation());
                break;
            case ACTION_FIGHT:
                _scheduler.Schedule(3s, [this](TaskContext frostbolt)
                {
                    if (Creature* kathranatir = GetKathranatir())
                    {
                        me->SetFacingToObject(kathranatir);
                        DoCast(kathranatir, SPELL_FROSTBOLT);
                    }
                    frostbolt.Repeat(4900ms);
                });
                break;
            case ACTION_FREEZE:
                me->InterruptNonMeleeSpells(false);
                if (Creature* kathranatir = GetKathranatir())
                    me->CastSpell(kathranatir, SPELL_TOMB_OF_ICE, true);
                break;
            case ACTION_STOP:
                _scheduler.CancelAll();
                me->InterruptNonMeleeSpells(false);
                me->CombatStop(true);
                break;
            case ACTION_TO_THE_FORGE:
                me->SetEmoteState(EMOTE_ONESHOT_NONE);
                me->SetWalk(false);
                me->GetMotionMaster()->MovePoint(POINT_NONE, MerylAtTheForge);
                break;
            default:
                break;
        }
    }

    void OnSpellCast(SpellInfo const* spell) override
    {
        if (spell->Id != SPELL_FROSTBOLT)
            return;
        _scheduler.Schedule(700ms, [this](TaskContext)
        {
            if (Creature* kathranatir = GetKathranatir())
                DoCast(kathranatir, SPELL_ICE_LANCE);
        });
    }

    void MovementInform(uint32 type, uint32 id) override
    {
        if (type == POINT_MOTION_TYPE && id == POINT_BEFORE_KATHRANATIR)
            me->SetEmoteState(EMOTE_STATE_READY2HL);
    }

    // The story needs Meryl
    void DamageTaken(Unit* /*attacker*/, uint32& damage, DamageEffectType /*damageType*/, SpellInfo const* /*spellInfo = nullptr*/) override
    {
        if (damage >= me->GetHealth())
            damage = 0;
    }

    void EnterEvadeMode(EvadeReason /*why*/) override { }

    void UpdateAI(uint32 diff) override
    {
        _scheduler.Update(diff);
    }

private:
    Creature* GetKathranatir() const
    {
        InstanceScript* instance = me->GetInstanceScript();
        return instance ? ObjectAccessor::GetCreature(*me, instance->GetGuidData(NPC_KATHRANATIR)) : nullptr;
    }

    TaskScheduler _scheduler;
};

// 102787 - Siphoning Rift
struct npc_siphoning_rift : public ScriptedAI
{
    npc_siphoning_rift(Creature* creature) : ScriptedAI(creature)
    {
        SetCombatMovement(false);
    }

    void Reset() override
    {
        _scheduler.CancelAll();
        me->SetDisableGravity(true);
        _scheduler.Schedule(500ms, [this](TaskContext) { DoCastSelf(SPELL_VOID_SIPHON); });
    }

    void JustEngagedWith(Unit* /*who*/) override
    {
        // It goes on feeding the Forge while it fights, until it dies
        _scheduler.CancelAll();
        if (!me->HasAura(SPELL_VOID_SIPHON))
            DoCastSelf(SPELL_VOID_SIPHON);
        _scheduler.Schedule(1ms, [this](TaskContext voidBolt)
        {
            DoCastVictim(SPELL_VOID_BOLT);
            voidBolt.Repeat(3600ms);
        });
    }

    void UpdateAI(uint32 diff) override
    {
        if (me->IsEngaged() && !UpdateVictim())
            return;
        _scheduler.Update(diff);
    }

private:
    TaskScheduler _scheduler;
};

// 102915 - Player Levitate Bunny: lifts the mage for as long as the spell that called it holds them
struct npc_player_levitate_bunny : public ScriptedAI
{
    npc_player_levitate_bunny(Creature* creature) : ScriptedAI(creature) { }

    void IsSummonedBy(WorldObject* summoner) override
    {
        _mage = summoner->GetGUID();
        me->SetDisableGravity(true);
        DoCastSelf(SPELL_REVERSE_CAST_RIDE_SEAT_1, true);
        Position above = me->GetPosition();
        above.m_positionZ += 6.0f;
        me->GetMotionMaster()->MovePoint(POINT_ABOVE_THE_FORGE, above, false, {}, 0.625f);
    }

    void UpdateAI(uint32 diff) override
    {
        _timer += diff;
        if (_leaving || _timer < 1000)
            return;

        Player* mage = ObjectAccessor::GetPlayer(*me, _mage);
        if (mage && (mage->HasAura(SPELL_MARK_OF_THE_GUARDIAN_ROOT) || mage->HasAura(SPELL_MARK_DISPEL_ROOT)))
            return;

        _leaving = true;
        if (Vehicle* vehicle = me->GetVehicleKit())
            vehicle->RemoveAllPassengers();
        me->DespawnOrUnsummon(500ms);
    }

private:
    ObjectGuid _mage;
    uint32 _timer = 0;
    bool _leaving = false;
};

// 102700 - Meryl Felstorm in Dalaran, who gives The Dreadlord's Prize
struct npc_meryl_dalaran : public ScriptedAI
{
    using ScriptedAI::ScriptedAI;

    void OnQuestAccept(Player* player, Quest const* quest) override
    {
        if (quest->GetQuestId() != QUEST_THE_DREADLORDS_PRIZE)
            return;
        player->SummonCreature(NPC_MERYL_FELSTORM, me->GetPosition(), TEMPSUMMON_TIMED_DESPAWN, 2min, 0, 0, player->GetGUID());
        PhasingHandler::OnConditionChange(player);
    }

    void UpdateAI(uint32 diff) override
    {
        _timer += diff;
        if (_timer < 1000)
            return;
        _timer = 0;

        std::list<Player*> players;
        me->GetPlayerListInGrid(players, 15.0f);
        for (Player* player : players)
            if (player->GetQuestStatus(QUEST_FELSTORMS_PLEA) == QUEST_STATUS_COMPLETE && _greeted.insert(player->GetGUID()).second)
                StartConversation(CONVERSATION_MERYL_IN_DALARAN, player, { { 0, me } }, player->GetGUID());
    }

private:
    GuidSet _greeted;
    uint32 _timer = 0;
};

// 102700 - Meryl Felstorm, the mage's own, who runs ahead to the Violet Hold
struct npc_meryl_to_the_violet_hold : public ScriptedAI
{
    npc_meryl_to_the_violet_hold(Creature* creature) : ScriptedAI(creature) { }

    void IsSummonedBy(WorldObject* summoner) override
    {
        _mage = summoner->GetGUID();
        me->RemoveNpcFlag(UNIT_NPC_FLAG_GOSSIP | UNIT_NPC_FLAG_QUESTGIVER);
        _scheduler.Schedule(2700ms, [this](TaskContext)
        {
            if (Player* mage = ObjectAccessor::GetPlayer(*me, _mage))
                StartConversation(CONVERSATION_ON_THE_WAY, mage, { { 0, me } }, _mage);
        });
        _scheduler.Schedule(8500ms, [this](TaskContext)
        {
            me->GetMotionMaster()->LaunchMoveSpline([this](Movement::MoveSplineInit& init)
            {
                Movement::PointsArray path;
                path.push_back(PositionToVector3(*me));
                for (Position const& point : MerylsWay)
                    path.push_back(PositionToVector3(point));
                init.MovebyPath(path);
                init.SetSmooth();
                init.SetVelocity(7.0f);
            }, POINT_THE_BRIDGE);
        });
    }

    void MovementInform(uint32 type, uint32 id) override
    {
        if (type == EFFECT_MOTION_TYPE && id == POINT_THE_BRIDGE)
        {
            Talk(SAY_MERYL_DREADLORD_INSIDE);
            _scheduler.Schedule(5400ms, [this](TaskContext)
            {
                me->SetWalk(true);
                me->GetMotionMaster()->MovePoint(POINT_THE_GATE, MerylAtTheGate);
            });
        }
        else if (type == POINT_MOTION_TYPE && id == POINT_THE_GATE)
        {
            _arrived = true;
            if (Player* mage = ObjectAccessor::GetPlayer(*me, _mage))
                PhasingHandler::OnConditionChange(mage);
            me->DespawnOrUnsummon();
        }
    }

    uint32 GetData(uint32 type) const override
    {
        return type == DATA_ARRIVED && _arrived ? 1 : 0;
    }

    void UpdateAI(uint32 diff) override
    {
        _scheduler.Update(diff);
    }

private:
    static G3D::Vector3 PositionToVector3(Position const& position)
    {
        return G3D::Vector3(position.GetPositionX(), position.GetPositionY(), position.GetPositionZ());
    }

    ObjectGuid _mage;
    TaskScheduler _scheduler;
    bool _arrived = false;
};

static Creature* FindRunningMeryl(WorldObject const* player)
{
    return player->FindNearestCreatureWithOptions(300.0f, { .CreatureId = NPC_MERYL_FELSTORM, .PrivateObjectOwnerGuid = player->GetGUID() });
}

// Phase 5853: Meryl waits at the Violet Hold, once the one who ran there is gone
class condition_meryl_at_the_violet_hold : public ConditionScript
{
public:
    condition_meryl_at_the_violet_hold() : ConditionScript("condition_meryl_at_the_violet_hold") { }

    bool OnConditionCheck(Condition const* condition, ConditionSourceInfo& sourceInfo) override
    {
        WorldObject const* player = sourceInfo.mConditionTargets[condition->ConditionTarget];
        if (!player || !player->IsInWorld())
            return true;

        Creature* running = FindRunningMeryl(player);
        return !running || running->AI()->GetData(DATA_ARRIVED);
    }
};

// 102700 - Meryl Felstorm in the Hall of the Guardian: tells a mage who has just come about it
struct npc_meryl_hall_of_the_guardian : public ScriptedAI
{
    using ScriptedAI::ScriptedAI;

    void UpdateAI(uint32 diff) override
    {
        _scheduler.Update(diff);
        _timer += diff;
        if (_timer < 500)
            return;

        uint32 const passed = _timer;
        _timer = 0;

        std::list<Player*> players;
        me->GetPlayerListInGrid(players, 60.0f);
        std::unordered_map<ObjectGuid, uint32> listeners;
        for (Player* player : players)
        {
            if (player->GetQuestStatus(QUEST_THE_DREADLORDS_PRIZE) != QUEST_STATUS_INCOMPLETE
                || player->IsQuestObjectiveComplete(QUEST_THE_DREADLORDS_PRIZE, OBJECTIVE_LISTEN_TO_MERYL))
                continue;

            auto itr = _listeners.find(player->GetGUID());
            uint32 const before = itr != _listeners.end() ? itr->second : 0;
            uint32 const now = before + passed;
            listeners[player->GetGUID()] = now;
            if (before < TalkStart && now >= TalkStart)
                BeginTalk(player);
            if (before < TalkEnd && now >= TalkEnd)
                player->KilledMonsterCredit(CREDIT_LISTEN_TO_MERYL, me->GetGUID());
        }
        // Who left before the end hears it again
        _listeners = std::move(listeners);
    }

    // Aluneth, Greatstaff of the Magna: her words, then she and four brooms put the hall in order
    void OnQuestAccept(Player* player, Quest const* quest) override
    {
        if (quest->GetQuestId() != QUEST_ALUNETH_GREATSTAFF)
            return;

        Talk(SAY_MERYL_TAKE_THESE_SCROLLS, player);
        _scheduler.Schedule(12900ms, [this, guid = player->GetGUID()](TaskContext)
        {
            if (Player* listener = ObjectAccessor::GetPlayer(*me, guid))
                Talk(SAY_MERYL_TIDYING_UP, listener);
        });

        if (_walking)
            return;

        _walking = true;
        _scheduler.Schedule(18s, [this](TaskContext)
        {
            me->SetWalk(true);
            me->GetMotionMaster()->MovePoint(POINT_TALK_WALK_OUT, MerylTidiesUp, true, MerylTidiesUp.GetOrientation());
        });
        _scheduler.Schedule(19300ms, [this](TaskContext)
        {
            for (Position const& place : BroomPlaces)
                if (Creature* broom = me->SummonCreature(NPC_ENCHANTED_BROOM, place, TEMPSUMMON_TIMED_DESPAWN, TidyingTime))
                    broom->GetMotionMaster()->MoveRandom(5.0f);
        });
        _scheduler.Schedule(19300ms + TidyingTime, [this](TaskContext)
        {
            _walking = false;
            me->GetMotionMaster()->MovePoint(POINT_TALK_WALK_BACK, me->GetHomePosition(), true, me->GetHomePosition().GetOrientation());
        });
    }

private:
    static constexpr Milliseconds TidyingTime = 5min; // retail's brooms still swept when the recording ended, two minutes in
    static constexpr uint32 TalkStart = 4900;
    static constexpr uint32 TalkEnd = 37000;

    void BeginTalk(Player* player)
    {
        StartConversation(CONVERSATION_HALL_OF_THE_GUARDIAN, player, { { 0, me->FindNearestCreature(NPC_ALODI, 30.0f) }, { 1, me } }, player->GetGUID());
        if (_walking)
            return;

        // Up and down while Alodi and Meryl speak
        _walking = true;
        me->SetWalk(true);
        for (Milliseconds start : { 9300ms, 34000ms })
        {
            _scheduler.Schedule(start, [this](TaskContext) { me->GetMotionMaster()->MovePoint(POINT_TALK_WALK_OUT, MerylWalksOut); });
            _scheduler.Schedule(start + 10100ms, [this](TaskContext)
            {
                me->GetMotionMaster()->MovePoint(POINT_TALK_WALK_BACK, MerylWalksBack, true, MerylWalksBack.GetOrientation());
            });
        }
        _scheduler.Schedule(50s, [this](TaskContext) { _walking = false; });
    }

    TaskScheduler _scheduler;
    std::unordered_map<ObjectGuid, uint32> _listeners;
    uint32 _timer = 0;
    bool _walking = false;
};

// 207644 - Blink. The place he appears at a second later is chosen in his script
class spell_kathranatir_blink : public SpellScript
{
    void HandleMissile(SpellEffIndex effIndex)
    {
        PreventHitDefaultEffect(effIndex);
    }

    // The aura that hides him goes on when he arrives (207645)
    void HandleAuraTarget(WorldObject*& target)
    {
        target = nullptr;
    }

    void Register() override
    {
        OnEffectHit += SpellEffectFn(spell_kathranatir_blink::HandleMissile, EFFECT_0, SPELL_EFFECT_TRIGGER_MISSILE);
        OnObjectTargetSelect += SpellObjectTargetSelectFn(spell_kathranatir_blink::HandleAuraTarget, EFFECT_1, TARGET_UNIT_CASTER);
    }
};

// 207645 - Blink: he arrives, out of sight for a moment. The spell itself ends 207644, so it goes on after that
class spell_kathranatir_blink_teleport : public SpellScript
{
    void HandleAfterHit()
    {
        Unit* caster = GetCaster();
        if (Aura* aura = caster->AddAura(SPELL_BLINK, caster))
        {
            aura->SetMaxDuration(100);
            aura->SetDuration(100);
        }
    }

    void Register() override
    {
        AfterHit += SpellHitFn(spell_kathranatir_blink_teleport::HandleAfterHit);
    }
};

// 203363 - Mark of the Guardian: the orb shows above the Forge only, not on the mage as well
class spell_mark_of_the_guardian_lift : public AuraScript
{
    // The mage alone gets this effect
    void HandleApply(AuraEffect const* /*aurEff*/, AuraEffectHandleModes /*mode*/)
    {
        GetAura()->SetSpellVisual({});
    }

    void Register() override
    {
        AfterEffectApply += AuraEffectApplyFn(spell_mark_of_the_guardian_lift::HandleApply, EFFECT_1, SPELL_AURA_MOD_PACIFY_SILENCE, AURA_EFFECT_HANDLE_REAL);
    }
};

// 223147 - Void Blast: the barrier throws the mage back
class spell_violet_hold_void_blast : public SpellScript
{
    void SetDest(SpellDestination& dest)
    {
        dest.Relocate(VoidBlastPlace);
    }

    void Register() override
    {
        OnDestinationTargetSelect += SpellDestinationTargetSelectFn(spell_violet_hold_void_blast::SetDest, EFFECT_0, TARGET_DEST_NEARBY_ENTRY);
    }
};

// 88885 - Reverse Cast Ride Seat 1: the summoner gets on
class spell_reverse_cast_ride_seat_1 : public SpellScript
{
    void HandleScript(SpellEffIndex /*effIndex*/)
    {
        if (Unit* caster = GetCaster())
            GetHitUnit()->CastSpell(caster, uint32(GetEffectValue()), true);
    }

    void Register() override
    {
        OnEffectHitTarget += SpellEffectFn(spell_reverse_cast_ride_seat_1::HandleScript, EFFECT_0, SPELL_EFFECT_SCRIPT_EFFECT);
    }
};

// 203675 - Transporting: the Forge and the mage leave for the hall
class spell_mage_transport_the_forge : public SpellScript
{
    void HandleCast()
    {
        if (Player* player = GetCaster()->ToPlayer())
            GameEvents::Trigger(GAME_EVENT_FORGE_TRANSPORTED, player, nullptr);
    }

    void Register() override
    {
        OnCast += SpellCastFn(spell_mage_transport_the_forge::HandleCast);
    }
};

// 41036 - The Dreadlord's Prize: whoever gives it up inside is put out at the door, on the way there the mage's own Meryl goes
class quest_the_dreadlords_prize : public QuestScript
{
public:
    quest_the_dreadlords_prize() : QuestScript("quest_the_dreadlords_prize") { }

    void OnQuestStatusChange(Player* player, Quest const* /*quest*/, QuestStatus /*oldStatus*/, QuestStatus newStatus) override
    {
        if (newStatus != QUEST_STATUS_NONE)
            return;
        if (player->GetMapId() != MAP_VIOLET_HOLD)
        {
            if (Creature* running = FindRunningMeryl(player))
                running->DespawnOrUnsummon();
            // The quest has no flag for it: Meryl is back in the Violet Gate
            PhasingHandler::OnConditionChange(player);
            return;
        }
        if (WorldSafeLocsEntry const* exit = sWorldSafeLocsStore.LookupEntry(SAFE_LOC_EXIT))
            player->TeleportTo(exit->MapID, exit->Loc.X, exit->Loc.Y, exit->Loc.Z, exit->Facing * float(M_PI) / 180.0f);
    }
};
}

void AddSC_instance_forge_of_the_guardian()
{
    using namespace ForgeOfTheGuardian;
    new instance_violet_hold_acquisition();
    RegisterCreatureAI(npc_kathranatir_violet_hold);
    RegisterCreatureAI(npc_meryl_violet_hold);
    RegisterCreatureAI(npc_siphoning_rift);
    RegisterCreatureAI(npc_player_levitate_bunny);
    RegisterCreatureAI(npc_meryl_dalaran);
    RegisterCreatureAI(npc_meryl_to_the_violet_hold);
    RegisterCreatureAI(npc_meryl_hall_of_the_guardian);
    new condition_meryl_at_the_violet_hold();
    RegisterSpellScript(spell_kathranatir_blink);
    RegisterSpellScript(spell_kathranatir_blink_teleport);
    RegisterSpellScript(spell_mark_of_the_guardian_lift);
    RegisterSpellScript(spell_violet_hold_void_blast);
    RegisterSpellScript(spell_reverse_cast_ride_seat_1);
    RegisterSpellScript(spell_mage_transport_the_forge);
    new quest_the_dreadlords_prize();
}
