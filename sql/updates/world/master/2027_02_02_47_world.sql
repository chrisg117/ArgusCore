-- The Battle for Broken Shore: the Spires of Woe and Siege Cannons on the Horde's side can not be selected or used,
-- as those on the Alliance's side
DELETE FROM `gameobject_overrides` WHERE `spawnId` IN (14601500, 14601501, 14601502, 14601510, 14601511, 14601512);
INSERT INTO `gameobject_overrides` (`spawnId`, `faction`, `flags`) VALUES
(14601500, 0, 48), -- Spire of Woe
(14601501, 0, 48), -- Spire of Woe
(14601502, 0, 48), -- Spire of Woe
(14601510, 0, 48), -- Siege Cannon
(14601511, 0, 48), -- Siege Cannon
(14601512, 0, 48); -- Siege Cannon
