-- Honoring Success: Vanessa VanCleef and Garona Halforcen in the Hall of Shadows. Source: a retail sniff (12.1.7.71586)

-- Honoring Success: Vanessa's last word
DELETE FROM `creature_text` WHERE `CreatureID`=102534 AND `GroupID`=9;
INSERT INTO `creature_text` (`CreatureID`, `GroupID`, `ID`, `Text`, `Type`, `Language`, `Probability`, `Emote`, `Duration`, `Sound`, `SoundPlayType`, `BroadcastTextId`, `TextRange`, `comment`) VALUES
(102534, 9, 0, 'Perhaps the others were right.', 12, 0, 100, 0, 0, 0, 0, 104799, 5, 'Vanessa VanCleef to Player');

-- She stays by the stairs after that. By the Scouting Map (LegionCore has her there) the sniff does not show her
DELETE FROM `creature` WHERE `guid`=12209023;
DELETE FROM `conditions` WHERE `SourceTypeOrReferenceId`=32 AND `SourceGroup`=3 AND `SourceEntry` IN (94141, 102550, 102636);
INSERT INTO `conditions` (`SourceTypeOrReferenceId`, `SourceGroup`, `SourceEntry`, `SourceId`, `ElseGroup`, `ConditionTypeOrReference`, `ConditionTarget`, `ConditionValue1`, `ConditionValue2`, `ConditionValue3`, `NegativeCondition`, `Comment`) VALUES
(32, 3, 102636, 0, 0, 47, 0, 40950, 64, 0, 0, 'Vanessa VanCleef in the Hall of Shadows: Honoring Success rewarded'),
(32, 3, 94141, 0, 0, 47, 0, 40997, 64, 0, 0, 'Garona Halforcen in the Hall of Shadows: Lethal Efficiency rewarded');
UPDATE `creature_template` SET `npcflag`=`npcflag`|1 WHERE `entry`=102636;
DELETE FROM `npc_text` WHERE `ID`=12209003;
INSERT INTO `npc_text` (`ID`, `Probability0`, `BroadcastTextID0`, `VerifiedBuild`) VALUES (12209003, 1, 121595, 0);
DELETE FROM `gossip_menu` WHERE `MenuID`=20272;
INSERT INTO `gossip_menu` (`MenuID`, `TextID`, `VerifiedBuild`) VALUES (20272, 12209003, 0);
DELETE FROM `creature_template_gossip` WHERE `CreatureID`=102636;
INSERT INTO `creature_template_gossip` (`CreatureID`, `MenuID`, `VerifiedBuild`) VALUES (102636, 20272, 0);
UPDATE `creature_template_difficulty` SET `MinLevel`=110, `MaxLevel`=110, `LevelScalingMin`=98, `LevelScalingMax`=110 WHERE `DifficultyID`=0 AND `Entry`=102636;
DELETE FROM `creature_equip_template` WHERE `CreatureID`=102636;
INSERT INTO `creature_equip_template` (`CreatureID`, `ID`, `ItemID1`, `ItemID2`, `ItemID3`, `VerifiedBuild`) VALUES
(102636, 1, 18816, 18816, 0, 0);
DELETE FROM `creature` WHERE `guid`=12209113;
INSERT INTO `creature` (`guid`, `id`, `map`, `zoneId`, `areaId`, `spawnDifficulties`, `PhaseId`, `PhaseGroup`, `modelid`, `equipment_id`, `position_x`, `position_y`, `position_z`, `orientation`, `spawntimesecs`, `wander_distance`, `currentwaypoint`, `MovementType`, `npcflag`, `unit_flags`, `unit_flags2`, `unit_flags3`, `VerifiedBuild`) VALUES
(12209113, 102636, 1220, 0, 0, '0', 0, 0, 0, 1, -937.08, 4545.6, 698.24, 3.01, 300, 0, 0, 0, NULL, NULL, NULL, NULL, 0); -- Vanessa VanCleef
DELETE FROM `creature_addon` WHERE `guid`=12209113;
INSERT INTO `creature_addon` (`guid`, `PathId`, `SheathState`) VALUES
(12209113, 0, 0);
