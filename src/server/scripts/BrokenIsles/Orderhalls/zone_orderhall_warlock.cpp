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
#include "DB2Stores.h"
#include "GameEventSender.h"
#include "InstanceScenario.h"
#include "InstanceScript.h"
#include "Map.h"
#include "Conversation.h"
#include "GameObject.h"
#include "GameObjectAI.h"
#include "GameTables.h"
#include "Item.h"
#include "MotionMaster.h"
#include "MoveSplineInit.h"
#include "ObjectMgr.h"
#include "ObjectAccessor.h"
#include "Player.h"
#include "PlayerChoice.h"
#include "QuestDef.h"
#include "ScriptedCreature.h"
#include "ScriptedGossip.h"
#include "SpellAuras.h"
#include "SpellScript.h"
#include "TaskScheduler.h"
#include "TemporarySummon.h"
#include "Vehicle.h"

enum TheSixthData
{
    QUEST_THE_SIXTH                     = 40716,

    NPC_RISSTYNS_PORTAL                 = 103505,
    NPC_RITSSYN_THE_SIXTH               = 103506,

    SAY_RITSSYN_GREETING                = 0, // 106111 "A moment of your time, warlock..."
    SAY_RITSSYN_JOIN_US                 = 1, // 104179 "Join us at the Circle of Wills..."

    POINT_RITSSYN_PORTAL                = 1
};

// 103505 - Demonic Portal: summoned in Dalaran by 204858 (from the 7.0 Order Campaign aura 224240) for a warlock who
// has not taken The Sixth. Ritssyn steps out of it (204860, cast by the warlock so that he is the warlock's summon).
// The portal stays for its 5 minutes: a click casts 204857 Risstyn's Portal (npc_spellclick_spells), which takes the
// warlock to the Circle of Wills (Wowhead's acquisition video, 0:00-0:32).
struct npc_risstyns_portal : public ScriptedAI
{
    npc_risstyns_portal(Creature* creature) : ScriptedAI(creature) { }

    void IsSummonedBy(WorldObject* summoner) override
    {
        Player* player = summoner->ToPlayer();
        if (!player || player->GetClass() != CLASS_WARLOCK || player->GetQuestStatus(QUEST_THE_SIXTH) == QUEST_STATUS_REWARDED)
        {
            me->DespawnOrUnsummon();
            return;
        }

        // Ritssyn only comes out for a warlock who has not taken the quest yet; one who has (and comes back) just gets
        // the portal
        if (player->GetQuestStatus(QUEST_THE_SIXTH) != QUEST_STATUS_NONE)
            return;

        // 204860 Summon Risstyn is the data's way (DEST_NEARBY_ENTRY the portal), but it is a self-range spell: this
        // core searches nearby entries within the spell's max range (0), so it never finds the portal 10 yd away and
        // summons nothing (2026-11-08, Claudeloc). Ritssyn is summoned here instead, as the warlock's summon, a step
        // out of the portal towards the warlock.
        ObjectGuid playerGuid = player->GetGUID();
        _scheduler.Schedule(1500ms, [this, playerGuid](TaskContext /*context*/)
        {
            Player* player = ObjectAccessor::GetPlayer(*me, playerGuid);
            if (!player)
                return;
            Position pos = me->GetPosition();
            float angle = me->GetAbsoluteAngle(player);
            me->MovePosition(pos, 1.5f, angle - me->GetOrientation());
            pos.SetOrientation(angle);
            player->SummonCreature(NPC_RITSSYN_THE_SIXTH, pos, TEMPSUMMON_TIMED_DESPAWN, 5min);
        });
    }

    void UpdateAI(uint32 diff) override
    {
        _scheduler.Update(diff);
    }

private:
    TaskScheduler _scheduler;
};

// 103506 - Ritssyn Flamescowl: the copy that steps out of the portal, greets the warlock and offers The Sixth (fork
// data: the quest has no starter in the data). Once it is taken he points to his portal and steps back through it.
struct npc_ritssyn_flamescowl_the_sixth : public ScriptedAI
{
    npc_ritssyn_flamescowl_the_sixth(Creature* creature) : ScriptedAI(creature) { }

    void IsSummonedBy(WorldObject* summoner) override
    {
        _summonerGuid = summoner->GetGUID();
        if (Player* player = summoner->ToPlayer())
            me->SetFacingToObject(player);
        _scheduler.Schedule(1s, [this](TaskContext /*context*/)
        {
            if (Player* player = ObjectAccessor::GetPlayer(*me, _summonerGuid))
                Talk(SAY_RITSSYN_GREETING, player);
        });
    }

    void OnQuestAccept(Player* player, Quest const* quest) override
    {
        if (quest->GetQuestId() != QUEST_THE_SIXTH)
            return;

        Talk(SAY_RITSSYN_JOIN_US, player);
        _scheduler.Schedule(5s, [this](TaskContext /*context*/)
        {
            if (Creature* portal = FindOwnPortal())
                me->GetMotionMaster()->MovePoint(POINT_RITSSYN_PORTAL, portal->GetPosition());
            else
                me->DespawnOrUnsummon();
        });
    }

    void MovementInform(uint32 type, uint32 id) override
    {
        if (type == POINT_MOTION_TYPE && id == POINT_RITSSYN_PORTAL)
            me->DespawnOrUnsummon();
    }

    void UpdateAI(uint32 diff) override
    {
        _scheduler.Update(diff);
    }

private:
    // Only this warlock's own portal: another warlock's may stand nearby
    Creature* FindOwnPortal() const
    {
        std::list<Creature*> portals;
        me->GetCreatureListWithEntryInGrid(portals, NPC_RISSTYNS_PORTAL, 30.0f);
        for (Creature* portal : portals)
            if (portal->IsSummon() && portal->ToTempSummon()->GetSummonerGUID() == _summonerGuid)
                return portal;
        return nullptr;
    }

    TaskScheduler _scheduler;
    ObjectGuid _summonerGuid;
};

enum TheNewBloodData
{
    QUEST_THE_NEW_BLOOD                 = 40729,
    QUEST_OBJECTIVE_RITUAL_PERFORMED    = 281139,
    QUEST_THE_TOME_OF_BLIGHTED_IMPLEMENTS = 40684,
    QUEST_OBJECTIVE_ARTIFACT_CHOSEN     = 281063,

    // The Circle copies share CreatureDifficultyIDs 101973-101979 with Ritssyn 101456 and the Jailer 101460
    NPC_ZINNIN_CIRCLE                   = 101454,
    NPC_SHINFEL_CIRCLE                  = 101455,
    NPC_JUBEKA_CIRCLE                   = 101457,
    NPC_ZELIFRAX_WOBBLEPOX              = 98797,
    NPC_JAGGANOTH_CIRCLE                = 101468,
    NPC_DREADSCAR_JAILER                = 101460,
    NPC_FEL_FIRE_BUNNY                  = 35845,   // invisible bunny carrying the fel fire beside the gateway

    GO_RITUAL_PORTAL                    = 243679,  // the data's "Ritual Portal" (display 30007): ready = dark, active = the vortex
    NPC_SUMMONING_PORTAL                = 101433,  // the ritual's gateway (display 68219); its spellclick performs the ritual
    NPC_NETHER_PORTAL                   = 74974,   // twistingnether_portal_state: the vortex filling the gateway while it is worked
    NPC_RITSSYN_CIRCLE_OF_WILLS         = 101456,
    ACTION_RITUAL_GATEWAY_USED          = 1,

    SPELL_START_SCENARIO                = 199359, // teleport to Jagganoth's prison (map 1522); credits Ritual Performed
    SPELL_GRAB_ZELIFRAX                 = 200016, // Jagganoth seizes the gnome (conditions: Zelifrax)
    SPELL_SUMMONING_CHANNEL             = 199966, // the portal's spellclick: the warlock's channel
    SPELL_SUMMONING_PORTAL_ACTIVE       = 199967, // forced by 199966: the warlock's channel on the portal (conditions)
    SPELL_COUNCIL_SUMMONING             = 199971, // the council's channel on the portal once the warlock joins (conditions)
    SPELL_COSMETIC_FEL_FIRE             = 186484, // the fel fire either side of the gateway as it forms
    SPELL_JAGGANOTH_BLAST_STUN          = 204833, // "Stunned by the impact of Jagganoth's blast" (infinite; taken off at the teleport)
    SPELL_TOME_PLAYER_CHOICE            = 199411, // launches player choice 245
    SPELL_DESTRUCTION                   = 199409,

    PLAYERCHOICE_RESPONSE_DESTRUCTION   = 2451,

    // Ritssyn 101456
    SAY_RITSSYN_THE_SIXTH_IS_HERE       = 0, // 103743
    SAY_RITSSYN_ZELIFRAX_LEADS          = 1, // 103744
    SAY_RITSSYN_GREAT_POWER             = 2, // 103753
    SAY_RITSSYN_ZELIFRAX                = 3, // 103755
    // Zelifrax 98797
    SAY_ZELIFRAX_KNOWS_THE_JOB          = 0, // 103745
    SAY_ZELIFRAX_INCANTATION_1          = 1, // 103746
    SAY_ZELIFRAX_CHANNEL                = 2, // 103747
    SAY_ZELIFRAX_RITUAL_BEGINS          = 3, // 103750
    SAY_ZELIFRAX_INCANTATION_2          = 4, // 103764
    SAY_ZELIFRAX_INCANTATION_3          = 5, // 103752
    SAY_ZELIFRAX_INCANTATION_4          = 6, // 103754
    SAY_ZELIFRAX_MIXES_WORDS            = 7, // 103756
    SAY_ZELIFRAX_COMMANDS               = 8, // 103759
    SAY_ZELIFRAX_SCREAM                 = 9, // 103761
    // Shinfel 101455
    SAY_SHINFEL_WORRY_ABOUT_NEWCOMER    = 0, // 103748
    SAY_SHINFEL_BEGIN                   = 1, // 103749
    // Jubeka 101457
    SAY_JUBEKA_DEEPER                   = 0, // 103751
    SAY_JUBEKA_THE_PORTAL               = 1, // 103757
    // Jagganoth 101468
    SAY_JAGGANOTH_WHO_SUMMONS           = 0, // 103758
    SAY_JAGGANOTH_SCORNS                = 1, // 103760
    SAY_JAGGANOTH_FOOLISH_MORTALS       = 2, // 103762
    SAY_JAGGANOTH_SERVE_ME              = 3, // 103763

    GOSSIP_ACTION_BEGIN_RITUAL          = 1,
    GOSSIP_ACTION_REVIEW_WEAPONS        = 2
};

// The Circle of Wills during the ritual. The gateway stands where the quest's Ritual Performed POI is (-869, 4439),
// on the grate's south-west edge; the council's places are the video's, turned with it around the grate's centre.
// Ritssyn keeps his spawn (the quest's giver and ender) and turns to the gateway for the ritual
Position const RitualGrateCentre = { -856.05f, 4453.25f, 696.67f, 0.0f };
Position const RitualZelifrax  = { -859.13f, 4463.08f, 696.90f, 4.35f };
Position const RitualZinnin    = { -854.40f, 4455.50f, 696.75f, 4.01f }; // between Zelifrax and Shinfel
Position const RitualShinfel   = { -851.45f, 4449.38f, 696.75f, 3.71f };
Position const RitualJubeka    = { -846.16f, 4444.82f, 696.75f, 3.41f };
Position const RitualGateway   = { -868.51f, 4438.60f, 696.66f, 0.89f };
Position const RitualJagganoth = { -865.32f, 4442.41f, 696.75f, 0.81f };
Position const RitualZelifraxAhead = { -860.55f, 4447.94f, 696.75f, 3.99f };
// fel fire against either side of the gateway's frame while it builds itself, from Zelifrax's channel (the data's outer bunny spots)
Position const RitualFelFire[] =
{
    { -876.71f, 4445.91f, 696.74f, 0.0f },
    { -861.30f, 4430.96f, 696.74f, 0.0f },
};

// 101456 - Ritssyn Flamescowl, in the Circle of Wills. The New Blood (offered at The Sixth's turn-in) begins the ritual:
// the council gathers and the gateway forms, then the ritual waits for the warlock to click it (the guide: wait until
// the gate is fully formed, click it to perform the ritual). Zelifrax leads the rest, Jagganoth comes through and takes
// the warlock to his prison (199359). Staging from Wowhead's acquisition video, 0:42-3:29; every line is the client's
// own broadcast text. A warlock who left the scenario without finishing it asks Ritssyn to begin again
struct npc_ritssyn_flamescowl_circle_of_wills : public ScriptedAI
{
    using ScriptedAI::ScriptedAI;

    void OnQuestAccept(Player* player, Quest const* quest) override
    {
        if (quest->GetQuestId() == QUEST_THE_NEW_BLOOD)
            BeginRitual(player);
    }

    bool OnGossipHello(Player* player) override
    {
        player->PrepareQuestMenu(me->GetGUID());
        if (player->GetQuestStatus(QUEST_THE_NEW_BLOOD) == QUEST_STATUS_INCOMPLETE && !_ritualRunning)
            AddGossipItemFor(player, GossipOptionNpc::None, "I am ready to begin the ritual.", GOSSIP_SENDER_MAIN, GOSSIP_ACTION_BEGIN_RITUAL);
        SendGossipMenuFor(player, player->GetGossipTextId(me), me->GetGUID());
        return true;
    }

    bool OnGossipSelect(Player* player, uint32 /*menuId*/, uint32 gossipListId) override
    {
        uint32 const action = player->PlayerTalkClass->GetGossipOptionAction(gossipListId);
        CloseGossipMenuFor(player);
        if (action == GOSSIP_ACTION_BEGIN_RITUAL && player->GetQuestStatus(QUEST_THE_NEW_BLOOD) == QUEST_STATUS_INCOMPLETE)
            BeginRitual(player);
        return true;
    }

    // The gateway was clicked (npc_new_blood_summoning_portal)
    void SetGUID(ObjectGuid const& guid, int32 id) override
    {
        if (id != ACTION_RITUAL_GATEWAY_USED || !_waitingForGateway || guid != _ritualPlayer)
            return;
        _waitingForGateway = false;
        if (Creature* gateway = ObjectAccessor::GetCreature(*me, _gateway))
            gateway->RemoveNpcFlag(UNIT_NPC_FLAG_SPELLCLICK);
        // the gateway comes alive while the ritual is worked: a vortex hanging in its arch
        if (Creature* vortex = me->SummonCreature(NPC_NETHER_PORTAL, RitualGateway.GetPositionX(), RitualGateway.GetPositionY(),
            RitualGateway.GetPositionZ() + RITUAL_VORTEX_HEIGHT, RitualGateway.GetOrientation(), TEMPSUMMON_TIMED_DESPAWN, RITUAL_SUMMON_TIME))
        {
            vortex->SetDisableGravity(true);
            vortex->SetObjectScale(RITUAL_VORTEX_SCALE);
            vortex->SetUninteractible(true);
            vortex->SetImmuneToAll(true);
            _vortex = vortex->GetGUID();
            _summons.push_back(_vortex);
        }
        ContinueRitual();
        // the council joins the warlock's channel on the portal (Zelifrax keeps to his incantation)
        for (ObjectGuid const& member : CouncilChannelers())
            if (Creature* warlock = ObjectAccessor::GetCreature(*me, member))
                warlock->CastSpell(warlock, SPELL_COUNCIL_SUMMONING, CastSpellExtraArgsInit{ .TriggerFlags = TRIGGERED_FULL_MASK });

    }

