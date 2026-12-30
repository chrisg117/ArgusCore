-- Icecrown Citadel (map 1480), the death knight's scenario 901 The Blades of the Fallen Prince: spawns, walks, words and
-- triggers from a retail sniff (12.1.7.71586). Ids are only those the 7.3.5 client has; levels and health are ours.
SET @GUID := 14800000;

-- The scenario's own creatures
UPDATE `creature_template` SET `faction`=2214, `unit_flags`=512 WHERE `entry`=95193;
UPDATE `creature_template` SET `unit_flags`=0, `unit_flags2`=2097152 WHERE `entry` IN (93948, 93950, 93951);
UPDATE `creature_template` SET `unit_class`=2, `unit_flags`=0, `unit_flags2`=2097152 WHERE `entry`=93949;
UPDATE `creature_template` SET `faction`=16, `unit_flags`=0 WHERE `entry` IN (94913, 95434);
UPDATE `creature_template` SET `unit_flags`=0 WHERE `entry`=95433;
UPDATE `creature_template` SET `faction`=16, `unit_flags`=0, `VehicleId`=135 WHERE `entry`=94907;
UPDATE `creature_template` SET `faction`=16, `unit_flags`=33554432, `ScriptName`='' WHERE `entry`=97659;
UPDATE `creature_template` SET `unit_flags`=0 WHERE `entry`=97320;
UPDATE `creature_template` SET `unit_flags`=33554688, `ScriptName`='npc_icc_scenario_freezing_blast' WHERE `entry`=97237;
UPDATE `creature_template` SET `faction`=16, `unit_flags`=33554432 WHERE `entry`=97275;
UPDATE `creature_template` SET `faction`=14, `unit_flags`=33554432 WHERE `entry` IN (97595, 100234);
UPDATE `creature_template` SET `unit_flags`=33784576 WHERE `entry`=94102;
UPDATE `creature_template` SET `unit_flags`=33555200 WHERE `entry` IN (94164, 95416);
UPDATE `creature_template` SET `unit_flags`=768 WHERE `entry`=94177;
UPDATE `creature_template` SET `unit_flags`=768 WHERE `entry`=94369;
UPDATE `creature_template` SET `faction`=14, `unit_flags`=256, `ScriptName`='npc_icc_scenario_echo_of_arthas' WHERE `entry`=93963;
UPDATE `creature_template` SET `faction`=14, `unit_flags`=256, `ScriptName`='npc_icc_scenario_echo_of_nerzhul' WHERE `entry`=94982;
UPDATE `creature_template` SET `faction`=14, `unit_flags`=0, `ScriptName`='npc_icc_scenario_dark_pact_dead' WHERE `entry` IN (95321, 95323, 95324);
UPDATE `creature_template` SET `faction`=14, `unit_flags`=33554432, `ScriptName`='npc_icc_scenario_razor_ice' WHERE `entry`=95622;
UPDATE `creature_template` SET `unit_flags`=768, `npcflag`=16777216 WHERE `entry`=100577;
UPDATE `creature_template` SET `ScriptName`='' WHERE `entry` IN (95941, 95946);
UPDATE `creature_template_difficulty` SET `MinLevel`=98, `MaxLevel`=110, `LevelScalingMin`=98, `LevelScalingMax`=110 WHERE `Entry` IN (93963, 94982, 95321, 95323, 95324, 95622) AND `DifficultyID`=0;
DELETE FROM `vehicle_template_accessory` WHERE `entry`=94907;
INSERT INTO `vehicle_template_accessory` (`entry`, `accessory_entry`, `seat_id`, `minion`, `description`, `summontype`, `summontimer`) VALUES
(94907, 97659, 0, 1, 'Spectral Knight - rider', 8, 0);
-- Invisible helpers: hostile, or they could not touch the player, but never after them
UPDATE `creature_template` SET `AIName`='NullCreatureAI' WHERE `entry` IN (64693, 97275, 97595, 100234);

DELETE FROM `npc_spellclick_spells` WHERE `npc_entry` IN (94907, 100577);
INSERT INTO `npc_spellclick_spells` (`npc_entry`, `spell_id`, `cast_flags`, `user_type`) VALUES
(94907, 46598, 1, 0),
(100577, 197962, 3, 0);

