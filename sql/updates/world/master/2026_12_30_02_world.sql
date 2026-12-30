-- The Nexus Vault (42011): the way in from the bottom of the Nexus, and scenario 1101 on map 1583.
-- Sources: the client's DB2 data (steps, events, spells, safe locations, conversations) and a retail sniff (12.1.7.71586) for places, looks,
-- texts and times.
DELETE FROM `instance_template` WHERE `map`=1583;
INSERT INTO `instance_template` (`map`, `parent`, `script`) VALUES
(1583, 571, 'instance_nexus_vault');

-- The way in: the bottom of the shaft in the Nexus (Coldarra), for a mage on the quest
DELETE FROM `areatrigger_template` WHERE (`Id`=1583001 AND `IsCustom`=1) OR (`Id` IN (11237, 11238, 11239, 11240, 11241, 11243, 11939, 12642, 12643, 12644) AND `IsCustom`=0);
INSERT INTO `areatrigger_template` (`Id`, `IsCustom`, `Flags`, `ActionSetId`, `ActionSetFlags`, `VerifiedBuild`) VALUES
(1583001, 1, 1, 0, 0, 0),
(11237, 0, 0, 0, 0, 0),
(11238, 0, 0, 0, 0, 0),
(11239, 0, 0, 0, 0, 0),
(11240, 0, 0, 0, 0, 0),
(11241, 0, 0, 0, 0, 0),
(11243, 0, 0, 0, 0, 0),
(11939, 0, 0, 0, 0, 0),
(12642, 0, 0, 0, 0, 0),
(12643, 0, 0, 0, 0, 0),
(12644, 0, 0, 0, 0, 0);

DELETE FROM `areatrigger_template_actions` WHERE `AreaTriggerId`=1583001 AND `IsCustom`=1;
INSERT INTO `areatrigger_template_actions` (`AreaTriggerId`, `IsCustom`, `ActionType`, `ActionParam`, `TargetType`) VALUES
(1583001, 1, 0, 211719, 5);

-- The spells' own (icicle, orb, the three of gravity, the bomb, the barrage), and the three domes of the vault. The size of the gravity's is
-- estimated: it holds the whole platform
DELETE FROM `areatrigger_create_properties` WHERE (`Id` BETWEEN 1583001 AND 1583004 AND `IsCustom`=1) OR (`Id` IN (6665, 6666, 6667, 6668, 6669, 6671, 7511) AND `IsCustom`=0);
INSERT INTO `areatrigger_create_properties` (`Id`, `IsCustom`, `AreaTriggerId`, `IsAreatriggerCustom`, `Flags`, `MoveCurveId`, `ScaleCurveId`, `MorphCurveId`, `FacingCurveId`, `AnimId`, `AnimKitId`, `DecalPropertiesId`, `SpellForVisuals`, `TimeToTargetScale`, `Speed`, `Shape`, `ShapeData0`, `ShapeData1`, `ShapeData2`, `ShapeData3`, `ShapeData4`, `ShapeData5`, `ScriptName`, `VerifiedBuild`) VALUES
(1583001, 1, 1583001, 1, 0, 0, 0, 0, 0, -1, 0, 0, NULL, 0, 1, 0, 20, 20, 0, 0, 0, 0, '', 0),
(1583002, 1, 12642, 0, 0, 0, 0, 0, 0, -1, 0, 0, 230817, 0, 1, 0, 8, 8, 0, 0, 0, 0, 'at_nexus_vault_dome', 0),
(1583003, 1, 12643, 0, 0, 0, 0, 0, 0, -1, 0, 0, 230818, 0, 1, 0, 8, 8, 0, 0, 0, 0, 'at_nexus_vault_dome', 0),
(1583004, 1, 12644, 0, 0, 0, 0, 0, 0, -1, 0, 0, 230819, 0, 1, 0, 8, 8, 0, 0, 0, 0, 'at_nexus_vault_dome', 0),
(6665, 0, 11237, 0, 0, 0, 0, 0, 0, -1, 0, 0, NULL, 0, 8, 0, 2.5, 2.5, 0, 0, 0, 0, 'at_nexus_vault_icicle', 0),
(6666, 0, 11238, 0, 0, 0, 0, 0, 0, -1, 0, 0, NULL, 0, 8, 0, 3, 3, 0, 0, 0, 0, 'at_nexus_vault_arcane_orb', 0),
(6667, 0, 11239, 0, 0, 0, 0, 0, 0, -1, 0, 0, NULL, 0, 1, 0, 60, 60, 0, 0, 0, 0, 'at_nexus_vault_gravity', 0),
(6668, 0, 11240, 0, 0, 0, 0, 0, 0, -1, 0, 0, NULL, 0, 1, 0, 60, 60, 0, 0, 0, 0, 'at_nexus_vault_gravity', 0),
(6669, 0, 11241, 0, 0, 0, 0, 0, 0, -1, 0, 0, NULL, 0, 1, 0, 60, 60, 0, 0, 0, 0, 'at_nexus_vault_gravity', 0),
(6671, 0, 11243, 0, 0, 0, 0, 0, 0, -1, 0, 0, NULL, 0, 1, 0, 6, 6, 0, 0, 0, 0, 'at_nexus_vault_gravity_bomb', 0),
(7511, 0, 11939, 0, 0, 0, 0, 0, 0, -1, 0, 0, NULL, 0, 15, 1, 1.5, 1.5, 2, 1.5, 1.5, 2, 'at_nexus_vault_barrage', 0);

DELETE FROM `areatrigger_create_properties_spline_point` WHERE `AreaTriggerCreatePropertiesId` IN (6665, 6666, 7511) AND `IsCustom`=0;
INSERT INTO `areatrigger_create_properties_spline_point` (`AreaTriggerCreatePropertiesId`, `IsCustom`, `Idx`, `X`, `Y`, `Z`, `VerifiedBuild`) VALUES
(6665, 0, 0, 0, 0, 0, 0),
(6665, 0, 1, 0, 0, 0, 0),
(6665, 0, 2, 37.1, 0, 0, 0),
(6665, 0, 3, 37.1, 0, 0, 0),
(6666, 0, 0, 0, 0, 0, 0),
(6666, 0, 1, 0, 0, 0, 0),
(6666, 0, 2, 44.7, 0, 0, 0),
(6666, 0, 3, 44.7, 0, 0, 0),
(7511, 0, 0, 0, 0, 0, 0),
(7511, 0, 1, 0, 0, 0, 0),
(7511, 0, 2, 70, 0, 0, 0),
(7511, 0, 3, 70, 0, 0, 0);

