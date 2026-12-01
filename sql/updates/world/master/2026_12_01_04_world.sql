-- Paladin: The Search for the Highlord (38376), scenario 775 "The Legend of the Ashbringer" on map 1500
--
-- Sources: the client's DB2 data (scenario steps, spells, broadcast texts, conversation lines, the weapons in Creature.db2, the
-- text of scene package 1386), TDB's templates, and a recording of the live game (youtube afabtIVMxg4) whose interface shows map
-- coordinates: converted with the map's WorldMapArea row, they are where the demons, the jailer and the sword stand.
--
-- Custom data, not from a sniff: spawn guids 15000000-15000099 (map 1500), 10000128-10000129 and gameobject 15000000,
-- conversation ids 1500001-1500008. Positions are good to about 5 yd; facings, levels, camera, line-ups and the two entries of
-- the Wrathguard and the Felstalker (they share names with others) are estimated. The fel fire on the way to the jailer, the
-- light on the dying Highlord and the crusaders' banners are not here; Balnazzar's sleeping clouds work but the client draws none.
--
-- lint: texts pending 38376 progress text: none in any source
-- lint: giver 38376 Lord Maxwell Tyrosus at Light's Hope
-- lint: poi 38576 only its givers are here
-- lint: texts pending 38576 only its givers are here

DELETE FROM `instance_template` WHERE `map`=1500;
INSERT INTO `instance_template` (`map`, `parent`, `script`) VALUES
(1500, 0, 'instance_broken_shore_artifact');

DELETE FROM `scenarios` WHERE `map`=1500 AND `difficulty`=12;
INSERT INTO `scenarios` (`map`, `difficulty`, `scenario_A`, `scenario_H`) VALUES
(1500, 12, 775, 775);

-- The scenario's start (safe location 4958); the facings are the spells'
DELETE FROM `spell_target_position` WHERE `ID` IN (183681, 225110);
INSERT INTO `spell_target_position` (`ID`, `EffectIndex`, `OrderIndex`, `MapID`, `PositionX`, `PositionY`, `PositionZ`, `Orientation`, `VerifiedBuild`) VALUES
(183681, 1, 0, 1500, -2337.97, 209.65, 42.16, 3.735, 0),
(225110, 0, 0, 1500, -2751.90, -323.10, 37.65, 5.477, 0); -- in front of the sword

INSERT INTO `quest_template_addon` (`ID`, `AllowableClasses`, `PrevQuestID`) VALUES
(38376, 2, 42774),
(38576, 2, 38376)
ON DUPLICATE KEY UPDATE `AllowableClasses`=VALUES(`AllowableClasses`), `PrevQuestID`=VALUES(`PrevQuestID`);
DELETE FROM `creature_queststarter` WHERE (`id`=90369 AND `quest`=38376) OR (`id` IN (91144, 93399) AND `quest`=38576);
INSERT INTO `creature_queststarter` (`id`, `quest`, `VerifiedBuild`) VALUES
(90369, 38376, 0),
(91144, 38576, 0),
(93399, 38576, 0);

-- Level 1 or without a scaling range in TDB; the demons friendly
UPDATE `creature_template_difficulty` SET `MinLevel`=110, `MaxLevel`=110, `LevelScalingMin`=98, `LevelScalingMax`=110 WHERE `DifficultyID`=0 AND `Entry` IN (92892, 90883, 93399, 93785, 91144, 90384, 92856, 92857, 92858, 92859, 92860, 92862, 92863, 92864, 92865, 92866, 91634, 91636, 95984, 95963, 91697, 91754, 91255, 91672, 97567, 96192, 96196, 90981, 109134);
UPDATE `creature_template_difficulty` SET `DamageModifier`=0.5 WHERE `DifficultyID`=0 AND `Entry` IN (91634, 91636, 95984, 95963);
UPDATE `creature_template` SET `faction`=2780 WHERE `entry` IN (91634, 91636, 95984, 95963, 91697, 91672, 97567, 96192, 96196, 90981);
UPDATE `creature_template` SET `npcflag`=16777216 WHERE `entry`=90384;
UPDATE `creature_template` SET `ScriptName`='npc_broken_shore_artifact_combatant' WHERE `entry` IN (90883, 92856, 92857, 92858, 92859, 92860, 92862, 92863, 92864, 92865, 92866, 91634, 91636, 95984, 95963);
UPDATE `creature_template` SET `ScriptName`='npc_dark_inquisitor' WHERE `entry` IN (91697);
UPDATE `creature_template` SET `ScriptName`='boss_jailer_zerus' WHERE `entry` IN (91672);
UPDATE `creature_template` SET `ScriptName`='npc_wrathguard_cleaver_lost_temple' WHERE `entry` IN (96192);
UPDATE `creature_template` SET `ScriptName`='npc_eredar_deathspeaker' WHERE `entry` IN (96196);
UPDATE `creature_template` SET `ScriptName`='boss_balnazzar_the_risen' WHERE `entry` IN (90981);
UPDATE `creature_template` SET `ScriptName`='npc_slumber_fog' WHERE `entry` IN (109134);
UPDATE `creature_template` SET `ScriptName`='npc_lord_maxwell_tyrosus_farewell' WHERE `entry` IN (93399);
UPDATE `gameobject_template` SET `ScriptName`='go_the_ashbringer' WHERE `entry`=247318;

