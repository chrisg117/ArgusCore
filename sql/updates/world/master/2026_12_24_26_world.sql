-- The Dreadblades and the order hall: Rogue, after a retail sniff (12.1.7.71586)

-- The ship to Ratchet, its crew and its fittings are out of the way while the Crimson Veil sets sail
DELETE FROM `conditions` WHERE `SourceTypeOrReferenceId`=32 AND `ConditionValue1`=202180 AND ((`SourceGroup`=5 AND (`SourceEntry`=20808 OR `SourceEntry` BETWEEN 164759 AND 164767)) OR (`SourceGroup`=3 AND `SourceEntry` IN (25078, 25082, 25089, 25093, 25094, 25095, 25096, 25097, 25098, 25111)));
INSERT INTO `conditions` (`SourceTypeOrReferenceId`, `SourceGroup`, `SourceEntry`, `SourceId`, `ElseGroup`, `ConditionTypeOrReference`, `ConditionTarget`, `ConditionValue1`, `ConditionValue2`, `ConditionValue3`, `NegativeCondition`, `Comment`) VALUES
(32, 5, 20808, 0, 0, 1, 0, 202180, 1, 0, 1, 'The Maiden''s Fancy: the scene of the Crimson Veil setting sail does not play'),
(32, 5, 164759, 0, 0, 1, 0, 202180, 1, 0, 1, 'The Maiden''s Fancy: the scene of the Crimson Veil setting sail does not play'),
(32, 5, 164760, 0, 0, 1, 0, 202180, 1, 0, 1, 'The Maiden''s Fancy: the scene of the Crimson Veil setting sail does not play'),
(32, 5, 164761, 0, 0, 1, 0, 202180, 1, 0, 1, 'The Maiden''s Fancy: the scene of the Crimson Veil setting sail does not play'),
(32, 5, 164762, 0, 0, 1, 0, 202180, 1, 0, 1, 'The Maiden''s Fancy: the scene of the Crimson Veil setting sail does not play'),
(32, 5, 164763, 0, 0, 1, 0, 202180, 1, 0, 1, 'The Maiden''s Fancy: the scene of the Crimson Veil setting sail does not play'),
(32, 5, 164764, 0, 0, 1, 0, 202180, 1, 0, 1, 'The Maiden''s Fancy: the scene of the Crimson Veil setting sail does not play'),
(32, 5, 164765, 0, 0, 1, 0, 202180, 1, 0, 1, 'The Maiden''s Fancy: the scene of the Crimson Veil setting sail does not play'),
(32, 5, 164766, 0, 0, 1, 0, 202180, 1, 0, 1, 'The Maiden''s Fancy: the scene of the Crimson Veil setting sail does not play'),
(32, 5, 164767, 0, 0, 1, 0, 202180, 1, 0, 1, 'The Maiden''s Fancy: the scene of the Crimson Veil setting sail does not play'),
(32, 3, 25078, 0, 0, 1, 0, 202180, 1, 0, 1, 'The Maiden''s Fancy: the scene of the Crimson Veil setting sail does not play'),
(32, 3, 25082, 0, 0, 1, 0, 202180, 1, 0, 1, 'The Maiden''s Fancy: the scene of the Crimson Veil setting sail does not play'),
(32, 3, 25089, 0, 0, 1, 0, 202180, 1, 0, 1, 'The Maiden''s Fancy: the scene of the Crimson Veil setting sail does not play'),
(32, 3, 25093, 0, 0, 1, 0, 202180, 1, 0, 1, 'The Maiden''s Fancy: the scene of the Crimson Veil setting sail does not play'),
(32, 3, 25094, 0, 0, 1, 0, 202180, 1, 0, 1, 'The Maiden''s Fancy: the scene of the Crimson Veil setting sail does not play'),
(32, 3, 25095, 0, 0, 1, 0, 202180, 1, 0, 1, 'The Maiden''s Fancy: the scene of the Crimson Veil setting sail does not play'),
(32, 3, 25096, 0, 0, 1, 0, 202180, 1, 0, 1, 'The Maiden''s Fancy: the scene of the Crimson Veil setting sail does not play'),
(32, 3, 25097, 0, 0, 1, 0, 202180, 1, 0, 1, 'The Maiden''s Fancy: the scene of the Crimson Veil setting sail does not play'),
(32, 3, 25098, 0, 0, 1, 0, 202180, 1, 0, 1, 'The Maiden''s Fancy: the scene of the Crimson Veil setting sail does not play'),
(32, 3, 25111, 0, 0, 1, 0, 202180, 1, 0, 1, 'The Maiden''s Fancy: the scene of the Crimson Veil setting sail does not play');

