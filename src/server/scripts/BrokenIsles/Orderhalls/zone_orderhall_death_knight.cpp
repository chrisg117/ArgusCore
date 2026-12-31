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
#include "AreaTrigger.h"
#include "AreaTriggerAI.h"
#include "ClassHall.h"
#include "Containers.h"
#include "Conversation.h"
#include "DB2Stores.h"
#include "GameObject.h"
#include "GameObjectAI.h"
#include "GameTables.h"
#include "Item.h"
#include "Log.h"
#include "MotionMaster.h"
#include "MoveSplineInit.h"
#include "ObjectAccessor.h"
#include "ObjectMgr.h"
#include "Player.h"
#include "ScriptedCreature.h"
#include "ScriptedGossip.h"
#include "PlayerChoice.h"
#include "QuestDef.h"
#include "SpellAuras.h"
#include "SpellInfo.h"
#include "SpellMgr.h"
#include "SpellScript.h"
#include "TaskScheduler.h"
#include "TemporarySummon.h"

enum APactOfNecessityData
{
    QUEST_A_PACT_OF_NECESSITY               = 40715,
    QUEST_FROST_CHOSEN                      = 40723,

    PLAYERCHOICE_RESPONSE_FROST             = 542,

    SPELL_FROST_CHOSEN                      = 200078,
    SPELL_FROST_DEATH_KNIGHT_QUEST_LAUNCH   = 190092,

    SPELL_FORCE_SPECIALIZATION_BLOOD        = 211222,
    SPELL_FORCE_SPECIALIZATION_FROST        = 211223
};

// 253 - A Pact of Necessity: Frost (Blood and Unholy have no artifact quest yet)
class playerchoice_the_pact_of_necessity : public PlayerChoiceScript
{
public:
    playerchoice_the_pact_of_necessity() : PlayerChoiceScript("playerchoice_the_pact_of_necessity") { }

    void OnResponse(WorldObject* /*object*/, Player* player, PlayerChoice const* /*choice*/, PlayerChoiceResponse const* response) override
    {
        // The first pick credits the quest, and until it is handed in the player may still pick again
        QuestStatus const status = player->GetQuestStatus(QUEST_A_PACT_OF_NECESSITY);
        if (status != QUEST_STATUS_INCOMPLETE && status != QUEST_STATUS_COMPLETE)
            return;

        if (response->ResponseId == PLAYERCHOICE_RESPONSE_FROST)
            player->CastSpell(player, SPELL_FROST_CHOSEN, CastSpellExtraArgsInit{ .TriggerFlags = TRIGGERED_FULL_MASK });
    }
};

// 211222 - Force Specialization (Blood)
// 211223 - Force Specialization (Frost)
// 211225 - Force Specialization (Unholy)
class spell_dk_force_specialization : public SpellScript
{
    void HandleDummy(SpellEffIndex /*effIndex*/) const
    {
        Player* player = GetHitUnit()->ToPlayer();
        if (!player)
            return;

        ChrSpecialization spec = ChrSpecialization::DeathKnightUnholy;
        if (GetSpellInfo()->Id == SPELL_FORCE_SPECIALIZATION_BLOOD)
            spec = ChrSpecialization::DeathKnightBlood;
        else if (GetSpellInfo()->Id == SPELL_FORCE_SPECIALIZATION_FROST)
            spec = ChrSpecialization::DeathKnightFrost;

        player->ActivateTalentGroup(sChrSpecializationStore.AssertEntry(AsUnderlyingType(spec)));
    }

    void Register() override
    {
        OnEffectHitTarget += SpellEffectFn(spell_dk_force_specialization::HandleDummy, EFFECT_0, SPELL_EFFECT_DUMMY);
    }
};

// 201261 - 7.0 Artifacts - Death Knight
// A Pact of Necessity's reward: sends the player on the quest of the weapon they chose
class spell_dk_artifacts_choice_reward : public SpellScript
{
    void HandleScript(SpellEffIndex /*effIndex*/) const
    {
        Player* player = GetHitPlayer();
        if (!player)
            return;

        if (player->GetQuestStatus(QUEST_FROST_CHOSEN) == QUEST_STATUS_REWARDED)
            player->CastSpell(player, SPELL_FROST_DEATH_KNIGHT_QUEST_LAUNCH, true);
        else
            TC_LOG_ERROR("scripts", "spell_dk_artifacts_choice_reward: {} chose a weapon whose artifact quest is not built", player->GetGUID().ToString());
    }

    void Register() override
    {
        OnEffectHitTarget += SpellEffectFn(spell_dk_artifacts_choice_reward::HandleScript, EFFECT_0, SPELL_EFFECT_SCRIPT_EFFECT);
    }
};

enum TheCallOfIcecrownData
{
    QUEST_THE_CALL_OF_ICECROWN              = 38990,
    QUEST_OBJECTIVE_USE_DEATH_GATE          = 278748,
    QUEST_OBJECTIVE_INTRO_SCENE             = 279705,

    NPC_WAYGATE_CREDIT                      = 93970,
    NPC_INTRO_SCENE_CREDIT                  = 96227,

    SPELL_SUMMON_DEATH_GATE                 = 190089,
    SPELL_THE_BLADES_OF_THE_FALLEN_PRINCE   = 190789,
    SPELL_THE_BLADES_SCENE_END              = 190794,
    SPELL_LAUNCH_THE_BLADES_SCENARIO        = 188406,
    SPELL_ICECROWN_MOGRAINE_PING            = 188022,
    // No data names the blackout 190790 Cancel Blackout ends: a plain 7 s fade to black (screen effect 828) keeps the
    // player from seeing the landing between the Death Gate and the scene
    SPELL_FADE_TO_BLACK                     = 112885,

    MAP_ICECROWN_CITADEL_SCENARIO           = 1480,
    WORLD_SAFE_LOC_FROST_SCENARIO_START     = 5081,

    ZONE_ACHERUS                            = 7679
};

static constexpr Milliseconds AcherusArrivalDelay = 1s;
static constexpr Milliseconds IntroSceneFallback = 60s;
static constexpr Milliseconds FadeToBlackLimit = 10s;

// 190089 summons the gate (190088) to the player's front left, seen by them alone, until they leave the map or log out.
// It does not come back after that: the player's own Death Gate leads there too.
// The quest's accept spell (187409) is not cast: in our data it also triggers 232921, which credits all three objectives
static void SummonDeathGate(Player* player)
{
    if (player->GetZoneId() == ZONE_ACHERUS || player->GetQuestObjectiveData(QUEST_THE_CALL_OF_ICECROWN, QUEST_OBJECTIVE_USE_DEATH_GATE) > 0)
        return;

    player->RemoveAurasDueToSpell(SPELL_SUMMON_DEATH_GATE);
    player->CastSpell(player, SPELL_SUMMON_DEATH_GATE, CastSpellExtraArgsInit{ .TriggerFlags = TRIGGERED_FULL_MASK });
}

