-- The Violet Hold in The Dreadlord's Prize (41036): when the Mark of the Guardian is lifted from the mage, the beam of
-- Mark Dispel (203461) ends on the bunny on the platform where Alodi appears, not on the Forge of the Guardian below.
-- From a retail sniff (12.1.7.71586): the channel's object is the 35845 at 1303.7 -260.1 44.3.
DELETE FROM `conditions` WHERE `SourceTypeOrReferenceId`=13 AND `SourceEntry`=203461;
INSERT INTO `conditions` (`SourceTypeOrReferenceId`, `SourceGroup`, `SourceEntry`, `SourceId`, `ElseGroup`, `ConditionTypeOrReference`, `ConditionTarget`, `ConditionValue1`, `ConditionValue2`, `ConditionValue3`, `NegativeCondition`, `ErrorType`, `ErrorTextId`, `ScriptName`, `Comment`) VALUES
(13, 1, 203461, 0, 0, 31, 0, 3, 35845, 14940009, 0, 0, 0, '', 'Mark Dispel: the beam ends on the bunny where Alodi appears');
