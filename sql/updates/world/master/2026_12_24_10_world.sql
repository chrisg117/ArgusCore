-- Broken Shore scenario (map 1460), Alliance side: the beach and Dread Commander Arganoth as in
-- a retail sniff (12.1.7.71586). Who stands where, what they carry, which spells they cast and which
-- conversations play is from it. It is one run, and of a later version than this server's: every spell, text,
-- item and conversation was checked against the client data of 7.3.5, and nothing that was added later is here.
-- How strong anyone is stays as it was.

-- The conversations of the two stages. Their lines come with the client; who speaks and when is from the
-- sniff. They play on when one of the speakers is not there (4), so that a fallen leader does not silence the rest.
DELETE FROM `conversation_template` WHERE `Id` IN (951, 949, 950, 2864, 952, 2865, 953, 954, 957, 1050, 958, 959);
DELETE FROM `conversation_actors` WHERE `ConversationId` IN (951, 949, 950, 2864, 952, 2865, 953, 954, 957, 1050, 958, 959);
DELETE FROM `conversation_line_template` WHERE `Id` IN (2356, 2351, 2352, 2353, 2354, 5981, 2357, 5982, 2358, 2359, 2360, 2361, 2367, 2368, 2574, 2573, 2369, 2370, 2371, 2372, 2373, 2374, 2375, 2376);
INSERT INTO `conversation_template` (`Id`, `FirstLineID`, `LastLineEndTime`, `Flags`, `ScriptName`, `VerifiedBuild`) VALUES
(951, 2356, 3753, 4, '', 0),
(949, 2351, 9638, 4, '', 0),
(950, 2353, 4481, 4, '', 0),
(2864, 5981, 2845, 4, '', 0),
(952, 2357, 3419, 4, '', 0),
(2865, 5982, 4537, 4, '', 0),
(953, 2358, 11216, 4, '', 0),
(954, 2359, 14701, 4, '', 0),
(957, 2367, 19548, 4, '', 0),
(1050, 2574, 8487, 4, '', 0),
(958, 2369, 21939, 4, '', 0),
(959, 2374, 19826, 4, '', 0);

INSERT INTO `conversation_actors` (`ConversationId`, `ConversationActorId`, `ConversationActorGuid`, `Idx`, `CreatureId`, `CreatureDisplayInfoId`, `NoActorObject`, `ActivePlayerObject`, `VerifiedBuild`) VALUES
(951, 47063, 0, 0, 90705, 67264, 0, 0, 0), -- Dread Commander Arganoth
(949, 47538, 14601100, 0, 0, 0, 0, 0, 0), -- Lady Jaina Proudmoore
(949, 47327, 14601101, 1, 0, 0, 0, 0, 0), -- Genn Greymane
(950, 47538, 14601100, 0, 0, 0, 0, 0, 0), -- Lady Jaina Proudmoore
(950, 47327, 14601101, 1, 0, 0, 0, 0, 0), -- Genn Greymane
(2864, 47063, 0, 0, 90705, 67264, 0, 0, 0), -- Dread Commander Arganoth
(952, 47327, 14601101, 0, 0, 0, 0, 0, 0), -- Genn Greymane
(2865, 47063, 0, 0, 90705, 67264, 0, 0, 0), -- Dread Commander Arganoth
(953, 47063, 0, 0, 90705, 67264, 0, 0, 0), -- Dread Commander Arganoth
(954, 47327, 14601101, 0, 0, 0, 0, 0, 0), -- Genn Greymane
(954, 47538, 14601100, 1, 0, 0, 0, 0, 0), -- Lady Jaina Proudmoore
(954, 47063, 14600200, 2, 0, 0, 0, 0, 0), -- Dread Commander Arganoth
(957, 47327, 14601101, 0, 0, 0, 0, 0, 0), -- Genn Greymane
(957, 47063, 14600200, 1, 0, 0, 0, 0, 0), -- Dread Commander Arganoth
(1050, 47063, 14600200, 0, 0, 0, 0, 0, 0), -- Dread Commander Arganoth
(1050, 47538, 14601100, 1, 0, 0, 0, 0, 0), -- Lady Jaina Proudmoore
(958, 47063, 14600200, 0, 0, 0, 0, 0, 0), -- Dread Commander Arganoth
(958, 47538, 14601100, 1, 0, 0, 0, 0, 0), -- Lady Jaina Proudmoore
(958, 47327, 14601101, 2, 0, 0, 0, 0, 0), -- Genn Greymane
(959, 47327, 14601101, 0, 0, 0, 0, 0, 0), -- Genn Greymane
(959, 47538, 14601100, 1, 0, 0, 0, 0, 0); -- Lady Jaina Proudmoore

INSERT INTO `conversation_line_template` (`Id`, `StartTime`, `UiCameraID`, `ActorIdx`, `Flags`, `VerifiedBuild`) VALUES
(2356, 0, 254, 0, 0, 0),
(2351, 0, 0, 0, 0, 0),
(2352, 7396, 0, 1, 0, 0),
(2353, 0, 0, 0, 0, 0),
(2354, 1799, 0, 1, 0, 0),
(5981, 0, 254, 0, 0, 0),
(2357, 0, 0, 0, 0, 0),
(5982, 0, 255, 0, 0, 0),
(2358, 0, 254, 0, 0, 0),
(2359, 0, 0, 0, 0, 0),
(2360, 3954, 0, 1, 0, 0),
(2361, 7845, 0, 2, 0, 0),
(2367, 0, 0, 0, 0, 0),
(2368, 3478, 0, 1, 0, 0),
(2574, 0, 0, 0, 0, 0),
(2573, 7036, 0, 1, 0, 0),
(2369, 0, 0, 0, 0, 0),
(2370, 6237, 0, 1, 0, 0),
(2371, 8352, 0, 2, 0, 0),
(2372, 14776, 0, 1, 0, 0),
(2373, 19905, 0, 2, 0, 0),
(2374, 0, 0, 0, 0, 0),
(2375, 6561, 0, 1, 0, 0),
(2376, 10240, 0, 0, 0, 0);

-- What the conversations now say is no longer said by the creatures themselves
DELETE FROM `creature_text` WHERE `CreatureID`=90714 AND `GroupID` IN (3, 4, 5, 6, 7, 8);
DELETE FROM `creature_text` WHERE `CreatureID`=90717 AND `GroupID` IN (3, 4, 5, 6, 7, 8, 9);
DELETE FROM `creature_text` WHERE `CreatureID`=90705 AND `GroupID` IN (0, 1, 2, 3, 4);

-- What they carry
DELETE FROM `creature_equip_template` WHERE `ID`=1 AND `CreatureID` IN (90705, 91353, 91588, 92074, 92586, 97496, 109586, 109587, 109591, 109592, 109604, 110629, 110630, 114466);
INSERT INTO `creature_equip_template` (`CreatureID`, `ID`, `ItemID1`, `ItemID2`, `ItemID3`, `VerifiedBuild`) VALUES
(90705, 1, 132981, 0, 0, 0), -- Dread Commander Arganoth
(91353, 1, 45726, 45727, 0, 0), -- Kirin Tor Battle-Mage
(91588, 1, 139022, 0, 0, 0), -- Fel Lord Kurduz
(92074, 1, 73008, 0, 0, 0), -- Alliance Priest
(92586, 1, 0, 0, 110314, 0), -- Ironforge Cannoneer
(97496, 1, 45726, 45727, 0, 0), -- Kirin Tor Battle-Mage
(109586, 1, 139022, 0, 0, 0), -- Fel Lord Rakkan
(109587, 1, 139022, 0, 0, 0), -- Fel Lord Zardak
(109591, 1, 138754, 0, 0, 0), -- Felguard Legionnaire
(109592, 1, 138756, 0, 0, 0), -- Felguard Legionnaire
(109604, 1, 138755, 0, 0, 0), -- Felguard Legionnaire
(110629, 1, 45726, 45727, 0, 0), -- Kirin Tor Battle-Mage
(110630, 1, 45726, 45727, 0, 0), -- Kirin Tor Battle-Mage
(114466, 1, 5598, 5598, 0, 0); -- Darnassus Sentinel

