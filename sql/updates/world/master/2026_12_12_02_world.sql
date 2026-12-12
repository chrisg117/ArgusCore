-- lint: z 15220033 the eye floats
-- lint: z 15220034 the eye floats
-- lint: z 15220035 the eye floats
-- lint: z 15220036 the eye floats
-- lint: z 15220037 the eye floats
-- lint: z 15220038 the eye floats
-- lint: z 15220039 the eye floats
-- lint: z 15220040 the eye floats
-- lint: z 15220041 the eye floats
-- lint: z 15220042 the eye floats
-- lint: z 15220043 the eye floats
-- lint: z 15220044 the eye floats
-- The New Blood (scenario 962, map 1522): the prison's other demons, and the fel fires of the escape. Checked against the
-- live recording ixhKSduj8u8: Sunderers on the ramp (4:56), Scavengers by Jubeka's pillar (5:12), Felbound Eyes beside
-- the Torturers (5:46), Jailers before the fel wall (6:40), All-Seeing Eyes round Nelach in the rune circle (7:54), and the
-- fires on both sides of the way out from "Burn in fel fire!" on (9:40-10:06).

-- The demons shipped at level 1 and friendly; they spawn nowhere else
UPDATE `creature_template` SET `faction`=16 WHERE `entry` IN (98876, 98889, 101059, 101751, 101715, 98874, 101755);
UPDATE `creature_template_difficulty` SET `MinLevel`=110, `MaxLevel`=110, `LevelScalingMin`=98, `LevelScalingMax`=110 WHERE `DifficultyID`=0 AND `Entry` IN (98876, 98889, 101059, 101751, 101715, 98874, 101755);
-- the two kinds of eye float (CREATURE_STATIC_FLAG_FLOATING)
UPDATE `creature_template_difficulty` SET `StaticFlags1`=`StaticFlags1`|0x20000000 WHERE `DifficultyID`=0 AND `Entry` IN (98889, 101059);

-- Nelach's companions hold their place and burn the warlock with their gaze (7:54)
UPDATE `creature_template` SET `AIName`='SmartAI' WHERE `entry`=101059;
DELETE FROM `smart_scripts` WHERE `source_type`=0 AND `entryorguid`=101059;
INSERT INTO `smart_scripts` (`entryorguid`, `source_type`, `id`, `link`, `event_type`, `event_phase_mask`, `event_chance`, `event_flags`, `event_param1`, `event_param2`, `event_param3`, `event_param4`, `action_type`, `action_param1`, `action_param2`, `target_type`, `comment`) VALUES
(101059, 0, 0, 0, 4, 0, 100, 0, 0, 0, 0, 0, 21, 0, 0, 1, 'All-Seeing Eye - On Aggro - Disable Combat Movement'),
(101059, 0, 1, 0, 0, 0, 100, 0, 500, 1500, 2000, 3000, 11, 188513, 0, 2, 'All-Seeing Eye - IC Update - Cast Searing Gaze on victim');

-- 132920: Creature.db2, the row with the Sunderer's display (109606)
DELETE FROM `creature_equip_template` WHERE `CreatureID` IN (99397, 98874, 101755);
INSERT INTO `creature_equip_template` (`CreatureID`, `ID`, `ItemID1`, `ItemID2`, `ItemID3`, `VerifiedBuild`) VALUES
(99397, 1, 132920, 132920, 0, 0),
(98874, 1, 127651, 127651, 0, 0),
(101755, 1, 80979, 0, 0, 0);

-- Only in 962, like the rest of its spawns
DELETE FROM `conditions` WHERE `SourceTypeOrReferenceId`=32 AND `SourceGroup`=3 AND `SourceEntry` IN (98876, 98889, 101059, 101751, 101715, 98874, 101755);
INSERT INTO `conditions` (`SourceTypeOrReferenceId`, `SourceGroup`, `SourceEntry`, `SourceId`, `ElseGroup`, `ConditionTypeOrReference`, `ConditionTarget`, `ConditionValue1`, `ConditionValue2`, `ConditionValue3`, `NegativeCondition`, `Comment`) VALUES
(32, 3, 98876, 0, 0, 47, 0, 40731, 8, 0, 1, '962 spawn 98876: not in 998'),
(32, 3, 98889, 0, 0, 47, 0, 40731, 8, 0, 1, '962 spawn 98889: not in 998'),
(32, 3, 101059, 0, 0, 47, 0, 40731, 8, 0, 1, '962 spawn 101059: not in 998'),
(32, 3, 101751, 0, 0, 47, 0, 40731, 8, 0, 1, '962 spawn 101751: not in 998'),
(32, 3, 101715, 0, 0, 47, 0, 40731, 8, 0, 1, '962 spawn 101715: not in 998'),
(32, 3, 98874, 0, 0, 47, 0, 40731, 8, 0, 1, '962 spawn 98874: not in 998'),
(32, 3, 101755, 0, 0, 47, 0, 40731, 8, 0, 1, '962 spawn 101755: not in 998');

