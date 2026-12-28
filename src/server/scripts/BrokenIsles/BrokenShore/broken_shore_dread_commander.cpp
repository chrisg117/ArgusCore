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
#include "DB2Stores.h"
#include "InstanceScript.h"
#include "MotionMaster.h"
#include "ScriptedCreature.h"
#include "TaskScheduler.h"
#include "broken_shore.h"

// Where he flies to before he comes down, and the way he flies over the beach until then (waypoint_path)
static constexpr Position ArganothAboveTheBeach = { 506.43f, 2075.75f, 30.28f };
static constexpr Position ArganothOnTheBeach = { 506.43f, 2075.75f, 0.83f };
static constexpr float ArganothFlightSpeed = 30.0f;

// How much of his health he has left when he says that the master will mend his flesh, which takes him 16 seconds.
// From the same sniff as the rest.
static constexpr int32 ArganothLowHealth = 45;

// What he says in the fight, and Jaina's warning, as broadcast texts. On retail they are the conversations 957 and 1050, from
// which the times are, and his last words cut them off. A 7.3.5 client plays both at once, and goes on with a voice when its
// conversation is removed. So here each voice is a sound of the speaker's, which can be stopped.
enum ArganothBroadcastTexts
{
    BROADCAST_TEXT_STAYED_HOME          = 95567,
    BROADCAST_TEXT_MEND_MY_FLESH        = 95568,
    BROADCAST_TEXT_INFERNO              = 95056,
    BROADCAST_TEXT_JAINA_INFERNALS      = 95058
};

static constexpr Milliseconds ArganothMendMyFleshDelay = 3478ms;
static constexpr Milliseconds ArganothLowHealthTalkTime = 19548ms;
static constexpr Milliseconds JainaInfernalsDelay = 7036ms;
static constexpr Milliseconds ArganothInfernoTalkTime = 8487ms;

enum ArganothEvents
{
    EVENT_FEL_CRACK                     = 1,
    EVENT_SUMMON_FELBLAZE_INFERNAL,
    EVENT_INFERNO
};

enum ArganothPoints
{
    POINT_BEACH                         = 1,
    POINT_ABOVE_THE_BEACH               = 2
};

// 90705 - Dread Commander Arganoth
// "Defeat the Commander". He flies to and fro over the beach while it is stormed, where nothing reaches him.
// The instance script has him fly to the middle of it, drop down and then fight. That, when he casts what, and
// what is said meanwhile is from a retail sniff (12.1.7.71586) of one fight that took 25 seconds, so how often he
// casts in a longer one is a guess.
struct npc_broken_shore_dread_commander_arganoth : public ScriptedAI
{
    npc_broken_shore_dread_commander_arganoth(Creature* creature) : ScriptedAI(creature), _summons(creature), _lowHealth(false), _saidLowHealthLine(false), _saidInferno(false) { }

    void JustAppeared() override
    {
        // One that is loaded again, as happens when players leave the scenario and come back, has arrived
        InstanceScript const* instance = me->GetInstanceScript();
        if (instance && instance->GetData(DATA_COMMANDER_ARRIVED))
            return;

        me->SetImmuneToAll(true);
        me->SetReactState(REACT_PASSIVE);
        me->SetDisableGravity(true);
        me->GetMotionMaster()->MovePath(PATH_ARGANOTH, true, {}, {}, MovementWalkRunSpeedSelectionMode::Default, {}, {}, {}, {}, false);
    }

    void DoAction(int32 action) override
    {
        switch (action)
        {
            case ACTION_ARGANOTH_FLY_TO_THE_BEACH:
                me->GetMotionMaster()->Clear();
                me->GetMotionMaster()->MovePoint(POINT_ABOVE_THE_BEACH, ArganothAboveTheBeach, false, {}, ArganothFlightSpeed);
                break;
            case ACTION_ARGANOTH_LAND:
                me->SetDisableGravity(false);
                me->SetHomePosition(ArganothOnTheBeach);
                me->GetMotionMaster()->Clear();
                me->GetMotionMaster()->MoveFall(POINT_BEACH);
                break;
            case ACTION_ARGANOTH_FIGHT:
                me->SetImmuneToAll(false);
                me->SetReactState(REACT_AGGRESSIVE);
                DoZoneInCombat();
                break;
            default:
                break;
        }
    }

