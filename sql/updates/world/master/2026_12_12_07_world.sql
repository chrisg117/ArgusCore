-- Ritual Ruination (43254): the demons and warlocks at Gul'dan's ritual and the camp's braziers, fel spreaders and soul
-- harvesters, none of which were spawned. Checked against the recording uG0AT8FnkDM: the two Fel Lords with their braziers
-- on both sides of the way up (39:27), the warlocks and mages round the ritual, the rune under Gul'dan (39:36). They take
-- the warlock for one of their own and let them pass, as there. All are seen only while the quest is incomplete.

-- Creature.db2: the weapons of these very entries
DELETE FROM `creature_equip_template` WHERE `CreatureID` IN (110543, 110547, 110554);
INSERT INTO `creature_equip_template` (`CreatureID`, `ID`, `ItemID1`, `ItemID2`, `ItemID3`, `VerifiedBuild`) VALUES
(110543, 1, 2559, 0, 0, 0),
(110547, 1, 139022, 0, 0, 0),
(110554, 1, 139161, 0, 0, 0);

DELETE FROM `gameobject_template` WHERE `entry` IN (252045, 252047, 252048, 252049, 252050);
INSERT INTO `gameobject_template` (`entry`, `type`, `displayId`, `name`, `size`, `Data3`, `Data13`, `Data22`, `VerifiedBuild`) VALUES
(252045, 10, 27635, 'Communicator', 2, 999999999, 1, 21439, 0),
(252047, 5, 28632, 'Legion Fel Spreader', 1, 1, 0, 0, 0),
(252048, 5, 31888, 'Legion Ground Rune', 1, 1, 0, 0, 0),
(252049, 10, 28634, 'Soul Harvester', 1, 999999999, 1, 21439, 0),
(252050, 5, 27286, 'Legion Brazier', 1, 1, 0, 0, 0);
DELETE FROM `gameobject_template_addon` WHERE `entry` IN (252045, 252047, 252048, 252049, 252050);
INSERT INTO `gameobject_template_addon` (`entry`, `faction`, `flags`) VALUES
(252045, 0, 32),
(252047, 0, 32),
(252048, 0, 32),
(252049, 0, 32),
(252050, 0, 32);

DELETE FROM `creature` WHERE `guid` BETWEEN 12205020 AND 12205037;
INSERT INTO `creature` (`guid`, `id`, `map`, `zoneId`, `areaId`, `spawnDifficulties`, `PhaseId`, `PhaseGroup`, `modelid`, `equipment_id`, `position_x`, `position_y`, `position_z`, `orientation`, `spawntimesecs`, `wander_distance`, `currentwaypoint`, `MovementType`, `VerifiedBuild`) VALUES
(12205020, 110543, 1220, 0, 0, '0', 0, 0, 0, 1, -692.49, 2581.29, 82.53, 0.064, 120, 0, 0, 0, 0),
(12205021, 110543, 1220, 0, 0, '0', 0, 0, 0, 1, -689.56, 2584.02, 82.53, 6.277, 120, 0, 0, 0, 0),
(12205022, 110543, 1220, 0, 0, '0', 0, 0, 0, 1, -697.72, 2575.27, 82.47, 0.191, 120, 0, 0, 0, 0),
(12205023, 110543, 1220, 0, 0, '0', 0, 0, 0, 1, -695.03, 2578.50, 82.49, 0.127, 120, 0, 0, 0, 0),
(12205024, 110543, 1220, 0, 0, '0', 0, 0, 0, 1, -621.53, 2619.97, 82.47, 4.168, 120, 0, 0, 0, 0),
(12205025, 110543, 1220, 0, 0, '0', 0, 0, 0, 1, -612.13, 2620.17, 82.47, 3.905, 120, 0, 0, 0, 0),
(12205026, 110543, 1220, 0, 0, '0', 0, 0, 0, 1, -614.94, 2620.14, 82.47, 3.972, 120, 0, 0, 0, 0),
(12205027, 110543, 1220, 0, 0, '0', 0, 0, 0, 1, -617.89, 2619.98, 82.47, 4.050, 120, 0, 0, 0, 0),
(12205028, 110545, 1220, 0, 0, '0', 0, 0, 0, 0, -693.32, 2610.34, 77.53, 2.148, 120, 0, 0, 0, 0),
(12205029, 110545, 1220, 0, 0, '0', 0, 0, 0, 0, -655.62, 2638.01, 77.53, 2.279, 120, 0, 0, 0, 0),
(12205030, 110545, 1220, 0, 0, '0', 0, 0, 0, 0, -737.98, 2697.42, 77.21, 2.095, 120, 0, 0, 0, 0),
(12205031, 110545, 1220, 0, 0, '0', 0, 0, 0, 0, -721.70, 2708.16, 77.46, 2.329, 120, 0, 0, 0, 0),
(12205032, 110547, 1220, 0, 0, '0', 0, 0, 0, 1, -691.22, 2629.25, 77.74, 2.333, 120, 0, 0, 0, 0),
(12205033, 110547, 1220, 0, 0, '0', 0, 0, 0, 1, -675.77, 2640.07, 77.79, 2.594, 120, 0, 0, 0, 0),
(12205034, 110554, 1220, 0, 0, '0', 0, 0, 0, 1, -652.98, 2552.08, 82.73, 2.069, 120, 0, 0, 0, 0),
(12205035, 110554, 1220, 0, 0, '0', 0, 0, 0, 1, -684.49, 2589.48, 82.47, 6.187, 120, 0, 0, 0, 0),
(12205036, 110554, 1220, 0, 0, '0', 0, 0, 0, 1, -634.02, 2620.41, 82.47, 4.445, 120, 0, 0, 0, 0),
(12205037, 110554, 1220, 0, 0, '0', 0, 0, 0, 1, -605.20, 2586.02, 82.57, 2.069, 120, 0, 0, 0, 0);

