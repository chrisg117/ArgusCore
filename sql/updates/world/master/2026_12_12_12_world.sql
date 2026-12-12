-- Ritual Ruination: the Scepter stands upright over the altar. Its model lies along its side and has a single pose, so no
-- pose can raise it: an object of the same model (display 37022), pitched 90 degrees, takes the place of the creature 110561
DELETE FROM `creature` WHERE `guid`=12205006;
DELETE FROM `creature_template_addon` WHERE `entry`=110561;
DELETE FROM `gameobject_template` WHERE `entry`=1220019;
INSERT INTO `gameobject_template` (`entry`, `type`, `displayId`, `name`, `IconName`, `size`, `Data3`, `Data13`, `ScriptName`, `VerifiedBuild`) VALUES
(1220019, 10, 37022, 'Scepter of Sargeras', 'questinteract', 1, 3000, 1, 'go_ritual_ruination_scepter', 0);
DELETE FROM `gameobject_template_addon` WHERE `entry`=1220019;
INSERT INTO `gameobject_template_addon` (`entry`, `faction`, `flags`) VALUES
(1220019, 0, 32);
DELETE FROM `gameobject` WHERE `guid`=12205043;
INSERT INTO `gameobject` (`guid`, `id`, `map`, `zoneId`, `areaId`, `spawnDifficulties`, `PhaseId`, `PhaseGroup`, `position_x`, `position_y`, `position_z`, `orientation`, `rotation0`, `rotation1`, `rotation2`, `rotation3`, `spawntimesecs`, `animprogress`, `state`, `VerifiedBuild`) VALUES
(12205043, 1220019, 1220, 0, 0, '0', 0, 0, -656.74, 2600.38, 84.79, 3.672, 0.6823857, 0.1853368, 0.6823857, -0.1853368, 120, 255, 1, 0);
DELETE FROM `conditions` WHERE `SourceTypeOrReferenceId`=32 AND `SourceGroup`=5 AND `SourceEntry`=1220019;
INSERT INTO `conditions` (`SourceTypeOrReferenceId`, `SourceGroup`, `SourceEntry`, `SourceId`, `ElseGroup`, `ConditionTypeOrReference`, `ConditionTarget`, `ConditionValue1`, `ConditionValue2`, `ConditionValue3`, `NegativeCondition`, `ErrorType`, `ErrorTextId`, `ScriptName`, `Comment`) VALUES
(32, 5, 1220019, 0, 0, 47, 0, 43254, 8, 0, 0, 0, 0, '', 'Scepter of Sargeras (upright): Ritual Ruination incomplete'),
(32, 5, 1220019, 0, 0, 48, 0, 285268, 0, 0, 0, 0, 0, '', 'Scepter of Sargeras (upright): not yet taken');
