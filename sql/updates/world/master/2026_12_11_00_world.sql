-- An Eye for a Scepter, scenario 1155 (map 1630): Allaris and Nagaz's stage 2 place, from the user's in-game .gps
-- (2026-12-11, -1040.23, 1149.02, 99.52, facing 3.11: toward the warlock coming in from the dead council group).
-- Allaris on the spot, Nagaz beside her; the stage 2 map dot follows them.
UPDATE `creature` SET `position_x`=-1040.23, `position_y`=1149.02, `position_z`=99.70, `orientation`=3.11 WHERE `guid`=16300001;
UPDATE `creature` SET `position_x`=-1040.20, `position_y`=1151.60, `position_z`=100.07, `orientation`=3.11 WHERE `guid`=16300002;
UPDATE `scenario_poi_points` SET `X`=-1040, `Y`=1149 WHERE `CriteriaTreeID`=49484;