    void UpdateAI(uint32 diff) override
    {
        _scheduler.Update(diff);
    }

private:
    void BeginRitual(Player* player)
    {
        if (_ritualRunning)
            return;

        // Back from the prison unfinished: the ritual has been seen, so the warlock goes straight back
        if (player->GetQuestObjectiveData(QUEST_THE_NEW_BLOOD, QUEST_OBJECTIVE_RITUAL_PERFORMED) > 0)
        {
            player->CastSpell(player, SPELL_START_SCENARIO, CastSpellExtraArgsInit{ .TriggerFlags = TRIGGERED_FULL_MASK });
            return;
        }

        _ritualRunning = true;
        ++_ritualId;
        _ritualPlayer = player->GetGUID();
        ObjectGuid const p = _ritualPlayer;
        _summons.clear();
        _zelifrax = Summon(NPC_ZELIFRAX_WOBBLEPOX, RitualZelifrax);
        _zinnin = Summon(NPC_ZINNIN_CIRCLE, RitualZinnin);
        _shinfel = Summon(NPC_SHINFEL_CIRCLE, RitualShinfel);
        _jubeka = Summon(NPC_JUBEKA_CIRCLE, RitualJubeka);
        me->SetFacingTo(me->GetAbsoluteAngle(RitualGateway));

        // Times are from the accept, as in Wowhead's video (accept 0:47)
        _scheduler.Schedule(3s, [this, p](TaskContext) { Talk(SAY_RITSSYN_THE_SIXTH_IS_HERE, Get(p)); })
            .Schedule(8s, [this, p](TaskContext) { Talk(SAY_RITSSYN_ZELIFRAX_LEADS, Get(p)); })
            .Schedule(13s, [this, p](TaskContext) { TalkFrom(_zelifrax, SAY_ZELIFRAX_KNOWS_THE_JOB, p); })
            .Schedule(19s, [this, p](TaskContext) { TalkFrom(_zelifrax, SAY_ZELIFRAX_INCANTATION_1, p); })
            .Schedule(25s, [this, p](TaskContext)
            {
                TalkFrom(_zelifrax, SAY_ZELIFRAX_CHANNEL, p);
                if (TempSummon* gateway = me->SummonCreature(NPC_SUMMONING_PORTAL, RitualGateway, TEMPSUMMON_TIMED_DESPAWN, RITUAL_SUMMON_TIME))
                {
                    // not to be clicked until the council calls on the warlock
                    gateway->ReplaceAllNpcFlags(UNIT_NPC_FLAG_NONE);
                    _gateway = gateway->GetGUID();
                }
                LightFelFire(RITUAL_FEL_FIRE_TIME); // gone once the portal has built itself
            })
            .Schedule(34s, [this, p](TaskContext) { TalkFrom(_shinfel, SAY_SHINFEL_WORRY_ABOUT_NEWCOMER, p); })
            .Schedule(42s, [this, p, ritualId = _ritualId](TaskContext)
            {
                // "Begin!": the gateway can be clicked, and the rest waits for the warlock's click
                TalkFrom(_shinfel, SAY_SHINFEL_BEGIN, p);
                if (Creature* gateway = ObjectAccessor::GetCreature(*me, _gateway))
                    gateway->SetNpcFlag(UNIT_NPC_FLAG_SPELLCLICK);
                _waitingForGateway = true;
                _scheduler.Schedule(RITUAL_GATEWAY_WAIT, [this, ritualId](TaskContext)
                {
                    if (_waitingForGateway && _ritualId == ritualId)
                        EndRitual();
                });
            });
    }

    // From the warlock's click on the gateway; times are from the click
    void ContinueRitual()
    {
        ObjectGuid const p = _ritualPlayer;
        _scheduler.Schedule(1s, [this, p](TaskContext) { TalkFrom(_zelifrax, SAY_ZELIFRAX_RITUAL_BEGINS, p); })
            .Schedule(7s, [this, p](TaskContext) { TalkFrom(_zelifrax, SAY_ZELIFRAX_INCANTATION_2, p); })
            .Schedule(9s, [this, p](TaskContext) { TalkFrom(_jubeka, SAY_JUBEKA_DEEPER, p); })
            .Schedule(20s, [this, p](TaskContext) { TalkFrom(_zelifrax, SAY_ZELIFRAX_INCANTATION_3, p); })
            .Schedule(28s, [this, p](TaskContext) { Talk(SAY_RITSSYN_GREAT_POWER, Get(p)); })
            .Schedule(35s, [this, p](TaskContext) { TalkFrom(_zelifrax, SAY_ZELIFRAX_INCANTATION_4, p); })
            .Schedule(37s, [this, p](TaskContext) { Talk(SAY_RITSSYN_ZELIFRAX, Get(p)); })
            .Schedule(41s, [this, p](TaskContext) { TalkFrom(_zelifrax, SAY_ZELIFRAX_MIXES_WORDS, p); })
            .Schedule(50s, [this, p](TaskContext)
            {
                // Zelifrax is done: the warlock's channel ends and the gateway quiets; free to move until Jagganoth
                if (Player* player = Get(p))
                {
                    player->InterruptSpell(CURRENT_CHANNELED_SPELL);
                    player->RemoveAurasDueToSpell(SPELL_SUMMONING_CHANNEL);
                }
                for (ObjectGuid const& member : CouncilChannelers())
                    if (Creature* warlock = ObjectAccessor::GetCreature(*me, member))
                        warlock->InterruptNonMeleeSpells(false);
            })
            .Schedule(52s, [this, p](TaskContext) { TalkFrom(_jubeka, SAY_JUBEKA_THE_PORTAL, p); })
            // the fel fire flares again as Jagganoth comes through, and burns until the warlock is taken
            .Schedule(53s, [this](TaskContext) { LightFelFire(RITUAL_SUMMON_TIME); })
            .Schedule(59s, [this, p](TaskContext)
            {
                // heard from inside the gateway before he is seen (the chat names him "Unknown")
                if (Creature* jagganoth = me->SummonCreature(NPC_JAGGANOTH_CIRCLE, RitualGateway, TEMPSUMMON_TIMED_DESPAWN, 60s))
                {
                    _jagganoth = jagganoth->GetGUID();
                    _summons.push_back(_jagganoth);
                    jagganoth->SetImmuneToAll(true);
                    jagganoth->AI()->Talk(SAY_JAGGANOTH_WHO_SUMMONS, Get(p));
                }
            })
            .Schedule(60s, [this, p](TaskContext)
            {
                // steps out to stand in the gateway's mouth, and no further; his arrival blasts the warlock well back
                // from the gateway, as far as the video shows
                if (Creature* jagganoth = ObjectAccessor::GetCreature(*me, _jagganoth))
                    jagganoth->GetMotionMaster()->MovePoint(0, RitualJagganoth);
                if (Player* player = Get(p))
                    player->KnockbackFrom(RitualGateway, 20.0f, 10.0f);
                // the council and Zelifrax are thrown back with the warlock
                for (ObjectGuid const& member : { me->GetGUID(), _zelifrax, _zinnin, _shinfel, _jubeka })
                    if (Creature* warlock = ObjectAccessor::GetCreature(*me, member))
                        warlock->KnockbackFrom(RitualGateway, 20.0f, 10.0f);
            })
            .Schedule(61500ms, [this, p](TaskContext)
            {
                // landed: stunned through the rest of his speech until the Jailers take over (Zelifrax keeps his
                // feet to step up to Jagganoth)
                for (ObjectGuid const& member : { me->GetGUID(), _zinnin, _shinfel, _jubeka, p })
                    if (Unit* target = ObjectAccessor::GetUnit(*me, member))
                        target->CastSpell(target, SPELL_JAGGANOTH_BLAST_STUN, CastSpellExtraArgsInit{ .TriggerFlags = TRIGGERED_FULL_MASK });
            })
            .Schedule(66s, [this, p](TaskContext) { TalkFrom(_zelifrax, SAY_ZELIFRAX_COMMANDS, p); })
            .Schedule(69s, [this](TaskContext)
            {
                if (Creature* gnome = ObjectAccessor::GetCreature(*me, _zelifrax))
                {
                    gnome->InterruptNonMeleeSpells(false);
                    gnome->GetMotionMaster()->MovePoint(0, RitualZelifraxAhead);
                }
            })
            .Schedule(75s, [this, p](TaskContext)
            {
                if (Creature* jagganoth = ObjectAccessor::GetCreature(*me, _jagganoth))
                    jagganoth->AI()->Talk(SAY_JAGGANOTH_SCORNS, Get(p));
            })
            .Schedule(76s, [this](TaskContext)
            {
                Creature* jagganoth = ObjectAccessor::GetCreature(*me, _jagganoth);
                Creature* gnome = ObjectAccessor::GetCreature(*me, _zelifrax);
                if (!jagganoth || !gnome)
                    return;
                jagganoth->SetFacingToObject(gnome);
                jagganoth->HandleEmoteCommand(EMOTE_ONESHOT_ATTACK1H);
                jagganoth->CastSpell(gnome, SPELL_GRAB_ZELIFRAX, CastSpellExtraArgsInit{ .TriggerFlags = TRIGGERED_FULL_MASK });
            })
            .Schedule(79s, [this, p](TaskContext)
            {
                TalkFrom(_zelifrax, SAY_ZELIFRAX_SCREAM, p);
                if (Creature* gnome = ObjectAccessor::GetCreature(*me, _zelifrax))
                    gnome->DespawnOrUnsummon(1s);
            })
            .Schedule(85s, [this, p](TaskContext)
            {
                if (Creature* jagganoth = ObjectAccessor::GetCreature(*me, _jagganoth))
                    jagganoth->AI()->Talk(SAY_JAGGANOTH_FOOLISH_MORTALS, Get(p));
            })
            .Schedule(94s, [this, p](TaskContext)
            {
                if (Creature* jagganoth = ObjectAccessor::GetCreature(*me, _jagganoth))
                    jagganoth->AI()->Talk(SAY_JAGGANOTH_SERVE_ME, Get(p));
            })
            .Schedule(95s, [this, p](TaskContext)
            {
                // the Jailers leap from the gateway onto the council and the warlock
                for (ObjectGuid const& guid : { me->GetGUID(), _zinnin, _shinfel, _jubeka, p })
                {
                    Unit* target = ObjectAccessor::GetUnit(*me, guid);
                    if (!target)
                        continue;
                    if (Creature* jailer = me->SummonCreature(NPC_DREADSCAR_JAILER, RitualGateway, TEMPSUMMON_TIMED_DESPAWN, 15s))
                    {
                        jailer->SetImmuneToAll(true);
                        Position landing = target->GetNearPosition(2.0f, target->GetRelativeAngle(RitualGateway));
                        jailer->GetMotionMaster()->MoveJump(landing, 25.0f, 12.0f);
                        _summons.push_back(jailer->GetGUID());
                    }
                }
            })
            .Schedule(100s, [this, p](TaskContext)
            {
                // the teleport's screen effect is the fade to black
                if (Player* player = Get(p))
                {
                    player->RemoveAurasDueToSpell(SPELL_JAGGANOTH_BLAST_STUN);
                    if (player->GetQuestStatus(QUEST_THE_NEW_BLOOD) == QUEST_STATUS_INCOMPLETE)
                        player->CastSpell(player, SPELL_START_SCENARIO, CastSpellExtraArgsInit{ .TriggerFlags = TRIGGERED_FULL_MASK });
                }
            })
            .Schedule(107s, [this](TaskContext) { EndRitual(); });
    }

    void EndRitual()
    {
        // the blast stun never runs out by itself; Ritssyn walks back to his place from where the blast left him
        if (Player* player = Get(_ritualPlayer))
            player->RemoveAurasDueToSpell(SPELL_JAGGANOTH_BLAST_STUN);
        me->RemoveAurasDueToSpell(SPELL_JAGGANOTH_BLAST_STUN);
        for (ObjectGuid const& guid : _summons)
            if (Creature* summon = ObjectAccessor::GetCreature(*me, guid))
                summon->DespawnOrUnsummon();
        _summons.clear();
        if (Creature* gateway = ObjectAccessor::GetCreature(*me, _gateway))
            gateway->DespawnOrUnsummon();
        _gateway.Clear();
        _jagganoth.Clear();
        _zelifrax.Clear();
        _vortex.Clear();
        _zinnin.Clear();
        _shinfel.Clear();
        _jubeka.Clear();
        _ritualPlayer.Clear();
        _waitingForGateway = false;
        _ritualRunning = false;
        if (me->GetExactDist2d(me->GetHomePosition()) > 1.0f)
            me->GetMotionMaster()->MoveTargetedHome();
        else
            me->SetFacingTo(me->GetHomePosition().GetOrientation());
    }

    // fel fire against either side of the gateway; EndRitual puts it out if it is still burning
    void LightFelFire(Milliseconds duration)
    {
        for (Position const& pos : RitualFelFire)
        {
            if (Creature* fire = me->GetMap()->GetCreature(Summon(NPC_FEL_FIRE_BUNNY, pos)))
            {
                fire->SetObjectScale(5.0f);
                fire->CastSpell(fire, SPELL_COSMETIC_FEL_FIRE, CastSpellExtraArgsInit{ .TriggerFlags = TRIGGERED_FULL_MASK });
                fire->DespawnOrUnsummon(duration);
            }
        }
    }

    ObjectGuid Summon(uint32 entry, Position const& pos)
    {
        if (Creature* summon = me->SummonCreature(entry, pos, TEMPSUMMON_TIMED_DESPAWN, RITUAL_SUMMON_TIME))
        {
            _summons.push_back(summon->GetGUID());
            return summon->GetGUID();
        }
        return ObjectGuid::Empty;
    }

    void TalkFrom(ObjectGuid speaker, uint8 group, ObjectGuid playerGuid)
    {
        if (Creature* creature = ObjectAccessor::GetCreature(*me, speaker))
            creature->AI()->Talk(group, Get(playerGuid));
    }

    Player* Get(ObjectGuid guid) const { return ObjectAccessor::GetPlayer(*me, guid); }

    std::array<ObjectGuid, 4> CouncilChannelers() const { return { me->GetGUID(), _zinnin, _shinfel, _jubeka }; }

    // long enough for the wait at the gateway and the rest of the ritual; EndRitual despawns everything sooner
    static constexpr Milliseconds RITUAL_SUMMON_TIME = 10min;
    static constexpr Milliseconds RITUAL_FEL_FIRE_TIME = 10s;
    static constexpr float RITUAL_VORTEX_HEIGHT = 6.0f;  // the vortex's centre above the gateway's floor
    static constexpr float RITUAL_VORTEX_SCALE = 1.5f;   // of a 12 yd disc
    static constexpr Milliseconds RITUAL_GATEWAY_WAIT = 5min;

    TaskScheduler _scheduler;
    std::vector<ObjectGuid> _summons;
    ObjectGuid _ritualPlayer;
    ObjectGuid _gateway;
    ObjectGuid _jagganoth;
    ObjectGuid _zelifrax;
    ObjectGuid _vortex;
    ObjectGuid _zinnin;
    ObjectGuid _shinfel;
    ObjectGuid _jubeka;
    uint32 _ritualId = 0;
    bool _waitingForGateway = false;
    bool _ritualRunning = false;
};

// 101433 - Summoning Portal: the ritual's gateway, summoned by Ritssyn once the council starts. Its spellclick (199966,
// The New Blood incomplete) performs the ritual
struct npc_new_blood_summoning_portal : public ScriptedAI
{
    npc_new_blood_summoning_portal(Creature* creature) : ScriptedAI(creature) { }

