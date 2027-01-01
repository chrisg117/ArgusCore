-- Dalaran's portal to Karazhan asks for an open hand as its cursor. The object retail has there (246009, a retail sniff,
-- 12.1.7.71586) asks for none, like the other portals, which gives the gear.
UPDATE `gameobject_template` SET `IconName`='' WHERE `entry`=258721;
