-- Ritual Ruination (43254) takes place on the Broken Shore as it was before 7.2: the recording shows dry, level ground where the
-- 7.2 terrain has a pool of fel and a pit. The client keeps that terrain as map 1671 (Broken Shore - Prepatch 7.2), a child
-- map of 1220. It is seen while the quest is incomplete; everyone else keeps the 7.2 shore.
DELETE FROM `terrain_swap_defaults` WHERE `MapId`=1220 AND `TerrainSwapMap`=1671;
INSERT INTO `terrain_swap_defaults` (`MapId`, `TerrainSwapMap`, `Comment`) VALUES
(1220, 1671, 'Broken Shore before 7.2 - Ritual Ruination');

DELETE FROM `conditions` WHERE `SourceTypeOrReferenceId`=25 AND `SourceEntry`=1671;
INSERT INTO `conditions` (`SourceTypeOrReferenceId`, `SourceGroup`, `SourceEntry`, `SourceId`, `ElseGroup`, `ConditionTypeOrReference`, `ConditionTarget`, `ConditionValue1`, `ConditionValue2`, `ConditionValue3`, `NegativeCondition`, `ErrorType`, `ErrorTextId`, `ScriptName`, `Comment`) VALUES
(25, 0, 1671, 0, 0, 47, 0, 43254, 8, 0, 0, 0, 0, '', 'Broken Shore before 7.2: Ritual Ruination incomplete');