-- The ride to the shore: 183681, cast by whoever mounts the hippogryph
DELETE FROM `npc_spellclick_spells` WHERE `npc_entry`=90384;
INSERT INTO `npc_spellclick_spells` (`npc_entry`, `spell_id`, `cast_flags`, `user_type`) VALUES
(90384, 183681, 3, 0);

-- Weapons: from Creature.db2, of the same NPC under another entry where it has one
DELETE FROM `creature_equip_template` WHERE `CreatureID` IN (92892, 90883, 93399, 93785, 91144, 92856, 92857, 92858, 92859, 92860, 92862, 92863, 92864, 92865, 92866, 91634, 95984, 96192);
INSERT INTO `creature_equip_template` (`CreatureID`, `ID`, `ItemID1`, `AppearanceModID1`, `ItemVisual1`, `ItemID2`, `AppearanceModID2`, `ItemVisual2`, `ItemID3`, `AppearanceModID3`, `ItemVisual3`, `VerifiedBuild`) VALUES
(92892, 1, 108923, 0, 0, 0, 0, 0, 0, 0, 0, 0),
(90883, 1, 108923, 0, 0, 0, 0, 0, 0, 0, 0, 0),
(93399, 1, 108923, 0, 0, 0, 0, 0, 0, 0, 0, 0),
(93785, 1, 108923, 0, 0, 0, 0, 0, 0, 0, 0, 0),
(91144, 1, 108923, 0, 0, 0, 0, 0, 0, 0, 0, 0),
(92856, 1, 40595, 0, 0, 49933, 0, 0, 0, 0, 0, 0),
(92857, 1, 40595, 0, 0, 49933, 0, 0, 0, 0, 0, 0),
(92858, 1, 40595, 0, 0, 49933, 0, 0, 0, 0, 0, 0),
(92859, 1, 40595, 0, 0, 49933, 0, 0, 0, 0, 0, 0),
(92860, 1, 40595, 0, 0, 49933, 0, 0, 0, 0, 0, 0),
(92862, 1, 13312, 0, 0, 49160, 0, 0, 0, 0, 0, 0),
(92863, 1, 13312, 0, 0, 49160, 0, 0, 0, 0, 0, 0),
(92864, 1, 13312, 0, 0, 49160, 0, 0, 0, 0, 0, 0),
(92865, 1, 13312, 0, 0, 49160, 0, 0, 0, 0, 0, 0),
(92866, 1, 13312, 0, 0, 49160, 0, 0, 0, 0, 0, 0),
(91634, 1, 138751, 0, 0, 0, 0, 0, 0, 0, 0, 0),
(95984, 1, 119458, 0, 0, 0, 0, 0, 0, 0, 0, 0),
(96192, 1, 138751, 0, 0, 0, 0, 0, 0, 0, 0, 0);

