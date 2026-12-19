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

// Trueshot Lodge, the hunter's class hall. The order and timing of what is said follow Wowhead's recording of the
// artifact's quests (youtube 7zRh7JGlwag, 34:45-41:11)

#include "ScriptMgr.h"
#include "CellImpl.h"
#include "DB2Stores.h"
#include "GameObject.h"
#include "GameObjectAI.h"
#include "GameTables.h"
#include "GridNotifiersImpl.h"
#include "Item.h"
#include "MotionMaster.h"
#include "ObjectAccessor.h"
#include "Player.h"
#include "QuestDef.h"
#include "ScriptedCreature.h"
#include "Spell.h"
#include "SpellAuras.h"
#include "SpellInfo.h"
#include "TaskScheduler.h"
#include "TemporarySummon.h"

enum TrueshotLodgeData
{
    QUEST_ON_EAGLES_WINGS                   = 40953,
    QUEST_THE_UNSEEN_PATH                   = 40954,
    QUEST_ALTAR_OF_THE_ETERNAL_HUNT         = 41053,
    QUEST_INFUSED_WITH_POWER                = 41047,
    QUEST_THE_CAMPAIGN_BEGINS               = 40959,

    NPC_HALDURON_BRIGHTWING                 = 98739,
    NPC_VEREESA_WINDRUNNER                  = 98740,
    NPC_EMMAREL_SHADEWARDEN_BONFIRE         = 102574,
    NPC_KILL_CREDIT_MET_EMMAREL             = 102626,
    NPC_KILL_CREDIT_HEARD_THE_TALE          = 102688,

    SPELL_TAKE_OATH_OF_SERVICE              = 203156,
    SPELL_ZONE_BREADCRUMB_ALREADY_OBTAINED  = 215269,

    SAY_EMMAREL_WALK_WITH_ME                = 0, // 102578
    SAY_EMMAREL_FOUNDED                     = 1,
    SAY_EMMAREL_TALON_PEAK                  = 2,
    SAY_EMMAREL_FELLOW_WATCHERS             = 3,
    SAY_EMMAREL_REBORN                      = 4,

    SAY_EMMAREL_OATH_FIRST                  = 0, // 102574, the oath's four lines: 0 to 3
    SAY_EMMAREL_BEHOLD                      = 4,

    SAY_VEREESA_SILVER_COVENANT             = 0,
    SAY_VEREESA_BEAUTIFUL                   = 1,
    SAY_HALDURON_FARSTRIDERS                = 0,
    SAY_VELONARA_RANGERS                    = 0,
    SAY_TINDERFELL_PORTAL                   = 0,

    POINT_BONFIRE                           = 1,
    POINT_FLY_OFF                           = 2
};

// Where Emmarel stands by the bonfire (102574's spawn)
static constexpr Position BonfirePosition = { 4650.71f, 5284.17f, 840.774f, 5.09636f };

// 102578 - Emmarel Shadewarden, at the lodge's landing
// On Eagle's Wings ends with her once the player has come down. The Unseen Path: a copy of her, the player's own, takes her place, walks
// them down to the bonfire and tells the order's tale; there 102574 stands once the tale is told
struct npc_emmarel_shadewarden_landing : public ScriptedAI
{
    npc_emmarel_shadewarden_landing(Creature* creature) : ScriptedAI(creature) { }

    static constexpr float GreetingRange = 15.0f;
    static constexpr float HearingRange = 60.0f;

    void JustAppeared() override
    {
        if (me->IsPrivateObject())
            return;

        _scheduler.Schedule(1s, [this](TaskContext context)
        {
            std::vector<Player*> players;
            me->GetPlayerListInGrid(players, GreetingRange);
            for (Player* player : players)
            {
                if (player->IsInFlight())
                    continue;

                if (player->GetQuestStatus(QUEST_ON_EAGLES_WINGS) == QUEST_STATUS_INCOMPLETE)
                    player->KilledMonsterCredit(NPC_KILL_CREDIT_MET_EMMAREL);

                // One who left in the middle of the tale hears it again on coming back
                StartTale(player);
            }

            context.Repeat();
        });
    }

    void OnQuestAccept(Player* player, Quest const* quest) override
    {
        if (quest->GetQuestId() == QUEST_THE_UNSEEN_PATH)
            StartTale(player);
    }

