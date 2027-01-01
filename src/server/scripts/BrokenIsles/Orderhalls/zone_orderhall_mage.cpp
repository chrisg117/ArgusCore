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
 * The choice of the mage's first weapon in the Hall of the Guardian: A Mage's Weapon (41085).
 * The mage's way to Aluneth in Northrend: A New Threat (42006) and A Forgotten Enemy (42007) in the Azure Dragonshrine, Eyes of the Dragon
 * (42008), Harnessing the Arcane (42009) and Arcane Unleashed (42010) in Coldarra.
 * Sources: the client's DB2 data (spells, quests) and two retail sniffs (12.1.7.71586) of one player for places, times and order. The ranges
 * of the places to scout were seen once each. The times between the creatures' spells are estimates from a few fights.
 */

#include "ScriptMgr.h"
#include "CreatureAIImpl.h"
#include "DB2Stores.h"
#include "EventProcessor.h"
#include "GameObject.h"
#include "GameObjectAI.h"
#include "Map.h"
#include "ObjectAccessor.h"
#include "ObjectMgr.h"
#include "PassiveAI.h"
#include "PhasingHandler.h"
#include "Player.h"
#include "QuestDef.h"
#include "ScriptedCreature.h"
#include "SpellAuraEffects.h"
#include "SpellScript.h"
#include "TaskScheduler.h"
#include "TemporarySummon.h"
#include "titanstrike.h"

namespace OrderHallMage
{
using Titanstrike::StartConversation;
using Titanstrike::StartConversationFor;

enum Misc
{
    QUEST_A_MAGES_WEAPON                = 41085,
    QUEST_A_NEW_THREAT                  = 42006,
    QUEST_A_FORGOTTEN_ENEMY             = 42007,
    QUEST_EYES_OF_THE_DRAGON            = 42008,
    QUEST_HARNESSING_THE_ARCANE         = 42009,
    QUEST_ARCANE_UNLEASHED              = 42010,
    QUEST_THE_NEXUS_VAULT               = 42011,

    CREDIT_CLUE_FOUND                   = 104752,
    CREDIT_DRAGONSHRINE_REACHED         = 105092,
    CREDIT_NEXUS_PRINCE                 = 104765,
    CREDIT_NEXUS_SCOUTED                = 104766,
    CREDIT_SURGE_NEEDLE_SCOUTED         = 104767,
    CREDIT_NEXUS_FOUNDATION_SCOUTED     = 104768,
    CREDIT_BREACH_ABSORBED              = 104789,
    CREDIT_EAST_NEEDLE                  = 104803,
    CREDIT_NORTH_NEEDLE                 = 104804,
    CREDIT_WEST_NEEDLE                  = 104805,

    NPC_NEXUS_PRINCE_BILAAL             = 104399,
    NPC_VOID_SIPHON                     = 104551,
    NPC_VOID_TAINTED_BLADE              = 104570,
    NPC_IMAGE_OF_KALEC                  = 104572,
    NPC_FOCUSED_VOID_NORTH              = 104819,
    NPC_FOCUSED_VOID_EAST               = 104826,
    NPC_FOCUSED_VOID_WEST               = 104828,
    NPC_BREACH_OF_ARCANE_ENERGY         = 106566,
    NPC_EXPLOSION_BUNNY                 = 45396,

    GO_STRANGE_PORTAL                   = 248375,

    CONVERSATION_SIPHON                 = 1570,
    CONVERSATION_BLADE                  = 1614,
    CONVERSATION_PORTAL                 = 1615,
    CONVERSATION_DEVICE                 = 1617,
    CONVERSATION_NEXUS_SCOUTED          = 1620,
    CONVERSATION_NEEDLE_SCOUTED         = 1621,
    CONVERSATION_FOUNDATION_SCOUTED     = 1622,
    CONVERSATION_NEEDLES_DESTROYED      = 1648,
    CONVERSATION_THE_NEXUS_VAULT        = 3444,

    VISUAL_TELEPORT                     = 53202,
    VISUAL_HOLOGRAM                     = 59089,
    VISUAL_BREACH_ABSORBED              = 965,
    VISUAL_NEEDLE_EXPLODES              = 54139
};

enum Spells
{
    SPELL_ARCANE_CHOSEN                 = 203642,
    SPELL_FORCE_SPECIALIZATION_ARCANE   = 211211,
    SPELL_FORCE_SPECIALIZATION_FIRE     = 211214,

