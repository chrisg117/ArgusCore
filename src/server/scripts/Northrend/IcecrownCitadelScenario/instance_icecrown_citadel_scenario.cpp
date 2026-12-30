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

// Map 1480, the death knight's Icecrown Citadel: scenario 901 "The Blades of the Fallen Prince" (Frost artifact,
// quest 38990 The Call of Icecrown). The map shares ICC 631's coordinates; the client's WorldSafeLocs name every
// place the scenario moves the player to. Order, places, spells and times are from a retail sniff (12.1.7.71586)

#include "ScriptMgr.h"
#include "AreaTrigger.h"
#include "AreaTriggerAI.h"
#include "Conversation.h"
#include "Creature.h"
#include "DB2Stores.h"
#include "GameEventSender.h"
#include "GameObject.h"
#include "GameObjectAI.h"
#include "InstanceScenario.h"
#include "InstanceScript.h"
#include "Map.h"
#include "MotionMaster.h"
#include "ObjectAccessor.h"
#include "Player.h"
#include "ScriptedCreature.h"
#include "SharedDefines.h"
#include "SpellAuraEffects.h"
#include "SpellMgr.h"
#include "SpellScript.h"
#include "TaskScheduler.h"
#include "TemporarySummon.h"
#include "WaypointDefines.h"
#include "WaypointManager.h"

#define DataHeader "IcecrownCitadelScenario"

enum IcecrownCitadelScenarioData
{
    MAP_ICECROWN_CITADEL_SCENARIO               = 1480,

    QUEST_THE_CALL_OF_ICECROWN                  = 38990,
    QUEST_OBJECTIVE_INTRO_SCENE                 = 279705,

    SCENARIO_STEP_THE_CALL_OF_THE_NORTH         = 1809,
    SCENARIO_STEP_THE_GATES_ARE_OPEN            = 1973,
    SCENARIO_STEP_SEEK_THE_FRAGMENTS            = 1810,
    SCENARIO_STEP_TRAVEL_TO_THE_FROZEN_THRONE   = 1811,
    SCENARIO_STEP_POWER_OVERWHELMING            = 1812,
    SCENARIO_STEP_THE_PURGE                     = 1814,
    SCENARIO_STEP_THE_HUNGERING_COLD            = 2224,
    SCENARIO_STEP_DEATHS_MARCH                  = 1827,
    SCENARIO_STEP_YOU_HAVE_YOUR_ORDERS          = 2923,

    // Events that move the scenario on and that no spell sends
    GAME_EVENT_OPEN_THE_GATE_TO_ICECROWN        = 47614,
    GAME_EVENT_ENTER_ICECROWN_CITADEL           = 45677,
    GAME_EVENT_THE_PURGE                        = 45607,
    GAME_EVENT_THE_HUNGERING_COLD               = 49193,
    GAME_EVENT_DEATHS_MARCH                     = 45753,
    GAME_EVENT_YOU_HAVE_YOUR_ORDERS             = 54787,

    WORLD_SAFE_LOC_ACHERUS_AREA                 = 5095,
    WORLD_SAFE_LOC_DEATHBRINGERS_RISE           = 5075,
    WORLD_SAFE_LOC_THE_SPIRE_AREA               = 5214,
    WORLD_SAFE_LOC_FROZEN_THRONE_AREA           = 5215,

    // Acherus beside the citadel
    NPC_KNIGHT_OF_THE_EBON_BLADE                = 93471,
    NPC_MINERVA_RAVENSORROW                     = 95900,
    NPC_DAGNAR_STONEBROW                        = 95904,
    NPC_TRANSPORTER_PRESSURE_PLATE              = 100234,
    CONVERSATION_MOGRAINE                       = 3738,
    CONVERSATION_DAGNAR_AND_MINERVA             = 3842,
    PATH_MOGRAINE                               = 14800900,
    DISPLAY_WINGED_STEED                        = 26303,
    SPELL_DEATH_GATE_TO_ACHERUS                 = 187753,
    SPELL_ENTER_ICECROWN_CREDIT                 = 185861,
    SPELL_FROST_DK_ENTRANCE                     = 196966, // conversation 744, "Enter, $n, there is much to be done"
    SPELL_ICECROWN_MOGRAINE_PING                = 188022,
    SPELL_PLATE_PRESSED                         = 193272,

    // The Spire: the freezing corridors
    NPC_FREEZING_WINDS                          = 97275,
    SPELL_FREEZING_BLAST_WARNING                = 191982,
    SPELL_FREEZING_BLAST                        = 191988, // area trigger 4872
    SPELL_FREEZING_BLAST_TOMB                   = 191990,
    SPELL_FREEZING_WINDS_CHANNEL                = 192033,
    SPELL_FREEZING_WINDS                        = 192052, // area trigger 4875
    SPELL_FREEZING_WINDS_PUSH                   = 192037,

    // The Spire's trash
    NPC_SPECTRAL_KNIGHT                         = 94907,
    NPC_PHANTOM_MAGE                            = 94913,
    NPC_ANGUISHED_SOUL                          = 95433,
    NPC_PHANTOM_SWORDSMAN                       = 95434,
    SPELL_FROST_ARMOR                           = 79865,
    SPELL_FROSTBOLT                             = 79858,
    SPELL_ICE_LANCE                             = 79859,
    SPELL_SPECTRAL_SLASH                        = 189288,
    SPELL_WAIL_OF_THE_DEAD                      = 200663,

    // The gargoyle gate
    NPC_STONESKIN_GATEKEEPER                    = 97320,
    NPC_PRESSURE_PLATE                          = 97595,
    GO_SPIRE_PORTCULLIS                         = 244470,
    SPELL_SUBMERGE                              = 192153,
    SPELL_HARDENED                              = 192188,
    SPELL_WAIT_HERE                             = 200484,
    SPELL_WAIT_HERE_2                           = 200593,
    SPELL_CRACKLE                               = 192637,

    // The four souls who hold a fragment each
    NPC_BAELGUN_FLAMEBEARD                      = 93948,
    NPC_HALAHK_THE_DEATHBRINGER                 = 93949,
    NPC_MAGROTH_THE_DEFENDER                    = 93950,
    NPC_GAVINRAD_THE_CRUEL                      = 93951,
    CONVERSATION_SEEK_THE_FRAGMENTS             = 738,
    CONVERSATION_BAELGUN                        = 740,
    CONVERSATION_HALAHK                         = 741,
    CONVERSATION_MAGROTH                        = 742,
    CONVERSATION_GAVINRAD                       = 743,
    SPELL_THUNDERCLAP                           = 81140,
    SPELL_WHIRLWIND                             = 192647,
    SPELL_AVATAR                                = 19135,
    SPELL_HOLY_SHOCK                            = 79961,
    SPELL_HOLY_LIGHT                            = 192648,
    SPELL_AVENGING_WRATH                        = 195272,
    SPELL_CONSECRATION                          = 200679, // area trigger 5663
    SPELL_CONSECRATION_DAMAGE                   = 200678,
    SPELL_AVENGERS_SHIELD_RAISE                 = 200671, // area trigger 5662
    SPELL_AVENGERS_SHIELD                       = 200669,
    SPELL_BLESSING_OF_KINGS                     = 79968,
    SPELL_HAMMER_OF_WRATH                       = 79971,

    // From the Spire to the throne
    NPC_TELEPORTER                              = 95416,
    DISPLAY_TELEPORTER                          = 21342,
    SPELL_TELEPORT_TO_THRONE                    = 185869, // teleports to the Frozen Throne and sends event 45597 (step 1811)

    // The hilt of Frostmourne. Its click casts Forging, whose 4 s cast 186253 sends event 45692 as the fragments are forged
    GO_HILT_OF_FROSTMOURNE                      = 242502,
    CONVERSATION_BEHOLD_THE_HILT                = 751,
    ANIM_KIT_HILT_AT_REST                       = 5836,
    ANIM_KIT_HILT_AWAKENS                       = 11632,
    SPELL_FORGING                               = 186264,
    SPELL_FROST_DK_THRONE_1                     = 196999, // conversation 749, "It is done..." / "...purge them"
    SPELL_RETRIEVING_THE_TWIN_BLADES            = 186203, // force-casts 186202, which sends event 45608 (step 1812)

    // The Purge, inside Frostmourne
    NPC_BLADES_OF_THE_FALLEN_PRINCE             = 100577, // spell click 197962: into the blade
    NPC_ECHO_OF_ARTHAS                          = 93963,
    NPC_ECHO_OF_NERZHUL                         = 94982,
    NPC_ICEFALLEN_GEIST                         = 95321,
    NPC_ENRAGED_ZOMBIE                          = 95323,
    NPC_MINDLESS_GHOUL                          = 95324,
    NPC_RAZOR_ICE                               = 95622,
    SPELL_SHADOW_STRIKE_FIRST                   = 189641,
    SPELL_SHADOW_STRIKE                         = 189537,
    SPELL_RAZOR_ICE                             = 189445,
    SPELL_RAZOR_ICE_TRAP                        = 189487, // area trigger 4589
    SPELL_RAZOR_ICE_HIT                         = 189510,
    SPELL_CANCEL_CHANNELING                     = 164393,
    SPELL_DIVINE_SHIELD                         = 189679,
    SPELL_DARK_PACT                             = 200816,
    SPELL_EMPOWER_FROSTMOURNE                   = 189034,
    SPELL_VOIDSTEP                              = 200719, // to one of six spots (spell_target_position)
    SPELL_VOID_BARRAGE                          = 200694, // area triggers 5664
    SPELL_VOID_BARRAGE_HIT                      = 200697,
    SPELL_DEAD_SPAWN                            = 189057,
    SPELL_MERGE_GEIST                           = 189060, // heals Arthas 2%
    SPELL_MERGE_ZOMBIE                          = 189065, // 50%
    SPELL_MERGE_GHOUL                           = 189066, // 10%
    SPELL_SHADOWY_SUICIDE                       = 97013,
    SPELL_TELEPORT_PLAYERS_ON_VICTORY           = 186426,

    // The blades on the throne
    GO_BLADES_OF_THE_FALLEN_PRINCE              = 247386,
    ITEM_BLADES_OF_THE_FALLEN_PRINCE            = 128292,
    SPELL_LOOTING_THE_BLADES                    = 190435, // scene 1071 and a root, 9 s
    SPELL_BLADE_CREDIT                          = 197092, // the quest's objective, and conversation 750

