-- Broken Shore scenario (map 1460), Alliance side: the way to King Varian Wrynn and the demons' portal, as in a retail sniff (12.1.7.71586). It is one
-- run, of a later version than this server's: what is here was checked against the client data of 7.3.5.

DELETE FROM `conversation_template` WHERE `Id` IN (960, 1042, 1043);
DELETE FROM `conversation_actors` WHERE `ConversationId` IN (960, 1042, 1043);
DELETE FROM `conversation_line_template` WHERE `Id` IN (2380, 2381, 2550, 2549, 2548, 2551, 2552, 2553);
INSERT INTO `conversation_template` (`Id`, `FirstLineID`, `LastLineEndTime`, `Flags`, `ScriptName`, `VerifiedBuild`) VALUES
(960, 2380, 3096, 4, '', 0),
(1042, 2550, 21499, 4, '', 0),
(1043, 2553, 2431, 4, '', 0);

INSERT INTO `conversation_actors` (`ConversationId`, `ConversationActorId`, `ConversationActorGuid`, `Idx`, `CreatureId`, `CreatureDisplayInfoId`, `NoActorObject`, `ActivePlayerObject`, `VerifiedBuild`) VALUES
(960, 47538, 14601100, 0, 0, 0, 0, 0, 0), -- Lady Jaina Proudmoore
(960, 47327, 14601101, 1, 0, 0, 0, 0, 0), -- Genn Greymane
(1042, 47730, 14600300, 0, 0, 0, 0, 0, 0), -- King Varian Wrynn
(1042, 47327, 14601101, 1, 0, 0, 0, 0, 0), -- Genn Greymane
(1042, 47533, 14600301, 2, 0, 0, 0, 0, 0), -- Gelbin Mekkatorque
(1042, 47538, 14601100, 3, 0, 0, 0, 0, 0), -- Lady Jaina Proudmoore
(1043, 47538, 14601100, 0, 0, 0, 0, 0, 0); -- Lady Jaina Proudmoore

INSERT INTO `conversation_line_template` (`Id`, `StartTime`, `UiCameraID`, `ActorIdx`, `Flags`, `VerifiedBuild`) VALUES
(2380, 0, 0, 0, 0, 0),
(2381, 1820, 0, 1, 0, 0),
(2550, 0, 0, 0, 0, 0),
(2549, 4596, 0, 1, 0, 0),
(2548, 6872, 0, 2, 0, 0),
(2551, 10025, 0, 3, 0, 0),
(2552, 15258, 0, 0, 0, 0),
(2553, 0, 0, 0, 0, 0);

DELETE FROM `creature_text` WHERE `CreatureID`=90714 AND `GroupID` IN (9, 10, 11);
DELETE FROM `creature_text` WHERE `CreatureID`=90717 AND `GroupID` IN (10, 11);
DELETE FROM `creature_text` WHERE `CreatureID`=90713 AND `GroupID` IN (0, 1, 2);

-- What those with Varian carry
DELETE FROM `creature_equip_template` WHERE `ID`=1 AND `CreatureID` IN (91949, 92122, 92564, 94209, 97503, 110631, 110632, 110633, 110634);
INSERT INTO `creature_equip_template` (`CreatureID`, `ID`, `ItemID1`, `ItemID2`, `ItemID3`, `VerifiedBuild`) VALUES
(91949, 1, 0, 0, 59367, 0), -- Gnomeregan Tinkerer
(92122, 1, 0, 0, 59367, 0), -- Gnomeregan Tinkerer
(92564, 1, 128519, 0, 0, 0), -- Mo'arg Painbringer
(94209, 1, 1899, 117413, 0, 0), -- Stormwind Knight
(97503, 1, 1899, 117413, 0, 0), -- Stormwind Knight
(110631, 1, 0, 0, 59367, 0), -- Gnomeregan Tinkerer
(110632, 1, 0, 0, 59367, 0), -- Gnomeregan Tinkerer
(110633, 1, 1899, 117413, 0, 0), -- Stormwind Knight
(110634, 1, 1899, 117413, 0, 0); -- Stormwind Knight

