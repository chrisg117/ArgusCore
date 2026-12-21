-- The trackers in the tomb of Shield's Rest and the two worgs by Volund's throne are statues (Sleeping Statue), not ghosts
DELETE FROM `creature_template_addon` WHERE `entry` IN (104740, 106307);
INSERT INTO `creature_template_addon` (`entry`, `SheathState`, `auras`) VALUES (104740, 1, '191821');
