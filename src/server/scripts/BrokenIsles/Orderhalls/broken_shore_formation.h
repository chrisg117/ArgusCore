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

#ifndef DEF_BROKEN_SHORE_FORMATION_H_
#define DEF_BROKEN_SHORE_FORMATION_H_

#include "EventMap.h"
#include "ObjectGuid.h"
#include <memory>
#include <unordered_set>
#include <vector>

class Creature;
class InstanceMap;
class InstanceScript;
class Player;
class Unit;

// Map 1500 also has the warrior's scenario 933, Second Battle of the Broken Shore. `scenarios` can name one scenario for a map and has
// the paladin's, so the instance script gives its hooks to this when the first player to enter is a warrior.
class BrokenShoreFormation
{
public:
    BrokenShoreFormation(InstanceMap* map, InstanceScript* script);

    static bool IsFor(Player const* player);

    void OnPlayerEnter(Player* player);
    void OnPlayerLeave(Player* player);
    void OnUnitDeath(Unit* unit);
    void SetData(uint32 type, uint32 data);
    void Update(uint32 diff);

private:
    uint32 GetStepId() const;
    Player* FindScenarioPlayer() const;
    void SendScenarioEvent(uint32 gameEventId) const;
    void Speak(uint32 conversationId) const;
    Creature* GetSpawn(ObjectGuid::LowType spawnId) const;
    void TalkFrom(ObjectGuid::LowType spawnId, uint8 line) const;

    void PrepareSpawns();
    void StepStarted(uint32 step);
    void CheckPlayerPosition();
    void HandleEvent(uint32 eventId);
    void FlyIn(Player* player);
    void Land(Player* player) const;
    void Charge();
    void Release(std::vector<ObjectGuid::LowType> const& demons);
    void KeepFighting() const;
    void GatherAround() const;
    void RaiseTheFallen();
    static void Revive(Player* player);
    void EndBattle();
    void LeaveForSkyhold();

    InstanceMap* _instance;
    InstanceScript* _script;
    EventMap _events;
    ObjectGuid _danicaGuid;
    std::unordered_set<ObjectGuid::LowType> _released;
    uint32 _step = 0;
    bool _arrived = false;
    bool _met = false;
    bool _welcomed = false;
    bool _ended = false;
};

#endif // DEF_BROKEN_SHORE_FORMATION_H_
