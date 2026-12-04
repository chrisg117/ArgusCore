-- Emerald Nightmare: Xavius follow-ups (user, 2026-12-04): the Dream of Ysera is an invisible
-- speaker; the outro in the Emerald Dream (retail kill video): the raid is sent to WorldSafeLocs
-- 5859 by 225949 and the cleansed Cenarius speaks from his dais.

-- Dream of Ysera: no client data places her; she only speaks. Invisible model (her own,
-- yseradragon at 50% alpha, never shows in the retail kill video).
UPDATE `creature_template_model` SET `CreatureDisplayID` = 11686 WHERE `CreatureID` = 105245 AND `Idx` = 0;

-- Cenarius (cleansed) in the Emerald Dream
UPDATE `creature_template` SET `faction` = 35, `ScriptName` = 'npc_xavius_cenarius' WHERE `entry` = 106912;
UPDATE `creature_template_difficulty` SET `MinLevel` = 110, `MaxLevel` = 110 WHERE `Entry` = 106912 AND `DifficultyID` = 0;

-- Spawn: PLACEHOLDER (calibrate: his dais by the pond in the video) 70 yd ahead of the landing,
-- facing it; ground height probed on the server (31.89).
DELETE FROM `creature` WHERE `guid` = 1520124;
INSERT INTO `creature` (`guid`, `id`, `map`, `zoneId`, `areaId`, `spawnDifficulties`, `phaseUseFlags`, `PhaseId`, `PhaseGroup`, `terrainSwapMap`, `modelid`, `equipment_id`, `position_x`, `position_y`, `position_z`, `orientation`, `spawntimesecs`, `wander_distance`, `currentwaypoint`, `curHealthPct`, `MovementType`, `npcflag`, `unit_flags`, `unit_flags2`, `unit_flags3`, `ScriptName`, `StringId`, `VerifiedBuild`) VALUES
(1520124, 106912, 1520, 0, 0, '14', 0, 0, 0, -1, 0, 0, -3008.8, 8483.5, 31.89, 1.17, 300, 0, 0, 100, 0, NULL, NULL, NULL, NULL, '', NULL, 0);

-- His outro lines (spoken, chat "Cenarius says")
DELETE FROM `creature_text` WHERE `CreatureID` = 106912;
INSERT INTO `creature_text` (`CreatureID`, `GroupID`, `ID`, `Text`, `Type`, `Language`, `Probability`, `Emote`, `Duration`, `Sound`, `SoundPlayType`, `BroadcastTextId`, `TextRange`, `comment`) VALUES
(106912, 0, 0, 'Heroes! Champions! Step forth and hear me!', 12, 0, 100, 0, 0, 58741, 0, 109359, 3, 'Cenarius - Xavius outro 1'),
(106912, 1, 0, 'The Nightmare has long been a cancer eager to consume the Emerald Dream. Had Xavius succeeded, his corruption would have overwhelmed Azeroth, giving rise to a living Nightmare.', 12, 0, 100, 0, 0, 58740, 0, 109360, 3, 'Cenarius - Xavius outro 2'),
(106912, 2, 0, 'Your triumph restores the Dream and safeguards your world. The allies of Xavius will never relent, but this road, at least, is closed to them.', 12, 0, 100, 0, 0, 58739, 0, 109361, 3, 'Cenarius - Xavius outro 3'),
(106912, 3, 0, 'To honor your courage, I offer passage into the pure heart of the Dream. As you feel the essence of life blooming beneath your feet, know that it endures thanks to what you achieved this day.', 12, 0, 100, 0, 0, 58738, 0, 109362, 3, 'Cenarius - Xavius outro 4');

-- Teleport to the Emerald Dream (225949, TARGET_DEST_DB): WorldSafeLocs 5859, its facing matching
-- the spell's (4.31); z from the server's ground height there
DELETE FROM `spell_target_position` WHERE `ID` = 225949;
INSERT INTO `spell_target_position` (`ID`, `EffectIndex`, `OrderIndex`, `MapID`, `PositionX`, `PositionY`, `PositionZ`, `Orientation`, `VerifiedBuild`) VALUES
(225949, 0, 0, 1520, -2981.4, 8548.0, 35.3, 4.31, 0);
