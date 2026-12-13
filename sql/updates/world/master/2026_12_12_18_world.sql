-- Ritual Ruination: the 7.2 Broken Shore is back with the escape to Dalaran, the last objective, not only at the turn-in
DELETE FROM `conditions` WHERE `SourceTypeOrReferenceId`=25 AND `SourceEntry`=1671 AND `ConditionTypeOrReference`=48;
INSERT INTO `conditions` (`SourceTypeOrReferenceId`, `SourceGroup`, `SourceEntry`, `SourceId`, `ElseGroup`, `ConditionTypeOrReference`, `ConditionTarget`, `ConditionValue1`, `ConditionValue2`, `ConditionValue3`, `NegativeCondition`, `ErrorType`, `ErrorTextId`, `ScriptName`, `Comment`) VALUES
(25, 0, 1671, 0, 0, 48, 0, 285270, 0, 0, 0, 0, 0, '', 'Broken Shore before 7.2: not yet escaped');