    void MovementInform(uint32 type, uint32 id) override
    {
        if (type == EFFECT_MOTION_TYPE && id == POINT_BEACH)
            DoCastSelf(SPELL_BIG_BOSS_LAND, true);
    }

    void Reset() override
    {
        _events.Reset();
        _talk.CancelAll();
        _summons.DespawnAll();
        _lowHealth = false;
        _saidLowHealthLine = false;
    }

    void JustEngagedWith(Unit* /*who*/) override
    {
        _events.ScheduleEvent(EVENT_FEL_CRACK, 6s);
        _events.ScheduleEvent(EVENT_SUMMON_FELBLAZE_INFERNAL, 15s);
    }

    void JustSummoned(Creature* summon) override
    {
        _summons.Summon(summon);
        DoZoneInCombat(summon);
    }

    void SummonedCreatureDespawn(Creature* summon) override
    {
        _summons.Despawn(summon);
    }

    void DamageTaken(Unit* /*attacker*/, uint32& damage, DamageEffectType /*damageType*/, SpellInfo const* /*spellInfo = nullptr*/) override
    {
        if (damage < me->GetHealth() && me->HealthBelowPctDamaged(ArganothLowHealth, damage))
            _lowHealth = true;
    }

    void JustDied(Unit* /*killer*/) override
    {
        _summons.DespawnAll();
        me->StopDistanceSound();
    }

    void UpdateAI(uint32 diff) override
    {
        if (!UpdateVictim())
            return;

        _events.Update(diff);
        _talk.Update(diff);

        // He does not talk over himself or the leaders
        if (_lowHealth && !_saidLowHealthLine && !IsConversationPlaying())
        {
            _saidLowHealthLine = true;
            SetTalkTime(ArganothLowHealthTalkTime);
            Speak(me, BROADCAST_TEXT_STAYED_HOME);
            _talk.Schedule(ArganothMendMyFleshDelay, [this](TaskContext /*context*/) { Speak(me, BROADCAST_TEXT_MEND_MY_FLESH); });
        }

        if (me->HasUnitState(UNIT_STATE_CASTING))
            return;

        while (uint32 eventId = _events.ExecuteEvent())
        {
            switch (eventId)
            {
                case EVENT_FEL_CRACK:
                    DoCastVictim(SPELL_FEL_CRACK);
                    _events.Repeat(16s);
                    break;
                case EVENT_SUMMON_FELBLAZE_INFERNAL:
                    DoCastSelf(SPELL_SUMMON_FELBLAZE_INFERNAL);
                    if (!_saidInferno)
                        _events.ScheduleEvent(EVENT_INFERNO, 1500ms);
                    _events.Repeat(45s);
                    break;
                // As the infernal comes down he says so, and Jaina warns of it
                case EVENT_INFERNO:
                    if (IsConversationPlaying())
                        break;

                    _saidInferno = true;
                    SetTalkTime(ArganothInfernoTalkTime);
                    Speak(me, BROADCAST_TEXT_INFERNO);
                    _talk.Schedule(JainaInfernalsDelay, [this](TaskContext /*context*/)
                    {
                        if (InstanceScript* instance = me->GetInstanceScript())
                            if (Creature* jaina = instance->GetCreature(DATA_LADY_JAINA_PROUDMOORE))
                                Speak(jaina, BROADCAST_TEXT_JAINA_INFERNALS);
                    });
                    break;
                default:
                    break;
            }

            if (me->HasUnitState(UNIT_STATE_CASTING))
                return;
        }
    }

private:
    // Yells a text with its voice, which StopDistanceSound ends
    static void Speak(Creature* speaker, uint32 broadcastTextId)
    {
        speaker->Yell(broadcastTextId);
        if (BroadcastTextEntry const* text = sBroadcastTextStore.LookupEntry(broadcastTextId))
            speaker->PlayDistanceSound(text->SoundKitID[speaker->GetGender() == GENDER_FEMALE ? 1 : 0]);
    }

