-- Warrior: Skyhold's war table is seen. The Command Map (102589) there is only a click area, so the table
-- looked empty. Its model, the warrior's command table (7af_warrior_commandtable.m2, the client's display
-- 40304), has no object in the database, so it is given one, as the priest's table was. It stands where the
-- sniffed "[DNT] Command Table Collision Cylinder" (259095, guid 301216) and the Command Map stand.
--
-- Custom data, not from a sniff: the object itself and its facing (the cylinder is round, so its facing
-- says nothing; 0 until seen in the game).

DELETE FROM `gameobject_template` WHERE `entry`=1479001;
INSERT INTO `gameobject_template` (`entry`, `type`, `displayId`, `name`, `size`, `VerifiedBuild`) VALUES
(1479001, 5, 40304, 'Command Map', 1, 0);

-- flags: GO_FLAG_NOT_SELECTABLE and GO_FLAG_NODESPAWN, so that pointing at the table finds the Command Map
DELETE FROM `gameobject_template_addon` WHERE `entry`=1479001;
INSERT INTO `gameobject_template_addon` (`entry`, `faction`, `flags`) VALUES
(1479001, 0, 0x30);

DELETE FROM `gameobject` WHERE `guid`=12206063;
INSERT INTO `gameobject` (`guid`, `id`, `map`, `zoneId`, `areaId`, `spawnDifficulties`, `phaseUseFlags`, `PhaseId`, `PhaseGroup`, `terrainSwapMap`, `position_x`, `position_y`, `position_z`, `orientation`, `rotation0`, `rotation1`, `rotation2`, `rotation3`, `spawntimesecs`, `animprogress`, `state`, `ScriptName`, `StringId`, `VerifiedBuild`) VALUES
(12206063, 1479001, 1479, 7813, 7813, '0', 0, 5997, 0, -1, 1142.71, 7223.2, 101.819, 0, 0, 0, 0, 1, 300, 255, 1, '', NULL, 0); -- Command Map (the table)
