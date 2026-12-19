-- Never Hunt Alone (42185), from Mimiron's workshop to Krasus' Landing: the pad to the gate of Ulduar, the Aerial Command Unit's flight
-- to the Temple of Storms, scenario 1099 there (map 1609: Prustaga's stormriders, Prustaga with Titanstrike's power, Hati's spirit, the
-- rifle) and Huey's flight home.
-- Sources: the client's DB2 data (the spells, the conversations' speakers and order, the quests' objectives and map points);
-- LegionCore 7.3.5's world database of 2020-04-25 (github.com/dufernst/LegionCore-7.3.5, GPL 2.0): the temple's spawns and where
-- everyone appears, factions, models, riders and vehicles, the conversations' line times and speakers, the area triggers' shapes,
-- 211653's and 212077's places, Grif's in Dalaran.
-- A Wowhead recording of the quest (youtube.com/watch?v=7zRh7JGlwag, 24:45-32:00): the way out through the gate, the riders who fight on,
-- the speech after the rifle is taken.
-- Changed from LegionCore: its pad goes straight to the temple; this one goes to Ulduar's gate, where the quest's map points put the Image
-- of Mimiron and the Aerial Command Unit. Estimated: 211584's and 211593's places (no source has them), the pad's outside, the Image's
-- in the temple.

DELETE FROM `instance_template` WHERE `map`=1609;
INSERT INTO `instance_template` (`map`, `parent`, `script`) VALUES (1609, 0, 'instance_temple_of_storms');
DELETE FROM `scenarios` WHERE `map`=1609;
INSERT INTO `scenarios` (`map`, `difficulty`, `scenario_A`, `scenario_H`) VALUES (1609, 12, 1099, 1099);

DELETE FROM `gameobject_template` WHERE `entry` IN (249810, 249812);
INSERT INTO `gameobject_template` (`entry`, `type`, `displayId`, `name`, `IconName`, `castBarCaption`, `unk1`, `size`, `Data0`, `Data3`, `Data14`, `Data17`, `Data31`, `AIName`, `ScriptName`, `VerifiedBuild`) VALUES
(249810, 5, 8238, 'Thorim''s Throne', '', '', '', 12, 0, 1, 0, 0, 0, '', '', 0),
(249812, 3, 9806, 'Titanstrike', 'questinteract', 'Wielding', '', 3, 43, 1, 107711, 40038, 1, '', 'go_titanstrike', 0);
DELETE FROM `gameobject_template_addon` WHERE `entry` IN (249810, 249812);
INSERT INTO `gameobject_template_addon` (`entry`, `faction`, `flags`) VALUES
(249810, 0, 32),
(249812, 0, 2097152);

DELETE FROM `gameobject` WHERE `guid` BETWEEN 16090001 AND 16090001;
INSERT INTO `gameobject` (`guid`, `id`, `map`, `zoneId`, `areaId`, `spawnDifficulties`, `PhaseId`, `PhaseGroup`, `position_x`, `position_y`, `position_z`, `orientation`, `rotation0`, `rotation1`, `rotation2`, `rotation3`, `spawntimesecs`, `animprogress`, `state`, `VerifiedBuild`) VALUES
(16090001, 249810, 1609, 0, 0, '12', 0, 0, 7453.8, -535.555, 1896.85, 3.01941, 0, 0, 0.998135, 0.061053, 7200, 255, 1, 0);
DELETE FROM `gameobject` WHERE `guid` BETWEEN 15790101 AND 15790101;
INSERT INTO `gameobject` (`guid`, `id`, `map`, `zoneId`, `areaId`, `spawnDifficulties`, `PhaseId`, `PhaseGroup`, `position_x`, `position_y`, `position_z`, `orientation`, `rotation0`, `rotation1`, `rotation2`, `rotation3`, `spawntimesecs`, `animprogress`, `state`, `VerifiedBuild`) VALUES
(15790101, 249788, 571, 0, 0, '0', 0, 0, 9341, -1131, 1245.15, 3.12676, 0, 0, 0.999972, 0.007416, 7200, 255, 1, 0);