// 38990 - The Call of Icecrown
class quest_the_call_of_icecrown : public QuestScript
{
public:
    quest_the_call_of_icecrown() : QuestScript("quest_the_call_of_icecrown") { }

    void OnQuestStatusChange(Player* player, Quest const* /*quest*/, QuestStatus /*oldStatus*/, QuestStatus newStatus) override
    {
        if (newStatus == QUEST_STATUS_INCOMPLETE)
            SummonDeathGate(player);
        else if (newStatus == QUEST_STATUS_NONE)
            player->RemoveAurasDueToSpell(SPELL_SUMMON_DEATH_GATE);
    }
};

static bool HasSeenIntroScene(Player* player)
{
    return player->GetQuestStatus(QUEST_THE_CALL_OF_ICECROWN) != QUEST_STATUS_INCOMPLETE
        || player->GetQuestObjectiveData(QUEST_THE_CALL_OF_ICECROWN, QUEST_OBJECTIVE_INTRO_SCENE) > 0;
}

// The entrance scene (190789, package 1467: bone drakes over the Spire, Acherus docked on Icecrown) is framed on the
// player's own position, so it plays on map 1480 at the landing, the first time the player arrives there. Its end
// (190794) credits the intro objective and sends event 45596, which starts Mograine. Each step is checked again when
// it is due: the zone updates of one arrival, or a login, cannot play it twice. A scene that never reports back (a
// client that drops it) is ended a minute after arrival
static void HandleScenarioArrival(Player* player)
{
    if (HasSeenIntroScene(player))
        return;

    // On the player's own event queue: a logout drops both
    player->m_Events.AddEventAtOffset([player]
    {
        if (HasSeenIntroScene(player) || player->GetMapId() != MAP_ICECROWN_CITADEL_SCENARIO || player->IsBeingTeleported()
            || player->HasAura(SPELL_THE_BLADES_OF_THE_FALLEN_PRINCE))
            return;

        player->RemoveAurasDueToSpell(SPELL_FADE_TO_BLACK);
        player->CastSpell(player, SPELL_THE_BLADES_OF_THE_FALLEN_PRINCE, CastSpellExtraArgsInit{ .TriggerFlags = TRIGGERED_FULL_MASK });
    }, AcherusArrivalDelay);

    player->m_Events.AddEventAtOffset([player]
    {
        if (HasSeenIntroScene(player))
            return;

        player->RemoveAurasDueToSpell(SPELL_FADE_TO_BLACK);
        if (player->GetMapId() == MAP_ICECROWN_CITADEL_SCENARIO && !player->IsBeingTeleported())
            player->CastSpell(player, SPELL_THE_BLADES_SCENE_END, CastSpellExtraArgsInit{ .TriggerFlags = TRIGGERED_FULL_MASK });
        else
            player->KilledMonsterCredit(NPC_INTRO_SCENE_CREDIT);
    }, IntroSceneFallback);
}

// "While you are on this quest, you won't be able to conduct normal business in Acherus": a death knight on The Call of
// Icecrown who stands in Acherus is sent into the Icecrown Citadel scenario
static void HandleAcherusArrival(Player* player)
{
    if (player->GetQuestStatus(QUEST_THE_CALL_OF_ICECROWN) != QUEST_STATUS_INCOMPLETE)
        return;

    player->m_Events.AddEventAtOffset([player]
    {
        if (player->GetQuestStatus(QUEST_THE_CALL_OF_ICECROWN) != QUEST_STATUS_INCOMPLETE || player->GetZoneId() != ZONE_ACHERUS
            || player->IsBeingTeleported())
            return;

        player->CastSpell(player, SPELL_LAUNCH_THE_BLADES_SCENARIO, CastSpellExtraArgsInit{ .TriggerFlags = TRIGGERED_FULL_MASK });
    }, AcherusArrivalDelay);
}

// The gate is a summon and does not survive a logout: a player who left before using it gets it back. Arriving or
// logging in in Acherus while the quest is under way leads into the scenario, and the first arrival there plays the
// entrance scene
class player_dk_the_call_of_icecrown : public PlayerScript
{
public:
    player_dk_the_call_of_icecrown() : PlayerScript("player_dk_the_call_of_icecrown") { }

    void OnLogin(Player* player, bool /*firstLogin*/) override
    {
        // A fade saved at logout would leave the player blind
        player->RemoveAurasDueToSpell(SPELL_FADE_TO_BLACK);
        if (player->GetQuestStatus(QUEST_THE_CALL_OF_ICECROWN) != QUEST_STATUS_INCOMPLETE)
            return;

        if (player->GetZoneId() == ZONE_ACHERUS)
            HandleAcherusArrival(player);
        else if (player->GetMapId() == MAP_ICECROWN_CITADEL_SCENARIO)
            HandleScenarioArrival(player);
    }

    void OnUpdateZone(Player* player, uint32 newZone, uint32 /*newArea*/) override
    {
        if (player->GetQuestStatus(QUEST_THE_CALL_OF_ICECROWN) != QUEST_STATUS_INCOMPLETE)
            return;

        if (newZone == ZONE_ACHERUS)
            HandleAcherusArrival(player);
        else if (player->GetMapId() == MAP_ICECROWN_CITADEL_SCENARIO)
            HandleScenarioArrival(player);
    }
};

// 95854 - Death Gate
// The core takes a linked summon away only near its owner, so the gate looks after itself
struct npc_dk_the_call_of_icecrown_death_gate : public ScriptedAI
{
    npc_dk_the_call_of_icecrown_death_gate(Creature* creature) : ScriptedAI(creature) { }

    void IsSummonedBy(WorldObject* summoner) override
    {
        if (!summoner->IsPlayer())
            return;

        _scheduler.Schedule(1s, [this, ownerGuid = summoner->GetGUID()](TaskContext task)
        {
            Player* owner = ObjectAccessor::GetPlayer(*me, ownerGuid);
            if (!owner || !owner->HasAura(SPELL_SUMMON_DEATH_GATE))
                me->DespawnOrUnsummon();
            else
                task.Repeat();
        });
    }

