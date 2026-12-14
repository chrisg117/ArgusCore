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

#include "ScriptMgr.h"
#include "broken_shore_formation.h"
#include "Conversation.h"
#include "DB2Structure.h"
#include "EventMap.h"
#include "GameEventSender.h"
#include "GameObject.h"
#include "GameObjectAI.h"
#include "InstanceScenario.h"
#include "InstanceScript.h"
#include "Item.h"
#include "Map.h"
#include "MotionMaster.h"
#include "MoveSplineInit.h"
#include "ObjectAccessor.h"
#include "Player.h"
#include "QuestDef.h"
#include "ScriptedCreature.h"
#include "SpellAuras.h"
#include "SpellMgr.h"
#include "SpellScript.h"
#include "TaskScheduler.h"
#include "TemporarySummon.h"
#include <algorithm>
#include <memory>

#define DataHeader "BrokenShoreArtifact"

enum LegendOfTheAshbringerData
{
    MAP_ACQUISITION_RETRIBUTION             = 1500,
    MAP_EASTERN_KINGDOMS                    = 0,

    QUEST_WE_MEET_AT_LIGHTS_HOPE            = 38576,

    WORLD_SAFE_LOC_INITIAL                  = 5000,
    WORLD_SAFE_LOC_JAILER                   = 5210,
    WORLD_SAFE_LOC_ASHBRINGER               = 5211,

    SCENARIO_STEP_SOUNDING_THE_CHARGE       = 1488,
    SCENARIO_STEP_CRUSADERS_MARCH           = 1485,
    SCENARIO_STEP_HOLY_VENGEANCE            = 1486,
    SCENARIO_STEP_THE_ASHBRINGER            = 1487,
    SCENARIO_STEP_ONE_FINAL_BLESSING        = 2632,
    SCENARIO_STEP_BALNAZZAR_THE_RISEN       = 1853,
    SCENARIO_STEP_THE_FATE_OF_THE_HIGHLORD  = 1854,

    GAME_EVENT_SOUND_THE_WARHORN            = 46018,
    // What a kill adds to the bar of "Destroy the demon army", of 1000
    GAME_EVENT_DEMON_80                     = 52845,
    GAME_EVENT_DEMON_50                     = 52846,
    GAME_EVENT_DEMON_35                     = 52847,
    GAME_EVENT_DEMON_125                    = 52858,
    GAME_EVENT_ZERUS_DESTROYED              = 46064,
    GAME_EVENT_BALNAZZARS_SERVANT           = 52186,
    GAME_EVENT_BALNAZZAR_DEFEATED           = 46149,
    GAME_EVENT_RETURNED_TO_TIRION           = 46162,

    NPC_LORD_MAXWELL_TYROSUS                = 90883,
    NPC_LORD_MAXWELL_TYROSUS_RESCUE         = 92892,
    NPC_LORD_MAXWELL_TYROSUS_TEMPLE         = 93785,
    NPC_LORD_MAXWELL_TYROSUS_FAREWELL       = 93399,
    NPC_WRATHGUARD_CLEAVER                  = 91634,
    NPC_RAVENOUS_FELSTALKER                 = 91636,
    NPC_MOARG_BRUTALIZER                    = 95984,
    NPC_BURNING_CRUSHER                     = 95963,
    NPC_RAVENOUS_FELSTALKER_PET             = 97567,
    NPC_STORMWIND_SOLDIER                   = 91754,
    NPC_DARK_INQUISITOR                     = 91697,
    NPC_JAILER_ZERUS                        = 91672,
    NPC_HIGHLORD_TIRION_FORDRING            = 91255,
    NPC_BALNAZZAR                           = 90981,
    NPC_ARGENT_PHALANX_1                    = 92856,
    NPC_ARGENT_PHALANX_2                    = 92857,
    NPC_ARGENT_PHALANX_3                    = 92858,
    NPC_ARGENT_PHALANX_4                    = 92859,
    NPC_ARGENT_PHALANX_5                    = 92860,
    NPC_ARGENT_DAWNBRINGER_1                = 92862,
    NPC_ARGENT_DAWNBRINGER_2                = 92863,
    NPC_ARGENT_DAWNBRINGER_3                = 92864,
    NPC_ARGENT_DAWNBRINGER_4                = 92865,
    NPC_ARGENT_DAWNBRINGER_5                = 92866,

    DISPLAY_ARGENT_HIPPOGRYPH               = 61970,
    DISPLAY_ARGENT_STEED                    = 28918,
    DISPLAY_TIRION_FORDRING                 = 31286,

    SPELL_ARGENT_WAR_HORN                   = 190359,
    SPELL_RETRIEVING_THE_ASHBRINGER         = 225110,
    SPELL_THE_ASHBRINGER_SCENE              = 180903,
    SPELL_WIELD_THE_ASHBRINGER              = 181257,
    SPELL_DOMINATE_MIND                     = 216690,
    SPELL_DOMINATE_MIND_KNEEL               = 216813,
    SPELL_UNBREAKABLE_WILL                  = 216693,
    SPELL_UNBREAKABLE_WILL_BUTTON           = 217042,
    SPELL_MIND_REND                         = 187706,
    SPELL_SOUL_DRAIN_CHANNEL                = 181946,
    SPELL_DARK_INQUISITION                  = 181900,
    SPELL_DRAIN_LIFE                        = 182217,
    SPELL_CHAOS_BOLT                        = 189992,
    SPELL_CARRION_SWARM                     = 182809,
    SPELL_SLUMBER_FOG                       = 217003,
    SPELL_SLUMBER_FOG_CLOUD                 = 217018,
    SPELL_SLUMBER                           = 217017,
    SPELL_SLUMBER_PROTECTION                = 217086,

    ITEM_ASHBRINGER                         = 120978,

    // Our own ids; the lines and their voices are the client's
    CONVERSATION_SUCH_ARROGANCE             = 1500001,
    CONVERSATION_INFERNALS                  = 1500002,
    CONVERSATION_SCORCH_THE_EARTH           = 1500003,
    CONVERSATION_SO_VAIN                    = 1500004,
    CONVERSATION_SUNDERING                  = 1500005,
    CONVERSATION_BREAK_TIRION_FREE          = 1500006,
    CONVERSATION_CLAIM_YOUR_DESTINY         = 1500007,
    CONVERSATION_COME_QUICKLY               = 1500008, // Balnazzar's last words, then Maxwell

