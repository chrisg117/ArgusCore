-- Dreadscar Rift (1107): the Felblood Altar is two pieces, the pool and the Forge of Power at its centre (the piece that
-- shows the scepter); both on the reference spot
UPDATE `gameobject` SET `position_x`=3132.8, `position_y`=1131.16, `position_z`=286.731, `orientation`=3.92708,
    `rotation0`=0, `rotation1`=0, `rotation2`=0.923862, `rotation3`=-0.382725 WHERE `guid`=11070000;
DELETE FROM `gameobject` WHERE `guid`=11070132;
INSERT INTO `gameobject` (`guid`, `id`, `map`, `zoneId`, `areaId`, `spawnDifficulties`, `PhaseId`, `PhaseGroup`, `position_x`, `position_y`, `position_z`, `orientation`, `rotation0`, `rotation1`, `rotation2`, `rotation3`, `spawntimesecs`, `animprogress`, `state`, `VerifiedBuild`) VALUES
(11070132, 247320, 1107, 7875, 7875, '0', 0, 0, 3132.81, 1131.17, 289.74, 3.92877, 0, 0, 0.923539, -0.383505, 300, 255, 1, 0);
