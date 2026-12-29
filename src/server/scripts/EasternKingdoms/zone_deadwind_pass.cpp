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

#include "Containers.h"
#include "CreatureAIImpl.h"
#include "GameObject.h"
#include "GameObjectAI.h"
#include "Map.h"
#include "MotionMaster.h"
#include "MoveSplineInit.h"
#include "Player.h"
#include "ScriptMgr.h"
#include "ScriptedCreature.h"
#include "SpellInfo.h"
#include "TaskScheduler.h"

// The Legion's attack on Dalaran above Deadwind Pass (44663 - In the Blink of an Eye). Kinds, places, spells and times are
// from a retail sniff (12.1.7.71586).
namespace Scripts::EasternKingdoms::DeadwindPass
{
enum DalaranAttackCreatures : uint32
{
    NPC_LEGION_SHIP             = 113507,
    NPC_DOOMGUARD_DESTROYER     = 114398,
    NPC_DOOMGUARD_FIRECALLER    = 114399,
    NPC_DOOMGUARD_FIREBRAND     = 114401,
    NPC_FELFIRE_IMP             = 114403,
    NPC_BLAZING_IMP             = 114404,
    NPC_SHADOWFLAME_IMP         = 114405,
    NPC_SPELLFIEND_DEVOURER     = 114406,
    NPC_SPELLSTALKER            = 114407,
    NPC_ABYSSAL_RIFTBREAKER     = 114409,
    NPC_HELLFIRE_INFERNAL       = 114410,
    NPC_INFERNAL_SIEGEBREAKER   = 114411,
    NPC_SMOLDERING_INFERNAL     = 114412
};

enum DalaranAttackSpells : uint32
{
    SPELL_LEGION_INVASION_SPAWN = 180433,
    SPELL_INFERNAL_SPAWN        = 205266,
    SPELL_FELFLAME_SHIELD       = 205826,
    SPELL_FIRE_INFUSED          = 204690,
    SPELL_ARCANE_MISSILE        = 183076,
    SPELL_BLAZING_HELLFIRE_1    = 205258,
    SPELL_BLAZING_HELLFIRE_2    = 218624,
    SPELL_FEL_ARTILLERY         = 225718
};

struct BattleSpell
{
    uint32 Fighter;
    uint32 SpellId;
    Milliseconds First;
    Milliseconds RepeatMin;
    Milliseconds RepeatMax;
    float Range;                            // 0: on the fighter's self
};

// Counted from the start of a fight; the longer waits first, so that a fighter's usual spell does not always go before them
static constexpr std::array<BattleSpell, 43> BattleSpells =
{ {
    // Kirin Tor Guardians: frost, fire and arcane
    { 113528, 183111, 1s,    20s,     26s,     0.0f  },     // Frost Armor
    { 113528, 79571,  5s,    15s,     20s,     0.0f  },     // Cone of Cold
    { 113528, 183081, 100ms, 2400ms,  2600ms,  40.0f },     // Frostbolt
    { 114325, 79856,  12s,   30s,     40s,     30.0f },     // Flamestrike
    { 114325, 79857,  8s,    30s,     40s,     0.0f  },     // Blast Wave
    { 114325, 79855,  4s,    12s,     19s,     20.0f },     // Fire Blast
    { 114325, 79854,  100ms, 3600ms,  3800ms,  40.0f },     // Fireball
    { 114326, 224564, 6s,    16s,     24s,     40.0f },     // Arcane Barrage
    { 114326, 32614,  4s,    14s,     20s,     0.0f  },     // Arcane Explosion
    { 114326, 183075, 100ms, 8s,      8200ms,  30.0f },     // Arcane Missiles

    // The Sunreavers and the Silver Covenant
    { 113530, 171764, 100ms, 3500ms,  3700ms,  40.0f },     // Fireball
    { 113531, 171764, 100ms, 3500ms,  3700ms,  40.0f },     // Fireball

    // Shopkeepers who joined in
    { 113564, 32736,  6s,    30s,     40s,     5.0f  },     // Mortal Strike
    { 113564, 165748, 3s,    18s,     25s,     0.0f  },     // Demoralizing Shout
    { 113564, 57846,  2s,    5s,      10s,     5.0f  },     // Heroic Strike
    { 113565, 79878,  4s,    11s,     25s,     5.0f  },     // Bloodthirst
    { 113565, 15496,  2s,    7s,      13s,     5.0f  },     // Cleave
    { 113926, 217744, 100ms, 2300ms,  2500ms,  30.0f },     // Throw Dynamite
    { 113929, 188625, 3s,    8500ms,  11s,     5.0f  },     // Heavy Slash
    { 113931, 189869, 3s,    9600ms,  21s,     5.0f  },     // Heavy Slash
    { 113934, 183111, 1s,    23s,     40s,     0.0f  },     // Frost Armor
    { 113934, 79571,  5s,    15s,     20s,     0.0f  },     // Cone of Cold
    { 113934, 183081, 100ms, 2400ms,  2600ms,  40.0f },     // Frostbolt

    // The Legion
    { NPC_FELFIRE_IMP,           180327, 100ms, 4900ms,  7200ms,  20.0f },  // Felfire Bolt
    { NPC_BLAZING_IMP,           203368, 100ms, 1600ms,  2500ms,  20.0f },  // Fire Bolt
    { NPC_SHADOWFLAME_IMP,       182172, 100ms, 6s,      14s,     20.0f },  // Shadowflame Bolt
    { NPC_SPELLFIEND_DEVOURER,   204884, 2s,    11s,     25s,     20.0f },  // Spell Lock
    { NPC_SPELLFIEND_DEVOURER,   204896, 4s,    14s,     18s,     20.0f },  // Drain Life
    { NPC_SPELLFIEND_DEVOURER,   205124, 11s,   12s,     16s,     20.0f },  // Devour Magic
    { NPC_SPELLSTALKER,          204884, 2s,    12s,     16s,     20.0f },  // Spell Lock
    { NPC_SPELLSTALKER,          204885, 5s,    12s,     16s,     20.0f },  // Devour Magic
    { NPC_ABYSSAL_RIFTBREAKER,   182289, 5s,    17s,     20s,     0.0f  },  // Abyssal Smash
    { NPC_HELLFIRE_INFERNAL,     205259, 3s,    14s,     14500ms, 0.0f  },  // Blazing Hellfire
    { NPC_INFERNAL_SIEGEBREAKER, 218625, 3s,    14200ms, 14600ms, 0.0f  },  // Blazing Hellfire
    { NPC_INFERNAL_SIEGEBREAKER, SPELL_FELFLAME_SHIELD, 100ms, 0ms, 0ms, 0.0f },
    { NPC_SMOLDERING_INFERNAL,   218625, 3s,    14200ms, 14600ms, 0.0f  },  // Blazing Hellfire
    { NPC_SMOLDERING_INFERNAL,   SPELL_FELFLAME_SHIELD, 100ms, 0ms, 0ms, 0.0f },
    { NPC_DOOMGUARD_DESTROYER,   204745, 8s,    14s,     16s,     0.0f  },  // War Stomp
    { NPC_DOOMGUARD_DESTROYER,   204682, 1s,    6500ms,  7100ms,  30.0f },  // Shadow Bolt
    { NPC_DOOMGUARD_FIRECALLER,  204745, 8s,    16s,     18s,     0.0f  },  // War Stomp
    { NPC_DOOMGUARD_FIRECALLER,  204677, 3s,    16s,     18s,     30.0f },  // Rain of Fire
    { NPC_DOOMGUARD_FIREBRAND,   SPELL_FIRE_INFUSED, 100ms, 0ms, 0ms, 0.0f },
    { NPC_DOOMGUARD_FIREBRAND,   204691, 2s,    4800ms,  5200ms,  8.0f  }   // Sear
} };

// The streets are the city's own floor, which has no walking map: these creatures ignore paths (creature_template.flags_extra)
// and go straight to whom they fight, so they only pick an opponent they can see.
struct DalaranFighterAI : public ScriptedAI
{
    DalaranFighterAI(Creature* creature, float lookRange) : ScriptedAI(creature), _lookRange(lookRange), _lookTimer(LookInterval) { }