DELETE FROM `creature` WHERE `guid` BETWEEN 15000000 AND 15000099 OR `guid` IN (10000128, 10000129);
INSERT INTO `creature` (`guid`, `id`, `map`, `zoneId`, `areaId`, `spawnDifficulties`, `PhaseId`, `PhaseGroup`, `modelid`, `equipment_id`, `position_x`, `position_y`, `position_z`, `orientation`, `spawntimesecs`, `wander_distance`, `currentwaypoint`, `MovementType`, `npcflag`, `unit_flags`, `unit_flags2`, `unit_flags3`, `VerifiedBuild`) VALUES
(15000000, 90883, 1500, 0, 0, '12', 0, 0, 0, 1, -2451.49, 125.20, 7.46, 4.08, 7200, 0, 0, 0, NULL, NULL, NULL, NULL, 0), -- Lord Maxwell Tyrosus
(15000001, 92856, 1500, 0, 0, '12', 0, 0, 0, 1, -2444.33, 124.86, 7.47, 4.08, 7200, 0, 0, 0, NULL, NULL, NULL, NULL, 0), -- Argent Phalanx
(15000002, 92857, 1500, 0, 0, '12', 0, 0, 0, 1, -2453.93, 131.94, 7.46, 4.08, 7200, 0, 0, 0, NULL, NULL, NULL, NULL, 0), -- Argent Phalanx
(15000003, 92862, 1500, 0, 0, '12', 0, 0, 0, 1, -2437.38, 125.91, 7.45, 4.08, 7200, 0, 0, 0, NULL, NULL, NULL, NULL, 0), -- Argent Dawnbringer
(15000004, 92863, 1500, 0, 0, '12', 0, 0, 0, 1, -2454.98, 138.89, 7.53, 4.08, 7200, 0, 0, 0, NULL, NULL, NULL, NULL, 0), -- Argent Dawnbringer
(15000005, 92858, 1500, 0, 0, '12', 0, 0, 0, 1, -2433.00, 125.15, 7.46, 4.08, 7200, 0, 0, 0, NULL, NULL, NULL, NULL, 0), -- Argent Phalanx
(15000006, 92859, 1500, 0, 0, '12', 0, 0, 0, 1, -2457.00, 142.85, 7.66, 4.08, 7200, 0, 0, 0, NULL, NULL, NULL, NULL, 0), -- Argent Phalanx
(15000007, 92864, 1500, 0, 0, '12', 0, 0, 0, 1, -2432.24, 129.53, 7.46, 4.08, 7200, 0, 0, 0, NULL, NULL, NULL, NULL, 0), -- Argent Dawnbringer
(15000008, 92865, 1500, 0, 0, '12', 0, 0, 0, 1, -2453.04, 144.87, 7.43, 4.08, 7200, 0, 0, 0, NULL, NULL, NULL, NULL, 0), -- Argent Dawnbringer
(15000009, 92860, 1500, 0, 0, '12', 0, 0, 0, 1, -2435.86, 134.67, 7.50, 4.08, 7200, 0, 0, 0, NULL, NULL, NULL, NULL, 0), -- Argent Phalanx
(15000010, 92866, 1500, 0, 0, '12', 0, 0, 0, 1, -2447.06, 142.93, 7.43, 4.08, 7200, 0, 0, 0, NULL, NULL, NULL, NULL, 0), -- Argent Dawnbringer
(15000011, 91634, 1500, 0, 0, '12', 0, 0, 0, 1, -2457.40, 93.74, 8.40, 0.94, 7200, 0, 0, 0, NULL, NULL, NULL, NULL, 0), -- Wrathguard Cleaver
(15000012, 91634, 1500, 0, 0, '12', 0, 0, 0, 1, -2461.40, 96.69, 8.12, 0.94, 7200, 0, 0, 0, NULL, NULL, NULL, NULL, 0), -- Wrathguard Cleaver
(15000013, 91634, 1500, 0, 0, '12', 0, 0, 0, 1, -2466.20, 100.23, 7.77, 0.94, 7200, 0, 0, 0, NULL, NULL, NULL, NULL, 0), -- Wrathguard Cleaver
(15000014, 91634, 1500, 0, 0, '12', 0, 0, 0, 1, -2471.00, 103.77, 7.43, 0.94, 7200, 0, 0, 0, NULL, NULL, NULL, NULL, 0), -- Wrathguard Cleaver
(15000015, 91634, 1500, 0, 0, '12', 0, 0, 0, 1, -2475.80, 107.31, 7.27, 0.94, 7200, 0, 0, 0, NULL, NULL, NULL, NULL, 0), -- Wrathguard Cleaver
(15000016, 91634, 1500, 0, 0, '12', 0, 0, 0, 1, -2479.80, 110.26, 7.70, 0.94, 7200, 0, 0, 0, NULL, NULL, NULL, NULL, 0), -- Wrathguard Cleaver
(15000017, 91636, 1500, 0, 0, '12', 0, 0, 0, 0, -2456.64, 98.12, 8.15, 0.94, 7200, 0, 0, 0, NULL, NULL, NULL, NULL, 0), -- Ravenous Felstalker
(15000018, 91636, 1500, 0, 0, '12', 0, 0, 0, 0, -2461.44, 101.66, 7.80, 0.94, 7200, 0, 0, 0, NULL, NULL, NULL, NULL, 0), -- Ravenous Felstalker
(15000019, 91636, 1500, 0, 0, '12', 0, 0, 0, 0, -2466.24, 105.20, 7.46, 0.94, 7200, 0, 0, 0, NULL, NULL, NULL, NULL, 0), -- Ravenous Felstalker
(15000020, 91636, 1500, 0, 0, '12', 0, 0, 0, 0, -2471.04, 108.74, 7.30, 0.94, 7200, 0, 0, 0, NULL, NULL, NULL, NULL, 0), -- Ravenous Felstalker
(15000021, 91636, 1500, 0, 0, '12', 0, 0, 0, 0, -2475.84, 112.28, 7.42, 0.94, 7200, 0, 0, 0, NULL, NULL, NULL, NULL, 0), -- Ravenous Felstalker
(15000022, 95984, 1500, 0, 0, '12', 0, 0, 0, 1, -2465.95, 93.87, 7.97, 0.94, 7200, 0, 0, 0, NULL, NULL, NULL, NULL, 0), -- Mo'arg Brutalizer
(15000023, 95984, 1500, 0, 0, '12', 0, 0, 0, 1, -2477.15, 102.13, 7.34, 0.94, 7200, 0, 0, 0, NULL, NULL, NULL, NULL, 0), -- Mo'arg Brutalizer
(15000024, 91634, 1500, 0, 0, '12', 0, 0, 0, 1, -2466.50, 88.10, 8.00, 0.94, 7200, 0, 0, 0, NULL, NULL, NULL, NULL, 0), -- Wrathguard Cleaver
(15000025, 91634, 1500, 0, 0, '12', 0, 0, 0, 1, -2474.50, 94.00, 7.33, 0.94, 7200, 0, 0, 0, NULL, NULL, NULL, NULL, 0), -- Wrathguard Cleaver
(15000026, 91634, 1500, 0, 0, '12', 0, 0, 0, 1, -2482.50, 99.90, 7.64, 0.94, 7200, 0, 0, 0, NULL, NULL, NULL, NULL, 0), -- Wrathguard Cleaver
(15000027, 91636, 1500, 0, 0, '12', 0, 0, 0, 0, -2469.91, 91.85, 7.70, 0.94, 7200, 0, 0, 0, NULL, NULL, NULL, NULL, 0), -- Ravenous Felstalker
(15000028, 91636, 1500, 0, 0, '12', 0, 0, 0, 0, -2477.91, 97.75, 7.43, 0.94, 7200, 0, 0, 0, NULL, NULL, NULL, NULL, 0), -- Ravenous Felstalker
(15000040, 91697, 1500, 0, 0, '12', 0, 0, 0, 0, -2652.68, 37.43, 47.20, 5.90, 7200, 0, 0, 0, NULL, NULL, NULL, NULL, 0), -- Dark Inquisitor, first
(15000041, 91697, 1500, 0, 0, '12', 0, 0, 0, 0, -2672.64, -19.01, 52.39, 4.29, 7200, 0, 0, 0, NULL, NULL, NULL, NULL, 0), -- Dark Inquisitor, second
(15000042, 91754, 1500, 0, 0, '12', 0, 0, 0, 0, -2661.50, 42.30, 46.45, 5.78, 7200, 0, 0, 0, NULL, NULL, NULL, NULL, 0), -- Stormwind Soldier, in the fel
(15000043, 91754, 1500, 0, 0, '12', 0, 0, 0, 0, -2675.16, -24.68, 49.38, 1.15, 7200, 0, 0, 0, NULL, NULL, NULL, NULL, 0), -- Stormwind Soldier
(15000044, 91255, 1500, 0, 0, '12', 0, 0, 0, 0, -2749.27, -76.95, 46.64, 0.72, 7200, 0, 0, 0, NULL, NULL, NULL, NULL, 0), -- Highlord Tirion Fordring
(15000045, 91672, 1500, 0, 0, '12', 0, 0, 0, 0, -2755.69, -70.00, 46.53, 0.55, 7200, 0, 0, 0, NULL, NULL, NULL, NULL, 0), -- Jailer Zerus
(15000046, 97567, 1500, 0, 0, '12', 0, 0, 0, 0, -2765.76, -196.53, 44.53, 1.30, 7200, 0, 0, 0, NULL, NULL, NULL, NULL, 0), -- Ravenous Felstalker
(15000047, 97567, 1500, 0, 0, '12', 0, 0, 0, 0, -2769.53, -200.31, 43.61, 1.30, 7200, 0, 0, 0, NULL, NULL, NULL, NULL, 0), -- Ravenous Felstalker
(15000048, 97567, 1500, 0, 0, '12', 0, 0, 0, 0, -2788.41, -202.20, 41.93, 1.30, 7200, 0, 0, 0, NULL, NULL, NULL, NULL, 0), -- Ravenous Felstalker
(15000049, 97567, 1500, 0, 0, '12', 0, 0, 0, 0, -2793.20, -203.38, 41.71, 1.30, 7200, 0, 0, 0, NULL, NULL, NULL, NULL, 0), -- Ravenous Felstalker
(15000050, 96192, 1500, 0, 0, '12', 0, 0, 0, 1, -2819.87, -253.19, 39.25, 1.90, 7200, 0, 0, 0, NULL, NULL, NULL, NULL, 0), -- Wrathguard Cleaver
(15000051, 96192, 1500, 0, 0, '12', 0, 0, 0, 1, -2808.54, -258.85, 42.93, 1.90, 7200, 0, 0, 0, NULL, NULL, NULL, NULL, 0), -- Wrathguard Cleaver
(15000052, 96196, 1500, 0, 0, '12', 0, 0, 0, 0, -2817.35, -256.97, 39.28, 1.90, 7200, 0, 0, 0, NULL, NULL, NULL, NULL, 0), -- Eredar Deathspeaker
(15000053, 96196, 1500, 0, 0, '12', 0, 0, 0, 0, -2800.52, -259.74, 44.77, 1.90, 7200, 0, 0, 0, NULL, NULL, NULL, NULL, 0), -- Eredar Deathspeaker
(15000054, 91754, 1500, 0, 0, '12', 0, 0, 0, 0, -2680.50, -21.50, 49.38, 0.31, 7200, 0, 0, 0, NULL, NULL, NULL, NULL, 0), -- Stormwind Soldier, in the fel
(15000055, 91754, 1500, 0, 0, '12', 0, 0, 0, 0, -2684.00, -27.50, 49.38, 0.64, 7200, 0, 0, 0, NULL, NULL, NULL, NULL, 0), -- Stormwind Soldier, in the fel
(15000056, 91754, 1500, 0, 0, '12', 0, 0, 0, 0, -2677.00, -31.00, 49.38, 1.22, 7200, 0, 0, 0, NULL, NULL, NULL, NULL, 0), -- Stormwind Soldier, in the fel
(10000128, 90384, 0, 0, 0, '0', 0, 0, 0, 0, 2278.00, -5277.00, 82.10, 3.10, 7200, 0, 0, 0, NULL, NULL, NULL, NULL, 0), -- Argent Hippogryph, Light's Hope
(10000129, 91144, 0, 0, 0, '0', 0, 0, 0, 1, 2275.00, -5281.00, 82.13, 3.10, 7200, 0, 0, 0, NULL, NULL, NULL, NULL, 0); -- Lord Maxwell Tyrosus, Light's Hope, after the scenario

