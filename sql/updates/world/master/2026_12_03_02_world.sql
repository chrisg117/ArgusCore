-- Emerald Nightmare: Xavius (103769, encounter 1864), Normal: templates, the sleeping body,
-- spawns (placeholders until the user's readings), text, spell and area trigger scripts,
-- conditions, and Malfurion's gossip into the Rift of Aln after Cenarius.

-- Templates: scripts; energy bar (unit_class 4) for Call of Nightmares / Writhing Deep (100 energy)
UPDATE `creature_template` SET `faction` = 14, `unit_class` = 4, `ScriptName` = 'boss_xavius' WHERE `entry` = 103769;
UPDATE `creature_template` SET `faction` = 14, `ScriptName` = 'npc_xavius_corruption_horror' WHERE `entry` = 103695;
UPDATE `creature_template` SET `faction` = 14, `ScriptName` = 'npc_xavius_lurking_terror' WHERE `entry` = 103694;
UPDATE `creature_template` SET `faction` = 14, `ScriptName` = 'npc_xavius_inconceivable_horror' WHERE `entry` = 105611;
UPDATE `creature_template` SET `faction` = 14, `ScriptName` = 'npc_xavius_nightmare_tentacle' WHERE `entry` = 104592;
UPDATE `creature_template` SET `faction` = 14, `ScriptName` = 'npc_xavius_dread_abomination' WHERE `entry` = 105343;
UPDATE `creature_template` SET `ScriptName` = 'npc_xavius_dream_of_ysera' WHERE `entry` = 105245;

-- Every Xavius entry ships at level 1: level 110
UPDATE `creature_template_difficulty` SET `MinLevel` = 110, `MaxLevel` = 110
WHERE `Entry` IN (103769, 103695, 103694, 105611, 104592, 105343, 110732, 105245) AND `DifficultyID` = 0;
-- Spell summons (210264, 212124, ...) clamp the summoner's level to the scaling range (0-0 here)
UPDATE `creature_template_difficulty` SET `LevelScalingMin` = 110, `LevelScalingMax` = 110
WHERE `Entry` IN (103695, 103694, 105611, 104592, 105343) AND `DifficultyID` = 0;

-- The Dread Abomination, Inconceivable Horror and Creature of Madness list the invisible
-- stalker (11686) as a second model and picked it at random: only their own model is drawn
UPDATE `creature_template_model` SET `Probability` = 0 WHERE `CreatureID` IN (105343, 105611, 110732) AND `CreatureDisplayID` = 11686;

-- The sleeping body a dreamer leaves behind (custom 1520050): a copy of the Dream of Ysera's
-- template with the invisible stalker model; 206002 (CLONE_CASTER) gives it the player's look.
DELETE FROM `creature_template` WHERE `entry` = 1520050;
DELETE FROM `creature_template_model` WHERE `CreatureID` = 1520050;
DELETE FROM `creature_template_difficulty` WHERE `Entry` = 1520050;
DROP TEMPORARY TABLE IF EXISTS `xavius_body_template`;
CREATE TEMPORARY TABLE `xavius_body_template` SELECT * FROM `creature_template` WHERE `entry` = 105245;
UPDATE `xavius_body_template` SET `entry` = 1520050, `name` = 'Dreaming Body', `subname` = NULL, `faction` = 35, `ScriptName` = 'npc_xavius_dreaming_body';
INSERT INTO `creature_template` SELECT * FROM `xavius_body_template`;
DROP TEMPORARY TABLE `xavius_body_template`;
INSERT INTO `creature_template_model` (`CreatureID`, `Idx`, `CreatureDisplayID`, `Probability`, `VerifiedBuild`) VALUES
(1520050, 0, 11686, 1, 0);
DROP TEMPORARY TABLE IF EXISTS `xavius_body_difficulty`;
CREATE TEMPORARY TABLE `xavius_body_difficulty` SELECT * FROM `creature_template_difficulty` WHERE `Entry` = 105245 AND `DifficultyID` = 0;
UPDATE `xavius_body_difficulty` SET `Entry` = 1520050, `MinLevel` = 110, `MaxLevel` = 110;
INSERT INTO `creature_template_difficulty` SELECT * FROM `xavius_body_difficulty`;
DROP TEMPORARY TABLE `xavius_body_difficulty`;

-- Spawns in the Rift of Aln. PLACEHOLDERS until the user's readings (the Rift's floor is flat
-- at z 147.71): Xavius 40 yd in from WorldSafeLocs 5534 along its facing, facing back toward it;
-- the Dream of Ysera 23 yd to his side, facing him.
DELETE FROM `creature` WHERE `guid` IN (1520122, 1520123);
INSERT INTO `creature` (`guid`, `id`, `map`, `zoneId`, `areaId`, `spawnDifficulties`, `phaseUseFlags`, `PhaseId`, `PhaseGroup`, `terrainSwapMap`, `modelid`, `equipment_id`, `position_x`, `position_y`, `position_z`, `orientation`, `spawntimesecs`, `wander_distance`, `currentwaypoint`, `curHealthPct`, `MovementType`, `npcflag`, `unit_flags`, `unit_flags2`, `unit_flags3`, `ScriptName`, `StringId`, `VerifiedBuild`) VALUES
(1520122, 103769, 1520, 0, 0, '14', 0, 0, 0, -1, 0, 0, -3018.3, -5054.9, 147.71, 0.80, 604800, 0, 0, 100, 0, 0, 0, 0, 0, '', NULL, 0),
(1520123, 105245, 1520, 0, 0, '14', 0, 0, 0, -1, 0, 0, -3000.0, -5070.0, 147.71, 2.45, 300, 0, 0, 100, 0, 0, 0, 0, 0, '', NULL, 0);

