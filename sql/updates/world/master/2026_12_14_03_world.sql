-- Warrior: Return to the Broken Shore (42815 Alliance, 38904 Horde), scenario 933 "Second Battle of the Broken Shore" on map 1500
--
-- Sources: the client's DB2 data (quest POI, taxi paths 5597 and 5688, safe locations 5218, 5224 and 5297, conversation lines, broadcast
-- texts, cameras, the text of scene package 1515); TDB's templates; LegionCore 7.3.5 (github.com/dufernst/LegionCore-7.3.5, GPL 2.0,
-- world database of 2020-04-25 and wars_intro_scenario.cpp): the spawns on map 1500 except Malgalor's, the weapons, which conversation
-- has which lines, its actors and the lines' start times, and the factions of Bezzeredes.
--
-- Custom: spawn guids 12206002-12206097, conversation id 1500009. Estimated: levels, the facing of the two mounts, the start of line 3217.
-- The first battle's dead are in LegionCore with the flags of a feigned death: here they have the aura.

-- The flight
DELETE FROM `spell_target_position` WHERE `ID`=197879;
INSERT INTO `spell_target_position` (`ID`, `EffectIndex`, `OrderIndex`, `MapID`, `PositionX`, `PositionY`, `PositionZ`, `Orientation`, `VerifiedBuild`) VALUES
(197879, 1, 0, 1500, -1829.10, -1308.69, 65.49, 2.035, 0); -- the start of taxi path 5688
DELETE FROM `npc_spellclick_spells` WHERE `npc_entry` IN (108973, 100519);
INSERT INTO `npc_spellclick_spells` (`npc_entry`, `spell_id`, `cast_flags`, `user_type`) VALUES
(108973, 197879, 3, 0),
(100519, 197879, 3, 0);
UPDATE `creature_template` SET `npcflag`=16777216 WHERE `entry` IN (108973, 100519);
DELETE FROM `conditions` WHERE `SourceTypeOrReferenceId`=32 AND `SourceGroup`=3 AND `SourceEntry` IN (108973, 100519);
DELETE FROM `conditions` WHERE `SourceTypeOrReferenceId`=13 AND `SourceEntry` IN (205287, 197593, 191979);
INSERT INTO `conditions` (`SourceTypeOrReferenceId`, `SourceGroup`, `SourceEntry`, `SourceId`, `ElseGroup`, `ConditionTypeOrReference`, `ConditionTarget`, `ConditionValue1`, `ConditionValue2`, `ConditionValue3`, `NegativeCondition`, `ErrorType`, `ErrorTextId`, `ScriptName`, `Comment`) VALUES
(32, 3, 108973, 0, 0, 47, 0, 42815, 8, 0, 0, 0, 0, '', 'Elite Gryphon: Return to the Broken Shore (Alliance) under way'),
(32, 3, 100519, 0, 0, 47, 0, 38904, 8, 0, 0, 0, 0, '', 'Makka: Return to the Broken Shore (Horde) under way'),
(13, 1, 205287, 0, 0, 31, 0, 3, 102964, 0, 0, 0, 0, '', 'Ascension: Haardgrim'),
(13, 1, 205287, 0, 1, 31, 0, 3, 102965, 0, 0, 0, 0, '', 'Ascension: Alrik the Slayer'),
(13, 3, 197593, 0, 0, 31, 0, 4, 0, 0, 0, 0, 0, '', 'Malgalor Arrives: players only'),
(13, 3, 191979, 0, 0, 31, 0, 4, 0, 0, 0, 0, 0, '', 'Warrior Fake Death and Summon: players only');

