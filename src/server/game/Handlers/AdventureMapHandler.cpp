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

#include "WorldSession.h"
#include "AdventureMapPackets.h"
#include "DB2Stores.h"
#include "Log.h"
#include "ObjectMgr.h"
#include "Player.h"

void WorldSession::HandleAdventureMapStartQuest(WorldPackets::AdventureMap::AdventureMapStartQuest& startQuest)
{
    Quest const* quest = sObjectMgr->GetQuestTemplate(startQuest.QuestID);
    TC_LOG_DEBUG("network", "AdventureMapStartQuest: {} picks quest {} (template {})", _player->GetName(), startQuest.QuestID, quest ? "found" : "missing");
    if (!quest)
        return;

    auto itr = std::find_if(sAdventureMapPOIStore.begin(), sAdventureMapPOIStore.end(), [&](AdventureMapPOIEntry const* adventureMap)
    {
        return adventureMap->QuestID == uint32(startQuest.QuestID) && _player->MeetPlayerCondition(adventureMap->PlayerConditionID);
    });

    if (itr == sAdventureMapPOIStore.end())
    {
        TC_LOG_DEBUG("network", "AdventureMapStartQuest: no map point of quest {} whose condition {} meets", startQuest.QuestID, _player->GetName());
        return;
    }

    if (!_player->CanTakeQuest(quest, true))
    {
        TC_LOG_DEBUG("network", "AdventureMapStartQuest: {} cannot take quest {}", _player->GetName(), startQuest.QuestID);
        return;
    }

    _player->AddQuestAndCheckCompletion(quest, _player);

    // Choosing a place on the map is itself the objective of the quest that sent the player to the map ("Zone Chosen",
    // "Initial strike point chosen" and the like all count this credit)
    static constexpr uint32 NPC_KILL_CREDIT_ADVENTURE_MAP_CHOICE = 97067;
    _player->KilledMonsterCredit(NPC_KILL_CREDIT_ADVENTURE_MAP_CHOICE);
}
