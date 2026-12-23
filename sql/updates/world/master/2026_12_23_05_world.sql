-- Rogue, The Dreadblades (40849): the scene of the Crimson Veil setting sail (1190) has its own ship, so the moored one is hidden while
-- the scene's aura (202180, effect 1) lasts. The scene's script sends "Fade" when its ship starts to move, and plays the captain's
-- voice (sound 63699) itself, so the line no longer plays it a second time
UPDATE `scene_template` SET `ScriptName`='scene_rogue_set_sail' WHERE `SceneId`=1190;
DELETE FROM `conditions` WHERE `SourceTypeOrReferenceId`=32 AND `SourceGroup`=5 AND `SourceEntry`=246405 AND `ConditionTypeOrReference`=1;
INSERT INTO `conditions` (`SourceTypeOrReferenceId`, `SourceGroup`, `SourceEntry`, `SourceId`, `ElseGroup`, `ConditionTypeOrReference`, `ConditionTarget`, `ConditionValue1`, `ConditionValue2`, `ConditionValue3`, `NegativeCondition`, `Comment`) VALUES
(32, 5, 246405, 0, 0, 1, 0, 202180, 1, 0, 1, 'The Crimson Veil in Booty Bay: the scene of it setting sail does not play');
UPDATE `creature_text` SET `Sound`=0 WHERE `CreatureID`=102120 AND `GroupID`=1 AND `ID`=0;
