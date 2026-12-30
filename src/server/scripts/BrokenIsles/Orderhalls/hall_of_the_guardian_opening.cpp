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
 * The mage opens the Hall of the Guardian: The Champion's Return (41114), Unlocked Potential (41125), The Great Akazamzarak (41112), The
 * Only Way to Travel (41113), The Tirisgarde Reborn (41124) and A Conjuror's Duty (41141); Akazamzarak's show in Dalaran and the people of
 * the hall.
 * Sources: a retail sniff (12.1.7.71586) of one player for places, times and order, and the client's DB2 data. The order of the three tricks
 * is the one seen once.
 */

#include "ScriptMgr.h"
#include "ConditionMgr.h"
#include "Creature.h"
#include "DB2Stores.h"
#include "GameObject.h"
#include "GameObjectAI.h"
#include "GameTables.h"
#include "Item.h"
#include "Map.h"
#include "MotionMaster.h"
#include "MoveSplineInit.h"
#include "ObjectAccessor.h"
#include "ObjectMgr.h"
#include "PassiveAI.h"
#include "PhasingHandler.h"
#include "Player.h"
#include "QuestDef.h"
#include "ScriptedCreature.h"
#include "SpellAuraEffects.h"
#include "TaskScheduler.h"
#include "TemporarySummon.h"
#include <algorithm>
#include <array>

namespace HallOfTheGuardian
{
enum Misc
{
    QUEST_THE_GREAT_AKAZAMZARAK             = 41112,
    QUEST_THE_ONLY_WAY_TO_TRAVEL            = 41113,
    QUEST_THE_TIRISGARDE_REBORN             = 41124,
    QUEST_UNLOCKED_POTENTIAL                = 41125,
    QUEST_A_CONJURORS_DUTY                  = 41141,

    CREDIT_PORTAL_TO_DALARAN                = 97377,
    CREDIT_NEW_TITLE                        = 103193,

    MAP_DALARAN                             = 1220,
    MAP_HALL_OF_THE_GUARDIAN                = 1513,

    NPC_MERYL_FELSTORM                      = 102700,
    NPC_AKAZAMZARAK                         = 103092,
    NPC_CONJURED_RABBIT                     = 103098,
    NPC_CITIZEN_1                           = 103116,
    NPC_CITIZEN_2                           = 103118,
    NPC_CITIZEN_3                           = 103119,
    NPC_CITIZEN_VOLUNTEER                   = 103120,
    NPC_JULI_STORMKETTLE                    = 103163,
    NPC_EDIRAH                              = 103165,
    NPC_UTHELNAY                            = 103169,
    NPC_VARENTHAS                           = 103170,
    NPC_KALEC                               = 112163,
    NPC_MODERA                              = 112164,
    NPC_VARGOTH                             = 112165,
    NPC_MELIS                               = 112166,
    NPC_PORTAL_TO_IRONFORGE                 = 103187,
    NPC_PORTAL_TO_THE_EXODAR                = 103189,
    NPC_PORTAL_TO_ORGRIMMAR                 = 103191,
    NPC_PORTAL_TO_THE_BOREAN_TUNDRA         = 103192,
    NPC_PORTAL_TO_DALARAN                   = 112169,

    GO_TIP_BUCKET                           = 247018,

    SPELL_AKAZAMZARAKS_HAT                  = 203826,
    SPELL_RABBIT_OUT_OF_A_HAT               = 203811,
    SPELL_SUMMON_RABBIT                     = 203818,
    SPELL_NOTHING_UP_MY_SLEEVE              = 203830,
    SPELL_SUMMON_PORTALS                    = 204279,
    SPELL_FADE_OUT                          = 178377,
    SPELL_ZONE_BREADCRUMB_ALREADY_OBTAINED  = 215269,

    DATA_SCENE_OVER                         = 1
};

enum Texts
{
    SAY_AKAZAMZARAK_PATTER                  = 0,
    SAY_AKAZAMZARAK_RABBIT                  = 1,
    SAY_AKAZAMZARAK_RABBIT_OUT              = 2,
    SAY_AKAZAMZARAK_SLEEVE                  = 3,
    SAY_AKAZAMZARAK_SLEEVE_DONE             = 4,
    SAY_AKAZAMZARAK_VOLUNTEER               = 5,
    SAY_AKAZAMZARAK_PICK_A_CARD             = 6,
    SAY_AKAZAMZARAK_NOT_THAT_CARD           = 7,
    SAY_AKAZAMZARAK_TIP                     = 8,
    SAY_AKAZAMZARAK_SHOW_IS_OVER            = 9,
    SAY_AKAZAMZARAK_THE_WARDS               = 10,
    SAY_AKAZAMZARAK_PIECE_OF_CAKE           = 11,
    SAY_AKAZAMZARAK_NO_SWEAT                = 12,
    SAY_AKAZAMZARAK_PORTALS_ARE_GOOD        = 13,