    SPELL_SUMMON_IMAGE_OF_KALEC         = 206916,
    SPELL_HOLOGRAM_IFY                  = 207408,

    SPELL_ABSORBING_ENERGY              = 211692,
    SPELL_ARCANE_ENERGY_BIG_FILL        = 211201,
    SPELL_ARCANE_ENERGY_SMALL_FILL      = 211206,
    SPELL_ENERGY_50                     = 207434,
    SPELL_ENERGY_75                     = 207437,
    SPELL_ENERGY_100                    = 207430,
    SPELL_CANCEL_ARCANE_BAR             = 223684,
    SPELL_CREDIT_ANY_NEEDLE             = 207529,
    SPELL_ABANDON_AURA_CANCELS          = 207485,

    SPELL_VOID_CHANNEL                  = 207512,
    SPELL_VOID_CONSUMPTION              = 209315,
    SPELL_DARK_EMPOWERMENT              = 209329,

    SPELL_ARCANE_BARRAGE                = 215999,
    SPELL_QUICKENING                    = 227380,
    SPELL_ARCANE_MISSILES               = 209856,

    SPELL_THRASHING_MAW                 = 170889,
    SPELL_THRASHING_MAW_BITE_1          = 170891,
    SPELL_THRASHING_MAW_BITE_2          = 170890
};

constexpr Position BilaalOnTheDevice = { 2990.448f, 447.46353f, 25.206106f, 0.70721f };

// Kalec's image is not talking yet: a click on a clue has just made it
static Creature* FindNewImage(Player const* player)
{
    std::vector<Creature*> images;
    player->GetCreatureListWithOptionsInGrid(images, 30.0f, { .CreatureId = NPC_IMAGE_OF_KALEC, .PrivateObjectOwnerGuid = player->GetGUID() });
    for (Creature* image : images)
        if (!image->AI()->GetData(0))
            return image;
    return nullptr;
}

static void KalecSpeaks(Player* player, uint32 conversationId)
{
    Creature* image = FindNewImage(player);
    if (!image)
    {
        player->CastSpell(player, SPELL_SUMMON_IMAGE_OF_KALEC, true);
        image = FindNewImage(player);
    }
    if (image)
        image->AI()->SetData(0, conversationId);
}

// 104572 - Image of Kalec: comes to speak about what has been found
struct npc_image_of_kalec_clue : public ScriptedAI
{
    using ScriptedAI::ScriptedAI;

    uint32 GetData(uint32 /*type*/) const override { return _conversation; }

    void SetData(uint32 /*type*/, uint32 conversationId) override
    {
        Player* player = ObjectAccessor::GetPlayer(*me, me->GetPrivateObjectOwner());
        if (!player)
            return;

        _conversation = conversationId;
        // He comes turned to the player
        me->SetOrientation(me->GetAbsoluteAngle(player));
        me->SetFacingToObject(player);
        me->SendPlaySpellVisual(player, VISUAL_TELEPORT, 0, 0, 0.0f);
        StartConversation(conversationId, player, { { 1, me } }, player->GetGUID());

        _scheduler.Schedule(conversationId == CONVERSATION_SIPHON ? 15800ms : 13400ms, [this](TaskContext)
        {
            if (Player* listener = ObjectAccessor::GetPlayer(*me, me->GetPrivateObjectOwner()))
                me->SendPlaySpellVisual(listener, VISUAL_TELEPORT, 0, 0, 0.0f);
            me->DespawnOrUnsummon(100ms);
        });
    }

    void UpdateAI(uint32 diff) override
    {
        _scheduler.Update(diff);
    }

private:
    TaskScheduler _scheduler;
    uint32 _conversation = 0;
};

// 104551 - Void Siphon, 104570 - Void-Tainted Blade
struct npc_new_threat_clue : public NullCreatureAI
{
    using NullCreatureAI::NullCreatureAI;

    void OnSpellClick(Unit* clicker, bool spellClickHandled) override
    {
        if (Player* player = clicker->ToPlayer(); player && spellClickHandled)
            player->TalkedToCreature(me->GetEntry(), me->GetGUID());
    }
};

// 248398 - Ethereal Communication Device: Kalec speaks to whoever comes to it with all three clues
struct go_ethereal_communication_device : public GameObjectAI
{
    using GameObjectAI::GameObjectAI;

