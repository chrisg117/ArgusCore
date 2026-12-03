-- Emerald Nightmare: Cenarius and Malfurion spawns in the Moonglade grove (Normal only).
-- Cenarius: the user's .gps reading (2026-12-03), facing into the grove. Malfurion: a
-- default 25 yd in front of him, facing him (calibrate: no video showed his pre-pull spot).
DELETE FROM `creature` WHERE `guid` IN (1520120, 1520121);
INSERT INTO `creature` (`guid`, `id`, `map`, `zoneId`, `areaId`, `spawnDifficulties`, `phaseUseFlags`, `PhaseId`, `PhaseGroup`, `terrainSwapMap`, `modelid`, `equipment_id`, `position_x`, `position_y`, `position_z`, `orientation`, `spawntimesecs`, `wander_distance`, `currentwaypoint`, `curHealthPct`, `MovementType`, `npcflag`, `unit_flags`, `unit_flags2`, `unit_flags3`, `ScriptName`, `StringId`, `VerifiedBuild`) VALUES
(1520120, 104636, 1520, 0, 0, '14', 0, 0, 0, -1, 0, 0, 11366.602, -12742.695, 488.06863, 1.63, 604800, 0, 0, 100, 0, 0, 0, 0, 0, '', NULL, 0),
(1520121, 106482, 1520, 0, 0, '14', 0, 0, 0, -1, 0, 0, 11367.0, -12718.0, 487.42, 4.696, 300, 0, 0, 100, 0, 0, 0, 0, 0, '', NULL, 0);
