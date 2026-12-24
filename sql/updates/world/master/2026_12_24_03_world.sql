-- Nobody offered The Fallen Lion: Genn does, as soon as The Battle for Broken Shore (either version) is handed in to him.
DELETE FROM `creature_queststarter` WHERE `id` = 100395 AND `quest` = 40517;
INSERT INTO `creature_queststarter` (`id`, `quest`, `VerifiedBuild`) VALUES
(100395, 40517, 0);

DELETE FROM `conditions` WHERE `SourceTypeOrReferenceId` = 19 AND `SourceEntry` = 40517;
INSERT INTO `conditions` (`SourceTypeOrReferenceId`, `SourceGroup`, `SourceEntry`, `SourceId`, `ElseGroup`, `ConditionTypeOrReference`, `ConditionTarget`, `ConditionValue1`, `ConditionValue2`, `ConditionValue3`, `ConditionStringValue1`, `NegativeCondition`, `ErrorType`, `ErrorTextId`, `ScriptName`, `Comment`) VALUES
(19, 0, 40517, 0, 0, 47, 0, 42740, 64, 0, '', 0, 0, 0, '', 'The Fallen Lion: after The Battle for Broken Shore'),
(19, 0, 40517, 0, 1, 47, 0, 43806, 64, 0, '', 0, 0, 0, '', 'The Fallen Lion: or after its other version');
