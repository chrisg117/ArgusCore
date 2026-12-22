-- In the Blink of an Eye (44663), the Alliance demon hunter's quest after A Weapon of the Alliance: the Portal to
-- Dalaran in Stormwind Keep takes the player to Krasus' Landing on Dalaran while it still floats over Deadwind Pass;
-- Archmage Khadgar in the middle of the city starts the city's teleportation (the scene), and its end sets the player
-- down at Krasus' Landing in the Broken Isles, where Emissary Auldbridge (111109, already spawned in phase 7138) ends it.

-- Portal to Dalaran 254292 (casts 228330) in the Keep's embassy hall, at the quest's map point (-8401, 331) moved off
-- the benches into the hall. No sniff or Wowhead pin gives the spot.
DELETE FROM `gameobject` WHERE `guid` = 15190001;
INSERT INTO `gameobject` (`guid`, `id`, `map`, `zoneId`, `areaId`, `spawnDifficulties`, `phaseUseFlags`, `PhaseId`, `PhaseGroup`, `terrainSwapMap`, `position_x`, `position_y`, `position_z`, `orientation`, `rotation0`, `rotation1`, `rotation2`, `rotation3`, `spawntimesecs`, `animprogress`, `state`, `ScriptName`, `StringId`, `VerifiedBuild`) VALUES
(15190001, 254292, 0, 1519, 6292, '0', 0, 0, 0, -1, -8399.0, 326.5, 147.04, 5.93, 0, 0, 0.1755731, -0.9844672, 120, 255, 1, '', NULL, 0);

-- 228330 triggers both 228327 (Krasus' Landing over Deadwind Pass + credit Fel Cannonball 113762) and 225203 (Krasus'
-- Landing in the Broken Isles): a player on the quest goes to the city over Deadwind Pass, everyone else to the Isles
DELETE FROM `conditions` WHERE `SourceTypeOrReferenceId` = 17 AND `SourceEntry` IN (228327, 225203);
INSERT INTO `conditions` (`SourceTypeOrReferenceId`, `SourceGroup`, `SourceEntry`, `SourceId`, `ElseGroup`, `ConditionTypeOrReference`, `ConditionTarget`, `ConditionValue1`, `ConditionValue2`, `ConditionValue3`, `NegativeCondition`, `ErrorType`, `ErrorTextId`, `ScriptName`, `Comment`) VALUES
(17, 0, 228327, 0, 0, 47, 0, 44663, 8, 0, 0, 0, 0, '', 'Teleport (Dalaran over Deadwind Pass) - only while In the Blink of an Eye is incomplete'),
(17, 0, 225203, 0, 0, 47, 0, 44663, 8, 0, 1, 0, 0, '', 'Teleport (Dalaran, Broken Isles) - not while In the Blink of an Eye is incomplete');

-- Dalaran over Deadwind Pass: the map object 246854 (WMO FileDataID 1120838, with server collision) at the spot and
-- facing the scene gives its Dalaran actor (91744; -11088.33, -1993.40, 741.03, yaw 321 degrees). Checked against
-- 228327's destination: the city's floor under (-11099.8, -2212.36) is at 757.83, the spell's own height.
-- Seen only by players on the quest.
DELETE FROM `gameobject` WHERE `guid` = 15190002;
INSERT INTO `gameobject` (`guid`, `id`, `map`, `zoneId`, `areaId`, `spawnDifficulties`, `phaseUseFlags`, `PhaseId`, `PhaseGroup`, `terrainSwapMap`, `position_x`, `position_y`, `position_z`, `orientation`, `rotation0`, `rotation1`, `rotation2`, `rotation3`, `spawntimesecs`, `animprogress`, `state`, `ScriptName`, `StringId`, `VerifiedBuild`) VALUES
(15190002, 246854, 0, 41, 41, '0', 0, 0, 0, -1, -11088.334961, -1993.402832, 741.033997, 5.6025, 0, 0, 0.333807, -0.942640, 120, 255, 1, '', NULL, 0);

