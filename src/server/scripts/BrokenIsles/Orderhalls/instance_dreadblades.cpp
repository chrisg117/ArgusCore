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
 * The Outlaw rogue's artifact: A Friendly Accord (40847) and The Dreadblades (40849), from Fleet Admiral Tethys on the Crimson Veil in
 * Booty Bay to scenario 1012 on map 1545 (the Horizon's Edge, Lord Brinebeard, the temple depths, Dread Admiral Eliza) and the gryphon
 * to Dalaran.
 *
 * The data gives the steps' events, the spells, the conversations, the entrance, graveyards and exit (WorldSafeLocs). Where everyone
 * stands and appears, and most of the creatures' spells and timers, follow LegionCore 7.3.5 (github.com/dufernst/LegionCore-7.3.5,
 * GPL 2.0: its world database of 2020-04-25 and Dreadblades.cpp). The pace of the scenes, the guns and their places, Eliza's timers and
 * the gryphons' ways follow a retail sniff (12.1.7.71586, without its damage and health), what that
 * does not show a retail recording (youtube.com/watch?v=tNMHDFTiAOs).
 * Estimated: the health at which Eliza calls herself the scourge of the seas, how far the Dread crew hears a lookout.
 */

#include "titanstrike.h"
#include "CreatureAIImpl.h"
#include "GameObject.h"
#include "GameObjectAI.h"
#include "InstanceScript.h"
#include "Item.h"
#include "Map.h"
#include "MotionMaster.h"
#include "MoveSplineInit.h"
#include "ObjectAccessor.h"
#include "QuestDef.h"
#include "ScriptMgr.h"
#include "SceneMgr.h"
#include "ScriptedCreature.h"
#include "ScriptedGossip.h"
#include "SpellAuraEffects.h"
#include "SpellInfo.h"
#include "SpellMgr.h"
#include "SpellScript.h"
#include "TaskScheduler.h"
#include "TemporarySummon.h"
#include "Vehicle.h"

namespace Dreadblades
{
using Titanstrike::FindScenarioPlayer;
using Titanstrike::StartConversation;
using Titanstrike::StartConversationFor;
using Titanstrike::StepCredits;

enum Misc
{
    QUEST_A_FRIENDLY_ACCORD             = 40847,
    QUEST_THE_DREADBLADES               = 40849,
    MAP_EASTERN_KINGDOMS                = 0,
    MAP_DREADBLADES                     = 1545,
    ZONE_LEGION_DALARAN                 = 7502,

    // WorldSafeLocs, "7.0 Artifacts - Rogue - Combat - Acquisition - ..."
    SAFE_LOC_START                      = 5315,
    SAFE_LOC_STAGE_2                    = 5359,
    SAFE_LOC_STAGE_3_4                  = 5360,
    SAFE_LOC_STAGE_5                    = 5361,
    SAFE_LOC_EXIT                       = 5699,

    CREDIT_KARAZHAN_CHAMBER             = 97481,
    CREDIT_FLY_TO_DALARAN               = 97377,
    CREDIT_FLY_TO_BOOTY_BAY             = 102460,
    CREDIT_BOARD_THE_CRIMSON_VEIL       = 102461,
    CREDIT_DREADBLADES                  = 114513,
    GO_PORTAL_TO_KARAZHAN_CREDIT        = 246009,

    NPC_TETHYS_BOOTY_BAY                = 102120,
    NPC_TETHYS_BEACH                    = 102179,
    NPC_CORSAIR_SPYGLASS                = 102180,
    NPC_CORSAIR_DRINKING                = 102181,
    NPC_CRACKERS_ON_TETHYS              = 102184,
    NPC_DEGAUZA                         = 102185,
    NPC_DREADHOUND                      = 102191,
    NPC_DREAD_SHARPSHOOTER              = 102192,
    NPC_DREAD_CREWMAN                   = 102194,
    NPC_TETHYS_SHIP                     = 102212,
    NPC_DREAD_HARPOONER                 = 102227,
    NPC_BRINEBEARD                      = 102239,
    NPC_RAVENOUS_HUNTER                 = 102248,
    NPC_ELIZA_TEMPLE_GROUNDS            = 102249,
    NPC_DREAD_LOOKOUT                   = 102252,
    NPC_DEGAUZA_TEMPLE_GROUNDS          = 102256,
    NPC_ELIZA                           = 102293,
    NPC_TALGATH                         = 102294,
    NPC_DREAD_SQUALLSHAPER              = 102298,
    NPC_RAGING_CURRENT                  = 102300,
    NPC_DREADGUARD                      = 102305,
    NPC_BLOODFLOOR                      = 102317,
    NPC_BLOODSAIL_GRYPHON               = 102352,
    NPC_TETHYS_LEAVING                  = 102355,
    NPC_CORSAIR_LEAVING_1               = 102356,
    NPC_CORSAIR_LEAVING_2               = 102357,
    NPC_CRIMSON_VEIL_GUNS               = 95464,
    NPC_THE_DREADBLADES                 = 112817,

    GO_TEMPLE_DOOR                      = 246473,
    GO_SEA_WALL                         = 246535,
    GO_THE_DREADBLADES                  = 254087,

    ITEM_THE_DREADBLADES                = 128872,
    DISPLAY_THE_DREADBLADES             = 72343,

    STEP_MARITIME_DIPLOMACY             = 2101,
    STEP_BLOOD_AND_PLUNDER              = 2117,
    STEP_ELIZAS_GAMBIT                  = 2132,
    STEP_INTO_THE_DEPTHS                = 2133,
    STEP_CLAIMING_THE_PRIZE             = 2150,
    EVENT_SHIP_COMMANDEERED             = 48449,
    EVENT_ELIZA_FOUND                   = 48489,
    EVENT_BRINEBEARD_DEFEATED           = 48531,
    EVENT_DEPTHS_REACHED                = 48538,
    EVENT_ELIZA_DEFEATED                = 48582, // both of these for one step
    EVENT_DREADBLADES_CLAIMED           = 48553,

    CONVERSATION_LAND_MINES             = 1113,
    CONVERSATION_BEACH                  = 1114,
    CONVERSATION_DEGAUZA_YIELDS         = 1121,
    CONVERSATION_SHIP_IS_OURS           = 1122,
    CONVERSATION_LINE_OF_FIRE           = 1142,
    CONVERSATION_FIRE_ALL_CANNONS       = 1145,
    CONVERSATION_INTO_THE_TEMPLE        = 1147,
    CONVERSATION_OUT_OF_CANNONBALLS     = 1148,
    CONVERSATION_NO_EQUAL               = 1160,
    CONVERSATION_DESTROY_THEM           = 1178,
    CONVERSATION_FLEET_BOMBARDS         = 1180,
    CONVERSATION_SAIL_TO_DALARAN        = 1188,
    CONVERSATION_ONE_PIECE              = 1387,
    CONVERSATION_GET_OUTTA_THERE        = 1721,

    SPELL_SET_SAIL                      = 201475,
    SPELL_SET_SAIL_SCENE                = 202180,
    SPELL_THROW_BOMB                    = 208005,
    SPELL_BOMB_FUSE                     = 208004,
    SPELL_BOMB_EXPLOSION                = 208006,
    SPELL_VOLATILE_CONCOCTION           = 208007,
    SPELL_TIDAL_MOMENTUM                = 201874,
    SPELL_TIDAL_MOMENTUM_LOST           = 201876,
    SPELL_BLOODSAIL_BOMBARDMENT_AIM     = 201871, // at one of the places in `spell_target_position`
    SPELL_BLOODSAIL_BOMBARDMENT         = 201856,
    SPELL_BLOODSAIL_BOMBARDMENT_LAST    = 201907, // a shot at the giant each half second
    SPELL_SPOTTED                       = 201935,
    SPELL_GRAPPLING_HOOK                = 201669,
    SPELL_SPYGLASS                      = 202133,
    SPELL_EARTHQUAKE                    = 202113, // the temple shakes under the guns
    SPELL_FALLING_DEBRIS                = 202066,

    SOUND_CURRENT_SINKS                 = 38548,
    SOUND_HOOK_LETS_GO                  = 47439,
    ANIM_KIT_CURRENT_SINKS              = 7503,

    SUMMON_GROUP_FALLING_DEBRIS         = 0,
    SUMMON_GROUP_EARTHQUAKE             = 1,

    SCENE_THE_DREADBLADES               = 1189,
    SPELL_CHAINED_RIGHT_WRIST           = 201792,
    SPELL_CHAINED_LEFT_WRIST            = 201793,
    SPELL_BRACKISH_CHANNEL              = 201893,
    SPELL_CALL_OF_THE_DEEP              = 201896,
    SPELL_RISING_TIDE                   = 201981,
    SPELL_TORRENT                       = 201992,
    SPELL_WATER_BOLT                    = 32011,
    SPELL_BLOOD_RITUAL                  = 202013,
    SPELL_BLOOD_INFUSION                = 202018,
    SPELL_ADRENALINE_RUSH               = 202033,
    SPELL_MUSKET_BARRAGE                = 208226,
    SPELL_MUSKET_BARRAGE_SHOT           = 208227,
    SPELL_CURSE_OF_THE_DREADBLADES      = 208245,
    SPELL_ROLL_THE_BONES                = 208244,
    SPELL_RUN_THROUGH_CURSED            = 208225,
    SPELL_RUN_THROUGH                   = 208224,
    SPELL_THE_DREADBLADES               = 202040, // the scene, the credit and the blades in hand
    SPELL_FLY_TO_DALARAN_CLICK          = 202105, // the click on the gryphon: summons the ridden one
    SPELL_FLY_TO_DALARAN                = 217082,