    void OnSpellClick(Unit* clicker, bool /*spellClickHandled*/) override
    {
        Player* player = clicker->ToPlayer();
        if (!player || player->GetQuestStatus(QUEST_THE_NEW_BLOOD) != QUEST_STATUS_INCOMPLETE)
            return;
        if (Creature* ritssyn = me->FindNearestCreature(NPC_RITSSYN_CIRCLE_OF_WILLS, 60.0f))
            ritssyn->AI()->SetGUID(player->GetGUID(), ACTION_RITUAL_GATEWAY_USED);
    }
};

// 101097 - Calydus, back in the Circle of Wills after the escape: The Tome of Blighted Implements. Taking it opens the
// weapon choice (199411 launches player choice 245, as in the data); his gossip opens it again until a weapon is chosen
struct npc_calydus_circle_of_wills : public ScriptedAI
{
    using ScriptedAI::ScriptedAI;

    enum
    {
        SAY_CALYDUS_THEY_DID_IT         = 0, // 103567 (spoken as the Circle loads)
        SAY_CALYDUS_FIND_THE_WEAPON     = 1  // 103568
    };

    // The warlock lands beside him from the prison: The New Blood rewarded by the scenario, the Tome not yet taken
    void MoveInLineOfSight(Unit* who) override
    {
        Player* player = who->ToPlayer();
        if (!player || player->IsGameMaster() || _greeted.count(player->GetGUID()) || !me->IsWithinDist(player, 30.0f))
            return;
        if (player->GetQuestStatus(QUEST_THE_NEW_BLOOD) != QUEST_STATUS_REWARDED
            || player->GetQuestStatus(QUEST_THE_TOME_OF_BLIGHTED_IMPLEMENTS) != QUEST_STATUS_NONE)
            return;
        _greeted.insert(player->GetGUID());
        Talk(SAY_CALYDUS_THEY_DID_IT, player);
        ObjectGuid const guid = player->GetGUID();
        _scheduler.Schedule(8s, [this, guid](TaskContext)
        {
            if (Player* player = ObjectAccessor::GetPlayer(*me, guid))
                Talk(SAY_CALYDUS_FIND_THE_WEAPON, player);
        });
    }

    void UpdateAI(uint32 diff) override
    {
        _scheduler.Update(diff);
    }

    void OnQuestAccept(Player* player, Quest const* quest) override
    {
        if (quest->GetQuestId() == QUEST_THE_TOME_OF_BLIGHTED_IMPLEMENTS)
            player->CastSpell(player, SPELL_TOME_PLAYER_CHOICE, CastSpellExtraArgsInit{ .TriggerFlags = TRIGGERED_FULL_MASK });
    }

    bool OnGossipHello(Player* player) override
    {
        player->PrepareQuestMenu(me->GetGUID());
        if (player->GetQuestStatus(QUEST_THE_TOME_OF_BLIGHTED_IMPLEMENTS) == QUEST_STATUS_INCOMPLETE)
            AddGossipItemFor(player, GossipOptionNpc::None, "Let me see the weapons again.", GOSSIP_SENDER_MAIN, GOSSIP_ACTION_REVIEW_WEAPONS);
        SendGossipMenuFor(player, player->GetGossipTextId(me), me->GetGUID());
        return true;
    }

    bool OnGossipSelect(Player* player, uint32 /*menuId*/, uint32 gossipListId) override
    {
        uint32 const action = player->PlayerTalkClass->GetGossipOptionAction(gossipListId);
        CloseGossipMenuFor(player);
        if (action == GOSSIP_ACTION_REVIEW_WEAPONS && player->GetQuestStatus(QUEST_THE_TOME_OF_BLIGHTED_IMPLEMENTS) == QUEST_STATUS_INCOMPLETE)
            player->CastSpell(player, SPELL_TOME_PLAYER_CHOICE, CastSpellExtraArgsInit{ .TriggerFlags = TRIGGERED_FULL_MASK });
        return true;
    }

private:
    TaskScheduler _scheduler;
    GuidUnorderedSet _greeted;
};

// 245 - The Tome of Blighted Implements: Destruction only (Affliction and Demonology have no artifact quest yet)
class playerchoice_the_tome_of_blighted_implements : public PlayerChoiceScript
{
public:
    playerchoice_the_tome_of_blighted_implements() : PlayerChoiceScript("playerchoice_the_tome_of_blighted_implements") { }

    void OnResponse(WorldObject* /*object*/, Player* player, PlayerChoice const* /*choice*/, PlayerChoiceResponse const* response) override
    {
        if (player->GetQuestStatus(QUEST_THE_TOME_OF_BLIGHTED_IMPLEMENTS) != QUEST_STATUS_INCOMPLETE)
            return;

        if (response->ResponseId == PLAYERCHOICE_RESPONSE_DESTRUCTION)
            player->CastSpell(player, SPELL_DESTRUCTION, CastSpellExtraArgsInit{ .TriggerFlags = TRIGGERED_FULL_MASK });
    }
};

enum WarlockForceSpecialization
{
    SPELL_FORCE_SPECIALIZATION_AFFLICTION   = 211250,
    SPELL_FORCE_SPECIALIZATION_DEMONOLOGY   = 211251,
    SPELL_FORCE_SPECIALIZATION_DESTRUCTION  = 211252
};

// 211250 / 211251 / 211252 - Force Specialization (Affliction / Demonology / Destruction)
class spell_warlock_force_specialization : public SpellScript
{
    void HandleDummy(SpellEffIndex /*effIndex*/) const
    {
        Player* player = GetHitUnit()->ToPlayer();
        if (!player)
            return;

        ChrSpecialization spec = ChrSpecialization::WarlockDestruction;
        if (GetSpellInfo()->Id == SPELL_FORCE_SPECIALIZATION_AFFLICTION)
            spec = ChrSpecialization::WarlockAffliction;
        else if (GetSpellInfo()->Id == SPELL_FORCE_SPECIALIZATION_DEMONOLOGY)
            spec = ChrSpecialization::WarlockDemonology;

        player->ActivateTalentGroup(sChrSpecializationStore.AssertEntry(AsUnderlyingType(spec)));
    }

    void Register() override
    {
        OnEffectHitTarget += SpellEffectFn(spell_warlock_force_specialization::HandleDummy, EFFECT_0, SPELL_EFFECT_DUMMY);
    }
};

enum FindingTheScepterData
{
    QUEST_FINDING_THE_SCEPTER           = 43100,
    QUEST_OBJECTIVE_BOOK_OF_MEDIVH      = 285060,
    QUEST_OBJECTIVE_SPOKE_WITH_CALYDUS  = 285061,

    AREA_CAER_DARROW                    = 2298,
    ZONE_WESTERN_PLAGUELANDS            = 28,
    OBJECTIVE_GO_TO_CAER_DARROW         = 285046,

    NPC_CREDIT_GO_TO_CAER_DARROW        = 109659,
    NPC_CREDIT_SHADOW_COUNCIL_INFO      = 109693,
    NPC_CREDIT_SPOKE_WITH_CALYDUS       = 109696,

    ITEM_BOOK_OF_MEDIVH                 = 139035,

    NPC_BRAELYN_FIREHAND                = 109605,

    SAY_JERGOSH_THE_BOOK_IS_OURS        = 0, // 115699
    SAY_JERGOSH_SOMETHING_IS_WRONG      = 1, // 115701
    SAY_BRAELYN_LET_THEM_ROT            = 0, // 115700
    SAY_CALYDUS_TRICK_GULDAN            = 0, // 115708
    SAY_CALYDUS_PORTALS_BIGGER          = 1, // 115705

    MENU_CALYDUS_CAER_DARROW            = 10000001, // npc_text 115703, option 115704 (fork rows from the client's texts)
    OPTION_TELL_CALYDUS                 = 0
};

// Finding the Scepter: "Go to Caer Darrow" (109659) is the island itself, area 2298; nothing in the data credits it. The
// island lies inside the Western Plaguelands (zone 28) and OnUpdateZone runs only when the zone changes, so whoever comes
// over the lake is watched from the zone's border on until they set foot on it
class CaerDarrowArrivalEvent : public BasicEvent
{
public:
    explicit CaerDarrowArrivalEvent(Player* player) : _player(player) { }

    static bool IsAwaited(Player const* player)
    {
        return player->GetQuestStatus(QUEST_FINDING_THE_SCEPTER) == QUEST_STATUS_INCOMPLETE
            && !player->IsQuestObjectiveComplete(QUEST_FINDING_THE_SCEPTER, OBJECTIVE_GO_TO_CAER_DARROW);
    }

    bool Execute(uint64 /*time*/, uint32 /*diff*/) override
    {
        if (!_player->IsInWorld() || _player->GetZoneId() != ZONE_WESTERN_PLAGUELANDS || !IsAwaited(_player))
            return true;
        if (_player->GetAreaId() == AREA_CAER_DARROW)
        {
            _player->KilledMonsterCredit(NPC_CREDIT_GO_TO_CAER_DARROW);
            return true;
        }
        _player->m_Events.AddEvent(this, _player->m_Events.CalculateTime(1s));
        return false;
    }

private:
    Player* _player;
};

class player_warlock_finding_the_scepter : public PlayerScript
{
public:
    player_warlock_finding_the_scepter() : PlayerScript("player_warlock_finding_the_scepter") { }

    void OnUpdateZone(Player* player, uint32 newZone, uint32 /*newArea*/) override
    {
        if (newZone == ZONE_WESTERN_PLAGUELANDS && CaerDarrowArrivalEvent::IsAwaited(player))
            player->m_Events.AddEventAtOffset(new CaerDarrowArrivalEvent(player), 1s);
    }
};

// 251696 Council Notice, 251697 Forgotten Letter, 251698 Logbook of Ur'dan: the Shadow Council's papers on Caer Darrow
// (fork templates: the data has the objectives but no objects). Reading each counts its own hidden objective and one of
// "Find information on the Shadow Council" (109693, the credit 218330 gives in the data)
struct go_shadow_council_information : public GameObjectAI
{
    go_shadow_council_information(GameObject* go) : GameObjectAI(go) { }

    bool OnGossipHello(Player* player) override
    {
        if (player->GetQuestStatus(QUEST_FINDING_THE_SCEPTER) != QUEST_STATUS_INCOMPLETE)
            return true;

        Quest const* quest = sObjectMgr->GetQuestTemplate(QUEST_FINDING_THE_SCEPTER);
        for (QuestObjective const& objective : quest->Objectives)
        {
            if (objective.Type != QUEST_OBJECTIVE_GAMEOBJECT || objective.ObjectID != int32(me->GetEntry()))
                continue;
            if (player->GetQuestObjectiveData(objective))
                return true; // read already
        }

        player->KillCreditGO(me->GetEntry(), me->GetGUID());
        player->KilledMonsterCredit(NPC_CREDIT_SHADOW_COUNCIL_INFO);
        return true;
    }
};

// 109608 - Jergosh the Invoker: the Shadow Council's man on Caer Darrow, with the Book of Medivh. He gloats as the warlock
// comes near and is fought; his death gives the Book (the bot cannot loot; real loot is a fidelity item)
struct npc_jergosh_the_invoker : public ScriptedAI
{
    using ScriptedAI::ScriptedAI;

    // Jergosh and Braelyn Firehand talk as the warlock comes near (115699, 115700), then he sees something is wrong
    // (115701) and both turn on the warlock. Until then they are not hostile, so the talk is heard out.
    void JustAppeared() override
    {
        _gloated = false;
        me->SetFaction(FACTION_FRIENDLY);
        if (Creature* braelyn = me->FindNearestCreature(NPC_BRAELYN_FIREHAND, 20.0f))
            braelyn->SetFaction(FACTION_FRIENDLY);
    }

    void JustReachedHome() override
    {
        JustAppeared();
    }

    void MoveInLineOfSight(Unit* who) override
    {
        if (!_gloated && who->IsPlayer() && me->IsWithinDistInMap(who, 30.0f)
            && who->ToPlayer()->GetQuestStatus(QUEST_FINDING_THE_SCEPTER) == QUEST_STATUS_INCOMPLETE)
        {
            _gloated = true;
            ObjectGuid const playerGuid = who->GetGUID();
            Talk(SAY_JERGOSH_THE_BOOK_IS_OURS, who);
            _scheduler.Schedule(6s, [this, playerGuid](TaskContext /*context*/)
            {
                if (Creature* braelyn = me->FindNearestCreature(NPC_BRAELYN_FIREHAND, 20.0f))
                    if (Player* player = ObjectAccessor::GetPlayer(*me, playerGuid))
                        braelyn->AI()->Talk(SAY_BRAELYN_LET_THEM_ROT, player);
            });
            _scheduler.Schedule(12s, [this, playerGuid](TaskContext /*context*/)
            {
                Player* player = ObjectAccessor::GetPlayer(*me, playerGuid);
                if (!player)
                {
                    _gloated = false;
                    return;
                }
                Talk(SAY_JERGOSH_SOMETHING_IS_WRONG, player);
                me->SetFaction(FACTION_MONSTER);
                AttackStart(player);
                if (Creature* braelyn = me->FindNearestCreature(NPC_BRAELYN_FIREHAND, 20.0f))
                {
                    braelyn->SetFaction(FACTION_MONSTER);
                    braelyn->AI()->AttackStart(player);
                }
            });
        }
        ScriptedAI::MoveInLineOfSight(who);
    }

    void JustDied(Unit* killer) override
    {
        Player* player = killer ? killer->GetCharmerOrOwnerPlayerOrPlayerItself() : nullptr;
        if (player && player->GetQuestStatus(QUEST_FINDING_THE_SCEPTER) == QUEST_STATUS_INCOMPLETE
            && !player->HasItemCount(ITEM_BOOK_OF_MEDIVH))
            player->AddItem(ITEM_BOOK_OF_MEDIVH, 1);
    }

    void UpdateAI(uint32 diff) override
    {
        _scheduler.Update(diff);
        UpdateVictim();
    }

private:
    bool _gloated = false;
    TaskScheduler _scheduler;
};

// 109698 - Calydus, on Caer Darrow: with the Book in hand, the warlock tells him of the ritual and the Scepter (the
// client's gossip, 115703 / 115704); he answers (115705, 115708) and the talk counts
struct npc_calydus_caer_darrow : public ScriptedAI
{
    using ScriptedAI::ScriptedAI;

    bool OnGossipHello(Player* player) override
    {
        InitGossipMenuFor(player, MENU_CALYDUS_CAER_DARROW);
        player->PrepareQuestMenu(me->GetGUID());
        if (player->GetQuestStatus(QUEST_FINDING_THE_SCEPTER) == QUEST_STATUS_INCOMPLETE
            && player->GetQuestObjectiveData(QUEST_FINDING_THE_SCEPTER, QUEST_OBJECTIVE_BOOK_OF_MEDIVH) > 0
            && player->GetQuestObjectiveData(QUEST_FINDING_THE_SCEPTER, QUEST_OBJECTIVE_SPOKE_WITH_CALYDUS) == 0)
            AddGossipItemFor(player, MENU_CALYDUS_CAER_DARROW, OPTION_TELL_CALYDUS, GOSSIP_SENDER_MAIN, GOSSIP_ACTION_INFO_DEF);
        SendGossipMenuFor(player, player->GetGossipTextId(MENU_CALYDUS_CAER_DARROW, me), me->GetGUID());
        return true;
    }

