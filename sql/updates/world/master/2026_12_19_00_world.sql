-- Shield's Rest (map 1495) holds three scenarios: the Protection warrior's 909 "Legacy of the Icebreaker", the Beast Mastery
-- hunter's 1068 "Thunder of the Titans" and the Protection paladin's 1082. The `scenarios` table can name one per map, so it names
-- none; the instance picks the scenario by the class of the first player in (as LegionCore 7.3.5's scenario_data does) and spawns
-- only that class's spawn group. The warrior's spawns (2026_12_15_00) were loaded for anyone until now.
DELETE FROM `scenarios` WHERE `map`=1495;

DELETE FROM `spawn_group_template` WHERE `groupId` IN (14615, 14616);
INSERT INTO `spawn_group_template` (`groupId`, `groupName`, `groupFlags`) VALUES
(14615, 'Shield''s Rest - Warrior, Legacy of the Icebreaker', 4),
(14616, 'Shield''s Rest - Hunter, Thunder of the Titans', 4);

DELETE FROM `spawn_group` WHERE `groupId`=14615;
INSERT INTO `spawn_group` (`groupId`, `spawnType`, `spawnId`)
SELECT 14615, 0, `guid` FROM `creature` WHERE `map`=1495 AND `guid` BETWEEN 12206100 AND 12206197;
INSERT INTO `spawn_group` (`groupId`, `spawnType`, `spawnId`)
SELECT 14615, 1, `guid` FROM `gameobject` WHERE `map`=1495 AND `guid` BETWEEN 12206100 AND 12206109;