    SPELL_VISUAL_STEALTHED              = 13640,    // 40% opaque

    SPAWN_HOOK_1                        = 15450107,
    SPAWN_HOOK_2                        = 15450108,

    ACTION_ELIZA_RELEASES_THE_GIANT     = 1,
    ACTION_STRIKE_DEGAUZA               = 2,
    ACTION_ATTACK                       = 3,
    ACTION_FLY_AWAY                     = 4,

    EQUIPMENT_THE_DREADBLADES           = 2,

    GOSSIP_MENU_TETHYS                  = 19224,
    OBJECTIVE_DREADBLADES_OBTAINED      = 281316,
};

enum Texts
{
    SAY_TETHYS_READY                    = 0,
    SAY_TETHYS_SET_SAIL                 = 1,
    SAY_TETHYS_RAISE_A_MUG              = 2,
    SAY_CORSAIR_EVERYBODY_BACK          = 0,

    SAY_DEGAUZA_SWAB                    = 0,
    SAY_DEGAUZA_AGGRO                   = 1,
    SAY_DEGAUZA_FLEET                   = 2,
    SAY_DEGAUZA_CONCOCTION              = 3,

    SAY_DEGAUZA_WITH_PLEASURE           = 0,
    SAY_DEGAUZA_HALF_OUR_CREW           = 1,
    SAY_DEGAUZA_LAST_WORDS              = 2,

    SAY_ELIZA_MY_SHIP                   = 0,
    SAY_ELIZA_RELEASE                   = 1,

    SAY_ELIZA_AGGRO                     = 0,
    SAY_ELIZA_DESTINY                   = 1,
    SAY_ELIZA_SCOURGE                   = 2,
    SAY_ELIZA_ENOUGH                    = 3,
    SAY_ELIZA_DEATH                     = 4,

    SAY_CREW                            = 0,
};

enum InstanceData
{
    DATA_SHIP_COMMANDEERED              = 1,
    DATA_ELIZA_FOUND                    = 2,
    DATA_BRINEBEARD_DEFEATED            = 3,
    DATA_CURRENT_BROKEN                 = 4,
    DATA_DEPTHS_REACHED                 = 5,
    DATA_ELIZA_DEFEATED                 = 6,
    DATA_DREADBLADES_CLAIMED            = 7,
    DATA_MINE_HIT                       = 8,
};

// Retail's
Position const TethysOutOfTheBoat   = { -1385.51f, 5886.3f, 2.03732f };
Position const TethysAtTheRidge     = { -1317.8264f, 5877.1694f, 17.216f };
Position const TethysBelowTheShip   = { -1229.2865f, 5821.8457f, 1.5156f, 5.4738f };
Position const TethysAboard         = { -1215.06f, 5806.92f, 19.2088f, 5.4738f };
Position const ElizaAtTheTemple     = { -1209.86f, 6138.08f, 47.03f };
Position const ElizaInTheTemple     = { -1218.06f, 6141.49f, 45.35f };
// LegionCore's places
Position const CrewRunsTo           = { -1180.69f, 5868.85f, 1.83f };
Position const TethysAtTheHelm      = { -1210.06f, 5803.85f, 19.17f };
Position const CorsairOnTheRamp     = { -1200.68f, 5822.54f, 10.81f, 1.85f };
Position const CorsairOnTheShore    = { -1193.33f, 5828.64f, 5.50f, 1.41f };
Position const DeGauzaBesideTheGiant = { -1141.28f, 6110.18f, 43.83f };
Position const DreadbladesPlace     = { -1353.04f, 6307.06f, 8.60f, 1.99f };
Position const DreadbladesScenePlace = { -1353.6f, 6309.25f, 8.61f, 5.17106f };
Position const TethysLeaving        = { -1169.82f, 6130.16f, 48.73f, 3.01f };
Position const CorsairLeaving1      = { -1167.69f, 6112.84f, 49.97f, 2.59f };
Position const CorsairLeaving2      = { -1162.15f, 6124.12f, 52.39f, 2.87f };
Position const GryphonPlace         = { -1177.02f, 6124.61f, 43.78f, 2.78f };

// The ways of the gryphons, retail's
std::vector<Position> const GryphonWay =
{
    { -1171.07f, 6122.39f, 46.56f }, { -1162.05f, 6119.06f, 54.10f }, { -1152.92f, 6115.33f, 61.52f }, { -1143.80f, 6111.14f, 69.39f },
    { -1133.94f, 6106.00f, 78.12f }, { -1119.66f, 6098.08f, 87.18f }, { -1107.68f, 6091.13f, 92.97f }, { -1090.45f, 6081.43f, 98.43f }
};
std::vector<Position> const TethysWay =
{
    { -1163.48f, 6127.82f, 46.56f }, { -1153.34f, 6123.43f, 54.10f }, { -1143.41f, 6118.60f, 61.52f }, { -1136.21f, 6114.91f, 69.00f },
    { -1127.71f, 6110.45f, 76.94f }, { -1116.14f, 6104.18f, 87.18f }, { -1106.84f, 6099.16f, 92.97f }, { -1085.94f, 6088.00f, 98.43f }
};
std::vector<Position> const CorsairWay1 =
{
    { -1159.03f, 6109.21f, 46.56f }, { -1150.73f, 6108.41f, 54.10f }, { -1146.44f, 6108.61f, 61.52f }, { -1143.03f, 6108.19f, 69.39f },
    { -1134.73f, 6104.84f, 78.12f }, { -1119.32f, 6096.86f, 87.18f }, { -1108.92f, 6091.59f, 92.97f }, { -1091.65f, 6082.04f, 98.43f }
};
std::vector<Position> const CorsairWay2 =
{
    { -1155.28f, 6120.38f, 46.56f }, { -1150.31f, 6118.35f, 54.10f }, { -1147.52f, 6117.21f, 61.52f }, { -1142.12f, 6114.81f, 69.39f },
    { -1132.51f, 6109.80f, 78.12f }, { -1117.02f, 6101.27f, 87.18f }, { -1106.84f, 6095.54f, 92.97f }, { -1088.74f, 6085.46f, 98.43f }
};
constexpr float GRYPHON_SPEED = 12.79f;
constexpr float ESCORT_SPEED = 14.54f;

void FlyAlong(Creature* flyer, std::vector<Position> const& way, float speed)
{
    flyer->SetDisableGravity(true);
    flyer->GetMotionMaster()->LaunchMoveSpline([flyer, &way, speed](Movement::MoveSplineInit& init)
    {
        Movement::PointsArray path;
        path.emplace_back(flyer->GetPositionX(), flyer->GetPositionY(), flyer->GetPositionZ());
        for (Position const& position : way)
            path.emplace_back(position.GetPositionX(), position.GetPositionY(), position.GetPositionZ());
        init.MovebyPath(path);
        init.SetFly();
        init.SetSmooth();
        init.SetUncompressed();
        init.SetVelocity(speed);
    }, 0);
}

bool HasDreadblades(Player const* player)
{
    return player->GetQuestObjectiveData(QUEST_THE_DREADBLADES, OBJECTIVE_DREADBLADES_OBTAINED) > 0;
}

class instance_dreadblades : public InstanceMapScript
{
public:
    instance_dreadblades() : InstanceMapScript("instance_dreadblades", MAP_DREADBLADES) { }

    struct instance_dreadblades_InstanceMapScript : public InstanceScript
    {
        instance_dreadblades_InstanceMapScript(InstanceMap* map) : InstanceScript(map), _credits(map)
        {
            SetHeaders("DRB");
            SetEntranceLocation(SAFE_LOC_START);
        }

        void OnCreatureCreate(Creature* creature) override
        {
            switch (creature->GetEntry())
            {
                case NPC_BRINEBEARD:
                case NPC_DEGAUZA_TEMPLE_GROUNDS:
                case NPC_BLOODFLOOR:
                    _creatures[creature->GetEntry()] = creature->GetGUID();
                    break;
                default:
                    break;
            }
        }

        void OnGameObjectCreate(GameObject* go) override
        {
            switch (go->GetEntry())
            {
                case GO_TEMPLE_DOOR:
                    _templeDoor = go->GetGUID();
                    // Nobody goes past the giant
                    if (!_done[DATA_BRINEBEARD_DEFEATED])
                        go->SetFlag(GO_FLAG_NOT_SELECTABLE);
                    break;
                case GO_SEA_WALL:
                    _seaWall = go->GetGUID();
                    if (_done[DATA_CURRENT_BROKEN])
                        go->SetGoState(GO_STATE_ACTIVE);
                    break;
                default:
                    break;
            }
        }

        uint32 GetData(uint32 type) const override
        {
            return type < _done.size() && _done[type] ? 1 : 0;
        }