-- Creature spawns
DELETE FROM `creature` WHERE `guid` BETWEEN @GUID+0 AND @GUID+999;
DELETE FROM `creature_addon` WHERE `guid` BETWEEN @GUID+0 AND @GUID+999;
INSERT INTO `creature` (`guid`, `id`, `map`, `spawnDifficulties`, `modelid`, `equipment_id`, `position_x`, `position_y`, `position_z`, `orientation`, `spawntimesecs`, `wander_distance`, `MovementType`, `ScriptName`, `StringId`, `VerifiedBuild`) VALUES
(@GUID+0, 95193, 1480, '12', 0, 0, -725.26, 2208.99, 535.79, 3.82, 86400, 0, 0, '', NULL, 0), -- Highlord Darion Mograine
(@GUID+1, 93948, 1480, '12', 0, 0, 4259.47, 2769.1, 349.47, 3.18, 86400, 0, 0, '', NULL, 0), -- Baelgun Flamebeard
(@GUID+2, 93949, 1480, '12', 0, 0, 4349.68, 2670.53, 349.38, 3.4, 86400, 0, 0, '', NULL, 0), -- Halahk the Deathbringer
(@GUID+3, 93950, 1480, '12', 0, 0, 4455.18, 2762.23, 349.39, 4.92, 86400, 0, 0, '', NULL, 0), -- Magroth the Defender
(@GUID+4, 93951, 1480, '12', 0, 0, 4385.52, 2769.32, 357.74, 0, 86400, 0, 0, '', NULL, 0), -- Gavinrad the Cruel
(@GUID+5, 97320, 1480, '12', 0, 0, 4224, 2761.1, 351.05, 3.12, 86400, 0, 0, '', NULL, 0), -- Stoneskin Gatekeeper
(@GUID+6, 97320, 1480, '12', 0, 0, 4223.68, 2777.53, 351.05, 3.29, 86400, 0, 0, '', NULL, 0), -- Stoneskin Gatekeeper
(@GUID+7, 97595, 1480, '12', 0, 0, 4223.45, 2761.1, 351, 1, 86400, 0, 0, '', NULL, 0), -- Pressure Plate
(@GUID+8, 97595, 1480, '12', 0, 0, 4223.29, 2777.1, 351, 5.45, 86400, 0, 0, '', NULL, 0), -- Pressure Plate
(@GUID+9, 100234, 1480, '12', 0, 0, -548.9, 2211.27, 539.14, 0.73, 86400, 0, 0, '', NULL, 0), -- Pressure Plate
(@GUID+10, 94913, 1480, '12', 0, 0, 4172.71, 2772.22, 351.05, 3.23, 86400, 0, 0, '', NULL, 0), -- Phantom Mage
(@GUID+11, 94913, 1480, '12', 0, 0, 4203.1, 2719.91, 353.33, 3.11, 86400, 0, 0, '', NULL, 0), -- Phantom Mage
(@GUID+12, 94913, 1480, '12', 0, 0, 4203.54, 2817.27, 353.33, 3.11, 86400, 0, 0, '', NULL, 0), -- Phantom Mage
(@GUID+13, 95434, 1480, '12', 0, 0, 4167.33, 2723.73, 353.33, 1.26, 86400, 0, 0, '', NULL, 0), -- Phantom Swordsman
(@GUID+14, 95434, 1480, '12', 0, 0, 4166.84, 2815.36, 353.33, 5.05, 86400, 0, 0, '', NULL, 0), -- Phantom Swordsman
(@GUID+15, 95434, 1480, '12', 0, 0, 4173.35, 2764.41, 351.05, 2.96, 86400, 0, 0, '', NULL, 0), -- Phantom Swordsman
(@GUID+16, 95434, 1480, '12', 0, 0, 4177.06, 2723.24, 353.33, 1.85, 86400, 0, 0, '', NULL, 0), -- Phantom Swordsman
(@GUID+17, 95434, 1480, '12', 0, 0, 4176.58, 2815.44, 353.33, 4.46, 86400, 0, 0, '', NULL, 0), -- Phantom Swordsman
(@GUID+18, 95433, 1480, '12', 0, 0, 4425.45, 2692.1, 344.18, 0.06, 86400, 0, 0, '', NULL, 0), -- Anguished Soul
(@GUID+19, 95433, 1480, '12', 0, 0, 4425.02, 2698.3, 344.19, 5.63, 86400, 0, 0, '', NULL, 0), -- Anguished Soul
(@GUID+20, 95433, 1480, '12', 0, 0, 4440.12, 2702.17, 344.18, 3.48, 86400, 0, 0, '', NULL, 0), -- Anguished Soul
(@GUID+21, 95433, 1480, '12', 0, 0, 4400.7, 2771.2, 357.79, 0, 86400, 0, 2, '', NULL, 0), -- Anguished Soul, walking the walkway before Gavinrad
(@GUID+22, 95433, 1480, '12', 0, 0, 4400.7, 2767, 357.79, 0, 86400, 0, 2, '', NULL, 0), -- Anguished Soul, walking the walkway before Gavinrad
(@GUID+23, 94907, 1480, '12', 0, 0, 4276.6, 2831.8, 344.19, 0.8132, 86400, 0, 2, '', NULL, 0), -- Spectral Knight, before Halahk
(@GUID+24, 94907, 1480, '12', 0, 0, 4280.7, 2717.1, 344.19, 5.4101, 86400, 0, 2, '', NULL, 0), -- Spectral Knight, before Halahk
(@GUID+25, 94907, 1480, '12', 0, 0, 4282.5, 2702.1, 344.19, 5.4886, 86400, 0, 2, '', NULL, 0), -- Spectral Knight, before Halahk
(@GUID+26, 94907, 1480, '12', 0, 0, 4402.6, 2863.4, 344.19, 5.5778, 86400, 0, 2, '', NULL, 0), -- Spectral Knight, the far floor
(@GUID+27, 94907, 1480, '12', 0, 0, 4398.6, 2769.1, 357.79, 6.2748, 86400, 0, 2, '', NULL, 0), -- Spectral Knight, the walkway before Gavinrad
(@GUID+28, 97237, 1480, '12', 0, 0, 4156.45, 2758.46, 357.03, 1.48, 86400, 0, 0, '', NULL, 0), -- Freezing Blast, in the wall
(@GUID+29, 97237, 1480, '12', 0, 0, 4156.45, 2758.46, 365.6, 1.48, 86400, 0, 0, '', NULL, 0), -- Freezing Blast, in the wall
(@GUID+30, 97237, 1480, '12', 0, 0, 4156.44, 2768.6, 351.05, 6.26, 86400, 0, 0, '', 'FreezingBlastFloor', 0), -- Freezing Blast, on the floor
(@GUID+31, 97237, 1480, '12', 0, 0, 4156.51, 2780.34, 353.27, 4.78, 86400, 0, 0, '', NULL, 0), -- Freezing Blast, in the wall
(@GUID+32, 97237, 1480, '12', 0, 0, 4156.51, 2780.34, 361.06, 4.78, 86400, 0, 0, '', NULL, 0), -- Freezing Blast, in the wall
(@GUID+33, 97237, 1480, '12', 0, 0, 4160.47, 2751.73, 357.03, 6.24, 86400, 0, 0, '', NULL, 0), -- Freezing Blast, in the wall
(@GUID+34, 97237, 1480, '12', 0, 0, 4160.47, 2751.73, 365.6, 6.24, 86400, 0, 0, '', NULL, 0), -- Freezing Blast, in the wall
(@GUID+35, 97237, 1480, '12', 0, 0, 4160.62, 2788.37, 353.27, 6.25, 86400, 0, 0, '', NULL, 0), -- Freezing Blast, in the wall
(@GUID+36, 97237, 1480, '12', 0, 0, 4160.62, 2788.37, 361.06, 6.25, 86400, 0, 0, '', NULL, 0), -- Freezing Blast, in the wall
(@GUID+37, 97237, 1480, '12', 0, 0, 4171.06, 2751.7, 351.05, 4.7, 86400, 0, 0, '', 'FreezingBlastFloor', 0), -- Freezing Blast, on the floor
(@GUID+38, 97237, 1480, '12', 0, 0, 4172.79, 2788.15, 351.05, 1.54, 86400, 0, 0, '', 'FreezingBlastFloor', 0), -- Freezing Blast, on the floor
(@GUID+39, 97237, 1480, '12', 0, 0, 4182.72, 2751.74, 353.11, 3.12, 86400, 0, 0, '', NULL, 0), -- Freezing Blast, in the wall
(@GUID+40, 97237, 1480, '12', 0, 0, 4182.72, 2751.74, 360.91, 3.12, 86400, 0, 0, '', NULL, 0), -- Freezing Blast, in the wall
(@GUID+41, 97237, 1480, '12', 0, 0, 4183.37, 2787.93, 357.03, 3.08, 86400, 0, 0, '', NULL, 0), -- Freezing Blast, in the wall
(@GUID+42, 97237, 1480, '12', 0, 0, 4183.37, 2787.93, 365.6, 3.08, 86400, 0, 0, '', NULL, 0), -- Freezing Blast, in the wall
(@GUID+43, 97237, 1480, '12', 0, 0, 4192.27, 2828.52, 355.56, 4.75, 86400, 0, 0, '', NULL, 0), -- Freezing Blast, in the wall
(@GUID+44, 97237, 1480, '12', 0, 0, 4192.27, 2828.52, 363.36, 4.75, 86400, 0, 0, '', NULL, 0), -- Freezing Blast, in the wall
(@GUID+45, 97237, 1480, '12', 0, 0, 4192.56, 2709, 359.33, 1.52, 86400, 0, 0, '', NULL, 0), -- Freezing Blast, in the wall
(@GUID+46, 97237, 1480, '12', 0, 0, 4192.56, 2709, 367.89, 1.52, 86400, 0, 0, '', NULL, 0), -- Freezing Blast, in the wall
(@GUID+47, 97237, 1480, '12', 0, 0, 4192.6, 2719.58, 353.34, 6.28, 86400, 0, 0, '', 'FreezingBlastFloor', 0), -- Freezing Blast, on the floor
(@GUID+48, 97237, 1480, '12', 0, 0, 4192.62, 2731.75, 355.56, 4.69, 86400, 0, 0, '', NULL, 0), -- Freezing Blast, in the wall
(@GUID+49, 97237, 1480, '12', 0, 0, 4192.62, 2731.75, 363.36, 4.69, 86400, 0, 0, '', NULL, 0), -- Freezing Blast, in the wall
(@GUID+50, 97237, 1480, '12', 0, 0, 4193.43, 2805.78, 359.33, 1.58, 86400, 0, 0, '', NULL, 0), -- Freezing Blast, in the wall
(@GUID+51, 97237, 1480, '12', 0, 0, 4193.43, 2805.78, 367.89, 1.58, 86400, 0, 0, '', NULL, 0), -- Freezing Blast, in the wall
(@GUID+52, 97237, 1480, '12', 0, 0, 4192.9, 2816.35, 353.34, 0.04, 86400, 0, 0, '', 'FreezingBlastFloor', 0), -- Freezing Blast, on the floor
(@GUID+53, 97237, 1480, '12', 0, 0, 4201.85, 2735.13, 359.33, 6.26, 86400, 0, 0, '', NULL, 0), -- Freezing Blast, in the wall
(@GUID+54, 97237, 1480, '12', 0, 0, 4201.85, 2735.13, 367.89, 6.26, 86400, 0, 0, '', NULL, 0), -- Freezing Blast, in the wall
(@GUID+55, 97237, 1480, '12', 0, 0, 4201.91, 2804.41, 359.33, 6.22, 86400, 0, 0, '', NULL, 0), -- Freezing Blast, in the wall
(@GUID+56, 97237, 1480, '12', 0, 0, 4201.91, 2804.41, 367.89, 6.22, 86400, 0, 0, '', NULL, 0), -- Freezing Blast, in the wall
(@GUID+57, 97237, 1480, '12', 0, 0, 4212.42, 2735.39, 353.34, 4.74, 86400, 0, 0, '', 'FreezingBlastFloor', 0), -- Freezing Blast, on the floor
(@GUID+58, 97237, 1480, '12', 0, 0, 4212.48, 2804.2, 353.34, 4.68, 86400, 0, 0, '', 'FreezingBlastFloor', 0), -- Freezing Blast, on the floor
(@GUID+59, 97237, 1480, '12', 0, 0, 4224.6, 2735.72, 355.56, 3.15, 86400, 0, 0, '', NULL, 0), -- Freezing Blast, in the wall
(@GUID+60, 97237, 1480, '12', 0, 0, 4224.6, 2735.72, 363.36, 3.15, 86400, 0, 0, '', NULL, 0), -- Freezing Blast, in the wall
(@GUID+61, 97237, 1480, '12', 0, 0, 4224.66, 2803.98, 355.56, 3.11, 86400, 0, 0, '', NULL, 0), -- Freezing Blast, in the wall
(@GUID+62, 97237, 1480, '12', 0, 0, 4224.66, 2803.98, 363.36, 3.11, 86400, 0, 0, '', NULL, 0), -- Freezing Blast, in the wall
(@GUID+63, 97275, 1480, '12', 0, 0, 4197.12, 2816.96, 353.33, 3.2, 86400, 0, 0, '', NULL, 0), -- Freezing Winds
(@GUID+64, 97275, 1480, '12', 0, 0, 4198.82, 2720.45, 353.33, 3.22, 86400, 0, 0, '', NULL, 0), -- Freezing Winds
(@GUID+65, 94102, 1480, '12', 0, 0, 504.49, -2124.41, 843.47, 0.23, 86400, 0, 0, '', NULL, 0), -- Hilt of Frostmourne
(@GUID+66, 94164, 1480, '12', 26241, 0, -512.89, 2211.02, 577.56, 0, 86400, 0, 0, '', NULL, 0), -- The Lich King
(@GUID+67, 94369, 1480, '12', 11686, 0, 424.95, -2123.78, 866.89, 0.1, 86400, 0, 0, '', NULL, 0), -- The Lich King, unseen
(@GUID+68, 94369, 1480, '12', 11686, 0, 505.81, -2124.37, 835.98, 0.1, 86400, 0, 0, '', NULL, 0), -- The Lich King, unseen
(@GUID+69, 94177, 1480, '12', 0, 0, 516.25, -2523.01, 1049.95, 3.12, 86400, 0, 0, '', NULL, 0), -- Echo of Arthas Menethil, the memory within Frostmourne
(@GUID+70, 64693, 1480, '12', 0, 0, -549.1, 2211.23, 539.43, 0, 86400, 0, 0, '', NULL, 0), -- Invisible Man, the transporter
(@GUID+71, 95904, 1480, '12', 0, 0, -542.13, 2214.21, 539.41, 0.21, 86400, 0, 0, '', NULL, 0), -- Dagnar Stonebrow
(@GUID+72, 95900, 1480, '12', 0, 0, -530.42, 2217.49, 539.41, 6.26, 86400, 0, 0, '', NULL, 0), -- Minerva Ravensorrow
(@GUID+73, 92164, 1480, '12', 0, 0, -757, 2193, 584, 0.51, 86400, 0, 0, '', NULL, 0), -- Training Dummy
(@GUID+74, 92164, 1480, '12', 0, 0, -753.8, 2188.9, 584, 0.69, 86400, 0, 0, '', NULL, 0), -- Training Dummy
(@GUID+75, 92164, 1480, '12', 0, 0, -750.9, 2186.2, 584, 0.91, 86400, 0, 0, '', NULL, 0), -- Training Dummy
(@GUID+76, 92165, 1480, '12', 0, 0, -759, 2210.3, 584, 6.03, 86400, 0, 0, '', NULL, 0), -- Dungeoneer's Training Dummy
(@GUID+77, 92165, 1480, '12', 0, 0, -757, 2216.2, 584, 5.72, 86400, 0, 0, '', NULL, 0), -- Dungeoneer's Training Dummy
(@GUID+78, 92165, 1480, '12', 0, 0, -752.4, 2221.7, 584, 5.37, 86400, 0, 0, '', NULL, 0), -- Dungeoneer's Training Dummy
(@GUID+79, 92165, 1480, '12', 0, 0, -724.4, 2223.6, 584, 4.18, 86400, 0, 0, '', NULL, 0), -- Dungeoneer's Training Dummy
(@GUID+80, 92165, 1480, '12', 0, 0, -721.6, 2187.6, 584, 2.27, 86400, 0, 0, '', NULL, 0), -- Dungeoneer's Training Dummy
(@GUID+81, 92165, 1480, '12', 0, 0, -714.7, 2202, 584, 3.01, 86400, 0, 0, '', NULL, 0), -- Dungeoneer's Training Dummy
(@GUID+82, 92166, 1480, '12', 0, 0, -759, 2202.8, 583.7, 0, 86400, 0, 0, '', NULL, 0), -- Raider's Training Dummy
(@GUID+83, 92166, 1480, '12', 0, 0, -719.1, 2218.3, 584, 3.77, 86400, 0, 0, '', NULL, 0), -- Raider's Training Dummy
(@GUID+84, 92166, 1480, '12', 0, 0, -717.1, 2193.6, 584, 2.6, 86400, 0, 0, '', NULL, 0), -- Raider's Training Dummy
(@GUID+85, 92166, 1480, '12', 0, 0, -715.1, 2210, 584, 3.38, 86400, 0, 0, '', NULL, 0), -- Raider's Training Dummy
(@GUID+86, 92168, 1480, '12', 0, 0, -737, 2195.5, 582.5, 4.74, 86400, 0, 0, '', NULL, 0), -- Dungeoneer's Training Dummy
(@GUID+87, 92169, 1480, '12', 0, 0, -737.6, 2213.7, 582.5, 1.67, 86400, 0, 0, '', NULL, 0), -- Raider's Training Dummy
(@GUID+88, 93471, 1480, '12', 0, -1, -793.6, 2211.2, 545.35, 4.27, 86400, 0, 0, '', NULL, 0), -- Knight of the Ebon Blade
(@GUID+89, 93471, 1480, '12', 0, -1, -792.8, 2192.8, 545.35, 2.21, 86400, 0, 0, '', NULL, 0), -- Knight of the Ebon Blade
(@GUID+90, 93471, 1480, '12', 0, -1, -750, 2260, 545.25, 1.67, 86400, 0, 0, '', NULL, 0), -- Knight of the Ebon Blade
(@GUID+91, 93471, 1480, '12', 0, -1, -744.5, 2148.8, 545.35, 4.65, 86400, 0, 0, '', NULL, 0), -- Knight of the Ebon Blade
(@GUID+92, 93471, 1480, '12', 0, -1, -729.7, 2260.6, 545.35, 1.5, 86400, 0, 0, '', NULL, 0), -- Knight of the Ebon Blade
(@GUID+93, 93471, 1480, '12', 0, -1, -725.5, 2150.1, 545.25, 4.84, 86400, 0, 0, '', NULL, 0), -- Knight of the Ebon Blade
(@GUID+94, 93471, 1480, '12', 0, -1, -693, 2241.9, 545.35, 5.29, 86400, 0, 0, '', NULL, 0), -- Knight of the Ebon Blade
(@GUID+95, 93471, 1480, '12', 0, -1, -692.1, 2240.1, 545.35, 1.97, 86400, 0, 0, '', NULL, 0), -- Knight of the Ebon Blade
(@GUID+96, 93471, 1480, '12', 0, -1, -691.2, 2240.9, 545.35, 2.82, 86400, 0, 0, '', NULL, 0), -- Knight of the Ebon Blade
(@GUID+97, 93471, 1480, '12', 0, -1, -684.1, 2150.9, 545.35, 1.62, 86400, 0, 0, '', NULL, 0), -- Knight of the Ebon Blade
(@GUID+98, 93471, 1480, '12', 0, -1, -683.2, 2152.7, 545.35, 3.86, 86400, 0, 0, '', NULL, 0), -- Knight of the Ebon Blade
(@GUID+99, 93471, 1480, '12', 0, -1, -643.1, 2218.4, 550.85, 4.96, 86400, 0, 0, '', NULL, 0), -- Knight of the Ebon Blade
(@GUID+100, 93471, 1480, '12', 0, -1, -641.6, 2198.6, 550.85, 1.47, 86400, 0, 0, '', NULL, 0), -- Knight of the Ebon Blade
(@GUID+101, 93471, 1480, '12', 0, -1, -631.5, 2220.2, 550.85, 5.57, 86400, 0, 0, '', NULL, 0), -- Knight of the Ebon Blade
(@GUID+102, 93471, 1480, '12', 0, -1, -630.2, 2197.2, 550.85, 0.47, 86400, 0, 0, '', NULL, 0), -- Knight of the Ebon Blade
(@GUID+103, 93491, 1480, '12', 0, 0, -612.4, 2194.1, 550.7, 0.6, 86400, 0, 0, '', NULL, 0), -- Lord Thorval
(@GUID+104, 93509, 1480, '12', 0, 0, -610.7, 2194.8, 550.6, 3.29, 86400, 0, 0, '', NULL, 0), -- Lady Alistra
(@GUID+105, 93548, 1480, '12', 0, 0, -759.7, 2175.4, 632.7, 0.9, 86400, 0, 0, 'npc_icc_scenario_airborne', NULL, 0), -- Voragosa
(@GUID+106, 93549, 1480, '12', 0, 0, -755.1, 2232.8, 624.6, 5.26, 86400, 0, 0, 'npc_icc_scenario_airborne', NULL, 0), -- Frostclutch Whelp
(@GUID+107, 93549, 1480, '12', 0, 0, -736.9, 2170.8, 627.1, 1.68, 86400, 0, 0, 'npc_icc_scenario_airborne', NULL, 0), -- Frostclutch Whelp
(@GUID+108, 93549, 1480, '12', 0, 0, -704.5, 2200.2, 620.9, 2.85, 86400, 0, 0, 'npc_icc_scenario_airborne', NULL, 0), -- Frostclutch Whelp
(@GUID+109, 93550, 1480, '12', 0, 0, -689.5, 2185.4, 589, 2.7, 86400, 0, 0, '', NULL, 0), -- Quartermaster Ozorg
(@GUID+110, 93551, 1480, '12', 0, 0, -712.3, 2154, 589, 1.66, 86400, 0, 0, '', NULL, 0), -- Fester
(@GUID+111, 94735, 1480, '12', 0, 0, -709.9, 2153, 589, 4.28, 86400, 0, 0, '', NULL, 0), -- Grimwing
(@GUID+112, 93471, 1480, '12', 0, -1, -520.2, 2158, 561, 0, 86400, 0, 2, 'npc_icc_scenario_airborne', NULL, 0), -- Knight of the Ebon Blade, circling Acherus
(@GUID+113, 93471, 1480, '12', 0, -1, -571.1, 2281.9, 594.3, 0, 86400, 0, 2, 'npc_icc_scenario_airborne', NULL, 0); -- Knight of the Ebon Blade, circling Acherus
INSERT INTO `creature_addon` (`guid`, `PathId`, `mount`, `StandState`, `AnimTier`, `SheathState`, `emote`) VALUES
(@GUID+1, 0, 0, 0, 0, 1, 506),
(@GUID+13, 0, 0, 0, 0, 1, 333),
(@GUID+14, 0, 0, 0, 0, 1, 333),
(@GUID+15, 0, 0, 0, 0, 1, 333),
(@GUID+16, 0, 0, 0, 0, 1, 333),
(@GUID+17, 0, 0, 0, 0, 1, 333),
(@GUID+21, 14800021, 0, 0, 0, 1, 0),
(@GUID+22, 14800022, 0, 0, 0, 1, 0),
(@GUID+23, 14800023, 0, 0, 0, 1, 0),
(@GUID+24, 14800024, 0, 0, 0, 1, 0),
(@GUID+25, 14800025, 0, 0, 0, 1, 0),
(@GUID+26, 14800026, 0, 0, 0, 1, 0),
(@GUID+27, 14800027, 0, 0, 0, 1, 0),
(@GUID+67, 0, 0, 0, 0, 1, 415),
(@GUID+68, 0, 0, 0, 0, 1, 415),
(@GUID+105, 0, 0, 0, 3, 1, 0),
(@GUID+106, 0, 0, 0, 3, 1, 0),
(@GUID+107, 0, 0, 0, 3, 1, 0),
(@GUID+108, 0, 0, 0, 3, 1, 0),
(@GUID+112, 14800112, 26303, 0, 3, 1, 0),
(@GUID+113, 14800113, 26303, 0, 3, 1, 0);