-- The rest of those who land: Gilnean Royal Guards in both their forms, more Kirin Tor Battle-Mages and
-- Ironforge Cannoneers. They fight as the others do. The cannons and the crew of the beached ship are for show.
UPDATE `creature_template` SET `faction`=2879, `AIName`='', `ScriptName`='npc_broken_shore_alliance_soldier' WHERE `entry` IN (93219, 101056, 101057);
UPDATE `creature_template_difficulty` SET `MinLevel`=98, `MaxLevel`=110, `LevelScalingMin`=98, `LevelScalingMax`=110 WHERE `DifficultyID`=0 AND `Entry` IN (93219, 101056, 101057);
UPDATE `creature_template` SET `faction`=2879, `AIName`='', `ScriptName`='npc_broken_shore_alliance_soldier' WHERE `entry` IN (110629, 110630, 92586);
UPDATE `creature_template_difficulty` SET `MinLevel`=98, `MaxLevel`=110, `LevelScalingMin`=98, `LevelScalingMax`=110 WHERE `DifficultyID`=0 AND `Entry` IN (110629, 110630, 92586);
-- Those who fight from afar no longer have a script of their own
UPDATE `creature_template` SET `ScriptName`='npc_broken_shore_alliance_soldier' WHERE `ScriptName`='npc_broken_shore_alliance_caster';
UPDATE `creature_template` SET `faction`=35, `unit_flags`=33554432 WHERE `entry` IN (92061, 109341);
UPDATE `creature_template` SET `faction`=35, `unit_flags`=768 WHERE `entry` IN (101084, 101086, 108921);
-- What fires a Spire of Woe's beams, and what they are aimed at. At level 1 the first would miss players.
UPDATE `creature_template` SET `unit_flags`=33554432, `ScriptName`='npc_broken_shore_spire_of_woe' WHERE `entry`=114863;
UPDATE `creature_template` SET `ScriptName`='' WHERE `entry`=97624;
UPDATE `creature_template_difficulty` SET `MinLevel`=110, `MaxLevel`=110 WHERE `DifficultyID`=0 AND `Entry`=114863;

