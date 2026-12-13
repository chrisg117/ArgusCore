-- Ritual Ruination: everyone stands on the Broken Shore as it was before 7.2 (terrain swap 1671, `_16`). The seventeen demons that
-- stood in the 7.2 pool of fel return, the warlocks, the mage, the Shivarra, the harvester and the brazier moved out of the 7.2
-- pit go back to their places, and every height is measured on that ground.
DELETE FROM `creature` WHERE `guid` IN (12205041, 12205049, 12205051, 12205052, 12205053, 12205059, 12205060, 12205061, 12205062, 12205074, 12205075, 12205076, 12205077, 12205079, 12205080, 12205081, 12205082);
INSERT INTO `creature` (`guid`, `id`, `map`, `zoneId`, `areaId`, `spawnDifficulties`, `PhaseId`, `PhaseGroup`, `modelid`, `equipment_id`, `position_x`, `position_y`, `position_z`, `orientation`, `spawntimesecs`, `wander_distance`, `currentwaypoint`, `MovementType`, `VerifiedBuild`) VALUES
(12205041, 110545, 1220, 0, 0, '0', 0, 0, 0, 0, -674.00, 2671.00, 77.45, 4.267, 120, 0, 0, 0, 0),
(12205049, 110546, 1220, 0, 0, '0', 0, 0, 0, 0, -638.00, 2661.00, 77.44, 3.933, 120, 0, 0, 0, 0),
(12205051, 110544, 1220, 0, 0, '0', 0, 0, 0, 1, -668.00, 2689.00, 77.42, 4.027, 120, 0, 0, 0, 0),
(12205052, 110544, 1220, 0, 0, '0', 0, 0, 0, 1, -678.00, 2685.00, 77.45, 4.267, 120, 0, 0, 0, 0),
(12205053, 110544, 1220, 0, 0, '0', 0, 0, 0, 1, -680.00, 2679.00, 77.45, 3.847, 120, 0, 0, 0, 0),
(12205059, 110544, 1220, 0, 0, '0', 0, 0, 0, 1, -655.00, 2648.00, 77.44, 3.693, 120, 0, 0, 0, 0),
(12205060, 110544, 1220, 0, 0, '0', 0, 0, 0, 1, -658.00, 2657.00, 77.44, 3.986, 120, 0, 0, 0, 0),
(12205061, 110544, 1220, 0, 0, '0', 0, 0, 0, 1, -651.00, 2657.00, 77.44, 3.513, 120, 0, 0, 0, 0),
(12205062, 110544, 1220, 0, 0, '0', 0, 0, 0, 1, -643.00, 2653.00, 77.44, 3.753, 120, 0, 0, 0, 0),
(12205074, 110542, 1220, 0, 0, '0', 0, 0, 0, 0, -652.00, 2654.00, 77.44, 4.800, 120, 0, 0, 0, 0),
(12205075, 110542, 1220, 0, 0, '0', 0, 0, 0, 0, -638.00, 2650.00, 77.44, 4.109, 120, 0, 0, 0, 0),
(12205076, 110542, 1220, 0, 0, '0', 0, 0, 0, 0, -635.00, 2654.00, 77.44, 4.326, 120, 0, 0, 0, 0),
(12205077, 110542, 1220, 0, 0, '0', 0, 0, 0, 0, -631.00, 2643.00, 77.44, 4.409, 120, 0, 0, 0, 0),
(12205079, 110542, 1220, 0, 0, '0', 0, 0, 0, 0, -651.00, 2643.00, 77.44, 4.634, 120, 0, 0, 0, 0),
(12205080, 110542, 1220, 0, 0, '0', 0, 0, 0, 0, -650.00, 2639.00, 77.44, 4.835, 120, 0, 0, 0, 0),
(12205081, 110542, 1220, 0, 0, '0', 0, 0, 0, 0, -627.00, 2658.00, 77.46, 4.115, 120, 0, 0, 0, 0),
(12205082, 110542, 1220, 0, 0, '0', 0, 0, 0, 0, -626.00, 2652.00, 77.44, 4.295, 120, 0, 0, 0, 0);