    // The Lich King's blessing at his seat, his orders and the waygate to Acherus
    GO_ACHERUS_WAYGATE                          = 242469,
    SPELL_FROST_DK_COMPLETE_2                   = 197063, // conversation 752, the sigil
    SPELL_MARK_OF_THE_LICH_KING                 = 191295,
    SPELL_FROST_DK_COMPLETE_3                   = 197065, // conversation 753, the Broken Isles

    ACTION_GATEKEEPER_LIFT_OFF                  = 1,
    ACTION_HILT_ARRIVAL,
    ACTION_HILT_FORGED,
    ACTION_NERZHUL_JOINS,
    ACTION_NERZHUL_WITHDRAWS,
    ACTION_NERZHUL_CURSES,
    ACTION_THE_DEAD_FALL,

    DATA_GATEKEEPER_STATE                       = 1
};

enum IcecrownCitadelScenarioTexts
{
    // Everyone who speaks at the pull
    SAY_AGGRO                                   = 0,

    SAY_SOUL_DEATH                              = 1,
    SAY_BAELGUN_MURADIN                         = 2,

    EMOTE_GARGOYLES_LIFT_OFF                    = 0,

    SAY_ARTHAS_ANY_CURSE                        = 0,
    SAY_ARTHAS_INTRUDER                         = 1,
    SAY_ARTHAS_NOTHING_WILL_STAND               = 2,
    SAY_ARTHAS_ICY_CHILL                        = 3,
    SAY_ARTHAS_THE_DARKNESS                     = 4,
    SAY_ARTHAS_ROAR                             = 5,
    SAY_ARTHAS_DEATH                            = 6,

    SAY_NERZHUL_TAKE_UP_THE_BLADE               = 0,
    SAY_NERZHUL_HOW_DARE_YOU                    = 1,
    SAY_NERZHUL_LET_THE_DARKNESS                = 2,
    EMOTE_NERZHUL_CULL_THE_SCOURGE              = 3,
    SAY_NERZHUL_CURSE_YOU                       = 4
};

static constexpr Milliseconds SendBackDelay = 2s;
static constexpr Milliseconds ScenarioCheck = 500ms;
static constexpr Milliseconds MograineWait = 7s;
static constexpr Milliseconds DagnarWait = 3s;
static constexpr Milliseconds SpireLineDelay = 1s;
static constexpr Milliseconds ThroneLineDelay = 2500ms;
static constexpr float PlateSearchRange = 15.0f;
static constexpr float GargoyleGateRange = 60.0f;
static constexpr float PressurePlateRadius = 6.0f;
static constexpr float FreezingBlastWallRange = 13.0f; // from a trigger on the floor to those in the walls beside it
static constexpr float ThroneSearchRange = 60.0f;
static constexpr float LichKingSeatRange = 6.5f;
static constexpr float PurgeSearchRange = 100.0f;
static constexpr float InsideFrostmourneMinZ = 1000.0f; // the throne lies at 840, the room inside the blade at 1050
static constexpr uint32 HalahkMana = 1534;

static constexpr Position TeleporterSpot     = { 4357.63f, 2770.24f, 356.14f, 0.0f };
static constexpr Position TwinBladesSpot     = { 504.49f, -2124.41f, 841.36f, 0.23f };
static constexpr Position LootableBladesSpot = { 504.06772f, -2124.2432f, 840.94855f, 5.7309074f };
static constexpr Position LichKingSeat       = { 426.43f, -2123.81f, 864.89f };
static constexpr Position AcherusWaygateSpot = { 429.03f, -2118.35f, 864.87f, 2.14f };

static constexpr Position DagnarTop          = { -601.0f, 2214.1f, 550.7f };
static constexpr Position MinervaTop         = { -600.2f, 2214.2f, 550.7f };

static constexpr Position ArthasSpawn        = { 513.96f, -2523.07f, 1049.95f, 0.01f };
static constexpr Position ArthasWalkOut      = { 504.38f, -2524.76f, 1050.0f };
static constexpr Position ArthasDarkPact     = { 521.11f, -2523.13f, 1050.0f };
static constexpr Position NerzhulSpawn       = { 519.56f, -2515.19f, 1049.95f, 4.03f };
static constexpr Position NerzhulDarkPact    = { 518.12f, -2515.12f, 1050.0f };

static uint32 GetStepId(Map const* map)
{
    InstanceMap const* instance = map->ToInstanceMap();
    InstanceScenario const* scenario = instance ? instance->GetInstanceScenario() : nullptr;
    return scenario && scenario->GetStep() ? scenario->GetStep()->ID : 0;
}

static bool IsOnStep(Map const* map, uint32 stepId)
{
    return GetStepId(map) == stepId;
}

// WorldSafeLocs keep their facing in degrees
static void TeleportToSafeLoc(Player* player, uint32 worldSafeLocId)
{
    if (WorldSafeLocsEntry const* loc = sWorldSafeLocsStore.LookupEntry(worldSafeLocId))
        player->NearTeleportTo(loc->Loc.X, loc->Loc.Y, loc->Loc.Z, loc->Facing * float(M_PI) / 180.0f);
}

// Only a death knight on The Call of Icecrown belongs here (a login inside after the quest, or a GM's `go`). Taking the
// blades completes the quest's objectives, and the scenario's last steps still follow, so a complete quest belongs too
static bool BelongsInTheScenario(Player const* player)
{
    if (player->GetClass() != CLASS_DEATH_KNIGHT)
        return false;

    QuestStatus const status = player->GetQuestStatus(QUEST_THE_CALL_OF_ICECROWN);
    return status == QUEST_STATUS_INCOMPLETE || status == QUEST_STATUS_COMPLETE;
}

// The player is still in the scenario, on the given step
static bool IsInTheScenarioOnStep(Player const* player, uint32 stepId)
{
    return player->IsInWorld() && player->GetMapId() == MAP_ICECROWN_CITADEL_SCENARIO && BelongsInTheScenario(player)
        && IsOnStep(player->GetMap(), stepId);
}

static bool IsInsideFrostmourne(WorldObject const* object)
{
    return object->GetPositionZ() > InsideFrostmourneMinZ;
}

static void StartConversation(Player* player, uint32 conversationId)
{
    Conversation::CreateConversation(conversationId, player, *player, player->GetGUID());
}

// Said once the player stands where a teleport within the map takes them
static void StartConversationAfter(Player* player, uint32 conversationId, uint32 stepId, Milliseconds delay)
{
    player->m_Events.AddEventAtOffset([player, conversationId, stepId]
    {
        if (IsInTheScenarioOnStep(player, stepId))
            StartConversation(player, conversationId);
    }, delay);
}

static void CastTriggered(Player* player, uint32 spellId)
{
    player->CastSpell(player, spellId, CastSpellExtraArgsInit{ .TriggerFlags = TRIGGERED_FULL_MASK });
}

static GameObject* SummonObject(Player* player, uint32 entry, Position const& pos)
{
    return player->SummonGameObject(entry, pos, QuaternionData::fromEulerAnglesZYX(pos.GetOrientation(), 0.0f, 0.0f), 0s);
}

static void TakeWing(Creature* creature)
{
    creature->SetCanFly(true);
    creature->SetDisableGravity(true);
}

// The Lich King speaks of each soul as the player comes near it
struct FragmentSoul
{
    uint32 Entry;
    uint32 Conversation;
    float Range;
};

static constexpr FragmentSoul FragmentSouls[] =
{
    { NPC_BAELGUN_FLAMEBEARD,      CONVERSATION_BAELGUN,  18.0f },
    { NPC_HALAHK_THE_DEATHBRINGER, CONVERSATION_HALAHK,   52.0f },
    { NPC_MAGROTH_THE_DEFENDER,    CONVERSATION_MAGROTH,  42.0f },
    { NPC_GAVINRAD_THE_CRUEL,      CONVERSATION_GAVINRAD, 41.0f },
};

// Knights of the Ebon Blade who cross the sky beside Acherus, each on its own route again and again
struct KnightFlight
{
    uint32 PathId;
    Milliseconds Interval;
    Milliseconds Duration;
};

static constexpr KnightFlight KnightFlights[] =
{
    { 14800910, 45s, 26109ms },
    { 14800911, 54s, 41223ms },
    { 14800912, 68s, 56813ms },
    { 14800913, 86s, 55767ms },
};

// Follows the scenario's step and sets the stage for it. Everything here is read again from the step, the player's place
// and the quest, so a death, a logout or a server hiccup in the middle never leaves the scenario stuck
class instance_icecrown_citadel_scenario : public InstanceMapScript
{
public:
    instance_icecrown_citadel_scenario() : InstanceMapScript("instance_icecrown_citadel_scenario", MAP_ICECROWN_CITADEL_SCENARIO) { }

    struct instance_icecrown_citadel_scenario_InstanceMapScript : public InstanceScript
    {
        instance_icecrown_citadel_scenario_InstanceMapScript(InstanceMap* map) : InstanceScript(map)
        {
            SetHeaders(DataHeader);

            // Where a player who releases after dying comes back: Acherus beside the citadel, then the Spire, then the throne
            SetEntranceLocation(WORLD_SAFE_LOC_ACHERUS_AREA);
        }

        void OnPlayerEnter(Player* player) override
        {
            if (player->IsGameMaster() || BelongsInTheScenario(player))
                return;

            // A teleport during the enter would strand the player on the loading screen: send them back once they stand here
            player->m_Events.AddEventAtOffset([player]
            {
                if (player->GetMapId() != MAP_ICECROWN_CITADEL_SCENARIO || player->IsBeingTeleported() || BelongsInTheScenario(player))
                    return;

                if (SpellTargetPosition const* acherus = sSpellMgr->GetSpellTargetPosition(SPELL_DEATH_GATE_TO_ACHERUS, EFFECT_0))
                    player->TeleportTo(*acherus);
            }, SendBackDelay);
        }