    SAY_VOLUNTEER_CARD                      = 0,

    SAY_MERYL_PORTALS                       = 3,
    SAY_MERYL_SPEECH_1                      = 4,
    SAY_MERYL_SPEECH_2                      = 5,
    SAY_MERYL_SPEECH_3                      = 6,
    SAY_MERYL_SPEECH_4                      = 7,
    SAY_MERYL_SPEECH_5                      = 8,
    SAY_MERYL_TITLE_1                       = 9,
    SAY_MERYL_TITLE_2                       = 10,
    SAY_MERYL_TITLE_3                       = 11,
    SAY_MERYL_PERSONAL_BUSINESS             = 12
};

constexpr Position AkazamzarakOnTheStairs = { -933.6684f, 4475.373f, 736.2466f, 0.49f };
constexpr Position AkazamzarakBelowTheStairs = { -931.17f, 4474.04f, 733.805f, 0.57f };
constexpr Position CardVolunteerPlace = { -932.66f, 4475.79f, 734.32f };

struct Walker
{
    uint32 Entry;
    Position Start;
    std::vector<Position> Way;
};

// The crowd goes home when the show is over
static std::vector<Walker> const Crowd =
{
    { NPC_CITIZEN_1,         { -928.57f, 4473.66f, 733.84f, 2.97f }, { { -918.08f, 4457.62f, 734.91f }, { -910.95f, 4447.53f, 735.74f } } },
    { NPC_CITIZEN_2,         { -928.01f, 4476.75f, 733.91f, 3.38f }, { { -911.90f, 4476.94f, 733.99f }, { -901.99f, 4481.46f, 732.58f }, { -896.18f, 4485.16f, 731.47f } } },
    { NPC_CITIZEN_3,         { -930.47f, 4480.33f, 733.84f, 4.11f }, { { -942.72f, 4482.24f, 733.79f }, { -954.14f, 4480.30f, 734.04f }, { -964.96f, 4477.75f, 734.20f } } },
    { NPC_CITIZEN_VOLUNTEER, { -930.19f, 4478.44f, 733.75f, 3.69f }, { { -919.82f, 4486.12f, 733.50f }, { -915.21f, 4491.63f, 732.87f }, { -909.85f, 4498.49f, 732.43f } } }
};

// The mages: where they step out of a portal, where they listen, and the way they leave
struct Mage
{
    uint32 Entry;
    Position Portal;
    Position Place;
    std::vector<Position> Way;
};

static std::vector<Mage> const Mages =
{
    { NPC_KALEC, { -817.4583f, 4708.684f, 940.159f, 4.68034f }, { -813.8177f, 4694.513f, 939.7467f, 6.14483f },
        { { -806.89f, 4703.11f, 939.93f } } },
    { NPC_MODERA, { -822.3229f, 4678.177f, 940.159f, 1.54253f }, { -813.8542f, 4690.893f, 939.7467f, 0.12892f },
        { { -813.00f, 4693.34f, 939.86f }, { -810.15f, 4705.78f, 939.88f } } },
    { NPC_VARGOTH, { -815.4271f, 4676.955f, 940.159f, 1.68026f }, { -813.3333f, 4687.760f, 939.7467f, 0.41910f },
        { { -827.69f, 4690.61f, 939.96f }, { -845.23f, 4694.12f, 939.99f }, { -858.50f, 4697.69f, 939.99f }, { -868.64f, 4699.15f, 933.45f },
          { -877.48f, 4699.99f, 933.39f }, { -882.88f, 4698.11f, 931.39f }, { -895.86f, 4686.23f, 931.39f } } },
    { NPC_MELIS, { -811.1754f, 4707.792f, 940.159f, 4.44384f }, { -812.2014f, 4697.432f, 939.7467f, 5.38998f },
        { { -828.94f, 4696.95f, 939.96f }, { -840.27f, 4698.25f, 939.99f }, { -840.88f, 4709.46f, 939.99f }, { -840.52f, 4726.47f, 939.99f },
          { -851.31f, 4730.66f, 940.02f } } },
    { NPC_JULI_STORMKETTLE, { -809.4358f, 4678.859f, 940.159f, 2.18065f }, { -811.6962f, 4685.747f, 939.7467f, 0.79578f },
        { { -825.64f, 4688.09f, 939.94f }, { -838.45f, 4692.96f, 939.99f }, { -841.69f, 4698.97f, 939.99f }, { -840.93f, 4709.46f, 939.99f },
          { -840.19f, 4721.51f, 939.99f }, { -843.48f, 4729.45f, 939.99f }, { -854.15f, 4731.35f, 939.99f } } },
    { NPC_EDIRAH, { -804.2396f, 4682.648f, 940.159f, 1.99891f }, { -808.1337f, 4684.616f, 939.8754f, 1.11184f },
        { { -813.74f, 4680.24f, 939.86f }, { -817.93f, 4679.46f, 939.88f }, { -824.27f, 4681.64f, 939.94f }, { -830.27f, 4679.21f, 939.99f } } },
    { NPC_UTHELNAY, { -805.4323f, 4704.077f, 940.159f, 3.91847f }, { -809.8820f, 4699.332f, 939.7467f, 5.20729f },
        { { -819.97f, 4695.75f, 939.87f }, { -825.69f, 4694.65f, 939.93f }, { -835.29f, 4695.47f, 939.99f }, { -850.53f, 4697.11f, 939.99f },
          { -858.23f, 4697.54f, 939.99f }, { -868.69f, 4699.02f, 933.45f }, { -877.24f, 4700.01f, 933.39f }, { -882.44f, 4702.48f, 931.39f },
          { -893.94f, 4708.54f, 931.42f } } },
    { NPC_VARENTHAS, { -802.0938f, 4699.039f, 940.159f, 3.55610f }, { -806.9080f, 4699.726f, 939.8754f, 5.02212f },
        { { -806.01f, 4689.91f, 939.86f }, { -805.26f, 4681.32f, 939.91f } } }
};

struct PortalPlace
{
    uint32 Entry;
    Position Place;
};

static constexpr std::array<PortalPlace, 8> Portals =
{ {
    { NPC_PORTAL_TO_DALARAN,           { -822.297f, 4677.949f, 940.159f, 0.0f } },
    { NPC_PORTAL_TO_DALARAN,           { -815.444f, 4677.025f, 940.159f, 0.0f } },
    { NPC_PORTAL_TO_DALARAN,           { -817.314f, 4708.924f, 940.159f, 4.725f } },
    { NPC_PORTAL_TO_DALARAN,           { -811.102f, 4707.918f, 940.159f, 4.163f } },
    { NPC_PORTAL_TO_THE_EXODAR,        { -804.092f, 4682.669f, 940.159f, 0.0f } },
    { NPC_PORTAL_TO_IRONFORGE,         { -809.175f, 4678.738f, 940.159f, 0.0f } },
    { NPC_PORTAL_TO_ORGRIMMAR,         { -805.389f, 4704.267f, 940.159f, 3.953f } },
    { NPC_PORTAL_TO_THE_BOREAN_TUNDRA, { -802.170f, 4699.104f, 940.159f, 3.592f } }
} };

constexpr Position MerylAtTheForge = { -798.9618f, 4702.4507f, 940.0676f, 6.14125f };
constexpr Position MerylBeforeTheMages = { -800.5886f, 4691.070f, 940.0757f, 3.05531f };
constexpr Position MerylPaces1 = { -803.47f, 4695.14f, 939.90f };
constexpr Position MerylPaces2 = { -805.32f, 4686.44f, 939.89f };
constexpr Position AkazamzarakInTheHall = { -808.6111f, 4693.9946f, 939.7467f, 6.10912f };
static std::vector<Position> const AkazamzarakLooksAround =
{
    { -825.06f, 4697.48f, 939.92f }, { -836.57f, 4699.71f, 939.99f }, { -840.92f, 4705.16f, 939.99f }, { -840.85f, 4713.54f, 939.99f }
};

// On foot along a way that was seen, without looking for another
static void Walk(Creature* creature, std::vector<Position> const& way)
{
    creature->SetWalk(true);
    creature->GetMotionMaster()->LaunchMoveSpline([creature, way](Movement::MoveSplineInit& init)
    {
        Movement::PointsArray path;
        path.emplace_back(creature->GetPositionX(), creature->GetPositionY(), creature->GetPositionZ());
        for (Position const& point : way)
            path.emplace_back(point.GetPositionX(), point.GetPositionY(), point.GetPositionZ());
        init.MovebyPath(path);
        init.SetWalk(true);
        // The last point of a way has an orientation only where somebody stays
        if (way.back().GetOrientation() != 0.0f)
            init.SetFacing(way.back().GetOrientation());
    });
}

// A scene only its mage sees, led by Meryl or by Akazamzarak. When it is over, the phases of the mage bring the people it left behind; a mage
// who leaves in the middle finds them there on coming back. The AI is given to a summoned creature by hand: its template has another script or none
struct SceneAI : public ScriptedAI
{
    SceneAI(Creature* creature, Player const* mage, uint32 questId = 0)
        : ScriptedAI(creature, sObjectMgr->GetScriptId("quest_mage_hall_opening")), _mage(mage->GetGUID()), _questId(questId)
    {
        creature->RemoveNpcFlag(UNIT_NPC_FLAG_GOSSIP | UNIT_NPC_FLAG_QUESTGIVER);
    }

