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
#include "AreaTrigger.h"
#include "AreaTriggerAI.h"
#include "Conversation.h"
#include "Creature.h"
#include "DB2Stores.h"
#include "GameObject.h"
#include "ObjectAccessor.h"
#include "Player.h"
#include "QuestDef.h"
#include "ScriptedCreature.h"
#include "SpellAuraEffects.h"
#include "SpellScript.h"
#include "Vehicle.h"

enum CallOfTheUncrownedATData
{
    QUEST_CALL_OF_THE_UNCROWNED     = 40832,

    NPC_MILTON_BEATS_ORDERHALL      = 105908
};

// XXX - Areatrigger
struct at_hall_of_shadows_call_of_the_uncrowned_clone_milton : AreaTriggerAI
{
    at_hall_of_shadows_call_of_the_uncrowned_clone_milton(AreaTrigger* areatrigger) : AreaTriggerAI(areatrigger) {}

    void OnUnitEnter(Unit* unit) override
    {
        Player* player = unit->ToPlayer();
        if (!player || player->GetQuestStatus(QUEST_CALL_OF_THE_UNCROWNED) != QUEST_STATUS_INCOMPLETE)
            return;

        Creature* miltonObject = GetClosestCreatureWithOptions(player, 30.0f, { .CreatureId = NPC_MILTON_BEATS_ORDERHALL, .IgnorePhases = true });
        if (!miltonObject)
            return;

        TempSummon* miltonClone = miltonObject->SummonPersonalClone(miltonObject->GetPosition(), TEMPSUMMON_MANUAL_DESPAWN, 0s, 0, 0, player);
        if (!miltonClone)
            return;
    }
};

enum TheFinalShadow
{
    QUEST_THE_FINAL_SHADOW                  = 40839,

    CONVERSATION_ONE_OF_US                  = 1976,

    GO_CHAIR                                = 246670,

    NPC_SEAT_INDUCTED                       = 106259,

    SPELL_SIT_IN_CHAIR                      = 210001,
    SPELL_SIT_IN_CHAIR_INDUCTED             = 210518,
    SPELL_CONVERSATION_A_SEAT_AT_OUR_TABLE  = 202389,
    SPELL_THE_FINAL_SHADOW_ABANDONED        = 210008,
    SPELL_LEAVE_THE_CHAIR                   = 210530
};

// 40839 - The Final Shadow
class quest_the_final_shadow : public QuestScript
{
public:
    quest_the_final_shadow() : QuestScript("quest_the_final_shadow") { }

    void OnQuestStatusChange(Player* player, Quest const* /*quest*/, QuestStatus oldStatus, QuestStatus newStatus) override
    {
        if (oldStatus == QUEST_STATUS_NONE && newStatus == QUEST_STATUS_INCOMPLETE)
            player->CastSpell(player, SPELL_CONVERSATION_A_SEAT_AT_OUR_TABLE, true);
        else if (newStatus == QUEST_STATUS_NONE)
        {
            player->CastSpell(player, SPELL_THE_FINAL_SHADOW_ABANDONED, true);
            player->RemoveAurasDueToSpell(SPELL_SIT_IN_CHAIR_INDUCTED);
        }
        else if (newStatus == QUEST_STATUS_REWARDED)
        {
            player->CastSpell(player, SPELL_LEAVE_THE_CHAIR, true);
            Conversation::CreateConversation(CONVERSATION_ONE_OF_US, player, *player, player->GetGUID());
        }
    }
};

// 210001 - Sit in Chair. It lasts as long as the council speaks; the rogue is one of the Uncrowned when it runs out
class spell_rogue_sit_in_chair : public SpellScript
{
    SpellCastResult CheckQuest()
    {
        Player* player = GetCaster()->ToPlayer();
        if (!player || player->GetQuestStatus(QUEST_THE_FINAL_SHADOW) != QUEST_STATUS_INCOMPLETE)
            return SPELL_FAILED_DONT_REPORT;

        return SPELL_CAST_OK;
    }

    void Register() override
    {
        OnCheckCast += SpellCheckCastFn(spell_rogue_sit_in_chair::CheckQuest);
    }
};

class spell_rogue_sit_in_chair_aura : public AuraScript
{
    static constexpr float ChairRange = 10.0f;

    void HandleRemove(AuraEffect const* /*aurEff*/, AuraEffectHandleModes /*mode*/)
    {
        if (GetTargetApplication()->GetRemoveMode() != AURA_REMOVE_BY_EXPIRE)
            return;

        // The aura also runs out for a rogue who logged out in the chair and came back elsewhere: the chair is there to be used again
        Player* player = GetTarget()->ToPlayer();
        if (!player || !player->IsAlive() || player->GetQuestStatus(QUEST_THE_FINAL_SHADOW) != QUEST_STATUS_INCOMPLETE
            || !player->FindNearestGameObject(GO_CHAIR, ChairRange))
            return;

        player->CastSpell(player, SPELL_SIT_IN_CHAIR_INDUCTED, true);
    }

