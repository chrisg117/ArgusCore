-- Warrior: Danica the Reclaimer (100622) gives The Eye of Odyn (39214), not Master Smith Helgar
--
-- Sources: LegionCore 7.3.5 (github.com/dufernst/LegionCore-7.3.5, GPL 2.0, world database of 2020-04-25): Danica as
-- the quest's giver, and her position and facing by the Forge of Odyn. The Danica of Skyhold's opening (93823) is gone
-- once Odyn and the Valarjar is done; this one stands in the hall's default phase.
--
-- Custom data, not from a sniff: spawn guid 12206062, her level, and her weapon (that of the opening's Danica, 93823).

DELETE FROM `creature_queststarter` WHERE `quest`=39214;
INSERT INTO `creature_queststarter` (`id`, `quest`, `VerifiedBuild`) VALUES
(100622, 39214, 0);

UPDATE `creature_template` SET `npcflag`=`npcflag`|2 WHERE `entry`=100622;
UPDATE `creature_template_difficulty` SET `MinLevel`=110, `MaxLevel`=110, `LevelScalingMin`=98, `LevelScalingMax`=110 WHERE `DifficultyID`=0 AND `Entry`=100622;

DELETE FROM `creature_equip_template` WHERE `CreatureID`=100622;
INSERT INTO `creature_equip_template` (`CreatureID`, `ID`, `ItemID1`, `AppearanceModID1`, `ItemVisual1`, `ItemID2`, `AppearanceModID2`, `ItemVisual2`, `ItemID3`, `AppearanceModID3`, `ItemVisual3`, `VerifiedBuild`)
SELECT 100622, `ID`, `ItemID1`, `AppearanceModID1`, `ItemVisual1`, `ItemID2`, `AppearanceModID2`, `ItemVisual2`, `ItemID3`, `AppearanceModID3`, `ItemVisual3`, 0 FROM `creature_equip_template` WHERE `CreatureID`=93823 AND `ID`=1;

DELETE FROM `creature` WHERE `guid`=12206062;
INSERT INTO `creature` (`guid`, `id`, `map`, `zoneId`, `areaId`, `spawnDifficulties`, `PhaseId`, `PhaseGroup`, `modelid`, `equipment_id`, `position_x`, `position_y`, `position_z`, `orientation`, `spawntimesecs`, `wander_distance`, `currentwaypoint`, `MovementType`, `npcflag`, `unit_flags`, `unit_flags2`, `unit_flags3`, `VerifiedBuild`) VALUES
(12206062, 100622, 1479, 7813, 7813, '0', 5997, 0, 0, 1, 1040.10, 7346.90, 106.60, 3.67292, 300, 0, 0, 0, NULL, NULL, NULL, NULL, 0); -- Danica the Reclaimer, by the Forge of Odyn
