-- Warrior: Danica the Reclaimer (100622) flies by the Forge of Odyn, as the Danica of Skyhold's opening (93823) does
--
-- Her static flags (floating among them) and her addon are those of 93823, the same Val'kyr with the same model. Her height
-- above the floor is LegionCore's hover height for her (2.8; github.com/dufernst/LegionCore-7.3.5, GPL 2.0, world database
-- of 2020-04-25).
--
-- lint: z 12206062 floats 2.8 yd above the floor (106.6), LegionCore's hover height

UPDATE `creature_template_difficulty` SET `StaticFlags1`=537133056 WHERE `DifficultyID`=0 AND `Entry`=100622;

DELETE FROM `creature_template_addon` WHERE `entry`=100622;
INSERT INTO `creature_template_addon` (`entry`, `PathId`, `mount`, `MountCreatureID`, `StandState`, `AnimTier`, `VisFlags`, `SheathState`, `PvPFlags`, `emote`, `aiAnimKit`, `movementAnimKit`, `meleeAnimKit`, `visibilityDistanceType`, `auras`) VALUES
(100622, 0, 0, 0, 0, 3, 0, 1, 0, 0, 0, 0, 0, 0, '');

UPDATE `creature` SET `position_z`=109.40 WHERE `guid`=12206062;
