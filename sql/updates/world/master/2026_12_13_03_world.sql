-- The Heart of the Dreadscar (998): the archive's south wall, the one Jagganoth faces, is down so the warlock can reach him
-- (the north wall behind him is raised by the instance)
DELETE FROM `conditions` WHERE `SourceTypeOrReferenceId`=32 AND `SourceGroup`=5 AND `SourceEntry`=1522004;
INSERT INTO `conditions` (`SourceTypeOrReferenceId`, `SourceGroup`, `SourceEntry`, `SourceId`, `ElseGroup`, `ConditionTypeOrReference`, `ConditionTarget`, `ConditionValue1`, `ConditionValue2`, `ConditionValue3`, `NegativeCondition`, `Comment`) VALUES
(32, 5, 1522004, 0, 0, 47, 0, 40731, 8, 0, 1, '962 archive south Fel Wall: not in 998');
