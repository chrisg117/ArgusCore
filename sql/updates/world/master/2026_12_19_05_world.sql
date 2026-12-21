-- The Creator's Workshop (42158), the Beast Mastery hunter's Ulduar (map 1579): Grif runs ahead to Mimiron, whose demonstration of
-- Titanstrike's kin goes wrong three times over: the Fusion Press's two control panels, the Storm Leviathan's four stabilization matrix
-- nodes, and the button nobody is to push.
-- Sources: the client's DB2 data (the spells, the conversations' speakers and order, the quests' objectives and map points);
-- LegionCore 7.3.5's world database of 2020-04-25 (github.com/dufernst/LegionCore-7.3.5, GPL 2.0): the spawns, models, factions and
-- objects of the workshop, Grif's and Mimiron's walks, the gossip, the conversations' line times and speakers, the fusion cores and
-- the fire stage, the quests' texts.
-- A Wowhead recording of the quest (youtube.com/watch?v=7zRh7JGlwag, 20:40-24:45): the matrix nodes and the button, and when each
-- stage comes.
-- Changed from LegionCore: its workshop ends with the fire stage; the other two follow the objects' and conversations' data and the
-- recording. The map belongs to the warrior's Ulduar too, so the hunter's spawns, Mimiron's of 2026_12_19_04 with them, are a group
-- the instance script spawns for a hunter. Estimated: that the press's ring of fire burns with 211901.

DELETE FROM `instance_template` WHERE `map`=1579;
INSERT INTO `instance_template` (`map`, `parent`, `script`) VALUES (1579, 0, 'instance_mimirons_workshop');

DELETE FROM `gameobject_template` WHERE `entry` IN (249749, 249754, 249755, 249756, 249757, 249759, 249760, 249762, 249763, 249764, 249765, 249766, 249767, 249768, 249769, 249773, 249782, 249788);
INSERT INTO `gameobject_template` (`entry`, `type`, `displayId`, `name`, `IconName`, `castBarCaption`, `unk1`, `size`, `Data0`, `Data2`, `Data6`, `Data7`, `Data8`, `Data9`, `Data10`, `Data14`, `Data23`, `AIName`, `ScriptName`, `VerifiedBuild`) VALUES
(249749, 10, 8675, 'DO NOT PUSH THIS BUTTON!', '', 'Pressing', '', 8.69541, 2173, 50883, 0, 0, 0, 0, 0, 109951, 0, '', '', 0),
(249754, 5, 33590, 'Transmission Center', '', '', '', 0.5, 0, 0, 0, 1, 0, 0, 0, 0, 0, '', '', 0),
(249755, 10, 8632, 'Teleportation Pad', '', '', '', 1, 0, 0, 0, 0, 0, 0, 211584, 0, 1, '', '', 0),
(249756, 0, 8709, 'Door', '', '', '', 1.35, 0, 0, 0, 5703, 1, 1, 0, 0, 0, '', '', 0),
(249757, 0, 6391, 'Collision', '', '', '', 1.3, 0, 0, 0, 5703, 1, 0, 0, 0, 0, '', '', 0),
(249759, 5, 8504, 'Console', '', '', '', 1.5, 0, 0, 5703, 1, 0, 0, 0, 0, 0, '', '', 0),
(249760, 5, 13992, 'Lightning FX', '', '', '', 12.3, 0, 0, 5703, 1, 0, 0, 0, 0, 0, '', '', 0),
(249762, 5, 15320, 'Alarm', '', '', '', 3, 0, 0, 5703, 1, 0, 0, 0, 0, 0, '', '', 0),
(249763, 5, 8239, 'Fusion Press', '', '', '', 4.3, 0, 0, 0, 1, 0, 0, 0, 0, 0, '', '', 0),
(249764, 5, 8606, 'Repair Bay', '', '', '', 1.5, 0, 0, 5703, 1, 0, 0, 0, 0, 0, '', '', 0),
(249765, 10, 8177, 'Control Panel', '', 'Disengaging', '', 2, 2173, 50861, 0, 0, 0, 0, 0, 78344, 0, '', '', 0),
(249766, 10, 8644, 'Stabilization Matrix Node', '', '', '', 0.25, 2173, 50866, 0, 0, 0, 0, 0, 27700, 0, '', '', 0),
(249767, 10, 8649, 'Stabilization Matrix Node', '', '', '', 0.25, 2173, 50866, 0, 0, 0, 0, 0, 27700, 0, '', '', 0),
(249768, 10, 8648, 'Stabilization Matrix Node', '', '', '', 0.25, 2173, 50866, 0, 0, 0, 0, 0, 27700, 0, '', '', 0),
(249769, 10, 8647, 'Stabilization Matrix Node', '', '', '', 0.25, 2173, 50866, 0, 0, 0, 0, 0, 27700, 0, '', '', 0),
(249773, 10, 8177, 'Control Panel', '', 'Disengaging', '', 2, 2173, 50864, 0, 0, 0, 0, 0, 78344, 0, '', '', 0),
(249782, 5, 33664, 'Stabilization Core', '', '', '', 1, 0, 0, 5703, 1, 0, 0, 0, 0, 0, '', '', 0),
(249788, 10, 8632, 'Teleportation Pad', '', '', '', 0.75, 0, 0, 0, 0, 0, 0, 211593, 0, 1, '', '', 0);
-- 16: not usable until its stage comes (the instance script takes it off)
DELETE FROM `gameobject_template_addon` WHERE `entry` IN (249749, 249754, 249756, 249759, 249760, 249762, 249763, 249764, 249765, 249766, 249767, 249768, 249769, 249773, 249782);
INSERT INTO `gameobject_template_addon` (`entry`, `faction`, `flags`) VALUES
(249749, 0, 16),
(249754, 0, 8192),
(249756, 0, 32),
(249759, 0, 8192),
(249760, 0, 8192),
(249762, 0, 8192),
(249763, 0, 8192),
(249764, 0, 8192),
(249765, 0, 16),
(249766, 0, 16),
(249767, 0, 16),
(249768, 0, 16),
(249769, 0, 16),
(249773, 0, 16),
(249782, 0, 8192);

