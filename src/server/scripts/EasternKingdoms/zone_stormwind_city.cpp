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

#include "AreaTrigger.h"
#include "AreaTriggerAI.h"
#include "Conversation.h"
#include "ConversationAI.h"
#include "CreatureAIImpl.h"
#include "GameTime.h"
#include "MotionMaster.h"
#include "MoveSplineInit.h"
#include "ObjectAccessor.h"
#include "ObjectMgr.h"
#include "PhasingHandler.h"
#include "Player.h"
#include "ScriptMgr.h"
#include "ScriptedCreature.h"
#include "ScriptedGossip.h"
#include "CrossPartitionGuard.h"
#include "Spell.h"
#include "SpellScript.h"
#include "TaskScheduler.h"
#include "TemporarySummon.h"
#include "Vehicle.h"

namespace Scripts::EasternKingdoms::StormwindCity
{
namespace Spells
{
    // The King's Command
    static constexpr uint32 MOPAllianceIntroMoviePlay = 130805;
    static constexpr uint32 FadeToBlack               = 130411;

    // The Mission
    static constexpr uint32 TeleportPrep              = 130832;
    static constexpr uint32 TeleportTimer             = 132032;
    static constexpr uint32 TheMissionTeleportPlayer  = 130321;
}

// 130804 - The King's Command Movie Aura
class spell_the_kings_command_movie_aura : public SpellScript
{
    bool Validate(SpellInfo const* /*spellInfo*/) override
    {
        return ValidateSpellInfo({
            Spells::FadeToBlack
        });
    }

    void HandleHitTarget(SpellEffIndex /*effIndex*/) const
    {
        GetHitUnit()->CastSpell(nullptr, Spells::FadeToBlack, CastSpellExtraArgsInit{
            .TriggerFlags = TRIGGERED_IGNORE_CAST_IN_PROGRESS | TRIGGERED_DONT_REPORT_CAST_ERROR,
            .TriggeringSpell = GetSpell()
        });
    }

    void Register() override
    {
        OnEffectHitTarget += SpellEffectFn(spell_the_kings_command_movie_aura::HandleHitTarget, EFFECT_0, SPELL_EFFECT_APPLY_AURA);
    }
};

// 130804 - The King's Command Movie Aura
class spell_the_kings_command_movie_aura_aura : public AuraScript
{
    bool Validate(SpellInfo const* /*spellInfo*/) override
    {
        return ValidateSpellInfo({
            Spells::MOPAllianceIntroMoviePlay
        });
    }

    void HandleAfterEffectRemove(AuraEffect const* /*aurEff*/, AuraEffectHandleModes /*mode*/) const
    {
        GetTarget()->CastSpell(nullptr, Spells::MOPAllianceIntroMoviePlay, CastSpellExtraArgsInit{
            .TriggerFlags = TRIGGERED_IGNORE_CAST_IN_PROGRESS | TRIGGERED_DONT_REPORT_CAST_ERROR
        });
    }

    void Register() override
    {
        AfterEffectRemove += AuraEffectRemoveFn(spell_the_kings_command_movie_aura_aura::HandleAfterEffectRemove, EFFECT_0, SPELL_AURA_DUMMY, AURA_EFFECT_HANDLE_REAL);
    }
};

// 140885 - Admiral Rogers Script Effect
class spell_admiral_rogers_script_effect : public SpellScript
{
    bool Validate(SpellInfo const* /*spellInfo*/) override
    {
        return ValidateSpellInfo({
            Spells::TeleportPrep
        });
    }

    void HandleHitTarget(SpellEffIndex /*effIndex*/) const
    {
        GetHitUnit()->CastSpell(nullptr, Spells::TeleportPrep, CastSpellExtraArgsInit{
            .TriggerFlags = TRIGGERED_IGNORE_CAST_IN_PROGRESS | TRIGGERED_DONT_REPORT_CAST_ERROR,
            .TriggeringSpell = GetSpell()
        });
    }

    void Register() override
    {
        OnEffectHitTarget += SpellEffectFn(spell_admiral_rogers_script_effect::HandleHitTarget, EFFECT_0, SPELL_EFFECT_SCRIPT_EFFECT);
    }
};

// 130832 - Teleport Prep
class spell_teleport_prep_alliance : public SpellScript
{
    bool Validate(SpellInfo const* /*spellInfo*/) override
    {
        return ValidateSpellInfo({
            Spells::TeleportTimer
        });
    }

    void HandleHitTarget(SpellEffIndex /*effIndex*/) const
    {
        Unit* hitUnit = GetHitUnit();

        hitUnit->CancelMountAura();
        hitUnit->CastSpell(nullptr, Spells::TeleportTimer, CastSpellExtraArgsInit{
            .TriggerFlags = TRIGGERED_IGNORE_CAST_IN_PROGRESS | TRIGGERED_DONT_REPORT_CAST_ERROR,
            .TriggeringSpell = GetSpell()
        });
    }

    void Register() override
    {
        OnEffectHitTarget += SpellEffectFn(spell_teleport_prep_alliance::HandleHitTarget, EFFECT_0, SPELL_EFFECT_APPLY_AURA);
    }
};

// 132032 - Teleport Timer
class spell_teleport_timer_alliance : public AuraScript
{
    bool Validate(SpellInfo const* /*spellInfo*/) override
    {
        return ValidateSpellInfo({
            Spells::TheMissionTeleportPlayer
        });
    }

    void HandleAfterEffectRemove(AuraEffect const* /*aurEff*/, AuraEffectHandleModes /*mode*/) const
    {
        Unit* target = GetTarget();

        target->CancelTravelShapeshiftForm();
        target->CastSpell(nullptr, Spells::TheMissionTeleportPlayer, CastSpellExtraArgsInit{
            .TriggerFlags = TRIGGERED_IGNORE_CAST_IN_PROGRESS | TRIGGERED_DONT_REPORT_CAST_ERROR
        });
    }

    void Register() override
    {
        AfterEffectRemove += AuraEffectRemoveFn(spell_teleport_timer_alliance::HandleAfterEffectRemove, EFFECT_0, SPELL_AURA_DUMMY, AURA_EFFECT_HANDLE_REAL);
    }
};

// The Alliance demon hunter's arrival in Stormwind, after Illidari, We Are Leaving
enum DemonHunterArrivalData
{
    QUEST_THE_CALL_OF_WAR                   = 39691,
    QUEST_SECOND_SIGHT                      = 44471,
    QUEST_DEMONS_AMONG_THEM                 = 44463,
    QUEST_A_WEAPON_OF_THE_ALLIANCE          = 44473,

    OBJECTIVE_WARN_ANDUIN_WRYNN             = 286650,

    NPC_JACE_DARKWEAVER_THRONE_ROOM         = 102585,
    NPC_USED_SPECTRAL_SIGHT_CREDIT          = 102563,
    NPC_FELBLADE_ASSASSIN                   = 100993,

    SPELL_SPECTRAL_SIGHT                    = 188501,
    SPELL_SPEAK_WITH_JACE_CREDIT            = 199046,
    // Conversation 1197: "Watch out! Demons walk among us!"
    SPELL_SECOND_SIGHT_CONVERSATION         = 202620,
    // Scene 1474, from The Call of War done until the demons attack (scene 1456)
    SPELL_THE_FALLEN_LION_SCENE             = 227899,
    SPELL_DEMON_ATTACK_CLIENT_SCENE         = 226847,

    // Malfurion, Tyrande, the player and Anduin, when Demons Among Them is taken
    CONVERSATION_DEMONS_AMONG_THEM_ACCEPT   = 3053,
    // The player, Velen, Tyrande and Mekkatorque, when it is turned in
    CONVERSATION_DEMONS_AMONG_THEM_REWARD   = 3256,
    // Khadgar calls the player to Dalaran (a talking head), when A Weapon of the Alliance is turned in
    CONVERSATION_A_WEAPON_OF_THE_ALLIANCE   = 3827,

    AREA_STORMWIND_KEEP                     = 6292,

    SAY_FELBLADE_ASSASSIN_ATTACK            = 0
};

// gossip_menu_option 19176/1, "This cannot wait. There are demons among your ranks. Let me show you."
static constexpr uint32 GOSSIP_MENU_ANDUIN_DEMONS_AMONG_THEM = 19176;
static constexpr uint32 GOSSIP_OPTION_DEMONS_AMONG_YOUR_RANKS = 1;
// The throne room's floor; the areatrigger's sphere also reaches the hall below it
static constexpr float ThroneRoomFloorMinZ = 150.0f;
// How close the warning player must come before a Felblade Assassin turns on them, and how often it looks
static constexpr float FelbladeAssassinAggroRange = 15.0f;
static constexpr Milliseconds FelbladeAssassinLookInterval = 1s;

// Demons Among Us, the same demons for everyone but the demon hunter: Jace comes to the throne room after The Fallen
// Lion, and reveals them at the player's word
enum DemonsAmongUsData
{
    QUEST_DEMONS_AMONG_US                   = 40593,

    OBJECTIVE_LEARN_WHAT_JACE_KNOWS         = 285798,

    NPC_JACE_DARKWEAVER_STANDING            = 100675,
    NPC_STORMWIND_ROYAL_GUARD               = 100449,

