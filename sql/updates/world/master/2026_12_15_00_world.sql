-- Warrior: Legacy of the Icebreaker (39191), Shield's Rest (map 1495), scenario 909: Odyn's offer, Hruthnir in Skyhold, the leap,
-- the tomb's people and the way to Pillik
--
-- Sources: the client's DB2 data (safe locations 5091, 5124 and 5125, map difficulty, broadcast texts and their sound kits, quest POI);
-- LegionCore 7.3.5 (github.com/dufernst/LegionCore-7.3.5, GPL 2.0, world database of 2020-04-25): Odyn as the giver, Hruthnir's place
-- in Skyhold and his gossip, the spawns of the warrior's phase on map 1495, factions, weapons and the doors' templates.
--
-- Custom: spawn guids 12206100-12206197 (creatures) and 12206100-12206109 (gameobjects). Estimated: Hruthnir's levels in Skyhold, the
-- English name of the wind door 243541 (LegionCore has it only in Russian), Magnar's weapons.

-- Odyn offers it once Protection is chosen
DELETE FROM `quest_template_addon` WHERE `ID`=39191;
INSERT INTO `quest_template_addon` (`ID`, `AllowableClasses`, `PrevQuestID`) VALUES
(39191, 1, 40579);
DELETE FROM `creature_queststarter` WHERE `id`=96469 AND `quest`=39191;
INSERT INTO `creature_queststarter` (`id`, `quest`, `VerifiedBuild`) VALUES
(96469, 39191, 0);

-- Hruthnir waits in Skyhold while the quest is under way
DELETE FROM `creature` WHERE `guid`=12206098;
INSERT INTO `creature` (`guid`, `id`, `map`, `zoneId`, `areaId`, `spawnDifficulties`, `PhaseId`, `PhaseGroup`, `modelid`, `equipment_id`, `position_x`, `position_y`, `position_z`, `orientation`, `spawntimesecs`, `wander_distance`, `currentwaypoint`, `MovementType`, `npcflag`, `unit_flags`, `unit_flags2`, `unit_flags3`, `VerifiedBuild`) VALUES
(12206098, 96660, 1479, 7813, 7813, '0', 5089, 0, 0, 1, 1080.07, 7224.55, 98.0406, 3.08472, 300, 0, 0, 0, NULL, NULL, NULL, NULL, 0);
DELETE FROM `phase_area` WHERE `AreaId`=7813 AND `PhaseId`=5089;
INSERT INTO `phase_area` (`AreaId`, `PhaseId`, `Comment`) VALUES
(7813, 5089, 'Warrior Order Hall - Hruthnir, while Legacy of the Icebreaker (39191) is under way');
DELETE FROM `conditions` WHERE `SourceTypeOrReferenceId`=26 AND `SourceGroup`=5089 AND `SourceEntry`=7813;
DELETE FROM `conditions` WHERE `SourceTypeOrReferenceId`=15 AND `SourceGroup` IN (18694, 18743);
INSERT INTO `conditions` (`SourceTypeOrReferenceId`, `SourceGroup`, `SourceEntry`, `SourceId`, `ElseGroup`, `ConditionTypeOrReference`, `ConditionTarget`, `ConditionValue1`, `ConditionValue2`, `ConditionValue3`, `NegativeCondition`, `ErrorType`, `ErrorTextId`, `ScriptName`, `Comment`) VALUES
(26, 5089, 7813, 0, 0, 47, 0, 39191, 8, 0, 0, 0, 0, '', 'Apply phase 5089 in Skyhold while quest 39191 is incomplete'),
(15, 18694, 0, 0, 0, 48, 0, 279784, 0, 0, 0, 0, 0, '', 'Let us go to the tomb: 39191 in the log, Hruthnir not yet spoken to');
UPDATE `creature_template` SET `faction`=1665, `npcflag`=1, `ScriptName`='npc_hruthnir_skyhold' WHERE `entry`=96660;
DELETE FROM `creature_template_gossip` WHERE `CreatureID`=96660;
INSERT INTO `creature_template_gossip` (`CreatureID`, `MenuID`, `VerifiedBuild`) VALUES
(96660, 18694, 0);
DELETE FROM `npc_text` WHERE `ID` IN (27177, 27242);
INSERT INTO `npc_text` (`ID`, `Probability0`, `BroadcastTextID0`, `VerifiedBuild`) VALUES
(27177, 1, 98285, 0),
(27242, 1, 98791, 0);
DELETE FROM `gossip_menu` WHERE `MenuID` IN (18694, 18743);
INSERT INTO `gossip_menu` (`MenuID`, `TextID`, `VerifiedBuild`) VALUES
(18694, 27177, 0),
(18743, 27242, 0);
DELETE FROM `gossip_menu_option` WHERE `MenuID` IN (18694, 18743);
INSERT INTO `gossip_menu_option` (`MenuID`, `OptionID`, `OptionNpc`, `OptionText`, `OptionBroadcastTextID`, `ActionMenuID`, `VerifiedBuild`) VALUES
(18694, 0, 0, 'Let us go to the tomb.', 98292, 0, 0),
(18743, 0, 0, 'I will protect you, Hruthnir.', 98793, 0, 0);