DELETE FROM `gameobject` WHERE `guid` BETWEEN 15790001 AND 15790038;
INSERT INTO `gameobject` (`guid`, `id`, `map`, `zoneId`, `areaId`, `spawnDifficulties`, `PhaseId`, `PhaseGroup`, `position_x`, `position_y`, `position_z`, `orientation`, `rotation0`, `rotation1`, `rotation2`, `rotation3`, `spawntimesecs`, `animprogress`, `state`, `VerifiedBuild`) VALUES
(15790001, 249757, 1579, 0, 0, '12', 0, 0, 2332.54, 2577.58, 419.558, 6.28242, 0, 0, 0.000383, -1.0, 7200, 255, 1, 0),
(15790002, 194912, 1579, 0, 0, '12', 0, 0, 2338.32, 2565.08, 419.246, 0, 0, 0, 0.0, 1.0, 7200, 255, 1, 0),
(15790003, 194913, 1579, 0, 0, '12', 0, 0, 2306.41, 2571.84, 372.476, 0, 0, 0, 0.0, 1.0, 7200, 255, 1, 0),
(15790004, 249756, 1579, 0, 0, '12', 0, 0, 2650.38, 2632.83, 370.655, 4.12925, 0, 0, 0.880525, -0.474001, 7200, 255, 1, 0),
(15790005, 249756, 1579, 0, 0, '12', 0, 0, 2648.03, 2505.74, 370.915, 2.19041, 0, 0, 0.889022, 0.457864, 7200, 255, 1, 0),
(15790006, 194774, 1579, 0, 0, '12', 0, 0, 2777.51, 2626.16, 364.25, 4.18879, 0, 0, 0.866025, -0.5, 7200, 255, 0, 0),
(15790007, 194775, 1579, 0, 0, '12', 0, 0, 2776.66, 2512.09, 364.25, 2.09439, 0, 0, 0.866024, 0.500002, 7200, 255, 0, 0),
(15790008, 194776, 1579, 0, 0, '12', 0, 0, 2677.91, 2569.82, 364.25, 0, 0, 0, 0.0, 1.0, 7200, 255, 0, 0),
(15790009, 194740, 1579, 0, 0, '12', 0, 0, 2759.41, 2594.22, 364.314, 4.18879, 0, 0, 0.866025, -0.5, 7200, 255, 1, 0),
(15790010, 194741, 1579, 0, 0, '12', 0, 0, 2704.1, 2569.34, 364.314, 0, 0, 0, 0.0, 1.0, 7200, 255, 1, 0),
(15790011, 194742, 1579, 0, 0, '12', 0, 0, 2715.51, 2569.34, 364.314, 0, 0, 0, 0.0, 1.0, 7200, 255, 1, 0),
(15790012, 194743, 1579, 0, 0, '12', 0, 0, 2726.91, 2569.34, 364.314, 0, 0, 0, 0.0, 1.0, 7200, 255, 1, 0),
(15790013, 194744, 1579, 0, 0, '12', 0, 0, 2753.71, 2584.34, 364.314, 4.18879, 0, 0, 0.866025, -0.5, 7200, 255, 1, 0),
(15790014, 194745, 1579, 0, 0, '12', 0, 0, 2765.33, 2534.48, 364.314, 2.09439, 0, 0, 0.866024, 0.500002, 7200, 255, 1, 0),
(15790015, 194746, 1579, 0, 0, '12', 0, 0, 2765.11, 2604.1, 364.314, 4.18879, 0, 0, 0.866025, -0.5, 7200, 255, 1, 0),
(15790016, 194747, 1579, 0, 0, '12', 0, 0, 2753.92, 2554.24, 364.314, 2.09439, 0, 0, 0.866024, 0.500002, 7200, 255, 1, 0),
(15790017, 194748, 1579, 0, 0, '12', 0, 0, 2759.62, 2544.36, 364.314, 2.09439, 0, 0, 0.866024, 0.500002, 7200, 255, 1, 0),
(15790018, 194749, 1579, 0, 0, '12', 0, 0, 2744.56, 2569.35, 363.74, 3.14159, 0, 0, 1.0, 1e-06, 7200, 255, 0, 0),
(15790019, 249754, 1579, 0, 0, '12', 0, 0, 2760.21, 2555.86, 358.679, 2.80602, 0, 0, 0.985957, 0.167, 7200, 255, 1, 0),
(15790020, 249759, 1579, 0, 0, '12', 0, 0, 2759.39, 2569.29, 364.314, 0.0166533, 0, 0, 0.008327, 0.999965, 7200, 255, 1, 0),
(15790021, 249763, 1579, 0, 0, '12', 0, 0, 2717.35, 2618.38, 364.314, 0.402404, 0, 0, 0.199847, 0.979827, 7200, 255, 1, 0),
(15790022, 249764, 1579, 0, 0, '12', 0, 0, 2723.61, 2534.58, 364.314, 0, 0, 0, 0.0, 1.0, 7200, 255, 1, 0),
(15790023, 249782, 1579, 0, 0, '12', 0, 0, 2723.32, 2534.2, 382.151, 0, 0, 0, 0.0, 1.0, 7200, 255, 1, 0),
(15790024, 249788, 1579, 0, 0, '12', 0, 0, 2675.82, 2569.29, 364.314, 0, 0, 0, 0.0, 1.0, 7200, 255, 1, 0),
(15790025, 249749, 1579, 0, 0, '12', 0, 0, 2790.45, 2569.37, 368.904, 3.05178, 0, 0, 0.998992, 0.044891, 7200, 255, 1, 0),
(15790026, 249762, 1579, 0, 0, '12', 0, 0, 2696.17, 2545.06, 364.314, 6.12606, 0, 0, 0.078482, -0.996916, 7200, 255, 1, 0),
(15790027, 249762, 1579, 0, 0, '12', 0, 0, 2747.77, 2516.08, 364.314, 3.44979, 0, 0, 0.98815, -0.15349, 7200, 255, 1, 0),
(15790028, 249762, 1579, 0, 0, '12', 0, 0, 2747.36, 2622.89, 364.314, 4.31623, 0, 0, 0.832429, -0.554131, 7200, 255, 1, 0),
(15790029, 249762, 1579, 0, 0, '12', 0, 0, 2696.18, 2593.37, 364.314, 0.611996, 0, 0, 0.301245, 0.953547, 7200, 255, 1, 0),
(15790030, 249762, 1579, 0, 0, '12', 0, 0, 2785.06, 2558.44, 364.314, 3.16736, 0, 0, 0.999917, -0.012883, 7200, 255, 1, 0),
(15790031, 249762, 1579, 0, 0, '12', 0, 0, 2785.79, 2581.58, 364.314, 2.33538, 0, 0, 0.919847, 0.392278, 7200, 255, 1, 0),
(15790032, 249767, 1579, 0, 0, '12', 0, 0, 2708.9, 2540.14, 362.17, 5.39875, 0, 0, 0.427945, -0.903805, 7200, 255, 1, 0),
(15790033, 249768, 1579, 0, 0, '12', 0, 0, 2720.62, 2550.11, 362.141, 0.1955, 0, 0, 0.097594, 0.995226, 7200, 255, 1, 0),
(15790034, 249766, 1579, 0, 0, '12', 0, 0, 2738.33, 2540.44, 365.236, 6.11418, 0, 0, 0.084402, -0.996432, 7200, 255, 1, 0),
(15790035, 249769, 1579, 0, 0, '12', 0, 0, 2735.51, 2524.25, 362.227, 0.839229, 0, 0, 0.407408, 0.913246, 7200, 255, 1, 0),
(15790036, 249773, 1579, 0, 0, '12', 0, 0, 2702.75, 2609.05, 365.379, 5.55464, 0, 0, 0.35627, -0.934383, 7200, 255, 1, 0),
(15790037, 249765, 1579, 0, 0, '12', 0, 0, 2734.79, 2625.81, 365.262, 4.86425, 0, 0, 0.65143, -0.758709, 7200, 255, 1, 0),
(15790038, 249755, 1579, 0, 0, '12', 0, 0, 2772.26, 2568.28, 364.314, 3.14159, 0, 0, 1.0, 1e-06, 7200, 255, 1, 0);