-- The demons on the beach: 27 Felstalker Dreadhounds and six Felguard Legionnaires in ranks before the three
-- spires, each rank with its Fel Lord, the Anchoring Crystals around the spires, what fires a spire's beams at
-- its top, and what each of those aims at, which wanders over the beach before the spire. A top's guid and
-- that of what it aims at are three apart, which its script relies on.
DELETE FROM `creature` WHERE `guid` BETWEEN 14600100 AND 14600159;
DELETE FROM `creature_addon` WHERE `guid` BETWEEN 14600100 AND 14600159;
DELETE FROM `spawn_group` WHERE `spawnType`=0 AND `spawnId` BETWEEN 14600100 AND 14600159;
INSERT INTO `creature` (`guid`, `id`, `map`, `zoneId`, `areaId`, `spawnDifficulties`, `phaseUseFlags`, `PhaseId`, `PhaseGroup`, `terrainSwapMap`, `modelid`, `equipment_id`, `position_x`, `position_y`, `position_z`, `orientation`, `spawntimesecs`, `wander_distance`, `currentwaypoint`, `curHealthPct`, `MovementType`, `npcflag`, `unit_flags`, `unit_flags2`, `unit_flags3`, `ScriptName`, `VerifiedBuild`) VALUES
(14600100, 90686, 1460, 7534, 8290, '12', 0, 0, 0, -1, 0, 0, 548.392, 2047.98, 1.191, 2.908, 30, 0, 0, 100, 0, NULL, NULL, NULL, NULL, '', 0), -- Felstalker Dreadhound
(14600101, 90686, 1460, 7534, 8290, '12', 0, 0, 0, -1, 0, 0, 549.795, 2043.87, 1.215, 2.908, 30, 0, 0, 100, 0, NULL, NULL, NULL, NULL, '', 0), -- Felstalker Dreadhound
(14600102, 90686, 1460, 7534, 8290, '12', 0, 0, 0, -1, 0, 0, 549.854, 2055.09, 1.29, 2.908, 30, 0, 0, 100, 0, NULL, NULL, NULL, NULL, '', 0), -- Felstalker Dreadhound
(14600103, 90686, 1460, 7534, 8290, '12', 0, 0, 0, -1, 0, 0, 551.299, 2050.99, 1.337, 2.908, 30, 0, 0, 100, 0, NULL, NULL, NULL, NULL, '', 0), -- Felstalker Dreadhound
(14600104, 90686, 1460, 7534, 8290, '12', 0, 0, 0, -1, 0, 0, 552.677, 2058.75, 1.561, 2.908, 30, 0, 0, 100, 0, NULL, NULL, NULL, NULL, '', 0), -- Felstalker Dreadhound
(14600105, 90686, 1460, 7534, 8290, '12', 0, 0, 0, -1, 0, 0, 552.163, 2063.06, 1.733, 2.908, 30, 0, 0, 100, 0, NULL, NULL, NULL, NULL, '', 0), -- Felstalker Dreadhound
(14600106, 90686, 1460, 7534, 8290, '12', 0, 0, 0, -1, 0, 0, 553.455, 2070.45, 2.438, 2.908, 30, 0, 0, 100, 0, NULL, NULL, NULL, NULL, '', 0), -- Felstalker Dreadhound
(14600107, 90686, 1460, 7534, 8290, '12', 0, 0, 0, -1, 0, 0, 540.193, 2094.58, 3.181, 3.548, 30, 0, 0, 100, 0, NULL, NULL, NULL, NULL, '', 0), -- Felstalker Dreadhound
(14600108, 90686, 1460, 7534, 8290, '12', 0, 0, 0, -1, 0, 0, 555.427, 2066.37, 2.347, 2.908, 30, 0, 0, 100, 0, NULL, NULL, NULL, NULL, '', 0), -- Felstalker Dreadhound
(14600109, 90686, 1460, 7534, 8290, '12', 0, 0, 0, -1, 0, 0, 486.128, 2137.52, 4.267, 4.337, 30, 0, 0, 100, 0, NULL, NULL, NULL, NULL, '', 0), -- Felstalker Dreadhound
(14600110, 90686, 1460, 7534, 8290, '12', 0, 0, 0, -1, 0, 0, 493.264, 2135.2, 4.2, 4.337, 30, 0, 0, 100, 0, NULL, NULL, NULL, NULL, '', 0), -- Felstalker Dreadhound
(14600111, 90686, 1460, 7534, 8290, '12', 0, 0, 0, -1, 0, 0, 537.116, 2101.16, 2.777, 3.548, 30, 0, 0, 100, 0, NULL, NULL, NULL, NULL, '', 0), -- Felstalker Dreadhound
(14600112, 90686, 1460, 7534, 8290, '12', 0, 0, 0, -1, 0, 0, 543.769, 2092.12, 3.431, 3.548, 30, 0, 0, 100, 0, NULL, NULL, NULL, NULL, '', 0), -- Felstalker Dreadhound
(14600113, 90686, 1460, 7534, 8290, '12', 0, 0, 0, -1, 0, 0, 500.826, 2131.78, 3.915, 4.337, 30, 0, 0, 100, 0, NULL, NULL, NULL, NULL, '', 0), -- Felstalker Dreadhound
(14600114, 90686, 1460, 7534, 8290, '12', 0, 0, 0, -1, 0, 0, 540.721, 2098.73, 3.259, 3.548, 30, 0, 0, 100, 0, NULL, NULL, NULL, NULL, '', 0), -- Felstalker Dreadhound
(14600115, 90686, 1460, 7534, 8290, '12', 0, 0, 0, -1, 0, 0, 507.66, 2129.33, 3.691, 4.337, 30, 0, 0, 100, 0, NULL, NULL, NULL, NULL, '', 0), -- Felstalker Dreadhound
(14600116, 90686, 1460, 7534, 8290, '12', 0, 0, 0, -1, 0, 0, 497.604, 2135.09, 4.151, 4.337, 30, 0, 0, 100, 0, NULL, NULL, NULL, NULL, '', 0), -- Felstalker Dreadhound
(14600117, 90686, 1460, 7534, 8290, '12', 0, 0, 0, -1, 0, 0, 490.451, 2138.89, 4.37, 4.337, 30, 0, 0, 100, 0, NULL, NULL, NULL, NULL, '', 0), -- Felstalker Dreadhound
(14600118, 90686, 1460, 7534, 8290, '12', 0, 0, 0, -1, 0, 0, 483.267, 2141.78, 4.378, 4.337, 30, 0, 0, 100, 0, NULL, NULL, NULL, NULL, '', 0), -- Felstalker Dreadhound
(14600119, 90686, 1460, 7534, 8290, '12', 0, 0, 0, -1, 0, 0, 534.214, 2108.93, 2.629, 3.548, 30, 0, 0, 100, 0, NULL, NULL, NULL, NULL, '', 0), -- Felstalker Dreadhound
(14600120, 90686, 1460, 7534, 8290, '12', 0, 0, 0, -1, 0, 0, 505.087, 2132.63, 3.918, 4.337, 30, 0, 0, 100, 0, NULL, NULL, NULL, NULL, '', 0), -- Felstalker Dreadhound
(14600121, 90686, 1460, 7534, 8290, '12', 0, 0, 0, -1, 0, 0, 537.194, 2105.78, 2.847, 3.548, 30, 0, 0, 100, 0, NULL, NULL, NULL, NULL, '', 0), -- Felstalker Dreadhound
(14600122, 90686, 1460, 7534, 8290, '12', 0, 0, 0, -1, 0, 0, 557.274, 2073.89, 3.326, 2.908, 30, 0, 0, 100, 0, NULL, NULL, NULL, NULL, '', 0), -- Felstalker Dreadhound
(14600123, 90686, 1460, 7534, 8290, '12', 0, 0, 0, -1, 0, 0, 511.924, 2130.14, 3.773, 4.337, 30, 0, 0, 100, 0, NULL, NULL, NULL, NULL, '', 0), -- Felstalker Dreadhound
(14600124, 90686, 1460, 7534, 8290, '12', 0, 0, 0, -1, 0, 0, 530.835, 2115.62, 2.889, 3.548, 30, 0, 0, 100, 0, NULL, NULL, NULL, NULL, '', 0), -- Felstalker Dreadhound
(14600125, 90686, 1460, 7534, 8290, '12', 0, 0, 0, -1, 0, 0, 534.854, 2113.53, 2.957, 3.548, 30, 0, 0, 100, 0, NULL, NULL, NULL, NULL, '', 0), -- Felstalker Dreadhound
(14600126, 90686, 1460, 7534, 8290, '12', 0, 0, 0, -1, 0, 0, 531.842, 2120.66, 3.347, 3.548, 30, 0, 0, 100, 0, NULL, NULL, NULL, NULL, '', 0), -- Felstalker Dreadhound
(14600127, 109592, 1460, 7534, 8290, '12', 0, 0, 0, -1, 0, 1, 554.354, 2046.42, 1.459, 2.612, 30, 0, 0, 100, 0, NULL, NULL, NULL, NULL, '', 0), -- Felguard Legionnaire
(14600128, 109592, 1460, 7534, 8290, '12', 0, 0, 0, -1, 0, 1, 559.559, 2069.35, 3.19, 3.147, 30, 0, 0, 100, 0, NULL, NULL, NULL, NULL, '', 0), -- Felguard Legionnaire
(14600129, 109604, 1460, 7534, 8290, '12', 0, 0, 0, -1, 0, 1, 487.561, 2144.2, 4.575, 4.698, 30, 0, 0, 100, 0, NULL, NULL, NULL, NULL, '', 0), -- Felguard Legionnaire
(14600130, 109591, 1460, 7534, 8290, '12', 0, 0, 0, -1, 0, 1, 547.16, 2098.68, 4.15, 3.854, 30, 0, 0, 100, 0, NULL, NULL, NULL, NULL, '', 0), -- Felguard Legionnaire
(14600131, 109604, 1460, 7534, 8290, '12', 0, 0, 0, -1, 0, 1, 509.658, 2135.7, 4.132, 4.303, 30, 0, 0, 100, 0, NULL, NULL, NULL, NULL, '', 0), -- Felguard Legionnaire
(14600132, 109591, 1460, 7534, 8290, '12', 0, 0, 0, -1, 0, 1, 538.731, 2120.2, 3.648, 3.699, 30, 0, 0, 100, 0, NULL, NULL, NULL, NULL, '', 0), -- Felguard Legionnaire
(14600133, 109587, 1460, 7534, 8290, '12', 0, 0, 0, -1, 0, 1, 557.995, 2057.68, 2.02, 2.911, 7200, 0, 0, 100, 0, NULL, NULL, NULL, NULL, '', 0), -- Fel Lord Zardak
(14600134, 109586, 1460, 7534, 8290, '12', 0, 0, 0, -1, 0, 1, 500.108, 2142.5, 4.765, 4.44, 7200, 0, 0, 100, 0, NULL, NULL, NULL, NULL, '', 0), -- Fel Lord Rakkan
(14600135, 91588, 1460, 7534, 8290, '12', 0, 0, 0, -1, 0, 1, 543.312, 2108.36, 3.672, 3.637, 7200, 0, 0, 100, 0, NULL, NULL, NULL, NULL, '', 0), -- Fel Lord Kurduz
(14600136, 91704, 1460, 7534, 8290, '12', 0, 0, 0, -1, 0, 0, 510.676, 2144.15, 5.91, 5.252, 7200, 0, 0, 100, 0, NULL, NULL, NULL, NULL, '', 0), -- Anchoring Crystal
(14600137, 91704, 1460, 7534, 8290, '12', 0, 0, 0, -1, 0, 0, 507.944, 2168.16, 5.91, 5.252, 7200, 0, 0, 100, 0, NULL, NULL, NULL, NULL, '', 0), -- Anchoring Crystal
(14600138, 91704, 1460, 7534, 8290, '12', 0, 0, 0, -1, 0, 0, 491.303, 2157.02, 5.91, 5.252, 7200, 0, 0, 100, 0, NULL, NULL, NULL, NULL, '', 0), -- Anchoring Crystal
(14600139, 91704, 1460, 7534, 8290, '12', 0, 0, 0, -1, 0, 0, 569.109, 2111.64, 7.162, 5.814, 7200, 0, 0, 100, 0, NULL, NULL, NULL, NULL, '', 0), -- Anchoring Crystal
(14600140, 91704, 1460, 7534, 8290, '12', 0, 0, 0, -1, 0, 0, 554.01, 2130.51, 7.162, 5.814, 7200, 0, 0, 100, 0, NULL, NULL, NULL, NULL, '', 0), -- Anchoring Crystal
(14600141, 91704, 1460, 7534, 8290, '12', 0, 0, 0, -1, 0, 0, 545.857, 2112.22, 7.162, 5.814, 7200, 0, 0, 100, 0, NULL, NULL, NULL, NULL, '', 0), -- Anchoring Crystal
(14600142, 91704, 1460, 7534, 8290, '12', 0, 0, 0, -1, 0, 0, 591.658, 2047.27, 6.268, 5.893, 7200, 0, 0, 100, 0, NULL, NULL, NULL, NULL, '', 0), -- Anchoring Crystal
(14600143, 91704, 1460, 7534, 8290, '12', 0, 0, 0, -1, 0, 0, 575.116, 2064.89, 6.268, 5.893, 7200, 0, 0, 100, 0, NULL, NULL, NULL, NULL, '', 0), -- Anchoring Crystal
(14600144, 91704, 1460, 7534, 8290, '12', 0, 0, 0, -1, 0, 0, 568.433, 2046.01, 6.268, 5.893, 7200, 0, 0, 100, 0, NULL, NULL, NULL, NULL, '', 0), -- Anchoring Crystal
(14600145, 114863, 1460, 7534, 8290, '12', 0, 0, 0, -1, 0, 0, 579.72, 2052.76, 28.12, 3.05, 7200, 0, 0, 100, 0, NULL, NULL, NULL, NULL, '', 0), -- General Purpose Bunny JMF (Look 2 - Flying, Huge AOI)
(14600146, 114863, 1460, 7534, 8290, '12', 0, 0, 0, -1, 0, 0, 557.89, 2117.53, 28.72, 3.7, 7200, 0, 0, 100, 0, NULL, NULL, NULL, NULL, '', 0), -- General Purpose Bunny JMF (Look 2 - Flying, Huge AOI)
(14600147, 114863, 1460, 7534, 8290, '12', 0, 0, 0, -1, 0, 0, 504.49, 2155.45, 27.31, 4.38, 7200, 0, 0, 100, 0, NULL, NULL, NULL, NULL, '', 0), -- General Purpose Bunny JMF (Look 2 - Flying, Huge AOI)
(14600148, 72973, 1460, 7534, 8290, '12', 0, 0, 0, -1, 0, 0, 523.3, 2062.7, 1, 0, 7200, 12, 0, 100, 1, NULL, NULL, NULL, NULL, '', 0), -- General Purpose Bunny JMF (Look 2, Huge AOI)
(14600149, 72973, 1460, 7534, 8290, '12', 0, 0, 0, -1, 0, 0, 515.1, 2096.7, 1.2, 0, 7200, 12, 0, 100, 1, NULL, NULL, NULL, NULL, '', 0), -- General Purpose Bunny JMF (Look 2, Huge AOI)
(14600150, 72973, 1460, 7534, 8290, '12', 0, 0, 0, -1, 0, 0, 487, 2112.5, 2, 0, 7200, 12, 0, 100, 1, NULL, NULL, NULL, NULL, '', 0); -- General Purpose Bunny JMF (Look 2, Huge AOI)