    virtual void Begin(Player* mage) = 0;

    uint32 GetData(uint32 type) const override
    {
        return type == DATA_SCENE_OVER && _over ? 1 : 0;
    }

    void UpdateAI(uint32 diff) override
    {
        Player const* mage = GetMage();
        if (!mage || (_questId && mage->GetQuestStatus(_questId) == QUEST_STATUS_NONE))
        {
            End();
            return;
        }
        _scheduler.Update(diff);
    }

protected:
    Player* GetMage() const { return ObjectAccessor::GetPlayer(*me, _mage); }

    Creature* Summon(uint32 entry, Position const& place, Milliseconds duration, bool staysToTheEnd = true)
    {
        Creature* creature = me->SummonCreature(entry, place, TEMPSUMMON_TIMED_DESPAWN, duration, 0, 0, _mage);
        if (creature)
        {
            creature->RemoveNpcFlag(UNIT_NPC_FLAG_GOSSIP | UNIT_NPC_FLAG_QUESTGIVER);
            if (staysToTheEnd)
                _cast.push_back(creature->GetGUID());
        }
        return creature;
    }

    template<typename Action>
    void At(Milliseconds time, Action action)
    {
        _scheduler.Schedule(time, [action](TaskContext) { action(); });
    }

    template<typename Action>
    void With(ObjectGuid const& guid, Action action) const
    {
        if (Creature* creature = ObjectAccessor::GetCreature(*me, guid))
            action(creature);
    }

