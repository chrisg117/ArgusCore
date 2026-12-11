-- An Eye for a Scepter, scenario 1155 (map 1630): Occul'tharon stands in Baradin Hold's north room (Alizabal's in the
-- raid), not Occu'thar's west room; from the user's in-game .gps (2026-12-11, -60.87, -4529.44, 170.19, facing 3.15:
-- toward the door from the central hall)
UPDATE `creature` SET `position_x`=-60.87, `position_y`=-4529.44, `position_z`=170.19, `orientation`=3.15 WHERE `guid`=16300007;