DELETE FROM `creature` WHERE `guid` IN (15790001, 15790002, 15790003);
INSERT INTO `creature` (`guid`, `id`, `map`, `zoneId`, `areaId`, `spawnDifficulties`, `PhaseId`, `PhaseGroup`, `modelid`, `equipment_id`, `position_x`, `position_y`, `position_z`, `orientation`, `spawntimesecs`, `wander_distance`, `currentwaypoint`, `MovementType`, `npcflag`, `unit_flags`, `unit_flags2`, `unit_flags3`, `VerifiedBuild`) VALUES
(15790001, 106570, 1579, 0, 0, '12', 0, 0, 0, 1, 2340.01, 2572.9, 419.365, 6.2648, 86400, 0, 0, 0, NULL, NULL, NULL, NULL, 0),
(15790002, 106591, 1579, 0, 0, '12', 0, 0, 0, 0, 2723.19, 2534.24, 365.573, 1.01164, 86400, 0, 0, 0, NULL, NULL, NULL, NULL, 0),
(15790003, 106592, 1579, 0, 0, '12', 0, 0, 0, 0, 2722.87, 2533.57, 374.398, 1.01511, 86400, 0, 0, 0, NULL, NULL, NULL, NULL, 0);

DELETE FROM `spawn_group_template` WHERE `groupId`=14617;
INSERT INTO `spawn_group_template` (`groupId`, `groupName`, `groupFlags`) VALUES (14617, 'Ulduar - Hunter, The Creator''s Workshop', 4);
DELETE FROM `spawn_group` WHERE `groupId`=14617;
INSERT INTO `spawn_group` (`groupId`, `spawnType`, `spawnId`) VALUES
(14617, 0, 14950070), (14617, 0, 15790001), (14617, 0, 15790002), (14617, 0, 15790003),
(14617, 1, 15790001), (14617, 1, 15790002), (14617, 1, 15790003), (14617, 1, 15790004), (14617, 1, 15790005), (14617, 1, 15790006),
(14617, 1, 15790007), (14617, 1, 15790008), (14617, 1, 15790009), (14617, 1, 15790010), (14617, 1, 15790011), (14617, 1, 15790012),
(14617, 1, 15790013), (14617, 1, 15790014), (14617, 1, 15790015), (14617, 1, 15790016), (14617, 1, 15790017), (14617, 1, 15790018),
(14617, 1, 15790019), (14617, 1, 15790020), (14617, 1, 15790021), (14617, 1, 15790022), (14617, 1, 15790023), (14617, 1, 15790024),
(14617, 1, 15790025), (14617, 1, 15790026), (14617, 1, 15790027), (14617, 1, 15790028), (14617, 1, 15790029), (14617, 1, 15790030),
(14617, 1, 15790031), (14617, 1, 15790032), (14617, 1, 15790033), (14617, 1, 15790034), (14617, 1, 15790035), (14617, 1, 15790036),
(14617, 1, 15790037), (14617, 1, 15790038);