-- Yells: client broadcast text only (14 yell, 42 raid boss whisper)
DELETE FROM `creature_text` WHERE `CreatureID` IN (103769, 105245);
INSERT INTO `creature_text` (`CreatureID`, `GroupID`, `ID`, `Text`, `Type`, `Language`, `Probability`, `Emote`, `Duration`, `Sound`, `SoundPlayType`, `BroadcastTextId`, `TextRange`, `comment`) VALUES
(103769, 0, 0, 'The Nightmare has corrupted dragons, gods, and legends. Your downfall will be simple and swift!', 14, 0, 100, 0, 0, 58726, 0, 109326, 3, 'Xavius - Aggro'),
(103769, 1, 0, 'NO! I will not permit it!', 14, 0, 100, 0, 0, 58731, 0, 109340, 3, 'Xavius - The Dream'),
(103769, 2, 0, 'No more dreams! Only Nightmare!', 14, 0, 50, 0, 0, 58734, 0, 109344, 3, 'Xavius - A player wakes'),
(103769, 2, 1, 'Your respite is over! Awaken and face your doom!', 14, 0, 50, 0, 0, 58735, 0, 109345, 3, 'Xavius - A player wakes'),
(103769, 3, 0, 'I''ll slice into the heart of you!', 14, 0, 34, 0, 0, 58737, 0, 109348, 3, 'Xavius - Nightmare Blades'),
(103769, 3, 1, 'Time to cut the last tether to your mortal life!', 14, 0, 33, 0, 0, 58748, 0, 109350, 3, 'Xavius - Nightmare Blades'),
(103769, 3, 2, 'I will sever you from the waking world!', 14, 0, 33, 0, 0, 58747, 0, 109349, 3, 'Xavius - Nightmare Blades'),
(103769, 4, 0, 'I''ll level you one by one!', 14, 0, 34, 0, 0, 58750, 0, 109352, 3, 'Xavius - Corruption Meteor'),
(103769, 4, 1, 'Time to crush your dreams!', 14, 0, 33, 0, 0, 58751, 0, 109353, 3, 'Xavius - Corruption Meteor'),
(103769, 4, 2, 'Feel the devastation of the Nightmare!', 14, 0, 33, 0, 0, 58749, 0, 109351, 3, 'Xavius - Corruption Meteor'),
(103769, 5, 0, 'Another dreamer for my Nightmare!', 14, 0, 20, 0, 0, 58727, 0, 109329, 3, 'Xavius - Killed a player'),
(103769, 5, 1, 'Eternal slumber! Eternal madness!', 14, 0, 20, 0, 0, 58728, 0, 109333, 3, 'Xavius - Killed a player'),
(103769, 5, 2, 'My victory draws near!', 14, 0, 20, 0, 0, 58743, 0, 109335, 3, 'Xavius - Killed a player'),
(103769, 5, 3, 'This fate awaits you all!', 14, 0, 20, 0, 0, 58729, 0, 109334, 3, 'Xavius - Killed a player'),
(103769, 5, 4, 'You will never stir again!', 14, 0, 20, 0, 0, 58742, 0, 109331, 3, 'Xavius - Killed a player'),
(103769, 6, 0, 'Your souls are mine, woven for all time into the fabric of the Nightmare!', 14, 0, 50, 0, 0, 58730, 0, 109336, 3, 'Xavius - Wipe'),
(103769, 6, 1, 'My victory is absolute. The power of Nightmare grows!', 14, 0, 50, 0, 0, 58744, 0, 109339, 3, 'Xavius - Wipe'),
(103769, 7, 0, 'My work... left... unfinished...', 14, 0, 100, 0, 0, 58746, 0, 109346, 3, 'Xavius - Death'),
(103769, 8, 0, 'Nightmares are... never... forgotten...', 14, 0, 100, 0, 0, 58736, 0, 109347, 3, 'Xavius - Death 2'),
(103769, 9, 0, '|TInterface\\Icons\\Ability_Xavius_NightmareBlades.blp:20|tXavius'' |cFFFF0000|Hspell:206656|h[Nightmare Blades]|h|r have targetted you.', 42, 0, 100, 0, 0, 0, 0, 110346, 3, 'Xavius - Nightmare Blades whisper'),
(103769, 10, 0, 'You have been targeted by Lurking Eruption!', 42, 0, 100, 0, 0, 0, 0, 110353, 3, 'Xavius - Lurking Eruption whisper'),
(105245, 0, 0, 'Embrace the Dreaming, champions! It can save you!', 14, 0, 100, 0, 0, 58732, 0, 109342, 3, 'Dream of Ysera - The Dream');