    // The people of the phases take over
    void Over()
    {
        _over = true;
        if (Player* mage = GetMage())
            PhasingHandler::OnConditionChange(mage);
    }

    void End()
    {
        _scheduler.CancelAll();
        Over();
        for (ObjectGuid const& guid : _cast)
            With(guid, [](Creature* creature) { creature->DespawnOrUnsummon(); });
        me->DespawnOrUnsummon();
    }

    ObjectGuid _mage;

private:
    TaskScheduler _scheduler;
    GuidVector _cast;
    uint32 _questId;
    bool _over = false;
};

// The Great Akazamzarak is hired: he comes down, and the crowd goes
struct TipSceneAI : public SceneAI
{
    using SceneAI::SceneAI;

    void Begin(Player* /*mage*/) override
    {
        DoCastSelf(SPELL_AKAZAMZARAKS_HAT, true);
        GuidVector crowd;
        for (Walker const& citizen : Crowd)
        {
            Creature* creature = Summon(citizen.Entry, citizen.Start, 20s, false);
            crowd.push_back(creature ? creature->GetGUID() : ObjectGuid::Empty);
        }

        At(350ms, [this] { Talk(SAY_AKAZAMZARAK_TIP); });
        At(3300ms, [this] { me->GetMotionMaster()->MoveJump(AkazamzarakBelowTheStairs, 5.7f, 5.0f, EVENT_JUMP, AkazamzarakBelowTheStairs.GetOrientation()); });
        At(3900ms, [this] { Talk(SAY_AKAZAMZARAK_SHOW_IS_OVER); });
        At(5s, [this, crowd]
        {
            for (std::size_t i = 0; i < crowd.size(); ++i)
                With(crowd[i], [i](Creature* citizen) { Walk(citizen, Crowd[i].Way); });
        });
        At(8700ms, [this] { End(); });
    }
};

// The Only Way to Travel: the portal to the hall
struct PortalSceneAI : public SceneAI
{
    using SceneAI::SceneAI;

    void Begin(Player* /*mage*/) override
    {
        DoCastSelf(SPELL_AKAZAMZARAKS_HAT, true);
        At(1300ms, [this] { Talk(SAY_AKAZAMZARAK_THE_WARDS); });
        At(3700ms, [this] { DoCastSelf(SPELL_SUMMON_PORTALS); });
        At(7400ms, [this] { Talk(SAY_AKAZAMZARAK_PIECE_OF_CAKE); });
        At(8s, [this] { Over(); }); // his portal is there
        At(9600ms, [this] { Walk(me, { { -930.18f, 4472.77f, 733.74f } }); });
        At(11300ms, [this] { End(); });
    }
};

// The Only Way to Travel is done: the mages come, and Meryl speaks
struct SpeechSceneAI : public SceneAI
{
    using SceneAI::SceneAI;

