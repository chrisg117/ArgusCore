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
#include "CellImpl.h"
#include "CombatManager.h"
#include "Creature.h"
#include "DB2Stores.h"
#include "GameObject.h"
#include "GridNotifiersImpl.h"
#include "InstanceScript.h"
#include "MotionMaster.h"
#include "MoveSplineInit.h"
#include "MovementDefines.h"
#include "ObjectAccessor.h"
#include "PathGenerator.h"
#include "Player.h"
#include "Random.h"
#include "ScriptedCreature.h"
#include "ThreatManager.h"
#include "broken_shore.h"
#include <algorithm>
#include <array>
#include <cmath>
#include <span>
#include <vector>

// How far away a fighter looks for a Spire of Woe that still stands
static constexpr float SpireSearchDistance = 300.0f;

// Where the leaders charge to, from a retail sniff (12.1.7.71586): before the middle spire
static constexpr Position ChargePosition = { 543.0f, 2108.0f, 3.7f };

// Each fighter has a direction of its own, which sets where it stands at a spire and from which side it comes
// at a demon. Without one they all take the same line to the same spot and end up standing in each other.
// Fighters that appear one after another get directions this far apart (the golden angle), which keeps any
// number of them spread out.
static constexpr float FighterDirectionStep = 2.3999632f;

// Where a fighter waits at a spire: on an arc this wide around it, on the side that players land on, and at
// a distance of its own between these two, which is outside the circle of its Anchoring Crystals
static constexpr float SpireStandArc = 5.0f * float(M_PI) / 6.0f;
static constexpr float SpireStandDistanceMin = 19.0f;
static constexpr float SpireStandDistanceMax = 27.0f;

// How near to its place at a spire a fighter has to be to stay put
static constexpr float SpireStandTolerance = 2.0f;

// The part of the circle around a demon that fighters in melee spread over: all of it but the quarter in
// front of the demon, where whoever it is fighting stands
static constexpr float MeleeArc = 3.0f * float(M_PI) / 2.0f;

// How far off its own side of a demon a fighter may stand before it moves there
static constexpr float FightAngleTolerance = float(M_PI) / 6.0f;

// How far around a spire a fighter looks for demons to fight
static constexpr float SpireFightDistance = 45.0f;

// How far from that place a fighter stands at least; each has a distance of its own from there on
static constexpr float RallyStandDistanceMin = 2.0f;

// A fighter takes a place on the way to where the forces gather for as long as it is at least this much
// farther from where they gather than that place is. It stands this far to its own side of the way.
static constexpr float RallyWayAhead = 5.0f;
static constexpr float RallyWayDistance = 2.5f;

// How near to where the forces gather before the gate of the Black City a fighter has to be, when they are
// sent into the city, to go through the gateway first, and how near to its place in the gateway it has to
// come
static constexpr float GateForcesDistance = 40.0f;
static constexpr float GatewayTolerance = 4.0f;

// On the way over one of Jaina's bridges of ice a fighter keeps this near to the middle of the deck. It has
// to come this near to its place at the foot of the bridge to go onto it, and takes the bridge at all only
// when it is this near to that place: one that the instance script has put beyond the bridge does not go
// back for it.
static constexpr float BridgeWayDistance = 1.0f;
static constexpr float BridgeWayTolerance = 2.0f;
static constexpr float BridgeJoinDistance = 70.0f;

// How near to where Varian fights those stay put who are there when the others come
static constexpr float CampDistance = 25.0f;

// How near to its post there a fighter counts as back at it, and the way to the demons' portal from there
static constexpr float PostTolerance = 0.5f;
static constexpr float CampFacing = 5.737f;

// How often a fighter that is not fighting looks for what to do next
static constexpr uint32 FighterThinkInterval = 1 * IN_MILLISECONDS;

// How far from its target a caster stands, and the arc in front of the target that casters spread over. What
// they fight faces whoever it is fighting, so that puts them in a line behind that fighter.
static constexpr float CasterDistance = 25.0f;
static constexpr float CasterArc = 2.0f * float(M_PI) / 3.0f;

// The chance that a leader yells when a fight starts, and the least time between two such yells
static constexpr int32 LeaderYellChance = 35;
static constexpr uint32 LeaderYellCooldown = 30 * IN_MILLISECONDS;

// What a fighter attacks with from afar, for those that do. Jaina does so with nothing but her abilities.
struct BrokenShoreRangedFighter
{
    uint32 Entry;
    uint32 Spell;
};

static constexpr BrokenShoreRangedFighter RangedFighters[] =
{
    { NPC_LADY_JAINA_PROUDMOORE,         0                    },
    { NPC_KIRIN_TOR_BATTLE_MAGE_1,       SPELL_FROSTFIRE_BOLT },
    { NPC_KIRIN_TOR_BATTLE_MAGE_2,       SPELL_FROSTFIRE_BOLT },
    { NPC_KIRIN_TOR_BATTLE_MAGE_3,       SPELL_FROSTFIRE_BOLT },
    { NPC_KIRIN_TOR_BATTLE_MAGE_4,       SPELL_FROSTFIRE_BOLT },
    { NPC_GILNEAN_DRUID,                 SPELL_WRATH          },
    { NPC_IRONFORGE_CANNONEER,           SPELL_SHOOT          },
    { NPC_GNOMEREGAN_TINKERER,           SPELL_ZAPMASTER_9000 },
    { NPC_GNOMEREGAN_TINKERER_2,         SPELL_ZAPMASTER_9000 },
    { NPC_GNOMEREGAN_TINKERER_3,         SPELL_ZAPMASTER_9000 },
    { NPC_GNOMEREGAN_TINKERER_4,         SPELL_ZAPMASTER_9000 },
    { NPC_STORMWIND_PRIEST,              SPELL_HOLY_SMITE     },
    { NPC_THRALL,                        SPELL_LIGHTNING_BOLT },
    { NPC_LADY_SYLVANAS_WINDRUNNER,      SPELL_DARK_SHOT      },
    { NPC_EARTHEN_RING_SHAMAN_1,         SPELL_LIGHTNING_BOLT },
    { NPC_EARTHEN_RING_SHAMAN_2,         SPELL_LIGHTNING_BOLT },
    { NPC_BILGEWATER_BLASTMASTER,        SPELL_SHOOT          }
};

// The abilities of the fighters, how long after the start of a fight they first cast each and how often from
// then on. Who casts what and how often is from a retail sniff (12.1.7.71586) of one run.
enum BrokenShoreAbilityTarget
{
    ABILITY_TARGET_VICTIM,
    ABILITY_TARGET_SELF,
    ABILITY_TARGET_WOUNDED // whoever on their side misses the most health
};

struct BrokenShoreFighterAbility
{
    uint32 Entry;
    uint32 Spell;
    BrokenShoreAbilityTarget Target;
    Milliseconds PeriodMin;
    Milliseconds PeriodMax;
};