DELETE FROM `areatrigger` WHERE `SpawnId` BETWEEN 1583001 AND 1583004;
INSERT INTO `areatrigger` (`SpawnId`, `AreaTriggerCreatePropertiesId`, `IsCustom`, `MapId`, `SpawnDifficulties`, `PosX`, `PosY`, `PosZ`, `Orientation`, `PhaseUseFlags`, `PhaseId`, `PhaseGroup`, `ScriptName`, `Comment`, `VerifiedBuild`) VALUES
(1583001, 1583001, 1, 571, '0', 3893.7, 6985.4, 69.5, 0, 0, 6391, 0, '', 'The Nexus - the bottom of the shaft - into scenario 1101', 0),
(1583002, 1583002, 1, 1583, '12', 1094.17, 1078.45, 308.29, 0, 0, 0, 0, '', 'The Nexus Vault - first dome', 0),
(1583003, 1583003, 1, 1583, '12', 1099.01, 1013.87, 308.29, 0, 0, 0, 0, '', 'The Nexus Vault - second dome', 0),
(1583004, 1583004, 1, 1583, '12', 1156.2, 1056.64, 308.29, 0, 0, 0, 0, '', 'The Nexus Vault - third dome', 0);

DELETE FROM `conditions` WHERE `SourceTypeOrReferenceId`=28 AND `SourceGroup`=1583001;
DELETE FROM `conditions` WHERE `SourceTypeOrReferenceId`=13 AND `SourceEntry` IN (207866, 207873, 216906);
INSERT INTO `conditions` (`SourceTypeOrReferenceId`, `SourceGroup`, `SourceEntry`, `SourceId`, `ElseGroup`, `ConditionTypeOrReference`, `ConditionTarget`, `ConditionValue1`, `ConditionValue2`, `ConditionValue3`, `NegativeCondition`, `ErrorType`, `ErrorTextId`, `ScriptName`, `Comment`) VALUES
(28, 1583001, 1, 0, 0, 47, 0, 42011, 8, 0, 0, 0, 0, '', 'The bottom of the Nexus: The Nexus Vault taken'),
(13, 1, 207866, 0, 0, 31, 0, 3, 106712, 0, 0, 0, 0, '', 'Void Channel at Nexus-Prince Bilaal'),
(13, 1, 207873, 0, 0, 31, 0, 3, 45396, 0, 0, 0, 0, '', 'Void Channel at the rift'),
(13, 3, 216906, 0, 0, 31, 0, 4, 0, 0, 0, 0, 0, '', 'Arcane Barrage hits players');

DELETE FROM `spell_script_names` WHERE `spell_id` IN (211719, 211954, 225023, 225025, 225026);
INSERT INTO `spell_script_names` (`spell_id`, `ScriptName`) VALUES
(211719, 'spell_rogue_set_sail'),
(211954, 'spell_mage_wield_aluneth'),
(225023, 'spell_mage_place_scroll_of_meitre'),
(225025, 'spell_mage_place_scroll_of_meitre'),
(225026, 'spell_mage_place_scroll_of_meitre');

-- Creatures: (faction, flags, flags2, walk, run, script)
UPDATE `creature_template` SET `faction`=2263, `unit_flags`=768, `unit_flags2`=2048, `ScriptName`='npc_azuregos_bound' WHERE `entry`=106699;
UPDATE `creature_template` SET `faction`=16, `unit_flags`=0, `unit_flags2`=2048, `ScriptName`='npc_nexus_vault_scion' WHERE `entry`=106700;
UPDATE `creature_template` SET `faction`=16, `unit_flags`=768, `unit_flags2`=2048, `ScriptName`='npc_nexus_vault_scion' WHERE `entry`=106701;
UPDATE `creature_template` SET `faction`=16, `unit_flags`=768, `unit_flags2`=2048, `ScriptName`='npc_nexus_vault_scion' WHERE `entry`=106702;
UPDATE `creature_template` SET `faction`=16, `unit_flags`=0, `unit_flags2`=2048, `ScriptName`='' WHERE `entry`=106705;
UPDATE `creature_template` SET `faction`=16, `unit_flags`=0, `unit_flags2`=2048, `ScriptName`='npc_nexus_vault_stalker' WHERE `entry`=106710;
UPDATE `creature_template` SET `faction`=16, `unit_flags`=0, `unit_flags2`=2048, `ScriptName`='' WHERE `entry`=106569;
UPDATE `creature_template` SET `faction`=14, `unit_flags`=33554432, `unit_flags2`=2048, `ScriptName`='npc_nexus_vault_unstable_energy' WHERE `entry`=106751;
UPDATE `creature_template` SET `faction`=2263, `unit_flags`=0, `unit_flags2`=2048, `ScriptName`='npc_azuregos_companion' WHERE `entry`=106747;
UPDATE `creature_template` SET `faction`=14, `unit_flags`=0, `unit_flags2`=2048, `ScriptName`='npc_echo_of_aluneth' WHERE `entry`=106706;
UPDATE `creature_template` SET `faction`=16, `unit_flags`=0, `unit_flags2`=2048, `ScriptName`='' WHERE `entry`=106711;
UPDATE `creature_template` SET `faction`=16, `unit_flags`=768, `unit_flags2`=2048, `ScriptName`='npc_bilaals_channeler' WHERE `entry`=106704;
UPDATE `creature_template` SET `faction`=2102, `unit_flags`=768, `unit_flags2`=2048, `ScriptName`='npc_bilaal_before' WHERE `entry`=106712;
UPDATE `creature_template` SET `faction`=16, `unit_flags`=0, `unit_flags2`=2048, `ScriptName`='npc_bilaal_nexus_vault' WHERE `entry`=106708;
UPDATE `creature_template` SET `faction`=2263, `unit_flags`=768, `unit_flags2`=2048, `VehicleId`=4723, `npcflag`=16777216, `speed_walk`=6, `speed_run`=3.5714, `ScriptName`='npc_azuregos_flying' WHERE `entry`=104546;
UPDATE `creature_template` SET `faction`=16, `unit_flags`=0, `unit_flags2`=2048, `speed_walk`=2, `speed_run`=2, `ScriptName`='npc_nexus_vault_projection' WHERE `entry`=113142;
UPDATE `creature_template` SET `faction`=2102, `unit_flags`=256, `unit_flags2`=2048, `ScriptName`='npc_aluneth_nexus_vault' WHERE `entry`=106756;
UPDATE `creature_template` SET `faction`=14, `unit_flags`=33587200, `unit_flags2`=2048, `ScriptName`='' WHERE `entry`=114726;
UPDATE `creature_template` SET `faction`=14, `unit_flags`=33587200, `unit_flags2`=2048, `ScriptName`='' WHERE `entry`=114727;
UPDATE `creature_template` SET `faction`=14, `unit_flags`=33587200, `unit_flags2`=2048, `ScriptName`='' WHERE `entry`=114728;
UPDATE `creature_template` SET `faction`=2263, `unit_flags`=768, `unit_flags2`=2048, `ScriptName`='' WHERE `entry`=104910;
UPDATE `creature_template_difficulty` SET `MinLevel`=110, `MaxLevel`=110, `LevelScalingMin`=98, `LevelScalingMax`=110 WHERE `DifficultyID`=0 AND `Entry` IN (106699, 106700, 106701, 106702, 106705, 106710, 106569, 106751, 106747, 106706, 106711, 106704, 106712, 106708, 104546, 113142, 106756, 114726, 114727, 114728, 104910);
-- Only their last models are to be seen: the first is the invisible one
UPDATE `creature_template_model` SET `Probability`=0 WHERE (`CreatureID` IN (106751, 114726, 114727, 114728) AND `CreatureDisplayID`=17856) OR (`CreatureID`=106756 AND `CreatureDisplayID`=23926);
UPDATE `creature_model_info` SET `BoundingRadius`=9.73732, `CombatReach`=10 WHERE `DisplayID`=68633;
UPDATE `creature_model_info` SET `BoundingRadius`=0.45834, `CombatReach`=1.5 WHERE `DisplayID`=68593;
UPDATE `creature_model_info` SET `BoundingRadius`=0.6, `CombatReach`=2 WHERE `DisplayID`=68594;
UPDATE `creature_model_info` SET `BoundingRadius`=0.4596, `CombatReach`=1.8 WHERE `DisplayID`=68826;
UPDATE `creature_model_info` SET `BoundingRadius`=0.61112, `CombatReach`=2 WHERE `DisplayID`=69303;
UPDATE `creature_model_info` SET `BoundingRadius`=0.61112, `CombatReach`=2 WHERE `DisplayID`=69304;
UPDATE `creature_model_info` SET `BoundingRadius`=4.61397, `CombatReach`=10.5 WHERE `DisplayID`=69417;
UPDATE `creature_model_info` SET `BoundingRadius`=1, `CombatReach`=6 WHERE `DisplayID`=69708;
UPDATE `creature_model_info` SET `BoundingRadius`=2.53608, `CombatReach`=6.25 WHERE `DisplayID`=70843;

