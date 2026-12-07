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

#ifndef DEF_EMERALD_NIGHTMARE_H_
#define DEF_EMERALD_NIGHTMARE_H_

#include "CreatureAIImpl.h"
#include <array>

class AreaBoundary;

#define DataHeader "EmeraldNightmare"
#define ENScriptName "instance_emerald_nightmare"

uint32 const EncounterCount = 7;

enum ENDataTypes
{
    // Encounters, in journal order
    DATA_NYTHENDRA                  = 0,
    DATA_ILGYNOTH,
    DATA_ELERETHE_RENFERAL,
    DATA_URSOC,
    DATA_DRAGONS_OF_NIGHTMARE,
    DATA_CENARIUS,
    DATA_XAVIUS,

    // Extra data, after the encounters
    DATA_EYE_OF_ILGYNOTH,
    DATA_ILGYNOTH_FORCEFIELD,
    DATA_DRAGON_EMERISS,
    DATA_DRAGON_LETHON,
    DATA_DRAGON_TAERAR,
    DATA_DRAGON_ROSTER,             // the two cohorts of this instance, see DragonsRoster
    DATA_CENARIUS_MALFURION,
    DATA_XAVIUS_DREAM_OF_YSERA,
    DATA_XAVIUS_CENARIUS,
    DATA_NYTHENDRA_AWAKE,           // 1 once the Gelatinized Decays in her room are dead (saved)
    DATA_HUB_MALFURION,             // Malfurion at the Iris in the hub (spawn tagged HubMalfurionStringId)
    DATA_NIGHTMARE_IRIS,            // the Iris; GetData: 1 once the four wing bosses are dead
};

enum ENActions
{
    ACTION_NYTHENDRA_WAKE           = 1, // the last Decay in her room has died: she gets up
    ACTION_IRIS_OPEN                = 2, // the last wing boss has died: the hub Malfurion announces it
};

enum ENConversations
{
    CONVERSATION_MALFURION_NYTHENDRA = 1520001, // Malfurion's talking head after her death (ConversationLine 8069)
};

enum ENCreatureIds
{
    // Bosses
    BOSS_NYTHENDRA                  = 102672,
    BOSS_ILGYNOTH                   = 105393,
    BOSS_ELERETHE_RENFERAL          = 106087,
    BOSS_URSOC                      = 100497,
    BOSS_YSONDRE                    = 102679,
    BOSS_TAERAR                     = 102681,
    BOSS_LETHON                     = 102682,
    BOSS_EMERISS                    = 102683,
    BOSS_CENARIUS                   = 104636,
    BOSS_XAVIUS                     = 103769,

    // Nythendra
    NPC_CORRUPTED_VERMIN            = 111005,
    NPC_GELATINIZED_DECAY           = 111004, // the trash in her room; she lies asleep while one lives

    // Il'gynoth
    NPC_EYE_OF_ILGYNOTH             = 105906,
    NPC_DOMINATOR_TENTACLE          = 105304,
    NPC_DEATHGLARE_TENTACLE         = 105322,
    NPC_CORRUPTOR_TENTACLE          = 105383,
    NPC_NIGHTMARE_HORROR            = 105591,
    NPC_NIGHTMARE_ICHOR             = 105721,

    // Elerethe Renferal
    NPC_VENOMOUS_SPIDERLING         = 106311,
    NPC_SKITTERING_SPIDERLING       = 108542,
    NPC_TWISTING_SHADOWS            = 106350,
    NPC_ELERETHE_EGG_SAC            = 108540,

    // Ursoc
    NPC_NIGHTMARE_IMAGE             = 100576,

    // Dragons of Nightmare
    NPC_NIGHTMARE_BLOOM             = 102804,
    NPC_DREAD_HORROR                = 103044,
    NPC_DEFILED_DRUID_SPIRIT        = 103080,
    NPC_SPIRIT_SHADE                = 103100,
    NPC_SHADE_OF_TAERAR             = 103145,
    NPC_ESSENCE_OF_CORRUPTION       = 103691,
    NPC_SEEPING_FOG                 = 103697,
    NPC_NIGHTMARE_PORTAL            = 107146,

    // Cenarius
    NPC_CENARIUS_MALFURION          = 106482, // also the hub Malfurion, told apart by HubMalfurionStringId
    NPC_IRIS                        = 113575, // invisible target at the Nightmare Iris for his channel

    // Xavius
    NPC_XAVIUS_DREAM_OF_YSERA       = 105245,
    NPC_XAVIUS_CENARIUS             = 106912, // cleansed Cenarius in the Emerald Dream (the outro)
};

enum ENGameObjectIds
{
    GO_NYTHENDRA_ROOT_WALL          = 254985, // NightmareBoss1DungeonDoor, the widest of the 16
    GO_NYTHENDRA_EXIT_ROOT_WALL     = 254987, // NightmareBoss1DungeonDoor, the way on to Il'gynoth
    GO_EYE_OF_ILGYNOTH_FORCEFIELD   = 251555, // a thin collision wall at the hollow mouth
    GO_NIGHTMARE_IRIS               = 251980  // hub centre; its goober spell 224881 teleports to Moonglade (Cenarius)
};