static constexpr BrokenShoreFighterAbility FighterAbilities[] =
{
    { NPC_LADY_JAINA_PROUDMOORE,         SPELL_GLACIAL_SPIKE,    ABILITY_TARGET_VICTIM,   3s,  11s },
    { NPC_GENN_GREYMANE,                 SPELL_FOR_THE_ALLIANCE, ABILITY_TARGET_SELF,    90s,  91s },
    { NPC_GENN_GREYMANE,                 SPELL_SWIPE,            ABILITY_TARGET_VICTIM,  10s,  42s },
    { NPC_KING_VARIAN_WRYNN,             SPELL_WHIRLWIND,        ABILITY_TARGET_SELF,     8s,  33s },
    { NPC_GELBIN_MEKKATORQUE,            SPELL_THUNDERCLAP,      ABILITY_TARGET_SELF,    11s,  40s },
    { NPC_KIRIN_TOR_BATTLE_MAGE_1,       SPELL_ARCANE_MISSILES,  ABILITY_TARGET_VICTIM,  11s,  40s },
    { NPC_KIRIN_TOR_BATTLE_MAGE_2,       SPELL_ARCANE_MISSILES,  ABILITY_TARGET_VICTIM,  11s,  40s },
    { NPC_KIRIN_TOR_BATTLE_MAGE_3,       SPELL_ARCANE_MISSILES,  ABILITY_TARGET_VICTIM,  11s,  40s },
    { NPC_KIRIN_TOR_BATTLE_MAGE_4,       SPELL_ARCANE_MISSILES,  ABILITY_TARGET_VICTIM,  11s,  40s },
    { NPC_GILNEAN_DRUID,                 SPELL_REJUVENATION,     ABILITY_TARGET_WOUNDED, 20s,  40s },
    { NPC_GILNEAN_ROYAL_GUARD,           SPELL_LEAPING_RUSH,     ABILITY_TARGET_VICTIM,  10s,  40s },
    { NPC_GILNEAN_ROYAL_GUARD,           SPELL_SWIPE,            ABILITY_TARGET_VICTIM,  10s,  40s },
    { NPC_GILNEAN_ROYAL_GUARD_2,         SPELL_LEAPING_RUSH,     ABILITY_TARGET_VICTIM,  10s,  40s },
    { NPC_GILNEAN_ROYAL_GUARD_2,         SPELL_SWIPE,            ABILITY_TARGET_VICTIM,  10s,  40s },
    { NPC_GILNEAN_ROYAL_GUARD_WORGEN_1,  SPELL_LEAPING_RUSH,     ABILITY_TARGET_VICTIM,  10s,  40s },
    { NPC_GILNEAN_ROYAL_GUARD_WORGEN_1,  SPELL_SWIPE,            ABILITY_TARGET_VICTIM,  10s,  40s },
    { NPC_GILNEAN_ROYAL_GUARD_WORGEN_2,  SPELL_LEAPING_RUSH,     ABILITY_TARGET_VICTIM,  10s,  40s },
    { NPC_GILNEAN_ROYAL_GUARD_WORGEN_2,  SPELL_SWIPE,            ABILITY_TARGET_VICTIM,  10s,  40s },
    { NPC_STORMWIND_PRIEST,              SPELL_HEAL,             ABILITY_TARGET_WOUNDED, 20s,  40s },
    { NPC_VINDICATOR,                    SPELL_CRUSADER_STRIKE,  ABILITY_TARGET_VICTIM,   4s,   5s },
    { NPC_ARGENT_DAWNBRINGER_1,          SPELL_CRUSADER_STRIKE,  ABILITY_TARGET_VICTIM,   4s,   5s },
    { NPC_ARGENT_DAWNBRINGER_2,          SPELL_CRUSADER_STRIKE,  ABILITY_TARGET_VICTIM,   4s,   5s },
    { NPC_STORMWIND_KNIGHT_1,            SPELL_SHIELD_BLOCK,     ABILITY_TARGET_SELF,    30s,  60s },
    { NPC_STORMWIND_KNIGHT_2,            SPELL_SHIELD_BLOCK,     ABILITY_TARGET_SELF,    30s,  60s },
    { NPC_STORMWIND_KNIGHT_3,            SPELL_SHIELD_BLOCK,     ABILITY_TARGET_SELF,    30s,  60s },
    { NPC_STORMWIND_KNIGHT_4,            SPELL_SHIELD_BLOCK,     ABILITY_TARGET_SELF,    30s,  60s },
    { NPC_THRALL,                        SPELL_COMMAND_LIGHTNING, ABILITY_TARGET_VICTIM, 32s,  53s },
    { NPC_THRALL,                        SPELL_COMMAND_EARTH,    ABILITY_TARGET_VICTIM,  42s,  57s },
    { NPC_VOLJIN,                        SPELL_CLEAVE,           ABILITY_TARGET_SELF,    11s,  40s },
    { NPC_BAINE_BLOODHOOF,               SPELL_THUNDERCLAP,      ABILITY_TARGET_SELF,    11s,  19s },
    { NPC_EARTHEN_RING_SHAMAN_1,         SPELL_LAVA_BURST,       ABILITY_TARGET_VICTIM,   9s,  20s },
    { NPC_EARTHEN_RING_SHAMAN_2,         SPELL_LAVA_BURST,       ABILITY_TARGET_VICTIM,   9s,  20s },
    { NPC_SILVERMOON_BLOOD_KNIGHT,       SPELL_CRUSADER_STRIKE,  ABILITY_TARGET_VICTIM,   4s,   5s }
};

// An ability that cannot be cast just then, because its target is too far or the fighter casts something else,
// is tried again after this long
static constexpr uint32 AbilityRetryTime = 500;

// How soon in a fight a fighter may cast its first abilities
static constexpr Milliseconds FirstAbilityMin = 2s;
static constexpr Milliseconds FirstAbilityMax = 8s;

// How far a healer looks for the wounded
static constexpr float HealDistance = 40.0f;

enum BrokenShoreFighterPoints
{
    POINT_SPIRE                         = 1,
    POINT_RALLY                         = 2,
    POINT_BRIDGE                        = 3
};

// Where a fighter is with the bridge of ice on its way to where the forces gather
enum BrokenShoreFighterBridge
{
    BRIDGE_AHEAD                        = 0,
    BRIDGE_ON_IT                        = 1,
    BRIDGE_BEHIND                       = 2
};

