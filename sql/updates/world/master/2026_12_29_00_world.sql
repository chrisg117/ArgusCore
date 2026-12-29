-- The Battle for Broken Shore (42740): the Argent Dawnbringers caged in the Black City are a spawn group of their own, as those
-- whom a player has freed go on with that player when the rest of the city is gone.
DELETE FROM `spawn_group_template` WHERE `groupId`=14625;
INSERT INTO `spawn_group_template` (`groupId`, `groupName`, `groupFlags`) VALUES
(14625, 'Broken Shore Scenario - Prisoners in the Black City (Alliance)', 4);

UPDATE `spawn_group` SET `groupId`=14625 WHERE `spawnType`=0 AND `spawnId` BETWEEN 14605136 AND 14605158 AND `groupId`=14605;