DELETE FROM `creature` WHERE `guid` BETWEEN 15220016 AND 15220055;
INSERT INTO `creature` (`guid`, `id`, `map`, `zoneId`, `areaId`, `spawnDifficulties`, `PhaseId`, `PhaseGroup`, `modelid`, `equipment_id`, `position_x`, `position_y`, `position_z`, `orientation`, `spawntimesecs`, `wander_distance`, `currentwaypoint`, `MovementType`, `ScriptName`, `VerifiedBuild`) VALUES
(15220016, 98876, 1522, 0, 0, '12', 0, 0, 0, 0, 2924.21, 1073.02, 216.67, 5.272, 7200, 3, 0, 1, '', 0),
(15220017, 98876, 1522, 0, 0, '12', 0, 0, 0, 0, 3015.04, 1179.58, 221.37, 0.811, 7200, 3, 0, 1, '', 0),
(15220018, 98876, 1522, 0, 0, '12', 0, 0, 0, 0, 2971.73, 1206.24, 221.37, 0.141, 7200, 3, 0, 1, '', 0),
(15220019, 98876, 1522, 0, 0, '12', 0, 0, 0, 0, 3013.09, 1182.08, 221.37, 0.115, 7200, 3, 0, 1, '', 0),
(15220020, 98876, 1522, 0, 0, '12', 0, 0, 0, 0, 2921.25, 1066.62, 216.84, 0.487, 7200, 3, 0, 1, '', 0),
(15220021, 98876, 1522, 0, 0, '12', 0, 0, 0, 0, 3013.98, 1123.97, 221.95, 4.501, 7200, 3, 0, 1, '', 0),
(15220022, 98876, 1522, 0, 0, '12', 0, 0, 0, 0, 2931.50, 1124.49, 221.35, 0.238, 7200, 3, 0, 1, '', 0),
(15220023, 98876, 1522, 0, 0, '12', 0, 0, 0, 0, 2921.60, 1070.18, 216.64, 5.610, 7200, 3, 0, 1, '', 0),
(15220024, 98876, 1522, 0, 0, '12', 0, 0, 0, 0, 2971.62, 1203.28, 221.37, 0.694, 7200, 3, 0, 1, '', 0),
(15220025, 98876, 1522, 0, 0, '12', 0, 0, 0, 0, 2932.99, 1128.22, 221.66, 5.140, 7200, 3, 0, 1, '', 0),
(15220026, 98876, 1522, 0, 0, '12', 0, 0, 0, 0, 2924.48, 1149.50, 221.35, 4.086, 7200, 3, 0, 1, '', 0),
(15220027, 99397, 1522, 0, 0, '12', 0, 0, 0, 1, 2948.96, 1164.99, 219.74, 3.774, 7200, 0, 0, 0, 'npc_dreadscar_scenario_hostile', 0),
(15220028, 99397, 1522, 0, 0, '12', 0, 0, 0, 1, 3075.69, 1005.18, 252.25, 1.948, 7200, 0, 0, 0, 'npc_dreadscar_scenario_hostile', 0),
(15220029, 99397, 1522, 0, 0, '12', 0, 0, 0, 1, 3095.00, 1009.93, 252.49, 2.115, 7200, 0, 0, 0, 'npc_dreadscar_scenario_hostile', 0),
(15220030, 99397, 1522, 0, 0, '12', 0, 0, 0, 1, 3029.20, 977.35, 257.96, 1.763, 7200, 0, 0, 0, 'npc_dreadscar_scenario_hostile', 0),
(15220031, 99397, 1522, 0, 0, '12', 0, 0, 0, 1, 3127.67, 1012.55, 246.45, 2.269, 7200, 0, 0, 0, 'npc_dreadscar_scenario_hostile', 0),
(15220032, 99397, 1522, 0, 0, '12', 0, 0, 0, 1, 3124.34, 873.92, 247.24, 1.531, 7200, 0, 0, 0, 'npc_dreadscar_scenario_hostile', 0),
(15220033, 98889, 1522, 0, 0, '12', 0, 0, 0, 0, 2925.78, 1171.08, 224.63, 6.214, 7200, 0, 0, 0, '', 0),
(15220034, 98889, 1522, 0, 0, '12', 0, 0, 0, 0, 2895.44, 1099.69, 227.70, 4.943, 7200, 0, 0, 0, '', 0),
(15220035, 98889, 1522, 0, 0, '12', 0, 0, 0, 0, 2897.38, 1107.95, 224.41, 1.031, 7200, 0, 0, 0, '', 0),
(15220036, 98889, 1522, 0, 0, '12', 0, 0, 0, 0, 2961.46, 1069.90, 226.24, 1.269, 7200, 0, 0, 0, '', 0),
(15220037, 98889, 1522, 0, 0, '12', 0, 0, 0, 0, 2923.44, 1165.65, 224.27, 6.214, 7200, 0, 0, 0, '', 0),
(15220038, 98889, 1522, 0, 0, '12', 0, 0, 0, 0, 2961.46, 1061.18, 222.29, 5.013, 7200, 0, 0, 0, '', 0),
(15220039, 101059, 1522, 0, 0, '12', 0, 0, 0, 0, 3076.15, 973.31, 257.46, 2.669, 7200, 0, 0, 0, '', 0),
(15220040, 101059, 1522, 0, 0, '12', 0, 0, 0, 0, 3103.22, 962.13, 258.84, 3.462, 7200, 0, 0, 0, '', 0),
(15220041, 101059, 1522, 0, 0, '12', 0, 0, 0, 0, 3089.19, 961.16, 262.33, 6.052, 7200, 0, 0, 0, '', 0),
(15220042, 101059, 1522, 0, 0, '12', 0, 0, 0, 0, 3111.56, 980.65, 257.46, 0.556, 7200, 0, 0, 0, '', 0),
(15220043, 101059, 1522, 0, 0, '12', 0, 0, 0, 0, 3078.14, 953.33, 257.46, 3.464, 7200, 0, 0, 0, '', 0),
(15220044, 101059, 1522, 0, 0, '12', 0, 0, 0, 0, 3116.83, 959.85, 257.46, 5.952, 7200, 0, 0, 0, '', 0),
(15220045, 101751, 1522, 0, 0, '12', 0, 0, 0, 0, 3164.76, 1047.92, 245.41, 4.155, 7200, 0, 0, 0, '', 0),
(15220046, 101751, 1522, 0, 0, '12', 0, 0, 0, 0, 2989.03, 958.12, 254.57, 0.758, 7200, 0, 0, 0, '', 0),
(15220047, 101751, 1522, 0, 0, '12', 0, 0, 0, 0, 3194.42, 982.09, 246.69, 3.277, 7200, 0, 0, 0, '', 0),
(15220048, 101751, 1522, 0, 0, '12', 0, 0, 0, 0, 3188.76, 933.22, 245.28, 3.003, 7200, 0, 0, 0, '', 0),
(15220049, 98878, 1522, 0, 0, '12', 0, 0, 0, 0, 2924.09, 1168.69, 221.37, 5.781, 7200, 0, 0, 0, '', 0),
(15220050, 101715, 1522, 0, 0, '12', 0, 0, 0, 0, 2996.20, 1079.39, 221.34, 3.570, 7200, 0, 0, 0, '', 0),
(15220051, 101715, 1522, 0, 0, '12', 0, 0, 0, 0, 3025.47, 1075.00, 221.15, 2.484, 7200, 0, 0, 0, '', 0),
(15220052, 101715, 1522, 0, 0, '12', 0, 0, 0, 0, 3036.53, 1107.96, 222.26, 2.463, 7200, 0, 0, 0, '', 0),
(15220053, 98874, 1522, 0, 0, '12', 0, 0, 0, 1, 3022.19, 957.03, 255.06, 0.024, 7200, 0, 0, 0, '', 0),
(15220054, 98874, 1522, 0, 0, '12', 0, 0, 0, 1, 3023.36, 936.31, 253.74, 0.024, 7200, 0, 0, 0, '', 0),
(15220055, 101755, 1522, 0, 0, '12', 0, 0, 0, 1, 2997.76, 948.73, 254.57, 2.384, 7200, 0, 0, 0, '', 0);

