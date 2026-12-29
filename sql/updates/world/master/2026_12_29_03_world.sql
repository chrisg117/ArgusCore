-- The Dreadlord's Prize (41036): Meryl Felstorm in Dalaran and at the Violet Hold, scenario 1034 "The Forge of the Guardian" on map 1494, and
-- the first talk in the Hall of the Guardian (map 1513).
-- Sources: the client's DB2 data (steps, events, spells, safe locations) and a retail sniff (12.1.7.71586) for places, looks, conversations and
-- times. Map 1494 is also the hold of By Any Means: each quest has its spawn group, which the instance script picks.
DELETE FROM `instance_template` WHERE `map`=1494;
INSERT INTO `instance_template` (`map`, `parent`, `script`) VALUES
(1494, 0, 'instance_violet_hold_acquisition');

-- Dalaran: Meryl in the Violet Gate until the quest is taken (the condition named hunters and another quest), then one of the mage's own who runs
-- ahead (script), then the one at the hold
DELETE FROM `phase_area` WHERE `AreaId`=7502 AND `PhaseId`=5853;
INSERT INTO `phase_area` (`AreaId`, `PhaseId`, `Comment`) VALUES
(7502, 5853, 'See Meryl Felstorm at the Violet Hold');

DELETE FROM `conditions` WHERE `SourceTypeOrReferenceId`=26 AND `SourceGroup` IN (5852, 5853);
INSERT INTO `conditions` (`SourceTypeOrReferenceId`, `SourceGroup`, `SourceEntry`, `SourceId`, `ElseGroup`, `ConditionTypeOrReference`, `ConditionTarget`, `ConditionValue1`, `ConditionValue2`, `ConditionValue3`, `NegativeCondition`, `ErrorType`, `ErrorTextId`, `ScriptName`, `Comment`) VALUES
(26, 5852, 0, 0, 0, 15, 0, 128, 0, 0, 0, 0, 0, '', 'Meryl in the Violet Gate: mages'),
(26, 5852, 0, 0, 0, 47, 0, 41035, 74, 0, 0, 0, 0, '', 'Meryl in the Violet Gate: Felstorm''s Plea taken or done'),
(26, 5852, 0, 0, 0, 47, 0, 41036, 1, 0, 0, 0, 0, '', 'Meryl in the Violet Gate: The Dreadlord''s Prize not taken'),
(26, 5853, 0, 0, 0, 47, 0, 41036, 8, 0, 0, 0, 0, 'condition_meryl_at_the_violet_hold', 'Meryl at the Violet Hold: The Dreadlord''s Prize taken');

-- The door: a mage with the quest goes to the scenario, by the spell retail names Start Scenario
DELETE FROM `areatrigger_template` WHERE `Id` IN (1494002, 1494003) AND `IsCustom`=1;
INSERT INTO `areatrigger_template` (`Id`, `IsCustom`, `Flags`, `ActionSetId`, `ActionSetFlags`, `VerifiedBuild`) VALUES
(1494002, 1, 1, 0, 0, 0),
(1494003, 1, 1, 0, 0, 0);

DELETE FROM `areatrigger_template_actions` WHERE `AreaTriggerId` IN (1494002, 1494003) AND `IsCustom`=1;
INSERT INTO `areatrigger_template_actions` (`AreaTriggerId`, `IsCustom`, `ActionType`, `ActionParam`, `TargetType`) VALUES
(1494002, 1, 0, 203241, 5),
(1494003, 1, 2, 5716, 5);

DELETE FROM `areatrigger_create_properties` WHERE `Id` IN (1494002, 1494003) AND `IsCustom`=1;
INSERT INTO `areatrigger_create_properties` (`Id`, `IsCustom`, `AreaTriggerId`, `IsAreatriggerCustom`, `Flags`, `MoveCurveId`, `ScaleCurveId`, `MorphCurveId`, `FacingCurveId`, `AnimId`, `AnimKitId`, `DecalPropertiesId`, `SpellForVisuals`, `TimeToTargetScale`, `Speed`, `Shape`, `ShapeData0`, `ShapeData1`, `ShapeData2`, `ShapeData3`, `ShapeData4`, `ShapeData5`, `ScriptName`, `VerifiedBuild`) VALUES
(1494002, 1, 1494002, 1, 0, 0, 0, 0, 0, -1, 0, 0, NULL, 0, 1, 0, 5, 5, 0, 0, 0, 0, '', 0),
(1494003, 1, 1494003, 1, 0, 0, 0, 0, 0, -1, 0, 0, NULL, 0, 1, 0, 5, 5, 0, 0, 0, 0, '', 0);

DELETE FROM `areatrigger` WHERE `SpawnId` IN (1494002, 1494003);
INSERT INTO `areatrigger` (`SpawnId`, `AreaTriggerCreatePropertiesId`, `IsCustom`, `MapId`, `SpawnDifficulties`, `PosX`, `PosY`, `PosZ`, `Orientation`, `PhaseUseFlags`, `PhaseId`, `PhaseGroup`, `ScriptName`, `Comment`, `VerifiedBuild`) VALUES
(1494002, 1494002, 1, 1220, '0', -968.47, 4315.12, 739.92, 0, 0, 0, 0, '', 'Dalaran - the Violet Hold door - into scenario 1034', 0),
(1494003, 1494003, 1, 1494, '12', 1259.46, -262.27, 44.36, 0, 0, 0, 0, '', 'The Violet Hold (scenarios) - the way out', 0);

