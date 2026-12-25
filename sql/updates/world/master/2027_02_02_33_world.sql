-- Broken Shore scenario (map 1460), Alliance side: what a run of it in the game showed to be off. Unless another
-- source is named, what is here is from a retail sniff (12.1.7.71586).

-- The ship leaves Stormwind Harbor in a cutscene of the client's before the movie of the landing plays
UPDATE `scene_template` SET `ScriptName`='scene_broken_shore_leave_stormwind' WHERE `SceneId`=1335;

-- Gelbin Mekkatorque is in his mech. His second model is that of a gnome on foot.
DELETE FROM `creature_template_model` WHERE `CreatureID`=90716 AND `CreatureDisplayID`=31658;

-- The Unattended Cannon (100959) in the Black City can be manned. "Pilot Cannon" (199980) is what a player who
-- clicks on it gets, and "Fel Cannonball" (199993) and "Fel Furnace" (199402) are its two buttons. The vehicle id is a
-- guess: it is one whose only seat lets its passenger drive and cast.
UPDATE `creature_template` SET `npcflag`=`npcflag`|0x01000000, `VehicleId`=4585 WHERE `entry`=100959;
DELETE FROM `npc_spellclick_spells` WHERE `npc_entry`=100959;
INSERT INTO `npc_spellclick_spells` (`npc_entry`, `spell_id`, `cast_flags`, `user_type`) VALUES
(100959, 199980, 1, 0);
DELETE FROM `creature_template_spell` WHERE `CreatureID`=100959;
INSERT INTO `creature_template_spell` (`CreatureID`, `Index`, `Spell`, `VerifiedBuild`) VALUES
(100959, 0, 199993, 0),
(100959, 1, 199402, 0);

-- The Legion's cannons and portals in the Black City cannot be used by players, and the portals are open
DELETE FROM `gameobject_overrides` WHERE `spawnId` IN (14605000, 14605001, 14605002, 14605029, 14605030, 14605031, 14605032);
INSERT INTO `gameobject_overrides` (`spawnId`, `faction`, `flags`) VALUES
(14605000, 0, 48), -- Siege Cannon
(14605001, 0, 48), -- Siege Cannon
(14605002, 0, 48), -- Siege Cannon
(14605029, 0, 48), -- Legion Portal
(14605030, 0, 48), -- Legion Portal
(14605031, 0, 48), -- Legion Portal
(14605032, 0, 48); -- Legion Portal
UPDATE `gameobject` SET `state`=0 WHERE `guid` IN (14605029, 14605030, 14605031, 14605032);

-- Gul'dan and Tirion are seen from as far away as can be: a cutscene shows them from the edge of the Black City
UPDATE `creature_addon` SET `visibilityDistanceType`=5 WHERE `guid`=14600600;
UPDATE `creature_template_addon` SET `visibilityDistanceType`=5 WHERE `entry`=94276;

-- The Horde has bridges of ice of its own, which are there when Jaina's are. As with hers, one object is what is
-- seen and another what is walked on.
DELETE FROM `gameobject` WHERE `guid` IN (14600602, 14600603, 14600802, 14600803);
INSERT INTO `gameobject` (`guid`, `id`, `map`, `zoneId`, `areaId`, `spawnDifficulties`, `position_x`, `position_y`, `position_z`, `orientation`, `rotation0`, `rotation1`, `rotation2`, `rotation3`, `spawntimesecs`, `animprogress`, `state`, `VerifiedBuild`) VALUES
(14600602, 1460001, 1460, 7534, 8120, '12', 1324.9, 1735.48, 18.68, 3.3859, 0, 0, -0.992546, 0.12187, 7200, 255, 1, 0), -- Ice Bridge
(14600603, 254234, 1460, 7534, 8120, '12', 1324.9, 1735.48, 18.68, 3.3859, 0, 0, -0.992546, 0.12187, 7200, 255, 1, 0), -- WMO Bridge
(14600802, 1460001, 1460, 7534, 8120, '12', 1453.85, 1694.6, 34.25, 2.3736, 0, 0, 0.927183, 0.374608, 7200, 255, 1, 0), -- Ice Bridge
(14600803, 254234, 1460, 7534, 8120, '12', 1453.85, 1694.6, 34.25, 2.3736, 0, 0, 0.927183, 0.374608, 7200, 255, 1, 0); -- WMO Bridge
DELETE FROM `spawn_group` WHERE `spawnType`=1 AND `spawnId` IN (14600602, 14600603, 14600802, 14600803);
INSERT INTO `spawn_group` (`groupId`, `spawnType`, `spawnId`) VALUES
(14609, 1, 14600602),
(14609, 1, 14600603),
(14610, 1, 14600802),
(14610, 1, 14600803);