    void UpdateAI(uint32 diff) override
    {
        _scheduler.Update(diff);
    }

private:
    TaskScheduler _scheduler;
};

// 187753 - Death Gate (to Acherus)
// The quest's first step: the summoned gate and the player's own Death Gate both cast it. With The Call of Icecrown
// under way it leads straight into the scenario instead of Acherus (one loading screen, then the entrance scene)
class spell_dk_the_call_of_icecrown_death_gate : public SpellScript
{
    void HandleTeleport(SpellEffIndex effIndex)
    {
        Player* player = GetHitPlayer();
        if (!player || player->GetQuestStatus(QUEST_THE_CALL_OF_ICECROWN) != QUEST_STATUS_INCOMPLETE)
            return;

        PreventHitDefaultEffect(effIndex);
        player->KilledMonsterCredit(NPC_WAYGATE_CREDIT);
        if (!HasSeenIntroScene(player))
        {
            // Black from the gate to the scene; lifted when the scene starts, and in any case after a few seconds
            player->CastSpell(player, SPELL_FADE_TO_BLACK, CastSpellExtraArgsInit{ .TriggerFlags = TRIGGERED_FULL_MASK });
            player->m_Events.AddEventAtOffset([player]
            {
                player->RemoveAurasDueToSpell(SPELL_FADE_TO_BLACK);
            }, FadeToBlackLimit);
        }

        player->CastSpell(player, SPELL_LAUNCH_THE_BLADES_SCENARIO, CastSpellExtraArgsInit{ .TriggerFlags = TRIGGERED_FULL_MASK });
    }

    void Register() override
    {
        OnEffectHitTarget += SpellEffectFn(spell_dk_the_call_of_icecrown_death_gate::HandleTeleport, EFFECT_0, SPELL_EFFECT_TELEPORT_UNITS);
    }
};

// Scene 1076 (package 1467, "Icecrown Entrance Scene"), played by 190789 on the first arrival on map 1480: watched or
// skipped, its end casts 190794, which lifts the scene's aura and phase and credits The Call of Icecrown's intro objective
class scene_dk_the_blades_of_the_fallen_prince : public SceneScript
{
public:
    scene_dk_the_blades_of_the_fallen_prince() : SceneScript("scene_dk_the_blades_of_the_fallen_prince") { }

    void OnSceneComplete(Player* player, uint32 /*sceneInstanceID*/, SceneTemplate const* /*sceneTemplate*/) override
    {
        EndScene(player);
    }

    void OnSceneCancel(Player* player, uint32 /*sceneInstanceID*/, SceneTemplate const* /*sceneTemplate*/) override
    {
        EndScene(player);
    }

private:
    static void EndScene(Player* player)
    {
        player->CastSpell(player, SPELL_THE_BLADES_SCENE_END, CastSpellExtraArgsInit{ .TriggerFlags = TRIGGERED_FULL_MASK });
    }
};

// 45596 - sent by 190794, the end of The Call of Icecrown's entrance scene. On the landing it starts Mograine's walk
// (188022, aimed at him by conditions); anywhere else it sends the player into the scenario
class event_dk_the_blades_of_the_fallen_prince_scene_end : public EventScript
{
public:
    event_dk_the_blades_of_the_fallen_prince_scene_end() : EventScript("event_dk_the_blades_of_the_fallen_prince_scene_end") { }

    void OnTrigger(WorldObject* /*object*/, WorldObject* invoker, uint32 /*eventId*/) override
    {
        Player* player = Object::ToPlayer(invoker);
        if (!player || player->GetQuestStatus(QUEST_THE_CALL_OF_ICECROWN) != QUEST_STATUS_INCOMPLETE)
            return;

        if (player->GetMapId() == MAP_ICECROWN_CITADEL_SCENARIO)
            player->CastSpell(nullptr, SPELL_ICECROWN_MOGRAINE_PING, CastSpellExtraArgsInit{ .TriggerFlags = TRIGGERED_FULL_MASK });
        else
            player->CastSpell(player, SPELL_LAUNCH_THE_BLADES_SCENARIO, CastSpellExtraArgsInit{ .TriggerFlags = TRIGGERED_FULL_MASK });
    }
};

// 188406 - Launch The Blades of the Fallen Prince Scenario
// A dummy: the player goes to the scenario's start, the lower deck of Acherus beside Icecrown Citadel (map 1480)
class spell_dk_launch_the_blades_of_the_fallen_prince_scenario : public SpellScript
{
    void HandleDummy(SpellEffIndex /*effIndex*/) const
    {
        Player* player = GetHitPlayer();
        if (!player || player->GetMapId() == MAP_ICECROWN_CITADEL_SCENARIO)
            return;

        // WorldSafeLocs keep their facing in degrees
        if (WorldSafeLocsEntry const* start = sWorldSafeLocsStore.LookupEntry(WORLD_SAFE_LOC_FROST_SCENARIO_START))
            player->TeleportTo(MAP_ICECROWN_CITADEL_SCENARIO, start->Loc.X, start->Loc.Y, start->Loc.Z, start->Facing * float(M_PI) / 180.0f);
    }

    void Register() override
    {
        OnEffectHitTarget += SpellEffectFn(spell_dk_launch_the_blades_of_the_fallen_prince_scenario::HandleDummy, EFFECT_0, SPELL_EFFECT_DUMMY);
    }
};

enum AcherusHallOpeningData
{
    QUEST_KEEPING_YOUR_EDGE                 = 39757,
    QUEST_ADVANCED_RUNECARVING              = 39761,

    NPC_TELEPORTER_BUNNY                    = 104848, // Keeping Your Edge: "Take the teleporter to the second level of Acherus"

    SPELL_TELEPORT_TO_BOTTOM                = 185453,
    SPELL_TELEPORT_TO_MIDDLE                = 185454
};

// Acherus' teleporters work by stepping on them. Up: the light on the hall's deck. Going up credits Keeping Your Edge
struct at_acherus_hall_teleporter_up : AreaTriggerAI
{
    using AreaTriggerAI::AreaTriggerAI;

    void OnUnitEnter(Unit* unit) override
    {
        Player* player = unit->ToPlayer();
        if (!player || !player->IsAlive())
            return;

        player->CastSpell(player, SPELL_TELEPORT_TO_MIDDLE, true);
        if (player->GetQuestStatus(QUEST_KEEPING_YOUR_EDGE) == QUEST_STATUS_INCOMPLETE)
            player->KilledMonsterCredit(NPC_TELEPORTER_BUNNY);
    }
};

// Down: the light on the upper floor
struct at_acherus_hall_teleporter_down : AreaTriggerAI
{
    using AreaTriggerAI::AreaTriggerAI;

