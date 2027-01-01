-- The Nexus Vault, the Echo of Aluneth's Arcane Barrage: where its orbs start is scripted
DELETE FROM `spell_script_names` WHERE `ScriptName`='spell_nexus_vault_arcane_barrage';
INSERT INTO `spell_script_names` (`spell_id`, `ScriptName`) VALUES
(216903, 'spell_nexus_vault_arcane_barrage'),
(216904, 'spell_nexus_vault_arcane_barrage');

-- What flies there goes straight: two points are enough, the core adds the ones before and after
DELETE FROM `areatrigger_create_properties_spline_point` WHERE `AreaTriggerCreatePropertiesId` IN (6665, 6666, 7511) AND `IsCustom`=0;
INSERT INTO `areatrigger_create_properties_spline_point` (`AreaTriggerCreatePropertiesId`, `IsCustom`, `Idx`, `X`, `Y`, `Z`, `VerifiedBuild`) VALUES
(6665, 0, 0, 0, 0, 0, 0),
(6665, 0, 1, 37.1, 0, 0, 0),
(6666, 0, 0, 0, 0, 0, 0),
(6666, 0, 1, 44.7, 0, 0, 0),
(7511, 0, 0, 0, 0, 0, 0),
(7511, 0, 1, 70, 0, 0, 0);
