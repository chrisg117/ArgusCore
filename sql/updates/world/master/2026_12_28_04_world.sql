-- Demons Among Us (40593): the leaders fight, and the portals are open, as in a retail sniff (12.1.7.71586)
UPDATE `creature` SET `ScriptName` = 'npc_demons_among_us_leader', `unit_flags` = 32768 WHERE `guid` BETWEEN 15190302 AND 15190310 AND `id` IN (100974, 100975, 100977, 100978, 100979, 100980, 100981, 101055, 102554);

-- They were level 3, too low to hit an assassin. As Jace (101055), who stands with them.
UPDATE `creature_template_difficulty` SET `MinLevel` = 100, `MaxLevel` = 100, `LevelScalingMin` = 98, `LevelScalingMax` = 100, `HealthScalingExpansion` = 6
WHERE `Entry` IN (100974, 100975, 100977, 100978, 100979, 100980, 100981, 102554) AND `DifficultyID` = 0 AND `MaxLevel` = 3;

-- The portals' animation (3761): opens, and stays open
DELETE FROM `gameobject_template_addon` WHERE `entry` IN (246706, 246707);
INSERT INTO `gameobject_template_addon` (`entry`, `AIAnimKitID`) VALUES
(246706, 3761),
(246707, 3761);