    SAY_MAXWELL_DEMONS_BEFORE_US            = 0, // 90883
    SAY_MAXWELL_WE_MOVE                     = 1,
    SAY_MAXWELL_CHARGE                      = 2,
    SAY_MAXWELL_GET_OUT                     = 0, // 93785
    SAY_MAXWELL_MISSED                      = 0, // 93399
    SAY_MAXWELL_LIGHTS_HOPE                 = 1,
    SAY_TIRION_BY_THE_LIGHT                 = 0,
    SAY_TIRION_SHATTER_THESE_BONDS          = 1,
    SAY_TIRION_COME_CLOSER                  = 2,
    SAY_TIRION_WIELD_THE_BLADE              = 3,
    SAY_TIRION_BECOME_THE_ASHBRINGER        = 4,
    SAY_TIRION_LAST_LIGHT_FADES             = 5,
    SAY_SOLDIER_FIRST                       = 0,
    SAY_SOLDIER_SECOND                      = 1,
    SAY_CLEAVER_TO_ARMS                     = 0,
    SAY_DEATHSPEAKER_FAILED                 = 0,
    SAY_ZERUS_AGGRO                         = 0,
    SAY_ZERUS_GNAT                          = 1,
    SAY_ZERUS_DEATH                         = 2,
    SAY_BALNAZZAR_WAITING                   = 0,
    SAY_BALNAZZAR_WEAPON                    = 1,
    SAY_BALNAZZAR_KNEEL                     = 2,
    SAY_BALNAZZAR_MINE                      = 3,
    SAY_BALNAZZAR_FINE_TEST                 = 4,
    SAY_BALNAZZAR_PAWN                      = 5,
    SAY_BALNAZZAR_I_WILL_IT                 = 6,
    SAY_BALNAZZAR_NOT_ALONE                 = 7,
    SAY_BALNAZZAR_BURN                      = 8,
    SAY_BALNAZZAR_IMPRESSIVE                = 9,
    SAY_BALNAZZAR_ENOUGH                    = 10,

    DATA_ASHBRINGER_LOOTED                  = 1,
    DATA_ASHBRINGER_WIELDED                 = 2,
    DATA_CLAIM_YOUR_DESTINY                 = 3,
    DATA_INQUISITOR_ENGAGED                 = 4,
    DATA_WARHORN_SOUNDED                    = 5,

    SPAWN_FIRST_INQUISITOR                  = 15000040,

    ACTION_ENGAGE                           = 1,

    EVENT_FLY_IN                            = 1,
    EVENT_LANDED,
    EVENT_WE_MOVE,
    EVENT_REINFORCEMENTS,
    EVENT_SUCH_ARROGANCE,
    EVENT_CRUSADERS_LEAVE,
    EVENT_BREAK_TIRION_FREE,
    EVENT_WIELD,
    EVENT_BALNAZZAR_WAITING,
    EVENT_BALNAZZAR_WEAPON,
    EVENT_BALNAZZAR_KNEEL,
    EVENT_DOMINATE,
    EVENT_TIRION_WHISPERS,
    EVENT_BALNAZZAR_MINE,
    EVENT_COME_QUICKLY,
    EVENT_SOUND_THE_WARHORN,
    EVENT_MAXWELL_RUNS_AHEAD,
    EVENT_TIRION_WIELD_THE_BLADE,
    EVENT_TIRION_BECOME_THE_ASHBRINGER,
    EVENT_TIRION_FADES,
    EVENT_MAXWELL_MISSED,
    EVENT_MAXWELL_LIGHTS_HOPE
};

// On the hippogryph, from the start point (safe location 4958) down to the crusaders: the end of the client's taxi path 5428
static std::array<G3D::Vector3, 4> const HippogryphRide =
{ {
    { -2358.1909f, 195.2969f, 38.3041f },
    { -2378.6807f, 180.5486f, 31.5903f },
    { -2406.0452f, 160.8229f, 19.6496f },
    { -2437.2900f, 137.9045f, 8.0772f }
} };
// Away from Light's Hope Chapel, as the client's later flight for paladins does it (taxi path 6026)
static std::array<G3D::Vector3, 4> const LightsHopeRide =
{ {
    { 2266.0f, -5262.0f, 98.0f },
    { 2255.0f, -5219.0f, 112.0f },
    { 2222.0f, -5070.0f, 139.0f },
    { 2212.0f, -4929.0f, 145.0f }
} };
static constexpr float HippogryphRideSpeed = 28.0f;
static constexpr float LightsHopeRideSpeed = 40.0f;
static constexpr Milliseconds LightsHopeRideDuration = 9s;
static constexpr Milliseconds HippogryphRideDelay = 2500ms;
static constexpr Milliseconds LandingDelay = 6s;

static std::array<Position, 2> const CrusherPositions =
{ {
    { -2484.0f, 84.0f, 7.8f, 0.93f },
    { -2474.0f, 78.0f, 7.8f, 0.93f }
} };
static std::array<Position, 4> const ReinforcementPositions =
{ {
    { -2492.0f, 90.0f, 8.3f, 0.60f },
    { -2490.0f, 84.0f, 8.3f, 0.80f },
    { -2486.0f, 78.0f, 8.3f, 0.93f },
    { -2482.0f, 74.0f, 8.3f, 1.10f }
} };
static constexpr uint32 MarchPointsForCrushers = 600;
static constexpr Milliseconds ReinforcementDelay = 10s;

Position const BalnazzarPosition = { -2746.3f, -328.6f, 38.40f, 2.36f };
Position const MaxwellTemplePosition = { -2810.0f, -243.0f, 39.50f, 5.40f };
Position const TirionPosition = { -2749.27f, -76.95f, 46.64f };
static std::array<G3D::Vector3, 13> const MaxwellRunAhead =
{ {
    { -2810.0f, -243.0f, 40.4f },
    { -2815.2f, -231.1f, 39.2f },
    { -2815.6f, -218.4f, 39.3f },
    { -2807.6f, -207.7f, 39.2f },
    { -2794.7f, -200.8f, 41.7f },
    { -2780.8f, -196.5f, 42.7f },
    { -2766.0f, -189.1f, 44.8f },
    { -2754.9f, -173.7f, 46.7f },
    { -2747.1f, -162.0f, 48.5f },
    { -2740.9f, -149.3f, 48.8f },
    { -2741.8f, -145.5f, 48.5f },
    { -2743.5f, -120.0f, 48.3f },
    { -2743.7f, -84.5f, 46.6f }
} };
static constexpr float MaxwellRunSpeed = 8.0f;
static constexpr Milliseconds MaxwellRunDuration = 28s;
Position const MaxwellRescuePosition = { -2755.5f, -70.5f, 46.60f, 5.48f };
static std::array<std::pair<uint32, Position>, 2> const RescueCrusaders =
{ {
    { NPC_ARGENT_PHALANX_4,     { -2758.5f, -77.0f, 46.6f, 0.0f } },
    { NPC_ARGENT_DAWNBRINGER_4, { -2749.0f, -67.5f, 46.6f, 4.71f } }
} };
Position const MaxwellFarewellPosition = { -2743.7f, -83.7f, 46.60f, 2.25f };
static std::array<std::pair<uint32, Position>, 6> const FarewellCrusaders =
{ {
    { NPC_ARGENT_PHALANX_1,     { -2759.2f, -85.8f, 46.6f, 0.72f } },
    { NPC_ARGENT_DAWNBRINGER_1, { -2749.2f, -90.8f, 46.6f, 1.57f } },
    { NPC_ARGENT_PHALANX_2,     { -2736.2f, -79.8f, 46.6f, 2.93f } },
    { NPC_ARGENT_DAWNBRINGER_2, { -2738.2f, -69.8f, 46.6f, 3.72f } },
    { NPC_ARGENT_PHALANX_3,     { -2747.2f, -63.2f, 46.6f, 4.56f } },
    { NPC_ARGENT_DAWNBRINGER_3, { -2761.2f, -70.8f, 46.6f, 5.80f } }
} };
static constexpr float FarewellRange = 18.0f;
static constexpr float MaxwellTempleRange = 25.0f;

