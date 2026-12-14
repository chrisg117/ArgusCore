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
 * Warrior: Return to the Broken Shore (42815 Alliance, 38904 Horde), scenario 933.
 *
 * The course of the battle, its spells and their timers follow LegionCore 7.3.5 (github.com/dufernst/LegionCore-7.3.5, commit 9222216e,
 * src/server/scripts/Scenario/Artifacts/Warrior/Intro/wars_intro_scenario.cpp, GPL 2.0). 2026-12-14: written anew as part of the map's
 * instance script, with the client's flight paths, places, lines and scene.
 */

#include "broken_shore_formation.h"
#include "Conversation.h"
#include "Creature.h"
#include "GameEventSender.h"
#include "InstanceScenario.h"
#include "InstanceScript.h"
#include "Map.h"
#include "MotionMaster.h"
#include "MoveSpline.h"
#include "MoveSplineInit.h"
#include "Player.h"
#include "ScenarioMgr.h"
#include "ScriptMgr.h"
#include "ScriptedCreature.h"
#include "SpellMgr.h"
#include "SpellScript.h"
#include "TaskScheduler.h"
#include "TemporarySummon.h"
#include <algorithm>
#include <array>

enum BrokenShoreFormationData
{
    SCENARIO_SECOND_BATTLE_OF_THE_BROKEN_SHORE  = 933,

    WORLD_SAFE_LOC_FORMATION_GRAVEYARD          = 5224,

    SCENARIO_STEP_ANOTHER_BATTLE                = 1870,
    SCENARIO_STEP_A_DESPERATE_CHARGE            = 1871,
    SCENARIO_STEP_THE_VALKYR                    = 2225,
    SCENARIO_STEP_REINFORCING_THE_WARBAND       = 1872,
    SCENARIO_STEP_JUST_A_PIT_LORD               = 1873,

    GAME_EVENT_MET_THE_VRYKUL                   = 46877,
    GAME_EVENT_LEGION_FORCES_FOUGHT             = 46878,
    GAME_EVENT_LEGION_FORCES_ELIMINATED         = 47474,
    GAME_EVENT_DANICA_APPROACHED                = 49203,
    GAME_EVENT_RITUAL_WATCHED                   = 49262,
    GAME_EVENT_BEZZEREDES_DEFEATED              = 46880,
    GAME_EVENT_MALGALOR_DEFEATED                = 46881,

    NPC_FINNA_BJORNSDOTTIR                      = 97166,
    NPC_RAGNVALD_DRAKEBORN                      = 97167,
    NPC_HAARDGRIM                               = 102964,
    NPC_ALRIK_THE_SLAYER                        = 102965,
    NPC_SPIRIT_OF_ALRIK                         = 103687,
    NPC_SPIRIT_OF_HAARDGRIM                     = 103688,
    NPC_DANICA_THE_RECLAIMER                    = 103608,
    NPC_DANICA_THE_RECLAIMER_RESCUE             = 93818,
    NPC_MALGALOR                                = 92608,
    NPC_KILL_CREDIT_WON_SCENARIO                = 103661,

    // `creature`.`guid`
    SPAWN_RAGNVALD                              = 12206010,
    SPAWN_FINNA                                 = 12206011,
    SPAWN_HAARDGRIM                             = 12206012,
    SPAWN_ALRIK                                 = 12206013,
    SPAWN_WARBAND_LAST                          = 12206020,
    SPAWN_DAKUUR                                = 12206021,
    SPAWN_FIRST_WAVE_LAST                       = 12206051,
    SPAWN_BEZZEREDES                            = 12206052,
    SPAWN_SECOND_WAVE_LAST                      = 12206056,
    SPAWN_MALGALOR                              = 12206057,

    DISPLAY_ELITE_GRYPHON                       = 46929,
    DISPLAY_MAKKA                               = 46930,

    SPELL_ASCENSION                             = 205287,
    SPELL_MALGALOR_ARRIVES                      = 197593,
    SPELL_WARRIOR_FAKE_DEATH_AND_SUMMON         = 191979,
    SPELL_RESURRECTION                          = 185714,
    SPELL_FEL_RUPTURE                           = 186382,
    SPELL_CLEAVE_MALGALOR                       = 207942,
    SPELL_TREMBLING_STOMP                       = 197816,
    SPELL_FEL_FIRESTORM                         = 197818,
    SPELL_DEATH_BREATH                          = 196814,
    SPELL_MOARG_SMASH                           = 196808,
    SPELL_FEL_SPIKES                            = 199094,
    SPELL_FEL_FIREBALL                          = 35913,
    SPELL_FEL_STRIKE                            = 204092,
    SPELL_PLAGUE_SPIT                           = 197785,
    SPELL_WHIRLWIND                             = 13736,
    SPELL_MORTAL_STRIKE                         = 15708,
    SPELL_THUNDERCLAP                           = 15588,
    SPELL_CLEAVE                                = 16044,