    void MoveInLineOfSight(Unit* who) override
    {
        // the other side's creatures are picked in UpdateAI. Players without the quest see none of this.
        if (Player const* player = who->ToPlayer())
            if (player->CanSeeOrDetect(me) && me->IsWithinLOSInMap(who))
                ScriptedAI::MoveInLineOfSight(who);
    }

    void Reset() override
    {
        Fight.CancelAll();
    }

    void JustEngagedWith(Unit* /*who*/) override
    {
        Fight.CancelAll();
        for (BattleSpell const& spell : BattleSpells)
            if (spell.Fighter == me->GetEntry())
                Fight.Schedule(spell.First, [this, &spell](TaskContext task) { CastBattleSpell(spell, task); });
    }

    void UpdateAI(uint32 diff) override
    {
        if (UpdateVictim())
        {
            Fight.Update(diff);
            return;
        }

        _lookTimer -= Milliseconds(diff);
        if (_lookTimer > 0s)
            return;
        _lookTimer = LookInterval;

        if (me->IsInEvadeMode())
            return;

        std::vector<Creature*> enemies;
        me->GetCreatureListWithOptionsInGrid(enemies, _lookRange, FindCreatureOptions{ .IsAlive = FindCreatureAliveState::Alive });
        std::erase_if(enemies, [this](Creature const* enemy)
        {
            return !me->IsHostileTo(enemy) || !me->IsValidAttackTarget(enemy) || !me->IsWithinLOSInMap(enemy);
        });

        auto nearest = std::ranges::min_element(enemies, {}, [this](Creature const* enemy) { return me->GetExactDistSq(enemy); });
        if (nearest != enemies.end())
            AttackStart(*nearest);
    }

protected:
    TaskScheduler Fight;

private:
    static constexpr Milliseconds LookInterval = 1s;

