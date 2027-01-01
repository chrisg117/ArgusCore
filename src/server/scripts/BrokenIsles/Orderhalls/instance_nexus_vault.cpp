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
 * The mage's The Nexus Vault (42011): scenario 1101 on map 1583, where Aluneth is won.
 * Sources: the client's DB2 data (spells, steps, events, conversations) and a retail sniff (12.1.7.71586) for places, times and order.
 * One run of one player with three deaths: every time below is one sample. What is estimated says so.
 */

#include "ScriptMgr.h"
#include "AreaTrigger.h"
#include "AreaTriggerAI.h"
#include "GameObject.h"
#include "InstanceScenario.h"
#include "InstanceScript.h"
#include "Item.h"
#include "MotionMaster.h"
#include "MoveSplineInit.h"
#include "ObjectAccessor.h"
#include "ScenarioMgr.h"
#include "ScriptedCreature.h"
#include "SpellInfo.h"
#include "SpellScript.h"
#include "TaskScheduler.h"
#include "TemporarySummon.h"
#include "Vehicle.h"
#include "titanstrike.h"
#include <bit>

namespace NexusVault
{
using Titanstrike::FindScenarioPlayer;
using Titanstrike::StartConversation;
using Titanstrike::StartConversationFor;
using Titanstrike::StepCredits;

enum Misc
{
    MAP_NEXUS_VAULT                     = 1583,
    SCENARIO_THE_NEXUS_VAULT            = 1101,
    SPAWN_GROUP_BILAAL                  = 15830,
    FACTION_TUNNEL_ABERRANT             = 1814,
    FACTION_TUNNEL_STALKER              = 1965,
    ITEM_ALUNETH                        = 127857,

    SAFE_LOC_START                      = 5448,
    SAFE_LOC_LIBRARIUM_WAY              = 5783,
    SAFE_LOC_LIBRARIUM                  = 5450,
    SAFE_LOC_VAULT                      = 5449,

    STEP_THE_AZURE_PRISONER             = 2466,
    STEP_SEEKING_ANSWERS                = 2467,
    STEP_ECHOES_OF_ANCIENT_POWER        = 2468,
    STEP_THE_WAY_OUT_IS_THROUGH         = 2469,
    STEP_CONSUMED_BY_VOID               = 2470,
    STEP_BREAKING_AND_BINDING           = 2471,
    STEP_THE_POWER_OF_AEGWYNN           = 2472,

    EVENT_AZUREGOS_FREED                = 49864,
    EVENT_LIBRARIUM_REACHED             = 49863,
    EVENT_WAY_INTO_THE_VAULT            = 49807,
    EVENT_ECHO_DEFEATED                 = 49808,
    EVENT_RIFT_REACHED                  = 49809,
    EVENT_BILAAL_DEFEATED               = 49810,
    EVENT_VAULT_LEFT                    = 49875,

    ACTION_FIGHT                        = 1,
    ACTION_BILAAL_BEATEN                = 2,
    ACTION_TO_THE_LEDGE                 = 3,
    ACTION_INTO_THE_LIBRARIUM           = 4,
    ACTION_BESIDE_THE_ECHO              = 5,
    ACTION_WITH_THE_MAGE                = 6,

    DATA_BILAAL_DEAD                    = 1,
    DATA_SCROLL_PLACED                  = 2,
    DATA_ALUNETH_TAKEN                  = 3,

    POINT_BEFORE_THE_PLATFORM           = 1,
    POINT_OVER_THE_PLATFORM             = 2,
    POINT_LANDING                       = 3,

    // Never shown: Aluneth is taken at the click
    GOSSIP_MENU_ALUNETH                 = 106756,

    ANIM_TIER_HOVERING                  = 3,
};

enum Creatures
{
    NPC_DAVES_BUNNY                     = 45396,
    NPC_AZUREGOS_FLYING                 = 104546,
    NPC_AZUREGOS_FAREWELL               = 104910,
    NPC_AZUREGOS_BOUND                  = 106699,
    NPC_SCION_OF_FIRE                   = 106700,
    NPC_SCION_OF_ICE                    = 106701,
    NPC_SCION_OF_MAGIC                  = 106702,
    NPC_CHANNELER_OF_BILAAL             = 106704,
    NPC_ECHO_OF_ALUNETH                 = 106706,
    NPC_BILAAL                          = 106708,
    NPC_STALKER                         = 106710,
    NPC_ABERRANT                        = 106569,
    NPC_CHANNELER                       = 106711,
    NPC_BILAAL_BEFORE                   = 106712,
    NPC_AZUREGOS                        = 106747,
    NPC_ALUNETH                         = 106756,
    NPC_ARCANE_PROJECTION               = 113142,
    NPC_ENERGY_OF_THE_SCROLL            = 114726, // and the next two

    GO_ICE_BARRIER_CONTROLLED           = 248515,
    GO_PORTAL_TO_THE_VAULT              = 248553,
    GO_PORTAL_TO_THE_NEXUS              = 248574,
    GO_PORTAL_TO_DALARAN                = 244510,
};

enum Conversations
{
    CONVERSATION_AZUREGOS_BOUND         = 1667,
    CONVERSATION_BREAK_MY_BONDS         = 1675,
    CONVERSATION_AZUREGOS_FREE          = 3837,
    CONVERSATION_ICE_BARRIER            = 2143,
    CONVERSATION_UNSTABLE_ENERGY        = 2146,
    CONVERSATION_ECHO_DEFEATED          = 1688,
    CONVERSATION_ON_HIS_BACK            = 3469,
    CONVERSATION_BILAAL_BEATEN_1        = 3470,
    CONVERSATION_BILAAL_BEATEN_2        = 3471,
    CONVERSATION_BILAAL_BEATEN_3        = 3472,
    CONVERSATION_THE_VAULT              = 1701,
    CONVERSATION_ALUNETH_TAKEN          = 1704,
};

enum Spells
{
    SPELL_VOID_BINDING                  = 208026,
    SPELL_ARCANE_SHIELD                 = 209811,
    SPELL_AZUREGOS_TRANSFORM            = 207752,
    SPELL_AZUREGOS_TRANSFORM_LANDED     = 207897,

    DISPLAY_AZUREGOS_ELF                = 68826,
    ANIM_KIT_WALKS_HURT                 = 5001,

    SPELL_ARCANE_MISSILES_AZUREGOS      = 227734,
    SPELL_IMPROVED_EVOCATION            = 211765,
    SPELL_CONVERSATION_RIFT             = 211763,
    SPELL_COSMETIC_ALPHA_STATE_0        = 228258,

    SPELL_VISUAL_AZUREGOS_CHANGES       = 49798,
    SPELL_AZUREGOS_CHANNEL              = 223908,
    SPELL_SUMMON_PORTAL                 = 203523,

    SPELL_FIREBALL                      = 209854,
    SPELL_BLAZE                         = 209855,
    SPELL_FROSTBOLT                     = 209851,
    SPELL_ICICLE_BARRAGE                = 209846,
    SPELL_ICICLE_HIT                    = 209848,
    SPELL_VOID_CONSUMPTION              = 209315,
    SPELL_ARCANE_ORB                    = 209853,
    SPELL_ARCANE_ORB_HIT                = 209852,
    SPELL_DARK_EMPOWERMENT              = 227731,
    SPELL_NETHERBLADE                   = 209308,
    SPELL_ARCANE_BARRAGE_ABERRANT       = 215999,
    SPELL_ARCANE_MISSILES_ABERRANT      = 209856,
    SPELL_QUICKENING_ABERRANT           = 227380,
    SPELL_SHADOWSTEP                    = 209309,
    SPELL_UNSTABLE_ENERGY_1             = 211755,
    SPELL_UNSTABLE_ENERGY_2             = 211748,
    SPELL_UNSTABLE_GROUND               = 211750,

    SPELL_ECHO_SPAWN                    = 211768,
    SPELL_ARCANE_MISSILES               = 209856,
    SPELL_ARCANE_BARRAGE                = 216901,
    SPELL_ARCANE_BARRAGE_BEHIND         = 216903,
    SPELL_ARCANE_BARRAGE_AROUND         = 216904,
    SPELL_ARCANE_BARRAGE_HIT            = 216906,
    SPELL_QUICKENING                    = 216908,

    SPELL_VOID_CHANNEL_BILAAL           = 207873,
    SPELL_VOID_CHANNEL                  = 207866,
    SPELL_REVENANT_TRANSFORM            = 207884,
    SPELL_BILAAL_SPAWN                  = 207916,
    SPELL_FEIGN_DEATH                   = 159474,
    SPELL_VOID_CONSUMPTION_BILAAL       = 209874,
    SPELL_FORCE_OF_GRAVITY              = 209863,
    SPELL_FORCE_OF_GRAVITY_1            = 209864,
    SPELL_FORCE_OF_GRAVITY_2            = 209865,
    SPELL_FORCE_OF_GRAVITY_3            = 209866,
    SPELL_GRAVITY_BOMB                  = 209869,
    SPELL_GRAVITY_BOMB_AREA             = 209870,
    SPELL_GRAVITY_BOMB_HIT              = 209871,
    SPELL_DEATH_GRIP                    = 214455,
    SPELL_DUMMY_NUKE                    = 209840,
    SPELL_CROSSWIND                     = 209867,

    SPELL_ARCANE_PROJECTION             = 225212,
    SPELL_ARCANE_PROJECTION_HIT         = 225231,
    SPELL_CRYSTALS_OF_BINDING           = 225030, // the shield against the projections
    SPELL_CRYSTALS_FIRST                = 225020, // the buttons that place the scrolls
    SPELL_CRYSTALS_SECOND               = 225027,
    SPELL_CRYSTALS_THIRD                = 225028,
    SPELL_PLACE_SCROLL_FIRST            = 225023,
    SPELL_PLACE_SCROLL_SECOND           = 225025,
    SPELL_PLACE_SCROLL_THIRD            = 225026,
    SPELL_ALUNETH_FREED                 = 225253,
    SPELL_ALUNETH                       = 211954,
};

enum AnimKits
{
    ANIM_KIT_LIES_DOWN                  = 9627,
    ANIM_KIT_GETS_UP                    = 9626
};

enum Texts
{
    SAY_AZUREGOS_LIBRARIUM              = 0, // four
    SAY_AZUREGOS_RIFT                   = 4, // four

    SAY_BILAAL_BECOME_VOID              = 0,
    SAY_BILAAL_AGGRO                    = 1,
    SAY_BILAAL_DEATH                    = 2,