DELETE FROM `npc_spellclick_spells` WHERE `npc_entry`=104546;
INSERT INTO `npc_spellclick_spells` (`npc_entry`, `spell_id`, `cast_flags`, `user_type`) VALUES
(104546, 46598, 1, 0);

DELETE FROM `creature_equip_template` WHERE `CreatureID` IN (104910, 106710, 106747) AND `ID`=1;
INSERT INTO `creature_equip_template` (`CreatureID`, `ID`, `ItemID1`, `ItemID2`, `ItemID3`, `VerifiedBuild`) VALUES
(104910, 1, 110243, 0, 0, 0),
(106710, 1, 50732, 50732, 0, 0),
(106747, 1, 110243, 0, 0, 0);

-- The bunny behind Bilaal stands 14 yards nearer than retail's: his channel reaches 100 yards
DELETE FROM `creature` WHERE `guid` BETWEEN 15830001 AND 15830299;
INSERT INTO `creature` (`guid`, `id`, `map`, `zoneId`, `areaId`, `spawnDifficulties`, `PhaseId`, `PhaseGroup`, `modelid`, `equipment_id`, `position_x`, `position_y`, `position_z`, `orientation`, `spawntimesecs`, `wander_distance`, `currentwaypoint`, `MovementType`) VALUES
(15830001, 106699, 1583, 0, 0, '12', 0, 0, 0, 0, 3864.689, 7359.581, 267.954, 2.619, 86400, 0, 0, 0),
(15830002, 106700, 1583, 0, 0, '12', 0, 0, 0, 0, 3848.426, 7359.914, 267.019, 6.22, 86400, 0, 0, 0),
(15830003, 106701, 1583, 0, 0, '12', 0, 0, 0, 0, 3870.927, 7376.997, 266.984, 4.108, 86400, 0, 0, 0),
(15830004, 106702, 1583, 0, 0, '12', 0, 0, 0, 0, 3872.02, 7343.469, 267.004, 2.223, 86400, 0, 0, 0),
(15830005, 106710, 1583, 0, 0, '12', 0, 0, 0, 1, 3786.553, 7382.98, 266.797, 0.7912, 86400, 0, 0, 2),
(15830006, 106710, 1583, 0, 0, '12', 0, 0, 0, 1, 3795.162, 7327.924, 266.797, 5.4887, 86400, 0, 0, 2),
(15830007, 106710, 1583, 0, 0, '12', 0, 0, 0, 1, 3897.187, 7290.26, 266.797, 0.785, 86400, 0, 0, 2),
(15830008, 106710, 1583, 0, 0, '12', 0, 0, 0, 1, 3889.837, 7436.312, 266.797, 5.4876, 86400, 0, 0, 2),
(15830009, 106705, 1583, 0, 0, '12', 0, 0, 0, 0, 3778.8872, 7358.6284, 266.7969, 4.9694, 86400, 4, 0, 1),
(15830010, 106705, 1583, 0, 0, '12', 0, 0, 0, 0, 3785.278, 7363.3, 266.7969, 6.0178, 86400, 4, 0, 1),
(15830011, 106705, 1583, 0, 0, '12', 0, 0, 0, 0, 3791.5896, 7359.7, 266.7969, 3.2828, 86400, 4, 0, 1),
(15830012, 106705, 1583, 0, 0, '12', 0, 0, 0, 0, 3783.8696, 7354.7183, 266.7969, 2.7389, 86400, 4, 0, 1),
(15830013, 106705, 1583, 0, 0, '12', 0, 0, 0, 0, 3780.3699, 7363.1416, 266.7969, 3.4327, 86400, 4, 0, 1),
(15830014, 106705, 1583, 0, 0, '12', 0, 0, 0, 0, 3789.0852, 7356.3057, 266.8818, 2.8231, 86400, 4, 0, 1),
(15830015, 106705, 1583, 0, 0, '12', 0, 0, 0, 0, 3790.5945, 7363.301, 266.7969, 4.9491, 86400, 4, 0, 1),
(15830016, 106705, 1583, 0, 0, '12', 0, 0, 0, 0, 3784.6948, 7358.7915, 266.7969, 3.6755, 86400, 4, 0, 1),
(15830017, 106705, 1583, 0, 0, '12', 0, 0, 0, 0, 3862.9329, 7265.2446, 266.6699, 1.6573, 86400, 4, 0, 1),
(15830018, 106705, 1583, 0, 0, '12', 0, 0, 0, 0, 3871.4836, 7268.5205, 266.7969, 1.4997, 86400, 4, 0, 1),
(15830019, 106705, 1583, 0, 0, '12', 0, 0, 0, 0, 3861.471, 7260.693, 266.7044, 1.6152, 86400, 4, 0, 1),
(15830020, 106705, 1583, 0, 0, '12', 0, 0, 0, 0, 3867.853, 7262.2275, 266.6441, 4.7574, 86400, 4, 0, 1),
(15830021, 106705, 1583, 0, 0, '12', 0, 0, 0, 0, 3867.5266, 7259.7256, 266.6581, 4.8312, 86400, 4, 0, 1),
(15830022, 106705, 1583, 0, 0, '12', 0, 0, 0, 0, 3872.7617, 7263.29, 266.7969, 4.914, 86400, 4, 0, 1),
(15830023, 106705, 1583, 0, 0, '12', 0, 0, 0, 0, 3864.3855, 7254.6777, 266.6381, 0.4658, 86400, 4, 0, 1),
(15830024, 106705, 1583, 0, 0, '12', 0, 0, 0, 0, 3964.352, 7363.2354, 266.7969, 6.1593, 86400, 4, 0, 1),
(15830025, 106705, 1583, 0, 0, '12', 0, 0, 0, 0, 3965.933, 7358.089, 266.7969, 5.3671, 86400, 4, 0, 1),
(15830026, 106705, 1583, 0, 0, '12', 0, 0, 0, 0, 3967.8193, 7354.524, 266.7969, 2.8773, 86400, 4, 0, 1),
(15830027, 106705, 1583, 0, 0, '12', 0, 0, 0, 0, 3960.5764, 7366.9346, 266.7969, 6.1212, 86400, 4, 0, 1),
(15830028, 106705, 1583, 0, 0, '12', 0, 0, 0, 0, 3964.4656, 7356.4873, 266.7969, 6.0991, 86400, 4, 0, 1),
(15830029, 106705, 1583, 0, 0, '12', 0, 0, 0, 0, 3871.3013, 7256.6445, 266.7969, 4.8772, 86400, 4, 0, 1),
(15830030, 106705, 1583, 0, 0, '12', 0, 0, 0, 0, 3864.4912, 7454.3276, 266.3906, 5.0557, 86400, 4, 0, 1),
(15830031, 106705, 1583, 0, 0, '12', 0, 0, 0, 0, 3971.9937, 7362.4995, 266.7969, 2.2399, 86400, 4, 0, 1),
(15830032, 106705, 1583, 0, 0, '12', 0, 0, 0, 0, 3973.0725, 7354.8276, 266.7969, 0.5691, 86400, 4, 0, 1),
(15830033, 106705, 1583, 0, 0, '12', 0, 0, 0, 0, 3973.546, 7368.51, 266.7969, 2.895, 86400, 4, 0, 1),
(15830034, 106705, 1583, 0, 0, '12', 0, 0, 0, 0, 3857.7793, 7457.029, 266.3906, 3.1802, 86400, 4, 0, 1),
(15830035, 106705, 1583, 0, 0, '12', 0, 0, 0, 0, 3866.1511, 7458.2773, 266.3906, 5.1496, 86400, 4, 0, 1),
(15830036, 106705, 1583, 0, 0, '12', 0, 0, 0, 0, 3859.574, 7462.8145, 266.3906, 3.3526, 86400, 4, 0, 1),
(15830037, 106705, 1583, 0, 0, '12', 0, 0, 0, 0, 3865.894, 7460.925, 266.3906, 1.3964, 86400, 4, 0, 1),
(15830038, 106705, 1583, 0, 0, '12', 0, 0, 0, 0, 3975.4248, 7364.689, 266.7969, 5.1108, 86400, 4, 0, 1),
(15830039, 106705, 1583, 0, 0, '12', 0, 0, 0, 0, 3967.9697, 7362.5786, 266.7969, 4.5882, 86400, 4, 0, 1),
(15830040, 106705, 1583, 0, 0, '12', 0, 0, 0, 0, 3869.4944, 7455.5464, 266.3906, 3.4421, 86400, 4, 0, 1),
(15830041, 106705, 1583, 0, 0, '12', 0, 0, 0, 0, 3869.7332, 7461.595, 266.3906, 2.399, 86400, 4, 0, 1),
(15830042, 106705, 1583, 0, 0, '12', 0, 0, 0, 0, 3870.2163, 7464.639, 266.3906, 6.0954, 86400, 4, 0, 1),
(15830043, 104403, 1583, 0, 0, '12', 0, 0, 0, 1, 3860.7847, 7505.987, 265.6054, 5.0039, 86400, 0, 0, 0),
(15830044, 106751, 1583, 0, 0, '12', 0, 0, 0, 0, 3852.9575, 7503.2085, 273.5542, 5.9464, 86400, 0, 0, 0),
(15830045, 106751, 1583, 0, 0, '12', 0, 0, 0, 0, 3873.9983, 7507.032, 270.4823, 2.7436, 86400, 0, 0, 0),
(15830046, 106751, 1583, 0, 0, '12', 0, 0, 0, 0, 3870.4697, 7507.8594, 265.1158, 0, 86400, 0, 0, 0),
(15830047, 106751, 1583, 0, 0, '12', 0, 0, 0, 0, 3895.4375, 7513.126, 264.9224, 1.7463, 86400, 0, 0, 0),
(15830048, 106751, 1583, 0, 0, '12', 0, 0, 0, 0, 3873.1243, 7522.1875, 261.9417, 0, 86400, 0, 0, 0),
(15830049, 106751, 1583, 0, 0, '12', 0, 0, 0, 0, 3868.389, 7528.2803, 268.1968, 5.1979, 86400, 0, 0, 0),
(15830050, 106751, 1583, 0, 0, '12', 0, 0, 0, 0, 3863.1763, 7524.186, 271.4735, 5.4227, 86400, 0, 0, 0),
(15830051, 106751, 1583, 0, 0, '12', 0, 0, 0, 0, 3903.0513, 7520.348, 254.3456, 3.5503, 86400, 0, 0, 0),
(15830052, 106751, 1583, 0, 0, '12', 0, 0, 0, 0, 3888.415, 7532.5244, 270.774, 4.7575, 86400, 0, 0, 0),
(15830053, 106751, 1583, 0, 0, '12', 0, 0, 0, 0, 3904.4426, 7525.9697, 254.3331, 0, 86400, 0, 0, 0),
(15830054, 106751, 1583, 0, 0, '12', 0, 0, 0, 0, 3907.1086, 7522.514, 254.174, 0, 86400, 0, 0, 0),
(15830055, 106751, 1583, 0, 0, '12', 0, 0, 0, 0, 3915.7883, 7530.5435, 259.227, 4.0087, 86400, 0, 0, 0),
(15830056, 104403, 1583, 0, 0, '12', 0, 0, 0, 1, 3931.736, 7510.8125, 248.8958, 2.101, 86400, 0, 0, 0),
(15830057, 104403, 1583, 0, 0, '12', 0, 0, 0, 1, 3912.1458, 7528.257, 252.9243, 3.7795, 86400, 0, 0, 0),
(15830058, 106751, 1583, 0, 0, '12', 0, 0, 0, 0, 3945.3074, 7531.0493, 248.4989, 0, 86400, 0, 0, 0),
(15830059, 106751, 1583, 0, 0, '12', 0, 0, 0, 0, 3950.962, 7531.924, 248.4989, 0, 86400, 0, 0, 0),
(15830060, 106751, 1583, 0, 0, '12', 0, 0, 0, 0, 3958.4436, 7545.403, 248.4989, 0, 86400, 0, 0, 0),
(15830061, 106569, 1583, 0, 0, '12', 0, 0, 0, 0, 3966.5574, 7550.848, 248.4989, 1.0188, 86400, 0, 0, 0),
(15830062, 106569, 1583, 0, 0, '12', 0, 0, 0, 0, 3982.5547, 7543.1787, 248.4988, 2.0971, 86400, 0, 0, 0),
(15830063, 106569, 1583, 0, 0, '12', 0, 0, 0, 0, 3972.5051, 7554.639, 248.4989, 2.9403, 86400, 0, 0, 0),
(15830064, 106569, 1583, 0, 0, '12', 0, 0, 0, 0, 3987.2856, 7557.319, 248.4987, 0.0723, 86400, 0, 0, 0),
(15830065, 104403, 1583, 0, 0, '12', 0, 0, 0, 1, 3968.2588, 7553.988, 248.4989, 0.4138, 86400, 0, 0, 0),
(15830066, 106751, 1583, 0, 0, '12', 0, 0, 0, 0, 3976.9307, 7575.769, 255.521, 4.9567, 86400, 0, 0, 0),
(15830067, 106751, 1583, 0, 0, '12', 0, 0, 0, 0, 3979.2622, 7548.5938, 248.4989, 0, 86400, 0, 0, 0),
(15830068, 106751, 1583, 0, 0, '12', 0, 0, 0, 0, 3975.8376, 7521.021, 253.8227, 3.2492, 86400, 0, 0, 0),
(15830069, 106751, 1583, 0, 0, '12', 0, 0, 0, 0, 4005.164, 7541.973, 248.4983, 0, 86400, 0, 0, 0),
(15830070, 106751, 1583, 0, 0, '12', 0, 0, 0, 0, 3997.7266, 7527.751, 253.7918, 0.1801, 86400, 0, 0, 0),
(15830071, 106751, 1583, 0, 0, '12', 0, 0, 0, 0, 3991.1223, 7536.0234, 253.2409, 1.1305, 86400, 0, 0, 0),
(15830072, 104403, 1583, 0, 0, '12', 0, 0, 0, 1, 3990.929, 7557.2017, 248.4986, 0.0016, 86400, 0, 0, 0),
(15830073, 106751, 1583, 0, 0, '12', 0, 0, 0, 0, 3998.462, 7541.4253, 248.4984, 0, 86400, 0, 0, 0),
(15830074, 106751, 1583, 0, 0, '12', 0, 0, 0, 0, 3954.7778, 7563.2676, 250.6347, 5.2792, 86400, 0, 0, 0),
(15830075, 106569, 1583, 0, 0, '12', 0, 0, 0, 0, 4010.7258, 7532.468, 248.4983, 1.6117, 86400, 0, 0, 0),
(15830076, 106751, 1583, 0, 0, '12', 0, 0, 0, 0, 4009.1858, 7530.936, 248.4983, 0, 86400, 0, 0, 0),
(15830077, 106569, 1583, 0, 0, '12', 0, 0, 0, 0, 4015.3281, 7534.6406, 248.4982, 2.3416, 86400, 0, 0, 0),
(15830078, 106569, 1583, 0, 0, '12', 0, 0, 0, 0, 4018.2024, 7538.2847, 248.4982, 2.8726, 86400, 0, 0, 0),
(15830079, 106751, 1583, 0, 0, '12', 0, 0, 0, 0, 4023.8394, 7522.8228, 248.4982, 0, 86400, 0, 0, 0),
(15830080, 106751, 1583, 0, 0, '12', 0, 0, 0, 0, 4018.6963, 7540.25, 248.4982, 0, 86400, 0, 0, 0),
(15830081, 106751, 1583, 0, 0, '12', 0, 0, 0, 0, 4003.3118, 7572.612, 250.731, 4.3858, 86400, 0, 0, 0),
(15830082, 106569, 1583, 0, 0, '12', 0, 0, 0, 0, 4033.126, 7521.471, 248.6001, 1.1112, 86400, 0, 0, 0),
(15830083, 106751, 1583, 0, 0, '12', 0, 0, 0, 0, 4028.092, 7490.0444, 248.4982, 2.2521, 86400, 0, 0, 0),
(15830084, 106751, 1583, 0, 0, '12', 0, 0, 0, 0, 4031.8499, 7523.3057, 248.4981, 0, 86400, 0, 0, 0),
(15830085, 106751, 1583, 0, 0, '12', 0, 0, 0, 0, 4012.966, 7572.8237, 247.3651, 4.1836, 86400, 0, 0, 0),
(15830086, 106751, 1583, 0, 0, '12', 0, 0, 0, 0, 4028.736, 7550.9478, 253.7519, 3.6274, 86400, 0, 0, 0),
(15830087, 104403, 1583, 0, 0, '12', 0, 0, 0, 1, 4034.1987, 7525.158, 248.6706, 3.4982, 86400, 0, 0, 0),
(15830088, 106751, 1583, 0, 0, '12', 0, 0, 0, 0, 4034.5322, 7518.021, 248.7883, 0, 86400, 0, 0, 0),
(15830089, 104403, 1583, 0, 0, '12', 0, 0, 0, 1, 4036.7761, 7512.778, 248.8953, 1.908, 86400, 0, 0, 0),
(15830090, 106751, 1583, 0, 0, '12', 0, 0, 0, 0, 4035.433, 7509.009, 257.4887, 3.0061, 86400, 0, 0, 0),
(15830091, 106569, 1583, 0, 0, '12', 0, 0, 0, 0, 4099.705, 7519.0938, 262.738, 4.3757, 86400, 0, 0, 0),
(15830092, 106710, 1583, 0, 0, '12', 0, 0, 0, 1, 4098.518, 7515.702, 263.4677, 1.2341, 86400, 0, 0, 0),
(15830093, 106569, 1583, 0, 0, '12', 0, 0, 0, 0, 4104.243, 7488.1743, 266.8801, 1.0073, 86400, 0, 0, 0),
(15830094, 106710, 1583, 0, 0, '12', 0, 0, 0, 1, 4106.2754, 7491.3906, 266.7917, 4.1489, 86400, 0, 0, 0),
(15830095, 106756, 1583, 0, 0, '12', 0, 0, 0, 0, 1117.78, 1048.03, 314.702, 2.096, 86400, 0, 0, 0),
(15830096, 106712, 1583, 0, 0, '12', 0, 0, 0, 0, 4211.366, 7105.057, 288.075, 4.948, 86400, 0, 0, 0),
(15830097, 106704, 1583, 0, 0, '12', 0, 0, 0, 0, 4224.301, 7101.169, 268.282, 2.867, 86400, 0, 0, 0),
(15830098, 106704, 1583, 0, 0, '12', 0, 0, 0, 0, 4220.599, 7115.118, 268.282, 3.96, 86400, 0, 0, 0),
(15830099, 106704, 1583, 0, 0, '12', 0, 0, 0, 0, 4201.538, 7096.412, 268.282, 0.742, 86400, 0, 0, 0),
(15830100, 106704, 1583, 0, 0, '12', 0, 0, 0, 0, 4208.046, 7119.205, 268.282, 4.899, 86400, 0, 0, 0),
(15830101, 106704, 1583, 0, 0, '12', 0, 0, 0, 0, 4198.105, 7110.566, 268.282, 5.883, 86400, 0, 0, 0),
(15830102, 106704, 1583, 0, 0, '12', 0, 0, 0, 0, 4214.571, 7092.087, 268.282, 1.809, 86400, 0, 0, 0),
(15830103, 45396, 1583, 0, 0, '12', 0, 0, 0, 0, 4210.1, 7008, 296.844, 4.996, 86400, 0, 0, 0);