    void OnUnitEnter(Unit* unit) override
    {
        Player* player = unit->ToPlayer();
        if (player && player->IsAlive())
            player->CastSpell(player, SPELL_TELEPORT_TO_BOTTOM, true);
    }
};

// 245433 - Soul Forge
// Advanced Runecarving has the first trait bought, and the blades have no artifact power when they are won: as at the
// priest's and the demon hunter's forges, the forge gives the first trait's cost to a weapon nothing has been bought for
struct go_acherus_soul_forge : GameObjectAI
{
    go_acherus_soul_forge(GameObject* go) : GameObjectAI(go) { }

    bool OnGossipHello(Player* player) override
    {
        if (player->GetQuestStatus(QUEST_ADVANCED_RUNECARVING) != QUEST_STATUS_INCOMPLETE)
            return false;

        Aura const* artifactAura = player->GetAura(ARTIFACTS_ALL_WEAPONS_GENERAL_WEAPON_EQUIPPED_PASSIVE);
        Item* artifact = artifactAura ? player->GetItemByGuid(artifactAura->GetCastItemGUID()) : nullptr;
        if (!artifact || artifact->GetTotalPurchasedArtifactPowers())
            return false;

        if (GtArtifactLevelXPEntry const* firstTrait = sArtifactLevelXPGameTable.GetRow(1))
        {
            uint64 cost = uint64(firstTrait->XP);
            uint64 artifactPower = artifact->GetUInt64Value(ITEM_FIELD_ARTIFACT_XP);
            if (artifactPower < cost)
                artifact->GiveArtifactXp(cost - artifactPower, nullptr, 0);
        }

        // The forge's window opens as it would
        return false;
    }
};

// Life in Acherus, after a retail recording: who talks, trains, salutes, works and duels
enum AcherusHallLife
{
    NPC_KNIGHT_OF_THE_EBON_BLADE            = 93471,
    NPC_ERICUS_DEATHBRINGER                 = 113916,
    NPC_JANITOR_EDWARDS                     = 93571,
    NPC_MARKSOPP_THE_TIRELESS               = 113870,
    NPC_CORVUS_THE_FORGEMASTER              = 97072,
    NPC_TANJIN                              = 112881,
    NPC_MINERVA_RAVENSORROW_HALL            = 95900,
    NPC_TRAG_HIGHMOUNTAIN_HALL              = 93569,

    SPELL_CARRY_RAG                         = 185132,
    SPELL_BREW_POTIONS                      = 130435,
    SPELL_QUENCH                            = 224730,
    SPELL_DUEL_VICTORY_ACHERUS              = 52994,

    GO_DUEL_FLAG                            = 194306,

    FACTION_ACHERUS_DUEL                    = 2502,

    SAY_DEATHLORD_APPROACHES                = 0,    // Knight of the Ebon Blade
    SAY_AT_THE_FORGE                        = 0,    // Corvus
    WHISPER_DUEL_COUNTDOWN                  = 0,    // four lines, 0 to 3

    ACTION_SALUTE                           = 1,

    CONVERSATION_THE_FOUR_HORSEMEN          = 3194
};

// 39799 - Our Next Move: handed in, the Lich King speaks of the Four Horsemen
class quest_our_next_move_death_knight : public QuestScript
{
public:
    quest_our_next_move_death_knight() : QuestScript("quest_our_next_move_death_knight") { }

    void OnQuestStatusChange(Player* player, Quest const* /*quest*/, QuestStatus /*oldStatus*/, QuestStatus newStatus) override
    {
        if (newStatus == QUEST_STATUS_REWARDED)
            Conversation::CreateConversation(CONVERSATION_THE_FOUR_HORSEMEN, player, *player, player->GetGUID());
    }
};

// Those who stand and talk: a gesture every few seconds. Corvus grumbles at his forge, Tanjin quenches what he forges
struct npc_acherus_hall_talker : ScriptedAI
{
    npc_acherus_hall_talker(Creature* creature) : ScriptedAI(creature) { }

    void JustAppeared() override
    {
        _scheduler.CancelAll();
        switch (me->GetEntry())
        {
            case NPC_CORVUS_THE_FORGEMASTER:
                _scheduler.Schedule(30s, 130s, [this](TaskContext task)
                {
                    Talk(SAY_AT_THE_FORGE);
                    task.Repeat(130s);
                });
                break;
            case NPC_TANJIN:
                _scheduler.Schedule(20s, [this](TaskContext task)
                {
                    DoCastSelf(SPELL_QUENCH);
                    task.Repeat(68s);
                });
                break;
            case NPC_MINERVA_RAVENSORROW_HALL:
            case NPC_TRAG_HIGHMOUNTAIN_HALL:
                _scheduler.Schedule(2s, 8s, [this](TaskContext task)
                {
                    me->HandleEmoteCommand(Trinity::Containers::SelectRandomContainerElement(InConversation));
                    task.Repeat(7s, 9s);
                });
                break;
            default:
                _scheduler.Schedule(2s, 15s, [this](TaskContext task)
                {
                    me->HandleEmoteCommand(Trinity::Containers::SelectRandomContainerElement(AmongKnights));
                    task.Repeat(5s, 15s);
                });
                break;
        }
    }

    void UpdateAI(uint32 diff) override
    {
        _scheduler.Update(diff);
    }

private:
    static constexpr std::array<Emote, 3> AmongKnights = { EMOTE_ONESHOT_TALK, EMOTE_ONESHOT_QUESTION, EMOTE_ONESHOT_POINT };
    static constexpr std::array<Emote, 6> InConversation = { EMOTE_ONESHOT_TALK, EMOTE_ONESHOT_POINT, EMOTE_ONESHOT_YES,
        EMOTE_ONESHOT_EXCLAMATION, EMOTE_ONESHOT_NO, EMOTE_ONESHOT_QUESTION };

    TaskScheduler _scheduler;
};

// The pairs at their weapon practice. On retail they really strike each other, for no damage; here they only swing
struct npc_acherus_hall_sparring : ScriptedAI
{
    npc_acherus_hall_sparring(Creature* creature) : ScriptedAI(creature) { }

