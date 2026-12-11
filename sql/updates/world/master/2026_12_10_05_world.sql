-- Ricket by the Portal to Dalaran Crater in Aegwynn's Gallery (Finding the Scepter): warns of the drop, sells a glider
-- Creature 111114, menu 20131 (npc_text 29940, broadcast 119656) and its option are client/TDB data with no spawn or link.
UPDATE `creature_template_difficulty` SET `MinLevel`=110, `MaxLevel`=110, `LevelScalingMin`=98, `LevelScalingMax`=110 WHERE `Entry`=111114 AND `DifficultyID`=0;
UPDATE `creature_template` SET `ScriptName`='npc_ricket_dalaran_crater', `npcflag`=`npcflag`|1 WHERE `entry`=111114;

DELETE FROM `creature_template_gossip` WHERE `CreatureID`=111114;
INSERT INTO `creature_template_gossip` (`CreatureID`, `MenuID`, `VerifiedBuild`) VALUES
(111114, 20131, 0);

DELETE FROM `creature` WHERE `guid`=12203024;
INSERT INTO `creature` (`guid`, `id`, `map`, `zoneId`, `areaId`, `spawnDifficulties`, `PhaseId`, `PhaseGroup`, `modelid`, `equipment_id`, `position_x`, `position_y`, `position_z`, `orientation`, `spawntimesecs`, `wander_distance`, `currentwaypoint`, `MovementType`, `npcflag`, `unit_flags`, `unit_flags2`, `unit_flags3`, `VerifiedBuild`) VALUES
(12203024, 111114, 1220, 0, 0, '0', 0, 0, 0, 0, -886.83, 4507.84, 580.06, 5.33, 300, 0, 0, 0, NULL, NULL, NULL, NULL, 0); -- Ricket beside the portal (GO 12203015), at the spot Chris picked in game (.gps 2026-12-10)
