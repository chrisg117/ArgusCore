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
 * The two flights of the Beast Mastery hunter's Never Hunt Alone (42185): the Aerial Command Unit, from the gate of Ulduar to the
 * Temple of Storms, and Huey, from the temple to Krasus' Landing; and the Image of Mimiron at the gate.
 *
 * The data names the click spells, the vehicles, their riders and the teleports. 212077's place over Dalaran and 211653's in the
 * temple are LegionCore's (github.com/dufernst/LegionCore-7.3.5, GPL 2.0: its world database of 2020-04-25). The ways between are
 * estimated from a Wowhead recording of the quest (youtube.com/watch?v=7zRh7JGlwag, 24:56-25:45 and 32:56-33:34).
 */

#include "titanstrike.h"
#include "InstanceScript.h"
#include "Map.h"
#include "MotionMaster.h"
#include "MoveSplineInit.h"
#include "ObjectAccessor.h"
#include "QuestDef.h"
#include "ScriptMgr.h"
#include "ScriptedCreature.h"
#include "SpellMgr.h"
#include "SpellScript.h"
#include "TaskScheduler.h"
#include "TemporarySummon.h"
#include "Vehicle.h"

namespace Titanstrike::Flights
{
enum Misc
{
    OBJECTIVE_AT_THE_GATE               = 283877, // hidden
    ZONE_THE_STORM_PEAKS                = 67,

    NPC_GRIF_IN_THE_UNIT                = 106679,
    NPC_GRIF_ON_HUEY                    = 106864,
    NPC_HUEY_RIDDEN                     = 106866,

    SPELL_FLY_TO_TEMPLE_OF_STORMS       = 211623, // the click on the unit: summons the ridden one
    SPELL_TEMPLE_OF_STORMS_TELEPORT     = 211653,
    SPELL_FLY_TO_DALARAN                = 212060, // the click on Huey
    SPELL_DALARAN_TELEPORT              = 212077,
    SPELL_KILL_CREDIT_AT_THE_GATE       = 211635,

    CONVERSATION_HOP_IN                 = 2130,
    CONVERSATION_IN_THE_UNIT            = 2134,

    SEAT_GRIF                           = 0,
    SEAT_RIDER                          = 1,

    POINT_OUT                           = 1,
    POINT_LANDED                        = 2,
};

// Out through the gate (its opening is at x 9125, from the floor at 1216 to 1289), then up and west over the Storm Peaks, past the
// temple and round into its west side, which is the open one. The line clears the map's height data everywhere
std::vector<Position> const ToTheTemple =
{
    { 9300.0f, -1124.0f, 1250.0f }, { 9200.0f, -1124.0f, 1252.0f }, { 9080.0f, -1124.0f, 1256.0f }, { 8900.0f, -1080.0f, 1340.0f },
    { 8600.0f, -1010.0f, 1500.0f }, { 8200.0f, -930.0f, 1690.0f }, { 7850.0f, -860.0f, 1850.0f }, { 7600.0f, -810.0f, 1930.0f },
    { 7400.0f, -790.0f, 1950.0f }, { 7270.0f, -710.0f, 1945.0f }, { 7235.0f, -610.0f, 1930.0f }, { 7290.0f, -560.0f, 1916.0f },
    { 7383.0f, -548.0f, 1901.0f }
};
constexpr float UNIT_SPEED = 52.0f; // 48 seconds, as in the recording
Position const AtTheUnit = { 9328.0f, -1124.0f, 1245.15f, float(M_PI) };

// Huey's two ways home follow the recording's minimap from frame to frame (32:56-33:13 and 33:20-33:34); the heights are estimated
std::vector<Position> const OutOfTheTemple =
{
    { 7407.0f, -539.0f, 1904.0f }, { 7380.0f, -519.0f, 1911.0f }, { 7346.0f, -505.0f, 1920.0f }, { 7296.0f, -485.0f, 1930.0f }
};
// Beside Huey's place in the temple
Position const InTheTemple = { 7431.0f, -556.0f, 1896.9f, 0.0f };
Position const OverDalaran = { -797.17f, 4182.18f, 757.72f, 2.06891f };
std::vector<Position> const ToKrasusLanding =
{
    { -807.0f, 4196.0f, 761.0f }, { -817.0f, 4223.0f, 761.0f }, { -821.0f, 4243.0f, 758.0f }, { -817.0f, 4260.0f, 753.0f },
    { -811.0f, 4280.0f, 746.6f }
};
Position const KrasusLanding = { -811.0f, 4280.0f, 746.4f, 1.6f };
constexpr float HUEY_SPEED = 10.0f;

// A vehicle that a click spell summons: the hunter in the second seat, Grif in the first
struct HunterRideAI : public ScriptedAI
{
    HunterRideAI(Creature* creature, uint32 grifEntry, uint32 clickSpell) : ScriptedAI(creature), _grifEntry(grifEntry), _clickSpell(clickSpell) { }