-- Archmage Khadgar 113986 (the Week 3 launch quests' Khadgar) and the five mages who teleport the city with him, on
-- the scene's own points (PathNodes 17934, 18084-18088): a ring in the middle of the city, each facing in. Khadgar's
-- matches the quests' turn-in map point (-11112, -2025).
DELETE FROM `creature` WHERE `guid` BETWEEN 15190010 AND 15190015;
INSERT INTO `creature` (`guid`, `id`, `map`, `zoneId`, `areaId`, `spawnDifficulties`, `phaseUseFlags`, `PhaseId`, `PhaseGroup`, `terrainSwapMap`, `modelid`, `equipment_id`, `position_x`, `position_y`, `position_z`, `orientation`, `spawntimesecs`, `wander_distance`, `currentwaypoint`, `curHealthPct`, `MovementType`, `npcflag`, `unit_flags`, `unit_flags2`, `unit_flags3`, `ScriptName`, `StringId`, `VerifiedBuild`) VALUES
(15190010, 113986, 0, 41, 41, '0', 0, 0, 0, -1, 0, 0, -11112.18, -2025.11, 747.46, 0.9739, 120, 0, 0, 100, 0, NULL, NULL, NULL, NULL, '', NULL, 0),
(15190011, 101452, 0, 41, 41, '0', 0, 0, 0, -1, 0, 0, -11110.84, -2015.28, 747.46, 5.1156, 120, 0, 0, 100, 0, NULL, NULL, NULL, NULL, '', NULL, 0),
(15190012, 101453, 0, 41, 41, '0', 0, 0, 0, -1, 0, 0, -11114.15, -2019.24, 747.46, 6.0109, 120, 0, 0, 100, 0, NULL, NULL, NULL, NULL, '', NULL, 0),
(15190013, 101450, 0, 41, 41, '0', 0, 0, 0, -1, 0, 0, -11105.06, -2016.24, 747.46, 4.0143, 120, 0, 0, 100, 0, NULL, NULL, NULL, NULL, '', NULL, 0),
(15190014, 101451, 0, 41, 41, '0', 0, 0, 0, -1, 0, 0, -11106.36, -2025.74, 747.46, 1.9705, 120, 0, 0, 100, 0, NULL, NULL, NULL, NULL, '', NULL, 0),
(15190015, 108247, 0, 41, 41, '0', 0, 0, 0, -1, 0, 0, -11103.11, -2021.72, 747.46, 2.9479, 120, 0, 0, 100, 0, NULL, NULL, NULL, NULL, '', NULL, 0);

DELETE FROM `conditions` WHERE `SourceTypeOrReferenceId` = 32 AND `SourceGroup` = 5 AND `SourceEntry` = 246854;
DELETE FROM `conditions` WHERE `SourceTypeOrReferenceId` = 32 AND `SourceGroup` = 3 AND `SourceEntry` IN (113986, 101450, 101451, 101452, 101453, 108247);
INSERT INTO `conditions` (`SourceTypeOrReferenceId`, `SourceGroup`, `SourceEntry`, `SourceId`, `ElseGroup`, `ConditionTypeOrReference`, `ConditionTarget`, `ConditionValue1`, `ConditionValue2`, `ConditionValue3`, `NegativeCondition`, `ErrorType`, `ErrorTextId`, `ScriptName`, `Comment`) VALUES
(32, 5, 246854, 0, 0, 47, 0, 44663, 8, 0, 0, 0, 0, '', 'Dalaran (over Deadwind Pass) - seen while In the Blink of an Eye is incomplete'),
(32, 3, 113986, 0, 0, 47, 0, 44663, 8, 0, 0, 0, 0, '', 'Archmage Khadgar (over Deadwind Pass) - seen while In the Blink of an Eye is incomplete'),
(32, 3, 101452, 0, 0, 47, 0, 44663, 8, 0, 0, 0, 0, '', 'Archmage Modera (over Deadwind Pass) - seen while In the Blink of an Eye is incomplete'),
(32, 3, 101453, 0, 0, 47, 0, 44663, 8, 0, 0, 0, 0, '', 'Archmage Vargoth (over Deadwind Pass) - seen while In the Blink of an Eye is incomplete'),
(32, 3, 101450, 0, 0, 47, 0, 44663, 8, 0, 0, 0, 0, '', 'Archmage Karlain (over Deadwind Pass) - seen while In the Blink of an Eye is incomplete'),
(32, 3, 101451, 0, 0, 47, 0, 44663, 8, 0, 0, 0, 0, '', 'Archmage Ansirem Runeweaver (over Deadwind Pass) - seen while In the Blink of an Eye is incomplete'),
(32, 3, 108247, 0, 0, 47, 0, 44663, 8, 0, 0, 0, 0, '', 'Archmage Kalec (over Deadwind Pass) - seen while In the Blink of an Eye is incomplete');

-- His sniffed menu 20457: text 30756 and option 1 ("I am ready, begin the teleportation of Dalaran to the Broken
-- Isles.") for this quest; text 30616 and option 0 (summoning Alodi) belong to Author! Author! (44500)
DELETE FROM `creature_template_gossip` WHERE `CreatureID` = 113986;
INSERT INTO `creature_template_gossip` (`CreatureID`, `MenuID`, `VerifiedBuild`) VALUES (113986, 20457, 0);

DELETE FROM `conditions` WHERE `SourceTypeOrReferenceId` IN (14, 15) AND `SourceGroup` = 20457;
INSERT INTO `conditions` (`SourceTypeOrReferenceId`, `SourceGroup`, `SourceEntry`, `SourceId`, `ElseGroup`, `ConditionTypeOrReference`, `ConditionTarget`, `ConditionValue1`, `ConditionValue2`, `ConditionValue3`, `NegativeCondition`, `ErrorType`, `ErrorTextId`, `ScriptName`, `Comment`) VALUES
(14, 20457, 30616, 0, 0, 47, 0, 44500, 8, 0, 0, 0, 0, '', 'Archmage Khadgar - text for Author! Author! while it is incomplete'),
(14, 20457, 30756, 0, 0, 47, 0, 44663, 8, 0, 0, 0, 0, '', 'Archmage Khadgar - text for In the Blink of an Eye while it is incomplete'),
(15, 20457, 0, 0, 0, 47, 0, 44500, 8, 0, 0, 0, 0, '', 'Archmage Khadgar - "Begin the summoning." while Author! Author! is incomplete'),
(15, 20457, 1, 0, 0, 47, 0, 44663, 8, 0, 0, 0, 0, '', 'Archmage Khadgar - "I am ready, begin the teleportation..." while In the Blink of an Eye is incomplete');

-- The option plays the scene of Play Teleport Dalaran Scene (227861, scene 1449 = package 1728) directly: the spell needs
-- client area 7881, which the server reads as Karazhan (2562) here, so the cast fails (see 2026_10_30_07)
UPDATE `creature_template` SET `AIName` = 'SmartAI', `ScriptName` = '' WHERE `entry` = 113986;
DELETE FROM `smart_scripts` WHERE `source_type` = 0 AND `entryorguid` = 113986;
INSERT INTO `smart_scripts` (`entryorguid`, `source_type`, `id`, `link`, `Difficulties`, `event_type`, `event_phase_mask`, `event_chance`, `event_flags`, `event_param1`, `event_param2`, `event_param3`, `event_param4`, `event_param5`, `event_param_string`, `action_type`, `action_param1`, `action_param2`, `action_param3`, `action_param4`, `action_param5`, `action_param6`, `action_param7`, `action_param_string`, `target_type`, `target_param1`, `target_param2`, `target_param3`, `target_param4`, `target_param_string`, `target_x`, `target_y`, `target_z`, `target_o`, `comment`) VALUES
(113986, 0, 0, 0, '', 62, 0, 100, 0, 20457, 1, 0, 0, 0, '', 72, 0, 0, 0, 0, 0, 0, 0, NULL, 7, 0, 0, 0, 0, NULL, 0, 0, 0, 0, 'Archmage Khadgar - On gossip option 1 selected - Close gossip'),
(113986, 0, 1, 0, '', 62, 0, 100, 0, 20457, 1, 0, 0, 0, '', 129, 1449, 0, 0, 0, 0, 0, 0, NULL, 7, 0, 0, 0, 0, NULL, 0, 0, 0, 0, 'Archmage Khadgar - On gossip option 1 selected - Play Teleport Dalaran Scene');

-- The scene's end, complete or cancelled, casts Teleport Dalaran Scene Viewed (227857: credit 114506 + teleport to
-- Krasus' Landing in the Broken Isles)
UPDATE `scene_template` SET `ScriptName` = 'SmartScene' WHERE `SceneId` = 1449;
DELETE FROM `smart_scripts` WHERE `source_type` = 10 AND `entryorguid` = 1449;
INSERT INTO `smart_scripts` (`entryorguid`, `source_type`, `id`, `link`, `Difficulties`, `event_type`, `event_phase_mask`, `event_chance`, `event_flags`, `event_param1`, `event_param2`, `event_param3`, `event_param4`, `event_param5`, `event_param_string`, `action_type`, `action_param1`, `action_param2`, `action_param3`, `action_param4`, `action_param5`, `action_param6`, `action_param7`, `action_param_string`, `target_type`, `target_param1`, `target_param2`, `target_param3`, `target_param4`, `target_param_string`, `target_x`, `target_y`, `target_z`, `target_o`, `comment`) VALUES
(1449, 10, 0, 0, '', 81, 0, 100, 0, 0, 0, 0, 0, 0, '', 85, 227857, 2, 0, 0, 0, 0, 0, NULL, 7, 0, 0, 0, 0, NULL, 0, 0, 0, 0, 'Teleport Dalaran Scene - On complete - Invoker casts Teleport Dalaran Scene Viewed'),
(1449, 10, 1, 0, '', 80, 0, 100, 0, 0, 0, 0, 0, 0, '', 85, 227857, 2, 0, 0, 0, 0, 0, NULL, 7, 0, 0, 0, 0, NULL, 0, 0, 0, 0, 'Teleport Dalaran Scene - On cancel - Invoker casts Teleport Dalaran Scene Viewed');