DELETE FROM `creature_addon` WHERE `guid` BETWEEN 15830001 AND 15830299;
INSERT INTO `creature_addon` (`guid`, `PathId`, `mount`, `StandState`, `AnimTier`, `SheathState`, `emote`, `auras`) VALUES
(15830002, 0, 0, 0, 0, 1, 469, ''),
(15830003, 0, 0, 0, 0, 1, 469, ''),
(15830004, 0, 0, 0, 0, 1, 469, ''),
(15830005, 158300050, 0, 0, 0, 1, 0, ''),
(15830006, 158300060, 0, 0, 0, 1, 0, ''),
(15830007, 158300070, 0, 0, 0, 1, 0, ''),
(15830008, 158300080, 0, 0, 0, 1, 0, '');

-- Four Nexus-Stalkers walk to and fro
DELETE FROM `waypoint_path` WHERE `PathId` BETWEEN 158300010 AND 158302990;
INSERT INTO `waypoint_path` (`PathId`, `MoveType`, `Flags`, `Velocity`, `Comment`) VALUES
(158300050, 0, 1, NULL, 'Voidtouched Nexus-Stalker - The Nexus Vault'),
(158300060, 0, 1, NULL, 'Voidtouched Nexus-Stalker - The Nexus Vault'),
(158300070, 0, 1, NULL, 'Voidtouched Nexus-Stalker - The Nexus Vault'),
(158300080, 0, 1, NULL, 'Voidtouched Nexus-Stalker - The Nexus Vault');