-- Spell scripts
DELETE FROM `spell_script_names` WHERE `ScriptName` IN ('spell_xavius_nightmare_torment', 'spell_xavius_descent_into_madness', 'spell_xavius_dream_simulacrum', 'spell_xavius_darkening_soul', 'spell_xavius_blackening_soul', 'spell_xavius_pick_dummy', 'spell_xavius_writhing_deep', 'spell_xavius_crushing_shadows', 'spell_xavius_corruption_meteor_split', 'spell_xavius_bonds_of_terror_pick', 'spell_xavius_bonds_of_terror_partner', 'spell_xavius_bonds_of_terror');
INSERT INTO `spell_script_names` (`spell_id`, `ScriptName`) VALUES
(189960, 'spell_xavius_nightmare_torment'),
(208431, 'spell_xavius_descent_into_madness'),
(206005, 'spell_xavius_dream_simulacrum'),
(206651, 'spell_xavius_darkening_soul'),
(209158, 'spell_xavius_blackening_soul'),
(209000, 'spell_xavius_pick_dummy'),
(208322, 'spell_xavius_pick_dummy'),
(206308, 'spell_xavius_pick_dummy'),
(226194, 'spell_xavius_writhing_deep'),
(208860, 'spell_xavius_crushing_shadows'),
(206369, 'spell_xavius_corruption_meteor_split'),
(207849, 'spell_xavius_corruption_meteor_split'),
(210449, 'spell_xavius_bonds_of_terror_pick'),
(210451, 'spell_xavius_bonds_of_terror_partner'),
(209034, 'spell_xavius_bonds_of_terror');

-- Entry targets: the Corruption Horror rises at Xavius; Dark Ruination is channelled at him;
-- Darkened Discharge hits players only.
DELETE FROM `conditions` WHERE `SourceTypeOrReferenceId` = 13 AND `SourceEntry` IN (210264, 209288, 207859);
INSERT INTO `conditions` (`SourceTypeOrReferenceId`, `SourceGroup`, `SourceEntry`, `SourceId`, `ElseGroup`, `ConditionTypeOrReference`, `ConditionTarget`, `ConditionValue1`, `ConditionValue2`, `ConditionValue3`, `NegativeCondition`, `ErrorType`, `ErrorTextId`, `ScriptName`, `Comment`) VALUES
(13, 1, 210264, 0, 0, 31, 0, 3, 103769, 0, 0, 0, 0, '', 'Manifest Corruption - Xavius'),
(13, 1, 209288, 0, 0, 31, 0, 3, 103769, 0, 0, 0, 0, '', 'Dark Ruination - Xavius'),
(13, 1, 207859, 0, 0, 32, 0, 0x10, 0, 0, 0, 0, 0, '', 'Darkened Discharge - players');