DELETE FROM `creature` WHERE `guid` IN (16090001, 16090002, 16090003, 16090004, 16090005, 16090006, 16090007, 16090008, 16090009, 16090010, 16090011, 16090012, 16090013, 16090014, 16090015, 16090016, 16090017, 16090018, 16090019, 16090020, 16090021, 16090022, 16090023, 16090024, 15790010, 15790011, 15790012);
INSERT INTO `creature` (`guid`, `id`, `map`, `zoneId`, `areaId`, `spawnDifficulties`, `PhaseId`, `PhaseGroup`, `modelid`, `equipment_id`, `position_x`, `position_y`, `position_z`, `orientation`, `spawntimesecs`, `wander_distance`, `currentwaypoint`, `MovementType`, `npcflag`, `unit_flags`, `unit_flags2`, `unit_flags3`, `VerifiedBuild`) VALUES
(16090001, 106715, 1609, 0, 0, '12', 0, 0, 0, 1, 7384.04, -550.964, 1897.58, 0.311237, 86400, 0, 0, 0, NULL, NULL, NULL, NULL, 0),
(16090002, 106714, 1609, 0, 0, '12', 0, 0, 0, 1, 7449.97, -535.292, 1896.93, 3.01942, 86400, 0, 0, 0, NULL, NULL, NULL, NULL, 0),
(16090003, 103154, 1609, 0, 0, '12', 0, 0, 0, 0, 7442.67, -542.972, 1896.93, 3.02107, 86400, 0, 0, 0, NULL, NULL, NULL, NULL, 0),
(16090004, 106724, 1609, 0, 0, '12', 0, 0, 0, 0, 7535.6, -486.301, 1905.36, 0, 86400, 0, 0, 0, NULL, NULL, NULL, NULL, 0),
(16090005, 106724, 1609, 0, 0, '12', 0, 0, 0, 0, 7454.08, -413.75, 1908.98, 0, 86400, 0, 0, 0, NULL, NULL, NULL, NULL, 0),
(16090006, 106724, 1609, 0, 0, '12', 0, 0, 0, 0, 7352.88, -454.669, 1908.55, 0, 86400, 0, 0, 0, NULL, NULL, NULL, NULL, 0),
(16090007, 106724, 1609, 0, 0, '12', 0, 0, 0, 0, 7508.69, -445.586, 1922.21, 0, 86400, 0, 0, 0, NULL, NULL, NULL, NULL, 0),
(16090008, 106724, 1609, 0, 0, '12', 0, 0, 0, 0, 7516.02, -447.79, 1905.62, 0, 86400, 0, 0, 0, NULL, NULL, NULL, NULL, 0),
(16090009, 106724, 1609, 0, 0, '12', 0, 0, 0, 0, 7392.54, -419.902, 1904.31, 0, 86400, 0, 0, 0, NULL, NULL, NULL, NULL, 0),
(16090010, 106724, 1609, 0, 0, '12', 0, 0, 0, 0, 7327.5, -516.88, 1910.15, 0, 86400, 0, 0, 0, NULL, NULL, NULL, NULL, 0),
(16090011, 106724, 1609, 0, 0, '12', 0, 0, 0, 0, 7327.91, -552.308, 1914.88, 0, 86400, 0, 0, 0, NULL, NULL, NULL, NULL, 0),
(16090012, 106724, 1609, 0, 0, '12', 0, 0, 0, 0, 7541.35, -511.4, 1905.02, 0, 86400, 0, 0, 0, NULL, NULL, NULL, NULL, 0),
(16090013, 106724, 1609, 0, 0, '12', 0, 0, 0, 0, 7402.75, -648.242, 1906.56, 0, 86400, 0, 0, 0, NULL, NULL, NULL, NULL, 0),
(16090014, 106724, 1609, 0, 0, '12', 0, 0, 0, 0, 7455.05, -409.441, 1921.04, 0, 86400, 0, 0, 0, NULL, NULL, NULL, NULL, 0),
(16090015, 106724, 1609, 0, 0, '12', 0, 0, 0, 0, 7415.72, -635.063, 1907.18, 0, 86400, 0, 0, 0, NULL, NULL, NULL, NULL, 0),
(16090016, 106724, 1609, 0, 0, '12', 0, 0, 0, 0, 7537.76, -566.283, 1912.61, 0, 86400, 0, 0, 0, NULL, NULL, NULL, NULL, 0),
(16090017, 106724, 1609, 0, 0, '12', 0, 0, 0, 0, 7527.43, -580.219, 1914.72, 0, 86400, 0, 0, 0, NULL, NULL, NULL, NULL, 0),
(16090018, 106724, 1609, 0, 0, '12', 0, 0, 0, 0, 7347.68, -459.826, 1898.79, 0, 86400, 0, 0, 0, NULL, NULL, NULL, NULL, 0),
(16090019, 106724, 1609, 0, 0, '12', 0, 0, 0, 0, 7332.26, -588.879, 1904.14, 0, 86400, 0, 0, 0, NULL, NULL, NULL, NULL, 0),
(16090020, 106724, 1609, 0, 0, '12', 0, 0, 0, 0, 7345.97, -608.251, 1915.07, 0, 86400, 0, 0, 0, NULL, NULL, NULL, NULL, 0),
(16090021, 106724, 1609, 0, 0, '12', 0, 0, 0, 0, 7468.74, -621.377, 1921.48, 0, 86400, 0, 0, 0, NULL, NULL, NULL, NULL, 0),
(16090022, 106724, 1609, 0, 0, '12', 0, 0, 0, 0, 7514.85, -587.208, 1905.76, 0, 86400, 0, 0, 0, NULL, NULL, NULL, NULL, 0),
(16090023, 106724, 1609, 0, 0, '12', 0, 0, 0, 0, 7500.96, -611.804, 1923.58, 0, 86400, 0, 0, 0, NULL, NULL, NULL, NULL, 0),
(16090024, 106724, 1609, 0, 0, '12', 0, 0, 0, 0, 7387.01, -419.878, 1908.98, 0, 86400, 0, 0, 0, NULL, NULL, NULL, NULL, 0),
(15790010, 106678, 571, 0, 0, '0', 0, 0, 0, 0, 9325, -1124, 1245.2, 3.12676, 86400, 0, 0, 0, NULL, NULL, NULL, NULL, 0),
(15790011, 106557, 571, 0, 0, '0', 0, 0, 0, 0, 9337, -1131, 1245.2, 1.7, 86400, 0, 0, 0, NULL, NULL, NULL, NULL, 0),
(15790012, 106879, 1220, 0, 0, '0', 0, 0, 0, 0, -819.589, 4299.66, 746.369, 4.19822, 86400, 0, 0, 0, NULL, NULL, NULL, NULL, 0);

UPDATE `creature_template` SET `npcflag`=16777216, `unit_flags`=768 WHERE `entry` IN (106678, 106854);
UPDATE `creature_template` SET `unit_flags`=512, `VehicleId`=4745, `ScriptName`='npc_aerial_command_unit_ridden' WHERE `entry`=106677;
UPDATE `creature_template` SET `unit_flags`=512, `VehicleId`=4732, `ScriptName`='npc_huey_never_hunt_alone' WHERE `entry`=106866;
UPDATE `creature_template` SET `ScriptName`='npc_image_of_mimiron_at_ulduar' WHERE `entry`=106557;
UPDATE `creature_template` SET `faction`=2804, `ScriptName`='npc_temple_of_storms_ally' WHERE `entry` IN (106714, 106715);
UPDATE `creature_template` SET `faction`=2804, `ScriptName`='npc_hati_temple_of_storms' WHERE `entry`=103154;
UPDATE `creature_template` SET `faction`=14, `unit_flags`=768, `VehicleId`=4747, `ScriptName`='npc_thunderous_proto_drake_circling' WHERE `entry`=106724;
UPDATE `creature_template` SET `faction`=14, `unit_flags`=768 WHERE `entry`=106725;
UPDATE `creature_template` SET `faction`=14, `VehicleId`=4753, `ScriptName`='npc_thunderous_proto_drake' WHERE `entry` IN (106736, 106738);
UPDATE `creature_template` SET `faction`=14, `ScriptName`='npc_prustagas_stormrider' WHERE `entry` IN (106735, 106737);
UPDATE `creature_template` SET `unit_class`=8 WHERE `entry`=106737;
UPDATE `creature_template` SET `faction`=14, `unit_flags`=768, `ScriptName`='npc_prustaga_temple_of_storms' WHERE `entry`=106730;
UPDATE `creature_template` SET `unit_flags`=256 WHERE `entry`=106745;
UPDATE `creature_template_difficulty` SET `MinLevel`=110, `MaxLevel`=110, `LevelScalingMin`=98, `LevelScalingMax`=110
WHERE `DifficultyID`=0 AND `Entry` IN (103154, 106557, 106677, 106678, 106679, 106713, 106714, 106715, 106724, 106725, 106730, 106735, 106736, 106737, 106738, 106745, 106854, 106864, 106866, 106879);
UPDATE `creature_template_difficulty` SET `HealthModifier`=1.5 WHERE `DifficultyID`=0 AND `Entry` IN (106735, 106736);
DELETE FROM `creature_equip_template` WHERE `CreatureID` IN (106714, 106715, 106725, 106735, 106737);
INSERT INTO `creature_equip_template` (`CreatureID`, `ID`, `ItemID1`, `ItemID2`, `ItemID3`, `VerifiedBuild`) VALUES
(106714, 1, 45900, 0, 0, 0),
(106715, 1, 0, 0, 120060, 0),
(106725, 1, 126484, 0, 0, 0),
(106735, 1, 126484, 0, 0, 0),
(106737, 1, 108956, 0, 0, 0);
-- Titanstrike's barrier
DELETE FROM `creature_template_addon` WHERE `entry`=106745;
INSERT INTO `creature_template_addon` (`entry`, `auras`) VALUES (106745, '210993');

