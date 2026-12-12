-- An Eye for a Scepter (scenario 1155, map 1630): the scenario's own prison creatures in place of Tol Barad's
-- Cataclysm ones, the road and Baradin Hold populated, the council's dead along the road, the boss's map marker, and
-- Calydus's portal as the Demonic Portal creature. Checked against the video 4XX5y6u7wn8 (0:40-2:30 the road, 14:22-15:15
-- the hold, 15:35 the boss through his door, 17:22 "Demonic Portal").

-- 109934-109938 shipped at level 1, friendly and without spells
UPDATE `creature_template` SET `faction`=90, `AIName`='SmartAI' WHERE `entry` IN (109935, 109936, 109937, 109938);
UPDATE `creature_template` SET `faction`=14 WHERE `entry`=109934;
UPDATE `creature_template_difficulty` SET `MinLevel`=110, `MaxLevel`=110, `LevelScalingMin`=98, `LevelScalingMax`=110 WHERE `DifficultyID`=0 AND `Entry` IN (109934, 109935, 109936, 109937, 109938);

DELETE FROM `smart_scripts` WHERE `source_type`=0 AND `entryorguid` IN (109935, 109936, 109937, 109938);
INSERT INTO `smart_scripts` (`entryorguid`, `source_type`, `id`, `link`, `event_type`, `event_phase_mask`, `event_chance`, `event_flags`, `event_param1`, `event_param2`, `event_param3`, `event_param4`, `action_type`, `action_param1`, `action_param2`, `target_type`, `comment`) VALUES
(109935, 0, 0, 0, 0, 0, 100, 0, 2000, 5000, 12000, 15000, 11, 220954, 0, 2, 'Cell Watcher - IC Update - Cast Focused Bursts on victim'),
(109935, 0, 1, 0, 0, 0, 100, 0, 5000, 8000, 9000, 12000, 11, 220947, 0, 2, 'Cell Watcher - IC Update - Cast Tongue Lash on victim'),
(109936, 0, 0, 0, 0, 0, 100, 0, 0, 2000, 3000, 4500, 11, 180327, 0, 2, 'Imprisoned Imp - IC Update - Cast Felfire Bolt on victim'),
(109937, 0, 0, 0, 0, 0, 100, 0, 5000, 8000, 14000, 18000, 11, 220942, 0, 2, 'Shivarra Destroyer - IC Update - Cast Rain of Chaos on victim'),
(109937, 0, 1, 0, 0, 0, 100, 0, 1000, 4000, 9000, 12000, 11, 220945, 0, 2, 'Shivarra Destroyer - IC Update - Cast Fel Flamestrike on victim'),
(109938, 0, 0, 0, 0, 0, 100, 0, 3000, 6000, 9000, 13000, 11, 204082, 0, 1, 'Jailed Wrathguard - IC Update - Cast Flurry');

-- Wrathguard blades: Creature.db2, the row with the same display (100993)
DELETE FROM `creature_equip_template` WHERE `CreatureID`=109938;
INSERT INTO `creature_equip_template` (`CreatureID`, `ID`, `ItemID1`, `ItemID2`, `ItemID3`, `VerifiedBuild`) VALUES
(109938, 1, 79734, 79735, 0, 0);

-- D-Block keeps its places; only the entries change
UPDATE `creature` SET `id`=109937 WHERE `map`=1630 AND `id`=47540 AND `guid` BETWEEN 16300100 AND 16300149;
UPDATE `creature` SET `id`=109935 WHERE `map`=1630 AND `id`=47542 AND `guid` BETWEEN 16300100 AND 16300149;
UPDATE `creature` SET `id`=109938, `equipment_id`=1 WHERE `map`=1630 AND `id`=47548 AND `guid` BETWEEN 16300100 AND 16300149;
UPDATE `creature` SET `id`=109936 WHERE `map`=1630 AND `id`=47549 AND `guid` BETWEEN 16300100 AND 16300149;
DELETE FROM `creature_template_difficulty` WHERE `DifficultyID`=12 AND `Entry` IN (47540, 47542, 47548, 47549);