DELETE FROM `waypoint_path_node` WHERE `PathId` BETWEEN 158300010 AND 158302990;
INSERT INTO `waypoint_path_node` (`PathId`, `NodeId`, `PositionX`, `PositionY`, `PositionZ`, `Orientation`, `Delay`) VALUES
(158300050, 0, 3786.553, 7382.98, 266.797, NULL, 7500),
(158300050, 1, 3834.623, 7431.611, 266.797, NULL, 7500),
(158300060, 0, 3795.162, 7327.924, 266.797, NULL, 7500),
(158300060, 1, 3840.219, 7282.041, 266.797, NULL, 7500),
(158300070, 0, 3897.187, 7290.26, 266.797, NULL, 7500),
(158300070, 1, 3939.964, 7333.001, 266.797, NULL, 7500),
(158300080, 0, 3889.837, 7436.312, 266.797, NULL, 7500),
(158300080, 1, 3931.274, 7394.023, 266.797, NULL, 7500);

DELETE FROM `spawn_group_template` WHERE `groupId`=15830;
INSERT INTO `spawn_group_template` (`groupId`, `groupName`, `groupFlags`) VALUES
(15830, 'The Nexus Vault - Bilaal and his channelers', 4);
DELETE FROM `spawn_group` WHERE `groupId`=15830;
INSERT INTO `spawn_group` (`groupId`, `spawnType`, `spawnId`) VALUES
(15830, 0, 15830096),
(15830, 0, 15830097),
(15830, 0, 15830098),
(15830, 0, 15830099),
(15830, 0, 15830100),
(15830, 0, 15830101),
(15830, 0, 15830102),
(15830, 0, 15830103),
(15830, 1, 15830005),
(15830, 1, 15830006);