    void CastBattleSpell(BattleSpell const& spell, TaskContext& task)
    {
        Unit* target = spell.Range > 0.0f ? me->GetVictim() : me;
        if (!target || me->HasUnitState(UNIT_STATE_CASTING) || (target != me && (!me->IsWithinCombatRange(target, spell.Range) || !me->IsWithinLOSInMap(target))))
        {
            task.Repeat(500ms);
            return;
        }

        // they have no mana to pay with
        me->CastSpell(target, spell.SpellId, TRIGGERED_IGNORE_POWER_COST);
        if (spell.RepeatMin > 0ms)
            task.Repeat(spell.RepeatMin, spell.RepeatMax);
    }

    float _lookRange;
    Milliseconds _lookTimer;
};

// 113528, 114325, 114326 - Kirin Tor Guardian
// 113530 - Sunreaver Guardian Mage
// 113531 - Silver Covenant Guardian Mage
// 113558 - Violet Hold Guard
// and the shopkeepers with a weapon at hand, whom the demons do no harm that matters (creature_template_sparring)
struct npc_dalaran_attack_defender : public DalaranFighterAI
{
    npc_dalaran_attack_defender(Creature* creature) : DalaranFighterAI(creature, 25.0f) { }

    // They hold out: over an hour, one guard of some sixty fell
    void DamageTaken(Unit* attacker, uint32& damage, DamageEffectType /*damageType*/, SpellInfo const* /*spellInfo*/) override
    {
        if (attacker && attacker->IsCreature() && !attacker->IsControlledByPlayer())
            damage = std::min<uint32>(damage, me->CountPctFromMaxHealth(2));
    }
};

struct DalaranDemonAI : public DalaranFighterAI
{
    DalaranDemonAI(Creature* creature) : DalaranFighterAI(creature, 25.0f) { }

    void InitializeAI() override
    {
        me->SetCorpseDelay(urand(15, 20), true);
        me->SetVisible(false);                      // until it is known whether it comes, and as what
        DalaranFighterAI::InitializeAI();
    }

    // However strong the defenders, an imp lasts some 10 seconds against them, a felhunter 20 and the big ones a minute
    void DamageTaken(Unit* attacker, uint32& damage, DamageEffectType /*damageType*/, SpellInfo const* spellInfo) override
    {
        if (!attacker)
            return;

        if (attacker->IsControlledByPlayer())
        {
            me->SetCorpseDelay(120, true);
            return;
        }

        if (!attacker->IsCreature())
            return;

        float share = 3.0f;
        switch (me->GetEntry())
        {
            case NPC_FELFIRE_IMP:
            case NPC_BLAZING_IMP:
            case NPC_SHADOWFLAME_IMP:
                share = 15.0f;
                break;
            case NPC_SPELLFIEND_DEVOURER:
            case NPC_SPELLSTALKER:
                share = 8.0f;
                break;
            default:
                break;
        }

        // five of these make one cast
        if (spellInfo && spellInfo->Id == SPELL_ARCANE_MISSILE)
            share *= 0.4f;

        damage = std::max<uint32>(1, me->CountPctFromMaxHealth(share * frand(0.8f, 1.2f)));
    }

protected:
    // Whether the demon comes this time. Each try has the same odds, so the first ones a player finds are no crowd.
    bool RollArrival(uint32 chance, Seconds retryMin, Seconds retryMax)
    {
        if (roll_chance_i(chance))
        {
            me->SetRespawnDelay(urand(retryMin.count(), retryMax.count()));
            return true;
        }

        _waiting = true;
        me->SetReactState(REACT_PASSIVE);
        me->SetImmuneToAll(true);
        me->DespawnOrUnsummon(1ms, Seconds(urand(retryMin.count(), retryMax.count())));
        return false;
    }