    // The Fallen Lion's reward: the aura lasts as long as the Jace it summons
    SPELL_SUMMON_JACE_DARKWEAVER            = 200891,
    // Scene 1445: the demons show themselves, Jace and Malfurion call out, the portal opens
    SPELL_REVEAL_THE_ENEMY_SCENE            = 225500,
    // The Felblade Assassin's channel, and the blows it is made of
    SPELL_UNWAVERING_ASSAULT                = 225207,
    SPELL_UNWAVERING_ASSAULT_DAMAGE         = 225208,
    // The leaders in the battle
    SPELL_AYSA_FISTS_OF_FURY                = 165144,
    SPELL_FALSTAD_STORMHAMMER               = 226992,
    SPELL_JACE_BLADE_DANCE                  = 222938,
    SPELL_LEADER_MOONFIRE                   = 15798,
    SPELL_MALFURION_STARFIRE                = 78907,
    SPELL_MOIRA_MIND_BLAST                  = 84825,
    SPELL_MOIRA_MIND_FLAY                   = 203037,
    SPELL_MURADIN_AVATAR                    = 19135,
    SPELL_TYRANDE_SHOOT                     = 224681,
    SPELL_VELEN_HOLY_FIRE                   = 17140,
    SPELL_VELEN_HOLY_SMITE                  = 9734,

    SAY_JACE_SAY_THE_WORD                   = 1,

    // Also played, with the player in Jace's place, for the demon hunter
    CONVERSATION_ILLIDARI_AMONG_US          = 3053,

    EVENT_JACE_ARRIVAL_ENDS                 = 1
};

static constexpr Position JaceInFrontOfTheThrone = { -8369.80f, 240.32f, 155.39f, 5.39f };

static bool HasObjectiveDoneInLog(Player const* player, uint32 questId, uint32 objectiveId)
{
    return player->GetQuestStatus(questId) == QUEST_STATUS_INCOMPLETE && player->IsQuestObjectiveComplete(questId, objectiveId);
}

static bool HasRevealedFelbladeAssassins(Player const* player)
{
    return HasObjectiveDoneInLog(player, QUEST_DEMONS_AMONG_THEM, OBJECTIVE_WARN_ANDUIN_WRYNN);
}

// The credit shows the player the Felblade Assassins spread through the Keep; the nearest one turns on them
static void RevealFelbladeAssassins(Creature* revealer, Player* player)
{
    player->CastSpell(player, SPELL_SPEAK_WITH_JACE_CREDIT, true);

    if (Creature* assassin = revealer->FindNearestCreature(NPC_FELBLADE_ASSASSIN, 40.0f))
    {
        assassin->AI()->Talk(SAY_FELBLADE_ASSASSIN_ATTACK, player);
        assassin->AI()->AttackStart(player);
    }
}

// Stormwind's map can be split into partitions that update on threads of their own. `action(a, b)` runs at once when
// this thread may touch both objects, otherwise when none is updating, with both found again by their guids (and not at
// all if either has left the world by then). The action captures values only.
template <typename Action>
static void DoWithPair(WorldObject* a, WorldObject* b, Action action)
{
    if (!Trinity::MapPartitioning::GuardAndDeferCrossPartitionPair(a->GetMap(), a, b, false, action))
        action(a, b);
}

// The Fallen Lion, after the Broken Shore: Genn sends the player off from the gunship; in the throne room the court
// mourns Varian, and when the player gives Anduin the letter it holds council. The conversations, their timing and the
// flight are those of a retail sniff (12.1.7.71586), checked against the 7.3.5 client data.
enum TheFallenLionData
{
    QUEST_THE_FALLEN_LION                   = 40517,

    OBJECTIVE_LISTEN_TO_KING_ANDUIN         = 280850,

    NPC_HEAR_LEADERS_MOURNING_CREDIT        = 100454,

    NPC_JAINA_PROUDMOORE_COURT              = 100428,
    NPC_ANDUIN_WRYNN_COURT                  = 100429,
    NPC_MURADIN_BRONZEBEARD_COURT           = 100454,
    NPC_MALFURION_STORMRAGE_COURT           = 100457,
    NPC_TYRANDE_WHISPERWIND_COURT           = 100458,
    NPC_PROPHET_VELEN_COURT                 = 100460,
    NPC_GELBIN_MEKKATORQUE_COURT            = 100471,

    ITEM_LETTER_TO_ANDUIN                   = 132251,

    // 120 s; marks a player who has heard the court mourn, so entering again does not start it over
    SPELL_PLAYER_HEARD_LEADERS_MOURNING     = 200102,
    SPELL_PLAYER_LISTENING_TO_LEADERS       = 202552,
    // Counts the letter and removes SPELL_PLAYER_LISTENING_TO_LEADERS
    SPELL_LISTEN_TO_KING_ANDUIN_CREDIT      = 198244,

    // Jaina's leave
    SPELL_COSMETIC_TELEPORT                 = 199497,
    SPELL_INVISIBLE_MAN_TRANSFORM           = 187027,

    CONVERSATION_GENN_SEND_OFF              = 782,
    CONVERSATION_LEADERS_COUNCIL            = 787,
    CONVERSATION_LEADERS_MOURNING           = 926,
    CONVERSATION_TESS_AND_CROWLEY_RAGE      = 1076,
    CONVERSATION_TESS_AND_CROWLEY_THE_KEEP  = 1077,
    CONVERSATION_TESS_AND_CROWLEY_VENGEANCE = 3042,

    GOSSIP_MENU_LETTER_TO_ANDUIN            = 19075,

    // The optional-looking "Ride a gryphon to Stormwind Keep" has no optional flag, and the letter's objective is
    // sequenced after it: the ride is part of the quest
    NPC_GILNEAN_GRYPHON_RIDE_CREDIT         = 100696,
    NPC_TESS_GREYMANE_FLYING                = 101820,
    NPC_LORNA_CROWLEY_FLYING                = 101822,

    DISPLAY_GILNEAN_ARMORED_GRYPHON         = 34881,

    POINT_GILNEAN_GRYPHON_THE_KEEP          = 1,

    EVENT_GILNEAN_GRYPHON_TAKE_OFF          = 1
};

// From the letter to the first line of the council, and from there to the credit
static constexpr Milliseconds LeadersCouncilDelay = 3230ms;
static constexpr Milliseconds LeadersCouncilCreditDelay = 91400ms;
// The mark has no duration of its own: one left behind by a player who logs out during the council must run out
static constexpr Milliseconds LeadersCouncilMarkDuration = 100s;

static bool IsListeningToKingAnduin(Player const* player)
{
    return player->GetQuestStatus(QUEST_THE_FALLEN_LION) == QUEST_STATUS_INCOMPLETE
        && !player->IsQuestObjectiveComplete(QUEST_THE_FALLEN_LION, OBJECTIVE_LISTEN_TO_KING_ANDUIN);
}

static constexpr float CourtSearchRange = 60.0f;

// The one everybody sees, or the player's own
static Creature* FindInCourt(Player const* player, uint32 entry, bool personal)
{
    FindCreatureOptions options;
    options.CreatureId = entry;
    if (personal)
        options.PrivateObjectOwnerGuid = player->GetGUID();
    else
        options.IgnorePrivateObjects = true;
    return player->FindNearestCreatureWithOptions(CourtSearchRange, options);
}

// Only this player sees the leader move: a copy of their own takes the place of the one everybody sees
static Creature* SummonPersonalLeader(Player* player, uint32 entry, Milliseconds duration)
{
    if (Creature* previous = FindInCourt(player, entry, true))
        previous->DespawnOrUnsummon();

    Creature* leader = FindInCourt(player, entry, false);
    return leader ? leader->SummonPersonalClone(leader->GetPosition(), TEMPSUMMON_TIMED_DESPAWN, duration, 0, 0, player) : nullptr;
}

static void StartFallenLionCourt(Player* player)
{
    if (!IsListeningToKingAnduin(player) || player->HasAura(SPELL_PLAYER_HEARD_LEADERS_MOURNING)
        || player->HasAura(SPELL_PLAYER_LISTENING_TO_LEADERS))
        return;

    // Retail's spell for it (199400) would let everyone nearby hear it
    player->CastSpell(player, SPELL_PLAYER_HEARD_LEADERS_MOURNING, true);
    Conversation::CreateConversation(CONVERSATION_LEADERS_MOURNING, player, *player, player->GetGUID());
}

// The Call of War: entering the throne room counts (the objective credits Jace Darkweaver); for The Fallen Lion it starts
// the court scene
struct at_the_call_of_war_throne_room : AreaTriggerAI
{
    using AreaTriggerAI::AreaTriggerAI;

    void OnUnitEnter(Unit* unit) override
    {
        Player* player = unit->ToPlayer();
        if (!player || player->GetPositionZ() < ThroneRoomFloorMinZ)
            return;

        if (player->GetQuestStatus(QUEST_THE_CALL_OF_WAR) == QUEST_STATUS_INCOMPLETE)
        {
            player->CastSpell(player, SPELL_THE_FALLEN_LION_SCENE, true);
            player->KilledMonsterCredit(NPC_JACE_DARKWEAVER_THRONE_ROOM);
        }

        StartFallenLionCourt(player);
    }
};

enum TheLegionReturnsData
{
    QUEST_THE_LEGION_RETURNS                = 40519,
    SPELL_LAUNCH_THE_LEGION_RETURNS         = 221136
};

// 40519 - The Legion Returns: offers itself to Alliance players when they log in or reach the level for it.
// Demon hunters come to Stormwind with quests of their own
class player_the_legion_returns : public PlayerScript
{
public:
    player_the_legion_returns() : PlayerScript("player_the_legion_returns") { }

    void OnLogin(Player* player, bool /*firstLogin*/) override
    {
        if (!CanBeOffered(player))
            return;

        // the quest window would be lost behind the loading screen
        player->m_Events.AddEventAtOffset([player] { Offer(player); }, 5s);
    }