Position const LightsHopeChapel = { 2280.0f, -5280.0f, 82.1f, 3.1f };
static constexpr Milliseconds LeaveDelay = 4s;

// Scenario 775, The Legend of the Ashbringer; a warrior gets scenario 933 instead, see broken_shore_formation.h. The lines follow the clock of a recording of the live game
class instance_broken_shore_artifact : public InstanceMapScript
{
public:
    instance_broken_shore_artifact() : InstanceMapScript("instance_broken_shore_artifact", MAP_ACQUISITION_RETRIBUTION) { }

    struct instance_broken_shore_artifact_InstanceMapScript : public InstanceScript
    {
        instance_broken_shore_artifact_InstanceMapScript(InstanceMap* map) : InstanceScript(map)
        {
            SetHeaders(DataHeader);
            SetEntranceLocation(WORLD_SAFE_LOC_INITIAL);
        }

        void OnPlayerEnter(Player* player) override
        {
            // Nobody has been here yet: the first one's class says which of the map's scenarios this is
            if (!_formation && !_paladin)
            {
                if (BrokenShoreFormation::IsFor(player))
                    _formation = std::make_unique<BrokenShoreFormation>(instance, this);
                else
                    _paladin = true;
            }
            if (_formation)
            {
                _formation->OnPlayerEnter(player);
                return;
            }

            switch (GetStepId())
            {
                case SCENARIO_STEP_SOUNDING_THE_CHARGE:
                    // A player coming back into the running instance does not fly in twice
                    if (!_arrived)
                        _events.RescheduleEvent(EVENT_FLY_IN, HippogryphRideDelay);
                    else
                        GiveStepSpell(player, SPELL_ARGENT_WAR_HORN);
                    break;
                case SCENARIO_STEP_THE_ASHBRINGER:
                    if (_looted)
                        _events.RescheduleEvent(EVENT_WIELD, 3s);
                    break;
                case SCENARIO_STEP_ONE_FINAL_BLESSING:
                    _events.RescheduleEvent(EVENT_DOMINATE, 2s);
                    _events.RescheduleEvent(EVENT_TIRION_WHISPERS, 5s);
                    break;
                case SCENARIO_STEP_THE_FATE_OF_THE_HIGHLORD:
                    // Whoever left before the Highlord's last words hears them again
                    _farewell = false;
                    break;
                default:
                    break;
            }
        }

        void OnPlayerLeave(Player* player) override
        {
            if (_formation)
                _formation->OnPlayerLeave(player);
        }

        void OnCreatureCreate(Creature* creature) override
        {
            switch (creature->GetEntry())
            {
                case NPC_LORD_MAXWELL_TYROSUS:
                case NPC_ARGENT_PHALANX_1:
                case NPC_ARGENT_PHALANX_2:
                case NPC_ARGENT_PHALANX_3:
                case NPC_ARGENT_PHALANX_4:
                case NPC_ARGENT_PHALANX_5:
                case NPC_ARGENT_DAWNBRINGER_1:
                case NPC_ARGENT_DAWNBRINGER_2:
                case NPC_ARGENT_DAWNBRINGER_3:
                case NPC_ARGENT_DAWNBRINGER_4:
                case NPC_ARGENT_DAWNBRINGER_5:
                    // The ones by the dying Highlord are summoned
                    if (!creature->GetSpawnId())
                        break;
                    if (creature->GetEntry() == NPC_LORD_MAXWELL_TYROSUS)
                        _maxwellGuid = creature->GetGUID();
                    _crusaders.push_back(creature->GetGUID());
                    if (!_charged)
                        creature->Mount(DISPLAY_ARGENT_STEED);
                    break;
                case NPC_WRATHGUARD_CLEAVER:
                case NPC_RAVENOUS_FELSTALKER:
                case NPC_MOARG_BRUTALIZER:
                case NPC_BURNING_CRUSHER:
                    _army.push_back(creature->GetGUID());
                    if (!_charged)
                        creature->SetImmuneToAll(true);
                    break;
                case NPC_HIGHLORD_TIRION_FORDRING:
                    _tirionGuid = creature->GetGUID();
                    break;
                default:
                    break;
            }
        }

        void OnUnitDeath(Unit* unit) override
        {
            if (_formation)
            {
                _formation->OnUnitDeath(unit);
                return;
            }

            switch (unit->GetEntry())
            {
                case NPC_RAVENOUS_FELSTALKER:
                    DemonKilled(GAME_EVENT_DEMON_35, 35);
                    break;
                case NPC_WRATHGUARD_CLEAVER:
                    DemonKilled(GAME_EVENT_DEMON_50, 50);
                    break;
                case NPC_BURNING_CRUSHER:
                    DemonKilled(GAME_EVENT_DEMON_80, 80);
                    break;
                case NPC_MOARG_BRUTALIZER:
                    DemonKilled(GAME_EVENT_DEMON_125, 125);
                    break;
                case NPC_JAILER_ZERUS:
                    SendScenarioEvent(GAME_EVENT_ZERUS_DESTROYED);
                    break;
                case NPC_BALNAZZAR:
                    SendScenarioEvent(GAME_EVENT_BALNAZZAR_DEFEATED);
                    break;
                default:
                    break;
            }
        }

        uint32 GetData(uint32 type) const override
        {
            // The sword is for a player who has come this far, once
            if (type == DATA_ASHBRINGER_LOOTED)
                return _looted || GetStepId() != SCENARIO_STEP_THE_ASHBRINGER ? 1 : 0;

            return 0;
        }

        void SetData(uint32 type, uint32 data) override
        {
            if (_formation)
            {
                _formation->SetData(type, data);
                return;
            }

            switch (type)
            {
                case DATA_ASHBRINGER_LOOTED:
                    _looted = true;
                    // Should the client never report the end of the scene
                    _events.RescheduleEvent(EVENT_WIELD, 15s);
                    break;
                case DATA_ASHBRINGER_WIELDED:
                    if (_looted && !_wielded)
                        _events.RescheduleEvent(EVENT_WIELD, 1ms);
                    break;
                case DATA_CLAIM_YOUR_DESTINY:
                    if (!_destinySaid)
                    {
                        _destinySaid = true;
                        Speak(CONVERSATION_CLAIM_YOUR_DESTINY);
                    }
                    break;
                case DATA_WARHORN_SOUNDED:
                    // The next step is a progress bar, with which the client's tracker no longer redraws the buttons: take it away first
                    if (InstanceScenario* scenario = instance->GetInstanceScenario())
                        scenario->SetStepSpells({ });
                    _events.RescheduleEvent(EVENT_SOUND_THE_WARHORN, 500ms);
                    break;
                case DATA_INQUISITOR_ENGAGED:
                    Speak(data == 1 ? CONVERSATION_SO_VAIN : CONVERSATION_SUNDERING);
                    break;
                default:
                    break;
            }
        }

        void Update(uint32 diff) override
        {
            if (_formation)
            {
                _formation->Update(diff);
                return;
            }

            // The steps also end by events the client's spells send, so what a step brings is started from here
            if (uint32 step = GetStepId(); step != _step)
            {
                _step = step;
                StepStarted(step);
            }

            CheckPlayerPosition();

            _events.Update(diff);
            while (uint32 eventId = _events.ExecuteEvent())
                HandleEvent(eventId);
        }