    void InitializeAI() override
    {
        me->SetReactState(REACT_PASSIVE);
        me->SetDisableGravity(true);
    }

    void IsSummonedBy(WorldObject* summoner) override
    {
        Player* player = summoner->ToPlayer();
        if (!player)
        {
            me->DespawnOrUnsummon();
            return;
        }

        _rider = player->GetGUID();
        _scheduler.Schedule(200ms, [this](TaskContext)
        {
            Player* rider = GetRider();
            if (rider && rider->IsAlive() && me->GetVehicleKit())
            {
                CastSpellExtraArgs args(TRIGGERED_FULL_MASK);
                args.AddSpellMod(SPELLVALUE_BASE_POINT0, SEAT_RIDER + 1);
                rider->CastSpell(me, VEHICLE_SPELL_RIDE_HARDCODED, args);
            }
            else
                Leave();
        });
        // The click spell's trigger is to summon Grif, but its range is the caster's own spot, where nothing of the clicked entry
        // stands: the vehicle brings him
        _scheduler.Schedule(400ms, [this](TaskContext)
        {
            if (TempSummon* grif = me->SummonCreature(_grifEntry, me->GetPosition(), TEMPSUMMON_MANUAL_DESPAWN))
            {
                _grif = grif->GetGUID();
                grif->SetReactState(REACT_PASSIVE);
                grif->EnterVehicle(me, SEAT_GRIF);
            }
        });
    }

    void PassengerBoarded(Unit* passenger, int8 /*seatId*/, bool apply) override
    {
        if (passenger->GetGUID() != _rider)
            return;

        if (apply)
        {
            _scheduler.Schedule(1s, [this](TaskContext)
            {
                if (Player* rider = GetRider())
                    Boarded(rider);
            });
            return;
        }

        // the seat gives back the gravity it found, which was off if the hunter waited for Huey in the air
        passenger->SetDisableGravity(false);

        // the teleport takes the hunter off; anything else broke the ride
        if (_done)
            return;
        _scheduler.CancelAll();
        if (Player* rider = passenger->ToPlayer())
            if (rider->IsAlive() && !rider->IsBeingTeleported())
                Broken(rider);
        Leave();
    }

    void MovementInform(uint32 type, uint32 id) override
    {
        if (type != EFFECT_MOTION_TYPE || _done)
            return;

        _done = true;
        Arrived(GetRider(), id);
    }

    void UpdateAI(uint32 diff) override
    {
        _scheduler.Update(diff);
    }

protected:
    virtual void Boarded(Player* rider) = 0;
    virtual void Arrived(Player* rider, uint32 point) = 0;
    virtual void Broken(Player* rider) = 0;

    Player* GetRider() const { return ObjectAccessor::GetPlayer(*me, _rider); }