    void JustAppeared() override
    {
        ItemTemplate const* weapon = sObjectMgr->GetItemTemplate(me->GetVirtualItemId(0));
        bool const twoHanded = weapon && weapon->GetInventoryType() == INVTYPE_2HWEAPON;
        me->SetEmoteState(twoHanded ? EMOTE_STATE_READY2H : EMOTE_STATE_READY1H);

        _scheduler.CancelAll();
        _scheduler.Schedule(1s, 3s, [this, twoHanded](TaskContext task)
        {
            me->HandleEmoteCommand(twoHanded ? EMOTE_ONESHOT_ATTACK2HTIGHT : EMOTE_ONESHOT_ATTACK1H);
            task.Repeat(2s, 3500ms);
        });
    }

    void UpdateAI(uint32 diff) override
    {
        _scheduler.Update(diff);
    }

private:
    TaskScheduler _scheduler;
};

// The knights at the Death Gate's landing salute the Deathlord
struct npc_acherus_hall_honor_guard : ScriptedAI
{
    npc_acherus_hall_honor_guard(Creature* creature) : ScriptedAI(creature) { }

    void DoAction(int32 action) override
    {
        if (action != ACTION_SALUTE)
            return;

        _scheduler.CancelAll();
        _scheduler.Schedule(2s, 2400ms, [this](TaskContext /*task*/)
        {
            me->HandleEmoteCommand(EMOTE_ONESHOT_SALUTE);
        });
    }

    void UpdateAI(uint32 diff) override
    {
        _scheduler.Update(diff);
    }

private:
    TaskScheduler _scheduler;
};

struct at_acherus_hall_arrival : AreaTriggerAI
{
    using AreaTriggerAI::AreaTriggerAI;

    void OnUnitEnter(Unit* unit) override
    {
        Player* player = unit->ToPlayer();
        if (!player || player->GetClass() != CLASS_DEATH_KNIGHT || _cooldown > 0ms)
            return;

        std::vector<Creature*> knights;
        player->GetCreatureListWithEntryInGrid(knights, NPC_KNIGHT_OF_THE_EBON_BLADE, SaluteRange);
        std::erase_if(knights, [](Creature const* knight) { return knight->GetScriptName() != "npc_acherus_hall_honor_guard"; });
        if (knights.empty())
            return;

        _cooldown = SaluteCooldown;
        knights.front()->AI()->Talk(SAY_DEATHLORD_APPROACHES);
        for (Creature* knight : knights)
            knight->AI()->DoAction(ACTION_SALUTE);
    }

    void OnUpdate(uint32 diff) override
    {
        _cooldown -= std::min(_cooldown, Milliseconds(diff));
    }

private:
    static constexpr float SaluteRange = 50.0f;
    static constexpr Milliseconds SaluteCooldown = 60s;

    Milliseconds _cooldown = 0ms;
};

// Those who make rounds, and what they do where they stop
struct npc_acherus_hall_walker : ScriptedAI
{
    npc_acherus_hall_walker(Creature* creature) : ScriptedAI(creature) { }

    struct Stop
    {
        uint32 Entry;
        Position Where;
        uint32 Spell;
        std::array<Emote, 3> Emotes;
    };

    void WaypointReached(uint32 /*nodeId*/, uint32 /*pathId*/) override
    {
        me->RemoveAurasDueToSpell(SPELL_BREW_POTIONS);
        for (Stop const& stop : Stops)
        {
            if (stop.Entry != me->GetEntry() || me->GetExactDist(stop.Where) > 1.0f)
                continue;

            if (stop.Spell)
                DoCastSelf(stop.Spell);

            Milliseconds when = 500ms;
            for (Emote emote : stop.Emotes)
            {
                if (emote != EMOTE_ONESHOT_NONE)
                    _scheduler.Schedule(when, [this, emote](TaskContext /*task*/) { me->HandleEmoteCommand(emote); });
                when += 1500ms;
            }
            return;
        }
    }

    void WaypointStarted(uint32 /*nodeId*/, uint32 /*pathId*/) override
    {
        me->RemoveAurasDueToSpell(SPELL_BREW_POTIONS);
    }

    void UpdateAI(uint32 diff) override
    {
        _scheduler.Update(diff);
    }

private:
    static constexpr Emote None = EMOTE_ONESHOT_NONE;
    static constexpr Emote Scrub = EMOTE_ONESHOT_ATTACK_UNARMED;
    static inline std::array<Stop, 8> const Stops =
    {{
        { NPC_ERICUS_DEATHBRINGER, { -1467.945f, 1077.486f, 313.646f }, 0, { EMOTE_ONESHOT_TALK_NO_SHEATHE, None, None } },
        { NPC_ERICUS_DEATHBRINGER, { -1515.792f, 1071.238f, 308.366f }, 0, { EMOTE_ONESHOT_ATTACK1H, EMOTE_ONESHOT_ATTACK_OFF, EMOTE_ONESHOT_ATTACK1H } },
        { NPC_JANITOR_EDWARDS, { -1457.881f, 1044.862f, 313.795f }, SPELL_CARRY_RAG, { None, None, None } },
        { NPC_JANITOR_EDWARDS, { -1534.32f, 1003.31f, 313.787f }, 0, { Scrub, Scrub, None } },
        { NPC_JANITOR_EDWARDS, { -1555.62f, 1079.08f, 313.787f }, 0, { Scrub, Scrub, Scrub } },
        { NPC_JANITOR_EDWARDS, { -1537.84f, 1098.12f, 313.783f }, 0, { Scrub, Scrub, None } },
        { NPC_MARKSOPP_THE_TIRELESS, { -1410.99f, 1173.24f, 319.194f }, 0, { EMOTE_ONESHOT_POINT, None, None } },
        { NPC_MARKSOPP_THE_TIRELESS, { -1441.748f, 1044.975f, 313.7f }, SPELL_BREW_POTIONS, { None, None, None } }
    }};

    TaskScheduler _scheduler;
};

// 113094 - Knight of the Ebon Blade: "Sounds good, prepare yourself!" A friendly duel, to the last point of health of either
struct npc_acherus_hall_duelist : ScriptedAI
{
    npc_acherus_hall_duelist(Creature* creature) : ScriptedAI(creature) { }

    void JustAppeared() override
    {
        _scheduler.CancelAll();
        _over = false;
        _opponent.Clear();
        me->SetImmuneToPC(false);
        me->SetImmuneToNPC(false);
        me->SetNpcFlag(UNIT_NPC_FLAG_GOSSIP);
    }