    void Begin(Player* /*mage*/) override
    {
        if (Creature* akazamzarak = Summon(NPC_AKAZAMZARAK, AkazamzarakInTheHall, 2min))
        {
            _akazamzarak = akazamzarak->GetGUID();
            akazamzarak->CastSpell(akazamzarak, SPELL_AKAZAMZARAKS_HAT, true);
        }

        At(2200ms, [this]
        {
            Talk(SAY_MERYL_PORTALS);
            Walk(me, { { -800.0f, 4693.30f, 940.07f }, { -800.53f, 4691.15f, 940.0f, MerylBeforeTheMages.GetOrientation() } });
        });
        At(7s, [this]
        {
            With(_akazamzarak, [](Creature* akazamzarak)
            {
                akazamzarak->AI()->Talk(SAY_AKAZAMZARAK_NO_SWEAT);
                akazamzarak->CastSpell(akazamzarak, SPELL_SUMMON_PORTALS);
            });
        });
        At(9900ms, [this]
        {
            for (PortalPlace const& portal : Portals)
                Summon(portal.Entry, portal.Place, 61s, false);
        });
        At(13200ms, [this]
        {
            With(_akazamzarak, [](Creature* akazamzarak)
            {
                akazamzarak->AI()->Talk(SAY_AKAZAMZARAK_PORTALS_ARE_GOOD);
                Walk(akazamzarak, AkazamzarakLooksAround);
            });
        });
        At(15100ms, [this]
        {
            for (Mage const& mage : Mages)
                if (Creature* creature = Summon(mage.Entry, mage.Portal, 2min))
                    _mages.push_back(creature->GetGUID());
        });
        At(15900ms, [this]
        {
            for (ObjectGuid const& guid : _mages)
                With(guid, [](Creature* creature)
                {
                    auto mage = std::find_if(Mages.begin(), Mages.end(), [creature](Mage const& m) { return m.Entry == creature->GetEntry(); });
                    if (mage != Mages.end())
                        Walk(creature, { mage->Place });
                });
        });
        At(22800ms, [this] { Walk(me, { MerylPaces1 }); });
        At(23s, [this] { Talk(SAY_MERYL_SPEECH_1); });
        At(31400ms, [this] { Talk(SAY_MERYL_SPEECH_2); Walk(me, { MerylPaces2 }); });
        At(33s, [this] { With(_akazamzarak, [](Creature* akazamzarak) { akazamzarak->DespawnOrUnsummon(); }); });
        At(41200ms, [this] { Talk(SAY_MERYL_SPEECH_3); Walk(me, { MerylBeforeTheMages }); });
        At(52200ms, [this] { Talk(SAY_MERYL_SPEECH_4); });
        At(58200ms, [this]
        {
            for (ObjectGuid const& guid : _mages)
                With(guid, [](Creature* creature) { creature->HandleEmoteCommand(EMOTE_ONESHOT_CHEER); });
        });
        At(63100ms, [this] { Talk(SAY_MERYL_SPEECH_5); });
        At(65900ms, [this] { End(); });
    }

private:
    ObjectGuid _akazamzarak;
    GuidVector _mages;
};

// The Tirisgarde Reborn: the mage becomes a Conjuror, and the mages go to their work
struct TitleSceneAI : public SceneAI
{
    using SceneAI::SceneAI;

    void Begin(Player* /*mage*/) override
    {
        for (Mage const& mage : Mages)
            if (Creature* creature = Summon(mage.Entry, mage.Place, 2min))
                _mages.push_back(creature->GetGUID());

        At(1700ms, [this] { Talk(SAY_MERYL_TITLE_1, GetMage()); });
        At(13900ms, [this] { Talk(SAY_MERYL_TITLE_2); });
        At(14500ms, [this]
        {
            for (ObjectGuid const& guid : _mages)
                With(guid, [](Creature* creature)
                {
                    auto mage = std::find_if(Mages.begin(), Mages.end(), [creature](Mage const& m) { return m.Entry == creature->GetEntry(); });
                    if (mage != Mages.end())
                        Walk(creature, mage->Way);
                });
        });
        At(24700ms, [this]
        {
            Talk(SAY_MERYL_TITLE_3);
            if (Player* mage = GetMage())
                mage->KilledMonsterCredit(CREDIT_NEW_TITLE);
        });
        At(32s, [this] { Talk(SAY_MERYL_PERSONAL_BUSINESS); });
        At(35700ms, [this] { DoCastSelf(SPELL_FADE_OUT, true); });
        At(46500ms, [this] { End(); });
    }

private:
    GuidVector _mages;
};

template<typename Scene>
static void StartScene(Player* mage, uint32 leader, Position const& place, uint32 questId = 0)
{
    Creature* creature = mage->SummonCreature(leader, place, TEMPSUMMON_TIMED_DESPAWN, 3min, 0, 0, mage->GetGUID());
    if (!creature)
        return;

    Scene* scene = new Scene(creature, mage, questId);
    if (creature->AIM_Initialize(scene))
        scene->Begin(mage);
}

// A scene's leader who has not given way yet
static Creature* FindRunningScene(WorldObject const* mage)
{
    for (uint32 leader : { uint32(NPC_MERYL_FELSTORM), uint32(NPC_AKAZAMZARAK) })
    {
        std::vector<Creature*> creatures;
        mage->GetCreatureListWithOptionsInGrid(creatures, 300.0f, { .CreatureId = leader, .PrivateObjectOwnerGuid = mage->GetGUID() });
        for (Creature* creature : creatures)
            if (dynamic_cast<SceneAI*>(creature->AI()) && !creature->AI()->GetData(DATA_SCENE_OVER))
                return creature;
    }
    return nullptr;
}

// Whoever a scene leaves behind is not there while it runs
class condition_mage_scene_over : public ConditionScript
{
public:
    condition_mage_scene_over() : ConditionScript("condition_mage_scene_over") { }