-- Varian's forces: Stormwind Knights, Stormwind Priests, Gnomeregan Tinkerers and Vindicators. They fight as the others do.
UPDATE `creature_template` SET `faction`=2879, `AIName`='', `ScriptName`='npc_broken_shore_alliance_soldier' WHERE `entry` IN (94209, 97503, 110628, 110631, 110632, 110633, 110634, 114469);
UPDATE `creature_template_difficulty` SET `MinLevel`=98, `MaxLevel`=110, `LevelScalingMin`=98, `LevelScalingMax`=110 WHERE `DifficultyID`=0 AND `Entry` IN (94209, 97503, 110628, 110631, 110632, 110633, 110634, 114469);
UPDATE `creature_template` SET `faction`=2879, `AIName`='', `ScriptName`='npc_broken_shore_alliance_soldier' WHERE `entry` IN (91949, 92122);

-- What a Command Ship does it does as a creature of the players' level. At level 1 it would miss them.
UPDATE `creature_template` SET `faction`=35, `AIName`='', `ScriptName`='npc_broken_shore_command_ship', `unit_flags`=33554432 WHERE `entry` IN (101103);
UPDATE `creature_template_difficulty` SET `MinLevel`=110, `MaxLevel`=110 WHERE `DifficultyID`=0 AND `Entry`=101103;

DELETE FROM `spawn_group_template` WHERE `groupId` IN (14619, 14620);
INSERT INTO `spawn_group_template` (`groupId`, `groupName`, `groupFlags`) VALUES
(14619, 'Broken Shore Scenario - Varian''s Camp, for show (Alliance)', 4),
(14620, 'Broken Shore Scenario - Command Ship (Alliance)', 4);