-- Walks and flights
DELETE FROM `waypoint_path` WHERE `PathId` BETWEEN 14800000 AND 14800999;
DELETE FROM `waypoint_path_node` WHERE `PathId` BETWEEN 14800000 AND 14800999;
INSERT INTO `waypoint_path` (`PathId`, `MoveType`, `Flags`, `Velocity`, `Comment`) VALUES
(14800021, 0, 1, NULL, 'Icecrown Citadel (DK Frost scenario) - Anguished Soul, walking the walkway before Gavinrad'),
(14800022, 0, 1, NULL, 'Icecrown Citadel (DK Frost scenario) - Anguished Soul, walking the walkway before Gavinrad'),
(14800023, 0, 1, NULL, 'Icecrown Citadel (DK Frost scenario) - Spectral Knight, before Halahk'),
(14800024, 0, 1, NULL, 'Icecrown Citadel (DK Frost scenario) - Spectral Knight, before Halahk'),
(14800025, 0, 1, NULL, 'Icecrown Citadel (DK Frost scenario) - Spectral Knight, before Halahk'),
(14800026, 0, 1, NULL, 'Icecrown Citadel (DK Frost scenario) - Spectral Knight, the far floor'),
(14800027, 0, 1, NULL, 'Icecrown Citadel (DK Frost scenario) - Spectral Knight, the walkway before Gavinrad'),
(14800112, 1, 2, 7.7655, 'Icecrown Citadel (DK Frost scenario) - Knight of the Ebon Blade, circling Acherus'),
(14800113, 1, 2, 7.8982, 'Icecrown Citadel (DK Frost scenario) - Knight of the Ebon Blade, circling Acherus'),
(14800900, 0, 0, 2.42, 'Icecrown Citadel (DK Frost scenario) - Highlord Darion Mograine, up the ramp'),
(14800910, 1, 2, 8.3834, 'Icecrown Citadel (DK Frost scenario) - Knight of the Ebon Blade, flying past Acherus 1'),
(14800911, 1, 2, 8.2412, 'Icecrown Citadel (DK Frost scenario) - Knight of the Ebon Blade, flying past Acherus 2'),
(14800912, 1, 2, 8.1749, 'Icecrown Citadel (DK Frost scenario) - Knight of the Ebon Blade, flying past Acherus 3'),
(14800913, 1, 2, 8.1782, 'Icecrown Citadel (DK Frost scenario) - Knight of the Ebon Blade, flying past Acherus 4');
INSERT INTO `waypoint_path_node` (`PathId`, `NodeId`, `PositionX`, `PositionY`, `PositionZ`, `Orientation`, `Delay`) VALUES
(14800021, 0, 4400.7, 2771.2, 357.8, NULL, 3200),
(14800021, 1, 4416.6, 2771.2, 357, NULL, 0),
(14800021, 2, 4427.3, 2771.2, 354.95, NULL, 0),
(14800021, 3, 4435.4, 2771.2, 352.95, NULL, 3200),
(14800022, 0, 4400.7, 2767, 357.8, NULL, 3200),
(14800022, 1, 4416.6, 2767, 357, NULL, 0),
(14800022, 2, 4427.3, 2767, 354.95, NULL, 0),
(14800022, 3, 4435.4, 2767, 352.95, NULL, 3200),
(14800023, 0, 4276.6, 2831.8, 344.19, NULL, 3900),
(14800023, 1, 4283.6, 2839.2, 344.19, NULL, 0),
(14800023, 2, 4291.1, 2848.2, 344.19, NULL, 0),
(14800023, 3, 4306.8, 2860.7, 344.19, NULL, 3900),
(14800024, 0, 4280.7, 2717.1, 344.19, NULL, 3900),
(14800024, 1, 4291.6, 2704.1, 344.19, NULL, 0),
(14800024, 2, 4299.4, 2694.9, 344.19, NULL, 3900),
(14800025, 0, 4282.5, 2702.1, 344.19, NULL, 10000),
(14800025, 1, 4287.9, 2696.6, 344.19, NULL, 10000),
(14800026, 0, 4402.6, 2863.4, 344.19, NULL, 3500),
(14800026, 1, 4412.7, 2854.8, 344.19, NULL, 0),
(14800026, 2, 4415.3, 2842.7, 344.19, NULL, 0),
(14800026, 3, 4429.8, 2827.1, 344.19, NULL, 0),
(14800026, 4, 4446.1, 2821.4, 344.19, NULL, 0),
(14800026, 5, 4450.7, 2814.8, 344.79, NULL, 3500),
(14800027, 0, 4398.6, 2769.1, 357.79, NULL, 3600),
(14800027, 1, 4410.5, 2769, 357.79, NULL, 0),
(14800027, 2, 4424.6, 2769.1, 355.7, NULL, 0),
(14800027, 3, 4437.3, 2769.2, 352.3, NULL, 3600),
(14800112, 0, -520.2, 2158, 561, NULL, 0),
(14800112, 1, -530.2, 2164.6, 561.3, NULL, 0),
(14800112, 2, -557.2, 2179.5, 562.5, NULL, 0),
(14800112, 3, -574.9, 2174.3, 565.4, NULL, 0),
(14800112, 4, -577.3, 2155.1, 568.7, NULL, 0),
(14800112, 5, -556.2, 2131, 569.3, NULL, 0),
(14800112, 6, -512.8, 2099.8, 569.5, NULL, 0),
(14800112, 7, -460.8, 2095.6, 564.4, NULL, 0),
(14800112, 8, -460.7, 2124.2, 559.1, NULL, 0),
(14800112, 9, -494.1, 2147.6, 560.1, NULL, 0),
(14800112, 10, -520.2, 2158, 561, NULL, 0),
(14800113, 0, -571.1, 2281.9, 594.3, NULL, 0),
(14800113, 1, -568.3, 2269.9, 594.3, NULL, 0),
(14800113, 2, -558.8, 2249.8, 594.3, NULL, 0),
(14800113, 3, -536.4, 2241.8, 594.3, NULL, 0),
(14800113, 4, -512.4, 2251.5, 594.3, NULL, 0),
(14800113, 5, -502.7, 2270.4, 594.3, NULL, 0),
(14800113, 6, -512.2, 2300.1, 594.3, NULL, 0),
(14800113, 7, -531, 2335.4, 594.3, NULL, 0),
(14800113, 8, -556.5, 2335.4, 594.3, NULL, 0),
(14800113, 9, -573.4, 2310.6, 594.3, NULL, 0),
(14800113, 10, -571.1, 2281.9, 594.3, NULL, 0),
(14800900, 0, -699, 2210, 537, NULL, 0),
(14800900, 1, -691.3, 2210.3, 542, NULL, 0),
(14800900, 2, -681.9, 2213.6, 545.3, NULL, 0),
(14800910, 0, -564.6, 2103, 576.1, NULL, 0),
(14800910, 1, -562.1, 2118.5, 576.2, NULL, 0),
(14800910, 2, -562.5, 2161.1, 575.3, NULL, 0),
(14800910, 3, -567, 2226.6, 570.6, NULL, 0),
(14800910, 4, -571, 2267.9, 567.9, NULL, 0),
(14800910, 5, -568.4, 2321, 567.3, NULL, 0),
(14800911, 0, -565.9, 2349, 534.2, NULL, 0),
(14800911, 1, -567.7, 2329.4, 534.3, NULL, 0),
(14800911, 2, -561.2, 2268.3, 529.4, NULL, 0),
(14800911, 3, -558.2, 2204.8, 526, NULL, 0),
(14800911, 4, -557.1, 2130.5, 527.6, NULL, 0),
(14800911, 5, -569.1, 2042.3, 528.2, NULL, 0),
(14800911, 6, -585, 2017.6, 539.3, NULL, 0),
(14800912, 0, -547.3, 2357.4, 579.1, NULL, 0),
(14800912, 1, -546.7, 2339.5, 575.1, NULL, 0),
(14800912, 2, -534.3, 2265.2, 573.4, NULL, 0),
(14800912, 3, -537.1, 2206.4, 573.1, NULL, 0),
(14800912, 4, -535.6, 2124, 573.9, NULL, 0),
(14800912, 5, -543.6, 1894.7, 576.9, NULL, 0),
(14800913, 0, -563.4, 2355.1, 618.2, NULL, 0),
(14800913, 1, -563.3, 2337.3, 615.8, NULL, 0),
(14800913, 2, -555.8, 2266.3, 614.2, NULL, 0),
(14800913, 3, -555.2, 2203.4, 610.5, NULL, 0),
(14800913, 4, -555.4, 2120, 610.6, NULL, 0),
(14800913, 5, -571.1, 1900.3, 614, NULL, 0);

