# Credits and sources

This fork is licensed under the GNU General Public License, version 2 (see [COPYING](COPYING)). It is based on
[ArgusCore](https://github.com/Trion-Control-Panel/ArgusCore), which is based on [TrinityCore](https://github.com/TrinityCore/TrinityCore)
(see [AUTHORS](AUTHORS)).

Some of its content comes from other GPL projects. This page says which, and what was taken.

## LegionCore 7.3.5

<https://github.com/dufernst/LegionCore-7.3.5>, GPL 2.0. Sources used: its world database of 2020-04-25, and its
scripts `wars_intro_scenario.cpp`, `EarthWarder.cpp` and `Paladin/ShieldsRest/instance_shields_rest.cpp` (commit 9222216e).

| Added | Content | Files in `sql/updates/world/master/` |
|---|---|---|
| 2026-11-09 | Quest turn-in and progress texts and quest giver emotes, copied by quest id (192 rows; the texts are Blizzard's) | `2026_11_09_01` to `2026_11_09_09` |
| 2026-12-12 | Spawn positions: An Eye for a Scepter (Tol Barad) | `2026_12_12_00` |
| 2026-12-12 | Spawn positions: The New Blood, its demons and fel fires | `2026_12_12_02` |
| 2026-12-12 | Spawn positions: Ritual Ruination | `2026_12_12_07`, `2026_12_12_17` |
| 2026-12-13 | Spawn positions: the Dreadscar Rift and The Heart of the Dreadscar | `2026_12_13_00`, `_02`, `_08`, `_13`, `_16`, `_22`, `_23` |
| 2026-12-14 | High Overlord Saurfang's position and facing in Dalaran | `2026_12_14_02` |
| 2026-12-14 | Second Battle of the Broken Shore (warrior): spawn positions, weapons, conversation lines, times and actors; the course of the battle, its spells and timers from the script | `2026_12_14_03`; also `broken_shore_formation.cpp` |
| 2026-12-14 | Skyhold (warrior): the weapon choice's question and Protection answer, and the turn-in texts of Odyn and the Valarjar and Weapons of Legend (the texts are Blizzard's) | `2026_12_14_04` |
| 2026-12-15 | Legacy of the Icebreaker (warrior): Odyn as its giver, Hruthnir's place and gossip in Skyhold, the spawn positions of Shield's Rest, factions, weapons and door templates; Hruthnir's stops, his and Pillik's spells and timers from the script | `2026_12_15_00`; also `instance_shields_rest.cpp` |
| 2026-12-15 | Legacy of the Icebreaker (warrior), from the tomb door on: what ends the wind door and the sealed door, Hruthnir's stops in the crypt, Magnar's waves (counts, order, the places his guards stand) and spells, the guards' sleeping auras, Reylar's and the trash's spells, the armaments' object, the conversations' speakers and timings | `2026_12_15_01`; also `instance_shields_rest.cpp` |
| 2026-12-16 | Skyhold (warrior): Skyseer Ghrent's position and facing, and the turn-in texts and giver emotes of The Forgening, The Forge of Odyn, The Eye of Odyn and Thus Begins the War (the texts are Blizzard's) | `2026_12_16_00` |
| 2026-12-16 | Skyhold (warrior): Danica the Reclaimer as the giver of The Eye of Odyn, her position and facing by the Forge of Odyn, and her hover height | `2026_12_16_02`, `2026_12_16_03` |
| 2026-12-16 | Skyhold (warrior): which of the client's lines Danica the Reclaimer says for The Eye of Odyn, and how (a yell, then two says) | `2026_12_16_04` |
| 2026-12-19 | Thunder of the Titans (hunter): the spawn positions, factions, auras and gameobjects of Shield's Rest, Grif Wildheart's gossip, the conversations' line times and speakers, Stormweaver Ingrida's and the Restless Tombguards' spells and timers | `2026_12_19_01`, `2026_12_19_02`; also `shields_rest_hunter.cpp` |
| 2026-12-19 | Thunder of the Titans (hunter), from the sealed door to Warlord Volund: the waves (creatures, factions, places, spells), the runes' order, the walks of Grif, Prustaga, XR9-47 and the Image of Mimiron, where Titanstrike and Volund appear, the conversations' line times and speakers, the machines' and Volund's spells and timers | `2026_12_19_03`; also `shields_rest_hunter.cpp` |
| 2026-12-19 | Thunder of the Titans (hunter), after Warlord Volund: Prustaga's walk and portal, the teleportation pad, where both appear, the conversations' line times and speakers, the pad's destination in Ulduar and Mimiron's place there | `2026_12_19_04`; also `shields_rest_hunter.cpp` |
| 2026-12-19 | The Creator's Workshop (hunter): the spawns, gameobjects, models and factions of Mimiron's workshop in Ulduar, Grif's and Mimiron's walks, Mimiron's gossip and the two quests' texts, the fusion cores, the timers up to the fire, the ring of fire's shape, the conversations' line times and speakers | `2026_12_19_05`; also `instance_mimirons_workshop.cpp` |
| 2026-12-19 | Never Hunt Alone (hunter): the spawns, gameobjects, models, factions, weapons, riders and vehicles of the Temple of Storms, where the waves, Prustaga, Titanstrike and Huey appear, the timers up to Hati's fall, the drakes' and Prustaga's spells and timers, the area triggers' shapes, the teleports into the temple and over Dalaran, Grif's place there, the conversations' line times and speakers | `2026_12_19_06`, `2026_12_19_00_hotfixes`; also `titanstrike_flights.cpp`, `instance_temple_of_storms.cpp` |
| 2026-12-19 | Trueshot Lodge (hunter): the spawns, weapons, poses and auras of the lodge's people, trophies, animals and gameobjects, the data of seven gameobjects, who gives each of the lodge's quests and when its giver is there, Aludane Whitecloud's flight, the turn-in texts of five quests | `2026_12_19_08` |
| 2026-12-22 | The Hall of Shadows (rogue), up to the weapon choice: Tess Greymane's position and facing, Red's NPC flags, the council's gossip menus, who gives each quest, the conversations' line times and speakers, the choice's Outlaw response id, the quests' turn-in and progress texts and giver emotes (the texts are Blizzard's) | `2026_12_22_00` |
| 2026-12-22 | A Friendly Accord and The Dreadblades (rogue): the Crimson Veil and her crew in Booty Bay, the spawns, gameobjects, factions, weapons, auras and mounts of the scenario on map 1545, where everyone appears and walks, the creatures' spells, lines and most of their timers, the conversations' line times and speakers, the teleport over Dalaran, the quests' turn-in text and giver emotes (the texts are Blizzard's) | `2026_12_22_01`; also `instance_dreadblades.cpp` |
| 2026-12-22 | The Hall of Shadows (rogue), after the Dreadblades: the spawns, weapons, poses, auras and greetings of the hall's people, armor sets and gameobjects, the data of its seats and chests, who gives each quest, when Marin Noggenfogger and Nikki are there, Marin's menu, the quests' turn-in texts and Delegation's map markers (the texts are Blizzard's) | `2026_12_22_02` |
| 2026-12-23 | The Hall of Shadows (rogue): the data of the bookcase that hides the stairs, two chairs and a bottle, a flag of the council's seat | `2026_12_23_00`, `2026_12_23_03` |

About 420 spawn positions and 63 patrol points (`2026_12_13_00`) are the same as in that database; creatures and facings at
those spots may follow it too. A few of the positions are also used in `instance_dreadscar_rift_scenario.cpp` and
`zone_orderhall_warlock.cpp`.

## AshamaneCore

<https://github.com/AshamaneProject/AshamaneCore>, GPL 2.0. Sources used: its script
`BrokenIsles/ClassHalls/class_hall_warrior.cpp` (commit b09c1c3), and its world
database (ADB_world_735.02) by way of upstream ArgusCore (commits 788e70c9, 45a44177, d45bb491, 99f38fde, 34423b39,
b7272eed, ae6d2cd2).

| Added | Content | Files |
|---|---|---|
| 2026-12-16 | Skyhold (warrior): Aerylia as the giver of the Skyjump down to Dalaran, the Skyjump's jump point below Skyhold's edge, and the SkyJump landing cast on arrival | `sql/updates/world/master/2026_12_16_00`; `zone_orderhall_warrior.cpp` |
| 2026-12-31 | Dalaran (Broken Isles), taken from upstream ArgusCore, which imported it from AshamaneCore's world database and compared it with DestinyCore's: the city's people and objects, vendor stock, trainers, some weapons and gossip links, NPC flags, and the places of bankers, mailboxes and portals. Changed: spawns we already had, the Hall of Shadows, quest characters and the Violet Hold's guards left out; poses and levels from retail sniffs | `sql/updates/world/master/2026_12_31_05` to `_07` |
| 2027-01-01 | Dalaran's portals in the Chamber of the Guardian and the Greyfang Enclave: nine places and facings, taken from upstream ArgusCore. Changed: the Horde's Shattrath portal shares the Alliance one's place | `sql/updates/world/master/2027_01_01_01` |

## Read for comparison

Nothing has knowingly been copied into this fork from these:

- [DestinyCore](https://github.com/slash0x/DestinyCore), GPL 2.0
- [LegionCore-Reforged](https://github.com/Titans-Project/LegionCore-Reforged), GPL 3.0

ArgusCore itself, before this fork, ported code from LegionCore, AshamaneCore and DestinyCore. Its commits and source
comments name them.
