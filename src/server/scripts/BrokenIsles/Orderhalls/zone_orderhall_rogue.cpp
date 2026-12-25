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

#include "titanstrike.h"
#include "ScriptMgr.h"
#include "AreaTrigger.h"
#include "AreaTriggerAI.h"
#include "Conversation.h"
#include "Creature.h"
#include "DB2Stores.h"
#include "GameObject.h"
#include "GameObjectAI.h"
#include "GameTables.h"
#include "Item.h"
#include "MotionMaster.h"
#include "MoveSplineInit.h"
#include "ObjectAccessor.h"
#include "Player.h"
#include "QuestDef.h"
#include "ScriptedCreature.h"
#include "ScriptedGossip.h"
#include "SpellAuraEffects.h"
#include "SpellScript.h"
#include "TaskScheduler.h"
#include "TemporarySummon.h"
#include "Vehicle.h"
#include <algorithm>
#include <array>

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
    NPC_LORD_JORACH_RAVENHOLDT              = 101513,

    ACTION_JORACH_INDUCTS                   = 1, // a rogue sat down: he walks round the table as the council speaks

    SPELL_SIT_IN_CHAIR                      = 210001,
    SPELL_SIT_IN_CHAIR_INDUCTED             = 210518,
    SPELL_CONVERSATION_A_SEAT_AT_OUR_TABLE  = 202389,
    SPELL_THE_FINAL_SHADOW_ABANDONED        = 210008,
    SPELL_LEAVE_THE_CHAIR                   = 210530
};

// The chair can be used while the quest is under way and nobody sits yet (PlayerCondition 39629). The core tells the client of a
// change only for objects that name a quest themselves
static void UpdateChair(WorldObject const* rogue)
{
    if (GameObject* chair = rogue->FindNearestGameObject(GO_CHAIR, 50.0f))
        chair->ForceValuesUpdateAtIndex(OBJECT_DYNAMIC_FLAGS);
}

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

        UpdateChair(player);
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

    void HandleApply(AuraEffect const* /*aurEff*/, AuraEffectHandleModes /*mode*/)
    {
        UpdateChair(GetTarget());

        if (Creature* jorach = GetClosestCreatureWithOptions(GetTarget(), 30.0f, { .CreatureId = NPC_LORD_JORACH_RAVENHOLDT, .IgnorePrivateObjects = true }))
            jorach->AI()->DoAction(ACTION_JORACH_INDUCTS);
    }

    void HandleRemove(AuraEffect const* /*aurEff*/, AuraEffectHandleModes /*mode*/)
    {
        UpdateChair(GetTarget());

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
        AfterEffectApply += AuraEffectApplyFn(spell_rogue_sit_in_chair_aura::HandleApply, EFFECT_4, SPELL_AURA_DUMMY, AURA_EFFECT_HANDLE_REAL);
        AfterEffectRemove += AuraEffectRemoveFn(spell_rogue_sit_in_chair_aura::HandleRemove, EFFECT_4, SPELL_AURA_DUMMY, AURA_EFFECT_HANDLE_REAL);
    }
};

// 210518 - Sit in Chair (inducted). It has no time limit of its own: the rogue gets up when Taoshi, the last to speak, is done.
// The client offers no talk with Jorach from the chair, so the quest cannot be handed in before that
class spell_rogue_sit_in_chair_inducted : public AuraScript
{
    // Conversation 1192 begins a second after the rogue sits down (225255) and lasts 76.4; the first seat took 72 of them
    static constexpr Milliseconds RestOfConversation = 5500ms;

    void HandleApply(AuraEffect const* /*aurEff*/, AuraEffectHandleModes /*mode*/)
    {
        SetMaxDuration(RestOfConversation.count());
        SetDuration(RestOfConversation.count());
    }

    void HandleRemove(AuraEffect const* /*aurEff*/, AuraEffectHandleModes /*mode*/)
    {
        if (Creature* seat = GetTarget()->GetVehicleCreatureBase())
            if (seat->GetEntry() == NPC_SEAT_INDUCTED)
                seat->DespawnOrUnsummon();
    }