    void OnLevelChanged(Player* player, uint8 /*oldLevel*/) override
    {
        Offer(player);
    }

private:
    static bool CanBeOffered(Player* player)
    {
        if (player->GetClass() == CLASS_DEMON_HUNTER)
            return false;

        Quest const* quest = sObjectMgr->GetQuestTemplate(QUEST_THE_LEGION_RETURNS);
        return quest && player->CanTakeQuest(quest, false);
    }

    static void Offer(Player* player)
    {
        if (CanBeOffered(player))
            player->CastSpell(player, SPELL_LAUNCH_THE_LEGION_RETURNS, true);
    }
};

// Second Sight: Spectral Sight used in Stormwind Keep counts
class player_second_sight : public PlayerScript
{
public:
    player_second_sight() : PlayerScript("player_second_sight") { }

    void OnSpellCast(Player* player, Spell* spell, bool /*skipCheck*/) override
    {
        if (spell->GetSpellInfo()->Id == SPELL_SPECTRAL_SIGHT && player->GetAreaId() == AREA_STORMWIND_KEEP
            && player->GetQuestStatus(QUEST_SECOND_SIGHT) == QUEST_STATUS_INCOMPLETE)
        {
            player->KilledMonsterCredit(NPC_USED_SPECTRAL_SIGHT_CREDIT);
            player->CastSpell(player, SPELL_SECOND_SIGHT_CONVERSATION, true);
        }
    }
};

// 100973 - Anduin Wrynn (Demons Among Them): warning him (his menu's option) counts and shows the player the
// Felblade Assassins spread through the Keep; the one in the throne room turns on them
struct npc_demons_among_them_anduin : public ScriptedAI
{
    npc_demons_among_them_anduin(Creature* creature) : ScriptedAI(creature) { }

    bool OnGossipSelect(Player* player, uint32 menuId, uint32 gossipListId) override
    {
        if (menuId != GOSSIP_MENU_ANDUIN_DEMONS_AMONG_THEM
            || player->PlayerTalkClass->GetGossipOptionAction(gossipListId) != GOSSIP_OPTION_DEMONS_AMONG_YOUR_RANKS)
            return false;

        CloseGossipMenuFor(player);
        if (player->GetQuestStatus(QUEST_DEMONS_AMONG_THEM) != QUEST_STATUS_INCOMPLETE)
            return true;

        player->RemoveAurasDueToSpell(SPELL_THE_FALLEN_LION_SCENE);
        player->CastSpell(player, SPELL_DEMON_ATTACK_CLIENT_SCENE, true);
        RevealFelbladeAssassins(me, player);
        return true;
    }
};

// 44463 - Demons Among Them: Malfurion, Tyrande and Anduin speak when it is taken, and Velen, Tyrande and Mekkatorque
// when it is turned in, as on a retail sniff (12.1.7.71586)
class quest_demons_among_them : public QuestScript
{
public:
    quest_demons_among_them() : QuestScript("quest_demons_among_them") { }

    void OnQuestStatusChange(Player* player, Quest const* /*quest*/, QuestStatus oldStatus, QuestStatus newStatus) override
    {
        if (oldStatus == QUEST_STATUS_NONE && newStatus == QUEST_STATUS_INCOMPLETE)
            Conversation::CreateConversation(CONVERSATION_DEMONS_AMONG_THEM_ACCEPT, player, *player, player->GetGUID());
        else if (newStatus == QUEST_STATUS_REWARDED)
            Conversation::CreateConversation(CONVERSATION_DEMONS_AMONG_THEM_REWARD, player, *player, player->GetGUID());
    }
};

// 44473 - A Weapon of the Alliance: Khadgar calls the player to Dalaran when it is turned in
class quest_a_weapon_of_the_alliance : public QuestScript
{
public:
    quest_a_weapon_of_the_alliance() : QuestScript("quest_a_weapon_of_the_alliance") { }

    void OnQuestStatusChange(Player* player, Quest const* /*quest*/, QuestStatus /*oldStatus*/, QuestStatus newStatus) override
    {
        if (newStatus == QUEST_STATUS_REWARDED)
            Conversation::CreateConversation(CONVERSATION_A_WEAPON_OF_THE_ALLIANCE, player, *player, player->GetGUID());
    }
};

struct StormwindConversationActor
{
    uint32 ConversationId;
    int32 ActorId;
    uint32 ActorIdx;
    uint32 CreatureId;
};

// Retail's actor ids and places (the player's are in conversation_actors); Anduin is the one the demon hunter sees here
static constexpr std::array<StormwindConversationActor, 6> StormwindConversationActors =
{{
    { CONVERSATION_DEMONS_AMONG_THEM_ACCEPT, 50660, 0, 100457 },   // Malfurion Stormrage
    { CONVERSATION_DEMONS_AMONG_THEM_ACCEPT, 50402, 1, 100458 },   // Tyrande Whisperwind
    { CONVERSATION_DEMONS_AMONG_THEM_ACCEPT, 50385, 3, 100973 },   // Anduin Wrynn
    { CONVERSATION_DEMONS_AMONG_THEM_REWARD, 55140, 1, 100981 },   // Prophet Velen
    { CONVERSATION_DEMONS_AMONG_THEM_REWARD, 55138, 2, 100980 },   // Tyrande Whisperwind
    { CONVERSATION_DEMONS_AMONG_THEM_REWARD, 55139, 3, 100978 }    // Gelbin Mekkatorque
}};

static constexpr float StormwindConversationActorRange = 60.0f;

// 3053, 3256 - the court of Stormwind Keep, speaking to the demon hunter: its speakers are the ones nearest the player
struct conversation_stormwind_keep_demon_hunter : public ConversationAI
{
    using ConversationAI::ConversationAI;

    void OnCreate(Unit* creator) override
    {
        for (StormwindConversationActor const& actor : StormwindConversationActors)
        {
            if (actor.ConversationId != conversation->GetEntry())
                continue;

            if (Creature* creature = GetClosestCreatureWithOptions(creator, StormwindConversationActorRange,
                { .CreatureId = actor.CreatureId, .IgnorePhases = true }))
                conversation->AddActor(actor.ActorId, actor.ActorIdx, creature->GetGUID());
        }
    }
};

// 100993 - Felblade Assassin (Demons Among Them): waits in the Keep among the guards (who cannot fight it), seen only
// by those who warned Anduin; it turns on such a player who comes close, and leaves everyone else alone
struct npc_demons_among_them_felblade_assassin : public ScriptedAI
{
    npc_demons_among_them_felblade_assassin(Creature* creature) : ScriptedAI(creature), _lookTimer(FelbladeAssassinLookInterval) { }

    void Reset() override
    {
        me->SetReactState(REACT_DEFENSIVE);
    }

    void UpdateAI(uint32 diff) override
    {
        if (UpdateVictim())
            return;

        _lookTimer -= Milliseconds(diff);
        if (_lookTimer > 0s)
            return;
        _lookTimer = FelbladeAssassinLookInterval;

        std::list<Player*> players;
        me->GetPlayerListInGrid(players, FelbladeAssassinAggroRange);
        for (Player* player : players)
        {
            if (HasRevealedFelbladeAssassins(player) && me->IsWithinLOSInMap(player) && me->IsValidAttackTarget(player))
            {
                AttackStart(player);
                return;
            }
        }
    }

private:
    Milliseconds _lookTimer;
};

// The battle of Stormwind Keep (Demons Among Us), in a phase of its own: the Royal Guards hold off the Felblade Assassins,
// who keep coming. Neither side walks, so each looks around for its next opponent.
struct StormwindKeepFighterAI : public ScriptedAI
{
    StormwindKeepFighterAI(Creature* creature, uint32 enemyEntry) : ScriptedAI(creature), _enemyEntry(enemyEntry), _lookTimer(LookInterval) { }

    // They pick each other in UpdateAI, so that no more than the nearest guards join a fight
    void MoveInLineOfSight(Unit* who) override
    {
        if (who->GetEntry() != _enemyEntry)
            ScriptedAI::MoveInLineOfSight(who);
    }

    void UpdateAI(uint32 diff) override
    {
        if (UpdateVictim())
        {
            UpdateFight(diff);
            return;
        }

        _lookTimer -= Milliseconds(diff);
        if (_lookTimer > 0s)
            return;
        _lookTimer = LookInterval;

        std::vector<Creature*> enemies;
        me->GetCreatureListWithEntryInGrid(enemies, _enemyEntry, LookRange);
        std::erase_if(enemies, [this](Creature const* enemy)
        {
            return !enemy->IsAlive() || !me->IsValidAttackTarget(enemy) || !me->IsWithinLOSInMap(enemy) || !WantsToFight(enemy);
        });

        auto nearest = std::ranges::min_element(enemies, {}, [this](Creature const* enemy) { return me->GetExactDistSq(enemy); });
        if (nearest != enemies.end())
            AttackStart(*nearest);
    }

protected:
    static constexpr float BesideRange = 5.0f;

    virtual void UpdateFight(uint32 /*diff*/) { }

    virtual bool WantsToFight(Creature const* enemy) const { return me->IsWithinDist(enemy, BesideRange, true, false, false); }

private:
    static constexpr Milliseconds LookInterval = 1s;
    static constexpr float LookRange = 16.0f;