        void Update(uint32 diff) override
        {
            _scheduler.Update(diff);

            _checkTimer += Milliseconds(diff);
            if (_checkTimer < ScenarioCheck)
                return;

            _stepTime += _checkTimer;
            _checkTimer = 0ms;

            Player* player = nullptr;
            for (MapReference const& ref : instance->GetPlayers())
                if (Player* candidate = ref.GetSource(); candidate->IsInWorld() && !candidate->IsBeingTeleported() && BelongsInTheScenario(candidate))
                    player = candidate;
            if (!player)
                return;

            if (uint32 const step = GetStepId(instance); step != _step)
            {
                _step = step;
                _stepTime = 0ms;
                OnStepStarted(player);
            }

            UpdateStep(player);
        }

    private:
        void OnStepStarted(Player* player)
        {
            _scheduler.CancelAll();
            _blessing = false;

            switch (_step)
            {
                case SCENARIO_STEP_THE_CALL_OF_THE_NORTH:
                case SCENARIO_STEP_THE_GATES_ARE_OPEN:
                    for (KnightFlight const& flight : KnightFlights)
                        ScheduleFlight(flight);
                    break;
                case SCENARIO_STEP_SEEK_THE_FRAGMENTS:
                case SCENARIO_STEP_TRAVEL_TO_THE_FROZEN_THRONE:
                    SetEntranceLocation(WORLD_SAFE_LOC_THE_SPIRE_AREA);
                    break;
                case SCENARIO_STEP_POWER_OVERWHELMING:
                case SCENARIO_STEP_THE_PURGE:
                case SCENARIO_STEP_THE_HUNGERING_COLD:
                case SCENARIO_STEP_DEATHS_MARCH:
                case SCENARIO_STEP_YOU_HAVE_YOUR_ORDERS:
                    SetEntranceLocation(WORLD_SAFE_LOC_FROZEN_THRONE_AREA);
                    break;
                default:
                    break;
            }

            if (_step == SCENARIO_STEP_TRAVEL_TO_THE_FROZEN_THRONE)
                if (TempSummon* teleporter = instance->SummonCreature(NPC_TELEPORTER, TeleporterSpot))
                    teleporter->SetDisplayId(DISPLAY_TELEPORTER);

            if (_step == SCENARIO_STEP_POWER_OVERWHELMING)
                if (GameObject* hilt = player->FindNearestGameObject(GO_HILT_OF_FROSTMOURNE, ThroneSearchRange))
                    hilt->AI()->DoAction(ACTION_HILT_ARRIVAL);
        }

        void UpdateStep(Player* player)
        {
            switch (_step)
            {
                case SCENARIO_STEP_SEEK_THE_FRAGMENTS:
                    for (std::size_t i = 0; i < std::size(FragmentSouls); ++i)
                    {
                        if (_soulSpokenOf[i] || !player->IsAlive() || !player->FindNearestCreature(FragmentSouls[i].Entry, FragmentSouls[i].Range))
                            continue;

                        _soulSpokenOf[i] = true;
                        StartConversation(player, FragmentSouls[i].Conversation);
                    }
                    break;
                case SCENARIO_STEP_THE_PURGE:
                    UpdatePurge(player);
                    break;
                case SCENARIO_STEP_THE_HUNGERING_COLD:
                    UpdateHungeringCold(player);
                    break;
                case SCENARIO_STEP_DEATHS_MARCH:
                    UpdateDeathsMarch(player);
                    break;
                case SCENARIO_STEP_YOU_HAVE_YOUR_ORDERS:
                    if (!IsInsideFrostmourne(player) && !player->FindNearestGameObject(GO_ACHERUS_WAYGATE, 2 * ThroneSearchRange))
                        SummonObject(player, GO_ACHERUS_WAYGATE, AcherusWaygateSpot);
                    break;
                default:
                    break;
            }
        }

        // The twin blades wait on the throne for as long as the souls within are not purged; whoever is inside alive meets
        // them from the start, also after a death or a logout in there
        void UpdatePurge(Player* player)
        {
            if (!IsInsideFrostmourne(player))
            {
                if (_stepTime >= 1700ms && !player->FindNearestCreature(NPC_BLADES_OF_THE_FALLEN_PRINCE, 2 * ThroneSearchRange))
                    instance->SummonCreature(NPC_BLADES_OF_THE_FALLEN_PRINCE, TwinBladesSpot);
                return;
            }

            if (player->IsAlive() && !player->FindNearestCreature(NPC_ECHO_OF_ARTHAS, PurgeSearchRange)
                && !player->FindNearestCreature(NPC_ECHO_OF_ARTHAS, PurgeSearchRange, false))
                instance->SummonCreature(NPC_ECHO_OF_ARTHAS, ArthasSpawn);
        }

        void UpdateHungeringCold(Player* player)
        {
            if (IsInsideFrostmourne(player))
            {
                // Ner'zhul has his say first
                if (_stepTime >= 8500ms && player->IsAlive())
                    CastTriggered(player, SPELL_TELEPORT_PLAYERS_ON_VICTORY);
                return;
            }

            if (Creature* blades = player->FindNearestCreature(NPC_BLADES_OF_THE_FALLEN_PRINCE, 2 * ThroneSearchRange))
                blades->DespawnOrUnsummon();

            // Taken now, or already held from an earlier visit
            if (player->HasItemCount(ITEM_BLADES_OF_THE_FALLEN_PRINCE))
            {
                CastTriggered(player, SPELL_LOOTING_THE_BLADES);
                GameEvents::Trigger(GAME_EVENT_THE_HUNGERING_COLD, player, nullptr);
                return;
            }

            if (!player->FindNearestGameObject(GO_BLADES_OF_THE_FALLEN_PRINCE, 2 * ThroneSearchRange))
                SummonObject(player, GO_BLADES_OF_THE_FALLEN_PRINCE, LootableBladesSpot);
        }

        void UpdateDeathsMarch(Player* player)
        {
            if (GameObject* blades = player->FindNearestGameObject(GO_BLADES_OF_THE_FALLEN_PRINCE, 2 * ThroneSearchRange))
                blades->DespawnOrUnsummon();

            if (!player->IsAlive() || player->HasAura(SPELL_LOOTING_THE_BLADES))
                return;

            // The scene of the blades is over
            if (!_bladeCredited)
            {
                _bladeCredited = true;
                CastTriggered(player, SPELL_BLADE_CREDIT);
                return;
            }

            // "Ascend to my throne and receive your charge"
            if (_blessing || player->GetExactDist(LichKingSeat) > LichKingSeatRange)
                return;

            _blessing = true;
            ObjectGuid const guid = player->GetGUID();
            CastTriggered(player, SPELL_FROST_DK_COMPLETE_2);
            _scheduler.Schedule(13700ms, [this, guid](TaskContext const& /*task*/) { ContinueBlessing(guid, SPELL_MARK_OF_THE_LICH_KING); });
            _scheduler.Schedule(27s, [this, guid](TaskContext const& /*task*/) { ContinueBlessing(guid, SPELL_FROST_DK_COMPLETE_3); });
            _scheduler.Schedule(35500ms, [this, guid](TaskContext const& /*task*/)
            {
                Player* blessed = ObjectAccessor::GetPlayer(instance, guid);
                if (blessed && blessed->IsInWorld())
                    GameEvents::Trigger(GAME_EVENT_DEATHS_MARCH, blessed, nullptr);
                else
                    _blessing = false; // gone in the middle: from the start when they come back
            });
        }

        void ContinueBlessing(ObjectGuid const& guid, uint32 spellId) const
        {
            if (Player* player = ObjectAccessor::GetPlayer(instance, guid))
                CastTriggered(player, spellId);
        }

        void ScheduleFlight(KnightFlight const& flight)
        {
            _scheduler.Schedule(2s, 20s, [this, flight](TaskContext task)
            {
                task.Repeat(flight.Interval);

                WaypointPath const* path = sWaypointMgr->GetPath(flight.PathId);
                if (!path || path->Nodes.empty())
                    return;

                WaypointNode const& start = path->Nodes.front();
                if (TempSummon* knight = instance->SummonCreature(NPC_KNIGHT_OF_THE_EBON_BLADE, { start.X, start.Y, start.Z }))
                {
                    TakeWing(knight);
                    knight->Mount(DISPLAY_WINGED_STEED);
                    knight->SetReactState(REACT_PASSIVE);
                    knight->GetMotionMaster()->MovePath(flight.PathId, false);
                    knight->DespawnOrUnsummon(flight.Duration);
                }
            });
        }

        TaskScheduler _scheduler;
        Milliseconds _checkTimer = 0ms;
        Milliseconds _stepTime = 0ms;
        uint32 _step = 0;
        std::array<bool, std::size(FragmentSouls)> _soulSpokenOf = { };
        bool _bladeCredited = false;
        bool _blessing = false;
    };

    InstanceScript* GetInstanceScript(InstanceMap* map) const override
    {
        return new instance_icecrown_citadel_scenario_InstanceMapScript(map);
    }
};

// 95193 - Highlord Darion Mograine, at the landing beside the citadel. Pinged when the player arrives (188022), he tells
// them what lies ahead and walks up the ramp as he speaks. Once per scenario: he stays at the top afterwards
struct npc_icc_scenario_darion_mograine : public ScriptedAI
{
    using ScriptedAI::ScriptedAI;

    void SetGUID(ObjectGuid const& guid, int32 /*id*/) override
    {
        if (!_playerGuid.IsEmpty())
            return;

        _playerGuid = guid;
        if (Player* player = ObjectAccessor::GetPlayer(*me, _playerGuid))
            StartConversation(player, CONVERSATION_MOGRAINE);

        me->m_Events.AddEventAtOffset([this] { me->GetMotionMaster()->MovePath(PATH_MOGRAINE, false); }, MograineWait);
    }

    void WaypointPathEnded(uint32 /*nodeId*/, uint32 /*pathId*/) override
    {
        if (Player* player = ObjectAccessor::GetPlayer(*me, _playerGuid))
            me->SetFacingToObject(player);
    }

private:
    ObjectGuid _playerGuid;
};

// Knights on the wing and the dragonkin of Acherus
struct npc_icc_scenario_airborne : public ScriptedAI
{
    using ScriptedAI::ScriptedAI;

    void InitializeAI() override
    {
        TakeWing(me);
        ScriptedAI::InitializeAI();
    }
};

// On the stairs to the armory: Dagnar scolds Minerva for being late, and both hurry up past the player
struct at_icc_scenario_dagnar_and_minerva : AreaTriggerAI
{
    using AreaTriggerAI::AreaTriggerAI;