    private:
        uint32 GetStepId() const
        {
            InstanceScenario const* scenario = instance->GetInstanceScenario();
            return scenario && scenario->GetStep() ? scenario->GetStep()->ID : 0;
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

        void Speak(uint32 conversationId) const
        {
            if (Player* player = FindScenarioPlayer())
                Conversation::CreateConversation(conversationId, player, *player, player->GetGUID());
        }

        // A button in the objective tracker. The client casts it like any spell, so the player has to know it
        void GiveStepSpell(Player* player, uint32 spellId) const
        {
            player->AddTemporarySpell(spellId);
            if (InstanceScenario* scenario = instance->GetInstanceScenario())
                scenario->SetStepSpells({ spellId });
        }

        void TalkFrom(ObjectGuid const& guid, uint8 line) const
        {
            if (Creature* creature = instance->GetCreature(guid))
                if (creature->IsAIEnabled())
                    creature->AI()->Talk(line, FindScenarioPlayer());
        }

        void DemonKilled(uint32 gameEventId, uint32 points)
        {
            if (GetStepId() != SCENARIO_STEP_CRUSADERS_MARCH)
                return;

            _marchPoints += points;
            if (!_crushers && _marchPoints >= MarchPointsForCrushers)
            {
                _crushers = true;
                Speak(CONVERSATION_INFERNALS);
                for (Position const& pos : CrusherPositions)
                    instance->SummonCreature(NPC_BURNING_CRUSHER, pos);
            }

            SendScenarioEvent(gameEventId);
        }

        void StepStarted(uint32 step)
        {
            if (Player* player = FindScenarioPlayer())
                for (uint32 spellId : { SPELL_ARGENT_WAR_HORN, SPELL_UNBREAKABLE_WILL })
                    player->RemoveTemporarySpell(spellId);

            switch (step)
            {
                case SCENARIO_STEP_CRUSADERS_MARCH:
                    Charge();
                    break;
                case SCENARIO_STEP_HOLY_VENGEANCE:
                    Speak(CONVERSATION_SCORCH_THE_EARTH);
                    _events.CancelEvent(EVENT_REINFORCEMENTS);
                    _events.ScheduleEvent(EVENT_CRUSADERS_LEAVE, 25s);
                    for (ObjectGuid const& guid : GuidVector(_army))
                        if (Creature* demon = instance->GetCreature(guid))
                            if (demon->IsAlive())
                                demon->KillSelf();
                    break;
                case SCENARIO_STEP_THE_ASHBRINGER:
                    SetEntranceLocation(WORLD_SAFE_LOC_JAILER);
                    _events.ScheduleEvent(EVENT_BREAK_TIRION_FREE, 9s);
                    break;
                case SCENARIO_STEP_ONE_FINAL_BLESSING:
                    SetEntranceLocation(WORLD_SAFE_LOC_ASHBRINGER);
                    break;
                case SCENARIO_STEP_BALNAZZAR_THE_RISEN:
                    SetEntranceLocation(WORLD_SAFE_LOC_ASHBRINGER);
                    _events.CancelEvent(EVENT_TIRION_WHISPERS);
                    _events.CancelEvent(EVENT_BALNAZZAR_MINE);
                    if (Creature* balnazzar = instance->GetCreature(_balnazzarGuid))
                        balnazzar->AI()->DoAction(ACTION_ENGAGE);
                    break;
                case SCENARIO_STEP_THE_FATE_OF_THE_HIGHLORD:
                    _events.ScheduleEvent(EVENT_COME_QUICKLY, 1ms);
                    PrepareFarewell();
                    break;
                default:
                    break;
            }
        }

        void Charge()
        {
            Player* player = FindScenarioPlayer();
            _charged = true;
            TalkFrom(_maxwellGuid, SAY_MAXWELL_CHARGE);
            for (ObjectGuid const& guid : _army)
                if (Creature* demon = instance->GetCreature(guid))
                    demon->SetImmuneToAll(false);

            for (ObjectGuid const& guid : _crusaders)
            {
                Creature* crusader = instance->GetCreature(guid);
                if (!crusader)
                    continue;

                crusader->Dismount();
                if (player)
                    crusader->SetFaction(player->GetFaction());
                SendAgainstArmy(crusader);
            }

            // The army meets the crusaders first
            for (size_t i = 0; i < _army.size(); ++i)
                if (Creature* demon = instance->GetCreature(_army[i]))
                    if (Creature* crusader = _crusaders.empty() ? nullptr : instance->GetCreature(_crusaders[i % _crusaders.size()]))
                        demon->AI()->AttackStart(crusader);

            _events.ScheduleEvent(EVENT_SUCH_ARROGANCE, 7s);
            _events.ScheduleEvent(EVENT_REINFORCEMENTS, ReinforcementDelay);
        }

        void SendAgainstArmy(Creature* crusader)
        {
            Creature* nearest = nullptr;
            for (ObjectGuid const& guid : _army)
                if (Creature* demon = instance->GetCreature(guid))
                    if (demon->IsAlive() && (!nearest || crusader->GetExactDistSq(demon) < crusader->GetExactDistSq(nearest)))
                        nearest = demon;

            if (nearest)
                crusader->AI()->AttackStart(nearest);
        }

        void PrepareFarewell()
        {
            for (ObjectGuid const& guid : _rescuers)
                if (Creature* rescuer = instance->GetCreature(guid))
                    rescuer->DespawnOrUnsummon();
            if (Creature* tirion = instance->GetCreature(_tirionGuid))
            {
                tirion->SetDisplayId(DISPLAY_TIRION_FORDRING);
                tirion->SetStandState(UNIT_STAND_STATE_SLEEP);
            }
            if (TempSummon* maxwell = instance->SummonCreature(NPC_LORD_MAXWELL_TYROSUS_TEMPLE, MaxwellTemplePosition))
                _maxwellTempleGuid = maxwell->GetGUID();
            if (TempSummon* maxwell = instance->SummonCreature(NPC_LORD_MAXWELL_TYROSUS_FAREWELL, MaxwellFarewellPosition))
                _maxwellFarewellGuid = maxwell->GetGUID();
            for (auto const& [entry, pos] : FarewellCrusaders)
                if (TempSummon* crusader = instance->SummonCreature(entry, pos))
                    crusader->SetStandState(UNIT_STAND_STATE_KNEEL);
        }

        void CheckPlayerPosition()
        {
            if (_step != SCENARIO_STEP_THE_FATE_OF_THE_HIGHLORD || _farewell)
                return;

            Player* player = FindScenarioPlayer();
            if (!player || !player->IsAlive())
                return;

            if (!_getOutSaid && player->IsInDist(MaxwellTemplePosition, MaxwellTempleRange))
            {
                _getOutSaid = true;
                TalkFrom(_maxwellTempleGuid, SAY_MAXWELL_GET_OUT);
                _events.ScheduleEvent(EVENT_MAXWELL_RUNS_AHEAD, 2s);
            }

            if (player->IsInDist(TirionPosition, FarewellRange))
            {
                _farewell = true;
                TalkFrom(_tirionGuid, SAY_TIRION_COME_CLOSER);
                _events.RescheduleEvent(EVENT_TIRION_WIELD_THE_BLADE, 4s);
                _events.RescheduleEvent(EVENT_TIRION_BECOME_THE_ASHBRINGER, 13s);
                _events.RescheduleEvent(EVENT_TIRION_FADES, 17s);
                _events.RescheduleEvent(EVENT_MAXWELL_MISSED, 22s);
                _events.RescheduleEvent(EVENT_MAXWELL_LIGHTS_HOPE, 31s);
            }
        }

        void HandleEvent(uint32 eventId)
        {
            Player* player = FindScenarioPlayer();
            switch (eventId)
            {
                case EVENT_FLY_IN:
                    if (!player || _arrived)
                        break;
                    _arrived = true;
                    player->Mount(DISPLAY_ARGENT_HIPPOGRYPH);
                    player->GetMotionMaster()->LaunchMoveSpline([](Movement::MoveSplineInit& init)
                    {
                        Movement::PointsArray path(HippogryphRide.begin(), HippogryphRide.end());
                        init.MovebyPath(path);
                        init.SetFly();
                        init.SetVelocity(HippogryphRideSpeed);
                    }, 0, MOTION_PRIORITY_NORMAL, POINT_MOTION_TYPE);
                    _events.ScheduleEvent(EVENT_LANDED, LandingDelay);
                    break;
                case EVENT_LANDED:
                    if (!player)
                        break;
                    player->Dismount();
                    GiveStepSpell(player, SPELL_ARGENT_WAR_HORN);
                    TalkFrom(_maxwellGuid, SAY_MAXWELL_DEMONS_BEFORE_US);
                    _events.ScheduleEvent(EVENT_WE_MOVE, 11s);
                    break;
                case EVENT_WE_MOVE:
                    if (_step == SCENARIO_STEP_SOUNDING_THE_CHARGE)
                        TalkFrom(_maxwellGuid, SAY_MAXWELL_WE_MOVE);
                    break;
                case EVENT_SUCH_ARROGANCE:
                    Speak(CONVERSATION_SUCH_ARROGANCE);
                    break;
                case EVENT_REINFORCEMENTS:
                    Reinforce(player);
                    break;
                case EVENT_CRUSADERS_LEAVE:
                    for (ObjectGuid const& guid : GuidVector(_crusaders))
                        if (Creature* crusader = instance->GetCreature(guid))
                            crusader->DespawnOrUnsummon();
                    break;
                case EVENT_BREAK_TIRION_FREE:
                    Speak(CONVERSATION_BREAK_TIRION_FREE);
                    if (TempSummon* maxwell = instance->SummonCreature(NPC_LORD_MAXWELL_TYROSUS_RESCUE, MaxwellRescuePosition))
                    {
                        maxwell->SetEmoteState(EMOTE_STATE_SPELL_CHANNEL_DIRECTED);
                        _rescuers.push_back(maxwell->GetGUID());
                    }
                    for (auto const& [entry, pos] : RescueCrusaders)
                        if (TempSummon* crusader = instance->SummonCreature(entry, pos))
                            _rescuers.push_back(crusader->GetGUID());
                    break;
                case EVENT_WIELD:
                    if (!player || _step != SCENARIO_STEP_THE_ASHBRINGER)
                        break;
                    _wielded = true;
                    player->CastSpell(player, SPELL_WIELD_THE_ASHBRINGER, true);
                    if (!instance->GetCreature(_balnazzarGuid))
                        if (TempSummon* balnazzar = instance->SummonCreature(NPC_BALNAZZAR, BalnazzarPosition))
                            _balnazzarGuid = balnazzar->GetGUID();
                    _events.RescheduleEvent(EVENT_BALNAZZAR_WAITING, 3s);
                    break;
                case EVENT_BALNAZZAR_WAITING:
                    TalkFrom(_balnazzarGuid, SAY_BALNAZZAR_WAITING);
                    _events.RescheduleEvent(EVENT_BALNAZZAR_WEAPON, 12s);
                    break;
                case EVENT_BALNAZZAR_WEAPON:
                    TalkFrom(_balnazzarGuid, SAY_BALNAZZAR_WEAPON);
                    _events.RescheduleEvent(EVENT_BALNAZZAR_KNEEL, 13s);
                    break;
                case EVENT_BALNAZZAR_KNEEL:
                    TalkFrom(_balnazzarGuid, SAY_BALNAZZAR_KNEEL);
                    _events.RescheduleEvent(EVENT_DOMINATE, 1ms);
                    _events.RescheduleEvent(EVENT_TIRION_WHISPERS, 10s);
                    SendScenarioEvent(GAME_EVENT_BALNAZZARS_SERVANT);
                    break;
                case EVENT_DOMINATE:
                    if (!player)
                        break;
                    player->CastSpell(player, SPELL_DOMINATE_MIND, true);
                    player->CastSpell(player, SPELL_DOMINATE_MIND_KNEEL, true);
                    break;
                case EVENT_TIRION_WHISPERS:
                    if (!player || _step != SCENARIO_STEP_ONE_FINAL_BLESSING)
                        break;
                    TalkFrom(_tirionGuid, SAY_TIRION_SHATTER_THESE_BONDS);
                    player->AddAura(SPELL_UNBREAKABLE_WILL_BUTTON, player);
                    GiveStepSpell(player, SPELL_UNBREAKABLE_WILL);
                    _events.RescheduleEvent(EVENT_BALNAZZAR_MINE, 11s);
                    break;
                case EVENT_BALNAZZAR_MINE:
                    if (_step == SCENARIO_STEP_ONE_FINAL_BLESSING)
                        TalkFrom(_balnazzarGuid, SAY_BALNAZZAR_MINE);
                    break;
                case EVENT_COME_QUICKLY:
                    Speak(CONVERSATION_COME_QUICKLY);
                    break;
                case EVENT_SOUND_THE_WARHORN:
                    SendScenarioEvent(GAME_EVENT_SOUND_THE_WARHORN);
                    // No credit (a GM): the button comes back
                    if (player && GetStepId() == SCENARIO_STEP_SOUNDING_THE_CHARGE)
                        GiveStepSpell(player, SPELL_ARGENT_WAR_HORN);
                    break;
                case EVENT_MAXWELL_RUNS_AHEAD:
                    if (Creature* maxwell = instance->GetCreature(_maxwellTempleGuid))
                    {
                        maxwell->GetMotionMaster()->LaunchMoveSpline([](Movement::MoveSplineInit& init)
                        {
                            Movement::PointsArray path(MaxwellRunAhead.begin(), MaxwellRunAhead.end());
                            init.MovebyPath(path);
                            init.SetWalk(false);
                            init.SetVelocity(MaxwellRunSpeed);
                        }, 0, MOTION_PRIORITY_NORMAL, POINT_MOTION_TYPE);
                        maxwell->DespawnOrUnsummon(MaxwellRunDuration);
                    }
                    break;
                case EVENT_TIRION_WIELD_THE_BLADE:
                    TalkFrom(_tirionGuid, SAY_TIRION_WIELD_THE_BLADE);
                    break;
                case EVENT_TIRION_BECOME_THE_ASHBRINGER:
                    TalkFrom(_tirionGuid, SAY_TIRION_BECOME_THE_ASHBRINGER);
                    break;
                case EVENT_TIRION_FADES:
                    TalkFrom(_tirionGuid, SAY_TIRION_LAST_LIGHT_FADES);
                    if (Creature* tirion = instance->GetCreature(_tirionGuid))
                        tirion->SetStandState(UNIT_STAND_STATE_DEAD);
                    SendScenarioEvent(GAME_EVENT_RETURNED_TO_TIRION);
                    break;
                case EVENT_MAXWELL_MISSED:
                    TalkFrom(_maxwellFarewellGuid, SAY_MAXWELL_MISSED);
                    break;
                case EVENT_MAXWELL_LIGHTS_HOPE:
                    TalkFrom(_maxwellFarewellGuid, SAY_MAXWELL_LIGHTS_HOPE);
                    break;
                default:
                    break;
            }
        }

        // So that the bar can always be filled, and the crusaders never stand idle
        void Reinforce(Player* player)
        {
            if (_step != SCENARIO_STEP_CRUSADERS_MARCH)
                return;

            bool const armyLeft = std::any_of(_army.begin(), _army.end(), [this](ObjectGuid const& guid)
            {
                Creature* demon = instance->GetCreature(guid);
                return demon && demon->IsAlive();
            });
            if (!armyLeft && player)
                for (Position const& pos : ReinforcementPositions)
                    if (TempSummon* demon = instance->SummonCreature(NPC_WRATHGUARD_CLEAVER, pos))
                        demon->AI()->AttackStart(player);

            for (ObjectGuid const& guid : _crusaders)
                if (Creature* crusader = instance->GetCreature(guid))
                    if (!crusader->IsInCombat())
                        SendAgainstArmy(crusader);

            _events.ScheduleEvent(EVENT_REINFORCEMENTS, ReinforcementDelay);
        }

        std::unique_ptr<BrokenShoreFormation> _formation; // the warrior's scenario
        bool _paladin = false;
        EventMap _events;
        GuidVector _army;
        GuidVector _crusaders;
        GuidVector _rescuers;
        ObjectGuid _maxwellGuid;
        ObjectGuid _maxwellTempleGuid;
        ObjectGuid _maxwellFarewellGuid;
        ObjectGuid _tirionGuid;
        ObjectGuid _balnazzarGuid;
        uint32 _step = 0;
        uint32 _marchPoints = 0;
        bool _arrived = false;
        bool _charged = false;
        bool _crushers = false;
        bool _looted = false;
        bool _wielded = false;
        bool _destinySaid = false;
        bool _getOutSaid = false;
        bool _farewell = false;
    };

