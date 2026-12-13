-- The Heart of the Dreadscar (998), Jagganoth's arena: the Fel Tomes are gone and the archive's west wall is down (the way
-- Calydus leads to the Seat of the Overlord); the heart is cut from the body with Extracting Heart (200095); Calydus's
-- lines once Jagganoth is dead
DELETE FROM `conditions` WHERE `SourceTypeOrReferenceId`=32 AND `SourceGroup`=5 AND `SourceEntry` IN (1522003, 1522005);
INSERT INTO `conditions` (`SourceTypeOrReferenceId`, `SourceGroup`, `SourceEntry`, `SourceId`, `ElseGroup`, `ConditionTypeOrReference`, `ConditionTarget`, `ConditionValue1`, `ConditionValue2`, `ConditionValue3`, `NegativeCondition`, `Comment`) VALUES
(32, 5, 1522003, 0, 0, 47, 0, 40731, 8, 0, 1, '962 Fel Tomes: not in 998'),
(32, 5, 1522005, 0, 0, 47, 0, 40731, 8, 0, 1, '962 archive west Fel Wall: not in 998');

DELETE FROM `npc_spellclick_spells` WHERE `npc_entry`=101892;
INSERT INTO `npc_spellclick_spells` (`npc_entry`, `spell_id`, `cast_flags`, `user_type`) VALUES
(101892, 200095, 1, 0);
DELETE FROM `conditions` WHERE `SourceTypeOrReferenceId`=18 AND `SourceGroup`=101892 AND `SourceEntry`=200095;
INSERT INTO `conditions` (`SourceTypeOrReferenceId`, `SourceGroup`, `SourceEntry`, `SourceId`, `ElseGroup`, `ConditionTypeOrReference`, `ConditionTarget`, `ConditionValue1`, `ConditionValue2`, `ConditionValue3`, `NegativeCondition`, `Comment`) VALUES
(18, 101892, 200095, 0, 0, 47, 0, 40731, 8, 0, 0, 'Extracting Heart: The Heart of the Dreadscar incomplete'),
(18, 101892, 200095, 0, 0, 2, 0, 132880, 1, 0, 1, 'Extracting Heart: the heart not yet taken');

DELETE FROM `creature_text` WHERE `CreatureID`=101050 AND `GroupID` IN (10, 11);
INSERT INTO `creature_text` (`CreatureID`, `GroupID`, `ID`, `Text`, `Type`, `Language`, `Probability`, `Emote`, `Duration`, `Sound`, `SoundPlayType`, `BroadcastTextId`, `TextRange`, `comment`) VALUES
(101050, 10, 0, 'Jagganoth is slain! Now take his heart. You will be lord of the Dreadscar!', 12, 0, 100, 0, 0, 0, 0, 103857, 0, 'Calydus - by Jagganoth''s body (998)'),
(101050, 11, 0, 'Bring the heart to the altar! This way!', 12, 0, 100, 0, 0, 0, 0, 103882, 0, 'Calydus - leads to the Seat of the Overlord (998)');