    void Fly(std::vector<Position> const& way, float speed, uint32 point)
    {
        me->GetMotionMaster()->LaunchMoveSpline([this, &way, speed](Movement::MoveSplineInit& init)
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

    void Leave()
    {
        if (Creature* grif = ObjectAccessor::GetCreature(*me, _grif))
            grif->DespawnOrUnsummon();
        if (Player* rider = GetRider())
            rider->RemoveAurasDueToSpell(_clickSpell);
        me->DespawnOrUnsummon();
    }

    TaskScheduler _scheduler;

private:
    uint32 _grifEntry;
    uint32 _clickSpell;
    ObjectGuid _rider;
    ObjectGuid _grif;
    bool _done = false;
};

// 106677 - Aerial Command Unit
struct npc_aerial_command_unit_ridden : public HunterRideAI
{
    npc_aerial_command_unit_ridden(Creature* creature) : HunterRideAI(creature, NPC_GRIF_IN_THE_UNIT, SPELL_FLY_TO_TEMPLE_OF_STORMS) { }

protected:
    void Boarded(Player* rider) override
    {
        StartConversationFor(rider, CONVERSATION_IN_THE_UNIT);
        Fly(ToTheTemple, UNIT_SPEED, POINT_OUT);
    }

    void Arrived(Player* rider, uint32 /*point*/) override
    {
        if (rider && rider->IsAlive())
            rider->CastSpell(rider, SPELL_TEMPLE_OF_STORMS_TELEPORT, true);
        Leave();
    }

    void Broken(Player* rider) override
    {
        rider->NearTeleportTo(AtTheUnit);
    }
};

// 106866 - Huey, out of the temple, and then down to Krasus' Landing
struct npc_huey_never_hunt_alone : public HunterRideAI
{
    npc_huey_never_hunt_alone(Creature* creature) : HunterRideAI(creature, NPC_GRIF_ON_HUEY, SPELL_FLY_TO_DALARAN) { }

protected:
    void Boarded(Player* rider) override
    {
        if (me->GetMapId() == MAP_BROKEN_ISLES)
        {
            Fly(ToKrasusLanding, HUEY_SPEED, POINT_LANDED);
            return;
        }

        if (InstanceScript* instance = rider->GetInstanceScript())
            instance->SetData(DATA_FLYING_HOME, 1);
        Fly(OutOfTheTemple, HUEY_SPEED, POINT_OUT);
    }

    void Arrived(Player* rider, uint32 point) override
    {
        if (point == POINT_LANDED)
        {
            if (Vehicle* vehicle = me->GetVehicleKit())
                vehicle->RemoveAllPassengers();
            _scheduler.Schedule(3s, [this](TaskContext) { Leave(); });
            return;
        }

        if (rider && rider->IsAlive())
        {
            rider->CastSpell(rider, SPELL_DALARAN_TELEPORT, true);
            AwaitDalaran(rider, 600);
        }
        Leave();
    }

    void Broken(Player* rider) override
    {
        if (me->GetMapId() == MAP_BROKEN_ISLES)
        {
            rider->NearTeleportTo(KrasusLanding);
            return;
        }

        rider->NearTeleportTo(InTheTemple);
        // The Huey that waited there went as the flight began
        if (InstanceScript* instance = me->GetInstanceScript())
            instance->SetData(DATA_FLIGHT_BROKEN, 1);
    }

private:
    // Huey is under the hunter again as soon as Dalaran is there. Until then the hunter hangs in the air: a client that falls
    // meanwhile boards with the depth of its fall, and the server keeps the rider that far below Huey
    static void AwaitDalaran(Player* player, uint32 triesLeft)
    {
        player->m_Events.AddEventAtOffset([player, triesLeft]()
        {
            if (player->IsInWorld() && !player->IsBeingTeleported() && player->GetMapId() == MAP_BROKEN_ISLES)
            {
                player->SetDisableGravity(true);
                player->m_Events.AddEventAtOffset([player]()
                {
                    if (player->IsInWorld() && !player->IsBeingTeleported() && player->GetMapId() == MAP_BROKEN_ISLES)
                        player->SummonCreature(NPC_HUEY_RIDDEN, OverDalaran, TEMPSUMMON_MANUAL_DESPAWN);
                }, 500ms);
            }
            else if (triesLeft)
                AwaitDalaran(player, triesLeft - 1);
        }, 100ms);
    }
};

// 106557 - Image of Mimiron, at the gate of Ulduar
struct npc_image_of_mimiron_at_ulduar : public ScriptedAI
{
    using ScriptedAI::ScriptedAI;

    void MoveInLineOfSight(Unit* who) override
    {
        Player* player = who->ToPlayer();
        if (!player || !me->IsWithinDist(player, 15.0f) || player->GetQuestStatus(QUEST_NEVER_HUNT_ALONE) != QUEST_STATUS_INCOMPLETE
            || player->IsQuestObjectiveComplete(QUEST_NEVER_HUNT_ALONE, OBJECTIVE_AT_THE_GATE))
            return;

        player->CastSpell(player, SPELL_KILL_CREDIT_AT_THE_GATE, true);
        StartConversation(CONVERSATION_HOP_IN, player, {}, player->GetGUID());
    }

    void UpdateAI(uint32 /*diff*/) override { }
};

// 211653 - Fly to Temple of Storms: into dungeon 1252, the temple of the hunter's scenario. The core does not take a player into a
// dungeon of the dungeon finder; the place is the spell's `spell_target_position`. The map is a copy of the Storm Peaks' own, so the
// hunter comes in without a loading screen
class spell_hunter_fly_to_temple_of_storms : public SpellScript
{
    void HandleTeleport(SpellEffIndex effIndex)
    {
        Player* player = GetHitPlayer();
        if (!player)
            return;
        if (SpellTargetPosition const* destination = sSpellMgr->GetSpellTargetPosition(GetSpellInfo()->Id, effIndex))
            player->TeleportTo(*destination, player->GetMapId() == MAP_NORTHREND ? TELE_TO_SEAMLESS : TELE_TO_NONE);
    }

    void Register() override
    {
        OnEffectHitTarget += SpellEffectFn(spell_hunter_fly_to_temple_of_storms::HandleTeleport, EFFECT_0, SPELL_EFFECT_TELEPORT_TO_LFG_DUNGEON);
    }
};

// A logout ends a flight in mid-air: at the login the hunter is set down where the flight began, or at its end over Dalaran. The
// click spell's aura cannot tell who was flying, the core takes it off earlier in the login
class player_hunter_titanstrike_flights : public PlayerScript
{
public:
    player_hunter_titanstrike_flights() : PlayerScript("player_hunter_titanstrike_flights") { }

    void OnLogin(Player* player, bool /*firstLogin*/) override
    {
        if (player->GetMapId() == MAP_NORTHREND)
        {
            // The hunter may have come to the Storm Peaks on wings of their own
            if (player->GetZoneId() == ZONE_THE_STORM_PEAKS && player->GetQuestStatus(QUEST_NEVER_HUNT_ALONE) == QUEST_STATUS_INCOMPLETE
                && !player->IsMounted() && !player->IsInFlight() && IsInTheAir(player))
                SetDown(player, AtTheUnit);
        }
        else if (player->GetMapId() == MAP_TEMPLE_OF_STORMS)
        {
            if (player->GetQuestStatus(QUEST_NEVER_HUNT_ALONE) == QUEST_STATUS_COMPLETE && IsInTheAir(player))
                SetDown(player, InTheTemple);
        }
        else if (player->GetMapId() == MAP_BROKEN_ISLES && player->GetQuestStatus(QUEST_NEVER_HUNT_ALONE) == QUEST_STATUS_COMPLETE)
        {
            player->RemoveAurasDueToSpell(SPELL_FLY_TO_DALARAN);
            if (player->GetExactDist2d(KrasusLanding) < 130.0f && IsInTheAir(player))
                SetDown(player, KrasusLanding);
        }
    }

private:
    static bool IsInTheAir(Player* player)
    {
        float const floor = player->GetMap()->GetHeight(player->GetPhaseShift(), player->GetPositionX(), player->GetPositionY(), player->GetPositionZ());
        return player->IsAlive() && player->GetPositionZ() - floor > 5.0f;
    }

    static void SetDown(Player* player, Position const& position)
    {
        player->m_Events.AddEventAtOffset([player, &position] { player->NearTeleportTo(position); }, 500ms);
    }
};
}

void AddSC_titanstrike_flights()
{
    using namespace Titanstrike::Flights;
    RegisterCreatureAI(npc_aerial_command_unit_ridden);
    RegisterCreatureAI(npc_huey_never_hunt_alone);
    RegisterCreatureAI(npc_image_of_mimiron_at_ulduar);
    RegisterSpellScript(spell_hunter_fly_to_temple_of_storms);
    new player_hunter_titanstrike_flights();
}
