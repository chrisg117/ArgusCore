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
#include "DB2Stores.h"
#include "GameObject.h"
#include "GameObjectAI.h"
#include "GameTables.h"
#include "Item.h"
#include "MotionMaster.h"
#include "MoveSplineInit.h"
#include "ObjectAccessor.h"
#include "ObjectMgr.h"
#include "Player.h"
#include "PlayerChoice.h"
#include "QuestDef.h"
#include "ScriptedCreature.h"
#include "SpellAuraEffects.h"
#include "SpellAuras.h"
#include "SpellInfo.h"
#include "SpellScript.h"
#include "TaskScheduler.h"
#include "TemporarySummon.h"

enum AnUrgentGatheringData
{
    QUEST_AN_URGENT_GATHERING               = 38710,

    SAY_MAXWELL_GREETING                    = 0, // 93997
    SAY_MAXWELL_REMINDER                    = 1, // 114358-114361
    SAY_MAXWELL_MEET_ME                     = 2  // 114364
};

// 92909 - Lord Maxwell Tyrosus: summoned in Dalaran by 190886 (from the 7.0 Order Campaign aura 224240), for the
// summoning paladin alone. He greets them, offers An Urgent Gathering (our own data) and reminds them until it is taken
struct npc_lord_maxwell_tyrosus_dalaran : public ScriptedAI
{
    npc_lord_maxwell_tyrosus_dalaran(Creature* creature) : ScriptedAI(creature) { }

    void IsSummonedBy(WorldObject* summoner) override
    {
        Player* player = summoner->ToPlayer();
        if (!player)
            return;

        _playerGuid = player->GetGUID();
        me->SetFacingToObject(player);
        _scheduler.Schedule(1s, [this](TaskContext /*context*/)
        {
            if (Player* player = ObjectAccessor::GetPlayer(*me, _playerGuid))
                Talk(SAY_MAXWELL_GREETING, player);
        }).Schedule(30s, [this](TaskContext context)
        {
            Player* player = ObjectAccessor::GetPlayer(*me, _playerGuid);
            if (!player || player->GetQuestStatus(QUEST_AN_URGENT_GATHERING) != QUEST_STATUS_NONE)
                return;

            Talk(SAY_MAXWELL_REMINDER, player);
            context.Repeat(45s);
        });
    }

    void OnQuestAccept(Player* player, Quest const* quest) override
    {
        if (quest->GetQuestId() != QUEST_AN_URGENT_GATHERING)
            return;

        _scheduler.CancelAll();
        Talk(SAY_MAXWELL_MEET_ME, player);
        me->DespawnOrUnsummon(8s);
    }

    void UpdateAI(uint32 diff) override
    {
        _scheduler.Update(diff);
    }

private:
    TaskScheduler _scheduler;
    ObjectGuid _playerGuid;
};

enum WeaponsOfLegendData
{
    QUEST_WEAPONS_OF_LEGEND                 = 40408,

    PLAYERCHOICE_RESPONSE_RETRIBUTION       = 2351,

    SPELL_RETRIBUTION_CHOSEN                = 197127,

    SPELL_FORCE_SPECIALIZATION_HOLY         = 211238,
    SPELL_FORCE_SPECIALIZATION_PROTECTION   = 211239
};

// 235 - Weapons of Legend: Retribution (Holy and Protection have no artifact quest yet)
class playerchoice_weapons_of_legend_paladin : public PlayerChoiceScript
{
public:
    playerchoice_weapons_of_legend_paladin() : PlayerChoiceScript("playerchoice_weapons_of_legend_paladin") { }

    void OnResponse(WorldObject* /*object*/, Player* player, PlayerChoice const* /*choice*/, PlayerChoiceResponse const* response) override
    {
        // The first pick credits the quest; a late click on the window must not pick a second weapon
        if (player->GetQuestStatus(QUEST_WEAPONS_OF_LEGEND) != QUEST_STATUS_INCOMPLETE)
            return;

        if (response->ResponseId == PLAYERCHOICE_RESPONSE_RETRIBUTION)
            player->CastSpell(player, SPELL_RETRIBUTION_CHOSEN, CastSpellExtraArgsInit{ .TriggerFlags = TRIGGERED_FULL_MASK });
    }
};

// 211238 - Force Specialization (Holy)
// 211239 - Force Specialization (Protection)
// 211240 - Force Specialization (Retribution)
class spell_paladin_force_specialization : public SpellScript
{
    void HandleDummy(SpellEffIndex /*effIndex*/) const
    {
        Player* player = GetHitUnit()->ToPlayer();
        if (!player)
            return;

        ChrSpecialization spec = ChrSpecialization::PaladinRetribution;
        if (GetSpellInfo()->Id == SPELL_FORCE_SPECIALIZATION_HOLY)
            spec = ChrSpecialization::PaladinHoly;
        else if (GetSpellInfo()->Id == SPELL_FORCE_SPECIALIZATION_PROTECTION)
            spec = ChrSpecialization::PaladinProtection;

        player->ActivateTalentGroup(sChrSpecializationStore.AssertEntry(AsUnderlyingType(spec)));
    }

    void Register() override
    {
        OnEffectHitTarget += SpellEffectFn(spell_paladin_force_specialization::HandleDummy, EFFECT_0, SPELL_EFFECT_DUMMY);
    }
};

enum UthersTombData
{
    QUEST_KEEPING_THE_PEACE                 = 42771,
    QUEST_THE_LIGHT_REVEALS                 = 42773,

