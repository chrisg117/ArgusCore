-- The Nexus Vault, Azuregos at the ice barrier (2143): his second line was missing. Times from a retail sniff (12.1.7.71586)
DELETE FROM `conversation_line_template` WHERE `Id`=4549;
INSERT INTO `conversation_line_template` (`Id`, `StartTime`, `UiCameraID`, `ActorIdx`, `Flags`, `VerifiedBuild`) VALUES
(4549, 12294, 0, 0, 0, 0);
UPDATE `conversation_template` SET `LastLineEndTime`=20266 WHERE `Id`=2143;