UPDATE `creature_template` SET `npcflag`=3, `ScriptName`='npc_mimiron_creators_workshop' WHERE `entry`=106558;
UPDATE `creature_template` SET `faction`=2804, `ScriptName`='npc_grif_creators_workshop' WHERE `entry`=106570;
UPDATE `creature_template` SET `unit_flags`=768 WHERE `entry`=106591;
UPDATE `creature_template` SET `unit_flags`=33554944 WHERE `entry`=106592;
UPDATE `creature_template` SET `unit_flags`=33554432 WHERE `entry`=106574;
-- The fusion cores burn whoever stands near the press; the two bunnies cannot be seen or touched
UPDATE `creature_template` SET `faction`=14, `unit_flags`=33554432, `ScriptName`='npc_fusion_core_creators_workshop' WHERE `entry` IN (106613, 106925);
UPDATE `creature_template_difficulty` SET `MinLevel`=110, `MaxLevel`=110, `LevelScalingMin`=98, `LevelScalingMax`=110
WHERE `DifficultyID`=0 AND `Entry` IN (106570, 106574, 106591, 106592, 106613, 106925);
DELETE FROM `creature_equip_template` WHERE `CreatureID` IN (106570);
INSERT INTO `creature_equip_template` (`CreatureID`, `ID`, `ItemID1`, `ItemID2`, `ItemID3`, `VerifiedBuild`) VALUES
(106570, 1, 0, 0, 120060, 0);