    // quest_objectives.ID
    OBJECTIVE_SPIRITS_EXORCISED             = 284748,
    OBJECTIVE_DARGAL_SLAIN                  = 285316,
    OBJECTIVE_JOIN_MAXWELL                  = 284765,

    NPC_MAXWELL_TO_THE_TOMB                 = 108783,
    NPC_DISTURBED_RESIDENT_1                = 108824,
    NPC_RELEASED_SPIRIT_1                   = 108845,
    NPC_RELEASED_SPIRIT_2                   = 108846,
    NPC_CANNONEER_DARGAL                    = 110635,

    SPELL_SHRAPNEL_BLAST                    = 221357,
    SPELL_JOIN_MAXWELL_PERIODIC             = 216536,
    SPELL_JOIN_MAXWELL_CREDIT               = 216535,
    SPELL_DEEP_CONTEMPLATION                = 216268,
    SPELL_COMMUNE_CREDIT                    = 216406,

    SAY_MAXWELL_LIGHT_REVEALED              = 0, // 108776: 114622

    SAY_MAXWELL_MORE_THAN_THE_LIVING        = 0, // 108783: 114476
    SAY_MAXWELL_PREPARE_THE_CEREMONY        = 1, // 114490
    SAY_MAXWELL_JUST_AHEAD                  = 2, // 114565
    SAY_MAXWELL_WHEN_YOU_ARE_READY          = 3, // 114575

    SAY_DARGAL_AGGRO                        = 0, // 118697
    SAY_DARGAL_COMBAT                       = 1, // 118698, 118701
    SAY_DARGAL_DEATH                        = 2, // 118702

    POINT_TOMB_GATE                         = 1,
    POINT_TOMB                              = 2
};

static constexpr float UthersTombSearchRange = 100.0f;
static constexpr int32 SpiritsToExorcise = 9;
static constexpr float DargalSummonDistance = 15.0f;

Position const TombGatePosition = { 1018.0f, -1803.0f, 77.44f };
Position const TombPosition = { 981.908f, -1823.85f, 80.4872f, 3.42f };

// 108824, 108847 - Disturbed Resident
struct npc_disturbed_resident : public ScriptedAI
{
    npc_disturbed_resident(Creature* creature) : ScriptedAI(creature) { }

    // Only players on Keeping the Peace see the residents
    bool CanAIAttack(Unit const* target) const override
    {
        Player const* player = target->GetCharmerOrOwnerPlayerOrPlayerItself();
        return player && player->GetQuestStatus(QUEST_KEEPING_THE_PEACE) == QUEST_STATUS_INCOMPLETE;
    }

    void JustDied(Unit* killer) override
    {
        me->SummonCreature(me->GetEntry() == NPC_DISTURBED_RESIDENT_1 ? NPC_RELEASED_SPIRIT_1 : NPC_RELEASED_SPIRIT_2, me->GetPosition(), TEMPSUMMON_TIMED_DESPAWN, 6s);

        // The ninth spirit brings Cannoneer Dargal; a later one brings him again for a player who lost him
        Player* player = killer ? killer->GetCharmerOrOwnerPlayerOrPlayerItself() : nullptr;
        if (!player || player->GetQuestStatus(QUEST_KEEPING_THE_PEACE) != QUEST_STATUS_INCOMPLETE
            || player->GetQuestObjectiveData(QUEST_KEEPING_THE_PEACE, OBJECTIVE_SPIRITS_EXORCISED) < SpiritsToExorcise
            || player->GetQuestObjectiveData(QUEST_KEEPING_THE_PEACE, OBJECTIVE_DARGAL_SLAIN) > 0
            || player->FindNearestCreatureWithOptions(UthersTombSearchRange, { .CreatureId = NPC_CANNONEER_DARGAL, .IgnorePhases = true,
                .PrivateObjectOwnerGuid = player->GetGUID() }))
            return;

        // Not by the data's 228199: a summon spell gives him the player's level but the health and damage of his own (110)
        Position pos = player->GetNearPosition(DargalSummonDistance, float(M_PI));
        pos.SetOrientation(pos.GetAbsoluteAngle(player));
        player->SummonCreature(NPC_CANNONEER_DARGAL, pos, TEMPSUMMON_CORPSE_TIMED_DESPAWN, 10s, 0, 0, player->GetGUID());
    }
};

// 110635 - Cannoneer Dargal
struct npc_cannoneer_dargal : public ScriptedAI
{
    npc_cannoneer_dargal(Creature* creature) : ScriptedAI(creature) { }

    void IsSummonedBy(WorldObject* summoner) override
    {
        if (Player* player = summoner->ToPlayer())
            AttackStart(player);
    }

    void JustEngagedWith(Unit* /*who*/) override
    {
        Talk(SAY_DARGAL_AGGRO);
        _scheduler.Schedule(8s, [this](TaskContext context)
        {
            Talk(SAY_DARGAL_COMBAT);
            context.Repeat(15s);
        }).Schedule(5s, [this](TaskContext context)
        {
            DoCastVictim(SPELL_SHRAPNEL_BLAST);
            context.Repeat(14s);
        });
    }

    void EnterEvadeMode(EvadeReason /*why*/) override
    {
        me->DespawnOrUnsummon();
    }

