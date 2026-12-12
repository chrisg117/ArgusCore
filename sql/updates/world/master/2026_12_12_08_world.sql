-- Ritual Ruination: the ritual's spawns stand on this build's ground. East of the rune the ground falls into a pit (z 75),
-- so the second group of warlocks, a mage, a Shivarra, a harvester and a brazier move to its edge; the others only change height.
UPDATE `creature` SET `position_x`=-627.00, `position_y`=2602.00, `position_z`=84.01 WHERE `guid`=12205024;
UPDATE `creature` SET `position_x`=-638.00, `position_y`=2609.00, `position_z`=82.79 WHERE `guid`=12205025;
UPDATE `creature` SET `position_x`=-634.00, `position_y`=2605.00, `position_z`=83.35 WHERE `guid`=12205026;
UPDATE `creature` SET `position_x`=-630.50, `position_y`=2603.00, `position_z`=84.10 WHERE `guid`=12205027;
UPDATE `creature` SET `position_x`=-645.00, `position_y`=2612.00, `position_z`=82.40 WHERE `guid`=12205036;
UPDATE `creature` SET `position_z`=82.83 WHERE `guid`=12205020;
UPDATE `creature` SET `position_z`=83.02 WHERE `guid`=12205022;
UPDATE `creature` SET `position_z`=83.05 WHERE `guid`=12205023;
UPDATE `creature` SET `position_x`=-662.00, `position_y`=2630.00, `position_z`=78.90 WHERE `guid`=12205029;
UPDATE `creature` SET `position_z`=78.02 WHERE `guid`=12205031;
UPDATE `creature` SET `position_z`=82.95 WHERE `guid`=12205035;
UPDATE `creature` SET `position_z`=83.49 WHERE `guid`=12205037;
UPDATE `gameobject` SET `position_x`=-640.00, `position_y`=2620.00, `position_z`=82.45 WHERE `guid`=12205030;
UPDATE `gameobject` SET `position_x`=-610.00, `position_y`=2592.00, `position_z`=82.57 WHERE `guid`=12205035;
UPDATE `gameobject` SET `position_z`=78.20 WHERE `guid`=12205022;
UPDATE `gameobject` SET `position_z`=75.14 WHERE `guid`=12205023;
UPDATE `gameobject` SET `position_z`=79.15 WHERE `guid`=12205025;
UPDATE `gameobject` SET `position_z`=77.83 WHERE `guid`=12205026;
UPDATE `gameobject` SET `position_z`=83.28 WHERE `guid` IN (12205028, 12205031);
UPDATE `gameobject` SET `position_z`=79.17 WHERE `guid`=12205029;
UPDATE `gameobject` SET `position_z`=77.98 WHERE `guid`=12205036;
UPDATE `gameobject` SET `position_z`=78.53 WHERE `guid`=12205040;
UPDATE `gameobject` SET `position_z`=79.11 WHERE `guid`=12205042;