        void SetData(uint32 type, uint32 /*data*/) override
        {
            if (type >= _done.size() || _done[type])
                return;
            _done[type] = true;

            switch (type)
            {
                case DATA_SHIP_COMMANDEERED:
                    _credits.Credit(STEP_MARITIME_DIPLOMACY, { EVENT_SHIP_COMMANDEERED });
                    SetTemporaryEntranceLocation(SAFE_LOC_STAGE_2);
                    ShipIsOurs();
                    break;
                case DATA_ELIZA_FOUND:
                    _credits.Credit(STEP_BLOOD_AND_PLUNDER, { EVENT_ELIZA_FOUND });
                    SetTemporaryEntranceLocation(SAFE_LOC_STAGE_3_4);
                    ReleaseTheGiant();
                    break;
                case DATA_BRINEBEARD_DEFEATED:
                    _credits.Credit(STEP_ELIZAS_GAMBIT, { EVENT_BRINEBEARD_DEFEATED });
                    if (GameObject* door = instance->GetGameObject(_templeDoor))
                        door->RemoveFlag(GO_FLAG_NOT_SELECTABLE);
                    _scheduler.Schedule(1s, [this](TaskContext) { RogueHears(CONVERSATION_INTO_THE_TEMPLE); });
                    _scheduler.Schedule(7s, [this](TaskContext) { RogueHears(CONVERSATION_OUT_OF_CANNONBALLS); });
                    break;
                case DATA_CURRENT_BROKEN:
                    if (GameObject* wall = instance->GetGameObject(_seaWall))
                        wall->SetGoState(GO_STATE_ACTIVE);
                    _scheduler.Schedule(4s, [this](TaskContext) { RogueHears(CONVERSATION_NO_EQUAL); });
                    ShellTheTemple();
                    break;
                case DATA_DEPTHS_REACHED:
                    _credits.Credit(STEP_INTO_THE_DEPTHS, { EVENT_DEPTHS_REACHED });
                    SetTemporaryEntranceLocation(SAFE_LOC_STAGE_5);
                    if (Creature* bloodfloor = Get(NPC_BLOODFLOOR))
                    {
                        bloodfloor->CastSpell(bloodfloor, SPELL_BLOOD_INFUSION);
                        bloodfloor->DespawnOrUnsummon(4s);
                    }
                    break;
                case DATA_ELIZA_DEFEATED:
                    _credits.Trigger(EVENT_ELIZA_DEFEATED);
                    PlaceDreadblades();
                    break;
                case DATA_DREADBLADES_CLAIMED:
                    // Once the scene of the blades has played
                    _scheduler.Schedule(9200ms, [this](TaskContext)
                    {
                        _credits.Credit(STEP_CLAIMING_THE_PRIZE, { EVENT_ELIZA_DEFEATED, EVENT_DREADBLADES_CLAIMED });
                        CallTheGryphon();
                        RogueHears(CONVERSATION_GET_OUTTA_THERE);
                    });
                    break;
                case DATA_MINE_HIT:
                    RogueHears(CONVERSATION_LAND_MINES);
                    break;
                default:
                    break;
            }
        }

        void Update(uint32 diff) override
        {
            _scheduler.Update(diff);
            _credits.Update(diff);
        }

    private:
        // The Dread crew leaves its first mate's ship to the Bloodsail
        void ShipIsOurs()
        {
            for (auto const& [spawnId, creature] : instance->GetCreatureBySpawnIdStore())
            {
                uint32 const entry = creature->GetEntry();
                if ((entry != NPC_DREAD_SHARPSHOOTER && entry != NPC_DREAD_CREWMAN && entry != NPC_DREAD_HARPOONER) || !creature->IsAlive()
                    || creature->GetExactDist(TethysAboard) > 100.0f)
                    continue;
                creature->SetReactState(REACT_PASSIVE);
                creature->CombatStop(true);
                creature->SetUnitFlag(UNIT_FLAG_IMMUNE_TO_PC);
                creature->SetWalk(false);
                creature->GetMotionMaster()->Clear();
                creature->GetMotionMaster()->MovePoint(0, CrewRunsTo);
                creature->DespawnOrUnsummon(10s);
            }
            _scheduler.Schedule(11500ms, [this](TaskContext)
            {
                instance->SummonCreature(NPC_TETHYS_SHIP, TethysBelowTheShip);
                instance->SummonCreature(NPC_CORSAIR_DRINKING, CorsairOnTheRamp);
                instance->SummonCreature(NPC_CORSAIR_SPYGLASS, CorsairOnTheShore);
            });
        }

        void LetGo(ObjectGuid::LowType hookSpawnId)
        {
            if (Creature* hook = instance->GetCreatureBySpawnId(hookSpawnId))
            {
                hook->InterruptNonMeleeSpells(false);
                hook->PlayDirectSound(SOUND_HOOK_LETS_GO);
            }
        }

        // Counted from Eliza's first words: she sends for the giant after 10 s, it can be fought after 26 s
        void ReleaseTheGiant()
        {
            _scheduler.Schedule(12s, [this](TaskContext) { DeGauzaTalks(SAY_DEGAUZA_WITH_PLEASURE); });
            // Two hooks hold the giant down, and she lets one go after the other
            _scheduler.Schedule(13800ms, [this](TaskContext) { LetGo(SPAWN_HOOK_1); });
            _scheduler.Schedule(15s, [this](TaskContext) { LetGo(SPAWN_HOOK_2); });
            _scheduler.Schedule(15s, [this](TaskContext)
            {
                if (Creature* degauza = Get(NPC_DEGAUZA_TEMPLE_GROUNDS))
                {
                    degauza->RemoveAurasDueToSpell(SPELL_BRACKISH_CHANNEL);
                    degauza->RemoveAurasDueToSpell(SPELL_CALL_OF_THE_DEEP);
                    degauza->SetWalk(true);
                    degauza->GetMotionMaster()->MovePoint(0, DeGauzaBesideTheGiant);
                }
                DeGauzaTalks(SAY_DEGAUZA_HALF_OUR_CREW);
                Act(NPC_BRINEBEARD, ACTION_ELIZA_RELEASES_THE_GIANT);
            });
            _scheduler.Schedule(21s, [this](TaskContext) { DeGauzaTalks(SAY_DEGAUZA_LAST_WORDS); });
            _scheduler.Schedule(23500ms, [this](TaskContext) { Act(NPC_BRINEBEARD, ACTION_STRIKE_DEGAUZA); });
            _scheduler.Schedule(26s, [this](TaskContext) { Act(NPC_BRINEBEARD, ACTION_ATTACK); });
        }

        // From here to the end the ship's guns shake the temple, and its ceiling comes down in 74 places, in each every 12 to 17 s
        void ShellTheTemple()
        {
            std::list<TempSummon*> quakes;
            instance->SummonCreatureGroup(SUMMON_GROUP_EARTHQUAKE, &quakes);
            for (TempSummon* quake : quakes)
                CastAgainAndAgain(quake, SPELL_EARTHQUAKE, 500ms, 15800ms, 15800ms);

            std::list<TempSummon*> debris;
            instance->SummonCreatureGroup(SUMMON_GROUP_FALLING_DEBRIS, &debris);
            for (TempSummon* stone : debris)
                CastAgainAndAgain(stone, SPELL_FALLING_DEBRIS, randtime(5700ms, 20s), 12100ms, 17s);
        }

        void CastAgainAndAgain(Creature const* caster, uint32 spell, Milliseconds first, Milliseconds min, Milliseconds max)
        {
            _scheduler.Schedule(first, [this, guid = caster->GetGUID(), spell, min, max](TaskContext context)
            {
                Creature* creature = instance->GetCreature(guid);
                if (!creature)
                    return;
                creature->CastSpell(creature, spell);
                context.Repeat(min, max);
            });
        }

        void PlaceDreadblades()
        {
            _scheduler.Schedule(2s, [this](TaskContext)
            {
                TempSummon* blades = instance->SummonCreature(NPC_THE_DREADBLADES, DreadbladesPlace);
                if (!blades)
                    return;
                blades->SetDisplayId(DISPLAY_THE_DREADBLADES);
                _blades = blades->GetGUID();
                blades->SummonGameObject(GO_THE_DREADBLADES, DreadbladesPlace,
                    QuaternionData::fromEulerAnglesZYX(DreadbladesPlace.GetOrientation(), 0.0f, 0.0f), 0s);
            });
        }

        // The Dread Fleet's crew is gone from the way back, and the Bloodsail wait outside with a gryphon
        void CallTheGryphon()
        {
            if (Creature* blades = instance->GetCreature(_blades))
                blades->DespawnOrUnsummon();
            for (auto const& [spawnId, creature] : instance->GetCreatureBySpawnIdStore())
            {
                switch (creature->GetEntry())
                {
                    case NPC_DREADHOUND:
                    case NPC_DREAD_SHARPSHOOTER:
                    case NPC_DREAD_CREWMAN:
                    case NPC_DREAD_HARPOONER:
                    case NPC_DREAD_LOOKOUT:
                    case NPC_DREAD_SQUALLSHAPER:
                    case NPC_DREADGUARD:
                    case NPC_TALGATH:
                        creature->DespawnOrUnsummon();
                        break;
                    default:
                        break;
                }
            }
            instance->SummonCreature(NPC_TETHYS_LEAVING, TethysLeaving);
            instance->SummonCreature(NPC_CORSAIR_LEAVING_1, CorsairLeaving1);
            instance->SummonCreature(NPC_CORSAIR_LEAVING_2, CorsairLeaving2);
            instance->SummonCreature(NPC_BLOODSAIL_GRYPHON, GryphonPlace);
        }

        void RogueHears(uint32 conversationId) const
        {
            if (Player* rogue = FindScenarioPlayer(instance))
                StartConversationFor(rogue, conversationId);
        }

        Creature* Get(uint32 entry) const
        {
            auto itr = _creatures.find(entry);
            return itr != _creatures.end() ? instance->GetCreature(itr->second) : nullptr;
        }

        void DeGauzaTalks(uint8 text) const
        {
            if (Creature* degauza = Get(NPC_DEGAUZA_TEMPLE_GROUNDS))
                degauza->AI()->Talk(text);
        }