    WHISPER_ALUNETH_DOME                = 0, // three, one for each dome
    WHISPER_ALUNETH_SCROLL              = 3, // one for the first scroll, one for the second
    WHISPER_ALUNETH_LAST                = 5, // three
};

constexpr uint32 SOUND_ALUNETH_FREED = 64075;

constexpr Position VaultEntrance = { 3723.76f, 7359.61f, 266.8f };
constexpr Position AzuregosFreed = { 3864.689f, 7359.581f, 268.038f, 2.619f };
constexpr Position LibrariumMiddle = { 4067.622f, 7453.76f, 267.394f, 6.169f };
constexpr Position EchoAppears = { 4067.734f, 7453.73f, 267.394f, 3.032f };
// The round middle of the Librarium is an island of the navigation mesh: no path leads over its bridge
constexpr Position LibrariumBridge = { 4103.964f, 7458.104f, 267.342f };
constexpr Position AzuregosInTheLibrarium = { 4060.566f, 7448.917f, 267.391f };
constexpr Position AzuregosBesideTheEcho = { 4076.689f, 7450.474f, 267.391f };
constexpr Position BeforeTheRift = { 4197.0f, 7417.1f, 262.6f };
// The elf runs ahead to the ledge, and leaps off it to come back as the dragon
constexpr Position AzuregosOnTheLedge = { 4200.02f, 7415.8f, 262.94f };
constexpr Position AzuregosLeaps = { 4199.46f, 7405.51f, 268.746f };
constexpr Position AzuregosAtTheRift = { 4197.229f, 7408.315f, 257.944f, 1.613f };
// Off his back at the rift again, if the flight breaks
constexpr Position MageAtTheRift = { 4196.1f, 7421.4f, 262.2f, 4.71f };
// Bilaal beaten, the dragon comes in over the platform, lands, and walks to where he opens the portal as the elf
constexpr Position AzuregosTurnsIn = { 4239.048f, 7156.74f, 281.055f };
constexpr Position AzuregosOverhead = { 4210.805f, 7104.813f, 291.9f };
constexpr Position AzuregosLands = { 4210.805f, 7104.813f, 268.1875f };
constexpr Position AzuregosWalksBy = { 4206.639f, 7095.286f, 268.4375f };
constexpr Position AzuregosOpensPortal = { 4203.973f, 7089.759f, 268.1875f, 5.236f };
constexpr Position BilaalAppears = { 4211.827f, 7105.71f, 268.904f, 1.433f };
constexpr Position PortalToTheVaultPlace = { 4210.876f, 7089.679f, 267.538f, 1.732f };
constexpr Position PortalToTheNexusPlace = { 1152.585f, 1002.016f, 309.289f, 2.212f };
constexpr Position PortalToDalaranPlace = { 4210.98f, 7105.491f, 268.199f, 0.166f };
constexpr Position AzuregosSaysFarewell = { 4203.18f, 7090.872f, 268.282f, 5.789f };

// Where the wind sets down who fell off Bilaal's platform: the four places seen
static std::array<Position, 4> const CrosswindPlaces =
{{
    { 4191.6763f, 7098.7456f, 268.2f }, { 4190.3975f, 7112.893f, 268.2f }, { 4204.652f, 7127.2725f, 268.2f }, { 4226.145f, 7088.5815f, 277.12f }
}};
constexpr float BelowThePlatformZ = 245.0f;
// A client that is slow to answer falls on through the wind, and dies below the floor of the map at about 180
constexpr float ThroughTheWindZ = 225.0f;

// Three of the ethereals come out of the way to the rift when the Echo is gone
constexpr Position ChannelerPlace = { 4172.044f, 7467.846f, 265.403f, 2.294f };
static std::array<Position, 4> const StalkersComing =
{{
    { 4171.1f, 7461.6f, 266.2f, 2.3f }, { 4172.4f, 7473.3f, 265.5f, 2.3f }, { 4129.672f, 7446.564f, 266.797f }, { 4129.623f, 7460.685f, 266.797f }
}};

static std::array<Position, 3> const DomePlaces =
{{
    { 1094.255f, 1078.578f, 310.048f, 2.163f }, { 1099.073f, 1013.62f, 310.048f, 4.075f }, { 1156.314f, 1056.771f, 310.048f, 0.162f }
}};

// The flight to the platform and the ring round it
static std::vector<Position> const ToThePlatform = { { 4199.0f, 7373.9f, 262.5f }, { 4197.0f, 7300.9f, 271.5f }, { 4201.4f, 7220.6f, 272.6f } };
static std::vector<Position> const OverThePlatform = { { 4211.2f, 7167.3f, 276.6f }, { 4203.9f, 7127.5f, 280.5f } };
static std::vector<Position> const RoundThePlatform =
{
    { 4231.3f, 7140.6f, 270.1f }, { 4246.0f, 7092.7f, 266.1f }, { 4198.8f, 7069.9f, 271.9f }, { 4177.3f, 7095.2f, 267.5f },
    { 4185.0f, 7131.5f, 274.2f }, { 4211.5f, 7142.7f, 271.0f }
};

// The Arcane Projections: how far from the middle, how high, and how many share the circle
struct ProjectionRing
{
    float X;
    float Y;
    float Z;
    float Radius;
    uint32 Count;
};
// 10.6 s round a circle of 10 yards; the later ones are a little faster
constexpr float ProjectionSpeed = 5.92f;
constexpr float LaterProjectionSpeed = 6.37f;
// The later ones come out from under Aluneth, fly outward and go round from there
constexpr Position ProjectionsComeFrom = { 1117.3f, 1047.9f, 307.31f };
constexpr float DomeRadius = 8.0f;
static std::array<ProjectionRing, 5> const FirstProjections =
{{
    { 1094.2f, 1078.4f, 309.9f, 10.0f, 2 }, { 1099.0f, 1013.9f, 309.9f, 10.0f, 2 }, { 1156.2f, 1056.6f, 309.9f, 10.0f, 2 },
    { 1117.3f, 1047.9f, 308.9f, 15.0f, 2 }, { 1117.3f, 1047.9f, 308.9f, 20.0f, 2 }
}};
static std::array<ProjectionRing, 6> const LaterProjections =
{{
    { 1117.3f, 1047.9f, 308.9f, 25.0f, 2 }, { 1117.3f, 1047.9f, 309.9f, 30.0f, 2 }, { 1117.3f, 1047.9f, 309.9f, 35.0f, 2 },
    { 1117.3f, 1047.9f, 309.9f, 40.0f, 2 }, { 1117.3f, 1047.9f, 309.9f, 45.0f, 2 }, { 1117.3f, 1047.9f, 310.9f, 50.0f, 4 }
}};

class instance_nexus_vault : public InstanceMapScript
{
public:
    instance_nexus_vault() : InstanceMapScript("instance_nexus_vault", MAP_NEXUS_VAULT) { }

    struct instance_nexus_vault_InstanceMapScript : public InstanceScript
    {
        instance_nexus_vault_InstanceMapScript(InstanceMap* map) : InstanceScript(map), _credits(map)
        {
            SetHeaders("NVA");
            SetEntranceLocation(SAFE_LOC_START);
        }

        void OnPlayerEnter(Player* /*player*/) override
        {
            if (_started)
                return;

            _started = true;
            if (InstanceScenario* scenario = sScenarioMgr->CreateInstanceScenario(instance, SCENARIO_THE_NEXUS_VAULT))
                instance->SetInstanceScenario(scenario);
        }

        void OnCreatureCreate(Creature* creature) override
        {
            switch (creature->GetEntry())
            {
                case NPC_AZUREGOS_BOUND:
                case NPC_AZUREGOS:
                case NPC_AZUREGOS_FLYING:
                case NPC_AZUREGOS_FAREWELL:
                case NPC_SCION_OF_FIRE:
                case NPC_SCION_OF_ICE:
                case NPC_SCION_OF_MAGIC:
                case NPC_BILAAL_BEFORE:
                case NPC_BILAAL:
                case NPC_ALUNETH:
                    _creatures[creature->GetEntry()] = creature->GetGUID();
                    break;
                case NPC_ARCANE_PROJECTION:
                    _projections.push_back(creature->GetGUID());
                    break;
                default:
                    break;
            }
        }

        void OnGameObjectCreate(GameObject* go) override
        {
            if (go->GetEntry() == GO_ICE_BARRIER_CONTROLLED)
                _barrier = go->GetGUID();
        }

        void OnUnitDeath(Unit* unit) override
        {
            switch (unit->GetEntry())
            {
                case NPC_SCION_OF_FIRE:
                    Act(NPC_SCION_OF_ICE, ACTION_FIGHT);
                    break;
                case NPC_SCION_OF_ICE:
                    Act(NPC_SCION_OF_MAGIC, ACTION_FIGHT);
                    break;
                case NPC_SCION_OF_MAGIC:
                    _credits.Credit(STEP_THE_AZURE_PRISONER, { EVENT_AZUREGOS_FREED });
                    break;
                case NPC_ECHO_OF_ALUNETH:
                    _credits.Credit(STEP_ECHOES_OF_ANCIENT_POWER, { EVENT_ECHO_DEFEATED });
                    break;
                default:
                    break;
            }
        }

        void SetData(uint32 type, uint32 data) override
        {
            switch (type)
            {
                case DATA_BILAAL_DEAD:
                    _credits.Credit(STEP_CONSUMED_BY_VOID, { EVENT_BILAAL_DEFEATED });
                    break;
                case DATA_SCROLL_PLACED:
                    ScrollPlaced(data);
                    break;
                case DATA_ALUNETH_TAKEN:
                    MageHears(CONVERSATION_ALUNETH_TAKEN);
                    Object(GO_PORTAL_TO_THE_NEXUS, PortalToTheNexusPlace);
                    _alunethTaken = true;
                    break;
                default:
                    break;
            }
        }

        // Which scrolls lie in their domes
        uint32 GetData(uint32 type) const override { return type == DATA_SCROLL_PLACED ? _scrolls : 0; }

        ObjectGuid GetGuidData(uint32 entry) const override
        {
            auto itr = _creatures.find(entry);
            return itr != _creatures.end() ? itr->second : ObjectGuid::Empty;
        }