// 91949, 92122, 110631, 110632 - Gnomeregan Tinkerer
// 94209, 97503, 110633, 110634 - Stormwind Knight
// 110628 - Stormwind Priest
// 114469 - Vindicator
// 92586 - Ironforge Cannoneer
// 91353, 97496, 110629, 110630 - Kirin Tor Battle-Mage
// 93219, 97486, 101056, 101057 - Gilnean Royal Guard
// 110627 - Gilnean Druid
// 114466 - Darnassus Sentinel
// The Alliance's forces. While the instance script has them charge they go for a Spire of Woe and fight the
// demons around it and the Anchoring Crystals that hold it, and move on to the next when it has fallen. When the demons' commander has come they go for him. Where no spire stands they fight
// the demons around them, and gather where the instance script has them when there are none. Some fight from
// afar (RangedFighters), and most have abilities (FighterAbilities).
struct npc_broken_shore_alliance_soldier : public ScriptedAI
{
    npc_broken_shore_alliance_soldier(Creature* creature) : ScriptedAI(creature),
        _direction(Position::NormalizeOrientation(float(creature->GetGUID().GetCounter() % 1000) * FighterDirectionStep)),
        _standDistance(frand(SpireStandDistanceMin, SpireStandDistanceMax)), _thinkTimer(0), _rallyPoint(RALLY_POINT_NONE),
        _throughTheGateway(true), _bridge(BRIDGE_AHEAD), _bridgeRallyPoint(RALLY_POINT_NONE), _ranged(nullptr), _worgenForm(false)
    {
        for (BrokenShoreRangedFighter const& ranged : RangedFighters)
            if (ranged.Entry == creature->GetEntry())
                _ranged = &ranged;

        for (BrokenShoreFighterAbility const& ability : FighterAbilities)
            if (ability.Entry == creature->GetEntry())
                _abilities.push_back({ &ability, urand(FirstAbilityMin.count(), FirstAbilityMax.count()) });
    }

    // They go from stage to stage ahead of players or behind them, which takes the map around them to be awake
    void JustAppeared() override
    {
        ScriptedAI::JustAppeared();
        me->setActive(true);
    }

    void DoAction(int32 action) override
    {
        if (action == ACTION_WORGEN_FORM)
            _worgenForm = true;
    }

    // A fighter picks its own fights
    void MoveInLineOfSight(Unit* /*who*/) override { }

    // When a fight ends a fighter stays where it is and carries on from there
    void EnterEvadeMode(EvadeReason why) override
    {
        _EnterEvadeMode(why);
    }

    // A fighter comes at a demon from its own side, so that several of them surround it. One that fights from
    // afar keeps its distance.
    void AttackStart(Unit* who) override
    {
        if (_ranged)
        {
            if (who && me->Attack(who, false))
                me->GetMotionMaster()->MoveChase(who, ChaseRange(CasterDistance), ChaseAngle((GetDirectionFraction() - 0.5f) * CasterArc, FightAngleTolerance));
            return;
        }

        if (who && me->Attack(who, true))
            me->GetMotionMaster()->MoveChase(who, {}, ChaseAngle(float(M_PI) + (GetDirectionFraction() - 0.5f) * MeleeArc, FightAngleTolerance));
    }

    // On a way of several places a fighter goes on at once
    void MovementInform(uint32 type, uint32 id) override
    {
        if (type == POINT_MOTION_TYPE && (id == POINT_RALLY || id == POINT_BRIDGE))
            _thinkTimer = 0;
    }

    void UpdateAI(uint32 diff) override
    {
        for (Ability& ability : _abilities)
            ability.Timer -= std::min(ability.Timer, diff);

        // Jaina, while she makes a bridge of ice
        if (me->HasReactState(REACT_PASSIVE))
            return;

        // They stand ready where they are until the charge has them run or fight
        if (me->GetEmoteState() != EMOTE_ONESHOT_NONE && IsCharging() && (me->GetVictim() || (me->isMoving() && !HoldsTheCamp())))
            me->SetEmoteState(EMOTE_ONESHOT_NONE);

        if (UpdateVictim())
        {
            UpdateFight();
            return;
        }

        if (_thinkTimer > diff)
        {
            _thinkTimer -= diff;
            return;
        }

        _thinkTimer = FighterThinkInterval;

        Think();
    }

protected:
    // What a fighter does next that is not fighting
    virtual void Think()
    {
        KeepWorgenForm();

        if (!IsCharging())
            return;

        // Once the demons' commander is on the beach they all go for him
        if (Unit* commander = FindCommander())
        {
            TakeOn(commander);
            return;
        }

        if (GoThroughTheGateway() || GoOverTheBridge())
            return;

        if (FightInTheCity())
            return;

        GameObject* spire = FindNextSpire();
        if (Unit* demon = FindNearestDemon(spire))
            TakeOn(demon);
        else if (spire)
        {
            Position place = GetPlaceAtSpire(spire);
            if (me->GetExactDist2d(place) > SpireStandTolerance && me->GetMotionMaster()->GetCurrentMovementGeneratorType() != POINT_MOTION_TYPE)
                me->GetMotionMaster()->MovePoint(POINT_SPIRE, place, true, place.GetAbsoluteAngle(spire));
        }
        else if (HoldsTheCamp())
            ReturnToPost();
        else if (BrokenShoreRallyPoint const* rally = GetRallyPoint())
        {
            Position place = GetNextPlaceTo(*rally);
            if (me->GetExactDist2d(place) > SpireStandTolerance && me->GetMotionMaster()->GetCurrentMovementGeneratorType() != POINT_MOTION_TYPE)
            {
                // Those who join Varian look the way his forces do, at the demons' portal
                Optional<float> facing;
                if (rally == &AllianceRallyPoints[RALLY_POINT_VARIAN] && place.GetExactDist2d(rally->X, rally->Y) <= CampDistance)
                    facing = CampFacing;

                me->SetWalk(false);
                me->GetMotionMaster()->MovePoint(POINT_RALLY, place, true, facing);
            }
        }
    }

    // In a fight the core does the hitting; this is for what else a fighter does
    void UpdateFight()
    {
        if (me->HasUnitState(UNIT_STATE_CASTING))
            return;

        for (Ability& ability : _abilities)
        {
            if (ability.Timer)
                continue;

            bool cast = CastAbility(*ability.Info);
            ability.Timer = cast ? urand(ability.Info->PeriodMin.count(), ability.Info->PeriodMax.count()) : AbilityRetryTime;
            if (cast)
                return;
        }

        if (_ranged && _ranged->Spell)
            DoSpellAttackIfReady(_ranged->Spell);
    }

    // Starts the fight with the demon the fighter has picked
    virtual void TakeOn(Unit* demon)
    {
        AttackStart(demon);
    }

    // The fighter's own direction as a part of a whole turn, from 0 to 1
    float GetDirectionFraction() const
    {
        return _direction / float(2 * M_PI);
    }

    virtual bool IsCharging() const
    {
        InstanceScript const* instance = me->GetInstanceScript();
        return instance && instance->GetData(DATA_ALLIANCE_FORCES_CHARGING);
    }

private:
    struct Ability
    {
        BrokenShoreFighterAbility const* Info;
        uint32 Timer;
    };

    bool CastAbility(BrokenShoreFighterAbility const& ability)
    {
        Unit* target = me;
        if (ability.Target == ABILITY_TARGET_VICTIM)
            target = me->GetVictim();
        else if (ability.Target == ABILITY_TARGET_WOUNDED)
            target = DoSelectLowestHpFriendly(HealDistance);

        return target && DoCast(target, ability.Spell) == SPELL_CAST_OK;
    }

