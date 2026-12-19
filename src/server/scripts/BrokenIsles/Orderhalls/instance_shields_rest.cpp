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
 * Map 1495, Shield's Rest: the warrior's Legacy of the Icebreaker (39191), scenario 909.
 *
 * The places Hruthnir stops at, his and Pillik's spells and timers follow LegionCore 7.3.5 (github.com/dufernst/LegionCore-7.3.5,
 * commit 9222216e, src/server/scripts/Scenario/Artifacts/Warrior/EarthWarder/EarthWarder.cpp and its world database, GPL 2.0).
 * 2026-12-15: written anew as an instance script that sends the scenario's steps itself, with the client's lines in the order of
 * their sound kits. The hunter (1068) and the paladin (1082) share the map; only the warrior's scenario is built.
 * Magnar's waves (their order, counts and the places his guards stand) and what ends each step from the wind door on
 * follow LegionCore's EarthWarder.cpp and its Paladin/ShieldsRest/instance_shields_rest.cpp; the trash spells its SmartAI rows.
 * 2026-12-15: the waves run from a scheduler instead of the boss's combat; the order of Hruthnir's lines from the wind door on and
 * the step the player throws at the storms follow a Wowhead recording of the quest (youtube.com/watch?v=bGNlPybSORo).
 * 2026-12-19: the scenario and the spawns are picked by the class of the first player in (LegionCore's scenario_data), so the
 * Beast Mastery hunter's 1068 (shields_rest_hunter.cpp) shares the map.
 */

#include "Conversation.h"
#include "Creature.h"
#include "GameEventSender.h"
#include "GameObject.h"
#include "GameObjectAI.h"
#include "InstanceScenario.h"
#include "InstanceScript.h"
#include "Item.h"
#include "Map.h"
#include "MotionMaster.h"
#include "ObjectAccessor.h"
#include "Player.h"
#include "SceneMgr.h"
#include "ScenarioMgr.h"
#include "ScriptMgr.h"
#include "ScriptedCreature.h"
#include "ScriptedGossip.h"
#include "SpellScript.h"
#include "TaskScheduler.h"
#include "TemporarySummon.h"
#include "shields_rest.h"

#define DataHeader "ShieldsRest"

namespace ShieldsRest
{
enum Data
{
    DATA_PILLIK_ENGAGED                 = 1,
    DATA_LEGION_FORCE_DIED              = 2,
    DATA_WINDSHAPER_DIED                = 3,
    DATA_STORM_DIED                     = 4,
    DATA_GUARDS_DEFEATED                = 5,
    DATA_MAGNAR_DEFEATED                = 6,

    ACTION_WINDS_DOWN                   = 10,
    ACTION_LIGHTNING_DOWN               = 11,
    ACTION_MAGNAR_ATTACKS               = 12,

    STEP_THE_SEALED_TOMB                = 1856,
    STEP_THE_DISTURBANCE                = 1828,
    STEP_CRYPT_CRAWL                    = 1829,

    EVENT_FOUND_MAGNARS_TOMB            = 46288,
    EVENT_DEFEATED_PILLIK               = 46289,
    EVENT_FOUND_MAGNAR                  = 46358,
    EVENT_DEFENDED_HRUTHNIR             = 46427,
    EVENT_DEFEATED_MAGNAR               = 45784,

    CONVERSATION_FATHER_ITS_ME          = 497,
    CONVERSATION_WHO_ARE_YOU_DEMON      = 498,
    CONVERSATION_I_HAVE_FALLEN          = 504,

    WORLD_SAFE_LOC_SHIELDS_REST_ISLAND  = 5124,
    WORLD_SAFE_LOC_SHIELDS_REST_ISLAND_2 = 5125, // in the tomb, past its door: the hunter's

    SCENARIO_LEGACY_OF_THE_ICEBREAKER   = 909,
    SCENARIO_THUNDER_OF_THE_TITANS      = 1068,
    SPAWN_GROUP_WARRIOR                 = 14615,
    SPAWN_GROUP_HUNTER                  = 14616,

    NPC_HRUTHNIR                        = 96468,
    NPC_RATTLING_DEAD                   = 96571,
    NPC_PILLIK                          = 94714,
    NPC_LESSER_IMP                      = 94713,
    NPC_REYLAR                          = 96433,
    NPC_SPECTRAL_WINDSHAPER             = 94813,
    NPC_MAGNAR                          = 96034,
    NPC_ICEBREAKER_CHAMPION             = 97123,
    NPC_ICEBREAKER_TOMBGUARD            = 94707,
    NPC_ARMAMENTS_OF_THE_BLACK_WYRM     = 94854,
    GO_TOMBS_DOOR                       = 243522,
    GO_SCALE_OF_THE_EARTH_WARDER        = 248831,

    QUEST_LEGACY_OF_THE_ICEBREAKER      = 39191,
    NPC_RETURNED_TO_VALHALLAS_CREDIT    = 103739,
    ITEM_SCALE_OF_THE_EARTH_WARDER      = 128289,

    SPELL_SLEEPING_STATUE               = 191821,
    SPELL_SCALE_OF_THE_EARTHWARDEN_SCENE = 205340, // scene 1215, 9 s rooted
    SPELL_SCALE_OF_THE_EARTHWARDEN      = 208562, // the step's event, the shield, the quest's credit
    SPELL_JUMP_TO_SKYHOLD               = 192085, // 5 s cast; it lands nowhere in this core
    SPELL_JUMP_TO_SKYHOLD_LANDING       = 216016, // Skyhold, by spell_target_position

    SPELL_WARRIOR_SKYJUMPED             = 247860, // 187803's 30 s stun, the leap from Skyhold: over once the player has landed
};

// Spawn ids of 2026_12_15_00_world.sql
enum Spawns : ObjectGuid::LowType
{
    SPAWN_HRUTHNIR      = 12206159,
    SPAWN_PILLIK        = 12206142,
    SPAWN_IMP_FIRST     = 12206134,
    SPAWN_IMP_LAST      = 12206141,
    SPAWN_TOMBS_DOOR    = 12206100,
    SPAWN_WIND_DOOR     = 12206101,
    SPAWN_LIGHTNING_DOOR = 12206102,
    SPAWN_WINDSHAPER_1  = 12206147, // the two before the wind door
    SPAWN_WINDSHAPER_2  = 12206148,
    SPAWN_DOOR_STORM_1  = 12206157, // the two above the sealed door
    SPAWN_DOOR_STORM_2  = 12206158,
};

// Hruthnir's way from the landing to Pillik. The first stop is LegionCore's; the others stand by the Rattling Dead on the way down
// (estimated, LegionCore's path 9859004 is not in its dump)
Position const FirstDeadPosition    = { 4864.44f, -33.53f, 48.68f };
Position const SecondDeadPosition   = { 4873.0f, 30.0f, 28.0f };
Position const ThirdDeadPosition    = { 4872.0f, 78.0f, 18.5f };
Position const PillikPosition       = { 4835.0f, 110.0f, -3.5f };
Position const TombsDoorPosition    = { 4809.14f, 164.68f, -11.20f };
Position const PillikSpawnPosition  = { 4807.08f, 142.04f, -9.11f };
// From the tomb door on, LegionCore's points
Position const WindsPosition        = { 4824.81f, 246.52f, -24.29f };
Position const LightningDoorPosition = { 4822.31f, 328.56f, -30.14f };
Position const ChamberPosition      = { 4763.73f, 340.87f, -37.19f };
Position const BeforeMagnarPosition = { 4720.80f, 347.91f, -37.71f };
Position const MagnarJumpPosition   = { 4714.82f, 349.11f, -37.77f };
Position const MagnarThronePosition = { 4686.67f, 354.12f, -27.10f };
Position const ArmamentsPosition    = { 4700.21f, 352.01f, -37.41f, 6.04684f };

// Where Magnar's guards stand until their wave: champions, a tombguard, champions, a tombguard
Position const GuardPositions[10] =
{
    { 4723.45f, 387.95f, -37.10f, 4.66f },
    { 4708.64f, 308.05f, -37.10f, 1.42f },
    { 4696.31f, 303.57f, -36.15f, 1.57f },
    { 4715.72f, 397.23f, -36.15f, 4.53f },
    { 4731.75f, 311.36f, -36.15f, 2.18f },
    { 4721.45f, 306.58f, -36.15f, 2.09f },
    { 4741.29f, 319.75f, -36.15f, 2.37f },
    { 4750.02f, 365.74f, -36.13f, 3.91f },
    { 4736.81f, 385.62f, -36.14f, 3.99f },
    { 4747.12f, 377.10f, -36.15f, 3.90f }
};
uint32 const GuardEntries[10] =
{
    NPC_ICEBREAKER_CHAMPION, NPC_ICEBREAKER_CHAMPION, NPC_ICEBREAKER_CHAMPION, NPC_ICEBREAKER_CHAMPION, NPC_ICEBREAKER_TOMBGUARD,
    NPC_ICEBREAKER_CHAMPION, NPC_ICEBREAKER_CHAMPION, NPC_ICEBREAKER_CHAMPION, NPC_ICEBREAKER_CHAMPION, NPC_ICEBREAKER_TOMBGUARD
};
// How many wake in each wave (LegionCore). Its two windshapers that never wake, raising a wind wall at the end, are left out
uint8 const WaveSizes[5] = { 2, 2, 1, 2, 3 };

class instance_shields_rest : public InstanceMapScript
{
public:
    instance_shields_rest() : InstanceMapScript("instance_shields_rest", 1495) { }

    struct instance_shields_rest_InstanceMapScript : public InstanceScript
    {
        instance_shields_rest_InstanceMapScript(InstanceMap* map) : InstanceScript(map)
        {
            SetHeaders(DataHeader);
            SetEntranceLocation(WORLD_SAFE_LOC_SHIELDS_REST_ISLAND);
        }

        void OnPlayerEnter(Player* player) override
        {
            if (!_scenarioChosen)
                ChooseScenario(player);

            if (_hunter)
            {
                _hunter->OnPlayerEnter(player);
                return;
            }

            // The leap's stun ends once the warrior has landed. Not here: the world port has not sent the client its packets
            // after the map yet, and a client told of the stun's end this early stays stunned, its model unloaded
            player->m_Events.AddEventAtOffset([player]() { player->RemoveAurasDueToSpell(SPELL_WARRIOR_SKYJUMPED); }, 1s);
        }

        // The dead around Pillik lie still until Hruthnir comes; then they fall (LegionCore). They must not be pulled with him
        void OnCreatureCreate(Creature* creature) override
        {
            InstanceScript::OnCreatureCreate(creature);
            if (_hunter)
            {
                _hunter->OnCreatureCreate(creature);
                return;
            }
            if (creature->GetEntry() == NPC_RATTLING_DEAD && !_tombFound && creature->GetHomePosition().GetExactDist2d(PillikSpawnPosition) < 40.0f)
            {
                creature->SetReactState(REACT_PASSIVE);
                creature->SetImmuneToAll(true);
            }
            // Magnar's guards sleep as statues until he wakes them, the two by his throne for good
            if (creature->GetEntry() == NPC_ICEBREAKER_CHAMPION || creature->GetEntry() == NPC_ICEBREAKER_TOMBGUARD)
            {
                creature->SetReactState(REACT_PASSIVE);
                creature->SetImmuneToAll(true);
            }
        }

        // Odyn's portal: the light where the armaments lay. Standing in it, the warrior jumps home
        void Update(uint32 diff) override
        {
            if (_hunter)
            {
                _hunter->Update(diff);
                return;
            }
            if (!_portalOpen)
                return;
            _portalTimer += diff;
            if (_portalTimer < 1000)
                return;
            _portalTimer = 0;
            for (MapReference const& ref : instance->GetPlayers())
            {
                Player* player = ref.GetSource();
                if (!player || !player->IsAlive() || player->IsInCombat() || player->IsNonMeleeSpellCast(false) || player->isMoving()
                    || player->GetExactDist2d(ArmamentsPosition) > 4.0f || player->GetQuestStatus(QUEST_LEGACY_OF_THE_ICEBREAKER) != QUEST_STATUS_INCOMPLETE
                    || player->HasAura(SPELL_SCALE_OF_THE_EARTHWARDEN_SCENE) || player->GetSceneMgr().GetActiveSceneCount())
                    continue;
                player->CastSpell(player, SPELL_JUMP_TO_SKYHOLD, false);
            }
        }

        void SetData(uint32 type, uint32 data) override
        {
            // The hunter's creatures and the warrior's storms and windshapers, which the hunter meets too
            if (_hunter)
            {
                _hunter->SetData(type, data);
                return;
            }
            switch (type)
            {
                case DATA_PILLIK_ENGAGED:
                    if (_tombFound)
                        return;
                    _tombFound = true;
                    SendScenarioEvent(EVENT_FOUND_MAGNARS_TOMB);
                    break;
                case DATA_LEGION_FORCE_DIED:
                    if (_pillikDefeated || !LegionForcesDefeated())
                        return;
                    if (!_tombFound) // Pillik was pulled before Hruthnir got there: the steps in order
                    {
                        _tombFound = true;
                        SendScenarioEvent(EVENT_FOUND_MAGNARS_TOMB);
                    }
                    _pillikDefeated = true;
                    SendScenarioEvent(EVENT_DEFEATED_PILLIK);
                    TellHruthnir(DATA_LEGION_FORCE_DIED);
                    break;
                case DATA_WINDSHAPER_DIED:
                    if (_windsDown || !SpawnsDead({ SPAWN_WINDSHAPER_1, SPAWN_WINDSHAPER_2 }))
                        return;
                    _windsDown = true;
                    if (GameObject* door = GetGameObjectSpawn(SPAWN_WIND_DOOR))
                        door->SetGoState(GO_STATE_ACTIVE);
                    TellHruthnir(ACTION_WINDS_DOWN);
                    break;
                case DATA_STORM_DIED:
                    if (_magnarFound || !SpawnsDead({ SPAWN_DOOR_STORM_1, SPAWN_DOOR_STORM_2 }))
                        return;
                    _magnarFound = true;
                    SendScenarioEvent(EVENT_FOUND_MAGNAR);
                    if (GameObject* door = GetGameObjectSpawn(SPAWN_LIGHTNING_DOOR))
                        door->SetGoState(GO_STATE_ACTIVE);
                    TellHruthnir(ACTION_LIGHTNING_DOWN);
                    break;
                case DATA_GUARDS_DEFEATED:
                    SendScenarioEvent(EVENT_DEFENDED_HRUTHNIR);
                    break;
                case DATA_MAGNAR_DEFEATED:
                    if (_magnarDefeated)
                        return;
                    _magnarDefeated = true;
                    SendScenarioEvent(EVENT_DEFEATED_MAGNAR);
                    // Hruthnir stays to the end; Magnar, who leaves, would take what he summoned with him
                    if (Creature* hruthnir = GetSpawn(SPAWN_HRUTHNIR))
                    {
                        if (TempSummon* armaments = hruthnir->SummonCreature(NPC_ARMAMENTS_OF_THE_BLACK_WYRM, ArmamentsPosition))
                            _armamentsGuid = armaments->GetGUID();
                        hruthnir->SummonGameObject(GO_SCALE_OF_THE_EARTH_WARDER, ArmamentsPosition,
                            QuaternionData::fromEulerAnglesZYX(ArmamentsPosition.GetOrientation(), 0.0f, 0.0f), 0s, GO_SUMMON_TIMED_DESPAWN);
                    }
                    break;
                default:
                    break;
            }
        }

        // The warrior takes up the armaments
        void OnArmamentsTaken()
        {
            if (Creature* armaments = instance->GetCreature(_armamentsGuid))
                armaments->DespawnOrUnsummon(1s);
        }

        // The shield is theirs: the light now carries them home
        void OpenOdynsPortal()
        {
            _portalOpen = true;
        }

        uint32 GetData(uint32 type) const override
        {
            if (_hunter)
                return _hunter->GetData(type);
            switch (type)
            {
                case DATA_PILLIK_ENGAGED:
                    return _tombFound ? 1 : 0;
                case DATA_LEGION_FORCE_DIED:
                    return _pillikDefeated ? 1 : 0;
                default:
                    return 0;
            }
        }

        void OpenTombsDoor()
        {
            if (GameObject* door = GetGameObjectSpawn(SPAWN_TOMBS_DOOR))
                door->SetGoState(GO_STATE_ACTIVE);
        }

    private:
        // The map holds a scenario per class and the `scenarios` table can name only one: the first player in decides (the
        // class, as LegionCore's scenario_data does). Only that class's spawns come; the paladin's scenario is not built
        void ChooseScenario(Player const* player)
        {
            uint32 scenarioId = 0;
            uint32 spawnGroupId = 0;
            switch (player->GetClass())
            {
                case CLASS_WARRIOR:
                    scenarioId = SCENARIO_LEGACY_OF_THE_ICEBREAKER;
                    spawnGroupId = SPAWN_GROUP_WARRIOR;
                    break;
                case CLASS_HUNTER:
                    scenarioId = SCENARIO_THUNDER_OF_THE_TITANS;
                    spawnGroupId = SPAWN_GROUP_HUNTER;
                    _hunter = CreateHunterScenario(this);
                    SetEntranceLocation(WORLD_SAFE_LOC_SHIELDS_REST_ISLAND_2);
                    break;
                default:
                    return;
            }

            _scenarioChosen = true;
            instance->SpawnGroupSpawn(spawnGroupId, true);
            if (InstanceScenario* scenario = sScenarioMgr->CreateInstanceScenario(instance, scenarioId))
                instance->SetInstanceScenario(scenario);
        }

        // The core only passes a game event on to the scenario when a player is its source, and never for a player in GM mode
        Player* FindScenarioPlayer() const
        {
            Player* gameMaster = nullptr;
            for (MapReference const& ref : instance->GetPlayers())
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

        void SendScenarioEvent(uint32 gameEventId) const
        {
            if (Player* player = FindScenarioPlayer())
                GameEvents::Trigger(gameEventId, player, nullptr);
        }

        Creature* GetSpawn(ObjectGuid::LowType spawnId) const
        {
            auto itr = instance->GetCreatureBySpawnIdStore().find(spawnId);
            return itr != instance->GetCreatureBySpawnIdStore().end() ? itr->second : nullptr;
        }

        GameObject* GetGameObjectSpawn(ObjectGuid::LowType spawnId) const
        {
            auto itr = instance->GetGameObjectBySpawnIdStore().find(spawnId);
            return itr != instance->GetGameObjectBySpawnIdStore().end() ? itr->second : nullptr;
        }

        bool SpawnsDead(std::initializer_list<ObjectGuid::LowType> spawnIds) const
        {
            for (ObjectGuid::LowType spawnId : spawnIds)
                if (Creature* creature = GetSpawn(spawnId))
                    if (creature->IsAlive())
                        return false;
            return true;
        }

        void TellHruthnir(int32 action) const
        {
            if (Creature* hruthnir = GetSpawn(SPAWN_HRUTHNIR))
                if (hruthnir->IsAIEnabled())
                    hruthnir->AI()->DoAction(action);
        }

        // Pillik and his imps. A corpse that has decayed is gone from the store: only a living one counts against the step
        bool LegionForcesDefeated() const
        {
            for (ObjectGuid::LowType spawnId = SPAWN_IMP_FIRST; spawnId <= SPAWN_IMP_LAST; ++spawnId)
                if (Creature* imp = GetSpawn(spawnId))
                    if (imp->IsAlive())
                        return false;
            Creature* pillik = GetSpawn(SPAWN_PILLIK);
            return !pillik || !pillik->IsAlive();
        }

        bool _scenarioChosen = false;
        std::unique_ptr<HunterScenario> _hunter;
        bool _tombFound = false;
        bool _pillikDefeated = false;
        bool _windsDown = false;
        bool _magnarFound = false;
        bool _magnarDefeated = false;
        bool _portalOpen = false;
        ObjectGuid _armamentsGuid;
        uint32 _portalTimer = 0;
    };

    InstanceScript* GetInstanceScript(InstanceMap* map) const override
    {
        return new instance_shields_rest_InstanceMapScript(map);
    }
};

// 96468 - Hruthnir. Leads the way through the tomb to his father, fights what stands on it and cannot die
struct npc_hruthnir_tomb : public ScriptedAI
{
    npc_hruthnir_tomb(Creature* creature) : ScriptedAI(creature) { }

    enum Stage
    {
        STAGE_WAITING,          // at the landing, until the warrior comes near
        STAGE_TO_FIRST_DEAD,
        STAGE_FIRST_DEAD,       // the first Rattling Dead rise
        STAGE_TO_SECOND_DEAD,
        STAGE_TO_THIRD_DEAD,
        STAGE_TO_PILLIK,
        STAGE_PILLIK,           // until the Legion forces are dead
        STAGE_TO_TOMBS_DOOR,
        STAGE_AT_TOMBS_DOOR,
        STAGE_REYLAR,           // the guardians on the stairs, Reylar and his storms
        STAGE_TO_WINDS,
        STAGE_WINDS,            // until the two windshapers before the wind door are dead
        STAGE_THIRD_WINDSHAPER,
        STAGE_TO_LIGHTNING_DOOR,
        STAGE_LIGHTNING_DOOR,   // until the warrior has brought down the storms above it
        STAGE_TO_CHAMBER,
        STAGE_CHAMBER,          // until the warrior says the word
        STAGE_TO_MAGNAR,
        STAGE_MAGNAR
    };

    enum Lines
    {
        SAY_LANDING             = 0,
        SAY_TOMB_NOT_FAR        = 1,
        SAY_THE_DEAD_ARE_RISING = 2,
        SAY_RESTLESS            = 3,
        SAY_ONWARD              = 4,
        SAY_DEAD_EVERYWHERE     = 5,
        SAY_BURIED_HERE         = 6,
        SAY_DESECRATORS         = 7,
        SAY_A_GOOD_FIGHT        = 8,
        SAY_GUARDIANS           = 9,
        SAY_SPIRIT_WINDS        = 10,
        SAY_MADNESS             = 13,
        SAY_WATCH_OUT           = 14,
        SAY_SEALED_WITH_LIGHTNING = 15,
        SAY_THROW_SOMETHING     = 16,
        SAY_MAGNARS_CHAMBER     = 17,
        SAY_WE_MUST_SAVE_HIM    = 18,
        SAY_THE_WORD            = 19,
        EMOTE_EYES_REYLAR       = 20
    };

    static constexpr uint32 GOSSIP_I_WILL_PROTECT_YOU = 18743;

    enum Spells
    {
        SPELL_TAUNTED           = 193571,
        SPELL_HEROIC_STRIKE     = 57846,
        SPELL_MORTAL_STRIKE     = 32736,
        SPELL_DEMORALIZING_SHOUT = 13730,
        SPELL_HAMSTRING         = 9080
    };

    void InitializeAI() override
    {
        me->setActive(true); // he walks ahead of the warrior, and the scenario waits on him
        me->SetReactState(REACT_DEFENSIVE);
        ScriptedAI::InitializeAI();
    }

    void Reset() override
    {
        _combat.CancelAll();
    }

    // He is the scenario's guide: wounded, never killed
    void DamageTaken(Unit* /*attacker*/, uint32& damage, DamageEffectType /*damageType*/, SpellInfo const* /*spellInfo*/) override
    {
        if (damage >= me->GetHealth())
            damage = me->GetHealth() - 1;
    }

    void JustEngagedWith(Unit* /*who*/) override
    {
        _moving = false;
        _combat.Schedule(6s, [this](TaskContext context) { DoCastVictim(SPELL_HEROIC_STRIKE); context.Repeat(6s); });
        _combat.Schedule(18s, [this](TaskContext context) { DoCastVictim(SPELL_MORTAL_STRIKE); context.Repeat(18s); });
        _combat.Schedule(20s, [this](TaskContext context) { DoCastSelf(SPELL_DEMORALIZING_SHOUT); context.Repeat(20s); });
        _combat.Schedule(24s, [this](TaskContext context) { DoCastVictim(SPELL_HAMSTRING); context.Repeat(24s); });
    }

    // A fight on the way ends where he stands: he goes on from there, not back to where it began. Before Magnar he has
    // nowhere to go on to, and goes back to his place: the guards find no path to where the fight with Magnar leaves him
    void EnterEvadeMode(EvadeReason why) override
    {
        if (_stage == STAGE_MAGNAR)
            me->SetHomePosition(BeforeMagnarPosition);
        else
            me->SetHomePosition(me->GetPosition());
        ScriptedAI::EnterEvadeMode(why);
    }

    // After a fight, on his way again
    void JustReachedHome() override
    {
        ScriptedAI::JustReachedHome();
        _moving = false;
        _combat.CancelAll();
    }

    void MovementInform(uint32 type, uint32 id) override
    {
        if (type != POINT_MOTION_TYPE)
            return;

        _moving = false;
        me->SetHomePosition(me->GetPosition());
        switch (id)
        {
            case STAGE_TO_FIRST_DEAD:
                _stage = STAGE_FIRST_DEAD;
                DoCastSelf(SPELL_TAUNTED);
                Talk(SAY_THE_DEAD_ARE_RISING);
                AttackNearestDead();
                break;
            case STAGE_TO_SECOND_DEAD:
                Talk(SAY_DEAD_EVERYWHERE);
                _stage = STAGE_TO_THIRD_DEAD;
                AttackNearestDead();
                break;
            case STAGE_TO_THIRD_DEAD:
                Talk(SAY_BURIED_HERE);
                _stage = STAGE_TO_PILLIK;
                AttackNearestDead();
                break;
            case STAGE_TO_PILLIK:
                _stage = STAGE_PILLIK;
                FacePillik();
                break;
            case STAGE_TO_TOMBS_DOOR:
                _stage = STAGE_AT_TOMBS_DOOR;
                if (InstanceScript* instance = me->GetInstanceScript())
                    static_cast<instance_shields_rest::instance_shields_rest_InstanceMapScript*>(instance)->OpenTombsDoor();
                Pause(4s, [this]
                {
                    _stage = STAGE_REYLAR;
                    Talk(EMOTE_EYES_REYLAR);
                    Talk(SAY_GUARDIANS);
                });
                break;
            case STAGE_TO_WINDS:
                if (_stage == STAGE_TO_WINDS)
                {
                    _stage = STAGE_WINDS;
                    Talk(SAY_SPIRIT_WINDS);
                }
                break;
            case STAGE_TO_LIGHTNING_DOOR:
                if (_stage == STAGE_TO_LIGHTNING_DOOR)
                {
                    _stage = STAGE_LIGHTNING_DOOR;
                    Talk(SAY_SEALED_WITH_LIGHTNING);
                    Pause(6500ms, [this] { Talk(SAY_THROW_SOMETHING); });
                }
                break;
            case STAGE_TO_CHAMBER:
                _stage = STAGE_CHAMBER;
                Talk(SAY_MAGNARS_CHAMBER);
                Pause(7s, [this]
                {
                    Talk(SAY_WE_MUST_SAVE_HIM);
                    Pause(8s, [this]
                    {
                        Talk(SAY_THE_WORD);
                        me->SetImmuneToAll(false);
                        me->SetReactState(REACT_DEFENSIVE);
                        me->SetNpcFlag(UNIT_NPC_FLAG_GOSSIP);
                    });
                });
                break;
            case STAGE_TO_MAGNAR:
                _stage = STAGE_MAGNAR;
                if (Conversation* conversation = Conversation::CreateConversation(CONVERSATION_FATHER_ITS_ME, me, me->GetPosition(), ObjectGuid::Empty))
                    conversation->SetVisibilityDistanceOverride(VisibilityDistanceType::Large);
                Pause(6s, [this]
                {
                    if (Creature* magnar = me->FindNearestCreature(NPC_MAGNAR, 80.0f))
                        if (magnar->IsAIEnabled())
                            magnar->AI()->DoAction(ACTION_MAGNAR_ATTACKS);
                });
                break;
            default:
                break;
        }
    }

    bool OnGossipSelect(Player* player, uint32 menuId, uint32 /*gossipListId*/) override
    {
        if (menuId != GOSSIP_I_WILL_PROTECT_YOU || _stage != STAGE_CHAMBER)
            return false;
        CloseGossipMenuFor(player);
        me->RemoveNpcFlag(UNIT_NPC_FLAG_GOSSIP);
        MoveTo(STAGE_TO_MAGNAR, BeforeMagnarPosition);
        return true;
    }

    void DoAction(int32 action) override
    {
        switch (action)
        {
            case DATA_LEGION_FORCE_DIED:
                if (_stage >= STAGE_TO_TOMBS_DOOR)
                    return;
                _stage = STAGE_TO_TOMBS_DOOR;
                Pause(3s, [this] { Talk(SAY_A_GOOD_FIGHT); });
                break;
            // The windshapers before the wind door are dead: their madness has the third too
            case ACTION_WINDS_DOWN:
                _windsDown = true;
                if (_stage == STAGE_WINDS)
                    WindsDown();
                break;
            // The storms above the door are down; he walks into the chamber, out of reach of the guards on the way (LegionCore)
            case ACTION_LIGHTNING_DOWN:
                if (_stage >= STAGE_TO_CHAMBER)
                    return;
                _scheduler.CancelAll();
                _pausing = false;
                me->CombatStop(true);
                me->SetReactState(REACT_PASSIVE);
                me->SetImmuneToAll(true);
                MoveTo(STAGE_TO_CHAMBER, ChamberPosition);
                break;
            default:
                break;
        }
    }

    void UpdateAI(uint32 diff) override
    {
        _scheduler.Update(diff);
        _checkTimer += diff;
        if (_checkTimer >= 1000)
        {
            _checkTimer = 0;
            CheckProgress();
        }

        if (!UpdateVictim())
            return;

        _combat.Update(diff);
    }

private:
    void CheckProgress()
    {
        if (me->IsInCombat() || me->IsInEvadeMode() || _moving || _pausing)
            return;

        switch (_stage)
        {
            case STAGE_WAITING:
                if (!me->SelectNearestPlayer(20.0f))
                    return;
                Talk(SAY_LANDING);
                _pausing = true;
                _scheduler.Schedule(5s, [this](TaskContext /*context*/)
                {
                    _pausing = false;
                    Talk(SAY_TOMB_NOT_FAR);
                    MoveTo(STAGE_TO_FIRST_DEAD, FirstDeadPosition);
                });
                break;
            case STAGE_TO_FIRST_DEAD:
            case STAGE_TO_SECOND_DEAD:
            case STAGE_TO_THIRD_DEAD:
            case STAGE_TO_PILLIK:
                if (!WarriorNearby())
                    return;
                MoveTo(_stage, _stage == STAGE_TO_FIRST_DEAD ? FirstDeadPosition : _stage == STAGE_TO_SECOND_DEAD ? SecondDeadPosition
                    : _stage == STAGE_TO_THIRD_DEAD ? ThirdDeadPosition : PillikPosition);
                break;
            case STAGE_FIRST_DEAD:
                if (AttackNearestDead())
                    return;
                _stage = STAGE_TO_SECOND_DEAD;
                Talk(SAY_RESTLESS);
                _pausing = true;
                _scheduler.Schedule(5s, [this](TaskContext /*context*/)
                {
                    _pausing = false;
                    Talk(SAY_ONWARD);
                });
                break;
            case STAGE_PILLIK:
                if (Creature* pillik = me->FindNearestCreature(NPC_PILLIK, 60.0f))
                    if (pillik->IsAlive())
                        AttackStart(pillik);
                break;
            case STAGE_TO_TOMBS_DOOR:
                if (!WarriorNearby())
                    return;
                MoveTo(STAGE_TO_TOMBS_DOOR, TombsDoorPosition);
                break;
            case STAGE_REYLAR:
                if (!WarriorNearby())
                    return;
                if (Creature* reylar = me->FindNearestCreature(NPC_REYLAR, 90.0f))
                {
                    AttackStart(reylar);
                    return;
                }
                MoveTo(STAGE_TO_WINDS, WindsPosition);
                break;
            case STAGE_TO_WINDS:
                if (WarriorNearby())
                    MoveTo(STAGE_TO_WINDS, WindsPosition);
                break;
            case STAGE_WINDS:
            case STAGE_THIRD_WINDSHAPER:
                if (!WarriorNearby())
                    return;
                // Before the door, only the two this side of it; after, the one behind it
                if (Creature* windshaper = me->FindNearestCreature(NPC_SPECTRAL_WINDSHAPER, _stage == STAGE_WINDS ? 35.0f : 50.0f))
                {
                    if (!windshaper->IsImmuneToAll())
                        AttackStart(windshaper);
                    return;
                }
                if (_stage == STAGE_THIRD_WINDSHAPER)
                    MoveTo(STAGE_TO_LIGHTNING_DOOR, LightningDoorPosition);
                else if (_windsDown)
                    WindsDown();
                break;
            case STAGE_TO_LIGHTNING_DOOR:
                if (WarriorNearby())
                    MoveTo(STAGE_TO_LIGHTNING_DOOR, LightningDoorPosition);
                break;
            default:
                break;
        }
    }

    void WindsDown()
    {
        _stage = STAGE_THIRD_WINDSHAPER;
        Talk(SAY_MADNESS);
        Pause(2s, [this] { Talk(SAY_WATCH_OUT); });
    }

    // A line, then he goes on
    void Pause(Milliseconds delay, std::function<void()> then)
    {
        _pausing = true;
        _scheduler.Schedule(delay, [this, then](TaskContext /*context*/)
        {
            _pausing = false;
            then();
        });
    }

    void MoveTo(uint32 stage, Position const& position)
    {
        _stage = Stage(stage);
        _moving = true;
        me->GetMotionMaster()->MovePoint(stage, position);
    }

    // He waits for the warrior who has fallen behind, or died
    bool WarriorNearby() const
    {
        Player* player = me->SelectNearestPlayer(50.0f);
        return player && player->IsAlive();
    }

    bool AttackNearestDead()
    {
        Creature* dead = me->FindNearestCreature(NPC_RATTLING_DEAD, 30.0f);
        if (!dead)
            return false;
        AttackStart(dead);
        return true;
    }

    // Pillik's Rattling Dead fall when the demons turn on the intruders (LegionCore); the step is over when the demons are dead
    void FacePillik()
    {
        std::list<Creature*> dead;
        me->GetCreatureListWithEntryInGrid(dead, NPC_RATTLING_DEAD, 70.0f);
        for (Creature* corpse : dead)
            if (corpse->IsAlive() && !corpse->IsInCombat() && corpse->GetHomePosition().GetExactDist2d(PillikSpawnPosition) < 40.0f)
                corpse->KillSelf();

        Talk(SAY_DESECRATORS);
        InstanceScript* instance = me->GetInstanceScript();
        if (instance)
            instance->SetData(DATA_PILLIK_ENGAGED, 1);

        Creature* pillik = me->FindNearestCreature(NPC_PILLIK, 60.0f);
        if (!pillik || !pillik->IsAlive())
        {
            if (instance) // already dealt with
                instance->SetData(DATA_LEGION_FORCE_DIED, 1);
            return;
        }
        if (pillik->IsAIEnabled())
            pillik->AI()->DoAction(DATA_PILLIK_ENGAGED);
        AttackStart(pillik);
    }

    TaskScheduler _scheduler;
    TaskScheduler _combat;
    Stage _stage = STAGE_WAITING;
    uint32 _checkTimer = 0;
    bool _moving = false;
    bool _pausing = false; // a line before he goes on
    bool _windsDown = false;
};

// 94714 - Pillik, Legion Scoutleader. Fire bolts and short teleports, a joke for each (LegionCore's timers)
struct npc_pillik : public ScriptedAI
{
    npc_pillik(Creature* creature) : ScriptedAI(creature) { }

    enum
    {
        SAY_COME_TO_ME      = 0,
        SAY_FIRST_JOKE      = 1,
        SAY_LAST_JOKE       = 4,
        SPELL_FEL_FIREBOLT  = 191434,
        SPELL_RETREAT       = 191441
    };

    void Reset() override
    {
        _scheduler.CancelAll();
    }

    void DoAction(int32 action) override
    {
        if (action != DATA_PILLIK_ENGAGED || _called)
            return;

        _called = true;
        Talk(SAY_COME_TO_ME);
        std::list<Creature*> imps;
        me->GetCreatureListWithEntryInGrid(imps, NPC_LESSER_IMP, 60.0f);
        for (Creature* imp : imps)
            if (imp->IsAlive() && imp->IsAIEnabled())
                if (Unit* target = me->SelectNearestPlayer(80.0f))
                    imp->AI()->AttackStart(target);
    }

    void JustEngagedWith(Unit* /*who*/) override
    {
        if (InstanceScript* instance = me->GetInstanceScript())
            instance->SetData(DATA_PILLIK_ENGAGED, 1);
        _scheduler.Schedule(3s, [this](TaskContext context)
        {
            if (Unit* target = SelectTarget(SelectTargetMethod::Random, 0, 60.0f, true))
                DoCast(target, SPELL_FEL_FIREBOLT);
            context.Repeat(3s);
        });
        _scheduler.Schedule(15s, 16s, [this](TaskContext context)
        {
            DoCastSelf(SPELL_RETREAT);
            context.Repeat(15s, 16s);
        });
        for (uint8 line = SAY_FIRST_JOKE; line <= SAY_LAST_JOKE; ++line)
        {
            Seconds const at[] = { 5s, 12s, 18s, 24s };
            _scheduler.Schedule(at[line - SAY_FIRST_JOKE], [this, line](TaskContext /*context*/) { Talk(line); });
        }
    }

    void JustDied(Unit* /*killer*/) override
    {
        if (InstanceScript* instance = me->GetInstanceScript())
            instance->SetData(DATA_LEGION_FORCE_DIED, 1);
    }

    void UpdateAI(uint32 diff) override
    {
        if (!UpdateVictim())
            return;

        _scheduler.Update(diff);
    }

private:
    TaskScheduler _scheduler;
    bool _called = false;
};

// 94713 - Lesser Imp: the step waits on them too
struct npc_shields_rest_lesser_imp : public ScriptedAI
{
    npc_shields_rest_lesser_imp(Creature* creature) : ScriptedAI(creature) { }

    void JustDied(Unit* /*killer*/) override
    {
        if (InstanceScript* instance = me->GetInstanceScript())
            instance->SetData(DATA_LEGION_FORCE_DIED, 1);
    }
};

// 94813 - Spectral Windshaper: Coldwind Blast (LegionCore's SmartAI). The two before the wind door hold it shut
struct npc_spectral_windshaper : public ScriptedAI
{
    npc_spectral_windshaper(Creature* creature) : ScriptedAI(creature) { }

    static constexpr uint32 SPELL_COLDWIND_BLAST = 191038;

    void Reset() override
    {
        _scheduler.CancelAll();
    }

    void JustEngagedWith(Unit* /*who*/) override
    {
        _scheduler.Schedule(3s, [this](TaskContext context)
        {
            DoCastVictim(SPELL_COLDWIND_BLAST);
            context.Repeat(3s, 4s);
        });
    }

    void JustDied(Unit* /*killer*/) override
    {
        if (InstanceScript* instance = me->GetInstanceScript())
            instance->SetData(DATA_WINDSHAPER_DIED, 1);
    }

    void UpdateAI(uint32 diff) override
    {
        if (!UpdateVictim())
            return;

        _scheduler.Update(diff);
    }

private:
    TaskScheduler _scheduler;
};

// 96455 - Swirling Storms: never move, Storm Nova every second (LegionCore's SmartAI). The two above the sealed door hold it shut;
// the warrior brings them down from below ("if you can't reach it, throw something at it")
struct npc_swirling_storms : public ScriptedAI
{
    npc_swirling_storms(Creature* creature) : ScriptedAI(creature) { }

    static constexpr uint32 SPELL_STORM_NOVA = 191187;

    void InitializeAI() override
    {
        me->SetReactState(REACT_PASSIVE);
        ScriptedAI::InitializeAI();
    }

    void JustDied(Unit* /*killer*/) override
    {
        if (InstanceScript* instance = me->GetInstanceScript())
            instance->SetData(DATA_STORM_DIED, 1);
    }

    void UpdateAI(uint32 diff) override
    {
        _novaTimer += diff;
        if (_novaTimer >= 1000)
        {
            _novaTimer = 0;
            DoCastSelf(SPELL_STORM_NOVA);
        }
    }

private:
    uint32 _novaTimer = 0;
};

// 96034 - Magnar Icebreaker. Takes his son for a demon: fights him, wakes his guards wave by wave from his throne, then comes down
// for the last fight, which ends with him seeing the truth (LegionCore's order and timers)
struct npc_magnar_icebreaker : public ScriptedAI
{
    npc_magnar_icebreaker(Creature* creature) : ScriptedAI(creature) { }

    enum
    {
        SPELL_PENTA_STRIKE_AURA = 191883,
        SPELL_PENTA_STRIKE      = 191885,
        SPELL_BLADESTORM        = 128749,
        FACTION_MONSTER         = 14,
        FACTION_FRIENDLY        = 35
    };

    enum Phase
    {
        PHASE_ON_THRONE,
        PHASE_FIRST_FIGHT,  // 33 s against Hruthnir
        PHASE_WAVES,        // on his throne, out of reach
        PHASE_LAST_FIGHT,
        PHASE_DEFEATED
    };

    void Reset() override
    {
        _combat.CancelAll();
    }

    void DoAction(int32 action) override
    {
        if (action != ACTION_MAGNAR_ATTACKS || _phase != PHASE_ON_THRONE)
            return;

        _phase = PHASE_FIRST_FIGHT;
        for (uint8 i = 0; i < std::size(GuardPositions); ++i)
            if (TempSummon* guard = me->SummonCreature(GuardEntries[i], GuardPositions[i], TEMPSUMMON_MANUAL_DESPAWN))
                _guards.push_back(guard->GetGUID());

        me->SetFaction(FACTION_MONSTER);
        me->GetMotionMaster()->MoveJump(MagnarJumpPosition, 5.0f, 5.0f);
        _scheduler.Schedule(6s, [this](TaskContext /*context*/)
        {
            me->SetImmuneToAll(false);
            me->SetReactState(REACT_AGGRESSIVE);
            if (Creature* hruthnir = me->FindNearestCreature(NPC_HRUTHNIR, 80.0f))
                AttackStart(hruthnir);
        });
        _scheduler.Schedule(33s, [this](TaskContext /*context*/) { StartWaves(); });
    }

    void JustEngagedWith(Unit* /*who*/) override
    {
        _combat.Schedule(7s, [this](TaskContext context) { DoCastSelf(SPELL_PENTA_STRIKE_AURA); context.Repeat(15s); });
        _combat.Schedule(14s, [this](TaskContext context) { DoCastVictim(SPELL_PENTA_STRIKE); context.Repeat(15s); });
        _combat.Schedule(15s, [this](TaskContext context) { DoCastSelf(SPELL_BLADESTORM); context.Repeat(15s); });
    }

    // He only falls once his guards have, and then only to his knees
    void DamageTaken(Unit* /*attacker*/, uint32& damage, DamageEffectType /*damageType*/, SpellInfo const* /*spellInfo*/) override
    {
        if (damage < me->GetHealth())
            return;
        damage = me->GetHealth() - 1;
        if (_phase == PHASE_LAST_FIGHT)
            Defeated();
    }

    void SummonedCreatureDies(Creature* /*summon*/, Unit* /*killer*/) override
    {
        if (_phase == PHASE_WAVES && _awake && !--_awake)
            NextWave();
    }

    void UpdateAI(uint32 diff) override
    {
        _scheduler.Update(diff);

        if (!UpdateVictim())
            return;

        _combat.Update(diff);
    }

private:
    void StartWaves()
    {
        _phase = PHASE_WAVES;
        _combat.CancelAll();
        me->RemoveAurasDueToSpell(SPELL_BLADESTORM);
        me->CombatStop(true);
        me->SetReactState(REACT_PASSIVE);
        me->SetImmuneToAll(true);
        me->SetHomePosition(MagnarThronePosition);
        me->GetMotionMaster()->MoveJump(MagnarThronePosition, 5.0f, 5.0f);
        _scheduler.Schedule(1s, [this](TaskContext /*context*/) { StartConversation(CONVERSATION_WHO_ARE_YOU_DEMON); });
        NextWave();
        // Hruthnir leaves the fight with Magnar and walks back, and a guard woken meanwhile cannot reach him: it goes
        // back to its place, where its creature_template_addon puts it to sleep again. Sleeping Statue is channelled, so
        // it would stand there for good, still in the fight. Awake guards are woken again and sent at him
        _scheduler.Schedule(2s, [this](TaskContext context)
        {
            if (_phase != PHASE_WAVES)
                return;
            SendAwakeGuards();
            context.Repeat();
        });
    }

    void SendAwakeGuards()
    {
        Creature* hruthnir = me->FindNearestCreature(NPC_HRUTHNIR, 100.0f);
        if (!hruthnir || hruthnir->IsInEvadeMode())
            return;
        for (uint8 i = 0; i < _nextGuard; ++i)
        {
            Creature* guard = ObjectAccessor::GetCreature(*me, _guards[i]);
            if (!guard || !guard->IsAlive() || guard->IsInEvadeMode() || !guard->IsAIEnabled())
                continue;
            guard->RemoveAurasDueToSpell(SPELL_SLEEPING_STATUE);
            if (!guard->IsInCombat())
                guard->AI()->AttackStart(hruthnir);
            else if ((!guard->GetVictim() || guard->GetVictim() == hruthnir) && !guard->isMoving() && !guard->IsWithinMeleeRange(hruthnir))
                guard->GetMotionMaster()->MoveChase(hruthnir);
        }
    }

    void NextWave()
    {
        if (_wave >= std::size(WaveSizes))
        {
            // All his guards have fallen: he comes for the warrior himself
            _phase = PHASE_LAST_FIGHT;
            if (InstanceScript* instance = me->GetInstanceScript())
                instance->SetData(DATA_GUARDS_DEFEATED, 1);
            me->SetImmuneToAll(false);
            me->SetReactState(REACT_AGGRESSIVE);
            return;
        }

        Creature* hruthnir = me->FindNearestCreature(NPC_HRUTHNIR, 100.0f);
        for (uint8 woken = 0; woken < WaveSizes[_wave] && _nextGuard < _guards.size(); ++_nextGuard)
        {
            Creature* guard = ObjectAccessor::GetCreature(*me, _guards[_nextGuard]);
            if (!guard || !guard->IsAlive())
                continue;
            guard->RemoveAurasDueToSpell(SPELL_SLEEPING_STATUE);
            guard->SetImmuneToAll(false);
            guard->SetReactState(REACT_AGGRESSIVE);
            if (hruthnir && !hruthnir->IsInEvadeMode() && guard->IsAIEnabled())
                guard->AI()->AttackStart(hruthnir);
            ++woken;
            ++_awake;
        }
        if (_wave == std::size(WaveSizes) - 1)
            me->SetHealth(me->CountPctFromMaxHealth(80));
        ++_wave;
        if (!_awake) // none were left to wake
            NextWave();
    }

    void Defeated()
    {
        _phase = PHASE_DEFEATED;
        _combat.CancelAll();
        me->RemoveAurasDueToSpell(SPELL_BLADESTORM);
        me->CombatStop(true);
        me->SetReactState(REACT_PASSIVE);
        me->SetImmuneToAll(true);
        me->SetFaction(FACTION_FRIENDLY);
        StartConversation(CONVERSATION_I_HAVE_FALLEN);
        if (InstanceScript* instance = me->GetInstanceScript())
            instance->SetData(DATA_MAGNAR_DEFEATED, 1);
        me->DespawnOrUnsummon(30s);
    }

    void StartConversation(uint32 conversationId)
    {
        if (Conversation* conversation = Conversation::CreateConversation(conversationId, me, me->GetPosition(), ObjectGuid::Empty))
            conversation->SetVisibilityDistanceOverride(VisibilityDistanceType::Large);
    }

    TaskScheduler _scheduler;
    TaskScheduler _combat;
    std::vector<ObjectGuid> _guards;
    Phase _phase = PHASE_ON_THRONE;
    uint8 _wave = 0;
    uint8 _nextGuard = 0;
    uint8 _awake = 0;
};

// 248831 - Scale of the Earth-Warder, where Magnar's armaments lie once he has fallen
struct go_scale_of_the_earth_warder : public GameObjectAI
{
    go_scale_of_the_earth_warder(GameObject* go) : GameObjectAI(go) { }

    bool OnGossipHello(Player* player) override
    {
        if (_taken)
            return true;
        _taken = true;
        player->CastSpell(player, SPELL_SCALE_OF_THE_EARTHWARDEN_SCENE, true);
        if (InstanceScript* instance = me->GetInstanceScript())
            static_cast<instance_shields_rest::instance_shields_rest_InstanceMapScript*>(instance)->OnArmamentsTaken();
        me->DespawnOrUnsummon();
        return true;
    }

private:
    bool _taken = false;
};

// Scene 1215, the warrior takes up the Scale of the Earth-Warder; its end hands it over
class scene_warrior_scale_of_the_earth_warder : public SceneScript
{
public:
    scene_warrior_scale_of_the_earth_warder() : SceneScript("scene_warrior_scale_of_the_earth_warder") { }

    void OnSceneComplete(Player* player, uint32 /*sceneInstanceID*/, SceneTemplate const* /*sceneTemplate*/) override
    {
        Finish(player);
    }

    void OnSceneCancel(Player* player, uint32 /*sceneInstanceID*/, SceneTemplate const* /*sceneTemplate*/) override
    {
        Finish(player);
    }

private:
    static void Finish(Player* player)
    {
        player->RemoveAurasDueToSpell(SPELL_SCALE_OF_THE_EARTHWARDEN_SCENE);
        player->CastSpell(player, SPELL_SCALE_OF_THE_EARTHWARDEN, true);
    }
};

// 208562 - Scale of the Earthwarden. SPELL_EFFECT_FORCE_EQUIP_ITEM does nothing in the core: the shield is given and put on here
class spell_warrior_scale_of_the_earthwarden : public SpellScript
{
    void HandleEquip(SpellEffIndex /*effIndex*/)
    {
        Player* player = GetHitPlayer();
        if (!player)
            return;

        if (!player->HasItemCount(ITEM_SCALE_OF_THE_EARTH_WARDER, 1, true))
            player->AddItem(ITEM_SCALE_OF_THE_EARTH_WARDER, 1);
        Item* item = player->GetItemByEntry(ITEM_SCALE_OF_THE_EARTH_WARDER);
        if (item && !item->IsEquipped())
        {
            // A shield cannot go beside a two-handed weapon: that one goes to the bags first
            if (player->IsTwoHandUsed())
            {
                if (Item* mainHand = player->GetItemByPos(INVENTORY_SLOT_BAG_0, EQUIPMENT_SLOT_MAINHAND))
                {
                    ItemPosCountVec dest;
                    if (player->CanStoreItem(NULL_BAG, NULL_SLOT, dest, mainHand, false) == EQUIP_ERR_OK)
                    {
                        player->RemoveItem(INVENTORY_SLOT_BAG_0, EQUIPMENT_SLOT_MAINHAND, true);
                        player->StoreItem(dest, mainHand, true);
                    }
                }
            }
            player->SwapItem(item->GetPos(), (INVENTORY_SLOT_BAG_0 << 8) | EQUIPMENT_SLOT_OFFHAND);
        }

        if (InstanceScript* instance = player->GetInstanceScript())
            if (player->GetMapId() == 1495)
                static_cast<instance_shields_rest::instance_shields_rest_InstanceMapScript*>(instance)->OpenOdynsPortal();
    }

    void Register() override
    {
        OnEffectHitTarget += SpellEffectFn(spell_warrior_scale_of_the_earthwarden::HandleEquip, EFFECT_1, SPELL_EFFECT_FORCE_EQUIP_ITEM);
    }
};

// 192085 - Jump to Skyhold. The jump's own landing (216016) is not in its data: it is cast here. From Shield's Rest it is Odyn's
// portal of Legacy of the Icebreaker
class spell_warrior_jump_to_skyhold : public SpellScript
{
    void HandleJump(SpellEffIndex effIndex)
    {
        PreventHitDefaultEffect(effIndex);
        Player* player = GetCaster()->ToPlayer();
        if (!player)
            return;

        if (player->GetMapId() == 1495)
            player->KilledMonsterCredit(NPC_RETURNED_TO_VALHALLAS_CREDIT);
        player->CastSpell(player, SPELL_JUMP_TO_SKYHOLD_LANDING, true);
    }

    void Register() override
    {
        OnEffectLaunch += SpellEffectFn(spell_warrior_jump_to_skyhold::HandleJump, EFFECT_0, SPELL_EFFECT_JUMP_DEST);
    }
};
}

void AddSC_instance_shields_rest()
{
    using namespace ShieldsRest;
    new instance_shields_rest();
    RegisterCreatureAI(npc_hruthnir_tomb);
    RegisterCreatureAI(npc_pillik);
    RegisterCreatureAI(npc_shields_rest_lesser_imp);
    RegisterCreatureAI(npc_spectral_windshaper);
    RegisterCreatureAI(npc_swirling_storms);
    RegisterCreatureAI(npc_magnar_icebreaker);
    RegisterGameObjectAI(go_scale_of_the_earth_warder);
    new scene_warrior_scale_of_the_earth_warder();
    RegisterSpellScript(spell_warrior_scale_of_the_earthwarden);
    RegisterSpellScript(spell_warrior_jump_to_skyhold);
}