        void Act(uint32 entry, int32 action) const
        {
            if (Creature* creature = Get(entry))
                creature->AI()->DoAction(action);
        }

        StepCredits _credits;
        TaskScheduler _scheduler;
        std::array<bool, 9> _done = { };
        std::unordered_map<uint32, ObjectGuid> _creatures;
        ObjectGuid _templeDoor;
        ObjectGuid _seaWall;
        ObjectGuid _blades;
    };

    InstanceScript* GetInstanceScript(InstanceMap* map) const override
    {
        return new instance_dreadblades_InstanceMapScript(map);
    }
};

// Something that happens once, when a rogue comes near, stealthed or not
struct WaitingAI : public ScriptedAI
{
    WaitingAI(Creature* creature, float range) : ScriptedAI(creature), _range(range) { }

    void UpdateAI(uint32 diff) override
    {
        _scheduler.Update(diff);
        if (!_noticed && (_timer += diff) >= 500)
        {
            _timer = 0;
            if (Player* player = me->SelectNearestPlayer(_range))
                if (CanNotice(player))
                {
                    _noticed = true;
                    Notice(player);
                }
        }
        if (UpdateVictim() && (_fightsOnWhileCasting || !me->HasUnitState(UNIT_STATE_CASTING)))
            _fight.Update(diff);
    }

protected:
    virtual bool CanNotice(Player* /*player*/) { return me->IsAlive(); }
    virtual void Notice(Player* player) = 0;

    void Report(uint32 data) const
    {
        if (InstanceScript* instance = me->GetInstanceScript())
            instance->SetData(data, 1);
    }

    TaskScheduler _scheduler;
    TaskScheduler _fight;
    bool _fightsOnWhileCasting = false;

private:
    float _range;
    uint32 _timer = 0;
    bool _noticed = false;
};

// 102120 - Fleet Admiral Tethys, on the Crimson Veil in Booty Bay
struct npc_tethys_booty_bay : public ScriptedAI
{
    using ScriptedAI::ScriptedAI;

    void OnQuestAccept(Player* /*player*/, Quest const* quest) override
    {
        if (quest->GetQuestId() == QUEST_THE_DREADBLADES)
            Talk(SAY_TETHYS_READY);
    }

    bool OnGossipSelect(Player* player, uint32 menuId, uint32 /*gossipListId*/) override
    {
        if (menuId != GOSSIP_MENU_TETHYS)
            return false;

        CloseGossipMenuFor(player);
        if (player->GetQuestStatus(QUEST_THE_DREADBLADES) != QUEST_STATUS_INCOMPLETE || HasDreadblades(player) || player->HasAura(SPELL_SET_SAIL_SCENE))
            return true;
        player->CastSpell(player, SPELL_SET_SAIL_SCENE, true);
        return true;
    }

    // A Friendly Accord: whoever comes to the bay, then aboard, and then up to the captain, who yells for a toast
    void UpdateAI(uint32 diff) override
    {
        _timer += diff;
        if (_timer < 1000)
            return;
        _timer = 0;

        std::list<Player*> players;
        me->GetPlayerListInGrid(players, 150.0f);
        for (Player* player : players)
        {
            QuestStatus const status = player->GetQuestStatus(QUEST_A_FRIENDLY_ACCORD);
            if (status == QUEST_STATUS_INCOMPLETE)
            {
                player->KilledMonsterCredit(CREDIT_FLY_TO_BOOTY_BAY, me->GetGUID());
                if (me->IsWithinDistInMap(player, AboardRange))
                    player->KilledMonsterCredit(CREDIT_BOARD_THE_CRIMSON_VEIL, me->GetGUID());
            }

            if ((status == QUEST_STATUS_INCOMPLETE || status == QUEST_STATUS_COMPLETE) && me->IsWithinDistInMap(player, WelcomeRange)
                && _welcomed.insert(player->GetGUID()).second)
                Talk(SAY_TETHYS_RAISE_A_MUG, player);
        }
    }

private:
    // Wowhead's recording: the credit comes on the deck at the gangway, some 31 yards from him, the toast as the rogue climbs to the helm
    static constexpr float AboardRange = 31.0f;
    static constexpr float WelcomeRange = 10.0f;

    GuidSet _welcomed;
    uint32 _timer = 0;
};

// 102134 - Bloodsail Corsair at the foot of the gangway: clears the way for a rogue who comes for A Friendly Accord
struct npc_corsair_gangway : public ScriptedAI
{
    using ScriptedAI::ScriptedAI;

    void UpdateAI(uint32 diff) override
    {
        _timer += diff;
        if (_timer < 1000)
            return;
        _timer = 0;

        std::list<Player*> players;
        me->GetPlayerListInGrid(players, 20.0f);
        for (Player* player : players)
            if (player->GetQuestStatus(QUEST_A_FRIENDLY_ACCORD) == QUEST_STATUS_INCOMPLETE && _greeted.insert(player->GetGUID()).second)
                Talk(SAY_CORSAIR_EVERYBODY_BACK, player);
    }

private:
    uint32 _timer = 0;
    GuidSet _greeted;
};

// 102179 - Fleet Admiral Tethys, beside the rowing boat with Crackers on the shoulder
struct npc_tethys_beach : public WaitingAI
{
    npc_tethys_beach(Creature* creature) : WaitingAI(creature, 30.0f) { }

protected:
    // Not before the rogue sets off (retail): one who is still loading would miss the leap
    bool CanNotice(Player* player) override
    {
        if (_rogue != player->GetGUID())
        {
            _rogue = player->GetGUID();
            _landing = player->GetPosition();
            return false;
        }
        return WaitingAI::CanNotice(player) && player->GetExactDist2d(_landing) > 1.0f;
    }

    void Notice(Player* player) override
    {
        Unit* crackers = nullptr;
        if (Vehicle* shoulder = me->GetVehicleKit())
            crackers = shoulder->GetPassenger(0);
        StartConversation(CONVERSATION_BEACH, player, { { 0, me }, { 1, crackers } }, player->GetGUID());
        me->SetAIAnimKitId(0);
        me->GetMotionMaster()->MoveJumpWithGravity(TethysOutOfTheBoat, 12.0f, 19.29f);
        _scheduler.Schedule(1250ms, [this](TaskContext)
        {
            me->SetWalk(false);
            me->GetMotionMaster()->MovePoint(POINT_RIDGE, TethysAtTheRidge);
        });
    }

    void MovementInform(uint32 type, uint32 id) override
    {
        if (type != POINT_MOTION_TYPE || id != POINT_RIDGE)
            return;
        _scheduler.Schedule(1200ms, [this](TaskContext) { DoCastSelf(SPELL_SPYGLASS); });
    }

private:
    static constexpr uint32 POINT_RIDGE = 1;

    ObjectGuid _rogue;
    Position _landing;
};

// 102212 - Fleet Admiral Tethys, once the Horizon's Edge is taken
struct npc_tethys_ship : public ScriptedAI
{
    using ScriptedAI::ScriptedAI;

    void JustAppeared() override
    {
        // Up from the shore on his hook, 1.1 s in the air
        me->CastSpell(TethysAboard, SPELL_GRAPPLING_HOOK, true);
        me->GetMotionMaster()->MoveJumpWithGravity(TethysAboard, 18.2f, 62.32f);
        _scheduler.Schedule(2s, [this](TaskContext)
        {
            if (Player* rogue = FindScenarioPlayer(me->GetMap()))
                StartConversation(CONVERSATION_SHIP_IS_OURS, rogue, { { 0, me } }, rogue->GetGUID());
        });
        _scheduler.Schedule(11700ms, [this](TaskContext)
        {
            me->SetWalk(true);
            me->GetMotionMaster()->MovePoint(0, TethysAtTheHelm);
        });
    }

    void UpdateAI(uint32 diff) override
    {
        _scheduler.Update(diff);
    }

private:
    TaskScheduler _scheduler;
};

// 102355 - Fleet Admiral Tethys, on a gryphon outside the temple: flies ahead of the rogue
struct npc_tethys_leaving : public WaitingAI
{
    npc_tethys_leaving(Creature* creature) : WaitingAI(creature, 30.0f) { }

    void InitializeAI() override
    {
        me->SetDisableGravity(true);
        WaitingAI::InitializeAI();
    }

    void DoAction(int32 action) override
    {
        if (action != ACTION_FLY_AWAY)
            return;
        FlyAlong(me, TethysWay, ESCORT_SPEED);
        me->DespawnOrUnsummon(7600ms);
    }

protected:
    void Notice(Player* player) override
    {
        StartConversation(CONVERSATION_ONE_PIECE, player, { { 0, me } }, player->GetGUID());
    }
};

// 102356, 102357 - Bloodsail Corsairs, on their gryphons: they follow the rogue
struct npc_corsair_leaving : public ScriptedAI
{
    using ScriptedAI::ScriptedAI;

    void InitializeAI() override
    {
        me->SetDisableGravity(true);
        ScriptedAI::InitializeAI();
    }

    void DoAction(int32 action) override
    {
        if (action != ACTION_FLY_AWAY)
            return;
        _scheduler.Schedule(3200ms, [this](TaskContext)
        {
            FlyAlong(me, me->GetEntry() == NPC_CORSAIR_LEAVING_1 ? CorsairWay1 : CorsairWay2, ESCORT_SPEED);
            me->DespawnOrUnsummon(7200ms);
        });
    }