-- 16300150+: the road from the landing to D-Block; 16300170+: Baradin Hold; 16300220+: crocolisks on the way to the fortress
DELETE FROM `creature` WHERE `guid` BETWEEN 16300150 AND 16300229;
DELETE FROM `creature_addon` WHERE `guid` BETWEEN 16300150 AND 16300229;
INSERT INTO `creature` (`guid`, `id`, `map`, `zoneId`, `areaId`, `spawnDifficulties`, `PhaseId`, `PhaseGroup`, `modelid`, `equipment_id`, `position_x`, `position_y`, `position_z`, `orientation`, `spawntimesecs`, `wander_distance`, `currentwaypoint`, `MovementType`, `npcflag`, `unit_flags`, `unit_flags2`, `unit_flags3`, `VerifiedBuild`) VALUES
(16300150, 109936, 1630, 0, 0, '12', 0, 0, 0, 0, -918.92, 1180.38, 118.50, 4.096, 120, 3, 0, 1, NULL, NULL, NULL, NULL, 0),
(16300151, 109936, 1630, 0, 0, '12', 0, 0, 0, 0, -914.36, 1185.57, 117.99, 0.946, 120, 3, 0, 1, NULL, NULL, NULL, NULL, 0),
(16300152, 109936, 1630, 0, 0, '12', 0, 0, 0, 0, -911.33, 1180.15, 118.00, 0.589, 120, 3, 0, 1, NULL, NULL, NULL, NULL, 0),
(16300153, 109937, 1630, 0, 0, '12', 0, 0, 0, 0, -978.35, 1183.57, 119.82, 1.241, 120, 3, 0, 1, NULL, NULL, NULL, NULL, 0),
(16300154, 109938, 1630, 0, 0, '12', 0, 0, 0, 1, -975.61, 1191.58, 119.68, 0.349, 120, 3, 0, 1, NULL, NULL, NULL, NULL, 0),
(16300155, 109936, 1630, 0, 0, '12', 0, 0, 0, 0, -995.03, 1186.33, 120.50, 2.183, 120, 3, 0, 1, NULL, NULL, NULL, NULL, 0),
(16300156, 109937, 1630, 0, 0, '12', 0, 0, 0, 0, -1015.88, 1178.60, 123.11, 2.926, 120, 3, 0, 1, NULL, NULL, NULL, NULL, 0),
(16300157, 109936, 1630, 0, 0, '12', 0, 0, 0, 0, -1025.66, 1168.83, 123.48, 3.124, 120, 3, 0, 1, NULL, NULL, NULL, NULL, 0),
(16300158, 109936, 1630, 0, 0, '12', 0, 0, 0, 0, -1028.10, 1190.03, 123.50, 0.934, 120, 3, 0, 1, NULL, NULL, NULL, NULL, 0),
(16300159, 109937, 1630, 0, 0, '12', 0, 0, 0, 0, -1034.97, 1212.72, 123.50, 6.089, 120, 3, 0, 1, NULL, NULL, NULL, NULL, 0),
(16300160, 109937, 1630, 0, 0, '12', 0, 0, 0, 0, -1040.10, 1214.88, 123.50, 4.647, 120, 3, 0, 1, NULL, NULL, NULL, NULL, 0),
(16300161, 109938, 1630, 0, 0, '12', 0, 0, 0, 1, -1039.32, 1186.17, 125.90, 6.171, 120, 3, 0, 1, NULL, NULL, NULL, NULL, 0),
(16300162, 109938, 1630, 0, 0, '12', 0, 0, 0, 1, -1074.25, 1199.34, 124.35, 2.217, 120, 3, 0, 1, NULL, NULL, NULL, NULL, 0),
(16300163, 109937, 1630, 0, 0, '12', 0, 0, 0, 0, -1075.14, 1202.77, 124.84, 2.786, 120, 3, 0, 1, NULL, NULL, NULL, NULL, 0),
(16300164, 109936, 1630, 0, 0, '12', 0, 0, 0, 0, -1063.13, 1193.29, 121.85, 4.959, 120, 3, 0, 1, NULL, NULL, NULL, NULL, 0),
(16300165, 109936, 1630, 0, 0, '12', 0, 0, 0, 0, -1065.61, 1193.44, 122.12, 2.944, 120, 3, 0, 1, NULL, NULL, NULL, NULL, 0),
(16300170, 109935, 1630, 0, 0, '12', 0, 0, 0, 0, -269.69, -4471.56, 170.29, 1.584, 120, 3, 0, 1, NULL, NULL, NULL, NULL, 0),
(16300171, 109936, 1630, 0, 0, '12', 0, 0, 0, 0, -290.00, -4543.00, 170.34, 5.854, 120, 3, 0, 1, NULL, NULL, NULL, NULL, 0),
(16300172, 109937, 1630, 0, 0, '12', 0, 0, 0, 0, -296.81, -4538.09, 170.24, 5.244, 120, 3, 0, 1, NULL, NULL, NULL, NULL, 0),
(16300173, 109936, 1630, 0, 0, '12', 0, 0, 0, 0, -294.11, -4539.74, 170.24, 4.889, 120, 3, 0, 1, NULL, NULL, NULL, NULL, 0),
(16300174, 109936, 1630, 0, 0, '12', 0, 0, 0, 0, -294.53, -4539.11, 170.24, 4.949, 120, 3, 0, 1, NULL, NULL, NULL, NULL, 0),
(16300175, 109935, 1630, 0, 0, '12', 0, 0, 0, 0, -264.12, -4575.95, 170.24, 1.521, 120, 3, 0, 1, NULL, NULL, NULL, NULL, 0),
(16300176, 109936, 1630, 0, 0, '12', 0, 0, 0, 0, -241.57, -4506.49, 170.24, 2.092, 120, 3, 0, 1, NULL, NULL, NULL, NULL, 0),
(16300177, 109935, 1630, 0, 0, '12', 0, 0, 0, 0, -258.12, -4576.25, 170.24, 1.521, 120, 3, 0, 1, NULL, NULL, NULL, NULL, 0),
(16300178, 109936, 1630, 0, 0, '12', 0, 0, 0, 0, -236.69, -4513.11, 170.24, 2.207, 120, 3, 0, 1, NULL, NULL, NULL, NULL, 0),
(16300179, 109935, 1630, 0, 0, '12', 0, 0, 0, 0, -263.69, -4467.78, 170.26, 1.571, 120, 3, 0, 1, NULL, NULL, NULL, NULL, 0),
(16300180, 109936, 1630, 0, 0, '12', 0, 0, 0, 0, -237.94, -4515.93, 170.24, 1.939, 120, 3, 0, 1, NULL, NULL, NULL, NULL, 0),
(16300181, 109936, 1630, 0, 0, '12', 0, 0, 0, 0, -197.64, -4526.22, 170.28, 0.000, 120, 3, 0, 1, NULL, NULL, NULL, NULL, 0),
(16300182, 109936, 1630, 0, 0, '12', 0, 0, 0, 0, -195.23, -4537.03, 170.32, 4.873, 120, 3, 0, 1, NULL, NULL, NULL, NULL, 0),
(16300183, 109936, 1630, 0, 0, '12', 0, 0, 0, 0, -197.07, -4530.02, 170.38, 2.754, 120, 3, 0, 1, NULL, NULL, NULL, NULL, 0),
(16300184, 109936, 1630, 0, 0, '12', 0, 0, 0, 0, -190.78, -4525.75, 170.28, 0.000, 120, 3, 0, 1, NULL, NULL, NULL, NULL, 0),
(16300185, 109936, 1630, 0, 0, '12', 0, 0, 0, 0, -190.72, -4529.30, 170.34, 5.493, 120, 3, 0, 1, NULL, NULL, NULL, NULL, 0),
(16300186, 109936, 1630, 0, 0, '12', 0, 0, 0, 0, -188.65, -4537.96, 170.32, 5.999, 120, 3, 0, 1, NULL, NULL, NULL, NULL, 0),
(16300187, 109936, 1630, 0, 0, '12', 0, 0, 0, 0, -266.74, -4646.52, 160.99, 0.000, 120, 3, 0, 1, NULL, NULL, NULL, NULL, 0),
(16300188, 109936, 1630, 0, 0, '12', 0, 0, 0, 0, -267.00, -4642.54, 160.99, 0.000, 120, 3, 0, 1, NULL, NULL, NULL, NULL, 0),
(16300189, 109936, 1630, 0, 0, '12', 0, 0, 0, 0, -259.53, -4647.58, 160.99, 0.000, 120, 3, 0, 1, NULL, NULL, NULL, NULL, 0),
(16300190, 109936, 1630, 0, 0, '12', 0, 0, 0, 0, -259.76, -4642.37, 160.99, 0.000, 120, 3, 0, 1, NULL, NULL, NULL, NULL, 0),
(16300191, 109936, 1630, 0, 0, '12', 0, 0, 0, 0, -270.16, -4646.77, 160.99, 0.000, 120, 3, 0, 1, NULL, NULL, NULL, NULL, 0),
(16300192, 109936, 1630, 0, 0, '12', 0, 0, 0, 0, -269.96, -4652.43, 160.99, 0.000, 120, 3, 0, 1, NULL, NULL, NULL, NULL, 0),
(16300193, 109936, 1630, 0, 0, '12', 0, 0, 0, 0, -263.05, -4655.47, 160.99, 0.000, 120, 3, 0, 1, NULL, NULL, NULL, NULL, 0),
(16300220, 109934, 1630, 0, 0, '12', 0, 0, 0, 0, -1136.39, 1103.76, 118.85, 0.000, 120, 5, 0, 1, NULL, NULL, NULL, NULL, 0),
(16300221, 109934, 1630, 0, 0, '12', 0, 0, 0, 0, -1144.68, 1190.41, 120.55, 2.626, 120, 5, 0, 1, NULL, NULL, NULL, NULL, 0),
(16300222, 109934, 1630, 0, 0, '12', 0, 0, 0, 0, -1165.77, 1136.94, 121.90, 0.000, 120, 5, 0, 1, NULL, NULL, NULL, NULL, 0),
(16300223, 109934, 1630, 0, 0, '12', 0, 0, 0, 0, -1115.54, 1236.88, 119.94, 0.000, 120, 5, 0, 1, NULL, NULL, NULL, NULL, 0),
(16300224, 109934, 1630, 0, 0, '12', 0, 0, 0, 0, -1208.51, 1189.68, 120.00, 0.000, 120, 5, 0, 1, NULL, NULL, NULL, NULL, 0),
(16300225, 109934, 1630, 0, 0, '12', 0, 0, 0, 0, -1241.19, 1142.81, 120.53, 0.000, 120, 5, 0, 1, NULL, NULL, NULL, NULL, 0),
(16300226, 109934, 1630, 0, 0, '12', 0, 0, 0, 0, -1301.14, 1110.98, 120.85, 0.000, 120, 5, 0, 1, NULL, NULL, NULL, NULL, 0),
(16300227, 109934, 1630, 0, 0, '12', 0, 0, 0, 0, -1274.22, 1167.16, 120.81, 0.000, 120, 5, 0, 1, NULL, NULL, NULL, NULL, 0);