    // Genn Greymane and the Gilnean Royal Guards take their worgen form before the charge and keep it: it is
    // taken up again when the end of a fight has cost them it
    void KeepWorgenForm()
    {
        uint32 spell = 0;
        switch (me->GetEntry())
        {
            case NPC_GENN_GREYMANE:
                spell = SPELL_WORGEN_TRANSFORM_GENN;
                break;
            case NPC_GILNEAN_ROYAL_GUARD_2:
                spell = SPELL_WORGEN_TRANSFORM_GUARD_1;
                break;
            case NPC_GILNEAN_ROYAL_GUARD:
                spell = SPELL_WORGEN_TRANSFORM_GUARD_2;
                break;
            default:
                return;
        }

        InstanceScript const* instance = me->GetInstanceScript();
        if ((_worgenForm || (instance && instance->GetData(DATA_WORGEN_FORM))) && !me->HasAura(spell))
            DoCastSelf(spell);
    }

    // Whether the fighter is one of those who hold out with Varian before the demons' portal, and still does
    bool HoldsTheCamp() const
    {
        InstanceScript const* instance = me->GetInstanceScript();
        if (!instance || instance->GetData(DATA_ALLIANCE_RALLY_POINT) != RALLY_POINT_VARIAN)
            return false;

        BrokenShoreRallyPoint const& camp = AllianceRallyPoints[RALLY_POINT_VARIAN];
        return me->GetHomePosition().GetExactDist2d(camp.X, camp.Y) <= CampDistance;
    }

    // Between the demons that come out of the portal those who hold the camp go back to where they stood, look at the
    // portal again and stand ready. From a retail sniff (12.1.7.71586).
    void ReturnToPost()
    {
        if (CreatureAddon const* addon = me->GetCreatureAddon())
            if (me->GetEmoteState() != Emote(addon->emote))
                me->SetEmoteState(Emote(addon->emote));

        if (me->GetMotionMaster()->GetCurrentMovementGeneratorType() == POINT_MOTION_TYPE)
            return;

        Position const& post = me->GetHomePosition();
        if (me->GetExactDist2d(post) > PostTolerance)
        {
            me->SetWalk(false);
            me->GetMotionMaster()->MovePoint(POINT_RALLY, post, true, post.GetOrientation());
        }
    }

    // Dread Commander Arganoth, once he can be fought
    Unit* FindCommander() const
    {
        InstanceScript* instance = me->GetInstanceScript();
        Creature* commander = instance ? instance->GetCreature(DATA_DREAD_COMMANDER_ARGANOTH) : nullptr;
        return commander && commander->IsAlive() && me->IsValidAttackTarget(commander) ? commander : nullptr;
    }

    // The Spire of Woe to go for: of those that still stand, the one nearest to where the charge goes, so
    // that all fighters go for the same spire, the middle one first, and take them in the same order
    GameObject* FindNextSpire() const
    {
        std::vector<GameObject*> spires;
        me->GetGameObjectListWithEntryInGrid(spires, GO_SPIRE_OF_WOE, SpireSearchDistance);

        GameObject* next = nullptr;
        float nextDistance = 0.0f;
        for (GameObject* spire : spires)
        {
            if (spire->GetGoState() != GO_STATE_READY || IsOnTheHordesSide(spire))
                continue;

            float distance = spire->GetExactDist2d(ChargePosition);
            if (!next || distance < nextDistance)
            {
                next = spire;
                nextDistance = distance;
            }
        }

        return next;
    }

    // A fighter that is before the gate of the Black City when the forces are sent into the city makes for
    // the gateway before anything else. Returns whether it is still on its way there.
    bool GoThroughTheGateway()
    {
        InstanceScript const* instance = me->GetInstanceScript();
        uint32 point = instance ? instance->GetData(DATA_ALLIANCE_RALLY_POINT) : uint32(RALLY_POINT_NONE);
        if (point != _rallyPoint)
        {
            BrokenShoreRallyPoint const& gate = AllianceRallyPoints[RALLY_POINT_BLACK_CITY_GATE];
            _rallyPoint = point;
            _throughTheGateway = point != RALLY_POINT_BLACK_CITY || me->GetExactDist2d(gate.X, gate.Y) > GateForcesDistance;
        }

        if (_throughTheGateway)
            return false;

        float x = BlackCityGateway.X + RallyWayDistance * std::cos(_direction);
        float y = BlackCityGateway.Y + RallyWayDistance * std::sin(_direction);
        if (me->GetExactDist2d(x, y) <= GatewayTolerance)
        {
            _throughTheGateway = true;
            return false;
        }

        if (me->GetMotionMaster()->GetCurrentMovementGeneratorType() != POINT_MOTION_TYPE)
        {
            me->SetWalk(false);
            me->GetMotionMaster()->MovePoint(POINT_RALLY, Position(x, y, me->GetMapHeight(x, y, BlackCityGateway.Z + 5.0f)));
        }

        return true;
    }

    // The way over the bridge of ice that leads to where the forces gather, if one does
    static std::span<BrokenShoreRallyPoint const> GetBridgeWayTo(uint32 rallyPoint)
    {
        switch (rallyPoint)
        {
            case RALLY_POINT_TIRION:
                return HighlordBridgeWay;
            case RALLY_POINT_GULDAN:
                return GuldanBridgeWay;
            default:
                return {};
        }
    }

    // A fighter that is sent to gather beyond one of Jaina's bridges of ice goes to the foot of the bridge
    // and over it before anything else. Returns whether it is still on that way.
    bool GoOverTheBridge()
    {
        InstanceScript const* instance = me->GetInstanceScript();
        uint32 point = instance ? instance->GetData(DATA_ALLIANCE_RALLY_POINT) : uint32(RALLY_POINT_NONE);
        if (point != _bridgeRallyPoint)
        {
            _bridgeRallyPoint = point;
            _bridge = BRIDGE_AHEAD;
        }

        std::span<BrokenShoreRallyPoint const> way = GetBridgeWayTo(point);
        if (way.empty() || _bridge == BRIDGE_BEHIND)
            return false;

        if (_bridge == BRIDGE_ON_IT)
        {
            if (me->GetMotionMaster()->GetCurrentMovementGeneratorType() == POINT_MOTION_TYPE)
                return true;

            _bridge = BRIDGE_BEHIND;
            return false;
        }

        // Each keeps to its own side of the middle of the deck
        float sideX = BridgeWayDistance * std::cos(_direction);
        float sideY = BridgeWayDistance * std::sin(_direction);

        BrokenShoreRallyPoint const& foot = way.front();
        Position place(foot.X + sideX, foot.Y + sideY, me->GetMapHeight(foot.X + sideX, foot.Y + sideY, foot.Z + 5.0f));
        float distance = me->GetExactDist2d(place);
        if (distance > BridgeJoinDistance)
        {
            _bridge = BRIDGE_BEHIND;
            return false;
        }

        if (distance > BridgeWayTolerance)
        {
            if (me->GetMotionMaster()->GetCurrentMovementGeneratorType() != POINT_MOTION_TYPE)
            {
                me->SetWalk(false);
                me->GetMotionMaster()->MovePoint(POINT_RALLY, place);
            }

            return true;
        }

        // Nothing tells the core that the bridge is there to walk on, and its deck is no straight line, so
        // the fighter is given the whole way over it at once
        Movement::PointsArray path;
        path.emplace_back(me->GetPositionX(), me->GetPositionY(), me->GetPositionZ());
        for (BrokenShoreRallyPoint const& via : way.subspan(1))
            path.emplace_back(via.X + sideX, via.Y + sideY, via.Z);

        me->SetWalk(false);
        me->GetMotionMaster()->LaunchMoveSpline([path = std::move(path)](Movement::MoveSplineInit& init)
        {
            init.MovebyPath(path);
            init.SetWalk(false);
        }, POINT_BRIDGE, MOTION_PRIORITY_NORMAL, POINT_MOTION_TYPE);

        _bridge = BRIDGE_ON_IT;
        return true;
    }