-- Mimiron's gossip
DELETE FROM `creature_template_gossip` WHERE `CreatureID`=106558;
INSERT INTO `creature_template_gossip` (`CreatureID`, `MenuID`, `VerifiedBuild`) VALUES (106558, 19589, 0);
DELETE FROM `npc_text` WHERE `ID`=29002;
INSERT INTO `npc_text` (`ID`, `Probability0`, `BroadcastTextID0`, `VerifiedBuild`) VALUES (29002, 1, 109762, 0);
DELETE FROM `gossip_menu` WHERE `MenuID`=19589;
INSERT INTO `gossip_menu` (`MenuID`, `TextID`, `VerifiedBuild`) VALUES (19589, 29002, 0);
DELETE FROM `gossip_menu_option` WHERE `MenuID`=19589;
INSERT INTO `gossip_menu_option` (`MenuID`, `OptionID`, `OptionNpc`, `OptionText`, `OptionBroadcastTextID`, `VerifiedBuild`) VALUES
(19589, 0, 0, 'I''m ready to get started.', 109763, 0);

DELETE FROM `conditions` WHERE (`SourceTypeOrReferenceId`=15 AND `SourceGroup`=19589) OR (`SourceTypeOrReferenceId`=13 AND `SourceEntry` IN (211567, 212203))
    OR (`SourceTypeOrReferenceId`=32 AND `SourceGroup`=5 AND `SourceEntry`=249755);