    bool OnGossipSelect(Player* player, uint32 menuId, uint32 gossipListId) override
    {
        if (menuId != MENU_CALYDUS_CAER_DARROW)
            return false;

        uint32 const action = player->PlayerTalkClass->GetGossipOptionAction(gossipListId);
        CloseGossipMenuFor(player);
        if (action == GOSSIP_ACTION_INFO_DEF && player->GetQuestStatus(QUEST_FINDING_THE_SCEPTER) == QUEST_STATUS_INCOMPLETE)
        {
            Talk(SAY_CALYDUS_PORTALS_BIGGER, player);
            ObjectGuid const playerGuid = player->GetGUID();
            _scheduler.Schedule(7s, [this, playerGuid](TaskContext /*context*/)
            {
                if (Player* player = ObjectAccessor::GetPlayer(*me, playerGuid))
                    Talk(SAY_CALYDUS_TRICK_GULDAN, player);
            });
            player->KilledMonsterCredit(NPC_CREDIT_SPOKE_WITH_CALYDUS);
        }
        return true;
    }

    void UpdateAI(uint32 diff) override
    {
        _scheduler.Update(diff);
    }

private:
    TaskScheduler _scheduler;
};

// ---------------------------------------------------------------------------------------------------------------------
// An Eye for a Scepter (43153): scenario 1155 on map 1630 (the Tol Barad copy). Places from Wowhead's pins converted with
// WorldMapArea 1090 (TolBaradWarlockScenario); lines are the client's broadcast texts.
namespace TolBaradWarlockScenario
{
enum Data
{
    MAP_TOL_BARAD_WARLOCK_SCENARIO      = 1630,
    QUEST_AN_EYE_FOR_A_SCEPTER          = 43153,
    QUEST_OBJECTIVE_WON_SCENARIO        = 285112,

    STEP_WHERE_ARE_THEY                 = 2700,
    STEP_THE_OTHER_PLAYERS              = 2715,
    STEP_THE_THIRD_ONE                  = 2716,
    STEP_AN_UNFORTUNATE_ACCIDENT        = 2717,
    STEP_BACK_TO_SEARCHING              = 2718,
    STEP_A_SECRET_MEETING               = 2719,
    STEP_BACK_TO_THE_MANIFEST           = 2720,
    STEP_THE_FINAL_WING                 = 2724,
    STEP_BARADIN_HOLD                   = 2725,
    STEP_THE_EYE_OF_THE_BEAST           = 2726,

    EVENT_WHERE_ARE_THEY                = 52741,
    EVENT_THE_OTHER_PLAYERS             = 52859, // PlayerTriggerGameEvent (piece/criteria-player-trigger-game-event)
    EVENT_THE_THIRD_ONE                 = 52860,
    EVENT_AN_UNFORTUNATE_ACCIDENT       = 52861,
    EVENT_BACK_TO_SEARCHING             = 52869,
    EVENT_A_SECRET_MEETING              = 52870,
    EVENT_BACK_TO_THE_MANIFEST          = 52898,
    EVENT_THE_FINAL_WING                = 52899,
    EVENT_BARADIN_HOLD                  = 52900,
    EVENT_THE_EYE_OF_THE_BEAST          = 52901,

    NPC_NAGAZ                           = 109955,
    NPC_ALLARIS                         = 109956,
    NPC_TYRANIS_MALEM                   = 109964,
    NPC_CREDIT_WON_SCENARIO             = 109836,
    NPC_CREDIT_POST_SCENARIO            = 109837,

    WORLD_SAFE_LOC_DBLOCK_GRAVEYARD     = 5640,
    WORLD_SAFE_LOC_BARADIN_GRAVEYARD    = 5641,
    WORLD_SAFE_LOC_DALARAN_LANDING      = 5711,

    SAY_SURVIVOR_OTHERS_IN_DBLOCK       = 0, // 116314
    SAY_ALLARIS_THE_EYE_IS_HERE         = 0, // 116383
    SAY_ALLARIS_NAGAZ_SENT_DISCIPLE     = 1, // 116385
    SAY_ALLARIS_CAME_UP_EMPTY           = 3, // 116484
    SAY_ALLARIS_VOID_TERROR             = 4, // 116489
    SAY_ALLARIS_DANGEROUS_PRISONERS     = 5, // 116967
    SAY_ALLARIS_HORDE_AND_ALLIANCE      = 6, // 116968
    SAY_ALLARIS_NEVER_FACED             = 7, // 116969
    SAY_ALLARIS_THE_BEAST_FALLS         = 8, // 116972
    SAY_ALLARIS_ILL_RETRIEVE_THE_EYE    = 9, // 116973
    SAY_ALLARIS_I_HAVE_THE_EYE          = 10, // 116974
    SAY_ALLARIS_INSOLENT                = 11, // 116350 (yell)
    SAY_ALLARIS_REINFORCEMENTS          = 12, // 116381
    SAY_NAGAZ_TYRANIS_WENT_RIGHT        = 0, // 116387
    SAY_NAGAZ_WELL_IN_HAND              = 1, // 116357 (yell)
    SAY_NAGAZ_CONVENIENT                = 2, // 116382
    SAY_NAGAZ_TOO_LATE                  = 3, // 116456
    SAY_NAGAZ_FOLLOW_ME                 = 4, // 116457
    SAY_NAGAZ_ACCIDENT                  = 5, // 116458
    SAY_NAGAZ_GULDANS_SIDE              = 6, // 116459
    SAY_TYRANIS_AID_ME                  = 0, // 116391
    SAY_TYRANIS_PULL_ME_OUT             = 1, // 116392
    SAY_TYRANIS_PULLED_IN               = 2, // 116395

    // spawns of the same entry that play different parts (video 4XX5y6u7wn8)
    SPAWN_ALLARIS_DBLOCK                = 16300001, // the meeting, stage 2
    SPAWN_NAGAZ_DBLOCK                  = 16300002,
    SPAWN_ALLARIS_FINAL_WING            = 16300005, // waits for stage 7, takes the warlock to the manifest
    SPAWN_ALLARIS_BARADIN_HOLD          = 16300006,

    POINT_NAGAZ_TRAP                    = 1,
    POINT_ALLARIS_MANIFEST              = 2,
    ACTION_ALLARIS_TO_THE_MANIFEST      = 1,

    GOSSIP_ACTION_BREAK_THE_CHAIN       = 4,
    GOSSIP_ACTION_LEAVE_HIM             = 5,

    // Occul'tharon, after Occu'thar (boss_occuthar.cpp; the raid's own spell scripts need its instance)
    SPELL_SEARING_SHADOWS               = 96913,
    SPELL_FOCUSED_FIRE_VISUAL           = 96886,
    SPELL_FOCUSED_FIRE_DAMAGE           = 97212,
    SPELL_GAZE_OF_OCCUTHAR              = 96942,
    NPC_FOCUSED_FIRE_EYESTALK           = 52369,
    NPC_EYE_OF_OCCUTHAR                 = 52389,

    NPC_DEMONIC_PORTAL                  = 110800,   // a spellclick casts 220374, Demonic Portal to Krasus Landing
    CONVERSATION_CALYDUS_PORTAL         = 1630001  // ConversationLine 6185, 117138
};

Position const BaradinHoldArrival = { -354.91f, -4528.85f, 170.43f, 0.0f };
Position const NagazTrapPoint = { -916.0f, 1138.3f, 84.77f };      // video 9:15
Position const ManifestPoint = { -1004.4f, 1221.3f, 84.77f };      // video 12:15
Position const CalydusPortalPoint = { -126.99f, -4529.67f, 170.42f, 3.09f }; // the user's ping, 2026-12-11

static Creature* FindSpawn(Map* map, ObjectGuid::LowType spawnId)
{
    auto bounds = map->GetCreatureBySpawnIdStore().equal_range(spawnId);
    for (auto itr = bounds.first; itr != bounds.second; ++itr)
        if (itr->second->IsAlive())
            return itr->second;
    return nullptr;
}

static bool IsOnStep(Map const* map, uint32 stepId)
{
    InstanceMap const* instance = map->ToInstanceMap();
    InstanceScenario const* scenario = instance ? instance->GetInstanceScenario() : nullptr;
    return scenario && scenario->GetStep() && scenario->GetStep()->ID == stepId;
}

// Sent with the player as the source: GameEvents::Trigger then raises both PlayerTriggerGameEvent (step 2715) and
// AnyoneTriggerGameEventScenario (every other step)
static void SendEvent(Player* player, uint32 eventId)
{
    GameEvents::Trigger(eventId, player, nullptr);
}

static void TeleportToSafeLoc(Player* player, uint32 worldSafeLocId)
{
    if (WorldSafeLocsEntry const* loc = sWorldSafeLocsStore.LookupEntry(worldSafeLocId))
        player->TeleportTo(loc->MapID, loc->Loc.X, loc->Loc.Y, loc->Loc.Z, loc->Facing * float(M_PI) / 180.0f);
}

static void AllarisSay(WorldObject* near, uint8 group, Player* player)
{
    if (Creature* allaris = near->FindNearestCreature(NPC_ALLARIS, 200.0f))
        allaris->AI()->Talk(group, player);
}

static bool BelongsInTheScenario(Player const* player)
{
    return player->GetClass() == CLASS_WARLOCK && player->GetQuestStatus(QUEST_AN_EYE_FOR_A_SCEPTER) == QUEST_STATUS_INCOMPLETE;
}

class instance_tol_barad_warlock_scenario : public InstanceMapScript
{
public:
    instance_tol_barad_warlock_scenario() : InstanceMapScript("instance_tol_barad_warlock_scenario", MAP_TOL_BARAD_WARLOCK_SCENARIO) { }

    struct instance_tol_barad_warlock_scenario_InstanceMapScript : public InstanceScript
    {
        instance_tol_barad_warlock_scenario_InstanceMapScript(InstanceMap* map) : InstanceScript(map)
        {
            SetHeaders("TolBaradWarlockScenario");
            SetEntranceLocation(WORLD_SAFE_LOC_DBLOCK_GRAVEYARD);
        }

        void OnPlayerEnter(Player* player) override
        {
            if (player->IsGameMaster() || BelongsInTheScenario(player))
                return;

            player->m_Events.AddEventAtOffset([player]
            {
                if (player->GetMapId() == MAP_TOL_BARAD_WARLOCK_SCENARIO && !player->IsBeingTeleported() && !BelongsInTheScenario(player))
                    TeleportToSafeLoc(player, WORLD_SAFE_LOC_DALARAN_LANDING);
            }, 2s);
        }

        void SetData(uint32 type, uint32 /*data*/) override
        {
            if (type == EVENT_BARADIN_HOLD)
                SetEntranceLocation(WORLD_SAFE_LOC_BARADIN_GRAVEYARD);
        }
    };

    InstanceScript* GetInstanceScript(InstanceMap* map) const override
    {
        return new instance_tol_barad_warlock_scenario_InstanceMapScript(map);
    }
};

// 218595 - Teleport: Tol Barad (TELEPORT_TO_LFG_DUNGEON 1368, which this core does not handle): into the scenario at
// its entry, WorldSafeLocs 5562. Effect 1 credits "Take the Portal to Tol Barad" as data
class spell_warlock_teleport_tol_barad : public SpellScript
{
    void HandleTeleport(SpellEffIndex /*effIndex*/) const
    {
        if (Player* player = GetHitPlayer())
            TeleportToSafeLoc(player, 5562);
    }

    void Register() override
    {
        OnEffectHitTarget += SpellEffectFn(spell_warlock_teleport_tol_barad::HandleTeleport, EFFECT_0, SPELL_EFFECT_TELEPORT_TO_LFG_DUNGEON);
    }
};

// 109952 - Dark-Sworn Warlock, the wounded survivor on the way in
struct npc_dark_sworn_survivor : public ScriptedAI
{
    using ScriptedAI::ScriptedAI;

    void MoveInLineOfSight(Unit* who) override
    {
        if (!_spoke && who->IsPlayer() && me->IsWithinDistInMap(who, 20.0f) && BelongsInTheScenario(who->ToPlayer()))
        {
            _spoke = true;
            Talk(SAY_SURVIVOR_OTHERS_IN_DBLOCK, who);
        }
    }

private:
    bool _spoke = false;
};

// 109956 - Allaris Narassin. Three copies: in D-Block for the meeting (stage 2), in D-Block's east hall for stage 7
// (hidden until Nagaz falls) who then walks to the manifest (stage 8), and in Baradin Hold
struct npc_allaris_tol_barad : public ScriptedAI
{
    using ScriptedAI::ScriptedAI;

    void JustAppeared() override
    {
        if (me->GetSpawnId() == SPAWN_ALLARIS_FINAL_WING)
            me->SetVisible(IsOnStep(me->GetMap(), STEP_BACK_TO_THE_MANIFEST) || IsOnStep(me->GetMap(), STEP_THE_FINAL_WING));
    }

    // Stage 2: the warlock reaches Allaris and Nagaz (ConversationLine 6071: 116381, 116382, 116383, 116385, 116387)
    void MoveInLineOfSight(Unit* who) override
    {
        if (_metWarlock || me->GetSpawnId() != SPAWN_ALLARIS_DBLOCK || !who->IsPlayer() || !me->IsWithinDistInMap(who, 20.0f)
            || !IsOnStep(me->GetMap(), STEP_THE_OTHER_PLAYERS))
            return;

        _metWarlock = true;
        ObjectGuid const playerGuid = who->GetGUID();
        Talk(SAY_ALLARIS_REINFORCEMENTS, who);
        _scheduler.Schedule(7s, [this, playerGuid](TaskContext /*context*/) { NagazTalk(SAY_NAGAZ_CONVENIENT, playerGuid); })
            .Schedule(11s, [this, playerGuid](TaskContext /*context*/) { Talk(SAY_ALLARIS_THE_EYE_IS_HERE, Get(playerGuid)); })
            .Schedule(20s, [this, playerGuid](TaskContext /*context*/) { Talk(SAY_ALLARIS_NAGAZ_SENT_DISCIPLE, Get(playerGuid)); })
            .Schedule(29s, [this, playerGuid](TaskContext /*context*/)
            {
                NagazTalk(SAY_NAGAZ_TYRANIS_WENT_RIGHT, playerGuid);
                if (Player* player = Get(playerGuid))
                    if (IsOnStep(me->GetMap(), STEP_THE_OTHER_PLAYERS))
                        SendEvent(player, EVENT_THE_OTHER_PLAYERS);
            });
    }

    // Stage 7 -> 8: "Came up empty?", then she leads the way to the manifest and reads it when the warlock is there
    void SetGUID(ObjectGuid const& playerGuid, int32 action) override
    {
        if (action != ACTION_ALLARIS_TO_THE_MANIFEST || _toManifest)
            return;

        _toManifest = true;
        _playerGuid = playerGuid;
        me->SetVisible(true);
        Talk(SAY_ALLARIS_CAME_UP_EMPTY, Get(playerGuid));
        _scheduler.Schedule(9s, [this](TaskContext /*context*/)
        {
            me->SetWalk(true);
            me->GetMotionMaster()->MovePoint(POINT_ALLARIS_MANIFEST, ManifestPoint);
        });
    }

    void MovementInform(uint32 type, uint32 id) override
    {
        if (type != POINT_MOTION_TYPE || id != POINT_ALLARIS_MANIFEST)
            return;

        me->SetHomePosition(me->GetPosition());
        _scheduler.Schedule(1s, [this](TaskContext context)
        {
            Player* player = Get(_playerGuid);
            if (!player || !IsOnStep(me->GetMap(), STEP_THE_FINAL_WING))
                return;
            if (!me->IsWithinDistInMap(player, 15.0f))
            {
                context.Repeat();
                return;
            }
            Talk(SAY_ALLARIS_VOID_TERROR, player);
            SendEvent(player, EVENT_THE_FINAL_WING);
        });
    }