    void UpdateAI(uint32 diff) override
    {
        _scheduler.Update(diff);
    }

private:
    TaskScheduler _scheduler;
};

// 102185 - First Mate DeGauza: Throw Bomb first after 5 s, then every 9-12 s; yields at 30% (LegionCore)
struct npc_first_mate_degauza : public WaitingAI
{
    npc_first_mate_degauza(Creature* creature) : WaitingAI(creature, 30.0f) { }

    void Reset() override
    {
        _fight.CancelAll();
        _line = SAY_DEGAUZA_FLEET;
    }

    void JustEngagedWith(Unit* /*who*/) override
    {
        Talk(SAY_DEGAUZA_AGGRO);
        _fight.Schedule(5s, [this](TaskContext context)
        {
            DoCastSelf(SPELL_THROW_BOMB);
            context.Repeat(9s, 12s);
        });
    }

    void DamageTaken(Unit* /*attacker*/, uint32& damage, DamageEffectType /*damageType*/, SpellInfo const* /*spellInfo*/) override
    {
        if (_yielded)
        {
            damage = 0;
            return;
        }
        if (me->HealthBelowPctDamaged(30, damage))
        {
            damage = 0;
            Yield();
        }
        else if (_line == SAY_DEGAUZA_FLEET && me->HealthBelowPctDamaged(90, damage))
        {
            _line = SAY_DEGAUZA_CONCOCTION;
            Talk(SAY_DEGAUZA_FLEET);
        }
        else if (_line == SAY_DEGAUZA_CONCOCTION && me->HealthBelowPctDamaged(60, damage))
        {
            ++_line;
            Talk(SAY_DEGAUZA_CONCOCTION);
            DoCastSelf(SPELL_VOLATILE_CONCOCTION);
        }
    }

    void EnterEvadeMode(EvadeReason why) override
    {
        if (!_yielded)
            ScriptedAI::EnterEvadeMode(why);
    }

protected:
    bool CanNotice(Player* /*player*/) override { return me->IsAlive() && !me->IsInCombat() && !_yielded; }
    void Notice(Player* /*player*/) override { Talk(SAY_DEGAUZA_SWAB); }

private:
    void Yield()
    {
        _yielded = true;
        _fight.CancelAll();
        me->InterruptNonMeleeSpells(true);
        me->RemoveAurasDueToSpell(SPELL_VOLATILE_CONCOCTION);
        me->SetReactState(REACT_PASSIVE);
        me->SetUnitFlag(UnitFlags(UNIT_FLAG_IMMUNE_TO_PC | UNIT_FLAG_IMMUNE_TO_NPC));
        // Not from within the hit that made him yield
        _scheduler.Schedule(1ms, [this](TaskContext)
        {
            me->CombatStop(true);
            StartConversation(CONVERSATION_DEGAUZA_YIELDS, me, { { 0, me } });
            me->SetWalk(false);
            me->GetMotionMaster()->Clear();
            me->GetMotionMaster()->MovePoint(0, CrewRunsTo);
            me->DespawnOrUnsummon(10s);
            Report(DATA_SHIP_COMMANDEERED);
        });
    }

    uint8 _line = SAY_DEGAUZA_FLEET;
    bool _yielded = false;
};

// 102191 Dreadhound, 102192 Dread Sharpshooter, 102194 Dread Crewman, 102227 Dread Harpooner, 102252 Dread Lookout, 102305 Dreadguard:
// one hound in three sniffs a rogue nearby (LegionCore), a guard speaks when something stealthed has just caught their attention (in the
// Wowhead recording a rogue passes some fifteen of them in silence), a lookout and a dreadguard shout when they see one
struct npc_dread_fleet_crew : public WaitingAI
{
    npc_dread_fleet_crew(Creature* creature) : WaitingAI(creature, 20.0f), _shouts(creature->GetEntry() == NPC_DREAD_LOOKOUT || creature->GetEntry() == NPC_DREADGUARD) { }

    void JustEngagedWith(Unit* /*who*/) override
    {
        if (!_shouts)
            return;
        Talk(SAY_CREW);
        me->CallForHelp(30.0f);
    }

protected:
    bool CanNotice(Player* /*player*/) override
    {
        return !_shouts && me->IsAlive() && !me->IsInCombat() && !me->HasReactState(REACT_PASSIVE)
            && (IsHound() || me->HasUnitState(UNIT_STATE_DISTRACTED));
    }

    void Notice(Player* /*player*/) override
    {
        if (!IsHound() || roll_chance_i(33))
            Talk(SAY_CREW);
    }

    bool IsHound() const { return me->GetEntry() == NPC_DREADHOUND; }

private:
    bool _shouts;
};

// 102249 - Dread Admiral Eliza at the temple, before she goes down into it
struct npc_eliza_temple_grounds : public WaitingAI
{
    npc_eliza_temple_grounds(Creature* creature) : WaitingAI(creature, 30.0f) { }

protected:
    // Not for a rogue who went past the ship
    bool CanNotice(Player* /*player*/) override
    {
        InstanceScript* instance = me->GetInstanceScript();
        return instance && instance->GetData(DATA_SHIP_COMMANDEERED);
    }

    void Notice(Player* player) override
    {
        me->SetFacingToObject(player);
        DoCastSelf(SPELL_SPOTTED, true);
        Talk(SAY_ELIZA_MY_SHIP, player);
        Report(DATA_ELIZA_FOUND);
        _scheduler.Schedule(9800ms, [this](TaskContext)
        {
            if (Creature* degauza = me->FindNearestCreature(NPC_DEGAUZA_TEMPLE_GROUNDS, 50.0f))
                me->SetFacingToObject(degauza);
            Talk(SAY_ELIZA_RELEASE);
        });
        _scheduler.Schedule(11s, [this](TaskContext)
        {
            me->SetWalk(false);
            me->GetMotionMaster()->MovePoint(POINT_TEMPLE_DOOR, ElizaAtTheTemple);
            me->DespawnOrUnsummon(14s);
        });
    }

    void MovementInform(uint32 type, uint32 id) override
    {
        if (type != POINT_MOTION_TYPE)
            return;
        if (id == POINT_TEMPLE_DOOR)
            me->GetMotionMaster()->MovePoint(POINT_INSIDE, ElizaInTheTemple);
        else if (id == POINT_INSIDE)
            me->DespawnOrUnsummon();
    }

private:
    static constexpr uint32 POINT_TEMPLE_DOOR = 1;
    static constexpr uint32 POINT_INSIDE = 2;
};

// 105017 - Bomb, thrown by First Mate DeGauza: lights its own fuse
struct npc_degauza_bomb : public ScriptedAI
{
    using ScriptedAI::ScriptedAI;

    void InitializeAI() override
    {
        me->SetReactState(REACT_PASSIVE);
        ScriptedAI::InitializeAI();
    }

    void JustAppeared() override
    {
        DoCastSelf(SPELL_BOMB_FUSE, true);
    }
};

// 102239 - Lord Brinebeard. The guns of the ship need him where they aim: Bloodsail Bombardment at one of three places, first as he
// attacks, then every 10 s. He was still fighting at 14% in the retail sniff and gone a shot later: at 10% they have him
struct npc_lord_brinebeard : public ScriptedAI
{
    using ScriptedAI::ScriptedAI;

    void InitializeAI() override
    {
        me->SetReactState(REACT_PASSIVE);
        me->SetUnitFlag(UnitFlags(UNIT_FLAG_IMMUNE_TO_PC | UNIT_FLAG_IMMUNE_TO_NPC));
        ScriptedAI::InitializeAI();
    }

    void JustAppeared() override
    {
        // A chain from each hook to a wrist, until Eliza lets him go. The hooks may come into the world after him
        _scheduler.Schedule(500ms, [this](TaskContext context)
        {
            if (_released)
                return;
            bool const right = Chain(SPAWN_HOOK_1, SPELL_CHAINED_RIGHT_WRIST);
            bool const left = Chain(SPAWN_HOOK_2, SPELL_CHAINED_LEFT_WRIST);
            if (!right || !left)
                context.Repeat(1s);
        });
    }

    void Reset() override
    {
        _fight.CancelAll();
        me->RemoveAurasDueToSpell(SPELL_TIDAL_MOMENTUM);
        me->RemoveAurasDueToSpell(SPELL_TIDAL_MOMENTUM_LOST);
    }

    // At home he gets his spawn's pose again, the bound one
    void JustReachedHome() override
    {
        if (_released)
            me->SetAIAnimKitId(0);
    }

    void DoAction(int32 action) override
    {
        switch (action)
        {
            case ACTION_ELIZA_RELEASES_THE_GIANT:
                _released = true;
                me->SetAIAnimKitId(0);
                me->SetStandState(UNIT_STAND_STATE_STAND);
                me->HandleEmoteCommand(EMOTE_ONESHOT_BATTLE_ROAR);
                break;
            case ACTION_STRIKE_DEGAUZA:
                if (Creature* degauza = me->FindNearestCreature(NPC_DEGAUZA_TEMPLE_GROUNDS, 50.0f))
                {
                    me->SetFacingToObject(degauza);
                    me->HandleEmoteCommand(EMOTE_ONESHOT_ATTACK_UNARMED);
                    degauza->KillSelf();
                }
                break;
            case ACTION_ATTACK:
                me->RemoveUnitFlag(UnitFlags(UNIT_FLAG_IMMUNE_TO_PC | UNIT_FLAG_IMMUNE_TO_NPC));
                me->SetReactState(REACT_AGGRESSIVE);
                if (Player* player = me->SelectNearestPlayer(100.0f))
                    AttackStart(player);
                break;
            default:
                break;
        }
    }

