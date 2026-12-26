-- King Varian Wrynn and Gelbin Mekkatorque stand where the cutscene of "Find Varian" looks for them, Varian ready to
-- fight. From a retail sniff (12.1.7.71586).
UPDATE `creature` SET `position_x`=1120.4045, `position_y`=2484.1562, `position_z`=38.723408, `orientation`=5.7374086 WHERE `guid`=14600300 AND `id`=90713;
UPDATE `creature` SET `position_x`=1117.474, `position_y`=2471.0852, `position_z`=37.026306, `orientation`=5.891663 WHERE `guid`=14600301 AND `id`=90716;

DELETE FROM `creature_addon` WHERE `guid`=14600300;
INSERT INTO `creature_addon` (`guid`, `PathId`, `mount`, `MountCreatureID`, `StandState`, `AnimTier`, `VisFlags`, `SheathState`, `PvPFlags`, `emote`, `aiAnimKit`, `movementAnimKit`, `meleeAnimKit`, `visibilityDistanceType`, `auras`) VALUES
(14600300, 0, 0, 0, 0, 0, 0, 1, 0, 333, 0, 0, 0, 4, '');