        void Update(uint32 diff) override
        {
            _scheduler.Update(diff);
            _credits.Update(diff);

            InstanceScenario const* scenario = instance->GetInstanceScenario();
            ScenarioStepEntry const* step = scenario ? scenario->GetStep() : nullptr;
            uint32 const stepId = step ? step->ID : 0;
            if (stepId != _stepId)
            {
                _stepId = stepId;
                StepStarted();
            }

            _watch += diff;
            if (_watch < 250)
                return;
            _watch = 0;
            for (MapReference const& ref : instance->GetPlayers())
                if (Player* player = ref.GetSource())
                    if (player->IsAlive() && !player->IsBeingTeleported())
                        Watch(player);
        }

    private:
        void StepStarted()
        {
            switch (_stepId)
            {
                case STEP_SEEKING_ANSWERS:
                    AzuregosIsFree();
                    break;
                case STEP_ECHOES_OF_ANCIENT_POWER:
                    SetEntranceLocation(SAFE_LOC_LIBRARIUM);
                    instance->SummonCreature(NPC_ECHO_OF_ALUNETH, EchoAppears);
                    _scheduler.Schedule(550ms, [this](TaskContext) { Act(NPC_AZUREGOS, ACTION_BESIDE_THE_ECHO); });
                    break;
                case STEP_THE_WAY_OUT_IS_THROUGH:
                    MageHears(CONVERSATION_ECHO_DEFEATED, 1, Get(NPC_AZUREGOS));
                    Act(NPC_AZUREGOS, ACTION_WITH_THE_MAGE);
                    instance->SpawnGroupSpawn(SPAWN_GROUP_BILAAL, true);
                    instance->SummonCreature(NPC_CHANNELER, ChannelerPlace);
                    for (std::size_t i = 0; i < 2; ++i)
                        if (Creature* stalker = instance->SummonCreature(NPC_STALKER, StalkersComing[i]))
                        {
                            stalker->SetHomePosition(StalkersComing[i + 2]);
                            stalker->GetMotionMaster()->MovePoint(0, StalkersComing[i + 2]);
                        }
                    break;
                case STEP_CONSUMED_BY_VOID:
                    AzuregosBecomesTheDragon();
                    break;
                case STEP_BREAKING_AND_BINDING:
                    BilaalIsBeaten();
                    break;
                default:
                    break;
            }
        }

        // What waits for a player to come near
        void Watch(Player* player)
        {
            switch (_stepId)
            {
                case STEP_THE_AZURE_PRISONER:
                    // He speaks with the first steps in, however long the mage stands at the entrance
                    if (!_prisonerHeard && player->GetExactDist2d(VaultEntrance) > 5.0f)
                    {
                        _prisonerHeard = true;
                        MageHears(CONVERSATION_AZUREGOS_BOUND);
                    }
                    if (Creature* fire = Get(NPC_SCION_OF_FIRE); fire && fire->IsEngaged() && !_bondsHeard)
                    {
                        _bondsHeard = true;
                        MageHears(CONVERSATION_BREAK_MY_BONDS, 0, Get(NPC_AZUREGOS_BOUND));
                    }
                    break;
                case STEP_SEEKING_ANSWERS:
                    if (!_barrierOpen && Get(NPC_AZUREGOS))
                        if (GameObject* barrier = instance->GetGameObject(_barrier); barrier && player->IsWithinDist(barrier, 45.0f))
                        {
                            _barrierOpen = true;
                            barrier->SetGoState(GO_STATE_ACTIVE);
                            MageHears(CONVERSATION_ICE_BARRIER, 0, Get(NPC_AZUREGOS));
                        }
                    // By the second of the two gates that retail has on the way
                    if (_barrierOpen && !_energyHeard && player->GetExactDist(3957.73f, 7536.32f, 248.42f) < 25.0f)
                    {
                        _energyHeard = true;
                        MageHears(CONVERSATION_UNSTABLE_ENERGY, 0, Get(NPC_AZUREGOS));
                    }
                    if (!_librariumReached && Get(NPC_AZUREGOS) && player->GetExactDist(LibrariumMiddle) < 45.0f)
                        LibrariumReached();
                    break;
                case STEP_THE_WAY_OUT_IS_THROUGH:
                    if (!_riftReached && player->GetExactDist(BeforeTheRift) < 27.0f)
                        RiftReached();
                    break;
                case STEP_CONSUMED_BY_VOID:
                    DragonForThe(player);
                    Crosswind(player);
                    break;
                case STEP_BREAKING_AND_BINDING:
                    if (player->GetPositionX() < 2000.0f)
                        VaultReached();
                    else
                    {
                        DragonForThe(player);
                        Crosswind(player);
                    }
                    break;
                case STEP_THE_POWER_OF_AEGWYNN:
                    if (player->GetPositionX() < 2000.0f)
                        break;
                    if (_alunethTaken && !_farewell && player->GetPositionY() < 7180.0f)
                        Farewell();
                    if (!_farewell)
                        DragonForThe(player);
                    Crosswind(player);
                    break;
                default:
                    if (_farewell)
                        Crosswind(player);
                    break;
            }
        }

        // He waits at the rift for a mage on that side, and comes back for one who died or was away
        void DragonForThe(Player* player)
        {
            if (player->GetPositionY() < 7300.0f || player->GetVehicle())
                return;

            Creature* dragon = Get(NPC_AZUREGOS_FLYING);
            if (_dragonWaits)
            {
                _dragonWaits = false;
                _dragonComing = true;
                _scheduler.Schedule(2s, [this](TaskContext)
                {
                    _dragonComing = false;
                    instance->SummonCreature(NPC_AZUREGOS_FLYING, AzuregosAtTheRift);
                });
            }
            else if (!_dragonComing && (!dragon || dragon->GetPositionY() < 7300.0f))
            {
                if (dragon)
                    dragon->DespawnOrUnsummon();
                _dragonWaits = true;
            }
        }

        void AzuregosIsFree()
        {
            Creature* bound = Get(NPC_AZUREGOS_BOUND);
            if (!bound)
                return;

            bound->RemoveAurasDueToSpell(SPELL_VOID_BINDING);
            bound->SetAIAnimKitId(0);
            bound->PlayOneShotAnimKitId(ANIM_KIT_GETS_UP);
            MageHears(CONVERSATION_AZUREGOS_FREE, 0, bound);
            _scheduler.Schedule(45600ms, [this](TaskContext)
            {
                if (Creature* azuregos = Get(NPC_AZUREGOS_BOUND))
                    azuregos->CastSpell(azuregos, SPELL_AZUREGOS_TRANSFORM, true);
            });
            _scheduler.Schedule(46900ms, [this](TaskContext)
            {
                if (Creature* azuregos = Get(NPC_AZUREGOS_BOUND))
                    azuregos->DespawnOrUnsummon();
                instance->SummonCreature(NPC_AZUREGOS, AzuregosFreed);
            });
        }

        void LibrariumReached()
        {
            _librariumReached = true;
            SetEntranceLocation(SAFE_LOC_LIBRARIUM_WAY);
            _credits.Trigger(EVENT_LIBRARIUM_REACHED);
            Speech(SAY_AZUREGOS_LIBRARIUM, { 0ms, 8000ms, 16500ms, 26200ms });
            // He runs ahead to the middle of the room, and speaks on the way
            Act(NPC_AZUREGOS, ACTION_INTO_THE_LIBRARIUM);
            _scheduler.Schedule(26200ms, [this](TaskContext)
            {
                if (Creature* azuregos = Get(NPC_AZUREGOS))
                    if (Player* mage = FindScenarioPlayer(instance))
                        azuregos->SetFacingToObject(mage);
            });
            _scheduler.Schedule(31700ms, [this](TaskContext)
            {
                if (Creature* azuregos = Get(NPC_AZUREGOS))
                {
                    azuregos->SetFacingTo(0.6283f);
                    azuregos->HandleEmoteCommand(EMOTE_ONESHOT_POINT);
                }
                if (Creature* bunny = instance->SummonCreature(NPC_DAVES_BUNNY, LibrariumMiddle, nullptr, 9s))
                    bunny->CastSpell(bunny, SPELL_ECHO_SPAWN, true);
            });
            _scheduler.Schedule(39800ms, [this](TaskContext)
            {
                _credits.Credit(STEP_SEEKING_ANSWERS, { EVENT_LIBRARIUM_REACHED, EVENT_WAY_INTO_THE_VAULT });
            });
        }

        void RiftReached()
        {
            _riftReached = true;
            Act(NPC_AZUREGOS, ACTION_TO_THE_LEDGE);
            Speech(SAY_AZUREGOS_RIFT, { 4070ms, 21030ms, 25040ms, 31510ms });
            _scheduler.Schedule(9690ms, [this](TaskContext)
            {
                if (Player* mage = FindScenarioPlayer(instance))
                    mage->CastSpell(mage, SPELL_CONVERSATION_RIFT, true);
            });
            _scheduler.Schedule(34740ms, [this](TaskContext) { _credits.Credit(STEP_THE_WAY_OUT_IS_THROUGH, { EVENT_RIFT_REACHED }); });
        }

        void AzuregosBecomesTheDragon()
        {
            _dragonComing = true;
            if (Creature* azuregos = Get(NPC_AZUREGOS))
            {
                azuregos->GetMotionMaster()->Clear();
                azuregos->GetMotionMaster()->MoveJumpWithGravity(AzuregosLeaps, 8.0f, 19.865f);
            }
            _scheduler.Schedule(1620ms, [this](TaskContext)
            {
                Creature* azuregos = Get(NPC_AZUREGOS);
                if (!azuregos)
                    return;

                if (Player* mage = FindScenarioPlayer(instance))
                    azuregos->SendPlaySpellVisual(mage, SPELL_VISUAL_AZUREGOS_CHANGES, 0, 0, 0.0f);
                azuregos->CastSpell(azuregos, SPELL_COSMETIC_ALPHA_STATE_0, true);
            });
            _scheduler.Schedule(2030ms, [this](TaskContext)
            {
                _dragonComing = false;
                instance->SummonCreature(NPC_AZUREGOS_FLYING, AzuregosAtTheRift);
                if (Creature* azuregos = Get(NPC_AZUREGOS))
                    azuregos->DespawnOrUnsummon();
            });
        }

        void BilaalIsBeaten()
        {
            Act(NPC_AZUREGOS_FLYING, ACTION_BILAAL_BEATEN);
            _scheduler.Schedule(6600ms, [this](TaskContext) { MageHears(CONVERSATION_BILAAL_BEATEN_1, 0, Get(NPC_AZUREGOS_FLYING)); });
            _scheduler.Schedule(17100ms, [this](TaskContext) { MageHears(CONVERSATION_BILAAL_BEATEN_2, 0, Get(NPC_AZUREGOS_FLYING)); });
            _scheduler.Schedule(26800ms, [this](TaskContext)
            {
                if (Creature* dragon = Get(NPC_AZUREGOS_FLYING))
                    dragon->CastSpell(dragon, SPELL_AZUREGOS_CHANNEL, true);
                MageHears(CONVERSATION_BILAAL_BEATEN_3, 0, Get(NPC_AZUREGOS_FLYING));
                Object(GO_PORTAL_TO_THE_VAULT, PortalToTheVaultPlace);
            });
        }

