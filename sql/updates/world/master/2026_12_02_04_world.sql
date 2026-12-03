-- Emerald Nightmare: Dragons of Nightmare (encounter 1854), Normal.
-- Ysondre (102679) and two of Emeriss (102683), Lethon (102682), Taerar (102681),
-- rolled per instance. Spawns come in a later file (the user's readings).

-- Templates: hostile, energy bars on the dragons (unit_class 4), scripts
UPDATE `creature_template` SET `faction` = 14, `unit_class` = 4, `ScriptName` = 'boss_ysondre_nightmare' WHERE `entry` = 102679;
UPDATE `creature_template` SET `faction` = 14, `unit_class` = 4, `ScriptName` = 'npc_nightmare_dragon' WHERE `entry` IN (102681, 102682, 102683);
UPDATE `creature_template` SET `faction` = 14, `ScriptName` = 'npc_dragons_nightmare_bloom' WHERE `entry` = 102804;
UPDATE `creature_template` SET `faction` = 14, `ScriptName` = 'npc_dragons_dread_horror' WHERE `entry` = 103044;
UPDATE `creature_template` SET `faction` = 14, `ScriptName` = 'npc_dragons_defiled_spirit' WHERE `entry` = 103080;
UPDATE `creature_template` SET `faction` = 14, `ScriptName` = 'npc_dragons_spirit_shade' WHERE `entry` = 103100;
UPDATE `creature_template` SET `faction` = 14, `ScriptName` = 'npc_dragons_shade_of_taerar' WHERE `entry` = 103145;
UPDATE `creature_template` SET `faction` = 14, `ScriptName` = 'npc_dragons_essence_of_corruption' WHERE `entry` = 103691;
UPDATE `creature_template` SET `faction` = 14, `ScriptName` = 'npc_dragons_seeping_fog' WHERE `entry` = 103697;
UPDATE `creature_template` SET `unit_flags` = 33554432 WHERE `entry` = 107146; -- Nightmare Portal: a visual, UNIT_FLAG_UNINTERACTIBLE

-- They ship at level 1 (TDB): level 110 like Ursoc
UPDATE `creature_template_difficulty` SET `MinLevel` = 110, `MaxLevel` = 110 WHERE `DifficultyID` = 0 AND `Entry` IN
(102679, 102681, 102682, 102683, 102804, 103044, 103080, 103100, 103145, 103691, 103697, 107146);

-- Yells: client broadcast text only (type 14 = yell). Ysondre's and Emeriss' lines are the
-- female column (Text1, SoundKitID2); the core picks it from the speaker's gender.
DELETE FROM `creature_text` WHERE `CreatureID` IN (102679, 102681, 102682, 102683);
INSERT INTO `creature_text` (`CreatureID`, `GroupID`, `ID`, `Text`, `Type`, `Language`, `Probability`, `Emote`, `Duration`, `Sound`, `SoundPlayType`, `BroadcastTextId`, `TextRange`, `comment`) VALUES
(102679, 0, 0, 'The strands of life have been severed! The dreamers must be avenged!', 14, 0, 100, 0, 0, 58510, 0, 106175, 3, 'Ysondre - Aggro'),
(102679, 1, 0, 'Come forth, dreamers... and claim your vengeance!', 14, 0, 100, 0, 0, 58500, 0, 106176, 3, 'Ysondre - Call Defiled Spirit'),
(102679, 2, 0, 'Give yourself over, as I did.', 14, 0, 50, 0, 0, 58505, 0, 108557, 3, 'Ysondre - Killed a player'),
(102679, 2, 1, 'No one resists the Nightmare!', 14, 0, 50, 0, 0, 58504, 0, 108555, 3, 'Ysondre - Killed a player'),
(102679, 3, 0, 'The Nightmare is inescapable.', 14, 0, 50, 0, 0, 58506, 0, 108562, 3, 'Ysondre - Wipe'),
(102679, 3, 1, 'All will succumb to the Nightmare!', 14, 0, 50, 0, 0, 58512, 0, 106309, 3, 'Ysondre - Wipe'),
(102679, 4, 0, 'It fades. It all fades away...', 14, 0, 50, 0, 0, 58511, 0, 106183, 3, 'Ysondre - Death'),
(102679, 4, 1, 'At last... the long dream comes.', 14, 0, 50, 0, 0, 58499, 0, 108558, 3, 'Ysondre - Death'),
(102683, 0, 0, 'Hope is a disease of the soul! This land shall wither and die!', 14, 0, 100, 0, 0, 58507, 0, 106177, 3, 'Emeriss - Arrives'),
(102682, 0, 0, 'I can sense the shadow on your hearts. There can be no rest for the wicked!', 14, 0, 100, 0, 0, 58508, 0, 106179, 3, 'Lethon - Arrives'),
(102682, 1, 0, 'Your wicked souls shall feed my power!', 14, 0, 100, 0, 0, 58502, 0, 106180, 3, 'Lethon - Siphon Spirit'),
(102681, 0, 0, 'Peace is but a fleeting dream! Let the Nightmare reign!', 14, 0, 100, 0, 0, 58509, 0, 106181, 3, 'Taerar - Arrives'),
(102681, 1, 0, 'Children of madness! I release you upon this world!', 14, 0, 100, 0, 0, 58501, 0, 106182, 3, 'Taerar - Shades of Taerar');

-- Spell scripts
DELETE FROM `spell_script_names` WHERE `ScriptName` IN ('spell_dragons_target_pick', 'spell_dragons_mark', 'spell_dragons_seeping_fog_sleep');
INSERT INTO `spell_script_names` (`spell_id`, `ScriptName`) VALUES
(203147, 'spell_dragons_target_pick'),
(207573, 'spell_dragons_target_pick'),
(205329, 'spell_dragons_target_pick'),
(205331, 'spell_dragons_target_pick'),
(203888, 'spell_dragons_target_pick'),
(203787, 'spell_dragons_target_pick'),
(203102, 'spell_dragons_mark'),
(203125, 'spell_dragons_mark'),
(203124, 'spell_dragons_mark'),
(203121, 'spell_dragons_mark'),
(205341, 'spell_dragons_seeping_fog_sleep');

-- Dark Offering heals Lethon or Ysondre (TARGET_UNIT_NEARBY_ENTRY needs the entries)
DELETE FROM `conditions` WHERE `SourceTypeOrReferenceId` = 13 AND `SourceEntry` = 203897;
INSERT INTO `conditions` (`SourceTypeOrReferenceId`, `SourceGroup`, `SourceEntry`, `SourceId`, `ElseGroup`, `ConditionTypeOrReference`, `ConditionTarget`, `ConditionValue1`, `ConditionValue2`, `ConditionValue3`, `NegativeCondition`, `ErrorType`, `ErrorTextId`, `ScriptName`, `Comment`) VALUES
(13, 1, 203897, 0, 0, 31, 0, 3, 102682, 0, 0, 0, 0, '', 'Dark Offering - Lethon'),
(13, 1, 203897, 0, 1, 31, 0, 3, 102679, 0, 0, 0, 0, '', 'Dark Offering - Ysondre');

-- Seeping Fog cloud: 205337 creates area trigger 6108, which has no shape in 7.3.5's data.
-- A 4 yd sphere (calibrate item 5); the cloud creature's AI does the sleep.
DELETE FROM `areatrigger_template` WHERE `Id` = 6108 AND `IsCustom` = 0;
INSERT INTO `areatrigger_template` (`Id`, `IsCustom`, `Flags`, `ActionSetId`, `ActionSetFlags`, `VerifiedBuild`) VALUES
(6108, 0, 0, 0, 0, 0);

DELETE FROM `areatrigger_create_properties` WHERE `Id` = 6108 AND `IsCustom` = 0;
INSERT INTO `areatrigger_create_properties` (`Id`, `IsCustom`, `AreaTriggerId`, `IsAreatriggerCustom`, `Flags`, `Shape`, `ShapeData0`, `ShapeData1`, `DecalPropertiesId`, `ScriptName`, `VerifiedBuild`) VALUES
(6108, 0, 6108, 0, 0, 0, 4, 4, 0, '', 0);