-- Gelbin Mekkatorque and the forces with Varian, who stand where they fight what comes out of the portal; two
-- Alliance Priests and the dead, which are for show; and the Command Ship that fires the Hellfire Cannons
DELETE FROM `creature` WHERE `guid` BETWEEN 14600301 AND 14600399;
DELETE FROM `creature_addon` WHERE `guid` BETWEEN 14600301 AND 14600399;
DELETE FROM `spawn_group` WHERE `spawnType`=0 AND `spawnId` BETWEEN 14600301 AND 14600399;
INSERT INTO `creature` (`guid`, `id`, `map`, `zoneId`, `areaId`, `spawnDifficulties`, `phaseUseFlags`, `PhaseId`, `PhaseGroup`, `terrainSwapMap`, `modelid`, `equipment_id`, `position_x`, `position_y`, `position_z`, `orientation`, `spawntimesecs`, `wander_distance`, `currentwaypoint`, `curHealthPct`, `MovementType`, `npcflag`, `unit_flags`, `unit_flags2`, `unit_flags3`, `ScriptName`, `VerifiedBuild`) VALUES
(14600301, 90716, 1460, 7534, 8290, '12', 0, 0, 0, -1, 0, 0, 1119.4, 2489.6, 39.9, 5.8, 7200, 0, 0, 100, 0, NULL, NULL, NULL, NULL, '', 0), -- Gelbin Mekkatorque
(14600302, 110631, 1460, 7534, 8290, '12', 0, 0, 0, -1, 0, 1, 1120.9, 2473.15, 37.058, 6.075, 7200, 0, 0, 100, 0, NULL, NULL, NULL, NULL, '', 0), -- Gnomeregan Tinkerer
(14600303, 110631, 1460, 7534, 8290, '12', 0, 0, 0, -1, 0, 1, 1113.66, 2472.29, 37.115, 5.861, 7200, 0, 0, 100, 0, NULL, NULL, NULL, NULL, '', 0), -- Gnomeregan Tinkerer
(14600304, 110632, 1460, 7534, 8290, '12', 0, 0, 0, -1, 0, 1, 1117.06, 2475.06, 37.397, 6.154, 7200, 0, 0, 100, 0, NULL, NULL, NULL, NULL, '', 0), -- Gnomeregan Tinkerer
(14600305, 110632, 1460, 7534, 8290, '12', 0, 0, 0, -1, 0, 1, 1121.47, 2471.11, 36.803, 5.972, 7200, 0, 0, 100, 0, NULL, NULL, NULL, NULL, '', 0), -- Gnomeregan Tinkerer
(14600306, 92122, 1460, 7534, 8290, '12', 0, 0, 0, -1, 0, 1, 1115.24, 2463.97, 36.528, 5.901, 7200, 0, 0, 100, 0, NULL, NULL, NULL, NULL, '', 0), -- Gnomeregan Tinkerer
(14600307, 114469, 1460, 7534, 8290, '12', 0, 0, 0, -1, 0, 0, 1122.79, 2466.36, 36.448, 5.844, 7200, 0, 0, 100, 0, NULL, NULL, NULL, NULL, '', 0), -- Exodar Vindicator
(14600308, 91949, 1460, 7534, 8290, '12', 0, 0, 0, -1, 0, 1, 1117.3, 2477.97, 37.859, 5.718, 7200, 0, 0, 100, 0, NULL, NULL, NULL, NULL, '', 0), -- Gnomeregan Tinkerer
(14600309, 114469, 1460, 7534, 8290, '12', 0, 0, 0, -1, 0, 0, 1125.93, 2471.69, 36.652, 5.577, 7200, 0, 0, 100, 0, NULL, NULL, NULL, NULL, '', 0), -- Exodar Vindicator
(14600310, 97503, 1460, 7534, 8290, '12', 0, 0, 0, -1, 0, 1, 1128.48, 2489.09, 39.388, 5.794, 7200, 0, 0, 100, 0, NULL, NULL, NULL, NULL, '', 0), -- Stormwind Knight
(14600311, 94209, 1460, 7534, 8290, '12', 0, 0, 0, -1, 0, 1, 1126.68, 2475.94, 37.075, 5.798, 7200, 0, 0, 100, 0, NULL, NULL, NULL, NULL, '', 0), -- Stormwind Knight
(14600312, 114469, 1460, 7534, 8290, '12', 0, 0, 0, -1, 0, 0, 1131.87, 2483.49, 37.642, 5.857, 7200, 0, 0, 100, 0, NULL, NULL, NULL, NULL, '', 0), -- Exodar Vindicator
(14600313, 114469, 1460, 7534, 8290, '12', 0, 0, 0, -1, 0, 0, 1129.47, 2478.69, 37.198, 5.642, 7200, 0, 0, 100, 0, NULL, NULL, NULL, NULL, '', 0), -- Exodar Vindicator
(14600314, 110633, 1460, 7534, 8290, '12', 0, 0, 0, -1, 0, 1, 1123.93, 2486.05, 38.911, 5.928, 7200, 0, 0, 100, 0, NULL, NULL, NULL, NULL, '', 0), -- Stormwind Knight
(14600315, 110634, 1460, 7534, 8290, '12', 0, 0, 0, -1, 0, 1, 1117.53, 2486.93, 39.067, 5.82, 7200, 0, 0, 100, 0, NULL, NULL, NULL, NULL, '', 0), -- Stormwind Knight
(14600316, 110628, 1460, 7534, 8290, '12', 0, 0, 0, -1, 0, 0, 1116.61, 2482.89, 38.531, 5.496, 7200, 0, 0, 100, 0, NULL, NULL, NULL, NULL, '', 0), -- Stormwind Priest
(14600317, 110628, 1460, 7534, 8290, '12', 0, 0, 0, -1, 0, 0, 1122.46, 2480.72, 38.002, 5.64, 7200, 0, 0, 100, 0, NULL, NULL, NULL, NULL, '', 0), -- Stormwind Priest
(14600340, 97503, 1460, 7534, 8290, '12', 0, 0, 0, -1, 0, 1, 1128.1, 2455.79, 36.002, 5.717, 7200, 0, 0, 100, 0, NULL, 768, 2049, 8192, 'npc_broken_shore_scenery', 0), -- Stormwind Knight
(14600341, 92074, 1460, 7534, 8290, '12', 0, 0, 0, -1, 0, 1, 1117.4, 2504.59, 42.122, 0.296, 7200, 0, 0, 100, 0, NULL, 768, NULL, NULL, 'npc_broken_shore_scenery', 0), -- Alliance Priest
(14600342, 94209, 1460, 7534, 8290, '12', 0, 0, 0, -1, 0, 1, 1137.03, 2472.63, 35.591, 6.007, 7200, 0, 0, 100, 0, NULL, 768, 2049, 8192, 'npc_broken_shore_scenery', 0), -- Stormwind Knight
(14600343, 97503, 1460, 7534, 8290, '12', 0, 0, 0, -1, 0, 1, 1134.54, 2463.28, 35.201, 5.06, 7200, 0, 0, 100, 0, NULL, 768, 2049, 8192, 'npc_broken_shore_scenery', 0), -- Stormwind Knight
(14600344, 94209, 1460, 7534, 8290, '12', 0, 0, 0, -1, 0, 1, 1142.46, 2464.13, 34.428, 4.623, 7200, 0, 0, 100, 0, NULL, 768, 2049, 8192, 'npc_broken_shore_scenery', 0), -- Stormwind Knight
(14600345, 92074, 1460, 7534, 8290, '12', 0, 0, 0, -1, 0, 1, 1128.71, 2508.51, 41.896, 3.557, 7200, 0, 0, 100, 0, NULL, 768, NULL, NULL, 'npc_broken_shore_scenery', 0), -- Alliance Priest
(14600346, 92122, 1460, 7534, 8290, '12', 0, 0, 0, -1, 0, 1, 1151.56, 2482.03, 33.921, 0.705, 7200, 0, 0, 100, 0, NULL, 768, 2049, 8192, 'npc_broken_shore_scenery', 0), -- Gnomeregan Tinkerer
(14600347, 92122, 1460, 7534, 8290, '12', 0, 0, 0, -1, 0, 1, 1149.9, 2478.77, 34.132, 2.939, 7200, 0, 0, 100, 0, NULL, 768, 2049, 8192, 'npc_broken_shore_scenery', 0), -- Gnomeregan Tinkerer
(14600348, 92122, 1460, 7534, 8290, '12', 0, 0, 0, -1, 0, 1, 1153.31, 2474.38, 33.819, 0.407, 7200, 0, 0, 100, 0, NULL, 768, 2049, 8192, 'npc_broken_shore_scenery', 0), -- Gnomeregan Tinkerer
(14600390, 101103, 1460, 7534, 8290, '12', 0, 0, 0, -1, 0, 0, 1075.8, 2291.6, 150.1, 2.3, 7200, 0, 0, 100, 0, NULL, NULL, NULL, NULL, '', 0); -- Command Ship