DELETE FROM `gameobject` WHERE `guid`=15000000;
INSERT INTO `gameobject` (`guid`, `id`, `map`, `zoneId`, `areaId`, `spawnDifficulties`, `phaseUseFlags`, `PhaseId`, `PhaseGroup`, `terrainSwapMap`, `position_x`, `position_y`, `position_z`, `orientation`, `rotation0`, `rotation1`, `rotation2`, `rotation3`, `spawntimesecs`, `animprogress`, `state`, `ScriptName`, `StringId`, `VerifiedBuild`) VALUES
(15000000, 247318, 1500, 0, 0, '12', 0, 0, 0, -1, -2746.30, -328.60, 38.40, 2.36, 0, 0, 0.924606, 0.380925, 7200, 255, 1, '', NULL, 0); -- The Ashbringer

-- Lines, from the client's broadcast texts
DELETE FROM `creature_text` WHERE `CreatureID` IN (90883, 93785, 93399, 91255, 96192, 96196, 91672, 90981, 91754) OR (`CreatureID`=90369 AND `GroupID` IN (2, 3));
INSERT INTO `creature_text` (`CreatureID`, `GroupID`, `ID`, `Text`, `Type`, `Language`, `Probability`, `Emote`, `Duration`, `Sound`, `SoundPlayType`, `BroadcastTextId`, `TextRange`, `comment`) VALUES
(90883, 0, 0, 'The demons before us are all that stand between us and the Ashbringer. Regardless of the outcome, our families will know that we fought for the freedom and safety of our world.', 12, 0, 100, 0, 0, 52723, 0, 93370, 0, 'Maxwell Tyrosus'),
(90883, 1, 0, 'We move on our champion''s command.', 12, 0, 100, 0, 0, 52719, 0, 97462, 0, 'Maxwell Tyrosus'),
(90883, 2, 0, 'Argent Crusade - CHARGE!', 12, 0, 100, 0, 0, 52015, 0, 97429, 0, 'Maxwell Tyrosus'),
(93785, 0, 0, 'We have to get out of here before more demons come. Quickly, the Highlord is just outside the temple.', 12, 0, 100, 0, 0, 52034, 0, 93201, 0, 'Maxwell Tyrosus'),
(93399, 0, 0, 'You will be missed, brother.', 12, 0, 100, 0, 0, 52725, 0, 96197, 0, 'Maxwell Tyrosus'),
(93399, 1, 0, 'We must go to Light''s Hope Chapel at once. Highlord Fordring deserves to be put to rest amongst the ancient heroes of the Light buried there.', 12, 0, 100, 0, 0, 52030, 0, 96185, 0, 'Maxwell Tyrosus'),
(91255, 0, 0, '$p! By the Light...', 12, 0, 100, 0, 0, 63796, 0, 102064, 0, 'Tirion Fordring'),
(91255, 1, 0, 'Give me the strength... to shatter these bonds....', 15, 0, 100, 0, 0, 63789, 0, 114744, 3, 'Tirion Fordring'),
(91255, 2, 0, '$n... come closer...', 12, 0, 100, 0, 0, 63810, 0, 94679, 0, 'Tirion Fordring'),
(91255, 3, 0, 'You must... wield the blade... you must... stop the Legion...', 12, 0, 100, 0, 0, 63811, 0, 94680, 0, 'Tirion Fordring'),
(91255, 4, 0, 'You must become... the Ashbringer...', 12, 0, 100, 0, 0, 63812, 0, 94863, 0, 'Tirion Fordring'),
(91255, 5, 0, 'Highlord Tirion Fordring''s last light fades.', 16, 0, 100, 0, 0, 0, 0, 96198, 0, 'Tirion Fordring'),
(96192, 0, 0, 'The mortal approaches the Ashbringer. To arms!', 14, 0, 100, 0, 0, 0, 0, 97719, 0, 'Wrathguard Cleaver'),
(96196, 0, 0, 'We have failed... Lord Balna...', 14, 0, 100, 0, 0, 0, 0, 97722, 0, 'Eredar Deathspeaker'),
(91672, 0, 0, 'You will suffer for a thousand lifetimes.', 12, 0, 100, 0, 0, 52050, 0, 93850, 0, 'Jailer Zerus'),
(91672, 1, 0, 'Insignificant gnat. I will enjoy breaking you.', 12, 0, 100, 0, 0, 52042, 0, 97633, 0, 'Jailer Zerus'),
(91672, 2, 0, 'NO! The Ashbringer... must not...', 14, 0, 100, 0, 0, 52020, 0, 93851, 0, 'Jailer Zerus'),
(90981, 0, 0, 'I''ve been waiting for you, paladin. Know that I will rip the soul from your flesh and make your body my own.', 12, 0, 100, 0, 0, 52025, 0, 93269, 0, 'Balnazzar'),
(90981, 1, 0, 'I will turn you into a weapon of the Legion. I will use your hollow shell to corrupt and destroy everything you have ever loved, piece by piece.', 12, 0, 100, 0, 0, 52017, 0, 97818, 0, 'Balnazzar'),
(90981, 2, 0, 'Now, kneel. Kneel before your new master!', 12, 0, 100, 0, 0, 63802, 0, 114741, 0, 'Balnazzar'),
(90981, 3, 0, 'You cannot fight my will. You are mine.', 12, 0, 100, 0, 0, 63803, 0, 114742, 0, 'Balnazzar'),
(90981, 4, 0, 'Very well. This will be a fine test.', 12, 0, 100, 0, 0, 63804, 0, 114743, 0, 'Balnazzar'),
(90981, 5, 0, 'Know that I am Balnazzar. Know that you are but a pawn in plans beyond your reckoning.', 12, 0, 100, 0, 0, 52024, 0, 97815, 0, 'Balnazzar'),
(90981, 6, 0, 'You are here because I will it. You live because I will it. And you will serve because I will it!', 12, 0, 100, 0, 0, 63806, 0, 114849, 0, 'Balnazzar'),
(90981, 7, 0, 'Do you think me so foolish as to stand alone?', 12, 0, 100, 0, 0, 63808, 0, 114856, 0, 'Balnazzar'),
(90981, 8, 0, 'Burn everything, my pets. Leave only ash.', 12, 0, 100, 0, 0, 52019, 0, 93272, 0, 'Balnazzar'),
(90981, 9, 0, 'Impressive. I did not expect you to attune to the Ashbringer so quickly. No matter, I will finish you off personally.', 12, 0, 100, 0, 0, 52036, 0, 97819, 0, 'Balnazzar'),
(90981, 10, 0, 'Enough. Never again will that damned blade slay my brethren! YOU... WILL... DIE!', 12, 0, 100, 0, 0, 52011, 0, 93296, 0, 'Balnazzar'),
(91754, 0, 0, 'No, please! No!', 12, 0, 100, 0, 0, 0, 0, 93909, 0, 'Stormwind Soldier'),
(91754, 1, 0, 'Light... save me...', 12, 0, 100, 0, 0, 0, 0, 100937, 0, 'Stormwind Soldier'),
(90369, 2, 0, 'You brave souls have been chosen to strike into the depths of hell itself to rescue Highlord Tirion. This is your last chance to turn back.', 12, 0, 100, 0, 0, 52720, 0, 94839, 0, 'Maxwell Tyrosus'),
(90369, 3, 0, 'Ready yourselves, men! The Broken Shore awaits. We leave on $n''s command.', 12, 0, 100, 0, 0, 52718, 0, 94838, 0, 'Maxwell Tyrosus');