DELETE FROM `conditions` WHERE `SourceTypeOrReferenceId`=28 AND `SourceGroup`=1494002;
INSERT INTO `conditions` (`SourceTypeOrReferenceId`, `SourceGroup`, `SourceEntry`, `SourceId`, `ElseGroup`, `ConditionTypeOrReference`, `ConditionTarget`, `ConditionValue1`, `ConditionValue2`, `ConditionValue3`, `NegativeCondition`, `ErrorType`, `ErrorTextId`, `ScriptName`, `Comment`) VALUES
(28, 1494002, 1, 0, 0, 47, 0, 41036, 8, 0, 0, 0, 0, '', 'The Violet Hold door: The Dreadlord''s Prize taken');

DELETE FROM `conditions` WHERE `SourceTypeOrReferenceId`=28 AND `SourceGroup`=114 AND `ConditionTypeOrReference`=47;
INSERT INTO `conditions` (`SourceTypeOrReferenceId`, `SourceGroup`, `SourceEntry`, `SourceId`, `ElseGroup`, `ConditionTypeOrReference`, `ConditionTarget`, `ConditionValue1`, `ConditionValue2`, `ConditionValue3`, `NegativeCondition`, `ErrorType`, `ErrorTextId`, `ScriptName`, `Comment`) VALUES
(28, 114, 1, 0, 0, 47, 0, 41036, 8, 0, 1, 0, 0, '', 'The dungeon: not for a mage on The Dreadlord''s Prize');

DELETE FROM `spell_script_names` WHERE `spell_id` IN (203241, 207644, 223147, 88885, 203675);
INSERT INTO `spell_script_names` (`spell_id`, `ScriptName`) VALUES
(203241, 'spell_rogue_set_sail'),
(207644, 'spell_kathranatir_blink'),
(223147, 'spell_violet_hold_void_blast'),
(88885, 'spell_reverse_cast_ride_seat_1'),
(203675, 'spell_mage_transport_the_forge');

-- Quest links
DELETE FROM `quest_template_addon` WHERE `ID`=41036;
INSERT INTO `quest_template_addon` (`ID`, `AllowableClasses`, `PrevQuestID`, `ScriptName`) VALUES
(41036, 128, 41035, 'quest_the_dreadlords_prize');

-- Meryl in the hold ends no quest: the way there is through the hall
DELETE FROM `creature_questender` WHERE `id`=102850 AND `quest`=41036;

-- Spell targets and the Forge's two uses
DELETE FROM `conditions` WHERE `SourceTypeOrReferenceId`=13 AND `SourceEntry` IN (203363, 203461, 203440, 203215, 223147);
INSERT INTO `conditions` (`SourceTypeOrReferenceId`, `SourceGroup`, `SourceEntry`, `SourceId`, `ElseGroup`, `ConditionTypeOrReference`, `ConditionTarget`, `ConditionValue1`, `ConditionValue2`, `ConditionValue3`, `NegativeCondition`, `ErrorType`, `ErrorTextId`, `ScriptName`, `Comment`) VALUES
(13, 1, 203363, 0, 0, 31, 0, 3, 102786, 0, 0, 0, 0, '', 'Mark of the Guardian roots the Forge of the Guardian too'),
(13, 1, 203461, 0, 0, 31, 0, 3, 102786, 0, 0, 0, 0, '', 'Mark Dispel roots the Forge of the Guardian too'),
(13, 3, 203440, 0, 0, 31, 0, 3, 102850, 0, 0, 0, 0, '', 'Choke Meryl targets Meryl Felstorm'),
(13, 1, 203215, 0, 0, 31, 0, 3, 102786, 0, 0, 0, 0, '', 'Void Siphon targets the Forge of the Guardian'),
(13, 1, 223147, 0, 0, 31, 0, 3, 35845, 0, 0, 0, 0, '', 'Void Blast: any bunny of the barrier (the place is set in the script)');

DELETE FROM `npc_spellclick_spells` WHERE `npc_entry`=102786;
INSERT INTO `npc_spellclick_spells` (`npc_entry`, `spell_id`, `cast_flags`, `user_type`) VALUES
(102786, 203356, 1, 0),
(102786, 203675, 1, 0);

DELETE FROM `conditions` WHERE `SourceTypeOrReferenceId`=18 AND `SourceGroup`=102786;
INSERT INTO `conditions` (`SourceTypeOrReferenceId`, `SourceGroup`, `SourceEntry`, `SourceId`, `ElseGroup`, `ConditionTypeOrReference`, `ConditionTarget`, `ConditionValue1`, `ConditionValue2`, `ConditionValue3`, `NegativeCondition`, `ErrorType`, `ErrorTextId`, `ScriptName`, `Comment`) VALUES
(18, 102786, 203356, 0, 0, 54, 0, 2177, 0, 0, 0, 0, 0, '', 'Forge of the Guardian: Activating in step 3'),
(18, 102786, 203675, 0, 0, 54, 0, 2179, 0, 0, 0, 0, 0, '', 'Forge of the Guardian: Transporting in step 6');