    void UpdateAI(uint32 diff) override
    {
        _timer += diff;
        if (_timer < 500)
            return;
        _timer = 0;

        std::vector<Player*> players;
        me->GetPlayerListInGrid(players, 60.0f);
        GuidUnorderedSet near;
        for (Player* player : players)
        {
            if (player->GetQuestStatus(QUEST_A_NEW_THREAT) != QUEST_STATUS_COMPLETE)
                continue;

            bool const spokenTo = _spokenTo.contains(player->GetGUID());
            if (!spokenTo && !me->IsWithinDist(player, 10.0f))
                continue;

            near.insert(player->GetGUID());
            if (!spokenTo)
                KalecSpeaks(player, CONVERSATION_DEVICE);
        }
        // Who goes away and comes back hears it again
        _spokenTo = std::move(near);
    }

private:
    GuidUnorderedSet _spokenTo;
    uint32 _timer = 0;
};

// Event 49758: the switch of the communication device
class event_ethereal_communication_device : public EventScript
{
public:
    event_ethereal_communication_device() : EventScript("event_ethereal_communication_device") { }

    void OnTrigger(WorldObject* /*object*/, WorldObject* invoker, uint32 /*eventId*/) override
    {
        Player* player = invoker ? invoker->ToPlayer() : nullptr;
        if (!player || player->GetQuestStatus(QUEST_A_FORGOTTEN_ENEMY) != QUEST_STATUS_INCOMPLETE)
            return;

        if (player->FindNearestCreatureWithOptions(60.0f, { .CreatureId = NPC_NEXUS_PRINCE_BILAAL, .PrivateObjectOwnerGuid = player->GetGUID() }))
            return;

        player->SummonCreature(NPC_NEXUS_PRINCE_BILAAL, BilaalOnTheDevice, TEMPSUMMON_MANUAL_DESPAWN, 0s, 0, 0, player->GetGUID());
    }
};

// 104399 - Nexus-Prince Bilaal, a hologram
struct npc_nexus_prince_bilaal_hologram : public ScriptedAI
{
    using ScriptedAI::ScriptedAI;

    void JustAppeared() override
    {
        DoCastSelf(SPELL_HOLOGRAM_IFY, true);
        Visual(VISUAL_HOLOGRAM);

        uint8 line = 0;
        for (Milliseconds time : { 1200ms, 8600ms, 15100ms, 25200ms })
            _scheduler.Schedule(time, [this, group = line++](TaskContext)
            {
                Player* player = Caller();
                Talk(group, player);
                if (group == 3 && player)
                    player->KilledMonsterCredit(CREDIT_NEXUS_PRINCE);
            });
        _scheduler.Schedule(31200ms, [this](TaskContext)
        {
            Visual(VISUAL_TELEPORT);
            me->DespawnOrUnsummon(100ms);
        });
    }

    void UpdateAI(uint32 diff) override
    {
        _scheduler.Update(diff);
    }

private:
    Player* Caller() const { return ObjectAccessor::GetPlayer(*me, me->GetPrivateObjectOwner()); }

    void Visual(uint32 visualId)
    {
        if (Player* player = Caller())
            me->SendPlaySpellVisual(player, visualId, 0, 0, 0.0f);
    }

    TaskScheduler _scheduler;
};

// Eyes of the Dragon: the marker stands high above the place, so only the distance over ground counts
struct ScoutingMarkerAI : public NullCreatureAI
{
    using NullCreatureAI::NullCreatureAI;

    void UpdateAI(uint32 diff) override
    {
        _timer += diff;
        if (_timer < 500)
            return;
        _timer = 0;

        for (MapReference const& ref : me->GetMap()->GetPlayers())
        {
            Player* player = ref.GetSource();
            if (player && player->IsAlive() && player->GetQuestStatus(QUEST_EYES_OF_THE_DRAGON) == QUEST_STATUS_INCOMPLETE && player->InSamePhase(me))
                Scout(player, me->GetExactDist2d(player));
        }
    }

protected:
    virtual void Scout(Player* player, float distance) = 0;

    static bool HasScouted(Player const* player, uint32 credit)
    {
        Quest const* quest = sObjectMgr->GetQuestTemplate(QUEST_EYES_OF_THE_DRAGON);
        for (QuestObjective const& objective : quest->GetObjectives())
            if (objective.ObjectID == int32(credit))
                return player->IsQuestObjectiveComplete(QUEST_EYES_OF_THE_DRAGON, objective.ID);
        return false;
    }