-- The riders: a Raging Stormrider on each of the first two drakes, a Fervent Stormcaller on each of the next two
DELETE FROM `vehicle_template_accessory` WHERE `entry` IN (106724, 106736, 106738);
INSERT INTO `vehicle_template_accessory` (`entry`, `accessory_entry`, `seat_id`, `minion`, `description`, `summontype`, `summontimer`) VALUES
(106724, 106725, 1, 1, 'Thunderous Proto-Drake - Raging Stormrider', 8, 0),
(106736, 106735, 1, 0, 'Thunderous Proto-Drake - Raging Stormrider', 8, 0),
(106738, 106737, 1, 0, 'Thunderous Proto-Drake - Fervent Stormcaller', 8, 0);
DELETE FROM `npc_spellclick_spells` WHERE `npc_entry` IN (106678, 106724, 106736, 106738, 106854, 103154);
INSERT INTO `npc_spellclick_spells` (`npc_entry`, `spell_id`, `cast_flags`, `user_type`) VALUES
(106678, 211623, 1, 0), (106724, 46598, 1, 0), (106736, 46598, 1, 0), (106738, 46598, 1, 0), (106854, 212060, 1, 0), (103154, 211967, 1, 0);

DELETE FROM `conditions` WHERE (`SourceTypeOrReferenceId`=13 AND `SourceEntry` IN (211623, 211739, 212060, 208447)) OR (`SourceTypeOrReferenceId`=18 AND `SourceGroup`=106678)
    OR (`SourceTypeOrReferenceId`=32 AND ((`SourceGroup`=3 AND `SourceEntry` IN (106557, 106678, 106879)) OR (`SourceGroup`=5 AND `SourceEntry`=249788)));
INSERT INTO `conditions` (`SourceTypeOrReferenceId`, `SourceGroup`, `SourceEntry`, `SourceId`, `ElseGroup`, `ConditionTypeOrReference`, `ConditionTarget`, `ConditionValue1`, `ConditionValue2`, `ConditionValue3`, `NegativeCondition`, `Comment`) VALUES
(32, 3, 106557, 0, 0, 47, 0, 41574, 66, 0, 0, 'Image of Mimiron outside Ulduar - seen once Titanstrike is tracked down'),
(32, 3, 106557, 0, 0, 47, 0, 42185, 9, 0, 0, 'Image of Mimiron outside Ulduar - and until Never Hunt Alone is done'),
(32, 5, 249788, 0, 0, 47, 0, 41574, 66, 0, 0, 'Teleportation Pad to the workshop - seen once Titanstrike is tracked down'),
(32, 5, 249788, 0, 0, 47, 0, 42185, 9, 0, 0, 'Teleportation Pad to the workshop - and until Never Hunt Alone is done'),
(32, 3, 106678, 0, 0, 47, 0, 42185, 8, 0, 0, 'Aerial Command Unit outside Ulduar - seen with Never Hunt Alone in progress'),
(32, 3, 106879, 0, 0, 47, 0, 42185, 66, 0, 0, 'Grif Wildheart (Krasus'' Landing) - seen once Titanstrike is recovered'),
(18, 106678, 211623, 0, 0, 47, 0, 42185, 8, 0, 0, 'Aerial Command Unit - Never Hunt Alone in progress'),
(13, 1, 211623, 0, 0, 31, 0, 3, 106678, 0, 0, 'Fly to Temple of Storms: the ridden unit appears at the one that was clicked'),
(13, 1, 212060, 0, 0, 31, 0, 3, 106854, 0, 0, 'Fly to Dalaran: the ridden Huey appears at the one that was clicked'),
(13, 1, 211739, 0, 0, 31, 0, 3, 106745, 0, 0, 'Titanic Ascension - Titanstrike'),
(13, 1, 208447, 0, 0, 31, 0, 4, 0, 0, 0, 'Earthquake Camera Shake 10s - players');

-- 211584 the workshop's pad, 211593 the pad back to it (both estimated), 211653 the Aerial Command Unit, 212077 Huey (LegionCore)
DELETE FROM `spell_target_position` WHERE `ID` IN (211584, 211593, 211653, 212077);
INSERT INTO `spell_target_position` (`ID`, `EffectIndex`, `OrderIndex`, `MapID`, `PositionX`, `PositionY`, `PositionZ`, `Orientation`, `VerifiedBuild`) VALUES
(211584, 0, 0, 571, 9338, -1124, 1245.15, 3.12676, 0),
(211593, 0, 0, 1579, 2678.5, 2569.29, 364.4, 6.26591, 0),
(211653, 0, 0, 1609, 7383.17, -548.17, 1897.5, 0.160919, 0),
(212077, 0, 0, 1220, -797.17, 4182.18, 757.72, 2.06891, 0);
DELETE FROM `spell_script_names` WHERE `spell_id` IN (211653, 211967, 212010);
INSERT INTO `spell_script_names` (`spell_id`, `ScriptName`) VALUES
(211653, 'spell_hunter_fly_to_temple_of_storms'),
(211967, 'spell_hunter_bind_spirit'),
(212010, 'spell_hunter_wield_titanstrike');