-- The Ice Barriers, the void round the rift, and the vault's runes, pillars and discs
DELETE FROM `gameobject` WHERE `guid` BETWEEN 15830001 AND 15830099;
INSERT INTO `gameobject` (`guid`, `id`, `map`, `zoneId`, `areaId`, `spawnDifficulties`, `PhaseId`, `PhaseGroup`, `position_x`, `position_y`, `position_z`, `orientation`, `rotation0`, `rotation1`, `rotation2`, `rotation3`, `spawntimesecs`, `animprogress`, `state`) VALUES
(15830001, 248512, 1583, 0, 0, '12', 0, 0, 4001.4895, 7359.9316, 267.6657, 3.0532, 0.00000000, 0.00000000, 0.99902344, 0.04418338, 7200, 255, 1),
(15830002, 248512, 1583, 0, 0, '12', 0, 0, 4097.982, 7162.389, 263.6456, 3.173, 0.00000000, 0.00000000, -0.99987697, 0.01568592, 7200, 255, 1),
(15830003, 248512, 1583, 0, 0, '12', 0, 0, 3863.4392, 7224.026, 267.6657, 1.4425, 0.00000000, 0.00000000, 0.66032887, 0.75097656, 7200, 255, 1),
(15830004, 248515, 1583, 0, 0, '12', 0, 0, 3867.8716, 7492.8228, 267.6657, 4.6573, 0.00000000, 0.00000000, -0.72632790, 0.68734837, 7200, 255, 1),
(15830005, 248408, 1583, 0, 0, '12', 0, 0, 4173.646, 6991.9263, 71.2706, 6.2143, -0.70099399, -0.17490292, -0.23227310, 0.65120319, 7200, 255, 1),
(15830006, 248413, 1583, 0, 0, '12', 0, 0, 4209.404, 6980.4487, 295.4948, 6.2143, -0.70099399, -0.17490292, -0.23227310, 0.65120319, 7200, 255, 1),
(15830007, 248561, 1583, 0, 0, '12', 0, 0, 1158.7014, 1012.757, 309.2886, 2.3135, 0.00000000, 0.00000000, 0.91550827, 0.40229916, 7200, 255, 1),
(15830008, 248559, 1583, 0, 0, '12', 0, 0, 1123.8473, 1039.5173, 308.7616, 0.6923, -0.85531379, -0.30273055, 0.15355396, 0.39142524, 7200, 255, 1),
(15830009, 248561, 1583, 0, 0, '12', 0, 0, 1117.8021, 1045.6562, 317.3093, 4.7137, 0.00000000, 0.00000000, -0.70665835, 0.70755493, 7200, 255, 1),
(15830010, 248561, 1583, 0, 0, '12', 0, 0, 1141.9688, 999.7604, 309.2886, 2.0045, 0.00000000, 0.00000000, 0.84267997, 0.53841478, 7200, 255, 1),
(15830011, 248559, 1583, 0, 0, '12', 0, 0, 1126.3976, 1054.243, 308.8057, 2.2072, -0.41345787, -0.80762580, 0.38050842, 0.17890361, 7200, 255, 1),
(15830012, 248559, 1583, 0, 0, '12', 0, 0, 1111.007, 1056.4062, 308.8967, 3.8405, -0.30555344, 0.85430910, -0.39091492, 0.15485021, 7200, 255, 1),
(15830013, 248558, 1583, 0, 0, '12', 0, 0, 1117.6389, 1047.9861, 308.1807, 6.1377, 0.00000000, 0.00000000, -0.07265663, 0.99735701, 7200, 255, 1),
(15830014, 248560, 1583, 0, 0, '12', 0, 0, 1117.6216, 1047.9705, 298.0816, 5.8005, 0.00000000, 0.00000000, -0.23900509, 0.97101831, 7200, 255, 1),
(15830015, 248559, 1583, 0, 0, '12', 0, 0, 1109.1997, 1041.5504, 308.977, 5.3505, -0.80798006, 0.41276550, -0.17857265, 0.38066345, 7200, 255, 1),
(15830016, 248560, 1583, 0, 0, '12', 0, 0, 1117.6216, 1047.9705, 299.5872, 5.8005, 0.00000000, 0.00000000, -0.23900509, 0.97101831, 7200, 255, 1),
(15830017, 248561, 1583, 0, 0, '12', 0, 0, 1109.6406, 1101.5608, 316.4752, 4.9211, 0.00000000, 0.00000000, -0.62960814, 0.77691286, 7200, 255, 1),
(15830018, 248561, 1583, 0, 0, '12', 0, 0, 1122.2656, 1055.2778, 309.7231, 0.9603, 0.00000000, 0.00000000, 0.46191119, 0.88692618, 7200, 255, 1),
(15830019, 248561, 1583, 0, 0, '12', 0, 0, 1084.5469, 1006.1667, 309.2886, 0.9819, 0.00000000, 0.00000000, 0.47144700, 0.88189440, 7200, 255, 1),
(15830020, 248561, 1583, 0, 0, '12', 0, 0, 1170.2084, 1056.3091, 309.2886, 3.3194, 0.00000000, 0.00000000, -0.99605180, 0.08877391, 7200, 255, 1),
(15830021, 248561, 1583, 0, 0, '12', 0, 0, 1110.2743, 1053.7048, 310.0161, 2.7404, 0.00000000, 0.00000000, 0.97994899, 0.19924852, 7200, 255, 1),
(15830022, 248561, 1583, 0, 0, '12', 0, 0, 1071.1615, 1075.3038, 309.2886, 5.7981, 0.00000000, 0.00000000, -0.24018478, 0.97072719, 7200, 255, 1);