INSERT INTO `creature_addon` (`guid`, `PathId`, `StandState`, `SheathState`, `emote`, `auras`) VALUES
(14600100, 0, 0, 1, 333, ''),
(14600101, 0, 0, 1, 333, ''),
(14600102, 0, 0, 1, 333, ''),
(14600103, 0, 0, 1, 333, ''),
(14600104, 0, 0, 1, 333, ''),
(14600105, 0, 0, 1, 333, ''),
(14600106, 0, 0, 1, 333, ''),
(14600107, 0, 0, 1, 333, ''),
(14600108, 0, 0, 1, 333, ''),
(14600109, 0, 0, 1, 333, ''),
(14600110, 0, 0, 1, 333, ''),
(14600111, 0, 0, 1, 333, ''),
(14600112, 0, 0, 1, 333, ''),
(14600113, 0, 0, 1, 333, ''),
(14600114, 0, 0, 1, 333, ''),
(14600115, 0, 0, 1, 333, ''),
(14600116, 0, 0, 1, 333, ''),
(14600117, 0, 0, 1, 333, ''),
(14600118, 0, 0, 1, 333, ''),
(14600119, 0, 0, 1, 333, ''),
(14600120, 0, 0, 1, 333, ''),
(14600121, 0, 0, 1, 333, ''),
(14600122, 0, 0, 1, 333, ''),
(14600123, 0, 0, 1, 333, ''),
(14600124, 0, 0, 1, 333, ''),
(14600125, 0, 0, 1, 333, ''),
(14600126, 0, 0, 1, 333, ''),
(14600127, 0, 0, 1, 333, ''),
(14600128, 0, 0, 1, 333, ''),
(14600129, 0, 0, 1, 333, ''),
(14600130, 0, 0, 1, 333, ''),
(14600131, 0, 0, 1, 333, ''),
(14600132, 0, 0, 1, 333, '');

INSERT INTO `spawn_group` (`groupId`, `spawnType`, `spawnId`) VALUES
(14601, 0, 14600100),
(14601, 0, 14600101),
(14601, 0, 14600102),
(14601, 0, 14600103),
(14601, 0, 14600104),
(14601, 0, 14600105),
(14601, 0, 14600106),
(14601, 0, 14600107),
(14601, 0, 14600108),
(14601, 0, 14600109),
(14601, 0, 14600110),
(14601, 0, 14600111),
(14601, 0, 14600112),
(14601, 0, 14600113),
(14601, 0, 14600114),
(14601, 0, 14600115),
(14601, 0, 14600116),
(14601, 0, 14600117),
(14601, 0, 14600118),
(14601, 0, 14600119),
(14601, 0, 14600120),
(14601, 0, 14600121),
(14601, 0, 14600122),
(14601, 0, 14600123),
(14601, 0, 14600124),
(14601, 0, 14600125),
(14601, 0, 14600126),
(14601, 0, 14600127),
(14601, 0, 14600128),
(14601, 0, 14600129),
(14601, 0, 14600130),
(14601, 0, 14600131),
(14601, 0, 14600132),
(14601, 0, 14600133),
(14601, 0, 14600134),
(14601, 0, 14600135),
(14601, 0, 14600136),
(14601, 0, 14600137),
(14601, 0, 14600138),
(14601, 0, 14600139),
(14601, 0, 14600140),
(14601, 0, 14600141),
(14601, 0, 14600142),
(14601, 0, 14600143),
(14601, 0, 14600144),
(14601, 0, 14600145),
(14601, 0, 14600146),
(14601, 0, 14600147),
(14601, 0, 14600148),
(14601, 0, 14600149),
(14601, 0, 14600150);

-- The spires themselves
UPDATE `gameobject` SET `position_x`=504.8, `position_y`=2156.3, `position_z`=4.3, `orientation`=4.4, `rotation2`=-0.815218, `rotation3`=0.579155 WHERE `guid`=14600140;
UPDATE `gameobject` SET `position_x`=558.2, `position_y`=2117.9, `position_z`=5.8, `orientation`=3.7, `rotation2`=-0.961411, `rotation3`=0.275118 WHERE `guid`=14600141;
UPDATE `gameobject` SET `position_x`=581.1, `position_y`=2052.9, `position_z`=5.0, `orientation`=3.1335, `rotation2`=-0.999992, `rotation3`=0.004 WHERE `guid`=14600142;