    bool OnConditionCheck(Condition const* condition, ConditionSourceInfo& sourceInfo) override
    {
        WorldObject const* mage = sourceInfo.mConditionTargets[condition->ConditionTarget];
        return !mage || !mage->IsInWorld() || !FindRunningScene(mage);
    }
};

class quest_mage_hall_opening : public QuestScript
{
public:
    quest_mage_hall_opening() : QuestScript("quest_mage_hall_opening") { }

    // The adventure map's zone quests: Paradise Lost, The Tranquil Forest, Stormheim (both factions), The Lone Mountain
    static constexpr std::array<uint32, 5> ZoneQuests = { 39718, 39731, 39735, 39864, 39733 };

    void OnQuestStatusChange(Player* player, Quest const* quest, QuestStatus oldStatus, QuestStatus newStatus) override
    {
        bool const taken = oldStatus == QUEST_STATUS_NONE && newStatus != QUEST_STATUS_NONE && newStatus != QUEST_STATUS_REWARDED;
        switch (quest->GetQuestId())
        {
            case QUEST_THE_ONLY_WAY_TO_TRAVEL:
                if (taken && player->GetMapId() == MAP_DALARAN)
                    StartScene<PortalSceneAI>(player, NPC_AKAZAMZARAK, AkazamzarakBelowTheStairs, quest->GetQuestId());
                else if (newStatus == QUEST_STATUS_REWARDED && player->GetMapId() == MAP_HALL_OF_THE_GUARDIAN)
                    StartScene<SpeechSceneAI>(player, NPC_MERYL_FELSTORM, MerylAtTheForge);
                break;
            case QUEST_THE_TIRISGARDE_REBORN:
                if (taken && player->GetMapId() == MAP_HALL_OF_THE_GUARDIAN)
                    StartScene<TitleSceneAI>(player, NPC_MERYL_FELSTORM, MerylBeforeTheMages, quest->GetQuestId());
                break;
            case QUEST_A_CONJURORS_DUTY:
                // A zone may have been chosen before, as every hall's map offers them: this spell is the credit for that case
                if (taken && std::any_of(ZoneQuests.begin(), ZoneQuests.end(), [player](uint32 zoneQuest) { return player->GetQuestStatus(zoneQuest) != QUEST_STATUS_NONE; }))
                    player->CastSpell(player, SPELL_ZONE_BREADCRUMB_ALREADY_OBTAINED, true);
                break;
            default:
                break;
        }

        PhasingHandler::OnConditionChange(player);
    }

    void OnQuestObjectiveChange(Player* player, Quest const* quest, QuestObjective const& objective, int32 oldAmount, int32 newAmount) override
    {
        if (quest->GetQuestId() == QUEST_THE_GREAT_AKAZAMZARAK && objective.ObjectID == GO_TIP_BUCKET && newAmount > oldAmount)
            StartScene<TipSceneAI>(player, NPC_AKAZAMZARAK, AkazamzarakOnTheStairs);
    }
};

// 103092 - The Great Akazamzarak in the streets of Dalaran
struct npc_akazamzarak_show : public ScriptedAI
{
    npc_akazamzarak_show(Creature* creature) : ScriptedAI(creature), _summons(creature) { }

    void Reset() override
    {
        _scheduler.CancelAll();
        _summons.DespawnAll();
        DoCastSelf(SPELL_AKAZAMZARAKS_HAT, true);

        _scheduler.Schedule(5s, [this](TaskContext context)
        {
            Talk(SAY_AKAZAMZARAK_PATTER);
            context.Repeat(16s, 20s);
        });
        _scheduler.Schedule(20s, [this](TaskContext context)
        {
            switch (_trick)
            {
                case 0: Rabbit(); break;
                case 1: Sleeve(); break;
                default: Card(); break;
            }
            _trick = (_trick + 1) % 3;
            context.Repeat(90s, 102s);
        });
    }