DELETE FROM `gameobject` WHERE `guid` BETWEEN 12205020 AND 12205042;
INSERT INTO `gameobject` (`guid`, `id`, `map`, `zoneId`, `areaId`, `spawnDifficulties`, `phaseUseFlags`, `PhaseId`, `PhaseGroup`, `terrainSwapMap`, `position_x`, `position_y`, `position_z`, `orientation`, `rotation0`, `rotation1`, `rotation2`, `rotation3`, `spawntimesecs`, `animprogress`, `state`, `ScriptName`, `StringId`, `VerifiedBuild`) VALUES
(12205020, 252045, 1220, 0, 0, '0', 0, 0, 0, -1, -622.67, 2578.36, 82.39, 2.2361, 0, 0, 0.899240, 0.437455, 120, 255, 1, '', NULL, 0),
(12205021, 252047, 1220, 0, 0, '0', 0, 0, 0, -1, -731.99, 2564.75, 77.45, 0.0000, 0, 0, 0.000000, 1.000000, 120, 255, 1, '', NULL, 0),
(12205022, 252047, 1220, 0, 0, '0', 0, 0, 0, -1, -667.56, 2701.74, 77.65, 0.0000, 0, 0, 0.000000, 1.000000, 120, 255, 1, '', NULL, 0),
(12205023, 252047, 1220, 0, 0, '0', 0, 0, 0, -1, -611.77, 2648.15, 77.50, 0.0000, 0, 0, 0.000000, 1.000000, 120, 255, 1, '', NULL, 0),
(12205024, 252047, 1220, 0, 0, '0', 0, 0, 0, -1, -776.80, 2621.75, 77.45, 0.0000, 0, 0, 0.000000, 1.000000, 120, 255, 1, '', NULL, 0),
(12205025, 252047, 1220, 0, 0, '0', 0, 0, 0, -1, -703.98, 2709.17, 77.45, 0.0000, 0, 0, 0.000000, 1.000000, 120, 255, 1, '', NULL, 0),
(12205026, 252047, 1220, 0, 0, '0', 0, 0, 0, -1, -774.08, 2662.38, 77.45, 0.0000, 0, 0, 0.000000, 1.000000, 120, 255, 1, '', NULL, 0),
(12205027, 252048, 1220, 0, 0, '0', 0, 0, 0, -1, -647.03, 2584.97, 82.39, 2.4056, 0, 0, 0.933054, 0.359737, 120, 255, 1, '', NULL, 0),
(12205028, 252049, 1220, 0, 0, '0', 0, 0, 0, -1, -700.81, 2535.44, 82.42, 6.0005, 0, 0, 0.140873, -0.990028, 120, 255, 1, '', NULL, 0),
(12205029, 252049, 1220, 0, 0, '0', 0, 0, 0, -1, -584.41, 2614.50, 82.46, 1.7021, 0, 0, 0.751976, 0.659190, 120, 255, 1, '', NULL, 0),
(12205030, 252049, 1220, 0, 0, '0', 0, 0, 0, -1, -628.89, 2620.87, 82.39, 2.1969, 0, 0, 0.890512, 0.454959, 120, 255, 1, '', NULL, 0),
(12205031, 252049, 1220, 0, 0, '0', 0, 0, 0, -1, -701.83, 2574.03, 82.39, 5.4417, 0, 0, 0.408434, -0.912788, 120, 255, 1, '', NULL, 0),
(12205032, 252049, 1220, 0, 0, '0', 0, 0, 0, -1, -598.23, 2584.73, 82.74, 3.5810, 0, 0, 0.975957, -0.217965, 120, 255, 1, '', NULL, 0),
(12205033, 252049, 1220, 0, 0, '0', 0, 0, 0, -1, -648.25, 2547.05, 84.20, 0.2160, 0, 0, 0.107769, 0.994176, 120, 255, 1, '', NULL, 0),
(12205034, 252050, 1220, 0, 0, '0', 0, 0, 0, -1, -697.40, 2628.13, 77.45, 0.0000, 0, 0, 0.000000, 1.000000, 120, 255, 1, '', NULL, 0),
(12205035, 252050, 1220, 0, 0, '0', 0, 0, 0, -1, -609.90, 2604.11, 82.39, 0.0000, 0, 0, 0.000000, 1.000000, 120, 255, 1, '', NULL, 0),
(12205036, 252050, 1220, 0, 0, '0', 0, 0, 0, -1, -676.08, 2647.27, 77.45, 0.0000, 0, 0, 0.000000, 1.000000, 120, 255, 1, '', NULL, 0),
(12205037, 252050, 1220, 0, 0, '0', 0, 0, 0, -1, -681.22, 2556.72, 82.39, 0.0000, 0, 0, 0.000000, 1.000000, 120, 255, 1, '', NULL, 0),
(12205038, 252050, 1220, 0, 0, '0', 0, 0, 0, -1, -726.53, 2663.25, 77.45, 0.0000, 0, 0, 0.000000, 1.000000, 120, 255, 1, '', NULL, 0),
(12205039, 252050, 1220, 0, 0, '0', 0, 0, 0, -1, -748.58, 2690.05, 77.45, 0.0000, 0, 0, 0.000000, 1.000000, 120, 255, 1, '', NULL, 0),
(12205040, 252050, 1220, 0, 0, '0', 0, 0, 0, -1, -714.37, 2706.10, 76.52, 0.0000, 0, 0, 0.000000, 1.000000, 120, 255, 1, '', NULL, 0),
(12205041, 252050, 1220, 0, 0, '0', 0, 0, 0, -1, -769.68, 2670.68, 77.45, 0.0000, 0, 0, 0.000000, 1.000000, 120, 255, 1, '', NULL, 0),
(12205042, 252050, 1220, 0, 0, '0', 0, 0, 0, -1, -704.31, 2679.75, 77.45, 0.0000, 0, 0, 0.000000, 1.000000, 120, 255, 1, '', NULL, 0);

