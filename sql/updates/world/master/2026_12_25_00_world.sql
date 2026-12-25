-- The Dreadblades (scenario 1012, map 1545).
-- The two spells named Chained draw a chain from a hook in the temple's floor to a wrist of Lord Brinebeard (102239)
DELETE FROM `conditions` WHERE `SourceTypeOrReferenceId`=13 AND `SourceEntry` IN (201792, 201793);
INSERT INTO `conditions` (`SourceTypeOrReferenceId`, `SourceGroup`, `SourceEntry`, `SourceId`, `ElseGroup`, `ConditionTypeOrReference`, `ConditionTarget`, `ConditionValue1`, `ConditionValue2`, `ConditionValue3`, `NegativeCondition`, `Comment`) VALUES
(13, 1, 201792, 0, 0, 31, 0, 3, 102239, 0, 0, 'Chained holds the right wrist of Lord Brinebeard'),
(13, 1, 201793, 0, 0, 31, 0, 3, 102239, 0, 0, 'Chained holds the left wrist of Lord Brinebeard');

-- The land mines on the beach are stealthed traps: see-through in a video of the time, and today's retail does not even send them to a
-- low-level rogue who walks into one (capture of 2026-12-24)
UPDATE `gameobject_template` SET `Data9`=1 WHERE `entry`=246459;