-- The leap: Jump to Prot Scenario lands at safe location 5091
DELETE FROM `spell_target_position` WHERE `ID`=187803;
INSERT INTO `spell_target_position` (`ID`, `EffectIndex`, `OrderIndex`, `MapID`, `PositionX`, `PositionY`, `PositionZ`, `Orientation`, `VerifiedBuild`) VALUES
(187803, 1, 0, 1495, 4914.0, -91.5451, 66.1409, 2.70054, 0);
DELETE FROM `spell_script_names` WHERE `spell_id`=187803;
INSERT INTO `spell_script_names` (`spell_id`, `ScriptName`) VALUES
(187803, 'spell_warrior_jump_to_prot_scenario');

-- Shield's Rest
DELETE FROM `instance_template` WHERE `map`=1495;
INSERT INTO `instance_template` (`map`, `parent`, `script`) VALUES
(1495, 0, 'instance_shields_rest');
DELETE FROM `scenarios` WHERE `map`=1495;
INSERT INTO `scenarios` (`map`, `difficulty`, `scenario_A`, `scenario_H`) VALUES
(1495, 12, 909, 909);

-- Level 1 and friendly to all in TDB
UPDATE `creature_template_difficulty` SET `MinLevel`=110, `MaxLevel`=110, `LevelScalingMin`=98, `LevelScalingMax`=110 WHERE `DifficultyID`=0 AND `Entry` IN (96660, 96468, 96571, 94713, 94714, 96433, 96455, 94813, 94707, 97123, 96034, 90970, 94708, 94710, 94718, 97752, 108702, 96740);
UPDATE `creature_template` SET `faction`=2804, `ScriptName`='npc_hruthnir_tomb' WHERE `entry`=96468;
UPDATE `creature_template` SET `faction`=16 WHERE `entry` IN (96571, 96433, 96455, 94813);
UPDATE `creature_template` SET `faction`=16, `ScriptName`='npc_shields_rest_lesser_imp' WHERE `entry`=94713;
UPDATE `creature_template` SET `faction`=16, `ScriptName`='npc_pillik' WHERE `entry`=94714;
UPDATE `creature_template` SET `faction`=14 WHERE `entry` IN (94707, 97123);
UPDATE `creature_template` SET `faction`=2156 WHERE `entry` IN (90970, 94708, 94718);
UPDATE `creature_template` SET `faction`=2832 WHERE `entry`=94710;
UPDATE `creature_template` SET `faction`=7 WHERE `entry`=97752;
UPDATE `creature_template` SET `unit_flags`=33040 WHERE `entry`=96034;
UPDATE `creature_template` SET `unit_flags`=33554688 WHERE `entry`=96740;

-- Weapons
DELETE FROM `creature_equip_template` WHERE `ID`=1 AND `CreatureID` IN (96468, 96660, 96433, 94707, 97123, 94813, 96034);
INSERT INTO `creature_equip_template` (`CreatureID`, `ID`, `ItemID1`, `AppearanceModID1`, `ItemVisual1`, `ItemID2`, `AppearanceModID2`, `ItemVisual2`, `ItemID3`, `AppearanceModID3`, `ItemVisual3`, `VerifiedBuild`) VALUES
(96468, 1, 108939, 0, 0, 0, 0, 0, 0, 0, 0, 0),
(96660, 1, 108939, 0, 0, 0, 0, 0, 0, 0, 0, 0),
(96433, 1, 106864, 0, 0, 0, 0, 0, 106865, 0, 0, 0),
(94707, 1, 62902, 0, 0, 0, 0, 0, 0, 0, 0, 0),
(97123, 1, 62902, 0, 0, 0, 0, 0, 0, 0, 0, 0),
(94813, 1, 56230, 0, 0, 0, 0, 0, 0, 0, 0, 0),
(96034, 1, 128288, 0, 0, 128289, 0, 0, 0, 0, 0, 0);

-- The doors TDB lacks
DELETE FROM `gameobject_template` WHERE `entry` IN (243522, 243541, 243897);
INSERT INTO `gameobject_template` (`entry`, `type`, `displayId`, `name`, `IconName`, `castBarCaption`, `unk1`, `size`, `Data10`, `VerifiedBuild`) VALUES
(243522, 0, 33309, 'Tombs Door', '', '', '', 1, 1, 0),
(243541, 0, 19414, 'Mysterious Passage', '', '', '', 3.5, 1, 0),
(243897, 0, 33309, 'Tombs Door', '', '', '', 1, 1, 0);
DELETE FROM `gameobject_template_addon` WHERE `entry` IN (243522, 243541, 243897);
INSERT INTO `gameobject_template_addon` (`entry`, `faction`, `flags`) VALUES
(243522, 1375, 32),
(243541, 1375, 32),
(243897, 1375, 33);