    bool IsWaiting() const { return _waiting; }

private:
    bool _waiting = false;
};

// 114403 and the others who come on foot. Any kind may come at any of the places.
struct npc_dalaran_attack_demon : public DalaranDemonAI
{
    npc_dalaran_attack_demon(Creature* creature) : DalaranDemonAI(creature) { }

    void JustAppeared() override
    {
        DalaranDemonAI::JustAppeared();
        if (!RollArrival(16, 20s, 70s))
            return;

        // how many of each came
        static constexpr std::array<std::pair<uint32, double>, 9> Kinds =
        { {
            { NPC_FELFIRE_IMP,           32.0 },
            { NPC_BLAZING_IMP,           26.0 },
            { NPC_SHADOWFLAME_IMP,       18.0 },
            { NPC_SPELLFIEND_DEVOURER,   21.0 },
            { NPC_SPELLSTALKER,          28.0 },
            { NPC_ABYSSAL_RIFTBREAKER,   4.0  },
            { NPC_HELLFIRE_INFERNAL,     4.0  },
            { NPC_INFERNAL_SIEGEBREAKER, 4.0  },
            { NPC_SMOLDERING_INFERNAL,   3.0  }
        } };

        uint32 const kind = Trinity::Containers::SelectRandomWeightedContainerElement(Kinds, [](std::pair<uint32, double> const& k) { return k.second; })->first;
        me->UpdateEntry(kind);
        me->SetVisible(true);
        me->SetReactState(REACT_PASSIVE);

        bool const falls = kind == NPC_ABYSSAL_RIFTBREAKER || kind == NPC_HELLFIRE_INFERNAL || kind == NPC_INFERNAL_SIEGEBREAKER || kind == NPC_SMOLDERING_INFERNAL;
        DoCastSelf(falls ? SPELL_INFERNAL_SPAWN : SPELL_LEGION_INVASION_SPAWN);
        _arrivalTimer = 4s;
    }

    void UpdateAI(uint32 diff) override
    {
        if (IsWaiting())
            return;

        if (_arrivalTimer > 0s)
        {
            _arrivalTimer -= Milliseconds(diff);
            if (_arrivalTimer > 0s)
                return;
            me->SetReactState(REACT_AGGRESSIVE);
        }

        DalaranDemonAI::UpdateAI(diff);
    }

private:
    Milliseconds _arrivalTimer = 0ms;
};

struct DoomguardFlight
{
    std::array<Position, 4> Points;
    Position Landing;
};

static DoomguardFlight const DoomguardFlights[] =
{
    { { { { -10987.1f, -1833.8f, 820.8f }, { -11042.3f, -1878.8f, 791.8f }, { -11097.5f, -1923.9f, 762.8f }, { -11127.4f, -1947.3f, 746.2f } } }, { -11127.4f, -1947.3f, 740.2f, 3.8f } },
    { { { { -11338.0f, -2001.9f, 811.3f }, { -11287.9f, -2008.4f, 800.3f }, { -11237.7f, -2014.8f, 789.4f }, { -11178.1f, -2004.6f, 762.2f } } }, { -11178.1f, -2004.6f, 745.0f, 0.2f } },
    { { { { -10915.1f, -2088.7f, 822.8f }, { -10958.6f, -2058.4f, 796.2f }, { -11002.0f, -2028.1f, 769.6f }, { -11041.0f, -1990.5f, 750.4f } } }, { -11041.0f, -1990.5f, 742.9f, 2.4f } }
};

// 114398, 114399, 114401 - Doomguards: they fly in over the walls
struct npc_dalaran_attack_doomguard : public DalaranDemonAI
{
    npc_dalaran_attack_doomguard(Creature* creature) : DalaranDemonAI(creature) { }