-- Prustaga's Lightning Whip leaves a bolt on the floor that burns whoever stands on it; her Stormborn marks circles where lightning falls
DELETE FROM `areatrigger_template` WHERE `Id` IN (6937, 6938) AND `IsCustom`=0;
INSERT INTO `areatrigger_template` (`Id`, `IsCustom`, `Flags`, `VerifiedBuild`) VALUES (6937, 0, 0, 0), (6938, 0, 0, 0);
DELETE FROM `areatrigger_create_properties` WHERE `Id` IN (6937, 6938) AND `IsCustom`=0;
INSERT INTO `areatrigger_create_properties` (`Id`, `IsCustom`, `AreaTriggerId`, `IsAreatriggerCustom`, `Flags`, `AnimId`, `SpellForVisuals`, `Shape`, `ShapeData0`, `ShapeData1`, `ScriptName`, `VerifiedBuild`) VALUES
(6937, 0, 6937, 0, 0, -1, NULL, 3, 1.2, 1.2, '', 0),
(6938, 0, 6938, 0, 0, -1, NULL, 0, 8, 8, 'at_prustaga_stormborn', 0);
DELETE FROM `areatrigger_template_actions` WHERE `AreaTriggerId`=6937 AND `IsCustom`=0;
INSERT INTO `areatrigger_template_actions` (`AreaTriggerId`, `IsCustom`, `ActionType`, `ActionParam`, `TargetType`) VALUES (6937, 0, 1, 212016, 2);
DELETE FROM `areatrigger_create_properties_polygon_vertex` WHERE `AreaTriggerCreatePropertiesId`=6937 AND `IsCustom`=0;
INSERT INTO `areatrigger_create_properties_polygon_vertex` (`AreaTriggerCreatePropertiesId`, `IsCustom`, `Idx`, `VerticeX`, `VerticeY`, `VerticeTargetX`, `VerticeTargetY`, `VerifiedBuild`) VALUES
(6937, 0, 0, 2.87744, -1.19263, NULL, NULL, 0), (6937, 0, 1, 4.2749, 0.385498, NULL, NULL, 0), (6937, 0, 2, 7.0415, -0.614502, NULL, NULL, 0), (6937, 0, 3, 8.35986, -2.55737, NULL, NULL, 0),
(6937, 0, 4, 10.0273, -2.46533, NULL, NULL, 0), (6937, 0, 5, 10.4321, -3.27075, NULL, NULL, 0), (6937, 0, 6, 12.0474, -5.15894, NULL, NULL, 0), (6937, 0, 7, 11.2905, -2.87329, NULL, NULL, 0),
(6937, 0, 8, 10.4053, -0.860107, NULL, NULL, 0), (6937, 0, 9, 9.95117, -1.33496, NULL, NULL, 0), (6937, 0, 10, 9.0415, -1.43042, NULL, NULL, 0), (6937, 0, 11, 8.58594, 0.079834, NULL, NULL, 0),
(6937, 0, 12, 10.8843, 1.39502, NULL, NULL, 0), (6937, 0, 13, 13.103, -1.02783, NULL, NULL, 0), (6937, 0, 14, 13.0293, -4.18579, NULL, NULL, 0), (6937, 0, 15, 13.9355, -4.43921, NULL, NULL, 0),
(6937, 0, 16, 15.6719, -7.17456, NULL, NULL, 0), (6937, 0, 17, 18.5225, -7.98511, NULL, NULL, 0), (6937, 0, 18, 18.8774, -8.86621, NULL, NULL, 0), (6937, 0, 19, 18.73, -9.85156, NULL, NULL, 0),
(6937, 0, 20, 21.25, -12.032, NULL, NULL, 0), (6937, 0, 21, 21.8125, -11.5513, NULL, NULL, 0), (6937, 0, 22, 23.9912, -11.4627, NULL, NULL, 0), (6937, 0, 23, 29.0996, -13.8975, NULL, NULL, 0),
(6937, 0, 24, 23.9409, -10.2976, NULL, NULL, 0), (6937, 0, 25, 21.3618, -10.4497, NULL, NULL, 0), (6937, 0, 26, 19.8359, -9.32642, NULL, NULL, 0), (6937, 0, 27, 19.5024, -7.05371, NULL, NULL, 0),
(6937, 0, 28, 15.8672, -5.87842, NULL, NULL, 0), (6937, 0, 29, 16.189, -5.10767, NULL, NULL, 0), (6937, 0, 30, 14.3306, -3.35596, NULL, NULL, 0), (6937, 0, 31, 14.3887, -0.453125, NULL, NULL, 0),
(6937, 0, 32, 17.1465, 0.0720215, NULL, NULL, 0), (6937, 0, 33, 20.1475, -0.626709, NULL, NULL, 0), (6937, 0, 34, 22.7031, -2.83496, NULL, NULL, 0), (6937, 0, 35, 25.0327, -2.76465, NULL, NULL, 0),
(6937, 0, 36, 26.5269, -3.93921, NULL, NULL, 0), (6937, 0, 37, 27.4019, -6.12671, NULL, NULL, 0), (6937, 0, 38, 27.8203, -8.00171, NULL, NULL, 0), (6937, 0, 39, 31.4981, -12.2917, NULL, NULL, 0),
(6937, 0, 40, 34.5146, -13.7873, NULL, NULL, 0), (6937, 0, 41, 36.3052, -13.6128, NULL, NULL, 0), (6937, 0, 42, 37.3159, -16.2742, NULL, NULL, 0), (6937, 0, 43, 39.1255, -19.2622, NULL, NULL, 0),
(6937, 0, 44, 41.082, -19.282, NULL, NULL, 0), (6937, 0, 45, 43.1299, -22.7022, NULL, NULL, 0), (6937, 0, 46, 50.1274, -23.3733, NULL, NULL, 0), (6937, 0, 47, 52.6377, -25.1841, NULL, NULL, 0),
(6937, 0, 48, 54.5664, -24.9287, NULL, NULL, 0), (6937, 0, 49, 57.0752, -27.0044, NULL, NULL, 0), (6937, 0, 50, 57.5928, -27.7205, NULL, NULL, 0), (6937, 0, 51, 58.1255, -27.3611, NULL, NULL, 0),
(6937, 0, 52, 62.0962, -27.2048, NULL, NULL, 0), (6937, 0, 53, 65.7559, -24.5278, NULL, NULL, 0), (6937, 0, 54, 61.1597, -26.1753, NULL, NULL, 0), (6937, 0, 55, 58.1133, -26.1301, NULL, NULL, 0),
(6937, 0, 56, 54.8027, -23.6631, NULL, NULL, 0), (6937, 0, 57, 52.814, -23.7048, NULL, NULL, 0), (6937, 0, 58, 51.6396, -22.9653, NULL, NULL, 0), (6937, 0, 59, 52.5371, -22.1077, NULL, NULL, 0),
(6937, 0, 60, 56.2871, -20.782, NULL, NULL, 0), (6937, 0, 61, 60.8086, -20.5391, NULL, NULL, 0), (6937, 0, 62, 56.1221, -19.4089, NULL, NULL, 0), (6937, 0, 63, 52.4258, -20.3757, NULL, NULL, 0),
(6937, 0, 64, 50.2559, -22.196, NULL, NULL, 0), (6937, 0, 65, 43.5581, -21.573, NULL, NULL, 0), (6937, 0, 66, 41.8731, -18.1865, NULL, NULL, 0), (6937, 0, 67, 39.8628, -17.5408, NULL, NULL, 0),
(6937, 0, 68, 37.0171, -12.342, NULL, NULL, 0), (6937, 0, 69, 34.0806, -12.5659, NULL, NULL, 0), (6937, 0, 70, 31.8149, -11.3611, NULL, NULL, 0), (6937, 0, 71, 28.5181, -7.19092, NULL, NULL, 0),
(6937, 0, 72, 28.2656, -5.427, NULL, NULL, 0), (6937, 0, 73, 27.229, -3.3064, NULL, NULL, 0), (6937, 0, 74, 24.6021, -1.89233, NULL, NULL, 0), (6937, 0, 75, 31.1953, 0.41919, NULL, NULL, 0),
(6937, 0, 76, 33.5249, -2.22559, NULL, NULL, 0), (6937, 0, 77, 36.709, -2.92358, NULL, NULL, 0), (6937, 0, 78, 39.5786, -5.26904, NULL, NULL, 0), (6937, 0, 79, 39.7612, -4.61792, NULL, NULL, 0),
(6937, 0, 80, 42.0586, -3.98267, NULL, NULL, 0), (6937, 0, 81, 45.4175, -6.2605, NULL, NULL, 0), (6937, 0, 82, 51.4834, -11.7144, NULL, NULL, 0), (6937, 0, 83, 52.7114, -10.7412, NULL, NULL, 0),
(6937, 0, 84, 56.3774, -9.39404, NULL, NULL, 0), (6937, 0, 85, 57.519, -9.7605, NULL, NULL, 0), (6937, 0, 86, 57.6543, -12.4131, NULL, NULL, 0), (6937, 0, 87, 63.1274, -14.3811, NULL, NULL, 0),
(6937, 0, 88, 58.6021, -10.9331, NULL, NULL, 0), (6937, 0, 89, 59.0537, -9.1355, NULL, NULL, 0), (6937, 0, 90, 56.2002, -8.20923, NULL, NULL, 0), (6937, 0, 91, 51.6953, -9.83667, NULL, NULL, 0),
(6937, 0, 92, 47.1421, -6.02246, NULL, NULL, 0), (6937, 0, 93, 48.668, -5.6709, NULL, NULL, 0), (6937, 0, 94, 50.4253, -6.87231, NULL, NULL, 0), (6937, 0, 95, 55.8999, -5.51392, NULL, NULL, 0),
(6937, 0, 96, 50.6953, -5.60498, NULL, NULL, 0), (6937, 0, 97, 49.0596, -4.11792, NULL, NULL, 0), (6937, 0, 98, 45.4053, -5.20483, NULL, NULL, 0), (6937, 0, 99, 42.2148, -2.28809, NULL, NULL, 0),
(6937, 0, 100, 39.4356, -3.46704, NULL, NULL, 0), (6937, 0, 101, 37.9736, -2.00342, NULL, NULL, 0), (6937, 0, 102, 41.1108, 0.00170898, NULL, NULL, 0), (6937, 0, 103, 41.6553, 1.54175, NULL, NULL, 0),
(6937, 0, 104, 43.5303, 2.95923, NULL, NULL, 0), (6937, 0, 105, 45.8599, 3.052, NULL, NULL, 0), (6937, 0, 106, 48.3564, 1.09546, NULL, NULL, 0), (6937, 0, 107, 49.1152, 1.55029, NULL, NULL, 0),
(6937, 0, 108, 51.5337, 0.616455, NULL, NULL, 0), (6937, 0, 109, 52.5703, 0.986084, NULL, NULL, 0), (6937, 0, 110, 59.2671, 0.993896, NULL, NULL, 0), (6937, 0, 111, 61.3408, -2.54175, NULL, NULL, 0),
(6937, 0, 112, 65.0649, -4.17358, NULL, NULL, 0), (6937, 0, 113, 67.0659, -6.46265, NULL, NULL, 0), (6937, 0, 114, 66.853, -11.6614, NULL, NULL, 0), (6937, 0, 115, 65.6187, -12.2378, NULL, NULL, 0),
(6937, 0, 116, 65.5664, -15.4497, NULL, NULL, 0), (6937, 0, 117, 66.4175, -15.4531, NULL, NULL, 0), (6937, 0, 118, 69.9141, -17.1702, NULL, NULL, 0), (6937, 0, 119, 71.7378, -17.2395, NULL, NULL, 0),
(6937, 0, 120, 67.4033, -14.3298, NULL, NULL, 0), (6937, 0, 121, 67.3271, -12.5051, NULL, NULL, 0), (6937, 0, 122, 68.7393, -11.9131, NULL, NULL, 0), (6937, 0, 123, 68.5928, -10.3074, NULL, NULL, 0),
(6937, 0, 124, 68.0938, -5.55737, NULL, NULL, 0), (6937, 0, 125, 65.7769, -3.17358, NULL, NULL, 0), (6937, 0, 126, 65.459, -2.19092, NULL, NULL, 0), (6937, 0, 127, 64.6733, -2.41138, NULL, NULL, 0),
(6937, 0, 128, 62.1431, -1.39233, NULL, NULL, 0), (6937, 0, 129, 60.3931, 1.52856, NULL, NULL, 0), (6937, 0, 130, 62.3789, 3.1875, NULL, NULL, 0), (6937, 0, 131, 63.6621, 5.99048, NULL, NULL, 0),
(6937, 0, 132, 67.0874, 8.84375, NULL, NULL, 0), (6937, 0, 133, 68.4834, 8.28296, NULL, NULL, 0), (6937, 0, 134, 70.3989, 8.22583, NULL, NULL, 0), (6937, 0, 135, 72.2734, 8.08154, NULL, NULL, 0),
(6937, 0, 136, 73.3618, 9.01221, NULL, NULL, 0), (6937, 0, 137, 74.9121, 8.92529, NULL, NULL, 0), (6937, 0, 138, 74.98, 9.9314, NULL, NULL, 0), (6937, 0, 139, 77.3784, 14.3135, NULL, NULL, 0),
(6937, 0, 140, 75.5381, 13.4983, NULL, NULL, 0), (6937, 0, 141, 73.7524, 10.2014, NULL, NULL, 0), (6937, 0, 142, 72.919, 9.91577, NULL, NULL, 0), (6937, 0, 143, 71.6577, 9.3186, NULL, NULL, 0),
(6937, 0, 144, 69.3662, 9.46362, NULL, NULL, 0), (6937, 0, 145, 68.0425, 10.1545, NULL, NULL, 0), (6937, 0, 146, 68.0059, 11.4175, NULL, NULL, 0), (6937, 0, 147, 67.6299, 12.3315, NULL, NULL, 0),
(6937, 0, 148, 67.8462, 14.0696, NULL, NULL, 0), (6937, 0, 149, 70.669, 15.5635, NULL, NULL, 0), (6937, 0, 150, 71.6484, 18.0903, NULL, NULL, 0), (6937, 0, 151, 70.354, 16.533, NULL, NULL, 0),
(6937, 0, 152, 66.8516, 14.9636, NULL, NULL, 0), (6937, 0, 153, 66.5752, 11.4644, NULL, NULL, 0), (6937, 0, 154, 67.0303, 11.0747, NULL, NULL, 0), (6937, 0, 155, 66.5771, 9.83154, NULL, NULL, 0),
(6937, 0, 156, 65.0459, 7.99658, NULL, NULL, 0), (6937, 0, 157, 62.6299, 6.80029, NULL, NULL, 0), (6937, 0, 158, 61.7847, 4.18921, NULL, NULL, 0), (6937, 0, 159, 59.5273, 2.55298, NULL, NULL, 0),
(6937, 0, 160, 54.8955, 2.34546, NULL, NULL, 0), (6937, 0, 161, 51.0859, 2.38379, NULL, NULL, 0), (6937, 0, 162, 49.9311, 3.40894, NULL, NULL, 0), (6937, 0, 163, 48.4311, 2.60938, NULL, NULL, 0),
(6937, 0, 164, 47.3428, 3.76904, NULL, NULL, 0), (6937, 0, 165, 46.2222, 4.35938, NULL, NULL, 0), (6937, 0, 166, 43.9624, 4.20142, NULL, NULL, 0), (6937, 0, 167, 43.0039, 4.4375, NULL, NULL, 0),
(6937, 0, 168, 40.8521, 2.27441, NULL, NULL, 0), (6937, 0, 169, 40.3252, 1.15967, NULL, NULL, 0), (6937, 0, 170, 38.4868, -0.522461, NULL, NULL, 0), (6937, 0, 171, 36.3286, -1.6023, NULL, NULL, 0),
(6937, 0, 172, 34.5527, -0.988769, NULL, NULL, 0), (6937, 0, 173, 32.3394, 1.03052, NULL, NULL, 0), (6937, 0, 174, 35.5561, 3.33691, NULL, NULL, 0), (6937, 0, 175, 35.7002, 4.17529, NULL, NULL, 0),
(6937, 0, 176, 36.7446, 8.26221, NULL, NULL, 0), (6937, 0, 177, 37.1846, 10.0034, NULL, NULL, 0), (6937, 0, 178, 39.4922, 11.4548, NULL, NULL, 0), (6937, 0, 179, 40.5606, 13.7344, NULL, NULL, 0),
(6937, 0, 180, 42.7715, 15.9966, NULL, NULL, 0), (6937, 0, 181, 46.7827, 16.6926, NULL, NULL, 0), (6937, 0, 182, 46.2065, 21.0486, NULL, NULL, 0), (6937, 0, 183, 47.813, 22.2734, NULL, NULL, 0),
(6937, 0, 184, 49.5317, 23.1067, NULL, NULL, 0), (6937, 0, 185, 52.9678, 21.783, NULL, NULL, 0), (6937, 0, 186, 54.9961, 21.875, NULL, NULL, 0), (6937, 0, 187, 56.7949, 20.5747, NULL, NULL, 0),
(6937, 0, 188, 57.2427, 21.0686, NULL, NULL, 0), (6937, 0, 189, 61.8633, 22.5955, NULL, NULL, 0), (6937, 0, 190, 62.8643, 22.0173, NULL, NULL, 0), (6937, 0, 191, 66.6465, 29.6685, NULL, NULL, 0),
(6937, 0, 192, 63.8921, 25.9565, NULL, NULL, 0), (6937, 0, 193, 62.7334, 23.448, NULL, NULL, 0), (6937, 0, 194, 61.8677, 23.9167, NULL, NULL, 0), (6937, 0, 195, 56.9512, 22.0244, NULL, NULL, 0),
(6937, 0, 196, 55.5908, 22.8394, NULL, NULL, 0), (6937, 0, 197, 54.0606, 22.8386, NULL, NULL, 0), (6937, 0, 198, 54.8633, 23.4619, NULL, NULL, 0), (6937, 0, 199, 56.0049, 25.0461, NULL, NULL, 0),
(6937, 0, 200, 57.1509, 27.1423, NULL, NULL, 0), (6937, 0, 201, 59.9277, 29.5478, NULL, NULL, 0), (6937, 0, 202, 56.1377, 27.6189, NULL, NULL, 0), (6937, 0, 203, 55.2134, 25.0955, NULL, NULL, 0),
(6937, 0, 204, 53.0352, 23.2883, NULL, NULL, 0), (6937, 0, 205, 51.9878, 23.4114, NULL, NULL, 0), (6937, 0, 206, 49.7402, 24.7361, NULL, NULL, 0), (6937, 0, 207, 45.0986, 22.052, NULL, NULL, 0),
(6937, 0, 208, 45.707, 20.7205, NULL, NULL, 0), (6937, 0, 209, 45.9287, 17.6311, NULL, NULL, 0), (6937, 0, 210, 42.0317, 17.177, NULL, NULL, 0), (6937, 0, 211, 40.8999, 15.9817, NULL, NULL, 0),
(6937, 0, 212, 40.9946, 17.1033, NULL, NULL, 0), (6937, 0, 213, 40.3472, 18.1025, NULL, NULL, 0), (6937, 0, 214, 40.4243, 19.1641, NULL, NULL, 0), (6937, 0, 215, 41.7559, 19.4375, NULL, NULL, 0),
(6937, 0, 216, 41.9502, 20.3403, NULL, NULL, 0), (6937, 0, 217, 43.9609, 23.4888, NULL, NULL, 0), (6937, 0, 218, 42.4311, 22.7317, NULL, NULL, 0), (6937, 0, 219, 40.5195, 20.4619, NULL, NULL, 0),
(6937, 0, 220, 39.2266, 20.4236, NULL, NULL, 0), (6937, 0, 221, 39.2646, 19.4114, NULL, NULL, 0), (6937, 0, 222, 39.1519, 17.4783, NULL, NULL, 0), (6937, 0, 223, 40.0391, 16.3508, NULL, NULL, 0),
(6937, 0, 224, 39.6978, 13.29, NULL, NULL, 0), (6937, 0, 225, 39.0039, 12.4446, NULL, NULL, 0), (6937, 0, 226, 36.0112, 11.2666, NULL, NULL, 0), (6937, 0, 227, 35.7749, 9.73096, NULL, NULL, 0),
(6937, 0, 228, 36.0874, 8.14062, NULL, NULL, 0), (6937, 0, 229, 34.8564, 5.68677, NULL, NULL, 0), (6937, 0, 230, 34.1016, 4.21875, NULL, NULL, 0), (6937, 0, 231, 31.3384, 1.74316, NULL, NULL, 0),
(6937, 0, 232, 28.6187, 1.52685, NULL, NULL, 0), (6937, 0, 233, 25.0391, -0.709961, NULL, NULL, 0), (6937, 0, 234, 22.7715, -1.47827, NULL, NULL, 0), (6937, 0, 235, 20.3408, 0.433105, NULL, NULL, 0),
(6937, 0, 236, 21.085, 1.02612, NULL, NULL, 0), (6937, 0, 237, 22.0127, 2.64771, NULL, NULL, 0), (6937, 0, 238, 23.2422, 6.10864, NULL, NULL, 0), (6937, 0, 239, 24.8809, 7.43066, NULL, NULL, 0),
(6937, 0, 240, 26.1411, 7.66504, NULL, NULL, 0), (6937, 0, 241, 27.1465, 7.94092, NULL, NULL, 0), (6937, 0, 242, 26.8272, 8.677, NULL, NULL, 0), (6937, 0, 243, 26.2993, 12.0635, NULL, NULL, 0),
(6937, 0, 244, 26.7871, 13.0071, NULL, NULL, 0), (6937, 0, 245, 28.853, 13.0903, NULL, NULL, 0), (6937, 0, 246, 29.7402, 12.5642, NULL, NULL, 0), (6937, 0, 247, 32.1094, 14.678, NULL, NULL, 0),
(6937, 0, 248, 32.6377, 14.8794, NULL, NULL, 0), (6937, 0, 249, 32.7446, 16.3889, NULL, NULL, 0), (6937, 0, 250, 33.5928, 18.4263, NULL, NULL, 0), (6937, 0, 251, 31.8008, 16.0122, NULL, NULL, 0),
(6937, 0, 252, 29.4614, 14.054, NULL, NULL, 0), (6937, 0, 253, 28.7549, 14.2969, NULL, NULL, 0), (6937, 0, 254, 27.689, 14.8508, NULL, NULL, 0), (6937, 0, 255, 27.1455, 14.4167, NULL, NULL, 0),
(6937, 0, 256, 26.2959, 14.2041, NULL, NULL, 0), (6937, 0, 257, 25.3843, 13.8333, NULL, NULL, 0), (6937, 0, 258, 25.7627, 9.05737, NULL, NULL, 0), (6937, 0, 259, 25.2759, 8.68921, NULL, NULL, 0),
(6937, 0, 260, 24.2817, 9.09204, NULL, NULL, 0), (6937, 0, 261, 24.0625, 8.47485, NULL, NULL, 0), (6937, 0, 262, 22.1143, 6.29858, NULL, NULL, 0), (6937, 0, 263, 21.6074, 3.89404, NULL, NULL, 0),
(6937, 0, 264, 20.5815, 1.79248, NULL, NULL, 0), (6937, 0, 265, 19.5796, 1.08691, NULL, NULL, 0), (6937, 0, 266, 18.4937, 0.954834, NULL, NULL, 0), (6937, 0, 267, 16.1118, 1.00513, NULL, NULL, 0),
(6937, 0, 268, 13.7065, 0.868164, NULL, NULL, 0), (6937, 0, 269, 12.5249, 1.83154, NULL, NULL, 0), (6937, 0, 270, 13.4546, 2.33691, NULL, NULL, 0), (6937, 0, 271, 13.4912, 3.23267, NULL, NULL, 0),
(6937, 0, 272, 14.2993, 4.92456, NULL, NULL, 0), (6937, 0, 273, 15.7202, 5.98877, NULL, NULL, 0), (6937, 0, 274, 17.5596, 6.14062, NULL, NULL, 0), (6937, 0, 275, 18.4297, 8.08765, NULL, NULL, 0),
(6937, 0, 276, 20.9468, 9.54346, NULL, NULL, 0), (6937, 0, 277, 22.4277, 10.73, NULL, NULL, 0), (6937, 0, 278, 21.3428, 10.5955, NULL, NULL, 0), (6937, 0, 279, 17.5728, 9.50342, NULL, NULL, 0),
(6937, 0, 280, 17.4634, 8.77271, NULL, NULL, 0), (6937, 0, 281, 16.9692, 7.39062, NULL, NULL, 0), (6937, 0, 282, 14.4746, 6.625, NULL, NULL, 0), (6937, 0, 283, 13.459, 6.47754, NULL, NULL, 0),
(6937, 0, 284, 13.5093, 5.46191, NULL, NULL, 0), (6937, 0, 285, 12.7022, 3.23608, NULL, NULL, 0), (6937, 0, 286, 10.1133, 2.21875, NULL, NULL, 0), (6937, 0, 287, 7.35303, 0.534668, NULL, NULL, 0),
(6937, 0, 288, 4.65332, 1.50879, NULL, NULL, 0), (6937, 0, 289, 2.48828, -0.0554199, NULL, NULL, 0), (6937, 0, 290, 0.538086, 0.331543, NULL, NULL, 0), (6937, 0, 291, -1.22266, 0.309082, NULL, NULL, 0);