    static void Credit(Player* player, uint32 credit, uint32 conversationId)
    {
        player->KilledMonsterCredit(credit);
        StartConversationFor(player, conversationId);
    }

private:
    uint32 _timer = 0;
};

// 104766 - Credit - Nexus Scouted: the spire first, the foundation once a needle has been seen
struct npc_nexus_scouted : public ScoutingMarkerAI
{
    using ScoutingMarkerAI::ScoutingMarkerAI;

    void Scout(Player* player, float distance) override
    {
        if (!HasScouted(player, CREDIT_NEXUS_SCOUTED))
        {
            if (distance <= 125.0f)
                Credit(player, CREDIT_NEXUS_SCOUTED, CONVERSATION_NEXUS_SCOUTED);
        }
        else if (HasScouted(player, CREDIT_SURGE_NEEDLE_SCOUTED) && distance <= 165.0f)
            Credit(player, CREDIT_NEXUS_FOUNDATION_SCOUTED, CONVERSATION_FOUNDATION_SCOUTED);
    }
};

// 104767 - Credit - Surge Needle Scouted: any of the three
struct npc_surge_needle_scouted : public ScoutingMarkerAI
{
    using ScoutingMarkerAI::ScoutingMarkerAI;

    void Scout(Player* player, float distance) override
    {
        if (distance <= 50.0f && HasScouted(player, CREDIT_NEXUS_SCOUTED) && !HasScouted(player, CREDIT_SURGE_NEEDLE_SCOUTED))
            Credit(player, CREDIT_SURGE_NEEDLE_SCOUTED, CONVERSATION_NEEDLE_SCOUTED);
    }
};

// 104402 - Voidtouched Channeler
struct npc_voidtouched_channeler : public ScriptedAI
{
    using ScriptedAI::ScriptedAI;

    void Reset() override
    {
        _scheduler.CancelAll();
        _channel = 1000;
    }

    void JustEngagedWith(Unit* /*who*/) override
    {
        me->InterruptNonMeleeSpells(true);
        _scheduler.Schedule(500ms, [this](TaskContext task)
        {
            DoCastVictim(SPELL_VOID_CONSUMPTION);
            task.Repeat(6s);
        });
        _scheduler.Schedule(5s, [this](TaskContext task)
        {
            DoCastSelf(SPELL_DARK_EMPOWERMENT, true);
            task.Repeat(30s);
        });
    }

    void UpdateAI(uint32 diff) override
    {
        if (!UpdateVictim())
        {
            if (me->IsInEvadeMode() || me->HasUnitState(UNIT_STATE_CASTING))
                return;
            _channel -= int32(diff);
            if (_channel <= 0)
            {
                _channel = 5000;
                DoCastSelf(SPELL_VOID_CHANNEL);
            }
            return;
        }
        _scheduler.Update(diff);
    }

private:
    TaskScheduler _scheduler;
    int32 _channel = 0;
};

// 104496 - Seething Void
struct npc_seething_void : public ScriptedAI
{
    using ScriptedAI::ScriptedAI;

    void Reset() override
    {
        _scheduler.CancelAll();
    }

    void JustEngagedWith(Unit* /*who*/) override
    {
        _scheduler.Schedule(3s, 5s, [this](TaskContext task)
        {
            if (!me->IsWithinMeleeRange(me->GetVictim()))
            {
                task.Repeat(1s);
                return;
            }
            DoCastSelf(SPELL_THRASHING_MAW);
            for (uint8 bite = 0; bite < 5; ++bite)
                _scheduler.Schedule(Milliseconds(500 * bite), [this, bite](TaskContext)
                {
                    DoCastVictim(bite % 2 ? SPELL_THRASHING_MAW_BITE_2 : SPELL_THRASHING_MAW_BITE_1, true);
                });
            task.Repeat(10s, 12s);
        });
    }

    void UpdateAI(uint32 diff) override
    {
        if (UpdateVictim())
            _scheduler.Update(diff);
    }

private:
    TaskScheduler _scheduler;
};

// 115041 - Arcane Aberrant
struct npc_arcane_aberrant : public ScriptedAI
{
    using ScriptedAI::ScriptedAI;

    void Reset() override
    {
        _scheduler.CancelAll();
    }

