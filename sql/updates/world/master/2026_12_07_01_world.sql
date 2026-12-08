-- Warlock hall: places from the era's walkthrough (WoW-Pro 7.3.5C warlock guide), checked against the client's map bounds

-- The Heart of the Dreadscar (998): Jagganoth waits in the archive's rune circle, facing the way in from the gateway
UPDATE `creature` SET `position_x`=3093.20, `position_y`=956.00, `position_z`=257.74, `orientation`=4.67 WHERE `guid`=15220010 AND `id`=101892;

-- The altar in the Seat of the Overlord, on the upper ring where the heart is placed
UPDATE `gameobject` SET `position_x`=3151.10, `position_y`=1147.10, `position_z`=287.22 WHERE `guid`=15220000 AND `id`=1522001;

-- 962's cell is not part of 998
DELETE FROM `conditions` WHERE `SourceTypeOrReferenceId`=32 AND `SourceGroup`=5 AND `SourceEntry`=242987;
INSERT INTO `conditions` (`SourceTypeOrReferenceId`, `SourceGroup`, `SourceEntry`, `SourceId`, `ElseGroup`, `ConditionTypeOrReference`, `ConditionTarget`, `ConditionValue1`, `ConditionValue2`, `ConditionValue3`, `NegativeCondition`, `ErrorType`, `ErrorTextId`, `ScriptName`, `Comment`) VALUES
(32, 5, 242987, 0, 0, 47, 0, 40731, 8, 0, 1, 0, 0, '', '962 Jailer Cage: not in 998');

-- The hall: the Felblood Altar (Power Overwhelming) where the walkthrough uses it, north of Calydus
UPDATE `gameobject` SET `position_x`=3131.10, `position_y`=1129.70, `position_z`=286.66 WHERE `guid`=11070000 AND `id`=1107001;

-- Ritssyn Flamescowl: by his soul flame until The Path of the Dreadscar is taken, then by the Command Map, where the
-- quest is handed in and where he stays (phases 6100 and 6103, both cosmetic and otherwise unused)
UPDATE `creature` SET `PhaseId`=6100 WHERE `guid`=11070001 AND `id`=101921;
DELETE FROM `creature` WHERE `guid`=11070003;
INSERT INTO `creature` (`guid`, `id`, `map`, `zoneId`, `areaId`, `spawnDifficulties`, `PhaseId`, `PhaseGroup`, `modelid`, `equipment_id`, `position_x`, `position_y`, `position_z`, `orientation`, `spawntimesecs`, `wander_distance`, `currentwaypoint`, `MovementType`, `npcflag`, `unit_flags`, `unit_flags2`, `unit_flags3`, `VerifiedBuild`) VALUES
(11070003, 101921, 1107, 0, 0, '0', 6103, 0, 0, 0, 3039.50, 897.00, 247.45, 4.07, 300, 0, 0, 0, NULL, NULL, NULL, NULL, 0); -- Ritssyn Flamescowl by the Command Map (the 40824 turn-in)

DELETE FROM `phase_area` WHERE `AreaId`=7875 AND `PhaseId` IN (6100, 6103);
INSERT INTO `phase_area` (`AreaId`, `PhaseId`, `Comment`) VALUES
(7875, 6100, 'Dreadscar Rift: see Ritssyn Flamescowl by his soul flame'),
(7875, 6103, 'Dreadscar Rift: see Ritssyn Flamescowl by the Command Map');

DELETE FROM `conditions` WHERE `SourceTypeOrReferenceId`=26 AND `SourceGroup` IN (6100, 6103) AND `SourceEntry`=7875;
INSERT INTO `conditions` (`SourceTypeOrReferenceId`, `SourceGroup`, `SourceEntry`, `SourceId`, `ElseGroup`, `ConditionTypeOrReference`, `ConditionTarget`, `ConditionValue1`, `ConditionValue2`, `ConditionValue3`, `NegativeCondition`, `ErrorType`, `ErrorTextId`, `ScriptName`, `Comment`) VALUES
(26, 6100, 7875, 0, 0, 47, 0, 40824, 74, 0, 1, 0, 0, '', 'Apply Phase 6100 in Dreadscar Rift until Quest 40824 is taken'),
(26, 6103, 7875, 0, 0, 47, 0, 40824, 74, 0, 0, 0, 0, '', 'Apply Phase 6103 in Dreadscar Rift once Quest 40824 is taken');