    void JustEngagedWith(Unit* /*who*/) override
    {
        if (!_warned)
        {
            _warned = true;
            RogueHears(CONVERSATION_LINE_OF_FIRE);
        }
        _fight.Schedule(1200ms, [this](TaskContext context)
        {
            if (me->isMoving())
            {
                me->RemoveAurasDueToSpell(SPELL_TIDAL_MOMENTUM_LOST);
                DoCastSelf(SPELL_TIDAL_MOMENTUM, true);
            }
            else if (!me->HasAura(SPELL_TIDAL_MOMENTUM_LOST))
            {
                me->RemoveAurasDueToSpell(SPELL_TIDAL_MOMENTUM);
                DoCastSelf(SPELL_TIDAL_MOMENTUM_LOST, true);
            }
            context.Repeat();
        });
        _fight.Schedule(1ms, [this](TaskContext context)
        {
            if (Creature* guns = me->FindNearestCreature(NPC_CRIMSON_VEIL_GUNS, 150.0f))
                guns->CastSpell(guns, SPELL_BLOODSAIL_BOMBARDMENT_AIM, true);
            context.Repeat(10s);
        });
    }

    void DamageTaken(Unit* attacker, uint32& damage, DamageEffectType /*damageType*/, SpellInfo const* /*spellInfo*/) override
    {
        if (attacker == me)
            return;
        if (_inTheirSights)
        {
            damage = 0;
            return;
        }
        if (!me->HealthBelowPctDamaged(10, damage))
            return;

        damage = 0;
        _inTheirSights = true;
        _fight.CancelAll();
        _scheduler.Schedule(1ms, [this](TaskContext)
        {
            RogueHears(CONVERSATION_FIRE_ALL_CANNONS);
            if (Creature* guns = me->FindNearestCreature(NPC_CRIMSON_VEIL_GUNS, 150.0f))
                guns->CastSpell(guns, SPELL_BLOODSAIL_BOMBARDMENT_LAST, true);
        });
        // As the first of the last shots lands
        _scheduler.Schedule(2500ms, [this](TaskContext)
        {
            if (Creature* guns = me->FindNearestCreature(NPC_CRIMSON_VEIL_GUNS, 150.0f))
                guns->RemoveAurasDueToSpell(SPELL_BLOODSAIL_BOMBARDMENT_LAST);
            me->KillSelf();
        });
    }

    void EnterEvadeMode(EvadeReason why) override
    {
        if (!_inTheirSights)
            ScriptedAI::EnterEvadeMode(why);
    }

    void JustDied(Unit* /*killer*/) override
    {
        if (InstanceScript* instance = me->GetInstanceScript())
            instance->SetData(DATA_BRINEBEARD_DEFEATED, 1);
    }

    void UpdateAI(uint32 diff) override
    {
        _scheduler.Update(diff);
        if (UpdateVictim() && !me->HasUnitState(UNIT_STATE_CASTING))
            _fight.Update(diff);
    }

private:
    bool Chain(ObjectGuid::LowType hookSpawnId, uint32 spellId) const
    {
        Creature* hook = me->GetMap()->GetCreatureBySpawnId(hookSpawnId);
        if (!hook)
            return false;
        if (!me->HasAura(spellId))
            hook->CastSpell(hook, spellId, true);
        return me->HasAura(spellId);
    }

    void RogueHears(uint32 conversationId) const
    {
        if (Player* rogue = FindScenarioPlayer(me->GetMap()))
            StartConversationFor(rogue, conversationId);
    }

    TaskScheduler _scheduler;
    TaskScheduler _fight;
    bool _released = false;
    bool _warned = false;
    bool _inTheirSights = false;
};

// 102300 - Raging Current: turns once in 40 s with its Torrent, and sinks away once the last of the three Squallshapers is dead (retail)
struct npc_raging_current : public ScriptedAI
{
    using ScriptedAI::ScriptedAI;

    void InitializeAI() override
    {
        me->SetReactState(REACT_PASSIVE);
        ScriptedAI::InitializeAI();
    }

    void JustAppeared() override
    {
        DoCastSelf(SPELL_RISING_TIDE, true);
        me->HandleEmoteCommand(EMOTE_ONESHOT_EMERGE);
        _scheduler.Schedule(1450ms, [this](TaskContext) { DoCastSelf(SPELL_TORRENT, true); });
        _startOrientation = me->GetOrientation();
        _scheduler.Schedule(5s, [this](TaskContext context)
        {
            if (me->FindNearestCreature(NPC_DREAD_SQUALLSHAPER, 60.0f))
                context.Repeat(1s);
            else
                Sink();
        });
    }

    void EnterEvadeMode(EvadeReason /*why*/) override { }

    void UpdateAI(uint32 diff) override
    {
        _scheduler.Update(diff);
        if (!_sinking)
            Turn(diff);
    }

private:
    // MoveRotate tells the client about each third of a second only, which shows as a jerk at this pace. The angle comes from the time
    // that has passed, not from the number of steps: they are not all equally long
    void Turn(uint32 diff)
    {
        _turning += diff;
        _sinceStep += diff;
        if (_turning < 1450 || _sinceStep < 30)
            return;
        _sinceStep = 0;
        me->SetFacingTo(Position::NormalizeOrientation(_startOrientation - float(2 * M_PI) * float(_turning - 1450) / 40000.0f), true);
    }

    void Sink()
    {
        _sinking = true;
        me->RemoveAllAuras();
        me->PlayDirectSound(SOUND_CURRENT_SINKS);
        me->SetAIAnimKitId(ANIM_KIT_CURRENT_SINKS);
        me->DespawnOrUnsummon(6500ms);
        if (InstanceScript* instance = me->GetInstanceScript())
            instance->SetData(DATA_CURRENT_BROKEN, 1);
    }

    TaskScheduler _scheduler;
    float _startOrientation = 0.0f;
    uint32 _turning = 0;
    uint32 _sinceStep = 0;
    bool _sinking = false;
};

// 102298 - Dread Squallshaper: Water Bolt first after 3 s, then every 5-6 s (LegionCore)
struct npc_dread_squallshaper : public ScriptedAI
{
    using ScriptedAI::ScriptedAI;

    void Reset() override
    {
        _scheduler.CancelAll();
    }

    void JustEngagedWith(Unit* /*who*/) override
    {
        Talk(SAY_CREW);
        _scheduler.Schedule(3s, [this](TaskContext context)
        {
            DoCastVictim(SPELL_WATER_BOLT);
            context.Repeat(5s, 6s);
        });
    }

    void UpdateAI(uint32 diff) override
    {
        if (UpdateVictim() && !me->HasUnitState(UNIT_STATE_CASTING))
            _scheduler.Update(diff);
    }

private:
    TaskScheduler _scheduler;
};

// 102293 - Dread Admiral Eliza, with retail's timers: Musket Barrage after 7 s, again 22 s later, then every 20.7 s; the curse after
// 15.6 s, then every 45 s
struct npc_dread_admiral_eliza : public WaitingAI
{
    npc_dread_admiral_eliza(Creature* creature) : WaitingAI(creature, 50.0f)
    {
        _fightsOnWhileCasting = true;
    }

    void Reset() override
    {
        _fight.CancelAll();
        _enough = false;
        _nextLine = SAY_ELIZA_DESTINY;
        me->RemoveAurasDueToSpell(SPELL_ADRENALINE_RUSH);
    }

    void JustEngagedWith(Unit* /*who*/) override
    {
        me->RemoveAurasDueToSpell(SPELL_BLOOD_RITUAL);
        me->LoadEquipment(EQUIPMENT_THE_DREADBLADES, true);
        Report(DATA_DEPTHS_REACHED);
        Talk(SAY_ELIZA_AGGRO);
        _fight.Schedule(7s, [this](TaskContext context)
        {
            DoCastVictim(SPELL_MUSKET_BARRAGE);
            // Tethys has his say over the second one
            if (context.GetRepeatCounter() == 1)
                if (Player* rogue = FindScenarioPlayer(me->GetMap()))
                    StartConversationFor(rogue, CONVERSATION_FLEET_BOMBARDS);
            context.Repeat(context.GetRepeatCounter() ? 20700ms : 21900ms);
        });
        _fight.Schedule(15600ms, [this](TaskContext context) { Curse(context); });
    }

    void DamageTaken(Unit* /*attacker*/, uint32& damage, DamageEffectType /*damageType*/, SpellInfo const* /*spellInfo*/) override
    {
        if (_enough || damage >= me->GetHealth())
            return;
        if (me->HealthBelowPctDamaged(30, damage))
        {
            _enough = true;
            Talk(SAY_ELIZA_ENOUGH);
            DoCastSelf(SPELL_ADRENALINE_RUSH, true);
        }
        else if (_nextLine <= SAY_ELIZA_SCOURGE && me->HealthBelowPctDamaged(50, damage))
        {
            _nextLine = SAY_ELIZA_ENOUGH;
            Talk(SAY_ELIZA_SCOURGE);
        }
        else if (_nextLine == SAY_ELIZA_DESTINY && me->HealthBelowPctDamaged(70, damage))
        {
            _nextLine = SAY_ELIZA_SCOURGE;
            Talk(SAY_ELIZA_DESTINY);
        }
    }