    // The place the instance script has the forces gather at, if there is one and the fighter is not too
    // far from it
    BrokenShoreRallyPoint const* GetRallyPoint() const
    {
        InstanceScript const* instance = me->GetInstanceScript();
        uint32 point = instance ? instance->GetData(DATA_ALLIANCE_RALLY_POINT) : uint32(RALLY_POINT_NONE);
        if (point == RALLY_POINT_NONE || point >= RALLY_POINT_MAX)
            return nullptr;

        // Some of those who land stay on the beach
        if (point <= RALLY_POINT_VARIAN && StaysOnTheBeach())
            return nullptr;

        BrokenShoreRallyPoint const& rally = AllianceRallyPoints[point];
        float distance = me->GetExactDist2d(rally.X, rally.Y);

        // Those who are with Varian stay where they are when the others come
        if (point == RALLY_POINT_VARIAN && distance <= CampDistance)
            return nullptr;

        return distance <= rally.JoinDistance ? &rally : nullptr;
    }

    bool StaysOnTheBeach() const
    {
        switch (me->GetEntry())
        {
            case NPC_GILNEAN_ROYAL_GUARD:
            case NPC_GILNEAN_ROYAL_GUARD_2:
            case NPC_KIRIN_TOR_BATTLE_MAGE_1:
            case NPC_KIRIN_TOR_BATTLE_MAGE_2:
                return true;
            default:
                return false;
        }
    }

    // The way that leads to where the forces gather, if there is one
    static std::span<BrokenShoreRallyPoint const> GetWayTo(uint32 rallyPoint)
    {
        switch (rallyPoint)
        {
            case RALLY_POINT_HILLTOP:
                return HilltopWay;
            case RALLY_POINT_VARIAN:
                return VarianWay;
            case RALLY_POINT_BLACK_CITY_GATE:
                return BlackCityGateWay;
            case RALLY_POINT_TIRION:
                return TirionWay;
            case RALLY_POINT_GULDAN:
                return GuldanWay;
            default:
                return {};
        }
    }

    // Where the fighter goes next to get there: the first place on the way that is still ahead of it, if
    // there is a way, or its place there
    Position GetNextPlaceTo(BrokenShoreRallyPoint const& rally) const
    {
        float left = me->GetExactDist2d(rally.X, rally.Y);
        for (BrokenShoreRallyPoint const& via : GetWayTo(uint32(&rally - AllianceRallyPoints)))
        {
            float x = via.X + RallyWayDistance * std::cos(_direction);
            float y = via.Y + RallyWayDistance * std::sin(_direction);
            if (left > Position(x, y).GetExactDist2d(rally.X, rally.Y) + RallyWayAhead)
                return Position(x, y, me->GetMapHeight(x, y, via.Z + 5.0f));
        }

        return GetRallyPlace(rally);
    }

protected:
    // Where the fighter waits there: a few yards from it, on its own side. Each leader has a place.
    Position GetRallyPlace(BrokenShoreRallyPoint const& rally) const
    {
        for (BrokenShoreLeaderPlace const& place : AllianceLeaderPlaces)
            if (place.Entry == me->GetEntry() && &rally == &AllianceRallyPoints[place.RallyPoint])
                return Position(place.X, place.Y, me->GetMapHeight(place.X, place.Y, place.Z + 5.0f));

        float distance = RallyStandDistanceMin + _standDistance - SpireStandDistanceMin;
        float x = rally.X + distance * std::cos(_direction);
        float y = rally.Y + distance * std::sin(_direction);
        return Position(x, y, me->GetMapHeight(x, y, rally.Z + 5.0f));
    }

private:
    // Where the fighter waits at a spire, facing it
    Position GetPlaceAtSpire(GameObject* spire) const
    {
        WorldSafeLocsEntry const* landing = sWorldSafeLocsStore.AssertEntry(WORLD_SAFE_LOC_ALLIANCE_BEACH);

        float angle = spire->GetAbsoluteAngle(landing->Loc.X, landing->Loc.Y) + (GetDirectionFraction() - 0.5f) * SpireStandArc;
        return spire->GetFirstCollisionPosition(_standDistance, spire->ToRelativeAngle(angle));
    }

    // In the Black City the fighter goes for the demons around the first of the places the forces fight at that still
    // has any it can get to, and to the last of them when none has. Returns whether the forces are in the city.
    bool FightInTheCity()
    {
        InstanceScript const* instance = me->GetInstanceScript();
        if (!instance || instance->GetData(DATA_ALLIANCE_RALLY_POINT) != RALLY_POINT_BLACK_CITY || !GetRallyPoint())
            return false;

        for (BrokenShoreRallyPoint const& front : BlackCityFronts)
        {
            if (Unit* demon = FindDemonAt(front))
            {
                TakeOn(demon);
                return true;
            }
        }

        Position place = GetRallyPlace(BlackCityFronts[std::size(BlackCityFronts) - 1]);
        if (me->GetExactDist2d(place) > SpireStandTolerance && me->GetMotionMaster()->GetCurrentMovementGeneratorType() != POINT_MOTION_TYPE)
        {
            me->SetWalk(false);
            me->GetMotionMaster()->MovePoint(POINT_RALLY, place);
        }

        return true;
    }

protected:
    // The demon nearest to the fighter of those around a place, but for those it cannot get to: some of them stand on
    // heights that no way leads up to from there
    Unit* FindDemonAt(BrokenShoreRallyPoint const& front) const
    {
        std::vector<Unit*> units;
        Trinity::AnyUnfriendlyUnitInObjectRangeCheck check(me, me, me->GetExactDist2d(front.X, front.Y) + front.FightDistance);
        Trinity::UnitListSearcher<Trinity::AnyUnfriendlyUnitInObjectRangeCheck> searcher(me, units, check);
        Cell::VisitAllObjects(front.X, front.Y, me->GetMap(), searcher, front.FightDistance);
        std::erase_if(units, [this, &front](Unit const* unit)
        {
            return unit->GetExactDist2d(front.X, front.Y) > front.FightDistance || !IsDemonToFight(unit);
        });
        std::sort(units.begin(), units.end(), [this](Unit const* left, Unit const* right)
        {
            return me->GetExactDist2dSq(left) < me->GetExactDist2dSq(right);
        });

        for (Unit* unit : units)
        {
            PathGenerator path(me);
            if (path.CalculatePath(unit->GetPositionX(), unit->GetPositionY(), unit->GetPositionZ())
                && !(path.GetPathType() & (PATHFIND_NOPATH | PATHFIND_INCOMPLETE | PATHFIND_SHORTCUT)))
                return unit;
        }

        return nullptr;
    }