-- Conversation 2143 has a second line on retail, which is later than Legion
DELETE FROM `conversation_template` WHERE `Id` IN (1667, 1675, 3837, 2143, 2146, 1688, 2148, 3469, 1692, 3470, 3471, 3472, 1701, 1704);
INSERT INTO `conversation_template` (`Id`, `FirstLineId`, `LastLineEndTime`, `Flags`, `ScriptName`, `VerifiedBuild`) VALUES
(1667, 3588, 37251, 0, '', 0),
(1675, 3604, 6232, 0, '', 0),
(3837, 8672, 44941, 0, '', 0),
(2143, 4548, 12294, 0, '', 0),
(2146, 4554, 10576, 0, '', 0),
(1688, 3621, 12323, 0, '', 0),
(2148, 4558, 11728, 0, '', 0),
(3469, 7251, 12882, 0, '', 0),
(1692, 3628, 6144, 0, '', 0),
(3470, 7253, 10154, 0, '', 0),
(3471, 7254, 5717, 0, '', 0),
(3472, 7255, 5004, 0, '', 0),
(1701, 3665, 8080, 0, '', 0),
(1704, 3674, 16907, 0, '', 0);

-- The speakers of the others are put in by the scripts
DELETE FROM `conversation_actors` WHERE `ConversationId` IN (1667, 1675, 3837, 2143, 2146, 1688, 2148, 3469, 1692, 3470, 3471, 3472, 1701, 1704);
INSERT INTO `conversation_actors` (`ConversationId`, `ConversationActorId`, `ConversationActorGuid`, `Idx`, `CreatureId`, `CreatureDisplayInfoId`, `NoActorObject`, `ActivePlayerObject`, `VerifiedBuild`) VALUES
(1667, 52184, 0, 0, 104832, 68633, 1, 0, 0),
(1688, 0, 0, 0, 0, 0, 0, 1, 0),
(1692, 52236, 15830096, 0, 0, 0, 0, 0, 0),
(1701, 0, 0, 0, 0, 0, 0, 1, 0),
(1701, 52217, 0, 1, 104910, 68826, 1, 0, 0),
(1704, 0, 0, 0, 0, 0, 0, 1, 0),
(1704, 52217, 0, 1, 104910, 68826, 1, 0, 0),
(2148, 52236, 0, 0, 104399, 68589, 1, 0, 0);