    void JustDied(Unit* /*killer*/) override
    {
        Talk(SAY_ELIZA_DEATH);
        Report(DATA_ELIZA_DEFEATED);
        // Her death takes him from the altar at once
        if (Creature* talgath = me->FindNearestCreature(NPC_TALGATH, 50.0f))
            talgath->DespawnOrUnsummon();
    }

protected:
    void Notice(Player* player) override
    {
        Report(DATA_DEPTHS_REACHED);
        me->RemoveAurasDueToSpell(SPELL_BLOOD_RITUAL);
        Creature* talgath = me->FindNearestCreature(NPC_TALGATH, 50.0f);
        StartConversation(CONVERSATION_DESTROY_THEM, player, { { 0, talgath } }, player->GetGUID());
    }

private:
    void Curse(TaskContext context)
    {
        DoCastSelf(SPELL_CURSE_OF_THE_DREADBLADES);
        _fight.Schedule(1200ms, [this](TaskContext) { DoCastSelf(SPELL_ROLL_THE_BONES); });
        _fight.Schedule(2400ms, 3700ms, [this](TaskContext runThrough)
        {
            // Not into her own barrage
            if (me->HasUnitState(UNIT_STATE_CASTING))
            {
                runThrough.Repeat(1s);
                return;
            }
            bool const cursed = me->HasAura(SPELL_CURSE_OF_THE_DREADBLADES);
            DoCastVictim(cursed ? SPELL_RUN_THROUGH_CURSED : SPELL_RUN_THROUGH);
            if (cursed)
                runThrough.Repeat(3700ms, 4900ms);
            else if (runThrough.GetRepeatCounter() < 5)
                runThrough.Repeat(12s, 15s);
        });
        context.Repeat(45s);
    }

    uint8 _nextLine = SAY_ELIZA_DESTINY;
    bool _enough = false;
};

// 246459 - Land Mine: a stealthed trap, see-through to those who find it (video of the launch)
struct go_dreadblades_land_mine : public GameObjectAI
{
    using GameObjectAI::GameObjectAI;

    void InitializeAI() override
    {
        me->SetUInt32Value(GAMEOBJECT_SPELL_VISUAL_ID, SPELL_VISUAL_STEALTHED);
    }
};

// 254087 - The Dreadblades
struct go_the_dreadblades : public GameObjectAI
{
    using GameObjectAI::GameObjectAI;

    bool OnGossipHello(Player* player) override
    {
        if (_taken)
            return true;
        if (!player->HasItemCount(ITEM_THE_DREADBLADES, 1, true) && !player->AddItem(ITEM_THE_DREADBLADES, 1))
            return true;

        _taken = true;
        // What 232684 does on retail. The scene plays round this one place
        player->NearTeleportTo(DreadbladesScenePlace);
        player->CastSpell(player, SPELL_THE_DREADBLADES, true);
        if (InstanceScript* instance = me->GetInstanceScript())
            instance->SetData(DATA_DREADBLADES_CLAIMED, 1);
        me->DespawnOrUnsummon(9200ms);
        return true;
    }

private:
    bool _taken = false;
};

// 202040 - The Dreadblades. By itself the scene would play where the core still has the player, who is only just being moved
class spell_rogue_the_dreadblades_scene : public AuraScript
{
    void HandleApply(AuraEffect const* /*aurEff*/, AuraEffectHandleModes /*mode*/)
    {
        PreventDefaultAction();

        if (Player* player = GetTarget()->ToPlayer())
        {
            player->SetControlled(true, UNIT_STATE_ROOT);
            player->GetSceneMgr().PlayScene(SCENE_THE_DREADBLADES, &DreadbladesScenePlace);
        }
    }

    void HandleRemove(AuraEffect const* /*aurEff*/, AuraEffectHandleModes /*mode*/)
    {
        GetTarget()->SetControlled(false, UNIT_STATE_ROOT);
    }

    void Register() override
    {
        OnEffectApply += AuraEffectApplyFn(spell_rogue_the_dreadblades_scene::HandleApply, EFFECT_0, SPELL_AURA_PLAY_SCENE, AURA_EFFECT_HANDLE_REAL);
        AfterEffectRemove += AuraEffectRemoveFn(spell_rogue_the_dreadblades_scene::HandleRemove, EFFECT_0, SPELL_AURA_PLAY_SCENE, AURA_EFFECT_HANDLE_REAL);
    }
};

// 102352 - Bloodsail Gryphon, the one to click. A condition hides it from its rider
struct npc_bloodsail_gryphon : public ScriptedAI
{
    using ScriptedAI::ScriptedAI;

    void InitializeAI() override
    {
        me->SetReactState(REACT_PASSIVE);
        me->SetDisableGravity(true);
    }
};

// 102354 - Bloodsail Gryphon, the one the click summons
struct npc_bloodsail_gryphon_ridden : public ScriptedAI
{
    using ScriptedAI::ScriptedAI;

    void InitializeAI() override
    {
        me->SetReactState(REACT_PASSIVE);
        me->SetDisableGravity(true);
    }

    void IsSummonedBy(WorldObject* summoner) override
    {
        _rider = summoner->GetGUID();
        _scheduler.Schedule(200ms, [this](TaskContext)
        {
            Player* rider = ObjectAccessor::GetPlayer(*me, _rider);
            if (rider && rider->IsAlive() && me->GetVehicleKit())
            {
                rider->UpdateObjectVisibility(true);
                rider->CastSpell(me, VEHICLE_SPELL_RIDE_HARDCODED, true);
            }
            else
                me->DespawnOrUnsummon();
        });
    }

    void PassengerBoarded(Unit* passenger, int8 /*seatId*/, bool apply) override
    {
        if (passenger->GetGUID() != _rider)
            return;

        if (apply)
        {
            for (uint32 escort : { NPC_TETHYS_LEAVING, NPC_CORSAIR_LEAVING_1, NPC_CORSAIR_LEAVING_2 })
                if (Creature* flyer = me->FindNearestCreature(escort, 40.0f))
                    flyer->AI()->DoAction(ACTION_FLY_AWAY);
            _scheduler.Schedule(1800ms, [this](TaskContext)
            {
                if (Player* rider = ObjectAccessor::GetPlayer(*me, _rider))
                    StartConversationFor(rider, CONVERSATION_SAIL_TO_DALARAN);
                FlyAlong(me, GryphonWay, GRYPHON_SPEED);
            });
            return;
        }

        // The seat gives back the gravity it found
        passenger->SetDisableGravity(false);
        passenger->RemoveAurasDueToSpell(SPELL_FLY_TO_DALARAN_CLICK);
        if (_arrived)
            return;
        // Off before the end of the way: back to where the other gryphon waits
        _scheduler.CancelAll();
        if (Player* rider = passenger->ToPlayer())
            if (rider->IsAlive() && !rider->IsBeingTeleported())
            {
                rider->UpdateObjectVisibility(true);
                rider->NearTeleportTo(GryphonPlace);
            }
        me->DespawnOrUnsummon();
    }

    void MovementInform(uint32 type, uint32 /*id*/) override
    {
        if (type != EFFECT_MOTION_TYPE || _arrived)
            return;

        _arrived = true;
        if (Player* rider = ObjectAccessor::GetPlayer(*me, _rider))
            rider->CastSpell(rider, SPELL_FLY_TO_DALARAN, true);
        me->DespawnOrUnsummon(500ms);
    }

    void UpdateAI(uint32 diff) override
    {
        _scheduler.Update(diff);
    }

private:
    TaskScheduler _scheduler;
    ObjectGuid _rider;
    bool _arrived = false;
};

// 258721 - Portal to Karazhan, in the Chamber of the Guardian. The quest asks for 246009, which takes no click on this client
struct go_portal_to_karazhan : public GameObjectAI
{
    using GameObjectAI::GameObjectAI;

    bool OnGossipHello(Player* player) override
    {
        if (player->GetQuestStatus(QUEST_A_FRIENDLY_ACCORD) == QUEST_STATUS_INCOMPLETE)
        {
            player->KilledMonsterCredit(CREDIT_KARAZHAN_CHAMBER, player->GetGUID());
            player->KillCreditGO(GO_PORTAL_TO_KARAZHAN_CREDIT, me->GetGUID());
        }
        return false;
    }
};

// 1190 - the ship leaves. The scene brings its own ship and the captain's voice, and says "Fade" as that ship starts to move:
// the moored one, which conditions hide under the scene's aura, goes then
class scene_rogue_set_sail : public SceneScript
{
public:
    scene_rogue_set_sail() : SceneScript("scene_rogue_set_sail") { }

    void OnSceneTriggerEvent(Player* player, uint32 /*sceneInstanceID*/, SceneTemplate const* /*sceneTemplate*/, std::string const& triggerName) override
    {
        if (triggerName != "Fade")
            return;

        if (Creature* tethys = player->FindNearestCreature(NPC_TETHYS_BOOTY_BAY, 100.0f))
            tethys->AI()->Talk(SAY_TETHYS_SET_SAIL, player);
        player->UpdateObjectVisibility(true);
        // Nor may the ship to Ratchet lie at the end of the dock, where the scene's ship passes (retail)
        player->GetMap()->SendUpdateTransportVisibility(player);
    }
};

// 202180 - Set Sail: the scene of the ship that leaves. However it ends, the way goes on
class spell_rogue_set_sail_scene : public AuraScript
{
    void HandleRemove(AuraEffect const* /*aurEff*/, AuraEffectHandleModes /*mode*/)
    {
        Player* player = GetTarget()->ToPlayer();
        if (!player || GetTargetApplication()->GetRemoveMode() == AURA_REMOVE_BY_DEATH)
            return;

        player->m_Events.AddEventAtOffset([player]()
        {
            if (player->IsInWorld() && player->IsAlive() && player->GetMapId() == MAP_EASTERN_KINGDOMS
                && player->GetQuestStatus(QUEST_THE_DREADBLADES) == QUEST_STATUS_INCOMPLETE)
                player->CastSpell(player, SPELL_SET_SAIL, true);
        }, 100ms);
    }