    // Whether the fighter goes for the Anchoring Crystals of a Spire of Woe and for Shielded Anchors, as a retail sniff
    // (12.1.7.71586) has them all do
    virtual bool AttacksAnchors() const { return true; }

private:
    bool IsDemonToFight(Unit const* unit) const
    {
        switch (unit->GetEntry())
        {
            // The crystals in the Black City are left to players, or the city would fall sooner than it does on retail
            case NPC_ANCHORING_CRYSTAL_CITY:
                return false;
            case NPC_ANCHORING_CRYSTAL:
            case NPC_SHIELDED_ANCHOR:
                if (!AttacksAnchors() || unit->HasAura(SPELL_CHAOS_SHIELD))
                    return false;
                break;
            default:
                break;
        }

        return me->IsValidAttackTarget(unit);
    }

    // The demon nearest to the fighter among those around the spire, or around the fighter itself once
    // no spire stands. How far it looks then is up to the place the forces gather at.
    Unit* FindNearestDemon(GameObject* spire) const
    {
        WorldObject const* center = me;
        float fightDistance = SpireFightDistance;
        if (spire)
            center = spire;
        else if (BrokenShoreRallyPoint const* rally = GetRallyPoint())
            fightDistance = rally->FightDistance;

        std::vector<Unit*> units;
        Trinity::AnyUnfriendlyUnitInObjectRangeCheck check(center, me, fightDistance);
        Trinity::UnitListSearcher<Trinity::AnyUnfriendlyUnitInObjectRangeCheck> searcher(center, units, check);
        Cell::VisitAllObjects(center, searcher, fightDistance);

        Unit* nearest = nullptr;
        float nearestDistance = 0.0f;
        for (Unit* unit : units)
        {
            if (!IsDemonToFight(unit))
                continue;

            float distance = me->GetExactDist2d(unit);
            if (!nearest || distance < nearestDistance)
            {
                nearest = unit;
                nearestDistance = distance;
            }
        }

        return nearest;
    }

    float _direction;
    float _standDistance;
    uint32 _thinkTimer;
    uint32 _rallyPoint;
    bool _throughTheGateway;
    BrokenShoreFighterBridge _bridge;
    uint32 _bridgeRallyPoint;
    BrokenShoreRangedFighter const* _ranged;
    std::vector<Ability> _abilities;
    bool _worgenForm;
};

// 90713 - King Varian Wrynn
// 90714 - Lady Jaina Proudmoore
// 90716 - Gelbin Mekkatorque
// 90717 - Genn Greymane
// The Alliance's leaders: fighters that yell now and then, and that hold the demons they attack.
struct npc_broken_shore_alliance_leader : public npc_broken_shore_alliance_soldier
{
    npc_broken_shore_alliance_leader(Creature* creature) : npc_broken_shore_alliance_soldier(creature), _yellTimer(0) { }

    void JustEngagedWith(Unit* /*who*/) override
    {
        InstanceScript const* instance = me->GetInstanceScript();
        if (_yellTimer || (instance && instance->GetData(DATA_CONVERSATION_PLAYING)) || !roll_chance_i(LeaderYellChance))
            return;

        // Varian's first group is something else
        Talk(me->GetEntry() == NPC_KING_VARIAN_WRYNN ? uint8(SAY_VARIAN_IN_A_FIGHT) : uint8(SAY_LEADER_IN_A_FIGHT));
        _yellTimer = LeaderYellCooldown;
    }

    void UpdateAI(uint32 diff) override
    {
        _yellTimer -= std::min(_yellTimer, diff);

        npc_broken_shore_alliance_soldier::UpdateAI(diff);
    }

protected:
    // A leader holds what it attacks: the demon is given as much threat as it has health, which is more
    // than a player's damage alone adds up to. On retail players are told to let the leaders tank; how
    // they hold a demon there is not known.
    void TakeOn(Unit* demon) override
    {
        demon->GetThreatManager().AddThreat(me, float(demon->GetMaxHealth()), nullptr, true, true);
        npc_broken_shore_alliance_soldier::TakeOn(demon);
    }

private:
    uint32 _yellTimer;
};

// 90708 - Vol'jin
// 90709 - Lady Sylvanas Windrunner
// 90710 - Baine Bloodhoof
// 90711 - Thrall
// 90712, 97521 - Earthen Ring Shaman
// 93704 - Darkspear Headhunter
// 112921 - Bilgewater Blastmaster
// 114479 - Silvermoon Blood Knight
// The Horde's forces as the Alliance sees them, on their beach and inland. They fight the demons where the instance
// script has them do so and wait there when there are none. Their leaders hold what they attack.
struct npc_broken_shore_horde_soldier : public npc_broken_shore_alliance_soldier
{
    npc_broken_shore_horde_soldier(Creature* creature) : npc_broken_shore_alliance_soldier(creature) { }

protected:
    bool IsCharging() const override
    {
        return GetFront() != nullptr;
    }

    // The instance script has the Horde's spires and anchors fall as the Alliance gets on with its own
    bool AttacksAnchors() const override { return false; }

    void Think() override
    {
        // On the way from one place to the next nothing keeps them
        BrokenShoreRallyPoint const* front = GetFront();
        if (!front || me->GetMotionMaster()->GetCurrentMovementGeneratorType() == WAYPOINT_MOTION_TYPE)
            return;

        if (Unit* demon = FindDemonAt(*front))
        {
            TakeOn(demon);
            return;
        }

        Position place = GetRallyPlace(*front);
        if (me->GetExactDist2d(place) > SpireStandTolerance && me->GetMotionMaster()->GetCurrentMovementGeneratorType() != POINT_MOTION_TYPE)
        {
            me->SetWalk(false);
            me->GetMotionMaster()->MovePoint(POINT_RALLY, place);
        }
    }

