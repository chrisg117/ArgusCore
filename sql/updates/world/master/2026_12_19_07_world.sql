-- Never Hunt Alone (42185): taking up Titanstrike (212010) plays scene 1270, which had no row, so nothing was shown.
-- Source: the client's SceneScriptPackage.db2, 1622 "7.0 Artifacts - Hunter - Beast - Acquisition - Temple - Stage 5 - Artifact
-- Looted - GJC". Estimated: the flags, those of the paladin's loot scene (964).
DELETE FROM `scene_template` WHERE `SceneId`=1270;
INSERT INTO `scene_template` (`SceneId`, `Flags`, `ScriptPackageID`, `ScriptName`) VALUES
(1270, 16, 1622, '');
