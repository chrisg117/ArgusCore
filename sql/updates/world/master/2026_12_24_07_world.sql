-- To Be Prepared (42782): the soldiers on the way to Knight Dameron's ship have a word for the player. The script
-- sets the speakers. Source: a retail sniff (12.1.7.71586), checked against
-- the 7.3.5 client data.
DELETE FROM `conversation_template` WHERE `Id` IN (2482, 2552, 2553, 2554);
INSERT INTO `conversation_template` (`Id`, `FirstLineId`, `LastLineEndTime`, `Flags`, `ScriptName`, `VerifiedBuild`) VALUES
(2482, 5267, 8550, 0, '', 0),
(2552, 5386, 5850, 0, '', 0),
(2553, 8383, 2050, 0, '', 0),
(2554, 5388, 5950, 0, '', 0);
DELETE FROM `conversation_line_template` WHERE `Id` IN (5267, 5386, 5388, 8383);
INSERT INTO `conversation_line_template` (`Id`, `StartTime`, `UiCameraID`, `ActorIdx`, `Flags`, `VerifiedBuild`) VALUES
(5267, 0, 0, 0, 0, 0), -- Recruiter Burns: Your ship is waiting at the end of this dock, $n. Be careful out there.
(5386, 0, 0, 0, 0, 0), -- Harbor Guard: For the Alliance!
(5388, 0, 0, 0, 0, 0), -- Commander Sharp: Give them hell, $n.
(8383, 0, 0, 0, 0, 0); -- Knight Dameron: This is your ship, $n. Light be with you.

UPDATE `creature` SET `ScriptName` = 'npc_stormwind_harbor_send_off' WHERE `guid` IN (651241, 651255, 651257, 651273);