    CONVERSATION_ANOTHER_BATTLE_AWAITS          = 770,
    CONVERSATION_MY_FORCES_ARE_LEGION           = 771,
    CONVERSATION_DIE_LIKE_THE_INSECT            = 789, // Ragnvald's last words
    CONVERSATION_ENOUGH_OF_THIS                 = 790,
    CONVERSATION_I_WILL_TAKE_YOU_WITH_ME        = 791,
    CONVERSATION_A_VALOROUS_SACRIFICE           = 826,
    CONVERSATION_STAND_WITH_US                  = 1414,
    CONVERSATION_A_FEW_SCRATCHES                = 1500009, // our own id; its lines are the client's

    SAY_RAGNVALD_MAD_BUT_RARELY_WRONG           = 0,
    SAY_RAGNVALD_ALRIK                          = 1,
    SAY_RAGNVALD_WATCH_OVER_ME                  = 2,
    SAY_RAGNVALD_A_BRUTE                        = 3,
    SAY_FINNA_SO_SHORT                          = 0,
    SAY_FINNA_HAARDGRIM                         = 1,
    SAY_FINNA_A_VALKYR                          = 2,
    SAY_DANICA_JUDGED_WORTHY                    = 0,

    DATA_BROTHER_FALLS                          = 1,
    DATA_MALGALOR_SPEAKS                        = 2,
    DATA_MALGALOR_RUPTURES                      = 3,

    EVENT_FLY_IN                                = 1,
    EVENT_LANDED,
    EVENT_RARELY_WRONG,
    EVENT_WARBAND_CHARGES,
    EVENT_KEEP_FIGHTING,
    EVENT_DANICA_ARRIVES,
    EVENT_WATCH_OVER_ME,
    EVENT_SPIRITS_RISE,
    EVENT_DANICA_LEAVES,
    EVENT_MALGALOR_SCENE,
    EVENT_MALGALOR_ADVANCES,
    EVENT_MALGALOR_ATTACKS,
    EVENT_RAGNVALD_FALLS,
    EVENT_BATTLE_ENDS,
    EVENT_A_VALOROUS_SACRIFICE,
    EVENT_DANICA_REVIVES,
    EVENT_LEAVE
};

// The client's taxi path 5688, then down to its safe location 5218 "Warrior Formation - Hippogryph"
static std::array<G3D::Vector3, 6> const GryphonRide =
{ {
    { -1829.10f, -1308.69f, 65.49f },
    { -1836.04f, -1294.87f, 58.66f },
    { -1850.49f, -1268.49f, 48.52f },
    { -1866.95f, -1238.79f, 36.19f },
    { -1884.16f, -1206.19f, 23.28f },
    { -1903.63f, -1210.45f, 0.82f }
} };
// Away from Krasus' Landing: the start of the client's taxi path 5597
static std::array<G3D::Vector3, 4> const KrasusLandingRide =
{ {
    { -819.0f, 4260.0f, 746.2f },
    { -830.3f, 4240.0f, 755.0f },
    { -822.1f, 4138.6f, 762.2f },
    { -621.8f, 4207.8f, 607.3f }
} };
static constexpr float GryphonRideSpeed = 20.0f;
static constexpr Milliseconds GryphonRideDelay = 2500ms;
static constexpr Milliseconds GryphonRideDuration = 8s;
static constexpr float KrasusLandingRideSpeed = 35.0f;
static constexpr Milliseconds KrasusLandingRideDuration = 9s;

Position const KrasusLandingPosition = { -825.0f, 4262.0f, 746.3f, 5.95f };
Position const LandingPosition = { -1903.63f, -1210.45f, 0.82f, 3.078f };
Position const ChargePosition = { -1988.32f, -1231.07f, 5.14f };
Position const GatheringPosition = { -1965.64f, -1246.74f, 3.18f };
Position const DanicaArrivalPosition = { -1980.04f, -1251.96f, 35.0f, 0.35f };
Position const DanicaRitualPosition = { -1980.04f, -1251.96f, 6.0f, 0.35f };
Position const MalgalorBattlePosition = { -2092.75f, -1180.69f, 30.47f };
Position const SkyholdPosition = { 1028.47f, 7225.17f, 100.18f, 0.033f };
static constexpr uint32 MAP_SKYHOLD = 1479;
static constexpr float MeetingRange = 15.0f;
static constexpr float DanicaRange = 25.0f;
static constexpr float AscensionHeight = 35.0f;
static constexpr float MalgalorAdvanceSpeed = 6.0f;
static constexpr Milliseconds KeepFightingInterval = 5s;
// The scene in which Malgalor comes lasts 11 seconds
static constexpr Milliseconds MalgalorSceneDuration = 12s;

static std::vector<ObjectGuid::LowType> SpawnRange(ObjectGuid::LowType first, ObjectGuid::LowType last)
{
    std::vector<ObjectGuid::LowType> spawns;
    for (ObjectGuid::LowType spawnId = first; spawnId <= last; ++spawnId)
        spawns.push_back(spawnId);
    return spawns;
}

