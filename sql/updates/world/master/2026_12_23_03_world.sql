-- Rogue, The Final Shadow (40839): the seat at the council's table

-- The two seats the rogue sits on are not to be seen or targeted; their name stood above the rogue's head. LegionCore 7.3.5
-- (github.com/dufernst/LegionCore-7.3.5, GPL 2.0) has the same flag on the first
UPDATE `creature_template` SET `unit_flags`=33554432 WHERE `entry` IN (105949, 106259);

-- PlayerCondition 39629, the chair's own, is in no client data we have, and an unknown condition counts as met: the chair stayed
-- open to clicks. Our reading of it: The Final Shadow is under way and the rogue does not sit yet
DELETE FROM `conditions` WHERE `SourceTypeOrReferenceId`=34 AND `SourceEntry`=39629;
INSERT INTO `conditions` (`SourceTypeOrReferenceId`, `SourceGroup`, `SourceEntry`, `SourceId`, `ElseGroup`, `ConditionTypeOrReference`, `ConditionTarget`, `ConditionValue1`, `ConditionValue2`, `ConditionValue3`, `NegativeCondition`, `Comment`) VALUES
(34, 0, 39629, 0, 0, 47, 0, 40839, 8, 0, 0, 'Chair of the Uncrowned: The Final Shadow in progress'),
(34, 0, 39629, 0, 0, 1, 0, 210001, 4, 0, 1, 'Chair of the Uncrowned: not seated');