    bool OnGossipSelect(Player* player, uint32 /*menuId*/, uint32 /*gossipListId*/) override
    {
        CloseGossipMenuFor(player);
        if (!_opponent.IsEmpty() || player->IsInCombat())
            return true;

        _opponent = player->GetGUID();
        me->RemoveNpcFlag(UNIT_NPC_FLAG_GOSSIP);
        me->SetFacingToObject(player);
        if (GameObject* flag = me->SummonGameObject(GO_DUEL_FLAG, me->GetNearPosition(3.0f, -float(M_PI_2)), QuaternionData(), 70s))
            _flag = flag->GetGUID();

        _scheduler.Schedule(1200ms, [this](TaskContext /*task*/)
        {
            me->HandleEmoteCommand(EMOTE_ONESHOT_POINT_NO_SHEATHE);
        });
        _scheduler.Schedule(5s, [this](TaskContext task)
        {
            uint8 const line = uint8(task.GetRepeatCounter());
            Player* opponent = GetOpponent();
            if (!opponent)
            {
                StandDown();
                return;
            }

            if (line < 4)
            {
                Talk(WHISPER_DUEL_COUNTDOWN + line, opponent);
                task.Repeat(1200ms);
                return;
            }

            me->SetFaction(FACTION_ACHERUS_DUEL);
            me->SetImmuneToNPC(true);
            AttackStart(opponent);
        });
        return true;
    }

    // Nobody helps, and nobody dies
    void DamageTaken(Unit* attacker, uint32& damage, DamageEffectType /*damageType*/, SpellInfo const* /*spellInfo*/) override
    {
        if (!attacker || attacker->GetCharmerOrOwnerOrOwnGUID() != _opponent || _over)
        {
            damage = 0;
            return;
        }

        if (damage >= me->GetHealth())
        {
            damage = me->GetHealth() - 1;
            End(true);
        }
    }

    void DamageDealt(Unit* victim, uint32& damage, DamageEffectType /*damageType*/) override
    {
        if (victim->GetGUID() != _opponent || damage < victim->GetHealth())
            return;

        damage = victim->GetHealth() - 1;
        End(false);
    }

    void EnterEvadeMode(EvadeReason /*why*/) override
    {
        if (!_opponent.IsEmpty() && !_over)
            StandDown();
    }

    void UpdateAI(uint32 diff) override
    {
        _scheduler.Update(diff);
        if (_over || !UpdateVictim())
            return;

        if (me->GetDistance(me->GetHomePosition()) > DuelRange || !GetOpponent())
            StandDown();
    }

private:
    static constexpr float DuelRange = 40.0f;

    Player* GetOpponent() const
    {
        Player* opponent = ObjectAccessor::GetPlayer(*me, _opponent);
        return opponent && opponent->IsAlive() && me->IsWithinDist(opponent, DuelRange) ? opponent : nullptr;
    }

    // Called from within a blow: what ends the fight waits for the blow to be over
    void End(bool won)
    {
        if (_over)
            return;

        _over = true;
        _scheduler.CancelAll();
        _scheduler.Schedule(1ms, [this, won](TaskContext task)
        {
            LeaveCombat();
            if (!won)
            {
                StandDown();
                return;
            }

            if (Player* opponent = ObjectAccessor::GetPlayer(*me, _opponent))
                me->CastSpell(opponent, SPELL_DUEL_VICTORY_ACHERUS, true);

            task.Schedule(2500ms, [this](TaskContext /*task*/) { me->HandleEmoteCommand(EMOTE_ONESHOT_BEG); });
            task.Schedule(7700ms, [this](TaskContext /*task*/) { me->DespawnOrUnsummon(0s, 43s); });
        });
    }

    void LeaveCombat()
    {
        me->RestoreFaction();
        me->SetImmuneToPC(true);
        me->RemoveAllAuras();
        EngagementOver();
        me->CombatStop(true);
        if (Player* opponent = ObjectAccessor::GetPlayer(*me, _opponent))
            opponent->AttackStop();
        me->SetSheath(SHEATH_STATE_UNARMED);
        if (GameObject* flag = ObjectAccessor::GetGameObject(*me, _flag))
            flag->Delete();
        _flag.Clear();
    }

    // The duel is off, or the knight has won it: back to the place, ready for the next one
    void StandDown()
    {
        _scheduler.CancelAll();
        LeaveCombat();
        _over = false;
        _opponent.Clear();
        me->SetImmuneToPC(false);
        me->SetImmuneToNPC(false);
        me->SetFullHealth();
        me->SetNpcFlag(UNIT_NPC_FLAG_GOSSIP);
        me->GetMotionMaster()->MoveTargetedHome();
    }

    TaskScheduler _scheduler;
    ObjectGuid _opponent;
    ObjectGuid _flag;
    bool _over = false;
};

// Return of the Four Horsemen and what follows it: Mograine's doubts, Thassarian's word in Durotar, and each champion's as
// they join. The Firstborn Rises also has a button, see below
enum ReturnOfTheFourHorsemen
{
    QUEST_RETURN_OF_THE_FOUR_HORSEMEN   = 42449,
    QUEST_THE_FIRSTBORN_RISES           = 42484,
    QUEST_CHAMPION_THASSARIAN           = 39816,
    QUEST_CHAMPION_NAZGRIM              = 39818,

    CONVERSATION_MOGRAINES_DOUBTS       = 3223,
    CONVERSATION_IT_IS_TIME             = 2314,
    CONVERSATION_NAZGRIM_RISES          = 2315,
    CONVERSATION_THASSARIAN_JOINS       = 3769,
    CONVERSATION_NAZGRIM_JOINS          = 3770,

    ACTOR_NAZGRIM_RAISED                = 53303,
    ACTOR_INDEX_NAZGRIM_RAISED          = 1,

    NPC_NAZGRIM_RAISED                  = 107602,

    SPELL_RAISE_HORSEMAN_AURA           = 213932,
    SPELL_SHADOWY_GHOST_VISUAL          = 211179,
    SPELL_RAISE_HORSEMAN_FROST_AURA     = 213920,
    SPELL_NAZGRIM_DEATH_GATE            = 220016,

    ANIM_KIT_NAZGRIM_KNEELS             = 5081,

    NPC_DARK_SUMMONER_MAROGH            = 106435,
    NPC_PACK_OF_GHOULS                  = 106388,
    SAY_THE_GHOULS_ARE_READY            = 0,
    PATH_OUT_OF_THE_HOLD                = 1220700100
};

static Position const NazgrimRaiseSpot = { 1178.2f, -4467.633f, 21.3445f, 1.0996f };
static constexpr float NazgrimRaiseRange = 5.0f;

class quest_return_of_the_four_horsemen_talks : public QuestScript
{
public:
    quest_return_of_the_four_horsemen_talks() : QuestScript("quest_return_of_the_four_horsemen_talks") { }