    void JustDied(Unit* /*killer*/) override
    {
        _scheduler.CancelAll();
        Talk(SAY_DARGAL_DEATH);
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

// 108776 - Lord Maxwell Tyrosus, at the cemetery, outside and inside the tomb
struct npc_lord_maxwell_tyrosus_uthers_tomb : public ScriptedAI
{
    npc_lord_maxwell_tyrosus_uthers_tomb(Creature* creature) : ScriptedAI(creature) { }

    void OnQuestAccept(Player* player, Quest const* quest) override
    {
        if (quest->GetQuestId() != QUEST_THE_LIGHT_REVEALS)
            return;

        // He leads the way as a copy of the player's own; this one is no longer seen by them
        player->CastSpell(player, SPELL_JOIN_MAXWELL_PERIODIC, CastSpellExtraArgsInit{ .TriggerFlags = TRIGGERED_FULL_MASK });
        player->SummonCreature(NPC_MAXWELL_TO_THE_TOMB, me->GetPosition(), TEMPSUMMON_TIMED_DESPAWN, 10min, 0, 0, player->GetGUID());
    }

    void OnQuestReward(Player* player, Quest const* quest, LootItemType /*type*/, uint32 /*opt*/) override
    {
        if (quest->GetQuestId() == QUEST_THE_LIGHT_REVEALS)
            Talk(SAY_MAXWELL_LIGHT_REVEALED, player);
    }
};

// 108783 - Lord Maxwell Tyrosus: the one who leaves the cemetery once Seeking Guidance is done (216037), and the one who
// leads the player into the tomb on The Light Reveals
struct npc_lord_maxwell_tyrosus_to_the_tomb : public ScriptedAI
{
    npc_lord_maxwell_tyrosus_to_the_tomb(Creature* creature) : ScriptedAI(creature) { }

    void IsSummonedBy(WorldObject* summoner) override
    {
        Player* player = summoner->ToPlayer();
        if (!player)
            return;

        _playerGuid = player->GetGUID();
        me->SetWalk(true);
        if (player->GetQuestStatus(QUEST_THE_LIGHT_REVEALS) == QUEST_STATUS_INCOMPLETE)
        {
            _scheduler.Schedule(1s, [this](TaskContext /*context*/) { TalkToPlayer(SAY_MAXWELL_JUST_AHEAD); })
                .Schedule(3s, [this](TaskContext /*context*/) { me->GetMotionMaster()->MovePoint(POINT_TOMB, TombPosition); })
                .Schedule(500ms, [this](TaskContext context)
                {
                    // The quest is abandoned or done, or the player is gone: the spawned Maxwells take over again
                    Player* player = ObjectAccessor::GetPlayer(*me, _playerGuid);
                    if (player && player->GetQuestStatus(QUEST_THE_LIGHT_REVEALS) == QUEST_STATUS_INCOMPLETE)
                    {
                        context.Repeat();
                        return;
                    }

                    if (player)
                        player->RemoveAurasDueToSpell(SPELL_JOIN_MAXWELL_PERIODIC);
                    me->DespawnOrUnsummon();
                });
            return;
        }

        _scheduler.Schedule(1s, [this](TaskContext /*context*/) { TalkToPlayer(SAY_MAXWELL_MORE_THAN_THE_LIVING); })
            .Schedule(7s, [this](TaskContext /*context*/) { TalkToPlayer(SAY_MAXWELL_PREPARE_THE_CEREMONY); })
            .Schedule(11s, [this](TaskContext /*context*/) { me->GetMotionMaster()->MovePoint(POINT_TOMB_GATE, TombGatePosition); });
    }

    void MovementInform(uint32 type, uint32 id) override
    {
        if (type != POINT_MOTION_TYPE)
            return;

        if (id == POINT_TOMB_GATE)
            me->DespawnOrUnsummon();
        else if (id == POINT_TOMB)
        {
            me->SetFacingTo(TombPosition.GetOrientation());
            TalkToPlayer(SAY_MAXWELL_WHEN_YOU_ARE_READY);
            _scheduler.Schedule(2s, [this](TaskContext /*context*/) { me->SetStandState(UNIT_STAND_STATE_KNEEL); });
        }
    }

    void UpdateAI(uint32 diff) override
    {
        _scheduler.Update(diff);
    }

private:
    void TalkToPlayer(uint8 line)
    {
        if (Player* player = ObjectAccessor::GetPlayer(*me, _playerGuid))
            Talk(line, player);
    }

    TaskScheduler _scheduler;
    ObjectGuid _playerGuid;
};

// The periodic credit (216536) is lost with a logout or a death: a player who stands in for it gets it back
class player_paladin_the_light_reveals : public PlayerScript
{
public:
    player_paladin_the_light_reveals() : PlayerScript("player_paladin_the_light_reveals") { }

    void OnLogin(Player* player, bool /*firstLogin*/) override
    {
        GiveJoinCredit(player);
    }

    void OnPlayerRepop(Player* player) override
    {
        GiveJoinCredit(player);
    }

private:
    static void GiveJoinCredit(Player* player)
    {
        if (player->GetQuestStatus(QUEST_THE_LIGHT_REVEALS) == QUEST_STATUS_INCOMPLETE
            && player->GetQuestObjectiveData(QUEST_THE_LIGHT_REVEALS, OBJECTIVE_JOIN_MAXWELL) == 0)
            player->CastSpell(player, SPELL_JOIN_MAXWELL_CREDIT, CastSpellExtraArgsInit{ .TriggerFlags = TRIGGERED_FULL_MASK });
    }
};

static void FinishCommuning(Player* player)
{
    if (player->GetQuestStatus(QUEST_THE_LIGHT_REVEALS) == QUEST_STATUS_INCOMPLETE)
        player->CastSpell(player, SPELL_COMMUNE_CREDIT, CastSpellExtraArgsInit{ .TriggerFlags = TRIGGERED_FULL_MASK });
}

// 216268 - Deep Contemplation: holds the player for the scene (216309, 1334). It also ends the ceremony for a client that
// never reports the scene's end, and shows the light on the statue while it lasts
class spell_paladin_deep_contemplation : public AuraScript
{
    void HandleApply(AuraEffect const* /*aurEff*/, AuraEffectHandleModes /*mode*/) const
    {
        Player* player = GetTarget()->ToPlayer();
        if (!player)
            return;

        // The scene has its own Maxwell
        std::list<Creature*> copies;
        player->GetCreatureListWithEntryInGrid(copies, NPC_MAXWELL_TO_THE_TOMB, UthersTombSearchRange);
        for (Creature* maxwell : copies)
            if (maxwell->GetPrivateObjectOwner() == player->GetGUID())
                maxwell->DespawnOrUnsummon();

        player->UpdateObjectVisibility();
    }

    void HandleRemove(AuraEffect const* /*aurEff*/, AuraEffectHandleModes /*mode*/) const
    {
        Player* player = GetTarget()->ToPlayer();
        if (!player)
            return;

        if (GetTargetApplication()->GetRemoveMode() == AURA_REMOVE_BY_EXPIRE)
            FinishCommuning(player);

        player->UpdateObjectVisibility();
    }

    void Register() override
    {
        AfterEffectApply += AuraEffectApplyFn(spell_paladin_deep_contemplation::HandleApply, EFFECT_0, SPELL_AURA_MOD_STUN, AURA_EFFECT_HANDLE_REAL);
        AfterEffectRemove += AuraEffectRemoveFn(spell_paladin_deep_contemplation::HandleRemove, EFFECT_0, SPELL_AURA_MOD_STUN, AURA_EFFECT_HANDLE_REAL);
    }
};

// 1334 - Uther Ceremony (package 1660): watched or skipped, its end gives the credit and lets the player go
class scene_paladin_uther_ceremony : public SceneScript
{
public:
    scene_paladin_uther_ceremony() : SceneScript("scene_paladin_uther_ceremony") { }

    void OnSceneComplete(Player* player, uint32 /*sceneInstanceID*/, SceneTemplate const* /*sceneTemplate*/) override
    {
        EndScene(player);
    }

    void OnSceneCancel(Player* player, uint32 /*sceneInstanceID*/, SceneTemplate const* /*sceneTemplate*/) override
    {
        EndScene(player);
    }

private:
    static void EndScene(Player* player)
    {
        FinishCommuning(player);
        player->RemoveAurasDueToSpell(SPELL_DEEP_CONTEMPLATION);
    }
};

enum AUnitedForceData
{
    QUEST_WE_MEET_AT_LIGHTS_HOPE            = 38576,
    QUEST_WE_MEET_AT_LIGHTS_HOPE_FLIGHT     = 42811,
    QUEST_WE_MEET_AT_LIGHTS_HOPE_SANCTUM    = 42812,
    QUEST_A_UNITED_FORCE                    = 38566,
    QUEST_RISE_CHAMPIONS                    = 39696,

    // quest_objectives.ID
    OBJECTIVE_WALK_WITH_MAXWELL             = 280781,
    OBJECTIVE_LIBRAM_SIGNED                 = 278031,

    NPC_MAXWELL_SANCTUM                     = 100031,
    NPC_MAXWELL_CEREMONY                    = 103479,
    NPC_LADY_LIADRIN_CEREMONY               = 100239,
    NPC_VINDICATOR_BOROS_CEREMONY           = 100240,

    SPELL_SECRET_DOOR_CREDIT                = 197423,
    SPELL_ORDER_FORMED                      = 191544,

    SAY_MAXWELL_NEED_A_LEADER               = 0, // 103479: 94425
    SAY_MAXWELL_PALADINS_OF_AZEROTH         = 1, // 94426
    SAY_MAXWELL_MOMENT_OF_SILENCE           = 2, // 98557
    SAY_MAXWELL_INSCRIBE_YOUR_NAME          = 3, // 101715
    SAY_MAXWELL_NOBLE_DEEDS                 = 4, // 94427
    SAY_MAXWELL_STAND_TOGETHER              = 5, // 98559
    SAY_MAXWELL_SILVER_HAND_REBORN          = 6, // 94428
    SAY_LIADRIN_STAND_BY_YOU                = 0, // 100239: 98600
    SAY_BOROS_PLEDGE                        = 0, // 100240: 98602
    SAY_MAXWELL_MY_LIFE                     = 0, // 90259: 120614

    POINT_LIBRAM                            = 1,
    POINT_SPEECH                            = 2,
    POINT_RETURN                            = 3,
    POINT_KNEEL                             = 4
};

static constexpr float CeremonyRange = 100.0f;
static constexpr float CeremonyLeaveRange = 150.0f;
static constexpr float CeremonyWalkSpeed = 2.5f;

// Down the aisle and up the steps, right of the altar, to the Libram
static std::array<G3D::Vector3, 9> const CeremonyWalk =
{ {
    { 2455.00f, -5433.00f, 48.90f },
    { 2458.60f, -5435.00f, 47.60f },
    { 2461.50f, -5437.80f, 46.79f },
    { 2488.10f, -5462.00f, 46.79f },
    { 2489.50f, -5463.50f, 46.79f },
    { 2493.80f, -5467.70f, 48.92f },
    { 2497.40f, -5471.00f, 48.92f },
    { 2506.00f, -5479.20f, 51.66f },
    { 2506.90f, -5480.00f, 51.66f }
} };
// To the front of the landing for the speech, and back
static std::array<G3D::Vector3, 5> const SpeechWalk =
{ {
    { 2506.90f, -5480.00f, 51.66f },
    { 2506.00f, -5479.20f, 51.66f },
    { 2497.40f, -5471.00f, 48.92f },
    { 2494.60f, -5468.40f, 48.92f },
    { 2493.80f, -5467.70f, 48.92f }
} };
static std::array<G3D::Vector3, 5> const ReturnWalk =
{ {
    { 2493.80f, -5467.70f, 48.92f },
    { 2494.60f, -5468.40f, 48.92f },
    { 2497.40f, -5471.00f, 48.92f },
    { 2506.00f, -5479.20f, 51.66f },
    { 2506.90f, -5480.00f, 51.66f }
} };

// Lady Liadrin and Vindicator Boros step out of their pews and kneel before the altar
struct CeremonyPledger
{
    uint32 Entry;
    Position Seat;
    std::array<G3D::Vector3, 3> Path;
};
static std::array<CeremonyPledger, 2> const CeremonyPledgers =
{ {
    { NPC_LADY_LIADRIN_CEREMONY, { 2468.97f, -5472.93f, 47.05f, 5.52f },
        { { { 2468.97f, -5472.93f, 46.79f }, { 2471.10f, -5474.85f, 46.79f }, { 2481.87f, -5466.20f, 46.79f } } } },
    { NPC_VINDICATOR_BOROS_CEREMONY, { 2492.36f, -5449.22f, 47.05f, 5.52f },
        { { { 2492.36f, -5449.22f, 46.79f }, { 2493.84f, -5450.48f, 46.79f }, { 2485.45f, -5462.25f, 46.79f } } } }
} };
static constexpr float KneelOrientation = 5.55f;

template <size_t N>
static void WalkPath(Creature* walker, uint32 pointId, std::array<G3D::Vector3, N> const& points)
{
    walker->GetMotionMaster()->LaunchMoveSpline([&points](Movement::MoveSplineInit& init)
    {
        Movement::PointsArray path(points.begin(), points.end());
        init.MovebyPath(path);
        init.SetWalk(true);
        init.SetVelocity(CeremonyWalkSpeed);
    }, pointId, MOTION_PRIORITY_NORMAL, POINT_MOTION_TYPE);
}
Position const CeremonyStartPosition = { 2455.0f, -5433.0f, 48.90f, 2.37f };
Position const LibramPosition = { 2506.9f, -5480.0f, 51.66f, 2.37f };

static bool IsInCeremony(Player const* player)
{
    return player->GetQuestStatus(QUEST_A_UNITED_FORCE) == QUEST_STATUS_INCOMPLETE;
}

// 252662 - Secret Door, in the floor of Light's Hope Chapel
struct go_lights_hope_secret_door : public GameObjectAI
{
    using GameObjectAI::GameObjectAI;

    bool OnGossipHello(Player* player) override
    {
        for (uint32 questId : { QUEST_WE_MEET_AT_LIGHTS_HOPE, QUEST_WE_MEET_AT_LIGHTS_HOPE_FLIGHT, QUEST_WE_MEET_AT_LIGHTS_HOPE_SANCTUM })
        {
            if (player->GetQuestStatus(questId) == QUEST_STATUS_INCOMPLETE)
            {
                player->CastSpell(player, SPELL_SECRET_DOOR_CREDIT, true);
                break;
            }
        }

        return false;
    }

    // From below, the panel opens as the player comes up the stairs
    void UpdateAI(uint32 diff) override
    {
        _checkTimer += diff;
        if (_checkTimer < CheckInterval)
            return;

        _checkTimer = 0;
        if (me->GetGoState() != GO_STATE_READY)
            return;

        std::vector<Player*> players;
        me->GetPlayerListInGrid(players, OpenFromBelowRange);
        for (Player* player : players)
        {
            if (player->GetPositionZ() < me->GetPositionZ() - 1.0f)
            {
                me->UseDoorOrButton();
                break;
            }
        }
    }

private:
    static constexpr uint32 CheckInterval = 500;
    static constexpr float OpenFromBelowRange = 8.0f;

    uint32 _checkTimer = 0;
};

// 100031 - Lord Maxwell Tyrosus, at the entrance of the Hall of Champions: hands each player over to a Maxwell of their own
struct npc_lord_maxwell_tyrosus_sanctum : public ScriptedAI
{
    npc_lord_maxwell_tyrosus_sanctum(Creature* creature) : ScriptedAI(creature) { }

    void OnQuestAccept(Player* player, Quest const* quest) override
    {
        if (quest->GetQuestId() == QUEST_A_UNITED_FORCE)
            SummonCompanion(player);
    }

    void UpdateAI(uint32 diff) override
    {
        _checkTimer += diff;
        if (_checkTimer < CheckInterval)
            return;

        // A player who comes back in the middle of the ceremony takes it up where it was
        _checkTimer = 0;
        std::vector<Player*> players;
        me->GetPlayerListInGrid(players, CeremonyRange);
        for (Player* player : players)
            if (IsInCeremony(player))
                SummonCompanion(player);
    }

private:
    void SummonCompanion(Player* player)
    {
        ObjectGuid& companionGuid = _companions[player->GetGUID()];
        if (ObjectAccessor::GetCreature(*me, companionGuid))
            return;

        bool const walked = player->GetQuestObjectiveData(QUEST_A_UNITED_FORCE, OBJECTIVE_WALK_WITH_MAXWELL) > 0;
        if (TempSummon* companion = player->SummonCreature(NPC_MAXWELL_CEREMONY, walked ? LibramPosition : CeremonyStartPosition,
            TEMPSUMMON_MANUAL_DESPAWN, 0s, 0, 0, player->GetGUID()))
            companionGuid = companion->GetGUID();
    }

    static constexpr uint32 CheckInterval = 2 * IN_MILLISECONDS;

    std::unordered_map<ObjectGuid, ObjectGuid> _companions;
    uint32 _checkTimer = 0;
};

// 103479 - Lord Maxwell Tyrosus, leading the ceremony. Timed by a recording of the live game
struct npc_lord_maxwell_tyrosus_ceremony : public ScriptedAI
{
    npc_lord_maxwell_tyrosus_ceremony(Creature* creature) : ScriptedAI(creature) { }

    void IsSummonedBy(WorldObject* summoner) override
    {
        Player* player = summoner->ToPlayer();
        if (!player)
            return;

        _playerGuid = player->GetGUID();
        _scheduler.Schedule(500ms, [this](TaskContext context)
        {
            Player* player = ObjectAccessor::GetPlayer(*me, _playerGuid);
            if (!player || !IsInCeremony(player) || !player->IsInDist(me, CeremonyLeaveRange))
            {
                me->DespawnOrUnsummon();
                return;
            }

            if (!_speaking && player->GetQuestObjectiveData(QUEST_A_UNITED_FORCE, OBJECTIVE_LIBRAM_SIGNED) > 0)
                HoldSpeech();
            context.Repeat();
        });

        if (player->GetQuestObjectiveData(QUEST_A_UNITED_FORCE, OBJECTIVE_WALK_WITH_MAXWELL) > 0)
            return;

        _scheduler.Schedule(1s, [this](TaskContext /*context*/) { TalkToPlayer(SAY_MAXWELL_NEED_A_LEADER); })
            .Schedule(13s, [this](TaskContext /*context*/) { Walk(POINT_LIBRAM, CeremonyWalk); })
            .Schedule(18s, [this](TaskContext /*context*/) { TalkToPlayer(SAY_MAXWELL_PALADINS_OF_AZEROTH); })
            .Schedule(34s, [this](TaskContext /*context*/) { TalkToPlayer(SAY_MAXWELL_MOMENT_OF_SILENCE); });
    }

    void MovementInform(uint32 type, uint32 id) override
    {
        if (type != POINT_MOTION_TYPE)
            return;

        me->SetFacingTo(LibramPosition.GetOrientation());
        if (id != POINT_LIBRAM)
            return;

        _scheduler.Schedule(4s, [this](TaskContext /*context*/) { TalkToPlayer(SAY_MAXWELL_INSCRIBE_YOUR_NAME); })
            .Schedule(9s, [this](TaskContext /*context*/)
            {
                if (Player* player = ObjectAccessor::GetPlayer(*me, _playerGuid))
                    player->KilledMonsterCredit(NPC_MAXWELL_SANCTUM);
            });
    }

    void UpdateAI(uint32 diff) override
    {
        _scheduler.Update(diff);
    }

private:
    void HoldSpeech()
    {
        _speaking = true;
        SeatPledgers();
        _scheduler.Schedule(1s, [this](TaskContext /*context*/)
        {
            TalkToPlayer(SAY_MAXWELL_NOBLE_DEEDS);
            Walk(POINT_SPEECH, SpeechWalk);
        }).Schedule(23s, [this](TaskContext /*context*/)
        {
            TalkToPlayer(SAY_MAXWELL_STAND_TOGETHER);
        }).Schedule(39s, [this](TaskContext /*context*/)
        {
            // Each speaks from the pew and then walks out
            LetSpeak(0, SAY_LIADRIN_STAND_BY_YOU);
            SendPledger(0);
        }).Schedule(45s, [this](TaskContext /*context*/)
        {
            LetSpeak(1, SAY_BOROS_PLEDGE);
            SendPledger(1);
        }).Schedule(51s, [this](TaskContext /*context*/)
        {
            TalkToPlayer(SAY_MAXWELL_SILVER_HAND_REBORN);
            if (Player* player = ObjectAccessor::GetPlayer(*me, _playerGuid))
                player->CastSpell(player, SPELL_ORDER_FORMED, true);
        }).Schedule(54s, [this](TaskContext /*context*/)
        {
            Walk(POINT_RETURN, ReturnWalk);
        });
    }

    template <size_t N>
    void Walk(uint32 pointId, std::array<G3D::Vector3, N> const& points)
    {
        WalkPath(me, pointId, points);
    }

    // The player's own Liadrin and Boros take the place of the ones in the pews, which the player no longer sees
    void SeatPledgers()
    {
        Player* player = ObjectAccessor::GetPlayer(*me, _playerGuid);
        if (!player)
            return;

        for (size_t i = 0; i < CeremonyPledgers.size(); ++i)
        {
            std::list<Creature*> creatures;
            me->GetCreatureListWithEntryInGrid(creatures, CeremonyPledgers[i].Entry, CeremonyRange);
            for (Creature* creature : creatures)
                if (creature->GetPrivateObjectOwner() == _playerGuid)
                    _pledgerGuids[i] = creature->GetGUID();

            if (_pledgerGuids[i].IsEmpty())
                if (TempSummon* pledger = player->SummonCreature(CeremonyPledgers[i].Entry, CeremonyPledgers[i].Seat, TEMPSUMMON_MANUAL_DESPAWN, 0s, 0, 0, _playerGuid))
                    _pledgerGuids[i] = pledger->GetGUID();
        }
    }

    void SendPledger(size_t index)
    {
        if (Creature* pledger = ObjectAccessor::GetCreature(*me, _pledgerGuids[index]))
        {
            pledger->SetStandState(UNIT_STAND_STATE_STAND);
            WalkPath(pledger, POINT_KNEEL, CeremonyPledgers[index].Path);
        }
    }

    void LetSpeak(size_t index, uint8 line)
    {
        if (Creature* speaker = ObjectAccessor::GetCreature(*me, _pledgerGuids[index]))
            if (speaker->IsAIEnabled())
                speaker->AI()->Talk(line, ObjectAccessor::GetPlayer(*me, _playerGuid));
    }

    void TalkToPlayer(uint8 line)
    {
        if (Player* player = ObjectAccessor::GetPlayer(*me, _playerGuid))
            Talk(line, player);
    }

    TaskScheduler _scheduler;
    ObjectGuid _playerGuid;
    std::array<ObjectGuid, 2> _pledgerGuids;
    bool _speaking = false;
};

// 100239, 100240 - Lady Liadrin and Vindicator Boros: the player's own, who leave the pews to kneel before the new Highlord
struct npc_sanctum_ceremony_pledger : public ScriptedAI
{
    npc_sanctum_ceremony_pledger(Creature* creature) : ScriptedAI(creature) { }

    void IsSummonedBy(WorldObject* summoner) override
    {
        Player* player = summoner->ToPlayer();
        if (!player)
            return;

        _playerGuid = player->GetGUID();
        me->SetStandState(UNIT_STAND_STATE_SIT_MEDIUM_CHAIR);

        // They stand once A United Force is turned in, and stay while the player is in the Sanctum
        _scheduler.Schedule(2s, [this](TaskContext context)
        {
            Player* player = ObjectAccessor::GetPlayer(*me, _playerGuid);
            if (!player || !player->IsInDist(me, CeremonyLeaveRange) || player->GetQuestStatus(QUEST_A_UNITED_FORCE) == QUEST_STATUS_NONE)
            {
                me->DespawnOrUnsummon();
                return;
            }

            if (player->GetQuestStatus(QUEST_A_UNITED_FORCE) == QUEST_STATUS_REWARDED && me->GetStandState() == UNIT_STAND_STATE_KNEEL)
                me->SetStandState(UNIT_STAND_STATE_STAND);

            context.Repeat();
        });
    }

    void MovementInform(uint32 type, uint32 id) override
    {
        if (type != POINT_MOTION_TYPE || id != POINT_KNEEL)
            return;

        me->SetFacingTo(KneelOrientation);
        me->SetStandState(UNIT_STAND_STATE_KNEEL);
    }

    void UpdateAI(uint32 diff) override
    {
        _scheduler.Update(diff);
    }

private:
    TaskScheduler _scheduler;
    ObjectGuid _playerGuid;
};

// 90259 - Lord Maxwell Tyrosus, in the Sanctum: the first of the player's champions
struct npc_lord_maxwell_tyrosus_champion : public ScriptedAI
{
    npc_lord_maxwell_tyrosus_champion(Creature* creature) : ScriptedAI(creature) { }

    void OnQuestReward(Player* player, Quest const* quest, LootItemType /*type*/, uint32 /*opt*/) override
    {
        if (quest->GetQuestId() == QUEST_RISE_CHAMPIONS)
            Talk(SAY_MAXWELL_MY_LIFE, player);
    }
};

enum ASoundPlanData
{
    QUEST_FORGING_NEW_STRENGTH              = 39722,
    QUEST_A_SOUND_PLAN                      = 39756,

    SPELL_ZONE_BREADCRUMB_ALREADY_OBTAINED  = 215269
};

// The adventure map's zone quests: Paradise Lost, The Tranquil Forest, Stormheim (both factions), The Lone Mountain
static constexpr uint32 SanctumZoneQuests[] = { 39718, 39731, 39735, 39864, 39733 };

// 241144 - Altar of Ancient Kings
// Forging New Strength has the first trait bought, and the Ashbringer has no artifact power when it is won: as at the other
// halls' forges, the forge gives the first trait's cost to a weapon nothing has been bought for
struct go_sanctum_altar_of_ancient_kings : GameObjectAI
{
    go_sanctum_altar_of_ancient_kings(GameObject* go) : GameObjectAI(go) { }

    bool OnGossipHello(Player* player) override
    {
        if (player->GetQuestStatus(QUEST_FORGING_NEW_STRENGTH) != QUEST_STATUS_INCOMPLETE)
            return false;

        Aura const* artifactAura = player->GetAura(ARTIFACTS_ALL_WEAPONS_GENERAL_WEAPON_EQUIPPED_PASSIVE);
        Item* artifact = artifactAura ? player->GetItemByGuid(artifactAura->GetCastItemGUID()) : nullptr;
        if (!artifact || artifact->GetTotalPurchasedArtifactPowers())
            return false;

        if (GtArtifactLevelXPEntry const* firstTrait = sArtifactLevelXPGameTable.GetRow(1))
        {
            uint64 cost = uint64(firstTrait->XP);
            uint64 artifactPower = artifact->GetUInt64Value(ITEM_FIELD_ARTIFACT_XP);
            if (artifactPower < cost)
                artifact->GiveArtifactXp(cost - artifactPower, nullptr, 0);
        }

        // The forge's window opens as it would
        return false;
    }
};

// 90250 - Lord Grayson Shadowbreaker, in the Sanctum
struct npc_lord_grayson_shadowbreaker_sanctum : public ScriptedAI
{
    npc_lord_grayson_shadowbreaker_sanctum(Creature* creature) : ScriptedAI(creature) { }

    // The Command Map is open to anyone in the hall, so a zone may be picked before A Sound Plan is taken;
    // the map then has nothing left to offer, and this spell is the credit for that case
    void OnQuestAccept(Player* player, Quest const* quest) override
    {
        if (quest->GetQuestId() != QUEST_A_SOUND_PLAN)
            return;

        for (uint32 zoneQuest : SanctumZoneQuests)
        {
            if (player->GetQuestStatus(zoneQuest) != QUEST_STATUS_NONE)
            {
                player->CastSpell(player, SPELL_ZONE_BREADCRUMB_ALREADY_OBTAINED, true);
                return;
            }
        }
    }
};

enum GrowingPowerData
{
    QUEST_GROWING_POWER                     = 42844,

    AREA_LIGHTS_HOPE_CHAPEL                 = 2268,
    AREA_SANCTUM_OF_LIGHT                   = 7638  // the hall below it, an area of its own
};

// 42844 - Growing Power: the breadcrumb back to the Sanctum for Rise, Champions (39696), which follows A Sound Plan.
// Its accept is player-cast (QUEST_FLAGS_PLAYER_CAST_ACCEPT) and it has no giver: a paladin who is done with A Sound
// Plan and away from Light's Hope gets it once they are high enough for it. One who is still in the hall takes Rise,
// Champions from Maxwell directly, which closes the breadcrumb
class player_paladin_growing_power : public PlayerScript
{
public:
    player_paladin_growing_power() : PlayerScript("player_paladin_growing_power",
        { PLAYERHOOK_ON_LEVEL_CHANGED, PLAYERHOOK_ON_LOGIN, PLAYERHOOK_ON_UPDATE_ZONE }) { }

    void OnLevelChanged(Player* player, uint8 /*oldLevel*/) override
    {
        Offer(player, player->GetAreaId());
    }

    void OnLogin(Player* player, bool /*firstLogin*/) override
    {
        Offer(player, player->GetAreaId());
    }

    void OnUpdateZone(Player* player, uint32 /*newZone*/, uint32 newArea) override
    {
        Offer(player, newArea);
    }

private:
    static void Offer(Player* player, uint32 areaId)
    {
        if (player->GetClass() != CLASS_PALADIN || player->GetQuestStatus(QUEST_A_SOUND_PLAN) != QUEST_STATUS_REWARDED
            || player->GetQuestStatus(QUEST_GROWING_POWER) != QUEST_STATUS_NONE || player->GetQuestStatus(QUEST_RISE_CHAMPIONS) != QUEST_STATUS_NONE
            || areaId == AREA_LIGHTS_HOPE_CHAPEL || areaId == AREA_SANCTUM_OF_LIGHT)
            return;

        Quest const* quest = sObjectMgr->GetQuestTemplate(QUEST_GROWING_POWER);
        if (quest && player->CanTakeQuest(quest, false) && player->CanAddQuest(quest, false))
            player->AddQuestAndCheckCompletion(quest, nullptr);
    }
};

void AddSC_orderhall_paladin()
{
    RegisterCreatureAI(npc_lord_maxwell_tyrosus_dalaran);
    new playerchoice_weapons_of_legend_paladin();
    RegisterSpellScript(spell_paladin_force_specialization);

    RegisterCreatureAI(npc_disturbed_resident);
    RegisterCreatureAI(npc_cannoneer_dargal);
    RegisterCreatureAI(npc_lord_maxwell_tyrosus_uthers_tomb);
    RegisterCreatureAI(npc_lord_maxwell_tyrosus_to_the_tomb);
    new player_paladin_the_light_reveals();
    RegisterSpellScript(spell_paladin_deep_contemplation);
    new scene_paladin_uther_ceremony();

    RegisterGameObjectAI(go_lights_hope_secret_door);
    RegisterCreatureAI(npc_lord_maxwell_tyrosus_sanctum);
    RegisterCreatureAI(npc_lord_maxwell_tyrosus_ceremony);
    RegisterCreatureAI(npc_sanctum_ceremony_pledger);
    RegisterCreatureAI(npc_lord_maxwell_tyrosus_champion);
    RegisterGameObjectAI(go_sanctum_altar_of_ancient_kings);
    RegisterCreatureAI(npc_lord_grayson_shadowbreaker_sanctum);
    new player_paladin_growing_power();
}