    void JustEngagedWith(Unit* /*who*/) override
    {
        _scheduler.SetValidator([this] { return !me->HasUnitState(UNIT_STATE_CASTING); });
        _scheduler.Schedule(1ms, [this](TaskContext task)
        {
            DoCastVictim(SPELL_ARCANE_BARRAGE);
            task.Repeat(600ms);
        });
        _scheduler.Schedule(7s, [this](TaskContext task)
        {
            DoCastSelf(SPELL_QUICKENING, true);
            task.Repeat(20s);
        });
        _scheduler.Schedule(9s, [this](TaskContext task)
        {
            DoCastVictim(SPELL_ARCANE_MISSILES);
            task.Repeat(12s);
        });
    }

    void JustDied(Unit* /*killer*/) override
    {
        // Only who has the bar takes it in
        me->CastSpell(nullptr, SPELL_ARCANE_ENERGY_SMALL_FILL, true);
    }

    void UpdateAI(uint32 diff) override
    {
        if (UpdateVictim())
            _scheduler.Update(diff);
    }

private:
    TaskScheduler _scheduler;
};

// 208087 - Credit - Portal Taken: cast on arrival in the shrine. The spell itself credits the portal, for those who came another way
class spell_mage_dragonshrine_reached : public SpellScript
{
    void HandleAfterCast()
    {
        if (Player* player = GetCaster()->ToPlayer())
            player->KilledMonsterCredit(CREDIT_DRAGONSHRINE_REACHED);
    }

    void Register() override
    {
        AfterCast += SpellCastFn(spell_mage_dragonshrine_reached::HandleAfterCast);
    }
};

// 211691 - Unstable Arcane Energy: the bar, and what the mage looks like as it fills
class spell_mage_unstable_arcane_energy : public AuraScript
{
    void CalcPeriodic(AuraEffect const* /*aurEff*/, bool& isPeriodic, int32& amplitude)
    {
        isPeriodic = true;
        amplitude = 1000;
    }

    void HandlePeriodic(AuraEffect const* /*aurEff*/)
    {
        Unit* target = GetTarget();
        int32 const maxEnergy = target->GetMaxPower(POWER_ALTERNATE_POWER);
        if (!maxEnergy)
            return;

        int32 const percent = target->GetPower(POWER_ALTERNATE_POWER) * 100 / maxEnergy;
        uint32 const spellId = percent >= 100 ? SPELL_ENERGY_100 : percent >= 75 ? SPELL_ENERGY_75 : percent >= 50 ? SPELL_ENERGY_50 : 0;
        if (!spellId || target->HasAura(spellId))
            return;

        target->CastSpell(target, spellId, true);
        if (spellId == SPELL_ENERGY_100)
            target->CastSpell(target, SPELL_CANCEL_ARCANE_BAR, true);
    }

    void HandleRemove(AuraEffect const* /*aurEff*/, AuraEffectHandleModes /*mode*/)
    {
        GetTarget()->RemoveAurasDueToSpell(SPELL_ENERGY_50);
        GetTarget()->RemoveAurasDueToSpell(SPELL_ENERGY_75);
    }

    void Register() override
    {
        DoEffectCalcPeriodic += AuraEffectCalcPeriodicFn(spell_mage_unstable_arcane_energy::CalcPeriodic, EFFECT_1, SPELL_AURA_PERIODIC_DUMMY);
        OnEffectPeriodic += AuraEffectPeriodicFn(spell_mage_unstable_arcane_energy::HandlePeriodic, EFFECT_1, SPELL_AURA_PERIODIC_DUMMY);
        AfterEffectRemove += AuraEffectRemoveFn(spell_mage_unstable_arcane_energy::HandleRemove, EFFECT_0, SPELL_AURA_ENABLE_ALT_POWER, AURA_EFFECT_HANDLE_REAL);
    }
};

// 211692 - Absorbing Energy: a breach, channelled to the end
class spell_mage_absorbing_energy : public AuraScript
{
    void HandleRemove(AuraEffect const* /*aurEff*/, AuraEffectHandleModes /*mode*/)
    {
        Creature* breach = GetTarget()->ToCreature();
        Player* player = GetCaster() ? GetCaster()->ToPlayer() : nullptr;
        if (!breach || !player || breach->GetEntry() != NPC_BREACH_OF_ARCANE_ENERGY || GetTargetApplication()->GetRemoveMode() != AURA_REMOVE_BY_EXPIRE)
            return;

        player->CastSpell(player, SPELL_ARCANE_ENERGY_BIG_FILL, true);
        player->KilledMonsterCredit(CREDIT_BREACH_ABSORBED, breach->GetGUID());
        breach->SendPlaySpellVisual(player, VISUAL_BREACH_ABSORBED, 0, 0, 0.0f);
        // Other mages may still be taking it in: the last one ends it
        breach->m_Events.AddEventAtOffset([breach]
        {
            if (!breach->HasAura(SPELL_ABSORBING_ENERGY))
                breach->DespawnOrUnsummon(0s, 60s);
        }, 100ms);
    }