    uint32 _enemyEntry;
    Milliseconds _lookTimer;
};

// 100449 - Stormwind Royal Guard: the assassins' blades do them no harm that matters (creature_template_sparring)
struct npc_demons_among_us_royal_guard : public StormwindKeepFighterAI
{
    npc_demons_among_us_royal_guard(Creature* creature) : StormwindKeepFighterAI(creature, NPC_FELBLADE_ASSASSIN) { }

protected:
    // As in a retail sniff (12.1.7.71586): the guards posted beside an assassin fight him, and where there are none, others
    // come over. Otherwise they leave him to those posted there; in one fight of three somebody lends a hand.
    bool WantsToFight(Creature const* enemy) const override
    {
        if (StormwindKeepFighterAI::WantsToFight(enemy))
            return true;

        std::vector<Creature*> guards;
        enemy->GetCreatureListWithEntryInGrid(guards, me->GetEntry(), BesideRange);
        bool const guarded = std::ranges::any_of(guards, [this, enemy](Creature const* guard)
        {
            return guard != me && guard->IsAlive() && guard->GetHomePosition().GetExactDist(enemy) < BesideRange;
        });
        return !guarded || roll_chance_i(1);
    }
};

// 100993 - Felblade Assassin
struct npc_demons_among_us_felblade_assassin : public StormwindKeepFighterAI
{
    npc_demons_among_us_felblade_assassin(Creature* creature) : StormwindKeepFighterAI(creature, NPC_STORMWIND_ROYAL_GUARD) { }

    void InitializeAI() override
    {
        me->SetCorpseDelay(4);
        StormwindKeepFighterAI::InitializeAI();
    }

    // Times from a retail sniff (12.1.7.71586): one who has just come stands for a while before the guards are on him, and
    // the next one takes his place after 11 to 166 seconds, half of them within 54
    void JustAppeared() override
    {
        StormwindKeepFighterAI::JustAppeared();
        me->SetRespawnDelay(roll_chance_i(50) ? urand(10, 50) : urand(50, 135));
        me->SetImmuneToNPC(true);
        _arrivalTimer = randtime(500ms, 12s);
    }

    void UpdateAI(uint32 diff) override
    {
        if (_arrivalTimer > 0s)
        {
            _arrivalTimer -= Milliseconds(diff);
            if (_arrivalTimer <= 0s)
                me->SetImmuneToNPC(false);
        }

        StormwindKeepFighterAI::UpdateAI(diff);
    }

    void Reset() override
    {
        _scheduler.CancelAll();
    }

    void JustEngagedWith(Unit* /*who*/) override
    {
        _scheduler.Schedule(3s, 8s, [this](TaskContext task)
        {
            DoCastSelf(SPELL_UNWAVERING_ASSAULT);
            task.Repeat(10s, 14s);
        });
    }

    // A guard needs some 45 seconds for one, whatever the levels
    void DamageTaken(Unit* attacker, uint32& damage, DamageEffectType damageType, SpellInfo const* spellInfo) override
    {
        if (!attacker || !attacker->IsCreature() || attacker->IsControlledByPlayer() || damageType == DOT)
            return;

        // of the leaders' spells, these two hit twice as hard as any blow
        bool const strong = spellInfo && (spellInfo->Id == SPELL_MALFURION_STARFIRE || spellInfo->Id == SPELL_VELEN_HOLY_SMITE);
        damage = me->CountPctFromMaxHealth(strong ? urand(10, 11) : urand(3, 6));
    }

protected:
    void UpdateFight(uint32 diff) override
    {
        _scheduler.Update(diff);
    }

private:
    TaskScheduler _scheduler;
    Milliseconds _arrivalTimer = 0ms;
};

struct LeaderSpell
{
    uint32 Leader;
    uint32 SpellId;
    Milliseconds First;
    Milliseconds RepeatMin;                 // 0: once in a fight
    Milliseconds RepeatMax;
    float Range;                            // 0: on the leader's self
};

// Times from a retail sniff (12.1.7.71586), counted from the start of a fight
static constexpr std::array<LeaderSpell, 12> LeaderSpells =
{ {
    { 100974, SPELL_AYSA_FISTS_OF_FURY,  6100ms, 16s,    18s,    0.0f  },
    { 100975, SPELL_FALSTAD_STORMHAMMER, 1200ms, 1600ms, 2400ms, 45.0f },
    { 100977, SPELL_MALFURION_STARFIRE,  1200ms, 3650ms, 6s,     40.0f },
    { 100977, SPELL_LEADER_MOONFIRE,     4800ms, 0ms,    0ms,    30.0f },
    { 100979, SPELL_MOIRA_MIND_FLAY,     100ms,  0ms,    0ms,    20.0f },
    { 100979, SPELL_MOIRA_MIND_BLAST,    6500ms, 6s,     8s,     45.0f },
    { 100980, SPELL_TYRANDE_SHOOT,       100ms,  5700ms, 9700ms, 40.0f },
    { 100980, SPELL_LEADER_MOONFIRE,     6100ms, 0ms,    0ms,    30.0f },
    { 100981, SPELL_VELEN_HOLY_SMITE,    1s,     7s,     8s,     40.0f },
    { 100981, SPELL_VELEN_HOLY_FIRE,     4600ms, 0ms,    0ms,    30.0f },
    { 101055, SPELL_JACE_BLADE_DANCE,    100ms,  6900ms, 6900ms, 8.0f  },
    { 102554, SPELL_MURADIN_AVATAR,      11s,    0ms,    0ms,    0.0f  }
} };

// 100974, 100975, 100977, 100978, 100979, 100980, 100981, 101055, 102554 - the leaders at the throne: they keep their
// places. An assassin who comes near one of them has them all against him; when he falls, they wait for the next.
struct npc_demons_among_us_leader : public ScriptedAI
{
    npc_demons_among_us_leader(Creature* creature) : ScriptedAI(creature), _lookTimer(LookInterval)
    {
        SetCombatMovement(false);
    }

    void Reset() override
    {
        _scheduler.CancelAll();
    }

    void JustEngagedWith(Unit* /*who*/) override
    {
        for (LeaderSpell const& spell : LeaderSpells)
            if (spell.Leader == me->GetEntry())
                _scheduler.Schedule(spell.First, [this, &spell](TaskContext task) { CastLeaderSpell(spell, task); });
    }

    // They are never beaten
    void DamageTaken(Unit* attacker, uint32& damage, DamageEffectType /*damageType*/, SpellInfo const* /*spellInfo*/) override
    {
        if (attacker && attacker->IsCreature())
            damage = 0;
    }

    void UpdateAI(uint32 diff) override
    {
        if (UpdateVictim())
        {
            _scheduler.Update(diff);
            return;
        }

        _lookTimer -= Milliseconds(diff);
        if (_lookTimer > 0s)
            return;
        _lookTimer = LookInterval;

        std::vector<Creature*> assassins;
        me->GetCreatureListWithEntryInGrid(assassins, NPC_FELBLADE_ASSASSIN, HelpRange);
        std::erase_if(assassins, [this](Creature const* assassin)
        {
            return !assassin->IsAlive() || !me->IsValidAttackTarget(assassin) || !me->IsWithinLOSInMap(assassin)
                || (!me->IsWithinDist(assassin, AttackRange, true, false, false) && !IsFightingALeader(assassin));
        });

        auto nearest = std::ranges::min_element(assassins, {}, [this](Creature const* assassin) { return me->GetExactDistSq(assassin); });
        if (nearest != assassins.end())
            AttackStart(*nearest);
    }

private:
    static constexpr Milliseconds LookInterval = 1s;
    static constexpr float AttackRange = 19.5f;
    static constexpr float HelpRange = 40.0f;

    static bool IsFightingALeader(Creature const* assassin)
    {
        return std::ranges::any_of(assassin->GetCombatManager().GetPvECombatRefs(), [assassin](auto const& ref)
        {
            Unit const* other = ref.second->GetOther(assassin);
            return std::ranges::any_of(LeaderSpells, [other](LeaderSpell const& spell) { return spell.Leader == other->GetEntry(); });
        });
    }

    void CastLeaderSpell(LeaderSpell const& spell, TaskContext& task)
    {
        Unit* target = spell.Range > 0.0f ? me->GetVictim() : me;
        if (!target || me->HasUnitState(UNIT_STATE_CASTING) || (target != me && !me->IsWithinCombatRange(target, spell.Range)))
        {
            task.Repeat(500ms);
            return;
        }

        // they have no mana to pay with
        me->CastSpell(target, spell.SpellId, TRIGGERED_IGNORE_POWER_COST);
        if (spell.RepeatMin > 0ms)
            task.Repeat(spell.RepeatMin, spell.RepeatMax);
    }

    TaskScheduler _scheduler;
    Milliseconds _lookTimer;
};

// 225500 - Demon Attack Client Scene: however it ends (watched, skipped, or a client that never answers), the player has
// seen the enemy
class spell_demons_among_us_reveal_the_enemy : public AuraScript
{
    PrepareAuraScript(spell_demons_among_us_reveal_the_enemy);

    bool Validate(SpellInfo const* /*spellInfo*/) override
    {
        return ValidateSpellInfo({ SPELL_SPEAK_WITH_JACE_CREDIT });
    }

    void AfterRemove(AuraEffect const* /*aurEff*/, AuraEffectHandleModes /*mode*/)
    {
        Player* player = GetTarget()->ToPlayer();
        if (player && player->IsInWorld() && player->GetQuestStatus(QUEST_DEMONS_AMONG_US) == QUEST_STATUS_INCOMPLETE
            && !player->IsQuestObjectiveComplete(QUEST_DEMONS_AMONG_US, OBJECTIVE_LEARN_WHAT_JACE_KNOWS))
            player->CastSpell(player, SPELL_SPEAK_WITH_JACE_CREDIT, true);
    }

