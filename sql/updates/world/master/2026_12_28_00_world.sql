-- To Be Prepared (42782): conversation 2553 started at Knight Dameron's line, which is the second one in the client data, so the
-- server logged an error at every start. It now begins with the Horde's words for its own ship, the line before his. An Alliance
-- player only hears Dameron, as in a retail sniff (12.1.7.71586).
UPDATE `conversation_template` SET `FirstLineId` = 5387 WHERE `Id` = 2553;

DELETE FROM `conversation_line_template` WHERE `Id` = 5387;
INSERT INTO `conversation_line_template` (`Id`, `StartTime`, `UiCameraID`, `ActorIdx`, `Flags`, `VerifiedBuild`) VALUES
(5387, 0, 0, 0, 0, 0);

DELETE FROM `conditions` WHERE `SourceTypeOrReferenceId` = 29 AND `SourceEntry` = 5387;
INSERT INTO `conditions` (`SourceTypeOrReferenceId`, `SourceGroup`, `SourceEntry`, `SourceId`, `ElseGroup`, `ConditionTypeOrReference`, `ConditionTarget`, `ConditionValue1`, `ConditionValue2`, `ConditionValue3`, `ConditionStringValue1`, `NegativeCondition`, `ErrorType`, `ErrorTextId`, `ScriptName`, `Comment`) VALUES
(29, 0, 5387, 0, 0, 6, 0, 67, 0, 0, '', 0, 0, 0, '', 'Conversation 2553: the Horde''s line for Horde players only');