DELETE FROM `conversation_template` WHERE `Id` IN (2130, 2134, 2135, 2136, 2144, 2145, 2147, 2149, 2150, 2152, 2153, 2154, 2167, 2173);
INSERT INTO `conversation_template` (`Id`, `FirstLineId`, `LastLineEndTime`, `Flags`, `ScriptName`, `VerifiedBuild`) VALUES
(2130, 4521, 4400, 0, '', 0),
(2134, 4527, 28450, 0, '', 0),
(2135, 4530, 29700, 0, '', 0),
(2136, 4535, 12200, 0, '', 0),
(2144, 4550, 10350, 0, '', 0),
(2145, 4552, 11200, 0, '', 0),
(2147, 4555, 19250, 0, '', 0),
(2149, 4559, 2450, 0, '', 0),
(2150, 4560, 13550, 0, '', 0),
(2152, 4565, 10000, 0, '', 0),
(2153, 4567, 3350, 0, '', 0),
(2154, 4568, 1800, 0, '', 0),
(2167, 4598, 53600, 0, '', 0),
(2173, 4615, 42250, 0, '', 0);
DELETE FROM `conversation_actors` WHERE `ConversationId` IN (2130, 2134, 2135, 2136, 2144, 2145, 2147, 2149, 2150, 2152, 2153, 2154, 2167, 2173);
INSERT INTO `conversation_actors` (`ConversationId`, `ConversationActorId`, `ConversationActorGuid`, `Idx`, `CreatureId`, `CreatureDisplayInfoId`, `NoActorObject`, `ActivePlayerObject`, `VerifiedBuild`) VALUES
(2130, 0, 15790011, 0, 0, 0, 0, 0, 0),
(2134, 52943, 0, 0, 106713, 28578, 0, 0, 0),
(2134, 52936, 0, 1, 106679, 66838, 0, 0, 0),
(2135, 52944, 0, 0, 106714, 69753, 0, 0, 0),
(2135, 52946, 0, 1, 106715, 66838, 0, 0, 0),
(2136, 52944, 0, 0, 106714, 69753, 0, 0, 0),
(2136, 52946, 0, 1, 106715, 66838, 0, 0, 0),
(2144, 52951, 0, 0, 106730, 69754, 0, 0, 0),
(2144, 52946, 0, 1, 106715, 66838, 0, 0, 0),
(2145, 52951, 0, 0, 106730, 69754, 0, 0, 0),
(2147, 52951, 0, 0, 106748, 69706, 0, 0, 0),
(2147, 52944, 0, 1, 106714, 69753, 0, 0, 0),
(2147, 52946, 0, 2, 106715, 66838, 0, 0, 0),
(2149, 52951, 0, 0, 106748, 69706, 0, 0, 0),
(2150, 52944, 0, 0, 106714, 69753, 0, 0, 0),
(2150, 52951, 0, 1, 106748, 69706, 0, 0, 0),
(2152, 52946, 0, 0, 106715, 66838, 0, 0, 0),
(2152, 52951, 0, 1, 106748, 69706, 0, 0, 0),
(2153, 52951, 0, 0, 106748, 69706, 0, 0, 0),
(2154, 52951, 0, 0, 106748, 69706, 0, 0, 0),
(2167, 52946, 0, 0, 106715, 66838, 0, 0, 0),
(2167, 52943, 0, 1, 106713, 28578, 0, 0, 0),
(2167, 52944, 0, 2, 106714, 69753, 0, 0, 0),
(2173, 52944, 0, 0, 106714, 69753, 0, 0, 0),
(2173, 52946, 0, 1, 106715, 66838, 0, 0, 0);
DELETE FROM `conversation_line_template` WHERE `Id` IN (4521, 4527, 4528, 4529, 4530, 4533, 4534, 4535, 4539, 4550, 4551, 4552, 4553, 4555, 4556, 4557, 4559, 4560, 4564, 4565, 4566, 4567, 4568, 4598, 4599, 4600, 4601, 4826, 4615, 4619, 4616, 4620, 4621);
INSERT INTO `conversation_line_template` (`Id`, `StartTime`, `UiCameraID`, `ActorIdx`, `Flags`, `VerifiedBuild`) VALUES
(4521, 0, 0, 0, 0, 0), -- Image of Mimiron: The Aerial Command Unit can take you directly to the temple. Hop in!
(4527, 0, 623, 0, 0, 0), -- Image of Mimiron: Pity you aren't joining Thorim under more pleasant circumstances. He's a lover of animals ...
(4528, 14050, 91, 1, 0, 0), -- Grif: Really now? 'Twill be nice to be around one of our own... even if he's a bit tall for my ...
(4529, 24850, 623, 0, 0, 0), -- Image of Mimiron: Indeed, Bronzebeard. Now hold on! I'm taking you in.
(4530, 0, 598, 0, 0, 0), -- Thorim: Bronzebeard! Back again, I see! Hati has missed you, as has Skoll. Skoll? Bah! Where has ...
(4533, 10500, 598, 0, 0, 0), -- Thorim: Ah, and you are joined by one of the mortals who freed us from the grip of the Old God! We ...
(4534, 23600, 91, 1, 0, 0), -- Grif: It'll have to wait, Thorim. There's a crazed vrykul on her way here to steal the power of ...
(4535, 0, 598, 0, 0, 0), -- Thorim: Then we shall slay the enemy together! Come, vrykul! Face the fury of the storms!
(4539, 9050, 91, 1, 0, 0), -- Grif: Theodore and I can take 'em! For the wilds!
(4550, 0, 137, 0, 0, 0), -- Prustaga: Titanstrike's power will be mine!
(4551, 6650, 91, 1, 0, 0), -- Grif: Prust is headed for the throne! We've got to stop her!
(4552, 0, 137, 0, 0, 0), -- Prustaga: You shall witness my glorious ascension!
(4553, 7000, 137, 0, 0, 0), -- Prustaga: Yes... I feel the power of the makers coursing through my veins!
(4555, 0, 137, 0, 0, 0), -- Prustaga: You cannot stop me, fools! I just need... more... power!
(4556, 7800, 599, 1, 0, 0), -- Thorim: It is time we finish this. Hati, kill!
(4557, 15700, 90, 2, 0, 0), -- Grif: It's too much for her! Watch out! She's gonna blow!
(4559, 0, 137, 0, 0, 0), -- Prustaga: You will not stand in my way!
(4560, 0, 598, 0, 0, 0), -- Thorim: You are not worthy to wield the fury of the storms, vrykul!
(4564, 7950, 136, 1, 0, 0), -- Prustaga: Your kind has long forced my people into servitude. No longer! Now we forge our own destiny!
(4565, 0, 90, 0, 0, 0), -- Grif: See reason, Prust! We're not yer enemy!
(4566, 6950, 136, 1, 0, 0), -- Prustaga: You were a means to an end. Nothing more!
(4567, 0, 136, 0, 0, 0), -- Prustaga: I will not be denied! I shall become god-queen!
(4568, 0, 136, 0, 0, 0), -- Prustaga: Behold my power!
(4598, 0, 91, 0, 0, 0), -- Grif: Hati! That poor wolf took the brunt of it. Is he...?
(4599, 6600, 621, 1, 0, 0), -- Image of Mimiron: He is alive, but only barely. It appears this noble companion absorbed Titanstrike's ...
(4600, 16900, 621, 1, 0, 0), -- Image of Mimiron: Even though Hati is a creature of lightning magic, his body can't contain such intense ...
(4601, 31550, 598, 2, 0, 0), -- Thorim: I know your heart aches at Hati's loss, $p, just as mine does. You have a kinship with the ...
(4826, 44200, 621, 1, 0, 0), -- Image of Mimiron: Wait... that's it, $p. If you bind Hati's spirit to your own, you can channel the power ...
(4615, 0, 598, 0, 0, 0), -- Thorim: By Odyn's beard! You did it!
(4619, 6250, 598, 0, 0, 0), -- Thorim: From this day forth, I charge you to wield Titanstrike against the enemies of creation who ...
(4616, 17100, 598, 0, 0, 0), -- Thorim: Hati's noble spirit is forevermore bound to the weapon. He will be a loyal companion to you ...
(4620, 28000, 91, 1, 0, 0), -- Grif: I've seen no finer hunter in all my days roaming the wilds. Yer faith is well-placed, Thorim!
(4621, 38550, 91, 1, 0, 0); -- Grif: Let's get back to Dalaran. I'll call Huey. No matter how far I go, he manages to find me. ...