    // Nobody else starts to talk for that long
    void SetTalkTime(Milliseconds time)
    {
        if (InstanceScript* instance = me->GetInstanceScript())
            instance->SetData(DATA_CONVERSATION_PLAYING, time.count());
    }

    bool IsConversationPlaying() const
    {
        InstanceScript const* instance = me->GetInstanceScript();
        return instance && instance->GetData(DATA_CONVERSATION_PLAYING);
    }

    EventMap _events;
    TaskScheduler _talk;
    SummonList _summons;
    bool _lowHealth;
    bool _saidLowHealthLine;
    bool _saidInferno;
};

// Where he stops to roar on his way to the Horde's beach, how fast he gets there, and where he goes from there. From the same sniff.
static constexpr Position AzgalorAboveTheBeach = { 665.61f, 1928.04f, 4.89f };
static constexpr Position AzgalorOnTheBeach = { 621.9f, 1918.24f, 1.91f };
static constexpr float AzgalorChargeSpeed = 19.7f;

enum AzgalorEvents
{
    EVENT_AZGALOR_FIGHT                 = 1,
    EVENT_AZGALOR_FEL_CRACK
};

// 93719 - Fel Commander Azgalor
// The Horde's counterpart of Dread Commander Arganoth. He watches from above the Horde's beach until the instance script
// has him come down, when the last Spire of Woe there has fallen.
struct npc_broken_shore_fel_commander_azgalor : public ScriptedAI
{
    npc_broken_shore_fel_commander_azgalor(Creature* creature) : ScriptedAI(creature) { }

    void JustAppeared() override
    {
        me->SetImmuneToAll(true);
        me->SetReactState(REACT_PASSIVE);
    }

    void DoAction(int32 action) override
    {
        if (action == ACTION_AZGALOR_ADVANCE)
            me->GetMotionMaster()->MovePoint(POINT_ABOVE_THE_BEACH, AzgalorAboveTheBeach, true, {}, AzgalorChargeSpeed);
    }

    void MovementInform(uint32 type, uint32 id) override
    {
        if (type != POINT_MOTION_TYPE || id != POINT_ABOVE_THE_BEACH)
            return;

        me->HandleEmoteCommand(EMOTE_ONESHOT_BATTLE_ROAR);
        _events.ScheduleEvent(EVENT_AZGALOR_FIGHT, 2500ms);
    }

    void JustEngagedWith(Unit* /*who*/) override
    {
        _events.ScheduleEvent(EVENT_AZGALOR_FEL_CRACK, 6s);
    }

    void UpdateAI(uint32 diff) override
    {
        bool fighting = UpdateVictim();

        _events.Update(diff);
        while (uint32 eventId = _events.ExecuteEvent())
        {
            switch (eventId)
            {
                case EVENT_AZGALOR_FIGHT:
                    me->SetImmuneToAll(false);
                    me->SetReactState(REACT_AGGRESSIVE);
                    me->SetHomePosition(AzgalorOnTheBeach);
                    me->GetMotionMaster()->MovePoint(POINT_BEACH, AzgalorOnTheBeach);
                    break;
                case EVENT_AZGALOR_FEL_CRACK:
                    if (fighting)
                        DoCastVictim(SPELL_AZGALOR_FEL_CRACK);
                    _events.Repeat(16s);
                    break;
                default:
                    break;
            }
        }
    }

private:
    EventMap _events;
};

void AddSC_broken_shore_dread_commander()
{
    RegisterBrokenShoreCreatureAI(npc_broken_shore_fel_commander_azgalor);
    RegisterBrokenShoreCreatureAI(npc_broken_shore_dread_commander_arganoth);
}