    void UpdateAI(uint32 diff) override
    {
        _scheduler.Update(diff);
        UpdateVictim();
    }

private:
    Player* Get(ObjectGuid guid) const { return ObjectAccessor::GetPlayer(*me, guid); }
    void NagazTalk(uint8 group, ObjectGuid playerGuid) const
    {
        if (Creature* nagaz = FindSpawn(me->GetMap(), SPAWN_NAGAZ_DBLOCK))
            nagaz->AI()->Talk(group, Get(playerGuid));
    }

    bool _metWarlock = false;
    bool _toManifest = false;
    ObjectGuid _playerGuid;
    TaskScheduler _scheduler;
};

// 109964 - Tyranis Malem, chained deep in D-Block: break his chain or leave him (step 2717); he does not survive either
struct npc_tyranis_malem : public ScriptedAI
{
    using ScriptedAI::ScriptedAI;

    void JustAppeared() override
    {
        me->SetGossipMenuId(me->GetEntry());
    }

    bool OnGossipHello(Player* player) override
    {
        if (IsOnStep(me->GetMap(), STEP_AN_UNFORTUNATE_ACCIDENT))
        {
            AddGossipItemFor(player, GossipOptionNpc::None, "<Break the chain.>", GOSSIP_SENDER_MAIN, GOSSIP_ACTION_BREAK_THE_CHAIN);
            AddGossipItemFor(player, GossipOptionNpc::None, "<Leave him to his fate.>", GOSSIP_SENDER_MAIN, GOSSIP_ACTION_LEAVE_HIM);
        }
        SendGossipMenuFor(player, player->GetGossipTextId(me), me->GetGUID());
        return true;
    }

    bool OnGossipSelect(Player* player, uint32 /*menuId*/, uint32 /*gossipListId*/) override
    {
        CloseGossipMenuFor(player);
        if (!IsOnStep(me->GetMap(), STEP_AN_UNFORTUNATE_ACCIDENT) || _done)
            return true;

        _done = true;
        Talk(SAY_TYRANIS_PULLED_IN, player);
        ObjectGuid const playerGuid = player->GetGUID();
        me->m_Events.AddEventAtOffset([this, playerGuid]
        {
            me->KillSelf();
            if (Player* player = ObjectAccessor::GetPlayer(*me, playerGuid))
                SendEvent(player, EVENT_AN_UNFORTUNATE_ACCIDENT);
        }, 3s);
        return true;
    }

private:
    bool _done = false;
};

// 109955 - Nagaz at the end of the cell block (stage 6): "Found Tyranis too late", "follow me", and at the far end
// his trap, "a little accident"; he fights and dies with 116459. His death brings Allaris's stage 7 copy out
struct npc_nagaz_trap : public ScriptedAI
{
    using ScriptedAI::ScriptedAI;

    // hidden while his D-Block copy is at the meeting, so the two never show together
    void JustAppeared() override
    {
        me->SetVisible(_started);
    }

    void SetGUID(ObjectGuid const& playerGuid, int32 /*id*/) override
    {
        if (_started)
            return;
        _started = true;
        _playerGuid = playerGuid;
        me->SetVisible(true);
        if (Creature* nagaz = FindSpawn(me->GetMap(), SPAWN_NAGAZ_DBLOCK))
            nagaz->DespawnOrUnsummon();
        Talk(SAY_NAGAZ_TOO_LATE, Get());
        _scheduler.Schedule(5s, [this](TaskContext /*context*/)
        {
            Talk(SAY_NAGAZ_FOLLOW_ME, Get());
            me->SetWalk(true);
            me->GetMotionMaster()->MovePoint(POINT_NAGAZ_TRAP, NagazTrapPoint);
        });
    }

    void MovementInform(uint32 type, uint32 id) override
    {
        if (type != POINT_MOTION_TYPE || id != POINT_NAGAZ_TRAP)
            return;

        me->SetHomePosition(me->GetPosition());
        _scheduler.Schedule(2s, [this](TaskContext /*context*/)
        {
            Player* player = Get();
            Talk(SAY_NAGAZ_ACCIDENT, player);
            me->SetFaction(FACTION_MONSTER);
            if (player)
                AttackStart(player);
        });
    }

    void JustDied(Unit* killer) override
    {
        Talk(SAY_NAGAZ_GULDANS_SIDE);
        Player* player = killer ? killer->GetCharmerOrOwnerPlayerOrPlayerItself() : nullptr;
        if (!player || !IsOnStep(me->GetMap(), STEP_A_SECRET_MEETING))
            return;

        SendEvent(player, EVENT_A_SECRET_MEETING);
        if (Creature* allaris = FindSpawn(me->GetMap(), SPAWN_ALLARIS_DBLOCK))
            allaris->DespawnOrUnsummon();
        if (Creature* allaris = FindSpawn(me->GetMap(), SPAWN_ALLARIS_FINAL_WING))
            allaris->SetVisible(true);
    }

    void UpdateAI(uint32 diff) override
    {
        _scheduler.Update(diff);
        UpdateVictim();
    }

private:
    Player* Get() const { return ObjectAccessor::GetPlayer(*me, _playerGuid); }

    bool _started = false;
    ObjectGuid _playerGuid;
    TaskScheduler _scheduler;
};

// 109981 - Occul'tharon, the void terror in Baradin Hold that swallowed the Eye of Dalaran (step 2726). His death ends
// the scenario: Allaris takes the Eye, and the warlock goes back to Krasus' Landing (WorldSafeLocs 5711)
struct npc_occultharon : public ScriptedAI
{
    using ScriptedAI::ScriptedAI;

    void JustAppeared() override
    {
        me->SetFaction(FACTION_MONSTER);
    }

    void JustEngagedWith(Unit* who) override
    {
        if (Player* player = who->GetCharmerOrOwnerPlayerOrPlayerItself())
            AllarisSay(me, SAY_ALLARIS_NEVER_FACED, player);

        // Searing Shadows on the one in front; Focused Fire, a burning patch under a target (the eyestalk dummy marks
        // the place, Occul'tharon's beam, two pulses of 97212 from the dummy); an Eye that gazes at a target (96942)
        _scheduler.Schedule(8s, [this](TaskContext context)
        {
            DoCastVictim(SPELL_SEARING_SHADOWS);
            context.Repeat(20s);
        });
        _scheduler.Schedule(14s, [this](TaskContext context)
        {
            if (Unit* target = SelectTarget(SelectTargetMethod::Random, 0, 60.0f, true))
                if (Creature* dummy = me->SummonCreature(NPC_FOCUSED_FIRE_EYESTALK, target->GetPosition(), TEMPSUMMON_TIMED_DESPAWN, 6s))
                {
                    dummy->SetFaction(FACTION_MONSTER);
                    dummy->SetUninteractible(true);
                    DoCast(dummy, SPELL_FOCUSED_FIRE_VISUAL, true);
                    ObjectGuid const dummyGuid = dummy->GetGUID();
                    for (Milliseconds delay : { 2500ms, 3500ms })
                        _scheduler.Schedule(delay, [this, dummyGuid](TaskContext /*context*/)
                        {
                            if (Creature* fire = ObjectAccessor::GetCreature(*me, dummyGuid))
                                fire->CastSpell(fire, SPELL_FOCUSED_FIRE_DAMAGE, true);
                        });
                }
            context.Repeat(15s);
        });
        _scheduler.Schedule(25s, [this](TaskContext context)
        {
            if (Unit* target = SelectTarget(SelectTargetMethod::Random, 0, 60.0f, true))
                if (Creature* eye = me->SummonCreature(NPC_EYE_OF_OCCUTHAR, target->GetPosition(), TEMPSUMMON_TIMED_DESPAWN, 11s))
                {
                    eye->SetFaction(FACTION_MONSTER);
                    eye->CastSpell(target, SPELL_GAZE_OF_OCCUTHAR, false);
                }
            context.Repeat(40s);
        });
    }

    void EnterEvadeMode(EvadeReason why) override
    {
        _scheduler.CancelAll();
        ScriptedAI::EnterEvadeMode(why);
    }

    void JustDied(Unit* killer) override
    {
        _scheduler.CancelAll();
        Player* player = killer ? killer->GetCharmerOrOwnerPlayerOrPlayerItself() : nullptr;
        if (!player || player->GetQuestStatus(QUEST_AN_EYE_FOR_A_SCEPTER) != QUEST_STATUS_INCOMPLETE)
            return;

        if (IsOnStep(me->GetMap(), STEP_THE_EYE_OF_THE_BEAST))
            SendEvent(player, EVENT_THE_EYE_OF_THE_BEAST);
        player->KilledMonsterCredit(NPC_CREDIT_WON_SCENARIO);
        ObjectGuid const playerGuid = player->GetGUID();

        // Allaris stays by the entrance, out of a range search from the north room
        if (Creature* allaris = FindSpawn(me->GetMap(), SPAWN_ALLARIS_BARADIN_HOLD))
        {
            allaris->AI()->Talk(SAY_ALLARIS_THE_BEAST_FALLS, player);
            allaris->m_Events.AddEventAtOffset([allaris, playerGuid]
            {
                allaris->AI()->Talk(SAY_ALLARIS_ILL_RETRIEVE_THE_EYE, ObjectAccessor::GetPlayer(*allaris, playerGuid));
            }, 5s);
            allaris->m_Events.AddEventAtOffset([allaris, playerGuid]
            {
                allaris->AI()->Talk(SAY_ALLARIS_I_HAVE_THE_EYE, ObjectAccessor::GetPlayer(*allaris, playerGuid));
            }, 11s);
        }

        // Calydus's talking head, and his portal out (video 17:20)
        player->m_Events.AddEventAtOffset([player]
        {
            Conversation::CreateConversation(CONVERSATION_CALYDUS_PORTAL, player, *player, player->GetGUID(), nullptr, true);
        }, 19s);
        player->m_Events.AddEventAtOffset([player]
        {
            if (player->GetMapId() == 1630 && !player->FindNearestCreature(NPC_DEMONIC_PORTAL, 300.0f))
                player->SummonCreature(NPC_DEMONIC_PORTAL, CalydusPortalPoint, TEMPSUMMON_MANUAL_DESPAWN);
        }, 22s);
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

// The scenario's places (server-side areatriggers; each sends its step's event when the warlock arrives on that step)
template<uint32 Step, uint32 EventId>
struct at_tol_barad_warlock_step : AreaTriggerAI
{
    using AreaTriggerAI::AreaTriggerAI;

    void OnUnitEnter(Unit* unit) override
    {
        Player* player = unit->ToPlayer();
        if (!player || player->IsGameMaster() || !IsOnStep(at->GetMap(), Step))
            return;

        SendEvent(player, EventId);
        OnStepDone(player);
    }

    virtual void OnStepDone(Player* /*player*/) { }
};

// 2700: the Shadow Council group, dead by the D-Block wall. Allaris and Nagaz yell from inside (ConversationLine 6069)
struct at_tol_barad_where_are_they : at_tol_barad_warlock_step<STEP_WHERE_ARE_THEY, EVENT_WHERE_ARE_THEY>
{
    using at_tol_barad_warlock_step::at_tol_barad_warlock_step;

    void OnStepDone(Player* player) override
    {
        Map* map = at->GetMap();
        if (Creature* allaris = FindSpawn(map, SPAWN_ALLARIS_DBLOCK))
            allaris->AI()->Talk(SAY_ALLARIS_INSOLENT, player);
        if (Creature* nagaz = FindSpawn(map, SPAWN_NAGAZ_DBLOCK))
        {
            ObjectGuid const playerGuid = player->GetGUID();
            nagaz->m_Events.AddEventAtOffset([nagaz, playerGuid]
            {
                nagaz->AI()->Talk(SAY_NAGAZ_WELL_IN_HAND, ObjectAccessor::GetPlayer(*nagaz, playerGuid));
            }, 4s);
        }
    }
};

// 2716: Tyranis, deeper in D-Block, held by a chain that pulls him in (ConversationLine 6085: 116391, 116392)
struct at_tol_barad_the_third_one : at_tol_barad_warlock_step<STEP_THE_THIRD_ONE, EVENT_THE_THIRD_ONE>
{
    using at_tol_barad_warlock_step::at_tol_barad_warlock_step;

    void OnStepDone(Player* player) override
    {
        if (Creature* tyranis = at->FindNearestCreature(NPC_TYRANIS_MALEM, 30.0f))
        {
            tyranis->AI()->Talk(SAY_TYRANIS_AID_ME, player);
            ObjectGuid const playerGuid = player->GetGUID();
            tyranis->m_Events.AddEventAtOffset([tyranis, playerGuid]
            {
                tyranis->AI()->Talk(SAY_TYRANIS_PULL_ME_OUT, ObjectAccessor::GetPlayer(*tyranis, playerGuid));
            }, 5s);
        }
    }
};

// 2718: the rest of the cell block, where Nagaz waits; his trap (2719) springs at once
struct at_tol_barad_back_to_searching : at_tol_barad_warlock_step<STEP_BACK_TO_SEARCHING, EVENT_BACK_TO_SEARCHING>
{
    using at_tol_barad_warlock_step::at_tol_barad_warlock_step;

    void OnStepDone(Player* player) override
    {
        if (Creature* nagaz = at->FindNearestCreature(NPC_NAGAZ, 40.0f))
            nagaz->AI()->SetGUID(player->GetGUID(), 0);
    }
};

// 2720: Allaris, waiting in D-Block's east hall (video 10:28); she then leads the way to the manifest (2724)
struct at_tol_barad_back_to_the_manifest : at_tol_barad_warlock_step<STEP_BACK_TO_THE_MANIFEST, EVENT_BACK_TO_THE_MANIFEST>
{
    using at_tol_barad_warlock_step::at_tol_barad_warlock_step;

    void OnStepDone(Player* player) override
    {
        if (Creature* allaris = FindSpawn(at->GetMap(), SPAWN_ALLARIS_FINAL_WING))
            allaris->AI()->SetGUID(player->GetGUID(), ACTION_ALLARIS_TO_THE_MANIFEST);
    }
};

// 2725's way in: the fortress's instance portal (AreaTrigger 6664 on map 732; the copy has the model, not the trigger)
struct at_tol_barad_baradin_hold_portal : AreaTriggerAI
{
    using AreaTriggerAI::AreaTriggerAI;

    void OnUnitEnter(Unit* unit) override
    {
        Player* player = unit->ToPlayer();
        if (player && IsOnStep(at->GetMap(), STEP_BARADIN_HOLD))
            player->NearTeleportTo(BaradinHoldArrival);
    }
};

// 2725: inside Baradin Hold
struct at_tol_barad_baradin_hold : at_tol_barad_warlock_step<STEP_BARADIN_HOLD, EVENT_BARADIN_HOLD>
{
    using at_tol_barad_warlock_step::at_tol_barad_warlock_step;

    void OnStepDone(Player* player) override
    {
        if (InstanceScript* instance = at->GetInstanceScript())
            instance->SetData(EVENT_BARADIN_HOLD, 1);
        AllarisSay(at, SAY_ALLARIS_DANGEROUS_PRISONERS, player);
        ObjectGuid const playerGuid = player->GetGUID();
        if (Creature* allaris = at->FindNearestCreature(NPC_ALLARIS, 100.0f))
            allaris->m_Events.AddEventAtOffset([allaris, playerGuid]
            {
                allaris->AI()->Talk(SAY_ALLARIS_HORDE_AND_ALLIANCE, ObjectAccessor::GetPlayer(*allaris, playerGuid));
            }, 7s);
    }
};

// Krasus' Landing: "Return to Calydus in Dalaran" (109837), once the scenario is won
struct at_krasus_landing_calydus_post_scenario : AreaTriggerAI
{
    using AreaTriggerAI::AreaTriggerAI;

    void OnUnitEnter(Unit* unit) override
    {
        Player* player = unit->ToPlayer();
        if (player && player->GetQuestStatus(QUEST_AN_EYE_FOR_A_SCEPTER) == QUEST_STATUS_INCOMPLETE
            && player->GetQuestObjectiveData(QUEST_AN_EYE_FOR_A_SCEPTER, QUEST_OBJECTIVE_WON_SCENARIO) > 0)
            player->KilledMonsterCredit(NPC_CREDIT_POST_SCENARIO);
    }
};
// 1220012 - Portal to Tol Barad at Caer Darrow: the shadow portal model (display 8834, as the priest's twilight
// portal 247351) replays its opening for as long as nothing else is asked of it, so it is told to stand open
// (AnimKit 3890 "Hold") once it is in the world; a player who comes later sees it open
struct go_portal_to_tol_barad_caer_darrow : public GameObjectAI
{
    static constexpr uint16 AnimKitHold = 3890;

    go_portal_to_tol_barad_caer_darrow(GameObject* go) : GameObjectAI(go) { }

    void UpdateAI(uint32 /*diff*/) override
    {
        if (_holding)
            return;

        _holding = true;
        me->SetAnimKitId(AnimKitHold, false);
    }

private:
    bool _holding = false;
};

} // namespace TolBaradWarlockScenario

// ---------------------------------------------------------------------------------------------------------------------
// Ritual Ruination (43254): Gul'dan's ritual at the Tomb of Sargeras (map 1220, the Broken Shore). Flow first, after
// Wowhead's acquisition video 37:05-44:24; the lines are the client's broadcast texts.
namespace RitualRuination
{
enum Data
{
    QUEST_RITUAL_RUINATION              = 43254,
    QUEST_OBJECTIVE_ALLARIS_KILLED      = 285267,
    QUEST_OBJECTIVE_ARTIFACT_LOOTED     = 285268,
    QUEST_OBJECTIVE_RITUAL_RUINED       = 285269,

