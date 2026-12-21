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
 * What the hunter's The Creator's Workshop (42158) and Never Hunt Alone (42185) share: instance_mimirons_workshop.cpp (Ulduar, map
 * 1579), titanstrike_flights.cpp (the Aerial Command Unit and Huey) and instance_temple_of_storms.cpp (scenario 1099, map 1609). The
 * step credits are Stolen Thunder's too (shields_rest_hunter.cpp).
 */

#ifndef TITANSTRIKE_H_
#define TITANSTRIKE_H_

#include "Conversation.h"
#include "Creature.h"
#include "DB2Structure.h"
#include "GameEventSender.h"
#include "InstanceScenario.h"
#include "Map.h"
#include "Player.h"
#include <initializer_list>
#include <utility>
#include <vector>

namespace Titanstrike
{
enum Shared
{
    QUEST_STOLEN_THUNDER            = 41574,
    QUEST_THE_CREATORS_WORKSHOP     = 42158,
    QUEST_NEVER_HUNT_ALONE          = 42185,

    MAP_NORTHREND                   = 571,
    MAP_BROKEN_ISLES                = 1220,
    MAP_ULDUAR_WORKSHOP             = 1579,
    MAP_TEMPLE_OF_STORMS            = 1609,
};

// Instance data of the temple
enum TempleData
{
    DATA_FLYING_HOME                = 1,  // the hunter is in Huey's saddle
    DATA_HATI_BOUND                 = 2,
    DATA_PRUSTAGA_OVERWHELMED       = 3,
    DATA_TITANSTRIKE_TAKEN          = 4,
    DATA_FLIGHT_BROKEN              = 5,  // the hunter came off Huey before Dalaran
};

// A conversation everyone near sees, with summoned speakers put in by their index; with an owner, only the owner does
inline void StartConversation(uint32 conversationId, Unit* creator, std::initializer_list<std::pair<uint32, Unit*>> summonedActors = {},
    ObjectGuid privateOwner = ObjectGuid::Empty)
{
    Conversation* conversation = Conversation::CreateConversation(conversationId, creator, *creator, privateOwner, nullptr, false);
    if (!conversation)
        return;
    for (auto const& [index, actor] : summonedActors)
        if (actor)
            conversation->AddActor(0, index, actor->GetGUID());
    if (!conversation->Start())
        delete conversation;
}

// A conversation of one player, who keeps hearing it while moving away from where it began
inline void StartConversationFor(Player* player, uint32 conversationId)
{
    StartConversation(conversationId, player, {}, player->GetGUID());
}

// The core only passes a game event on to the scenario when a player is its source, and never for a player in GM mode
inline Player* FindScenarioPlayer(Map const* map)
{
    Player* gameMaster = nullptr;
    for (MapReference const& ref : map->GetPlayers())
    {
        if (Player* player = ref.GetSource())
        {
            if (!player->IsGameMaster())
                return player;
            gameMaster = player;
        }
    }
    return gameMaster;
}

// The events that end a scenario's steps. An event nobody is there for (a hunter who lost the connection at that moment) is lost,
// and the scenario would stand still for good: a step whose story is over is credited again until it counts
class StepCredits
{
public:
    explicit StepCredits(InstanceMap* map) : _map(map) { }

    // Part of a step
    void Trigger(uint32 gameEventId) const { Send({ gameEventId }); }

    // The story of this step is over
    void Credit(uint32 stepId, std::vector<uint32> gameEventIds)
    {
        Send(gameEventIds);
        _credits.push_back({ stepId, std::move(gameEventIds) });
    }

    void Update(uint32 diff)
    {
        _timer += diff;
        if (_timer < 1000)
            return;
        _timer = 0;

        InstanceScenario const* scenario = _map->GetInstanceScenario();
        ScenarioStepEntry const* step = scenario ? scenario->GetStep() : nullptr;
        if (!step)
            return;
        for (StepCredit const& credit : _credits)
        {
            if (credit.StepId == step->ID)
            {
                Send(credit.GameEventIds);
                return;
            }
        }
    }

private:
    struct StepCredit
    {
        uint32 StepId;
        std::vector<uint32> GameEventIds;
    };

    void Send(std::vector<uint32> const& gameEventIds) const
    {
        for (uint32 gameEventId : gameEventIds)
            if (Player* player = FindScenarioPlayer(_map))
                GameEvents::Trigger(gameEventId, player, nullptr);
    }

    InstanceMap* _map;
    std::vector<StepCredit> _credits;
    uint32 _timer = 0;
};
}

#endif // TITANSTRIKE_H_