-- Creatures
UPDATE `creature_template` SET `faction`=14, `unit_flags`=768, `unit_flags2`=2048 WHERE `entry`=94731;
UPDATE `creature_template` SET `faction`=2008, `unit_flags`=536871744, `unit_flags2`=2049, `unit_flags3`=8192 WHERE `entry`=96312;
UPDATE `creature_template` SET `faction`=14, `unit_flags`=768, `unit_flags2`=2048 WHERE `entry`=101939;
UPDATE `creature_template` SET `faction`=14, `unit_flags`=768, `unit_flags2`=2048 WHERE `entry`=101940;
UPDATE `creature_template` SET `faction`=14, `unit_flags`=768, `unit_flags2`=2048 WHERE `entry`=101941;
UPDATE `creature_template` SET `faction`=14, `unit_flags`=768, `unit_flags2`=2048 WHERE `entry`=101953;
UPDATE `creature_template` SET `faction`=14, `unit_flags`=768, `unit_flags2`=2048 WHERE `entry`=101954;
UPDATE `creature_template` SET `faction`=16, `unit_flags`=832, `unit_flags2`=2048 WHERE `entry`=102614;
UPDATE `creature_template` SET `faction`=16, `unit_flags`=832, `unit_flags2`=2048 WHERE `entry`=102615;
UPDATE `creature_template` SET `faction`=16, `unit_flags`=832, `unit_flags2`=2048 WHERE `entry`=102616;
UPDATE `creature_template` SET `faction`=16, `unit_flags`=768, `unit_flags2`=2048 WHERE `entry`=102617;
UPDATE `creature_template` SET `faction`=16, `unit_flags`=768, `unit_flags2`=2048 WHERE `entry`=102618;
UPDATE `creature_template` SET `faction`=974, `unit_flags`=832, `unit_flags2`=2048 WHERE `entry`=102619;
UPDATE `creature_template` SET `faction`=2102, `unit_flags`=0, `unit_flags2`=2048, `ScriptName`='npc_kathranatir_violet_hold' WHERE `entry`=102785;
UPDATE `creature_template` SET `faction`=190, `unit_flags`=33555200, `unit_flags2`=2048, `npcflag`=16777216 WHERE `entry`=102786;
UPDATE `creature_template` SET `faction`=2102, `unit_flags`=768, `unit_flags2`=2048, `ScriptName`='npc_siphoning_rift' WHERE `entry`=102787;
UPDATE `creature_template` SET `faction`=190, `unit_flags`=33555200, `unit_flags2`=2048 WHERE `entry`=102838;
UPDATE `creature_template` SET `faction`=2263, `unit_flags`=256, `unit_flags2`=2048, `npcflag`=0, `ScriptName`='npc_meryl_violet_hold' WHERE `entry`=102850;
UPDATE `creature_template` SET `faction`=2263, `npcflag`=2, `unit_flags`=768, `unit_flags2`=2048 WHERE `entry`=102846;
UPDATE `creature_template` SET `faction`=2263, `npcflag`=3, `unit_flags`=256, `unit_flags2`=2048, `ScriptName`='npc_meryl_to_the_violet_hold' WHERE `entry`=102700;
UPDATE `creature_template` SET `faction`=190, `unit_flags`=33555200, `unit_flags2`=2048, `VehicleId`=4596, `ScriptName`='npc_player_levitate_bunny' WHERE `entry`=102915;
UPDATE `creature_template_difficulty` SET `MinLevel`=110, `MaxLevel`=110, `LevelScalingMin`=98, `LevelScalingMax`=110 WHERE `DifficultyID`=0 AND `Entry` IN (102785, 102787, 102850, 102846, 102700, 96312);
-- Only their last models are to be seen: the first is the invisible one
UPDATE `creature_template_model` SET `Probability`=0 WHERE `CreatureID`=102787 AND `CreatureDisplayID`=328;

DELETE FROM `creature_equip_template` WHERE `CreatureID` IN (96312, 101954, 102616, 102700, 102850) AND `ID`=1;
INSERT INTO `creature_equip_template` (`CreatureID`, `ID`, `ItemID1`, `ItemID2`, `ItemID3`, `VerifiedBuild`) VALUES
(96312, 1, 43091, 43092, 0, 0),
(101954, 1, 127651, 0, 0, 0),
(102616, 1, 45129, 17718, 0, 0),
(102700, 1, 111743, 0, 0, 0),
(102850, 1, 111743, 0, 0, 0);