    void Register() override
    {
        AfterEffectRemove += AuraEffectRemoveFn(spell_demons_among_us_reveal_the_enemy::AfterRemove, EFFECT_0, SPELL_AURA_PLAY_SCENE, AURA_EFFECT_HANDLE_REAL);
    }
};

// 225207 - Unwavering Assault
class spell_felblade_assassin_unwavering_assault : public AuraScript
{
    PrepareAuraScript(spell_felblade_assassin_unwavering_assault);

    bool Validate(SpellInfo const* /*spellInfo*/) override
    {
        return ValidateSpellInfo({ SPELL_UNWAVERING_ASSAULT_DAMAGE });
    }

    void HandlePeriodic(AuraEffect const* /*aurEff*/)
    {
        if (Unit* victim = GetTarget()->GetVictim())
            GetTarget()->CastSpell(victim, SPELL_UNWAVERING_ASSAULT_DAMAGE, true);
    }

    void Register() override
    {
        OnEffectPeriodic += AuraEffectPeriodicFn(spell_felblade_assassin_unwavering_assault::HandlePeriodic, EFFECT_0, SPELL_AURA_PERIODIC_DUMMY);
    }
};

// 101858, 100675 - Jace Darkweaver (Demons Among Us): the first is the one The Fallen Lion's reward summons, who runs up
// to the throne; the second then stands in his place, for the player who has not yet taken the quest or given the word.
// Either offers the quest, and the player's word reveals the enemy.
struct npc_demons_among_us_jace : public ScriptedAI
{
    npc_demons_among_us_jace(Creature* creature) : ScriptedAI(creature) { }

    void IsSummonedBy(WorldObject* summoner) override
    {
        Player* player = summoner->ToPlayer();
        if (!player)
            return;

        _summonerGuid = player->GetGUID();
        me->GetMotionMaster()->MovePoint(0, JaceInFrontOfTheThrone, true, JaceInFrontOfTheThrone.GetOrientation(), {},
            MovementWalkRunSpeedSelectionMode::ForceRun);
        _events.ScheduleEvent(EVENT_JACE_ARRIVAL_ENDS, 3700ms);
    }

    void OnQuestAccept(Player* player, Quest const* quest) override
    {
        if (quest->GetQuestId() == QUEST_DEMONS_AMONG_US)
            Talk(SAY_JACE_SAY_THE_WORD, player);
    }

    bool OnGossipSelect(Player* player, uint32 /*menuId*/, uint32 /*gossipListId*/) override
    {
        CloseGossipMenuFor(player);
        if (player->GetQuestStatus(QUEST_DEMONS_AMONG_US) != QUEST_STATUS_INCOMPLETE
            || player->IsQuestObjectiveComplete(QUEST_DEMONS_AMONG_US, OBJECTIVE_LEARN_WHAT_JACE_KNOWS))
            return true;

        // The scene has his words; its end counts, and takes the player into the battle
        player->CastSpell(player, SPELL_REVEAL_THE_ENEMY_SCENE, true);
        // The court is gone while it plays
        player->UpdateObjectVisibility(false);
        return true;
    }

    void UpdateAI(uint32 diff) override
    {
        _events.Update(diff);

        while (uint32 eventId = _events.ExecuteEvent())
        {
            switch (eventId)
            {
                case EVENT_JACE_ARRIVAL_ENDS:
                    if (Player* player = ObjectAccessor::GetPlayer(*me, _summonerGuid))
                    {
                        DoWithPair(me, player, [](WorldObject* /*jace*/, WorldObject* target)
                        {
                            // The standing Jace waits for the aura to end, and the player would not see him until they next moved
                            Player* player = target->ToPlayer();
                            player->RemoveAurasDueToSpell(SPELL_SUMMON_JACE_DARKWEAVER);
                            player->UpdateObjectVisibility(false);
                            ReceiveJace(player);
                        });
                    }
                    me->DespawnOrUnsummon();
                    break;
                default:
                    break;
            }
        }
    }

private:
    // Malfurion and Tyrande turn to him; then the two speak, he gives his news and Anduin answers
    static void ReceiveJace(Player* player)
    {
        for (uint32 entry : { NPC_MALFURION_STORMRAGE_COURT, NPC_TYRANDE_WHISPERWIND_COURT })
        {
            Creature* leader = FindInCourt(player, entry, false);
            if (!leader)
                continue;

            DoWithPair(player, leader, [entry](WorldObject* target, WorldObject* /*leader*/)
            {
                if (Creature* copy = SummonPersonalLeader(target->ToPlayer(), entry, 30s))
                {
                    copy->m_Events.AddEventAtOffset([copy]
                    {
                        copy->SetFacingTo(copy->GetAbsoluteAngle(JaceInFrontOfTheThrone));
                    }, 1900ms);
                }
            });
        }

        player->m_Events.AddEventAtOffset([player]
        {
            Creature* malfurion = FindInCourt(player, NPC_MALFURION_STORMRAGE_COURT, true);
            Creature* tyrande = FindInCourt(player, NPC_TYRANDE_WHISPERWIND_COURT, true);
            Creature* jace = FindInCourt(player, NPC_JACE_DARKWEAVER_STANDING, false);
            Creature* anduin = FindInCourt(player, NPC_ANDUIN_WRYNN_COURT, false);
            if (!malfurion || !tyrande || !jace || !anduin)
                return;

            Conversation* conversation = Conversation::CreateConversation(CONVERSATION_ILLIDARI_AMONG_US, player, *player, player->GetGUID(), nullptr, false);
            if (!conversation)
                return;

            // Its script has set the speakers of the demon hunter's version, where the player speaks in Jace's place
            conversation->AddActor(0, 0, malfurion->GetGUID());
            conversation->AddActor(0, 1, tyrande->GetGUID());
            conversation->AddActor(0, 2, jace->GetGUID());
            conversation->AddActor(0, 3, anduin->GetGUID());
            conversation->Start();
        }, 2400ms);
    }

    EventMap _events;
    ObjectGuid _summonerGuid;
};

// To Be Prepared, in Stormwind Harbor before the Broken Shore
enum ToBePreparedData
{
    QUEST_TO_BE_PREPARED                    = 42782,

    OBJECTIVE_WARMED_UP_WITH_A_DUEL         = 284739,

    // Ramall Trueoak; every other duelist has him as its KillCredit
    NPC_DUEL_CREDIT                         = 108722,

    SAY_DUELIST_YIELD                       = 0
};

// The duelist yields at this share of its health, after a countdown like a player duel's
static constexpr int32 DuelistYieldHealthPct = 10;
static constexpr Milliseconds DuelistCountdown = 3s;

static bool CanDuelForToBePrepared(Player const* player)
{
    return player->IsAlive() && player->GetQuestStatus(QUEST_TO_BE_PREPARED) == QUEST_STATUS_INCOMPLETE
        && !player->IsQuestObjectiveComplete(QUEST_TO_BE_PREPARED, OBJECTIVE_WARMED_UP_WITH_A_DUEL);
}

// 108722, 108723, 108742-108759, 108765, 108767 - the duelists of To Be Prepared: "Let's duel." starts a duel with that
// player alone. The duelist turns hostile to players only, so the harbor guards keep out of it; at low health it yields,
// the player gets the credit, and it is friendly again. Damage from anyone else does nothing.
struct npc_to_be_prepared_duelist : public ScriptedAI
{
    npc_to_be_prepared_duelist(Creature* creature) : ScriptedAI(creature), _countdown(0s) { }

    void Reset() override
    {
        _opponent.Clear();
        _countdown = 0s;
        me->RestoreFaction();
        me->SetReactState(REACT_DEFENSIVE);
    }

    bool OnGossipSelect(Player* player, uint32 /*menuId*/, uint32 /*gossipListId*/) override
    {
        CloseGossipMenuFor(player);
        if (!_opponent.IsEmpty() || me->IsInCombat() || !CanDuelForToBePrepared(player))
            return true;

        _opponent = player->GetGUID();
        _countdown = DuelistCountdown;
        me->SetFacingToObject(player);
        return true;
    }

    void DamageTaken(Unit* attacker, uint32& damage, DamageEffectType /*damageType*/, SpellInfo const* /*spellInfo*/) override
    {
        if (!attacker || attacker->GetCharmerOrOwnerOrSelf()->GetGUID() != _opponent)
        {
            damage = 0;
            return;
        }

        if (me->HealthBelowPctDamaged(DuelistYieldHealthPct, damage))
        {
            damage = 0;
            Yield();
        }
    }

    void UpdateAI(uint32 diff) override
    {
        if (_countdown > 0s)
        {
            _countdown -= Milliseconds(diff);
            if (_countdown <= 0s)
            {
                _countdown = 0s;
                Player* player = ObjectAccessor::GetPlayer(*me, _opponent);
                if (!player || !CanDuelForToBePrepared(player) || !me->IsWithinDistInMap(player, 30.0f))
                {
                    Reset();
                    return;
                }

                me->SetFaction(FACTION_ENEMY);
                AttackStart(player);
            }
            return;
        }

        UpdateVictim();
    }

private:
    void Yield()
    {
        if (Player* player = ObjectAccessor::GetPlayer(*me, _opponent))
        {
            if (CanDuelForToBePrepared(player))
                player->KilledMonsterCredit(NPC_DUEL_CREDIT);
            Talk(SAY_DUELIST_YIELD, player);
        }

        me->SetFullHealth();
        EnterEvadeMode(EvadeReason::Other);
    }

