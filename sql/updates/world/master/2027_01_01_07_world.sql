-- The Nexus Vault, the way to the Librarium: the seven clouds of unstable ground that lie across it. Whoever walks into one
-- is hurt and thrown up (211750); a mage blinks over them. Places, facings, sizes and looks from a retail sniff (12.1.7.71586)
DELETE FROM `areatrigger_template` WHERE `Id`=11418 AND `IsCustom`=0;
INSERT INTO `areatrigger_template` (`Id`, `IsCustom`, `Flags`, `ActionSetId`, `ActionSetFlags`, `VerifiedBuild`) VALUES
(11418, 0, 0, 0, 0, 0);

DELETE FROM `areatrigger_create_properties` WHERE `Id` IN (1583005, 1583006) AND `IsCustom`=1;
INSERT INTO `areatrigger_create_properties` (`Id`, `IsCustom`, `AreaTriggerId`, `IsAreatriggerCustom`, `Flags`, `MoveCurveId`, `ScaleCurveId`, `MorphCurveId`, `FacingCurveId`, `AnimId`, `AnimKitId`, `DecalPropertiesId`, `SpellForVisuals`, `TimeToTargetScale`, `Speed`, `Shape`, `ShapeData0`, `ShapeData1`, `ShapeData2`, `ShapeData3`, `ShapeData4`, `ShapeData5`, `ScriptName`, `VerifiedBuild`) VALUES
(1583005, 1, 11418, 0, 0, 0, 0, 0, 0, -1, 0, 0, 230784, 0, 1, 1, 10, 2.5, 0.5, 10, 2.5, 0.5, 'at_nexus_vault_unstable_ground', 0),
(1583006, 1, 11418, 0, 0, 0, 0, 0, 0, -1, 0, 0, 230785, 0, 1, 1, 10, 4, 3, 10, 4, 3, 'at_nexus_vault_unstable_ground', 0);

DELETE FROM `areatrigger` WHERE `SpawnId` BETWEEN 1583005 AND 1583011;
INSERT INTO `areatrigger` (`SpawnId`, `AreaTriggerCreatePropertiesId`, `IsCustom`, `MapId`, `SpawnDifficulties`, `PosX`, `PosY`, `PosZ`, `Orientation`, `PhaseUseFlags`, `PhaseId`, `PhaseGroup`, `ScriptName`, `Comment`, `VerifiedBuild`) VALUES
(1583005, 1583005, 1, 1583, '12', 3882.5496, 7522.8423, 259.87338, 1.9466286, 0, 0, 0, '', 'The Nexus Vault - unstable ground, on the slope', 0),
(1583006, 1583006, 1, 1583, '12', 3957.7327, 7536.315, 248.41559, 2.7167695, 0, 0, 0, '', 'The Nexus Vault - unstable ground 2', 0),
(1583007, 1583006, 1, 1583, '12', 3968.1094, 7538.001, 248.41559, 3.7284276, 0, 0, 0, '', 'The Nexus Vault - unstable ground 3', 0),
(1583008, 1583006, 1, 1583, '12', 3992.2874, 7550.2485, 248.41518, 0.69555163, 0, 0, 0, '', 'The Nexus Vault - unstable ground 4', 0),
(1583009, 1583006, 1, 1583, '12', 4002.3716, 7551.973, 248.41501, 2.5904834, 0, 0, 0, '', 'The Nexus Vault - unstable ground 5', 0),
(1583010, 1583006, 1, 1583, '12', 4015.302, 7520.2056, 248.4149, 1.7778193, 0, 0, 0, '', 'The Nexus Vault - unstable ground 6', 0),
(1583011, 1583006, 1, 1583, '12', 4019.3281, 7528.874, 248.41487, 0.78181565, 0, 0, 0, '', 'The Nexus Vault - unstable ground 7', 0);

-- It throws the mage alone
DELETE FROM `conditions` WHERE `SourceTypeOrReferenceId`=13 AND `SourceEntry`=211750;
INSERT INTO `conditions` (`SourceTypeOrReferenceId`, `SourceGroup`, `SourceEntry`, `SourceId`, `ElseGroup`, `ConditionTypeOrReference`, `ConditionTarget`, `ConditionValue1`, `ConditionValue2`, `ConditionValue3`, `NegativeCondition`, `ErrorType`, `ErrorTextId`, `ScriptName`, `Comment`) VALUES
(13, 2, 211750, 0, 0, 31, 0, 4, 0, 0, 0, 0, 0, '', 'Unstable Ground - throws players only');