    // The rabbit runs about him
    void JustSummoned(Creature* summon) override
    {
        _summons.Summon(summon);
        if (summon->GetEntry() != NPC_CONJURED_RABBIT)
            return;

        summon->DespawnOrUnsummon(10500ms);
        ObjectGuid guid = summon->GetGUID();
        auto hop = [this, guid](Milliseconds time, Position const& to)
        {
            _scheduler.Schedule(time, [this, guid, to](TaskContext)
            {
                if (Creature* rabbit = ObjectAccessor::GetCreature(*me, guid))
                    rabbit->GetMotionMaster()->MovePoint(0, to, false);
            });
        };
        hop(1ms, { -936.04f, 4469.46f, 736.40f });
        hop(2350ms, { -934.63f, 4475.66f, 736.41f });
        hop(5300ms, { -940.55f, 4468.82f, 736.27f });
        hop(6900ms, { -934.63f, 4475.66f, 736.41f });
    }

    void SummonedCreatureDespawn(Creature* summon) override
    {
        _summons.Despawn(summon);
    }

    void UpdateAI(uint32 diff) override
    {
        _scheduler.Update(diff);
    }

private:
    void Rabbit()
    {
        Talk(SAY_AKAZAMZARAK_RABBIT);
        DoCastSelf(SPELL_RABBIT_OUT_OF_A_HAT);
        _scheduler.Schedule(6900ms, [this](TaskContext)
        {
            DoCastSelf(SPELL_SUMMON_RABBIT, true);
            Talk(SAY_AKAZAMZARAK_RABBIT_OUT);
        });
        _scheduler.Schedule(10800ms, [this](TaskContext) { DoCastSelf(SPELL_AKAZAMZARAKS_HAT, true); });
    }

    void Sleeve()
    {
        Talk(SAY_AKAZAMZARAK_SLEEVE);
        DoCastSelf(SPELL_NOTHING_UP_MY_SLEEVE);
        _scheduler.Schedule(4800ms, [this](TaskContext) { Talk(SAY_AKAZAMZARAK_SLEEVE_DONE); });
    }

    void Card()
    {
        Talk(SAY_AKAZAMZARAK_VOLUNTEER);
        WithVolunteer([](Creature* citizen)
        {
            citizen->HandleEmoteCommand(EMOTE_ONESHOT_WAVE);
            citizen->SetWalk(true);
            citizen->GetMotionMaster()->MovePoint(0, CardVolunteerPlace, false);
        });
        _scheduler.Schedule(6200ms, [this](TaskContext) { Talk(SAY_AKAZAMZARAK_PICK_A_CARD); });
        _scheduler.Schedule(12200ms, [this](TaskContext)
        {
            WithVolunteer([](Creature* citizen)
            {
                citizen->SetFacingTo(citizen->GetHomePosition().GetOrientation() - float(M_PI));
                citizen->AI()->Talk(SAY_VOLUNTEER_CARD);
            });
        });
        _scheduler.Schedule(15900ms, [this](TaskContext) { Talk(SAY_AKAZAMZARAK_NOT_THAT_CARD); });
        _scheduler.Schedule(17100ms, [this](TaskContext)
        {
            WithVolunteer([](Creature* citizen)
            {
                citizen->GetMotionMaster()->MovePoint(0, citizen->GetHomePosition(), false, citizen->GetHomePosition().GetOrientation());
            });
        });
    }

    template<typename Action>
    void WithVolunteer(Action action) const
    {
        std::vector<Creature*> citizens;
        me->GetCreatureListWithOptionsInGrid(citizens, 30.0f, { .CreatureId = NPC_CITIZEN_VOLUNTEER, .IgnorePrivateObjects = true });
        if (!citizens.empty())
            action(citizens.front());
    }

    TaskScheduler _scheduler;
    SummonList _summons;
    uint32 _trick = 0;
};

// 103116, 103118, 103119, 103120 - Dalaran Citizen
struct npc_akazamzarak_spectator : public ScriptedAI
{
    using ScriptedAI::ScriptedAI;

    static constexpr std::array<Emote, 6> Emotes = { EMOTE_ONESHOT_CHEER, EMOTE_ONESHOT_EXCLAMATION, EMOTE_ONESHOT_LAUGH, EMOTE_ONESHOT_APPLAUD, EMOTE_ONESHOT_POINT, EMOTE_ONESHOT_YES };

    void Reset() override
    {
        _scheduler.CancelAll();
        _scheduler.Schedule(1s, 10s, [this](TaskContext context)
        {
            if (!me->isMoving())
                me->HandleEmoteCommand(Emotes[urand(0, uint32(Emotes.size()) - 1)]);
            context.Repeat(5s, 15s);
        });
    }

