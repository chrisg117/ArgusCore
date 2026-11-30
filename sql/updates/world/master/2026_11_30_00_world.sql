-- Azsuna, Their Dying Breaths (42271): the five Cracked Ley Crystals (240267) go to the floor of the cave behind
-- Agapanthus. The retail POI of the objective (284014, TDB 1210) has five points, all at cave height: 681,6538,64
-- 696,6547,64  721,6563,64  698,6586,67  669,6571,65; the Warcraft Wiki has them in "the cave directly behind Agapanthus".
-- 2026_10_31_04 put four of them on the topmost navmesh level, the hillside 25 to 40 yd above, and 2026_11_27_00 moved
-- the one that was right (12202102) up there too. Each is now on the cave mesh with a route from the whelplings, 0 to
-- 2.6 yd from its retail point.
UPDATE `gameobject` SET `position_x` = 721.00, `position_y` = 6563.00, `position_z` = 64.69 WHERE `guid` = 12202101 AND `id` = 240267;
UPDATE `gameobject` SET `position_x` = 670.73, `position_y` = 6573.00, `position_z` = 65.31 WHERE `guid` = 12202102 AND `id` = 240267;
UPDATE `gameobject` SET `position_x` = 698.00, `position_y` = 6584.00, `position_z` = 66.69 WHERE `guid` = 12202103 AND `id` = 240267;
UPDATE `gameobject` SET `position_x` = 695.29, `position_y` = 6547.71, `position_z` = 64.78 WHERE `guid` = 12202104 AND `id` = 240267;
UPDATE `gameobject` SET `position_x` = 681.71, `position_y` = 6538.71, `position_z` = 65.22 WHERE `guid` = 12202105 AND `id` = 240267;
