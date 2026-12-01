-- Paladin: the table at Krasus' Landing (An Urgent Gathering, Weapons of Legend)
--
-- Wowhead's "Retribution Paladin Artifact Acquisition Preview" (youtube UdUTYzhD1BU, 0:58-1:33) shows Maxwell behind a
-- table, his back to the low wall, with a draenei at its one end and a red-haired blood elf at the opposite front corner:
-- by their looks Vindicator Boros (93249) and Lady Liadrin (90368, the entry before Maxwell's 90369). Maxwell faces
-- Khadgar in the middle of the landing. The table is the unused template 245474 (7af_paladin_table01), by its size next
-- to the people.
--
-- Custom data, not from a sniff: spawn guids 12208006-12208008. Positions are estimated from the recording, around the
-- line from Maxwell to Khadgar; the two carry no weapons in the data.

UPDATE `creature_template_difficulty` SET `MinLevel`=110, `MaxLevel`=110, `LevelScalingMin`=98, `LevelScalingMax`=110 WHERE `DifficultyID`=0 AND `Entry` IN (90368, 93249);

-- Towards Khadgar
UPDATE `creature` SET `orientation`=0.936 WHERE `guid`=12208000 AND `id`=90369;

DELETE FROM `creature` WHERE `guid` IN (12208006, 12208007);
INSERT INTO `creature` (`guid`, `id`, `map`, `zoneId`, `areaId`, `spawnDifficulties`, `PhaseId`, `PhaseGroup`, `modelid`, `equipment_id`, `position_x`, `position_y`, `position_z`, `orientation`, `spawntimesecs`, `wander_distance`, `currentwaypoint`, `MovementType`, `npcflag`, `unit_flags`, `unit_flags2`, `unit_flags3`, `VerifiedBuild`) VALUES
(12208006, 93249, 1220, 0, 0, '0', 0, 0, 0, 0, -845.11, 4257.23, 746.15, 2.57, 300, 0, 0, 0, NULL, NULL, NULL, NULL, 0), -- Vindicator Boros
(12208007, 90368, 1220, 0, 0, '0', 0, 0, 0, 0, -847.87, 4261.75, 746.25, 4.79, 300, 0, 0, 0, NULL, NULL, NULL, NULL, 0); -- Lady Liadrin

DELETE FROM `gameobject` WHERE `guid`=12208008;
INSERT INTO `gameobject` (`guid`, `id`, `map`, `zoneId`, `areaId`, `spawnDifficulties`, `phaseUseFlags`, `PhaseId`, `PhaseGroup`, `terrainSwapMap`, `position_x`, `position_y`, `position_z`, `orientation`, `rotation0`, `rotation1`, `rotation2`, `rotation3`, `spawntimesecs`, `animprogress`, `state`, `ScriptName`, `StringId`, `VerifiedBuild`) VALUES
(12208008, 245474, 1220, 0, 0, '0', 0, 0, 0, -1, -847.64, 4258.85, 746.15, 0.936, 0, 0, 0.451099, 0.892474, 300, 255, 1, '', NULL, 0); -- Table

-- Seen by whoever sees Maxwell there
DELETE FROM `conditions` WHERE `SourceTypeOrReferenceId`=32 AND ((`SourceGroup`=3 AND `SourceEntry` IN (90368, 93249)) OR (`SourceGroup`=5 AND `SourceEntry`=245474));
INSERT INTO `conditions` (`SourceTypeOrReferenceId`, `SourceGroup`, `SourceEntry`, `SourceId`, `ElseGroup`, `ConditionTypeOrReference`, `ConditionTarget`, `ConditionValue1`, `ConditionValue2`, `ConditionValue3`, `NegativeCondition`, `ErrorType`, `ErrorTextId`, `ScriptName`, `Comment`) VALUES
(32, 3, 90368, 0, 0, 47, 0, 38710, 74, 0, 0, 0, 0, '', 'Lady Liadrin (Krasus'' Landing): An Urgent Gathering taken or rewarded'),
(32, 3, 93249, 0, 0, 47, 0, 38710, 74, 0, 0, 0, 0, '', 'Vindicator Boros (Krasus'' Landing): An Urgent Gathering taken or rewarded'),
(32, 5, 245474, 0, 0, 47, 0, 38710, 74, 0, 0, 0, 0, '', 'Table (Krasus'' Landing): An Urgent Gathering taken or rewarded');
