-- Emerald Nightmare hub portals: name each spawn after the wing its spot in the hub
-- belongs to. The spots match the client's "7.0 Nightmare Raid - Nexus - <wing>"
-- WorldSafeLocs (5677-5680); the arrival points are now the matching
-- "Transfer Loc - <wing>" rows (areatrigger_emerald_nightmare.cpp).
UPDATE `areatrigger` SET `Comment` = 'The Emerald Nightmare - Hub portal to The Emerald Dreamway' WHERE `SpawnId` = 1520203;
UPDATE `areatrigger` SET `Comment` = 'The Emerald Nightmare - Hub portal to Grizzly Hills' WHERE `SpawnId` = 1520204;
UPDATE `areatrigger` SET `Comment` = 'The Emerald Nightmare - Return from The Emerald Dreamway' WHERE `SpawnId` = 1520206;
UPDATE `areatrigger` SET `Comment` = 'The Emerald Nightmare - Return from Thunder Bluff' WHERE `SpawnId` = 1520208;
