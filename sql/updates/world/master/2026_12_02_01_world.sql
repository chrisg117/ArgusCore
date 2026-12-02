-- Emerald Nightmare: Ursoc (100497, encounter 1841), Normal.
-- Positions are the user's .gps readings in the Grizzly Hills wing (2026-12-02):
-- his spot, facing the room entrance at (-12278.53, -13099.95).

-- Templates: hostile, energy bar (unit_class 4), scripts
UPDATE `creature_template` SET `faction` = 14, `unit_class` = 4, `ScriptName` = 'boss_ursoc' WHERE `entry` = 100497;
UPDATE `creature_template` SET `faction` = 14, `ScriptName` = 'npc_ursoc_nightmare_image' WHERE `entry` = 100576;
UPDATE `creature_template_difficulty` SET `MinLevel` = 110, `MaxLevel` = 110 WHERE `Entry` = 100576 AND `DifficultyID` = 0;

-- Spawn: Normal only (14)
DELETE FROM `creature` WHERE `guid` = 1520111;
INSERT INTO `creature` (`guid`, `id`, `map`, `zoneId`, `areaId`, `spawnDifficulties`, `phaseUseFlags`, `PhaseId`, `PhaseGroup`, `terrainSwapMap`, `modelid`, `equipment_id`, `position_x`, `position_y`, `position_z`, `orientation`, `spawntimesecs`, `wander_distance`, `currentwaypoint`, `curHealthPct`, `MovementType`, `npcflag`, `unit_flags`, `unit_flags2`, `unit_flags3`, `ScriptName`, `StringId`, `VerifiedBuild`) VALUES
(1520111, 100497, 1520, 0, 0, '14', 0, 0, 0, -1, 0, 0, -12164.858, -13101.71, 331.43936, 3.1261, 604800, 0, 0, 100, 0, 0, 0, 0, 0, '', NULL, 0);

-- Yells: client broadcast text only (type 14 = yell)
DELETE FROM `creature_text` WHERE `CreatureID` = 100497;
INSERT INTO `creature_text` (`CreatureID`, `GroupID`, `ID`, `Text`, `Type`, `Language`, `Probability`, `Emote`, `Duration`, `Sound`, `SoundPlayType`, `BroadcastTextId`, `TextRange`, `comment`) VALUES
(100497, 0, 0, 'You should have fled! Now I''ll feed your bones to the storm crows!', 14, 0, 100, 0, 0, 58379, 0, 106101, 3, 'Ursoc - Aggro'),
(100497, 1, 0, 'I WILL FLATTEN YOU LIKE SAPLINGS!', 14, 0, 50, 0, 0, 58385, 0, 108500, 3, 'Ursoc - Focused Gaze'),
(100497, 1, 1, 'STAMP AND TRAMPLE! CRUSH AND CRUMPLE!', 14, 0, 50, 0, 0, 58386, 0, 106106, 3, 'Ursoc - Focused Gaze'),
(100497, 2, 0, 'THE NIGHTMARE GROWS! THE NIGHTMARE DEVOURS!', 14, 0, 34, 0, 0, 58387, 0, 106107, 3, 'Ursoc - Roaring Cacophony'),
(100497, 2, 1, 'RRAAAUUUGHHHH!', 14, 0, 33, 0, 0, 58388, 0, 108502, 3, 'Ursoc - Roaring Cacophony'),
(100497, 2, 2, 'THE WILDS TREMBLE BEFORE MY FURY!', 14, 0, 33, 0, 0, 58390, 0, 108501, 3, 'Ursoc - Roaring Cacophony'),
(100497, 3, 0, 'You are free of this place... how I envy you!', 14, 0, 50, 0, 0, 58381, 0, 106103, 3, 'Ursoc - Killed a player'),
(100497, 3, 1, 'By the will of the Nightmare Lord!', 14, 0, 50, 0, 0, 58382, 0, 106104, 3, 'Ursoc - Killed a player'),
(100497, 4, 0, 'Should have fled. SHOULD HAVE LISTENED!', 14, 0, 100, 0, 0, 58389, 0, 106105, 3, 'Ursoc - Wipe'),
(100497, 5, 0, 'The Nightmare''s veil is lifted... I return at last... to the long slumber.', 14, 0, 100, 0, 0, 58383, 0, 106102, 3, 'Ursoc - Death');

-- Spell scripts
DELETE FROM `spell_script_names` WHERE `ScriptName` IN ('spell_ursoc_roaring_cacophony', 'spell_ursoc_nightmarish_cacophony', 'spell_ursoc_nightmarish_cacophony_fear', 'spell_ursoc_focused_gaze', 'spell_ursoc_barreling_impact', 'spell_ursoc_trampling_slam');
INSERT INTO `spell_script_names` (`spell_id`, `ScriptName`) VALUES
(197969, 'spell_ursoc_roaring_cacophony'),
(197980, 'spell_ursoc_nightmarish_cacophony'),
(197980, 'spell_ursoc_nightmarish_cacophony_fear'),
(198006, 'spell_ursoc_focused_gaze'),
(198109, 'spell_ursoc_barreling_impact'),
(199237, 'spell_ursoc_trampling_slam');

-- Barreling Momentum hitbox: client area trigger 5415 has no shape in 7.3.5's data;
-- a 6 yd sphere attached to Ursoc (Flags 0x4 HasAttached), no decal (calibrate item 3)
DELETE FROM `areatrigger_template` WHERE `Id` = 5415 AND `IsCustom` = 0;
INSERT INTO `areatrigger_template` (`Id`, `IsCustom`, `Flags`, `ActionSetId`, `ActionSetFlags`, `VerifiedBuild`) VALUES
(5415, 0, 0, 0, 0, 0);

DELETE FROM `areatrigger_create_properties` WHERE `Id` = 5415 AND `IsCustom` = 0;
INSERT INTO `areatrigger_create_properties` (`Id`, `IsCustom`, `AreaTriggerId`, `IsAreatriggerCustom`, `Flags`, `Shape`, `ShapeData0`, `ShapeData1`, `DecalPropertiesId`, `ScriptName`, `VerifiedBuild`) VALUES
(5415, 0, 5415, 0, 4, 0, 6, 6, 0, 'at_ursoc_barreling_momentum', 0);

-- Nightmarish Cacophony: its entry-area targets hit every unit in range without a
-- condition on this core; players only (both effects, SourceGroup 3)
DELETE FROM `conditions` WHERE `SourceTypeOrReferenceId` = 13 AND `SourceEntry` = 197980;
INSERT INTO `conditions` (`SourceTypeOrReferenceId`, `SourceGroup`, `SourceEntry`, `SourceId`, `ElseGroup`, `ConditionTypeOrReference`, `ConditionTarget`, `ConditionValue1`, `ConditionValue2`, `ConditionValue3`, `NegativeCondition`, `ErrorType`, `ErrorTextId`, `ScriptName`, `Comment`) VALUES
(13, 3, 197980, 0, 0, 31, 0, 4, 0, 0, 0, 0, 0, '', 'Nightmarish Cacophony - players only');