-- What the Felstalker Dreadhounds and the Fel Lords do in a fight. The sniff has one cast of each lord, so how
-- often they cast is taken from the lords of the Black City.
UPDATE `creature_template` SET `AIName`='SmartAI', `ScriptName`='' WHERE `entry` IN (90686, 91588, 109586, 109587);
DELETE FROM `smart_scripts` WHERE `source_type`=0 AND `entryorguid` IN (90686, 91588, 109586, 109587);
INSERT INTO `smart_scripts` (`entryorguid`, `source_type`, `id`, `link`, `Difficulties`, `event_type`, `event_phase_mask`, `event_chance`, `event_flags`, `event_param1`, `event_param2`, `event_param3`, `event_param4`, `event_param5`, `event_param_string`, `action_type`, `action_param1`, `action_param2`, `target_type`, `comment`) VALUES
(90686, 0, 0, 0, '', 4, 0, 100, 0, 0, 0, 0, 0, 0, '', 11, 131942, 0, 2, 'Felstalker Dreadhound - On Aggro - Cast Leaping Rush'),
(91588, 0, 0, 0, '', 0, 0, 100, 0, 4000, 8000, 7000, 11000, 0, '', 11, 218620, 0, 2, 'Fel Lord Kurduz - In Combat - Cast Fel Smash'),
(109586, 0, 0, 0, '', 0, 0, 100, 0, 4000, 8000, 7000, 11000, 0, '', 11, 218622, 0, 2, 'Fel Lord Rakkan - In Combat - Cast Fel Whirlwind'),
(109587, 0, 0, 0, '', 0, 0, 100, 0, 4000, 8000, 7000, 11000, 0, '', 11, 218621, 0, 2, 'Fel Lord Zardak - In Combat - Cast Fel Eruption');

-- Dread Commander Arganoth flies back and forth over the beach from the start, sixteen seconds each way, and
-- comes down when the last spire has fallen. He is there while the beach is stormed, so he can be seen then.
UPDATE `creature` SET `position_x`=552.1, `position_y`=2179.3, `position_z`=46.5, `orientation`=2.5, `equipment_id`=1 WHERE `guid`=14600200;
DELETE FROM `waypoint_path` WHERE `PathId`=14600200;
DELETE FROM `waypoint_path_node` WHERE `PathId`=14600200;
INSERT INTO `waypoint_path` (`PathId`, `MoveType`, `Flags`, `Velocity`, `Comment`) VALUES
(14600200, 1, 2, 9.5, 'Dread Commander Arganoth - over the beach');
INSERT INTO `waypoint_path_node` (`PathId`, `NodeId`, `PositionX`, `PositionY`, `PositionZ`, `Orientation`, `Delay`) VALUES
(14600200, 0, 517.568, 2205.12, 42.326, NULL, 0),
(14600200, 1, 613.179, 2085.18, 43.099, NULL, 0);

-- Jaina, Genn and those who land with them, on the sand before the ship. Those that fall are back after 30
-- seconds while the beach is fought over, in place of the reinforcements that keep landing.
UPDATE `creature` SET `position_x`=491.05, `position_y`=2046.83, `position_z`=0.91, `orientation`=0.768 WHERE `guid`=14601100;
UPDATE `creature` SET `position_x`=486.93, `position_y`=2052.26, `position_z`=0.91, `orientation`=0.448 WHERE `guid`=14601101;
DELETE FROM `creature_addon` WHERE `guid` IN (14601100, 14601101);
INSERT INTO `creature_addon` (`guid`, `SheathState`, `emote`, `auras`) VALUES
(14601100, 1, 333, ''),
(14601101, 1, 333, '');

DELETE FROM `creature` WHERE `guid` BETWEEN 14601200 AND 14601249;
DELETE FROM `creature_addon` WHERE `guid` BETWEEN 14601200 AND 14601249;
DELETE FROM `spawn_group` WHERE `spawnType`=0 AND `spawnId` BETWEEN 14601200 AND 14601249;
INSERT INTO `creature` (`guid`, `id`, `map`, `zoneId`, `areaId`, `spawnDifficulties`, `phaseUseFlags`, `PhaseId`, `PhaseGroup`, `terrainSwapMap`, `modelid`, `equipment_id`, `position_x`, `position_y`, `position_z`, `orientation`, `spawntimesecs`, `wander_distance`, `currentwaypoint`, `curHealthPct`, `MovementType`, `npcflag`, `unit_flags`, `unit_flags2`, `unit_flags3`, `ScriptName`, `VerifiedBuild`) VALUES
(14601200, 92586, 1460, 7534, 8290, '12', 0, 0, 0, -1, 0, 1, 470.797, 2055.27, 0.174, 1.163, 30, 0, 0, 100, 0, NULL, NULL, NULL, NULL, '', 0), -- Ironforge Cannoneer
(14601201, 114466, 1460, 7534, 8290, '12', 0, 0, 0, -1, 0, 1, 455.667, 2096.12, 0.847, 1.105, 30, 0, 0, 100, 0, NULL, NULL, NULL, NULL, '', 0), -- Darnassus Sentinel
(14601202, 92586, 1460, 7534, 8290, '12', 0, 0, 0, -1, 0, 1, 469.17, 2074.6, 0.908, 0.428, 30, 0, 0, 100, 0, NULL, NULL, NULL, NULL, '', 0), -- Ironforge Cannoneer
(14601203, 97496, 1460, 7534, 8290, '12', 0, 0, 0, -1, 0, 1, 465.986, 2077.33, 0.908, 0.816, 30, 0, 0, 100, 0, NULL, NULL, NULL, NULL, '', 0), -- Kirin Tor Battle-Mage
(14601204, 97486, 1460, 7534, 8290, '12', 0, 0, 0, -1, 0, 0, 461.106, 2084.43, 0.908, 0.805, 30, 0, 0, 100, 0, NULL, NULL, NULL, NULL, '', 0), -- Gilnean Royal Guard
(14601205, 92586, 1460, 7534, 8290, '12', 0, 0, 0, -1, 0, 1, 486.974, 2028.1, 0.174, 0.069, 30, 0, 0, 100, 0, NULL, NULL, NULL, NULL, '', 0), -- Ironforge Cannoneer
(14601206, 101056, 1460, 7534, 8290, '12', 0, 0, 0, -1, 0, 0, 484.351, 2055.32, 0.825, 0.719, 30, 0, 0, 100, 0, NULL, NULL, NULL, NULL, '', 0), -- Gilnean Royal Guard
(14601207, 101057, 1460, 7534, 8290, '12', 0, 0, 0, -1, 0, 0, 484.42, 2049.14, 0.825, 0.298, 30, 0, 0, 100, 0, NULL, NULL, NULL, NULL, '', 0), -- Gilnean Royal Guard
(14601208, 110627, 1460, 7534, 8290, '12', 0, 0, 0, -1, 0, 0, 486.279, 2048.31, 0.825, 0.196, 30, 0, 0, 100, 0, NULL, NULL, NULL, NULL, '', 0), -- Gilnean Druid
(14601209, 110627, 1460, 7534, 8290, '12', 0, 0, 0, -1, 0, 0, 482.964, 2051.73, 0.825, 0.558, 30, 0, 0, 100, 0, NULL, NULL, NULL, NULL, '', 0), -- Gilnean Druid
(14601210, 93219, 1460, 7534, 8290, '12', 0, 0, 0, -1, 0, 0, 481.09, 2058.77, 0.908, 0.718, 30, 0, 0, 100, 0, NULL, NULL, NULL, NULL, '', 0), -- Gilnean Royal Guard
(14601211, 110630, 1460, 7534, 8290, '12', 0, 0, 0, -1, 0, 1, 491.705, 2042.89, 0.825, 0.515, 30, 0, 0, 100, 0, NULL, NULL, NULL, NULL, '', 0), -- Kirin Tor Battle-Mage
(14601212, 91353, 1460, 7534, 8290, '12', 0, 0, 0, -1, 0, 1, 477.003, 2065.39, 0.908, 0.419, 30, 0, 0, 100, 0, NULL, NULL, NULL, NULL, '', 0), -- Kirin Tor Battle-Mage
(14601213, 110630, 1460, 7534, 8290, '12', 0, 0, 0, -1, 0, 1, 489.695, 2050.6, 0.825, 0.984, 30, 0, 0, 100, 0, NULL, NULL, NULL, NULL, '', 0), -- Kirin Tor Battle-Mage
(14601214, 91353, 1460, 7534, 8290, '12', 0, 0, 0, -1, 0, 1, 494.259, 2040.12, 0.908, 0.526, 30, 0, 0, 100, 0, NULL, NULL, NULL, NULL, '', 0), -- Kirin Tor Battle-Mage
(14601215, 114466, 1460, 7534, 8290, '12', 0, 0, 0, -1, 0, 1, 473.582, 2068.87, 0.908, 1.008, 30, 0, 0, 100, 0, NULL, NULL, NULL, NULL, '', 0), -- Darnassus Sentinel
(14601216, 110629, 1460, 7534, 8290, '12', 0, 0, 0, -1, 0, 1, 493.432, 2043.62, 0.825, 0.501, 30, 0, 0, 100, 0, NULL, NULL, NULL, NULL, '', 0), -- Kirin Tor Battle-Mage
(14601217, 110629, 1460, 7534, 8290, '12', 0, 0, 0, -1, 0, 1, 492.248, 2050.65, 0.825, 0.871, 30, 0, 0, 100, 0, NULL, NULL, NULL, NULL, '', 0), -- Kirin Tor Battle-Mage
(14601218, 114466, 1460, 7534, 8290, '12', 0, 0, 0, -1, 0, 1, 483.766, 2064.77, 0.908, 0.744, 30, 0, 0, 100, 0, NULL, NULL, NULL, NULL, '', 0), -- Darnassus Sentinel
(14601219, 93219, 1460, 7534, 8290, '12', 0, 0, 0, -1, 0, 0, 488.54, 2059.29, 0.908, 0.779, 30, 0, 0, 100, 0, NULL, NULL, NULL, NULL, '', 0), -- Gilnean Royal Guard
(14601220, 97486, 1460, 7534, 8290, '12', 0, 0, 0, -1, 0, 0, 500.392, 2037.16, 0.848, 0.583, 30, 0, 0, 100, 0, NULL, NULL, NULL, NULL, '', 0), -- Gilnean Royal Guard
(14601221, 97496, 1460, 7534, 8290, '12', 0, 0, 0, -1, 0, 1, 498.26, 2048.2, 0.908, 0.506, 30, 0, 0, 100, 0, NULL, NULL, NULL, NULL, '', 0), -- Kirin Tor Battle-Mage
(14601222, 114466, 1460, 7534, 8290, '12', 0, 0, 0, -1, 0, 1, 502.54, 2042.38, 0.908, 0.528, 30, 0, 0, 100, 0, NULL, NULL, NULL, NULL, '', 0), -- Darnassus Sentinel
(14601223, 92586, 1460, 7534, 8290, '12', 0, 0, 0, -1, 0, 1, 508.561, 2030.08, 0.174, 0.567, 30, 0, 0, 100, 0, NULL, NULL, NULL, NULL, '', 0); -- Ironforge Cannoneer