    void TakeOn(Unit* demon) override
    {
        if (me->IsElite())
            demon->GetThreatManager().AddThreat(me, float(demon->GetMaxHealth()), nullptr, true, true);

        npc_broken_shore_alliance_soldier::TakeOn(demon);
    }

private:
    // Where the Horde fights that is not too far from the fighter
    BrokenShoreRallyPoint const* GetFront() const
    {
        InstanceScript const* instance = me->GetInstanceScript();
        if (!instance)
            return nullptr;

        for (uint32 type : { DATA_HORDE_BEACH_FRONT, DATA_HORDE_INLAND_FRONT })
        {
            uint32 front = instance->GetData(type);
            if (front != HORDE_FRONT_NONE && front < HORDE_FRONT_MAX && me->GetExactDist2d(HordeFronts[front].X, HordeFronts[front].Y) <= HordeFronts[front].JoinDistance)
                return &HordeFronts[front];
        }

        return nullptr;
    }
};

// An Argent Dawnbringer who has been freed stands in the open cage for this long, and then takes this long to get out
static constexpr uint32 StandInCageTime = 3 * IN_MILLISECONDS;
static constexpr uint32 LeaveCageTime = 1500;
static constexpr float LeaveCageDistance = 5.0f;

// How many of them follow one player, and on which side of the player each one keeps
static constexpr std::size_t DawnbringerFollowersMax = 3;
static constexpr float DawnbringerFollowAngles[DawnbringerFollowersMax] = { float(M_PI), 0.7f * float(M_PI), 1.3f * float(M_PI) };

// How near to the player they keep, how far from themselves they look for whom the player fights, and how far away the
// player has to be for them to leave a fight, and to be put at the player's side
static constexpr float DawnbringerFollowDistance = 3.0f;
static constexpr float DawnbringerFightDistance = 30.0f;
static constexpr float DawnbringerLeaveFightDistance = 35.0f;
static constexpr float DawnbringerLostDistance = 60.0f;

// The way that the others run: out of the city, past Varian's camp and back over the hill. They start with whichever of
// the first few places is nearest. From a retail sniff (12.1.7.71586).
static constexpr std::size_t DawnbringerWayStarts = 4;
static constexpr Position DawnbringerWay[] =
{
    { 1054.9f, 2236.6f,  9.1f },
    { 1073.6f, 2257.4f, 13.2f },
    { 1072.9f, 2279.0f, 15.6f },
    { 1084.7f, 2307.2f, 19.5f },
    { 1094.9f, 2331.4f, 20.4f },
    { 1123.7f, 2356.1f, 20.8f },
    { 1144.9f, 2377.3f, 25.3f },
    { 1160.2f, 2397.8f, 30.2f },
    { 1169.3f, 2433.1f, 34.3f },
    { 1151.7f, 2466.6f, 33.8f },
    { 1083.0f, 2437.0f, 32.0f },
    { 1020.4f, 2396.3f, 35.0f },
    {  988.5f, 2389.1f, 40.7f },
    {  954.9f, 2381.2f, 46.7f },
    {  925.3f, 2364.6f, 50.3f },
    {  898.7f, 2306.1f, 58.5f },
    {  879.2f, 2254.6f, 67.5f },
    {  860.4f, 2227.0f, 73.7f },
    {  839.5f, 2199.4f, 83.6f },
    {  810.7f, 2158.3f, 84.3f },
    {  785.6f, 2084.6f, 64.4f }
};

enum DawnbringerStates
{
    DAWNBRINGER_CAGED,
    DAWNBRINGER_FREED,      // still in the cage
    DAWNBRINGER_LEAVES_CAGE,
    DAWNBRINGER_FOLLOWS,
    DAWNBRINGER_RUNS,
    DAWNBRINGER_STAYS       // the player it followed is dead or gone
};

// 94223, 97502 - Argent Dawnbringer
// Caged in the Black City. One that a player frees follows that player and fights whom the player fights, until the
// player dies, even when the city has fallen. In a retail sniff (12.1.7.71586) a player had three of them, and the
// others that the player freed ran away. On retail the player charms them, but the core only has a player charm one
// creature at a time.
struct npc_broken_shore_argent_dawnbringer : public npc_broken_shore_alliance_soldier
{
    npc_broken_shore_argent_dawnbringer(Creature* creature) : npc_broken_shore_alliance_soldier(creature), _state(DAWNBRINGER_CAGED),
        _cageTimer(0), _keepUpTimer(0), _followSlot(0), _way(0) { }

    // Told by the cage who has opened it, before it has the Dawnbringer go
    void SetGUID(ObjectGuid const& guid, int32 id) override
    {
        if (id == DATA_DAWNBRINGER_FREED && _state == DAWNBRINGER_CAGED)
            _player = guid;
    }

    ObjectGuid GetGUID(int32 id) const override
    {
        return id == DATA_DAWNBRINGER_FREED && _state == DAWNBRINGER_FOLLOWS ? _player : ObjectGuid::Empty;
    }

    uint32 GetData(uint32 id) const override
    {
        return id == DATA_DAWNBRINGER_FREED && _state != DAWNBRINGER_CAGED ? 1 : 0;
    }

    void DoAction(int32 action) override
    {
        if (action != ACTION_DAWNBRINGER_FREED || _state != DAWNBRINGER_CAGED)
            return;

        _state = DAWNBRINGER_FREED;
        _cageTimer = StandInCageTime;
        me->SetImmuneToAll(false);
    }

    // There is no way out of the cage that the core can find, so nothing keeps the prisoner from the straight one
    void AttackStart(Unit* who) override
    {
        if (_state == DAWNBRINGER_FOLLOWS || _state == DAWNBRINGER_STAYS)
            npc_broken_shore_alliance_soldier::AttackStart(who);
    }

    void UpdateAI(uint32 diff) override
    {
        switch (_state)
        {
            case DAWNBRINGER_CAGED:
                return;
            case DAWNBRINGER_FREED:
            case DAWNBRINGER_LEAVES_CAGE:
                if (_cageTimer > diff)
                    _cageTimer -= diff;
                else if (_state == DAWNBRINGER_FREED)
                    LeaveCage();
                else
                    FollowOrRun();
                return;
            case DAWNBRINGER_RUNS:
                Run();
                return;
            case DAWNBRINGER_FOLLOWS:
                KeepUp(diff);
                break;
            default:
                break;
        }

        npc_broken_shore_alliance_soldier::UpdateAI(diff);
    }

protected:
    void Think() override
    {
        Player* player = GetFollowedPlayer();
        if (!player)
            return;

        if (Unit* enemy = FindEnemyOf(player))
            TakeOn(enemy);
        else
            Follow(player);
    }

private:
    Player* GetFollowedPlayer() const
    {
        return _state == DAWNBRINGER_FOLLOWS ? ObjectAccessor::GetPlayer(*me, _player) : nullptr;
    }

    void LeaveCage()
    {
        _state = DAWNBRINGER_LEAVES_CAGE;
        _cageTimer = LeaveCageTime;

        Player const* player = ObjectAccessor::GetPlayer(*me, _player);
        float angle = me->GetAbsoluteAngle(player ? player->GetPosition() : DawnbringerWay[GetWayStart()]);
        float x = me->GetPositionX() + LeaveCageDistance * std::cos(angle);
        float y = me->GetPositionY() + LeaveCageDistance * std::sin(angle);
        me->SetWalk(false);
        me->GetMotionMaster()->MovePoint(0, x, y, me->GetMapHeight(x, y, me->GetPositionZ() + 3.0f), false);
    }

