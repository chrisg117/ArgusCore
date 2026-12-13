-- The Heart of the Dreadscar (998): after the heart is placed, Mephistroth's image speaks behind it, the Dreadscar come up
-- the hill and Calydus speaks for them

-- Mephistroth's three lines (talking head, no actor object: Dreadlord camera)
DELETE FROM `conversation_template` WHERE `Id` IN (1024, 1025, 1026);
INSERT INTO `conversation_template` (`Id`, `FirstLineId`, `LastLineEndTime`, `Flags`, `ScriptName`, `VerifiedBuild`) VALUES
(1024, 2510, 4500, 0, '', 0),
(1025, 2511, 3500, 0, '', 0),
(1026, 2512, 5500, 0, '', 0);
DELETE FROM `conversation_actors` WHERE `ConversationId` IN (1024, 1025, 1026);
INSERT INTO `conversation_actors` (`ConversationId`, `ConversationActorId`, `ConversationActorGuid`, `Idx`, `CreatureId`, `CreatureDisplayInfoId`, `NoActorObject`, `ActivePlayerObject`, `VerifiedBuild`) VALUES
(1024, 50827, 0, 0, 101477, 63653, 1, 0, 0),
(1025, 50827, 0, 0, 101477, 63653, 1, 0, 0),
(1026, 50827, 0, 0, 101477, 63653, 1, 0, 0);
DELETE FROM `conversation_line_template` WHERE `Id` IN (2510, 2511, 2512);
INSERT INTO `conversation_line_template` (`Id`, `StartTime`, `UiCameraID`, `ActorIdx`, `Flags`, `VerifiedBuild`) VALUES
(2510, 0, 146, 0, 0, 0), -- So, mortal, you have slain one of my generals...
(2511, 0, 146, 0, 0, 0), -- We will meet again...
(2512, 0, 146, 0, 0, 0); -- Savor your victory while you can, warlock. This war is far from over!

-- Calydus speaks for the Dreadscar
DELETE FROM `creature_text` WHERE `CreatureID`=101050 AND `GroupID`=12;
INSERT INTO `creature_text` (`CreatureID`, `GroupID`, `ID`, `Text`, `Type`, `Language`, `Probability`, `Emote`, `Duration`, `Sound`, `SoundPlayType`, `BroadcastTextId`, `TextRange`, `comment`) VALUES
(101050, 12, 0, 'Friend, the Dreadscar have come to serve at your command!', 12, 0, 100, 0, 0, 0, 0, 103868, 0, 'Calydus (998): the Dreadscar come to serve');
