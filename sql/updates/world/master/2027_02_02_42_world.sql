-- Broken Shore scenario (map 1460), Alliance side: the bridges that Jaina Proudmoore makes of ice, and those that
-- Thrall makes of earth for the Horde. In a retail sniff (12.1.7.71586) each is one object, "WMO Bridge" (242549 is
-- Jaina's, 254234 Thrall's): it is what is walked on, and the spell visual that the script gives it is what is seen.
-- The custom "Ice Bridge", which stood in for that at all four bridges, goes.
DELETE FROM `spawn_group` WHERE `spawnType`=1 AND `spawnId` IN (14600600, 14600602, 14600800, 14600802);
DELETE FROM `gameobject` WHERE `guid` IN (14600600, 14600602, 14600800, 14600802) AND `id`=1460001;
DELETE FROM `gameobject_template_addon` WHERE `entry`=1460001;
DELETE FROM `gameobject_template` WHERE `entry`=1460001;