    void Register() override
    {
        AfterEffectRemove += AuraEffectRemoveFn(spell_mage_absorbing_energy::HandleRemove, EFFECT_0, SPELL_AURA_DUMMY, AURA_EFFECT_HANDLE_REAL);
    }
};

// 207493 - Expelling Energy: a needle's Focused Void, channelled to the end
class spell_mage_expelling_energy : public AuraScript
{
    void HandleRemove(AuraEffect const* /*aurEff*/, AuraEffectHandleModes /*mode*/)
    {
        Creature* focusedVoid = GetTarget()->ToCreature();
        Player* player = GetCaster() ? GetCaster()->ToPlayer() : nullptr;
        if (!focusedVoid || !player || GetTargetApplication()->GetRemoveMode() != AURA_REMOVE_BY_EXPIRE
            || player->GetQuestStatus(QUEST_ARCANE_UNLEASHED) != QUEST_STATUS_INCOMPLETE)
            return;

        uint32 credit = 0;
        Position top;
        switch (focusedVoid->GetEntry())
        {
            case NPC_FOCUSED_VOID_WEST:
                credit = CREDIT_WEST_NEEDLE;
                top = { 3761.35f, 7179.13f, 272.58f };
                break;
            case NPC_FOCUSED_VOID_NORTH:
                credit = CREDIT_NORTH_NEEDLE;
                top = { 4113.72f, 6995.69f, 267.56f };
                break;
            case NPC_FOCUSED_VOID_EAST:
                credit = CREDIT_EAST_NEEDLE;
                top = { 3828.39f, 6685.83f, 248.62f };
                break;
            default:
                return;
        }

        if (Creature* bunny = player->SummonCreature(NPC_EXPLOSION_BUNNY, top, TEMPSUMMON_TIMED_DESPAWN, 30s, 0, 0, player->GetGUID()))
            bunny->m_Events.AddEventAtOffset([bunny, playerGuid = player->GetGUID()]
            {
                if (Player* target = ObjectAccessor::GetPlayer(*bunny, playerGuid))
                    bunny->SendPlaySpellVisual(target, VISUAL_NEEDLE_EXPLODES, 0, 0, 0.0f);
            }, 200ms);

        player->CastSpell(player, SPELL_CREDIT_ANY_NEEDLE, true);
        player->KilledMonsterCredit(credit);
    }

    void Register() override
    {
        AfterEffectRemove += AuraEffectRemoveFn(spell_mage_expelling_energy::HandleRemove, EFFECT_0, SPELL_AURA_DUMMY, AURA_EFFECT_HANDLE_REAL);
    }
};

// 42006 to 42011
class quest_mage_aluneth_northrend : public QuestScript
{
public:
    quest_mage_aluneth_northrend() : QuestScript("quest_mage_aluneth_northrend") { }

    void OnQuestStatusChange(Player* player, Quest const* quest, QuestStatus /*oldStatus*/, QuestStatus newStatus) override
    {
        switch (quest->GetQuestId())
        {
            case QUEST_HARNESSING_THE_ARCANE:
                if (newStatus == QUEST_STATUS_NONE)
                    player->CastSpell(player, SPELL_ABANDON_AURA_CANCELS, true);
                break;
            case QUEST_ARCANE_UNLEASHED:
                if (newStatus == QUEST_STATUS_COMPLETE)
                {
                    player->CastSpell(player, SPELL_ABANDON_AURA_CANCELS, true);
                    StartConversationFor(player, CONVERSATION_NEEDLES_DESTROYED);
                }
                break;
            case QUEST_THE_NEXUS_VAULT:
                if (newStatus == QUEST_STATUS_INCOMPLETE)
                    StartConversationFor(player, CONVERSATION_THE_NEXUS_VAULT);
                break;
            default:
                break;
        }

        // Only the last of these quests has the flag for it
        PhasingHandler::OnConditionChange(player);
    }