-- Level 1 in TDB, and some friendly to all. The warband takes the warrior's faction when it charges
UPDATE `creature_template_difficulty` SET `MinLevel`=110, `MaxLevel`=110, `LevelScalingMin`=98, `LevelScalingMax`=110 WHERE `DifficultyID`=0 AND `Entry` IN (97166, 97167, 102964, 102965, 102990, 103608, 103687, 103688, 93818, 102970, 97175, 97176, 97177, 98257, 92608, 92446, 108973, 100519);
UPDATE `creature_template_difficulty` SET `DamageModifier`=0.5 WHERE `DifficultyID`=0 AND `Entry` IN (97175, 97176, 97177, 102990);
UPDATE `creature_template` SET `faction`=2102 WHERE `entry` IN (102970, 97175, 97176, 97177, 98257);
UPDATE `creature_template` SET `ScriptName`='npc_broken_shore_formation_fighter' WHERE `entry` IN (102964, 102965, 102990);
UPDATE `creature_template` SET `ScriptName`='npc_broken_shore_formation_champion' WHERE `entry` IN (97166, 97167);
UPDATE `creature_template` SET `ScriptName`='npc_broken_shore_formation_felguard' WHERE `entry` IN (97175);
UPDATE `creature_template` SET `ScriptName`='npc_broken_shore_formation_eredar' WHERE `entry` IN (97176);
UPDATE `creature_template` SET `ScriptName`='npc_broken_shore_formation_impling' WHERE `entry` IN (97177);
UPDATE `creature_template` SET `ScriptName`='npc_fel_lord_dakuur' WHERE `entry` IN (102970);
UPDATE `creature_template` SET `ScriptName`='npc_bezzeredes' WHERE `entry` IN (98257);
UPDATE `creature_template` SET `ScriptName`='boss_malgalor' WHERE `entry` IN (92608);
DELETE FROM `spell_script_names` WHERE `spell_id`=197879;
INSERT INTO `spell_script_names` (`spell_id`, `ScriptName`) VALUES
(197879, 'spell_broken_shore_formation_fly_in');

-- Weapons
DELETE FROM `creature_equip_template` WHERE `ID`=1 AND `CreatureID` IN (92445, 92446, 92450, 97166, 97167, 97175, 97176, 102964, 102965, 102970, 102990);
INSERT INTO `creature_equip_template` (`CreatureID`, `ID`, `ItemID1`, `AppearanceModID1`, `ItemVisual1`, `ItemID2`, `AppearanceModID2`, `ItemVisual2`, `ItemID3`, `AppearanceModID3`, `ItemVisual3`, `VerifiedBuild`) VALUES
(92445, 1, 119458, 0, 0, 0, 0, 0, 0, 0, 0, 0),
(92446, 1, 79734, 0, 0, 0, 0, 0, 0, 0, 0, 0),
(92450, 1, 113988, 0, 0, 0, 0, 0, 0, 0, 0, 0),
(97166, 1, 88723, 0, 0, 77408, 0, 0, 0, 0, 0, 0),
(97167, 1, 71445, 0, 0, 0, 0, 0, 0, 0, 0, 0),
(97175, 1, 119458, 0, 0, 0, 0, 0, 0, 0, 0, 0),
(97176, 1, 113988, 0, 0, 0, 0, 0, 0, 0, 0, 0),
(102964, 1, 66876, 0, 0, 116807, 0, 0, 0, 0, 0, 0),
(102965, 1, 39730, 0, 0, 39730, 0, 0, 0, 0, 0, 0),
(102970, 1, 124524, 0, 0, 0, 0, 0, 0, 0, 0, 0),
(102990, 1, 129112, 0, 0, 133367, 0, 0, 0, 0, 0, 0);