DELETE FROM `creature` WHERE `guid` BETWEEN 14940001 AND 14940199;
INSERT INTO `creature` (`guid`, `id`, `map`, `zoneId`, `areaId`, `spawnDifficulties`, `PhaseId`, `PhaseGroup`, `modelid`, `equipment_id`, `position_x`, `position_y`, `position_z`, `orientation`, `spawntimesecs`, `wander_distance`, `currentwaypoint`, `MovementType`) VALUES
(14940001, 102850, 1494, 0, 0, '12', 0, 0, 0, 1, 1272.762, -265.54, 44.448, 0.0655692, 86400, 0, 0, 0),
(14940002, 102785, 1494, 0, 0, '12', 0, 0, 0, 0, 1319.352, -262.469, 44.0914, 6.26511, 86400, 0, 0, 0),
(14940003, 102838, 1494, 0, 0, '12', 0, 0, 0, 0, 1332.219, -262.404, 41.2942, 6.20268, 86400, 0, 0, 0),
(14940004, 102786, 1494, 0, 0, '12', 0, 0, 0, 0, 1355.915, -263.045, 38.7428, 0, 86400, 0, 0, 0),
(14940005, 102787, 1494, 0, 0, '12', 0, 0, 0, 0, 1344.517, -219.049, 45.4683, 0, 86400, 0, 0, 0),
(14940006, 102787, 1494, 0, 0, '12', 0, 0, 0, 0, 1355.903, -309.443, 51.7304, 0, 86400, 0, 0, 0),
(14940007, 102787, 1494, 0, 0, '12', 0, 0, 0, 0, 1393.328, -269.608, 56.7326, 0, 86400, 0, 0, 0),
(14940008, 102787, 1494, 0, 0, '12', 0, 0, 0, 0, 1397.731, -234.675, 52.9786, 0, 86400, 0, 0, 0),
(14940009, 35845, 1494, 0, 0, '12', 0, 0, 0, 0, 1303.679, -260.108, 44.3216, 0, 86400, 0, 0, 0),
(14940010, 35845, 1494, 0, 0, '12', 0, 0, 0, 0, 1321.118, -269.938, 44.092, 4.89544, 86400, 0, 0, 0),
(14940011, 35845, 1494, 0, 0, '12', 0, 0, 0, 0, 1321.8, -255.203, 44.0913, 1.21192, 86400, 0, 0, 0),
(14940012, 35845, 1494, 0, 0, '12', 0, 0, 0, 0, 1323.059, -269.106, 44.092, 2.3184, 86400, 0, 0, 0),
(14940013, 35845, 1494, 0, 0, '12', 0, 0, 0, 0, 1323.655, -256.58, 44.092, 5.76404, 86400, 0, 0, 0),
(14940014, 35845, 1494, 0, 0, '12', 0, 0, 0, 0, 1324.929, -267.531, 44.092, 0.883551, 86400, 0, 0, 0),
(14940015, 35845, 1494, 0, 0, '12', 0, 0, 0, 0, 1325.212, -258.309, 44.092, 2.13188, 86400, 0, 0, 0),
(14940016, 35845, 1494, 0, 0, '12', 0, 0, 0, 0, 1326.123, -265.66, 44.092, 4.94191, 86400, 0, 0, 0),
(14940017, 35845, 1494, 0, 0, '12', 0, 0, 0, 0, 1326.257, -260.632, 44.092, 5.14551, 86400, 0, 0, 0),
(14940018, 35845, 1494, 0, 0, '12', 0, 0, 0, 0, 1326.524, -263.179, 44.092, 0, 86400, 0, 0, 0),
(14940019, 35845, 1494, 0, 0, '12', 0, 0, 0, 0, 1332.936, -262.434, 40.8036, 0, 86400, 0, 0, 0),
(14940020, 64367, 1494, 0, 0, '12', 0, 0, 0, 0, 1345.648, -233.722, 38.7282, 4.89589, 86400, 0, 0, 0),
(14940021, 64367, 1494, 0, 0, '12', 0, 0, 0, 0, 1349.538, -286.215, 38.8464, 1.6212, 86400, 0, 0, 0),
(14940022, 64367, 1494, 0, 0, '12', 0, 0, 0, 0, 1368.679, -263.054, 38.7399, 3.08214, 86400, 0, 0, 0),
(14940023, 94731, 1494, 0, 0, '12', 0, 0, 0, 0, 1426.016, -263.519, 52.4466, 3.04486, 86400, 0, 0, 0),
(14940024, 96312, 1494, 0, 0, '12', 0, 0, 0, 1, 1313.96, -252.259, 44.1493, 3.39211, 86400, 0, 0, 0),
(14940025, 96312, 1494, 0, 0, '12', 0, 0, 0, 1, 1316.113, -271.21, 44.1231, 3.04413, 86400, 0, 0, 0),
(14940026, 96312, 1494, 0, 0, '12', 0, 0, 0, 1, 1331.32, -312.767, 38.7258, 1.54552, 86400, 0, 0, 0),
(14940027, 96312, 1494, 0, 0, '12', 0, 0, 0, 1, 1338.045, -218.368, 43.4168, 4.65595, 86400, 0, 0, 0),
(14940028, 96312, 1494, 0, 0, '12', 0, 0, 0, 1, 1358.396, -227.995, 38.7398, 3.39211, 86400, 0, 0, 0),
(14940029, 96312, 1494, 0, 0, '12', 0, 0, 0, 1, 1361.726, -308.387, 47.7502, 2.10265, 86400, 0, 0, 0),
(14940030, 96312, 1494, 0, 0, '12', 0, 0, 0, 1, 1383.839, -242.146, 38.7399, 1.01522, 86400, 0, 0, 0),
(14940031, 96312, 1494, 0, 0, '12', 0, 0, 0, 1, 1399.828, -241.177, 49.492, 3.56427, 86400, 0, 0, 0),
(14940032, 101939, 1494, 0, 0, '12', 0, 0, 0, 0, 1423.385, -243.665, 52.446, 3.40704, 86400, 0, 0, 0),
(14940033, 101940, 1494, 0, 0, '12', 0, 0, 0, 0, 1422.859, -286.793, 52.4476, 2.63505, 86400, 0, 0, 0),
(14940034, 101941, 1494, 0, 0, '12', 0, 0, 0, 0, 1425.807, -279.781, 52.442, 3.01858, 86400, 0, 0, 0),
(14940035, 101953, 1494, 0, 0, '12', 0, 0, 0, 0, 1359.158, -192.901, 43.4148, 4.49002, 86400, 0, 0, 0),
(14940036, 101954, 1494, 0, 0, '12', 0, 0, 0, 1, 1318.325, -200.997, 43.4171, 5.24751, 86400, 0, 0, 0),
(14940037, 102614, 1494, 0, 0, '12', 0, 0, 0, 0, 1339.026, -196.618, 43.4152, 4.9302, 86400, 0, 0, 0),
(14940038, 102615, 1494, 0, 0, '12', 0, 0, 0, 0, 1401.016, -205.833, 47.1001, 3.98559, 86400, 0, 0, 0),
(14940039, 102616, 1494, 0, 0, '12', 0, 0, 0, 1, 1374.668, -221.38, 38.711, 4.49002, 86400, 0, 0, 0),
(14940040, 102617, 1494, 0, 0, '12', 0, 0, 0, 0, 1418.377, -322.958, 30.9618, 2.2796, 86400, 0, 0, 0),
(14940041, 102618, 1494, 0, 0, '12', 0, 0, 0, 0, 1361.448, -346.056, 47.7502, 1.51404, 86400, 0, 0, 0),
(14940042, 102619, 1494, 0, 0, '12', 0, 0, 0, 0, 1305.887, -323.543, 38.9391, 0.889683, 86400, 0, 0, 0);