    void OnQuestObjectiveChange(Player* player, Quest const* quest, QuestObjective const& objective, int32 oldAmount, int32 newAmount) override
    {
        if (quest->GetQuestId() != QUEST_A_NEW_THREAT || newAmount <= oldAmount)
            return;

        uint32 conversationId = 0;
        switch (objective.ObjectID)
        {
            case NPC_VOID_SIPHON:
                conversationId = CONVERSATION_SIPHON;
                break;
            case NPC_VOID_TAINTED_BLADE:
                conversationId = CONVERSATION_BLADE;
                break;
            case GO_STRANGE_PORTAL:
                conversationId = CONVERSATION_PORTAL;
                break;
            default:
                return;
        }

        // A step later: the quest is still counting this clue
        player->m_Events.AddEventAtOffset([player, conversationId]
        {
            if (player->GetQuestStatus(QUEST_A_NEW_THREAT) != QUEST_STATUS_INCOMPLETE)
                return;
            KalecSpeaks(player, conversationId);
            player->KilledMonsterCredit(CREDIT_CLUE_FOUND);
        }, 1ms);
    }
};

enum PlayerChoices
{
    PLAYERCHOICE_RESPONSE_ARCANE        = 584
};

// 265 - A Mage's Weapon: Arcane (Fire and Frost have no artifact quests yet)
class playerchoice_weapons_of_legend_mage : public PlayerChoiceScript
{
public:
    playerchoice_weapons_of_legend_mage() : PlayerChoiceScript("playerchoice_weapons_of_legend_mage") { }

    void OnResponse(WorldObject* /*object*/, Player* player, PlayerChoice const* /*choice*/, PlayerChoiceResponse const* response) override
    {
        // The first pick credits the quest; a late click on the window must not pick a second weapon
        if (player->GetQuestStatus(QUEST_A_MAGES_WEAPON) != QUEST_STATUS_INCOMPLETE)
            return;

        if (response->ResponseId == PLAYERCHOICE_RESPONSE_ARCANE)
            player->CastSpell(player, SPELL_ARCANE_CHOSEN, true);
    }
};

// 211211 - Force Specialization (Arcane)
// 211214 - Force Specialization (Fire)
// 211215 - Force Specialization (Frost)
class spell_mage_force_specialization : public SpellScript
{
    void HandleDummy(SpellEffIndex /*effIndex*/) const
    {
        Player* player = GetHitUnit()->ToPlayer();
        if (!player)
            return;

        ChrSpecialization spec = ChrSpecialization::MageFrost;
        if (GetSpellInfo()->Id == SPELL_FORCE_SPECIALIZATION_ARCANE)
            spec = ChrSpecialization::MageArcane;
        else if (GetSpellInfo()->Id == SPELL_FORCE_SPECIALIZATION_FIRE)
            spec = ChrSpecialization::MageFire;

        player->ActivateTalentGroup(sChrSpecializationStore.AssertEntry(AsUnderlyingType(spec)));
    }

    void Register() override
    {
        OnEffectHitTarget += SpellEffectFn(spell_mage_force_specialization::HandleDummy, EFFECT_0, SPELL_EFFECT_DUMMY);
    }
};
}

void AddSC_zone_orderhall_mage()
{
    using namespace OrderHallMage;
    new playerchoice_weapons_of_legend_mage();
    RegisterSpellScript(spell_mage_force_specialization);
    RegisterCreatureAI(npc_image_of_kalec_clue);
    RegisterCreatureAI(npc_new_threat_clue);
    RegisterGameObjectAI(go_ethereal_communication_device);
    new event_ethereal_communication_device();
    RegisterCreatureAI(npc_nexus_prince_bilaal_hologram);
    RegisterCreatureAI(npc_nexus_scouted);
    RegisterCreatureAI(npc_surge_needle_scouted);
    RegisterCreatureAI(npc_voidtouched_channeler);
    RegisterCreatureAI(npc_seething_void);
    RegisterCreatureAI(npc_arcane_aberrant);
    RegisterSpellScript(spell_mage_dragonshrine_reached);
    RegisterSpellScript(spell_mage_unstable_arcane_energy);
    RegisterSpellScript(spell_mage_absorbing_energy);
    RegisterSpellScript(spell_mage_expelling_energy);
    new quest_mage_aluneth_northrend();
}
