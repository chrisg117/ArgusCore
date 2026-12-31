-- Dalaran (Broken Isles): people who dress up as players of one faction cannot be attacked by the other, nor attack. From a retail
-- sniff (12.1.7.71586): immune to players and NPCs (flags 0x300). Moon Priestess Nici, Danric the Bold, Sorrow, Felcaster Virim, Crimson Pilgrims
UPDATE `creature` SET `unit_flags`=768 WHERE `guid` BETWEEN 40000000 AND 40000665 AND `id` IN (97491, 97514, 97515, 97533, 112079);
-- the broom that sweeps by itself: immune to players
UPDATE `creature` SET `unit_flags`=33554688 WHERE `guid`=40000000 AND `id`=17213;

-- Sorrow (97515) walks through the city. The stretches come from retail sniffs (12.1.7.71586), in the direction they were walked; what lies
-- between them ("joined") was not seen and follows the walkable ground
SET @PATH := 400002180;
UPDATE `creature` SET `position_x`=-999.24, `position_y`=4510.48, `position_z`=739.59, `orientation`=5.4933, `wander_distance`=0, `MovementType`=2 WHERE `guid`=40000218 AND `id`=97515;
INSERT IGNORE INTO `creature_addon` (`guid`) VALUES (40000218);
UPDATE `creature_addon` SET `PathId`=@PATH WHERE `guid`=40000218;
DELETE FROM `waypoint_path` WHERE `PathId`=@PATH;
INSERT INTO `waypoint_path` (`PathId`, `MoveType`, `Flags`, `Velocity`, `Comment`) VALUES
(@PATH, 0, 0, NULL, 'Sorrow - through Dalaran');
DELETE FROM `waypoint_path_node` WHERE `PathId`=@PATH;
INSERT INTO `waypoint_path_node` (`PathId`, `NodeId`, `PositionX`, `PositionY`, `PositionZ`, `Orientation`, `Delay`) VALUES
(@PATH, 0, -999.24, 4510.48, 739.59, NULL, 0),
(@PATH, 1, -976.2, 4496.2, 737.4, NULL, 0),
(@PATH, 2, -970.4, 4493.4, 735.0, NULL, 0),
(@PATH, 3, -964.6, 4490.7, 734.1, NULL, 0),
(@PATH, 4, -953.2, 4493.0, 733.5, NULL, 0),
(@PATH, 5, -941.1, 4484.9, 733.8, NULL, 0),
(@PATH, 6, -934.0, 4481.0, 733.8, NULL, 0),
(@PATH, 7, -926.1, 4473.7, 733.9, NULL, 0),
(@PATH, 8, -915.7, 4474.8, 734.1, NULL, 0),
(@PATH, 9, -908.1, 4479.2, 733.4, NULL, 0),
(@PATH, 10, -901.0, 4485.3, 732.0, NULL, 0),
(@PATH, 11, -904.67, 4500.0, 731.68, NULL, 0), -- joined
(@PATH, 12, -897.28, 4516.88, 731.12, NULL, 0),
(@PATH, 13, -893.53, 4522.27, 731.02, NULL, 0),
(@PATH, 14, -882.7, 4499.5, 730.8, NULL, 0),
(@PATH, 15, -875.7, 4491.8, 732.9, NULL, 0),
(@PATH, 16, -871.6, 4488.27, 734.35, NULL, 0), -- joined
(@PATH, 17, -862.13, 4481.2, 735.42, NULL, 0), -- joined
(@PATH, 18, -857.2, 4478.1, 735.6, NULL, 0),
(@PATH, 19, -852.4, 4474.4, 735.6, NULL, 0),
(@PATH, 20, -850.0, 4477.0, 735.7, NULL, 0),
(@PATH, 21, -846.2, 4478.4, 735.6, NULL, 0),
(@PATH, 22, -842.3, 4478.4, 735.7, NULL, 0),
(@PATH, 23, -837.4, 4476.9, 735.7, NULL, 0),
(@PATH, 24, -833.7, 4481.3, 735.7, NULL, 0),
(@PATH, 25, -828.5, 4487.8, 734.9, NULL, 0),
(@PATH, 26, -825.3, 4491.7, 734.5, NULL, 0),
(@PATH, 27, -834.13, 4480.67, 735.82, NULL, 0), -- joined
(@PATH, 28, -849.33, 4478.53, 735.82, NULL, 0), -- joined
(@PATH, 29, -854.26, 4470.36, 735.64, NULL, 0),
(@PATH, 30, -854.36, 4463.57, 735.9, NULL, 0),
(@PATH, 31, -861.0, 4447.4, 735.5, NULL, 0),
(@PATH, 32, -864.1, 4443.1, 736.0, NULL, 0),
(@PATH, 33, -867.2, 4439.1, 737.5, NULL, 0),
(@PATH, 34, -878.13, 4437.33, 738.08, NULL, 0), -- joined
(@PATH, 35, -878.27, 4425.07, 737.95, NULL, 0), -- joined
(@PATH, 36, -896.0, 4426.67, 737.42, NULL, 0), -- joined
(@PATH, 37, -916.27, 4436.0, 736.08, NULL, 0), -- joined
(@PATH, 38, -918.27, 4449.33, 735.15, NULL, 0), -- joined
(@PATH, 39, -923.24, 4449.71, 734.38, NULL, 0),
(@PATH, 40, -891.8, 4424.7, 736.8, NULL, 0),
(@PATH, 41, -883.5, 4427.2, 737.6, NULL, 0),
(@PATH, 42, -875.9, 4428.3, 738.0, NULL, 0),
(@PATH, 43, -871.3, 4434.1, 737.7, NULL, 0),
(@PATH, 44, -867.5, 4439.2, 737.6, NULL, 0),
(@PATH, 45, -864.4, 4443.3, 736.0, NULL, 0),
(@PATH, 46, -861.2, 4447.5, 735.5, NULL, 0),
(@PATH, 47, -855.7, 4454.3, 735.8, NULL, 0),
(@PATH, 48, -852.1, 4458.5, 735.6, NULL, 0),
(@PATH, 49, -846.7, 4456.9, 735.7, NULL, 0),
(@PATH, 50, -842.7, 4456.1, 735.6, NULL, 0),
(@PATH, 51, -839.5, 4457.3, 735.7, NULL, 0),
(@PATH, 52, -835.5, 4459.9, 735.6, NULL, 0),
(@PATH, 53, -831.9, 4456.9, 735.6, NULL, 0),
(@PATH, 54, -825.4, 4452.3, 736.3, NULL, 0),
(@PATH, 55, -815.8, 4444.3, 737.8, NULL, 0),
(@PATH, 56, -811.7, 4440.9, 737.6, NULL, 0),
(@PATH, 57, -807.9, 4437.0, 738.0, NULL, 0),
(@PATH, 58, -795.8, 4440.5, 738.0, NULL, 0),
(@PATH, 59, -786.0, 4447.9, 737.1, NULL, 0),
(@PATH, 60, -781.3, 4454.4, 735.9, NULL, 0),
(@PATH, 61, -788.3, 4460.7, 735.3, NULL, 0),
(@PATH, 62, -793.3, 4464.5, 735.2, NULL, 0),
(@PATH, 63, -799.1, 4463.6, 735.2, NULL, 0),
(@PATH, 64, -800.6, 4461.5, 735.2, NULL, 7000),
(@PATH, 65, -793.07, 4464.13, 735.15, NULL, 0), -- joined
(@PATH, 66, -788.5, 4460.7, 735.2, NULL, 0),
(@PATH, 67, -782.0, 4454.3, 735.9, NULL, 0),
(@PATH, 68, -786.13, 4437.87, 738.48, NULL, 0), -- joined
(@PATH, 69, -789.33, 4426.67, 738.48, NULL, 0), -- joined
(@PATH, 70, -805.47, 4427.87, 738.62, NULL, 0), -- joined
(@PATH, 71, -811.37, 4421.52, 738.36, NULL, 0),
(@PATH, 72, -833.0, 4395.1, 737.7, NULL, 0),
(@PATH, 73, -847.2, 4394.93, 737.82, NULL, 0), -- joined
(@PATH, 74, -874.67, 4409.07, 737.82, NULL, 0), -- joined
(@PATH, 75, -892.53, 4409.87, 737.55, NULL, 0), -- joined
(@PATH, 76, -897.47, 4414.53, 737.42, NULL, 0), -- joined
(@PATH, 77, -903.33, 4433.87, 737.02, NULL, 0), -- joined
(@PATH, 78, -916.27, 4436.0, 736.08, NULL, 0), -- joined
(@PATH, 79, -918.27, 4449.33, 735.15, NULL, 0), -- joined
(@PATH, 80, -934.4, 4452.53, 734.22, NULL, 0), -- joined
(@PATH, 81, -958.0, 4453.2, 734.48, NULL, 0), -- joined
(@PATH, 82, -965.6, 4480.0, 734.48, NULL, 0), -- joined
(@PATH, 83, -964.8, 4493.6, 734.48, NULL, 0), -- joined
(@PATH, 84, -981.33, 4496.4, 739.15, NULL, 0); -- joined