    void OnQuestStatusChange(Player* player, Quest const* quest, QuestStatus oldStatus, QuestStatus newStatus) override
    {
        bool const accepted = oldStatus == QUEST_STATUS_NONE && newStatus == QUEST_STATUS_INCOMPLETE;
        bool const rewarded = newStatus == QUEST_STATUS_REWARDED;
        switch (quest->GetQuestId())
        {
            case QUEST_RETURN_OF_THE_FOUR_HORSEMEN:
                // it has no objective, so it is complete as soon as it is taken
                if (oldStatus == QUEST_STATUS_NONE && (newStatus == QUEST_STATUS_INCOMPLETE || newStatus == QUEST_STATUS_COMPLETE))
                    Speak(player, CONVERSATION_MOGRAINES_DOUBTS);
                break;
            case QUEST_THE_FIRSTBORN_RISES:
                if (accepted)
                    Speak(player, CONVERSATION_IT_IS_TIME);
                // Who takes the quest while standing on the spot does not enter it any more
                if (newStatus != QUEST_STATUS_INCOMPLETE)
                    player->RemoveAurasDueToSpell(SPELL_RAISE_HORSEMAN_AURA);
                else if (player->GetMapId() == 1 && player->GetExactDist(NazgrimRaiseSpot) <= NazgrimRaiseRange)
                    player->CastSpell(player, SPELL_RAISE_HORSEMAN_AURA, true);
                break;
            case QUEST_CHAMPION_THASSARIAN:
                if (rewarded)
                    Speak(player, CONVERSATION_THASSARIAN_JOINS);
                break;
            case QUEST_CHAMPION_NAZGRIM:
                if (rewarded)
                    Speak(player, CONVERSATION_NAZGRIM_JOINS);
                break;
            default:
                break;
        }
    }

private:
    static void Speak(Player* player, uint32 conversationId)
    {
        Conversation::CreateConversation(conversationId, player, *player, player->GetGUID());
    }
};

// The Firstborn Rises (42484), in Durotar, after a retail recording. Raise Horseman - Aura (213932) puts 213614 on the override
// bar, only at the rock Nazgrim rises beside; 213614 force-casts the 10 s Raise Horseman (213633), which summons an unseen
// carrier (107597) below the ground and gives the credit (213679). Nazgrim rides it up on his knees, held there by an anim
// kit, talks with Thassarian, opens a Death Gate and walks into it
struct at_the_firstborn_rises_raise_spot : AreaTriggerAI
{
    using AreaTriggerAI::AreaTriggerAI;

    void OnUnitEnter(Unit* unit) override
    {
        Player* player = unit->ToPlayer();
        if (player && player->GetQuestStatus(QUEST_THE_FIRSTBORN_RISES) == QUEST_STATUS_INCOMPLETE)
            player->CastSpell(player, SPELL_RAISE_HORSEMAN_AURA, true);
    }

    void OnUnitExit(Unit* unit) override
    {
        unit->RemoveAurasDueToSpell(SPELL_RAISE_HORSEMAN_AURA);
    }
};

// 107597 - Nazgrim Vehicle
struct npc_the_firstborn_rises_anchor : public ScriptedAI
{
    npc_the_firstborn_rises_anchor(Creature* creature) : ScriptedAI(creature) { }

    void IsSummonedBy(WorldObject* summoner) override
    {
        Player* raiser = summoner->ToPlayer();
        if (!raiser)
        {
            me->DespawnOrUnsummon();
            return;
        }

        me->SetFloating(true);

        // Only the player who raised him sees and hears it: another may be raising theirs
        Creature* nazgrim = me->SummonCreature(NPC_NAZGRIM_RAISED, me->GetPosition(), TEMPSUMMON_MANUAL_DESPAWN, 0s, 0, 0, raiser->GetGUID());
        if (!nazgrim)
        {
            me->DespawnOrUnsummon();
            return;
        }

        _nazgrimGuid = nazgrim->GetGUID();
        nazgrim->SetReactState(REACT_PASSIVE);
        nazgrim->EnterVehicle(me, 0);
        nazgrim->CastSpell(nazgrim, SPELL_SHADOWY_GHOST_VISUAL, true);
        nazgrim->CastSpell(nazgrim, SPELL_RAISE_HORSEMAN_FROST_AURA, true);
        nazgrim->SetAIAnimKitId(ANIM_KIT_NAZGRIM_KNEELS);

        if (Conversation* conversation = Conversation::CreateConversation(CONVERSATION_NAZGRIM_RISES, raiser, *raiser, raiser->GetGUID(), nullptr, false))
        {
            conversation->AddActor(ACTOR_NAZGRIM_RAISED, ACTOR_INDEX_NAZGRIM_RAISED, nazgrim->GetGUID());
            if (!conversation->Start())
                delete conversation;
        }

        me->GetMotionMaster()->LaunchMoveSpline([](Movement::MoveSplineInit& init)
        {
            init.MoveTo(NazgrimRaiseSpot.GetPositionX(), NazgrimRaiseSpot.GetPositionY(), 21.317f, false);
            init.SetFacing(NazgrimRaiseSpot.GetOrientation());
            init.SetFly();
            init.SetVelocity(0.5f);
        });

        _scheduler.Schedule(6500ms, [this](TaskContext /*task*/)
        {
            if (Creature* nazgrim = GetNazgrim())
                nazgrim->ExitVehicle(&NazgrimRaiseSpot);
        });
        _scheduler.Schedule(24300ms, [this](TaskContext /*task*/)
        {
            if (Creature* nazgrim = GetNazgrim())
                nazgrim->SetAIAnimKitId(0);
        });
        // 4 s to cast; the gate stands three yards ahead of him for 20 s and leads to Acherus
        _scheduler.Schedule(30400ms, [this](TaskContext /*task*/)
        {
            if (Creature* nazgrim = GetNazgrim())
                nazgrim->CastSpell(nazgrim, SPELL_NAZGRIM_DEATH_GATE);
        });
        _scheduler.Schedule(35300ms, [this](TaskContext /*task*/)
        {
            if (Creature* nazgrim = GetNazgrim())
                nazgrim->GetMotionMaster()->LaunchMoveSpline([](Movement::MoveSplineInit& init)
                {
                    init.MoveTo(1179.3142f, -4465.6406f, 21.3468f, false);
                    init.SetWalk(true);
                    init.SetVelocity(1.25f);
                });
        });
        _scheduler.Schedule(37100ms, [this](TaskContext /*task*/)
        {
            if (Creature* nazgrim = GetNazgrim())
                nazgrim->DespawnOrUnsummon();
            me->DespawnOrUnsummon();
        });
    }