INSERT INTO `creature_addon` (`guid`, `PathId`, `StandState`, `SheathState`, `emote`, `auras`) VALUES
(14600302, 0, 0, 1, 0, ''),
(14600303, 0, 0, 1, 0, ''),
(14600304, 0, 0, 1, 0, ''),
(14600305, 0, 0, 1, 0, ''),
(14600306, 0, 0, 1, 214, ''),
(14600307, 0, 0, 1, 333, ''),
(14600308, 0, 0, 1, 214, ''),
(14600309, 0, 0, 1, 333, ''),
(14600310, 0, 0, 1, 333, ''),
(14600311, 0, 0, 1, 333, ''),
(14600312, 0, 0, 1, 333, ''),
(14600313, 0, 0, 1, 333, ''),
(14600314, 0, 0, 1, 0, ''),
(14600315, 0, 0, 1, 0, ''),
(14600316, 0, 0, 1, 0, ''),
(14600317, 0, 0, 1, 0, ''),
(14600340, 0, 0, 1, 0, '186571'),
(14600342, 0, 0, 1, 0, '186571'),
(14600343, 0, 0, 1, 0, '186571'),
(14600344, 0, 0, 1, 0, '186571'),
(14600346, 0, 0, 1, 0, '186571'),
(14600347, 0, 0, 1, 0, '186571'),
(14600348, 0, 0, 1, 0, '186571');

INSERT INTO `spawn_group` (`groupId`, `spawnType`, `spawnId`) VALUES
(14603, 0, 14600301),
(14603, 0, 14600302),
(14603, 0, 14600303),
(14603, 0, 14600304),
(14603, 0, 14600305),
(14603, 0, 14600306),
(14603, 0, 14600307),
(14603, 0, 14600308),
(14603, 0, 14600309),
(14603, 0, 14600310),
(14603, 0, 14600311),
(14603, 0, 14600312),
(14603, 0, 14600313),
(14603, 0, 14600314),
(14603, 0, 14600315),
(14603, 0, 14600316),
(14603, 0, 14600317),
(14619, 0, 14600340),
(14619, 0, 14600341),
(14619, 0, 14600342),
(14619, 0, 14600343),
(14619, 0, 14600344),
(14619, 0, 14600345),
(14619, 0, 14600346),
(14619, 0, 14600347),
(14619, 0, 14600348),
(14620, 0, 14600390);

