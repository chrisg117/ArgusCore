-- Azsuna, Their Dying Breaths (42271): a sixth Cracked Ley Crystal (240267). Wowhead has four map dots for the object; three
-- fit the spawns on the POI points, this one (49.5,25.3, so 694.6,6569.4 within 4.4 by 6.6 yd) fits none. z from the navmesh,
-- respawn as the others.
DELETE FROM `gameobject` WHERE `guid` = 12202106;
INSERT INTO `gameobject` (`guid`, `id`, `map`, `zoneId`, `areaId`, `spawnDifficulties`, `PhaseId`, `PhaseGroup`, `position_x`, `position_y`, `position_z`, `orientation`, `rotation0`, `rotation1`, `rotation2`, `rotation3`, `spawntimesecs`, `animprogress`, `state`, `VerifiedBuild`) VALUES
(12202106, 240267, 1220, 7334, 7340, '0', 0, 0, 694.60, 6569.40, 64.54, 0, 0, 0, 0, 1, 30, 255, 1, 0);
