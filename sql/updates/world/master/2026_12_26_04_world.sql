-- The landing at the Broken Shore (map 1460): what is not there while its cutscene plays.
-- The wreck that players land on, its fires and its crew are in a phase that a player gets on landing (217781), in place
-- of the phase of the ships at sea. Source: a retail sniff (12.1.7.71586), which has 6967 replaced by 6902 at that moment
-- and the wreck appear with it. The client of 7.3.5 has both phases. The cutscene shows the beach without the wreck.
UPDATE `gameobject` SET `PhaseId`=6902 WHERE `guid` BETWEEN 14600160 AND 14600165 AND `id` IN (251604, 251426) AND `map`=1460;
UPDATE `creature` SET `PhaseId`=6902 WHERE `guid` IN (14600161, 14600162, 14600164, 14600165, 14600166, 14600167, 14600173) AND `id` IN (101084, 101086, 108921) AND `map`=1460;

DELETE FROM `phase_name` WHERE `ID`=6902;
INSERT INTO `phase_name` (`ID`, `Name`) VALUES
(6902, 'Broken Shore Scenario - Landed');

DELETE FROM `phase_area` WHERE `AreaId`=7534 AND `PhaseId`=6902;
INSERT INTO `phase_area` (`AreaId`, `PhaseId`, `Comment`) VALUES
(7534, 6902, 'Broken Shore Scenario - Landed');

-- The camera of the cutscene flies through the place where the ship comes to rest, and a video from 2016 has no ship there
DELETE FROM `conditions` WHERE `SourceTypeOrReferenceId`=26 AND `SourceGroup` IN (6902, 6967) AND `SourceEntry`=7534;
INSERT INTO `conditions` (`SourceTypeOrReferenceId`, `SourceGroup`, `SourceEntry`, `SourceId`, `ElseGroup`, `ConditionTypeOrReference`, `ConditionTarget`, `ConditionValue1`, `ConditionValue2`, `ConditionValue3`, `NegativeCondition`, `ErrorType`, `ErrorTextId`, `ScriptName`, `Comment`) VALUES
(26, 6902, 7534, 0, 0, 1, 0, 217781, 0, 0, 0, 0, 0, '', 'Apply Phase 6902 if the player has aura 217781 (Phase Update)'),
(26, 6967, 7534, 0, 0, 1, 0, 217781, 0, 0, 1, 0, 0, '', 'Apply Phase 6967 if the player does not have aura 217781 (Phase Update)'),
(26, 6967, 7534, 0, 0, 55, 0, 1531, 0, 0, 1, 0, 0, '', 'Apply Phase 6967 if the player is not in the cutscene of the landing (package 1531)');