    void OnUnitEnter(Unit* unit) override
    {
        Player* player = unit->ToPlayer();
        if (_done || !player || !BelongsInTheScenario(player))
            return;

        _done = true;
        StartConversation(player, CONVERSATION_DAGNAR_AND_MINERVA);
        Hurry(NPC_DAGNAR_STONEBROW, DagnarTop);
        Hurry(NPC_MINERVA_RAVENSORROW, MinervaTop);
    }

private:
    void Hurry(uint32 entry, Position const& top) const
    {
        if (Creature* creature = at->FindNearestCreature(entry, 100.0f))
            creature->m_Events.AddEventAtOffset([creature, top]
            {
                creature->SetWalk(true);
                creature->GetMotionMaster()->MovePoint(0, top);
            }, DagnarWait);
    }

    bool _done = false;
};

// The transporter pad on the lower deck belongs to the map. Stepping onto it opens the gate to Icecrown (step 1's
// criteria is event 47614) and the Lich King bids the player enter; it does not carry them, they walk on to the door
struct at_icc_scenario_scourge_transporter : AreaTriggerAI
{
    using AreaTriggerAI::AreaTriggerAI;

    void OnUnitEnter(Unit* unit) override
    {
        Player* player = unit->ToPlayer();
        if (!player || !BelongsInTheScenario(player) || !IsOnStep(at->GetMap(), SCENARIO_STEP_THE_CALL_OF_THE_NORTH))
            return;

        if (Creature* plate = at->FindNearestCreature(NPC_TRANSPORTER_PRESSURE_PLATE, PlateSearchRange))
            plate->CastSpell(plate, SPELL_PLATE_PRESSED, true);

        // The core passes a game event on to the scenario only for a player who is its source
        GameEvents::Trigger(GAME_EVENT_OPEN_THE_GATE_TO_ICECROWN, player, nullptr);
        CastTriggered(player, SPELL_FROST_DK_ENTRANCE);
    }
};

// Saurfang's door: through it, the player enters the citadel and comes out in the Spire, where the fragments are.
// Before the gate is open (the transporter not used) it does nothing
struct at_icc_scenario_door_to_deathbringers_rise : AreaTriggerAI
{
    using AreaTriggerAI::AreaTriggerAI;

    void OnUnitEnter(Unit* unit) override
    {
        Player* player = unit->ToPlayer();
        if (!player || IsOnStep(at->GetMap(), SCENARIO_STEP_THE_CALL_OF_THE_NORTH))
            return;

        if (IsOnStep(at->GetMap(), SCENARIO_STEP_THE_GATES_ARE_OPEN))
        {
            GameEvents::Trigger(GAME_EVENT_ENTER_ICECROWN_CITADEL, player, nullptr);
            CastTriggered(player, SPELL_ENTER_ICECROWN_CREDIT);
            StartConversationAfter(player, CONVERSATION_SEEK_THE_FRAGMENTS, SCENARIO_STEP_SEEK_THE_FRAGMENTS, SpireLineDelay);
        }

        TeleportToSafeLoc(player, WORLD_SAFE_LOC_DEATHBRINGERS_RISE);
    }
};

// 97237 Freezing Blast: a trigger on the floor of each of the Spire's freezing corridors, and four more in the walls beside
// it that light up just before the blast
struct npc_icc_scenario_freezing_blast : public ScriptedAI
{
    npc_icc_scenario_freezing_blast(Creature* creature) : ScriptedAI(creature)
    {
        me->SetReactState(REACT_PASSIVE);
    }

    void JustAppeared() override
    {
        if (!me->HasStringId("FreezingBlastFloor"))
            return;

        _scheduler.Schedule(1s, [this](TaskContext task)
        {
            std::vector<Creature*> triggers;
            me->GetCreatureListWithEntryInGrid(triggers, me->GetEntry(), FreezingBlastWallRange);
            for (Creature* trigger : triggers)
                if (!trigger->HasStringId("FreezingBlastFloor"))
                    trigger->CastSpell(trigger, SPELL_FREEZING_BLAST_WARNING);

            // The warning's cast takes 1.5 s
            task.Schedule(1800ms, [this](TaskContext const& /*task*/) { DoCastSelf(SPELL_FREEZING_BLAST); });
            task.Repeat(12s, 13400ms);
        });
    }

    void UpdateAI(uint32 diff) override
    {
        _scheduler.Update(diff);
    }

private:
    TaskScheduler _scheduler;
};

// 191988 - Freezing Blast (area trigger 4872): "Frozen in a tomb of ice!"
struct areatrigger_icc_scenario_freezing_blast : AreaTriggerAI
{
    using AreaTriggerAI::AreaTriggerAI;

    void OnUnitEnter(Unit* unit) override
    {
        if (Player* player = unit->ToPlayer())
            CastTriggered(player, SPELL_FREEZING_BLAST_TOMB);
    }
};

// 192052 - Freezing Winds (area trigger 4875): "Freezing Winds push you back"
struct areatrigger_icc_scenario_freezing_winds : AreaTriggerAI
{
    using AreaTriggerAI::AreaTriggerAI;

    void OnUnitEnter(Unit* unit) override
    {
        if (Player* player = unit->ToPlayer())
            CastTriggered(player, SPELL_FREEZING_WINDS_PUSH);
    }

    void OnUnitExit(Unit* unit) override
    {
        unit->RemoveAurasDueToSpell(SPELL_FREEZING_WINDS_PUSH);
    }
};

// 192033 - Freezing Winds: the Phantom Mage at the end of a side corridor keeps the wind up for as long as it channels
class spell_icc_scenario_freezing_winds_channel : public AuraScript
{
    void HandleApply(AuraEffect const* /*aurEff*/, AuraEffectHandleModes /*mode*/)
    {
        GetTarget()->CastSpell(GetTarget(), SPELL_FREEZING_WINDS, true);
    }

    void HandleRemove(AuraEffect const* /*aurEff*/, AuraEffectHandleModes /*mode*/)
    {
        GetTarget()->RemoveAreaTrigger(SPELL_FREEZING_WINDS);
    }

    void Register() override
    {
        AfterEffectApply += AuraEffectApplyFn(spell_icc_scenario_freezing_winds_channel::HandleApply, EFFECT_0, SPELL_AURA_DUMMY, AURA_EFFECT_HANDLE_REAL);
        AfterEffectRemove += AuraEffectRemoveFn(spell_icc_scenario_freezing_winds_channel::HandleRemove, EFFECT_0, SPELL_AURA_DUMMY, AURA_EFFECT_HANDLE_REAL);
    }
};

// 192037 - Freezing Winds: every 0.3 s a gust towards the corridor's entrance (west). How strong is not known
class spell_icc_scenario_freezing_winds_push : public AuraScript
{
    void HandlePeriodic(AuraEffect const* /*aurEff*/)
    {
        PreventDefaultAction();
        Position origin = GetTarget()->GetPosition();
        origin.m_positionX += 5.0f;
        GetTarget()->KnockbackFrom(origin, 6.0f, 1.0f);
    }

    void Register() override
    {
        OnEffectPeriodic += AuraEffectPeriodicFn(spell_icc_scenario_freezing_winds_push::HandlePeriodic, EFFECT_0, SPELL_AURA_PERIODIC_DUMMY);
    }
};

enum FragmentSoulEvents
{
    EVENT_THUNDERCLAP = 1,
    EVENT_WHIRLWIND,
    EVENT_AVATAR,
    EVENT_MURADIN,
    EVENT_HOLY_SHOCK,
    EVENT_HOLY_LIGHT,
    EVENT_AVENGING_WRATH,
    EVENT_CONSECRATION,
    EVENT_AVENGERS_SHIELD_RAISE,
    EVENT_AVENGERS_SHIELD,
    EVENT_HAMMER_OF_WRATH
};

// 93948 Baelgun Flamebeard, 93949 Halahk the Deathbringer, 93950 Magroth the Defender, 93951 Gavinrad the Cruel: souls
// freed from Frostmourne, each beside a fragment of the blade. The fragments are free to take whether they live or not
struct npc_icc_scenario_fragment_soul : public ScriptedAI
{
    using ScriptedAI::ScriptedAI;

    void JustAppeared() override
    {
        ScriptedAI::JustAppeared();

        // His mana is small and never comes back (no UNIT_FLAG2_REGENERATE_POWER): in a long fight he runs dry
        if (me->GetEntry() == NPC_HALAHK_THE_DEATHBRINGER)
        {
            me->SetMaxPower(POWER_MANA, HalahkMana);
            me->SetPower(POWER_MANA, HalahkMana);
        }
    }

    void Reset() override
    {
        _events.Reset();
        _whirlwinds = 0;
    }

    void JustEngagedWith(Unit* /*who*/) override
    {
        Talk(SAY_AGGRO);

        switch (me->GetEntry())
        {
            case NPC_BAELGUN_FLAMEBEARD:
                _events.ScheduleEvent(EVENT_THUNDERCLAP, 4s);
                _events.ScheduleEvent(EVENT_WHIRLWIND, 6500ms);
                _events.ScheduleEvent(EVENT_MURADIN, 54s);
                break;
            case NPC_HALAHK_THE_DEATHBRINGER:
                _events.ScheduleEvent(EVENT_HOLY_SHOCK, 1s);
                _events.ScheduleEvent(EVENT_HOLY_LIGHT, 13s);
                _events.ScheduleEvent(EVENT_AVENGING_WRATH, 69s, 173s);
                break;
            case NPC_MAGROTH_THE_DEFENDER:
                _events.ScheduleEvent(EVENT_CONSECRATION, 1s, 3s);
                _events.ScheduleEvent(EVENT_AVENGERS_SHIELD_RAISE, 6s);
                break;
            case NPC_GAVINRAD_THE_CRUEL:
                _events.ScheduleEvent(EVENT_HAMMER_OF_WRATH, 5500ms);
                break;
            default:
                break;
        }
    }

    void JustDied(Unit* /*killer*/) override
    {
        Talk(SAY_SOUL_DEATH);
    }