    void FollowOrRun()
    {
        Player* player = ObjectAccessor::GetPlayer(*me, _player);
        std::size_t slot = FindFollowSlot();
        if (player && player->IsAlive() && slot < DawnbringerFollowersMax)
        {
            _followSlot = slot;
            _state = DAWNBRINGER_FOLLOWS;
            DoCast(player, SPELL_CHARM_RESCUE, true);
            return;
        }

        _state = DAWNBRINGER_RUNS;
        _way = GetWayStart();
        me->SetReactState(REACT_PASSIVE);
    }

    // The first place beside the player that nobody has, DawnbringerFollowersMax when there is none
    std::size_t FindFollowSlot() const
    {
        std::array<bool, DawnbringerFollowersMax> taken = { };
        for (auto const& [spawnId, creature] : me->GetMap()->GetCreatureBySpawnIdStore())
            if (npc_broken_shore_argent_dawnbringer const* other = dynamic_cast<npc_broken_shore_argent_dawnbringer const*>(creature->AI()))
                if (creature->IsAlive() && other->_state == DAWNBRINGER_FOLLOWS && other->_player == _player)
                    taken[other->_followSlot] = true;

        return std::size_t(std::distance(taken.begin(), std::find(taken.begin(), taken.end(), false)));
    }

    std::size_t GetWayStart() const
    {
        std::size_t start = 0;
        for (std::size_t i = 1; i < DawnbringerWayStarts; ++i)
            if (me->GetExactDist2d(DawnbringerWay[i]) < me->GetExactDist2d(DawnbringerWay[start]))
                start = i;

        return start;
    }

    void Run()
    {
        if (me->GetMotionMaster()->GetCurrentMovementGeneratorType() == POINT_MOTION_TYPE)
            return;

        if (_way >= std::size(DawnbringerWay))
        {
            me->DespawnOrUnsummon();
            return;
        }

        me->GetMotionMaster()->MovePoint(0, DawnbringerWay[_way++]);
    }

    // Sees to it that a fight does not keep the Dawnbringer from the player
    void KeepUp(uint32 diff)
    {
        if (_keepUpTimer > diff)
        {
            _keepUpTimer -= diff;
            return;
        }

        _keepUpTimer = FighterThinkInterval;

        Player* player = GetFollowedPlayer();
        if (!player || !player->IsAlive())
        {
            _state = DAWNBRINGER_STAYS;
            me->GetMotionMaster()->Clear();
            return;
        }

        float distance = me->GetExactDist2d(player);
        if (distance > DawnbringerLeaveFightDistance && me->GetVictim())
        {
            me->CombatStop(true);
            me->GetMotionMaster()->Clear();
        }

        if (distance > DawnbringerLostDistance && !player->IsFalling() && !player->IsFlying())
        {
            me->GetMotionMaster()->Clear();
            me->NearTeleportTo(GetPlaceBeside(player));
            return;
        }

        // The player has picked somebody else to fight
        Unit* target = player->GetSelectedUnit();
        if (target && me->GetVictim() && target != me->GetVictim() && IsEnemyOf(player, target) && IsWayTo(*target))
            TakeOn(target);
    }

    // Its own place beside the player, or the player's when there is no ground there, as at the side of a bridge
    Position GetPlaceBeside(Player const* player) const
    {
        Position place = player->GetPosition();
        float angle = player->GetOrientation() + DawnbringerFollowAngles[_followSlot];
        float x = place.GetPositionX() + DawnbringerFollowDistance * std::cos(angle);
        float y = place.GetPositionY() + DawnbringerFollowDistance * std::sin(angle);
        float z = me->GetMapHeight(x, y, place.GetPositionZ() + DawnbringerFollowDistance);
        if (std::fabs(z - place.GetPositionZ()) < DawnbringerFollowDistance)
            place.Relocate(x, y, z);

        return place;
    }

    bool IsWayTo(Position const& where) const
    {
        PathGenerator path(me);
        return path.CalculatePath(where.GetPositionX(), where.GetPositionY(), where.GetPositionZ())
            && !(path.GetPathType() & (PATHFIND_NOPATH | PATHFIND_INCOMPLETE | PATHFIND_SHORTCUT));
    }

    void Follow(Player* player)
    {
        MovementGeneratorType movement = me->GetMotionMaster()->GetCurrentMovementGeneratorType();
        me->SetWalk(false);
        if (IsWayTo(*player))
        {
            if (movement != FOLLOW_MOTION_TYPE)
                me->GetMotionMaster()->MoveFollow(player, DawnbringerFollowDistance, ChaseAngle(DawnbringerFollowAngles[_followSlot]));
        }
        // Nothing tells the core that Jaina's bridges of ice are there to walk on
        else if (me->GetExactDist2d(player) > 2.0f * DawnbringerFollowDistance && !player->IsFalling() && !player->IsFlying())
            me->GetMotionMaster()->MovePoint(0, GetPlaceBeside(player), false);
    }

    bool IsEnemyOf(Player* player, Unit* enemy) const
    {
        return enemy->IsAlive() && player->GetCombatManager().IsInCombatWith(enemy) && me->IsWithinDist(enemy, DawnbringerFightDistance)
            && me->IsValidAttackTarget(enemy);
    }

    // Whom the player has picked, or else the nearest of those that are in a fight with the player, if they can be got at
    Unit* FindEnemyOf(Player* player) const
    {
        Unit* target = player->GetSelectedUnit();
        if (target && IsEnemyOf(player, target) && IsWayTo(*target))
            return target;

        std::vector<Unit*> enemies;
        for (auto const& [guid, combat] : player->GetCombatManager().GetPvECombatRefs())
        {
            Unit* enemy = combat->GetOther(player);
            if (IsEnemyOf(player, enemy))
                enemies.push_back(enemy);
        }

        std::sort(enemies.begin(), enemies.end(), [this](Unit const* left, Unit const* right)
        {
            return me->GetExactDist2dSq(left) < me->GetExactDist2dSq(right);
        });

        auto enemy = std::find_if(enemies.begin(), enemies.end(), [this](Unit const* candidate) { return IsWayTo(*candidate); });
        return enemy != enemies.end() ? *enemy : nullptr;
    }

    DawnbringerStates _state;
    ObjectGuid _player;
    uint32 _cageTimer;
    uint32 _keepUpTimer;
    std::size_t _followSlot;
    std::size_t _way;
};

void AddSC_broken_shore_alliance_forces()
{
    RegisterBrokenShoreCreatureAI(npc_broken_shore_alliance_soldier);
    RegisterBrokenShoreCreatureAI(npc_broken_shore_alliance_leader);
    RegisterBrokenShoreCreatureAI(npc_broken_shore_horde_soldier);
    RegisterBrokenShoreCreatureAI(npc_broken_shore_argent_dawnbringer);
}