        void VaultReached()
        {
            if (_vaultReached)
                return;

            _vaultReached = true;
            SetEntranceLocation(SAFE_LOC_VAULT);
            MageHears(CONVERSATION_THE_VAULT);
            for (ProjectionRing const& ring : FirstProjections)
                Project(ring);
        }

        void Project(ProjectionRing const& ring) const
        {
            for (uint32 i = 0; i < ring.Count; ++i)
            {
                float const angle = float(M_PI) * 2.0f * i / ring.Count;
                Position const place(ring.X + ring.Radius * std::cos(angle), ring.Y + ring.Radius * std::sin(angle), ring.Z, 0.0f);
                if (Creature* projection = instance->SummonCreature(NPC_ARCANE_PROJECTION, place))
                    projection->GetMotionMaster()->MoveCirclePath(ring.X, ring.Y, ring.Z, ring.Radius, true, 16, {}, ProjectionSpeed);
            }
        }

        void ProjectFromTheMiddle(ProjectionRing const& ring) const
        {
            for (uint32 i = 0; i < ring.Count; ++i)
            {
                Creature* projection = instance->SummonCreature(NPC_ARCANE_PROJECTION, ProjectionsComeFrom);
                if (!projection)
                    continue;

                float const outward = float(M_PI) * 2.0f * i / ring.Count;
                projection->GetMotionMaster()->LaunchMoveSpline([ring, outward](Movement::MoveSplineInit& init)
                {
                    Movement::PointsArray path;
                    path.emplace_back(ProjectionsComeFrom.GetPositionX(), ProjectionsComeFrom.GetPositionY(), ProjectionsComeFrom.GetPositionZ());
                    for (uint32 step = 0; step < 16; ++step)
                    {
                        float const angle = outward - float(M_PI) * 2.0f * step / 16;
                        path.emplace_back(ring.X + ring.Radius * std::cos(angle), ring.Y + ring.Radius * std::sin(angle), ring.Z);
                    }
                    init.MovebyPath(path);
                    init.SetFly();
                    init.SetSmooth();
                    init.SetCyclic();
                    init.SetUncompressed();
                    init.SetVelocity(LaterProjectionSpeed);
                });
            }
        }

        void ScrollPlaced(uint32 dome)
        {
            if (_scrolls & (1 << dome))
                return;

            uint32 const before = std::popcount(_scrolls);
            _scrolls |= 1 << dome;
            instance->SummonCreature(NPC_ENERGY_OF_THE_SCROLL + dome, DomePlaces[dome]);
            switch (before)
            {
                case 0:
                    for (ProjectionRing const& ring : LaterProjections)
                        ProjectFromTheMiddle(ring);
                    _scheduler.Schedule(1400ms, [this](TaskContext) { Whisper(WHISPER_ALUNETH_SCROLL); });
                    break;
                case 1:
                    Whisper(WHISPER_ALUNETH_SCROLL + 1);
                    break;
                default:
                    for (ObjectGuid const& guid : _projections)
                        if (Creature* projection = instance->GetCreature(guid))
                            projection->DespawnOrUnsummon();
                    _projections.clear();
                    if (Creature* aluneth = Get(NPC_ALUNETH))
                    {
                        aluneth->CastSpell(aluneth, SPELL_ALUNETH_FREED, true);
                        aluneth->PlayDirectSound(SOUND_ALUNETH_FREED);
                        // Retail's object to click is later than Legion: here the staff itself is taken. A client is only told of the
                        // gossip flag when there is a menu
                        aluneth->SetFaction(FACTION_FRIENDLY);
                        aluneth->SetImmuneToPC(false);
                        aluneth->SetGossipMenuId(GOSSIP_MENU_ALUNETH);
                        aluneth->SetNpcFlag(UNIT_NPC_FLAG_GOSSIP);
                    }
                    _scheduler.Schedule(4100ms, [this](TaskContext) { Whisper(WHISPER_ALUNETH_LAST); });
                    _scheduler.Schedule(12600ms, [this](TaskContext) { Whisper(WHISPER_ALUNETH_LAST + 1); });
                    _scheduler.Schedule(19900ms, [this](TaskContext) { Whisper(WHISPER_ALUNETH_LAST + 2); });
                    break;
            }
        }

        void Farewell()
        {
            _farewell = true;
            if (Creature* dragon = Get(NPC_AZUREGOS_FLYING))
                dragon->DespawnOrUnsummon();
            instance->SummonCreature(NPC_AZUREGOS_FAREWELL, AzuregosSaysFarewell);
            uint8 text = 0;
            for (Milliseconds when : { 4100ms, 10200ms, 23500ms, 33200ms, 41600ms })
                _scheduler.Schedule(when, [this, text = text++](TaskContext)
                {
                    if (Creature* azuregos = Get(NPC_AZUREGOS_FAREWELL))
                        azuregos->AI()->Talk(text, FindScenarioPlayer(instance));
                });
            _scheduler.Schedule(41400ms, [this](TaskContext)
            {
                if (Creature* azuregos = Get(NPC_AZUREGOS_FAREWELL))
                    azuregos->CastSpell(azuregos, SPELL_SUMMON_PORTAL);
            });
            _scheduler.Schedule(42900ms, [this](TaskContext)
            {
                Object(GO_PORTAL_TO_DALARAN, PortalToDalaranPlace);
                _credits.Credit(STEP_THE_POWER_OF_AEGWYNN, { EVENT_VAULT_LEFT });
            });
        }

        // Nobody falls to death from the platform: a wind throws them up and sets them down again
        void Crosswind(Player* player)
        {
            if (player->GetPositionY() > 7180.0f || player->GetPositionZ() > BelowThePlatformZ || player->GetVehicle())
                return;

            if (_fallen)
            {
                if (player->GetPositionZ() < ThroughTheWindZ)
                    SetDown(player);
                return;
            }

            _fallen = true;
            player->CastSpell(player, SPELL_CROSSWIND, true);
            _scheduler.Schedule(5s, [this, guid = player->GetGUID(), fall = ++_fall](TaskContext)
            {
                if (fall != _fall)
                    return;

                _fallen = false;
                if (Player* player = instance->GetPlayer(guid); player && player->IsAlive() && !player->IsBeingTeleported())
                    SetDown(player);
            });
        }

        void SetDown(Player* player)
        {
            ++_fall;
            _fallen = false;
            Position const* nearest = &CrosswindPlaces[0];
            for (Position const& place : CrosswindPlaces)
                if (player->GetExactDist2d(place) < player->GetExactDist2d(*nearest))
                    nearest = &place;
            Position target = *nearest;
            target.SetOrientation(player->GetOrientation());
            player->NearTeleportTo(target);
        }

        void Speech(uint8 firstText, std::array<Milliseconds, 4> const& times)
        {
            for (uint8 i = 0; i < 4; ++i)
                _scheduler.Schedule(times[i], [this, text = uint8(firstText + i)](TaskContext)
                {
                    if (Creature* azuregos = Get(NPC_AZUREGOS))
                        azuregos->AI()->Talk(text);
                });
        }

        void Whisper(uint8 text) const
        {
            Creature* aluneth = Get(NPC_ALUNETH);
            if (Player* mage = FindScenarioPlayer(instance); mage && aluneth)
                aluneth->AI()->Talk(text, mage);
        }

        void Object(uint32 entry, Position const& place) const
        {
            // A creature's object stays when the mage goes
            for (uint32 summoner : { NPC_AZUREGOS_FAREWELL, NPC_ALUNETH, NPC_AZUREGOS_FLYING })
                if (Creature* creature = Get(summoner))
                {
                    creature->SummonGameObject(entry, place, QuaternionData::fromEulerAnglesZYX(place.GetOrientation(), 0.0f, 0.0f), 0s, GO_SUMMON_TIMED_DESPAWN);
                    return;
                }
            if (Player* mage = FindScenarioPlayer(instance))
                mage->SummonGameObject(entry, place, QuaternionData::fromEulerAnglesZYX(place.GetOrientation(), 0.0f, 0.0f), 0s, GO_SUMMON_TIMED_DESPAWN);
        }

        void MageHears(uint32 conversationId, uint32 index = 0, Creature* speaker = nullptr) const
        {
            Player* mage = FindScenarioPlayer(instance);
            if (!mage)
                return;
            if (speaker)
                StartConversation(conversationId, mage, { { index, speaker } }, mage->GetGUID());
            else
                StartConversationFor(mage, conversationId);
        }

        Creature* Get(uint32 entry) const { return instance->GetCreature(GetGuidData(entry)); }

        void Act(uint32 entry, int32 action) const
        {
            if (Creature* creature = Get(entry))
                creature->AI()->DoAction(action);
        }

        StepCredits _credits;
        TaskScheduler _scheduler;
        std::unordered_map<uint32, ObjectGuid> _creatures;
        GuidVector _projections;
        ObjectGuid _barrier;
        uint32 _stepId = 0;
        uint32 _watch = 0;
        uint32 _fall = 0;
        bool _fallen = false;
        uint32 _scrolls = 0;
        bool _started = false;
        bool _prisonerHeard = false;
        bool _bondsHeard = false;
        bool _barrierOpen = false;
        bool _energyHeard = false;
        bool _librariumReached = false;
        bool _riftReached = false;
        bool _dragonWaits = false;
        bool _dragonComing = false;
        bool _vaultReached = false;
        bool _alunethTaken = false;
        bool _farewell = false;
    };

    InstanceScript* GetInstanceScript(InstanceMap* map) const override
    {
        return new instance_nexus_vault_InstanceMapScript(map);
    }
};

// 106699 - Azuregos, bound by the ethereals
struct npc_azuregos_bound : public ScriptedAI
{
    npc_azuregos_bound(Creature* creature) : ScriptedAI(creature) { }