-- 16300200-214: the Shadow Council group, dead along the road
INSERT INTO `creature` (`guid`, `id`, `map`, `zoneId`, `areaId`, `spawnDifficulties`, `PhaseId`, `PhaseGroup`, `modelid`, `equipment_id`, `position_x`, `position_y`, `position_z`, `orientation`, `spawntimesecs`, `wander_distance`, `currentwaypoint`, `MovementType`, `npcflag`, `unit_flags`, `unit_flags2`, `unit_flags3`, `VerifiedBuild`) VALUES
(16300200, 109953, 1630, 0, 0, '12', 0, 0, 0, 0, -914.75, 1180.52, 118.25, 0.619, 120, 0, 0, 0, NULL, NULL, NULL, NULL, 0),
(16300201, 109952, 1630, 0, 0, '12', 0, 0, 0, 0, -911.66, 1176.76, 118.22, 0.000, 120, 0, 0, 0, NULL, NULL, NULL, NULL, 0),
(16300202, 109953, 1630, 0, 0, '12', 0, 0, 0, 0, -921.87, 1190.27, 118.28, 5.178, 120, 0, 0, 0, NULL, NULL, NULL, NULL, 0),
(16300203, 109953, 1630, 0, 0, '12', 0, 0, 0, 0, -921.27, 1177.66, 118.90, 4.272, 120, 0, 0, 0, NULL, NULL, NULL, NULL, 0),
(16300204, 109952, 1630, 0, 0, '12', 0, 0, 0, 0, -984.57, 1188.96, 120.08, 6.189, 120, 0, 0, 0, NULL, NULL, NULL, NULL, 0),
(16300205, 109952, 1630, 0, 0, '12', 0, 0, 0, 0, -970.93, 1187.50, 119.68, 1.071, 120, 0, 0, 0, NULL, NULL, NULL, NULL, 0),
(16300206, 109953, 1630, 0, 0, '12', 0, 0, 0, 0, -978.00, 1186.12, 119.86, 5.026, 120, 0, 0, 0, NULL, NULL, NULL, NULL, 0),
(16300207, 109953, 1630, 0, 0, '12', 0, 0, 0, 0, -1003.66, 1176.53, 121.45, 4.272, 120, 0, 0, 0, NULL, NULL, NULL, NULL, 0),
(16300208, 109953, 1630, 0, 0, '12', 0, 0, 0, 0, -1026.97, 1176.54, 123.50, 5.315, 120, 0, 0, 0, NULL, NULL, NULL, NULL, 0),
(16300209, 109952, 1630, 0, 0, '12', 0, 0, 0, 0, -1026.90, 1157.25, 123.50, 1.049, 120, 0, 0, 0, NULL, NULL, NULL, NULL, 0),
(16300210, 109953, 1630, 0, 0, '12', 0, 0, 0, 0, -1069.81, 1204.92, 124.70, 5.178, 120, 0, 0, 0, NULL, NULL, NULL, NULL, 0),
(16300211, 109953, 1630, 0, 0, '12', 0, 0, 0, 0, -1065.33, 1186.98, 121.63, 5.178, 120, 0, 0, 0, NULL, NULL, NULL, NULL, 0),
(16300212, 109953, 1630, 0, 0, '12', 0, 0, 0, 0, -1052.80, 1206.31, 125.28, 5.178, 120, 0, 0, 0, NULL, NULL, NULL, NULL, 0),
(16300213, 109952, 1630, 0, 0, '12', 0, 0, 0, 0, -1075.31, 1189.24, 123.06, 1.049, 120, 0, 0, 0, NULL, NULL, NULL, NULL, 0),
(16300214, 109952, 1630, 0, 0, '12', 0, 0, 0, 0, -1057.30, 1196.59, 121.77, 1.049, 120, 0, 0, 0, NULL, NULL, NULL, NULL, 0);
INSERT INTO `creature_addon` (`guid`, `SheathState`, `auras`) VALUES
(16300200, 1, '29266'),
(16300201, 1, '29266'),
(16300202, 1, '29266'),
(16300203, 1, '29266'),
(16300204, 1, '29266'),
(16300205, 1, '29266'),
(16300206, 1, '29266'),
(16300207, 1, '29266'),
(16300208, 1, '29266'),
(16300209, 1, '29266'),
(16300210, 1, '29266'),
(16300211, 1, '29266'),
(16300212, 1, '29266'),
(16300213, 1, '29266'),
(16300214, 1, '29266');