    void UpdateAI(uint32 diff) override
    {
        if (!UpdateVictim())
        {
            if (me->GetEntry() == NPC_MAGROTH_THE_DEFENDER && !me->HasAura(SPELL_BLESSING_OF_KINGS))
                DoCastSelf(SPELL_BLESSING_OF_KINGS);
            return;
        }

        _events.Update(diff);
        if (me->HasUnitState(UNIT_STATE_CASTING))
            return;

        while (uint32 eventId = _events.ExecuteEvent())
        {
            switch (eventId)
            {
                case EVENT_THUNDERCLAP:
                    DoCastSelf(SPELL_THUNDERCLAP);
                    _events.Repeat(16s, 35s);
                    break;
                case EVENT_WHIRLWIND:
                    DoCastSelf(SPELL_WHIRLWIND);
                    if (++_whirlwinds % 2 == 0)
                        _events.ScheduleEvent(EVENT_AVATAR, 6s);
                    _events.Repeat(15800ms);
                    break;
                case EVENT_AVATAR:
                    DoCastSelf(SPELL_AVATAR);
                    break;
                case EVENT_MURADIN:
                    Talk(SAY_BAELGUN_MURADIN);
                    break;
                case EVENT_HOLY_SHOCK:
                    DoCastVictim(SPELL_HOLY_SHOCK);
                    _events.Repeat(13s, 16s);
                    break;
                case EVENT_HOLY_LIGHT:
                    if (me->HealthAbovePct(70))
                    {
                        _events.Repeat(2s);
                        break;
                    }
                    DoCastSelf(SPELL_HOLY_LIGHT);
                    _events.Repeat(22s, 60s);
                    break;
                case EVENT_AVENGING_WRATH:
                    DoCastSelf(SPELL_AVENGING_WRATH);
                    _events.Repeat(90s, 123s);
                    break;
                case EVENT_CONSECRATION:
                    DoCastSelf(SPELL_CONSECRATION);
                    _events.Repeat(24s, 27s);
                    break;
                case EVENT_AVENGERS_SHIELD_RAISE:
                    DoCastVictim(SPELL_AVENGERS_SHIELD_RAISE);
                    _events.ScheduleEvent(EVENT_AVENGERS_SHIELD, 1600ms);
                    _events.Repeat(9600ms);
                    break;
                case EVENT_AVENGERS_SHIELD:
                    DoCastVictim(SPELL_AVENGERS_SHIELD);
                    break;
                case EVENT_HAMMER_OF_WRATH:
                    DoCastVictim(SPELL_HAMMER_OF_WRATH);
                    _events.Repeat(10900ms);
                    break;
                default:
                    break;
            }

            if (me->HasUnitState(UNIT_STATE_CASTING))
                return;
        }
    }

private:
    EventMap _events;
    uint32 _whirlwinds = 0;
};

// 200679 - Consecration (area trigger 5663): burns whoever stands in it
struct areatrigger_icc_scenario_consecration : AreaTriggerAI
{
    using AreaTriggerAI::AreaTriggerAI;

    void OnUnitEnter(Unit* unit) override
    {
        if (Unit* caster = at->GetCaster())
            if (unit->IsPlayer())
                caster->CastSpell(unit, SPELL_CONSECRATION_DAMAGE, true);
    }

    void OnUnitExit(Unit* unit) override
    {
        unit->RemoveAurasDueToSpell(SPELL_CONSECRATION_DAMAGE, at->GetCasterGuid());
    }
};

enum SpireTrashEvents
{
    EVENT_FROSTBOLT = 1,
    EVENT_ICE_LANCE,
    EVENT_SPECTRAL_SLASH,
    EVENT_WAIL_OF_THE_DEAD
};

// The Spire's trash between the fragments: Phantom Mages and Swordsmen at the landing, mounted Spectral Knights on patrol,
// Anguished Souls before Magroth and Gavinrad
struct npc_icc_scenario_spire_trash : public ScriptedAI
{
    using ScriptedAI::ScriptedAI;

    void JustAppeared() override
    {
        ScriptedAI::JustAppeared();
        PrepareMage();
    }

    void JustReachedHome() override
    {
        PrepareMage();
    }

    void Reset() override
    {
        _events.Reset();
    }

    void AttackStart(Unit* who) override
    {
        if (me->GetEntry() == NPC_PHANTOM_MAGE)
            AttackStartCaster(who, 25.0f);
        else
            ScriptedAI::AttackStart(who);
    }

    void JustEngagedWith(Unit* /*who*/) override
    {
        _preparation.CancelAll();

        switch (me->GetEntry())
        {
            case NPC_PHANTOM_MAGE:
                Talk(SAY_AGGRO);
                me->InterruptNonMeleeSpells(true);
                _events.ScheduleEvent(EVENT_FROSTBOLT, 1s);
                break;
            case NPC_PHANTOM_SWORDSMAN:
                Talk(SAY_AGGRO);
                _events.ScheduleEvent(EVENT_SPECTRAL_SLASH, 4s);
                break;
            case NPC_SPECTRAL_KNIGHT:
                _events.ScheduleEvent(EVENT_SPECTRAL_SLASH, 4s);
                break;
            case NPC_ANGUISHED_SOUL:
                Talk(SAY_AGGRO);
                _events.ScheduleEvent(EVENT_WAIL_OF_THE_DEAD, 1s);
                break;
            default:
                break;
        }
    }

    void UpdateAI(uint32 diff) override
    {
        if (!UpdateVictim())
        {
            _preparation.Update(diff);
            return;
        }

        _events.Update(diff);
        if (me->HasUnitState(UNIT_STATE_CASTING))
            return;

        while (uint32 eventId = _events.ExecuteEvent())
        {
            switch (eventId)
            {
                case EVENT_FROSTBOLT:
                    // A 3 s cast, and an Ice Lance right behind it
                    DoCastVictim(SPELL_FROSTBOLT);
                    _events.ScheduleEvent(EVENT_ICE_LANCE, 3700ms);
                    _events.Repeat(5500ms);
                    break;
                case EVENT_ICE_LANCE:
                    DoCastVictim(SPELL_ICE_LANCE);
                    break;
                case EVENT_SPECTRAL_SLASH:
                    DoCastVictim(SPELL_SPECTRAL_SLASH);
                    _events.Repeat(11s);
                    break;
                case EVENT_WAIL_OF_THE_DEAD:
                    DoCastVictim(SPELL_WAIL_OF_THE_DEAD);
                    _events.Repeat(2400ms);
                    break;
                default:
                    break;
            }

            if (me->HasUnitState(UNIT_STATE_CASTING))
                return;
        }
    }

private:
    void PrepareMage()
    {
        if (me->GetEntry() != NPC_PHANTOM_MAGE)
            return;

        _preparation.CancelAll();
        _preparation.Schedule(1s, [this](TaskContext task)
        {
            DoCastSelf(SPELL_FROST_ARMOR);
            task.Schedule(1200ms, [this](TaskContext const& /*task*/)
            {
                if (me->FindNearestCreature(NPC_FREEZING_WINDS, 15.0f))
                    DoCast(SPELL_FREEZING_WINDS_CHANNEL);
            });
        });
    }

    EventMap _events;
    TaskScheduler _preparation;
};

static void SetSpirePortcullis(WorldObject const* searcher, bool open)
{
    if (GameObject* portcullis = searcher->FindNearestGameObject(GO_SPIRE_PORTCULLIS, GargoyleGateRange))
        portcullis->SetGoState(open ? GO_STATE_ACTIVE : GO_STATE_READY);
}

enum GatekeeperState : uint32
{
    GATEKEEPER_ON_ITS_PLATE,
    GATEKEEPER_FIGHTING,
    GATEKEEPER_HARDENED,
    GATEKEEPER_SHATTERED
};

// 97320 Stoneskin Gatekeeper: two gargoyles asleep on the pressure plates before Baelgun. Roused (see
// at_icc_scenario_gargoyle_gate) they attack; beaten down they harden into whole, unbreakable stone that never moves by
// itself again but can still be pulled. With a stone on each plate both crackle away and the portcullis opens
struct npc_icc_scenario_stoneskin_gatekeeper : public ScriptedAI
{
    using ScriptedAI::ScriptedAI;

    void JustAppeared() override
    {
        SettleDown();
    }

    void JustReachedHome() override
    {
        // The death knight died or left: back on the plate, and the way stays open for another try
        SettleDown();
        SetSpirePortcullis(me, true);
    }

    uint32 GetData(uint32 id) const override
    {
        return id == DATA_GATEKEEPER_STATE ? _state : 0;
    }

    void SetGUID(ObjectGuid const& guid, int32 id) override
    {
        if (id != ACTION_GATEKEEPER_LIFT_OFF || _state != GATEKEEPER_ON_ITS_PLATE)
            return;

        _state = GATEKEEPER_FIGHTING;
        _scheduler.CancelAll();
        me->InterruptNonMeleeSpells(false);
        me->RemoveAurasDueToSpell(SPELL_SUBMERGE);
        me->SetImmuneToPC(false);
        me->SetReactState(REACT_AGGRESSIVE);
        if (Player* player = ObjectAccessor::GetPlayer(*me, guid))
            AttackStart(player);
    }

    void DamageTaken(Unit* /*attacker*/, uint32& damage, DamageEffectType /*damageType*/, SpellInfo const* /*spellInfo*/) override
    {
        if (damage < me->GetHealth())
            return;

        damage = me->GetHealth() - 1;
        if (_state == GATEKEEPER_FIGHTING)
            Harden();
    }

    void UpdateAI(uint32 diff) override
    {
        _scheduler.Update(diff);

        switch (_state)
        {
            case GATEKEEPER_HARDENED:
                // Stone does not walk home when the fight is over: it waits for as long as somebody is there to move it
                if (!me->SelectNearestPlayer(GargoyleGateRange))
                {
                    _state = GATEKEEPER_ON_ITS_PLATE;
                    me->InterruptNonMeleeSpells(true);
                    me->RemoveAurasDueToSpell(SPELL_HARDENED);
                    EnterEvadeMode(EvadeReason::NoHostiles);
                    break;
                }

                // The two seconds of its cast can be interrupted
                if (!me->HasAura(SPELL_HARDENED) && !me->HasUnitState(UNIT_STATE_CASTING))
                    DoCastSelf(SPELL_HARDENED);

                UpdatePlate();
                break;
            case GATEKEEPER_FIGHTING:
                UpdateVictim();
                break;
            default:
                break;
        }
    }