DELETE FROM `creature_addon` WHERE `guid` BETWEEN 14940001 AND 14940199;
INSERT INTO `creature_addon` (`guid`, `mount`, `StandState`, `AnimTier`, `SheathState`, `emote`, `auras`) VALUES
(14940002, 0, 0, 0, 1, 617, ''),
(14940004, 0, 0, 0, 1, 0, '203246'),
(14940005, 0, 0, 3, 1, 0, '203146'),
(14940006, 0, 0, 3, 1, 0, '203146'),
(14940007, 0, 0, 3, 1, 0, '203146'),
(14940008, 0, 0, 3, 1, 0, '203146'),
(14940009, 0, 0, 0, 1, 0, '223145'),
(14940010, 0, 0, 0, 1, 0, '223145'),
(14940011, 0, 0, 0, 1, 0, '223145'),
(14940012, 0, 0, 0, 1, 0, '223145'),
(14940013, 0, 0, 0, 1, 0, '223145'),
(14940014, 0, 0, 0, 1, 0, '223145'),
(14940015, 0, 0, 0, 1, 0, '223145'),
(14940016, 0, 0, 0, 1, 0, '223145'),
(14940017, 0, 0, 0, 1, 0, '223145'),
(14940018, 0, 0, 0, 1, 0, '223145'),
(14940019, 0, 0, 0, 1, 0, '223145'),
(14940024, 0, 0, 0, 1, 0, '159474'),
(14940025, 0, 0, 0, 1, 0, '159474'),
(14940026, 0, 0, 0, 1, 0, '159474'),
(14940027, 0, 0, 0, 1, 0, '159474'),
(14940028, 0, 0, 0, 1, 0, '159474'),
(14940029, 0, 0, 0, 1, 0, '159474'),
(14940030, 0, 0, 0, 1, 0, '159474'),
(14940031, 0, 0, 0, 1, 0, '159474');

-- Meryl in the phase of the hold and in the hall, Alodi there
DELETE FROM `creature` WHERE `guid` IN (14940200, 15130001, 15130002);
INSERT INTO `creature` (`guid`, `id`, `map`, `zoneId`, `areaId`, `spawnDifficulties`, `PhaseId`, `PhaseGroup`, `modelid`, `equipment_id`, `position_x`, `position_y`, `position_z`, `orientation`, `spawntimesecs`, `wander_distance`, `currentwaypoint`, `MovementType`, `ScriptName`) VALUES
(14940200, 102700, 1220, 7502, 7505, '0', 5853, 0, 0, 1, -960.92, 4328.97, 740.28, 0.16, 300, 0, 0, 0, ''), -- Meryl Felstorm, at the Violet Hold
(15130001, 102700, 1513, 0, 0, '0', 0, 0, 0, 1, -816.5625, 4695.6685, 939.7467, 3.225, 300, 0, 0, 0, 'npc_meryl_hall_of_the_guardian'), -- Meryl Felstorm
(15130002, 102846, 1513, 0, 0, '0', 0, 0, 0, 0, -817.387, 4690.511, 939.747, 2.464, 300, 0, 0, 0, ''); -- Alodi

UPDATE `creature` SET `ScriptName`='npc_meryl_dalaran', `equipment_id`=1 WHERE `guid`=6003594 AND `id`=102700;

-- Objects
DELETE FROM `gameobject_template` WHERE `entry` IN (245006, 246866, 253073);
INSERT INTO `gameobject_template` (`entry`, `type`, `displayId`, `name`, `IconName`, `castBarCaption`, `unk1`, `size`, `Data0`, `Data1`, `Data2`, `Data3`, `Data4`, `AIName`, `ScriptName`, `VerifiedBuild`) VALUES
(245006, 47, 31585, 'Forge of the Guardian', '', '', '', 1, 38730, 1, 0, 651, 15, '', '', 0),
(246866, 5, 24101, 'Void Barrier', '', '', '', 0.5, 0, 0, 0, 0, 0, '', '', 0),
(253073, 5, 36181, 'Pedestal', '', '', '', 1, 0, 0, 0, 0, 0, '', '', 0);

DELETE FROM `gameobject_template_addon` WHERE `entry` IN (246866, 245006);
INSERT INTO `gameobject_template_addon` (`entry`, `faction`, `flags`) VALUES
(246866, 114, 0),
(245006, 0, 270336);

