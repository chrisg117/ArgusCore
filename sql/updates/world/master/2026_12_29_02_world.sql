-- Illidari Allies (44120): three Illidari Enforcers near Elerion in Stormwind: one stands, one talks and one walks around. Elerion
-- stands beside them. From a retail sniff (12.1.7.71586).
UPDATE `creature_template` SET `npcflag` = 1, `unit_flags` = 768, `AIName` = 'SmartAI' WHERE `entry` IN (113392);
UPDATE `creature_template_difficulty` SET `MinLevel` = 110, `MaxLevel` = 110, `LevelScalingMin` = 98, `LevelScalingMax` = 110 WHERE `Entry` IN (113392);
DELETE FROM `creature_equip_template` WHERE `CreatureID` IN (113392);
INSERT INTO `creature_equip_template` (`CreatureID`, `ID`, `ItemID1`, `ItemID2`, `ItemID3`) VALUES
(113392, 1, 128359, 128371, 0);
DELETE FROM `creature_template_gossip` WHERE `CreatureID` IN (113392);
INSERT INTO `creature_template_gossip` (`CreatureID`, `MenuID`) VALUES
(113392, 19810);
DELETE FROM `conditions` WHERE `SourceTypeOrReferenceId` = 32 AND `SourceGroup` = 3 AND `SourceEntry` = 113392;
INSERT INTO `conditions` (`SourceTypeOrReferenceId`, `SourceGroup`, `SourceEntry`, `ElseGroup`, `ConditionTypeOrReference`, `ConditionValue1`, `ConditionValue2`, `NegativeCondition`, `Comment`) VALUES
(32, 3, 113392, 0, 47, 44463, 64, 0, 'Illidari Enforcer: as Elerion'),
(32, 3, 113392, 1, 47, 44120, 74, 0, 'Illidari Enforcer: as Elerion');
UPDATE `creature` SET `position_x` = -8895.939, `position_y` = 1023.25, `position_z` = 124.497, `orientation` = 4.1405 WHERE `guid` = 15190009;
DELETE FROM `creature` WHERE `guid` BETWEEN 15230207 AND 15230209;
INSERT INTO `creature` (`guid`, `id`, `map`, `zoneId`, `areaId`, `equipment_id`, `position_x`, `position_y`, `position_z`, `orientation`, `spawntimesecs`, `MovementType`, `unit_flags`) VALUES
(15230207, 113392, 0, 1519, 1519, 1, -8919.212, 994.642, 122.508, 4.512, 120, 0, NULL),
(15230208, 113392, 0, 1519, 1519, 1, -8909.122, 1008.896, 124.409, 3.019, 120, 0, NULL),
(15230209, 113392, 0, 1519, 1519, 1, -8921.3, 991.02, 122.07, 5.216, 120, 2, NULL);
DELETE FROM `creature_addon` WHERE `guid` BETWEEN 15230207 AND 15230209;
INSERT INTO `creature_addon` (`guid`, `PathId`, `StandState`, `AnimTier`, `emote`) VALUES
(15230209, 152302090, 0, 0, 0);
DELETE FROM `waypoint_path` WHERE `PathId` BETWEEN 152302070 AND 152302099;
INSERT INTO `waypoint_path` (`PathId`, `MoveType`, `Flags`, `Velocity`, `Comment`) VALUES
(152302090, 0, 0, NULL, 'Illidari Enforcer - patrol by Elerion');
DELETE FROM `waypoint_path_node` WHERE `PathId` BETWEEN 152302070 AND 152302099;
INSERT INTO `waypoint_path_node` (`PathId`, `NodeId`, `PositionX`, `PositionY`, `PositionZ`, `Delay`) VALUES
(152302090, 1, -8918.85, 986.57, 122.03, 0),
(152302090, 2, -8919.41, 980.61, 121, 5300),
(152302090, 3, -8916.41, 987.44, 122.46, 0),
(152302090, 4, -8913.91, 992.69, 122.96, 0),
(152302090, 5, -8911.41, 996.44, 123.46, 0),
(152302090, 6, -8907.66, 1001.69, 123.71, 0),
(152302090, 7, -8904.41, 1007.94, 124.46, 0),
(152302090, 8, -8900.41, 1012.19, 124.46, 0),
(152302090, 9, -8896.91, 1012.94, 124.46, 0),
(152302090, 10, -8891.92, 1012.77, 124.41, 6800),
(152302090, 11, -8901.86, 1012.65, 124.49, 0),
(152302090, 12, -8907.11, 1008.4, 124.49, 0),
(152302090, 13, -8913.11, 1001.4, 123.49, 0),
(152302090, 14, -8916.11, 995.65, 123.24, 0),
(152302090, 15, -8921.3, 991.02, 122.07, 4900);
DELETE FROM `smart_scripts` WHERE (`source_type` = 0 AND `entryorguid` = -15230208) OR (`source_type` = 9 AND `entryorguid` = 11339200);
INSERT INTO `smart_scripts` (`entryorguid`, `source_type`, `id`, `event_type`, `event_param1`, `event_param2`, `event_param3`, `event_param4`, `action_type`, `action_param1`, `action_param2`, `action_param3`, `action_param4`, `target_type`, `target_param1`, `target_param2`, `comment`) VALUES
(-15230208, 0, 0, 1, 1000, 5000, 11000, 14000, 80, 11339200, 0, 0, 0, 1, 0, 0, 'Illidari Enforcer - Out of combat - Talk'),
(11339200, 9, 0, 0, 0, 0, 0, 0, 10, 1, 6, 25, 274, 1, 0, 0, 'Illidari Enforcer - Talk - Random emote'),
(11339200, 9, 1, 0, 2400, 2400, 0, 0, 10, 1, 6, 25, 274, 1, 0, 0, 'Illidari Enforcer - Talk - Random emote'),
(11339200, 9, 2, 0, 2400, 2400, 0, 0, 10, 1, 6, 25, 274, 1, 0, 0, 'Illidari Enforcer - Talk - Random emote');
