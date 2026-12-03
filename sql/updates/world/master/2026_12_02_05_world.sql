-- Emerald Nightmare: Dragons of Nightmare spawns, Normal only (14).
-- The user's .gps readings in the Dreamway room (2026-12-02): Ysondre's spot (facing the
-- way in) and the four portals (Ashenvale, Duskwood, Feralas, Hinterlands). The cohorts
-- wait hidden 10 yd over their portal, facing Ysondre: Emeriss Ashenvale, Lethon Feralas,
-- Taerar Hinterlands (calibrate); Duskwood only has the Nightmare Portal visual.
DELETE FROM `creature` WHERE `guid` BETWEEN 1520112 AND 1520119;
INSERT INTO `creature` (`guid`, `id`, `map`, `zoneId`, `areaId`, `spawnDifficulties`, `phaseUseFlags`, `PhaseId`, `PhaseGroup`, `terrainSwapMap`, `modelid`, `equipment_id`, `position_x`, `position_y`, `position_z`, `orientation`, `spawntimesecs`, `wander_distance`, `currentwaypoint`, `curHealthPct`, `MovementType`, `npcflag`, `unit_flags`, `unit_flags2`, `unit_flags3`, `ScriptName`, `StringId`, `VerifiedBuild`) VALUES
(1520112, 102679, 1520, 0, 0, '14', 0, 0, 0, -1, 0, 0, 581.80304, -12845.453, 5.9974775, 2.02, 604800, 0, 0, 100, 0, 0, 0, 0, 0, '', NULL, 0),
(1520113, 102683, 1520, 0, 0, '14', 0, 0, 0, -1, 0, 0, 557.35535, -12755.633, 18.977209, 4.98, 604800, 0, 0, 100, 0, 0, 0, 0, 0, '', NULL, 0),
(1520114, 102682, 1520, 0, 0, '14', 0, 0, 0, -1, 0, 0, 700.4682, -12791.117, 18.540741, 3.57, 604800, 0, 0, 100, 0, 0, 0, 0, 0, '', NULL, 0),
(1520115, 102681, 1520, 0, 0, '14', 0, 0, 0, -1, 0, 0, 574.2607, -12925.404, 19.644868, 1.48, 604800, 0, 0, 100, 0, 0, 0, 0, 0, '', NULL, 0),
(1520116, 107146, 1520, 0, 0, '14', 0, 0, 0, -1, 0, 0, 557.35535, -12755.633, 8.977209, 4.98, 604800, 0, 0, 100, 0, 0, 0, 0, 0, '', NULL, 0),
(1520117, 107146, 1520, 0, 0, '14', 0, 0, 0, -1, 0, 0, 507.26093, -12841.924, 13.822356, 6.24, 604800, 0, 0, 100, 0, 0, 0, 0, 0, '', NULL, 0),
(1520118, 107146, 1520, 0, 0, '14', 0, 0, 0, -1, 0, 0, 700.4682, -12791.117, 8.540741, 3.57, 604800, 0, 0, 100, 0, 0, 0, 0, 0, '', NULL, 0),
(1520119, 107146, 1520, 0, 0, '14', 0, 0, 0, -1, 0, 0, 574.2607, -12925.404, 9.644868, 1.48, 604800, 0, 0, 100, 0, 0, 0, 0, 0, '', NULL, 0);