DELETE FROM `smart_scripts` WHERE (`entryorguid`=90369 AND `source_type`=0 AND `id`=5) OR (`entryorguid`=9036900 AND `source_type`=9);
INSERT INTO `smart_scripts` (`entryorguid`, `source_type`, `id`, `link`, `event_type`, `event_phase_mask`, `event_chance`, `event_flags`, `event_param1`, `event_param2`, `event_param3`, `event_param4`, `event_param5`, `action_type`, `action_param1`, `action_param2`, `action_param3`, `action_param4`, `action_param5`, `action_param6`, `target_type`, `target_param1`, `target_param2`, `target_param3`, `target_x`, `target_y`, `target_z`, `target_o`, `comment`) VALUES
(90369, 0, 5, 0, 19, 0, 100, 0, 38376, 0, 0, 0, 0, 80, 9036900, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 'Maxwell Tyrosus - On quest The Search for the Highlord accepted - Run script'),
(9036900, 9, 0, 0, 0, 0, 100, 0, 0, 0, 0, 0, 0, 1, 2, 0, 0, 0, 0, 0, 7, 0, 0, 0, 0, 0, 0, 0, 'Maxwell Tyrosus - On script - Say line 2'),
(9036900, 9, 1, 0, 0, 0, 100, 0, 11000, 11000, 0, 0, 0, 1, 3, 0, 0, 0, 0, 0, 7, 0, 0, 0, 0, 0, 0, 0, 'Maxwell Tyrosus - On script - Say line 3');