    InstanceScript* GetInstanceScript(InstanceMap* map) const override
    {
        return new instance_broken_shore_artifact_InstanceMapScript(map);
    }
};

// 183681 - Fly to Broken Shore
// Its effect takes the player into a dungeon of the dungeon finder, which the core does not do. The place is the one the spell has in `spell_target_position`.
class spell_broken_shore_artifact_fly_in : public SpellScript
{
    void HandleTeleport(SpellEffIndex effIndex)
    {
        Player* player = GetHitPlayer();
        if (!player)
            return;

        SpellTargetPosition const* destination = sSpellMgr->GetSpellTargetPosition(GetSpellInfo()->Id, effIndex);
        if (!destination)
            return;

        player->Mount(DISPLAY_ARGENT_HIPPOGRYPH);
        player->GetMotionMaster()->LaunchMoveSpline([](Movement::MoveSplineInit& init)
        {
            Movement::PointsArray path(LightsHopeRide.begin(), LightsHopeRide.end());
            init.MovebyPath(path);
            init.SetFly();
            init.SetVelocity(LightsHopeRideSpeed);
        }, 0, MOTION_PRIORITY_NORMAL, POINT_MOTION_TYPE);
        player->m_Events.AddEventAtOffset([player, destination]()
        {
            player->Dismount();
            player->TeleportTo(*destination);
        }, LightsHopeRideDuration);
    }

