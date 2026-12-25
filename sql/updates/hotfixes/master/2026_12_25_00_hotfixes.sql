-- The green cloud around the Dread crew (Ghost Aura, 205543 and 205544): the client's SpellVisualEffectName.db2 of build 26972 draws it at
-- a tenth of its strength, too faint to see. A video of the launch shows it plainly, so it gets the full strength that the other uses of
-- the same model (24753, 24837) have. No other spell uses this record, and it goes to the client as a hotfix.
DELETE FROM `spell_visual_effect_name` WHERE `ID`=25315 AND `VerifiedBuild`=0;
INSERT INTO `spell_visual_effect_name` (`ID`, `EffectRadius`, `BaseMissileSpeed`, `Scale`, `MinAllowedScale`, `MaxAllowedScale`, `Alpha`, `Flags`, `GenericID`, `TextureFileDataID`, `Type`, `ModelFileDataID`, `RibbonQualityID`, `DissolveEffectID`, `VerifiedBuild`) VALUES
(25315, 0, 0, 1, 0.5, 1.5, 1, 0, 0, 0, 0, 1249979, 0, 0, 0);
DELETE FROM `hotfix_data` WHERE `Id`=12209013;
INSERT INTO `hotfix_data` (`Id`, `TableHash`, `RecordId`, `Deleted`, `VerifiedBuild`) VALUES
(12209013, 48336690, 25315, 0, 0);