-- The Hellfire Cannons' shots go to places on the way from the hilltop to Varian, picked at random and up to ten
-- yards off. The places are the middles of where the shots of one run landed.
DELETE FROM `spell_target_position` WHERE `ID` IN (185596, 200461, 200463);
INSERT INTO `spell_target_position` (`ID`, `EffectIndex`, `OrderIndex`, `MapID`, `PositionX`, `PositionY`, `PositionZ`, `Orientation`, `VerifiedBuild`) VALUES
(185596, 0, 0, 1460, 937, 2379, 48, NULL, 0),
(185596, 0, 1, 1460, 918, 2334, 54, NULL, 0),
(185596, 0, 2, 1460, 927, 2344, 53, NULL, 0),
(185596, 0, 3, 1460, 907, 2316, 58, NULL, 0),
(185596, 0, 4, 1460, 930, 2367, 50, NULL, 0),
(185596, 0, 5, 1460, 920, 2362, 51, NULL, 0),
(200461, 0, 0, 1460, 952, 2377, 48, NULL, 0),
(200461, 0, 1, 1460, 1004, 2390, 38, NULL, 0),
(200461, 0, 2, 1460, 984, 2397, 42, NULL, 0),
(200461, 0, 3, 1460, 1004, 2400, 38, NULL, 0),
(200461, 0, 4, 1460, 990, 2388, 41, NULL, 0),
(200461, 0, 5, 1460, 972, 2386, 44, NULL, 0),
(200461, 0, 6, 1460, 960, 2385, 46, NULL, 0),
(200463, 0, 0, 1460, 1050, 2423, 31, NULL, 0),
(200463, 0, 1, 1460, 1073, 2433, 31, NULL, 0),
(200463, 0, 2, 1460, 1027, 2403, 35, NULL, 0),
(200463, 0, 3, 1460, 1032, 2415, 33, NULL, 0),
(200463, 0, 4, 1460, 1018, 2398, 36, NULL, 0),
(200463, 0, 5, 1460, 1064, 2437, 31, NULL, 0),
(200463, 0, 6, 1460, 1043, 2408, 32, NULL, 0);

DELETE FROM `spell_script_names` WHERE `spell_id`=199036;
DELETE FROM `spell_script_names` WHERE `spell_id` IN (185597);
INSERT INTO `spell_script_names` (`spell_id`, `ScriptName`) VALUES
(185597, 'spell_broken_shore_hellfire_cannons');

-- The Mo'arg Painbringers that come out of the portal, one after the other, are summoned by the instance script
DELETE FROM `creature` WHERE `guid`=14600408;
DELETE FROM `creature_addon` WHERE `guid`=14600408;
DELETE FROM `spawn_group` WHERE `spawnType`=0 AND `spawnId`=14600408;

DELETE FROM `waypoint_path` WHERE `PathId` IN (14600408);
DELETE FROM `waypoint_path_node` WHERE `PathId` IN (14600408);
INSERT INTO `waypoint_path` (`PathId`, `MoveType`, `Flags`, `Velocity`, `Comment`) VALUES
(14600408, 1, 0, NULL, 'Mo''arg Painbringer - out of the portal to King Varian Wrynn');
INSERT INTO `waypoint_path_node` (`PathId`, `NodeId`, `PositionX`, `PositionY`, `PositionZ`, `Orientation`, `Delay`) VALUES
(14600408, 0, 1221.1, 2445.5, 41.9, NULL, 0),
(14600408, 1, 1182, 2458, 35, NULL, 0),
(14600408, 2, 1124.0, 2471.1, 36.6, NULL, 0);

-- The demons' portal, a little higher than it was, and the Shielded Anchors
UPDATE `gameobject` SET `position_x`=1241.1, `position_y`=2442.2, `position_z`=56.2, `orientation`=3.0015, `rotation2`=0.997549, `rotation3`=0.069969 WHERE `guid`=14600409;
UPDATE `creature` SET `position_x`=1241.1, `position_y`=2442.2, `position_z`=56.2 WHERE `guid`=14600409;

-- What the Mo'arg Painbringers and Dread Commander Arganoth's Felblaze Infernal do in a fight
UPDATE `creature_template` SET `AIName`='SmartAI', `ScriptName`='' WHERE `entry` IN (92564, 93060);
DELETE FROM `smart_scripts` WHERE `source_type`=0 AND `entryorguid` IN (92564, 93060);
INSERT INTO `smart_scripts` (`entryorguid`, `source_type`, `id`, `link`, `Difficulties`, `event_type`, `event_phase_mask`, `event_chance`, `event_flags`, `event_param1`, `event_param2`, `event_param3`, `event_param4`, `event_param5`, `event_param_string`, `action_type`, `action_param1`, `action_param2`, `target_type`, `comment`) VALUES
(92564, 0, 0, 0, '', 0, 0, 100, 0, 8000, 12000, 12000, 12500, 0, '', 11, 183707, 0, 1, 'Mo''arg Painbringer - In Combat - Cast Erupting Slam'),
(93060, 0, 0, 0, '', 0, 0, 100, 0, 3000, 6000, 8000, 12000, 0, '', 11, 182365, 0, 1, 'Felblaze Infernal - In Combat - Cast Felblaze');
