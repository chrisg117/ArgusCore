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
#include "MotionMaster.h"
#include "ObjectAccessor.h"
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
}