// The hub Malfurion is a second spawn of 106482 (the Cenarius one); his creature row carries this
// StringId so the instance keeps him out of DATA_CENARIUS_MALFURION.
constexpr char HubMalfurionStringId[] = "en_hub_malfurion";

// Nythendra's room: the circle fitted to its edge (2026-10-17). The Gelatinized Decays inside it
// keep her asleep. Her encounter boundary is wider (90 yd, out to the entrance root wall).
namespace NythendraRoom
{
    constexpr float CenterX = 1881.5f, CenterY = 1311.0f;
    constexpr float Radius = 55.0f;
}

// Elerethe Renferal's room, from the .gps readings of 2026-10-19 (map 1520). Shared by the
// instance (the boundary) and the boss script (landings, flight paths).
namespace EleretheRoom
{
    struct Point { float x, y, z; };

    // Where she lands on each of the three platforms (platform circle centres, at the floor z).
    constexpr std::array<Point, 3> Landings =
    {{
        { 11401.604f, 11404.183f, -85.51545f },
        { 11372.929f, 11223.446f, -101.980934f },
        { 11540.084f, 11301.364f, -87.167656f }
    }};

    // The middle of each curved bridge web (P1 to P2, P2 to P3), on the web.
    constexpr std::array<Point, 2> BridgeMiddles =
    {{
        { 11370.096f, 11318.254f, -98.345215f },
        { 11457.219f, 11233.29f, -93.97142f }
    }};

    // Calibrate: the platform radii (yd), used by the boss script; the room boundary is
    // fitted to a walked trail (see the instance script).
    constexpr std::array<float, 3> PlatformRadii = { 45.0f, 45.0f, 45.0f };

    // Parts of the walked room boundary (instance script): the three platforms, and the bridge
    // webs between them. A player inside a bridge part and not on a platform is on a web.
    AreaBoundary const* GetPlatformBoundary();
    AreaBoundary const* GetBridgeBoundary();
}

// Dragons of Nightmare: the roster is two cohort indexes (0 Emeriss, 1 Lethon, 2 Taerar), each
// stored plus one: the first lander in bits 0-3, the one landing at 70% in bits 4-7. 0 = not rolled.
namespace DragonsRoster
{
    // SetData(DATA_DRAGON_ROSTER, Roll) picks this week's pair if this instance has none yet.
    constexpr uint32 Roll = 0xFFFFFFFF;

    constexpr uint32 Make(uint32 first, uint32 second) { return (first + 1) | ((second + 1) << 4); }
    // A three-week cycle (reconstructed: retail changed the pair every week, its order is not
    // known): Emeriss + Lethon, Lethon + Taerar, Taerar + Emeriss. Each dragon lands first once,
    // lands second once and sits out once.
    constexpr uint32 ForWeek(uint32 week) { return Make(week % 3, (week + 1) % 3); }
    // slot 0 = the first lander, 1 = the second; returns 0-2, or -1 when not rolled
    constexpr int32 Cohort(uint32 roster, uint32 slot) { return int32((roster >> (slot * 4)) & 0xF) - 1; }
}

// The Rift of Aln (Xavius). Placeholders until the user's readings: the floor is flat at
// z 147.71 (a real client dropped at ten spots, 2026-12-03). Arrival = WorldSafeLocs 5534;
// Xavius 40 yd in from it along its facing, facing back toward it.
namespace XaviusRoom
{
    constexpr float FloorZ = 147.71f;
    constexpr float ArrivalX = -2990.4f, ArrivalY = -5026.2f, ArrivalO = 3.94f;
    constexpr float HorrorEdgeDistance = 55.0f;       // calibrate 5: the Inconceivable Horrors' edge spots
    constexpr float TentacleDistance = 18.0f;         // calibrate 7: the four tentacle spots
    constexpr float CorruptionHorrorDistance = 15.0f; // calibrate 4: in front of Xavius

    // The outro: after the kill the raid is sent into the Emerald Dream (225949 to WorldSafeLocs
    // 5859, area 8041); Xavius' corpse lies near the landing (calibrate: placeholder).
    constexpr float DreamLandingX = -2981.4f, DreamLandingY = 8548.0f, DreamLandingZ = 35.3f, DreamLandingO = 4.31f;
    constexpr float DreamCorpseX = -2974.1f, DreamCorpseY = 8524.1f, DreamCorpseZ = 35.9f;
}

template <class AI, class T>
inline AI* GetEmeraldNightmareAI(T* obj)
{
    return GetInstanceAI<AI>(obj, ENScriptName);
}

#define RegisterEmeraldNightmareCreatureAI(ai_name) RegisterCreatureAIWithFactory(ai_name, GetEmeraldNightmareAI)

#endif