-- Talking heads
DELETE FROM `conversation_template` WHERE `Id` BETWEEN 1500001 AND 1500008;
INSERT INTO `conversation_template` (`Id`, `FirstLineId`, `LastLineEndTime`, `Flags`, `ScriptName`, `VerifiedBuild`) VALUES
(1500001, 1815, 6000, 0, '', 0),
(1500002, 1561, 8000, 0, '', 0),
(1500003, 1563, 25000, 0, '', 0),
(1500004, 1566, 9000, 0, '', 0),
(1500005, 1567, 16000, 0, '', 0),
(1500006, 1816, 16000, 0, '', 0),
(1500007, 1810, 18000, 0, '', 0),
(1500008, 1587, 19000, 0, '', 0);
DELETE FROM `conversation_actors` WHERE `ConversationId` BETWEEN 1500001 AND 1500008;
INSERT INTO `conversation_actors` (`ConversationId`, `ConversationActorId`, `ConversationActorGuid`, `Idx`, `CreatureId`, `CreatureDisplayInfoId`, `NoActorObject`, `ActivePlayerObject`, `VerifiedBuild`) VALUES
(1500001, 0, 0, 0, 91672, 62572, 0, 0, 0),
(1500002, 0, 0, 0, 91672, 62572, 0, 0, 0),
(1500002, 0, 0, 1, 90883, 62762, 0, 0, 0),
(1500003, 0, 0, 0, 91672, 62572, 0, 0, 0),
(1500003, 0, 0, 1, 90883, 62762, 0, 0, 0),
(1500004, 0, 0, 0, 91672, 62572, 0, 0, 0),
(1500005, 0, 0, 0, 91672, 62572, 0, 0, 0),
(1500005, 0, 0, 1, 91255, 31286, 0, 0, 0),
(1500006, 0, 0, 0, 90883, 62762, 0, 0, 0),
(1500007, 0, 0, 0, 90981, 62571, 0, 0, 0),
(1500008, 0, 0, 0, 90981, 62571, 0, 0, 0),
(1500008, 0, 0, 1, 90883, 62762, 0, 0, 0);
DELETE FROM `conversation_line_template` WHERE `Id` IN (1815, 1561, 1562, 1563, 1564, 1565, 1566, 1567, 1568, 1816, 1817, 1810, 1811, 1587, 1806);
INSERT INTO `conversation_line_template` (`Id`, `StartTime`, `UiCameraID`, `ActorIdx`, `Flags`, `VerifiedBuild`) VALUES
(1815, 0, 266, 0, 0, 0),
(1561, 0, 266, 0, 0, 0),
(1562, 4000, 82, 1, 0, 0),
(1563, 0, 266, 0, 0, 0),
(1564, 9000, 82, 1, 0, 0),
(1565, 15000, 82, 1, 0, 0),
(1566, 0, 266, 0, 0, 0),
(1567, 0, 266, 0, 0, 0),
(1568, 10000, 82, 1, 0, 0),
(1816, 0, 82, 0, 0, 0),
(1817, 9000, 82, 0, 0, 0),
(1810, 0, 146, 0, 0, 0),
(1811, 10000, 146, 0, 0, 0),
(1587, 0, 146, 0, 0, 0),
(1806, 9000, 82, 1, 0, 0);