    void JustAppeared() override
    {
        me->SetReactState(REACT_PASSIVE);
        me->SetAIAnimKitId(ANIM_KIT_LIES_DOWN);
        DoCastSelf(SPELL_VOID_BINDING, true);
    }
};

// 106700, 106701, 106702 - The Scions of Fire, Ice and Magic: they fight one after the other
struct npc_nexus_vault_scion : public ScriptedAI
{
    npc_nexus_vault_scion(Creature* creature) : ScriptedAI(creature), _waiting(creature->GetEntry() != NPC_SCION_OF_FIRE) { }

    void Reset() override
    {
        _scheduler.CancelAll();
        me->SetImmuneToAll(_waiting);
    }

    void JustAppeared() override
    {
        if (_waiting)
            DoCastSelf(SPELL_ARCANE_SHIELD, true);
    }

    // The one before is dead
    void DoAction(int32 action) override
    {
        if (action != ACTION_FIGHT)
            return;

        _waiting = false;
        me->RemoveAurasDueToSpell(SPELL_ARCANE_SHIELD);
        me->SetImmuneToAll(false);
        if (me->IsAlive() && !me->IsEngaged())
            if (Player* player = me->SelectNearestPlayer(60.0f))
                AttackStart(player);
    }

    void JustEngagedWith(Unit* /*who*/) override
    {
        switch (me->GetEntry())
        {
            case NPC_SCION_OF_FIRE:
                Every(1ms, 2500ms, SPELL_FIREBALL, true);
                Every(4700ms, 9s, SPELL_BLAZE, false);
                break;
            case NPC_SCION_OF_ICE:
                Every(1ms, 2500ms, SPELL_FROSTBOLT, true);
                Every(4s, 14s, SPELL_ICICLE_BARRAGE, false);
                break;
            default:
                Every(1s, 6500ms, SPELL_VOID_CONSUMPTION, true);
                Every(5s, 7s, SPELL_ARCANE_ORB, false);
                break;
        }
        if (me->GetEntry() != NPC_SCION_OF_FIRE)
            _scheduler.Schedule(5s, 8s, [this](TaskContext) { DoCastSelf(SPELL_DARK_EMPOWERMENT, true); });
    }

    void UpdateAI(uint32 diff) override
    {
        if (!UpdateVictim())
            return;
        _scheduler.Update(diff);
    }

private:
    void Every(Milliseconds first, Milliseconds again, uint32 spellId, bool atVictim)
    {
        _scheduler.Schedule(first, [this, again, spellId, atVictim](TaskContext task)
        {
            // The one spell waits for the end of the other
            if (me->HasUnitState(UNIT_STATE_CASTING))
            {
                task.Repeat(500ms);
                return;
            }
            if (atVictim)
                DoCastVictim(spellId);
            else
                DoCastSelf(spellId);
            task.Repeat(again);
        });
    }

    TaskScheduler _scheduler;
    bool _waiting;
};

// Two pairs of a Nexus-Stalker and an Aberrant fight each other before the Librarium. Neither wins: they stay at 65 of 100 health
// until the mage takes a hand, and the one that is left recovers
static void FightEachOther(Creature* me, uint32 enemyEntry, uint32 faction)
{
    me->m_Events.AddEventAtOffset([me, enemyEntry, faction]()
    {
        if (!me->HasStringId("NexusVaultTunnelFight") || !me->IsAlive() || me->IsEngaged())
            return;

        me->SetFaction(faction);
        Creature* enemy = me->FindNearestCreature(enemyEntry, 10.0f);
        if (!enemy)
            return;

        me->OverrideSparringHealthPct(65.0f);
        me->SetHealth(me->CountPctFromMaxHealth(65));
        me->AI()->AttackStart(enemy);
    }, 1s);
}

// 106569 - Arcane Aberrant
struct npc_nexus_vault_aberrant : public ScriptedAI
{
    npc_nexus_vault_aberrant(Creature* creature) : ScriptedAI(creature) { }

    void Reset() override
    {
        _scheduler.CancelAll();
        FightEachOther(me, NPC_STALKER, FACTION_TUNNEL_ABERRANT);
    }

    void JustEngagedWith(Unit* /*who*/) override
    {
        Every(1ms, 1200ms, SPELL_ARCANE_BARRAGE_ABERRANT);
        Every(7s, 20s, SPELL_ARCANE_MISSILES_ABERRANT);
        _scheduler.Schedule(6s, 9s, [this](TaskContext quickening)
        {
            DoCastSelf(SPELL_QUICKENING_ABERRANT, true);
            quickening.Repeat(32s);
        });
    }

    void UpdateAI(uint32 diff) override
    {
        if (!UpdateVictim())
            return;
        _scheduler.Update(diff);
    }

private:
    void Every(Milliseconds first, Milliseconds again, uint32 spellId)
    {
        _scheduler.Schedule(first, [this, again, spellId](TaskContext task)
        {
            if (me->HasUnitState(UNIT_STATE_CASTING))
            {
                task.Repeat(200ms);
                return;
            }
            DoCastVictim(spellId);
            task.Repeat(again);
        });
    }

    TaskScheduler _scheduler;
};

// 106710 - Voidtouched Nexus-Stalker
struct npc_nexus_vault_stalker : public ScriptedAI
{
    npc_nexus_vault_stalker(Creature* creature) : ScriptedAI(creature) { }

    void Reset() override
    {
        _scheduler.CancelAll();
        FightEachOther(me, NPC_ABERRANT, FACTION_TUNNEL_STALKER);
    }

