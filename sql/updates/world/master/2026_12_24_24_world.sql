-- The crew of the Crimson Veil in Booty Bay who stand still do not fall and are rooted, as on retail (movement flags of 2026-12-24's
-- capture: DisableGravity, Root). Without it a client that knows the crew before it has loaded the ship drops them into its hold:
-- after a login on board, Fleet Admiral Tethys (102120) could not be talked to.
-- 0x100 sessile, 0x20000000 floating. The three who walk or stand on the dock keep their gravity.
DELETE FROM `creature_static_flags_override` WHERE `SpawnId` IN (10000209, 10000212, 10000213, 10000216, 10000217, 10000218, 10000220) AND `DifficultyId`=0;
INSERT INTO `creature_static_flags_override` (`SpawnId`, `DifficultyId`, `StaticFlags1`) VALUES
(10000209, 0, 0x20000100),
(10000212, 0, 0x20000100),
(10000213, 0, 0x20000100),
(10000216, 0, 0x20000100),
(10000217, 0, 0x20000100),
(10000218, 0, 0x20000100),
(10000220, 0, 0x20000100);