-- The Horde's way from its ledge over the second of them and up to the ridge, point by point: nothing tells the
-- core that the bridge is there to walk on
UPDATE `waypoint_path` SET `Flags`=2, `Velocity`=10 WHERE `PathId`=14601400;
DELETE FROM `waypoint_path_node` WHERE `PathId`=14601400;
INSERT INTO `waypoint_path_node` (`PathId`, `NodeId`, `PositionX`, `PositionY`, `PositionZ`, `Orientation`, `Delay`) VALUES
(14601400, 0, 1421.2, 1727.5, 34.6, NULL, 0),
(14601400, 1, 1434.7, 1718.0, 34.6, NULL, 0),
(14601400, 2, 1436.5, 1716.5, 34.9, NULL, 0),
(14601400, 3, 1438.5, 1714.7, 35.4, NULL, 0),
(14601400, 4, 1441.2, 1711.2, 35.9, NULL, 0),
(14601400, 5, 1444.0, 1708.0, 37.4, NULL, 0),
(14601400, 6, 1446.2, 1705.2, 39.1, NULL, 0),
(14601400, 7, 1448.0, 1703.0, 40.6, NULL, 0),
(14601400, 8, 1449.5, 1701.2, 42.1, NULL, 0),
(14601400, 9, 1452.4, 1697.5, 44.0, NULL, 0),
(14601400, 10, 1454.7, 1695.3, 45.3, NULL, 0),
(14601400, 11, 1457.5, 1692.0, 46.3, NULL, 0),
(14601400, 12, 1460.0, 1689.3, 47.3, NULL, 0),
(14601400, 13, 1465.7, 1684.5, 49.3, NULL, 0),
(14601400, 14, 1469.2, 1682.0, 50.1, NULL, 0),
(14601400, 15, 1471.2, 1681.3, 50.6, NULL, 0),
(14601400, 16, 1474.0, 1680.3, 51.6, NULL, 0),
(14601400, 17, 1476.6, 1677.6, 52.2, NULL, 0),
(14601400, 18, 1479.1, 1674.6, 53.2, NULL, 0),
(14601400, 19, 1480.9, 1672.2, 53.8, NULL, 0),
(14601400, 20, 1485.5, 1666.7, 56.2, NULL, 0),
(14601400, 21, 1484.8, 1664.7, 56.4, NULL, 0),
(14601400, 22, 1484.0, 1662.0, 57.2, NULL, 0),
(14601400, 23, 1483.5, 1660.0, 57.9, NULL, 0),
(14601400, 24, 1482.8, 1656.2, 59.2, NULL, 0),
(14601400, 25, 1481.8, 1652.2, 60.4, NULL, 0),
(14601400, 26, 1481.5, 1650.2, 60.7, NULL, 0),
(14601400, 27, 1480.8, 1647.5, 61.7, NULL, 0),
(14601400, 28, 1480.0, 1644.5, 62.2, NULL, 0),
(14601400, 29, 1480.0, 1638.6, 63.8, NULL, 0),
(14601400, 30, 1479.9, 1635.5, 65.3, NULL, 0),
(14601400, 31, 1479.4, 1631.7, 66.0, NULL, 0),
(14601400, 32, 1478.6, 1626.7, 67.5, NULL, 0),
(14601400, 33, 1478.4, 1624.5, 68.0, NULL, 0),
(14601400, 34, 1478.1, 1622.0, 68.8, NULL, 0),
(14601400, 35, 1477.6, 1618.5, 69.8, NULL, 0),
(14601400, 36, 1477.1, 1615.7, 70.5, NULL, 0),
(14601400, 37, 1476.2, 1610.2, 72.0, NULL, 0),
(14601400, 38, 1476.3, 1605.7, 73.6, NULL, 0),
(14601400, 39, 1476.3, 1603.5, 74.1, NULL, 0),
(14601400, 40, 1476.3, 1600.2, 74.8, NULL, 0),
(14601400, 41, 1476.3, 1597.5, 75.8, NULL, 0),
(14601400, 42, 1476.0, 1593.2, 76.8, NULL, 0),
(14601400, 43, 1476.0, 1590.7, 77.6, NULL, 0),
(14601400, 44, 1475.7, 1582.0, 79.6, NULL, 0),
(14601400, 45, 1476.5, 1573.5, 82.4, NULL, 0),
(14601400, 46, 1476.7, 1568.7, 83.9, NULL, 0),
(14601400, 47, 1477.0, 1564.0, 85.1, NULL, 0),
(14601400, 48, 1477.0, 1561.7, 86.1, NULL, 0),
(14601400, 49, 1477.0, 1559.5, 86.6, NULL, 0),
(14601400, 50, 1477.5, 1553.0, 88.6, NULL, 0),
(14601400, 51, 1477.3, 1550.0, 89.4, NULL, 0),
(14601400, 52, 1477.7, 1546.5, 90.9, NULL, 0),
(14601400, 53, 1478.2, 1543.7, 91.9, NULL, 0),
(14601400, 54, 1478.5, 1540.2, 93.2, NULL, 0),
(14601400, 55, 1479.2, 1536.2, 94.4, NULL, 0),
(14601400, 56, 1479.5, 1533.2, 95.4, NULL, 0),
(14601400, 57, 1472.8, 1525.2, 97.4, NULL, 0),
(14601400, 58, 1469.1, 1519.0, 98.9, NULL, 0),
(14601400, 59, 1467.6, 1517.5, 99.2, NULL, 0),
(14601400, 60, 1465.6, 1515.5, 99.9, NULL, 0),
(14601400, 61, 1464.0, 1514.1, 100.1, NULL, 0),
(14601400, 62, 1464.3, 1511.4, 101.3, NULL, 0),
(14601400, 63, 1464.3, 1508.4, 102.0, NULL, 0),
(14601400, 64, 1464.3, 1506.4, 102.8, NULL, 0),
(14601400, 65, 1464.3, 1503.4, 103.5, NULL, 0),
(14601400, 66, 1464.3, 1501.4, 103.8, NULL, 0),
(14601400, 67, 1464.5, 1498.4, 104.8, NULL, 0),
(14601400, 68, 1464.5, 1495.4, 106.0, NULL, 0),
(14601400, 69, 1464.5, 1493.4, 106.8, NULL, 0),
(14601400, 70, 1464.5, 1490.4, 108.3, NULL, 0),
(14601400, 71, 1464.3, 1487.7, 109.0, NULL, 0),
(14601400, 72, 1468.2, 1486.7, 109.9, NULL, 0),
(14601400, 73, 1471.2, 1485.4, 110.4, NULL, 0),
(14601400, 74, 1473.9, 1484.4, 110.9, NULL, 0),
(14601400, 75, 1475.9, 1483.9, 111.2, NULL, 0),
(14601400, 76, 1478.7, 1482.9, 111.7, NULL, 0),
(14601400, 77, 1482.4, 1481.4, 112.4, NULL, 0),
(14601400, 78, 1485.9, 1480.2, 113.4, NULL, 0),
(14601400, 79, 1489.7, 1478.7, 114.4, NULL, 0),
(14601400, 80, 1491.8, 1477.7, 114.6, NULL, 0),
(14601400, 81, 1494.6, 1477.4, 115.3, NULL, 0),
(14601400, 82, 1496.6, 1476.9, 115.8, NULL, 0),
(14601400, 83, 1498.6, 1476.6, 116.5, NULL, 0),
(14601400, 84, 1501.6, 1475.9, 117.0, NULL, 0),
(14601400, 85, 1503.6, 1475.6, 117.5, NULL, 0),
(14601400, 86, 1506.6, 1474.9, 118.0, NULL, 0),
(14601400, 87, 1509.1, 1475.5, 118.8, NULL, 0),
(14601400, 88, 1510.6, 1478.0, 119.5, NULL, 0),
(14601400, 89, 1511.6, 1479.7, 120.5, NULL, 0),
(14601400, 90, 1512.8, 1482.5, 121.3, NULL, 0),
(14601400, 91, 1513.8, 1484.2, 122.3, NULL, 0),
(14601400, 92, 1514.8, 1486.0, 123.0, NULL, 0),
(14601400, 93, 1515.8, 1487.7, 123.5, NULL, 0),
(14601400, 94, 1516.8, 1489.5, 124.3, NULL, 0),
(14601400, 95, 1517.8, 1491.2, 125.0, NULL, 0),
(14601400, 96, 1519.3, 1493.5, 125.5, NULL, 0),
(14601400, 97, 1520.3, 1495.3, 126.0, NULL, 0),
(14601400, 98, 1520.6, 1497.3, 126.5, NULL, 0),
(14601400, 99, 1520.9, 1499.3, 127.0, NULL, 0),
(14601400, 100, 1520.9, 1501.3, 127.5, NULL, 0),
(14601400, 101, 1521.1, 1503.3, 128.0, NULL, 0),
(14601400, 102, 1521.6, 1506.1, 128.3, NULL, 0),
(14601400, 103, 1521.6, 1508.1, 128.5, NULL, 0),
(14601400, 104, 1521.9, 1510.1, 129.0, NULL, 0),
(14601400, 105, 1522.2, 1513.6, 129.5, NULL, 0),
(14601400, 106, 1522.7, 1516.6, 129.8, NULL, 0),
(14601400, 107, 1523.0, 1518.6, 130.0, NULL, 0),
(14601400, 108, 1523.2, 1520.6, 130.0, NULL, 0),
(14601400, 109, 1523.5, 1523.6, 130.3, NULL, 0),
(14601400, 110, 1523.7, 1526.6, 130.5, NULL, 0),
(14601400, 111, 1524.8, 1529.7, 130.9, NULL, 0),
(14601400, 112, 1525.8, 1532.5, 131.4, NULL, 0),
(14601400, 113, 1527.1, 1535.2, 132.2, NULL, 0),
(14601400, 114, 1528.3, 1538.0, 133.4, NULL, 0),
(14601400, 115, 1529.6, 1540.7, 134.7, NULL, 0),
(14601400, 116, 1530.8, 1543.5, 135.7, NULL, 0),
(14601400, 117, 1532.1, 1546.2, 136.7, NULL, 0),
(14601400, 118, 1533.6, 1549.8, 137.9, NULL, 0),
(14601400, 119, 1536.6, 1550.5, 138.9, NULL, 0),
(14601400, 120, 1540.4, 1551.7, 139.9, NULL, 0),
(14601400, 121, 1545.1, 1553.0, 141.7, NULL, 0),
(14601400, 122, 1548.1, 1553.7, 142.9, NULL, 0),
(14601400, 123, 1550.9, 1554.5, 143.7, NULL, 0),
(14601400, 124, 1552.9, 1555.0, 143.9, NULL, 0),
(14601400, 125, 1556.1, 1555.3, 144.8, NULL, 0),
(14601400, 126, 1559.1, 1555.5, 145.3, NULL, 0),
(14601400, 127, 1560.1, 1555.4, 145.1, NULL, 0);