DELETE FROM `conditions` WHERE `SourceTypeOrReferenceId`=32 AND ((`SourceGroup`=3 AND `SourceEntry` IN (110543, 110545, 110547, 110554)) OR (`SourceGroup`=5 AND `SourceEntry` IN (252045, 252047, 252048, 252049, 252050)));
INSERT INTO `conditions` (`SourceTypeOrReferenceId`, `SourceGroup`, `SourceEntry`, `SourceId`, `ElseGroup`, `ConditionTypeOrReference`, `ConditionTarget`, `ConditionValue1`, `ConditionValue2`, `ConditionValue3`, `NegativeCondition`, `ErrorType`, `ErrorTextId`, `ScriptName`, `Comment`) VALUES
(32, 3, 110543, 0, 0, 47, 0, 43254, 8, 0, 0, 0, 0, '', 'Aspiring Shadow Council Warlock (the ritual): Ritual Ruination incomplete'),
(32, 3, 110545, 0, 0, 47, 0, 43254, 8, 0, 0, 0, 0, '', 'Blackfire Shivarra (the ritual): Ritual Ruination incomplete'),
(32, 3, 110547, 0, 0, 47, 0, 43254, 8, 0, 0, 0, 0, '', 'Blackfire Fel Lord (the ritual): Ritual Ruination incomplete'),
(32, 3, 110554, 0, 0, 47, 0, 43254, 8, 0, 0, 0, 0, '', 'Blackfire Assault Mage (the ritual): Ritual Ruination incomplete'),
(32, 5, 252045, 0, 0, 47, 0, 43254, 8, 0, 0, 0, 0, '', 'Communicator (the ritual): Ritual Ruination incomplete'),
(32, 5, 252047, 0, 0, 47, 0, 43254, 8, 0, 0, 0, 0, '', 'Legion Fel Spreader (the ritual): Ritual Ruination incomplete'),
(32, 5, 252048, 0, 0, 47, 0, 43254, 8, 0, 0, 0, 0, '', 'Legion Ground Rune (the ritual): Ritual Ruination incomplete'),
(32, 5, 252049, 0, 0, 47, 0, 43254, 8, 0, 0, 0, 0, '', 'Soul Harvester (the ritual): Ritual Ruination incomplete'),
(32, 5, 252050, 0, 0, 47, 0, 43254, 8, 0, 0, 0, 0, '', 'Legion Brazier (the ritual): Ritual Ruination incomplete');

-- The altar stands straight before Gul'dan on the way up, he at the middle of the rune and Allaris at his side (39:36); they
-- were up to 14 yd off that line
UPDATE `creature` SET `position_x`=-646.46, `position_y`=2583.77, `position_z`=82.47, `orientation`=2.197 WHERE `guid`=12205004;
UPDATE `creature` SET `position_x`=-652.53, `position_y`=2585.48, `position_z`=82.47, `orientation`=5.846 WHERE `guid`=12205005;
UPDATE `creature` SET `position_x`=-656.74, `position_y`=2600.38, `orientation`=3.672 WHERE `guid`=12205006;
UPDATE `gameobject` SET `position_x`=-656.96, `position_y`=2600.43, `position_z`=82.25, `orientation`=5.2966, `rotation2`=0.473542, `rotation3`=-0.880771 WHERE `guid`=12205003;
