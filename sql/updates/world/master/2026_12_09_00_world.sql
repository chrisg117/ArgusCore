-- The New Blood scenario (map 1522): the two Barrier Control crystals floating at the fel wall, one at either end
DELETE FROM `gameobject` WHERE `guid` IN (15220005, 15220006);
INSERT INTO `gameobject` (`guid`, `id`, `map`, `zoneId`, `areaId`, `spawnDifficulties`, `phaseUseFlags`, `PhaseId`, `PhaseGroup`, `terrainSwapMap`, `position_x`, `position_y`, `position_z`, `orientation`, `rotation0`, `rotation1`, `rotation2`, `rotation3`, `spawntimesecs`, `animprogress`, `state`, `ScriptName`, `StringId`, `VerifiedBuild`) VALUES
(15220005, 246565, 1522, 0, 0, '12', 0, 0, 0, -1, 3031.07, 1080.03, 222.46, 4.90, 0, 0, 0.6378, -0.7702, 86400, 255, 1, '', NULL, 0),
(15220006, 246565, 1522, 0, 0, '12', 0, 0, 0, -1, 3038.60, 1105.92, 223.06, 4.65, 0, 0, 0.7288, -0.6847, 86400, 255, 1, '', NULL, 0);
-- Barrier Control is the floating fel crystal (7lg_legion_structurestabilizer), as the Spire Stabilizers are, not the Legion communication orb; it is used nowhere else
UPDATE `gameobject_template` SET `displayId`=28635, `size`=1 WHERE `entry`=246565;
-- The Fel Wall stands between its two frames at the foot of the hill, not further up it
UPDATE `gameobject` SET `position_x`=3037.97, `position_y`=1089.34, `position_z`=223.25, `orientation`=5.9423, `rotation0`=0, `rotation1`=0, `rotation2`=0.169614, `rotation3`=-0.985511 WHERE `guid`=15220001;
-- ... and a little wider, so it meets both frames (only this scenario spawns it)
UPDATE `gameobject_template` SET `size`=0.94 WHERE `entry`=243492;