    void EnterEvadeMode(EvadeReason why) override
    {
        if (_state != GATEKEEPER_HARDENED && _state != GATEKEEPER_SHATTERED)
            ScriptedAI::EnterEvadeMode(why);
    }

    void Shatter()
    {
        _state = GATEKEEPER_SHATTERED;
        DoCastSelf(SPELL_CRACKLE, true);
        me->CombatStop();
        me->SetUninteractible(true);
        me->DespawnOrUnsummon(5s);
    }

    ObjectGuid const& GetPlate() const { return _plate; }

private:
    void SettleDown()
    {
        _state = GATEKEEPER_ON_ITS_PLATE;
        _plate.Clear();
        me->RemoveAurasDueToSpell(SPELL_HARDENED);
        me->SetReactState(REACT_PASSIVE);
        me->SetImmuneToPC(true);
        _scheduler.CancelAll();
        _scheduler.Schedule(7s, [this](TaskContext const& /*task*/) { DoCastSelf(SPELL_SUBMERGE); });
    }

    npc_icc_scenario_stoneskin_gatekeeper* GetOther() const
    {
        std::vector<Creature*> gatekeepers;
        me->GetCreatureListWithEntryInGrid(gatekeepers, NPC_STONESKIN_GATEKEEPER, GargoyleGateRange);
        for (Creature* gatekeeper : gatekeepers)
            if (gatekeeper != me)
                return CAST_AI(npc_icc_scenario_stoneskin_gatekeeper, gatekeeper->AI());
        return nullptr;
    }

    void Harden()
    {
        _state = GATEKEEPER_HARDENED;
        me->AttackStop();
        me->SetReactState(REACT_PASSIVE);
        me->GetMotionMaster()->Clear();
        me->StopMoving();

        // Both are stone: the plates light up
        npc_icc_scenario_stoneskin_gatekeeper const* other = GetOther();
        if (!other || other->_state != GATEKEEPER_HARDENED)
            return;

        std::vector<Creature*> plates;
        me->GetCreatureListWithEntryInGrid(plates, NPC_PRESSURE_PLATE, GargoyleGateRange);
        for (Creature* plate : plates)
        {
            plate->CastSpell(plate, SPELL_WAIT_HERE, true);
            if (plate == plates.front())
                plate->CastSpell(plate, SPELL_WAIT_HERE_2, true);
        }
    }

    void UpdatePlate()
    {
        Creature* plate = me->FindNearestCreature(NPC_PRESSURE_PLATE, GargoyleGateRange);
        if (!plate || me->GetExactDist2d(plate) > PressurePlateRadius)
        {
            _plate.Clear();
            return;
        }

        if (_plate == plate->GetGUID())
            return;

        _plate = plate->GetGUID();
        plate->CastSpell(plate, SPELL_PLATE_PRESSED, true);

        npc_icc_scenario_stoneskin_gatekeeper* other = GetOther();
        if (!other || other->_state != GATEKEEPER_HARDENED || other->GetPlate().IsEmpty() || other->GetPlate() == _plate)
            return;

        SetSpirePortcullis(me, true);
        other->Shatter();
        Shatter();
    }

    GatekeeperState _state = GATEKEEPER_ON_ITS_PLATE;
    ObjectGuid _plate;
    TaskScheduler _scheduler;
};

// The corridor before the gargoyle gate: a death knight seeking the fragments wakes the two Gatekeepers, and the
// portcullis behind them slams shut
struct at_icc_scenario_gargoyle_gate : AreaTriggerAI
{
    using AreaTriggerAI::AreaTriggerAI;

    void OnUnitEnter(Unit* unit) override
    {
        Player* player = unit->ToPlayer();
        if (!player || !BelongsInTheScenario(player) || !IsOnStep(at->GetMap(), SCENARIO_STEP_SEEK_THE_FRAGMENTS))
            return;

        std::vector<Creature*> gatekeepers;
        at->GetCreatureListWithEntryInGrid(gatekeepers, NPC_STONESKIN_GATEKEEPER, GargoyleGateRange);
        std::erase_if(gatekeepers, [](Creature const* gatekeeper)
        {
            return !gatekeeper->IsAlive() || gatekeeper->IsInEvadeMode() || gatekeeper->AI()->GetData(DATA_GATEKEEPER_STATE) != GATEKEEPER_ON_ITS_PLATE;
        });
        if (gatekeepers.empty())
            return;

        if (Creature* plate = at->FindNearestCreature(NPC_PRESSURE_PLATE, GargoyleGateRange))
            plate->AI()->Talk(EMOTE_GARGOYLES_LIFT_OFF, player);
        SetSpirePortcullis(at, false);
        for (Creature* gatekeeper : gatekeepers)
            gatekeeper->AI()->SetGUID(player->GetGUID(), ACTION_GATEKEEPER_LIFT_OFF);
    }
};

// The Scourge Teleporter at the heart of the Spire: with the four fragments gathered, a death knight who steps onto it is
// carried to the Frozen Throne. The spell's own event counts the step; before the fragments are in, the pad does nothing
struct at_icc_scenario_spire_teleporter : AreaTriggerAI
{
    using AreaTriggerAI::AreaTriggerAI;

    void OnUnitEnter(Unit* unit) override
    {
        if (Player* player = unit->ToPlayer())
            Carry(player);
    }

    // The fourth fragment may be taken while standing on the pad
    void OnUpdate(uint32 /*diff*/) override
    {
        if (!IsOnStep(at->GetMap(), SCENARIO_STEP_TRAVEL_TO_THE_FROZEN_THRONE))
            return;

        for (ObjectGuid const& guid : at->GetInsideUnits())
            if (Player* player = ObjectAccessor::GetPlayer(*at, guid))
                return Carry(player);
    }

private:
    void Carry(Player* player) const
    {
        if (!BelongsInTheScenario(player) || player->IsBeingTeleported() || !IsOnStep(at->GetMap(), SCENARIO_STEP_TRAVEL_TO_THE_FROZEN_THRONE))
            return;

        CastTriggered(player, SPELL_TELEPORT_TO_THRONE);
        StartConversationAfter(player, CONVERSATION_BEHOLD_THE_HILT, SCENARIO_STEP_POWER_OVERWHELMING, ThroneLineDelay);
    }
};

// 242502 Hilt of Frostmourne, in its ice on the Frozen Throne. An anim kit holds it in its rest pose; once the fragments are
// forged that hold ends and its model plays the whole sequence, from the blade made whole to the twin blades, while the
// Lich King speaks of the souls within
struct go_icc_scenario_hilt_of_frostmourne : public GameObjectAI
{
    using GameObjectAI::GameObjectAI;

    void DoAction(int32 action) override
    {
        if (action == ACTION_HILT_ARRIVAL && !_forging)
        {
            me->SetAnimKitId(ANIM_KIT_HILT_AWAKENS, true);
            me->SetAnimKitId(ANIM_KIT_HILT_AT_REST, false);
        }
    }

    // In place of the goober's own use, which would close again at once
    bool OnGossipHello(Player* player) override
    {
        if (_forging || !IsInTheScenarioOnStep(player, SCENARIO_STEP_POWER_OVERWHELMING))
            return true;

        _forging = true;
        me->SetFlag(GO_FLAG_IN_USE);
        me->SetGoState(GO_STATE_ACTIVE);
        player->CastSpell(player, SPELL_FORGING);

        // Moving breaks the cast
        _scheduler.Schedule(5s, [this](TaskContext const& /*task*/) { Rest(); });
        return true;
    }

    void SetGUID(ObjectGuid const& guid, int32 id) override
    {
        if (id != ACTION_HILT_FORGED || !_forging)
            return;

        _scheduler.CancelAll();
        me->SetFlag(GO_FLAG_NOT_SELECTABLE);
        me->SetAnimKitId(0, false);
        me->SetAnimKitId(ANIM_KIT_HILT_AWAKENS, true);
        if (Player* player = ObjectAccessor::GetPlayer(*me, guid))
            CastTriggered(player, SPELL_FROST_DK_THRONE_1);

        _scheduler.Schedule(2600ms, [this](TaskContext const& /*task*/) { me->SetGoState(GO_STATE_READY); });
        _scheduler.Schedule(24s, [this, guid](TaskContext const& /*task*/)
        {
            Player* player = ObjectAccessor::GetPlayer(*me, guid);
            if (!player || !IsInTheScenarioOnStep(player, SCENARIO_STEP_POWER_OVERWHELMING))
            {
                Rest(); // gone in the middle: to be forged again
                return;
            }

            CastTriggered(player, SPELL_RETRIEVING_THE_TWIN_BLADES);
            me->DespawnOrUnsummon();
        });
    }

    void UpdateAI(uint32 diff) override
    {
        _scheduler.Update(diff);
    }

private:
    void Rest()
    {
        _forging = false;
        me->RemoveFlag(GO_FLAG_IN_USE);
        me->RemoveFlag(GO_FLAG_NOT_SELECTABLE);
        me->SetGoState(GO_STATE_READY);
        me->SetAnimKitId(ANIM_KIT_HILT_AT_REST, false);
    }

    bool _forging = false;
    TaskScheduler _scheduler;
};

// 45692 - sent by 186253 Forging, the 4 s cast the hilt's click starts: the fragments are forged
class event_icc_scenario_fragments_forged : public EventScript
{
public:
    event_icc_scenario_fragments_forged() : EventScript("event_icc_scenario_fragments_forged") { }

    void OnTrigger(WorldObject* /*object*/, WorldObject* invoker, uint32 /*eventId*/) override
    {
        Player* player = Object::ToPlayer(invoker);
        if (!player || !IsInTheScenarioOnStep(player, SCENARIO_STEP_POWER_OVERWHELMING))
            return;

        if (GameObject* hilt = player->FindNearestGameObject(GO_HILT_OF_FROSTMOURNE, ThroneSearchRange))
            hilt->AI()->SetGUID(player->GetGUID(), ACTION_HILT_FORGED);
    }
};

// Where Razor Ice rises: rings around Arthas
struct RazorIceRing
{
    float Distance;
    uint8 Count;
};

static constexpr RazorIceRing RazorIceRings[] = { { 8.0f, 8 }, { 7.0f, 5 }, { 6.0f, 5 }, { 4.0f, 4 } };
static constexpr float RazorIceScatter = 1.0f;