-- Occul'tharon, centred in front of his door; Allaris beside the arrival point
UPDATE `creature` SET `position_x`=-72.58, `position_y`=-4530.17, `position_z`=170.28, `orientation`=3.216 WHERE `guid`=16300007;
UPDATE `creature` SET `position_x`=-356.04, `position_y`=-4525.17, `position_z`=170.43, `orientation`=0.02 WHERE `guid`=16300006;

-- "The Eye of the Beast": the boss on the Baradin Hold floor of the map
DELETE FROM `scenario_poi` WHERE `CriteriaTreeID`=49521;
INSERT INTO `scenario_poi` (`CriteriaTreeID`, `BlobIndex`, `Idx1`, `MapID`, `WorldMapAreaId`, `Floor`, `Priority`, `Flags`, `WorldEffectID`, `PlayerConditionID`, `VerifiedBuild`) VALUES
(49521, 0, 0, 1630, 1090, 1, 0, 2, 0, 0, 0);
DELETE FROM `scenario_poi_points` WHERE `CriteriaTreeID`=49521;
INSERT INTO `scenario_poi_points` (`CriteriaTreeID`, `Idx1`, `Idx2`, `X`, `Y`, `VerifiedBuild`) VALUES
(49521, 0, 0, -73, -4530, 0);

-- The way out: Demonic Portal, clicked, casts 220374 (Demonic Portal to Krasus Landing) on the warlock
UPDATE `creature_template` SET `npcflag`=16777216 WHERE `entry`=110800;
DELETE FROM `npc_spellclick_spells` WHERE `npc_entry`=110800;
INSERT INTO `npc_spellclick_spells` (`npc_entry`, `spell_id`, `cast_flags`, `user_type`) VALUES
(110800, 220374, 1, 0);
DELETE FROM `spell_target_position` WHERE `ID`=220374;
INSERT INTO `spell_target_position` (`ID`, `EffectIndex`, `OrderIndex`, `MapID`, `PositionX`, `PositionY`, `PositionZ`, `Orientation`, `VerifiedBuild`) VALUES
(220374, 0, 0, 1220, -835.26, 4277.1, 746.48, NULL, 0);
DELETE FROM `gameobject_template` WHERE `entry`=16300000;