    void Register() override
    {
        AfterEffectRemove += AuraEffectRemoveFn(spell_rogue_set_sail_scene::HandleRemove, EFFECT_1, SPELL_AURA_PLAY_SCENE, AURA_EFFECT_HANDLE_REAL);
    }
};

// 201475 - Set Sail. Its effect takes the player into a dungeon of the dungeon finder, which the core does not do: the place is the one
// the spell has in `spell_target_position`
class spell_rogue_set_sail : public SpellScript
{
    void HandleTeleport(SpellEffIndex effIndex)
    {
        if (Player* player = GetHitPlayer())
            if (SpellTargetPosition const* destination = sSpellMgr->GetSpellTargetPosition(GetSpellInfo()->Id, effIndex))
                player->TeleportTo(*destination);
    }

    void Register() override
    {
        OnEffectHitTarget += SpellEffectFn(spell_rogue_set_sail::HandleTeleport, EFFECT_0, SPELL_EFFECT_TELEPORT_TO_LFG_DUNGEON);
    }
};

// 208004 - Bomb!: DeGauza's bomb goes off after 4 s
class spell_degauza_bomb : public AuraScript
{
    void HandlePeriodic(AuraEffect const* /*aurEff*/)
    {
        Unit* bomb = GetTarget();
        bomb->CastSpell(bomb, SPELL_BOMB_EXPLOSION, true);
        if (Creature* creature = bomb->ToCreature())
            creature->DespawnOrUnsummon(1s);
    }

    void Register() override
    {
        OnEffectPeriodic += AuraEffectPeriodicFn(spell_degauza_bomb::HandlePeriodic, EFFECT_0, SPELL_AURA_PERIODIC_DUMMY);
    }
};

// 201690 - Explosion of a land mine: Tethys owns up to them after the first one
class spell_dreadblades_land_mine : public SpellScript
{
    void HandleHit(SpellEffIndex /*effIndex*/)
    {
        if (Player* player = GetHitPlayer())
            if (InstanceScript* instance = player->GetInstanceScript())
                instance->SetData(DATA_MINE_HIT, 1);
    }

    void Register() override
    {
        OnEffectHitTarget += SpellEffectFn(spell_dreadblades_land_mine::HandleHit, EFFECT_0, SPELL_EFFECT_SCHOOL_DAMAGE);
    }
};

// 201871 - Bloodsail Bombardment: the guns take aim, and fire 8 s later. The core would let the triggered 201856 skip its cast time
class spell_bloodsail_bombardment_aim : public SpellScript
{
    void HandleAim(SpellEffIndex effIndex)
    {
        PreventHitDefaultEffect(effIndex);

        Unit* guns = GetCaster();
        WorldLocation const* aim = GetExplTargetDest();
        if (!guns || !aim)
            return;

        guns->m_Events.AddEventAtOffset([guns, place = aim->GetPosition()]()
        {
            guns->CastSpell(place, SPELL_BLOODSAIL_BOMBARDMENT, true);
        }, 8s);
    }

    void Register() override
    {
        OnEffectLaunch += SpellEffectFn(spell_bloodsail_bombardment_aim::HandleAim, EFFECT_1, SPELL_EFFECT_TRIGGER_SPELL);
    }
};

// 208226 - Musket Barrage: "Selected for Musket Barrage, hide!" She aims for 8 s and fires once (retail); a pillar between them stops the shot
class spell_eliza_musket_barrage : public AuraScript
{
    // The data has no spell for the ticks
    void HandlePeriodic(AuraEffect const* /*aurEff*/)
    {
        PreventDefaultAction();
    }

    void HandleRemove(AuraEffect const* /*aurEff*/, AuraEffectHandleModes /*mode*/)
    {
        if (GetTargetApplication()->GetRemoveMode() != AURA_REMOVE_BY_EXPIRE)
            return;
        Unit* eliza = GetCaster();
        if (eliza && eliza->IsAlive() && eliza->IsWithinLOSInMap(GetTarget()))
            // Not cast directly: the client raises her launcher on the packet of the cast's start, which retail sends
            eliza->CastSpell(GetTarget(), SPELL_MUSKET_BARRAGE_SHOT, TriggerCastFlags(TRIGGERED_FULL_MASK & ~TRIGGERED_CAST_DIRECTLY));
    }

    void Register() override
    {
        OnEffectPeriodic += AuraEffectPeriodicFn(spell_eliza_musket_barrage::HandlePeriodic, EFFECT_0, SPELL_AURA_PERIODIC_TRIGGER_SPELL);
        AfterEffectRemove += AuraEffectRemoveFn(spell_eliza_musket_barrage::HandleRemove, EFFECT_0, SPELL_AURA_PERIODIC_TRIGGER_SPELL, AURA_EFFECT_HANDLE_REAL);
    }
};

// 202182 - The Dreadblades. SPELL_EFFECT_FORCE_EQUIP_ITEM does nothing in the core; the second blade follows the first
class spell_rogue_wield_the_dreadblades : public SpellScript
{
    void HandleEquip(SpellEffIndex /*effIndex*/)
    {
        Player* player = GetHitPlayer();
        if (!player)
            return;

        Item* item = player->GetItemByEntry(ITEM_THE_DREADBLADES);
        if (!item || item->IsEquipped())
            return;

        uint8 const bag = item->GetBagSlot();
        uint8 const slot = item->GetSlot();
        player->SwapItem(item->GetPos(), (INVENTORY_SLOT_BAG_0 << 8) | EQUIPMENT_SLOT_MAINHAND);
        // SwapItem leaves the second blade behind when the main hand was empty
        if (item->IsEquipped())
            player->EquipChildItem(bag, slot, item);
    }

    void Register() override
    {
        OnEffectHitTarget += SpellEffectFn(spell_rogue_wield_the_dreadblades::HandleEquip, EFFECT_0, SPELL_EFFECT_FORCE_EQUIP_ITEM);
    }
};

// 40849 - The Dreadblades: whoever gives it up inside is put ashore
class quest_the_dreadblades : public QuestScript
{
public:
    quest_the_dreadblades() : QuestScript("quest_the_dreadblades") { }

    void OnQuestStatusChange(Player* player, Quest const* /*quest*/, QuestStatus /*oldStatus*/, QuestStatus newStatus) override
    {
        if (newStatus != QUEST_STATUS_NONE || player->GetMapId() != MAP_DREADBLADES)
            return;
        if (WorldSafeLocsEntry const* exit = sWorldSafeLocsStore.LookupEntry(SAFE_LOC_EXIT))
            player->TeleportTo(exit->MapID, exit->Loc.X, exit->Loc.Y, exit->Loc.Z, exit->Facing * float(M_PI) / 180.0f);
    }
};

// "Fly to Dalaran" counts in Dalaran, by the gryphon or by any other way out of the temple
class player_rogue_dreadblades : public PlayerScript
{
public:
    player_rogue_dreadblades() : PlayerScript("player_rogue_dreadblades") { }

    void OnUpdateZone(Player* player, uint32 newZone, uint32 /*newArea*/) override
    {
        if (newZone == ZONE_LEGION_DALARAN && player->GetQuestStatus(QUEST_THE_DREADBLADES) == QUEST_STATUS_INCOMPLETE && HasDreadblades(player))
            player->KilledMonsterCredit(CREDIT_FLY_TO_DALARAN, player->GetGUID());
    }
};
}

void AddSC_instance_dreadblades()
{
    using namespace Dreadblades;
    new instance_dreadblades();
    RegisterCreatureAI(npc_tethys_booty_bay);
    RegisterCreatureAI(npc_corsair_gangway);
    new scene_rogue_set_sail();
    RegisterCreatureAI(npc_tethys_beach);
    RegisterCreatureAI(npc_tethys_ship);
    RegisterCreatureAI(npc_tethys_leaving);
    RegisterCreatureAI(npc_corsair_leaving);
    RegisterCreatureAI(npc_first_mate_degauza);
    RegisterCreatureAI(npc_degauza_bomb);
    RegisterCreatureAI(npc_dread_fleet_crew);
    RegisterCreatureAI(npc_eliza_temple_grounds);
    RegisterCreatureAI(npc_lord_brinebeard);
    RegisterCreatureAI(npc_raging_current);
    RegisterCreatureAI(npc_dread_squallshaper);
    RegisterCreatureAI(npc_dread_admiral_eliza);
    RegisterCreatureAI(npc_bloodsail_gryphon);
    RegisterCreatureAI(npc_bloodsail_gryphon_ridden);
    RegisterGameObjectAI(go_dreadblades_land_mine);
    RegisterGameObjectAI(go_the_dreadblades);
    RegisterGameObjectAI(go_portal_to_karazhan);
    RegisterSpellScript(spell_rogue_set_sail_scene);
    RegisterSpellScript(spell_rogue_the_dreadblades_scene);
    RegisterSpellScript(spell_rogue_set_sail);
    RegisterSpellScript(spell_degauza_bomb);
    RegisterSpellScript(spell_dreadblades_land_mine);
    RegisterSpellScript(spell_bloodsail_bombardment_aim);
    RegisterSpellScript(spell_eliza_musket_barrage);
    RegisterSpellScript(spell_rogue_wield_the_dreadblades);
    new quest_the_dreadblades();
    new player_rogue_dreadblades();
}