DELETE FROM `creature` WHERE `guid` BETWEEN 12206002 AND 12206003 OR `guid` BETWEEN 12206010 AND 12206099;
INSERT INTO `creature` (`guid`, `id`, `map`, `zoneId`, `areaId`, `spawnDifficulties`, `PhaseId`, `PhaseGroup`, `modelid`, `equipment_id`, `position_x`, `position_y`, `position_z`, `orientation`, `spawntimesecs`, `wander_distance`, `currentwaypoint`, `MovementType`, `npcflag`, `unit_flags`, `unit_flags2`, `unit_flags3`, `VerifiedBuild`) VALUES
(12206002, 108973, 1220, 0, 0, '0', 0, 0, 0, 0, -819.00, 4260.00, 746.05, 4.75, 120, 0, 0, 0, NULL, NULL, NULL, NULL, 0), -- Elite Gryphon, Krasus' Landing
(12206003, 100519, 1220, 0, 0, '0', 0, 0, 0, 0, -819.00, 4260.00, 746.05, 4.75, 120, 0, 0, 0, NULL, NULL, NULL, NULL, 0), -- Makka, Krasus' Landing
(12206010, 97167, 1500, 0, 0, '12', 0, 0, 0, 1, -1923.29, -1218.93, 0.91, 0.0923, 7200, 0, 0, 0, NULL, NULL, NULL, NULL, 0), -- Ragnvald Drakeborn
(12206011, 97166, 1500, 0, 0, '12', 0, 0, 0, 1, -1918.47, -1227.38, 0.91, 1.0938, 7200, 0, 0, 0, NULL, NULL, NULL, NULL, 0), -- Finna Bjornsdottir
(12206012, 102964, 1500, 0, 0, '12', 0, 0, 0, 1, -1920.94, -1210.26, 0.91, 3.6580, 7200, 0, 0, 0, NULL, NULL, NULL, NULL, 0), -- Haardgrim
(12206013, 102965, 1500, 0, 0, '12', 0, 0, 0, 1, -1909.40, -1228.99, 0.93, 3.6253, 7200, 0, 0, 0, NULL, NULL, NULL, NULL, 0), -- Alrik the Slayer
(12206014, 102990, 1500, 0, 0, '12', 0, 0, 0, 1, -1914.88, -1200.35, 0.91, 3.6684, 7200, 0, 0, 0, NULL, NULL, NULL, NULL, 0), -- Aspiring Vrykul Hero
(12206015, 102990, 1500, 0, 0, '12', 0, 0, 0, 1, -1898.48, -1231.35, 0.84, 3.4636, 7200, 0, 0, 0, NULL, NULL, NULL, NULL, 0), -- Aspiring Vrykul Hero
(12206016, 102990, 1500, 0, 0, '12', 0, 0, 0, 1, -1903.83, -1241.88, 1.52, 3.7324, 7200, 0, 0, 0, NULL, NULL, NULL, NULL, 0), -- Aspiring Vrykul Hero
(12206017, 102990, 1500, 0, 0, '12', 0, 0, 0, 1, -1926.99, -1186.67, 0.91, 3.5806, 7200, 0, 0, 0, NULL, NULL, NULL, NULL, 0), -- Aspiring Vrykul Hero
(12206018, 102990, 1500, 0, 0, '12', 0, 0, 0, 1, -1895.91, -1244.14, 1.62, 3.3206, 7200, 0, 0, 0, NULL, NULL, NULL, NULL, 0), -- Aspiring Vrykul Hero
(12206019, 102990, 1500, 0, 0, '12', 0, 0, 0, 1, -1891.34, -1253.00, 2.68, 3.6684, 7200, 0, 0, 0, NULL, NULL, NULL, NULL, 0), -- Aspiring Vrykul Hero
(12206020, 102990, 1500, 0, 0, '12', 0, 0, 0, 1, -1920.82, -1192.82, 0.91, 4.0813, 7200, 0, 0, 0, NULL, NULL, NULL, NULL, 0), -- Aspiring Vrykul Hero
(12206021, 102970, 1500, 0, 0, '12', 0, 0, 0, 1, -1984.43, -1252.56, 6.02, 0.5195, 7200, 0, 0, 0, NULL, NULL, NULL, NULL, 0), -- Fel Lord Dakuur
(12206022, 97175, 1500, 0, 0, '12', 0, 0, 0, 1, -1970.82, -1271.93, 4.62, 0.8234, 7200, 0, 0, 0, NULL, NULL, NULL, NULL, 0), -- Felguard Invader
(12206023, 97175, 1500, 0, 0, '12', 0, 0, 0, 1, -1952.31, -1289.66, 4.21, 0.8734, 7200, 0, 0, 0, NULL, NULL, NULL, NULL, 0), -- Felguard Invader
(12206024, 97175, 1500, 0, 0, '12', 0, 0, 0, 1, -1991.24, -1229.81, 5.42, 6.0532, 7200, 0, 0, 0, NULL, NULL, NULL, NULL, 0), -- Felguard Invader
(12206025, 97176, 1500, 0, 0, '12', 0, 0, 0, 1, -1959.39, -1290.38, 3.94, 3.5922, 7200, 0, 0, 0, NULL, NULL, NULL, NULL, 0), -- Eredar Enslaver
(12206026, 97176, 1500, 0, 0, '12', 0, 0, 0, 1, -1983.70, -1208.42, 2.43, 5.7751, 7200, 0, 0, 0, NULL, NULL, NULL, NULL, 0), -- Eredar Enslaver
(12206027, 97176, 1500, 0, 0, '12', 0, 0, 0, 1, -1981.51, -1269.52, 5.29, 3.5922, 7200, 0, 0, 0, NULL, NULL, NULL, NULL, 0), -- Eredar Enslaver
(12206028, 97177, 1500, 0, 0, '12', 0, 0, 0, 0, -1964.55, -1271.09, 4.52, 3.5922, 7200, 0, 0, 0, NULL, NULL, NULL, NULL, 0), -- Impling Pursuer
(12206029, 97177, 1500, 0, 0, '12', 0, 0, 0, 0, -1975.08, -1268.44, 4.66, 3.5922, 7200, 0, 0, 0, NULL, NULL, NULL, NULL, 0), -- Impling Pursuer
(12206030, 97177, 1500, 0, 0, '12', 0, 0, 0, 0, -1984.86, -1241.56, 5.17, 2.4888, 7200, 0, 0, 0, NULL, NULL, NULL, NULL, 0), -- Impling Pursuer
(12206031, 97177, 1500, 0, 0, '12', 0, 0, 0, 0, -1947.58, -1291.94, 5.54, 3.5922, 7200, 0, 0, 0, NULL, NULL, NULL, NULL, 0), -- Impling Pursuer
(12206032, 97177, 1500, 0, 0, '12', 0, 0, 0, 0, -1990.74, -1239.80, 6.30, 2.4888, 7200, 0, 0, 0, NULL, NULL, NULL, NULL, 0), -- Impling Pursuer
(12206033, 97177, 1500, 0, 0, '12', 0, 0, 0, 0, -1982.16, -1204.67, 1.94, 2.4888, 7200, 0, 0, 0, NULL, NULL, NULL, NULL, 0), -- Impling Pursuer
(12206034, 97177, 1500, 0, 0, '12', 0, 0, 0, 0, -1958.20, -1285.19, 4.25, 3.5922, 7200, 0, 0, 0, NULL, NULL, NULL, NULL, 0), -- Impling Pursuer
(12206035, 97177, 1500, 0, 0, '12', 0, 0, 0, 0, -1958.85, -1275.55, 4.76, 3.5922, 7200, 0, 0, 0, NULL, NULL, NULL, NULL, 0), -- Impling Pursuer
(12206036, 97177, 1500, 0, 0, '12', 0, 0, 0, 0, -1989.51, -1227.30, 5.01, 2.4888, 7200, 0, 0, 0, NULL, NULL, NULL, NULL, 0), -- Impling Pursuer
(12206037, 97177, 1500, 0, 0, '12', 0, 0, 0, 0, -1947.08, -1282.91, 5.37, 3.5922, 7200, 0, 0, 0, NULL, NULL, NULL, NULL, 0), -- Impling Pursuer
(12206038, 97177, 1500, 0, 0, '12', 0, 0, 0, 0, -1978.93, -1209.58, 1.96, 2.4888, 7200, 0, 0, 0, NULL, NULL, NULL, NULL, 0), -- Impling Pursuer
(12206039, 97177, 1500, 0, 0, '12', 0, 0, 0, 0, -1983.94, -1200.97, 1.84, 2.4888, 7200, 0, 0, 0, NULL, NULL, NULL, NULL, 0), -- Impling Pursuer
(12206040, 97177, 1500, 0, 0, '12', 0, 0, 0, 0, -1971.62, -1261.57, 4.07, 3.5922, 7200, 0, 0, 0, NULL, NULL, NULL, NULL, 0), -- Impling Pursuer
(12206041, 97177, 1500, 0, 0, '12', 0, 0, 0, 0, -1969.87, -1265.02, 4.26, 3.5922, 7200, 0, 0, 0, NULL, NULL, NULL, NULL, 0), -- Impling Pursuer
(12206042, 97177, 1500, 0, 0, '12', 0, 0, 0, 0, -1985.85, -1215.34, 3.45, 2.4888, 7200, 0, 0, 0, NULL, NULL, NULL, NULL, 0), -- Impling Pursuer
(12206043, 97177, 1500, 0, 0, '12', 0, 0, 0, 0, -1943.37, -1287.47, 3.95, 3.5922, 7200, 0, 0, 0, NULL, NULL, NULL, NULL, 0), -- Impling Pursuer
(12206044, 97177, 1500, 0, 0, '12', 0, 0, 0, 0, -1976.75, -1207.78, 1.60, 2.4888, 7200, 0, 0, 0, NULL, NULL, NULL, NULL, 0), -- Impling Pursuer
(12206045, 97177, 1500, 0, 0, '12', 0, 0, 0, 0, -1979.77, -1215.27, 2.60, 2.4888, 7200, 0, 0, 0, NULL, NULL, NULL, NULL, 0), -- Impling Pursuer
(12206046, 97177, 1500, 0, 0, '12', 0, 0, 0, 0, -1982.45, -1236.19, 4.44, 2.4888, 7200, 0, 0, 0, NULL, NULL, NULL, NULL, 0), -- Impling Pursuer
(12206047, 97177, 1500, 0, 0, '12', 0, 0, 0, 0, -1967.22, -1276.55, 4.55, 3.5922, 7200, 0, 0, 0, NULL, NULL, NULL, NULL, 0), -- Impling Pursuer
(12206048, 97177, 1500, 0, 0, '12', 0, 0, 0, 0, -1981.18, -1222.36, 3.58, 2.4888, 7200, 0, 0, 0, NULL, NULL, NULL, NULL, 0), -- Impling Pursuer
(12206049, 97177, 1500, 0, 0, '12', 0, 0, 0, 0, -1981.87, -1228.06, 4.19, 2.4888, 7200, 0, 0, 0, NULL, NULL, NULL, NULL, 0), -- Impling Pursuer
(12206050, 97177, 1500, 0, 0, '12', 0, 0, 0, 0, -1975.29, -1259.16, 4.04, 3.5922, 7200, 0, 0, 0, NULL, NULL, NULL, NULL, 0), -- Impling Pursuer
(12206051, 97177, 1500, 0, 0, '12', 0, 0, 0, 0, -1954.08, -1278.73, 4.66, 3.5922, 7200, 0, 0, 0, NULL, NULL, NULL, NULL, 0), -- Impling Pursuer
(12206052, 98257, 1500, 0, 0, '12', 0, 0, 0, 0, -2083.05, -1197.52, 28.48, 6.2754, 7200, 0, 0, 0, NULL, NULL, NULL, NULL, 0), -- Bezzeredes
(12206053, 97176, 1500, 0, 0, '12', 0, 0, 0, 1, -2112.98, -1177.26, 36.64, 6.1202, 7200, 0, 0, 0, NULL, NULL, NULL, NULL, 0), -- Eredar Enslaver
(12206054, 97176, 1500, 0, 0, '12', 0, 0, 0, 1, -2113.29, -1217.26, 41.95, 6.0305, 7200, 0, 0, 0, NULL, NULL, NULL, NULL, 0), -- Eredar Enslaver
(12206055, 97176, 1500, 0, 0, '12', 0, 0, 0, 1, -2113.06, -1187.26, 37.37, 0.8544, 7200, 0, 0, 0, NULL, NULL, NULL, NULL, 0), -- Eredar Enslaver
(12206056, 97176, 1500, 0, 0, '12', 0, 0, 0, 1, -2113.21, -1207.26, 39.14, 5.0649, 7200, 0, 0, 0, NULL, NULL, NULL, NULL, 0), -- Eredar Enslaver
(12206057, 92608, 1500, 0, 0, '12', 0, 0, 0, 0, -2213.38, -1208.38, 62.02, 0.2836, 7200, 0, 0, 0, NULL, NULL, NULL, NULL, 0), -- Malgalor
(12206080, 102990, 1500, 0, 0, '12', 0, 0, 0, 1, -1923.86, -1269.40, 4.25, 5.2360, 7200, 0, 0, 0, NULL, 768, NULL, NULL, 0), -- Aspiring Vrykul Hero, fallen in the first battle
(12206081, 102990, 1500, 0, 0, '12', 0, 0, 0, 1, -1921.81, -1237.92, 1.37, 5.2360, 7200, 0, 0, 0, NULL, 768, NULL, NULL, 0), -- Aspiring Vrykul Hero, fallen in the first battle
(12206082, 102990, 1500, 0, 0, '12', 0, 0, 0, 1, -1932.11, -1257.79, 3.42, 0.0000, 7200, 0, 0, 0, NULL, 768, NULL, NULL, 0), -- Aspiring Vrykul Hero, fallen in the first battle
(12206083, 102990, 1500, 0, 0, '12', 0, 0, 0, 1, -1944.61, -1232.41, 1.06, 5.2360, 7200, 0, 0, 0, NULL, 768, NULL, NULL, 0), -- Aspiring Vrykul Hero, fallen in the first battle
(12206084, 102990, 1500, 0, 0, '12', 0, 0, 0, 1, -1913.24, -1258.16, 3.68, 0.0000, 7200, 0, 0, 0, NULL, 768, NULL, NULL, 0), -- Aspiring Vrykul Hero, fallen in the first battle
(12206085, 102990, 1500, 0, 0, '12', 0, 0, 0, 1, -1950.69, -1207.15, 0.91, 4.1888, 7200, 0, 0, 0, NULL, 768, NULL, NULL, 0), -- Aspiring Vrykul Hero, fallen in the first battle
(12206086, 102990, 1500, 0, 0, '12', 0, 0, 0, 1, -1957.73, -1205.42, 0.91, 5.2360, 7200, 0, 0, 0, NULL, 768, NULL, NULL, 0), -- Aspiring Vrykul Hero, fallen in the first battle
(12206087, 102990, 1500, 0, 0, '12', 0, 0, 0, 1, -1977.83, -1215.51, 2.38, 0.0000, 7200, 0, 0, 0, NULL, 768, NULL, NULL, 0), -- Aspiring Vrykul Hero, fallen in the first battle
(12206088, 92445, 1500, 0, 0, '12', 0, 0, 0, 1, -1931.98, -1245.58, 2.11, 3.1416, 7200, 0, 0, 0, NULL, 768, NULL, NULL, 0), -- Felguard Invader, fallen in the first battle
(12206089, 92445, 1500, 0, 0, '12', 0, 0, 0, 1, -1935.76, -1277.64, 5.22, 3.1416, 7200, 0, 0, 0, NULL, 768, NULL, NULL, 0), -- Felguard Invader, fallen in the first battle
(12206090, 92446, 1500, 0, 0, '12', 0, 0, 0, 1, -1984.00, -1192.87, 1.42, 2.0944, 7200, 0, 0, 0, NULL, 768, NULL, NULL, 0), -- Wrathbringer Vanguard, fallen in the first battle
(12206091, 92447, 1500, 0, 0, '12', 0, 0, 0, 0, -1952.04, -1212.90, 1.00, 1.0472, 7200, 0, 0, 0, NULL, 768, NULL, NULL, 0), -- Chaos Spawn, fallen in the first battle
(12206092, 92447, 1500, 0, 0, '12', 0, 0, 0, 0, -1941.65, -1231.89, 1.01, 4.1888, 7200, 0, 0, 0, NULL, 768, NULL, NULL, 0), -- Chaos Spawn, fallen in the first battle
(12206093, 92447, 1500, 0, 0, '12', 0, 0, 0, 0, -1977.82, -1225.40, 3.52, 0.0000, 7200, 0, 0, 0, NULL, 768, NULL, NULL, 0), -- Chaos Spawn, fallen in the first battle
(12206094, 92447, 1500, 0, 0, '12', 0, 0, 0, 0, -1963.57, -1221.98, 1.89, 1.0472, 7200, 0, 0, 0, NULL, 768, NULL, NULL, 0), -- Chaos Spawn, fallen in the first battle
(12206095, 92447, 1500, 0, 0, '12', 0, 0, 0, 0, -1962.58, -1264.05, 4.08, 4.1888, 7200, 0, 0, 0, NULL, 768, NULL, NULL, 0), -- Chaos Spawn, fallen in the first battle
(12206096, 92450, 1500, 0, 0, '12', 0, 0, 0, 1, -1946.49, -1242.26, 1.79, 3.1416, 7200, 0, 0, 0, NULL, 768, NULL, NULL, 0), -- Eredar Riftweaver, fallen in the first battle
(12206097, 92450, 1500, 0, 0, '12', 0, 0, 0, 1, -1959.11, -1201.00, 0.91, 4.1888, 7200, 0, 0, 0, NULL, 768, NULL, NULL, 0); -- Eredar Riftweaver, fallen in the first battle