INSERT INTO `creature_addon` (`guid`, `PathId`, `StandState`, `SheathState`, `emote`, `auras`) VALUES
(14601200, 0, 0, 1, 0, ''),
(14601201, 0, 0, 1, 333, ''),
(14601202, 0, 0, 1, 0, ''),
(14601203, 0, 0, 1, 333, ''),
(14601204, 0, 0, 1, 333, ''),
(14601205, 0, 0, 1, 0, ''),
(14601206, 0, 0, 1, 0, ''),
(14601207, 0, 0, 1, 0, ''),
(14601208, 0, 0, 1, 0, ''),
(14601209, 0, 0, 1, 0, ''),
(14601210, 0, 0, 1, 333, ''),
(14601211, 0, 0, 1, 0, ''),
(14601212, 0, 0, 1, 333, ''),
(14601213, 0, 0, 1, 0, ''),
(14601214, 0, 0, 1, 333, ''),
(14601215, 0, 0, 1, 333, ''),
(14601216, 0, 0, 1, 0, ''),
(14601217, 0, 0, 1, 0, ''),
(14601218, 0, 0, 1, 333, ''),
(14601219, 0, 0, 1, 333, ''),
(14601220, 0, 0, 1, 333, ''),
(14601221, 0, 0, 1, 333, ''),
(14601222, 0, 0, 1, 333, ''),
(14601223, 0, 0, 1, 0, '');

INSERT INTO `spawn_group` (`groupId`, `spawnType`, `spawnId`) VALUES
(14612, 0, 14601200),
(14612, 0, 14601201),
(14612, 0, 14601202),
(14612, 0, 14601203),
(14612, 0, 14601204),
(14612, 0, 14601205),
(14612, 0, 14601206),
(14612, 0, 14601207),
(14612, 0, 14601208),
(14612, 0, 14601209),
(14612, 0, 14601210),
(14612, 0, 14601211),
(14612, 0, 14601212),
(14612, 0, 14601213),
(14612, 0, 14601214),
(14612, 0, 14601215),
(14612, 0, 14601216),
(14612, 0, 14601217),
(14612, 0, 14601218),
(14612, 0, 14601219),
(14612, 0, 14601220),
(14612, 0, 14601221),
(14612, 0, 14601222),
(14612, 0, 14601223);

-- What else is on the beach: the cannons, two Alliance Priests, the crew of the beached ship, who throw water on
-- its fires, and the dead with their gryphons. They stay.
DELETE FROM `spawn_group_template` WHERE `groupId` IN (14618);
INSERT INTO `spawn_group_template` (`groupId`, `groupName`, `groupFlags`) VALUES
(14618, 'Broken Shore Scenario - The Beach (Alliance)', 4);