    void IsSummonedBy(WorldObject* summoner) override
    {
        _playerGuid = summoner->GetGUID();
        me->ReplaceAllNpcFlags(UNIT_NPC_FLAG_NONE);
        me->SetWalk(true);

        _scheduler.Schedule(1s, [this](TaskContext context)
        {
            Player* player = ObjectAccessor::GetPlayer(*me, _playerGuid);
            if (!player || player->GetQuestStatus(QUEST_THE_UNSEEN_PATH) != QUEST_STATUS_INCOMPLETE)
            {
                me->DespawnOrUnsummon();
                return;
            }

            context.Repeat();
        });

        ScheduleLine(500ms, SAY_EMMAREL_WALK_WITH_ME);
        _scheduler.Schedule(2500ms, [this](TaskContext /*context*/)
        {
            me->GetMotionMaster()->MovePoint(POINT_BONFIRE, BonfirePosition, true, BonfirePosition.GetOrientation());
        });
        ScheduleLine(7500ms, SAY_EMMAREL_FOUNDED);
        ScheduleLine(18500ms, SAY_EMMAREL_TALON_PEAK);

        // She is by the fire after about 26 seconds
        ScheduleLine(34s, SAY_EMMAREL_FELLOW_WATCHERS);
        ScheduleOthersLine(39500ms, NPC_VEREESA_WINDRUNNER, SAY_VEREESA_SILVER_COVENANT);
        ScheduleOthersLine(43s, NPC_HALDURON_BRIGHTWING, SAY_HALDURON_FARSTRIDERS);
        ScheduleLine(47s, SAY_EMMAREL_REBORN);
        _scheduler.Schedule(50s, [this](TaskContext /*context*/)
        {
            // The credit completes the quest: this one goes, and the one by the bonfire is there
            if (Player* player = ObjectAccessor::GetPlayer(*me, _playerGuid))
                if (player->IsWithinDist(me, HearingRange))
                    player->KilledMonsterCredit(NPC_KILL_CREDIT_HEARD_THE_TALE);

            me->DespawnOrUnsummon();
        });
    }

    void UpdateAI(uint32 diff) override
    {
        _scheduler.Update(diff);
    }

private:
    void StartTale(Player* player)
    {
        // While the player's own walks, this one is replaced for them
        if (player->GetQuestStatus(QUEST_THE_UNSEEN_PATH) != QUEST_STATUS_INCOMPLETE || !player->CanSeeOrDetect(me))
            return;

        me->SummonPersonalReplacement(me->GetEntry(), me->GetPosition(), player);
    }

    void ScheduleLine(Milliseconds delay, uint8 line)
    {
        _scheduler.Schedule(delay, [this, line](TaskContext /*context*/)
        {
            Talk(line, ObjectAccessor::GetPlayer(*me, _playerGuid));
        });
    }

    void ScheduleOthersLine(Milliseconds delay, uint32 entry, uint8 line)
    {
        _scheduler.Schedule(delay, [this, entry, line](TaskContext /*context*/)
        {
            if (Creature* speaker = me->FindNearestCreature(entry, HearingRange))
                if (speaker->IsAIEnabled())
                    speaker->AI()->Talk(line, ObjectAccessor::GetPlayer(*me, _playerGuid));
        });
    }

    TaskScheduler _scheduler;
    ObjectGuid _playerGuid;
};

static void LetSpeakByTheFire(Creature* from, uint32 entry, uint8 line, Player* player)
{
    if (Creature* speaker = from->FindNearestCreature(entry, 60.0f))
        if (speaker->IsAIEnabled())
            speaker->AI()->Talk(line, player);
}

// 102694 - Visage of Ohn'ahra: the eagle statue by the bonfire
// Oath of Service: the player kneels before it for Take Oath of Service's 14 seconds, while Emmarel says the oath
struct npc_visage_of_ohnahra : public ScriptedAI
{
    npc_visage_of_ohnahra(Creature* creature) : ScriptedAI(creature) { }

    static constexpr std::array<Milliseconds, 4> OathLineTimes = { 6s, 9s, 11s, 13s };

    void OnSpellClick(Unit* clicker, bool spellClickHandled) override
    {
        if (!spellClickHandled || !clicker->IsPlayer())
            return;

        for (uint8 i = 0; i < OathLineTimes.size(); ++i)
        {
            _scheduler.Schedule(OathLineTimes[i], [this, i, playerGuid = clicker->GetGUID()](TaskContext /*context*/)
            {
                Player* player = ObjectAccessor::GetPlayer(*me, playerGuid);
                if (player && player->FindCurrentSpellBySpellId(SPELL_TAKE_OATH_OF_SERVICE))
                    LetSpeakByTheFire(me, NPC_EMMAREL_SHADEWARDEN_BONFIRE, SAY_EMMAREL_OATH_FIRST + i, player);
            });
        }
    }

    void UpdateAI(uint32 diff) override
    {
        _scheduler.Update(diff);
    }

private:
    TaskScheduler _scheduler;
};

// 102772 - Ohn'ahra: the eagle spirit, who appears to the one who took the oath alone (202640's summon properties). She rises from her
// statue, circles over the bonfire and flies off; her path and its times are estimates from the recording
struct npc_ohnahra_oath_of_service : public ScriptedAI
{
    npc_ohnahra_oath_of_service(Creature* creature) : ScriptedAI(creature) { }