    ObjectGuid _opponent;
    Milliseconds _countdown;
};

struct HarborSendOff
{
    uint32 Entry;
    uint32 ConversationId;
    float Range;
};

static constexpr std::array<HarborSendOff, 4> HarborSendOffs =
{{
    {  36799, 2482, 25.0f }, // Recruiter Burns
    {  29712, 2552, 24.0f }, // Harbor Guard
    { 108896, 2554, 17.0f }, // Commander Sharp
    { 108916, 2553, 21.0f }  // Knight Dameron
}};

static constexpr Seconds HarborSendOffCooldown = 5min;

// 36799, 29712, 108896, 108916 - the soldiers along the way to Knight Dameron's ship: each has a word for a player who is
// done with To Be Prepared and walks by. The ranges are where the player was in a retail sniff (12.1.7.71586); that a
// soldier does not repeat it for some minutes is a guess.
struct npc_stormwind_harbor_send_off : public ScriptedAI
{
    npc_stormwind_harbor_send_off(Creature* creature) : ScriptedAI(creature) { }

    void MoveInLineOfSight(Unit* who) override
    {
        if (Player* player = who->ToPlayer())
            SendOff(player);

        ScriptedAI::MoveInLineOfSight(who);
    }

private:
    void SendOff(Player* player)
    {
        auto sendOff = std::find_if(HarborSendOffs.begin(), HarborSendOffs.end(), [this](HarborSendOff const& candidate) { return candidate.Entry == me->GetEntry(); });
        if (sendOff == HarborSendOffs.end() || !me->IsWithinDist2d(player, sendOff->Range)
            || player->GetQuestStatus(QUEST_TO_BE_PREPARED) != QUEST_STATUS_COMPLETE)
            return;

        TimePoint now = GameTime::Now();
        std::erase_if(_sentOff, [now](auto const& entry) { return entry.second <= now; });
        if (!_sentOff.try_emplace(player->GetGUID(), now + HarborSendOffCooldown).second)
            return;

        if (Conversation* conversation = Conversation::CreateConversation(sendOff->ConversationId, player, *player, player->GetGUID(), nullptr, false))
        {
            conversation->AddActor(0, 0, me->GetGUID());
            conversation->Start();
        }
    }

    std::unordered_map<ObjectGuid, TimePoint> _sentOff;
};

enum MatthewDeylingData
{
    NPC_ESMUND_BRIGHTSHIELD                 = 108204,
    NPC_BLOODROSE                           = 108205,

    SPELL_ARCANE_CHANNELING                 = 182938,
    SPELL_DEMON_ILLUSION_SPAWN_COSMETIC     = 215026,
    SPELL_ARCANE_CAST_OMNI                  = 215046,

    // Groups 0 to 9 describe the demons of DemonIllusions, in its order
    SAY_NEXT_DEMON                          = 10
};

static constexpr std::array<uint32, 10> DemonIllusions =
{
    108241, // Felguard
    108292, // Wrathguard
    108294, // Felstalker
    108295, // Felhound
    108296, // Doomguard
    108297, // Pit Lord
    108298, // Dreadlord
    108299, // Infernal
    108300, // Imp Mother
    108301  // Fel Lord
};

static constexpr Position DemonIllusionPosition = { -8243.41f, 1236.58f, 5.31f, 3.15f };

// 108203 - Matthew Deyling: tells the recruits in the harbor's tent about the Legion's demons. Bloodrose and Esmund
// Brightshield conjure one illusion after another, in no order (the same demon can come twice running); he describes it
// and calls for the next. The rhythm is a retail sniff's (12.1.7.71586).
struct npc_matthew_deyling : public ScriptedAI
{
    npc_matthew_deyling(Creature* creature) : ScriptedAI(creature) { }

    void JustAppeared() override
    {
        _scheduler.CancelAll();
        _scheduler.Schedule(1s, [this](TaskContext /*context*/) { ShowDemon(); });
        _scheduler.Schedule(1s, [this](TaskContext context)
        {
            // The illusion's change interrupts it
            ForEachMage([](Creature* mage)
            {
                if (!mage->HasAura(SPELL_ARCANE_CHANNELING))
                    mage->CastSpell(mage, SPELL_ARCANE_CHANNELING, false);
            });
            context.Repeat(2s);
        });
    }

    void UpdateAI(uint32 diff) override
    {
        _scheduler.Update(diff);
    }

private:
    template <typename Action>
    void ForEachMage(Action const& action)
    {
        for (uint32 entry : { NPC_ESMUND_BRIGHTSHIELD, NPC_BLOODROSE })
            if (Creature* mage = me->FindNearestCreature(entry, 30.0f))
                action(mage);
    }

    void ShowDemon()
    {
        uint32 demon = urand(0, DemonIllusions.size() - 1);
        if (Creature* illusion = me->SummonCreature(DemonIllusions[demon], DemonIllusionPosition, TEMPSUMMON_TIMED_DESPAWN, 1min))
        {
            _illusionGuid = illusion->GetGUID();
            illusion->SetReactState(REACT_PASSIVE);
            illusion->CastSpell(illusion, SPELL_DEMON_ILLUSION_SPAWN_COSMETIC, true);
        }
        Talk(demon);

        _scheduler.Schedule(20500ms, 21200ms, [this](TaskContext /*context*/)
        {
            Talk(SAY_NEXT_DEMON);
            _scheduler.Schedule(3600ms, 4200ms, [this](TaskContext /*context*/) { HideDemon(); });
        });
    }

    void HideDemon()
    {
        ForEachMage([](Creature* mage) { mage->CastSpell(mage, SPELL_ARCANE_CAST_OMNI, true); });
        if (Creature* illusion = ObjectAccessor::GetCreature(*me, _illusionGuid))
        {
            illusion->CastSpell(illusion, SPELL_DEMON_ILLUSION_SPAWN_COSMETIC, true);
            illusion->DespawnOrUnsummon(1500ms);
        }

        _scheduler.Schedule(2500ms, 6s, [this](TaskContext /*context*/) { ShowDemon(); });
    }

    TaskScheduler _scheduler;
    ObjectGuid _illusionGuid;
};

// 40517 - The Fallen Lion: Genn's send-off when the player takes it on the gunship
class quest_the_fallen_lion : public QuestScript
{
public:
    quest_the_fallen_lion() : QuestScript("quest_the_fallen_lion") { }

    void OnQuestStatusChange(Player* player, Quest const* /*quest*/, QuestStatus oldStatus, QuestStatus newStatus) override
    {
        if (oldStatus == QUEST_STATUS_NONE && newStatus == QUEST_STATUS_INCOMPLETE)
            Conversation::CreateConversation(CONVERSATION_GENN_SEND_OFF, player, *player, player->GetGUID());
    }
};

// The ride from the gunship to Stormwind Keep, as sniffed: the three gryphons start from the same spot on the deck and
// fly side by side; the player's lands at the Keep's gate, Tess and Crowley wait in the air and fly off to the northeast
static constexpr std::array<Position, 19> GilneanGryphonFlightToTheKeep =
{{
    { -8386.27f, 1354.74f, 136.42f },
    { -8387.71f, 1331.25f, 136.95f },
    { -8388.00f, 1276.64f, 136.95f },
    { -8394.79f, 1234.05f, 136.95f },
    { -8422.32f, 1168.42f, 136.95f },
    { -8454.29f, 1049.01f, 136.95f },
    { -8507.18f, 983.80f, 136.95f },
    { -8544.52f, 931.61f, 142.36f },
    { -8573.88f, 895.20f, 136.95f },
    { -8601.33f, 858.68f, 136.95f },
    { -8630.59f, 817.84f, 136.95f },
    { -8634.53f, 789.68f, 136.95f },
    { -8653.88f, 752.20f, 140.63f },
    { -8689.17f, 716.83f, 142.88f },
    { -8697.11f, 660.43f, 136.95f },
    { -8696.37f, 587.01f, 136.95f },
    { -8640.24f, 551.76f, 136.95f },
    { -8583.79f, 509.37f, 123.23f },
    { -8541.48f, 459.24f, 104.58f }
}};
static constexpr std::array<Position, 19> TessFlightToTheKeep =
{{
    { -8386.27f, 1354.74f, 136.42f },
    { -8390.52f, 1333.14f, 136.95f },
    { -8392.00f, 1276.72f, 136.95f },
    { -8398.31f, 1234.85f, 136.95f },
    { -8425.30f, 1168.54f, 136.95f },
    { -8458.55f, 1050.75f, 136.95f },
    { -8509.94f, 985.30f, 136.95f },
    { -8546.74f, 933.58f, 145.54f },
    { -8577.05f, 897.10f, 136.95f },
    { -8605.12f, 861.48f, 136.95f },
    { -8634.89f, 818.16f, 136.95f },
    { -8641.06f, 790.92f, 136.95f },
    { -8658.23f, 754.65f, 140.63f },
    { -8692.91f, 718.82f, 142.88f },
    { -8700.53f, 659.56f, 136.95f },
    { -8699.75f, 581.80f, 136.95f },
    { -8641.69f, 550.06f, 136.95f },
    { -8587.94f, 505.26f, 123.23f },
    { -8551.22f, 463.23f, 120.73f }
}};
static constexpr std::array<Position, 19> CrowleyFlightToTheKeep =
{{
    { -8386.27f, 1354.74f, 136.42f },
    { -8382.96f, 1331.17f, 136.95f },
    { -8382.72f, 1275.90f, 136.95f },
    { -8389.63f, 1232.01f, 136.95f },
    { -8418.02f, 1166.63f, 136.95f },
    { -8451.56f, 1047.26f, 136.95f },
    { -8504.19f, 980.16f, 136.95f },
    { -8538.91f, 927.58f, 142.36f },
    { -8571.28f, 890.85f, 136.95f },
    { -8597.97f, 854.78f, 136.95f },
    { -8624.93f, 815.10f, 144.34f },
    { -8629.95f, 785.77f, 136.95f },
    { -8650.03f, 747.86f, 140.63f },
    { -8683.29f, 713.56f, 142.88f },
    { -8691.96f, 659.81f, 136.95f },
    { -8689.60f, 589.01f, 141.93f },
    { -8635.81f, 556.25f, 136.95f },
    { -8579.15f, 512.94f, 123.23f },
    { -8541.67f, 468.25f, 116.21f }
}};
static constexpr std::array<Position, 8> TessFlightFromTheKeep =
{{
    { -8551.22f, 463.23f, 120.73f },
    { -8532.36f, 443.34f, 113.24f },
    { -8524.85f, 432.14f, 118.14f },
    { -8515.49f, 419.37f, 126.89f },
    { -8499.39f, 402.63f, 139.54f },
    { -8461.75f, 408.29f, 163.71f },
    { -8434.13f, 427.47f, 191.46f },
    { -8356.77f, 479.63f, 191.46f }
}};
static constexpr std::array<Position, 8> CrowleyFlightFromTheKeep =
{{
    { -8541.67f, 468.25f, 116.21f },
    { -8527.30f, 446.57f, 114.22f },
    { -8519.90f, 435.51f, 118.86f },
    { -8510.10f, 424.15f, 126.89f },
    { -8493.79f, 416.01f, 139.54f },
    { -8469.84f, 411.23f, 163.71f },
    { -8441.43f, 463.88f, 191.46f },
    { -8358.92f, 485.55f, 191.46f }
}};

static constexpr float GilneanGryphonSpeedToTheKeep = 40.0f;
static constexpr float GilneanGryphonSpeedFromTheKeep = 24.0f;

// All from the moment the player is aboard
static constexpr Milliseconds GilneanGryphonTakeOffDelay = 540ms;
static constexpr Milliseconds TessAndCrowleyVengeanceDelay = 18s;
static constexpr Milliseconds TessAndCrowleyTheKeepDelay = 32330ms;
static constexpr Milliseconds TessAndCrowleyFlyOffDelay = 33100ms;
static constexpr Milliseconds TessAndCrowleyDespawn = 40s;

template <size_t N>
static void FlyPath(Unit* unit, std::array<Position, N> const& points, float speed, uint32 pointId = 0)
{
    unit->GetMotionMaster()->LaunchMoveSpline([&points, speed](Movement::MoveSplineInit& init)
    {
        Movement::PointsArray path;
        for (Position const& point : points)
            path.emplace_back(point.GetPositionX(), point.GetPositionY(), point.GetPositionZ());
        init.MovebyPath(path);
        init.SetFly();
        init.SetSmooth();
        // The way is longer than the packed form of a path can hold
        init.SetUncompressed();
        init.SetVelocity(speed);
    }, pointId);
}

// 100696 - Gilnean Gryphon (The Fallen Lion): the one on the gunship's deck summons the player's own (198209, spell
// click), which takes the player aboard and flies them to Stormwind Keep with Tess and Crowley alongside; landing counts
struct npc_the_fallen_lion_gilnean_gryphon : public ScriptedAI
{
    npc_the_fallen_lion_gilnean_gryphon(Creature* creature) : ScriptedAI(creature) { }