    void Register() override
    {
        OnEffectHitTarget += SpellEffectFn(spell_broken_shore_artifact_fly_in::HandleTeleport, EFFECT_1, SPELL_EFFECT_TELEPORT_TO_LFG_DUNGEON);
    }
};

// The crusaders and the demon army fight each other, but leave the kills to the player and do not die
struct npc_broken_shore_artifact_combatant : public ScriptedAI
{
    npc_broken_shore_artifact_combatant(Creature* creature) : ScriptedAI(creature) { }

    void DamageTaken(Unit* attacker, uint32& damage, DamageEffectType /*damageType*/, SpellInfo const* /*spellInfo*/) override
    {
        if (attacker && attacker != me && !attacker->GetCharmerOrOwnerPlayerOrPlayerItself() && me->HealthBelowPctDamaged(MinHealthPct, damage))
            damage = 0;
    }

private:
    static constexpr int32 MinHealthPct = 40;
};

// Their channels are dummy auras whose visual only plays on a channel, and they have to last until the fight
static void ShowChannel(Creature* creature, WorldObject const* target, uint32 spellId)
{
    SpellInfo const* spellInfo = sSpellMgr->GetSpellInfo(spellId, creature->GetMap()->GetDifficultyID());
    if (!spellInfo)
        return;

    creature->ClearChannelObjects();
    creature->AddChannelObject(target->GetGUID());
    creature->SetChannelSpellId(spellId);
    creature->SetChannelSpellXSpellVisualId({ spellInfo->GetSpellXSpellVisualId(creature), 0 });
}

static void HideChannel(Creature* creature)
{
    creature->ClearChannelObjects();
    creature->SetChannelSpellId(0);
    creature->SetChannelSpellXSpellVisualId({ 0, 0 });
}

// 91697 - Dark Inquisitor
struct npc_dark_inquisitor : public ScriptedAI
{
    npc_dark_inquisitor(Creature* creature) : ScriptedAI(creature) { }

    void Reset() override
    {
        _scheduler.CancelAll();
        _channelTimer = 2s;
    }

    void JustEngagedWith(Unit* /*who*/) override
    {
        HideChannel(me);
        // The ones the jailer calls have nobody to question
        if (!_engaged && me->GetSpawnId())
        {
            _engaged = true;
            bool const first = me->GetSpawnId() == SPAWN_FIRST_INQUISITOR;
            if (Creature* soldier = me->FindNearestCreature(NPC_STORMWIND_SOLDIER, SoldierRange))
                soldier->AI()->Talk(first ? SAY_SOLDIER_FIRST : SAY_SOLDIER_SECOND);
            if (InstanceScript* instance = me->GetInstanceScript())
                instance->SetData(DATA_INQUISITOR_ENGAGED, first ? 1 : 2);
        }

        _scheduler.Schedule(4s, [this](TaskContext context)
        {
            DoCastVictim(SPELL_MIND_REND);
            context.Repeat(8s);
        });
    }

    void UpdateAI(uint32 diff) override
    {
        if (!UpdateVictim())
        {
            if (_channelTimer <= 0ms || !me->GetSpawnId())
                return;

            _channelTimer -= Milliseconds(diff);
            if (_channelTimer <= 0ms)
                if (Creature* soldier = me->FindNearestCreature(NPC_STORMWIND_SOLDIER, SoldierRange))
                    ShowChannel(me, soldier, SPELL_DARK_INQUISITION);
            return;
        }

        _scheduler.Update(diff);
    }

private:
    static constexpr float SoldierRange = 15.0f;

