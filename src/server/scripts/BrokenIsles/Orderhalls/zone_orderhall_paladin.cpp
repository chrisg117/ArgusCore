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
#include "ObjectAccessor.h"
#include "Player.h"
#include "PlayerChoice.h"
#include "QuestDef.h"
#include "ScriptedCreature.h"
#include "SpellInfo.h"
#include "SpellScript.h"
#include "TaskScheduler.h"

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

void AddSC_orderhall_paladin()
{
    RegisterCreatureAI(npc_lord_maxwell_tyrosus_dalaran);
    new playerchoice_weapons_of_legend_paladin();
    RegisterSpellScript(spell_paladin_force_specialization);
}