DELETE FROM `conversation_line_template` WHERE `Id` IN (3588, 3589, 3590, 3591, 3604, 8672, 8673, 8674, 8675, 4548, 4554, 3621, 3622, 3623, 4558, 7251, 7252, 3628, 7253, 7254, 7255, 3665, 3666, 3667, 3674, 3675);
INSERT INTO `conversation_line_template` (`Id`, `StartTime`, `UiCameraID`, `ActorIdx`, `Flags`, `VerifiedBuild`) VALUES
(3588, 0, 149, 0, 0, 0),
(3589, 10543, 149, 0, 0, 0),
(3590, 19813, 149, 0, 0, 0),
(3591, 28119, 149, 0, 0, 0),
(3604, 0, 0, 0, 0, 0),
(8672, 0, 0, 0, 0, 0),
(8673, 11079, 0, 0, 0, 0),
(8674, 18805, 0, 0, 0, 0),
(8675, 35730, 0, 0, 0, 0),
(4548, 0, 0, 0, 0, 0),
(4554, 0, 0, 0, 0, 0),
(3621, 0, 0, 0, 0, 0),
(3622, 1000, 0, 1, 0, 0),
(3623, 9122, 0, 1, 0, 0),
(4558, 0, 98, 0, 0, 0),
(7251, 0, 0, 0, 0, 0),
(7252, 10431, 0, 0, 0, 0),
(3628, 0, 0, 0, 0, 0),
(7253, 0, 0, 0, 0, 0),
(7254, 0, 0, 0, 0, 0),
(7255, 0, 0, 0, 0, 0),
(3665, 0, 0, 0, 0, 0),
(3666, 1000, 118, 1, 0, 0),
(3667, 6881, 118, 1, 0, 0),
(3674, 0, 0, 0, 0, 0),
(3675, 9000, 118, 1, 0, 0);

DELETE FROM `creature_text` WHERE `CreatureID` IN (104910, 106708, 106747, 106756);
INSERT INTO `creature_text` (`CreatureID`, `GroupID`, `ID`, `Text`, `Type`, `Language`, `Probability`, `Emote`, `Duration`, `Sound`, `SoundPlayType`, `BroadcastTextId`, `TextRange`, `comment`) VALUES
(106747, 0, 0, 'We''re here. Now, let me see if I can find a way into the vault...', 12, 0, 100, 0, 0, 61665, 0, 107366, 0, 'Azuregos: The Nexus Vault 1'),
(106747, 1, 0, 'As I suspected! The entrance to the vault was broken off when Malygos breached the Twisting Nether during the Nexus Wars.', 12, 0, 100, 0, 0, 61666, 0, 107367, 0, 'Azuregos: The Nexus Vault 2'),
(106747, 2, 0, 'I feel the powers it holds resonating through the Nexus. There must be another way to reach the vault!', 12, 0, 100, 0, 0, 61667, 0, 107368, 0, 'Azuregos: The Nexus Vault 3'),
(106747, 3, 0, 'A-ha! That''s... wait a moment... the energy from the vault is surging. Brace yourself!', 12, 0, 100, 0, 0, 61668, 0, 107369, 0, 'Azuregos: The Nexus Vault 4'),
(106747, 4, 0, 'Wait... didn''t there used to be a bridge here?', 12, 0, 100, 0, 0, 61624, 0, 107372, 0, 'Azuregos: The Nexus Vault 5'),
(106747, 5, 0, 'Oh great, more ethereals...', 12, 0, 100, 0, 0, 61626, 0, 107374, 0, 'Azuregos: The Nexus Vault 6'),
(106747, 6, 0, 'It looks like they''re channeling the energy from the vault into the breach. This is not good.', 12, 0, 100, 0, 0, 61627, 0, 107375, 0, 'Azuregos: The Nexus Vault 7'),
(106747, 7, 0, 'Come! Time to show these ethereals that I still have a bit of fight left in me!', 12, 0, 100, 0, 0, 61628, 0, 107376, 0, 'Azuregos: The Nexus Vault 8'),
(106708, 0, 0, 'I have become void!', 14, 0, 100, 0, 0, 61632, 0, 107451, 0, 'Nexus-Prince Bilaal: The Nexus Vault 1'),
(106708, 1, 0, 'The Ethereum will rise again!', 12, 0, 100, 0, 0, 61633, 0, 107378, 0, 'Nexus-Prince Bilaal: The Nexus Vault 2'),
(106708, 2, 0, 'What!? The void cannot be defeated! Noooo!', 12, 0, 100, 0, 0, 61634, 0, 107379, 0, 'Nexus-Prince Bilaal: The Nexus Vault 3'),
(106756, 0, 0, 'I am infinite.', 15, 0, 100, 0, 0, 64083, 0, 113507, 0, 'Aluneth: The Nexus Vault 1'),
(106756, 1, 0, 'No mere mortal can grasp the wisdom of Aluneth!', 15, 0, 100, 0, 0, 64084, 0, 113508, 0, 'Aluneth: The Nexus Vault 2'),
(106756, 2, 0, 'You are not as powerful as she who came before. You cannot succeed!', 15, 0, 100, 0, 0, 64082, 0, 113506, 0, 'Aluneth: The Nexus Vault 3'),
(106756, 3, 0, 'I will not be contained!', 15, 0, 100, 0, 0, 64079, 0, 101760, 0, 'Aluneth: The Nexus Vault 4'),
(106756, 4, 0, 'I will not succumb to your paltry magics!', 15, 0, 100, 0, 0, 64081, 0, 113505, 0, 'Aluneth: The Nexus Vault 5'),
(106756, 5, 0, 'You fancy yourself as worthy to wield me as the previous "Guardian?" You are but a child to me.', 15, 0, 100, 0, 0, 64076, 0, 113510, 0, 'Aluneth: The Nexus Vault 6'),
(106756, 6, 0, 'You foolishly think you can control this power. So be it.', 15, 0, 100, 0, 0, 64077, 0, 113511, 0, 'Aluneth: The Nexus Vault 7'),
(106756, 7, 0, 'Come, child. Let us wreak havoc upon your foes, and I shall see what you are made of.', 15, 0, 100, 0, 0, 64078, 0, 113512, 0, 'Aluneth: The Nexus Vault 8'),
(104910, 0, 0, 'I am impressed, $n. Never have I seen a mage capable of controlling Aluneth.', 12, 0, 100, 0, 0, 61757, 0, 110992, 0, 'Azuregos: The Nexus Vault 1'),
(104910, 1, 0, 'The ethereals have been routed and you have the weapon you came for. Your business here is finished. Mine, on the other hand, has just begun.', 12, 0, 100, 0, 0, 61661, 0, 107571, 0, 'Azuregos: The Nexus Vault 2'),
(104910, 2, 0, 'I thank you for freeing me. You have given me the greatest gift of all... that of time.', 12, 0, 100, 0, 0, 61662, 0, 107573, 0, 'Azuregos: The Nexus Vault 3'),
(104910, 3, 0, 'I will use that time to secure the Nexus. It must never again fall into the wrong hands!', 12, 0, 100, 0, 0, 61663, 0, 107574, 0, 'Azuregos: The Nexus Vault 4'),
(104910, 4, 0, 'This portal will take you back to Kalecgos. Please give him my regards.', 12, 0, 100, 0, 0, 61664, 0, 107576, 0, 'Azuregos: The Nexus Vault 5');