INSERT INTO `conditions` (`SourceTypeOrReferenceId`, `SourceGroup`, `SourceEntry`, `SourceId`, `ElseGroup`, `ConditionTypeOrReference`, `ConditionTarget`, `ConditionValue1`, `ConditionValue2`, `ConditionValue3`, `NegativeCondition`, `Comment`) VALUES
(15, 19589, 0, 0, 0, 47, 0, 42158, 8, 0, 0, 'Mimiron - I''m ready to get started: The Creator''s Workshop in progress'),
(13, 1, 211567, 0, 0, 31, 0, 4, 0, 0, 0, 'Kill Credit (Mimiron Assisted) - players'),
(13, 1, 212203, 0, 0, 31, 0, 4, 0, 0, 0, 'The Storm Leviathan''s static electricity - players'),
(32, 5, 249755, 0, 0, 47, 0, 42185, 8, 0, 0, 'Teleportation Pad in the workshop - seen with Never Hunt Alone in progress');

-- The Fusion Press's ring of fire: 0 to 30 yards out in six seconds
DELETE FROM `areatrigger_template` WHERE `Id`=6925 AND `IsCustom`=0;
INSERT INTO `areatrigger_template` (`Id`, `IsCustom`, `Flags`, `VerifiedBuild`) VALUES (6925, 0, 0, 0);
DELETE FROM `areatrigger_create_properties` WHERE `Id`=6925 AND `IsCustom`=0;
INSERT INTO `areatrigger_create_properties` (`Id`, `IsCustom`, `AreaTriggerId`, `IsAreatriggerCustom`, `Flags`, `AnimId`, `SpellForVisuals`, `Shape`, `ShapeData0`, `ShapeData1`, `ScriptName`, `VerifiedBuild`) VALUES
(6925, 0, 6925, 0, 0, -1, NULL, 3, 4, 4, '', 0);
DELETE FROM `areatrigger_template_actions` WHERE `AreaTriggerId`=6925 AND `IsCustom`=0;
INSERT INTO `areatrigger_template_actions` (`AreaTriggerId`, `IsCustom`, `ActionType`, `ActionParam`, `TargetType`) VALUES (6925, 0, 0, 211901, 2);
DELETE FROM `areatrigger_create_properties_polygon_vertex` WHERE `AreaTriggerCreatePropertiesId`=6925 AND `IsCustom`=0;
INSERT INTO `areatrigger_create_properties_polygon_vertex` (`AreaTriggerCreatePropertiesId`, `IsCustom`, `Idx`, `VerticeX`, `VerticeY`, `VerticeTargetX`, `VerticeTargetY`, `VerifiedBuild`) VALUES
(6925, 0, 0, 0.100098, 0.0, 29.0, 0.0, 0), (6925, 0, 1, 0.0859375, 0.050293, 25.1099, 14.5, 0), (6925, 0, 2, 0.0498047, 0.0869141, 14.5, 25.1099, 0), (6925, 0, 3, 0.0, 0.100586, 0.0, 29.0, 0),
(6925, 0, 4, -0.0493164, 0.0869141, -14.5, 25.1099, 0), (6925, 0, 5, -0.0864258, 0.050293, -25.1201, 14.5, 0), (6925, 0, 6, -0.0996094, 0.0, -29.0, 0.0, 0), (6925, 0, 7, -0.0864258, -0.0488281, -25.1201, -14.5, 0),
(6925, 0, 8, -0.0493164, -0.0869141, -14.5, -25.1201, 0), (6925, 0, 9, 0.0, -0.100098, 0.0, -29.0, 0), (6925, 0, 10, 0.0498047, -0.0869141, 14.5, -25.1201, 0), (6925, 0, 11, 0.0859375, -0.0488281, 25.1099, -14.5, 0),
(6925, 0, 12, 0.100098, 0.0, 29.0, 0.0, 0), (6925, 0, 13, 1.0, 0.0, 30.0, 0.0, 0), (6925, 0, 14, 0.865723, 0.5, 25.98, 15.0, 0), (6925, 0, 15, 0.5, 0.866211, 15.0, 25.98, 0),
(6925, 0, 16, 0.0, 1.0, 0.0, 30.0, 0), (6925, 0, 17, -0.5, 0.866211, -15.0, 25.98, 0), (6925, 0, 18, -0.866211, 0.5, -25.9902, 15.0, 0), (6925, 0, 19, -1.0, 0.0, -30.0, 0.0, 0),
(6925, 0, 20, -0.866211, -0.5, -25.9902, -15.0, 0), (6925, 0, 21, -0.5, -0.866211, -15.0, -25.9902, 0), (6925, 0, 22, 0.0, -1.0, 0.0, -30.0, 0), (6925, 0, 23, 0.5, -0.866211, 15.0, -25.9902, 0),
(6925, 0, 24, 0.865723, -0.5, 25.98, -15.0, 0), (6925, 0, 25, 1.0, 0.0, 30.0, 0.0, 0);