DELETE FROM `scene_template` WHERE `SceneId`=964;
INSERT INTO `scene_template` (`SceneId`, `Flags`, `ScriptPackageID`, `ScriptName`) VALUES
(964, 16, 1386, 'scene_retrieving_the_ashbringer');

DELETE FROM `spell_script_names` WHERE `ScriptName` IN ('spell_broken_shore_artifact_fly_in', 'spell_broken_shore_artifact_war_horn', 'spell_broken_shore_artifact_equip_ashbringer');
INSERT INTO `spell_script_names` (`spell_id`, `ScriptName`) VALUES
(183681, 'spell_broken_shore_artifact_fly_in'),
(190359, 'spell_broken_shore_artifact_war_horn'),
(181257, 'spell_broken_shore_artifact_equip_ashbringer');

-- Light's Hope: the hippogryph while the quest is under way; Maxwell 91144 takes over from 90369 once it is complete
DELETE FROM `conditions` WHERE `SourceTypeOrReferenceId`=32 AND `SourceGroup`=3 AND (`SourceEntry` IN (90384, 91144) OR (`SourceEntry`=90369 AND `ElseGroup`=1 AND `ConditionTypeOrReference`=47 AND `ConditionValue1`=38376));
INSERT INTO `conditions` (`SourceTypeOrReferenceId`, `SourceGroup`, `SourceEntry`, `SourceId`, `ElseGroup`, `ConditionTypeOrReference`, `ConditionTarget`, `ConditionValue1`, `ConditionValue2`, `ConditionValue3`, `NegativeCondition`, `ErrorType`, `ErrorTextId`, `ScriptName`, `Comment`) VALUES
(32, 3, 90384, 0, 0, 47, 0, 38376, 8, 0, 0, 0, 0, '', 'Argent Hippogryph: The Search for the Highlord under way'),
(32, 3, 91144, 0, 0, 47, 0, 38376, 66, 0, 0, 0, 0, '', 'Maxwell, Light''s Hope: The Search for the Highlord complete or rewarded'),
(32, 3, 90369, 0, 1, 47, 0, 38376, 9, 0, 0, 0, 0, '', 'Maxwell, Light''s Hope: until The Search for the Highlord is complete');

