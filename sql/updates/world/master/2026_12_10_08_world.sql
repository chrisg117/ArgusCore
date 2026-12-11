-- Portal to Tol Barad at Caer Darrow: open from Finding the Scepter on, as in the retail recording (the user, 2026-12-10),
-- not only once An Eye for a Scepter is taken. Its teleport 218595 works only with An Eye for a Scepter in the log, so an
-- early click during Finding the Scepter does not send the player into scenario 1155.
DELETE FROM `conditions` WHERE `SourceTypeOrReferenceId`=32 AND `SourceGroup`=5 AND `SourceEntry`=1220012;
DELETE FROM `conditions` WHERE `SourceTypeOrReferenceId`=17 AND `SourceEntry`=218595;
INSERT INTO `conditions` (`SourceTypeOrReferenceId`, `SourceGroup`, `SourceEntry`, `SourceId`, `ElseGroup`, `ConditionTypeOrReference`, `ConditionTarget`, `ConditionValue1`, `ConditionValue2`, `ConditionValue3`, `NegativeCondition`, `ErrorType`, `ErrorTextId`, `ScriptName`, `Comment`) VALUES
(32, 5, 1220012, 0, 0, 47, 0, 43100, 10, 0, 0, 0, 0, '', 'Portal to Tol Barad: Finding the Scepter incomplete or complete'),
(32, 5, 1220012, 0, 1, 47, 0, 43153, 8, 0, 0, 0, 0, '', 'Portal to Tol Barad: or An Eye for a Scepter incomplete'),
(17, 0, 218595, 0, 0, 47, 0, 43153, 8, 0, 0, 0, 0, '', 'Teleport: Tol Barad: only with An Eye for a Scepter incomplete');