DELETE FROM `creature` WHERE `guid` BETWEEN 14600160 AND 14600199;
DELETE FROM `creature_addon` WHERE `guid` BETWEEN 14600160 AND 14600199;
DELETE FROM `spawn_group` WHERE `spawnType`=0 AND `spawnId` BETWEEN 14600160 AND 14600199;
INSERT INTO `creature` (`guid`, `id`, `map`, `zoneId`, `areaId`, `spawnDifficulties`, `phaseUseFlags`, `PhaseId`, `PhaseGroup`, `terrainSwapMap`, `modelid`, `equipment_id`, `position_x`, `position_y`, `position_z`, `orientation`, `spawntimesecs`, `wander_distance`, `currentwaypoint`, `curHealthPct`, `MovementType`, `npcflag`, `unit_flags`, `unit_flags2`, `unit_flags3`, `ScriptName`, `VerifiedBuild`) VALUES
(14600160, 92061, 1460, 7534, 8290, '12', 0, 0, 0, -1, 0, 0, 473.547, 2058.41, 0.174, 0.559, 7200, 0, 0, 100, 0, NULL, NULL, NULL, NULL, '', 0), -- Cannon
(14600161, 108921, 1460, 7534, 8290, '12', 0, 0, 0, -1, 0, 0, 445.795, 2015.62, 4.451, 5.826, 7200, 0, 0, 100, 0, NULL, NULL, NULL, NULL, '', 0), -- Deck Hand
(14600162, 101084, 1460, 7534, 8290, '12', 0, 0, 0, -1, 0, 0, 437.13, 2037.24, 4.75, 1.838, 7200, 0, 0, 100, 0, NULL, NULL, NULL, NULL, '', 0), -- Captain Angelica
(14600163, 92061, 1460, 7534, 8290, '12', 0, 0, 0, -1, 0, 0, 491.036, 2030.14, 0.174, 0.432, 7200, 0, 0, 100, 0, NULL, NULL, NULL, NULL, '', 0), -- Cannon
(14600164, 108921, 1460, 7534, 8290, '12', 0, 0, 0, -1, 0, 0, 444.036, 2037.93, 4.484, 4.539, 7200, 0, 0, 100, 0, NULL, NULL, NULL, NULL, '', 0), -- Deck Hand
(14600165, 108921, 1460, 7534, 8290, '12', 0, 0, 0, -1, 0, 0, 434.825, 2024.55, 4.348, 5.212, 7200, 0, 0, 100, 0, NULL, NULL, NULL, NULL, '', 0), -- Deck Hand
(14600166, 108921, 1460, 7534, 8290, '12', 0, 0, 0, -1, 0, 0, 453.512, 2013.86, 4.255, 2.467, 7200, 0, 0, 100, 0, NULL, NULL, NULL, NULL, '', 0), -- Deck Hand
(14600167, 101086, 1460, 7534, 8290, '12', 0, 0, 0, -1, 0, 0, 456.123, 1997.34, 10.716, 4.67, 7200, 0, 0, 100, 0, NULL, NULL, NULL, NULL, '', 0), -- First Mate Tidesong
(14600168, 92074, 1460, 7534, 8290, '12', 0, 0, 0, -1, 0, 1, 445.128, 2071.15, 0.237, 1.361, 7200, 0, 0, 100, 0, NULL, 768, NULL, NULL, 'npc_broken_shore_scenery', 0), -- Alliance Priest
(14600169, 92074, 1460, 7534, 8290, '12', 0, 0, 0, -1, 0, 1, 441.087, 2079.91, 0.204, 5.403, 7200, 0, 0, 100, 0, NULL, 768, NULL, NULL, 'npc_broken_shore_scenery', 0), -- Alliance Priest
(14600170, 92061, 1460, 7534, 8290, '12', 0, 0, 0, -1, 0, 0, 472.727, 2074.84, 0.908, 0.652, 7200, 0, 0, 100, 0, NULL, NULL, NULL, NULL, '', 0), -- Cannon
(14600171, 92061, 1460, 7534, 8290, '12', 0, 0, 0, -1, 0, 0, 511.431, 2033.44, 0.174, 0.433, 7200, 0, 0, 100, 0, NULL, NULL, NULL, NULL, '', 0), -- Cannon
(14600172, 92061, 1460, 7534, 8290, '12', 0, 0, 0, -1, 0, 0, 462.196, 2093.99, 0.886, 0.968, 7200, 0, 0, 100, 0, NULL, NULL, NULL, NULL, '', 0), -- Cannon
(14600173, 108921, 1460, 7534, 8290, '12', 0, 0, 0, -1, 0, 0, 442.779, 2034.25, 4.481, 6.036, 7200, 0, 0, 100, 0, NULL, 768, 2049, 8192, 'npc_broken_shore_scenery', 0), -- Deck Hand
(14600174, 92586, 1460, 7534, 8290, '12', 0, 0, 0, -1, 0, 1, 505.274, 2060.49, 0.908, 0.223, 7200, 0, 0, 100, 0, NULL, 768, 2049, 8192, 'npc_broken_shore_scenery', 0), -- Ironforge Cannoneer
(14600175, 97486, 1460, 7534, 8290, '12', 0, 0, 0, -1, 0, 0, 492.323, 2079.52, 0.908, 0.392, 7200, 0, 0, 100, 0, NULL, 768, 2049, 8192, 'npc_broken_shore_scenery', 0), -- Gilnean Royal Guard
(14600176, 91353, 1460, 7534, 8290, '12', 0, 0, 0, -1, 0, 1, 520.79, 2050.35, 0.913, 0.218, 7200, 0, 0, 100, 0, NULL, 768, 2049, 8192, 'npc_broken_shore_scenery', 0), -- Kirin Tor Battle-Mage
(14600177, 97486, 1460, 7534, 8290, '12', 0, 0, 0, -1, 0, 0, 492.642, 2090.3, 0.908, 1.544, 7200, 0, 0, 100, 0, NULL, 768, 2049, 8192, 'npc_broken_shore_scenery', 0), -- Gilnean Royal Guard
(14600178, 108990, 1460, 7534, 8290, '12', 0, 0, 0, -1, 0, 0, 507.779, 2076.46, 0.92, 1.31, 7200, 0, 0, 100, 0, NULL, 768, 2049, 8192, 'npc_broken_shore_scenery', 0), -- Stormwind Gryphon
(14600179, 108990, 1460, 7534, 8290, '12', 0, 0, 0, -1, 0, 0, 528.361, 2043.76, 0.915, 0.211, 7200, 0, 0, 100, 0, NULL, 768, 2049, 8192, 'npc_broken_shore_scenery', 0), -- Stormwind Gryphon
(14600180, 101057, 1460, 7534, 8290, '12', 0, 0, 0, -1, 0, 0, 520.71, 2076.59, 0.94, 1.107, 7200, 0, 0, 100, 0, NULL, 768, 2049, 8192, 'npc_broken_shore_scenery', 0), -- Gilnean Royal Guard
(14600181, 92586, 1460, 7534, 8290, '12', 0, 0, 0, -1, 0, 1, 510.028, 2090.85, 0.941, 0.168, 7200, 0, 0, 100, 0, NULL, 768, 2049, 8192, 'npc_broken_shore_scenery', 0), -- Ironforge Cannoneer
(14600182, 91353, 1460, 7534, 8290, '12', 0, 0, 0, -1, 0, 1, 485.571, 2110.28, 2.02, 1.463, 7200, 0, 0, 100, 0, NULL, 768, 2049, 8192, 'npc_broken_shore_scenery', 0), -- Kirin Tor Battle-Mage
(14600183, 93219, 1460, 7534, 8290, '12', 0, 0, 0, -1, 0, 0, 468.976, 2122.08, 3.085, 0.58, 7200, 0, 0, 100, 0, NULL, 768, 2049, 8192, 'npc_broken_shore_scenery', 0), -- Gilnean Royal Guard
(14600184, 108990, 1460, 7534, 8290, '12', 0, 0, 0, -1, 0, 0, 497.021, 2111.64, 2.057, 1.485, 7200, 0, 0, 100, 0, NULL, 768, 2049, 8192, 'npc_broken_shore_scenery', 0), -- Stormwind Gryphon
(14600185, 108990, 1460, 7534, 8290, '12', 0, 0, 0, -1, 0, 0, 472.481, 2154.25, 4.663, 6.223, 7200, 0, 0, 100, 0, NULL, 768, 2049, 8192, 'npc_broken_shore_scenery', 0), -- Stormwind Gryphon
(14600186, 108990, 1460, 7534, 8290, '12', 0, 0, 0, -1, 0, 0, 526.594, 2134.88, 4.359, 3.369, 7200, 0, 0, 100, 0, NULL, 768, 2049, 8192, 'npc_broken_shore_scenery', 0), -- Stormwind Gryphon
(14600187, 108990, 1460, 7534, 8290, '12', 0, 0, 0, -1, 0, 0, 562.526, 2092, 5.938, 4.078, 7200, 0, 0, 100, 0, NULL, 768, 2049, 8192, 'npc_broken_shore_scenery', 0), -- Stormwind Gryphon
(14600188, 108990, 1460, 7534, 8290, '12', 0, 0, 0, -1, 0, 0, 648.986, 2042.68, 25.849, 0.45, 7200, 0, 0, 100, 0, NULL, 768, 2049, 8192, 'npc_broken_shore_scenery', 0), -- Stormwind Gryphon
(14600189, 108990, 1460, 7534, 8290, '12', 0, 0, 0, -1, 0, 0, 669.465, 2084.38, 39.509, 6.068, 7200, 0, 0, 100, 0, NULL, 768, 2049, 8192, 'npc_broken_shore_scenery', 0); -- Stormwind Gryphon

