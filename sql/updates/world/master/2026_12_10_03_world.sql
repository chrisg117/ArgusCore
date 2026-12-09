-- The New Blood: the exit gateway behind Xel'toth is live, with the vortex that fills the ritual's gateway (Nether
-- Portal 74974; scale and hover in instance_dreadscar_rift_scenario.cpp) hanging 7.5 yd up in its arch, centred on the
-- way-out area trigger (15220001) and facing the way the group comes in
DELETE FROM `creature` WHERE `guid`=15220015;
INSERT INTO `creature` (`guid`, `id`, `map`, `zoneId`, `areaId`, `spawnDifficulties`, `phaseUseFlags`, `PhaseId`, `PhaseGroup`, `terrainSwapMap`, `modelid`, `equipment_id`, `position_x`, `position_y`, `position_z`, `orientation`, `spawntimesecs`, `wander_distance`, `currentwaypoint`, `curHealthPct`, `MovementType`, `npcflag`, `unit_flags`, `unit_flags2`, `unit_flags3`, `ScriptName`, `StringId`, `VerifiedBuild`) VALUES
(15220015, 74974, 1522, 0, 0, '12', 0, 0, 0, -1, 0, 0, 3085.60, 833.33, 252.50, 1.5708, 300, 0, 0, 100, 0, 0, 33554432, 0, 0, '', NULL, 0);