-- Area triggers: 6452 the Tainted Discharge pool (4 yd, decal), 6790 the Bonds tether (no shape
-- in the client; the 3 yd break is the aura script's)
DELETE FROM `areatrigger_template` WHERE `Id` IN (6452, 6790) AND `IsCustom` = 0;
INSERT INTO `areatrigger_template` (`Id`, `IsCustom`, `Flags`, `ActionSetId`, `ActionSetFlags`, `VerifiedBuild`) VALUES
(6452, 0, 0, 0, 0x800, 0),
(6790, 0, 0, 0, 0, 0);
DELETE FROM `areatrigger_create_properties` WHERE `Id` IN (6452, 6790) AND `IsCustom` = 0;
INSERT INTO `areatrigger_create_properties` (`Id`, `IsCustom`, `AreaTriggerId`, `IsAreatriggerCustom`, `Flags`, `Shape`, `ShapeData0`, `ShapeData1`, `DecalPropertiesId`, `ScriptName`, `VerifiedBuild`) VALUES
(6452, 0, 6452, 0, 0, 0, 4, 4, 20, 'at_xavius_tainted_discharge', 0),
(6790, 0, 6790, 0, 0, 0, 0.5, 0.5, 0, '', 0);

-- Malfurion (106482): after Cenarius, "Send me to the Rift of Aln!" (120678 / 120679)
UPDATE `creature_template` SET `npcflag` = `npcflag` | 1 WHERE `entry` = 106482;
-- His spawn's explicit npcflag 0 overrode the template: NULL takes the template's flags
UPDATE `creature` SET `npcflag` = NULL WHERE `guid` = 1520121;
DELETE FROM `creature_template_gossip` WHERE `CreatureID` = 106482;
INSERT INTO `creature_template_gossip` (`CreatureID`, `MenuID`, `VerifiedBuild`) VALUES (106482, 1520001, 0);
DELETE FROM `npc_text` WHERE `ID` = 1520001;
INSERT INTO `npc_text` (`ID`, `Probability0`, `Probability1`, `Probability2`, `Probability3`, `Probability4`, `Probability5`, `Probability6`, `Probability7`, `BroadcastTextID0`, `BroadcastTextID1`, `BroadcastTextID2`, `BroadcastTextID3`, `BroadcastTextID4`, `BroadcastTextID5`, `BroadcastTextID6`, `BroadcastTextID7`, `VerifiedBuild`) VALUES
(1520001, 1, 0, 0, 0, 0, 0, 0, 0, 120678, 0, 0, 0, 0, 0, 0, 0, 0);
DELETE FROM `gossip_menu` WHERE `MenuID` = 1520001;
INSERT INTO `gossip_menu` (`MenuID`, `TextID`, `VerifiedBuild`) VALUES (1520001, 1520001, 0);
DELETE FROM `gossip_menu_option` WHERE `MenuID` = 1520001;
INSERT INTO `gossip_menu_option` (`MenuID`, `OptionID`, `OptionNpc`, `OptionText`, `OptionBroadcastTextID`, `ActionMenuID`, `ActionPoiID`, `BoxCoded`, `BoxMoney`, `BoxText`, `BoxBroadcastTextID`, `VerifiedBuild`) VALUES
(1520001, 0, 0, 'Send me to the Rift of Aln!', 120679, 0, 0, 0, 0, NULL, 0, 0);
-- The option shows once Cenarius (DATA_CENARIUS 5) is DONE (3): INSTANCE_INFO boss state (2)
DELETE FROM `conditions` WHERE `SourceTypeOrReferenceId` = 15 AND `SourceGroup` = 1520001;
INSERT INTO `conditions` (`SourceTypeOrReferenceId`, `SourceGroup`, `SourceEntry`, `SourceId`, `ElseGroup`, `ConditionTypeOrReference`, `ConditionTarget`, `ConditionValue1`, `ConditionValue2`, `ConditionValue3`, `NegativeCondition`, `ErrorType`, `ErrorTextId`, `ScriptName`, `Comment`) VALUES
(15, 1520001, 0, 0, 0, 13, 0, 5, 3, 2, 0, 0, 0, '', 'Malfurion - Rift of Aln after Cenarius');
