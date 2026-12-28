-- The boarding ramp between the Stormwind docks and the ship to the Broken Shore.
-- The 7.3.5 client draws the ramp itself (GameObjects.db2 259040 "Ramp", display 9288, at -8319.99 1388.97 5.73), but only in phase 6821.
-- A retail sniff (12.1.7.71586) has 6821 in the harbor (area 4411) together with 6666, so it gets the same conditions.
-- Phase 13306 "Ramp" is from a later expansion and is not in the 7.3.5 client.
DELETE FROM `phase_name` WHERE `ID`=6821;
INSERT INTO `phase_name` (`ID`, `Name`) VALUES
(6821, 'Pre-Broken Shore Stormwind Harbor - Boarding Ramp');

DELETE FROM `phase_area` WHERE `AreaId`=4411 AND `PhaseId` IN (6821, 13306);
INSERT INTO `phase_area` (`AreaId`, `PhaseId`, `Comment`) VALUES
(4411, 6821, 'Pre-Broken Shore Stormwind Harbor - Boarding Ramp');

DELETE FROM `conditions` WHERE `SourceTypeOrReferenceId`=26 AND `SourceGroup` IN (6821, 13306) AND `SourceEntry`=4411;
INSERT INTO `conditions` (`SourceTypeOrReferenceId`, `SourceGroup`, `SourceEntry`, `SourceId`, `ElseGroup`, `ConditionTypeOrReference`, `ConditionTarget`, `ConditionValue1`, `ConditionValue2`, `ConditionValue3`, `NegativeCondition`, `Comment`) VALUES
(26, 6821, 4411, 0, 0, 47, 0, 40519, 74, 0, 0, 'Apply Phase 6821 if Quest 40519 is taken | completed | rewarded'),
(26, 6821, 4411, 0, 0, 47, 0, 44663, 64, 0, 1, 'Apply Phase 6821 if Quest 44663 is not rewarded');