    void InitializeAI() override
    {
        me->SetReactState(REACT_PASSIVE);
    }

    void IsSummonedBy(WorldObject* summoner) override
    {
        Player* player = summoner->ToPlayer();
        if (!player)
            return;

        // The spell brings it to the ground under the player, which on the gunship is the harbor below. And it takes the
        // ship's phase, which the player leaves with the harbor: the rider would lose sight of their own gryphon.
        PhasingHandler::SetAlwaysVisible(me, true, true);
        me->NearTeleportTo(player->GetPosition());
        player->EnterVehicle(me, 0);
    }

    void PassengerBoarded(Unit* passenger, int8 /*seatId*/, bool apply) override
    {
        if (!apply || !passenger->IsPlayer() || !_riderGuid.IsEmpty())
            return;

        Player* rider = passenger->ToPlayer();
        _riderGuid = rider->GetGUID();
        me->SetDisableGravity(true);

        SummonEscorts(rider);
        _events.ScheduleEvent(EVENT_GILNEAN_GRYPHON_TAKE_OFF, GilneanGryphonTakeOffDelay);
    }

    void MovementInform(uint32 type, uint32 id) override
    {
        if (type != EFFECT_MOTION_TYPE || id != POINT_GILNEAN_GRYPHON_THE_KEEP)
            return;

        if (Player* rider = ObjectAccessor::GetPlayer(*me, _riderGuid))
            rider->KilledMonsterCredit(NPC_GILNEAN_GRYPHON_RIDE_CREDIT);

        if (Vehicle* vehicle = me->GetVehicleKit())
            vehicle->RemoveAllPassengers();
        me->DespawnOrUnsummon(2s);
    }

    void UpdateAI(uint32 diff) override
    {
        _events.Update(diff);

        while (uint32 eventId = _events.ExecuteEvent())
        {
            switch (eventId)
            {
                case EVENT_GILNEAN_GRYPHON_TAKE_OFF:
                    FlyPath(me, GilneanGryphonFlightToTheKeep, GilneanGryphonSpeedToTheKeep, POINT_GILNEAN_GRYPHON_THE_KEEP);
                    break;
                default:
                    break;
            }
        }
    }

private:
    template <size_t N, size_t M>
    static Creature* SummonEscort(Player* rider, uint32 entry, std::array<Position, N> const& toTheKeep, std::array<Position, M> const& fromTheKeep)
    {
        TempSummon* escort = rider->SummonCreature(entry, toTheKeep.front(), TEMPSUMMON_TIMED_DESPAWN, TessAndCrowleyDespawn, 0, 0, rider->GetGUID());
        if (!escort)
            return nullptr;

        PhasingHandler::SetAlwaysVisible(escort, true, true);
        escort->Mount(DISPLAY_GILNEAN_ARMORED_GRYPHON);
        escort->SetDisableGravity(true);
        escort->m_Events.AddEventAtOffset([escort, &toTheKeep]
        {
            FlyPath(escort, toTheKeep, GilneanGryphonSpeedToTheKeep);
        }, GilneanGryphonTakeOffDelay);
        escort->m_Events.AddEventAtOffset([escort, &fromTheKeep]
        {
            FlyPath(escort, fromTheKeep, GilneanGryphonSpeedFromTheKeep);
        }, TessAndCrowleyFlyOffDelay);
        return escort;
    }

    // Tess and Crowley lead the way. What they say hangs on Tess: she outlasts the player's gryphon.
    static void SummonEscorts(Player* rider)
    {
        Creature* tess = SummonEscort(rider, NPC_TESS_GREYMANE_FLYING, TessFlightToTheKeep, TessFlightFromTheKeep);
        Creature* crowley = SummonEscort(rider, NPC_LORNA_CROWLEY_FLYING, CrowleyFlightToTheKeep, CrowleyFlightFromTheKeep);
        if (!tess || !crowley)
            return;

        StartEscortConversation(tess, rider->GetGUID(), CONVERSATION_TESS_AND_CROWLEY_RAGE, tess->GetGUID(), crowley->GetGUID());

        tess->m_Events.AddEventAtOffset([tess, riderGuid = rider->GetGUID(), crowleyGuid = crowley->GetGUID()]
        {
            StartEscortConversation(tess, riderGuid, CONVERSATION_TESS_AND_CROWLEY_VENGEANCE, crowleyGuid, tess->GetGUID());
        }, TessAndCrowleyVengeanceDelay);
        tess->m_Events.AddEventAtOffset([tess, riderGuid = rider->GetGUID(), crowleyGuid = crowley->GetGUID()]
        {
            StartEscortConversation(tess, riderGuid, CONVERSATION_TESS_AND_CROWLEY_THE_KEEP, tess->GetGUID(), crowleyGuid);
        }, TessAndCrowleyTheKeepDelay);
    }

    static void StartEscortConversation(Creature* tess, ObjectGuid riderGuid, uint32 conversationId, ObjectGuid firstActor, ObjectGuid secondActor)
    {
        Player* player = ObjectAccessor::GetPlayer(*tess, riderGuid);
        if (!player)
            return;

        DoWithPair(player, tess, [conversationId, firstActor, secondActor](WorldObject* target, WorldObject* /*tess*/)
        {
            Player* rider = target->ToPlayer();
            Conversation* conversation = Conversation::CreateConversation(conversationId, rider, *rider, rider->GetGUID(), nullptr, false);
            if (!conversation)
                return;

            conversation->AddActor(0, 0, firstActor);
            conversation->AddActor(0, 1, secondActor);
            // It stays where it began, which the rider leaves behind at the gryphon's speed long before its last line
            conversation->SetVisibilityDistanceOverride(VisibilityDistanceType::Infinite);
            conversation->Start();
        });
    }

