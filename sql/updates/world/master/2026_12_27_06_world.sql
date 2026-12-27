-- The Battle for Broken Shore: the Anchoring Crystals ride an unseen Anchor Vehicle (109494) that turns in the middle of a
-- Spire of Woe or a cannon of the Legion's and wears the runes around it. The vehicle, the spells, the places and the flags
-- are from a retail sniff (12.1.7.71586); the 7.3.5 client has the vehicle (4864, seats 16824 to 16826) and the spells.
UPDATE `creature_template` SET `VehicleId`=4864, `unit_flags`=33554432, `unit_flags2`=37750784, `ScriptName`='npc_broken_shore_anchor_vehicle' WHERE `entry`=109494;
UPDATE `creature_template_difficulty` SET `StaticFlags1`=536870912 WHERE `Entry`=109494; -- floats

-- A crystal that dies stays where its seat is
DELETE FROM `vehicle_seat_addon` WHERE `SeatEntry` IN (16824, 16825, 16826);
INSERT INTO `vehicle_seat_addon` (`SeatEntry`, `SeatOrientation`, `ExitParamX`, `ExitParamY`, `ExitParamZ`, `ExitParamO`, `ExitParamValue`) VALUES
(16824, 0, 13, 0, 0, 0, 1),
(16825, 0, -9, 10, 0, 0, 1),
(16826, 0, -8, -10, 0, 0, 1);

DELETE FROM `creature` WHERE `guid` IN (14600151, 14600152, 14600153, 14601616, 14601617, 14601618, 14605179, 14605180, 14605181, 14601655, 14601656);
INSERT INTO `creature` (`guid`, `id`, `map`, `zoneId`, `areaId`, `spawnDifficulties`, `modelid`, `position_x`, `position_y`, `position_z`, `orientation`, `spawntimesecs`) VALUES
(14600151, 109494, 1460, 7534, 0, '12', 11686, 504.42, 2155.56, 5.91, 5.252, 7200),
(14600152, 109494, 1460, 7534, 0, '12', 11686, 557.74, 2117.96, 7.162, 5.813, 7200),
(14600153, 109494, 1460, 7534, 0, '12', 11686, 579.82, 2052.68, 6.268, 5.892, 7200),
(14601616, 109494, 1460, 7534, 0, '12', 11686, 657.91, 1897.92, 4.241, 0.924, 7200),
(14601617, 109494, 1460, 7534, 0, '12', 11686, 657.87, 1954.44, 6.612, 1.46, 7200),
(14601618, 109494, 1460, 7534, 0, '12', 11686, 642.69, 1840.22, 3.82, 2.783, 7200),
(14605179, 109494, 1460, 7534, 0, '12', 11686, 1104.77, 2229.85, 11.157, 1.944, 7200),
(14605180, 109494, 1460, 7534, 0, '12', 11686, 1174.76, 2237.94, 13.233, 4.61, 7200),
(14605181, 109494, 1460, 7534, 0, '12', 11686, 1263.2, 2252.07, 13.014, 4.953, 7200),
(14601655, 109494, 1460, 7534, 0, '12', 11686, 1197.15, 1692.16, 28.512, 5.775, 7200),
(14601656, 109494, 1460, 7534, 0, '12', 11686, 1134.25, 1729.54, 27.812, 0.376, 7200);

DELETE FROM `spawn_group` WHERE `spawnType`=0 AND `spawnId` IN (14600151, 14600152, 14600153, 14601616, 14601617, 14601618, 14605179, 14605180, 14605181, 14601655, 14601656);
INSERT INTO `spawn_group` (`groupId`, `spawnType`, `spawnId`) VALUES
(14601, 0, 14600151),
(14601, 0, 14600152),
(14601, 0, 14600153),
(14622, 0, 14601616),
(14622, 0, 14601617),
(14622, 0, 14601618),
(14605, 0, 14605179),
(14605, 0, 14605180),
(14605, 0, 14605181),
(14624, 0, 14601655),
(14624, 0, 14601656);