BrokenShoreFormation::BrokenShoreFormation(InstanceMap* map, InstanceScript* script) : _instance(map), _script(script)
{
    _script->SetEntranceLocation(WORLD_SAFE_LOC_FORMATION_GRAVEYARD);
    if (InstanceScenario* scenario = sScenarioMgr->CreateInstanceScenario(_instance, SCENARIO_SECOND_BATTLE_OF_THE_BROKEN_SHORE))
        _instance->SetInstanceScenario(scenario);
    PrepareSpawns();
}

bool BrokenShoreFormation::IsFor(Player const* player)
{
    return player->GetClass() == CLASS_WARRIOR;
}

uint32 BrokenShoreFormation::GetStepId() const
{
    InstanceScenario const* scenario = _instance->GetInstanceScenario();
    return scenario && !scenario->IsComplete() && scenario->GetStep() ? scenario->GetStep()->ID : 0;
}

// The core only passes a game event on to the scenario when a player is its source, and never for a player in GM mode
Player* BrokenShoreFormation::FindScenarioPlayer() const
{
    Player* gameMaster = nullptr;
    for (MapReference const& ref : _instance->GetPlayers())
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

void BrokenShoreFormation::SendScenarioEvent(uint32 gameEventId) const
{
    if (Player* player = FindScenarioPlayer())
        GameEvents::Trigger(gameEventId, player, nullptr);
}

void BrokenShoreFormation::Speak(uint32 conversationId) const
{
    if (Player* player = FindScenarioPlayer())
        Conversation::CreateConversation(conversationId, player, *player, player->GetGUID());
}

Creature* BrokenShoreFormation::GetSpawn(ObjectGuid::LowType spawnId) const
{
    auto itr = _instance->GetCreatureBySpawnIdStore().find(spawnId);
    return itr != _instance->GetCreatureBySpawnIdStore().end() ? itr->second : nullptr;
}

void BrokenShoreFormation::TalkFrom(ObjectGuid::LowType spawnId, uint8 line) const
{
    if (Creature* creature = GetSpawn(spawnId))
        if (creature->IsAlive() && creature->IsAIEnabled())
            creature->AI()->Talk(line, FindScenarioPlayer());
}

// The battlefield is longer than a player sees
void BrokenShoreFormation::PrepareSpawns()
{
    _instance->LoadGrid(LandingPosition.GetPositionX(), LandingPosition.GetPositionY());
    _instance->LoadGrid(MalgalorBattlePosition.GetPositionX() - 100.0f, MalgalorBattlePosition.GetPositionY());
    for (ObjectGuid::LowType spawnId : SpawnRange(SPAWN_RAGNVALD, SPAWN_MALGALOR))
    {
        Creature* creature = GetSpawn(spawnId);
        if (!creature)
            continue;

        creature->setActive(true);
        if (spawnId >= SPAWN_DAKUUR)
            creature->SetImmuneToAll(true);
    }
}

void BrokenShoreFormation::OnPlayerEnter(Player* player)
{
    // A player coming back into the running instance does not fly in twice
    if (!_arrived)
    {
        player->SetDisableGravity(true);
        _events.RescheduleEvent(EVENT_FLY_IN, GryphonRideDelay);
    }
    else if (_ended)
        _events.RescheduleEvent(EVENT_LEAVE, 5s);
    else if (GetStepId() == SCENARIO_STEP_ANOTHER_BATTLE)
        Land(player);
}

void BrokenShoreFormation::OnPlayerLeave(Player* player)
{
    player->SetDisableGravity(false);
}

// Asked again and again rather than at the death, which no player may be there to get the credit for
void BrokenShoreFormation::CheckDemons()
{
    if (_released.empty() || !FindScenarioPlayer())
        return;

    auto isDead = [this](ObjectGuid::LowType spawnId)
    {
        Creature* demon = GetSpawn(spawnId);
        return !demon || !demon->IsAlive();
    };

    if (_step == SCENARIO_STEP_A_DESPERATE_CHARGE && isDead(SPAWN_DAKUUR))
    {
        _released.clear();
        SendScenarioEvent(GAME_EVENT_LEGION_FORCES_FOUGHT);
        SendScenarioEvent(GAME_EVENT_LEGION_FORCES_ELIMINATED);
    }
    else if (_step == SCENARIO_STEP_REINFORCING_THE_WARBAND && std::all_of(_released.begin(), _released.end(), isDead))
    {
        _released.clear();
        SendScenarioEvent(GAME_EVENT_BEZZEREDES_DEFEATED);
    }
}

void BrokenShoreFormation::SetData(uint32 type, uint32 data)
{
    switch (type)
    {
        case DATA_BROTHER_FALLS:
            if (data == NPC_ALRIK_THE_SLAYER)
                TalkFrom(SPAWN_RAGNVALD, SAY_RAGNVALD_ALRIK);
            else
                TalkFrom(SPAWN_FINNA, SAY_FINNA_HAARDGRIM);
            if (Creature* brother = GetSpawn(data == NPC_ALRIK_THE_SLAYER ? SPAWN_ALRIK : SPAWN_HAARDGRIM))
                if (brother->IsAlive())
                    brother->KillSelf();
            break;
        case DATA_MALGALOR_SPEAKS:
            Speak(data);
            if (data == CONVERSATION_DIE_LIKE_THE_INSECT)
                _events.ScheduleEvent(EVENT_RAGNVALD_FALLS, 8s);
            break;
        case DATA_MALGALOR_RUPTURES:
            Speak(CONVERSATION_I_WILL_TAKE_YOU_WITH_ME);
            _events.ScheduleEvent(EVENT_BATTLE_ENDS, 5500ms);
            break;
        default:
            break;
    }
}

void BrokenShoreFormation::Update(uint32 diff)
{
    if (uint32 step = GetStepId(); step != _step)
    {
        _step = step;
        StepStarted(step);
    }

    CheckPlayerPosition();
    CheckDemons();

    _events.Update(diff);
    while (uint32 eventId = _events.ExecuteEvent())
        HandleEvent(eventId);
}

void BrokenShoreFormation::StepStarted(uint32 step)
{
    switch (step)
    {
        case SCENARIO_STEP_A_DESPERATE_CHARGE:
            TalkFrom(SPAWN_FINNA, SAY_FINNA_SO_SHORT);
            _events.ScheduleEvent(EVENT_RARELY_WRONG, 4s);
            _events.ScheduleEvent(EVENT_WARBAND_CHARGES, 2s);
            break;
        case SCENARIO_STEP_THE_VALKYR:
            _events.CancelEvent(EVENT_KEEP_FIGHTING);
            // Whoever the fight did not reach: the ritual is for both brothers
            for (ObjectGuid::LowType spawnId : { SPAWN_HAARDGRIM, SPAWN_ALRIK })
                if (Creature* brother = GetSpawn(spawnId))
                    if (brother->IsAlive())
                        brother->KillSelf();
            for (ObjectGuid::LowType spawnId : SpawnRange(SPAWN_DAKUUR, SPAWN_FIRST_WAVE_LAST))
                if (Creature* demon = GetSpawn(spawnId))
                    if (demon->IsAlive())
                        demon->KillSelf();
            _events.ScheduleEvent(EVENT_DANICA_ARRIVES, 3s);
            break;
        case SCENARIO_STEP_REINFORCING_THE_WARBAND:
            TalkFrom(SPAWN_RAGNVALD, SAY_RAGNVALD_A_BRUTE);
            Release(SpawnRange(SPAWN_BEZZEREDES, SPAWN_SECOND_WAVE_LAST));
            break;
        case SCENARIO_STEP_JUST_A_PIT_LORD:
            _events.CancelEvent(EVENT_KEEP_FIGHTING);
            Speak(CONVERSATION_MY_FORCES_ARE_LEGION);
            _events.ScheduleEvent(EVENT_MALGALOR_SCENE, 8s);
            break;
        default:
            break;
    }
}

void BrokenShoreFormation::CheckPlayerPosition()
{
    Player* player = FindScenarioPlayer();
    if (!player || !player->IsAlive())
        return;

    if (_step == SCENARIO_STEP_ANOTHER_BATTLE && !_met && _arrived && !player->IsMounted())
    {
        Creature* ragnvald = GetSpawn(SPAWN_RAGNVALD);
        if (ragnvald && player->IsWithinDistInMap(ragnvald, MeetingRange))
        {
            _met = true;
            SendScenarioEvent(GAME_EVENT_MET_THE_VRYKUL);
            // No credit (a GM): it can be tried again
            _met = GetStepId() != SCENARIO_STEP_ANOTHER_BATTLE;
        }
    }
    else if (_step == SCENARIO_STEP_THE_VALKYR && !_welcomed)
    {
        Creature* danica = _instance->GetCreature(_danicaGuid);
        if (danica && danica->movespline->Finalized() && player->IsWithinDistInMap(danica, DanicaRange))
        {
            _welcomed = true;
            SendScenarioEvent(GAME_EVENT_DANICA_APPROACHED);
            danica->AI()->Talk(SAY_DANICA_JUDGED_WORTHY, player);
            danica->CastSpell(danica, SPELL_ASCENSION);
            _events.ScheduleEvent(EVENT_SPIRITS_RISE, 5s);
            _events.ScheduleEvent(EVENT_WATCH_OVER_ME, 7s);
            _events.ScheduleEvent(EVENT_DANICA_LEAVES, 10s);
        }
    }
}

void BrokenShoreFormation::FlyIn(Player* player)
{
    _arrived = true;
    player->Mount(player->GetTeam() == ALLIANCE ? DISPLAY_ELITE_GRYPHON : DISPLAY_MAKKA);
    player->GetMotionMaster()->LaunchMoveSpline([](Movement::MoveSplineInit& init)
    {
        Movement::PointsArray path(GryphonRide.begin(), GryphonRide.end());
        init.MovebyPath(path);
        init.SetFly();
        init.SetVelocity(GryphonRideSpeed);
    }, 0, MOTION_PRIORITY_NORMAL, POINT_MOTION_TYPE);
    _events.ScheduleEvent(EVENT_LANDED, GryphonRideDuration);
}

void BrokenShoreFormation::Land(Player* player) const
{
    player->Dismount();
    player->SetDisableGravity(false);
    player->SetFallInformation(0, LandingPosition.GetPositionZ());
    if (!player->IsInDist(LandingPosition, 5.0f))
        player->NearTeleportTo(LandingPosition);
    Speak(CONVERSATION_ANOTHER_BATTLE_AWAITS);
}

void BrokenShoreFormation::Charge()
{
    Player* player = FindScenarioPlayer();
    for (ObjectGuid::LowType spawnId : SpawnRange(SPAWN_RAGNVALD, SPAWN_WARBAND_LAST))
    {
        Creature* vrykul = GetSpawn(spawnId);
        if (!vrykul)
            continue;

        if (player)
            vrykul->SetFaction(player->GetFaction());
        vrykul->SetHomePosition(ChargePosition.GetPositionX() + frand(-6.0f, 6.0f), ChargePosition.GetPositionY() + frand(-7.0f, 7.0f), ChargePosition.GetPositionZ(), 0.0f);
    }

    Release(SpawnRange(SPAWN_DAKUUR, SPAWN_FIRST_WAVE_LAST));
}

void BrokenShoreFormation::Release(std::vector<ObjectGuid::LowType> const& demons)
{
    _released.clear();
    for (ObjectGuid::LowType spawnId : demons)
    {
        Creature* demon = GetSpawn(spawnId);
        if (!demon || !demon->IsAlive())
            continue;

        demon->SetImmuneToAll(false);
        _released.insert(spawnId);
    }
    _events.RescheduleEvent(EVENT_KEEP_FIGHTING, 1ms);
}

// So that nobody stands idle while the other side still lives
void BrokenShoreFormation::KeepFighting() const
{
    std::vector<Creature*> warband;
    std::vector<Creature*> demons;
    for (ObjectGuid::LowType spawnId : SpawnRange(SPAWN_RAGNVALD, SPAWN_WARBAND_LAST))
        if (Creature* vrykul = GetSpawn(spawnId))
            if (vrykul->IsAlive())
                warband.push_back(vrykul);
    for (ObjectGuid::LowType spawnId : _released)
        if (Creature* demon = GetSpawn(spawnId))
            if (demon->IsAlive())
                demons.push_back(demon);

    auto engage = [](std::vector<Creature*> const& attackers, std::vector<Creature*> const& targets)
    {
        for (Creature* attacker : attackers)
        {
            if (attacker->GetVictim() || targets.empty())
                continue;

            Creature* nearest = *std::min_element(targets.begin(), targets.end(), [attacker](Creature const* left, Creature const* right)
            {
                return attacker->GetExactDistSq(left) < attacker->GetExactDistSq(right);
            });
            attacker->AI()->AttackStart(nearest);
        }
    };
    engage(warband, demons);
    engage(demons, warband);
}

void BrokenShoreFormation::GatherAround() const
{
    for (ObjectGuid::LowType spawnId : SpawnRange(SPAWN_RAGNVALD, SPAWN_WARBAND_LAST))
        if (Creature* vrykul = GetSpawn(spawnId))
            if (vrykul->IsAlive())
                vrykul->GetMotionMaster()->MovePoint(0, GatheringPosition.GetPositionX() + frand(-6.0f, 6.0f), GatheringPosition.GetPositionY() + frand(-6.0f, 6.0f), GatheringPosition.GetPositionZ());
}

void BrokenShoreFormation::RaiseTheFallen()
{
    for (auto [spawnId, spiritEntry] : { std::pair(SPAWN_ALRIK, NPC_SPIRIT_OF_ALRIK), std::pair(SPAWN_HAARDGRIM, NPC_SPIRIT_OF_HAARDGRIM) })
    {
        Creature* brother = GetSpawn(spawnId);
        if (!brother)
            continue;

        if (TempSummon* spirit = _instance->SummonCreature(spiritEntry, *brother))
        {
            spirit->SetDisableGravity(true);
            spirit->GetMotionMaster()->MovePoint(0, spirit->GetPositionX(), spirit->GetPositionY(), spirit->GetPositionZ() + AscensionHeight, false);
            spirit->DespawnOrUnsummon(8s);
        }
    }
}

// Danica comes for those who really died as well
void BrokenShoreFormation::Revive(Player* player)
{
    if (player->IsAlive())
        return;

    player->ResurrectPlayer(1.0f);
    player->SpawnCorpseBones();
}

void BrokenShoreFormation::EndBattle()
{
    _ended = true;
    for (ObjectGuid::LowType spawnId : SpawnRange(SPAWN_RAGNVALD, SPAWN_WARBAND_LAST))
        if (Creature* vrykul = GetSpawn(spawnId))
            if (vrykul->IsAlive())
                vrykul->KillSelf();
    if (Creature* malgalor = GetSpawn(SPAWN_MALGALOR))
        if (malgalor->IsAlive())
            malgalor->KillSelf();

    for (MapReference const& ref : _instance->GetPlayers())
    {
        Player* player = ref.GetSource();
        Revive(player);
        player->CombatStop(true);
    }

    if (Player* player = FindScenarioPlayer())
        player->CastSpell(player, SPELL_WARRIOR_FAKE_DEATH_AND_SUMMON, true);
    SendScenarioEvent(GAME_EVENT_MALGALOR_DEFEATED);

    _events.ScheduleEvent(EVENT_A_VALOROUS_SACRIFICE, 4s);
    _events.ScheduleEvent(EVENT_DANICA_REVIVES, 8s);
    _events.ScheduleEvent(EVENT_LEAVE, 12s);
}

void BrokenShoreFormation::LeaveForSkyhold()
{
    std::vector<Player*> players;
    for (MapReference const& ref : _instance->GetPlayers())
        players.push_back(ref.GetSource());

    for (Player* player : players)
    {
        Revive(player);
        player->KilledMonsterCredit(NPC_KILL_CREDIT_WON_SCENARIO);
        player->TeleportTo(WorldLocation(MAP_SKYHOLD, SkyholdPosition));
    }
}

void BrokenShoreFormation::HandleEvent(uint32 eventId)
{
    Player* player = FindScenarioPlayer();
    // What these bring the scenario needs a player: they wait for one who comes back
    if (!player && (eventId == EVENT_DANICA_LEAVES || eventId == EVENT_BATTLE_ENDS))
    {
        _events.ScheduleEvent(eventId, 2s);
        return;
    }

    switch (eventId)
    {
        case EVENT_FLY_IN:
            if (player && !_arrived)
                FlyIn(player);
            break;
        case EVENT_LANDED:
            if (player)
                Land(player);
            break;
        case EVENT_RARELY_WRONG:
            TalkFrom(SPAWN_RAGNVALD, SAY_RAGNVALD_MAD_BUT_RARELY_WRONG);
            break;
        case EVENT_WARBAND_CHARGES:
            Charge();
            break;
        case EVENT_KEEP_FIGHTING:
            KeepFighting();
            _events.ScheduleEvent(EVENT_KEEP_FIGHTING, KeepFightingInterval);
            break;
        case EVENT_DANICA_ARRIVES:
            TalkFrom(SPAWN_FINNA, SAY_FINNA_A_VALKYR);
            GatherAround();
            if (TempSummon* danica = _instance->SummonCreature(NPC_DANICA_THE_RECLAIMER, DanicaArrivalPosition))
            {
                _danicaGuid = danica->GetGUID();
                danica->setActive(true);
                danica->SetDisableGravity(true);
                danica->GetMotionMaster()->MovePoint(0, DanicaRitualPosition, false);
            }
            break;
        case EVENT_WATCH_OVER_ME:
            TalkFrom(SPAWN_RAGNVALD, SAY_RAGNVALD_WATCH_OVER_ME);
            break;
        case EVENT_SPIRITS_RISE:
            RaiseTheFallen();
            break;
        case EVENT_DANICA_LEAVES:
            if (Creature* danica = _instance->GetCreature(_danicaGuid))
            {
                danica->GetMotionMaster()->MovePoint(0, danica->GetPositionX(), danica->GetPositionY(), danica->GetPositionZ() + AscensionHeight, false);
                danica->DespawnOrUnsummon(6s);
            }
            SendScenarioEvent(GAME_EVENT_RITUAL_WATCHED);
            break;
        case EVENT_MALGALOR_SCENE:
            if (player && player->IsAlive())
                player->CastSpell(player, SPELL_MALGALOR_ARRIVES, true);
            _events.ScheduleEvent(EVENT_MALGALOR_ADVANCES, MalgalorSceneDuration);
            break;
        case EVENT_MALGALOR_ADVANCES:
            Speak(CONVERSATION_STAND_WITH_US);
            if (Creature* malgalor = GetSpawn(SPAWN_MALGALOR))
            {
                malgalor->SetHomePosition(MalgalorBattlePosition);
                malgalor->GetMotionMaster()->MovePoint(0, MalgalorBattlePosition, true, {}, MalgalorAdvanceSpeed);
            }
            _events.ScheduleEvent(EVENT_MALGALOR_ATTACKS, 25s);
            break;
        case EVENT_MALGALOR_ATTACKS:
            Release({ SPAWN_MALGALOR });
            break;
        case EVENT_RAGNVALD_FALLS:
            if (Creature* ragnvald = GetSpawn(SPAWN_RAGNVALD))
                if (ragnvald->IsAlive())
                    ragnvald->KillSelf();
            break;
        case EVENT_BATTLE_ENDS:
            EndBattle();
            break;
        case EVENT_A_VALOROUS_SACRIFICE:
            Speak(CONVERSATION_A_VALOROUS_SACRIFICE);
            break;
        case EVENT_DANICA_REVIVES:
            if (player)
                if (Creature* danica = player->FindNearestCreature(NPC_DANICA_THE_RECLAIMER_RESCUE, 50.0f))
                    danica->CastSpell(player, SPELL_RESURRECTION);
            break;
        case EVENT_LEAVE:
            LeaveForSkyhold();
            break;
        default:
            break;
    }
}

// 197879 - Fly to Broken Shore
// Its effect takes the player into a dungeon of the dungeon finder, which the core does not do. The place is the one the spell has in `spell_target_position`.
class spell_broken_shore_formation_fly_in : public SpellScript
{
    void HandleTeleport(SpellEffIndex effIndex)
    {
        Player* player = GetHitPlayer();
        // Already on the way
        if (!player || !player->movespline->Finalized())
            return;

        SpellTargetPosition const* destination = sSpellMgr->GetSpellTargetPosition(GetSpellInfo()->Id, effIndex);
        if (!destination)
            return;

        player->RemoveAurasByType(SPELL_AURA_MOUNTED);
        player->Mount(player->GetTeam() == ALLIANCE ? DISPLAY_ELITE_GRYPHON : DISPLAY_MAKKA);
        player->GetMotionMaster()->LaunchMoveSpline([](Movement::MoveSplineInit& init)
        {
            Movement::PointsArray path(KrasusLandingRide.begin(), KrasusLandingRide.end());
            init.MovebyPath(path);
            init.SetFly();
            init.SetVelocity(KrasusLandingRideSpeed);
        }, 0, MOTION_PRIORITY_NORMAL, POINT_MOTION_TYPE);
        player->m_Events.AddEventAtOffset([player, destination = WorldLocation(*destination), mapId = player->GetMapId()]()
        {
            // Summoned or ported away in the meantime
            if (player->GetMapId() != mapId || player->IsBeingTeleported() || !player->IsAlive())
                return;

            player->Dismount();
            // Refused, as after too many instances in an hour: not left in the air
            if (!player->TeleportTo(destination))
            {
                player->SetFallInformation(0, KrasusLandingPosition.GetPositionZ());
                player->NearTeleportTo(KrasusLandingPosition);
            }
        }, KrasusLandingRideDuration);
    }

    void Register() override
    {
        OnEffectHitTarget += SpellEffectFn(spell_broken_shore_formation_fly_in::HandleTeleport, EFFECT_1, SPELL_EFFECT_TELEPORT_TO_LFG_DUNGEON);
    }
};

// The vrykul and the demons wear each other down but leave the kills to the player: who falls, and when, is the scenario's to say
struct npc_broken_shore_formation_fighter : public ScriptedAI
{
    npc_broken_shore_formation_fighter(Creature* creature) : ScriptedAI(creature) { }

    void Reset() override
    {
        _scheduler.CancelAll();
    }

    void DamageTaken(Unit* attacker, uint32& damage, DamageEffectType /*damageType*/, SpellInfo const* /*spellInfo*/) override
    {
        if (attacker && attacker != me && !attacker->GetCharmerOrOwnerPlayerOrPlayerItself() && me->HealthBelowPctDamaged(MinHealthPct, damage))
            damage = 0;
    }

    void UpdateAI(uint32 diff) override
    {
        if (!UpdateVictim())
            return;

        _scheduler.Update(diff);
    }

protected:
    void Repeat(uint32 spellId, Milliseconds first, Milliseconds interval)
    {
        _scheduler.Schedule(first, [this, spellId, interval](TaskContext context)
        {
            DoCastVictim(spellId);
            context.Repeat(interval);
        });
    }

    static constexpr int32 MinHealthPct = 40;

    TaskScheduler _scheduler;
};

// 97166 - Finna Bjornsdottir, 97167 - Ragnvald Drakeborn
struct npc_broken_shore_formation_champion : public npc_broken_shore_formation_fighter
{
    npc_broken_shore_formation_champion(Creature* creature) : npc_broken_shore_formation_fighter(creature) { }

    void JustEngagedWith(Unit* /*who*/) override
    {
        Repeat(SPELL_WHIRLWIND, 12s, 12s);
        Repeat(SPELL_MORTAL_STRIKE, 6s, 6s);
        Repeat(SPELL_THUNDERCLAP, 15s, 15s);
        Repeat(SPELL_CLEAVE, 9s, 9s);
    }
};

// 97175 - Felguard Invader
struct npc_broken_shore_formation_felguard : public npc_broken_shore_formation_fighter
{
    npc_broken_shore_formation_felguard(Creature* creature) : npc_broken_shore_formation_fighter(creature) { }

    void JustEngagedWith(Unit* /*who*/) override
    {
        Repeat(SPELL_FEL_STRIKE, 7s, 8s);
    }
};

// 97176 - Eredar Enslaver
struct npc_broken_shore_formation_eredar : public npc_broken_shore_formation_fighter
{
    npc_broken_shore_formation_eredar(Creature* creature) : npc_broken_shore_formation_fighter(creature) { }

    void JustEngagedWith(Unit* /*who*/) override
    {
        Repeat(SPELL_FEL_FIREBALL, 4s, 5s);
    }
};

// 97177 - Impling Pursuer
struct npc_broken_shore_formation_impling : public npc_broken_shore_formation_fighter
{
    npc_broken_shore_formation_impling(Creature* creature) : npc_broken_shore_formation_fighter(creature) { }

    void JustEngagedWith(Unit* /*who*/) override
    {
        Repeat(SPELL_PLAGUE_SPIT, 2s, 3s);
    }
};

// 102970 - Fel Lord Dakuur
struct npc_fel_lord_dakuur : public npc_broken_shore_formation_fighter
{
    npc_fel_lord_dakuur(Creature* creature) : npc_broken_shore_formation_fighter(creature) { }

    void JustEngagedWith(Unit* /*who*/) override
    {
        Repeat(SPELL_FEL_SPIKES, 27s, 52s);
    }

    void DamageTaken(Unit* attacker, uint32& damage, DamageEffectType damageType, SpellInfo const* spellInfo) override
    {
        npc_broken_shore_formation_fighter::DamageTaken(attacker, damage, damageType, spellInfo);
        for (auto const& [pct, brother] : Brothers)
        {
            if (!me->HealthBelowPctDamaged(pct, damage) || !_fallen.insert(brother).second)
                continue;

            if (InstanceScript* instance = me->GetInstanceScript())
                instance->SetData(DATA_BROTHER_FALLS, brother);
        }
    }

private:
    static constexpr std::array<std::pair<int32, uint32>, 2> Brothers = { { { 60, NPC_ALRIK_THE_SLAYER }, { 30, NPC_HAARDGRIM } } };

    std::unordered_set<uint32> _fallen;
};

// 98257 - Bezzeredes
struct npc_bezzeredes : public npc_broken_shore_formation_fighter
{
    npc_bezzeredes(Creature* creature) : npc_broken_shore_formation_fighter(creature) { }

    void JustEngagedWith(Unit* /*who*/) override
    {
        Repeat(SPELL_DEATH_BREATH, 16s, 16s);
        Repeat(SPELL_MOARG_SMASH, 23s, 23s);
    }
};

// 92608 - Malgalor
struct boss_malgalor : public npc_broken_shore_formation_fighter
{
    boss_malgalor(Creature* creature) : npc_broken_shore_formation_fighter(creature) { }

    void JustEngagedWith(Unit* /*who*/) override
    {
        Repeat(SPELL_CLEAVE_MALGALOR, 11s, 11s);
        Repeat(SPELL_TREMBLING_STOMP, 17s, 17s);
        Repeat(SPELL_FEL_FIRESTORM, 21s, 21s);
    }

    void DamageTaken(Unit* attacker, uint32& damage, DamageEffectType damageType, SpellInfo const* spellInfo) override
    {
        if (attacker == me)
            return;

        npc_broken_shore_formation_fighter::DamageTaken(attacker, damage, damageType, spellInfo);
        InstanceScript* instance = me->GetInstanceScript();
        if (_rupturing || !instance)
        {
            damage = 0;
            return;
        }

        if (me->HealthBelowPctDamaged(RuptureHealthPct, damage))
        {
            _rupturing = true;
            damage = 0;
            _scheduler.CancelAll();
            me->InterruptNonMeleeSpells(true);
            DoCastSelf(SPELL_FEL_RUPTURE);
            instance->SetData(DATA_MALGALOR_RUPTURES, 0);
        }
        else if (_line < Lines.size() && me->HealthBelowPctDamaged(Lines[_line].first, damage))
            instance->SetData(DATA_MALGALOR_SPEAKS, Lines[_line++].second);
    }

private:
    static constexpr int32 RuptureHealthPct = 20;
    static constexpr std::array<std::pair<int32, uint32>, 3> Lines =
    { {
        { 85, CONVERSATION_A_FEW_SCRATCHES },
        { 65, CONVERSATION_DIE_LIKE_THE_INSECT },
        { 40, CONVERSATION_ENOUGH_OF_THIS }
    } };

    size_t _line = 0;
    bool _rupturing = false;
};

void AddSC_broken_shore_formation()
{
    RegisterSpellScript(spell_broken_shore_formation_fly_in);
    RegisterCreatureAI(npc_broken_shore_formation_fighter);
    RegisterCreatureAI(npc_broken_shore_formation_champion);
    RegisterCreatureAI(npc_broken_shore_formation_felguard);
    RegisterCreatureAI(npc_broken_shore_formation_eredar);
    RegisterCreatureAI(npc_broken_shore_formation_impling);
    RegisterCreatureAI(npc_fel_lord_dakuur);
    RegisterCreatureAI(npc_bezzeredes);
    RegisterCreatureAI(boss_malgalor);
}