DELETE FROM `gameobject` WHERE `guid` BETWEEN 14940001 AND 14940200 OR `guid`=15130001;
INSERT INTO `gameobject` (`guid`, `id`, `map`, `zoneId`, `areaId`, `spawnDifficulties`, `PhaseId`, `PhaseGroup`, `position_x`, `position_y`, `position_z`, `orientation`, `rotation0`, `rotation1`, `rotation2`, `rotation3`, `spawntimesecs`, `animprogress`, `state`) VALUES
(14940001, 243235, 1494, 0, 0, '12', 0, 0, 1267.835, -262.759, 46.3473, 0, 0, 0, 0, 1, 7200, 255, 1),
(14940002, 246866, 1494, 0, 0, '12', 0, 0, 1298.943, -295.62, 45.4261, 5.13626, 0, 0, -0.542542, 0.840028, 7200, 255, 1),
(14940003, 246866, 1494, 0, 0, '12', 0, 0, 1299.024, -229.783, 45.4261, 4.44635, 0, 0, -0.794643, 0.607076, 7200, 255, 1),
(14940004, 246866, 1494, 0, 0, '12', 0, 0, 1305.208, -291.962, 45.7133, 5.33514, 0, 0, -0.456471, 0.889739, 7200, 255, 1),
(14940005, 246866, 1494, 0, 0, '12', 0, 0, 1305.481, -232.917, 45.6309, 0.918037, 0, 0, 0.443068, 0.896488, 7200, 255, 1),
(14940006, 246866, 1494, 0, 0, '12', 0, 0, 1310.767, -287.203, 45.2936, 5.52786, 0, 0, -0.36875, 0.929529, 7200, 255, 1),
(14940007, 246866, 1494, 0, 0, '12', 0, 0, 1310.957, -237.837, 45.5089, 0.760665, 0, 0, 0.371229, 0.928541, 7200, 255, 1),
(14940008, 246866, 1494, 0, 0, '12', 0, 0, 1314.555, -242.891, 45.1995, 0.523908, 0, 0, 0.258968, 0.965886, 7200, 255, 1),
(14940009, 246866, 1494, 0, 0, '12', 0, 0, 1314.762, -282.153, 45.5585, 5.77011, 0, 0, -0.253735, 0.967274, 7200, 255, 1),
(14940010, 246866, 1494, 0, 0, '12', 0, 0, 1317.734, -249.561, 45.4261, 0.362363, 0, 0, 0.180192, 0.983631, 7200, 255, 1),
(14940011, 246866, 1494, 0, 0, '12', 0, 0, 1317.83, -275.443, 44.6042, 5.93194, 0, 0, -0.174724, 0.984618, 7200, 255, 1),
(14940012, 246935, 1494, 0, 0, '12', 0, 0, 1302.901, -232.189, 39.4988, 1.04357, 0, 0, 0.498426, 0.866932, 7200, 255, 1),
(14940013, 246935, 1494, 0, 0, '12', 0, 0, 1304.262, -292.688, 39.3483, 5.26766, 0, 0, -0.486222, 0.873835, 7200, 255, 1),
(14940014, 246935, 1494, 0, 0, '12', 0, 0, 1311.389, -238.938, 39.4876, 0.738476, 0, 0, 0.360905, 0.932603, 7200, 255, 1),
(14940015, 246935, 1494, 0, 0, '12', 0, 0, 1312.382, -285.021, 39.1218, 5.62193, 0, 0, -0.324635, 0.94584, 7200, 255, 1),
(14940016, 246935, 1494, 0, 0, '12', 0, 0, 1317.052, -277.069, 39.2001, 5.8659, 0, 0, -0.207133, 0.978313, 7200, 255, 1),
(14940017, 246935, 1494, 0, 0, '12', 0, 0, 1317.184, -248.158, 39.5608, 0.379651, 0, 0, 0.188687, 0.982037, 7200, 255, 1),
(14940018, 246990, 1494, 0, 0, '12', 0, 0, 1374.619, -221.998, 41.1377, 5.83857, 0, 0, -0.220481, 0.975391, 7200, 255, 1),
(14940019, 246992, 1494, 0, 0, '12', 0, 0, 1421.442, -244.075, 57.4128, 5.01651, 0, 0, -0.591837, 0.806058, 7200, 255, 1),
(14940020, 246993, 1494, 0, 0, '12', 0, 0, 1424.223, -263.383, 57.4128, 4.67504, 0, 0, -0.720187, 0.69378, 7200, 255, 1),
(14940021, 246994, 1494, 0, 0, '12', 0, 0, 1420.981, -281.942, 57.4128, 4.37254, 0, 0, -0.8165, 0.577346, 7200, 255, 1),
(14940022, 246995, 1494, 0, 0, '12', 0, 0, 1321.237, -205.705, 47.6405, 0.546741, 0, 0, 0.269979, 0.962866, 7200, 255, 1),
(14940023, 246996, 1494, 0, 0, '12', 0, 0, 1358.68, -195.426, 47.6405, 6.22584, 0, 0, -0.0286713, 0.999589, 7200, 255, 1),
(14940024, 246997, 1494, 0, 0, '12', 0, 0, 1339.116, -197.667, 47.6405, 0.289969, 0, 0, 0.144477, 0.989508, 7200, 255, 1),
(14940025, 246998, 1494, 0, 0, '12', 0, 0, 1398.251, -207.995, 54.923, 5.58505, 0, 0, -0.34202, 0.939693, 7200, 255, 1),
(14940026, 246999, 1494, 0, 0, '12', 0, 0, 1314.146, -314.578, 49.3023, 2.44346, 0, 0, 0.939693, 0.34202, 7200, 255, 1),
(14940027, 247000, 1494, 0, 0, '12', 0, 0, 1361.735, -332.726, 57.6715, 3.14159, 0, 0, -1, 0, 7200, 255, 1),
(14940028, 247002, 1494, 0, 0, '12', 0, 0, 1289.254, -262.737, 44.3646, 3.14159, 0, 0, -1, 0, 7200, 255, 1),
(14940029, 247005, 1494, 0, 0, '12', 0, 0, 1387.289, -229.817, 41.1377, 5.63605, 0, 0, -0.31795, 0.948107, 7200, 255, 1),
(14940030, 247385, 1494, 0, 0, '12', 0, 0, 1403.556, -310.569, 36.9614, 3.97984, 0, 0, -0.913446, 0.406961, 7200, 255, 1),
(14940031, 247544, 1494, 0, 0, '12', 0, 0, 1368.604, -239.111, 38.3427, 3.14159, 0, 0, -1, 0, 7200, 255, 1),
(14940032, 253073, 1494, 0, 0, '12', 0, 0, 1351.986, -265.085, 38.6589, 0.400463, 0, 0, 0.198896, 0.98002, 7200, 255, 1),
(14940033, 253073, 1494, 0, 0, '12', 0, 0, 1352.259, -260.615, 38.6587, 5.63758, 0, 0, -0.317226, 0.94835, 7200, 255, 1),
(14940034, 253073, 1494, 0, 0, '12', 0, 0, 1355.741, -267.346, 38.6597, 4.6811, 0, 0, -0.718082, 0.695959, 7200, 255, 1),
(14940035, 253073, 1494, 0, 0, '12', 0, 0, 1356.288, -258.76, 38.6592, 6.20766, 0, 0, -0.037755, 0.999287, 7200, 255, 1),
(14940036, 253073, 1494, 0, 0, '12', 0, 0, 1359.781, -265.533, 38.6606, 0.94658, 0, 0, 0.455817, 0.890073, 7200, 255, 1),
(14940037, 253073, 1494, 0, 0, '12', 0, 0, 1359.934, -261.097, 38.6602, 0.408709, 0, 0, 0.202935, 0.979192, 7200, 255, 1),
(14940200, 242174, 1220, 7502, 7505, '0', 0, 0, -960.444, 4324.996, 740.158, 0.890117, 0, 0, 0.430511, 0.902586, 300, 255, 1), -- Violet Hold Gate
(15130001, 245006, 1513, 0, 0, '0', 0, 0, -816.53, 4692.83, 939.66, 6.18578, 0, 0, -0.0486794, 0.998814, 300, 255, 1); -- Forge of the Guardian

