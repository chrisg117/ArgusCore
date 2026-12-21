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

#ifndef SHIELDS_REST_H
#define SHIELDS_REST_H

#include "Define.h"
#include <memory>

class Creature;
class InstanceScript;
class Player;

// Map 1495, Shield's Rest, holds a scenario per class. The instance (instance_shields_rest.cpp) picks it by the class of the first
// player in; the warrior's is written in that file, the hunter's in shields_rest_hunter.cpp behind this interface.
namespace ShieldsRest
{
enum HunterData : uint32
{
    DATA_HUNTER_MEET_PRUSTAGA       = 100, // Grif's gossip: the meeting at the camp
    DATA_HUNTER_DOOR_GUARD_DIED     = 101, // the two Restless Tombguards at the tomb's door
    DATA_HUNTER_WAVE_DIED           = 102, // one of the waves at the sealed door
    DATA_HUNTER_VOLUND_DIED         = 103,
    DATA_HUNTER_ARRIVED             = 104, // data: the entry of whoever ended a walk
    DATA_HUNTER_WAYPOINT            = 105, // data: entry * 100 + the waypoint reached
};

class HunterScenario
{
public:
    virtual ~HunterScenario() = default;

    virtual void OnPlayerEnter(Player* player) = 0;
    virtual void OnCreatureCreate(Creature* creature) = 0;
    virtual void SetData(uint32 type, uint32 data) = 0;
    virtual uint32 GetData(uint32 type) const = 0;
    virtual void Update(uint32 diff) = 0;
};

std::unique_ptr<HunterScenario> CreateHunterScenario(InstanceScript* instance);
}

#endif