    TaskScheduler _scheduler;
    Milliseconds _channelTimer = 2s;
    bool _engaged = false;
};

// 91672 - Jailer Zerus
struct boss_jailer_zerus : public ScriptedAI
{
    boss_jailer_zerus(Creature* creature) : ScriptedAI(creature) { }

    void Reset() override
    {
        _scheduler.CancelAll();
        _drainTimer = 2s;
    }

    void JustEngagedWith(Unit* who) override
    {
        HideChannel(me);
        Talk(SAY_ZERUS_AGGRO);
        _scheduler.Schedule(7s, [this, guid = who->GetGUID()](TaskContext /*context*/)
        {
            if (Creature* tirion = me->FindNearestCreature(NPC_HIGHLORD_TIRION_FORDRING, TirionRange))
                tirion->AI()->Talk(SAY_TIRION_BY_THE_LIGHT, ObjectAccessor::GetUnit(*me, guid));
        }).Schedule(8s, [this](TaskContext context)
        {
            DoCastVictim(SPELL_DRAIN_LIFE);
            context.Repeat(20s);
        }).Schedule(12s, [this](TaskContext context)
        {
            Talk(SAY_ZERUS_GNAT);
            context.Repeat(41s);
        }).Schedule(28s, [this](TaskContext context)
        {
            // Seen in the recording: an inquisitor joins him
            if (Creature* inquisitor = me->SummonCreature(NPC_DARK_INQUISITOR, me->GetNearPosition(InquisitorDistance, float(M_PI)), TEMPSUMMON_CORPSE_TIMED_DESPAWN, 30s))
                if (Unit* victim = me->GetVictim())
                    inquisitor->AI()->AttackStart(victim);
            context.Repeat(41s);
        });
    }

    void JustDied(Unit* /*killer*/) override
    {
        _scheduler.CancelAll();
        Talk(SAY_ZERUS_DEATH);
    }

    void UpdateAI(uint32 diff) override
    {
        if (!UpdateVictim())
        {
            DrainTirion(diff);
            return;
        }

        _scheduler.Update(diff);
    }

private:
    void DrainTirion(uint32 diff)
    {
        if (_drainTimer <= 0ms)
            return;

        _drainTimer -= Milliseconds(diff);
        if (_drainTimer > 0ms)
            return;

        if (Creature* tirion = me->FindNearestCreature(NPC_HIGHLORD_TIRION_FORDRING, TirionRange))
            ShowChannel(me, tirion, SPELL_SOUL_DRAIN_CHANNEL);
    }

    static constexpr float TirionRange = 100.0f;
    static constexpr float InquisitorDistance = 8.0f;

    TaskScheduler _scheduler;
    Milliseconds _drainTimer = 2s;
};

// 96192 - Wrathguard Cleaver, in the Lost Temple
struct npc_wrathguard_cleaver_lost_temple : public ScriptedAI
{
    npc_wrathguard_cleaver_lost_temple(Creature* creature) : ScriptedAI(creature) { }

    void JustEngagedWith(Unit* /*who*/) override
    {
        Talk(SAY_CLEAVER_TO_ARMS);
    }
};

// 96196 - Eredar Deathspeaker
struct npc_eredar_deathspeaker : public ScriptedAI
{
    npc_eredar_deathspeaker(Creature* creature) : ScriptedAI(creature) { }

    void Reset() override
    {
        _scheduler.CancelAll();
    }

    void JustEngagedWith(Unit* /*who*/) override
    {
        if (InstanceScript* instance = me->GetInstanceScript())
            instance->SetData(DATA_CLAIM_YOUR_DESTINY, 1);

        _scheduler.Schedule(1s, [this](TaskContext context)
        {
            DoCastVictim(SPELL_CHAOS_BOLT);
            context.Repeat(5s);
        });
    }

