-- Rogue, Call of The Uncrowned (40832): the Ravenholdt Courier's facing and the secret door of the Chamber of Shadows
--
-- Source of the gameobject data: LegionCore 7.3.5's world database of 2020-04-25 (github.com/dufernst/LegionCore-7.3.5, GPL 2.0)

-- The Courier stops before the rogue and kept the rogue's own facing, his back turned: he looks at the rogue when he stops
DELETE FROM `smart_scripts` WHERE `entryorguid`=102018 AND `source_type`=0 AND `id`=2;
INSERT INTO `smart_scripts` (`entryorguid`, `source_type`, `id`, `link`, `event_type`, `event_phase_mask`, `event_chance`, `event_flags`, `event_param1`, `event_param2`, `action_type`, `target_type`, `comment`) VALUES
(102018, 0, 2, 0, 34, 0, 100, 0, 14, 4294967295, 66, 23, 'On follow movement finished - Self: Look at owner/summoner');

-- The bookcase of two wings that hides the stairs down, and two chairs and a bottle below. TDB has their spawns but not their
-- templates, so the way stood open; and the torches' spell (201324), whose only target is the bookcase, had lost its condition:
-- it used everything within 15 yards, the chairs and the torches themselves, over and over until the server went down
DELETE FROM `gameobject_template` WHERE `entry` IN (246196, 246386, 259423, 259424);
INSERT INTO `gameobject_template` (`entry`, `type`, `displayId`, `name`, `size`, `Data0`, `Data1`, `Data2`, `Data7`, `Data8`, `VerifiedBuild`) VALUES
(246196, 5, 10298, 'Bottle', 1, 0, 0, 0, 0, 0, 0),
(246386, 0, 6626, 'Bookcase', 0.9, 0, 0, 10000, 5703, 1, 20994),
(259423, 7, 32290, 'Chair', 1, 1, 1, 0, 0, 0, 0),
(259424, 7, 32290, 'Chair', 1, 1, 1, 0, 0, 0, 0);