    EventMap _events;
    ObjectGuid _riderGuid;
};

// The leaders who come up to the throne for the council and go back to their places after it, each at their own time from
// the letter on
struct CouncilWalk
{
    uint32 Entry;
    Milliseconds ComeDelay;
    std::vector<Position> Come;
    Milliseconds GoDelay;
    std::vector<Position> Go;
};

static std::array<CouncilWalk, 5> const CouncilWalks =
{{
    { NPC_MURADIN_BRONZEBEARD_COURT, 100ms,
        { { -8366.08f, 246.88f, 155.35f }, { -8363.65f, 243.80f, 155.34f }, { -8362.45f, 240.85f, 155.79f }, { -8361.26f, 238.44f, 156.19f, 4.54f } },
        89700ms,
        { { -8361.56f, 239.38f, 156.29f }, { -8363.31f, 241.88f, 155.79f }, { -8366.56f, 246.88f, 155.39f }, { -8367.85f, 248.81f, 155.39f, 3.40f } } },
    { NPC_MALFURION_STORMRAGE_COURT, 100ms,
        { { -8377.92f, 237.40f, 155.35f }, { -8376.52f, 235.33f, 155.34f }, { -8373.96f, 233.00f, 155.33f }, { -8371.34f, 231.40f, 155.98f }, { -8369.73f, 230.90f, 156.22f, 0.12f } },
        91s,
        { { -8371.76f, 233.29f, 156.06f }, { -8372.76f, 234.54f, 155.81f }, { -8374.26f, 236.04f, 155.39f }, { -8377.78f, 239.68f, 155.39f, 1.08f } } },
    { NPC_GELBIN_MEKKATORQUE_COURT, 100ms,
        { { -8375.64f, 240.37f, 155.39f }, { -8373.12f, 239.75f, 155.39f }, { -8369.44f, 240.91f, 155.39f }, { -8366.19f, 240.40f, 156.03f }, { -8364.19f, 238.90f, 156.28f }, { -8363.94f, 238.38f, 156.17f, 4.73f } },
        93400ms,
        { { -8364.16f, 238.79f, 156.28f }, { -8369.16f, 240.04f, 155.60f }, { -8379.39f, 242.20f, 155.39f, 0.62f } } },
    { NPC_TYRANDE_WHISPERWIND_COURT, 1600ms,
        { { -8373.45f, 237.04f, 155.39f }, { -8371.62f, 236.10f, 155.78f }, { -8370.62f, 235.60f, 156.03f }, { -8368.80f, 234.17f, 156.17f, 5.73f } },
        89700ms,
        { { -8371.12f, 236.62f, 156.03f }, { -8372.12f, 237.12f, 155.78f }, { -8374.95f, 239.58f, 155.39f, 1.54f } } },
    { NPC_PROPHET_VELEN_COURT, 2800ms,
        { { -8366.13f, 244.35f, 155.43f }, { -8364.13f, 241.85f, 155.75f }, { -8362.63f, 239.85f, 156.25f }, { -8360.88f, 237.60f, 156.75f }, { -8360.70f, 234.33f, 156.99f, 2.86f } },
        94600ms,
        { { -8361.54f, 235.69f, 157.00f }, { -8362.30f, 236.90f, 156.76f }, { -8363.08f, 238.16f, 156.20f }, { -8364.57f, 240.55f, 155.91f }, { -8365.11f, 241.42f, 155.43f }, { -8367.56f, 245.36f, 155.39f, 2.90f } } }
}};

static constexpr Milliseconds CouncilCopiesDuration = 105s;
static constexpr Milliseconds JainaTeleportDelay = 89700ms;
static constexpr Milliseconds JainaGoneDelay = 92200ms;

static void WalkPath(Creature* creature, std::vector<Position> const& points)
{
    creature->GetMotionMaster()->LaunchMoveSpline([creature, &points](Movement::MoveSplineInit& init)
    {
        Movement::PointsArray path;
        path.emplace_back(creature->GetPositionX(), creature->GetPositionY(), creature->GetPositionZ());
        for (Position const& point : points)
            path.emplace_back(point.GetPositionX(), point.GetPositionY(), point.GetPositionZ());
        init.MovebyPath(path);
        init.SetWalk(true);
        init.SetFacing(points.back().GetOrientation());
    });
}

static void GatherCouncil(Player* player)
{
    for (CouncilWalk const& walk : CouncilWalks)
    {
        Creature* leader = SummonPersonalLeader(player, walk.Entry, CouncilCopiesDuration);
        if (!leader)
            continue;

        leader->m_Events.AddEventAtOffset([leader, &walk] { WalkPath(leader, walk.Come); }, walk.ComeDelay);
        leader->m_Events.AddEventAtOffset([leader, &walk] { WalkPath(leader, walk.Go); }, walk.GoDelay);
    }

    // The one everybody sees is hidden from the player once the council has counted
    if (Creature* jaina = SummonPersonalLeader(player, NPC_JAINA_PROUDMOORE_COURT, CouncilCopiesDuration))
    {
        jaina->m_Events.AddEventAtOffset([jaina] { jaina->CastSpell(jaina, SPELL_COSMETIC_TELEPORT, false); }, JainaTeleportDelay);
        jaina->m_Events.AddEventAtOffset([jaina] { jaina->CastSpell(jaina, SPELL_INVISIBLE_MAN_TRANSFORM, true); }, JainaGoneDelay);
    }
}

static void StartCouncil(Player* player)
{
    Conversation* conversation = Conversation::CreateConversation(CONVERSATION_LEADERS_COUNCIL, player, *player, player->GetGUID(), nullptr, false);
    if (!conversation)
        return;

    // Those who speak are the player's own
    uint32 actorIdx = 1;
    for (uint32 entry : { NPC_PROPHET_VELEN_COURT, NPC_TYRANDE_WHISPERWIND_COURT, NPC_JAINA_PROUDMOORE_COURT })
    {
        if (Creature* leader = FindInCourt(player, entry, true))
            conversation->AddActor(0, actorIdx, leader->GetGUID());
        ++actorIdx;
    }
    conversation->Start();
}

// 100429 - Anduin Wrynn (The Fallen Lion): giving him Varian's letter starts the council
struct npc_the_fallen_lion_anduin : public ScriptedAI
{
    npc_the_fallen_lion_anduin(Creature* creature) : ScriptedAI(creature) { }

    bool OnGossipSelect(Player* player, uint32 menuId, uint32 /*gossipListId*/) override
    {
        if (menuId != GOSSIP_MENU_LETTER_TO_ANDUIN)
            return false;

        CloseGossipMenuFor(player);
        if (!IsListeningToKingAnduin(player) || player->HasAura(SPELL_PLAYER_LISTENING_TO_LEADERS))
            return true;

        // What retail's spell for it (197794) does, but for the mark, which it would leave on for good
        player->DestroyItemCount(ITEM_LETTER_TO_ANDUIN, 1, true);
        player->CastSpell(player, SPELL_PLAYER_LISTENING_TO_LEADERS, CastSpellExtraArgs(TRIGGERED_FULL_MASK)
            .AddSpellMod(SPELLVALUE_DURATION, LeadersCouncilMarkDuration.count()));

        GatherCouncil(player);
        player->m_Events.AddEventAtOffset([player]
        {
            if (IsListeningToKingAnduin(player))
                StartCouncil(player);
        }, LeadersCouncilDelay);
        return true;
    }
};

// 787 - Conversation (the council): listening to its end delivers the letter
class conversation_the_fallen_lion_council : public ConversationAI
{
public:
    using ConversationAI::ConversationAI;

    void OnStart() override
    {
        conversation->m_Events.AddEvent([conversation = conversation]()
        {
            Player* player = ObjectAccessor::GetPlayer(*conversation, conversation->GetPrivateObjectOwner());
            if (!player)
                return;

            // The player may have gone anywhere while the court was talking
            DoWithPair(conversation, player, [](WorldObject* /*conversation*/, WorldObject* target)
            {
                Player* listener = target->ToPlayer();
                if (!IsListeningToKingAnduin(listener))
                    return;

                listener->CastSpell(listener, SPELL_LISTEN_TO_KING_ANDUIN_CREDIT, true);
                // "Hear Leaders Mourning" (hidden, optional) only counts once the sequenced letter objective is done
                listener->KilledMonsterCredit(NPC_HEAR_LEADERS_MOURNING_CREDIT);
            });
        }, LeadersCouncilCreditDelay);
    }
};
}

void AddSC_stormwind_city()
{
    using namespace Scripts::EasternKingdoms::StormwindCity;

    // Spells
    RegisterSpellAndAuraScriptPair(spell_the_kings_command_movie_aura, spell_the_kings_command_movie_aura_aura);
    RegisterSpellScript(spell_admiral_rogers_script_effect);
    RegisterSpellScript(spell_teleport_prep_alliance);
    RegisterSpellScript(spell_teleport_timer_alliance);
    RegisterSpellScript(spell_demons_among_us_reveal_the_enemy);
    RegisterSpellScript(spell_felblade_assassin_unwavering_assault);

    // Creatures
    RegisterCreatureAI(npc_demons_among_them_anduin);
    RegisterCreatureAI(npc_demons_among_them_felblade_assassin);
    RegisterCreatureAI(npc_demons_among_us_felblade_assassin);
    RegisterCreatureAI(npc_demons_among_us_jace);
    RegisterCreatureAI(npc_demons_among_us_leader);
    RegisterCreatureAI(npc_demons_among_us_royal_guard);
    RegisterCreatureAI(npc_to_be_prepared_duelist);
    RegisterCreatureAI(npc_the_fallen_lion_gilnean_gryphon);
    RegisterCreatureAI(npc_the_fallen_lion_anduin);
    RegisterCreatureAI(npc_stormwind_harbor_send_off);
    RegisterCreatureAI(npc_matthew_deyling);

    // Quests
    new quest_the_fallen_lion();
    new quest_demons_among_them();
    new quest_a_weapon_of_the_alliance();

    // Conversations
    RegisterConversationAI(conversation_the_fallen_lion_council);
    RegisterConversationAI(conversation_stormwind_keep_demon_hunter);

    // Players
    new player_the_legion_returns();
    new player_second_sight();

    // Areatriggers
    RegisterAreaTriggerAI(at_the_call_of_war_throne_room);
}