    void Register() override
    {
        AfterEffectApply += AuraEffectApplyFn(spell_rogue_sit_in_chair_inducted::HandleApply, EFFECT_2, SPELL_AURA_DUMMY, AURA_EFFECT_HANDLE_REAL);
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

enum AFriendlyAccord
{
    QUEST_A_FRIENDLY_ACCORD                 = 40847,

    NPC_TETHYS_AT_THE_TABLE                 = 94159,

    CONVERSATION_A_FRIENDLY_ACCORD          = 1210
};

// 40847 - A Friendly Accord
class quest_a_friendly_accord : public QuestScript
{
public:
    quest_a_friendly_accord() : QuestScript("quest_a_friendly_accord") { }

    void OnQuestStatusChange(Player* player, Quest const* /*quest*/, QuestStatus oldStatus, QuestStatus newStatus) override
    {
        if (oldStatus != QUEST_STATUS_NONE || newStatus != QUEST_STATUS_INCOMPLETE)
            return;

        if (Creature* tethys = GetClosestCreatureWithOptions(player, 30.0f, { .CreatureId = NPC_TETHYS_AT_THE_TABLE, .IgnorePrivateObjects = true }))
            Titanstrike::StartConversation(CONVERSATION_A_FRIENDLY_ACCORD, player, { { 0, tethys } }, player->GetGUID());
    }
};

enum HonoringSuccess
{
    QUEST_HONORING_SUCCESS                  = 40950,

    OBJECTIVE_RAISE_YOUR_GLASS              = 283655,
    OBJECTIVE_CELEBRATE_YOUR_VICTORY        = 281442,
    OBJECTIVE_VANESSA_DEFEATED              = 281567,

    NPC_PRINCESS_TESS_GREYMANE              = 94138,
    NPC_FLEET_ADMIRAL_TETHYS                = 94159,
    NPC_TAOSHI                              = 98100,
    NPC_VALEERA_SANGUINAR                   = 98102,
    NPC_VANESSA_VANCLEEF                    = 102534,
    NPC_HIRED_BARD                          = 101500,
    NPC_FILIUS_SPARKSTACHE                  = 102641,
    NPC_MYROKOS_SILENTFORM                  = 105997,
    NPC_PEACEKEEPER_1                       = 105865,
    NPC_PEACEKEEPER_2                       = 105871,
    NPC_KILL_CREDIT_TABLE_REACHED           = 106260,

    GOSSIP_MENU_JORACH_DECISION             = 19545,

    SPELL_WEAPONS_OF_LEGEND_CHOICE          = 201343,
    SPELL_VANESSA_DEFEATED                  = 202529,
    SPELL_BACKSLASH                         = 206867,
    SPELL_RIPOSTE                           = 206866,
    SPELL_BATTLE_FATIGUE                    = 206868,
    SPELL_TOAST                             = 210519,
    SPELL_POISONED                          = 210524,
    SPELL_TOAST_BLACKOUT                    = 210528,
    SPELL_ABLE_TO_RAISE_GLASS               = 210531,
    SPELL_SAPPED                            = 210539,

    SPELL_VISUAL_KIT_TOAST_MUG              = 11190,

    SAY_JORACH_TOAST                        = 0,
    SAY_JORACH_DREADBLADES                  = 1,
    SAY_JORACH_RAISE_A_GLASS                = 2,
    SAY_JORACH_LIVE_OR_DIE                  = 3,
    SAY_JORACH_SETTLED                      = 4,
    SAY_JORACH_YOUR_FATHER                  = 5,

    SAY_TAOSHI_WELL_DONE                    = 0,
    SAY_TETHYS_THIS_BREW                    = 0,
    SAY_TESS_VANESSA                        = 0,
    SAY_TESS_MY_HEAD                        = 1,
    SAY_VALEERA_NODS                        = 0,

    SAY_VANESSA_DEADMINES                   = 0,
    SAY_VANESSA_FAVORED                     = 1,
    SAY_VANESSA_PITY                        = 2,
    SAY_VANESSA_HOW_LONG                    = 3,
    SAY_VANESSA_BUSINESS                    = 4,
    SAY_VANESSA_SHOW_ME                     = 5,
    SAY_VANESSA_NO                          = 6,
    SAY_VANESSA_STOP                        = 7,
    SAY_VANESSA_PREFER_TO_LIVE              = 8,
    SAY_VANESSA_OTHERS_WERE_RIGHT           = 9,

    ACTION_VANESSA_SPEAKS                   = 1,
    ACTION_VANESSA_ATTACKS                  = 2,

    DATA_VANESSA_YIELDED                    = 1,

    POINT_VANESSA_HOME                      = 1
};

static constexpr Position VanessaPosition = { -937.06f, 4545.6f, 698.24f, 2.99832f };
// The guards run down the stairs to the archway behind Vanessa (retail)
static constexpr std::array<Position, 10> PeacekeeperRun1 =
{ {
    { -916.8854f, 4543.0117f, 703.0095f, 2.69f }, { -917.8889f, 4543.4854f, 702.3321f }, { -918.8212f, 4543.9395f, 701.5418f },
    { -920.2622f, 4544.635f, 700.7964f }, { -921.8594f, 4545.1484f, 699.9166f }, { -923.2691f, 4545.472f, 699.5144f },
    { -924.9271f, 4545.838f, 699.5144f }, { -927.9063f, 4546.433f, 699.5144f }, { -929.408f, 4546.685f, 699.602f },
    { -930.5938f, 4546.902f, 699.602f }
} };
static constexpr std::array<Position, 10> PeacekeeperRun2 =
{ {
    { -918.8298f, 4538.4185f, 703.3581f, 2.74f }, { -920.382f, 4539.358f, 702.2816f }, { -921.0122f, 4539.6294f, 701.5404f },
    { -922.2257f, 4540.146f, 700.8438f }, { -923.5035f, 4540.6606f, 699.9091f }, { -925.2327f, 4541.2144f, 699.5144f },
    { -927.4132f, 4541.9253f, 699.5144f }, { -928.8976f, 4542.363f, 699.5144f }, { -930.0729f, 4542.6885f, 699.602f },
    { -931.2952f, 4542.932f, 699.602f }
} };

// 101513 - Lord Jorach Ravenholdt, for all to see. The toast is played by copies of him and the council that only the rogue it is
// for can see: others at the table find them awake
struct npc_lord_jorach_ravenholdt_council : public ScriptedAI
{
    using ScriptedAI::ScriptedAI;

    static constexpr float TableRange = 25.0f;

    bool OnGossipSelect(Player* player, uint32 menuId, uint32 /*gossipListId*/) override
    {
        if (menuId != GOSSIP_MENU_JORACH_DECISION)
            return false;

        CloseGossipMenuFor(player);
        player->CastSpell(player, SPELL_WEAPONS_OF_LEGEND_CHOICE);
        return true;
    }

    void OnQuestAccept(Player* player, Quest const* quest) override
    {
        if (quest->GetQuestId() == QUEST_HONORING_SUCCESS)
            StartToast(player);
    }

    // The way round the table and its pace are those of a retail sniff (12.1.7.71586); the council begins a second after the rogue sat down
    void DoAction(int32 action) override
    {
        if (action != ACTION_JORACH_INDUCTS || _inducting)
            return;

        _inducting = true;
        auto walkTo = [this](Milliseconds when, Position place)
        {
            _scheduler.Schedule(when, [this, place](TaskContext)
            {
                me->SetWalk(true);
                me->GetMotionMaster()->MovePoint(0, place);
            });
        };
        walkTo(22s, { -958.0f, 4551.3f, 698.2f });
        walkTo(25s, { -958.8f, 4552.3f, 698.2f });
        walkTo(37s, { -960.0f, 4548.0f, 698.4f });
        walkTo(42s, { -960.2f, 4546.2f, 698.4f });
        walkTo(54s, me->GetHomePosition());
        for (Milliseconds when : { 27s, 34s, 44s })
            _scheduler.Schedule(when, [this](TaskContext) { me->HandleEmoteCommand(EMOTE_ONESHOT_TALK); });
        _scheduler.Schedule(59s, [this](TaskContext)
        {
            me->SetFacingTo(me->GetHomePosition().GetOrientation());
            _inducting = false;
        });
    }

    // A rogue who died, left the hall or logged out comes back to the table, and the toast goes on from what is already done
    void UpdateAI(uint32 diff) override
    {
        _scheduler.Update(diff);

        _timer += diff;
        if (_timer < 2000)
            return;
        _timer = 0;

        std::list<Player*> players;
        me->GetPlayerListInGrid(players, TableRange);
        for (Player* player : players)
            if (player->IsAlive() && player->GetQuestStatus(QUEST_HONORING_SUCCESS) == QUEST_STATUS_INCOMPLETE)
                StartToast(player);
    }

private:
    void StartToast(Player* player)
    {
        if (GetClosestCreatureWithOptions(me, 10.0f, { .CreatureId = me->GetEntry(), .IgnoreNotOwnedPrivateObjects = false, .PrivateObjectOwnerGuid = player->GetGUID() }))
            return;

        me->SummonPersonalClone(me->GetHomePosition(), TEMPSUMMON_MANUAL_DESPAWN, 0s, 0, 0, player);
    }

    TaskScheduler _scheduler;
    uint32 _timer = 0;
    bool _inducting = false;
};

// 101513 - Lord Jorach Ravenholdt, one rogue's own: the whole of Honoring Success (40950)
struct npc_lord_jorach_ravenholdt_toast : public ScriptedAI
{
    using ScriptedAI::ScriptedAI;

    static constexpr float LeaveRange = 60.0f;

    enum class Stage : uint8
    {
        Speech,
        Glass,
        Vanessa,
        Surrender,
        Done
    };

    void JustAppeared() override
    {
        Player* player = GetRogue();
        if (!player)
            return;

        for (uint32 entry : { NPC_PRINCESS_TESS_GREYMANE, NPC_FLEET_ADMIRAL_TETHYS, NPC_TAOSHI, NPC_VALEERA_SANGUINAR,
            NPC_HIRED_BARD, NPC_FILIUS_SPARKSTACHE, NPC_MYROKOS_SILENTFORM })
        {
            Creature* original = GetClosestCreatureWithOptions(me, 30.0f, { .CreatureId = entry, .IgnorePrivateObjects = true });
            if (!original)
                continue;

            if (TempSummon* copy = original->SummonPersonalClone(original->GetPosition(), TEMPSUMMON_MANUAL_DESPAWN, 0s, 0, 0, player))
            {
                copy->SetAIAnimKitId(original->GetAIAnimKitId());
                copy->GetMotionMaster()->MoveIdle();
                _council.push_back(copy->GetGUID());
            }
        }

        if (player->IsQuestObjectiveComplete(QUEST_HONORING_SUCCESS, OBJECTIVE_CELEBRATE_YOUR_VICTORY))
        {
            PoisonCouncil();
            VanessaAppears(ACTION_VANESSA_ATTACKS);
        }
        else if (player->IsQuestObjectiveComplete(QUEST_HONORING_SUCCESS, OBJECTIVE_RAISE_YOUR_GLASS))
            _stage = Stage::Glass;
        else
            ProposeToast(player);
    }

    void UpdateAI(uint32 diff) override
    {
        _scheduler.Update(diff);

        _timer += diff;
        if (_timer < 250)
            return;
        _timer = 0;

        Player* player = GetRogue();
        QuestStatus status = player ? player->GetQuestStatus(QUEST_HONORING_SUCCESS) : QUEST_STATUS_NONE;
        if (status == QUEST_STATUS_NONE || !player->IsAlive() || !me->IsWithinDist(player, LeaveRange))
        {
            End(player);
            return;
        }

        switch (_stage)
        {
            case Stage::Speech:
                if (player->IsQuestObjectiveComplete(QUEST_HONORING_SUCCESS, OBJECTIVE_RAISE_YOUR_GLASS))
                {
                    _scheduler.CancelAll();
                    _stage = Stage::Glass;
                    RaiseGlasses();
                    CouncilTalk(NPC_TAOSHI, SAY_TAOSHI_WELL_DONE, player);
                }
                else if (_offered && !player->HasAura(SPELL_ABLE_TO_RAISE_GLASS)) // logged out in between: Jorach starts anew
                    End(player);
                break;
            case Stage::Glass:
                CheckGlass(player);
                break;
            case Stage::Vanessa:
            {
                Creature* vanessa = ObjectAccessor::GetCreature(*me, _vanessa);
                if (!vanessa) // she lost the rogue: Jorach starts anew
                    End(player);
                else if (vanessa->AI()->GetData(DATA_VANESSA_YIELDED))
                {
                    _stage = Stage::Surrender;
                    Surrender();
                }
                break;
            }
            case Stage::Surrender:
                break;
            case Stage::Done:
                // The others see to Vanessa from here on
                if (status == QUEST_STATUS_REWARDED)
                    DespawnGuests();
                // The copy hands out the reward and the next quest; the council is back to itself after that
                if (status == QUEST_STATUS_REWARDED && (_rewardedFor += 250) >= 30000)
                    End(player);
                break;
        }
    }

    void OnQuestAccept(Player* player, Quest const* quest) override
    {
        if (_stage == Stage::Done && quest->GetQuestId() != QUEST_HONORING_SUCCESS)
            End(player);
    }

private:
    Player* GetRogue() const { return ObjectAccessor::GetPlayer(*me, me->GetPrivateObjectOwner()); }

    Creature* GetCouncilMember(uint32 entry) const
    {
        for (ObjectGuid const& guid : _council)
            if (guid.GetEntry() == entry)
                return ObjectAccessor::GetCreature(*me, guid);
        return nullptr;
    }

    void CouncilTalk(uint32 entry, uint8 text, Player* player) const
    {
        if (Creature* speaker = GetCouncilMember(entry))
            speaker->AI()->Talk(text, player);
    }

    void JorachSays(Milliseconds when, uint8 text)
    {
        _scheduler.Schedule(when, [this, text](TaskContext)
        {
            Talk(text, GetRogue());
        });
    }

    void ProposeToast(Player* player)
    {
        JorachSays(3600ms, SAY_JORACH_TOAST);
        JorachSays(7200ms, SAY_JORACH_DREADBLADES);
        JorachSays(18200ms, SAY_JORACH_RAISE_A_GLASS);
        _scheduler.Schedule(25300ms, [this](TaskContext)
        {
            Player* player = GetRogue();
            if (!player)
                return;
            player->KilledMonsterCredit(NPC_KILL_CREDIT_TABLE_REACHED);
            player->CastSpell(player, SPELL_ABLE_TO_RAISE_GLASS, true);
            _offered = true;
        });
    }

    // Toast (210519) brings on the blackout after 5 s, and that is the end of the celebration after 8 s
    void CheckGlass(Player* player)
    {
        if (player->IsQuestObjectiveComplete(QUEST_HONORING_SUCCESS, OBJECTIVE_CELEBRATE_YOUR_VICTORY))
        {
            PoisonCouncil();
            VanessaAppears(ACTION_VANESSA_SPEAKS);
        }
        else if (player->HasAura(SPELL_TOAST_BLACKOUT))
        {
            if (_poisoned)
                return;
            _poisoned = true;
            // One after the other, and Vanessa's helpers see to the others in the room
            Drop(100ms, NPC_PRINCESS_TESS_GREYMANE);
            Drop(900ms, NPC_VALEERA_SANGUINAR);
            Drop(900ms, NPC_FLEET_ADMIRAL_TETHYS);
            _scheduler.Schedule(900ms, [this](TaskContext) { me->CastSpell(me, SPELL_POISONED, true); });
            Drop(1300ms, NPC_TAOSHI);
            Drop(3400ms, NPC_MYROKOS_SILENTFORM);
            Drop(3800ms, NPC_HIRED_BARD);
            Drop(3800ms, NPC_FILIUS_SPARKSTACHE);
            _scheduler.Schedule(1s, [this](TaskContext) { CouncilTalk(NPC_FLEET_ADMIRAL_TETHYS, SAY_TETHYS_THIS_BREW, GetRogue()); });
            _scheduler.Schedule(6300ms, [this](TaskContext) { CouncilTalk(NPC_PRINCESS_TESS_GREYMANE, SAY_TESS_VANESSA, GetRogue()); });
        }
        else if (player->HasAura(SPELL_TOAST))
            _soberFor = 0;
        else if ((_soberFor += 250) >= 1000) // logged out in between
        {
            _soberFor = 0;
            // the table's credit was given with the glass, unless that was cut short
            player->KilledMonsterCredit(NPC_KILL_CREDIT_TABLE_REACHED);
            player->CastSpell(player, SPELL_TOAST_BLACKOUT, true);
        }
    }

    void RaiseGlasses()
    {
        me->HandleEmoteCommand(EMOTE_ONESHOT_EAT_NO_SHEATHE);
        for (uint32 entry : { NPC_PRINCESS_TESS_GREYMANE, NPC_FLEET_ADMIRAL_TETHYS, NPC_TAOSHI, NPC_VALEERA_SANGUINAR })
            if (Creature* member = GetCouncilMember(entry))
                member->HandleEmoteCommand(EMOTE_ONESHOT_EAT_NO_SHEATHE);
    }

    static uint32 GetDownSpell(uint32 entry)
    {
        return entry == NPC_HIRED_BARD || entry == NPC_FILIUS_SPARKSTACHE || entry == NPC_MYROKOS_SILENTFORM ? SPELL_SAPPED : SPELL_POISONED;
    }

    void Drop(Milliseconds when, uint32 entry)
    {
        _scheduler.Schedule(when, [this, entry](TaskContext)
        {
            if (Creature* member = GetCouncilMember(entry))
                member->CastSpell(member, GetDownSpell(entry), true);
        });
    }

    // Whoever is not down yet
    void PoisonCouncil()
    {
        _poisoned = true;
        if (!me->HasAura(SPELL_POISONED))
            me->CastSpell(me, SPELL_POISONED, true);
        for (ObjectGuid const& guid : _council)
            if (Creature* member = ObjectAccessor::GetCreature(*me, guid))
                if (uint32 spell = GetDownSpell(member->GetEntry()); !member->HasAura(spell))
                    member->CastSpell(member, spell, true);
    }

    void VanessaAppears(int32 action)
    {
        _stage = Stage::Vanessa;
        if (TempSummon* vanessa = me->SummonCreature(NPC_VANESSA_VANCLEEF, VanessaPosition, TEMPSUMMON_MANUAL_DESPAWN, 0s, 0, 0, me->GetPrivateObjectOwner()))
        {
            _vanessa = vanessa->GetGUID();
            vanessa->AI()->DoAction(action);
        }
    }

    void Surrender()
    {
        // Two of the hall's guards come running
        _scheduler.Schedule(2s, [this](TaskContext)
        {
            for (auto const& [entry, run] : { std::pair(NPC_PEACEKEEPER_1, &PeacekeeperRun1), std::pair(NPC_PEACEKEEPER_2, &PeacekeeperRun2) })
                if (TempSummon* guard = me->SummonCreature(entry, run->front(), TEMPSUMMON_MANUAL_DESPAWN, 0s, 0, 0, me->GetPrivateObjectOwner()))
                {
                    _guards.push_back(guard->GetGUID());
                    guard->SetHomePosition(run->back());
                    guard->GetMotionMaster()->LaunchMoveSpline([path = run](Movement::MoveSplineInit& init)
                    {
                        for (Position const& point : *path)
                            init.Path().emplace_back(point.GetPositionX(), point.GetPositionY(), point.GetPositionZ());
                        init.SetSmooth();
                        init.SetWalk(false);
                    });
                    guard->m_Events.AddEventAtOffset([guard]() { guard->SetEmoteState(EMOTE_STATE_READY1H); }, 2s);
                }
        });
        _scheduler.Schedule(4500ms, [this](TaskContext)
        {
            me->RemoveAurasDueToSpell(SPELL_POISONED);
            for (ObjectGuid const& guid : _council)
                if (Creature* member = ObjectAccessor::GetCreature(*me, guid))
                    member->RemoveAurasDueToSpell(GetDownSpell(member->GetEntry()));
            CouncilTalk(NPC_PRINCESS_TESS_GREYMANE, SAY_TESS_MY_HEAD, GetRogue());
        });
        _scheduler.Schedule(9300ms, [this](TaskContext)
        {
            CouncilTalk(NPC_VALEERA_SANGUINAR, SAY_VALEERA_NODS, GetRogue());
        });
        JorachSays(11700ms, SAY_JORACH_LIVE_OR_DIE);
        _scheduler.Schedule(25500ms, [this](TaskContext)
        {
            if (Creature* vanessa = ObjectAccessor::GetCreature(*me, _vanessa))
                vanessa->AI()->Talk(SAY_VANESSA_PREFER_TO_LIVE, GetRogue());
        });
        JorachSays(29s, SAY_JORACH_SETTLED);
        _scheduler.Schedule(46300ms, [this](TaskContext)
        {
            if (Creature* vanessa = ObjectAccessor::GetCreature(*me, _vanessa))
                vanessa->AI()->Talk(SAY_VANESSA_OTHERS_WERE_RIGHT, GetRogue());
        });
        JorachSays(37300ms, SAY_JORACH_YOUR_FATHER);
        _scheduler.Schedule(37300ms, [this](TaskContext)
        {
            if (Player* player = GetRogue())
                player->CastSpell(player, SPELL_VANESSA_DEFEATED, true);
            _stage = Stage::Done;
        });
    }

    void End(Player* player)
    {
        _scheduler.CancelAll();
        if (player)
            for (uint32 spell : { SPELL_ABLE_TO_RAISE_GLASS, SPELL_TOAST, SPELL_TOAST_BLACKOUT })
                player->RemoveAurasDueToSpell(spell);
        DespawnGuests();
        for (ObjectGuid const& guid : _council)
            if (Creature* member = ObjectAccessor::GetCreature(*me, guid))
                member->DespawnOrUnsummon();
        me->DespawnOrUnsummon();
    }

    void DespawnGuests()
    {
        if (Creature* vanessa = ObjectAccessor::GetCreature(*me, _vanessa))
            vanessa->DespawnOrUnsummon();
        for (ObjectGuid const& guid : _guards)
            if (Creature* guard = ObjectAccessor::GetCreature(*me, guid))
                guard->DespawnOrUnsummon();
        _guards.clear();
    }

    TaskScheduler _scheduler;
    std::vector<ObjectGuid> _council;
    std::vector<ObjectGuid> _guards;
    ObjectGuid _vanessa;
    Stage _stage = Stage::Speech;
    uint32 _timer = 0;
    uint32 _soberFor = 0;
    uint32 _rewardedFor = 0;
    bool _poisoned = false;
    bool _offered = false;
};

// 210531 - Able to Raise Glass ends with a disconnect by its data, which the core does not do yet: the button came back dead
class player_rogue_toast : public PlayerScript
{
public:
    player_rogue_toast() : PlayerScript("player_rogue_toast") { }

    void OnLogin(Player* player, bool /*firstLogin*/) override
    {
        player->RemoveAurasDueToSpell(SPELL_ABLE_TO_RAISE_GLASS);
    }
};

class npc_lord_jorach_ravenholdt : public CreatureScript
{
public:
    npc_lord_jorach_ravenholdt() : CreatureScript("npc_lord_jorach_ravenholdt") { }

    CreatureAI* GetAI(Creature* creature) const override
    {
        if (creature->IsPrivateObject())
            return new npc_lord_jorach_ravenholdt_toast(creature);
        return new npc_lord_jorach_ravenholdt_council(creature);
    }
};

// 102534 - Vanessa VanCleef, after the rogue she was passed over for, and no one else. Her timers and the health at which she speaks and
// yields are those of a retail sniff (12.1.7.71586); she tires as the fight goes on
struct npc_vanessa_vancleef_uncrowned : public ScriptedAI
{
    using ScriptedAI::ScriptedAI;

    void InitializeAI() override
    {
        me->SetReactState(REACT_PASSIVE);
        me->SetImmuneToAll(true);
        ScriptedAI::InitializeAI();
    }

    void DoAction(int32 action) override
    {
        switch (action)
        {
            case ACTION_VANESSA_SPEAKS:
                Say(3400ms, SAY_VANESSA_DEADMINES);
                Say(18s, SAY_VANESSA_FAVORED);
                Say(30s, SAY_VANESSA_PITY);
                TurnHostile(33s, 8s);
                break;
            case ACTION_VANESSA_ATTACKS:
                TurnHostile(2s, 2s);
                break;
            default:
                break;
        }
    }

    uint32 GetData(uint32 type) const override
    {
        return type == DATA_VANESSA_YIELDED && _yielded;
    }

    bool CanAIAttack(Unit const* who) const override
    {
        Player const* player = who->GetCharmerOrOwnerPlayerOrPlayerItself();
        return player && me->CheckPrivateObjectOwnerVisibility(player);
    }

    void JustEngagedWith(Unit* /*who*/) override
    {
        _scheduler.CancelAll();
        Talk(SAY_VANESSA_HOW_LONG, GetRogue());
        // The mug stays in the rogue's hand up to here
        if (Player* rogue = GetRogue())
            rogue->SendCancelSpellVisualKit(SPELL_VISUAL_KIT_TOAST_MUG);
        me->SetReactState(REACT_AGGRESSIVE);
        _fight.Schedule(8500ms, [this](TaskContext context)
        {
            DoCastVictim(SPELL_BACKSLASH);
            context.Repeat(12200ms);
        });
        // It stacks to 20
        _fight.Schedule(3600ms, [this](TaskContext context)
        {
            DoCastSelf(SPELL_BATTLE_FATIGUE, true);
            if (context.GetRepeatCounter() < 19)
                context.Repeat(3650ms);
        });
    }

    void DamageTaken(Unit* /*attacker*/, uint32& damage, DamageEffectType /*damageType*/, SpellInfo const* /*spellInfo*/) override
    {
        if (_yielded)
        {
            damage = 0;
            return;
        }

        for (auto [healthPct, text] : HealthLines)
            if (_lastLine < text && me->HealthBelowPctDamaged(healthPct, damage))
            {
                _lastLine = text;
                Talk(text, GetRogue());
                break;
            }

        if (!_riposted && me->HealthBelowPctDamaged(RiposteHealthPct, damage))
        {
            _riposted = true;
            _fight.Schedule(500ms, [this](TaskContext) { DoCastSelf(SPELL_RIPOSTE); });
        }

        if (!me->HealthBelowPctDamaged(YieldHealthPct, damage))
            return;

        uint64 leftWith = me->CountPctFromMaxHealth(YieldHealthPct - 1);
        damage = me->GetHealth() > leftWith ? std::min<uint64>(damage, me->GetHealth() - leftWith) : 0;
        _yielded = true;
        _fight.CancelAll();
        _scheduler.CancelAll();
        _scheduler.Schedule(1ms, [this](TaskContext) { Yield(); });
    }

    // Only the rogue's own Jorach brings her back
    void EnterEvadeMode(EvadeReason /*why*/) override
    {
        if (!_yielded)
            me->DespawnOrUnsummon();
    }

    void MovementInform(uint32 type, uint32 id) override
    {
        if (type == EFFECT_MOTION_TYPE && id == POINT_VANESSA_HOME)
            Kneel();
    }

    void UpdateAI(uint32 diff) override
    {
        _scheduler.Update(diff);
        if (_yielded || !UpdateVictim() || me->HasUnitState(UNIT_STATE_CASTING))
            return;
        _fight.Update(diff);
    }

private:
    static constexpr int32 YieldHealthPct = 25;
    static constexpr int32 RiposteHealthPct = 50;
    static constexpr std::array<std::pair<int32, uint8>, 3> HealthLines =
    { {
        { 40, SAY_VANESSA_NO },
        { 60, SAY_VANESSA_SHOW_ME },
        { 75, SAY_VANESSA_BUSINESS }
    } };

    Player* GetRogue() const { return ObjectAccessor::GetPlayer(*me, me->GetPrivateObjectOwner()); }

    void Say(Milliseconds when, uint8 text)
    {
        _scheduler.Schedule(when, [this, text](TaskContext) { Talk(text, GetRogue()); });
    }

    // She may be attacked for some seconds before she strikes herself
    void TurnHostile(Milliseconds when, Milliseconds attackAfter)
    {
        _scheduler.Schedule(when, [this](TaskContext)
        {
            me->SetFaction(FACTION_MONSTER);
            me->SetImmuneToAll(false);
            me->SetReactState(REACT_DEFENSIVE);
        });
        _scheduler.Schedule(when + attackAfter, [this](TaskContext)
        {
            if (Player* player = GetRogue())
                AttackStart(player);
        });
    }

    void Yield()
    {
        me->SetReactState(REACT_PASSIVE);
        me->RemoveAllAuras();
        if (Player* player = GetRogue())
            player->RemoveAurasDueToSpell(SPELL_BACKSLASH, me->GetGUID());
        me->CombatStop(true);
        me->RestoreFaction();
        me->SetImmuneToAll(true);
        me->SetRegenerateHealth(false);
        Talk(SAY_VANESSA_STOP, GetRogue());
        // She leaps back to where she stood
        if (me->GetExactDist(VanessaPosition) > 1.0f)
            me->GetMotionMaster()->MoveJump(VanessaPosition, 8.0f, 8.89f, POINT_VANESSA_HOME);
        else
            Kneel();
    }

    void Kneel()
    {
        me->SetFacingTo(VanessaPosition.GetOrientation());
        me->SetStandState(UNIT_STAND_STATE_KNEEL);
    }

    TaskScheduler _scheduler;
    TaskScheduler _fight;
    uint8 _lastLine = SAY_VANESSA_HOW_LONG;
    bool _yielded = false;
    bool _riposted = false;
};

enum HallOfShadowsOpening
{
    QUEST_RIGHT_TOOLS_FOR_THE_JOB           = 40994,
    QUEST_INJECTION_OF_POWER                = 40995,
    QUEST_LETHAL_EFFICIENCY                 = 40997,

    OBJECTIVE_MARIN_CONVINCED               = 281615,

    CONVERSATION_TAKE_YOUR_TIME             = 1205,
    CONVERSATION_WATCH_YOUR_BACK            = 1206,

    GOSSIP_MENU_MARIN                       = 19255,
    GOSSIP_OPTION_MARIN_GOLD                = 0,

    SPELL_MARIN_CONVINCED                   = 202684,
    SPELL_ZONE_BREADCRUMB_ALREADY_OBTAINED  = 215269,

    SAY_MARIN_NEW_SHADOW                    = 0,
    SAY_MARIN_THANK_YOU                     = 1,
    SAY_MARIN_NO_TROUBLE                    = 2
};

// 102594 - Marin Noggenfogger, who guards the Crucible of the Uncrowned
struct npc_marin_noggenfogger : public ScriptedAI
{
    using ScriptedAI::ScriptedAI;

    static constexpr uint64 Price = 100 * GOLD;

    bool OnGossipSelect(Player* player, uint32 menuId, uint32 gossipListId) override
    {
        if (menuId != GOSSIP_MENU_MARIN)
            return false;

        CloseGossipMenuFor(player);
        if (player->GetQuestStatus(QUEST_INJECTION_OF_POWER) != QUEST_STATUS_INCOMPLETE
            || player->IsQuestObjectiveComplete(QUEST_INJECTION_OF_POWER, OBJECTIVE_MARIN_CONVINCED))
            return true;

        if (gossipListId == GOSSIP_OPTION_MARIN_GOLD)
        {
            if (!player->HasEnoughMoney(Price))
            {
                player->SendBuyError(BUY_ERR_NOT_ENOUGHT_MONEY, nullptr, 0, 0);
                return true;
            }
            player->ModifyMoney(-int64(Price));
            Talk(SAY_MARIN_THANK_YOU, player);
        }
        else
            Talk(SAY_MARIN_NO_TROUBLE, player);

        player->CastSpell(player, SPELL_MARIN_CONVINCED, true);
        return true;
    }

    // He has something to say to a new Shadow who walks in
    void UpdateAI(uint32 diff) override
    {
        _timer += diff;
        if (_timer < 1000)
            return;
        _timer = 0;

        std::list<Player*> players;
        me->GetPlayerListInGrid(players, 15.0f);
        for (Player* player : players)
            if (player->GetQuestStatus(QUEST_RIGHT_TOOLS_FOR_THE_JOB) == QUEST_STATUS_COMPLETE && _greeted.insert(player->GetGUID()).second)
                Talk(SAY_MARIN_NEW_SHADOW, player);
    }

private:
    GuidSet _greeted;
    uint32 _timer = 0;
};

// 249516 - Crucible of the Uncrowned: an artifact without a trait has the power for its first one here
struct go_crucible_of_the_uncrowned : public GameObjectAI
{
    using GameObjectAI::GameObjectAI;

    bool OnGossipHello(Player* player) override
    {
        if (player->GetQuestStatus(QUEST_INJECTION_OF_POWER) != QUEST_STATUS_INCOMPLETE
            || !player->IsQuestObjectiveComplete(QUEST_INJECTION_OF_POWER, OBJECTIVE_MARIN_CONVINCED))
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

        // Its window opens as it would
        return false;
    }
};

// 246142 - Gate: the spikes before the Crucible of the Uncrowned go down for whoever comes near, from either side
struct go_crucible_of_the_uncrowned_gate : public GameObjectAI
{
    using GameObjectAI::GameObjectAI;

    void UpdateAI(uint32 diff) override
    {
        _timer += diff;
        if (_timer < 250)
            return;
        _timer = 0;

        // The larger distance to close keeps it still for someone on the edge
        bool const open = me->GetGoState() == GO_STATE_ACTIVE;
        Player const* player = me->SelectNearestPlayer(15.0f);
        bool const wanted = player && me->GetExactDist(player) < (open ? 6.0f : 5.0f);
        if (open != wanted)
            me->SetGoState(wanted ? GO_STATE_ACTIVE : GO_STATE_READY);
    }

private:
    uint32 _timer = 0;
};

// 98092 - Nikki the Gossip
struct npc_nikki_the_gossip : public ScriptedAI
{
    using ScriptedAI::ScriptedAI;

    // The adventure map's zone quests: Paradise Lost, The Tranquil Forest, Stormheim (both factions), The Lone Mountain
    static constexpr std::array<uint32, 5> ZoneQuests = { 39718, 39731, 39735, 39864, 39733 };

    // The Scouting Map is there before the quest is taken, so a zone may be picked already;
    // the map then has nothing left to offer, and this spell is the credit for that case
    void OnQuestAccept(Player* player, Quest const* quest) override
    {
        if (quest->GetQuestId() != QUEST_LETHAL_EFFICIENCY)
            return;

        Titanstrike::StartConversation(CONVERSATION_TAKE_YOUR_TIME, me, { { 0, me } }, player->GetGUID());

        if (std::any_of(ZoneQuests.begin(), ZoneQuests.end(), [player](uint32 zoneQuest) { return player->GetQuestStatus(zoneQuest) != QUEST_STATUS_NONE; }))
            player->CastSpell(player, SPELL_ZONE_BREADCRUMB_ALREADY_OBTAINED, true);
    }

    void OnQuestReward(Player* player, Quest const* quest, LootItemType /*type*/, uint32 /*opt*/) override
    {
        if (quest->GetQuestId() == QUEST_LETHAL_EFFICIENCY)
            Titanstrike::StartConversation(CONVERSATION_WATCH_YOUR_BACK, me, { { 0, me } }, player->GetGUID());
    }
};

void AddSC_orderhall_rogue()
{
    // Areatrigger
    RegisterAreaTriggerAI(at_hall_of_shadows_call_of_the_uncrowned_clone_milton);

    // Creatures
    new npc_lord_jorach_ravenholdt();
    new player_rogue_toast();
    RegisterCreatureAI(npc_vanessa_vancleef_uncrowned);
    RegisterCreatureAI(npc_marin_noggenfogger);
    RegisterCreatureAI(npc_nikki_the_gossip);

    // Gameobject
    RegisterGameObjectAI(go_crucible_of_the_uncrowned);
    RegisterGameObjectAI(go_crucible_of_the_uncrowned_gate);

    // Quests
    new quest_the_final_shadow();
    new quest_a_worthy_blade();
    new quest_a_friendly_accord();

    // Choice
    new playerchoice_weapons_of_legend_rogue();

    // Spells
    RegisterSpellAndAuraScriptPair(spell_rogue_sit_in_chair, spell_rogue_sit_in_chair_aura);
    RegisterSpellScript(spell_rogue_sit_in_chair_inducted);
    RegisterSpellScript(spell_rogue_force_specialization);
}
