-- The Heart of the Dreadscar (998): fel fires still burn either side of the way from the dead exit gateway up to the archive
-- (Fire Wall Bunnies, summoned by the instance when 998 starts; the escape's own fires stay group 1)
DELETE FROM `creature_summon_groups` WHERE `summonerId`=1522 AND `summonerType`=2 AND `groupId`=2;
INSERT INTO `creature_summon_groups` (`summonerId`, `summonerType`, `groupId`, `entry`, `position_x`, `position_y`, `position_z`, `orientation`, `summonType`, `summonTime`, `Comment`) VALUES
(1522, 2, 2, 101052, 3034.16, 877.37, 247.31, 5.784, 8, 0, 'The Heart of the Dreadscar - fel fire beside the way up'),
(1522, 2, 2, 101052, 3035.76, 885.76, 247.31, 5.491, 8, 0, 'The Heart of the Dreadscar - fel fire beside the way up'),
(1522, 2, 2, 101052, 3046.20, 889.34, 247.31, 5.596, 8, 0, 'The Heart of the Dreadscar - fel fire beside the way up'),
(1522, 2, 2, 101052, 3052.29, 900.25, 247.31, 5.468, 8, 0, 'The Heart of the Dreadscar - fel fire beside the way up'),
(1522, 2, 2, 101052, 3063.82, 901.89, 247.31, 5.380, 8, 0, 'The Heart of the Dreadscar - fel fire beside the way up'),
(1522, 2, 2, 101052, 3068.65, 910.08, 247.34, 5.432, 8, 0, 'The Heart of the Dreadscar - fel fire beside the way up'),
(1522, 2, 2, 101052, 3111.07, 910.22, 249.46, 4.455, 8, 0, 'The Heart of the Dreadscar - fel fire beside the way up'),
(1522, 2, 2, 101052, 3123.93, 906.91, 247.32, 4.231, 8, 0, 'The Heart of the Dreadscar - fel fire beside the way up'),
(1522, 2, 2, 101052, 3127.72, 896.81, 247.29, 4.059, 8, 0, 'The Heart of the Dreadscar - fel fire beside the way up'),
(1522, 2, 2, 101052, 3137.48, 897.25, 247.25, 4.105, 8, 0, 'The Heart of the Dreadscar - fel fire beside the way up'),
(1522, 2, 2, 101052, 3141.49, 889.55, 247.26, 3.520, 8, 0, 'The Heart of the Dreadscar - fel fire beside the way up');
