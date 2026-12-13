-- The Heart of the Dreadscar (998): Jagganoth (101892) taunts the warlock on the way up from the gateway, and through the
-- fight; yells heard across the map
DELETE FROM `creature_text` WHERE `CreatureID`=101892;
INSERT INTO `creature_text` (`CreatureID`, `GroupID`, `ID`, `Text`, `Type`, `Language`, `Probability`, `Emote`, `Duration`, `Sound`, `SoundPlayType`, `BroadcastTextId`, `TextRange`, `comment`) VALUES
(101892, 0, 0, 'So... the little warlock returns.', 14, 0, 100, 0, 0, 0, 0, 103851, 3, 'Jagganoth - the warlock steps off the gateway'),
(101892, 1, 0, 'You''re too late to save your friends. They have the honor of amusing my lord, Mephistroth.', 14, 0, 100, 0, 0, 0, 0, 103852, 3, 'Jagganoth - between the fires'),
(101892, 2, 0, 'He will be pleased to receive yet another gift, and I will happily deliver you to him.', 14, 0, 100, 0, 0, 0, 0, 103853, 3, 'Jagganoth - past the fires'),
(101892, 3, 0, 'Come, warlock! You will be broken!', 14, 0, 100, 0, 0, 0, 0, 103854, 3, 'Jagganoth - at the archive'),
(101892, 4, 0, 'This power you wield... it''s not possible!', 14, 0, 100, 0, 0, 0, 0, 103855, 3, 'Jagganoth - half health'),
(101892, 5, 0, 'This... cannot be!', 14, 0, 100, 0, 0, 0, 0, 103856, 3, 'Jagganoth - a fifth of his health'),
(101892, 6, 0, 'Mephistroth will... take you...', 14, 0, 100, 0, 0, 0, 0, 103861, 3, 'Jagganoth - death');