    NPC_CREDIT_FEL_BAT_RIDE             = 110523,
    NPC_CREDIT_LISTENED_TO_GULDAN       = 110581,
    NPC_CREDIT_KILLED_ALLARIS           = 114337,
    NPC_GULDAN                          = 110533,
    NPC_IMAGE_OF_GULDAN                 = 110548,
    NPC_ALLARIS_RITUAL                  = 110556,
    NPC_ASPIRING_WARLOCK                = 110543,
    NPC_CALYDUS_ESCAPE                  = 109838,

    ITEM_SCEPTER_OF_SARGERAS            = 128941,

    SPELL_FLY_TO_FINALE                 = 219917, // linked summon of 219877: the ridden Fel Bat
    SPELL_TAKE_THE_SCEPTER              = 219839,
    SPELL_PORTAL_OVERLOAD               = 219920, // periodic: 219923 credits Ruin the ritual and removes the guise
    SPELL_FEL_CHANNELING                = 215282,
    SPELL_LEGION_HOLOGRAM               = 194150,

    POINT_ALTAR_END                     = 1,
    POINT_GULDAN_PAUSE                  = 1,
    POINT_GULDAN_PORTAL                 = 2,
    POINT_ALLARIS_FIGHT                 = 1,

    SAY_GULDAN_THE_BOOK_IS_HERE         = 0, // 117564
    SAY_GULDAN_BOTH_DONE_WELL           = 1, // 117565
    SAY_GULDAN_AMPLIFY                  = 2, // 117566
    SAY_GULDAN_ANCHOR                   = 3, // 117567
    SAY_GULDAN_ONLY_ONE                 = 4, // 117576
    SAY_IMAGE_THE_VICTOR                = 0, // 117590
    SAY_IMAGE_LET_US_BEGIN              = 1, // 120133
    SAY_IMAGE_THE_TIME_HAS_COME         = 2, // 117591
    SAY_ALLARIS_WHICH_OF_US             = 0, // 117568
    SAY_ALLARIS_FOES_AFTER_ALL          = 1, // 117582
    SAY_ALLARIS_TRUE_POWER              = 2, // 117586
    SAY_ALLARIS_SLAIN                   = 3, // 117588
    SAY_CALYDUS_TIME_TO_GO              = 0  // 118551
};

// The ride: the Fel Bat at Krasus' Landing (110479) is clicked, its spell "Fly to Finale" (219917) summons the one that is
// ridden (110480, vehicle 4964), and that one flies the client's own TaxiPath 5747 down to the ritual
constexpr uint32 TAXI_PATH_FLY_TO_FINALE = 5747;
constexpr uint32 POINT_FEL_BAT_LANDED = 1;
constexpr float FEL_BAT_FLIGHT_SPEED = 32.0f; // a flight master's
constexpr float FEL_BAT_LANDING_Z = 78.0f;    // the path ends 8 yd above the ground
Position const KrasusLanding = { -822.0f, 4256.0f, 745.85f, 3.14f };

// 110480 - Fel Bat, the ride to the ritual
struct npc_fel_bat_ritual_ruination : public ScriptedAI
{
    using ScriptedAI::ScriptedAI;

    void InitializeAI() override
    {
        me->SetReactState(REACT_PASSIVE);
        me->SetDisableGravity(true);
    }

    void IsSummonedBy(WorldObject* summoner) override
    {
        Player* player = summoner->ToPlayer();
        if (!player)
            return;

        _rider = player->GetGUID();
        _scheduler.Schedule(200ms, [this](TaskContext)
        {
            Player* rider = ObjectAccessor::GetPlayer(*me, _rider);
            if (rider && rider->IsAlive() && me->GetVehicleKit())
                rider->CastSpell(me, VEHICLE_SPELL_RIDE_HARDCODED, true);
            else
                Leave();
        });
    }

    void PassengerBoarded(Unit* passenger, int8 /*seatId*/, bool apply) override
    {
        if (passenger->GetGUID() != _rider)
            return;

        if (apply)
        {
            _scheduler.Schedule(1s, [this](TaskContext) { TakeOff(); });
            return;
        }

        if (_landed)
            return;

        // the ride broke off in the air: back to Krasus' Landing instead of a fall
        _scheduler.CancelAll();
        if (Player* rider = passenger->ToPlayer())
            if (rider->IsAlive())
                rider->NearTeleportTo(KrasusLanding);
        me->DespawnOrUnsummon(1s);
    }

    void MovementInform(uint32 type, uint32 id) override
    {
        if (type != EFFECT_MOTION_TYPE || id != POINT_FEL_BAT_LANDED || _landed)
            return;

        _landed = true;
        if (Player* rider = ObjectAccessor::GetPlayer(*me, _rider))
            rider->KilledMonsterCredit(NPC_CREDIT_FEL_BAT_RIDE, me->GetGUID()); // 43254 has NO_CREDIT_FOR_PROXY: a credit needs a source guid
        if (Vehicle* vehicle = me->GetVehicleKit())
            vehicle->RemoveAllPassengers();
        // Gul'dan calls from the ritual as the bat sets down (the recording, 39:02)
        _scheduler.Schedule(2s, [this](TaskContext)
        {
            Player* rider = ObjectAccessor::GetPlayer(*me, _rider);
            if (!rider || rider->GetQuestObjectiveData(QUEST_RITUAL_RUINATION, QUEST_OBJECTIVE_ALLARIS_KILLED) > 0)
                return;
            if (Creature* guldan = me->FindNearestCreature(NPC_GULDAN, 200.0f))
                guldan->AI()->Talk(SAY_GULDAN_THE_BOOK_IS_HERE, rider);
        });
        _scheduler.Schedule(3s, [this](TaskContext) { Leave(); });
    }

    void UpdateAI(uint32 diff) override
    {
        _scheduler.Update(diff);
    }

private:
    void TakeOff()
    {
        me->GetMotionMaster()->LaunchMoveSpline([this](Movement::MoveSplineInit& init)
        {
            Movement::PointsArray path;
            path.emplace_back(me->GetPositionX(), me->GetPositionY(), me->GetPositionZ());
            for (TaxiPathNodeEntry const* node : sTaxiPathNodesByPath[TAXI_PATH_FLY_TO_FINALE])
                path.emplace_back(node->Loc.X, node->Loc.Y, node->Loc.Z);
            path.emplace_back(path.back().x, path.back().y, FEL_BAT_LANDING_Z);
            init.MovebyPath(path);
            init.SetFly();
            init.SetSmooth();
            init.SetUncompressed();
            init.SetVelocity(FEL_BAT_FLIGHT_SPEED);
        }, POINT_FEL_BAT_LANDED);
    }

    // the rider's "Fly to Finale" ends with the bat
    void Leave()
    {
        if (Player* rider = ObjectAccessor::GetPlayer(*me, _rider))
            rider->RemoveAurasDueToSpell(SPELL_FLY_TO_FINALE);
        me->DespawnOrUnsummon();
    }

    TaskScheduler _scheduler;
    ObjectGuid _rider;
    bool _landed = false;
};

// A logout ends the ride where it is: the player is saved there, with "Fly to Finale" still on, which would keep the next
// click from summoning a bat. The aura goes at the login, and whoever is high in the air starts again from Krasus' Landing
class player_warlock_fel_bat_ride : public PlayerScript
{
public:
    player_warlock_fel_bat_ride() : PlayerScript("player_warlock_fel_bat_ride") { }

    void OnLogin(Player* player, bool /*firstLogin*/) override
    {
        if (!player->HasAura(SPELL_FLY_TO_FINALE))
            return;

        player->RemoveAurasDueToSpell(SPELL_FLY_TO_FINALE);
        float const floor = player->GetMap()->GetHeight(player->GetPhaseShift(), player->GetPositionX(), player->GetPositionY(), player->GetPositionZ());
        if (player->IsAlive() && player->GetPositionZ() - floor > 30.0f)
            player->m_Events.AddEventAtOffset([player] { player->NearTeleportTo(KrasusLanding); }, 500ms);
    }
};

// The meeting, timed and placed from the recording (39:39-40:53): Gul'dan walks off towards the portal during his third line,
// stops at the foot of the rise when Allaris calls after him, and goes on once he has answered
Position const GuldanPausePosition = { -627.12f, 2558.51f, 83.69f };
Position const GuldanPortalPosition = { -592.36f, 2508.73f, 89.14f }; // halfway up the steps, in the middle; he fades from there
Position const AllarisFightPosition = { -633.27f, 2566.83f, 82.39f };
Position const ImageOfGuldanPosition = { -622.67f, 2578.36f, 85.9f, 2.2361f }; // in the Communicator (252045)

static Creature* FindFriendlyAllaris(Creature const* near)
{
    Creature* allaris = near->FindNearestCreature(NPC_ALLARIS_RITUAL, 80.0f);
    return allaris && allaris->GetFaction() != FACTION_MONSTER ? allaris : nullptr;
}

// 110533 - Gul'dan at the ritual: he greets the two aspirants, sets them against each other and leaves through the portal
struct npc_guldan_ritual_ruination : public ScriptedAI
{
    using ScriptedAI::ScriptedAI;

    void JustAppeared() override
    {
        _scheduler.CancelAll();
        _started = false;
        // Left over from a fight nobody finished
        if (Creature* allaris = me->FindNearestCreature(NPC_ALLARIS_RITUAL, 80.0f))
            if (allaris->GetFaction() == FACTION_MONSTER && !allaris->IsEngaged())
                allaris->DespawnOrUnsummon(0s, 1s);
    }

    void MoveInLineOfSight(Unit* who) override
    {
        Player* player = who->ToPlayer();
        if (_started || !player || !me->IsWithinDistInMap(player, 35.0f)
            || player->GetQuestStatus(QUEST_RITUAL_RUINATION) != QUEST_STATUS_INCOMPLETE
            || player->GetQuestObjectiveData(QUEST_RITUAL_RUINATION, QUEST_OBJECTIVE_ALLARIS_KILLED) > 0
            || !FindFriendlyAllaris(me))
            return;

        _started = true;
        ObjectGuid const playerGuid = player->GetGUID();
        Talk(SAY_GULDAN_BOTH_DONE_WELL, player);
        _scheduler.Schedule(12s, [this, playerGuid](TaskContext /*context*/) { Talk(SAY_GULDAN_AMPLIFY, Get(playerGuid)); })
            .Schedule(33s, [this, playerGuid](TaskContext /*context*/) { Talk(SAY_GULDAN_ANCHOR, Get(playerGuid)); })
            .Schedule(34500ms, [this](TaskContext /*context*/)
            {
                me->SetWalk(true);
                me->GetMotionMaster()->MovePoint(POINT_GULDAN_PAUSE, GuldanPausePosition);
            })
            .Schedule(47s, [this, playerGuid](TaskContext /*context*/)
            {
                if (Creature* allaris = FindFriendlyAllaris(me))
                {
                    allaris->SetStandState(UNIT_STAND_STATE_STAND);
                    allaris->AI()->Talk(SAY_ALLARIS_WHICH_OF_US, Get(playerGuid));
                }
            })
            .Schedule(56s, [this, playerGuid](TaskContext /*context*/) { Talk(SAY_GULDAN_ONLY_ONE, Get(playerGuid)); })
            .Schedule(60s, [this, playerGuid](TaskContext /*context*/)
            {
                if (Player* player = Get(playerGuid))
                    player->KilledMonsterCredit(NPC_CREDIT_LISTENED_TO_GULDAN, me->GetGUID());
                if (Creature* allaris = FindFriendlyAllaris(me))
                    allaris->AI()->SetGUID(playerGuid, 0);
                me->GetMotionMaster()->MovePoint(POINT_GULDAN_PORTAL, GuldanPortalPosition);
            });
    }

    void MovementInform(uint32 type, uint32 id) override
    {
        if (type == POINT_MOTION_TYPE && id == POINT_GULDAN_PORTAL)
            me->DespawnOrUnsummon(0s, 5min);
    }

    void UpdateAI(uint32 diff) override
    {
        _scheduler.Update(diff);
    }

private:
    Player* Get(ObjectGuid guid) const { return ObjectAccessor::GetPlayer(*me, guid); }
    TaskScheduler _scheduler;
    bool _started = false;
};

// 110556 - Allaris Narassin, the other aspirant: once Gul'dan says only one is needed, Allaris runs in front of the warlock
// and attacks
struct npc_allaris_ritual_ruination : public ScriptedAI
{
    using ScriptedAI::ScriptedAI;

    void JustAppeared() override
    {
        _scheduler.CancelAll();
        _wounded = false;
        me->RestoreFaction();
        Position home;
        me->GetRespawnPosition(home.m_positionX, home.m_positionY, home.m_positionZ);
        home.SetOrientation(me->GetOrientation());
        me->SetHomePosition(home);
        me->SetStandState(UNIT_STAND_STATE_KNEEL);
    }

    // Gul'dan has given the answer
    void SetGUID(ObjectGuid const& playerGuid, int32 /*id*/) override
    {
        _playerGuid = playerGuid;
        _scheduler.Schedule(5s, [this](TaskContext /*context*/)
        {
            me->SetWalk(false);
            me->GetMotionMaster()->MovePoint(POINT_ALLARIS_FIGHT, AllarisFightPosition);
        });
    }

    void MovementInform(uint32 type, uint32 id) override
    {
        if (type != POINT_MOTION_TYPE || id != POINT_ALLARIS_FIGHT)
            return;

        me->SetHomePosition(me->GetPosition());
        if (Player* player = ObjectAccessor::GetPlayer(*me, _playerGuid))
            me->SetFacingToObject(player);
        _scheduler.Schedule(3s, [this](TaskContext /*context*/)
        {
            Talk(SAY_ALLARIS_FOES_AFTER_ALL, ObjectAccessor::GetPlayer(*me, _playerGuid));
        }).Schedule(4500ms, [this](TaskContext /*context*/)
        {
            Player* player = ObjectAccessor::GetPlayer(*me, _playerGuid);
            me->SetFaction(FACTION_MONSTER);
            if (player && player->IsAlive() && me->IsWithinDistInMap(player, 80.0f))
                AttackStart(player);
        });
    }