-- Object spawns: the citadel's doors and ice, the fragments (free to take from the start), the hilt held in its rest pose
DELETE FROM `gameobject` WHERE `guid` BETWEEN @GUID+0 AND @GUID+999;
DELETE FROM `gameobject_overrides` WHERE `spawnId` BETWEEN @GUID+0 AND @GUID+999;
DELETE FROM `gameobject_addon` WHERE `guid` BETWEEN @GUID+0 AND @GUID+999;
INSERT INTO `gameobject` (`guid`, `id`, `map`, `spawnDifficulties`, `position_x`, `position_y`, `position_z`, `orientation`, `rotation0`, `rotation1`, `rotation2`, `rotation3`, `spawntimesecs`, `animprogress`, `state`, `VerifiedBuild`) VALUES
(@GUID+1, 201825, 1480, '12', -469.5162, 2211.232, 541.1954, 3.1416, 0, 0, -1, 0, 86400, 255, 1, 0), -- Saurfang's Door
(@GUID+2, 202141, 1480, '12', 473.747, -2096.4768, 840.857, 3.1416, 0, 0, -1, 0, 86400, 255, 1, 0), -- Doodad_IceShard_standing02
(@GUID+3, 202142, 1480, '12', 473.7477, -2152.832, 840.857, 4.7124, 0, 0, -0.707107, 0.707107, 86400, 255, 1, 0), -- Doodad_IceShard_standing01
(@GUID+4, 202143, 1480, '12', 533.5599, -2152.831, 840.857, 0, 0, 0, 0, 1, 86400, 255, 1, 0), -- Doodad_IceShard_standing03
(@GUID+5, 202144, 1480, '12', 533.5592, -2096.4758, 840.857, 1.5708, 0, 0, 0.707107, 0.707107, 86400, 255, 1, 0), -- Doodad_IceShard_standing04
(@GUID+6, 202188, 1480, '12', 503.6191, -2124.6504, 836.61, 3.1591, 0, 0, -0.999962, 0.008735, 86400, 255, 0, 0), -- Doodad_Icecrown_ThroneFrostyWind01
(@GUID+7, 202189, 1480, '12', 503.6191, -2124.6504, 836.61, 3.1591, 0, 0, -0.999962, 0.008735, 86400, 255, 1, 0), -- Doodad_Icecrown_ThroneFrostyEdge01
(@GUID+8, 202190, 1480, '12', 503.6191, -2124.6504, 840.5248, 3.1591, 0, 0, -0.999962, 0.008735, 86400, 255, 1, 0), -- Doodad_Icecrown_SnowEdgeWarning01
(@GUID+9, 202244, 1480, '12', -548.9719, 2211.22, 539.277, 3.1416, 0, 0, -1, 0, 86400, 255, 1, 0), -- Scourge Transporter
(@GUID+10, 242436, 1480, '12', 529.5695, -2124.6128, 840.4449, 3.1167, 0, 0, 0.999923, 0.01243, 86400, 255, 1, 0), -- Scourge Transporter
(@GUID+11, 242502, 1480, '12', 504.4896, -2124.408, 840.857, 0.2323, 0, 0, 0.115889, 0.993262, 86400, 255, 1, 0), -- Hilt of Frostmourne
(@GUID+12, 242543, 1480, '12', 426.4323, -2123.8142, 864.8914, 3.1915, 0, 0, -0.999689, 0.024933, 86400, 255, 1, 0), -- Bolvar Fordragon
(@GUID+13, 243404, 1480, '12', 4263.0747, 2819.053, 344.213, 0.9835, 0, 0, 0.472187, 0.881498, 86400, 255, 1, 0), -- Collision Wall
(@GUID+14, 243404, 1480, '12', 4269.7554, 2814.6008, 344.213, 0.9835, 0, 0, 0.472187, 0.881498, 86400, 255, 1, 0), -- Collision Wall
(@GUID+15, 243404, 1480, '12', 4276.0244, 2769.179, 352.1128, 0, 0, 0, 0, 1, 86400, 255, 1, 0), -- Collision Wall
(@GUID+16, 243404, 1480, '12', 4369.0625, 2794.7856, 357.657, 2.2692, 0, 0, 0.906374, 0.422476, 86400, 255, 1, 0), -- Collision Wall
(@GUID+17, 243404, 1480, '12', 4374.23, 2799.0442, 357.657, 2.2692, 0, 0, 0.906374, 0.422476, 86400, 255, 1, 0), -- Collision Wall
(@GUID+18, 243404, 1480, '12', 4454.558, 2791.1372, 348.9658, 1.9418, 0, 0, 0.82538, 0.564577, 86400, 255, 1, 0), -- Collision Wall
(@GUID+19, 243404, 1480, '12', 4462.5254, 2794.2153, 348.9159, 1.9418, 0, 0, 0.82538, 0.564577, 86400, 255, 1, 0), -- Collision Wall
(@GUID+20, 243469, 1480, '12', 4262.244, 2765.5, 348.9291, 5.5962, 0, 0, -0.33679, 0.94158, 86400, 255, 1, 0), -- Ice Fall
(@GUID+21, 243469, 1480, '12', 4356.4243, 2677.0286, 348.0561, 1.5791, 0, 0, 0.710033, 0.704168, 86400, 255, 1, 0), -- Ice Fall
(@GUID+22, 243469, 1480, '12', 4385.2334, 2774.9895, 357.657, 4.737, 0, 0, -0.69835, 0.715757, 86400, 255, 1, 0), -- Ice Fall
(@GUID+23, 243469, 1480, '12', 4451.9263, 2776.073, 349.1408, 5.2435, 0, 0, -0.496759, 0.867888, 86400, 255, 1, 0), -- Ice Fall
(@GUID+24, 243471, 1480, '12', 4386.743, 2774.9114, 357.6627, 3.9517, 0, 0, -0.919074, 0.394085, 86400, 255, 1, 0), -- Ice Fall
(@GUID+25, 243779, 1480, '12', -739.933, 2263.3833, 589.1362, 4.756, 0, 0, -0.691513, 0.722364, 86400, 255, 1, 0), -- Rune Forge
(@GUID+26, 243780, 1480, '12', -734.7778, 2145.3083, 589.1362, 1.6086, 0, 0, 0.72034, 0.693621, 86400, 255, 1, 0), -- Rune Forge
(@GUID+27, 243785, 1480, '12', -716.7775, 2260.0808, 588.8874, 5.1487, 0, 0, -0.537299, 0.843392, 86400, 255, 1, 0), -- Anvil
(@GUID+28, 243786, 1480, '12', -707.7332, 2264.007, 588.8624, 5.0615, 0, 0, -0.573576, 0.819152, 86400, 255, 1, 0), -- Anvil
(@GUID+29, 243787, 1480, '12', -697.133, 2256.7253, 588.8398, 0.9179, 0, 0, 0.443024, 0.89651, 86400, 255, 1, 0), -- Forge
(@GUID+30, 243788, 1480, '12', -680.9293, 2234.734, 588.9057, 2.4376, 0, 0, 0.938691, 0.344759, 86400, 255, 1, 0), -- Anvil
(@GUID+31, 243789, 1480, '12', -687.5099, 2227.3914, 588.9475, 2.3504, 0, 0, 0.922759, 0.385377, 86400, 255, 1, 0), -- Anvil
(@GUID+32, 243790, 1480, '12', -686.1317, 2245.865, 588.8162, 0.9179, 0, 0, 0.443024, 0.89651, 86400, 255, 1, 0), -- Forge
(@GUID+33, 243791, 1480, '12', -706.8781, 2143.4263, 588.9752, 1.1049, 0, 0, 0.524757, 0.851252, 86400, 255, 1, 0), -- Alchemy Lab
(@GUID+34, 244470, 1480, '12', 4239.0713, 2769.8135, 350.9629, 3.1103, 0, 0, 0.999878, 0.015625, 86400, 255, 0, 0), -- Portcullis
(@GUID+35, 244472, 1480, '12', 4198.8906, 2768.9922, 351.0645, 0.2804, 0, 0, 0.13973, 0.99019, 86400, 255, 1, 0), -- Icecrown Bonepile 02
(@GUID+36, 245433, 1480, '12', -797.2488, 2201.76, 588.8794, 0.0436, 0, 0, 0.021814, 0.999762, 86400, 255, 1, 0), -- Soul Forge
(@GUID+37, 251446, 1480, '12', 4357.061, 3071.3276, 354.3624, 4.7124, 0, 0, -0.707107, 0.707107, 86400, 255, 1, 0), -- Doodad_IceCrown_Door_02Collision01
(@GUID+38, 251449, 1480, '12', 4445.7217, 3085.0603, 359.455, 4.7124, 0, 0, -0.707107, 0.707107, 86400, 255, 1, 0), -- Doodad_IceCrown_Portcullis_04
(@GUID+39, 251454, 1480, '12', 4267.7075, 3085.0603, 359.455, 4.7124, 0, 0, -0.707107, 0.707107, 86400, 255, 0, 0), -- Orange Plague Monster Entrance
(@GUID+40, 251458, 1480, '12', 4357.061, 3071.3276, 354.3624, 4.7124, 0, 0, -0.707107, 0.707107, 86400, 255, 1, 0), -- Doodad_IceCrown_Door_02Right01
(@GUID+41, 251459, 1480, '12', 4357.061, 3071.3276, 354.3624, 4.7124, 0, 0, -0.707107, 0.707107, 86400, 255, 1, 0), -- Doodad_IceCrown_Door_02Left01
(@GUID+42, 251460, 1480, '12', 4199.35, 2769.4214, 350.9773, 3.1416, 0, 0, -1, 0, 86400, 255, 1, 0), -- Scourge Transporter
(@GUID+43, 251466, 1480, '12', 4357.0713, 2714.7183, 347.4058, 3.1416, 0, 0, -1, 0, 86400, 255, 1, 0), -- Sigil of the Frostwing
(@GUID+44, 251467, 1480, '12', 4357.0713, 2823.3926, 347.4058, 3.1416, 0, 0, -1, 0, 86400, 255, 1, 0), -- Plague Sigil
(@GUID+45, 251468, 1480, '12', 4412.034, 2769.3286, 347.4058, 3.1416, 0, 0, -1, 0, 86400, 255, 1, 0), -- Bloodwing Sigil
(@GUID+46, 251469, 1480, '12', 4356.4487, 2653.266, 350.888, 4.7124, 0, 0, -0.707107, 0.707107, 86400, 255, 1, 0), -- Frostwing Door
(@GUID+47, 251470, 1480, '12', 4476.1963, 2769.8477, 350.7499, 3.1416, 0, 0, -1, 0, 86400, 255, 1, 0), -- Bloodwing Door
(@GUID+48, 251471, 1480, '12', 4356.928, 2769.41, 355.9551, 3.927, 0, 0, -0.923879, 0.382686, 86400, 255, 1, 0), -- Scourge Transporter
(@GUID+49, 251882, 1480, '12', 4262.204, 2765.5364, 351.1211, 4.8639, 0.157247, -0.15021, -0.634011, 0.742119, 86400, 255, 1, 0), -- Fragment of Frostmourne
(@GUID+50, 251884, 1480, '12', 4356.559, 2676.8264, 350.2382, 1.0527, 0.017596, -0.017894, 0.502369, 0.864289, 86400, 255, 1, 0), -- Fragment of Frostmourne
(@GUID+51, 251885, 1480, '12', 4452.0747, 2775.9219, 351.3703, 5.0316, 0.085051, -0.055464, -0.58311, 0.806023, 86400, 255, 1, 0), -- Fragment of Frostmourne
(@GUID+52, 251886, 1480, '12', 4385.6553, 2775.0269, 359.8834, 6.0191, 0.104655, -0.012332, -0.131089, 0.985754, 86400, 255, 1, 0), -- Fragment of Frostmourne
(@GUID+53, 252971, 1480, '12', -758.1928, 2181.585, 534.8444, 0.8465, 0, 0, 0.410718, 0.911762, 86400, 255, 1, 0), -- Libram of the Dead
(@GUID+54, 255920, 1480, '12', -752.9479, 2202.8801, 535.744, 3.1764, 0, 0, -0.999848, 0.017415, 86400, 255, 1, 0), -- Death Gate to Dalaran
(@GUID+55, 265527, 1480, '12', 4356.8804, 2700.0383, 355.2534, 4.7409, 0, 0, -0.696959, 0.717111, 86400, 255, 1, 0); -- Collision Wall
INSERT INTO `gameobject_overrides` (`spawnId`, `faction`, `flags`) VALUES
(@GUID+1, 0, 32),
(@GUID+2, 0, 32),
(@GUID+3, 0, 32),
(@GUID+4, 0, 32),
(@GUID+5, 0, 32),
(@GUID+6, 0, 32),
(@GUID+7, 0, 32),
(@GUID+8, 0, 32),
(@GUID+9, 0, 262192),
(@GUID+10, 0, 48),
(@GUID+12, 0, 48),
(@GUID+13, 0, 8192),
(@GUID+14, 0, 8192),
(@GUID+15, 0, 8192),
(@GUID+16, 0, 8192),
(@GUID+17, 0, 8192),
(@GUID+18, 0, 8192),
(@GUID+19, 0, 8192),
(@GUID+20, 0, 8192),
(@GUID+21, 0, 8192),
(@GUID+22, 0, 8192),
(@GUID+23, 0, 8192),
(@GUID+24, 0, 8192),
(@GUID+25, 0, 32),
(@GUID+26, 0, 32),
(@GUID+27, 0, 32),
(@GUID+28, 0, 32),
(@GUID+29, 0, 32),
(@GUID+30, 0, 32),
(@GUID+31, 0, 32),
(@GUID+32, 0, 32),
(@GUID+33, 0, 32),
(@GUID+34, 0, 32),
(@GUID+36, 0, 270336),
(@GUID+37, 0, 32),
(@GUID+38, 0, 32),
(@GUID+39, 0, 32),
(@GUID+40, 0, 32),
(@GUID+41, 0, 32),
(@GUID+43, 0, 32),
(@GUID+44, 0, 32),
(@GUID+45, 0, 32),
(@GUID+46, 0, 32),
(@GUID+47, 0, 32),
(@GUID+55, 0, 8192);
INSERT INTO `gameobject_addon` (`guid`, `AIAnimKitID`) VALUES
(@GUID+11, 5836);
UPDATE `gameobject_template` SET `ScriptName`='go_icc_scenario_hilt_of_frostmourne' WHERE `entry`=242502;
UPDATE `gameobject_template` SET `ScriptName`='' WHERE `entry`=247386;