-- Inquisitors float; the soldiers are held
DELETE FROM `creature_template_movement` WHERE `CreatureId`=91697;
INSERT INTO `creature_template_movement` (`CreatureId`, `HoverInitiallyEnabled`, `Chase`, `Random`, `InteractionPauseTimer`) VALUES
(91697, 1, NULL, NULL, NULL);
DELETE FROM `creature_template_addon` WHERE `entry`=91754;
INSERT INTO `creature_template_addon` (`entry`, `emote`, `auras`) VALUES
(91754, 64, '');

-- The sleeping cloud's area trigger (217018). The area trigger id and the size are ours
DELETE FROM `areatrigger_template` WHERE `Id`=1500001 AND `IsCustom`=1;
INSERT INTO `areatrigger_template` (`Id`, `IsCustom`, `Flags`, `ActionSetId`, `ActionSetFlags`, `VerifiedBuild`) VALUES
(1500001, 1, 0, 0, 0, 0);
DELETE FROM `areatrigger_create_properties` WHERE `Id`=7520 AND `IsCustom`=0;
INSERT INTO `areatrigger_create_properties` (`Id`, `IsCustom`, `AreaTriggerId`, `IsAreatriggerCustom`, `Flags`, `MoveCurveId`, `ScaleCurveId`, `MorphCurveId`, `FacingCurveId`, `AnimId`, `AnimKitId`, `DecalPropertiesId`, `SpellForVisuals`, `TimeToTargetScale`, `Speed`, `Shape`, `ShapeData0`, `ShapeData1`, `ShapeData2`, `ShapeData3`, `ShapeData4`, `ShapeData5`, `ScriptName`, `VerifiedBuild`) VALUES
(7520, 0, 1500001, 1, 0, 0, 0, 0, 0, -1, 0, 0, NULL, 0, 1, 0, 4, 4, 0, 0, 0, 0, '', 0);