    void DamageTaken(Unit* /*attacker*/, uint32& damage, DamageEffectType /*damageType*/, SpellInfo const* /*spellInfo*/) override
    {
        if (_wounded || !me->HealthBelowPctDamaged(50, damage) || damage >= me->GetHealth())
            return;
        _wounded = true;
        Talk(SAY_ALLARIS_TRUE_POWER, me->GetVictim());
    }

    // The warlock lost or ran. While Gul'dan is away Allaris waits for another try; with him back, the meeting starts over
    void JustReachedHome() override
    {
        _wounded = false;
        if (me->GetFaction() == FACTION_MONSTER && me->FindNearestCreature(NPC_GULDAN, 60.0f))
            me->DespawnOrUnsummon(0s, 1s);
    }

    void JustDied(Unit* killer) override
    {
        Player* player = killer ? killer->GetCharmerOrOwnerPlayerOrPlayerItself() : nullptr;
        Talk(SAY_ALLARIS_SLAIN, player);
        if (!player)
            return;
        player->KilledMonsterCredit(NPC_CREDIT_KILLED_ALLARIS, me->GetGUID());
        if (player->GetQuestStatus(QUEST_RITUAL_RUINATION) == QUEST_STATUS_INCOMPLETE)
            player->SummonCreature(NPC_IMAGE_OF_GULDAN, ImageOfGuldanPosition, TEMPSUMMON_TIMED_DESPAWN, 15min, 0, 0, player->GetGUID());
    }

    void UpdateAI(uint32 diff) override
    {
        _scheduler.Update(diff);
        UpdateVictim();
    }

private:
    TaskScheduler _scheduler;
    ObjectGuid _playerGuid;
    bool _wounded = false;
};

// 110548 - Image of Gul'dan: from the far side of the portal he speaks through the Communicator (the recording, 41:54-42:50),
// to the one who won
struct npc_image_of_guldan_ritual_ruination : public ScriptedAI
{
    using ScriptedAI::ScriptedAI;

    void IsSummonedBy(WorldObject* summoner) override
    {
        _playerGuid = summoner->GetGUID();
        me->SetDisableGravity(true);
        DoCastSelf(SPELL_LEGION_HOLOGRAM, true);
        _scheduler.Schedule(6s, GROUP_BEFORE_THE_SCEPTER, [this](TaskContext /*context*/) { Talk(SAY_IMAGE_THE_VICTOR, Get()); })
            .Schedule(26s, GROUP_BEFORE_THE_SCEPTER, [this](TaskContext /*context*/) { Talk(SAY_IMAGE_LET_US_BEGIN, Get()); })
            .Schedule(1s, [this](TaskContext context)
            {
                Player* player = Get();
                if (!player || player->GetQuestStatus(QUEST_RITUAL_RUINATION) != QUEST_STATUS_INCOMPLETE
                    || player->GetQuestObjectiveData(QUEST_RITUAL_RUINATION, QUEST_OBJECTIVE_RITUAL_RUINED) > 0)
                {
                    me->DespawnOrUnsummon();
                    return;
                }
                if (!_scepterTaken && player->GetQuestObjectiveData(QUEST_RITUAL_RUINATION, QUEST_OBJECTIVE_ARTIFACT_LOOTED) > 0)
                {
                    context.CancelGroup(GROUP_BEFORE_THE_SCEPTER);
                    if (!player->HasAura(SPELL_TAKE_THE_SCEPTER)) // the scene
                    {
                        _scepterTaken = true;
                        Talk(SAY_IMAGE_THE_TIME_HAS_COME, player);
                    }
                }
                context.Repeat(1s);
            });
    }

    void UpdateAI(uint32 diff) override
    {
        _scheduler.Update(diff);
    }

private:
    static constexpr uint32 GROUP_BEFORE_THE_SCEPTER = 1;

    Player* Get() const { return ObjectAccessor::GetPlayer(*me, _playerGuid); }
    TaskScheduler _scheduler;
    ObjectGuid _playerGuid;
    bool _scepterTaken = false;
};

// 219839 - Scepter of Sargeras (the click on the Scepter on the altar): FORCE_EQUIP_ITEM is not handled by this core,
// so the Scepter is given and equipped here. The scene 1365, its root and the credit are data
class spell_warlock_take_the_scepter : public SpellScript
{
    void HandleEquip(SpellEffIndex /*effIndex*/) const
    {
        Player* player = GetHitPlayer();
        if (!player || player->HasItemCount(ITEM_SCEPTER_OF_SARGERAS, 1, true))
            return;

        uint16 dest = 0;
        if (player->CanEquipNewItem(NULL_SLOT, dest, ITEM_SCEPTER_OF_SARGERAS, false) == EQUIP_ERR_OK)
            player->EquipNewItem(dest, ITEM_SCEPTER_OF_SARGERAS, ItemContext::NONE, true);
        else
            player->AddItem(ITEM_SCEPTER_OF_SARGERAS, 1);
    }

    // The Scepter is gone from the altar
    void HandleAfterHit()
    {
        if (Player* player = GetHitPlayer())
            player->UpdateObjectVisibility();
    }

    void Register() override
    {
        OnEffectHitTarget += SpellEffectFn(spell_warlock_take_the_scepter::HandleEquip, EFFECT_2, SPELL_EFFECT_FORCE_EQUIP_ITEM);
        AfterHit += SpellHitFn(spell_warlock_take_the_scepter::HandleAfterHit);
    }
};

static bool CanRuinTheRitual(Player* player)
{
    return player->GetQuestStatus(QUEST_RITUAL_RUINATION) == QUEST_STATUS_INCOMPLETE
        && player->GetQuestObjectiveData(QUEST_RITUAL_RUINATION, QUEST_OBJECTIVE_ARTIFACT_LOOTED) > 0
        && player->GetQuestObjectiveData(QUEST_RITUAL_RUINATION, QUEST_OBJECTIVE_RITUAL_RUINED) == 0
        && !player->HasAura(SPELL_PORTAL_OVERLOAD);
}

// 110543 - Aspiring Shadow Council Warlock: the altar (252046) calls one from each side up to its ends, where they channel
// until it lets them go
struct npc_ritual_ruination_warlock : public ScriptedAI
{
    using ScriptedAI::ScriptedAI;

    void Reset() override
    {
        _altar.Clear();
    }

    void SetGUID(ObjectGuid const& guid, int32 /*id*/) override
    {
        _altar = guid;
        if (guid.IsEmpty())
        {
            me->RemoveAurasDueToSpell(SPELL_FEL_CHANNELING);
            me->GetMotionMaster()->Clear();
            me->GetMotionMaster()->MoveTargetedHome();
        }
        else if (GameObject* altar = ObjectAccessor::GetGameObject(*me, guid))
        {
            // beside the end of the altar on this side: its length runs along its local y
            Position const end = altar->GetPositionWithOffset({ 0.0f, IsLeftOf(altar) ? 4.5f : -4.5f, 0.0f });
            me->SetWalk(false);
            me->GetMotionMaster()->MovePoint(POINT_ALTAR_END, end);
        }
    }

    void MovementInform(uint32 type, uint32 id) override
    {
        if (type != POINT_MOTION_TYPE || id != POINT_ALTAR_END)
            return;

        if (GameObject* altar = ObjectAccessor::GetGameObject(*me, _altar))
        {
            me->SetFacingToObject(altar);
            // turning ends the spell, so once the turn is done
            me->m_Events.AddEventAtOffset([this]
            {
                if (!_altar.IsEmpty())
                    DoCastSelf(SPELL_FEL_CHANNELING, true);
            }, 500ms);
        }
    }

    bool IsLeftOf(GameObject const* altar) const
    {
        return altar->GetRelativeAngle(me) < float(M_PI);
    }

private:
    ObjectGuid _altar;
};

// 252046 - Legion Altar: with the Scepter in hand, a click turns the ritual's portals on its masters (the recording, 43:04).
// While it waits for that click, a warlock channels at each end of it (42:55)
struct go_ritual_ruination_altar : public GameObjectAI
{
    go_ritual_ruination_altar(GameObject* go) : GameObjectAI(go) { }

    bool OnGossipHello(Player* player) override
    {
        if (CanRuinTheRitual(player))
            player->CastSpell(player, SPELL_PORTAL_OVERLOAD, CastSpellExtraArgsInit{ .TriggerFlags = TRIGGERED_FULL_MASK });
        return true;
    }

    void UpdateAI(uint32 diff) override
    {
        _checkTimer += diff;
        if (_checkTimer < 1000)
            return;
        _checkTimer = 0;

        std::vector<Player*> players;
        me->GetPlayerListInGrid(players, 80.0f);
        bool const wanted = std::any_of(players.begin(), players.end(), [](Player const* player)
        {
            return player->GetQuestStatus(QUEST_RITUAL_RUINATION) == QUEST_STATUS_INCOMPLETE
                && player->GetQuestObjectiveData(QUEST_RITUAL_RUINATION, QUEST_OBJECTIVE_ARTIFACT_LOOTED) > 0
                && player->GetQuestObjectiveData(QUEST_RITUAL_RUINATION, QUEST_OBJECTIVE_RITUAL_RUINED) == 0
                && !player->HasAura(SPELL_TAKE_THE_SCEPTER); // the scene
        });

        if (!wanted)
        {
            _waited = 0;
            for (ObjectGuid const& guid : _warlocks)
                if (Creature* warlock = ObjectAccessor::GetCreature(*me, guid))
                    warlock->AI()->SetGUID(ObjectGuid::Empty, 0);
            _warlocks.clear();
        }
        else if (_warlocks.empty() && ++_waited > 6)
            CallWarlocks();
    }

private:
    // the nearest one on each side
    void CallWarlocks()
    {
        std::vector<Creature*> warlocks;
        me->GetCreatureListWithEntryInGrid(warlocks, NPC_ASPIRING_WARLOCK, 60.0f);
        std::array<Creature*, 2> nearest = { };
        for (Creature* warlock : warlocks)
        {
            if (!warlock->IsAlive())
                continue;
            Creature*& side = nearest[me->GetRelativeAngle(warlock) < float(M_PI) ? 0 : 1];
            if (!side || me->GetDistance(warlock) < me->GetDistance(side))
                side = warlock;
        }

        for (Creature* warlock : nearest)
        {
            if (!warlock)
                continue;
            _warlocks.push_back(warlock->GetGUID());
            warlock->AI()->SetGUID(me->GetGUID(), 0);
        }
    }

    GuidVector _warlocks;
    uint32 _checkTimer = 0;
    uint32 _waited = 0;
};

// 1220019 - Scepter of Sargeras (upright over the altar): free to take once Allaris is slain
struct go_ritual_ruination_scepter : public GameObjectAI
{
    go_ritual_ruination_scepter(GameObject* go) : GameObjectAI(go) { }

    bool OnGossipHello(Player* player) override
    {
        if (player->GetQuestStatus(QUEST_RITUAL_RUINATION) == QUEST_STATUS_INCOMPLETE
            && player->GetQuestObjectiveData(QUEST_RITUAL_RUINATION, QUEST_OBJECTIVE_ALLARIS_KILLED) > 0
            && player->GetQuestObjectiveData(QUEST_RITUAL_RUINATION, QUEST_OBJECTIVE_ARTIFACT_LOOTED) == 0)
            player->CastSpell(player, SPELL_TAKE_THE_SCEPTER, CastSpellExtraArgsInit{ .TriggerFlags = TRIGGERED_FULL_MASK });
        return true;
    }
};

// 219923 - Portal Overload (the tick): the ritual is ruined, and Calydus's way out is open (110476, seen from here on;
// its click casts 219705). He calls from beside it ("Quick, quick, through my portal! Flee!")
Position const CalydusAtTheEscapePortal = { -690.5f, 2649.5f, 77.6f, 5.36f };

class spell_warlock_portal_overload : public SpellScript
{
    void HandleAfterHit() const
    {
        // Its script effect hits everyone in 20 yd: once, for the caster
        Player* player = GetCaster()->ToPlayer();
        if (!player || GetHitUnit() != player || player->GetQuestStatus(QUEST_RITUAL_RUINATION) != QUEST_STATUS_INCOMPLETE)
            return;

        player->UpdateObjectVisibility();
        if (Creature* calydus = player->SummonCreature(NPC_CALYDUS_ESCAPE, CalydusAtTheEscapePortal, TEMPSUMMON_TIMED_DESPAWN, 1min))
            calydus->AI()->Talk(SAY_CALYDUS_TIME_TO_GO, player);
    }

    void Register() override
    {
        AfterHit += SpellHitFn(spell_warlock_portal_overload::HandleAfterHit);
    }
};
} // namespace RitualRuination

// ---------------------------------------------------------------------------------------------------------------------
// The hall opening: The Heart of the Dreadscar's way in from the Circle (40731), the Felblood Altar (40821 Power
// Overwhelming) and Ritssyn's soul flame (40823 Rebuilding the Council) in the Dreadscar Rift (map 1107)
namespace DreadscarRiftOpening
{
enum Data
{
    QUEST_THE_HEART_OF_THE_DREADSCAR    = 40731,
    QUEST_POWER_OVERWHELMING            = 40821,
    QUEST_REBUILDING_THE_COUNCIL        = 40823,

    NPC_CREDIT_RITSSYN_RESURRECTED      = 101969,
    NPC_RITSSYN_HALL                    = 101921,
    QUEST_THE_PATH_OF_THE_DREADSCAR     = 40824,
    NPC_RITSSYN_LEADING                 = 106622,

    MAP_DREADSCAR_RIFT_SCENARIO         = 1522
};

// The Finale's front entrance (WorldSafeLocs 5333), where 998 starts
Position const HeartOfTheDreadscarEntrance = { 3088.24f, 832.72f, 244.97f, 1.37f };

// 101433 - Summoning Portal, the New Blood ritual's gateway, standing open in the Circle while The Heart of the Dreadscar
// is incomplete (phase 6765): the vortex hangs in its arch as it did during the ritual, and walking into it enters 998.
// It cannot be clicked; the client has no areatrigger here, so the portal watches for the warlock itself
struct npc_heart_of_the_dreadscar_gateway : public ScriptedAI
{
    using ScriptedAI::ScriptedAI;

    static constexpr uint32 NPC_NETHER_PORTAL = 74974;
    static constexpr float VortexHeight = 6.0f;   // as on the ritual's gateway
    static constexpr float VortexScale = 1.5f;
    static constexpr float EnterRange = 3.5f;
    static constexpr float EnterHeight = 4.0f;

    void JustAppeared() override
    {
        me->ReplaceAllNpcFlags(UNIT_NPC_FLAG_NONE);
        me->SetUninteractible(true);
        me->SetImmuneToAll(true);

        if (ObjectAccessor::GetCreature(*me, _vortex))
            return;
        if (Creature* vortex = me->SummonCreature(NPC_NETHER_PORTAL, me->GetPositionX(), me->GetPositionY(),
            me->GetPositionZ() + VortexHeight, me->GetOrientation(), TEMPSUMMON_MANUAL_DESPAWN))
        {
            vortex->SetDisableGravity(true);
            vortex->SetObjectScale(VortexScale);
            vortex->SetUninteractible(true);
            vortex->SetImmuneToAll(true);
            _vortex = vortex->GetGUID();
        }
    }