-- Conversations. The Lich King speaks as a talking head without a body in the world
DELETE FROM `conversation_template` WHERE `Id` IN (738, 740, 741, 742, 743, 744, 749, 750, 751, 752, 753, 3738, 3842) OR `Id` BETWEEN 14800000 AND 14800099;
DELETE FROM `conversation_actors` WHERE `ConversationId` IN (738, 740, 741, 742, 743, 744, 749, 750, 751, 752, 753, 3738, 3842) OR `ConversationId` BETWEEN 14800000 AND 14800099;
DELETE FROM `conversation_line_template` WHERE `Id` IN (8322, 8323, 8324, 8325, 8326, 8708, 8709, 1773, 1761, 1762, 1768, 1769, 1770, 1771, 1785, 1782, 1783, 1784, 1786, 1787, 1788, 1789);
INSERT INTO `conversation_template` (`Id`, `FirstLineId`, `LastLineEndTime`, `Flags`, `ScriptName`, `VerifiedBuild`) VALUES
(738, 1761, 29111, 0, '', 0),
(740, 1768, 18847, 0, '', 0),
(741, 1769, 19030, 0, '', 0),
(742, 1770, 19269, 0, '', 0),
(743, 1771, 17652, 0, '', 0),
(744, 1773, 12258, 0, '', 0),
(749, 1782, 32958, 0, '', 0),
(750, 1784, 13977, 0, '', 0),
(751, 1785, 20553, 0, '', 0),
(752, 1786, 25555, 0, '', 0),
(753, 1788, 22136, 0, '', 0),
(3738, 8322, 43421, 0, '', 0),
(3842, 8708, 12754, 0, '', 0);
INSERT INTO `conversation_line_template` (`Id`, `StartTime`, `UiCameraID`, `ActorIdx`, `Flags`, `VerifiedBuild`) VALUES
(1761, 0, 270, 0, 0, 0),
(1762, 18164, 270, 0, 0, 0),
(1768, 0, 270, 0, 0, 0),
(1769, 0, 270, 0, 0, 0),
(1770, 0, 270, 0, 0, 0),
(1771, 0, 270, 0, 0, 0),
(1773, 0, 270, 0, 0, 0),
(1782, 0, 270, 0, 0, 0),
(1783, 16668, 270, 0, 0, 0),
(1784, 0, 270, 0, 0, 0),
(1785, 0, 270, 0, 0, 0),
(1786, 0, 270, 0, 0, 0),
(1787, 13183, 270, 0, 0, 0),
(1788, 0, 270, 0, 0, 0),
(1789, 9904, 270, 0, 0, 0),
(8322, 0, 0, 0, 0, 0),
(8323, 8501, 0, 0, 0, 0),
(8324, 18795, 0, 0, 0, 0),
(8325, 27930, 0, 0, 0, 0),
(8326, 37440, 0, 0, 0, 0),
(8708, 0, 0, 0, 0, 0),
(8709, 9364, 0, 1, 0, 0);
INSERT INTO `conversation_actors` (`ConversationId`, `ConversationActorId`, `ConversationActorGuid`, `Idx`, `CreatureId`, `CreatureDisplayInfoId`, `NoActorObject`, `ActivePlayerObject`, `VerifiedBuild`) VALUES
(3738, 48262, @GUID+0, 0, 0, 0, 0, 0, 0),
(3842, 55809, @GUID+71, 0, 0, 0, 0, 0, 0),
(3842, 55808, @GUID+72, 1, 0, 0, 0, 0, 0),
(738, 48432, 0, 0, 99456, 64011, 1, 0, 0),
(740, 48432, 0, 0, 99456, 64011, 1, 0, 0),
(741, 48432, 0, 0, 99456, 64011, 1, 0, 0),
(742, 48432, 0, 0, 99456, 64011, 1, 0, 0),
(743, 48432, 0, 0, 99456, 64011, 1, 0, 0),
(744, 48432, 0, 0, 99456, 64011, 1, 0, 0),
(749, 48432, 0, 0, 99456, 64011, 1, 0, 0),
(750, 48432, 0, 0, 99456, 64011, 1, 0, 0),
(751, 48432, 0, 0, 99456, 64011, 1, 0, 0),
(752, 48432, 0, 0, 99456, 64011, 1, 0, 0),
(753, 48432, 0, 0, 99456, 64011, 1, 0, 0);
DELETE FROM `scene_template` WHERE `SceneId` IN (1071, 14800001);
INSERT INTO `scene_template` (`SceneId`, `Flags`, `ScriptPackageID`, `ScriptName`) VALUES
(1071, 16, 1466, '');