    void Register() override
    {
        AfterEffectRemove += AuraEffectRemoveFn(spell_rogue_sit_in_chair_aura::HandleRemove, EFFECT_4, SPELL_AURA_DUMMY, AURA_EFFECT_HANDLE_REAL);
    }
};

// 210518 - Sit in Chair (inducted). The seat has no time limit of its own
class spell_rogue_sit_in_chair_inducted : public AuraScript
{
    void HandleRemove(AuraEffect const* /*aurEff*/, AuraEffectHandleModes /*mode*/)
    {
        if (Creature* seat = GetTarget()->GetVehicleCreatureBase())
            if (seat->GetEntry() == NPC_SEAT_INDUCTED)
                seat->DespawnOrUnsummon();
    }

    void Register() override
    {
        AfterEffectRemove += AuraEffectRemoveFn(spell_rogue_sit_in_chair_inducted::HandleRemove, EFFECT_2, SPELL_AURA_DUMMY, AURA_EFFECT_HANDLE_REAL);
    }
};

enum AWorthyBlade
{
    QUEST_A_WORTHY_BLADE                    = 40840,

    CONVERSATION_CONSIDER_YOUR_CHOICE       = 1973,

    PLAYERCHOICE_RESPONSE_OUTLAW            = 569,

    SPELL_OUTLAW_CHOSEN                     = 201346,

    SPELL_FORCE_SPECIALIZATION_ASSASSINATION = 211244,
    SPELL_FORCE_SPECIALIZATION_OUTLAW       = 211245
};

// 40840 - A Worthy Blade
class quest_a_worthy_blade : public QuestScript
{
public:
    quest_a_worthy_blade() : QuestScript("quest_a_worthy_blade") { }

    void OnQuestStatusChange(Player* player, Quest const* /*quest*/, QuestStatus oldStatus, QuestStatus newStatus) override
    {
        if (oldStatus == QUEST_STATUS_NONE && newStatus == QUEST_STATUS_INCOMPLETE)
            Conversation::CreateConversation(CONVERSATION_CONSIDER_YOUR_CHOICE, player, *player, player->GetGUID());
    }
};

// 262 - A Worthy Blade: Outlaw (Assassination and Subtlety have no artifact quest yet)
class playerchoice_weapons_of_legend_rogue : public PlayerChoiceScript
{
public:
    playerchoice_weapons_of_legend_rogue() : PlayerChoiceScript("playerchoice_weapons_of_legend_rogue") { }

    void OnResponse(WorldObject* /*object*/, Player* player, PlayerChoice const* /*choice*/, PlayerChoiceResponse const* response) override
    {
        // The first pick credits the quest; a late click on the window must not pick a second weapon
        if (player->GetQuestStatus(QUEST_A_WORTHY_BLADE) != QUEST_STATUS_INCOMPLETE)
            return;

        if (response->ResponseId == PLAYERCHOICE_RESPONSE_OUTLAW)
            player->CastSpell(player, SPELL_OUTLAW_CHOSEN, true);
    }
};

// 211244 - Force Specialization (Assassination)
// 211245 - Force Specialization (Outlaw)
// 211246 - Force Specialization (Subtlety)
class spell_rogue_force_specialization : public SpellScript
{
    void HandleDummy(SpellEffIndex /*effIndex*/) const
    {
        Player* player = GetHitUnit()->ToPlayer();
        if (!player)
            return;

        ChrSpecialization spec = ChrSpecialization::RogueSubtely;
        if (GetSpellInfo()->Id == SPELL_FORCE_SPECIALIZATION_ASSASSINATION)
            spec = ChrSpecialization::RogueAssassination;
        else if (GetSpellInfo()->Id == SPELL_FORCE_SPECIALIZATION_OUTLAW)
            spec = ChrSpecialization::RogueOutlaw;

        player->ActivateTalentGroup(sChrSpecializationStore.AssertEntry(AsUnderlyingType(spec)));
    }

    void Register() override
    {
        OnEffectHitTarget += SpellEffectFn(spell_rogue_force_specialization::HandleDummy, EFFECT_0, SPELL_EFFECT_DUMMY);
    }
};

void AddSC_orderhall_rogue()
{
    // Areatrigger
    RegisterAreaTriggerAI(at_hall_of_shadows_call_of_the_uncrowned_clone_milton);

    // Quests
    new quest_the_final_shadow();
    new quest_a_worthy_blade();

    // Choice
    new playerchoice_weapons_of_legend_rogue();

    // Spells
    RegisterSpellAndAuraScriptPair(spell_rogue_sit_in_chair, spell_rogue_sit_in_chair_aura);
    RegisterSpellScript(spell_rogue_sit_in_chair_inducted);
    RegisterSpellScript(spell_rogue_force_specialization);
}