    void UpdateAI(uint32 diff) override
    {
        _checkTimer += diff;
        if (_checkTimer < 500)
            return;
        _checkTimer = 0;

        std::list<Player*> players;
        me->GetPlayerListInGrid(players, EnterRange);
        for (Player* player : players)
            if (player->IsAlive() && !player->IsBeingTeleported() && std::abs(player->GetPositionZ() - me->GetPositionZ()) < EnterHeight
                && player->GetClass() == CLASS_WARLOCK && player->GetQuestStatus(QUEST_THE_HEART_OF_THE_DREADSCAR) == QUEST_STATUS_INCOMPLETE)
                player->TeleportTo(MAP_DREADSCAR_RIFT_SCENARIO, HeartOfTheDreadscarEntrance.GetPositionX(), HeartOfTheDreadscarEntrance.GetPositionY(),
                    HeartOfTheDreadscarEntrance.GetPositionZ(), HeartOfTheDreadscarEntrance.GetOrientation());
    }

private:
    ObjectGuid _vortex;
    uint32 _checkTimer = 0;
};

// Felblood Altar (fork template 1107001, an artifact forge): Power Overwhelming asks for the first trait, so while the
// quest is open and nothing is bought the altar tops the Scepter up to the first trait's cost (the DK Soul Forge pattern)
struct go_felblood_altar : public GameObjectAI
{
    go_felblood_altar(GameObject* go) : GameObjectAI(go) { }

    // The altar rests as the pool; while a warlock has the forge open its centre block rises with the artifact over it,
    // and it sinks again once nobody who opened it is still standing at it
    static constexpr float FORGE_USER_RANGE = 8.0f;

    GuidSet _forgeUsers;
    uint32 _checkTimer = 0;

    void UpdateAI(uint32 diff) override
    {
        if (_forgeUsers.empty())
            return;

        if (_checkTimer > diff)
        {
            _checkTimer -= diff;
            return;
        }
        _checkTimer = 1000;

        for (auto itr = _forgeUsers.begin(); itr != _forgeUsers.end();)
        {
            Player* user = ObjectAccessor::GetPlayer(*me, *itr);
            if (!user || !user->IsWithinDist(me, FORGE_USER_RANGE))
                itr = _forgeUsers.erase(itr);
            else
                ++itr;
        }

        if (_forgeUsers.empty())
            me->SetGoState(GO_STATE_READY);
    }

    bool OnGossipHello(Player* player) override
    {
        _forgeUsers.insert(player->GetGUID());
        _checkTimer = 1000;
        me->SetGoState(GO_STATE_ACTIVE);

        if (player->GetQuestStatus(QUEST_POWER_OVERWHELMING) != QUEST_STATUS_INCOMPLETE)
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

// Soul flame on its pedestal (fork template 1107002) in the bone cave (video 48:48): touching it raises Ritssyn, who is
// seen by entry once Rebuilding the Council is complete
struct go_ritssyn_soul_flame : public GameObjectAI
{
    go_ritssyn_soul_flame(GameObject* go) : GameObjectAI(go) { }

    bool OnGossipHello(Player* player) override
    {
        if (player->GetQuestStatus(QUEST_REBUILDING_THE_COUNCIL) == QUEST_STATUS_INCOMPLETE)
        {
            player->KilledMonsterCredit(NPC_CREDIT_RITSSYN_RESURRECTED, me->GetGUID());
            player->UpdateObjectVisibility();
        }
        return true;
    }
};
// Ritssyn lies dead in the pit while Rebuilding the Council is in the log; a Soulstone click (201060) brings him back
// for the objective, and he gets up, speaks, and takes the quest in there. He lies down again once nobody is about.
// Lying, he offers only the click (a quest marker would take the click's place); standing, only the quest.
struct npc_ritssyn_in_the_pit : public ScriptedAI
{
    npc_ritssyn_in_the_pit(Creature* creature) : ScriptedAI(creature) { }

    static constexpr uint32 SPELL_SOULSTONE_RITSSYN = 201060;
    static constexpr uint8 SAY_RITSSYN_I_LIVE = 10;
    static constexpr uint8 SAY_RITSSYN_PIT_LORD = 11;
    static constexpr uint8 SAY_RITSSYN_REST_OF_THE_COUNCIL = 12;
    static constexpr uint32 GROUP_LIE_DOWN = 1;
    static constexpr uint32 POINT_RITSSYN_UP_THE_PIT = 1;
    // Where he walks once raised, and takes the quest in (walked in the client)
    static constexpr Position RitssynUpThePit = { 2984.95f, 1158.08f, 211.81f, 5.5f };

    void Reset() override
    {
        _scheduler.CancelAll();
        LieDown();
    }

    void LieDown()
    {
        if (me->GetExactDist2d(me->GetHomePosition()) > 0.5f)
            me->NearTeleportTo(me->GetHomePosition());
        me->SetStandState(UNIT_STAND_STATE_DEAD);
        me->ReplaceAllNpcFlags(UNIT_NPC_FLAG_SPELLCLICK);
    }

    void GetUp()
    {
        me->SetStandState(UNIT_STAND_STATE_STAND);
        me->ReplaceAllNpcFlags(UNIT_NPC_FLAG_NONE);
        _scheduler.CancelGroup(GROUP_LIE_DOWN);
        _scheduler.Schedule(2min, GROUP_LIE_DOWN, [this](TaskContext context)
        {
            if (me->SelectNearestPlayer(30.0f))
            {
                context.Repeat(30s);
                return;
            }
            LieDown();
        });
    }

    // A warlock who raised him earlier (before a restart) finds him up again to hand the quest in
    void MoveInLineOfSight(Unit* who) override
    {
        if (me->GetStandState() != UNIT_STAND_STATE_DEAD || !who->IsPlayer() || !me->IsWithinDist(who, 20.0f))
            return;

        if (who->ToPlayer()->GetQuestStatus(QUEST_REBUILDING_THE_COUNCIL) == QUEST_STATUS_COMPLETE)
        {
            GetUp();
            me->NearTeleportTo(RitssynUpThePit);
            me->ReplaceAllNpcFlags(UNIT_NPC_FLAG_QUESTGIVER);
        }
    }

    void MovementInform(uint32 type, uint32 id) override
    {
        if (type != POINT_MOTION_TYPE || id != POINT_RITSSYN_UP_THE_PIT)
            return;

        me->SetFacingTo(RitssynUpThePit.GetOrientation());
        me->ReplaceAllNpcFlags(UNIT_NPC_FLAG_QUESTGIVER);
    }

    void SpellHit(WorldObject* caster, SpellInfo const* spellInfo) override
    {
        if (spellInfo->Id != SPELL_SOULSTONE_RITSSYN)
            return;

        Player* player = caster->ToPlayer();
        if (!player || player->GetQuestStatus(QUEST_REBUILDING_THE_COUNCIL) != QUEST_STATUS_INCOMPLETE)
            return;

        player->KilledMonsterCredit(NPC_CREDIT_RITSSYN_RESURRECTED, me->GetGUID());

        ObjectGuid playerGuid = player->GetGUID();
        _scheduler.CancelAll();
        GetUp();
        me->SetFacingToObject(player);
        // He gets up, sinks to a knee to catch his breath, then stands to speak to the warlock
        _scheduler
            .Schedule(1500ms, [this, playerGuid](TaskContext /*context*/)
            {
                me->SetStandState(UNIT_STAND_STATE_KNEEL);
                if (Player* player = ObjectAccessor::GetPlayer(*me, playerGuid))
                    Talk(SAY_RITSSYN_I_LIVE, player);
            })
            .Schedule(4500ms, [this, playerGuid](TaskContext /*context*/)
            {
                me->SetStandState(UNIT_STAND_STATE_STAND);
                if (Player* player = ObjectAccessor::GetPlayer(*me, playerGuid))
                    Talk(SAY_RITSSYN_PIT_LORD, player);
                // He talks on the way up to his spot
                me->GetMotionMaster()->MovePoint(POINT_RITSSYN_UP_THE_PIT, RitssynUpThePit, true, {}, {}, MovementWalkRunSpeedSelectionMode::ForceWalk);
            })
            .Schedule(11s, [this, playerGuid](TaskContext /*context*/)
            {
                if (Player* player = ObjectAccessor::GetPlayer(*me, playerGuid))
                    Talk(SAY_RITSSYN_REST_OF_THE_COUNCIL, player);
            });
    }

    void UpdateAI(uint32 diff) override
    {
        _scheduler.Update(diff);
    }

private:
    TaskScheduler _scheduler;
};
// The click on Ritssyn's body is instant: he simply gets up
class spell_warlock_soulstone_ritssyn : public SpellScript
{
    int32 CalcCastTime(int32 castTime) override
    {
        if (Unit* target = GetExplTargetUnit())
            if (target->GetEntry() == NPC_RITSSYN_HALL)
                return 0;
        return castTime;
    }

    void Register() override { }
};
// The Path of the Dreadscar (40824): once the warlock takes it from Ritssyn by his soul flame, Ritssyn sets off up to the
// Command Map, where his spawn by the map takes the quest in. The walking Ritssyn is the warlock's own summon (another
// Ritssyn entry, phased like them); he does not wait: once the warlock is out of sight of him or at the map first, or he
// is there, he goes, and the one by the map is what the warlock sees.
struct npc_ritssyn_leads_to_the_command_map : public ScriptedAI
{
    npc_ritssyn_leads_to_the_command_map(Creature* creature) : ScriptedAI(creature) { }

    static constexpr uint32 POINT_COMMAND_MAP = 1;
    static constexpr float LEAVE_BEHIND_DISTANCE = 50.0f;
    static constexpr float AT_THE_MAP_DISTANCE = 12.0f;
    static constexpr Position RitssynByTheCommandMap = { 3039.5f, 897.0f, 247.45f };

    void IsSummonedBy(WorldObject* summoner) override
    {
        _playerGuid = summoner->GetGUID();
        WalkOn();
        _scheduler.Schedule(1s, [this](TaskContext context)
        {
            Player* player = ObjectAccessor::GetPlayer(*me, _playerGuid);
            if (!player || player->GetQuestStatus(QUEST_THE_PATH_OF_THE_DREADSCAR) == QUEST_STATUS_NONE
                || !me->IsWithinDist(player, LEAVE_BEHIND_DISTANCE)
                || player->GetExactDist2d(RitssynByTheCommandMap) < AT_THE_MAP_DISTANCE)
            {
                me->DespawnOrUnsummon();
                return;
            }
            context.Repeat();
        });
    }

    void WalkOn()
    {
        me->GetMotionMaster()->MovePoint(POINT_COMMAND_MAP, RitssynByTheCommandMap, true, {}, {}, MovementWalkRunSpeedSelectionMode::ForceWalk);
    }

    void MovementInform(uint32 type, uint32 id) override
    {
        if (type != POINT_MOTION_TYPE || id != POINT_COMMAND_MAP)
            return;

        // A long way may come in pieces: walk on until he is there
        if (me->GetExactDist2d(RitssynByTheCommandMap) > 3.0f)
        {
            _scheduler.Schedule(1ms, [this](TaskContext /*context*/) { WalkOn(); });
            return;
        }
        me->DespawnOrUnsummon(500ms);
    }

    void UpdateAI(uint32 diff) override
    {
        _scheduler.Update(diff);
    }

private:
    ObjectGuid _playerGuid;
    TaskScheduler _scheduler;
};

struct npc_ritssyn_by_his_soul_flame : public ScriptedAI
{
    npc_ritssyn_by_his_soul_flame(Creature* creature) : ScriptedAI(creature) { }

    void OnQuestAccept(Player* player, Quest const* quest) override
    {
        if (quest->GetQuestId() == QUEST_THE_PATH_OF_THE_DREADSCAR)
            player->SummonCreature(NPC_RITSSYN_LEADING, me->GetPosition(), TEMPSUMMON_TIMED_DESPAWN, 10min);
    }
};
// The hall's Command Map is only a click target on the Battle Plans board (its model is a placeholder the client keeps
// small); grown, its click covers the whole board
struct npc_dreadscar_command_map : public ScriptedAI
{
    npc_dreadscar_command_map(Creature* creature) : ScriptedAI(creature) { }

    static constexpr float BOARD_SCALE = 9.0f;

    void Reset() override
    {
        me->SetObjectScale(BOARD_SCALE);
    }
};
} // namespace DreadscarRiftOpening

void AddSC_orderhall_warlock()
{
    {
        using namespace DreadscarRiftOpening;
        RegisterCreatureAI(npc_heart_of_the_dreadscar_gateway);
        RegisterGameObjectAI(go_felblood_altar);
        RegisterGameObjectAI(go_ritssyn_soul_flame);
        RegisterCreatureAI(npc_ritssyn_in_the_pit);
        RegisterCreatureAI(npc_ritssyn_by_his_soul_flame);
        RegisterCreatureAI(npc_dreadscar_command_map);
        RegisterCreatureAI(npc_ritssyn_leads_to_the_command_map);
        RegisterSpellScript(spell_warlock_soulstone_ritssyn);
    }
    {
        using namespace RitualRuination;
        new player_warlock_fel_bat_ride();
        RegisterCreatureAI(npc_fel_bat_ritual_ruination);
        RegisterCreatureAI(npc_guldan_ritual_ruination);
        RegisterCreatureAI(npc_allaris_ritual_ruination);
        RegisterCreatureAI(npc_image_of_guldan_ritual_ruination);
        RegisterCreatureAI(npc_ritual_ruination_warlock);
        RegisterSpellScript(spell_warlock_take_the_scepter);
        RegisterGameObjectAI(go_ritual_ruination_altar);
        RegisterGameObjectAI(go_ritual_ruination_scepter);
        RegisterSpellScript(spell_warlock_portal_overload);
    }
    {
        using namespace TolBaradWarlockScenario;
        new instance_tol_barad_warlock_scenario();
        RegisterSpellScript(spell_warlock_teleport_tol_barad);
        RegisterGameObjectAI(go_portal_to_tol_barad_caer_darrow);
        RegisterCreatureAI(npc_dark_sworn_survivor);
        RegisterCreatureAI(npc_allaris_tol_barad);
        RegisterCreatureAI(npc_tyranis_malem);
        RegisterCreatureAI(npc_nagaz_trap);
        RegisterCreatureAI(npc_occultharon);
        RegisterAreaTriggerAI(at_tol_barad_where_are_they);
        RegisterAreaTriggerAI(at_tol_barad_the_third_one);
        RegisterAreaTriggerAI(at_tol_barad_back_to_searching);
        RegisterAreaTriggerAI(at_tol_barad_back_to_the_manifest);
        RegisterAreaTriggerAI(at_tol_barad_baradin_hold);
        RegisterAreaTriggerAI(at_tol_barad_baradin_hold_portal);
        RegisterAreaTriggerAI(at_krasus_landing_calydus_post_scenario);
    }
    new player_warlock_finding_the_scepter();
    RegisterGameObjectAI(go_shadow_council_information);
    RegisterCreatureAI(npc_jergosh_the_invoker);
    RegisterCreatureAI(npc_calydus_caer_darrow);
    RegisterCreatureAI(npc_risstyns_portal);
    RegisterCreatureAI(npc_ritssyn_flamescowl_the_sixth);
    RegisterCreatureAI(npc_ritssyn_flamescowl_circle_of_wills);
    RegisterCreatureAI(npc_new_blood_summoning_portal);
    RegisterCreatureAI(npc_calydus_circle_of_wills);
    new playerchoice_the_tome_of_blighted_implements();
    RegisterSpellScript(spell_warlock_force_specialization);
}