-- Words
DELETE FROM `creature_text` WHERE `CreatureID` IN (93948, 93949, 93950, 93951, 93963, 94913, 94982, 95433, 95434, 97595);
INSERT INTO `creature_text` (`CreatureID`, `GroupID`, `ID`, `Text`, `Type`, `Language`, `Probability`, `Emote`, `Duration`, `Sound`, `BroadcastTextId`, `TextRange`, `comment`) VALUES
(93948, 0, 0, 'Did that traitor of a prince send you? So be it, I''ll show no mercy!', 12, 0, 100, 0, 0, 0, 95627, 0, 'Baelgun Flamebeard - pull'),
(93948, 1, 0, 'What... what have I done?', 12, 0, 100, 0, 0, 0, 95628, 0, 'Baelgun Flamebeard - death'),
(93948, 2, 0, 'You an'' that prince of yours are gonna pay for what he did to ole'' Muradin!', 12, 0, 100, 0, 0, 0, 96952, 0, 'Baelgun Flamebeard - during the fight'),
(93949, 0, 0, 'The king may have fallen but I will never abandon Lordaeron!', 12, 0, 100, 0, 0, 0, 96951, 0, 'Halahk the Deathbringer - pull'),
(93949, 1, 0, 'The Light... no...', 12, 0, 100, 0, 0, 0, 96953, 0, 'Halahk the Deathbringer - death'),
(93950, 0, 0, 'You unholy monster! The righteous fury of the Light will tear you apart!', 12, 0, 100, 0, 0, 0, 96954, 0, 'Magroth the Defender - pull'),
(93950, 1, 0, 'Peace... at... last...', 12, 0, 100, 0, 0, 0, 96955, 0, 'Magroth the Defender - death'),
(93951, 0, 0, 'The Silver Hand will remove your blight from this world!', 12, 0, 100, 0, 0, 0, 96956, 0, 'Gavinrad the Cruel - pull'),
(93951, 1, 0, 'The pain... is over...', 12, 0, 100, 0, 0, 0, 96957, 0, 'Gavinrad the Cruel - death'),
(94913, 0, 0, 'For Lordaeron!', 12, 0, 100, 0, 0, 0, 96975, 0, 'Phantom Mage - pull'),
(94913, 0, 1, 'Meet your second death, undead filth!', 12, 0, 100, 0, 0, 0, 96976, 0, 'Phantom Mage - pull'),
(94913, 0, 2, 'Repel the intruder!', 12, 0, 100, 0, 0, 0, 96977, 0, 'Phantom Mage - pull'),
(94913, 0, 3, 'To arms!', 12, 0, 100, 0, 0, 0, 96978, 0, 'Phantom Mage - pull'),
(95434, 0, 0, 'For Lordaeron!', 12, 0, 100, 0, 0, 0, 96975, 0, 'Phantom Swordsman - pull'),
(95434, 0, 1, 'Meet your second death, undead filth!', 12, 0, 100, 0, 0, 0, 96976, 0, 'Phantom Swordsman - pull'),
(95434, 0, 2, 'Repel the intruder!', 12, 0, 100, 0, 0, 0, 96977, 0, 'Phantom Swordsman - pull'),
(95434, 0, 3, 'To arms!', 12, 0, 100, 0, 0, 0, 96978, 0, 'Phantom Swordsman - pull'),
(95433, 0, 0, 'Quel''Thalas will never fall!', 12, 0, 100, 0, 0, 0, 96948, 0, 'Anguished Soul - pull'),
(95433, 0, 1, 'You are not welcome here!', 12, 0, 100, 0, 0, 0, 96949, 0, 'Anguished Soul - pull'),
(95433, 0, 2, 'You shall not pass!', 12, 0, 100, 0, 0, 0, 96950, 0, 'Anguished Soul - pull'),
(97595, 0, 0, 'The gargoyles lift off from their pressure plates and the portcullis slams shut!', 41, 0, 100, 0, 0, 0, 99548, 0, 'Pressure Plate - the gargoyles lift off'),
(93963, 0, 0, 'Yes... you are right... I will bear any curse to have my revenge...', 12, 0, 100, 0, 0, 0, 96851, 0, 'Echo of Arthas Menethil'),
(93963, 1, 0, 'What? An intruder! You won''t stop me! Frostmourne will be mine!', 12, 0, 100, 0, 0, 0, 96854, 0, 'Echo of Arthas Menethil'),
(93963, 2, 0, 'Nothing will stand in the way of my vengeance!', 12, 0, 100, 0, 0, 0, 97555, 0, 'Echo of Arthas Menethil'),
(93963, 3, 0, 'Feel the icy chill of death around you!', 12, 0, 100, 0, 0, 0, 97087, 0, 'Echo of Arthas Menethil'),
(93963, 4, 0, 'Argh! The darkness... I can''t... I...', 12, 0, 100, 0, 0, 0, 96860, 0, 'Echo of Arthas Menethil'),
(93963, 5, 0, 'ARRGHHHHHH!!!', 12, 0, 100, 0, 0, 0, 96861, 0, 'Echo of Arthas Menethil'),
(93963, 6, 0, 'I see... only darkness... before me.', 12, 0, 100, 0, 0, 0, 97556, 0, 'Echo of Arthas Menethil'),
(94982, 0, 0, 'Take up the blade, Arthas Menethil. Embrace your destiny!', 12, 0, 100, 1, 0, 0, 96850, 0, 'Echo of Ner''zhul'),
(94982, 1, 0, 'How dare you interfere! His soul belongs to ME!', 12, 0, 100, 603, 0, 0, 96858, 0, 'Echo of Ner''zhul'),
(94982, 2, 0, 'Let the darkness consume you! Feast upon the souls of the damned!', 12, 0, 100, 603, 0, 0, 96900, 0, 'Echo of Ner''zhul'),
(94982, 3, 0, '|TInterface\\Icons\\spell_shadow_deadofnight.blp:20|t Cull the scourge before they are sacrificed!', 41, 0, 100, 0, 0, 0, 96904, 0, 'Echo of Ner''zhul'),
(94982, 4, 0, 'Curse you, interloper! All my plans... ruined!', 12, 0, 100, 603, 0, 0, 97102, 0, 'Echo of Ner''zhul');