DELETE FROM `creature_addon` WHERE `guid` BETWEEN 12206080 AND 12206099;
INSERT INTO `creature_addon` (`guid`, `SheathState`, `auras`) VALUES
(12206080, 1, '29266'),
(12206081, 1, '29266'),
(12206082, 1, '29266'),
(12206083, 1, '29266'),
(12206084, 1, '29266'),
(12206085, 1, '29266'),
(12206086, 1, '29266'),
(12206087, 1, '29266'),
(12206088, 1, '29266'),
(12206089, 1, '29266'),
(12206090, 1, '29266'),
(12206091, 1, '29266'),
(12206092, 1, '29266'),
(12206093, 1, '29266'),
(12206094, 1, '29266'),
(12206095, 1, '29266'),
(12206096, 1, '29266'),
(12206097, 1, '29266');

DELETE FROM `creature_text` WHERE `CreatureID` IN (97166, 97167, 103608);
INSERT INTO `creature_text` (`CreatureID`, `GroupID`, `ID`, `Text`, `Type`, `Language`, `Probability`, `Emote`, `Duration`, `Sound`, `SoundPlayType`, `BroadcastTextId`, `TextRange`, `comment`) VALUES
(97167, 0, 0, 'That old seer is mad, but rarely wrong. Come "friend," more demons approach! Prove your valor!', 12, 0, 100, 0, 0, 60430, 0, 105400, 0, 'Ragnvald Drakeborn'),
(97167, 1, 0, 'Alrik, my battle brother! I will avenge you!', 12, 0, 100, 0, 0, 60431, 0, 106209, 0, 'Ragnvald Drakeborn'),
(97167, 2, 0, 'Watch over me from above, my brothers, and save me a seat in the hall!', 12, 0, 100, 0, 0, 60435, 0, 106212, 0, 'Ragnvald Drakeborn'),
(97167, 3, 0, 'A brute has joined the battle, little hero! Come and meet your fate before your place is taken!', 12, 0, 100, 0, 0, 60436, 0, 105410, 0, 'Ragnvald Drakeborn'),
(97166, 0, 0, 'Havi didn''t say they would be so short!', 12, 0, 100, 0, 0, 60429, 0, 105398, 0, 'Finna Bjornsdottir'),
(97166, 1, 0, 'May the val''kyr claim you, Haardgrim!', 12, 0, 100, 0, 0, 60432, 0, 106210, 0, 'Finna Bjornsdottir'),
(97166, 2, 0, 'A val''kyr approaches! We must greet her with respect. Come, heroes!', 12, 0, 100, 0, 0, 60433, 0, 106207, 0, 'Finna Bjornsdottir'),
(103608, 0, 0, 'Haardgrim! Alrik! Odyn has judged you worthy for his halls. Come with me to glory!', 12, 0, 100, 0, 0, 60434, 0, 105404, 0, 'Danica the Reclaimer');