-- The Creator's Workshop and Never Hunt Alone: Mimiron gives both, one after the other, after Stolen Thunder
DELETE FROM `creature_queststarter` WHERE `quest` IN (42158, 42185);
INSERT INTO `creature_queststarter` (`id`, `quest`, `VerifiedBuild`) VALUES (106558, 42158, 0), (106558, 42185, 0);
DELETE FROM `quest_template_addon` WHERE `ID`=42158;
INSERT INTO `quest_template_addon` (`ID`, `PrevQuestID`, `ScriptName`) VALUES (42158, 41574, 'quest_the_creators_workshop');
DELETE FROM `quest_template_addon` WHERE `ID`=42185;
INSERT INTO `quest_template_addon` (`ID`, `PrevQuestID`, `ScriptName`) VALUES (42185, 42158, 'quest_never_hunt_alone');
DELETE FROM `quest_offer_reward` WHERE `ID` IN (42158, 42185);
INSERT INTO `quest_offer_reward` (`ID`, `Emote1`, `RewardText`, `VerifiedBuild`) VALUES
(42158, 1, 'The Temple of Storms is close by, so you should get there before that thieving vrykul.', 0),
(42185, 1, 'Brann won''t believe it when I tell him. What an adventure!', 0);
DELETE FROM `quest_request_items` WHERE `ID`=42158;
INSERT INTO `quest_request_items` (`ID`, `EmoteOnComplete`, `CompletionText`, `VerifiedBuild`) VALUES
(42158, 1, 'Remember, anything is science if you write it down!', 0);