-- Hruthnir and Pillik
DELETE FROM `creature_text` WHERE `CreatureID` IN (96660, 96468, 94714);
INSERT INTO `creature_text` (`CreatureID`, `GroupID`, `ID`, `Text`, `Type`, `Language`, `Probability`, `Emote`, `Duration`, `Sound`, `SoundPlayType`, `BroadcastTextId`, `TextRange`, `comment`) VALUES
(96660, 0, 0, 'Our journey will be a quick one. A single leap from Skyhold will take us to Azeroth. Follow me!', 12, 0, 100, 0, 0, 60357, 0, 98295, 0, 'Hruthnir - leap'),
(96468, 0, 0, 'A glorious landing! Are you ready to find Magnar?', 12, 0, 100, 0, 0, 60384, 0, 98317, 0, 'Hruthnir - landing'),
(96468, 1, 0, 'His tomb is not far.', 12, 0, 100, 0, 0, 60385, 0, 98318, 0, 'Hruthnir - landing 2'),
(96468, 2, 0, 'The dead are rising! Something is not right...', 12, 0, 100, 0, 0, 60386, 0, 98386, 0, 'Hruthnir - first dead'),
(96468, 3, 0, 'These warriors are restless! They must sense some kind of disturbance...', 12, 0, 100, 0, 0, 60387, 0, 98388, 0, 'Hruthnir - first dead down'),
(96468, 4, 0, 'Onward! We are almost to Magnar''s tomb.', 12, 0, 100, 0, 0, 60388, 0, 98389, 0, 'Hruthnir - onward'),
(96468, 5, 0, 'The dead are everywhere! Their souls must be sworn to Magnar.', 12, 0, 100, 0, 0, 60424, 0, 98550, 0, 'Hruthnir - more dead'),
(96468, 6, 0, 'They buried him here after his only defeat...', 12, 0, 100, 0, 0, 60422, 0, 98319, 0, 'Hruthnir - the tomb'),
(96468, 7, 0, 'Desecrators! We must slay these abominations!', 12, 0, 100, 0, 0, 60423, 0, 98320, 0, 'Hruthnir - Pillik'),
(96468, 8, 0, 'A good fight! Follow me. I will open the tomb.', 12, 0, 100, 0, 0, 60394, 0, 98321, 0, 'Hruthnir - Pillik dead'),
(96468, 9, 0, 'The guardians do not obey me! Seems we will have to do this the hard way.', 12, 0, 100, 0, 0, 60395, 0, 98322, 0, 'Hruthnir - guardians'),
(96468, 10, 0, 'These spirit winds are relentless! We cannot walk through.', 12, 0, 100, 0, 0, 60396, 0, 98685, 0, 'Hruthnir - winds'),
(96468, 11, 0, '%s ponders the situation at hand.', 16, 0, 100, 0, 0, 0, 0, 98686, 0, 'Hruthnir - ponders'),
(96468, 12, 0, 'We should be able to leap over this.', 12, 0, 100, 0, 0, 60397, 0, 98323, 0, 'Hruthnir - leap'),
(96468, 13, 0, 'His madness infects his guards, they do not recognize me.', 12, 0, 100, 0, 0, 60398, 0, 98688, 0, 'Hruthnir - guards'),
(96468, 14, 0, 'Watch out!', 12, 0, 100, 0, 0, 60399, 0, 98689, 0, 'Hruthnir - watch out'),
(96468, 15, 0, 'That door is sealed with lightning. We must find a way through!', 12, 0, 100, 0, 0, 60400, 0, 98690, 0, 'Hruthnir - lightning door'),
(96468, 16, 0, 'Like I always say, if you can''t reach it, throw something at it. Never fails!', 12, 0, 100, 0, 0, 60401, 0, 98691, 0, 'Hruthnir - throw'),
(96468, 17, 0, 'Here we are... Magnar''s chamber!', 12, 0, 100, 0, 0, 60402, 0, 98692, 0, 'Hruthnir - chamber'),
(96468, 18, 0, 'Champion, we must save him! I will find the words to spur him on to the Halls of Valor, but he may resist the truth and turn his guards against me.', 12, 0, 100, 0, 0, 60403, 0, 98324, 0, 'Hruthnir - save him'),
(96468, 19, 0, 'Say the word and we shall begin.', 12, 0, 100, 0, 0, 60404, 0, 98325, 0, 'Hruthnir - say the word'),
(96468, 20, 0, '%s eyes Reylar the Stormcaller cautiously.', 16, 0, 100, 0, 0, 0, 0, 98662, 0, 'Hruthnir - Reylar'),
(94714, 0, 0, 'Come to me, my impish kin! We shall devour the power within!', 14, 0, 100, 0, 0, 60389, 0, 98595, 0, 'Pillik - aggro'),
(94714, 1, 0, 'You seem delirious!', 12, 0, 100, 0, 0, 60390, 0, 98596, 0, 'Pillik - fight 1'),
(94714, 2, 0, 'But I am mysterious...', 12, 0, 100, 0, 0, 60391, 0, 98597, 0, 'Pillik - fight 2'),
(94714, 3, 0, 'You''ll catch me soon, friend...', 12, 0, 100, 0, 0, 60392, 0, 98598, 0, 'Pillik - fight 3'),
(94714, 4, 0, 'Why... so serious...?', 12, 0, 100, 0, 0, 60393, 0, 98599, 0, 'Pillik - fight 4');