UPDATE `creature` SET `position_z`=82.38 WHERE `guid`=12205004;
UPDATE `creature` SET `position_z`=82.38 WHERE `guid`=12205005;
UPDATE `creature` SET `position_z`=82.45 WHERE `guid`=12205020;
UPDATE `creature` SET `position_z`=82.44 WHERE `guid`=12205021;
UPDATE `creature` SET `position_z`=82.39 WHERE `guid`=12205022;
UPDATE `creature` SET `position_z`=82.41 WHERE `guid`=12205023;
UPDATE `creature` SET `position_x`=-621.53, `position_y`=2619.97, `position_z`=82.38 WHERE `guid`=12205024;
UPDATE `creature` SET `position_x`=-612.13, `position_y`=2620.17, `position_z`=82.38 WHERE `guid`=12205025;
UPDATE `creature` SET `position_x`=-614.94, `position_y`=2620.14, `position_z`=82.38 WHERE `guid`=12205026;
UPDATE `creature` SET `position_x`=-617.89, `position_y`=2619.98, `position_z`=82.38 WHERE `guid`=12205027;
UPDATE `creature` SET `position_z`=77.44 WHERE `guid`=12205028;
UPDATE `creature` SET `position_x`=-655.62, `position_y`=2638.01, `position_z`=77.45 WHERE `guid`=12205029;
UPDATE `creature` SET `position_z`=77.13 WHERE `guid`=12205030;
UPDATE `creature` SET `position_z`=77.38 WHERE `guid`=12205031;
UPDATE `creature` SET `position_z`=77.65 WHERE `guid`=12205032;
UPDATE `creature` SET `position_z`=77.70 WHERE `guid`=12205033;
UPDATE `creature` SET `position_z`=82.65 WHERE `guid`=12205034;
UPDATE `creature` SET `position_z`=82.39 WHERE `guid`=12205035;
UPDATE `creature` SET `position_x`=-634.02, `position_y`=2620.41, `position_z`=82.38 WHERE `guid`=12205036;
UPDATE `creature` SET `position_z`=82.49 WHERE `guid`=12205037;
UPDATE `creature` SET `position_z`=77.54 WHERE `guid`=12205038;
UPDATE `creature` SET `position_z`=77.45 WHERE `guid`=12205039;
UPDATE `creature` SET `position_z`=77.45 WHERE `guid`=12205040;
UPDATE `creature` SET `position_z`=77.44 WHERE `guid`=12205042;
UPDATE `creature` SET `position_z`=77.44 WHERE `guid`=12205043;
UPDATE `creature` SET `position_z`=77.44 WHERE `guid`=12205044;
UPDATE `creature` SET `position_z`=77.45 WHERE `guid`=12205045;
UPDATE `creature` SET `position_z`=77.45 WHERE `guid`=12205046;
UPDATE `creature` SET `position_z`=77.44 WHERE `guid`=12205047;
UPDATE `creature` SET `position_z`=77.44 WHERE `guid`=12205048;
UPDATE `creature` SET `position_z`=77.48 WHERE `guid`=12205050;
UPDATE `creature` SET `position_z`=77.45 WHERE `guid`=12205054;
UPDATE `creature` SET `position_z`=77.45 WHERE `guid`=12205055;
UPDATE `creature` SET `position_z`=77.44 WHERE `guid`=12205056;
UPDATE `creature` SET `position_z`=77.44 WHERE `guid`=12205057;
UPDATE `creature` SET `position_z`=77.44 WHERE `guid`=12205058;
UPDATE `creature` SET `position_z`=77.17 WHERE `guid`=12205063;
UPDATE `creature` SET `position_z`=77.44 WHERE `guid`=12205064;
UPDATE `creature` SET `position_z`=77.44 WHERE `guid`=12205065;
UPDATE `creature` SET `position_z`=77.44 WHERE `guid`=12205066;
UPDATE `creature` SET `position_z`=77.44 WHERE `guid`=12205067;
UPDATE `creature` SET `position_z`=77.44 WHERE `guid`=12205068;
UPDATE `creature` SET `position_z`=77.44 WHERE `guid`=12205069;
UPDATE `creature` SET `position_z`=77.44 WHERE `guid`=12205070;
UPDATE `creature` SET `position_z`=77.44 WHERE `guid`=12205071;
UPDATE `creature` SET `position_z`=77.44 WHERE `guid`=12205072;
UPDATE `creature` SET `position_z`=77.44 WHERE `guid`=12205073;
UPDATE `creature` SET `position_z`=77.44 WHERE `guid`=12205078;
UPDATE `creature` SET `position_z`=77.44 WHERE `guid`=12205083;
UPDATE `creature` SET `position_z`=77.44 WHERE `guid`=12205084;
UPDATE `creature` SET `position_z`=77.44 WHERE `guid`=12205085;
UPDATE `creature` SET `position_z`=77.44 WHERE `guid`=12205086;
UPDATE `creature` SET `position_z`=77.44 WHERE `guid`=12205087;
UPDATE `creature` SET `position_z`=77.44 WHERE `guid`=12205088;
UPDATE `creature` SET `position_z`=76.96 WHERE `guid`=12205089;
UPDATE `creature` SET `position_z`=77.44 WHERE `guid`=12205090;
UPDATE `creature` SET `position_z`=77.44 WHERE `guid`=12205091;
UPDATE `creature` SET `position_z`=77.44 WHERE `guid`=12205092;