DELETE FROM `conversation_template` WHERE `Id` IN (2073, 2074, 2075, 2083, 2100, 2103, 2104, 2112, 2113, 2114, 2207);
INSERT INTO `conversation_template` (`Id`, `FirstLineId`, `LastLineEndTime`, `Flags`, `ScriptName`, `VerifiedBuild`) VALUES
(2073, 4400, 32300, 0, '', 0),
(2074, 4404, 2650, 0, '', 0),
(2075, 4407, 19450, 0, '', 0),
(2083, 4427, 13850, 0, '', 0),
(2100, 4446, 27700, 0, '', 0),
(2103, 4467, 13100, 0, '', 0),
(2104, 4469, 14200, 0, '', 0),
(2112, 4478, 17400, 0, '', 0),
(2113, 4488, 5650, 0, '', 0),
(2114, 4491, 20400, 0, '', 0),
(2207, 4656, 6850, 0, '', 0);
DELETE FROM `conversation_actors` WHERE `ConversationId` IN (2073, 2074, 2075, 2083, 2100, 2103, 2104, 2112, 2113, 2114, 2207);
INSERT INTO `conversation_actors` (`ConversationId`, `ConversationActorId`, `ConversationActorGuid`, `Idx`, `CreatureId`, `CreatureDisplayInfoId`, `NoActorObject`, `ActivePlayerObject`, `VerifiedBuild`) VALUES
(2073, 52880, 0, 0, 106558, 28578, 0, 0, 0),
(2074, 0, 14950070, 0, 0, 0, 0, 0, 0),
(2075, 0, 14950070, 0, 0, 0, 0, 0, 0),
(2083, 0, 14950070, 0, 0, 0, 0, 0, 0),
(2100, 52880, 0, 0, 106558, 28578, 0, 0, 0),
(2100, 52299, 0, 1, 106570, 66838, 0, 0, 0),
(2103, 52299, 0, 0, 106570, 66838, 0, 0, 0),
(2103, 52880, 0, 1, 106558, 28578, 0, 0, 0),
(2104, 52880, 0, 0, 106558, 28578, 0, 0, 0),
(2112, 52880, 0, 0, 106558, 28578, 0, 0, 0),
(2113, 52880, 0, 0, 106558, 28578, 0, 0, 0),
(2114, 0, 14950070, 0, 0, 0, 0, 0, 0),
(2114, 0, 15790001, 1, 0, 0, 0, 0, 0),
(2207, 0, 14950070, 0, 0, 0, 0, 0, 0);
DELETE FROM `conversation_line_template` WHERE `Id` IN (4400, 4402, 4403, 4404, 4407, 4408, 4427, 4428, 4446, 4447, 4462, 4467, 4468, 4469, 4470, 4478, 4479, 4488, 4491, 4494, 4495, 4656);
INSERT INTO `conversation_line_template` (`Id`, `StartTime`, `UiCameraID`, `ActorIdx`, `Flags`, `VerifiedBuild`) VALUES
(4400, 0, 623, 0, 0, 0), -- Mimiron: Excellent! You made it through in one piece! You can never be sure about the reliability of ...
(4402, 11650, 623, 0, 0, 0), -- Mimiron: I'm preparing the diagnostic systems now. Say, you had quite an epic struggle with that ...
(4403, 27200, 623, 0, 0, 0), -- Mimiron: Steam pump... check. Low-ion energy converter units... check, check, and... check.
(4404, 0, 0, 0, 0, 0), -- Mimiron: There you are! Right on schedule.
(4407, 0, 0, 0, 0, 0), -- Mimiron: Engaging processors. Initializing download relays. I don't anticipate any incompatibilities ...
(4408, 10850, 0, 0, 0, 0), -- Mimiron: Once the process kicks into gear, it should only take a minute or two to retrieve the ...
(4427, 0, 0, 0, 0, 0), -- Mimiron: Now, let's recall that observation unit from Stormheim.
(4428, 10750, 0, 0, 0, 0), -- Mimiron: Stormheim... Stormheim... Ah, there it is.
(4446, 0, 623, 0, 0, 0), -- Mimiron: Those alarms indicate that we're encountering some... minor technical difficulties with the ...
(4447, 11500, 623, 0, 0, 0), -- Mimiron: All you need to do is deactivate the two control panels over by the fusion press. ...
(4462, 24950, 91, 1, 0, 0), -- Grif: I'm not... Oh, fer crying out loud!
(4467, 0, 91, 0, 0, 0), -- Grif: You did it! The flames are dyin' down.
(4468, 7900, 621, 1, 0, 0), -- Mimiron: Astounding! Fusion system running at 98.33 percent efficiency. Repeating, of course.
(4469, 0, 623, 0, 0, 0), -- Mimiron: Oh dear. Now the Storm Leviathan unit is experiencing a target recognition system malfunction.
(4470, 9700, 623, 0, 0, 0), -- Mimiron: Activate the stabilization matrix before it tears the whole lab apart!
(4478, 0, 623, 0, 0, 0), -- Mimiron: Leviathan unit stable! Excellent work, most excellent indeed.
(4479, 8050, 623, 0, 0, 0), -- Mimiron: Well, friends, the good news is the download is 89%% complete! But we may also be ...
(4488, 0, 623, 0, 0, 0), -- Mimiron: Download complete! Splendid work, positively splendid. Please join me at the control console.
(4491, 0, 0, 0, 0, 0), -- Mimiron: Yes... yes, I see. Oh. No, no, no. Not good. Not good at all.
(4494, 9050, 0, 1, 0, 0), -- Grif: What is it? Where's Prustaga headed?
(4495, 14850, 0, 0, 0, 0), -- Mimiron: Thorim's throne at the Temple of Storms. I suggest you get moving. We don't have much time!
(4656, 0, 0, 0, 0, 0); -- Mimiron: Use my teleportation pad to exit the workshop. We need to get you to the Temple of Storms ...
