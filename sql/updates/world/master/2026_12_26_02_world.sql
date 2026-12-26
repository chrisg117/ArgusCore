-- The two ships that sail to the Broken Shore carry their passengers.
-- Without GO_FLAG_TRANSPORT (0x8) the client takes them for scenery: they sail off without anyone who stands on them.
-- Source: a retail sniff (12.1.7.71586), and every ship that sails the open world has it.
DELETE FROM `gameobject_template_addon` WHERE `entry` IN (251513, 254124);
INSERT INTO `gameobject_template_addon` (`entry`, `faction`, `flags`) VALUES
(251513, 0, 0x100008), -- Alliance Battleship
(254124, 0, 0x100008); -- Horde Battleship
