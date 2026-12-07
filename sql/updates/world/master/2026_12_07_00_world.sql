-- The Emerald Nightmare: the raid's own graveyards (client WorldSafeLocs). A release takes the
-- nearest graveyard of the zone on the same map, so a wipe in a wing returns the raid to that
-- wing's arrival (user, from an Ursoc wipe in the retail full clears) and a wipe at Cenarius or
-- Xavius to the Moonglade arrival. The hub and Nythendra keep the entrance (5533).
-- 5574 is named "Un'Goro GY" but stands in Grizzly Hills, 5577 the other way round.
DELETE FROM `graveyard_zone` WHERE `ID` IN (5574, 5575, 5576, 5577, 5578) AND `GhostZone` = 8026;
INSERT INTO `graveyard_zone` (`ID`, `GhostZone`, `Comment`) VALUES
(5574, 8026, 'The Emerald Nightmare - Raid - Grizzly Hills (client name: Un''Goro GY)'),
(5575, 8026, 'The Emerald Nightmare - Raid - Mulgore GY'),
(5576, 8026, 'The Emerald Nightmare - Raid - Moonglade GY'),
(5577, 8026, 'The Emerald Nightmare - Raid - Un''goro Crater (client name: Grizzly Hills GY)'),
(5578, 8026, 'The Emerald Nightmare - Raid - Emerald Dreamway GY');