-- The warrior's phase of Shield's Rest
DELETE FROM `creature` WHERE `map`=1495 AND `guid` BETWEEN 12206100 AND 12206299;
INSERT INTO `creature` (`guid`, `id`, `map`, `zoneId`, `areaId`, `spawnDifficulties`, `PhaseId`, `PhaseGroup`, `modelid`, `equipment_id`, `position_x`, `position_y`, `position_z`, `orientation`, `spawntimesecs`, `wander_distance`, `currentwaypoint`, `MovementType`, `npcflag`, `unit_flags`, `unit_flags2`, `unit_flags3`, `VerifiedBuild`) VALUES
(12206100, 90970, 1495, 7541, 7744, '12', 0, 0, 0, 0, 4921.14, -57.1949, 122.202, 2.80187, 86400, 25, 0, 1, NULL, NULL, NULL, NULL, 0),
(12206101, 90970, 1495, 7541, 7744, '12', 0, 0, 0, 0, 4900, -50.5042, 115.39, 3.32159, 86400, 25, 0, 1, NULL, NULL, NULL, NULL, 0),
(12206102, 90970, 1495, 7541, 7744, '12', 0, 0, 0, 0, 4925.84, -108.867, 90.9797, 3.98789, 86400, 25, 0, 1, NULL, NULL, NULL, NULL, 0),
(12206103, 90970, 1495, 7541, 7744, '12', 0, 0, 0, 0, 4949.02, -88.6889, 115.058, 1.24013, 86400, 25, 0, 1, NULL, NULL, NULL, NULL, 0),
(12206104, 90970, 1495, 7541, 7744, '12', 0, 0, 0, 0, 4936.77, -92.3837, 93.6953, 0.913628, 86400, 25, 0, 1, NULL, NULL, NULL, NULL, 0),
(12206105, 90970, 1495, 7541, 7744, '12', 0, 0, 0, 0, 4910.47, -32.3299, 57.8449, 3.34809, 86400, 25, 0, 1, NULL, NULL, NULL, NULL, 0),
(12206106, 90970, 1495, 7541, 7744, '12', 0, 0, 0, 0, 4898.44, -119.911, 79.5155, 1.1268, 86400, 25, 0, 1, NULL, NULL, NULL, NULL, 0),
(12206107, 90970, 1495, 7541, 7744, '12', 0, 0, 0, 0, 4901.71, -108.415, 77.2016, 0.980351, 86400, 25, 0, 1, NULL, NULL, NULL, NULL, 0),
(12206108, 90970, 1495, 7541, 7744, '12', 0, 0, 0, 0, 4895.61, -81.7795, 82.4299, 5.90223, 86400, 25, 0, 1, NULL, NULL, NULL, NULL, 0),
(12206109, 90970, 1495, 7541, 7744, '12', 0, 0, 0, 0, 4896.88, -61.2309, 97.0799, 5.19863, 86400, 25, 0, 1, NULL, NULL, NULL, NULL, 0),
(12206110, 90970, 1495, 7541, 7744, '12', 0, 0, 0, 0, 4843.81, -41.4392, 64.578, 5.54817, 86400, 25, 0, 1, NULL, NULL, NULL, NULL, 0),
(12206111, 90970, 1495, 7541, 7744, '12', 0, 0, 0, 0, 4879.16, -82.7552, 71.322, 6.13036, 86400, 25, 0, 1, NULL, NULL, NULL, NULL, 0),
(12206112, 90970, 1495, 7541, 7744, '12', 0, 0, 0, 0, 4886.12, -80.1615, 91.8394, 5.90223, 86400, 25, 0, 1, NULL, NULL, NULL, NULL, 0),
(12206113, 90970, 1495, 7541, 7744, '12', 0, 0, 0, 0, 4924.6, -67.9809, 95.7027, 4.21941, 86400, 25, 0, 1, NULL, NULL, NULL, NULL, 0),
(12206114, 90970, 1495, 7541, 7744, '12', 0, 0, 0, 0, 4813.07, -62.2674, 95.1195, 1.80407, 86400, 25, 0, 1, NULL, NULL, NULL, NULL, 0),
(12206115, 90970, 1495, 7541, 7744, '12', 0, 0, 0, 0, 4851.9, 65.1858, 30.6054, 6.26105, 86400, 25, 0, 1, NULL, NULL, NULL, NULL, 0),
(12206116, 90970, 1495, 7541, 7744, '12', 0, 0, 0, 0, 4817.55, 17.7139, 53.7455, 0.766533, 86400, 25, 0, 1, NULL, NULL, NULL, NULL, 0),
(12206117, 90970, 1495, 7541, 7744, '12', 0, 0, 0, 0, 4756.29, 69.0178, 20.381, 4.51549, 86400, 25, 0, 1, NULL, NULL, NULL, NULL, 0),
(12206118, 90970, 1495, 7541, 7744, '12', 0, 0, 0, 0, 4808.42, 48.9844, 14.954, 2.05071, 86400, 25, 0, 1, NULL, NULL, NULL, NULL, 0),
(12206119, 90970, 1495, 7541, 7744, '12', 0, 0, 0, 0, 4877.42, 137.144, 36.1863, 4.17682, 86400, 25, 0, 1, NULL, NULL, NULL, NULL, 0),
(12206120, 90970, 1495, 7541, 7744, '12', 0, 0, 0, 0, 4734.77, 161.009, 28.3048, 4.99976, 86400, 25, 0, 1, NULL, NULL, NULL, NULL, 0),
(12206121, 90970, 1495, 7541, 7744, '12', 0, 0, 0, 0, 4799.14, 165.917, 18.4418, 4.94984, 86400, 25, 0, 1, NULL, NULL, NULL, NULL, 0),
(12206122, 90970, 1495, 7541, 7744, '12', 0, 0, 0, 0, 4768.83, 40.4462, 7.32207, 2.37877, 86400, 25, 0, 1, NULL, NULL, NULL, NULL, 0),
(12206123, 94707, 1495, 7541, 7744, '12', 0, 0, 0, 1, 4671.09, 376.424, -27.1586, 5.34563, 86400, 0, 0, 0, NULL, NULL, NULL, NULL, 0),
(12206124, 94707, 1495, 7541, 7744, '12', 0, 0, 0, 1, 4664.29, 339.844, -27.1586, 0.811495, 86400, 0, 0, 0, NULL, NULL, NULL, NULL, 0),
(12206125, 94708, 1495, 7541, 7744, '12', 0, 0, 0, 0, 4919.6, 94.9375, 70.6693, 6.14209, 86400, 0, 0, 0, NULL, NULL, NULL, NULL, 0),
(12206126, 94708, 1495, 7541, 7744, '12', 0, 0, 0, 0, 4784.57, -26.3194, 49.2405, 3.64808, 86400, 0, 0, 0, NULL, NULL, NULL, NULL, 0),
(12206127, 94710, 1495, 7541, 7744, '12', 0, 0, 0, 0, 4856.88, -112.566, 62.4153, 5.34729, 86400, 2, 0, 1, NULL, NULL, NULL, NULL, 0),
(12206128, 94710, 1495, 7541, 7744, '12', 0, 0, 0, 0, 4878.07, -160.101, 67.9062, 2.48548, 86400, 4, 0, 1, NULL, NULL, NULL, NULL, 0),
(12206129, 94710, 1495, 7541, 7744, '12', 0, 0, 0, 0, 4949.08, -41.651, 62.7137, 4.482, 86400, 0, 0, 0, NULL, NULL, NULL, NULL, 0),
(12206130, 94710, 1495, 7541, 7744, '12', 0, 0, 0, 0, 4824.06, 46.885, 43.4978, 2.32393, 86400, 5, 0, 1, NULL, NULL, NULL, NULL, 0),
(12206131, 94710, 1495, 7541, 7744, '12', 0, 0, 0, 0, 4920.83, 82.9911, 45.0928, 4.67725, 86400, 2, 0, 1, NULL, NULL, NULL, NULL, 0),
(12206132, 94710, 1495, 7541, 7744, '12', 0, 0, 0, 0, 4896, 139.032, 40.2547, 2.59667, 86400, 5, 0, 1, NULL, NULL, NULL, NULL, 0),
(12206133, 94710, 1495, 7541, 7744, '12', 0, 0, 0, 0, 4765.53, 13.463, 9.79538, 0.793685, 86400, 2, 0, 1, NULL, NULL, NULL, NULL, 0),
(12206134, 94713, 1495, 7541, 7744, '12', 0, 0, 0, 0, 4790.08, 136.481, -8.93403, 6.11132, 86400, 7, 0, 1, NULL, NULL, NULL, NULL, 0),
(12206135, 94713, 1495, 7541, 7744, '12', 0, 0, 0, 0, 4793.57, 146.247, -9.92336, 5.57508, 86400, 2, 0, 1, NULL, NULL, NULL, NULL, 0),
(12206136, 94713, 1495, 7541, 7744, '12', 0, 0, 0, 0, 4818.72, 139.156, -6.44444, 1.5988, 86400, 0, 0, 0, NULL, NULL, NULL, NULL, 0),
(12206137, 94713, 1495, 7541, 7744, '12', 0, 0, 0, 0, 4816.4, 131.885, -6.37847, 6.11132, 86400, 7, 0, 1, NULL, NULL, NULL, NULL, 0),
(12206138, 94713, 1495, 7541, 7744, '12', 0, 0, 0, 0, 4806.62, 151.66, -9.74084, 6.11132, 86400, 4, 0, 1, NULL, NULL, NULL, NULL, 0),
(12206139, 94713, 1495, 7541, 7744, '12', 0, 0, 0, 0, 4797.73, 126.427, -7.72222, 0.614604, 86400, 4, 0, 1, NULL, NULL, NULL, NULL, 0),
(12206140, 94713, 1495, 7541, 7744, '12', 0, 0, 0, 0, 4799.65, 138.168, -9.09209, 6.11132, 86400, 3, 0, 1, NULL, NULL, NULL, NULL, 0),
(12206141, 94713, 1495, 7541, 7744, '12', 0, 0, 0, 0, 4810.4, 125.943, -6.43576, 0.60541, 86400, 1, 0, 1, NULL, NULL, NULL, NULL, 0),
(12206142, 94714, 1495, 7541, 7744, '12', 0, 0, 0, 0, 4807.08, 142.043, -9.1058, 1.21732, 86400, 0, 0, 0, NULL, NULL, NULL, NULL, 0),
(12206143, 94718, 1495, 7541, 7744, '12', 0, 0, 0, 0, 4912.29, -6.8507, 55.6249, 3.01936, 86400, 25, 0, 1, NULL, NULL, NULL, NULL, 0),
(12206144, 94718, 1495, 7541, 7744, '12', 0, 0, 0, 0, 4925.44, -103.918, 82.0987, 2.2927, 86400, 25, 0, 1, NULL, NULL, NULL, NULL, 0),
(12206145, 94718, 1495, 7541, 7744, '12', 0, 0, 0, 0, 4824.52, 165.198, 52.9213, 4.34187, 86400, 25, 0, 1, NULL, NULL, NULL, NULL, 0),
(12206146, 94718, 1495, 7541, 7744, '12', 0, 0, 0, 0, 4734.5, 5.73611, 16.6788, 1.80313, 86400, 25, 0, 1, NULL, NULL, NULL, NULL, 0),
(12206147, 94813, 1495, 7541, 7744, '12', 0, 0, 0, 1, 4813.92, 273.729, -28.895, 0.5276, 86400, 0, 0, 0, NULL, NULL, NULL, NULL, 0),
(12206148, 94813, 1495, 7541, 7744, '12', 0, 0, 0, 1, 4844.43, 268.108, -27.8509, 2.34569, 86400, 0, 0, 0, NULL, NULL, NULL, NULL, 0),
(12206149, 94813, 1495, 7541, 7744, '12', 0, 0, 0, 1, 4834.26, 296.087, -25.1905, 4.59189, 86400, 0, 0, 0, NULL, NULL, NULL, NULL, 0),
(12206150, 96034, 1495, 7541, 7744, '12', 0, 0, 0, 1, 4687.01, 354.116, -27.1586, 6.0992, 86400, 0, 0, 0, NULL, NULL, NULL, NULL, 0),
(12206151, 96433, 1495, 7541, 7744, '12', 0, 0, 0, 1, 4820.82, 232.885, -21.7637, 4.64565, 86400, 0, 0, 0, NULL, NULL, NULL, NULL, 0),
(12206152, 96455, 1495, 7541, 7744, '12', 0, 0, 0, 0, 4829.44, 214.459, -19.5991, 6.24157, 86400, 0, 0, 0, NULL, NULL, NULL, NULL, 0),
(12206153, 96455, 1495, 7541, 7744, '12', 0, 0, 0, 0, 4827.65, 220.274, -19.3217, 6.05015, 86400, 0, 0, 0, NULL, NULL, NULL, NULL, 0),
(12206154, 96455, 1495, 7541, 7744, '12', 0, 0, 0, 0, 4819.67, 230.358, -11.6955, 0, 86400, 10, 0, 1, NULL, NULL, NULL, NULL, 0),
(12206155, 96455, 1495, 7541, 7744, '12', 0, 0, 0, 0, 4827.46, 230.403, -18.2217, 0, 86400, 5, 0, 1, NULL, NULL, NULL, NULL, 0),
(12206156, 96455, 1495, 7541, 7744, '12', 0, 0, 0, 0, 4812.78, 233.814, -18.6924, 0, 86400, 8, 0, 1, NULL, NULL, NULL, NULL, 0),
(12206157, 96455, 1495, 7541, 7744, '12', 0, 0, 0, 0, 4793.14, 327.93, -22.51, 6.04614, 86400, 0, 0, 0, NULL, NULL, NULL, NULL, 0),
(12206158, 96455, 1495, 7541, 7744, '12', 0, 0, 0, 0, 4795, 339.71, -21.71, 0, 86400, 0, 0, 0, NULL, NULL, NULL, NULL, 0),
(12206159, 96468, 1495, 7541, 7744, '12', 0, 0, 0, 1, 4884.71, -77.9149, 60.9946, 5.86107, 86400, 0, 0, 0, NULL, NULL, NULL, NULL, 0),
(12206160, 96571, 1495, 7541, 7744, '12', 0, 0, 0, 0, 4884.51, 91.7326, 17.0625, 5.32367, 86400, 0, 0, 0, NULL, NULL, NULL, NULL, 0),
(12206161, 96571, 1495, 7541, 7744, '12', 0, 0, 0, 0, 4786.16, 113.498, -6.47355, 4.83866, 86400, 0, 0, 0, NULL, NULL, NULL, NULL, 0),
(12206162, 96571, 1495, 7541, 7744, '12', 0, 0, 0, 0, 4875.09, 35.7118, 27.6322, 4.69743, 86400, 0, 0, 0, NULL, NULL, NULL, NULL, 0),
(12206163, 96571, 1495, 7541, 7744, '12', 0, 0, 0, 0, 4806.69, 103.286, -3.92361, 4.83866, 86400, 0, 0, 0, NULL, NULL, NULL, NULL, 0),
(12206164, 96571, 1495, 7541, 7744, '12', 0, 0, 0, 0, 4777.09, 115.536, -5.9184, 4.83866, 86400, 4, 0, 1, NULL, NULL, NULL, NULL, 0),
(12206165, 96571, 1495, 7541, 7744, '12', 0, 0, 0, 0, 4879.87, 44.882, 25.853, 4.6121, 86400, 0, 0, 0, NULL, NULL, NULL, NULL, 0),
(12206166, 96571, 1495, 7541, 7744, '12', 0, 0, 0, 0, 4814.1, 111.28, -3.84201, 4.83866, 86400, 2, 0, 1, NULL, NULL, NULL, NULL, 0),
(12206167, 96571, 1495, 7541, 7744, '12', 0, 0, 0, 0, 4877.78, 84.8056, 17.375, 5.24236, 86400, 0, 0, 0, NULL, NULL, NULL, NULL, 0),
(12206168, 96571, 1495, 7541, 7744, '12', 0, 0, 0, 0, 4794.91, 118.47, -6.90451, 4.83866, 86400, 1, 0, 1, NULL, NULL, NULL, NULL, 0),
(12206169, 96571, 1495, 7541, 7744, '12', 0, 0, 0, 0, 4823.25, 131.311, -4.34896, 4.83866, 86400, 2, 0, 1, NULL, NULL, NULL, NULL, 0),
(12206170, 96571, 1495, 7541, 7744, '12', 0, 0, 0, 0, 4869.36, 43.2986, 25.7381, 4.94583, 86400, 0, 0, 0, NULL, NULL, NULL, NULL, 0),
(12206171, 96571, 1495, 7541, 7744, '12', 0, 0, 0, 0, 4801.99, 108.984, -5.08854, 4.83866, 86400, 3, 0, 1, NULL, NULL, NULL, NULL, 0),
(12206172, 96571, 1495, 7541, 7744, '12', 0, 0, 0, 0, 4870.47, 91.4896, 14.9617, 5.06459, 86400, 0, 0, 0, NULL, NULL, NULL, NULL, 0),
(12206173, 96571, 1495, 7541, 7744, '12', 0, 0, 0, 0, 4802.92, 120.29, -6.49929, 4.83866, 86400, 3, 0, 1, NULL, NULL, NULL, NULL, 0),
(12206174, 96571, 1495, 7541, 7744, '12', 0, 0, 0, 0, 4818.92, 124.477, -4.64236, 4.83866, 86400, 5, 0, 1, NULL, NULL, NULL, NULL, 0),
(12206175, 96571, 1495, 7541, 7744, '12', 0, 0, 0, 0, 4796.81, 110.394, -5.75, 4.83866, 86400, 2, 0, 1, NULL, NULL, NULL, NULL, 0),
(12206176, 96571, 1495, 7541, 7744, '12', 0, 0, 0, 0, 4878.03, 92.2604, 15.7446, 5.06459, 86400, 0, 0, 0, NULL, NULL, NULL, NULL, 0),
(12206177, 96571, 1495, 7541, 7744, '12', 0, 0, 0, 0, 4798.09, 131.891, -8.40104, 4.83866, 86400, 3, 0, 1, NULL, NULL, NULL, NULL, 0),
(12206178, 96571, 1495, 7541, 7744, '12', 0, 0, 0, 0, 4877.14, -15.9427, 42.8142, 4.61466, 86400, 0, 0, 0, NULL, NULL, NULL, NULL, 0),
(12206179, 96571, 1495, 7541, 7744, '12', 0, 0, 0, 0, 4792.23, 105.12, -5.59722, 4.83866, 86400, 7, 0, 1, NULL, NULL, NULL, NULL, 0),
(12206180, 96571, 1495, 7541, 7744, '12', 0, 0, 0, 0, 4819.57, 116.068, -3.44965, 4.83866, 86400, 2, 0, 1, NULL, NULL, NULL, NULL, 0),
(12206181, 96571, 1495, 7541, 7744, '12', 0, 0, 0, 0, 4870.9, -11.4254, 41.9565, 4.69999, 86400, 0, 0, 0, NULL, NULL, NULL, NULL, 0),
(12206182, 96571, 1495, 7541, 7744, '12', 0, 0, 0, 0, 4777.8, 139.901, -7.25174, 4.83866, 86400, 0, 0, 0, NULL, NULL, NULL, NULL, 0),
(12206183, 96571, 1495, 7541, 7744, '12', 0, 0, 0, 0, 4797.56, 139.328, -9.29514, 4.83866, 86400, 6, 0, 1, NULL, NULL, NULL, NULL, 0),
(12206184, 96571, 1495, 7541, 7744, '12', 0, 0, 0, 0, 4801.19, 143.113, -9.51389, 4.83866, 86400, 2, 0, 1, NULL, NULL, NULL, NULL, 0),
(12206185, 96740, 1495, 7541, 7744, '12', 0, 0, 0, 0, 4843.41, 283.127, -28.895, 2.72934, 86400, 0, 0, 0, NULL, NULL, NULL, NULL, 0),
(12206186, 96740, 1495, 7541, 7744, '12', 0, 0, 0, 0, 4819.82, 287.181, -28.727, 0, 86400, 0, 0, 0, NULL, NULL, NULL, NULL, 0),
(12206187, 97752, 1495, 7541, 7744, '12', 0, 0, 0, 0, 4846.74, -113.29, 63.2884, 0, 86400, 2, 0, 1, NULL, NULL, NULL, NULL, 0),
(12206188, 97752, 1495, 7541, 7744, '12', 0, 0, 0, 0, 4893.38, -40.349, 53.3514, 0, 86400, 4, 0, 1, NULL, NULL, NULL, NULL, 0),
(12206189, 97752, 1495, 7541, 7744, '12', 0, 0, 0, 0, 4842.91, -85.7865, 62.7077, 0, 86400, 5, 0, 1, NULL, NULL, NULL, NULL, 0),
(12206190, 97752, 1495, 7541, 7744, '12', 0, 0, 0, 0, 4955.78, -129.668, 66.2524, 0, 86400, 2, 0, 1, NULL, NULL, NULL, NULL, 0),
(12206191, 97752, 1495, 7541, 7744, '12', 0, 0, 0, 0, 4887.96, -166.444, 86.9417, 4.48444, 86400, 0, 0, 0, NULL, NULL, NULL, NULL, 0),
(12206192, 97752, 1495, 7541, 7744, '12', 0, 0, 0, 0, 4847.62, 14.8837, 31.5704, 0, 86400, 5, 0, 1, NULL, NULL, NULL, NULL, 0),
(12206193, 97752, 1495, 7541, 7744, '12', 0, 0, 0, 0, 4827.69, -31.059, 62.1545, 0, 86400, 3, 0, 1, NULL, NULL, NULL, NULL, 0),
(12206194, 97752, 1495, 7541, 7744, '12', 0, 0, 0, 0, 4835.06, -0.621528, 34.7999, 0, 86400, 1, 0, 1, NULL, NULL, NULL, NULL, 0),
(12206195, 108702, 1495, 7541, 7744, '12', 0, 0, 0, 0, 4717.42, 128.536, 0.233154, 0, 86400, 5, 0, 1, NULL, NULL, NULL, NULL, 0),
(12206196, 108702, 1495, 7541, 7744, '12', 0, 0, 0, 0, 4715.06, 84.5799, 0.529922, 0, 86400, 6, 0, 1, NULL, NULL, NULL, NULL, 0),
(12206197, 108702, 1495, 7541, 7744, '12', 0, 0, 0, 0, 4682.33, 61.0486, 0.498263, 0, 86400, 1, 0, 1, NULL, NULL, NULL, NULL, 0);
DELETE FROM `gameobject` WHERE `map`=1495 AND `guid` BETWEEN 12206100 AND 12206199;
INSERT INTO `gameobject` (`guid`, `id`, `map`, `zoneId`, `areaId`, `spawnDifficulties`, `PhaseId`, `PhaseGroup`, `position_x`, `position_y`, `position_z`, `orientation`, `rotation0`, `rotation1`, `rotation2`, `rotation3`, `spawntimesecs`, `animprogress`, `state`, `VerifiedBuild`) VALUES
(12206100, 243522, 1495, 7541, 7744, '12', 0, 0, 4810.29, 169.38, -11.217, 4.54166, 0, 0, 0, 1, 86400, 255, 1, 0),
(12206101, 243541, 1495, 7541, 7744, '12', 0, 0, 4832.58, 283.66, -28.9783, 1.37412, 0, 0, 0, 1, 86400, 255, 1, 0),
(12206102, 243897, 1495, 7541, 7744, '12', 0, 0, 4788.23, 335.417, -36.436, 6.07129, 0, 0, 0, 1, 86400, 255, 1, 0),
(12206103, 247410, 1495, 7541, 7744, '12', 0, 0, 4780.25, 276.007, -36.4064, 2.93199, 0, 0, 0, 1, 86400, 255, 1, 0),
(12206104, 247410, 1495, 7541, 7744, '12', 0, 0, 4843.87, 345.017, -28.9783, 4.5031, 0, 0, 0, 1, 86400, 255, 1, 0),
(12206105, 247410, 1495, 7541, 7744, '12', 0, 0, 4890.85, 315.288, -36.4368, 6.09452, 0, 0, 0, 1, 86400, 255, 1, 0),
(12206106, 249409, 1495, 7541, 7744, '12', 0, 0, 4825.5, 340.259, -28.636, 6.12063, 0, 0, 0, 1, 86400, 255, 1, 0),
(12206107, 249415, 1495, 7541, 7744, '12', 0, 0, 4858.18, 334.545, -28.6359, 2.96293, 0, 0, 0, 1, 86400, 255, 1, 0),
(12206108, 250606, 1495, 7541, 7744, '12', 0, 0, 4815.02, 282.764, -28.5559, 6.12338, 0, 0, 0, 1, 86400, 255, 1, 0),
(12206109, 250607, 1495, 7541, 7744, '12', 0, 0, 4846.99, 276.309, -28.5756, 2.95439, 0, 0, 0, 1, 86400, 255, 1, 0);