-- The stand-ins these replace: the Jailer at Zinnin's pillar (the recording has only the Torturer and two eyes there) and
-- the Felhound at Jubeka's (two Scavengers). The ramp's first Sunderer moves to his place
DELETE FROM `creature` WHERE `guid` IN (15220005, 15220012);
UPDATE `creature` SET `position_x`=2957.35, `position_y`=1146.56, `position_z`=217.10, `orientation`=3.62, `equipment_id`=1 WHERE `guid`=15220011;
-- Nelach waits in the rune circle: the recording's "I see... intruders!" has him there, 22 yd from the warlock
UPDATE `creature` SET `position_x`=3095.80, `position_y`=970.70, `position_z`=257.69, `orientation`=1.40 WHERE `guid`=15220008;
DELETE FROM `creature_formations` WHERE `leaderGUID`=15220008;
INSERT INTO `creature_formations` (`leaderGUID`, `memberGUID`, `dist`, `angle`, `groupAI`, `point_1`, `point_2`) VALUES
(15220008, 15220008, 0, 0, 3, 0, 0),
(15220008, 15220039, 0, 0, 3, 0, 0),
(15220008, 15220040, 0, 0, 3, 0, 0),
(15220008, 15220041, 0, 0, 3, 0, 0),
(15220008, 15220042, 0, 0, 3, 0, 0),
(15220008, 15220043, 0, 0, 3, 0, 0),
(15220008, 15220044, 0, 0, 3, 0, 0);