    void UpdateAI(uint32 diff) override
    {
        _scheduler.Update(diff);
    }

private:
    TaskScheduler _scheduler;
};

// 102700 - Meryl Felstorm before the mages. Who lost the connection or left while becoming a Conjuror is made one again
struct npc_meryl_tirisgarde : public ScriptedAI
{
    using ScriptedAI::ScriptedAI;

    void UpdateAI(uint32 diff) override
    {
        _timer += diff;
        if (_timer < 2000)
            return;
        _timer = 0;

        std::list<Player*> players;
        me->GetPlayerListInGrid(players, 40.0f);
        for (Player* player : players)
        {
            if (player->GetQuestStatus(QUEST_THE_TIRISGARDE_REBORN) != QUEST_STATUS_INCOMPLETE || FindRunningScene(player))
                continue;
            StartScene<TitleSceneAI>(player, NPC_MERYL_FELSTORM, MerylBeforeTheMages, QUEST_THE_TIRISGARDE_REBORN);
            PhasingHandler::OnConditionChange(player);
        }
    }

private:
    uint32 _timer = 0;
};

// 103380 - Enchanted Tome: flies about at its own height
struct npc_enchanted_tome_flying : public ScriptedAI
{
    using ScriptedAI::ScriptedAI;

    void JustAppeared() override
    {
        me->SetCanFly(true);
        me->SetDisableGravity(true);
        _scheduler.Schedule(1s, 3s, [this](TaskContext context)
        {
            if (!me->isMoving())
            {
                Position to = me->GetHomePosition();
                float const angle = frand(0.0f, 2.0f * float(M_PI));
                float const distance = frand(1.0f, 8.0f);
                to.m_positionX += distance * std::cos(angle);
                to.m_positionY += distance * std::sin(angle);
                me->SetWalk(true);
                me->GetMotionMaster()->MovePoint(0, to, false);
            }
            context.Repeat(1s, 3s);
        });
    }

    void UpdateAI(uint32 diff) override
    {
        _scheduler.Update(diff);
    }

private:
    TaskScheduler _scheduler;
};

// 245006 - Forge of the Guardian
// Unlocked Potential has the first trait bought, and the mage's weapon has no artifact power when it is won: as at the other halls' forges,
// the forge gives the first trait's cost to a weapon nothing has been bought for
struct go_forge_of_the_guardian : public GameObjectAI
{
    using GameObjectAI::GameObjectAI;

    bool OnGossipHello(Player* player) override
    {
        if (player->GetQuestStatus(QUEST_UNLOCKED_POTENTIAL) != QUEST_STATUS_INCOMPLETE)
            return false;

        Aura const* artifactAura = player->GetAura(ARTIFACTS_ALL_WEAPONS_GENERAL_WEAPON_EQUIPPED_PASSIVE);
        Item* artifact = artifactAura ? player->GetItemByGuid(artifactAura->GetCastItemGUID()) : nullptr;
        if (!artifact || artifact->GetTotalPurchasedArtifactPowers())
            return false;

        if (GtArtifactLevelXPEntry const* firstTrait = sArtifactLevelXPGameTable.GetRow(1))
        {
            uint64 const cost = uint64(firstTrait->XP);
            uint64 const artifactPower = artifact->GetUInt64Value(ITEM_FIELD_ARTIFACT_XP);
            if (artifactPower < cost)
                artifact->GiveArtifactXp(cost - artifactPower, nullptr, 0);
        }

        // The forge's window opens as it would
        return false;
    }
};

// 244510 - Portal to Dalaran at the entrance of the hall
struct go_portal_to_dalaran_mage_hall : public GameObjectAI
{
    using GameObjectAI::GameObjectAI;

    bool OnGossipHello(Player* player) override
    {
        if (player->GetQuestStatus(QUEST_THE_GREAT_AKAZAMZARAK) == QUEST_STATUS_INCOMPLETE)
            player->KilledMonsterCredit(CREDIT_PORTAL_TO_DALARAN);
        return false;
    }
};
}

void AddSC_hall_of_the_guardian_opening()
{
    using namespace HallOfTheGuardian;

    new condition_mage_scene_over();
    new quest_mage_hall_opening();
    RegisterCreatureAI(npc_akazamzarak_show);
    RegisterCreatureAI(npc_akazamzarak_spectator);
    RegisterCreatureAI(npc_meryl_tirisgarde);
    RegisterCreatureAI(npc_enchanted_tome_flying);
    RegisterGameObjectAI(go_forge_of_the_guardian);
    RegisterGameObjectAI(go_portal_to_dalaran_mage_hall);
}