    void JustAppeared() override
    {
        DalaranDemonAI::JustAppeared();
        if (!RollArrival(25, 60s, 120s))
            return;

        static constexpr std::array<uint32, 3> Kinds = { NPC_DOOMGUARD_DESTROYER, NPC_DOOMGUARD_FIRECALLER, NPC_DOOMGUARD_FIREBRAND };
        me->UpdateEntry(Trinity::Containers::SelectRandomContainerElement(Kinds));
        me->SetReactState(REACT_PASSIVE);
        me->SetImmuneToAll(true);
        me->SetDisableGravity(true);

        // its spawn is where it lands: the flight begins too far outside the city for a player there to set it going
        _flight = &*std::ranges::min_element(DoomguardFlights, {}, [this](DoomguardFlight const& flight) { return me->GetExactDistSq(flight.Landing); });
        me->setActive(true);
        me->NearTeleportTo(_flight->Points[0]);
        me->SetVisible(true);
        me->GetMotionMaster()->LaunchMoveSpline([flight = _flight](Movement::MoveSplineInit& init)
        {
            Movement::PointsArray points;
            for (Position const& point : flight->Points)
                points.emplace_back(point.GetPositionX(), point.GetPositionY(), point.GetPositionZ());
            init.MovebyPath(points);
            init.SetFly();
            init.SetSmooth();
            init.SetUncompressed();
            init.SetVelocity(FlightSpeed);
        }, POINT_ABOVE_LANDING, MOTION_PRIORITY_NORMAL, EFFECT_MOTION_TYPE);
    }

    void MovementInform(uint32 type, uint32 id) override
    {
        if (!_flight)
            return;

        if (type == EFFECT_MOTION_TYPE && id == POINT_ABOVE_LANDING)
            me->GetMotionMaster()->MoveLand(POINT_LANDED, _flight->Landing);
        else if (type == EFFECT_MOTION_TYPE && id == POINT_LANDED)
        {
            _flight = nullptr;
            me->setActive(false);
            me->SetDisableGravity(false);
            me->SetImmuneToAll(false);
            me->SetReactState(REACT_AGGRESSIVE);
        }
    }

    void UpdateAI(uint32 diff) override
    {
        if (!IsWaiting() && !_flight)
            DalaranDemonAI::UpdateAI(diff);
    }

private:
    enum Points : uint32
    {
        POINT_ABOVE_LANDING = 1,
        POINT_LANDED
    };

    static constexpr float FlightSpeed = 24.0f;

    DoomguardFlight const* _flight = nullptr;
};

// 113507 - Legion Ship: it shells the city's shield from afar (225717's places are in spell_target_position)
struct npc_dalaran_attack_legion_ship : public ScriptedAI
{
    npc_dalaran_attack_legion_ship(Creature* creature) : ScriptedAI(creature), _salvoTimer(SalvoInterval) { }

    void InitializeAI() override
    {
        me->setActive(true);
        ScriptedAI::InitializeAI();
    }

    void UpdateAI(uint32 diff) override
    {
        _salvoTimer -= Milliseconds(diff);
        if (_salvoTimer > 0s)
            return;
        _salvoTimer = SalvoInterval;

        bool const watched = std::ranges::any_of(me->GetMap()->GetPlayers(), [this](MapReference const& ref)
        {
            return ref.GetSource()->IsWithinDist(me, WatchRange, false);
        });
        if (!watched)
            return;

        for (uint32 i = 0; i < ShotsInASalvo; ++i)
            DoCastSelf(SPELL_FEL_ARTILLERY, TRIGGERED_FULL_MASK);
    }

private:
    static constexpr Milliseconds SalvoInterval = 6100ms;
    static constexpr uint32 ShotsInASalvo = 5;
    static constexpr float WatchRange = 1000.0f;

    Milliseconds _salvoTimer;
};

// 246854 - Dalaran: a player in the city is too far from the Legion Ship to bring up its part of the map
struct go_dalaran_attack_city : public GameObjectAI
{
    go_dalaran_attack_city(GameObject* go) : GameObjectAI(go) { }

    void UpdateAI(uint32 /*diff*/) override
    {
        if (_shipCalled)
            return;

        _shipCalled = true;
        me->GetMap()->LoadGrid(-11393.9f, -1549.8f);
    }

private:
    bool _shipCalled = false;
};
}

void AddSC_deadwind_pass()
{
    using namespace Scripts::EasternKingdoms::DeadwindPass;

    RegisterCreatureAI(npc_dalaran_attack_defender);
    RegisterCreatureAI(npc_dalaran_attack_demon);
    RegisterCreatureAI(npc_dalaran_attack_doomguard);
    RegisterCreatureAI(npc_dalaran_attack_legion_ship);

    RegisterGameObjectAI(go_dalaran_attack_city);
}