-- The fel fires: each is an invisible Fire Wall Bunny with the Fel Fire Wall aura (199231, areatrigger 5517, visual
-- 51761). The instance script lights the group; touching one burns and throws (199229)
UPDATE `creature_template` SET `unit_flags`=33555200, `flags_extra`=`flags_extra`|128, `ScriptName`='npc_dreadscar_fel_fire' WHERE `entry`=101052;
DELETE FROM `areatrigger_template` WHERE `Id`=10224 AND `IsCustom`=0;
INSERT INTO `areatrigger_template` (`Id`, `IsCustom`, `Flags`, `VerifiedBuild`) VALUES
(10224, 0, 0, 0);
DELETE FROM `areatrigger_create_properties` WHERE `Id`=5517 AND `IsCustom`=0;
INSERT INTO `areatrigger_create_properties` (`Id`, `IsCustom`, `AreaTriggerId`, `IsAreatriggerCustom`, `Shape`, `ShapeData0`, `ShapeData1`, `ShapeData2`, `ShapeData3`, `ShapeData4`, `ShapeData5`, `ScriptName`, `VerifiedBuild`) VALUES
(5517, 0, 10224, 0, 1, 2.5, 5, 10, 2.5, 5, 10, 'at_dreadscar_fel_fire', 0);
DELETE FROM `creature_summon_groups` WHERE `summonerId`=1522 AND `summonerType`=2 AND `groupId`=1;
INSERT INTO `creature_summon_groups` (`summonerId`, `summonerType`, `groupId`, `entry`, `position_x`, `position_y`, `position_z`, `orientation`, `summonType`, `summonTime`, `Comment`) VALUES
(1522, 2, 1, 101052, 3098.62, 924.12, 255.32, 5.145, 8, 0, 'The New Blood - fel fire'),
(1522, 2, 1, 101052, 3105.40, 925.88, 257.86, 5.031, 8, 0, 'The New Blood - fel fire'),
(1522, 2, 1, 101052, 3103.60, 999.50, 255.94, 1.675, 8, 0, 'The New Blood - fel fire'),
(1522, 2, 1, 101052, 3076.82, 994.59, 257.18, 1.536, 8, 0, 'The New Blood - fel fire'),
(1522, 2, 1, 101052, 3089.53, 924.88, 254.02, 4.387, 8, 0, 'The New Blood - fel fire'),
(1522, 2, 1, 101052, 3081.61, 929.45, 255.93, 4.166, 8, 0, 'The New Blood - fel fire'),
(1522, 2, 1, 101052, 3112.12, 1001.85, 256.77, 1.536, 8, 0, 'The New Blood - fel fire'),
(1522, 2, 1, 101052, 3088.81, 995.92, 256.45, 1.536, 8, 0, 'The New Blood - fel fire'),
(1522, 2, 1, 101052, 3132.83, 1052.11, 245.18, 4.282, 8, 0, 'The New Blood - fel fire'),
(1522, 2, 1, 101052, 3113.52, 1063.45, 245.99, 4.076, 8, 0, 'The New Blood - fel fire'),
(1522, 2, 1, 101052, 3146.27, 1024.51, 247.96, 4.282, 8, 0, 'The New Blood - fel fire'),
(1522, 2, 1, 101052, 3181.82, 1018.74, 246.81, 4.282, 8, 0, 'The New Blood - fel fire'),
(1522, 2, 1, 101052, 3135.94, 1046.14, 247.30, 2.489, 8, 0, 'The New Blood - fel fire'),
(1522, 2, 1, 101052, 3171.32, 1017.05, 247.28, 2.853, 8, 0, 'The New Blood - fel fire'),
(1522, 2, 1, 101052, 3128.89, 1058.05, 244.50, 4.282, 8, 0, 'The New Blood - fel fire'),
(1522, 2, 1, 101052, 3143.40, 1048.29, 247.96, 2.489, 8, 0, 'The New Blood - fel fire'),
(1522, 2, 1, 101052, 3145.28, 1036.14, 247.96, 4.282, 8, 0, 'The New Blood - fel fire'),
(1522, 2, 1, 101052, 3166.96, 1026.20, 247.96, 4.282, 8, 0, 'The New Blood - fel fire'),
(1522, 2, 1, 101052, 3116.01, 1013.14, 245.80, 1.066, 8, 0, 'The New Blood - fel fire'),
(1522, 2, 1, 101052, 3121.68, 1057.82, 245.32, 4.282, 8, 0, 'The New Blood - fel fire'),
(1522, 2, 1, 101052, 3169.53, 982.82, 247.30, 2.986, 8, 0, 'The New Blood - fel fire'),
(1522, 2, 1, 101052, 3157.49, 1024.39, 247.96, 4.282, 8, 0, 'The New Blood - fel fire'),
(1522, 2, 1, 101052, 3124.04, 1033.65, 245.14, 5.754, 8, 0, 'The New Blood - fel fire'),
(1522, 2, 1, 101052, 3118.76, 1061.42, 246.51, 4.239, 8, 0, 'The New Blood - fel fire'),
(1522, 2, 1, 101052, 3146.60, 1040.69, 247.96, 5.510, 8, 0, 'The New Blood - fel fire'),
(1522, 2, 1, 101052, 3150.61, 1012.70, 247.96, 2.898, 8, 0, 'The New Blood - fel fire'),
(1522, 2, 1, 101052, 3138.30, 1036.15, 247.93, 2.489, 8, 0, 'The New Blood - fel fire'),
(1522, 2, 1, 101052, 3181.53, 974.59, 246.63, 4.282, 8, 0, 'The New Blood - fel fire'),
(1522, 2, 1, 101052, 3180.78, 988.99, 247.40, 4.282, 8, 0, 'The New Blood - fel fire'),
(1522, 2, 1, 101052, 3188.23, 1003.01, 248.74, 4.282, 8, 0, 'The New Blood - fel fire'),
(1522, 2, 1, 101052, 3189.83, 980.95, 246.85, 5.108, 8, 0, 'The New Blood - fel fire'),
(1522, 2, 1, 101052, 3167.06, 1000.81, 247.33, 2.483, 8, 0, 'The New Blood - fel fire'),
(1522, 2, 1, 101052, 3147.29, 964.82, 247.30, 0.336, 8, 0, 'The New Blood - fel fire'),
(1522, 2, 1, 101052, 3194.46, 966.67, 246.14, 4.282, 8, 0, 'The New Blood - fel fire'),
(1522, 2, 1, 101052, 3172.02, 942.97, 249.72, 4.282, 8, 0, 'The New Blood - fel fire'),
(1522, 2, 1, 101052, 3163.88, 922.13, 247.35, 0.981, 8, 0, 'The New Blood - fel fire'),
(1522, 2, 1, 101052, 3189.80, 951.56, 246.14, 4.282, 8, 0, 'The New Blood - fel fire'),
(1522, 2, 1, 101052, 3161.40, 930.79, 247.31, 2.406, 8, 0, 'The New Blood - fel fire'),
(1522, 2, 1, 101052, 3177.09, 933.41, 249.76, 4.282, 8, 0, 'The New Blood - fel fire'),
(1522, 2, 1, 101052, 3180.15, 962.00, 246.14, 4.282, 8, 0, 'The New Blood - fel fire'),
(1522, 2, 1, 101052, 3198.84, 959.61, 245.85, 2.452, 8, 0, 'The New Blood - fel fire'),
(1522, 2, 1, 101052, 3121.82, 918.99, 247.33, 5.872, 8, 0, 'The New Blood - fel fire'),
(1522, 2, 1, 101052, 3168.36, 911.96, 247.44, 1.227, 8, 0, 'The New Blood - fel fire'),
(1522, 2, 1, 101052, 3153.82, 893.73, 249.43, 2.389, 8, 0, 'The New Blood - fel fire'),
(1522, 2, 1, 101052, 3154.35, 906.19, 249.20, 2.371, 8, 0, 'The New Blood - fel fire'),
(1522, 2, 1, 101052, 3177.51, 920.65, 248.32, 4.282, 8, 0, 'The New Blood - fel fire'),
(1522, 2, 1, 101052, 3181.87, 910.23, 244.30, 1.945, 8, 0, 'The New Blood - fel fire'),
(1522, 2, 1, 101052, 3147.75, 843.43, 244.64, 1.382, 8, 0, 'The New Blood - fel fire'),
(1522, 2, 1, 101052, 3141.18, 845.28, 246.34, 1.413, 8, 0, 'The New Blood - fel fire'),
(1522, 2, 1, 101052, 3136.58, 846.55, 247.23, 1.432, 8, 0, 'The New Blood - fel fire'),
(1522, 2, 1, 101052, 3047.87, 931.83, 250.15, 5.433, 8, 0, 'The New Blood - fel fire'),
(1522, 2, 1, 101052, 3058.64, 932.71, 249.44, 0.336, 8, 0, 'The New Blood - fel fire'),
(1522, 2, 1, 101052, 3152.63, 839.96, 245.54, 1.294, 8, 0, 'The New Blood - fel fire'),
(1522, 2, 1, 101052, 3043.53, 919.31, 248.44, 0.336, 8, 0, 'The New Blood - fel fire'),
(1522, 2, 1, 101052, 3044.88, 840.83, 244.51, 1.662, 8, 0, 'The New Blood - fel fire'),
(1522, 2, 1, 101052, 3020.06, 910.65, 247.88, 0.336, 8, 0, 'The New Blood - fel fire'),
(1522, 2, 1, 101052, 3028.72, 919.11, 251.21, 0.336, 8, 0, 'The New Blood - fel fire'),
(1522, 2, 1, 101052, 3035.76, 885.76, 247.31, 5.491, 8, 0, 'The New Blood - fel fire'),
(1522, 2, 1, 101052, 3080.02, 828.84, 244.54, 1.420, 8, 0, 'The New Blood - fel fire'),
(1522, 2, 1, 101052, 3068.65, 910.08, 247.34, 5.432, 8, 0, 'The New Blood - fel fire'),
(1522, 2, 1, 101052, 3046.20, 889.34, 247.31, 5.596, 8, 0, 'The New Blood - fel fire'),
(1522, 2, 1, 101052, 3139.48, 890.21, 247.25, 3.520, 8, 0, 'The New Blood - fel fire'),
(1522, 2, 1, 101052, 3087.57, 827.30, 243.77, 1.420, 8, 0, 'The New Blood - fel fire'),
(1522, 2, 1, 101052, 3111.07, 910.22, 249.46, 4.455, 8, 0, 'The New Blood - fel fire'),
(1522, 2, 1, 101052, 3127.72, 896.81, 247.29, 4.059, 8, 0, 'The New Blood - fel fire'),
(1522, 2, 1, 101052, 3094.56, 827.06, 244.67, 1.420, 8, 0, 'The New Blood - fel fire'),
(1522, 2, 1, 101052, 3052.29, 900.25, 247.31, 5.468, 8, 0, 'The New Blood - fel fire'),
(1522, 2, 1, 101052, 3034.16, 877.37, 247.31, 5.784, 8, 0, 'The New Blood - fel fire'),
(1522, 2, 1, 101052, 3137.48, 897.25, 247.25, 4.105, 8, 0, 'The New Blood - fel fire'),
(1522, 2, 1, 101052, 3063.82, 901.89, 247.31, 5.380, 8, 0, 'The New Blood - fel fire'),
(1522, 2, 1, 101052, 3038.65, 836.82, 243.19, 1.551, 8, 0, 'The New Blood - fel fire'),
(1522, 2, 1, 101052, 3021.21, 836.09, 240.61, 1.496, 8, 0, 'The New Blood - fel fire'),
(1522, 2, 1, 101052, 3031.77, 837.76, 239.49, 1.485, 8, 0, 'The New Blood - fel fire');