-- What each quest finds in the hold
DELETE FROM `spawn_group_template` WHERE `groupId` IN (14940, 14941);
INSERT INTO `spawn_group_template` (`groupId`, `groupName`, `groupFlags`) VALUES
(14940, 'The Violet Hold - The Forge of the Guardian (mage)', 4),
(14941, 'The Violet Hold - By Any Means (demon hunter)', 4);

DELETE FROM `spawn_group` WHERE `groupId` IN (14940, 14941);
INSERT INTO `spawn_group` (`groupId`, `spawnType`, `spawnId`) VALUES
(14940, 0, 14940001),
(14940, 0, 14940002),
(14940, 0, 14940003),
(14940, 0, 14940004),
(14940, 0, 14940005),
(14940, 0, 14940006),
(14940, 0, 14940007),
(14940, 0, 14940008),
(14940, 0, 14940009),
(14940, 0, 14940010),
(14940, 0, 14940011),
(14940, 0, 14940012),
(14940, 0, 14940013),
(14940, 0, 14940014),
(14940, 0, 14940015),
(14940, 0, 14940016),
(14940, 0, 14940017),
(14940, 0, 14940018),
(14940, 0, 14940019),
(14940, 0, 14940020),
(14940, 0, 14940021),
(14940, 0, 14940022),
(14940, 0, 14940023),
(14940, 0, 14940024),
(14940, 0, 14940025),
(14940, 0, 14940026),
(14940, 0, 14940027),
(14940, 0, 14940028),
(14940, 0, 14940029),
(14940, 0, 14940030),
(14940, 0, 14940031),
(14940, 0, 14940032),
(14940, 0, 14940033),
(14940, 0, 14940034),
(14940, 0, 14940035),
(14940, 0, 14940036),
(14940, 0, 14940037),
(14940, 0, 14940038),
(14940, 0, 14940039),
(14940, 0, 14940040),
(14940, 0, 14940041),
(14940, 0, 14940042),
(14940, 1, 14940001),
(14940, 1, 14940002),
(14940, 1, 14940003),
(14940, 1, 14940004),
(14940, 1, 14940005),
(14940, 1, 14940006),
(14940, 1, 14940007),
(14940, 1, 14940008),
(14940, 1, 14940009),
(14940, 1, 14940010),
(14940, 1, 14940011),
(14940, 1, 14940012),
(14940, 1, 14940013),
(14940, 1, 14940014),
(14940, 1, 14940015),
(14940, 1, 14940016),
(14940, 1, 14940017),
(14940, 1, 14940018),
(14940, 1, 14940019),
(14940, 1, 14940020),
(14940, 1, 14940021),
(14940, 1, 14940022),
(14940, 1, 14940023),
(14940, 1, 14940024),
(14940, 1, 14940025),
(14940, 1, 14940026),
(14940, 1, 14940027),
(14940, 1, 14940028),
(14940, 1, 14940029),
(14940, 1, 14940030),
(14940, 1, 14940031),
(14940, 1, 14940032),
(14940, 1, 14940033),
(14940, 1, 14940034),
(14940, 1, 14940035),
(14940, 1, 14940036),
(14940, 1, 14940037),
(14941, 0, 12204104),
(14941, 0, 12204105),
(14941, 0, 12204106),
(14941, 0, 12204107);

-- Lines
DELETE FROM `creature_text` WHERE `CreatureID` IN (102700, 102850, 102785);
INSERT INTO `creature_text` (`CreatureID`, `GroupID`, `ID`, `Text`, `Type`, `Language`, `Probability`, `Emote`, `Duration`, `Sound`, `SoundPlayType`, `BroadcastTextId`, `TextRange`, `comment`) VALUES
(102700, 0, 0, 'It seems my fears were well-founded! The dreadlord is already inside. We must hurry!', 12, 0, 100, 603, 0, 0, 0, 120632, 0, 'Meryl Felstorm: at the bridge to the Violet Hold'),
(102850, 0, 0, 'It''s over, dreadlord. Your evil reign ends here!', 12, 0, 100, 0, 0, 0, 0, 105195, 0, 'Meryl Felstorm: before Kathra''natir'),
(102785, 0, 0, 'You are pathetic! Your feeble spells cannot stop me!', 14, 0, 100, 0, 0, 0, 0, 105199, 0, 'Kathra''natir: first battle'),
(102785, 1, 0, 'You will not escape so easily, little mage!', 14, 0, 100, 0, 0, 0, 0, 105202, 0, 'Kathra''natir: the barrier is passed');

