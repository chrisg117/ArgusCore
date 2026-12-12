-- Ritual Ruination, taking the Scepter (110561) as the recording uG0AT8FnkDM has it (42:10-42:47)
-- The loot scene of 219839: the client's package 1681, "7.0 Artifacts - Scepter of Sargeras - Loot Scene"
DELETE FROM `scene_template` WHERE `SceneId`=1365;
INSERT INTO `scene_template` (`SceneId`, `Flags`, `ScriptPackageID`, `ScriptName`) VALUES
(1365, 21, 1681, '');
-- It floats upright over the altar (anim tier Fly, CREATURE_STATIC_FLAG_FLOATING) instead of lying on it
DELETE FROM `creature_template_addon` WHERE `entry`=110561;
INSERT INTO `creature_template_addon` (`entry`, `AnimTier`, `SheathState`) VALUES
(110561, 3, 1);
UPDATE `creature_template_difficulty` SET `StaticFlags1`=`StaticFlags1`|0x20000000, `TypeFlags`=`TypeFlags`|0x00100000 WHERE `Entry`=110561 AND `DifficultyID`=0;
-- The quest hand instead of the gear cursor
UPDATE `creature_template` SET `IconName`='questinteract' WHERE `entry`=110561;