-- Communication Orb under Talgath: its animation shows the bubble around him
UPDATE `gameobject_template_addon` SET `AIAnimKitID`=8859 WHERE `entry`=246544;

-- The hooks that hold Lord Brinebeard down: a bunny at each for its sound
DELETE FROM `creature` WHERE `guid` IN (15450107, 15450108);
INSERT INTO `creature` (`guid`, `id`, `map`, `spawnDifficulties`, `position_x`, `position_y`, `position_z`, `orientation`, `spawntimesecs`, `VerifiedBuild`) VALUES
(15450107, 54638, 1545, '12', -1140.6736, 6094.357, 44.38268, 2.1901789, 86400, 71586),
(15450108, 54638, 1545, '12', -1129.191, 6116.151, 44.32143, 3.1850367, 86400, 71586);
DELETE FROM `creature_static_flags_override` WHERE `SpawnId` IN (15450107, 15450108);
INSERT INTO `creature_static_flags_override` (`SpawnId`, `DifficultyId`, `StaticFlags1`) VALUES
(15450107, 12, 0x20000100),
(15450108, 12, 0x20000100);

-- Filius Sparkstache's book on its lectern, and the gate before the Crucible of the Uncrowned
DELETE FROM `gameobject_template` WHERE `entry` IN (246142, 249517);
INSERT INTO `gameobject_template` (`entry`, `type`, `displayId`, `name`, `size`, `Data0`, `Data2`, `Data4`, `Data7`, `Data8`, `ScriptName`, `VerifiedBuild`) VALUES
(246142, 0, 7320, 'Gate', 0.15, 0, 5000, 0, 5703, 1, 'go_crucible_of_the_uncrowned_gate', 71586),
(249517, 9, 33334, 'Blood Ledger', 1.25, 5121, 8, 42678, 0, 0, '', 71586);
-- No source has the text of the book's page 5121: it cannot be opened
DELETE FROM `gameobject_template_addon` WHERE `entry`=249517;
INSERT INTO `gameobject_template_addon` (`entry`, `flags`) VALUES (249517, 16);
DELETE FROM `gameobject` WHERE `guid` IN (12209048, 12209049);
INSERT INTO `gameobject` (`guid`, `id`, `map`, `spawnDifficulties`, `position_x`, `position_y`, `position_z`, `orientation`, `rotation0`, `rotation1`, `rotation2`, `rotation3`, `spawntimesecs`, `animprogress`, `state`, `VerifiedBuild`) VALUES
(12209048, 246142, 1220, '0', -923.1719, 4584.4307, 703.6165, 0.09482694, 0, 0, 0.047395706, 0.99887615, 300, 255, 1, 71586),
(12209049, 249517, 1220, '0', -939.9402, 4560.4854, 698.1553, 4.031712, 0, 0, -0.902585, 0.43051165, 300, 255, 1, 71586);
DELETE FROM `gameobject_addon` WHERE `guid`=12209049;
INSERT INTO `gameobject_addon` (`guid`, `parent_rotation0`, `parent_rotation1`, `parent_rotation2`, `parent_rotation3`) VALUES
(12209049, 0, 0, -0.33380672, 0.94264156);
