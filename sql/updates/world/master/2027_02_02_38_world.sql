-- The cutscene of the landing at the Broken Shore.
-- Source: the client's SceneScriptPackage 1531 "Broken Shore Scenario - Alliance - Intro". The client does not tell the
-- scene's own ID, so this one is made up. The flags are those of the scenario's other two cutscenes, 1356 and 1373.
DELETE FROM `scene_template` WHERE `SceneId` = 14800002;
INSERT INTO `scene_template` (`SceneId`, `Flags`, `ScriptPackageID`, `ScriptName`) VALUES
(14800002, 58, 1531, 'scene_broken_shore_alliance_intro');
