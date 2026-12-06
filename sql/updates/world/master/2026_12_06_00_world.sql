-- The Emerald Nightmare: the green instance portal at the raid entrance.
-- Gameobject 253129 "Instance Portal" (display 6450, instanceportal_green.m2,
-- a Legion-era 7.1.5 template), placed on the entrance trigger 1220005 at the
-- foot of Shaladrassil and facing the exit landing point (WorldSafeLocs 5687).
-- Purely visual: the walk-in teleport stays on the areatrigger.
DELETE FROM `gameobject` WHERE `guid` = 12200008;
INSERT INTO `gameobject` (`guid`, `id`, `map`, `zoneId`, `areaId`, `spawnDifficulties`, `phaseUseFlags`, `PhaseId`, `PhaseGroup`, `terrainSwapMap`, `position_x`, `position_y`, `position_z`, `orientation`, `rotation0`, `rotation1`, `rotation2`, `rotation3`, `spawntimesecs`, `animprogress`, `state`, `ScriptName`, `StringId`, `VerifiedBuild`) VALUES
(12200008, 253129, 1220, 7558, 8179, '0', 0, 0, 0, -1, 3614.3474, 6506.3433, 183.47836, 3.8631, 0, 0, -0.935625, 0.352994, 120, 255, 1, '', NULL, 0);