// The dead that Dark Pact calls: when, who and where
struct DarkPactWave
{
    Milliseconds Time;
    uint32 Entry;
    std::array<Position, 6> Spots;
    uint8 Count;
};

static DarkPactWave const DarkPactWaves[] =
{
    { 13400ms, NPC_ICEFALLEN_GEIST, { { {
        { 481.01f, -2523.32f, 1049.95f }, { 481.88f, -2525.56f, 1049.95f }, { 482.10f, -2521.39f, 1049.95f },
        { 479.50f, -2520.40f, 1049.95f }, { 479.60f, -2526.60f, 1049.95f }, { 479.00f, -2523.50f, 1049.95f } } } }, 6 },
    { 19400ms, NPC_MINDLESS_GHOUL,  { { { 488.27f, -2510.28f, 1049.95f } } }, 1 },
    { 28000ms, NPC_ENRAGED_ZOMBIE,  { { { 484.34f, -2523.38f, 1049.95f } } }, 1 },
    { 38900ms, NPC_ICEFALLEN_GEIST, { { {
        { 491.50f, -2503.80f, 1049.95f }, { 493.00f, -2501.80f, 1049.95f }, { 494.60f, -2500.00f, 1049.95f },
        { 496.60f, -2498.60f, 1049.95f }, { 495.80f, -2502.40f, 1049.95f }, { 493.80f, -2504.00f, 1049.95f } } } }, 6 },
    { 49800ms, NPC_MINDLESS_GHOUL,  { { { 488.17f, -2537.98f, 1049.95f } } }, 1 },
    { 56300ms, NPC_ICEFALLEN_GEIST, { { {
        { 481.01f, -2523.32f, 1049.95f }, { 481.88f, -2525.56f, 1049.95f }, { 482.10f, -2521.39f, 1049.95f },
        { 479.50f, -2520.40f, 1049.95f }, { 479.60f, -2526.60f, 1049.95f }, { 479.00f, -2523.50f, 1049.95f } } } }, 6 },
    { 62300ms, NPC_ENRAGED_ZOMBIE,  { { { 484.34f, -2523.38f, 1049.95f } } }, 1 },
};

// 93963 Echo of Arthas Menethil, within the blades. Ner'zhul talks him into taking up the sword again until he notices the
// death knight. At a quarter of his health he makes a Dark Pact: for a minute nothing harms him, and the dead who reach
// him mend him. His death purges the blades (event 45607)
struct npc_icc_scenario_echo_of_arthas : public ScriptedAI
{
    npc_icc_scenario_echo_of_arthas(Creature* creature) : ScriptedAI(creature), _summons(creature) { }

    void JustAppeared() override
    {
        me->SetReactState(REACT_PASSIVE);
        me->SetImmuneToPC(true);
        me->SummonCreature(NPC_ECHO_OF_NERZHUL, NerzhulSpawn);

        _scheduler.Schedule(3s, [this](TaskContext const& /*task*/)
        {
            if (Creature* nerzhul = GetNerzhul())
                nerzhul->AI()->Talk(SAY_NERZHUL_TAKE_UP_THE_BLADE);
        });
        _scheduler.Schedule(10300ms, [this](TaskContext const& /*task*/) { Talk(SAY_ARTHAS_ANY_CURSE); });
        _scheduler.Schedule(20s, [this](TaskContext const& /*task*/)
        {
            if (Player* player = GetPlayer())
                me->SetFacingToObject(player);
            Talk(SAY_ARTHAS_INTRUDER);
        });
        _scheduler.Schedule(28300ms, [this](TaskContext const& /*task*/) { StepForward(); });
    }

    void JustSummoned(Creature* summon) override
    {
        _summons.Summon(summon);
    }

    void SummonedCreatureDespawn(Creature* summon) override
    {
        _summons.Despawn(summon);
    }

    // Nobody left to fight: the memory starts over for whoever comes back (instance script)
    void EnterEvadeMode(EvadeReason /*why*/) override
    {
        _scheduler.CancelAll();
        _summons.DespawnAll();
        me->DespawnOrUnsummon();
    }

    void DamageTaken(Unit* /*attacker*/, uint32& damage, DamageEffectType /*damageType*/, SpellInfo const* /*spellInfo*/) override
    {
        if (_pact != PactState::NotYet)
            return;

        if (me->HealthBelowPctDamaged(25, damage))
        {
            _pact = PactState::Due;
            if (damage >= me->GetHealth())
                damage = me->GetHealth() - 1;
        }
    }

    void JustDied(Unit* /*killer*/) override
    {
        Talk(SAY_ARTHAS_DEATH);
        _summons.DespawnEntry(NPC_RAZOR_ICE);

        me->m_Events.AddEventAtOffset([this]
        {
            Player* player = GetPlayer();
            if (!player || !IsInTheScenarioOnStep(player, SCENARIO_STEP_THE_PURGE))
            {
                EnterEvadeMode(EvadeReason::Other);
                return;
            }

            GameEvents::Trigger(GAME_EVENT_THE_PURGE, player, me);
            if (Creature* nerzhul = GetNerzhul())
                nerzhul->AI()->DoAction(ACTION_NERZHUL_CURSES);
        }, 3900ms);
    }

    void UpdateAI(uint32 diff) override
    {
        if (_pact == PactState::Due)
            MakeDarkPact();

        _scheduler.Update(diff);
        UpdateVictim();
    }

private:
    enum class PactState { NotYet, Due, Made };

    Player* GetPlayer() const
    {
        return me->SelectNearestPlayer(PurgeSearchRange);
    }

    Creature* GetNerzhul() const
    {
        return me->FindNearestCreature(NPC_ECHO_OF_NERZHUL, PurgeSearchRange);
    }

    void StepForward()
    {
        Talk(SAY_ARTHAS_NOTHING_WILL_STAND);
        me->SetImmuneToPC(false);
        me->SetWalk(false);
        me->GetMotionMaster()->MovePoint(0, ArthasWalkOut);

        _scheduler.Schedule(2800ms, [this](TaskContext const& /*task*/) { Engage(); });
        _scheduler.Schedule(3600ms, [this](TaskContext const& /*task*/)
        {
            if (Creature* nerzhul = GetNerzhul())
                nerzhul->AI()->DoAction(ACTION_NERZHUL_JOINS);
        });
        _scheduler.Schedule(5800ms, [this](TaskContext const& /*task*/) { DoCastVictim(SPELL_SHADOW_STRIKE_FIRST); });
        ScheduleRazorIce(15500ms);
    }

    void Engage()
    {
        me->SetReactState(REACT_AGGRESSIVE);
        if (Player* player = GetPlayer(); player && player->IsAlive())
            AttackStart(player);
        if (!me->IsEngaged())
            EnterEvadeMode(EvadeReason::NoHostiles);
    }

    void ScheduleRazorIce(Milliseconds first)
    {
        _razorIces = 0;
        _scheduler.Schedule(first, [this](TaskContext task)
        {
            if (_razorIces++ % 3 == 0)
                Talk(SAY_ARTHAS_ICY_CHILL);

            me->InterruptNonMeleeSpells(true);
            DoCastVictim(SPELL_RAZOR_ICE, true);
            for (RazorIceRing const& ring : RazorIceRings)
                for (uint8 i = 0; i < ring.Count; ++i)
                {
                    float const angle = 2 * float(M_PI) * i / ring.Count;
                    float const distance = ring.Distance + frand(-RazorIceScatter, RazorIceScatter);
                    Position const spot(me->GetPositionX() + distance * std::cos(angle), me->GetPositionY() + distance * std::sin(angle),
                        ArthasDarkPact.GetPositionZ());
                    me->SummonCreature(NPC_RAZOR_ICE, spot, TEMPSUMMON_TIMED_DESPAWN, 30s);
                }

            DoCastVictim(SPELL_SHADOW_STRIKE);
            task.Repeat(20600ms);
        });
    }

    void MakeDarkPact()
    {
        _pact = PactState::Made;
        _scheduler.CancelAll();
        me->InterruptNonMeleeSpells(true);
        DoCastSelf(SPELL_CANCEL_CHANNELING, true);
        DoCastSelf(SPELL_DIVINE_SHIELD, true);
        Talk(SAY_ARTHAS_THE_DARKNESS);
        me->AttackStop();
        me->SetReactState(REACT_PASSIVE);
        me->GetMotionMaster()->Clear();
        me->GetMotionMaster()->MovePoint(0, ArthasDarkPact);
        if (Creature* nerzhul = GetNerzhul())
            nerzhul->AI()->DoAction(ACTION_NERZHUL_WITHDRAWS);

        _scheduler.Schedule(2500ms, [this](TaskContext const& /*task*/)
        {
            Talk(SAY_ARTHAS_ROAR);
            DoCastSelf(SPELL_DARK_PACT);
        });
        for (DarkPactWave const& wave : DarkPactWaves)
            _scheduler.Schedule(wave.Time, [this, &wave](TaskContext const& /*task*/)
            {
                for (uint8 i = 0; i < wave.Count; ++i)
                    me->SummonCreature(wave.Entry, wave.Spots[i]);
            });
        _scheduler.Schedule(68s, [this](TaskContext const& /*task*/) { EndDarkPact(); });
    }

    void EndDarkPact()
    {
        _summons.DoAction(ACTION_THE_DEAD_FALL, [](ObjectGuid const& guid)
        {
            return guid.GetEntry() == NPC_ICEFALLEN_GEIST || guid.GetEntry() == NPC_ENRAGED_ZOMBIE || guid.GetEntry() == NPC_MINDLESS_GHOUL;
        });
        me->InterruptNonMeleeSpells(true);
        me->RemoveAurasDueToSpell(SPELL_DARK_PACT);
        me->RemoveAurasDueToSpell(SPELL_DIVINE_SHIELD);
        ScheduleRazorIce(17s);
        Engage();
    }

    SummonList _summons;
    TaskScheduler _scheduler;
    PactState _pact = PactState::NotYet;
    uint32 _razorIces = 0;
};

// 94982 Echo of Ner'zhul: never to be reached himself. Every 14.6 s he steps through the void to another spot and lets a
// barrage loose from there, until Arthas makes his pact
struct npc_icc_scenario_echo_of_nerzhul : public ScriptedAI
{
    npc_icc_scenario_echo_of_nerzhul(Creature* creature) : ScriptedAI(creature)
    {
        me->SetReactState(REACT_PASSIVE);
        me->SetImmuneToPC(true);
    }

