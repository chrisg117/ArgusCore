-- Paladin: Forging New Strength (39722), Logistical Matters (38933) and A Sound Plan (39756), and the portal back to Dalaran
--
-- Sources: the client's DB2 data (quests, criteria, spells, the Sanctum's model and its doodads), TDB's templates, texts and
-- quest POIs, and Wowhead's map coordinates (Sanctum of Light floor) for the portal and Lord Grayson Shadowbreaker.
--
-- Maxwell by the Libram offers Forging New Strength; the Altar of Ancient Kings is the forge. The forge gives the first trait's cost
-- to an Ashbringer nothing has been bought for, as at the other halls' forges. Maxwell then sends the player to Grayson, who gives
-- A Sound Plan; the Command Map (102589, display 64062, as in the other halls) opens the adventure map, whose zone quests credit it.
-- The map itself draws nothing here: the hall's scouting map is 7af_paladin_missionboard01.m2 (the client's display 40365) on the
-- wall, which has no object in the data, so it is given one (1000001), not selectable, as in the other halls; its size is
-- that of the paladin map objects in the data (1.65).
-- The portal back to Dalaran (251673, the Sanctum's own model) stands on the stone base by the arrival point.
--
-- Custom data, not from a sniff: quest starters, spawn guids 10000200-10000201 (creatures) and 10000108-10000109 (gameobjects), template 1000001, the
-- portal's destination (192241's, the other halls' portal back to Dalaran) and its facing, the scouting map's size and height,
-- from a screenshot of the live game.
--
-- lint: texts pending 39722 progress text: none in any source
-- lint: texts pending 38933 progress text: none in any source
-- lint: texts pending 39756 progress text: none in any source
-- lint: z 10000201 in front of the scouting map, at its middle
-- lint: z 10000109 hangs on the wall, 2.7 yd above the floor (54.73)

INSERT INTO `quest_template_addon` (`ID`, `AllowableClasses`, `PrevQuestID`) VALUES
(39722, 2, 38566),
(38933, 2, 39722),
(39756, 2, 38933)
ON DUPLICATE KEY UPDATE `AllowableClasses`=VALUES(`AllowableClasses`), `PrevQuestID`=VALUES(`PrevQuestID`);

DELETE FROM `creature_queststarter` WHERE (`id`=91866 AND `quest` IN (39722, 38933)) OR (`id`=90250 AND `quest`=39756);
INSERT INTO `creature_queststarter` (`id`, `quest`, `VerifiedBuild`) VALUES
(91866, 39722, 0),
(91866, 38933, 0),
(90250, 39756, 0);

UPDATE `gameobject_template` SET `ScriptName`='go_sanctum_altar_of_ancient_kings' WHERE `entry`=241144;
UPDATE `creature_template` SET `ScriptName`='npc_lord_grayson_shadowbreaker_sanctum' WHERE `entry`=90250;

-- Level 1 in TDB
UPDATE `creature_template_difficulty` SET `MinLevel`=110, `MaxLevel`=110, `LevelScalingMin`=98, `LevelScalingMax`=110 WHERE `DifficultyID`=0 AND `Entry`=90250;

DELETE FROM `creature` WHERE `guid` IN (10000200, 10000201);
INSERT INTO `creature` (`guid`, `id`, `map`, `zoneId`, `areaId`, `spawnDifficulties`, `PhaseId`, `PhaseGroup`, `modelid`, `equipment_id`, `position_x`, `position_y`, `position_z`, `orientation`, `spawntimesecs`, `wander_distance`, `currentwaypoint`, `MovementType`, `npcflag`, `unit_flags`, `unit_flags2`, `unit_flags3`, `VerifiedBuild`) VALUES
(10000200, 90250, 0, 0, 0, '0', 0, 0, 0, 0, 2335.00, -5385.00, 54.73, 4.33, 300, 0, 0, 0, NULL, NULL, NULL, NULL, 0), -- Lord Grayson Shadowbreaker, at his quest marker, facing the map
(10000201, 102589, 0, 0, 0, '0', 0, 0, 64062, 0, 2333.47, -5389.80, 60.73, 0.79, 300, 0, 0, 0, NULL, NULL, NULL, NULL, 0); -- Command Map

DELETE FROM `gameobject` WHERE `guid` IN (10000108, 10000109);
DELETE FROM `gameobject_template` WHERE `entry`=1000001;
INSERT INTO `gameobject_template` (`entry`, `type`, `displayId`, `name`, `size`, `VerifiedBuild`) VALUES
(1000001, 5, 40365, 'Command Map', 1.65, 0);
DELETE FROM `gameobject_template_addon` WHERE `entry`=1000001;
INSERT INTO `gameobject_template_addon` (`entry`, `faction`, `flags`) VALUES
(1000001, 0, 0x30);
INSERT INTO `gameobject` (`guid`, `id`, `map`, `zoneId`, `areaId`, `spawnDifficulties`, `phaseUseFlags`, `PhaseId`, `PhaseGroup`, `terrainSwapMap`, `position_x`, `position_y`, `position_z`, `orientation`, `rotation0`, `rotation1`, `rotation2`, `rotation3`, `spawntimesecs`, `animprogress`, `state`, `ScriptName`, `StringId`, `VerifiedBuild`) VALUES
(10000108, 251673, 0, 0, 0, '0', 0, 0, 0, -1, 2376.040, -5320.240, 54.730, 5.4800, 0, 0, -0.390731, 0.920505, 60, 255, 1, '', NULL, 0); -- Portal to Dalaran, on the stone base
INSERT INTO `gameobject` (`guid`, `id`, `map`, `zoneId`, `areaId`, `spawnDifficulties`, `phaseUseFlags`, `PhaseId`, `PhaseGroup`, `terrainSwapMap`, `position_x`, `position_y`, `position_z`, `orientation`, `rotation0`, `rotation1`, `rotation2`, `rotation3`, `spawntimesecs`, `animprogress`, `state`, `ScriptName`, `StringId`, `VerifiedBuild`) VALUES
(10000109, 1000001, 0, 0, 0, '0', 0, 0, 0, -1, 2332.770, -5390.500, 57.430, 0.7940, 0, 0, 0.386653, 0.922225, 300, 255, 1, '', NULL, 0); -- Scouting map, on the wall (the player's ping)

DELETE FROM `spell_target_position` WHERE `ID`=218168;
INSERT INTO `spell_target_position` (`ID`, `EffectIndex`, `OrderIndex`, `MapID`, `PositionX`, `PositionY`, `PositionZ`, `Orientation`, `VerifiedBuild`) VALUES
(218168, 1, 0, 1220, -838.31, 4317.46, 744.8, 5.8952, 0);

-- Grayson, the map and the portal: for paladins; Grayson and the map once the order is formed
DELETE FROM `conditions` WHERE `SourceTypeOrReferenceId`=32 AND ((`SourceGroup`=3 AND `SourceEntry`=90250) OR (`SourceGroup`=5 AND `SourceEntry`=251673));
INSERT INTO `conditions` (`SourceTypeOrReferenceId`, `SourceGroup`, `SourceEntry`, `SourceId`, `ElseGroup`, `ConditionTypeOrReference`, `ConditionTarget`, `ConditionValue1`, `ConditionValue2`, `ConditionValue3`, `NegativeCondition`, `ErrorType`, `ErrorTextId`, `ScriptName`, `Comment`) VALUES
(32, 3, 90250, 0, 0, 47, 0, 38566, 64, 0, 0, 0, 0, '', 'Lord Grayson Shadowbreaker: A United Force rewarded'),
(32, 5, 251673, 0, 0, 15, 0, 2, 0, 0, 0, 0, 0, '', 'Sanctum of Light - Portal to Dalaran - paladins only');
