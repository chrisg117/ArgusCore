-- Ritual Ruination: the Scepter (110561) leaves the altar once it is taken
DELETE FROM `conditions` WHERE `SourceTypeOrReferenceId`=32 AND `SourceGroup`=3 AND `SourceEntry`=110561;
INSERT INTO `conditions` (`SourceTypeOrReferenceId`, `SourceGroup`, `SourceEntry`, `SourceId`, `ElseGroup`, `ConditionTypeOrReference`, `ConditionTarget`, `ConditionValue1`, `ConditionValue2`, `ConditionValue3`, `NegativeCondition`, `ErrorType`, `ErrorTextId`, `ScriptName`, `Comment`) VALUES
(32, 3, 110561, 0, 0, 47, 0, 43254, 8, 0, 0, 0, 0, '', 'Scepter of Sargeras (the altar): Ritual Ruination incomplete'),
(32, 3, 110561, 0, 0, 48, 0, 285268, 0, 0, 0, 0, 0, '', 'Scepter of Sargeras (the altar): not yet taken');
