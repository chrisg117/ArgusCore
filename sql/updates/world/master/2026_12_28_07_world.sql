-- Demons Among Us (40593): three fights in the Petitioner's Chamber, between the assassins from its portal and the Royal Guards.
-- Retail has neither the portal nor these fights any more. Numbers and places are from a video of August 2016
-- (https://www.youtube.com/watch?v=pvE0wy1zNtU, 1:40 to 2:00), measured against the room's model; good to two or three yards.
-- The StringId tells the script which fighters these are: slower than the others, and they stay with their own opponent.
DELETE FROM `creature` WHERE `guid` BETWEEN 15190333 AND 15190339;
INSERT INTO `creature` (`guid`, `id`, `map`, `zoneId`, `areaId`, `spawnDifficulties`, `phaseUseFlags`, `PhaseId`, `PhaseGroup`, `equipment_id`, `position_x`, `position_y`, `position_z`, `orientation`, `spawntimesecs`, `wander_distance`, `MovementType`, `unit_flags`, `unit_flags2`, `unit_flags3`, `ScriptName`, `StringId`, `VerifiedBuild`) VALUES
(15190333, 100993, 0, 1519, 6292, '0', 0, 5552, 0, 1, -8391.83, 334.18, 147.09, 5.11, 45, 0, 0, NULL, NULL, NULL, 'npc_demons_among_us_felblade_assassin', 'PetitionersChamber', 0), -- Felblade Assassin, far corner
(15190334, 100993, 0, 1519, 6292, '0', 0, 5552, 0, 1, -8383.36, 319.20, 147.09, 4.68, 45, 0, 0, NULL, NULL, NULL, 'npc_demons_among_us_felblade_assassin', 'PetitionersChamber', 0), -- Felblade Assassin, at the portal
(15190335, 100993, 0, 1519, 6292, '0', 0, 5552, 0, 1, -8407.00, 323.53, 147.09, 5.83, 45, 0, 0, NULL, NULL, NULL, 'npc_demons_among_us_felblade_assassin', 'PetitionersChamber', 0), -- Felblade Assassin, near corner
(15190336, 100449, 0, 1519, 6292, '0', 0, 5552, 0, 1, -8390.72, 331.49, 147.09, 1.96, 300, 0, 0, NULL, NULL, NULL, 'npc_demons_among_us_royal_guard', 'PetitionersChamber', 0), -- Stormwind Royal Guard, far corner
(15190337, 100449, 0, 1519, 6292, '0', 0, 5552, 0, 1, -8388.27, 334.20, 147.09, 3.15, 300, 0, 0, NULL, NULL, NULL, 'npc_demons_among_us_royal_guard', 'PetitionersChamber', 0), -- Stormwind Royal Guard, far corner
(15190338, 100449, 0, 1519, 6292, '0', 0, 5552, 0, 1, -8383.45, 316.57, 147.09, 1.54, 300, 0, 0, NULL, NULL, NULL, 'npc_demons_among_us_royal_guard', 'PetitionersChamber', 0), -- Stormwind Royal Guard, at the portal
(15190339, 100449, 0, 1519, 6292, '0', 0, 5552, 0, 1, -8404.09, 322.13, 147.09, 2.69, 300, 0, 0, NULL, NULL, NULL, 'npc_demons_among_us_royal_guard', 'PetitionersChamber', 0); -- Stormwind Royal Guard, near corner