    void IsSummonedBy(WorldObject* summoner) override
    {
        _playerGuid = summoner->GetGUID();
        me->SetDisableGravity(true);
        me->SetCanFly(true);
        me->GetMotionMaster()->MoveCirclePath(BonfirePosition.GetPositionX(), BonfirePosition.GetPositionY(), BonfirePosition.GetPositionZ() + 18.0f,
            16.0f, true, 12, {}, 14.0f);

        _scheduler.Schedule(1500ms, [this](TaskContext /*context*/)
        {
            LetSpeakByTheFire(me, NPC_EMMAREL_SHADEWARDEN_BONFIRE, SAY_EMMAREL_BEHOLD, ObjectAccessor::GetPlayer(*me, _playerGuid));
        }).Schedule(16s, [this](TaskContext /*context*/)
        {
            LetSpeakByTheFire(me, NPC_VEREESA_WINDRUNNER, SAY_VEREESA_BEAUTIFUL, ObjectAccessor::GetPlayer(*me, _playerGuid));
        }).Schedule(17s, [this](TaskContext /*context*/)
        {
            me->GetMotionMaster()->Clear();
            me->GetMotionMaster()->MovePoint(POINT_FLY_OFF, me->GetPositionX() - 60.0f, me->GetPositionY() - 40.0f, me->GetPositionZ() + 60.0f, false, {}, 20.0f);
        }).Schedule(21s, [this](TaskContext /*context*/)
        {
            me->DespawnOrUnsummon();
        });
    }

    void UpdateAI(uint32 diff) override
    {
        _scheduler.Update(diff);
    }

private:
    TaskScheduler _scheduler;
    ObjectGuid _playerGuid;
};

// 100452 - Dark Ranger Velonara: greets the Huntmaster on their way from the bonfire into the lodge
struct npc_dark_ranger_velonara_lodge : public ScriptedAI
{
    npc_dark_ranger_velonara_lodge(Creature* creature) : ScriptedAI(creature) { }

    static constexpr float GreetingRange = 15.0f;

    void JustAppeared() override
    {
        _scheduler.Schedule(1s, [this](TaskContext context)
        {
            std::vector<Player*> players;
            me->GetPlayerListInGrid(players, GreetingRange);
            for (Player* player : players)
                if (player->GetQuestStatus(QUEST_ALTAR_OF_THE_ETERNAL_HUNT) == QUEST_STATUS_COMPLETE && _greeted.insert(player->GetGUID()).second)
                    Talk(SAY_VELONARA_RANGERS, player);

            context.Repeat();
        });
    }

    void UpdateAI(uint32 diff) override
    {
        _scheduler.Update(diff);
    }

private:
    TaskScheduler _scheduler;
    GuidSet _greeted;
};

// 245037 - Altar of the Eternal Hunt
// Infused with Power has the first trait bought, and Titanstrike has no artifact power when it is won: as at the other halls'
// forges, the altar gives the first trait's cost to a weapon nothing has been bought for
struct go_altar_of_the_eternal_hunt : public GameObjectAI
{
    go_altar_of_the_eternal_hunt(GameObject* go) : GameObjectAI(go) { }

    bool OnGossipHello(Player* player) override
    {
        if (player->GetQuestStatus(QUEST_INFUSED_WITH_POWER) != QUEST_STATUS_INCOMPLETE)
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

        // The altar's window opens as it would
        return false;
    }
};

// 103023 - Tactician Tinderfell
struct npc_tactician_tinderfell : public ScriptedAI
{
    npc_tactician_tinderfell(Creature* creature) : ScriptedAI(creature) { }

    // The adventure map's zone quests: Paradise Lost, The Tranquil Forest, Stormheim (both factions), The Lone Mountain
    static constexpr std::array<uint32, 5> ZoneQuests = { 39718, 39731, 39735, 39864, 39733 };

    // The Scouting Map is there before The Campaign Begins is taken, so a zone may be picked already;
    // the map then has nothing left to offer, and this spell is the credit for that case
    void OnQuestAccept(Player* player, Quest const* quest) override
    {
        if (quest->GetQuestId() != QUEST_THE_CAMPAIGN_BEGINS)
            return;

        if (std::any_of(ZoneQuests.begin(), ZoneQuests.end(), [player](uint32 zoneQuest) { return player->GetQuestStatus(zoneQuest) != QUEST_STATUS_NONE; }))
            player->CastSpell(player, SPELL_ZONE_BREADCRUMB_ALREADY_OBTAINED, true);
    }

    void OnQuestReward(Player* player, Quest const* quest, LootItemType /*type*/, uint32 /*opt*/) override
    {
        if (quest->GetQuestId() == QUEST_THE_CAMPAIGN_BEGINS)
            Talk(SAY_TINDERFELL_PORTAL, player);
    }
};

void AddSC_orderhall_hunter()
{
    RegisterCreatureAI(npc_emmarel_shadewarden_landing);
    RegisterCreatureAI(npc_visage_of_ohnahra);
    RegisterCreatureAI(npc_ohnahra_oath_of_service);
    RegisterCreatureAI(npc_dark_ranger_velonara_lodge);
    RegisterGameObjectAI(go_altar_of_the_eternal_hunt);
    RegisterCreatureAI(npc_tactician_tinderfell);
}