UPDATE `gameobject` SET `position_z`=82.39 WHERE `guid`=12205020;
UPDATE `gameobject` SET `position_z`=77.45 WHERE `guid`=12205021;
UPDATE `gameobject` SET `position_z`=77.65 WHERE `guid`=12205022;
UPDATE `gameobject` SET `position_z`=77.50 WHERE `guid`=12205023;
UPDATE `gameobject` SET `position_z`=77.45 WHERE `guid`=12205024;
UPDATE `gameobject` SET `position_z`=77.45 WHERE `guid`=12205025;
UPDATE `gameobject` SET `position_z`=77.45 WHERE `guid`=12205026;
UPDATE `gameobject` SET `position_z`=82.39 WHERE `guid`=12205027;
UPDATE `gameobject` SET `position_z`=82.42 WHERE `guid`=12205028;
UPDATE `gameobject` SET `position_z`=82.46 WHERE `guid`=12205029;
UPDATE `gameobject` SET `position_x`=-628.89, `position_y`=2620.87, `position_z`=82.39 WHERE `guid`=12205030;
UPDATE `gameobject` SET `position_z`=82.39 WHERE `guid`=12205031;
UPDATE `gameobject` SET `position_z`=82.74 WHERE `guid`=12205032;
UPDATE `gameobject` SET `position_z`=84.20 WHERE `guid`=12205033;
UPDATE `gameobject` SET `position_z`=77.45 WHERE `guid`=12205034;
UPDATE `gameobject` SET `position_x`=-609.9, `position_y`=2604.11, `position_z`=82.39 WHERE `guid`=12205035;
UPDATE `gameobject` SET `position_z`=77.45 WHERE `guid`=12205036;
UPDATE `gameobject` SET `position_z`=82.39 WHERE `guid`=12205037;
UPDATE `gameobject` SET `position_z`=77.45 WHERE `guid`=12205038;
UPDATE `gameobject` SET `position_z`=77.45 WHERE `guid`=12205039;
UPDATE `gameobject` SET `position_z`=76.52 WHERE `guid`=12205040;
UPDATE `gameobject` SET `position_z`=77.45 WHERE `guid`=12205041;
UPDATE `gameobject` SET `position_z`=77.45 WHERE `guid`=12205042;

-- They walk on that ground as well
UPDATE `creature` SET `terrainSwapMap`=1671 WHERE `guid` BETWEEN 12205020 AND 12205092 OR `guid` IN (12205004, 12205005);