    void UpdateAI(uint32 diff) override
    {
        _scheduler.Update(diff);
    }

private:
    Creature* GetNazgrim() const { return ObjectAccessor::GetCreature(*me, _nazgrimGuid); }

    TaskScheduler _scheduler;
    ObjectGuid _nazgrimGuid;
};

// 219802 - Build Troop - Death Knight - Ghouls Tutorial
// The finished pack is picked up: three ghouls stand round Marogh, for the player alone, and then run out of the hold.
// The spell's own summons (219154 to 219156) have no places in our data
class spell_dk_recruiting_the_troops_ghouls : public SpellScript
{
    void HandleScript(SpellEffIndex /*effIndex*/)
    {
        Player* player = GetHitPlayer();
        Creature* marogh = player ? player->FindNearestCreature(NPC_DARK_SUMMONER_MAROGH, 40.0f) : nullptr;
        if (!marogh)
            return;

        marogh->AI()->Talk(SAY_THE_GHOULS_ARE_READY, player);

        static Position const places[] =
        {
            { -1579.1354f, 1090.1997f, 270.1172f, 1.0009f },
            { -1573.2274f, 1091.7257f, 270.1270f, 2.8282f },
            { -1575.2830f, 1097.5122f, 270.1359f, 4.2862f }
        };
        for (Position const& place : places)
            player->SummonCreature(NPC_PACK_OF_GHOULS, place, TEMPSUMMON_TIMED_DESPAWN, 30s, 0, 0, player->GetGUID());
    }

    void Register() override
    {
        OnEffectHitTarget += SpellEffectFn(spell_dk_recruiting_the_troops_ghouls::HandleScript, EFFECT_0, SPELL_EFFECT_SCRIPT_EFFECT);
    }
};

// 106388 - Pack of Ghouls
struct npc_acherus_pack_of_ghouls : ScriptedAI
{
    npc_acherus_pack_of_ghouls(Creature* creature) : ScriptedAI(creature) { }

    void JustAppeared() override
    {
        me->HandleEmoteCommand(EMOTE_ONESHOT_EAT);
        _scheduler.Schedule(5500ms, [this](TaskContext /*task*/)
        {
            me->GetMotionMaster()->MovePath(PATH_OUT_OF_THE_HOLD, false);
        });
    }

    void WaypointPathEnded(uint32 /*nodeId*/, uint32 pathId) override
    {
        if (pathId == PATH_OUT_OF_THE_HOLD)
            me->DespawnOrUnsummon();
    }

    void UpdateAI(uint32 diff) override
    {
        _scheduler.Update(diff);
    }

private:
    TaskScheduler _scheduler;
};

// Spread the Word (43265): its objective is a kill credit for the tutorial mission (1210, Nazgrim sent to Dalaran), which
// nothing in the data gives; it is given when the mission succeeds, as the objective reads ("Complete the mission")
enum DeathKnightCampaignMissions
{
    MISSION_SPREAD_THE_WORD         = 1210,
    NPC_SENT_ON_TUTORIAL_MISSION    = 105479,
    QUEST_SPREAD_THE_WORD           = 43265,
    QUEST_TROOPS_IN_THE_FIELD       = 43267, // mission 1211, credited by the core (SucceedGarrisonMission)
    QUEST_SALANAR_THE_HORSEMAN      = 43539  // mission 1259, the same
};

class player_dk_campaign_tutorial_missions : public PlayerScript
{
public:
    player_dk_campaign_tutorial_missions() : PlayerScript("player_dk_campaign_tutorial_missions", { PLAYERHOOK_ON_CLASS_HALL_MISSION_SUCCEED, PLAYERHOOK_ON_QUEST_STATUS_CHANGE }) { }

    // Each tutorial mission's condition is met on accepting its quest; offer it now rather than at the next once-a-minute
    // look
    void OnQuestStatusChange(Player* player, uint32 questId) override
    {
        if (questId != QUEST_SPREAD_THE_WORD && questId != QUEST_TROOPS_IN_THE_FIELD && questId != QUEST_SALANAR_THE_HORSEMAN)
            return;

        if (player->GetQuestStatus(questId) != QUEST_STATUS_INCOMPLETE)
            return;

        if (ClassHall* classHall = player->GetClassHall())
            classHall->GetMissions().OfferMissions(true);
    }

    void OnClassHallMissionSucceed(Player* player, uint32 garrMissionId) override
    {
        if (garrMissionId == MISSION_SPREAD_THE_WORD)
            player->KilledMonsterCredit(NPC_SENT_ON_TUTORIAL_MISSION);
    }
};

void AddSC_orderhall_death_knight()
{
    // Quests
    new quest_the_call_of_icecrown();
    new player_dk_the_call_of_icecrown();

    // Playerchoice
    new playerchoice_the_pact_of_necessity();

    // Scenes
    new scene_dk_the_blades_of_the_fallen_prince();

    // Events
    new event_dk_the_blades_of_the_fallen_prince_scene_end();

    // Spellscripts
    RegisterSpellScript(spell_dk_force_specialization);
    RegisterSpellScript(spell_dk_artifacts_choice_reward);
    RegisterSpellScript(spell_dk_the_call_of_icecrown_death_gate);
    RegisterSpellScript(spell_dk_launch_the_blades_of_the_fallen_prince_scenario);
    RegisterAreaTriggerAI(at_acherus_hall_teleporter_up);
    RegisterAreaTriggerAI(at_acherus_hall_teleporter_down);
    RegisterAreaTriggerAI(at_acherus_hall_arrival);
    RegisterGameObjectAI(go_acherus_soul_forge);
    RegisterCreatureAI(npc_dk_the_call_of_icecrown_death_gate);
    new quest_our_next_move_death_knight();
    RegisterCreatureAI(npc_acherus_hall_talker);
    RegisterCreatureAI(npc_acherus_hall_sparring);
    RegisterCreatureAI(npc_acherus_hall_honor_guard);
    RegisterCreatureAI(npc_acherus_hall_walker);
    RegisterCreatureAI(npc_acherus_hall_duelist);
    new player_dk_campaign_tutorial_missions();
    new quest_return_of_the_four_horsemen_talks();
    RegisterAreaTriggerAI(at_the_firstborn_rises_raise_spot);
    RegisterCreatureAI(npc_the_firstborn_rises_anchor);
    RegisterSpellScript(spell_dk_recruiting_the_troops_ghouls);
    RegisterCreatureAI(npc_acherus_pack_of_ghouls);
}
