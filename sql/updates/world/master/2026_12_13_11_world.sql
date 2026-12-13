-- The Heart of the Dreadscar (998): Mephistroth's image speaks his three lines itself (the video shows no talking head)
DELETE FROM `conversation_line_template` WHERE `Id` IN (2510, 2511, 2512);
DELETE FROM `conversation_actors` WHERE `ConversationId` IN (1024, 1025, 1026);
DELETE FROM `conversation_template` WHERE `Id` IN (1024, 1025, 1026);
DELETE FROM `creature_text` WHERE `CreatureID`=101477 AND `GroupID` IN (0, 1, 2);
INSERT INTO `creature_text` (`CreatureID`, `GroupID`, `ID`, `Text`, `Type`, `Language`, `Probability`, `Emote`, `Duration`, `Sound`, `SoundPlayType`, `BroadcastTextId`, `TextRange`, `comment`) VALUES
(101477, 0, 0, 'So, mortal, you have slain one of my generals...', 12, 0, 100, 0, 0, 0, 0, 103858, 3, 'Mephistroth (998): after the heart is placed'),
(101477, 1, 0, 'Savor your victory while you can, warlock. This war is far from over!', 12, 0, 100, 0, 0, 0, 0, 103859, 3, 'Mephistroth (998)'),
(101477, 2, 0, 'We will meet again...', 12, 0, 100, 0, 0, 0, 0, 103860, 3, 'Mephistroth (998)');
