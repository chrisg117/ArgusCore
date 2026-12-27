-- The Battle for Broken Shore: Gelbin Mekkatorque (114250) is seen from as far away as the mech he rides in (90716)
DELETE FROM `creature_template_addon` WHERE `entry`=114250;
INSERT INTO `creature_template_addon` (`entry`, `PathId`, `mount`, `MountCreatureID`, `StandState`, `AnimTier`, `VisFlags`, `SheathState`, `PvPFlags`, `emote`, `aiAnimKit`, `movementAnimKit`, `meleeAnimKit`, `visibilityDistanceType`, `auras`) VALUES
(114250, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 4, NULL);