    void JustEngagedWith(Unit* /*who*/) override
    {
        _scheduler.Schedule(3s, [this](TaskContext netherblade)
        {
            DoCastVictim(SPELL_NETHERBLADE);
            netherblade.Repeat(8500ms);
        });
        _scheduler.Schedule(6s, [this](TaskContext shadowstep)
        {
            DoCastVictim(SPELL_SHADOWSTEP);
            shadowstep.Repeat(17s);
        });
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

// 106751 - Unstable Energy: it goes off every 6 to 11 seconds, whoever is near. Those on the ground have the larger of its two spells
struct npc_nexus_vault_unstable_energy : public ScriptedAI
{
    npc_nexus_vault_unstable_energy(Creature* creature) : ScriptedAI(creature) { }

    void JustAppeared() override
    {
        me->SetReactState(REACT_PASSIVE);
        me->SetDisableGravity(true);
        SetCombatMovement(false);
        // The larger spell throws its caster too, and nothing is immune to it
        me->SetControlled(true, UNIT_STATE_ROOT);
        _timer = urand(0, 11000);
    }

    void EnterEvadeMode(EvadeReason /*why*/) override { }

    void UpdateAI(uint32 diff) override
    {
        if (_timer > diff)
        {
            _timer -= diff;
            return;
        }

        _timer = urand(6000, 11000);
        if (me->SelectNearestPlayer(60.0f))
            DoCastSelf(me->HasStringId("UnstableEnergyGround") ? SPELL_UNSTABLE_ENERGY_2 : SPELL_UNSTABLE_ENERGY_1);
    }

private:
    uint32 _timer = 0;
};

// 106747 - Azuregos, an elf, who goes with the mage
struct npc_azuregos_companion : public ScriptedAI
{
    static constexpr uint32 POINT_BRIDGE = 1;
    static constexpr uint32 POINT_PLACE = 2;
    static constexpr uint32 POINT_ACROSS = 3;

    npc_azuregos_companion(Creature* creature) : ScriptedAI(creature) { }

    void JustAppeared() override
    {
        me->SetReactState(REACT_PASSIVE);
        if (Player* mage = FindScenarioPlayer(me->GetMap()))
            Follow(mage);
    }

    // The story needs him
    void DamageTaken(Unit* /*attacker*/, uint32& damage, DamageEffectType /*damageType*/, SpellInfo const* /*spellInfo = nullptr*/) override
    {
        if (damage >= me->GetHealth())
            damage = 0;
    }

    void DoAction(int32 action) override
    {
        switch (action)
        {
            case ACTION_INTO_THE_LIBRARIUM:
                TakePlace(AzuregosInTheLibrarium, true);
                break;
            case ACTION_BESIDE_THE_ECHO:
                TakePlace(AzuregosBesideTheEcho, false);
                break;
            case ACTION_WITH_THE_MAGE:
                _keepsPlace = false;
                _onTheWay = false;
                if (Player* mage = FindScenarioPlayer(me->GetMap()))
                    Follow(mage);
                break;
            case ACTION_TO_THE_LEDGE:
                ToTheLedge();
                break;
            default:
                break;
        }
    }

    void MovementInform(uint32 type, uint32 id) override
    {
        if (type != POINT_MOTION_TYPE || !_onTheWay)
            return;

        switch (id)
        {
            case POINT_BRIDGE:
                me->m_Events.AddEventAtOffset([this]()
                {
                    if (_onTheWay && _keepsPlace)
                        me->GetMotionMaster()->MovePoint(POINT_PLACE, _place, false);
                }, 1ms);
                break;
            case POINT_PLACE:
                _onTheWay = false;
                break;
            case POINT_ACROSS:
                // Follows again with the next update
                _onTheWay = false;
                break;
            default:
                break;
        }
    }

    // Ahead to the ledge, whatever he was doing and however far behind he was
    void ToTheLedge()
    {
        _atTheLedge = true;
        _onTheWay = false;
        me->InterruptNonMeleeSpells(true);
        me->GetMotionMaster()->Clear();
        if (Player* mage = FindScenarioPlayer(me->GetMap()); mage && !me->IsWithinDist(mage, 20.0f))
            me->NearTeleportTo(mage->GetNearPosition(3.0f, float(M_PI)));
        // A move in the same update as the teleport would start from the old place and undo it
        me->m_Events.AddEventAtOffset([this]() { me->GetMotionMaster()->MovePoint(0, AzuregosOnTheLedge); }, 200ms);
    }

    void EnterEvadeMode(EvadeReason /*why*/) override { }

    void UpdateAI(uint32 diff) override
    {
        _evocation += diff;
        _timer += diff;
        if (_timer < 1000)
            return;
        _timer = 0;
        if (_atTheLedge)
            return;

        Player* mage = FindScenarioPlayer(me->GetMap());
        if (!mage || !mage->IsAlive())
            return;

        // In the Librarium he has places of his own, and fights from there
        if (_onTheWay)
        {
            // Something may have held him up
            _stood = me->isMoving() ? 0 : _stood + 1;
            if (_stood < 3)
                return;
            _onTheWay = false;
        }
        _stood = 0;

        if (!_keepsPlace && !me->IsWithinDist(mage, 60.0f))
        {
            me->InterruptNonMeleeSpells(true);
            me->NearTeleportTo(mage->GetNearPosition(3.0f, float(M_PI) / 2.0f));
            Follow(mage);
            return;
        }

        // A mage who runs on is not left alone for a fight
        if (!_keepsPlace && _fighting && !me->IsWithinDist(mage, 30.0f))
        {
            me->InterruptNonMeleeSpells(true);
            Follow(mage);
            return;
        }

        if (me->HasUnitState(UNIT_STATE_CASTING))
            return;

        // The mage was away
        if (!_keepsPlace && !_fighting && me->GetMotionMaster()->GetCurrentMovementGeneratorType() != FOLLOW_MOTION_TYPE)
            Follow(mage);

        // Left standing where the navigation mesh ends: over the bridge of the Librarium, or straight to the mage he still sees
        if (!_keepsPlace && !_fighting && !me->isMoving() && !me->IsWithinDist(mage, 8.0f))
        {
            auto onTheIsland = [](Unit const* unit) { return unit->GetExactDist(LibrariumMiddle) < 29.0f; };
            if (onTheIsland(me) != onTheIsland(mage) && me->GetExactDist(LibrariumBridge) > 5.0f)
            {
                GoAcross(LibrariumBridge, !onTheIsland(me), 0.0f);
                return;
            }
            if (!mage->IsFalling() && std::abs(me->GetPositionZ() - mage->GetPositionZ()) < 3.0f && me->IsWithinLOSInMap(mage))
            {
                GoAcross(mage->GetPosition(), false, 3.0f);
                return;
            }
        }

        // He fights whom the mage fights
        Unit* target = mage->IsInCombat() ? mage->GetVictim() : nullptr;
        if (!target)
            target = mage->IsInCombat() ? mage->getAttackerForHelper() : nullptr;
        if (!target || !target->IsAlive() || !me->IsValidAttackTarget(target))
        {
            if (_fighting)
                Follow(mage);
            return;
        }

        if ((!_keepsPlace && !me->IsWithinDist(mage, 30.0f)) || !me->IsWithinDist(target, 28.0f) || !me->IsWithinLOSInMap(target))
        {
            if (_fighting)
                Follow(mage);
            return;
        }

        if (!_fighting)
        {
            _fighting = true;
            me->GetMotionMaster()->Clear();
            me->StopMoving();
        }
        me->SetFacingToObject(target);
        if (_evocation > 35000)
        {
            _evocation = 0;
            DoCastSelf(SPELL_IMPROVED_EVOCATION);
        }
        else
            DoCast(target, SPELL_ARCANE_MISSILES_AZUREGOS);
    }

private:
    void TakePlace(Position const& place, bool overTheBridge)
    {
        _place = place;
        _keepsPlace = true;
        _onTheWay = true;
        _fighting = false;
        me->InterruptNonMeleeSpells(true);
        me->GetMotionMaster()->Clear();
        // One who was left behind sets out from the mage's side
        if (Player* mage = FindScenarioPlayer(me->GetMap()); mage && me->GetExactDist(place) > 65.0f)
            me->NearTeleportTo(mage->GetNearPosition(3.0f, float(M_PI) / 2.0f));
        // A move in the same update as the teleport would start from the old place and undo it
        me->m_Events.AddEventAtOffset([this, overTheBridge]()
        {
            if (!_onTheWay || !_keepsPlace)
                return;
            if (overTheBridge)
                me->GetMotionMaster()->MovePoint(POINT_BRIDGE, LibrariumBridge);
            else
                me->GetMotionMaster()->MovePoint(POINT_PLACE, _place, false);
        }, 200ms);
    }

    void GoAcross(Position const& to, bool generatePath, float distance)
    {
        _onTheWay = true;
        me->GetMotionMaster()->Clear();
        me->GetMotionMaster()->MovePoint(POINT_ACROSS, to, generatePath, {}, {}, MovementWalkRunSpeedSelectionMode::ForceRun, distance);
    }

    void Follow(Player* mage)
    {
        _fighting = false;
        if (_keepsPlace)
            return;

        me->SetFaction(mage->GetFaction());
        me->GetMotionMaster()->Clear();
        me->GetMotionMaster()->MoveFollow(mage, 3.0f, ChaseAngle(float(M_PI) / 2.0f));
    }

    uint32 _timer = 0;
    uint32 _evocation = 20000;
    bool _atTheLedge = false;
    Position _place;
    bool _keepsPlace = false;
    bool _onTheWay = false;
    uint8 _stood = 0;
    bool _fighting = false;
};

// 106706 - Echo of Aluneth
struct npc_echo_of_aluneth : public ScriptedAI
{
    npc_echo_of_aluneth(Creature* creature) : ScriptedAI(creature) { }

    void Reset() override { _scheduler.CancelAll(); }

    void JustEngagedWith(Unit* /*who*/) override
    {
        _scheduler.Schedule(5s, [this](TaskContext missiles)
        {
            if (Later(missiles))
                return;
            // It keeps the place where it first casts
            SetCombatMovement(false);
            DoCastVictim(SPELL_ARCANE_MISSILES);
            missiles.Repeat(17s, 28s);
        });
        _scheduler.Schedule(11s, [this](TaskContext barrage)
        {
            if (Later(barrage))
                return;
            // At whom it fights when the cast begins, and that way until the last orb is out
            _barrageFacing = me->GetAbsoluteAngle(me->GetVictim());
            me->SetFacingTo(_barrageFacing);
            DoCastSelf(SPELL_ARCANE_BARRAGE);
            barrage.Repeat(28s, 37s);
        });
        _scheduler.Schedule(22s, [this](TaskContext quickening)
        {
            DoCastSelf(SPELL_QUICKENING, true);
            quickening.Repeat(49s);
        });
    }

    void UpdateAI(uint32 diff) override
    {
        if (!UpdateVictim())
            return;
        _scheduler.Update(diff);
    }

    float GetBarrageFacing() const { return _barrageFacing; }

private:
    bool Later(TaskContext& task) const
    {
        if (!me->HasUnitState(UNIT_STATE_CASTING))
            return false;
        task.Repeat(500ms);
        return true;
    }

    TaskScheduler _scheduler;
    float _barrageFacing = 0.0f;
};

// 106712 - Nexus-Prince Bilaal, before the void takes him
struct npc_bilaal_before : public ScriptedAI
{
    npc_bilaal_before(Creature* creature) : ScriptedAI(creature) { }

    void JustAppeared() override
    {
        me->SetReactState(REACT_PASSIVE);
        me->SetDisableGravity(true);
        _scheduler.Schedule(1s, [this](TaskContext) { DoCastSelf(SPELL_VOID_CHANNEL_BILAAL); });
    }

    void DoAction(int32 action) override
    {
        if (action != ACTION_FIGHT || _changing)
            return;

        _changing = true;
        me->InterruptNonMeleeSpells(true);
        DoCastSelf(SPELL_REVENANT_TRANSFORM, true);
        _scheduler.Schedule(6s, [this](TaskContext)
        {
            std::list<Creature*> channelers;
            me->GetCreatureListWithEntryInGrid(channelers, NPC_CHANNELER_OF_BILAAL, 40.0f);
            for (Creature* channeler : channelers)
            {
                channeler->InterruptNonMeleeSpells(true);
                channeler->CastSpell(channeler, SPELL_FEIGN_DEATH, true);
                channeler->SetUninteractible(true);
            }
            if (Creature* bilaal = me->GetMap()->SummonCreature(NPC_BILAAL, BilaalAppears))
                bilaal->CastSpell(bilaal, SPELL_BILAAL_SPAWN, true);
            me->DespawnOrUnsummon();
        });
    }

    void UpdateAI(uint32 diff) override { _scheduler.Update(diff); }

private:
    TaskScheduler _scheduler;
    bool _changing = false;
};

// 106704 - Voidtouched Channeler, on Bilaal's platform
struct npc_bilaals_channeler : public ScriptedAI
{
    npc_bilaals_channeler(Creature* creature) : ScriptedAI(creature) { }

    void JustAppeared() override
    {
        me->SetReactState(REACT_PASSIVE);
        me->m_Events.AddEventAtOffset([this]() { DoCastSelf(SPELL_VOID_CHANNEL); }, 1s);
    }
};

// 106708 - Nexus-Prince Bilaal
struct npc_bilaal_nexus_vault : public ScriptedAI
{
    npc_bilaal_nexus_vault(Creature* creature) : ScriptedAI(creature) { }

    void JustAppeared() override { Talk(SAY_BILAAL_BECOME_VOID); }

    void Reset() override
    {
        _scheduler.CancelAll();
        for (uint32 spellId : { SPELL_FORCE_OF_GRAVITY_1, SPELL_FORCE_OF_GRAVITY_2, SPELL_FORCE_OF_GRAVITY_3, SPELL_GRAVITY_BOMB_AREA })
            me->RemoveAreaTrigger(spellId);
        me->RemoveAurasDueToSpell(SPELL_FORCE_OF_GRAVITY);
    }

    void JustEngagedWith(Unit* /*who*/) override
    {
        Talk(SAY_BILAAL_AGGRO);
        _scheduler.Schedule(1ms, [this](TaskContext consumption)
        {
            if (me->HasUnitState(UNIT_STATE_CASTING))
            {
                consumption.Repeat(500ms);
                return;
            }
            DoCastVictim(SPELL_VOID_CONSUMPTION_BILAAL);
            consumption.Repeat(8s, 22s);
        });
        _scheduler.Schedule(6s, 8s, [this](TaskContext gravity)
        {
            DoCastSelf(SPELL_FORCE_OF_GRAVITY, true);
            DoCastSelf(SPELL_FORCE_OF_GRAVITY_1, true);
            _scheduler.Schedule(4s, [this](TaskContext) { DoCastSelf(SPELL_FORCE_OF_GRAVITY_2, true); });
            _scheduler.Schedule(7s, [this](TaskContext) { DoCastSelf(SPELL_FORCE_OF_GRAVITY_3, true); });
            gravity.Repeat(40s, 42s);
        });
        _scheduler.Schedule(23s, 24s, [this](TaskContext bomb)
        {
            DoCastSelf(SPELL_GRAVITY_BOMB, true);
            bomb.Repeat(16s, 25s);
        });
        _scheduler.Schedule(29s, [this](TaskContext grip)
        {
            Unit* victim = me->GetVictim();
            if (!victim || me->IsWithinDist(victim, 15.0f) || victim->HasAura(SPELL_CROSSWIND))
            {
                grip.Repeat(2s);
                return;
            }
            DoCast(victim, SPELL_DEATH_GRIP);
            grip.Repeat(11s, 35s);
        });
        _scheduler.Schedule(1200ms, [this](TaskContext nuke)
        {
            if (Unit* victim = me->GetVictim(); victim && !me->IsWithinMeleeRange(victim) && !me->HasUnitState(UNIT_STATE_CASTING))
                DoCast(victim, SPELL_DUMMY_NUKE);
            nuke.Repeat(1200ms);
        });
    }

    void JustDied(Unit* /*killer*/) override
    {
        Talk(SAY_BILAAL_DEATH);
        Reset();
        for (MapReference const& ref : me->GetMap()->GetPlayers())
            if (Player* player = ref.GetSource())
                player->KilledMonsterCredit(NPC_BILAAL, me->GetGUID());
        if (InstanceScript* instance = me->GetInstanceScript())
            instance->SetData(DATA_BILAAL_DEAD, 1);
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

// 104546 - Azuregos, who carries the mage over the void
struct npc_azuregos_flying : public ScriptedAI
{
    npc_azuregos_flying(Creature* creature) : ScriptedAI(creature) { }

    void JustAppeared() override
    {
        me->SetReactState(REACT_PASSIVE);
        me->SetDisableGravity(true);
        me->SetAnimTier(AnimTier(ANIM_TIER_HOVERING));
    }

    void PassengerBoarded(Unit* passenger, int8 /*seatId*/, bool apply) override
    {
        if (!passenger->IsPlayer())
            return;

        if (apply)
        {
            _rider = passenger->GetGUID();
            me->RemoveNpcFlag(UNIT_NPC_FLAG_SPELLCLICK);
            StartConversation(CONVERSATION_ON_HIS_BACK, passenger, { { 0, me } }, _rider);
            _scheduler.Schedule(2400ms, [this](TaskContext) { Fly(ToThePlatform, 11.2f, POINT_BEFORE_THE_PLATFORM); });
            return;
        }

        if (_arrived)
            return;

        // Off on the way: back to the rift, where another try begins
        _scheduler.CancelAll();
        ObjectGuid rider = _rider;
        me->m_Events.AddEventAtOffset([this, rider]()
        {
            Player* player = ObjectAccessor::GetPlayer(*me, rider);
            if (player && player->IsAlive() && !player->IsBeingTeleported())
                player->NearTeleportTo(MageAtTheRift);
            me->StopMoving();
            me->GetMotionMaster()->Clear();
            me->NearTeleportTo(AzuregosAtTheRift);
            me->SetNpcFlag(UNIT_NPC_FLAG_SPELLCLICK);
        }, 100ms);
    }

    void MovementInform(uint32 type, uint32 id) override
    {
        if (type != EFFECT_MOTION_TYPE)
            return;

        if (id == POINT_BEFORE_THE_PLATFORM)
        {
            if (InstanceScript* instance = me->GetInstanceScript())
                if (Creature* bilaal = ObjectAccessor::GetCreature(*me, instance->GetGuidData(NPC_BILAAL_BEFORE)))
                    bilaal->AI()->DoAction(ACTION_FIGHT);
            _scheduler.Schedule(6300ms, [this](TaskContext) { Fly(OverThePlatform, 15.0f, POINT_OVER_THE_PLATFORM); });
        }
        else if (id == POINT_OVER_THE_PLATFORM)
        {
            _arrived = true;
            _scheduler.Schedule(1ms, [this](TaskContext)
            {
                if (Vehicle* vehicle = me->GetVehicleKit())
                    vehicle->RemoveAllPassengers();
            });
            _scheduler.Schedule(1s, [this](TaskContext) { Circle(); });
        }
    }

    void DoAction(int32 action) override
    {
        if (action != ACTION_BILAAL_BEATEN)
            return;

        _arrived = true;
        _scheduler.CancelAll();
        me->RemoveNpcFlag(UNIT_NPC_FLAG_SPELLCLICK);
        me->GetMotionMaster()->Clear();
        me->StopMoving();
        // From anywhere on his round he is overhead at the same time: what he says goes on by the clock
        _scheduler.Schedule(6070ms, [this](TaskContext)
        {
            float const way = me->GetExactDist(AzuregosTurnsIn) + AzuregosTurnsIn.GetExactDist(AzuregosOverhead);
            Fly({ AzuregosTurnsIn, AzuregosOverhead }, way / 6.06f, POINT_LANDING);
        });
        _scheduler.Schedule(12130ms, [this](TaskContext) { Fly({ AzuregosLands }, 15.0f, POINT_LANDING); });
        _scheduler.Schedule(13780ms, [this](TaskContext)
        {
            me->SetDisableGravity(false);
            me->SetAnimTier(AnimTier::Ground);
        });
        _scheduler.Schedule(15820ms, [this](TaskContext) { DoCastSelf(SPELL_AZUREGOS_TRANSFORM_LANDED, true); });
        _scheduler.Schedule(17030ms, [this](TaskContext)
        {
            me->SetDisplayId(DISPLAY_AZUREGOS_ELF);
            me->SetAIAnimKitId(ANIM_KIT_WALKS_HURT);
            me->GetMotionMaster()->LaunchMoveSpline([this](Movement::MoveSplineInit& init)
            {
                Movement::PointsArray path;
                path.emplace_back(me->GetPositionX(), me->GetPositionY(), me->GetPositionZ());
                for (Position const& position : { AzuregosWalksBy, AzuregosOpensPortal })
                    path.emplace_back(position.GetPositionX(), position.GetPositionY(), position.GetPositionZ());
                init.MovebyPath(path);
                init.SetWalk(true);
                init.SetVelocity(2.5f);
            }, POINT_LANDING);
        });
        _scheduler.Schedule(23860ms, [this](TaskContext)
        {
            me->SetAIAnimKitId(0);
            me->SetFacingTo(AzuregosOpensPortal.GetOrientation());
        });
    }

    void UpdateAI(uint32 diff) override { _scheduler.Update(diff); }

private:
    void Fly(std::vector<Position> const& way, float speed, uint32 point)
    {
        // Runs later than this call: the way has to be its own
        me->GetMotionMaster()->LaunchMoveSpline([this, way, speed](Movement::MoveSplineInit& init)
        {
            Movement::PointsArray path;
            path.emplace_back(me->GetPositionX(), me->GetPositionY(), me->GetPositionZ());
            for (Position const& position : way)
                path.emplace_back(position.GetPositionX(), position.GetPositionY(), position.GetPositionZ());
            init.MovebyPath(path);
            init.SetFly();
            init.SetSmooth();
            init.SetUncompressed();
            init.SetVelocity(speed);
        }, point);
    }

    // Round and round while they fight: one round in 28.5 s
    void Circle()
    {
        me->GetMotionMaster()->LaunchMoveSpline([this](Movement::MoveSplineInit& init)
        {
            Movement::PointsArray path;
            path.emplace_back(me->GetPositionX(), me->GetPositionY(), me->GetPositionZ());
            for (Position const& position : RoundThePlatform)
                path.emplace_back(position.GetPositionX(), position.GetPositionY(), position.GetPositionZ());
            init.MovebyPath(path);
            init.SetFly();
            init.SetSmooth();
            init.SetCyclic();
            init.SetUncompressed();
            init.SetVelocity(9.25f);
        });
    }

    TaskScheduler _scheduler;
    ObjectGuid _rider;
    bool _arrived = false;
};

// 113142 - Arcane Projection: a harmless wisp for 7 s when it is hit, and for 5 s when it flies into one of the domes
struct npc_nexus_vault_projection : public ScriptedAI
{
    npc_nexus_vault_projection(Creature* creature) : ScriptedAI(creature) { }

    void JustAppeared() override
    {
        me->SetReactState(REACT_PASSIVE);
        me->SetDisableGravity(true);
        DoCastSelf(SPELL_ARCANE_PROJECTION, true);
    }

    void DamageTaken(Unit* /*attacker*/, uint32& damage, DamageEffectType /*damageType*/, SpellInfo const* /*spellInfo = nullptr*/) override
    {
        if (damage >= me->GetHealth())
            damage = me->GetHealth() - 1;
        if (_wisp <= 0)
            _hit = true;
    }

    void EnterEvadeMode(EvadeReason /*why*/) override { }

    void UpdateAI(uint32 diff) override
    {
        bool const inDome = std::any_of(DomePlaces.begin(), DomePlaces.end(), [this](Position const& dome) { return me->GetExactDist2d(dome) < DomeRadius; });
        if (_wisp > 0)
        {
            _wisp -= diff;
            if (_wisp <= 0)
            {
                me->RemoveAurasDueToSpell(SPELL_ARCANE_PROJECTION_HIT);
                me->RemoveUnitFlag(UNIT_FLAG_UNINTERACTIBLE);
                me->SetFullHealth();
                me->CombatStop();
                DoCastSelf(SPELL_ARCANE_PROJECTION, true);
            }
        }
        else if (_hit)
            BecomeWisp(7000);
        else if (inDome && !_inDome)
            BecomeWisp(5000);

        _hit = false;
        _inDome = inDome;
    }

private:
    void BecomeWisp(int32 duration)
    {
        _wisp = duration;
        me->RemoveAurasDueToSpell(SPELL_ARCANE_PROJECTION);
        DoCastSelf(SPELL_ARCANE_PROJECTION_HIT, true);
        if (Aura* aura = me->GetAura(SPELL_ARCANE_PROJECTION_HIT))
            aura->SetDuration(duration);
        me->SetUnitFlag(UNIT_FLAG_UNINTERACTIBLE);
    }

    int32 _wisp = 0;
    bool _hit = false;
    bool _inDome = false;
};

// 106756 - Aluneth. Three scrolls, and the staff can be taken
struct npc_aluneth_nexus_vault : public ScriptedAI
{
    npc_aluneth_nexus_vault(Creature* creature) : ScriptedAI(creature) { }

    void JustAppeared() override
    {
        me->SetReactState(REACT_PASSIVE);
        me->SetDisableGravity(true);
    }

    bool OnGossipHello(Player* player) override
    {
        if (!player->HasItemCount(ITEM_ALUNETH, 1, true) && !player->AddItem(ITEM_ALUNETH, 1))
            return true;

        me->RemoveNpcFlag(UNIT_NPC_FLAG_GOSSIP);
        player->CastSpell(player, SPELL_ALUNETH, true);
        if (InstanceScript* instance = me->GetInstanceScript())
            instance->SetData(DATA_ALUNETH_TAKEN, 1);
        me->DespawnOrUnsummon();
        return true;
    }
};

// 6665 - Icicle Barrage, 6666 - Arcane Orb, 7511 - Arcane Barrage: what flies and breaks on the first it meets
template <uint32 HitSpell, bool OnGround>
struct at_nexus_vault_missile : AreaTriggerAI
{
    using AreaTriggerAI::AreaTriggerAI;

    void OnUnitEnter(Unit* unit) override
    {
        Unit* caster = at->GetCaster();
        if (_hit || !caster || !unit->IsPlayer() || !caster->IsValidAttackTarget(unit))
            return;

        _hit = true;
        if (OnGround)
            caster->CastSpell(at->GetPosition(), HitSpell, true);
        else
            caster->CastSpell(unit, HitSpell, true);
        at->Remove();
    }

private:
    bool _hit = false;
};

// Each icicle starts at the Scion and flies to a place of its own before it: within 20 yards around the middle, 23 yards ahead
struct at_nexus_vault_icicle : at_nexus_vault_missile<SPELL_ICICLE_HIT, false>
{
    using at_nexus_vault_missile::at_nexus_vault_missile;

    void OnInitialize() override
    {
        Unit* scion = at->GetCaster();
        if (!scion)
            return;

        float const angle = frand(0.0f, 2.0f * float(M_PI));
        float const away = 20.0f * std::sqrt(rand_norm());
        float const ahead = 23.0f + away * std::cos(angle);
        float const aside = away * std::sin(angle);
        Position const from = scion->GetPosition();
        Position to = from;
        scion->MovePositionToFirstCollision(to, std::hypot(ahead, aside), std::atan2(aside, ahead));

        at->Relocate(from);
        at->RelocateStationaryPosition(from);
        G3D::Vector3 const start(from.GetPositionX(), from.GetPositionY(), from.GetPositionZ());
        G3D::Vector3 const end(to.GetPositionX(), to.GetPositionY(), to.GetPositionZ());
        at->InitSplines({ start, start, end, end });
    }
};

// The orbs of the barrage are gone at the end of their way
struct at_nexus_vault_barrage_orb : at_nexus_vault_missile<SPELL_ARCANE_BARRAGE_HIT, true>
{
    using at_nexus_vault_missile::at_nexus_vault_missile;

    void OnDestinationReached() override { at->Remove(); }
};

// 216903, 216904 - Arcane Barrage: the orbs start up to 10 yards from a place 30 yards behind the Echo, and 15 yards from the Echo on
// any side. All of them fly the same way
class spell_nexus_vault_arcane_barrage : public SpellScript
{
    void SetDest(SpellDestination& dest)
    {
        bool const behind = GetSpellInfo()->Id == SPELL_ARCANE_BARRAGE_BEHIND;
        float const angle = frand(0.0f, 2.0f * float(M_PI));
        float const distance = behind ? frand(0.0f, 10.0f) : 15.0f;
        float const back = behind ? 30.0f : 0.0f;
        Position pos = GetCaster()->GetPosition();
        float facing = pos.GetOrientation();
        if (Creature* echo = GetCaster()->ToCreature())
            if (npc_echo_of_aluneth const* ai = dynamic_cast<npc_echo_of_aluneth const*>(echo->AI()))
                facing = ai->GetBarrageFacing();
        pos.m_positionX += distance * std::cos(angle) - back * std::cos(facing);
        pos.m_positionY += distance * std::sin(angle) - back * std::sin(facing);
        pos.SetOrientation(facing);
        dest.Relocate(pos);
    }

    void Register() override
    {
        OnDestinationTargetSelect += SpellDestinationTargetSelectFn(spell_nexus_vault_arcane_barrage::SetDest, EFFECT_0,
            m_scriptSpellId == SPELL_ARCANE_BARRAGE_BEHIND ? TARGET_DEST_DEST_RANDOM : TARGET_DEST_DEST_RADIUS);
    }
};

// 6667, 6668, 6669 - Force of Gravity: stronger each time
struct at_nexus_vault_gravity : AreaTriggerAI
{
    using AreaTriggerAI::AreaTriggerAI;

    void OnUnitEnter(Unit* unit) override
    {
        if (Player* player = unit->ToPlayer())
            player->ApplyMovementForce(at->GetGUID(), at->GetPosition(), Magnitude(), MovementForceType::Gravity);
    }

    void OnUnitExit(Unit* unit) override
    {
        if (Player* player = unit->ToPlayer())
            player->RemoveMovementForce(at->GetGUID());
    }

private:
    float Magnitude() const
    {
        switch (at->GetSpellId())
        {
            case SPELL_FORCE_OF_GRAVITY_1: return -2.0f;
            case SPELL_FORCE_OF_GRAVITY_2: return -4.0f;
            default: return -7.0f;
        }
    }
};

// 11418 - Unstable ground: the clouds across the way to the Librarium, which a mage blinks over
struct at_nexus_vault_unstable_ground : AreaTriggerAI
{
    using AreaTriggerAI::AreaTriggerAI;

    void OnUnitEnter(Unit* unit) override
    {
        if (Player* player = unit->ToPlayer())
            player->CastSpell(player, SPELL_UNSTABLE_GROUND, true);
    }
};

// 12642, 12643, 12644 - The domes of the vault: the crystals keep the projections off, and give the button for the scroll
struct at_nexus_vault_dome : AreaTriggerAI
{
    using AreaTriggerAI::AreaTriggerAI;

    void OnUnitEnter(Unit* unit) override
    {
        Player* player = unit->ToPlayer();
        InstanceScript* instance = at->GetInstanceScript();
        if (!player || !instance)
            return;

        uint32 const dome = Dome();
        player->CastSpell(player, SPELL_CRYSTALS_OF_BINDING, true);
        if (!(instance->GetData(DATA_SCROLL_PLACED) & (1 << dome)))
            player->CastSpell(player, Button(dome), true);
        if (!_whispered)
        {
            _whispered = true;
            if (Creature* aluneth = ObjectAccessor::GetCreature(*at, instance->GetGuidData(NPC_ALUNETH)))
                aluneth->AI()->Talk(WHISPER_ALUNETH_DOME + dome, player);
        }
    }

    void OnUnitExit(Unit* unit) override
    {
        unit->RemoveAurasDueToSpell(SPELL_CRYSTALS_OF_BINDING);
        unit->RemoveAurasDueToSpell(Button(Dome()));
    }

private:
    uint32 Dome() const { return at->GetEntry() - 12642; }

    static uint32 Button(uint32 dome)
    {
        switch (dome)
        {
            case 0: return SPELL_CRYSTALS_FIRST;
            case 1: return SPELL_CRYSTALS_SECOND;
            default: return SPELL_CRYSTALS_THIRD;
        }
    }

    bool _whispered = false;
};

// 6671 - Gravity Bomb: it lies there for 45 s until somebody steps on it
using at_nexus_vault_gravity_bomb = at_nexus_vault_missile<SPELL_GRAVITY_BOMB_HIT, true>;
using at_nexus_vault_arcane_orb = at_nexus_vault_missile<SPELL_ARCANE_ORB_HIT, false>;
using at_nexus_vault_barrage = NexusVault::at_nexus_vault_barrage_orb;

// 225023, 225025, 225026 - Placing Ancient Scroll of Meitre. The spells send the events of the step themselves
class spell_mage_place_scroll_of_meitre : public SpellScript
{
    void HandleAfterCast()
    {
        InstanceScript* instance = GetCaster()->GetInstanceScript();
        if (!instance || GetCaster()->GetMapId() != MAP_NEXUS_VAULT)
            return;
        switch (GetSpellInfo()->Id)
        {
            case SPELL_PLACE_SCROLL_FIRST: instance->SetData(DATA_SCROLL_PLACED, 0); break;
            case SPELL_PLACE_SCROLL_SECOND: instance->SetData(DATA_SCROLL_PLACED, 1); break;
            default: instance->SetData(DATA_SCROLL_PLACED, 2); break;
        }
    }

    void Register() override
    {
        AfterCast += SpellCastFn(spell_mage_place_scroll_of_meitre::HandleAfterCast);
    }
};

// 211954 - Aluneth. SPELL_EFFECT_FORCE_EQUIP_ITEM does nothing in the core
class spell_mage_wield_aluneth : public SpellScript
{
    void HandleEquip()
    {
        Player* player = GetCaster()->ToPlayer();
        if (!player)
            return;

        player->m_Events.AddEventAtOffset([player]()
        {
            Item* item = player->GetItemByEntry(ITEM_ALUNETH);
            if (item && !item->IsEquipped())
                player->SwapItem(item->GetPos(), (INVENTORY_SLOT_BAG_0 << 8) | EQUIPMENT_SLOT_MAINHAND);
        }, 100ms);
    }

    void Register() override
    {
        AfterCast += SpellCastFn(spell_mage_wield_aluneth::HandleEquip);
    }
};
}

void AddSC_instance_nexus_vault()
{
    using namespace NexusVault;
    new instance_nexus_vault();
    RegisterCreatureAI(npc_azuregos_bound);
    RegisterCreatureAI(npc_nexus_vault_scion);
    RegisterCreatureAI(npc_nexus_vault_aberrant);
    RegisterCreatureAI(npc_nexus_vault_stalker);
    RegisterCreatureAI(npc_nexus_vault_unstable_energy);
    RegisterCreatureAI(npc_azuregos_companion);
    RegisterCreatureAI(npc_echo_of_aluneth);
    RegisterCreatureAI(npc_bilaal_before);
    RegisterCreatureAI(npc_bilaals_channeler);
    RegisterCreatureAI(npc_bilaal_nexus_vault);
    RegisterCreatureAI(npc_azuregos_flying);
    RegisterCreatureAI(npc_nexus_vault_projection);
    RegisterCreatureAI(npc_aluneth_nexus_vault);
    RegisterAreaTriggerAI(at_nexus_vault_icicle);
    RegisterAreaTriggerAI(at_nexus_vault_arcane_orb);
    RegisterAreaTriggerAI(at_nexus_vault_barrage);
    RegisterAreaTriggerAI(at_nexus_vault_gravity);
    RegisterAreaTriggerAI(at_nexus_vault_gravity_bomb);
    RegisterAreaTriggerAI(at_nexus_vault_unstable_ground);
    RegisterAreaTriggerAI(at_nexus_vault_dome);
    RegisterSpellScript(spell_nexus_vault_arcane_barrage);
    RegisterSpellScript(spell_mage_place_scroll_of_meitre);
    RegisterSpellScript(spell_mage_wield_aluneth);
}