INSERT INTO `creature_addon` (`guid`, `PathId`, `StandState`, `SheathState`, `emote`, `auras`) VALUES
(14600160, 0, 0, 1, 0, ''),
(14600161, 0, 8, 1, 0, ''),
(14600162, 0, 0, 1, 333, ''),
(14600163, 0, 0, 1, 0, ''),
(14600164, 0, 0, 1, 431, ''),
(14600165, 0, 0, 1, 0, ''),
(14600166, 0, 0, 1, 431, ''),
(14600167, 0, 0, 1, 333, ''),
(14600168, 0, 0, 1, 0, ''),
(14600169, 0, 0, 1, 0, ''),
(14600170, 0, 0, 1, 0, ''),
(14600171, 0, 0, 1, 0, ''),
(14600172, 0, 0, 1, 0, ''),
(14600173, 0, 0, 1, 0, '186571'),
(14600174, 0, 0, 1, 0, '186571'),
(14600175, 0, 0, 1, 0, '186571'),
(14600176, 0, 0, 1, 0, '186571'),
(14600177, 0, 0, 1, 0, '186571'),
(14600178, 0, 0, 1, 0, '186571'),
(14600179, 0, 0, 1, 0, '186571'),
(14600180, 0, 0, 1, 0, '186571'),
(14600181, 0, 0, 1, 0, '186571'),
(14600182, 0, 0, 1, 0, '186571'),
(14600183, 0, 0, 1, 0, '186571'),
(14600184, 0, 0, 1, 0, '186571'),
(14600185, 0, 0, 1, 0, '186571'),
(14600186, 0, 0, 1, 0, '186571'),
(14600187, 0, 0, 1, 0, '186571'),
(14600188, 0, 0, 1, 0, '186571'),
(14600189, 0, 0, 1, 0, '186571');

INSERT INTO `spawn_group` (`groupId`, `spawnType`, `spawnId`) VALUES
(14618, 0, 14600160),
(14618, 0, 14600161),
(14618, 0, 14600162),
(14618, 0, 14600163),
(14618, 0, 14600164),
(14618, 0, 14600165),
(14618, 0, 14600166),
(14618, 0, 14600167),
(14618, 0, 14600168),
(14618, 0, 14600169),
(14618, 0, 14600170),
(14618, 0, 14600171),
(14618, 0, 14600172),
(14618, 0, 14600173),
(14618, 0, 14600174),
(14618, 0, 14600175),
(14618, 0, 14600176),
(14618, 0, 14600177),
(14618, 0, 14600178),
(14618, 0, 14600179),
(14618, 0, 14600180),
(14618, 0, 14600181),
(14618, 0, 14600182),
(14618, 0, 14600183),
(14618, 0, 14600184),
(14618, 0, 14600185),
(14618, 0, 14600186),
(14618, 0, 14600187),
(14618, 0, 14600188),
(14618, 0, 14600189);

-- The crew's work on the fires. How often is from the sniff.
UPDATE `creature_template` SET `AIName`='SmartAI', `ScriptName`='' WHERE `entry` IN (101084, 101086);
DELETE FROM `smart_scripts` WHERE `source_type`=0 AND `entryorguid` IN (101084, 101086);
INSERT INTO `smart_scripts` (`entryorguid`, `source_type`, `id`, `link`, `Difficulties`, `event_type`, `event_phase_mask`, `event_chance`, `event_flags`, `event_param1`, `event_param2`, `event_param3`, `event_param4`, `event_param5`, `event_param_string`, `action_type`, `action_param1`, `action_param2`, `target_type`, `comment`) VALUES
(101084, 0, 0, 0, '', 1, 0, 100, 0, 1000, 3000, 2400, 3600, 0, '', 11, 217784, 0, 1, 'Captain Angelica - On Update - Cast Throw Water Bucket'),
(101086, 0, 0, 0, '', 1, 0, 100, 0, 1000, 3000, 2400, 3600, 0, '', 11, 217784, 0, 1, 'First Mate Tidesong - On Update - Cast Throw Water Bucket');

-- The Alliance Battleship that ran aground, and the fel fires on it
DELETE FROM `gameobject` WHERE `guid` BETWEEN 14600160 AND 14600165;
DELETE FROM `spawn_group` WHERE `spawnType`=1 AND `spawnId` BETWEEN 14600160 AND 14600165;
INSERT INTO `gameobject` (`guid`, `id`, `map`, `zoneId`, `areaId`, `spawnDifficulties`, `position_x`, `position_y`, `position_z`, `orientation`, `rotation0`, `rotation1`, `rotation2`, `rotation3`, `spawntimesecs`, `animprogress`, `state`, `VerifiedBuild`) VALUES
(14600160, 251604, 1460, 7534, 8290, '12', 440.5, 2024.9, -0.8, 5.185, 0.0, 0.0, -0.521976, 0.85296, 7200, 255, 1, 0), -- Alliance Battleship
(14600161, 251426, 1460, 7534, 8290, '12', 430.8, 2039.1, 10.6, 0, 0.016997, 0.008998, 0.0, 0.999815, 7200, 255, 1, 0), -- Fel Fire
(14600162, 251426, 1460, 7534, 8290, '12', 435.4, 2040.3, 4.8, 0, 0.016997, 0.008998, 0.0, 0.999815, 7200, 255, 1, 0), -- Fel Fire
(14600163, 251426, 1460, 7534, 8290, '12', 445.4, 2011.1, 6.5, 0, 0.016997, 0.008998, 0.0, 0.999815, 7200, 255, 1, 0), -- Fel Fire
(14600164, 251426, 1460, 7534, 8290, '12', 455.5, 1994.8, 10.4, 0, 0.016997, 0.008998, 0.0, 0.999815, 7200, 255, 1, 0), -- Fel Fire
(14600165, 251426, 1460, 7534, 8290, '12', 457.7, 2012.8, 5, 0, 0.016997, 0.008998, 0.0, 0.999815, 7200, 255, 1, 0); -- Fel Fire

INSERT INTO `spawn_group` (`groupId`, `spawnType`, `spawnId`) VALUES
(14618, 1, 14600160),
(14618, 1, 14600161),
(14618, 1, 14600162),
(14618, 1, 14600163),
(14618, 1, 14600164),
(14618, 1, 14600165);

-- Whom the beams and the cannons' shots hit is up to the scripts
DELETE FROM `spell_script_names` WHERE `spell_id` IN (192664, 183623, 182643);
INSERT INTO `spell_script_names` (`spell_id`, `ScriptName`) VALUES
(183623, 'spell_broken_shore_felsoul_inferno'),
(182643, 'spell_broken_shore_cannonball');
