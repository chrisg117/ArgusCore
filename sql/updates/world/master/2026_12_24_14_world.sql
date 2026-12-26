-- Broken Shore scenario (map 1460), Alliance side: how far off some of its creatures are seen, as in a retail
-- sniff (12.1.7.71586). The Command Ships are seen from anywhere there, and Krosus and the leaders from afar.
DELETE FROM `creature_template_addon` WHERE `entry` IN (90544, 90708, 90709, 90710, 90711, 90713, 90716, 94276, 101103);
INSERT INTO `creature_template_addon` (`entry`, `visibilityDistanceType`, `auras`) VALUES
(90544, 4, ''), -- Krosus
(90708, 4, ''), -- Vol'jin
(90709, 4, ''), -- Lady Sylvanas Windrunner
(90710, 4, ''), -- Baine Bloodhoof
(90711, 4, ''), -- Thrall
(90713, 4, ''), -- King Varian Wrynn
(90716, 4, ''), -- Gelbin Mekkatorque
(94276, 4, ''), -- Gul'dan
(101103, 5, ''); -- Command Ship

-- Lady Jaina Proudmoore and Genn Greymane, who have rows of their own
UPDATE `creature_addon` SET `visibilityDistanceType`=4 WHERE `guid` IN (14601100, 14601101);

-- The Black City's demons are back after a minute instead of two. In the sniff the Horde razed its half of the
-- city at the same time, and that half is not here, so the Alliance's has to yield all the points. How long the
-- demons take on retail is not known.
UPDATE `creature` SET `spawntimesecs`=60 WHERE `guid` BETWEEN 14605000 AND 14605999 AND `spawntimesecs`=120;