    void EnterEvadeMode(EvadeReason /*why*/) override { }

    void DoAction(int32 action) override
    {
        switch (action)
        {
            case ACTION_NERZHUL_JOINS:
                Talk(SAY_NERZHUL_HOW_DARE_YOU);
                DoCastSelf(SPELL_EMPOWER_FROSTMOURNE, true);
                _scheduler.Schedule(0ms, [this](TaskContext task)
                {
                    // Not DoCast: his channel over Frostmourne would hold it back
                    me->CastSpell(me, SPELL_VOIDSTEP);
                    // A 4 s cast, then 8 s of it
                    task.Schedule(2400ms, [this](TaskContext const& /*task*/)
                    {
                        if (Player* player = me->SelectNearestPlayer(PurgeSearchRange))
                            me->SetFacingToObject(player);
                        me->CastSpell(me, SPELL_VOID_BARRAGE);
                    });
                    task.Repeat(14600ms);
                });
                break;
            case ACTION_NERZHUL_WITHDRAWS:
                _scheduler.CancelAll();
                me->InterruptNonMeleeSpells(true);
                me->RemoveAurasDueToSpell(SPELL_VOID_BARRAGE);
                _scheduler.Schedule(4900ms, [this](TaskContext const& /*task*/) { me->GetMotionMaster()->MovePoint(0, NerzhulDarkPact); });
                _scheduler.Schedule(12s, [this](TaskContext const& /*task*/)
                {
                    Talk(SAY_NERZHUL_LET_THE_DARKNESS);
                    DoCastSelf(SPELL_EMPOWER_FROSTMOURNE, true);
                });
                _scheduler.Schedule(16s, [this](TaskContext const& /*task*/) { Talk(EMOTE_NERZHUL_CULL_THE_SCOURGE); });
                break;
            case ACTION_NERZHUL_CURSES:
                _scheduler.CancelAll();
                me->InterruptNonMeleeSpells(true);
                Talk(SAY_NERZHUL_CURSE_YOU);
                break;
            default:
                break;
        }
    }

    void UpdateAI(uint32 diff) override
    {
        _scheduler.Update(diff);
    }

private:
    TaskScheduler _scheduler;
};

// 200693, 200695 - Void Barrage (area trigger 5664): a bolt that flies 70 yards and throws back whoever it meets
struct areatrigger_icc_scenario_void_barrage : AreaTriggerAI
{
    using AreaTriggerAI::AreaTriggerAI;

    void OnUnitEnter(Unit* unit) override
    {
        if (Unit* caster = at->GetCaster())
            if (unit->IsPlayer() && unit->IsAlive())
                caster->CastSpell(unit->GetPosition(), SPELL_VOID_BARRAGE_HIT, true);
    }
};

// 95622 Razor Ice: a spike that waits for a foot
struct npc_icc_scenario_razor_ice : public ScriptedAI
{
    using ScriptedAI::ScriptedAI;

    void JustAppeared() override
    {
        me->SetReactState(REACT_PASSIVE);
        DoCastSelf(SPELL_RAZOR_ICE_TRAP, true);
    }

    void UpdateAI(uint32 /*diff*/) override { }
};

// 189487 - Razor Ice (area trigger 4589)
struct areatrigger_icc_scenario_razor_ice : AreaTriggerAI
{
    using AreaTriggerAI::AreaTriggerAI;

    void OnUnitEnter(Unit* unit) override
    {
        Unit* caster = at->GetCaster();
        if (!caster || !unit->IsPlayer() || !unit->IsAlive())
            return;

        caster->CastSpell(unit, SPELL_RAZOR_ICE_HIT, true);
        if (Creature* spike = caster->ToCreature())
            spike->DespawnOrUnsummon(500ms);
    }
};

// 95321 Icefallen Geist, 95323 Enraged Zombie, 95324 Mindless Ghoul: they walk to Arthas and pay for his pact. They do not
// fight back
struct npc_icc_scenario_dark_pact_dead : public ScriptedAI
{
    using ScriptedAI::ScriptedAI;

    void JustAppeared() override
    {
        me->SetReactState(REACT_PASSIVE);
        DoCastSelf(SPELL_DEAD_SPAWN, true);
        _scheduler.Schedule(2400ms, [this](TaskContext const& /*task*/)
        {
            me->SetWalk(true);
            me->GetMotionMaster()->MovePoint(POINT_ARTHAS, ArthasDarkPact);
            _scheduler.Schedule(500ms, [this](TaskContext task)
            {
                if (me->FindNearestCreature(NPC_ECHO_OF_ARTHAS, 3.0f))
                    Merge();
                else
                    task.Repeat();
            });
        });
    }

    void EnterEvadeMode(EvadeReason /*why*/) override { }

    void DoAction(int32 action) override
    {
        if (action == ACTION_THE_DEAD_FALL && me->IsAlive() && !_merged)
            DoCastSelf(SPELL_SHADOWY_SUICIDE, true);
    }

    void UpdateAI(uint32 diff) override
    {
        _scheduler.Update(diff);
    }

private:
    static constexpr uint32 POINT_ARTHAS = 1;

    void Merge()
    {
        _merged = true;
        uint32 const spellId = me->GetEntry() == NPC_ENRAGED_ZOMBIE ? SPELL_MERGE_ZOMBIE
            : me->GetEntry() == NPC_MINDLESS_GHOUL ? SPELL_MERGE_GHOUL : SPELL_MERGE_GEIST;
        DoCastSelf(spellId, true);
        me->CombatStop();
        me->SetUninteractible(true);
        me->DespawnOrUnsummon(2s);
    }

    bool _merged = false;
    TaskScheduler _scheduler;
};

// 186039 - Icecrown Waygate (the Acherus Waygate's spell): leaving the Frozen Throne by it ends the scenario. The event goes
// before the teleport (191275) takes the player off the map
class spell_icc_scenario_icecrown_waygate : public SpellScript
{
    void HandleBeforeCast()
    {
        if (Player* player = GetCaster()->ToPlayer())
            if (IsInTheScenarioOnStep(player, SCENARIO_STEP_YOU_HAVE_YOUR_ORDERS))
                GameEvents::Trigger(GAME_EVENT_YOU_HAVE_YOUR_ORDERS, player, nullptr);
    }

    void Register() override
    {
        BeforeCast += SpellCastFn(spell_icc_scenario_icecrown_waygate::HandleBeforeCast);
    }
};

// The landing beside the citadel: a death knight who stands here at the start pings Mograine. An areatrigger needs the
// player in the world, so a login or a teleport under the loading screen does not start him unseen. On the first arrival
// the entrance scene plays here first, and its end pings him instead (event 45596)
struct at_icc_scenario_landing : AreaTriggerAI
{
    using AreaTriggerAI::AreaTriggerAI;

    void OnUnitEnter(Unit* unit) override
    {
        Player* player = unit->ToPlayer();
        if (!player || !BelongsInTheScenario(player) || !IsOnStep(at->GetMap(), SCENARIO_STEP_THE_CALL_OF_THE_NORTH)
            || player->GetQuestObjectiveData(QUEST_THE_CALL_OF_ICECROWN, QUEST_OBJECTIVE_INTRO_SCENE) == 0)
            return;

        player->CastSpell(nullptr, SPELL_ICECROWN_MOGRAINE_PING, CastSpellExtraArgsInit{ .TriggerFlags = TRIGGERED_FULL_MASK });
    }
};

// 188022 - Icecrown - Mograine Ping (aimed at Mograine by conditions)
class spell_icc_scenario_mograine_ping : public SpellScript
{
    void HandleDummy(SpellEffIndex /*effIndex*/) const
    {
        if (Creature* mograine = GetHitCreature())
            mograine->AI()->SetGUID(GetCaster()->GetGUID(), 0);
    }

    void Register() override
    {
        OnEffectHitTarget += SpellEffectFn(spell_icc_scenario_mograine_ping::HandleDummy, EFFECT_0, SPELL_EFFECT_DUMMY);
    }
};

void AddSC_instance_icecrown_citadel_scenario()
{
    new instance_icecrown_citadel_scenario();
    RegisterCreatureAI(npc_icc_scenario_darion_mograine);
    RegisterCreatureAI(npc_icc_scenario_airborne);
    RegisterAreaTriggerAI(at_icc_scenario_landing);
    RegisterAreaTriggerAI(at_icc_scenario_dagnar_and_minerva);
    RegisterAreaTriggerAI(at_icc_scenario_scourge_transporter);
    RegisterAreaTriggerAI(at_icc_scenario_door_to_deathbringers_rise);
    RegisterSpellScript(spell_icc_scenario_mograine_ping);
    RegisterCreatureAI(npc_icc_scenario_freezing_blast);
    RegisterAreaTriggerAI(areatrigger_icc_scenario_freezing_blast);
    RegisterAreaTriggerAI(areatrigger_icc_scenario_freezing_winds);
    RegisterSpellScript(spell_icc_scenario_freezing_winds_channel);
    RegisterSpellScript(spell_icc_scenario_freezing_winds_push);
    RegisterCreatureAI(npc_icc_scenario_fragment_soul);
    RegisterAreaTriggerAI(areatrigger_icc_scenario_consecration);
    RegisterCreatureAI(npc_icc_scenario_spire_trash);
    RegisterCreatureAI(npc_icc_scenario_stoneskin_gatekeeper);
    RegisterAreaTriggerAI(at_icc_scenario_gargoyle_gate);
    RegisterAreaTriggerAI(at_icc_scenario_spire_teleporter);
    RegisterGameObjectAI(go_icc_scenario_hilt_of_frostmourne);
    new event_icc_scenario_fragments_forged();
    RegisterCreatureAI(npc_icc_scenario_echo_of_arthas);
    RegisterCreatureAI(npc_icc_scenario_echo_of_nerzhul);
    RegisterAreaTriggerAI(areatrigger_icc_scenario_void_barrage);
    RegisterCreatureAI(npc_icc_scenario_razor_ice);
    RegisterAreaTriggerAI(areatrigger_icc_scenario_razor_ice);
    RegisterCreatureAI(npc_icc_scenario_dark_pact_dead);
    RegisterSpellScript(spell_icc_scenario_icecrown_waygate);
}