-- Talking heads. LegionCore has a woman's camera on Ragnvald's line 3219; he gets the man's
DELETE FROM `conversation_template` WHERE `Id` IN (770, 771, 789, 790, 791, 826, 1414, 1500009);
INSERT INTO `conversation_template` (`Id`, `FirstLineId`, `LastLineEndTime`, `Flags`, `ScriptName`, `VerifiedBuild`) VALUES
(770, 1831, 3750, 0, '', 0),
(771, 1832, 4300, 0, '', 0),
(789, 1888, 7650, 0, '', 0),
(790, 1890, 9500, 0, '', 0),
(791, 1892, 7150, 0, '', 0),
(826, 2017, 7600, 0, '', 0),
(1414, 3218, 25050, 0, '', 0),
(1500009, 3216, 9500, 0, '', 0);
DELETE FROM `conversation_actors` WHERE `ConversationId` IN (770, 771, 789, 790, 791, 826, 1414, 1500009);
INSERT INTO `conversation_actors` (`ConversationId`, `ConversationActorId`, `ConversationActorGuid`, `Idx`, `CreatureId`, `CreatureDisplayInfoId`, `NoActorObject`, `ActivePlayerObject`, `VerifiedBuild`) VALUES
(770, 0, 0, 0, 97167, 67919, 0, 0, 0),
(771, 0, 0, 0, 92608, 64950, 0, 0, 0),
(771, 0, 0, 1, 97167, 67919, 0, 0, 0),
(789, 0, 0, 0, 92608, 64950, 0, 0, 0),
(789, 0, 0, 1, 97167, 67919, 0, 0, 0),
(790, 0, 0, 0, 92608, 64950, 0, 0, 0),
(791, 0, 0, 0, 92608, 64950, 0, 0, 0),
(826, 0, 0, 0, 93818, 68280, 0, 0, 0),
(1414, 0, 0, 0, 97166, 67923, 0, 0, 0),
(1414, 0, 0, 1, 97167, 67919, 0, 0, 0),
(1500009, 0, 0, 0, 92608, 64950, 0, 0, 0),
(1500009, 0, 0, 1, 97166, 67923, 0, 0, 0);
DELETE FROM `conversation_line_template` WHERE `Id` IN (1831, 1832, 1833, 1888, 1889, 1890, 1891, 1892, 2017, 3218, 3219, 3220, 3221, 3222, 3216, 3217);
INSERT INTO `conversation_line_template` (`Id`, `StartTime`, `UiCameraID`, `ActorIdx`, `Flags`, `VerifiedBuild`) VALUES
(1831, 0, 135, 0, 0, 0),
(1832, 0, 572, 0, 0, 0),
(1833, 2800, 134, 1, 0, 0),
(1888, 0, 572, 0, 0, 0),
(1889, 4850, 134, 1, 0, 0),
(1890, 0, 572, 0, 0, 0),
(1891, 6900, 572, 0, 0, 0),
(1892, 0, 572, 0, 0, 0),
(2017, 0, 136, 0, 0, 0),
(3218, 0, 137, 0, 0, 0),
(3219, 3100, 134, 1, 0, 0),
(3220, 6250, 137, 0, 0, 0),
(3221, 14100, 134, 1, 0, 0),
(3222, 20450, 137, 0, 0, 0),
(3216, 0, 572, 0, 0, 0),
(3217, 6500, 137, 1, 0, 0);

-- Malgalor comes down the hill
DELETE FROM `scene_template` WHERE `SceneId`=1144;
INSERT INTO `scene_template` (`SceneId`, `Flags`, `ScriptPackageID`, `ScriptName`) VALUES
(1144, 16, 1515, '');