    void JustDied(Unit* /*killer*/) override
    {
        Talk(SAY_DEATHSPEAKER_FAILED);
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

// 247318 - The Ashbringer
struct go_the_ashbringer : public GameObjectAI
{
    using GameObjectAI::GameObjectAI;

    bool OnGossipHello(Player* player) override
    {
        InstanceScript* instance = me->GetInstanceScript();
        if (!instance || instance->GetData(DATA_ASHBRINGER_LOOTED))
            return true;

        // 225110 is the sword's own spell: the place in front of it and the credit. The scene is its own spell, which nothing casts
        // in the data
        if (!player->HasItemCount(ITEM_ASHBRINGER, 1, true) && !player->AddItem(ITEM_ASHBRINGER, 1))
            return true;

        instance->SetData(DATA_ASHBRINGER_LOOTED, 1);
        player->CastSpell(player, SPELL_RETRIEVING_THE_ASHBRINGER, true);
        player->CastSpell(player, SPELL_THE_ASHBRINGER_SCENE, true);
        me->DespawnOrUnsummon();
        return true;
    }
};

// 964 - Retrieving the Ashbringer (package 1386): Balnazzar shows himself when it ends
class scene_retrieving_the_ashbringer : public SceneScript
{
public:
    scene_retrieving_the_ashbringer() : SceneScript("scene_retrieving_the_ashbringer") { }

    void OnSceneComplete(Player* player, uint32 /*sceneInstanceID*/, SceneTemplate const* /*sceneTemplate*/) override
    {
        Ended(player);
    }

    void OnSceneCancel(Player* player, uint32 /*sceneInstanceID*/, SceneTemplate const* /*sceneTemplate*/) override
    {
        Ended(player);
    }

private:
    static void Ended(Player* player)
    {
        if (InstanceScript* instance = player->GetInstanceScript())
            instance->SetData(DATA_ASHBRINGER_WIELDED, 1);
    }
};

// 181257 - Retrieving The Ashbringer
// SPELL_EFFECT_FORCE_EQUIP_ITEM does nothing in the core
class spell_broken_shore_artifact_equip_ashbringer : public SpellScript
{
    void HandleEquip(SpellEffIndex /*effIndex*/)
    {
        Player* player = GetHitPlayer();
        if (!player)
            return;

        Item* item = player->GetItemByEntry(ITEM_ASHBRINGER);
        if (item && !item->IsEquipped())
            player->SwapItem(item->GetPos(), (INVENTORY_SLOT_BAG_0 << 8) | EQUIPMENT_SLOT_MAINHAND);
    }

    void Register() override
    {
        OnEffectHitTarget += SpellEffectFn(spell_broken_shore_artifact_equip_ashbringer::HandleEquip, EFFECT_0, SPELL_EFFECT_FORCE_EQUIP_ITEM);
    }
};

// 190359 - Argent War Horn. The instance sends the event, once the button is gone
class spell_broken_shore_artifact_war_horn : public SpellScript
{
    void HandleSendEvent(SpellEffIndex effIndex)
    {
        InstanceScript* instance = GetCaster()->GetInstanceScript();
        if (!instance)
            return;

        PreventHitDefaultEffect(effIndex);
        instance->SetData(DATA_WARHORN_SOUNDED, 1);
    }

    void Register() override
    {
        OnEffectHit += SpellEffectFn(spell_broken_shore_artifact_war_horn::HandleSendEvent, EFFECT_0, SPELL_EFFECT_SEND_EVENT);
    }
};

// 90981 - Balnazzar. His lines follow the recording's clock, the last by his health; the spells' timers are ours
struct boss_balnazzar_the_risen : public ScriptedAI
{
    boss_balnazzar_the_risen(Creature* creature) : ScriptedAI(creature), _summons(creature) { }

    void InitializeAI() override
    {
        me->SetImmuneToAll(true);
        ScriptedAI::InitializeAI();
    }

    void Reset() override
    {
        _scheduler.CancelAll();
        _summons.DespawnAll();
        _enoughSaid = false;
    }

    void DoAction(int32 action) override
    {
        if (action != ACTION_ENGAGE)
            return;

        Talk(SAY_BALNAZZAR_FINE_TEST);
        me->SetImmuneToAll(false);
        DoZoneInCombat();
    }

    void JustEngagedWith(Unit* /*who*/) override
    {
        _scheduler.Schedule(9s, [this](TaskContext /*context*/) { Talk(SAY_BALNAZZAR_PAWN); })
            .Schedule(35s, [this](TaskContext /*context*/) { Talk(SAY_BALNAZZAR_I_WILL_IT); })
            .Schedule(56s, [this](TaskContext /*context*/) { Talk(SAY_BALNAZZAR_NOT_ALONE); })
            .Schedule(62s, [this](TaskContext /*context*/) { CallPets(); })
            .Schedule(67s, [this](TaskContext /*context*/) { Talk(SAY_BALNAZZAR_IMPRESSIVE); })
            .Schedule(6s, [this](TaskContext context)
            {
                DoCastVictim(SPELL_CARRION_SWARM);
                context.Repeat(16s);
            })
            .Schedule(14s, [this](TaskContext context)
            {
                DoCastSelf(SPELL_SLUMBER_FOG);
                context.Repeat(22s);
            });
    }

    void DamageTaken(Unit* /*attacker*/, uint32& damage, DamageEffectType /*damageType*/, SpellInfo const* /*spellInfo*/) override
    {
        if (!_enoughSaid && me->HealthBelowPctDamaged(EnoughHealthPct, damage))
        {
            _enoughSaid = true;
            Talk(SAY_BALNAZZAR_ENOUGH);
        }
    }

    void JustSummoned(Creature* summon) override
    {
        _summons.Summon(summon);
    }

    void JustDied(Unit* /*killer*/) override
    {
        _scheduler.CancelAll();
        _summons.DespawnAll();
    }

    void UpdateAI(uint32 diff) override
    {
        if (!UpdateVictim())
            return;

        _scheduler.Update(diff);
    }

private:
    void CallPets()
    {
        Talk(SAY_BALNAZZAR_BURN);
        for (float angle : { 1.0f, -1.0f })
            if (Creature* pet = me->SummonCreature(NPC_RAVENOUS_FELSTALKER_PET, me->GetNearPosition(PetDistance, angle), TEMPSUMMON_CORPSE_TIMED_DESPAWN, 30s))
                if (Unit* victim = me->GetVictim())
                    pet->AI()->AttackStart(victim);
    }

    static constexpr int32 EnoughHealthPct = 25;
    static constexpr float PetDistance = 5.0f;

    TaskScheduler _scheduler;
    SummonList _summons;
    bool _enoughSaid = false;
};

// 109134 - Slumber Fog: puts to sleep whoever stands in it, with a pause between two sleeps (217086)
struct npc_slumber_fog : public ScriptedAI
{
    npc_slumber_fog(Creature* creature) : ScriptedAI(creature) { }

    void IsSummonedBy(WorldObject* /*summoner*/) override
    {
        me->SetReactState(REACT_PASSIVE);
        me->SetUninteractible(true);
        DoCastSelf(SPELL_SLUMBER_FOG_CLOUD, true);
        _scheduler.Schedule(2s, [this](TaskContext context)
        {
            for (MapReference const& ref : me->GetMap()->GetPlayers())
                if (Player* player = ref.GetSource())
                    PutToSleep(player);
            context.Repeat(1s);
        });
        me->DespawnOrUnsummon(FogDuration);
    }

    void UpdateAI(uint32 diff) override
    {
        _scheduler.Update(diff);
    }

private:
    void PutToSleep(Player* player)
    {
        if (!player->IsAlive() || player->IsGameMaster() || !player->IsInDist(me, FogRadius)
            || player->HasAura(SPELL_SLUMBER) || player->HasAura(SPELL_SLUMBER_PROTECTION))
            return;

        me->CastSpell(player, SPELL_SLUMBER, true);
        if (Aura* protection = player->AddAura(SPELL_SLUMBER_PROTECTION, player))
            protection->SetDuration(ProtectionDuration);
    }

    static constexpr float FogRadius = 4.0f;
    static constexpr Milliseconds FogDuration = 30s;
    static constexpr int32 ProtectionDuration = 10 * IN_MILLISECONDS;

    TaskScheduler _scheduler;
};

// 93399 - Lord Maxwell Tyrosus, by the dying Highlord
struct npc_lord_maxwell_tyrosus_farewell : public ScriptedAI
{
    npc_lord_maxwell_tyrosus_farewell(Creature* creature) : ScriptedAI(creature) { }

    void OnQuestAccept(Player* player, Quest const* quest) override
    {
        if (quest->GetQuestId() != QUEST_WE_MEET_AT_LIGHTS_HOPE)
            return;

        _scheduler.Schedule(LeaveDelay, [this, guid = player->GetGUID()](TaskContext /*context*/)
        {
            if (Player* player = ObjectAccessor::GetPlayer(*me, guid))
                player->TeleportTo(MAP_EASTERN_KINGDOMS, LightsHopeChapel.GetPositionX(), LightsHopeChapel.GetPositionY(),
                    LightsHopeChapel.GetPositionZ(), LightsHopeChapel.GetOrientation());
        });
    }

    void UpdateAI(uint32 diff) override
    {
        _scheduler.Update(diff);
    }

private:
    TaskScheduler _scheduler;
};

void AddSC_instance_broken_shore_artifact()
{
    new instance_broken_shore_artifact();
    RegisterSpellScript(spell_broken_shore_artifact_fly_in);
    RegisterSpellScript(spell_broken_shore_artifact_war_horn);
    RegisterCreatureAI(npc_broken_shore_artifact_combatant);
    RegisterCreatureAI(npc_dark_inquisitor);
    RegisterCreatureAI(boss_jailer_zerus);
    RegisterCreatureAI(npc_wrathguard_cleaver_lost_temple);
    RegisterCreatureAI(npc_eredar_deathspeaker);
    RegisterGameObjectAI(go_the_ashbringer);
    new scene_retrieving_the_ashbringer();
    RegisterSpellScript(spell_broken_shore_artifact_equip_ashbringer);
    RegisterCreatureAI(boss_balnazzar_the_risen);
    RegisterCreatureAI(npc_slumber_fog);
    RegisterCreatureAI(npc_lord_maxwell_tyrosus_farewell);
}