-- Area triggers of the spells
DELETE FROM `areatrigger_template` WHERE `Id` IN (4589, 4872, 4875, 5662, 5663, 5664) AND `IsCustom`=0;
INSERT INTO `areatrigger_template` (`Id`, `IsCustom`, `Flags`, `VerifiedBuild`) VALUES
(4589, 0, 0, 0),
(4872, 0, 0, 0),
(4875, 0, 0, 0),
(5662, 0, 0, 0),
(5663, 0, 0, 0),
(5664, 0, 0, 0);
DELETE FROM `areatrigger_create_properties` WHERE (`Id` IN (4589, 4872, 4875, 5662, 5663, 5664) AND `IsCustom`=0) OR (`Id` IN (14800006, 14800007) AND `IsCustom`=1);
INSERT INTO `areatrigger_create_properties` (`Id`, `IsCustom`, `AreaTriggerId`, `IsAreatriggerCustom`, `Speed`, `Shape`, `ShapeData0`, `ShapeData1`, `ShapeData2`, `ShapeData3`, `ShapeData4`, `ShapeData5`, `ScriptName`) VALUES
(4589, 0, 4589, 0, 1, 0, 1.2, 1.2, 0, 0, 0, 0, 'areatrigger_icc_scenario_razor_ice'),
(4872, 0, 4872, 0, 1, 1, 2.5, 12.5, 10, 2.5, 12.5, 10, 'areatrigger_icc_scenario_freezing_blast'),
(4875, 0, 4875, 0, 1, 1, 11.5, 10.5, 10, 11.5, 10.5, 10, 'areatrigger_icc_scenario_freezing_winds'),
(5662, 0, 5662, 0, 6, 0, 1.5, 1.5, 0, 0, 0, 0, ''),
(5663, 0, 5663, 0, 1, 0, 8, 8, 0, 0, 0, 0, 'areatrigger_icc_scenario_consecration'),
(5664, 0, 5664, 0, 15, 1, 1.5, 1.5, 2, 1.5, 1.5, 2, 'areatrigger_icc_scenario_void_barrage'),
(14800007, 1, 14800007, 1, 1, 0, 6, 6, 0, 0, 0, 0, '');
DELETE FROM `areatrigger_create_properties_spline_point` WHERE `AreaTriggerCreatePropertiesId` IN (5662, 5664) AND `IsCustom`=0;
INSERT INTO `areatrigger_create_properties_spline_point` (`AreaTriggerCreatePropertiesId`, `IsCustom`, `Idx`, `X`, `Y`, `Z`, `VerifiedBuild`) VALUES
(5662, 0, 0, 0, 0, 0, 0),
(5662, 0, 1, 0, 0, 0, 0),
(5662, 0, 2, 15, 0, 0, 0),
(5662, 0, 3, 15, 0, 0, 0),
(5664, 0, 0, 0, 0, 0, 0),
(5664, 0, 1, 0, 0, 0, 0),
(5664, 0, 2, 70, 0, 0, 0),
(5664, 0, 3, 70, 0, 0, 0);
DELETE FROM `areatrigger_template` WHERE `Id` IN (14800006, 14800007) AND `IsCustom`=1;
INSERT INTO `areatrigger_template` (`Id`, `IsCustom`, `Flags`, `VerifiedBuild`) VALUES
(14800007, 1, 1, 0);
DELETE FROM `areatrigger` WHERE `SpawnId` IN (14800007, 14800008);
INSERT INTO `areatrigger` (`SpawnId`, `AreaTriggerCreatePropertiesId`, `IsCustom`, `MapId`, `SpawnDifficulties`, `PosX`, `PosY`, `PosZ`, `Orientation`, `ScriptName`, `Comment`) VALUES
(14800008, 14800007, 1, 1480, '12', -596, 2210, 550, 0, 'at_icc_scenario_dagnar_and_minerva', 'Icecrown Citadel (DK Frost scenario) - the armory stairs: Dagnar and Minerva hurry up');