DELETE FROM `conversation_template` WHERE `Id` IN (1240, 1247, 1248, 1249, 1255, 1258, 1264, 1281, 1286, 1359, 1418, 1419, 1422, 1423, 1424, 3364);
INSERT INTO `conversation_template` (`Id`, `FirstLineId`, `LastLineEndTime`, `Flags`, `ScriptName`, `VerifiedBuild`) VALUES
(1240, 2923, 10662, 0, '', 0),
(1247, 2943, 5824, 0, '', 0),
(1248, 2944, 3188, 0, '', 0),
(1249, 2945, 6241, 0, '', 0),
(1255, 2959, 5039, 0, '', 0),
(1258, 2975, 23733, 0, '', 0),
(1264, 2982, 10596, 0, '', 0),
(1281, 3002, 32863, 0, '', 0),
(1286, 3016, 10287, 0, '', 0),
(1359, 3137, 4146, 0, '', 0),
(1418, 3231, 12049, 0, '', 0),
(1419, 3232, 4345, 0, '', 0),
(1422, 3235, 6513, 0, '', 0),
(1423, 3236, 5613, 0, '', 0),
(1424, 3237, 6740, 0, '', 0),
(3364, 7069, 28490, 0, '', 0);

-- The speakers of 1258, 1264, 1281 and 3364 are put in by the scripts
DELETE FROM `conversation_actors` WHERE `ConversationId` IN (1240, 1247, 1248, 1249, 1255, 1258, 1264, 1281, 1286, 1359, 1418, 1419, 1422, 1423, 1424, 3364);
INSERT INTO `conversation_actors` (`ConversationId`, `ConversationActorId`, `ConversationActorGuid`, `Idx`, `CreatureId`, `CreatureDisplayInfoId`, `NoActorObject`, `ActivePlayerObject`, `VerifiedBuild`) VALUES
(1240, 51396, 0, 0, 102850, 67760, 1, 0, 0),
(1247, 51396, 0, 0, 102850, 67760, 1, 0, 0),
(1248, 51396, 0, 0, 102850, 67760, 1, 0, 0),
(1249, 51504, 0, 0, 102846, 67816, 1, 0, 0),
(1255, 51396, 14940001, 0, 0, 0, 0, 0, 0),
(1286, 51396, 14940001, 0, 0, 0, 0, 0, 0),
(1359, 51396, 14940001, 0, 0, 0, 0, 0, 0),
(1418, 51467, 14940002, 0, 0, 0, 0, 0, 0),
(1419, 51467, 14940002, 0, 0, 0, 0, 0, 0),
(1422, 51467, 14940002, 0, 0, 0, 0, 0, 0),
(1423, 51467, 0, 0, 102785, 66917, 1, 0, 0),
(1424, 51467, 0, 0, 102785, 66917, 1, 0, 0);

DELETE FROM `conversation_line_template` WHERE `Id` IN (2923, 2924, 2943, 2944, 2945, 2959, 2975, 2976, 2977, 2978, 2982, 3002, 3003, 3004, 3005, 3006, 3007, 3016, 3017, 3137, 3231, 3232, 3235, 3236, 3237, 7069, 7070, 7071, 7079);
INSERT INTO `conversation_line_template` (`Id`, `StartTime`, `UiCameraID`, `ActorIdx`, `Flags`, `VerifiedBuild`) VALUES
(2923, 0, 130, 0, 0, 0),
(2924, 5910, 130, 0, 0, 0),
(2943, 0, 130, 0, 0, 0),
(2944, 0, 130, 0, 0, 0),
(2945, 0, 82, 0, 0, 0),
(2959, 0, 0, 0, 0, 0),
(2975, 0, 0, 0, 1, 0),
(2976, 2438, 0, 1, 1, 0),
(2977, 10566, 0, 1, 0, 0),
(2978, 21181, 0, 0, 1, 0),
(2982, 0, 0, 0, 1, 0),
(3002, 0, 0, 0, 1, 0),
(3003, 8058, 0, 1, 1, 0),
(3004, 15032, 0, 1, 1, 0),
(3005, 21223, 0, 0, 1, 0),
(3006, 24675, 0, 1, 1, 0),
(3007, 31280, 0, 1, 1, 0),
(3016, 0, 0, 0, 0, 0),
(3017, 6360, 0, 0, 0, 0),
(3137, 0, 0, 0, 0, 0),
(3231, 0, 0, 0, 0, 0),
(3232, 0, 0, 0, 0, 0),
(3235, 0, 0, 0, 0, 0),
(3236, 0, 147, 0, 0, 0),
(3237, 0, 147, 0, 0, 0),
(7069, 0, 0, 0, 0, 0),
(7070, 5719, 0, 0, 0, 0),
(7071, 12845, 0, 0, 0, 0),
(7079, 19685, 0, 0, 0, 0);

-- Meryl's two answers are for a mage on the quest
DELETE FROM `conditions` WHERE `SourceTypeOrReferenceId`=15 AND `SourceGroup`=19321;
INSERT INTO `conditions` (`SourceTypeOrReferenceId`, `SourceGroup`, `SourceEntry`, `SourceId`, `ElseGroup`, `ConditionTypeOrReference`, `ConditionTarget`, `ConditionValue1`, `ConditionValue2`, `ConditionValue3`, `NegativeCondition`, `ErrorType`, `ErrorTextId`, `ScriptName`, `Comment`) VALUES
(15, 19321, 1, 0, 0, 47, 0, 41036, 10, 0, 0, 0, 0, '', 'Meryl Felstorm: while The Dreadlord''s Prize is in the log'),
(15, 19321, 2, 0, 0, 47, 0, 41036, 10, 0, 0, 0, 0, '', 'Meryl Felstorm: while The Dreadlord''s Prize is in the log');
