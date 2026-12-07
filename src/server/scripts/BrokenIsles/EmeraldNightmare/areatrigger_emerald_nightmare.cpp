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
#include "Chat.h"
#include "DB2Stores.h"
#include "DB2Structure.h"
#include "InstanceScript.h"
#include "Player.h"
#include "ScriptMgr.h"
#include "emerald_nightmare.h"

namespace
{
// areatrigger_create_properties ids of the four hub portals, and Blizzard's
// "Teleport to <wing>" spell each one casts. The spells are
// TELEPORT_WITH_SPELL_VISUAL_KIT_LOADING_SCREEN: no loading screen, the client
// fills the screen with the Nightmare fog (kit 74270) for 4 s, then the player is
// moved. Their spell_target_position rows are the client's "Transfer Loc - <wing>"
// spots (5461, 5688, 5690, 5691); each portal stands on "Nexus - <wing>" (5677-5680).
struct HubPortal
{
    uint32 CreatePropertiesId;
    uint32 SpellId;
};

HubPortal const hubPortals[] =
{
    { 152003, 224877 }, // Un'goro Crater (Il'gynoth)
    { 152004, 224878 }, // Thunder Bluff (Elerethe Renferal)
    { 152005, 224879 }, // The Emerald Dreamway (Dragons of Nightmare)
    { 152006, 224880 }  // Grizzly Hills (Ursoc)
};
}

// Hub portals above Nythendra's room. Every wing opens once she is dead; a
// player in GM mode may use them at any time.
struct at_en_hub_portal : public AreaTriggerAI
{
    using AreaTriggerAI::AreaTriggerAI;

    void OnUnitEnter(Unit* unit) override
    {
        Player* player = unit->ToPlayer();
        if (!player)
            return;

        uint32 const id = at->GetCreateProperties()->Id.Id;
        HubPortal const* portal = nullptr;
        for (HubPortal const& candidate : hubPortals)
            if (candidate.CreatePropertiesId == id)
                portal = &candidate;

        if (!portal)
            return;

        InstanceScript* instance = at->GetInstanceScript();
        if (!player->IsGameMaster() && (!instance || instance->GetBossState(DATA_NYTHENDRA) != DONE))
        {
            ChatHandler(player->GetSession()).SendSysMessage("The portal does not respond.");
            return;
        }

        player->CastSpell(player, portal->SpellId, CastSpellExtraArgs(TRIGGERED_FULL_MASK));
    }
};

namespace
{
// areatrigger_create_properties ids of the four wing return portals, and the
// "Teleport from <wing>" spell each casts (back to that wing's portal in the hub).
struct WingReturn
{
    uint32 CreatePropertiesId;
    uint32 SpellId;
};

WingReturn const wingReturns[] =
{
    { 152007, 224889 }, // from Un'goro Crater
    { 152008, 224893 }, // from The Emerald Dreamway
    { 152009, 224894 }, // from Grizzly Hills
    { 152010, 224891 }  // from Thunder Bluff
};

uint32 constexpr SPELL_TELEPORT_TO_MOONGLADE = 224881; // the Iris's own spell
}

// Wing return portals. The wing bosses fall in any order; once the last of the four is
// dead (the Iris is open), a return portal leads to Moonglade and Cenarius instead of
// the hub (user, from the retail full clears, 2026-12-06).
struct at_en_wing_return : public AreaTriggerAI
{
    using AreaTriggerAI::AreaTriggerAI;

    void OnUnitEnter(Unit* unit) override
    {
        Player* player = unit->ToPlayer();
        if (!player)
            return;

        uint32 const id = at->GetCreateProperties()->Id.Id;
        WingReturn const* portal = nullptr;
        for (WingReturn const& candidate : wingReturns)
            if (candidate.CreatePropertiesId == id)
                portal = &candidate;

        if (!portal)
            return;

        InstanceScript* instance = at->GetInstanceScript();
        bool const toMoonglade = instance && instance->GetData(DATA_NIGHTMARE_IRIS);
        player->CastSpell(player, toMoonglade ? SPELL_TELEPORT_TO_MOONGLADE : portal->SpellId, CastSpellExtraArgs(TRIGGERED_FULL_MASK));
    }
};

void AddSC_areatrigger_emerald_nightmare()
{
    RegisterAreaTriggerAI(at_en_hub_portal);
    RegisterAreaTriggerAI(at_en_wing_return);
}