-- Spells: where they lead, whom they touch, their scripts
DELETE FROM `spell_target_position` WHERE `ID` IN (186389, 197962, 186426, 191275, 200719);
INSERT INTO `spell_target_position` (`ID`, `EffectIndex`, `OrderIndex`, `MapID`, `PositionX`, `PositionY`, `PositionZ`, `Orientation`, `VerifiedBuild`) VALUES
(197962, 1, 0, 1480, 490.38, -2523.28, 1049.87, 0.022, 0),
(186426, 1, 0, 1480, 508.09, -2124.61, 840.86, 3.14159, 0),
(191275, 0, 0, 1220, -1442.81, 1160.91, 275.26, NULL, 0),
(200719, 1, 0, 1480, 495.29, -2541.57, 1049.87, NULL, 0),
(200719, 1, 1, 1480, 519.81, -2529.72, 1049.87, NULL, 0),
(200719, 1, 2, 1480, 493.3, -2505.47, 1049.87, NULL, 0),
(200719, 1, 3, 1480, 482.86, -2530.49, 1049.87, NULL, 0),
(200719, 1, 4, 1480, 511.03, -2542.23, 1049.87, NULL, 0),
(200719, 1, 5, 1480, 512.1, -2504.67, 1049.87, NULL, 0);
DELETE FROM `conditions` WHERE `SourceTypeOrReferenceId`=13 AND `SourceEntry` IN (186426, 189060, 189065, 189066, 192033, 200697);
INSERT INTO `conditions` (`SourceTypeOrReferenceId`, `SourceGroup`, `SourceEntry`, `SourceId`, `ElseGroup`, `ConditionTypeOrReference`, `ConditionTarget`, `ConditionValue1`, `ConditionValue2`, `ConditionValue3`, `NegativeCondition`, `Comment`) VALUES
(13, 2, 186426, 0, 0, 31, 0, 4, 0, 0, 0, 'Teleport Players on Victory - target players'),
(13, 1, 189060, 0, 0, 31, 0, 3, 93963, 0, 0, 'Merge - target the Echo of Arthas Menethil'),
(13, 1, 189065, 0, 0, 31, 0, 3, 93963, 0, 0, 'Merge - target the Echo of Arthas Menethil'),
(13, 1, 189066, 0, 0, 31, 0, 3, 93963, 0, 0, 'Merge - target the Echo of Arthas Menethil'),
(13, 1, 192033, 0, 0, 31, 0, 3, 97275, 0, 0, 'Freezing Winds - target Freezing Winds'),
(13, 3, 200697, 0, 0, 31, 0, 4, 0, 0, 0, 'Void Barrage - target players');
DELETE FROM `spell_script_names` WHERE `ScriptName` IN ('spell_icc_scenario_freezing_winds_channel', 'spell_icc_scenario_freezing_winds_push');
INSERT INTO `spell_script_names` (`spell_id`, `ScriptName`) VALUES
(192033, 'spell_icc_scenario_freezing_winds_channel'),
(192037, 'spell_icc_scenario_freezing_winds_push');

-- Acherus: Mograine where the sniff has him, and the waygate's landing above
UPDATE `creature` SET `position_x`=-1507.17, `position_y`=1048.1, `position_z`=260.49, `orientation`=1.82 WHERE `guid` IN (12207000, 12207001) AND `id` IN (93437, 113695);
