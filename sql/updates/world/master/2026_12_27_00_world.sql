-- The Broken Shore scenario (map 1460), from a retail sniff (12.1.7.71586).
-- Nobody on the beach comes back: neither side's dead did in the sniff, and there are just as many demons as the stage
-- asks for. No demon of the Black City came back either in the three minutes that the assault took. They all still do
-- in the end, so that no stage can get stuck. The Unattended Cannons that players fight from stay as they are.
UPDATE `creature` SET `spawntimesecs`=300 WHERE `map`=1460 AND `spawntimesecs`=30 AND `guid` IN
(SELECT `spawnId` FROM `spawn_group` WHERE `spawnType`=0 AND `groupId` IN (14601, 14605, 14612));
UPDATE `creature` SET `spawntimesecs`=300 WHERE `map`=1460 AND `spawntimesecs`=60 AND `id`<>100959 AND `guid` IN
(SELECT `spawnId` FROM `spawn_group` WHERE `spawnType`=0 AND `groupId`=14605);

-- The Anchoring Crystals of the Black City, which are never in combat, healed faster than a cannon can hit them. Those
-- on the beach do not heal either.
UPDATE `creature_template` SET `RegenHealth`=0 WHERE `entry`=110618;
