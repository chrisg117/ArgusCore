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

-- Broken Shore scenario (map 1460), Alliance side: the way to King Varian Wrynn and the demons' portal, as in a retail sniff (12.1.7.71586). It is one
-- run, of a later version than this server's: what is here was checked against the client data of 7.3.5.

DELETE FROM `conversation_template` WHERE `Id` IN (960, 1042, 1043);
DELETE FROM `conversation_actors` WHERE `ConversationId` IN (960, 1042, 1043);
DELETE FROM `conversation_line_template` WHERE `Id` IN (2380, 2381, 2550, 2549, 2548, 2551, 2552, 2553);
INSERT INTO `conversation_template` (`Id`, `FirstLineID`, `LastLineEndTime`, `Flags`, `ScriptName`, `VerifiedBuild`) VALUES
(960, 2380, 3096, 4, '', 0),
(1042, 2550, 21499, 4, '', 0),
(1043, 2553, 2431, 4, '', 0);

INSERT INTO `conversation_actors` (`ConversationId`, `ConversationActorId`, `ConversationActorGuid`, `Idx`, `CreatureId`, `CreatureDisplayInfoId`, `NoActorObject`, `ActivePlayerObject`, `VerifiedBuild`) VALUES
(960, 47538, 14601100, 0, 0, 0, 0, 0, 0), -- Lady Jaina Proudmoore
(960, 47327, 14601101, 1, 0, 0, 0, 0, 0), -- Genn Greymane
(1042, 47730, 14600300, 0, 0, 0, 0, 0, 0), -- King Varian Wrynn
(1042, 47327, 14601101, 1, 0, 0, 0, 0, 0), -- Genn Greymane
(1042, 47533, 14600301, 2, 0, 0, 0, 0, 0), -- Gelbin Mekkatorque
(1042, 47538, 14601100, 3, 0, 0, 0, 0, 0), -- Lady Jaina Proudmoore
(1043, 47538, 14601100, 0, 0, 0, 0, 0, 0); -- Lady Jaina Proudmoore

INSERT INTO `conversation_line_template` (`Id`, `StartTime`, `UiCameraID`, `ActorIdx`, `Flags`, `VerifiedBuild`) VALUES
(2380, 0, 0, 0, 0, 0),
(2381, 1820, 0, 1, 0, 0),
(2550, 0, 0, 0, 0, 0),
(2549, 4596, 0, 1, 0, 0),
(2548, 6872, 0, 2, 0, 0),
(2551, 10025, 0, 3, 0, 0),
(2552, 15258, 0, 0, 0, 0),
(2553, 0, 0, 0, 0, 0);

DELETE FROM `creature_text` WHERE `CreatureID`=90714 AND `GroupID` IN (9, 10, 11);
DELETE FROM `creature_text` WHERE `CreatureID`=90717 AND `GroupID` IN (10, 11);
DELETE FROM `creature_text` WHERE `CreatureID`=90713 AND `GroupID` IN (0, 1, 2);

-- What those with Varian carry
DELETE FROM `creature_equip_template` WHERE `ID`=1 AND `CreatureID` IN (91949, 92122, 92564, 94209, 97503, 110631, 110632, 110633, 110634);
INSERT INTO `creature_equip_template` (`CreatureID`, `ID`, `ItemID1`, `ItemID2`, `ItemID3`, `VerifiedBuild`) VALUES
(91949, 1, 0, 0, 59367, 0), -- Gnomeregan Tinkerer
(92122, 1, 0, 0, 59367, 0), -- Gnomeregan Tinkerer
(92564, 1, 128519, 0, 0, 0), -- Mo'arg Painbringer
(94209, 1, 1899, 117413, 0, 0), -- Stormwind Knight
(97503, 1, 1899, 117413, 0, 0), -- Stormwind Knight
(110631, 1, 0, 0, 59367, 0), -- Gnomeregan Tinkerer
(110632, 1, 0, 0, 59367, 0), -- Gnomeregan Tinkerer
(110633, 1, 1899, 117413, 0, 0), -- Stormwind Knight
(110634, 1, 1899, 117413, 0, 0); -- Stormwind Knight

-- Varian's forces: Stormwind Knights, Stormwind Priests, Gnomeregan Tinkerers and Vindicators. They fight as the others do.
UPDATE `creature_template` SET `faction`=2879, `AIName`='', `ScriptName`='npc_broken_shore_alliance_soldier' WHERE `entry` IN (94209, 97503, 110628, 110631, 110632, 110633, 110634, 114469);
UPDATE `creature_template_difficulty` SET `MinLevel`=98, `MaxLevel`=110, `LevelScalingMin`=98, `LevelScalingMax`=110 WHERE `DifficultyID`=0 AND `Entry` IN (94209, 97503, 110628, 110631, 110632, 110633, 110634, 114469);
UPDATE `creature_template` SET `faction`=2879, `AIName`='', `ScriptName`='npc_broken_shore_alliance_soldier' WHERE `entry` IN (91949, 92122);

-- What a Command Ship does it does as a creature of the players' level. At level 1 it would miss them.
UPDATE `creature_template` SET `faction`=35, `AIName`='', `ScriptName`='npc_broken_shore_command_ship', `unit_flags`=33554432 WHERE `entry` IN (101103);
UPDATE `creature_template_difficulty` SET `MinLevel`=110, `MaxLevel`=110 WHERE `DifficultyID`=0 AND `Entry`=101103;

DELETE FROM `spawn_group_template` WHERE `groupId` IN (14619, 14620);
INSERT INTO `spawn_group_template` (`groupId`, `groupName`, `groupFlags`) VALUES
(14619, 'Broken Shore Scenario - Varian''s Camp, for show (Alliance)', 4),
(14620, 'Broken Shore Scenario - Command Ship (Alliance)', 4);

-- Gelbin Mekkatorque and the forces with Varian, who stand where they fight what comes out of the portal; two
-- Alliance Priests and the dead, which are for show; and the Command Ship that fires the Hellfire Cannons
DELETE FROM `creature` WHERE `guid` BETWEEN 14600301 AND 14600399;
DELETE FROM `creature_addon` WHERE `guid` BETWEEN 14600301 AND 14600399;
DELETE FROM `spawn_group` WHERE `spawnType`=0 AND `spawnId` BETWEEN 14600301 AND 14600399;
INSERT INTO `creature` (`guid`, `id`, `map`, `zoneId`, `areaId`, `spawnDifficulties`, `phaseUseFlags`, `PhaseId`, `PhaseGroup`, `terrainSwapMap`, `modelid`, `equipment_id`, `position_x`, `position_y`, `position_z`, `orientation`, `spawntimesecs`, `wander_distance`, `currentwaypoint`, `curHealthPct`, `MovementType`, `npcflag`, `unit_flags`, `unit_flags2`, `unit_flags3`, `ScriptName`, `VerifiedBuild`) VALUES
(14600301, 90716, 1460, 7534, 8290, '12', 0, 0, 0, -1, 0, 0, 1119.4, 2489.6, 39.9, 5.8, 7200, 0, 0, 100, 0, NULL, NULL, NULL, NULL, '', 0), -- Gelbin Mekkatorque
(14600302, 110631, 1460, 7534, 8290, '12', 0, 0, 0, -1, 0, 1, 1120.9, 2473.15, 37.058, 6.075, 7200, 0, 0, 100, 0, NULL, NULL, NULL, NULL, '', 0), -- Gnomeregan Tinkerer
(14600303, 110631, 1460, 7534, 8290, '12', 0, 0, 0, -1, 0, 1, 1113.66, 2472.29, 37.115, 5.861, 7200, 0, 0, 100, 0, NULL, NULL, NULL, NULL, '', 0), -- Gnomeregan Tinkerer
(14600304, 110632, 1460, 7534, 8290, '12', 0, 0, 0, -1, 0, 1, 1117.06, 2475.06, 37.397, 6.154, 7200, 0, 0, 100, 0, NULL, NULL, NULL, NULL, '', 0), -- Gnomeregan Tinkerer
(14600305, 110632, 1460, 7534, 8290, '12', 0, 0, 0, -1, 0, 1, 1121.47, 2471.11, 36.803, 5.972, 7200, 0, 0, 100, 0, NULL, NULL, NULL, NULL, '', 0), -- Gnomeregan Tinkerer
(14600306, 92122, 1460, 7534, 8290, '12', 0, 0, 0, -1, 0, 1, 1115.24, 2463.97, 36.528, 5.901, 7200, 0, 0, 100, 0, NULL, NULL, NULL, NULL, '', 0), -- Gnomeregan Tinkerer
(14600307, 114469, 1460, 7534, 8290, '12', 0, 0, 0, -1, 0, 0, 1122.79, 2466.36, 36.448, 5.844, 7200, 0, 0, 100, 0, NULL, NULL, NULL, NULL, '', 0), -- Exodar Vindicator
(14600308, 91949, 1460, 7534, 8290, '12', 0, 0, 0, -1, 0, 1, 1117.3, 2477.97, 37.859, 5.718, 7200, 0, 0, 100, 0, NULL, NULL, NULL, NULL, '', 0), -- Gnomeregan Tinkerer
(14600309, 114469, 1460, 7534, 8290, '12', 0, 0, 0, -1, 0, 0, 1125.93, 2471.69, 36.652, 5.577, 7200, 0, 0, 100, 0, NULL, NULL, NULL, NULL, '', 0), -- Exodar Vindicator
(14600310, 97503, 1460, 7534, 8290, '12', 0, 0, 0, -1, 0, 1, 1128.48, 2489.09, 39.388, 5.794, 7200, 0, 0, 100, 0, NULL, NULL, NULL, NULL, '', 0), -- Stormwind Knight
(14600311, 94209, 1460, 7534, 8290, '12', 0, 0, 0, -1, 0, 1, 1126.68, 2475.94, 37.075, 5.798, 7200, 0, 0, 100, 0, NULL, NULL, NULL, NULL, '', 0), -- Stormwind Knight
(14600312, 114469, 1460, 7534, 8290, '12', 0, 0, 0, -1, 0, 0, 1131.87, 2483.49, 37.642, 5.857, 7200, 0, 0, 100, 0, NULL, NULL, NULL, NULL, '', 0), -- Exodar Vindicator
(14600313, 114469, 1460, 7534, 8290, '12', 0, 0, 0, -1, 0, 0, 1129.47, 2478.69, 37.198, 5.642, 7200, 0, 0, 100, 0, NULL, NULL, NULL, NULL, '', 0), -- Exodar Vindicator
(14600314, 110633, 1460, 7534, 8290, '12', 0, 0, 0, -1, 0, 1, 1123.93, 2486.05, 38.911, 5.928, 7200, 0, 0, 100, 0, NULL, NULL, NULL, NULL, '', 0), -- Stormwind Knight
(14600315, 110634, 1460, 7534, 8290, '12', 0, 0, 0, -1, 0, 1, 1117.53, 2486.93, 39.067, 5.82, 7200, 0, 0, 100, 0, NULL, NULL, NULL, NULL, '', 0), -- Stormwind Knight
(14600316, 110628, 1460, 7534, 8290, '12', 0, 0, 0, -1, 0, 0, 1116.61, 2482.89, 38.531, 5.496, 7200, 0, 0, 100, 0, NULL, NULL, NULL, NULL, '', 0), -- Stormwind Priest
(14600317, 110628, 1460, 7534, 8290, '12', 0, 0, 0, -1, 0, 0, 1122.46, 2480.72, 38.002, 5.64, 7200, 0, 0, 100, 0, NULL, NULL, NULL, NULL, '', 0), -- Stormwind Priest
(14600340, 97503, 1460, 7534, 8290, '12', 0, 0, 0, -1, 0, 1, 1128.1, 2455.79, 36.002, 5.717, 7200, 0, 0, 100, 0, NULL, 768, 2049, 8192, 'npc_broken_shore_scenery', 0), -- Stormwind Knight
(14600341, 92074, 1460, 7534, 8290, '12', 0, 0, 0, -1, 0, 1, 1117.4, 2504.59, 42.122, 0.296, 7200, 0, 0, 100, 0, NULL, 768, NULL, NULL, 'npc_broken_shore_scenery', 0), -- Alliance Priest
(14600342, 94209, 1460, 7534, 8290, '12', 0, 0, 0, -1, 0, 1, 1137.03, 2472.63, 35.591, 6.007, 7200, 0, 0, 100, 0, NULL, 768, 2049, 8192, 'npc_broken_shore_scenery', 0), -- Stormwind Knight
(14600343, 97503, 1460, 7534, 8290, '12', 0, 0, 0, -1, 0, 1, 1134.54, 2463.28, 35.201, 5.06, 7200, 0, 0, 100, 0, NULL, 768, 2049, 8192, 'npc_broken_shore_scenery', 0), -- Stormwind Knight
(14600344, 94209, 1460, 7534, 8290, '12', 0, 0, 0, -1, 0, 1, 1142.46, 2464.13, 34.428, 4.623, 7200, 0, 0, 100, 0, NULL, 768, 2049, 8192, 'npc_broken_shore_scenery', 0), -- Stormwind Knight
(14600345, 92074, 1460, 7534, 8290, '12', 0, 0, 0, -1, 0, 1, 1128.71, 2508.51, 41.896, 3.557, 7200, 0, 0, 100, 0, NULL, 768, NULL, NULL, 'npc_broken_shore_scenery', 0), -- Alliance Priest
(14600346, 92122, 1460, 7534, 8290, '12', 0, 0, 0, -1, 0, 1, 1151.56, 2482.03, 33.921, 0.705, 7200, 0, 0, 100, 0, NULL, 768, 2049, 8192, 'npc_broken_shore_scenery', 0), -- Gnomeregan Tinkerer
(14600347, 92122, 1460, 7534, 8290, '12', 0, 0, 0, -1, 0, 1, 1149.9, 2478.77, 34.132, 2.939, 7200, 0, 0, 100, 0, NULL, 768, 2049, 8192, 'npc_broken_shore_scenery', 0), -- Gnomeregan Tinkerer
(14600348, 92122, 1460, 7534, 8290, '12', 0, 0, 0, -1, 0, 1, 1153.31, 2474.38, 33.819, 0.407, 7200, 0, 0, 100, 0, NULL, 768, 2049, 8192, 'npc_broken_shore_scenery', 0), -- Gnomeregan Tinkerer
(14600390, 101103, 1460, 7534, 8290, '12', 0, 0, 0, -1, 0, 0, 1075.8, 2291.6, 150.1, 2.3, 7200, 0, 0, 100, 0, NULL, NULL, NULL, NULL, '', 0); -- Command Ship

INSERT INTO `creature_addon` (`guid`, `PathId`, `StandState`, `SheathState`, `emote`, `auras`) VALUES
(14600302, 0, 0, 1, 0, ''),
(14600303, 0, 0, 1, 0, ''),
(14600304, 0, 0, 1, 0, ''),
(14600305, 0, 0, 1, 0, ''),
(14600306, 0, 0, 1, 214, ''),
(14600307, 0, 0, 1, 333, ''),
(14600308, 0, 0, 1, 214, ''),
(14600309, 0, 0, 1, 333, ''),
(14600310, 0, 0, 1, 333, ''),
(14600311, 0, 0, 1, 333, ''),
(14600312, 0, 0, 1, 333, ''),
(14600313, 0, 0, 1, 333, ''),
(14600314, 0, 0, 1, 0, ''),
(14600315, 0, 0, 1, 0, ''),
(14600316, 0, 0, 1, 0, ''),
(14600317, 0, 0, 1, 0, ''),
(14600340, 0, 0, 1, 0, '186571'),
(14600342, 0, 0, 1, 0, '186571'),
(14600343, 0, 0, 1, 0, '186571'),
(14600344, 0, 0, 1, 0, '186571'),
(14600346, 0, 0, 1, 0, '186571'),
(14600347, 0, 0, 1, 0, '186571'),
(14600348, 0, 0, 1, 0, '186571');

INSERT INTO `spawn_group` (`groupId`, `spawnType`, `spawnId`) VALUES
(14603, 0, 14600301),
(14603, 0, 14600302),
(14603, 0, 14600303),
(14603, 0, 14600304),
(14603, 0, 14600305),
(14603, 0, 14600306),
(14603, 0, 14600307),
(14603, 0, 14600308),
(14603, 0, 14600309),
(14603, 0, 14600310),
(14603, 0, 14600311),
(14603, 0, 14600312),
(14603, 0, 14600313),
(14603, 0, 14600314),
(14603, 0, 14600315),
(14603, 0, 14600316),
(14603, 0, 14600317),
(14619, 0, 14600340),
(14619, 0, 14600341),
(14619, 0, 14600342),
(14619, 0, 14600343),
(14619, 0, 14600344),
(14619, 0, 14600345),
(14619, 0, 14600346),
(14619, 0, 14600347),
(14619, 0, 14600348),
(14620, 0, 14600390);

-- The Hellfire Cannons' shots go to places on the way from the hilltop to Varian, picked at random and up to ten
-- yards off. The places are the middles of where the shots of one run landed.
DELETE FROM `spell_target_position` WHERE `ID` IN (185596, 200461, 200463);
INSERT INTO `spell_target_position` (`ID`, `EffectIndex`, `OrderIndex`, `MapID`, `PositionX`, `PositionY`, `PositionZ`, `Orientation`, `VerifiedBuild`) VALUES
(185596, 0, 0, 1460, 937, 2379, 48, NULL, 0),
(185596, 0, 1, 1460, 918, 2334, 54, NULL, 0),
(185596, 0, 2, 1460, 927, 2344, 53, NULL, 0),
(185596, 0, 3, 1460, 907, 2316, 58, NULL, 0),
(185596, 0, 4, 1460, 930, 2367, 50, NULL, 0),
(185596, 0, 5, 1460, 920, 2362, 51, NULL, 0),
(200461, 0, 0, 1460, 952, 2377, 48, NULL, 0),
(200461, 0, 1, 1460, 1004, 2390, 38, NULL, 0),
(200461, 0, 2, 1460, 984, 2397, 42, NULL, 0),
(200461, 0, 3, 1460, 1004, 2400, 38, NULL, 0),
(200461, 0, 4, 1460, 990, 2388, 41, NULL, 0),
(200461, 0, 5, 1460, 972, 2386, 44, NULL, 0),
(200461, 0, 6, 1460, 960, 2385, 46, NULL, 0),
(200463, 0, 0, 1460, 1050, 2423, 31, NULL, 0),
(200463, 0, 1, 1460, 1073, 2433, 31, NULL, 0),
(200463, 0, 2, 1460, 1027, 2403, 35, NULL, 0),
(200463, 0, 3, 1460, 1032, 2415, 33, NULL, 0),
(200463, 0, 4, 1460, 1018, 2398, 36, NULL, 0),
(200463, 0, 5, 1460, 1064, 2437, 31, NULL, 0),
(200463, 0, 6, 1460, 1043, 2408, 32, NULL, 0);

DELETE FROM `spell_script_names` WHERE `spell_id`=199036;
DELETE FROM `spell_script_names` WHERE `spell_id` IN (185597);
INSERT INTO `spell_script_names` (`spell_id`, `ScriptName`) VALUES
(185597, 'spell_broken_shore_hellfire_cannons');

-- The Mo'arg Painbringers that come out of the portal, one after the other, are summoned by the instance script
DELETE FROM `creature` WHERE `guid`=14600408;
DELETE FROM `creature_addon` WHERE `guid`=14600408;
DELETE FROM `spawn_group` WHERE `spawnType`=0 AND `spawnId`=14600408;

DELETE FROM `waypoint_path` WHERE `PathId` IN (14600408);
DELETE FROM `waypoint_path_node` WHERE `PathId` IN (14600408);
INSERT INTO `waypoint_path` (`PathId`, `MoveType`, `Flags`, `Velocity`, `Comment`) VALUES
(14600408, 1, 0, NULL, 'Mo''arg Painbringer - out of the portal to King Varian Wrynn');
INSERT INTO `waypoint_path_node` (`PathId`, `NodeId`, `PositionX`, `PositionY`, `PositionZ`, `Orientation`, `Delay`) VALUES
(14600408, 0, 1221.1, 2445.5, 41.9, NULL, 0),
(14600408, 1, 1182, 2458, 35, NULL, 0),
(14600408, 2, 1124.0, 2471.1, 36.6, NULL, 0);

-- The demons' portal, a little higher than it was, and the Shielded Anchors
UPDATE `gameobject` SET `position_x`=1241.1, `position_y`=2442.2, `position_z`=56.2, `orientation`=3.0015, `rotation2`=0.997549, `rotation3`=0.069969 WHERE `guid`=14600409;
UPDATE `creature` SET `position_x`=1241.1, `position_y`=2442.2, `position_z`=56.2 WHERE `guid`=14600409;

-- What the Mo'arg Painbringers and Dread Commander Arganoth's Felblaze Infernal do in a fight
UPDATE `creature_template` SET `AIName`='SmartAI', `ScriptName`='' WHERE `entry` IN (92564, 93060);
DELETE FROM `smart_scripts` WHERE `source_type`=0 AND `entryorguid` IN (92564, 93060);
INSERT INTO `smart_scripts` (`entryorguid`, `source_type`, `id`, `link`, `Difficulties`, `event_type`, `event_phase_mask`, `event_chance`, `event_flags`, `event_param1`, `event_param2`, `event_param3`, `event_param4`, `event_param5`, `event_param_string`, `action_type`, `action_param1`, `action_param2`, `target_type`, `comment`) VALUES
(92564, 0, 0, 0, '', 0, 0, 100, 0, 8000, 12000, 12000, 12500, 0, '', 11, 183707, 0, 1, 'Mo''arg Painbringer - In Combat - Cast Erupting Slam'),
(93060, 0, 0, 0, '', 0, 0, 100, 0, 3000, 6000, 8000, 12000, 0, '', 11, 182365, 0, 1, 'Felblaze Infernal - In Combat - Cast Felblaze');

-- Broken Shore scenario (map 1460), Alliance side: the Black City, as in a retail sniff (12.1.7.71586). It is one
-- run, of a later version than this server's: what is here was checked against the client data of 7.3.5.

DELETE FROM `conversation_template` WHERE `Id` IN (1751, 1750);
DELETE FROM `conversation_actors` WHERE `ConversationId` IN (1751, 1750);
DELETE FROM `conversation_line_template` WHERE `Id` IN (3747, 3821, 3822, 3748, 3746, 3761, 3762, 3763);
INSERT INTO `conversation_template` (`Id`, `FirstLineID`, `LastLineEndTime`, `Flags`, `ScriptName`, `VerifiedBuild`) VALUES
(1751, 3747, 29236, 4, '', 0),
(1750, 3746, 20137, 4, '', 0);

INSERT INTO `conversation_actors` (`ConversationId`, `ConversationActorId`, `ConversationActorGuid`, `Idx`, `CreatureId`, `CreatureDisplayInfoId`, `NoActorObject`, `ActivePlayerObject`, `VerifiedBuild`) VALUES
(1751, 47730, 14600300, 0, 0, 0, 0, 0, 0), -- King Varian Wrynn
(1751, 47538, 14601100, 1, 0, 0, 0, 0, 0), -- Lady Jaina Proudmoore
(1751, 47533, 14600301, 2, 0, 0, 0, 0, 0), -- Gelbin Mekkatorque
(1750, 47730, 14600300, 0, 0, 0, 0, 0, 0), -- King Varian Wrynn
(1750, 52344, 14605001, 1, 0, 0, 0, 0, 0), -- Argent Dawnbringer
(1750, 47327, 14601101, 2, 0, 0, 0, 0, 0), -- Genn Greymane
(1750, 47538, 14601100, 3, 0, 0, 0, 0, 0); -- Lady Jaina Proudmoore

INSERT INTO `conversation_line_template` (`Id`, `StartTime`, `UiCameraID`, `ActorIdx`, `Flags`, `VerifiedBuild`) VALUES
(3747, 0, 0, 0, 0, 0),
(3821, 3911, 0, 1, 0, 0),
(3822, 6194, 0, 2, 0, 0),
(3748, 22284, 0, 0, 0, 0),
(3746, 0, 0, 0, 0, 0),
(3761, 5708, 0, 1, 0, 0),
(3762, 11596, 0, 2, 0, 0),
(3763, 15612, 0, 3, 0, 0);

DELETE FROM `creature_text` WHERE `CreatureID`=90713 AND `GroupID` IN (3, 4, 7, 8);
DELETE FROM `creature_text` WHERE `CreatureID`=90714 AND `GroupID` IN (12, 13);
DELETE FROM `creature_text` WHERE `CreatureID`=90716 AND `GroupID` IN (1);
DELETE FROM `creature_text` WHERE `CreatureID`=110615 AND `GroupID` IN (0);

-- What they carry
DELETE FROM `creature_equip_template` WHERE `ID`=1 AND `CreatureID` IN (91970, 94223, 97502, 97510, 102701, 102702, 102703, 102704, 102705, 110615, 110616, 110617);
INSERT INTO `creature_equip_template` (`CreatureID`, `ID`, `ItemID1`, `ItemID2`, `ItemID3`, `VerifiedBuild`) VALUES
(91970, 1, 138753, 0, 0, 0), -- Felguard Invader
(94223, 1, 40595, 40596, 0, 0), -- Argent Dawnbringer
(97502, 1, 40595, 40596, 0, 0), -- Argent Dawnbringer
(97510, 1, 100540, 72255, 0, 0), -- Soulbound Destructor
(102701, 1, 128521, 0, 0, 0), -- Mo'arg Painbringer
(102702, 1, 132920, 132920, 0, 0), -- Wrathguard Dreadblade
(102703, 1, 139022, 0, 0, 0), -- Fel Lord Dukaz
(102704, 1, 139022, 0, 0, 0), -- Fel Lord Zarnoz
(102705, 1, 139022, 0, 0, 0), -- Fel Lord Rakaz
(110615, 1, 40595, 40596, 0, 0), -- Argent Dawnbringer
(110616, 1, 97238, 0, 0, 0), -- Dark Worshipper
(110617, 1, 113838, 0, 0, 0); -- Shadowsworn Harbinger

-- The demons that the city lacked, its Anchoring Crystals, and the Argent Dawnbringers in its cages
UPDATE `creature_template` SET `faction`=2780 WHERE `entry` IN (90506, 102696, 102697, 102698, 102699);
UPDATE `creature_template_difficulty` SET `MinLevel`=98, `MaxLevel`=110, `LevelScalingMin`=98, `LevelScalingMax`=110 WHERE `DifficultyID`=0 AND `Entry` IN (90506, 102696, 102697, 102698, 102699);
UPDATE `creature_template` SET `faction`=2780, `AIName`='', `ScriptName`='npc_broken_shore_anchoring_crystal' WHERE `entry` IN (110618);
UPDATE `creature_template_difficulty` SET `MinLevel`=98, `MaxLevel`=110, `LevelScalingMin`=98, `LevelScalingMax`=110 WHERE `DifficultyID`=0 AND `Entry` IN (110618);
UPDATE `creature_template_difficulty` SET `StaticFlags1`=`StaticFlags1`|0x20000000 WHERE `Entry`=110618;
UPDATE `creature_template` SET `faction`=2879, `AIName`='', `ScriptName`='npc_broken_shore_argent_dawnbringer' WHERE `entry` IN (94223, 97502);
UPDATE `creature_template_difficulty` SET `MinLevel`=98, `MaxLevel`=110, `LevelScalingMin`=98, `LevelScalingMax`=110 WHERE `DifficultyID`=0 AND `Entry` IN (94223, 97502);
UPDATE `creature_template` SET `faction`=2879 WHERE `entry` IN (92121, 105217, 110941);
UPDATE `creature_template_difficulty` SET `MinLevel`=98, `MaxLevel`=110, `LevelScalingMin`=98, `LevelScalingMax`=110 WHERE `DifficultyID`=0 AND `Entry` IN (92121, 105217, 110941);
-- Those around Malificus fight for him
UPDATE `creature_template` SET `faction`=2780, `AIName`='', `ScriptName`='' WHERE `entry` IN (110615);
UPDATE `creature_template_difficulty` SET `MinLevel`=98, `MaxLevel`=110, `LevelScalingMin`=98, `LevelScalingMax`=110 WHERE `DifficultyID`=0 AND `Entry` IN (110615);
UPDATE `creature_template` SET `faction`=35, `AIName`='', `ScriptName`='npc_broken_shore_siege_cannon', `unit_flags`=33554432 WHERE `entry` IN (55091);

-- Everything in the Alliance's half of the city. Demons that were seen at the same place again and again are here
-- once: the Felfire Imps are back after half a minute, as they keep coming, and the others after two. The named
-- demons on the height to the east are there too. The Horde's half is left out.
DELETE FROM `creature` WHERE `guid` BETWEEN 14605000 AND 14605999;
DELETE FROM `creature_addon` WHERE `guid` BETWEEN 14605000 AND 14605999;
DELETE FROM `spawn_group` WHERE `spawnType`=0 AND `spawnId` BETWEEN 14605000 AND 14605999;
INSERT INTO `creature` (`guid`, `id`, `map`, `zoneId`, `areaId`, `spawnDifficulties`, `phaseUseFlags`, `PhaseId`, `PhaseGroup`, `terrainSwapMap`, `modelid`, `equipment_id`, `position_x`, `position_y`, `position_z`, `orientation`, `spawntimesecs`, `wander_distance`, `currentwaypoint`, `curHealthPct`, `MovementType`, `npcflag`, `unit_flags`, `unit_flags2`, `unit_flags3`, `ScriptName`, `VerifiedBuild`) VALUES
(14605001, 92121, 1460, 7534, 8290, '12', 0, 0, 0, -1, 0, 0, 1104, 2324.8, 20.5, 1.4, 7200, 0, 0, 100, 0, NULL, 768, NULL, NULL, '', 0), -- Argent Dawnbringer
(14605002, 92121, 1460, 7534, 8290, '12', 0, 0, 0, -1, 0, 0, 1102.2, 2324.8, 26.6, 1.5, 7200, 0, 0, 100, 0, NULL, 768, 2049, 8192, 'npc_broken_shore_scenery', 0), -- Argent Dawnbringer
(14605010, 55091, 1460, 7534, 8290, '12', 0, 0, 0, -1, 0, 0, 1104.82, 2230.28, 9.775, 3.387, 7200, 0, 0, 100, 0, NULL, NULL, NULL, NULL, '', 0), -- General Purpose Bunny JMF (Look 2 - Flying, Infinite AOI)
(14605011, 55091, 1460, 7534, 8290, '12', 0, 0, 0, -1, 0, 0, 1264.6, 2253.46, 11.548, 2.726, 7200, 0, 0, 100, 0, NULL, NULL, NULL, NULL, '', 0), -- General Purpose Bunny JMF (Look 2 - Flying, Infinite AOI)
(14605012, 55091, 1460, 7534, 8290, '12', 0, 0, 0, -1, 0, 0, 1177.12, 2238.04, 11.795, 3.024, 7200, 0, 0, 100, 0, NULL, NULL, NULL, NULL, '', 0), -- General Purpose Bunny JMF (Look 2 - Flying, Infinite AOI)
(14605013, 90506, 1460, 7534, 8290, '12', 0, 0, 0, -1, 0, 0, 1255.2, 2217.27, 11.986, 3.92, 30, 0, 0, 100, 0, NULL, NULL, NULL, NULL, '', 0), -- Felfire Imp
(14605014, 90506, 1460, 7534, 8290, '12', 0, 0, 0, -1, 0, 0, 1247.18, 2212.41, 11.057, 1.882, 30, 0, 0, 100, 0, NULL, NULL, NULL, NULL, '', 0), -- Felfire Imp
(14605015, 90506, 1460, 7534, 8290, '12', 0, 0, 0, -1, 0, 0, 1274.74, 2224.99, 11.314, 4.325, 30, 0, 0, 100, 0, NULL, NULL, NULL, NULL, '', 0), -- Felfire Imp
(14605016, 90506, 1460, 7534, 8290, '12', 0, 0, 0, -1, 0, 0, 1243.86, 2197.84, 13.16, 5.998, 30, 0, 0, 100, 0, NULL, NULL, NULL, NULL, '', 0), -- Felfire Imp
(14605017, 90506, 1460, 7534, 8290, '12', 0, 0, 0, -1, 0, 0, 1255.83, 2211.1, 11.967, 5.905, 30, 0, 0, 100, 0, NULL, NULL, NULL, NULL, '', 0), -- Felfire Imp
(14605018, 90506, 1460, 7534, 8290, '12', 0, 0, 0, -1, 0, 0, 1270.47, 2222.01, 12.027, 6.099, 30, 0, 0, 100, 0, NULL, NULL, NULL, NULL, '', 0), -- Felfire Imp
(14605019, 90506, 1460, 7534, 8290, '12', 0, 0, 0, -1, 0, 0, 1243.65, 2203.26, 12.833, 2.77, 30, 0, 0, 100, 0, NULL, NULL, NULL, NULL, '', 0), -- Felfire Imp
(14605020, 90506, 1460, 7534, 8290, '12', 0, 0, 0, -1, 0, 0, 1240.15, 2190.05, 13.32, 6.175, 30, 0, 0, 100, 0, NULL, NULL, NULL, NULL, '', 0), -- Felfire Imp
(14605021, 90506, 1460, 7534, 8290, '12', 0, 0, 0, -1, 0, 0, 1246.67, 2185.97, 13.635, 5.615, 30, 0, 0, 100, 0, NULL, NULL, NULL, NULL, '', 0), -- Felfire Imp
(14605022, 90506, 1460, 7534, 8290, '12', 0, 0, 0, -1, 0, 0, 1251.75, 2183.68, 13.843, 1.88, 30, 0, 0, 100, 0, NULL, NULL, NULL, NULL, '', 0), -- Felfire Imp
(14605023, 90506, 1460, 7534, 8290, '12', 0, 0, 0, -1, 0, 0, 1272.33, 2215.72, 12.036, 5.416, 30, 0, 0, 100, 0, NULL, NULL, NULL, NULL, '', 0), -- Felfire Imp
(14605024, 90506, 1460, 7534, 8290, '12', 0, 0, 0, -1, 0, 0, 1295.6, 2222.54, 13.331, 5.929, 30, 0, 0, 100, 0, NULL, NULL, NULL, NULL, '', 0), -- Felfire Imp
(14605025, 90506, 1460, 7534, 8290, '12', 0, 0, 0, -1, 0, 0, 1287.89, 2216, 13.341, 3.492, 30, 0, 0, 100, 0, NULL, NULL, NULL, NULL, '', 0), -- Felfire Imp
(14605026, 90506, 1460, 7534, 8290, '12', 0, 0, 0, -1, 0, 0, 1287.99, 2229.8, 12.554, 0.783, 30, 0, 0, 100, 0, NULL, NULL, NULL, NULL, '', 0), -- Felfire Imp
(14605027, 90506, 1460, 7534, 8290, '12', 0, 0, 0, -1, 0, 0, 1303.79, 2222.14, 13.582, 6.159, 30, 0, 0, 100, 0, NULL, NULL, NULL, NULL, '', 0), -- Felfire Imp
(14605028, 90506, 1460, 7534, 8290, '12', 0, 0, 0, -1, 0, 0, 1304.99, 2209.34, 14.106, 4.942, 30, 0, 0, 100, 0, NULL, NULL, NULL, NULL, '', 0), -- Felfire Imp
(14605029, 90506, 1460, 7534, 8290, '12', 0, 0, 0, -1, 0, 0, 1305.27, 2192.45, 14.807, 2.704, 30, 0, 0, 100, 0, NULL, NULL, NULL, NULL, '', 0), -- Felfire Imp
(14605030, 90506, 1460, 7534, 8290, '12', 0, 0, 0, -1, 0, 0, 1309.55, 2200.11, 15.099, 2.425, 30, 0, 0, 100, 0, NULL, NULL, NULL, NULL, '', 0), -- Felfire Imp
(14605031, 90506, 1460, 7534, 8290, '12', 0, 0, 0, -1, 0, 0, 1314.94, 2214.07, 14.399, 0.978, 30, 0, 0, 100, 0, NULL, NULL, NULL, NULL, '', 0), -- Felfire Imp
(14605032, 90506, 1460, 7534, 8290, '12', 0, 0, 0, -1, 0, 0, 1313.77, 2203.47, 14.359, 2.415, 30, 0, 0, 100, 0, NULL, NULL, NULL, NULL, '', 0), -- Felfire Imp
(14605033, 90525, 1460, 7534, 8290, '12', 0, 0, 0, -1, 0, 0, 1013.12, 2186.16, 6.154, 4.23, 7200, 0, 0, 100, 0, NULL, NULL, NULL, NULL, '', 0), -- Eredar Chaos Guard
(14605034, 90525, 1460, 7534, 8290, '12', 0, 0, 0, -1, 0, 0, 1083.09, 2165.93, 1.529, 4.367, 7200, 0, 0, 100, 0, NULL, NULL, NULL, NULL, '', 0), -- Eredar Chaos Guard
(14605035, 90525, 1460, 7534, 8290, '12', 0, 0, 0, -1, 0, 0, 1081.68, 2193.25, 6.368, 4.244, 7200, 0, 0, 100, 0, NULL, NULL, NULL, NULL, '', 0), -- Eredar Chaos Guard
(14605036, 90525, 1460, 7534, 8290, '12', 0, 0, 0, -1, 0, 0, 1291.42, 2335.66, 23.098, 1.745, 7200, 0, 0, 100, 0, NULL, NULL, NULL, NULL, '', 0), -- Eredar Chaos Guard
(14605037, 91967, 1460, 7534, 8290, '12', 0, 0, 0, -1, 0, 0, 1181.95, 2276.92, 8.047, 4.553, 120, 0, 0, 100, 0, NULL, NULL, NULL, NULL, '', 0), -- Infernal Siegebreaker
(14605038, 91967, 1460, 7534, 8290, '12', 0, 0, 0, -1, 0, 0, 1296.48, 2298.7, 18.955, 3.226, 120, 0, 0, 100, 0, NULL, NULL, NULL, NULL, '', 0), -- Infernal Siegebreaker
(14605039, 91967, 1460, 7534, 8290, '12', 0, 0, 0, -1, 0, 0, 1329.96, 2221.83, 16.307, 4.053, 120, 0, 0, 100, 0, NULL, NULL, NULL, NULL, '', 0), -- Infernal Siegebreaker
(14605040, 91970, 1460, 7534, 8290, '12', 0, 0, 0, -1, 0, 1, 1032.66, 2219.95, 6.777, 4.703, 120, 0, 0, 100, 0, NULL, NULL, NULL, NULL, '', 0), -- Felguard Invader
(14605041, 91970, 1460, 7534, 8290, '12', 0, 0, 0, -1, 0, 1, 1030.93, 2210.89, 6.195, 4.686, 120, 0, 0, 100, 0, NULL, NULL, NULL, NULL, '', 0), -- Felguard Invader
(14605042, 91970, 1460, 7534, 8290, '12', 0, 0, 0, -1, 0, 1, 1042.03, 2239.61, 10.347, 0.403, 120, 0, 0, 100, 0, NULL, NULL, NULL, NULL, '', 0), -- Felguard Invader
(14605043, 91970, 1460, 7534, 8290, '12', 0, 0, 0, -1, 0, 1, 1038.57, 2218.02, 5.891, 4.609, 120, 0, 0, 100, 0, NULL, NULL, NULL, NULL, '', 0), -- Felguard Invader
(14605044, 91970, 1460, 7534, 8290, '12', 0, 0, 0, -1, 0, 1, 1038.3, 2209.22, 5.507, 4.613, 120, 0, 0, 100, 0, NULL, NULL, NULL, NULL, '', 0), -- Felguard Invader
(14605045, 91970, 1460, 7534, 8290, '12', 0, 0, 0, -1, 0, 1, 1049.93, 2243.23, 10.225, 3.92, 120, 0, 0, 100, 0, NULL, NULL, NULL, NULL, '', 0), -- Felguard Invader
(14605046, 91970, 1460, 7534, 8290, '12', 0, 0, 0, -1, 0, 1, 1044.9, 2216.52, 5.556, 4.737, 120, 0, 0, 100, 0, NULL, NULL, NULL, NULL, '', 0), -- Felguard Invader
(14605047, 91970, 1460, 7534, 8290, '12', 0, 0, 0, -1, 0, 1, 1051.53, 2215.35, 5.528, 4.692, 120, 0, 0, 100, 0, NULL, NULL, NULL, NULL, '', 0), -- Felguard Invader
(14605048, 91970, 1460, 7534, 8290, '12', 0, 0, 0, -1, 0, 1, 1045.17, 2208.18, 5.51, 4.705, 120, 0, 0, 100, 0, NULL, NULL, NULL, NULL, '', 0), -- Felguard Invader
(14605049, 91970, 1460, 7534, 8290, '12', 0, 0, 0, -1, 0, 1, 1051.47, 2207.13, 5.524, 4.708, 120, 0, 0, 100, 0, NULL, NULL, NULL, NULL, '', 0), -- Felguard Invader
(14605050, 91970, 1460, 7534, 8290, '12', 0, 0, 0, -1, 0, 1, 1058.7, 2205.7, 5.524, 4.796, 120, 0, 0, 100, 0, NULL, NULL, NULL, NULL, '', 0), -- Felguard Invader
(14605051, 91970, 1460, 7534, 8290, '12', 0, 0, 0, -1, 0, 1, 1058.81, 2214.25, 5.481, 4.51, 120, 0, 0, 100, 0, NULL, NULL, NULL, NULL, '', 0), -- Felguard Invader
(14605052, 94189, 1460, 7534, 8290, '12', 0, 0, 0, -1, 0, 0, 1108.85, 2259.73, 11.206, 4.729, 120, 0, 0, 100, 0, NULL, NULL, NULL, NULL, '', 0), -- Living Felblaze
(14605053, 94189, 1460, 7534, 8290, '12', 0, 0, 0, -1, 0, 0, 1135.58, 2250.68, 10.63, 3.803, 120, 0, 0, 100, 0, NULL, NULL, NULL, NULL, '', 0), -- Living Felblaze
(14605054, 94189, 1460, 7534, 8290, '12', 0, 0, 0, -1, 0, 0, 1352.56, 2175.92, 7.753, 2.53, 120, 0, 0, 100, 0, NULL, NULL, NULL, NULL, '', 0), -- Living Felblaze
(14605055, 94189, 1460, 7534, 8290, '12', 0, 0, 0, -1, 0, 0, 1357.2, 2157.39, 7.83, 2.425, 120, 0, 0, 100, 0, NULL, NULL, NULL, NULL, '', 0), -- Living Felblaze
(14605056, 94189, 1460, 7534, 8290, '12', 0, 0, 0, -1, 0, 0, 1376.41, 2178.24, 7.751, 2.85, 120, 0, 0, 100, 0, NULL, NULL, NULL, NULL, '', 0), -- Living Felblaze
(14605057, 94190, 1460, 7534, 8290, '12', 0, 0, 0, -1, 0, 0, 1120.74, 2253.87, 11.773, 4.32, 120, 0, 0, 100, 0, NULL, NULL, NULL, NULL, '', 0), -- Burning Sentry
(14605058, 94190, 1460, 7534, 8290, '12', 0, 0, 0, -1, 0, 0, 1364.27, 2167.26, 7.751, 2.485, 120, 0, 0, 100, 0, NULL, NULL, NULL, NULL, '', 0), -- Burning Sentry
(14605059, 94191, 1460, 7534, 8290, '12', 0, 0, 0, -1, 0, 0, 1127.37, 2278.41, 15.888, 2.226, 120, 0, 0, 100, 0, NULL, NULL, NULL, NULL, '', 0), -- Burning Terrorhound
(14605060, 94191, 1460, 7534, 8290, '12', 0, 0, 0, -1, 0, 0, 1134.17, 2275.75, 16.113, 6.207, 120, 0, 0, 100, 0, NULL, NULL, NULL, NULL, '', 0), -- Burning Terrorhound
(14605061, 94191, 1460, 7534, 8290, '12', 0, 0, 0, -1, 0, 0, 1125.9, 2283.24, 16.851, 1.083, 120, 0, 0, 100, 0, NULL, NULL, NULL, NULL, '', 0), -- Burning Terrorhound
(14605062, 94191, 1460, 7534, 8290, '12', 0, 0, 0, -1, 0, 0, 1155.65, 2271.02, 8.044, 5.72, 120, 0, 0, 100, 0, NULL, NULL, NULL, NULL, '', 0), -- Burning Terrorhound
(14605063, 94191, 1460, 7534, 8290, '12', 0, 0, 0, -1, 0, 0, 1144.05, 2258.99, 10.823, 0.673, 120, 0, 0, 100, 0, NULL, NULL, NULL, NULL, '', 0), -- Burning Terrorhound
(14605064, 94191, 1460, 7534, 8290, '12', 0, 0, 0, -1, 0, 0, 1157.22, 2259.3, 7.961, 4.666, 120, 0, 0, 100, 0, NULL, NULL, NULL, NULL, '', 0), -- Burning Terrorhound
(14605065, 97510, 1460, 7534, 8290, '12', 0, 0, 0, -1, 0, 1, 1229.03, 2320.93, 15.974, 1.365, 120, 0, 0, 100, 0, NULL, NULL, NULL, NULL, '', 0), -- Soulbound Destructor
(14605066, 97510, 1460, 7534, 8290, '12', 0, 0, 0, -1, 0, 1, 1195.75, 2204.45, 11.511, 4.816, 120, 0, 0, 100, 0, NULL, NULL, NULL, NULL, '', 0), -- Soulbound Destructor
(14605067, 100621, 1460, 7534, 8290, '12', 0, 0, 0, -1, 0, 0, 1279.2, 2192.01, 15.442, 2.049, 120, 0, 0, 100, 0, NULL, NULL, NULL, NULL, '', 0), -- Mother Virila
(14605068, 100959, 1460, 7534, 8290, '12', 0, 0, 0, -1, 0, 0, 941.592, 2181.51, 20.403, 2.8, 120, 0, 0, 100, 0, NULL, NULL, NULL, NULL, '', 0), -- Unattended Cannon
(14605069, 100959, 1460, 7534, 8290, '12', 0, 0, 0, -1, 0, 0, 966.745, 2159.09, 11.474, 5.316, 120, 0, 0, 100, 0, NULL, NULL, NULL, NULL, '', 0), -- Unattended Cannon
(14605070, 100959, 1460, 7534, 8290, '12', 0, 0, 0, -1, 0, 0, 988.161, 2149.25, 2.77, 0.439, 120, 0, 0, 100, 0, NULL, NULL, NULL, NULL, '', 0), -- Unattended Cannon
(14605071, 100959, 1460, 7534, 8290, '12', 0, 0, 0, -1, 0, 0, 1036.67, 2326.94, 20.504, 1.213, 120, 0, 0, 100, 0, NULL, NULL, NULL, NULL, '', 0), -- Unattended Cannon
(14605072, 100959, 1460, 7534, 8290, '12', 0, 0, 0, -1, 0, 0, 1057.51, 2331.37, 20.59, 5.449, 120, 0, 0, 100, 0, NULL, NULL, NULL, NULL, '', 0), -- Unattended Cannon
(14605073, 100959, 1460, 7534, 8290, '12', 0, 0, 0, -1, 0, 0, 1061.23, 2308.83, 22.399, 1.337, 120, 0, 0, 100, 0, NULL, NULL, NULL, NULL, '', 0), -- Unattended Cannon
(14605074, 100959, 1460, 7534, 8290, '12', 0, 0, 0, -1, 0, 0, 1055.02, 2319.55, 21.775, 6.282, 120, 0, 0, 100, 0, NULL, NULL, NULL, NULL, '', 0), -- Unattended Cannon
(14605075, 100959, 1460, 7534, 8290, '12', 0, 0, 0, -1, 0, 0, 1013.94, 2143.98, 2.798, 2.762, 120, 0, 0, 100, 0, NULL, NULL, NULL, NULL, '', 0), -- Unattended Cannon
(14605076, 100959, 1460, 7534, 8290, '12', 0, 0, 0, -1, 0, 0, 999.109, 2302.51, 15.28, 2.182, 120, 0, 0, 100, 0, NULL, NULL, NULL, NULL, '', 0), -- Unattended Cannon
(14605077, 100959, 1460, 7534, 8290, '12', 0, 0, 0, -1, 0, 0, 1340.91, 2338.73, 30.943, 3.118, 120, 0, 0, 100, 0, NULL, NULL, NULL, NULL, '', 0), -- Unattended Cannon
(14605078, 100959, 1460, 7534, 8290, '12', 0, 0, 0, -1, 0, 0, 1130.01, 2165.38, -2.393, 2.916, 120, 0, 0, 100, 0, NULL, NULL, NULL, NULL, '', 0), -- Unattended Cannon
(14605079, 101667, 1460, 7534, 8290, '12', 0, 0, 0, -1, 0, 0, 1010.34, 2180.85, 6.12, 0, 7200, 0, 0, 100, 0, NULL, NULL, NULL, NULL, '', 0), -- Shielded Anchor
(14605080, 101667, 1460, 7534, 8290, '12', 0, 0, 0, -1, 0, 0, 1081.25, 2160.79, 1.248, 2.071, 7200, 0, 0, 100, 0, NULL, NULL, NULL, NULL, '', 0), -- Shielded Anchor
(14605081, 101667, 1460, 7534, 8290, '12', 0, 0, 0, -1, 0, 0, 1079.09, 2188.12, 4.601, 2.071, 7200, 0, 0, 100, 0, NULL, NULL, NULL, NULL, '', 0), -- Shielded Anchor
(14605082, 101667, 1460, 7534, 8290, '12', 0, 0, 0, -1, 0, 0, 1290.21, 2342.49, 23.159, 2.071, 7200, 0, 0, 100, 0, NULL, NULL, NULL, NULL, '', 0), -- Shielded Anchor
(14605083, 102696, 1460, 7534, 8290, '12', 0, 0, 0, -1, 0, 0, 1260.53, 2211.83, 12.035, 5.494, 60, 0, 0, 100, 0, NULL, NULL, NULL, NULL, '', 0), -- Felslag Imp
(14605084, 102696, 1460, 7534, 8290, '12', 0, 0, 0, -1, 0, 0, 1255.2, 2196.98, 13.161, 5.267, 60, 0, 0, 100, 0, NULL, NULL, NULL, NULL, '', 0), -- Felslag Imp
(14605085, 102696, 1460, 7534, 8290, '12', 0, 0, 0, -1, 0, 0, 1281.17, 2216.05, 12.393, 2.939, 60, 0, 0, 100, 0, NULL, NULL, NULL, NULL, '', 0), -- Felslag Imp
(14605086, 102696, 1460, 7534, 8290, '12', 0, 0, 0, -1, 0, 0, 1304.98, 2207.53, 14.219, 0.697, 60, 0, 0, 100, 0, NULL, NULL, NULL, NULL, '', 0), -- Felslag Imp
(14605087, 102697, 1460, 7534, 8290, '12', 0, 0, 0, -1, 0, 0, 1379.01, 2300.26, 32.619, 3.539, 120, 0, 0, 100, 0, NULL, NULL, NULL, NULL, '', 0), -- Baelinar
(14605088, 102698, 1460, 7534, 8290, '12', 0, 0, 0, -1, 0, 0, 1349.07, 2298.12, 32.21, 5.843, 120, 0, 0, 100, 0, NULL, NULL, NULL, NULL, '', 0), -- Anostronoth
(14605089, 102699, 1460, 7534, 8290, '12', 0, 0, 0, -1, 0, 0, 1363.11, 2274.78, 32.204, 1.349, 120, 0, 0, 100, 0, NULL, NULL, NULL, NULL, '', 0), -- Varudis
(14605090, 102701, 1460, 7534, 8290, '12', 0, 0, 0, -1, 0, 1, 1131.61, 2203.83, 5.81, 5.988, 120, 0, 0, 100, 0, NULL, NULL, NULL, NULL, '', 0), -- Mo'arg Painbringer
(14605091, 102701, 1460, 7534, 8290, '12', 0, 0, 0, -1, 0, 1, 1149.8, 2196.24, 5.812, 2.489, 120, 0, 0, 100, 0, NULL, NULL, NULL, NULL, '', 0), -- Mo'arg Painbringer
(14605092, 102702, 1460, 7534, 8290, '12', 0, 0, 0, -1, 0, 1, 1028.32, 2240.72, 10.353, 5.444, 120, 0, 0, 100, 0, NULL, NULL, NULL, NULL, '', 0), -- Wrathguard Dreadblade
(14605093, 102702, 1460, 7534, 8290, '12', 0, 0, 0, -1, 0, 1, 1035.22, 2194.48, 5.504, 1.458, 120, 0, 0, 100, 0, NULL, NULL, NULL, NULL, '', 0), -- Wrathguard Dreadblade
(14605094, 102702, 1460, 7534, 8290, '12', 0, 0, 0, -1, 0, 1, 1060.75, 2240.41, 9.018, 3.869, 120, 0, 0, 100, 0, NULL, NULL, NULL, NULL, '', 0), -- Wrathguard Dreadblade
(14605095, 102702, 1460, 7534, 8290, '12', 0, 0, 0, -1, 0, 1, 1050.68, 2190.13, 5.503, 1.59, 120, 0, 0, 100, 0, NULL, NULL, NULL, NULL, '', 0), -- Wrathguard Dreadblade
(14605096, 102702, 1460, 7534, 8290, '12', 0, 0, 0, -1, 0, 1, 1270.28, 2326.56, 19.388, 5.366, 120, 0, 0, 100, 0, NULL, NULL, NULL, NULL, '', 0), -- Wrathguard Dreadblade
(14605097, 102702, 1460, 7534, 8290, '12', 0, 0, 0, -1, 0, 1, 1288.94, 2326, 20.954, 4.76, 120, 0, 0, 100, 0, NULL, NULL, NULL, NULL, '', 0), -- Wrathguard Dreadblade
(14605098, 102702, 1460, 7534, 8290, '12', 0, 0, 0, -1, 0, 1, 1293, 2272.97, 15.557, 3.527, 120, 0, 0, 100, 0, NULL, NULL, NULL, NULL, '', 0), -- Wrathguard Dreadblade
(14605099, 102702, 1460, 7534, 8290, '12', 0, 0, 0, -1, 0, 1, 1095.33, 2192.11, 5.099, 2.536, 120, 0, 0, 100, 0, NULL, NULL, NULL, NULL, '', 0), -- Wrathguard Dreadblade
(14605100, 102702, 1460, 7534, 8290, '12', 0, 0, 0, -1, 0, 1, 1064.35, 2163.52, 1.296, 1.142, 120, 0, 0, 100, 0, NULL, NULL, NULL, NULL, '', 0), -- Wrathguard Dreadblade
(14605101, 102702, 1460, 7534, 8290, '12', 0, 0, 0, -1, 0, 1, 1300.43, 2243.48, 15.557, 3.388, 120, 0, 0, 100, 0, NULL, NULL, NULL, NULL, '', 0), -- Wrathguard Dreadblade
(14605102, 102703, 1460, 7534, 8290, '12', 0, 0, 0, -1, 0, 1, 967.023, 2251.89, 18.715, 5.722, 120, 0, 0, 100, 0, NULL, NULL, NULL, NULL, '', 0), -- Fel Lord Dukaz
(14605103, 102704, 1460, 7534, 8290, '12', 0, 0, 0, -1, 0, 1, 1042.25, 2190.49, 5.503, 1.219, 120, 0, 0, 100, 0, NULL, NULL, NULL, NULL, '', 0), -- Fel Lord Zarnoz
(14605104, 102705, 1460, 7534, 8290, '12', 0, 0, 0, -1, 0, 1, 964.371, 2230.82, 18.764, 0.621, 120, 0, 0, 100, 0, NULL, NULL, NULL, NULL, '', 0), -- Fel Lord Rakaz
(14605105, 102706, 1460, 7534, 8290, '12', 0, 0, 0, -1, 0, 0, 971.906, 2239.32, 17.838, 0.991, 120, 0, 0, 100, 0, NULL, NULL, NULL, NULL, '', 0), -- Grinning Shadowstalker
(14605106, 102706, 1460, 7534, 8290, '12', 0, 0, 0, -1, 0, 0, 975.323, 2231.25, 17.774, 0.474, 120, 0, 0, 100, 0, NULL, NULL, NULL, NULL, '', 0), -- Grinning Shadowstalker
(14605107, 102706, 1460, 7534, 8290, '12', 0, 0, 0, -1, 0, 0, 971.186, 2245.26, 17.788, 5.61, 120, 0, 0, 100, 0, NULL, NULL, NULL, NULL, '', 0), -- Grinning Shadowstalker
(14605108, 102706, 1460, 7534, 8290, '12', 0, 0, 0, -1, 0, 0, 974.373, 2249.38, 17.18, 5.818, 120, 0, 0, 100, 0, NULL, NULL, NULL, NULL, '', 0), -- Grinning Shadowstalker
(14605109, 102706, 1460, 7534, 8290, '12', 0, 0, 0, -1, 0, 0, 974.769, 2254.59, 16.614, 0.047, 120, 0, 0, 100, 0, NULL, NULL, NULL, NULL, '', 0), -- Grinning Shadowstalker
(14605110, 110614, 1460, 7534, 8290, '12', 0, 0, 0, -1, 0, 0, 1008.54, 2270.39, 15.182, 6.094, 120, 0, 0, 100, 0, NULL, NULL, NULL, NULL, '', 0), -- Malificus
(14605111, 110615, 1460, 7534, 8290, '12', 0, 0, 0, -1, 0, 1, 1021.41, 2260.36, 14.83, 2.65, 7200, 0, 0, 100, 0, NULL, NULL, NULL, NULL, '', 0), -- Argent Dawnbringer
(14605112, 110615, 1460, 7534, 8290, '12', 0, 0, 0, -1, 0, 1, 1018.09, 2282.07, 13.75, 4.146, 7200, 0, 0, 100, 0, NULL, NULL, NULL, NULL, '', 0), -- Argent Dawnbringer
(14605113, 110615, 1460, 7534, 8290, '12', 0, 0, 0, -1, 0, 1, 1022.98, 2271.7, 15.406, 3.358, 7200, 0, 0, 100, 0, NULL, NULL, NULL, NULL, '', 0), -- Argent Dawnbringer
(14605114, 110615, 1460, 7534, 8290, '12', 0, 0, 0, -1, 0, 1, 1022.66, 2266.39, 15.336, 3.252, 7200, 0, 0, 100, 0, NULL, NULL, NULL, NULL, '', 0), -- Argent Dawnbringer
(14605115, 110615, 1460, 7534, 8290, '12', 0, 0, 0, -1, 0, 1, 1020.27, 2275.99, 15.122, 3.762, 7200, 0, 0, 100, 0, NULL, NULL, NULL, NULL, '', 0), -- Argent Dawnbringer
(14605116, 110615, 1460, 7534, 8290, '12', 0, 0, 0, -1, 0, 1, 1026.82, 2263.45, 15.36, 3.074, 7200, 0, 0, 100, 0, NULL, NULL, NULL, NULL, '', 0), -- Argent Dawnbringer
(14605117, 110615, 1460, 7534, 8290, '12', 0, 0, 0, -1, 0, 1, 1027.7, 2268.39, 15.49, 3.046, 7200, 0, 0, 100, 0, NULL, NULL, NULL, NULL, '', 0), -- Argent Dawnbringer
(14605118, 110615, 1460, 7534, 8290, '12', 0, 0, 0, -1, 0, 1, 1026.89, 2273.65, 15.162, 3.343, 7200, 0, 0, 100, 0, NULL, NULL, NULL, NULL, '', 0), -- Argent Dawnbringer
(14605119, 110615, 1460, 7534, 8290, '12', 0, 0, 0, -1, 0, 1, 1024.15, 2279.23, 14.484, 3.564, 7200, 0, 0, 100, 0, NULL, NULL, NULL, NULL, '', 0), -- Argent Dawnbringer
(14605120, 110616, 1460, 7534, 8290, '12', 0, 0, 0, -1, 0, 1, 1230.83, 2302.81, 15.644, 4.037, 120, 0, 0, 100, 0, NULL, NULL, NULL, NULL, '', 0), -- Dark Worshipper
(14605121, 110616, 1460, 7534, 8290, '12', 0, 0, 0, -1, 0, 1, 995.879, 2219.28, 11.426, 3.709, 120, 0, 0, 100, 0, NULL, NULL, NULL, NULL, '', 0), -- Dark Worshipper
(14605122, 110616, 1460, 7534, 8290, '12', 0, 0, 0, -1, 0, 1, 1219.77, 2202.95, 11.694, 2.416, 120, 0, 0, 100, 0, NULL, NULL, NULL, NULL, '', 0), -- Dark Worshipper
(14605123, 110616, 1460, 7534, 8290, '12', 0, 0, 0, -1, 0, 1, 1213.61, 2194.57, 11.821, 4.87, 120, 0, 0, 100, 0, NULL, NULL, NULL, NULL, '', 0), -- Dark Worshipper
(14605124, 110617, 1460, 7534, 8290, '12', 0, 0, 0, -1, 0, 1, 1222.6, 2313.04, 16.16, 2.3, 120, 0, 0, 100, 0, NULL, NULL, NULL, NULL, '', 0), -- Shadowsworn Harbinger
(14605125, 110617, 1460, 7534, 8290, '12', 0, 0, 0, -1, 0, 1, 988.596, 2217.58, 11.432, 5.945, 120, 0, 0, 100, 0, NULL, NULL, NULL, NULL, '', 0), -- Shadowsworn Harbinger
(14605126, 110617, 1460, 7534, 8290, '12', 0, 0, 0, -1, 0, 1, 992.898, 2212.29, 11.426, 1.046, 120, 0, 0, 100, 0, NULL, NULL, NULL, NULL, '', 0), -- Shadowsworn Harbinger
(14605127, 110618, 1460, 7534, 8290, '12', 0, 0, 0, -1, 0, 0, 1100.47, 2242.15, 11.157, 1.945, 7200, 0, 0, 100, 0, NULL, NULL, NULL, NULL, '', 0), -- Anchoring Crystal
(14605128, 110618, 1460, 7534, 8290, '12', 0, 0, 0, -1, 0, 0, 1099.2, 2218.02, 11.157, 1.945, 7200, 0, 0, 100, 0, NULL, NULL, NULL, NULL, '', 0), -- Anchoring Crystal
(14605129, 110618, 1460, 7534, 8290, '12', 0, 0, 0, -1, 0, 0, 1117.46, 2226.26, 11.157, 1.945, 7200, 0, 0, 100, 0, NULL, NULL, NULL, NULL, '', 0), -- Anchoring Crystal
(14605130, 110618, 1460, 7534, 8290, '12', 0, 0, 0, -1, 0, 0, 1172.94, 2225.07, 13.233, 4.61, 7200, 0, 0, 100, 0, NULL, NULL, NULL, NULL, '', 0), -- Anchoring Crystal
(14605131, 110618, 1460, 7534, 8290, '12', 0, 0, 0, -1, 0, 0, 1185.13, 2245.94, 13.233, 4.61, 7200, 0, 0, 100, 0, NULL, NULL, NULL, NULL, '', 0), -- Anchoring Crystal
(14605132, 110618, 1460, 7534, 8290, '12', 0, 0, 0, -1, 0, 0, 1165.13, 2246.99, 13.233, 4.61, 7200, 0, 0, 100, 0, NULL, NULL, NULL, NULL, '', 0), -- Anchoring Crystal
(14605133, 110618, 1460, 7534, 8290, '12', 0, 0, 0, -1, 0, 0, 1265.83, 2239.32, 13.014, 4.954, 7200, 0, 0, 100, 0, NULL, NULL, NULL, NULL, '', 0), -- Anchoring Crystal
(14605134, 110618, 1460, 7534, 8290, '12', 0, 0, 0, -1, 0, 0, 1270.28, 2263.07, 13.014, 4.954, 7200, 0, 0, 100, 0, NULL, NULL, NULL, NULL, '', 0), -- Anchoring Crystal
(14605135, 110618, 1460, 7534, 8290, '12', 0, 0, 0, -1, 0, 0, 1251.1, 2257.32, 13.014, 4.954, 7200, 0, 0, 100, 0, NULL, NULL, NULL, NULL, '', 0), -- Anchoring Crystal
(14605136, 94223, 1460, 7534, 8290, '12', 0, 0, 0, -1, 0, 1, 957.144, 2247.93, 18.046, 5.625, 7200, 0, 0, 100, 0, NULL, 768, NULL, NULL, '', 0), -- Argent Dawnbringer
(14605137, 94223, 1460, 7534, 8290, '12', 0, 0, 0, -1, 0, 1, 1214.58, 2298.32, 16.144, 0.32, 7200, 0, 0, 100, 0, NULL, 768, NULL, NULL, '', 0), -- Argent Dawnbringer
(14605138, 97502, 1460, 7534, 8290, '12', 0, 0, 0, -1, 0, 1, 1112.67, 2281.6, 12.991, 4.216, 7200, 0, 0, 100, 0, NULL, 768, NULL, NULL, '', 0), -- Argent Dawnbringer
(14605139, 94223, 1460, 7534, 8290, '12', 0, 0, 0, -1, 0, 1, 1236.06, 2326.44, 16.123, 4.578, 7200, 0, 0, 100, 0, NULL, 768, NULL, NULL, '', 0), -- Argent Dawnbringer
(14605140, 97502, 1460, 7534, 8290, '12', 0, 0, 0, -1, 0, 1, 1258.85, 2329.23, 20.133, 5.966, 7200, 0, 0, 100, 0, NULL, 768, NULL, NULL, '', 0), -- Argent Dawnbringer
(14605141, 94223, 1460, 7534, 8290, '12', 0, 0, 0, -1, 0, 1, 983.142, 2204.23, 11.426, 1.799, 7200, 0, 0, 100, 0, NULL, 768, NULL, NULL, '', 0), -- Argent Dawnbringer
(14605142, 94223, 1460, 7534, 8290, '12', 0, 0, 0, -1, 0, 1, 976.948, 2260.3, 15.037, 5.053, 7200, 0, 0, 100, 0, NULL, 768, NULL, NULL, '', 0), -- Argent Dawnbringer
(14605143, 97502, 1460, 7534, 8290, '12', 0, 0, 0, -1, 0, 1, 995.585, 2205.4, 11.328, 1.799, 7200, 0, 0, 100, 0, NULL, 768, NULL, NULL, '', 0), -- Argent Dawnbringer
(14605144, 97502, 1460, 7534, 8290, '12', 0, 0, 0, -1, 0, 1, 999.898, 2253.84, 13.855, 0.929, 7200, 0, 0, 100, 0, NULL, 768, NULL, NULL, '', 0), -- Argent Dawnbringer
(14605145, 94223, 1460, 7534, 8290, '12', 0, 0, 0, -1, 0, 1, 1014.63, 2287.4, 13.307, 5.316, 7200, 0, 0, 100, 0, NULL, 768, NULL, NULL, '', 0), -- Argent Dawnbringer
(14605146, 94223, 1460, 7534, 8290, '12', 0, 0, 0, -1, 0, 1, 1022.84, 2192.91, 6.15, 1.609, 7200, 0, 0, 100, 0, NULL, 768, NULL, NULL, '', 0), -- Argent Dawnbringer
(14605147, 94223, 1460, 7534, 8290, '12', 0, 0, 0, -1, 0, 1, 1027.88, 2289.39, 13.115, 4.64, 7200, 0, 0, 100, 0, NULL, 768, NULL, NULL, '', 0), -- Argent Dawnbringer
(14605148, 94223, 1460, 7534, 8290, '12', 0, 0, 0, -1, 0, 1, 1066.99, 2230.11, 7.676, 3.559, 7200, 0, 0, 100, 0, NULL, 768, NULL, NULL, '', 0), -- Argent Dawnbringer
(14605149, 97502, 1460, 7534, 8290, '12', 0, 0, 0, -1, 0, 1, 1084.41, 2214.41, 7.539, 4.668, 7200, 0, 0, 100, 0, NULL, 768, NULL, NULL, '', 0), -- Argent Dawnbringer
(14605150, 97502, 1460, 7534, 8290, '12', 0, 0, 0, -1, 0, 1, 1328.72, 2340.24, 29.389, 3.695, 7200, 0, 0, 100, 0, NULL, 768, NULL, NULL, '', 0), -- Argent Dawnbringer
(14605151, 94223, 1460, 7534, 8290, '12', 0, 0, 0, -1, 0, 1, 1186.97, 2205.08, 9.883, 1.827, 7200, 0, 0, 100, 0, NULL, 768, NULL, NULL, '', 0), -- Argent Dawnbringer
(14605152, 94223, 1460, 7534, 8290, '12', 0, 0, 0, -1, 0, 1, 1227.89, 2213.89, 11.186, 5.261, 7200, 0, 0, 100, 0, NULL, 768, NULL, NULL, '', 0), -- Argent Dawnbringer
(14605153, 97502, 1460, 7534, 8290, '12', 0, 0, 0, -1, 0, 1, 1125.81, 2191.18, 5.798, 1.916, 7200, 0, 0, 100, 0, NULL, 768, NULL, NULL, '', 0), -- Argent Dawnbringer
(14605154, 97502, 1460, 7534, 8290, '12', 0, 0, 0, -1, 0, 1, 1242.74, 2213.89, 11.121, 5.28, 7200, 0, 0, 100, 0, NULL, 768, NULL, NULL, '', 0), -- Argent Dawnbringer
(14605155, 94223, 1460, 7534, 8290, '12', 0, 0, 0, -1, 0, 1, 1224.67, 2187.52, 11.804, 1.682, 7200, 0, 0, 100, 0, NULL, 768, NULL, NULL, '', 0), -- Argent Dawnbringer
(14605156, 94223, 1460, 7534, 8290, '12', 0, 0, 0, -1, 0, 1, 1126.44, 2151.42, -2.467, 1.514, 7200, 0, 0, 100, 0, NULL, 768, NULL, NULL, '', 0), -- Argent Dawnbringer
(14605157, 94223, 1460, 7534, 8290, '12', 0, 0, 0, -1, 0, 1, 1054.71, 2170.26, 1.953, 0.677, 7200, 0, 0, 100, 0, NULL, 768, NULL, NULL, '', 0), -- Argent Dawnbringer
(14605158, 97502, 1460, 7534, 8290, '12', 0, 0, 0, -1, 0, 1, 1141.94, 2152.6, -4.177, 3.353, 7200, 0, 0, 100, 0, NULL, 768, NULL, NULL, '', 0), -- Argent Dawnbringer
(14605159, 105217, 1460, 7534, 8290, '12', 0, 0, 0, -1, 0, 0, 1089.42, 2340.49, 25.632, 0.571, 7200, 0, 0, 100, 0, NULL, 768, 2049, 8192, 'npc_broken_shore_scenery', 0), -- Argent Dawnbringer
(14605160, 105217, 1460, 7534, 8290, '12', 0, 0, 0, -1, 0, 0, 1093.3, 2341.35, 20.183, 0.691, 7200, 0, 0, 100, 0, NULL, 768, 2049, 8192, 'npc_broken_shore_scenery', 0), -- Argent Dawnbringer
(14605161, 105217, 1460, 7534, 8290, '12', 0, 0, 0, -1, 0, 0, 1086.76, 2342.63, 25.494, 5.385, 7200, 0, 0, 100, 0, NULL, 768, 2049, 8192, 'npc_broken_shore_scenery', 0), -- Argent Dawnbringer
(14605162, 105217, 1460, 7534, 8290, '12', 0, 0, 0, -1, 0, 0, 1107.76, 2322.55, 25.11, 0.52, 7200, 0, 0, 100, 0, NULL, 768, 2049, 8192, 'npc_broken_shore_scenery', 0), -- Argent Dawnbringer
(14605163, 105217, 1460, 7534, 8290, '12', 0, 0, 0, -1, 0, 0, 1094.95, 2308.29, 19.265, 3.779, 7200, 0, 0, 100, 0, NULL, 768, 2049, 8192, 'npc_broken_shore_scenery', 0), -- Argent Dawnbringer
(14605164, 105217, 1460, 7534, 8290, '12', 0, 0, 0, -1, 0, 0, 1079.2, 2297.83, 18.573, 5.46, 7200, 0, 0, 100, 0, NULL, 768, 2049, 8192, 'npc_broken_shore_scenery', 0), -- Argent Dawnbringer
(14605165, 105217, 1460, 7534, 8290, '12', 0, 0, 0, -1, 0, 0, 1005.76, 2254.88, 14.049, 0.704, 7200, 0, 0, 100, 0, NULL, 768, 2049, 8192, 'npc_broken_shore_scenery', 0), -- Argent Dawnbringer
(14605166, 105217, 1460, 7534, 8290, '12', 0, 0, 0, -1, 0, 0, 1022.4, 2289.06, 13.966, 5.24, 7200, 0, 0, 100, 0, NULL, 768, 2049, 8192, 'npc_broken_shore_scenery', 0), -- Argent Dawnbringer
(14605167, 105217, 1460, 7534, 8290, '12', 0, 0, 0, -1, 0, 0, 1040.45, 2273.65, 15.407, 2.88, 7200, 0, 0, 100, 0, NULL, 768, 2049, 8192, 'npc_broken_shore_scenery', 0), -- Argent Dawnbringer
(14605168, 105217, 1460, 7534, 8290, '12', 0, 0, 0, -1, 0, 0, 1070.48, 2259.16, 13.587, 3.855, 7200, 0, 0, 100, 0, NULL, 768, 2049, 8192, 'npc_broken_shore_scenery', 0), -- Argent Dawnbringer
(14605169, 105217, 1460, 7534, 8290, '12', 0, 0, 0, -1, 0, 0, 1085.33, 2245.28, 11.46, 6.099, 7200, 0, 0, 100, 0, NULL, 768, 2049, 8192, 'npc_broken_shore_scenery', 0), -- Argent Dawnbringer
(14605170, 105217, 1460, 7534, 8290, '12', 0, 0, 0, -1, 0, 0, 1138.9, 2230.42, 9.606, 5.775, 7200, 0, 0, 100, 0, NULL, 768, 2049, 8192, 'npc_broken_shore_scenery', 0), -- Argent Dawnbringer
(14605171, 105217, 1460, 7534, 8290, '12', 0, 0, 0, -1, 0, 0, 1209.35, 2246.89, 13.726, 4.439, 7200, 0, 0, 100, 0, NULL, 768, 2049, 8192, 'npc_broken_shore_scenery', 0), -- Argent Dawnbringer
(14605172, 105217, 1460, 7534, 8290, '12', 0, 0, 0, -1, 0, 0, 1255.08, 2244.84, 12.295, 0.806, 7200, 0, 0, 100, 0, NULL, 768, 2049, 8192, 'npc_broken_shore_scenery', 0), -- Argent Dawnbringer
(14605173, 105217, 1460, 7534, 8290, '12', 0, 0, 0, -1, 0, 0, 1317.04, 2263.16, 20.554, 0.217, 7200, 0, 0, 100, 0, NULL, 768, 2049, 8192, 'npc_broken_shore_scenery', 0), -- Argent Dawnbringer
(14605174, 105217, 1460, 7534, 8290, '12', 0, 0, 0, -1, 0, 0, 1153.32, 2229.69, 10.456, 1.029, 7200, 0, 0, 100, 0, NULL, 768, 2049, 8192, 'npc_broken_shore_scenery', 0), -- Argent Dawnbringer
(14605175, 105217, 1460, 7534, 8290, '12', 0, 0, 0, -1, 0, 0, 1132.51, 2186.86, 7.567, 2.7, 7200, 0, 0, 100, 0, NULL, 768, 2049, 8192, 'npc_broken_shore_scenery', 0), -- Argent Dawnbringer
(14605176, 105217, 1460, 7534, 8290, '12', 0, 0, 0, -1, 0, 0, 1380.13, 2240.97, 29.952, 2.166, 7200, 0, 0, 100, 0, NULL, 768, 2049, 8192, 'npc_broken_shore_scenery', 0), -- Argent Dawnbringer
(14605177, 92074, 1460, 7534, 8290, '12', 0, 0, 0, -1, 0, 1, 1090.6, 2347.07, 19.697, 0.642, 7200, 0, 0, 100, 0, NULL, 768, NULL, NULL, 'npc_broken_shore_scenery', 0), -- Alliance Priest
(14605178, 92074, 1460, 7534, 8290, '12', 0, 0, 0, -1, 0, 1, 1100.13, 2354.32, 19.941, 3.8, 7200, 0, 0, 100, 0, NULL, 768, NULL, NULL, 'npc_broken_shore_scenery', 0); -- Alliance Priest

INSERT INTO `creature_addon` (`guid`, `PathId`, `StandState`, `SheathState`, `emote`, `auras`) VALUES
(14605002, 0, 0, 1, 0, '186571'),
(14605010, 0, 0, 1, 0, ''),
(14605011, 0, 0, 1, 0, ''),
(14605012, 0, 0, 1, 0, ''),
(14605013, 0, 0, 1, 0, ''),
(14605014, 0, 0, 1, 0, ''),
(14605015, 0, 0, 1, 0, ''),
(14605016, 0, 0, 1, 0, ''),
(14605017, 0, 0, 1, 0, ''),
(14605018, 0, 0, 1, 0, ''),
(14605019, 0, 0, 1, 0, ''),
(14605020, 0, 0, 1, 0, ''),
(14605021, 0, 0, 1, 0, ''),
(14605022, 0, 0, 1, 0, ''),
(14605023, 0, 0, 1, 0, ''),
(14605024, 0, 0, 1, 0, ''),
(14605025, 0, 0, 1, 0, ''),
(14605026, 0, 0, 1, 0, ''),
(14605027, 0, 0, 1, 0, ''),
(14605028, 0, 0, 1, 0, ''),
(14605029, 0, 0, 1, 0, ''),
(14605030, 0, 0, 1, 0, ''),
(14605031, 0, 0, 1, 0, ''),
(14605032, 0, 0, 1, 0, ''),
(14605033, 0, 0, 1, 0, ''),
(14605034, 0, 0, 1, 0, ''),
(14605035, 0, 0, 1, 0, ''),
(14605036, 0, 0, 1, 0, ''),
(14605037, 0, 0, 1, 0, ''),
(14605038, 0, 0, 1, 0, ''),
(14605039, 0, 0, 1, 0, ''),
(14605040, 0, 0, 1, 0, ''),
(14605041, 0, 0, 1, 0, ''),
(14605042, 0, 0, 1, 0, ''),
(14605043, 0, 0, 1, 0, ''),
(14605044, 0, 0, 1, 0, ''),
(14605045, 0, 0, 1, 0, ''),
(14605046, 0, 0, 1, 0, ''),
(14605047, 0, 0, 1, 0, ''),
(14605048, 0, 0, 1, 0, ''),
(14605049, 0, 0, 1, 0, ''),
(14605050, 0, 0, 1, 0, ''),
(14605051, 0, 0, 1, 0, ''),
(14605052, 0, 0, 1, 0, ''),
(14605053, 0, 0, 1, 0, ''),
(14605054, 0, 0, 1, 0, ''),
(14605055, 0, 0, 1, 0, ''),
(14605056, 0, 0, 1, 0, ''),
(14605057, 0, 0, 1, 0, ''),
(14605058, 0, 0, 1, 0, ''),
(14605059, 0, 0, 1, 0, ''),
(14605060, 0, 0, 1, 0, ''),
(14605061, 0, 0, 1, 0, ''),
(14605062, 0, 0, 1, 0, ''),
(14605063, 0, 0, 1, 0, ''),
(14605064, 0, 0, 1, 0, ''),
(14605065, 0, 0, 1, 572, ''),
(14605066, 0, 0, 1, 572, ''),
(14605067, 0, 0, 1, 0, ''),
(14605068, 0, 0, 1, 0, ''),
(14605069, 0, 0, 1, 0, ''),
(14605070, 0, 0, 1, 0, ''),
(14605071, 0, 0, 1, 0, ''),
(14605072, 0, 0, 1, 0, ''),
(14605073, 0, 0, 1, 0, ''),
(14605074, 0, 0, 1, 0, ''),
(14605075, 0, 0, 1, 0, ''),
(14605076, 0, 0, 1, 0, ''),
(14605077, 0, 0, 1, 0, ''),
(14605078, 0, 0, 1, 0, ''),
(14605079, 0, 0, 1, 0, ''),
(14605080, 0, 0, 1, 0, ''),
(14605081, 0, 0, 1, 0, ''),
(14605082, 0, 0, 1, 0, ''),
(14605083, 0, 0, 1, 0, ''),
(14605084, 0, 0, 1, 0, ''),
(14605085, 0, 0, 1, 0, ''),
(14605086, 0, 0, 1, 0, ''),
(14605087, 0, 0, 1, 0, ''),
(14605088, 0, 0, 1, 0, ''),
(14605089, 0, 0, 1, 0, ''),
(14605090, 0, 0, 1, 0, ''),
(14605091, 0, 0, 1, 0, ''),
(14605092, 0, 0, 1, 0, ''),
(14605093, 0, 0, 1, 0, ''),
(14605094, 0, 0, 1, 0, ''),
(14605095, 0, 0, 1, 0, ''),
(14605096, 0, 0, 1, 0, ''),
(14605097, 0, 0, 1, 0, ''),
(14605098, 0, 0, 1, 0, ''),
(14605099, 0, 0, 1, 0, ''),
(14605100, 0, 0, 1, 0, ''),
(14605101, 0, 0, 1, 0, ''),
(14605102, 0, 0, 1, 0, ''),
(14605103, 0, 0, 1, 0, ''),
(14605104, 0, 0, 1, 0, ''),
(14605105, 0, 0, 1, 0, ''),
(14605106, 0, 0, 1, 0, ''),
(14605107, 0, 0, 1, 0, ''),
(14605108, 0, 0, 1, 0, ''),
(14605109, 0, 0, 1, 0, ''),
(14605110, 0, 0, 1, 0, ''),
(14605111, 0, 0, 1, 0, ''),
(14605112, 0, 0, 1, 0, ''),
(14605113, 0, 0, 1, 0, ''),
(14605114, 0, 0, 1, 0, ''),
(14605115, 0, 0, 1, 0, ''),
(14605116, 0, 0, 1, 0, ''),
(14605117, 0, 0, 1, 0, ''),
(14605118, 0, 0, 1, 0, ''),
(14605119, 0, 0, 1, 0, ''),
(14605120, 0, 0, 1, 0, ''),
(14605121, 0, 0, 1, 0, ''),
(14605122, 0, 0, 1, 0, ''),
(14605123, 0, 0, 1, 572, ''),
(14605124, 0, 0, 1, 0, ''),
(14605125, 0, 0, 1, 0, ''),
(14605126, 0, 0, 1, 0, ''),
(14605127, 0, 0, 1, 0, ''),
(14605128, 0, 0, 1, 0, ''),
(14605129, 0, 0, 1, 0, ''),
(14605130, 0, 0, 1, 0, ''),
(14605131, 0, 0, 1, 0, ''),
(14605132, 0, 0, 1, 0, ''),
(14605133, 0, 0, 1, 0, ''),
(14605134, 0, 0, 1, 0, ''),
(14605135, 0, 0, 1, 0, ''),
(14605136, 0, 0, 1, 0, ''),
(14605137, 0, 0, 1, 0, ''),
(14605138, 0, 0, 1, 0, ''),
(14605139, 0, 0, 1, 0, ''),
(14605140, 0, 0, 1, 0, ''),
(14605141, 0, 0, 1, 0, ''),
(14605142, 0, 0, 1, 0, ''),
(14605143, 0, 0, 1, 0, ''),
(14605144, 0, 0, 1, 0, ''),
(14605145, 0, 0, 1, 0, ''),
(14605146, 0, 0, 1, 0, ''),
(14605147, 0, 0, 1, 0, ''),
(14605148, 0, 0, 1, 0, ''),
(14605149, 0, 0, 1, 0, ''),
(14605150, 0, 0, 1, 0, ''),
(14605151, 0, 0, 1, 0, ''),
(14605152, 0, 0, 1, 0, ''),
(14605153, 0, 0, 1, 0, ''),
(14605154, 0, 0, 1, 0, ''),
(14605155, 0, 0, 1, 0, ''),
(14605156, 0, 0, 1, 0, ''),
(14605157, 0, 0, 1, 0, ''),
(14605158, 0, 0, 1, 0, ''),
(14605159, 0, 0, 1, 0, '186571'),
(14605160, 0, 0, 1, 0, '186571'),
(14605161, 0, 0, 1, 0, '186571'),
(14605162, 0, 0, 1, 0, '186571'),
(14605163, 0, 0, 1, 0, '186571'),
(14605164, 0, 0, 1, 0, '186571'),
(14605165, 0, 0, 1, 0, '186571'),
(14605166, 0, 0, 1, 0, '186571'),
(14605167, 0, 0, 1, 0, '186571'),
(14605168, 0, 0, 1, 0, '186571'),
(14605169, 0, 0, 1, 0, '186571'),
(14605170, 0, 0, 1, 0, '186571'),
(14605171, 0, 0, 1, 0, '186571'),
(14605172, 0, 0, 1, 0, '186571'),
(14605173, 0, 0, 1, 0, '186571'),
(14605174, 0, 0, 1, 0, '186571'),
(14605175, 0, 0, 1, 0, '186571'),
(14605176, 0, 0, 1, 0, '186571'),
(14605177, 0, 0, 1, 0, ''),
(14605178, 0, 0, 1, 0, '');

INSERT INTO `spawn_group` (`groupId`, `spawnType`, `spawnId`) VALUES
(14605, 0, 14605001),
(14605, 0, 14605002),
(14605, 0, 14605010),
(14605, 0, 14605011),
(14605, 0, 14605012),
(14605, 0, 14605013),
(14605, 0, 14605014),
(14605, 0, 14605015),
(14605, 0, 14605016),
(14605, 0, 14605017),
(14605, 0, 14605018),
(14605, 0, 14605019),
(14605, 0, 14605020),
(14605, 0, 14605021),
(14605, 0, 14605022),
(14605, 0, 14605023),
(14605, 0, 14605024),
(14605, 0, 14605025),
(14605, 0, 14605026),
(14605, 0, 14605027),
(14605, 0, 14605028),
(14605, 0, 14605029),
(14605, 0, 14605030),
(14605, 0, 14605031),
(14605, 0, 14605032),
(14605, 0, 14605033),
(14605, 0, 14605034),
(14605, 0, 14605035),
(14605, 0, 14605036),
(14605, 0, 14605037),
(14605, 0, 14605038),
(14605, 0, 14605039),
(14605, 0, 14605040),
(14605, 0, 14605041),
(14605, 0, 14605042),
(14605, 0, 14605043),
(14605, 0, 14605044),
(14605, 0, 14605045),
(14605, 0, 14605046),
(14605, 0, 14605047),
(14605, 0, 14605048),
(14605, 0, 14605049),
(14605, 0, 14605050),
(14605, 0, 14605051),
(14605, 0, 14605052),
(14605, 0, 14605053),
(14605, 0, 14605054),
(14605, 0, 14605055),
(14605, 0, 14605056),
(14605, 0, 14605057),
(14605, 0, 14605058),
(14605, 0, 14605059),
(14605, 0, 14605060),
(14605, 0, 14605061),
(14605, 0, 14605062),
(14605, 0, 14605063),
(14605, 0, 14605064),
(14605, 0, 14605065),
(14605, 0, 14605066),
(14605, 0, 14605067),
(14605, 0, 14605068),
(14605, 0, 14605069),
(14605, 0, 14605070),
(14605, 0, 14605071),
(14605, 0, 14605072),
(14605, 0, 14605073),
(14605, 0, 14605074),
(14605, 0, 14605075),
(14605, 0, 14605076),
(14605, 0, 14605077),
(14605, 0, 14605078),
(14605, 0, 14605079),
(14605, 0, 14605080),
(14605, 0, 14605081),
(14605, 0, 14605082),
(14605, 0, 14605083),
(14605, 0, 14605084),
(14605, 0, 14605085),
(14605, 0, 14605086),
(14605, 0, 14605087),
(14605, 0, 14605088),
(14605, 0, 14605089),
(14605, 0, 14605090),
(14605, 0, 14605091),
(14605, 0, 14605092),
(14605, 0, 14605093),
(14605, 0, 14605094),
(14605, 0, 14605095),
(14605, 0, 14605096),
(14605, 0, 14605097),
(14605, 0, 14605098),
(14605, 0, 14605099),
(14605, 0, 14605100),
(14605, 0, 14605101),
(14605, 0, 14605102),
(14605, 0, 14605103),
(14605, 0, 14605104),
(14605, 0, 14605105),
(14605, 0, 14605106),
(14605, 0, 14605107),
(14605, 0, 14605108),
(14605, 0, 14605109),
(14605, 0, 14605110),
(14605, 0, 14605111),
(14605, 0, 14605112),
(14605, 0, 14605113),
(14605, 0, 14605114),
(14605, 0, 14605115),
(14605, 0, 14605116),
(14605, 0, 14605117),
(14605, 0, 14605118),
(14605, 0, 14605119),
(14605, 0, 14605120),
(14605, 0, 14605121),
(14605, 0, 14605122),
(14605, 0, 14605123),
(14605, 0, 14605124),
(14605, 0, 14605125),
(14605, 0, 14605126),
(14605, 0, 14605127),
(14605, 0, 14605128),
(14605, 0, 14605129),
(14605, 0, 14605130),
(14605, 0, 14605131),
(14605, 0, 14605132),
(14605, 0, 14605133),
(14605, 0, 14605134),
(14605, 0, 14605135),
(14605, 0, 14605136),
(14605, 0, 14605137),
(14605, 0, 14605138),
(14605, 0, 14605139),
(14605, 0, 14605140),
(14605, 0, 14605141),
(14605, 0, 14605142),
(14605, 0, 14605143),
(14605, 0, 14605144),
(14605, 0, 14605145),
(14605, 0, 14605146),
(14605, 0, 14605147),
(14605, 0, 14605148),
(14605, 0, 14605149),
(14605, 0, 14605150),
(14605, 0, 14605151),
(14605, 0, 14605152),
(14605, 0, 14605153),
(14605, 0, 14605154),
(14605, 0, 14605155),
(14605, 0, 14605156),
(14605, 0, 14605157),
(14605, 0, 14605158),
(14605, 0, 14605159),
(14605, 0, 14605160),
(14605, 0, 14605161),
(14605, 0, 14605162),
(14605, 0, 14605163),
(14605, 0, 14605164),
(14605, 0, 14605165),
(14605, 0, 14605166),
(14605, 0, 14605167),
(14605, 0, 14605168),
(14605, 0, 14605169),
(14605, 0, 14605170),
(14605, 0, 14605171),
(14605, 0, 14605172),
(14605, 0, 14605173),
(14605, 0, 14605174),
(14605, 0, 14605175),
(14605, 0, 14605176),
(14605, 0, 14605177),
(14605, 0, 14605178);

-- Its Legion Cages, the cannons that its Anchoring Crystals hold, and the Legion Portals of its Eredar Chaos Guards
DELETE FROM `gameobject` WHERE `guid` BETWEEN 14605000 AND 14605099;
DELETE FROM `spawn_group` WHERE `spawnType`=1 AND `spawnId` BETWEEN 14605000 AND 14605099;
INSERT INTO `gameobject` (`guid`, `id`, `map`, `zoneId`, `areaId`, `spawnDifficulties`, `position_x`, `position_y`, `position_z`, `orientation`, `rotation0`, `rotation1`, `rotation2`, `rotation3`, `spawntimesecs`, `animprogress`, `state`, `VerifiedBuild`) VALUES
(14605000, 240214, 1460, 7534, 8290, '12', 1103.5, 2229.4, 9.7, 3.3, -0.090033, -0.008003, -0.991362, 0.095035, 7200, 255, 1, 0), -- Siege Cannon
(14605001, 240214, 1460, 7534, 8290, '12', 1175.2, 2237.3, 11.8, 3.4, -0.048003, -0.017001, -0.992059, 0.115007, 7200, 255, 1, 0), -- Siege Cannon
(14605002, 240214, 1460, 7534, 8290, '12', 1262.4, 2252.1, 11.5, 3.3, -0.027004, -0.012002, -0.995132, 0.094013, 7200, 255, 1, 0), -- Siege Cannon
(14605003, 240215, 1460, 7534, 8290, '12', 1228.8, 2325.8, 17.9, 0, 0.0, 0.0, 0.0, 1.0, 7200, 255, 1, 0), -- demon altar
(14605004, 240535, 1460, 7534, 8290, '12', 957.1, 2247.9, 18, 5.6, 0.0, 0.0, -0.323122, 0.946357, 7200, 255, 1, 0), -- Legion Cage
(14605005, 240535, 1460, 7534, 8290, '12', 976.9, 2260.3, 15, 5.1, 0.0, 0.0, -0.576879, 0.816829, 7200, 255, 1, 0), -- Legion Cage
(14605006, 240535, 1460, 7534, 8290, '12', 983.1, 2204.2, 11.3, 1.8, 0.0, 0.0, 0.783011, 0.622008, 7200, 255, 1, 0), -- Legion Cage
(14605007, 240535, 1460, 7534, 8290, '12', 995.6, 2205.4, 11.2, 1.8, 0.0, 0.0, 0.783011, 0.622008, 7200, 255, 1, 0), -- Legion Cage
(14605008, 240535, 1460, 7534, 8290, '12', 999.9, 2253.8, 13.8, 0.9, 0.0, 0.0, 0.448013, 0.894027, 7200, 255, 1, 0), -- Legion Cage
(14605009, 240535, 1460, 7534, 8290, '12', 1014.6, 2287.4, 13.2, 5.3, 0.0, 0.0, -0.465128, 0.885243, 7200, 255, 1, 0), -- Legion Cage
(14605010, 240535, 1460, 7534, 8290, '12', 1022.8, 2192.9, 6.1, 1.6, 0.0, 0.0, 0.719987, 0.693988, 7200, 255, 1, 0), -- Legion Cage
(14605011, 240535, 1460, 7534, 8290, '12', 1027.9, 2289.4, 13, 4.6, 0.0, 0.0, -0.732152, 0.681141, 7200, 255, 1, 0), -- Legion Cage
(14605012, 240535, 1460, 7534, 8290, '12', 1054.7, 2170.3, 1.9, 0.7, 0.0, 0.0, 0.332088, 0.943249, 7200, 255, 1, 0), -- Legion Cage
(14605013, 240535, 1460, 7534, 8290, '12', 1067, 2230.1, 7.6, 3.6, 0.0, 0.0, -0.978326, 0.207069, 7200, 255, 1, 0), -- Legion Cage
(14605014, 240535, 1460, 7534, 8290, '12', 1084.4, 2214.4, 7.5, 4.7, 0.0, 0.0, -0.722924, 0.690927, 7200, 255, 1, 0), -- Legion Cage
(14605015, 240535, 1460, 7534, 8290, '12', 1112.7, 2281.6, 12.9, 4.2, 0.0, 0.0, -0.858989, 0.511994, 7200, 255, 1, 0), -- Legion Cage
(14605016, 240535, 1460, 7534, 8290, '12', 1125.8, 2191.2, 5.7, 1.9, 0.0, 0.0, 0.818103, 0.575072, 7200, 255, 1, 0), -- Legion Cage
(14605017, 240535, 1460, 7534, 8290, '12', 1126.4, 2151.4, -2.6, 1.5, 0.0, 0.0, 0.686829, 0.726819, 7200, 255, 1, 0), -- Legion Cage
(14605018, 240535, 1460, 7534, 8290, '12', 1141.9, 2152.6, -4.3, 3.4, 0.0, 0.0, -0.994467, 0.105049, 7200, 255, 1, 0), -- Legion Cage
(14605019, 240535, 1460, 7534, 8290, '12', 1187, 2205.1, 9.8, 1.8, 0.0, 0.0, 0.791768, 0.610821, 7200, 255, 1, 0), -- Legion Cage
(14605020, 240535, 1460, 7534, 8290, '12', 1214.6, 2298.3, 16.1, 0.3, 0.0, 0.0, 0.159044, 0.987272, 7200, 255, 1, 0), -- Legion Cage
(14605021, 240535, 1460, 7534, 8290, '12', 1224.7, 2187.5, 11.7, 1.7, 0.0, 0.0, 0.745032, 0.667029, 7200, 255, 1, 0), -- Legion Cage
(14605022, 240535, 1460, 7534, 8290, '12', 1227.9, 2213.9, 11.1, 5.3, 0.0, 0.0, -0.489121, 0.872216, 7200, 255, 1, 0), -- Legion Cage
(14605023, 240535, 1460, 7534, 8290, '12', 1236.1, 2326.4, 16, 4.6, 0.0, 0.0, -0.75301, 0.658009, 7200, 255, 1, 0), -- Legion Cage
(14605024, 240535, 1460, 7534, 8290, '12', 1242.7, 2213.9, 11, 5.3, 0.0, 0.0, -0.480882, 0.876785, 7200, 255, 1, 0), -- Legion Cage
(14605025, 240535, 1460, 7534, 8290, '12', 1258.9, 2329.2, 20, 6, 0.0, 0.0, -0.158069, 0.987428, 7200, 255, 1, 0), -- Legion Cage
(14605026, 240535, 1460, 7534, 8290, '12', 1328.7, 2340.2, 29.3, 3.7, 0.0, 0.0, -0.962013, 0.273004, 7200, 255, 1, 0), -- Legion Cage
(14605027, 248819, 1460, 7534, 8290, '12', 1093.3, 2341.4, 20.1, 0.7, 0.0, 0.0, 0.338932, 0.940811, 7200, 255, 1, 0), -- Legion Cage
(14605028, 248819, 1460, 7534, 8290, '12', 1104, 2324.8, 20.4, 1.4, 0.0, 0.0, 0.629802, 0.776756, 7200, 255, 1, 0), -- Legion Cage
(14605029, 254015, 1460, 7534, 8290, '12', 1002.3, 2179, 5.7, 0.9, 0.0, 0.0, 0.414933, 0.909852, 7200, 255, 1, 0), -- Legion Portal
(14605030, 254016, 1460, 7534, 8290, '12', 1072, 2153.8, -0.7, 1.6, 0.0, 0.0, 0.725374, 0.688355, 7200, 255, 1, 0), -- Legion Portal
(14605031, 254017, 1460, 7534, 8290, '12', 1277.5, 2351.9, 21.4, 4.8, 0.0, 0.0, -0.662811, 0.748787, 7200, 255, 1, 0), -- Legion Portal
(14605032, 254018, 1460, 7534, 8290, '12', 1094.4, 2182.2, 3, 2, 0.0, 0.0, 0.852515, 0.522703, 7200, 255, 1, 0); -- Legion Portal

INSERT INTO `spawn_group` (`groupId`, `spawnType`, `spawnId`) VALUES
(14605, 1, 14605000),
(14605, 1, 14605001),
(14605, 1, 14605002),
(14605, 1, 14605003),
(14605, 1, 14605004),
(14605, 1, 14605005),
(14605, 1, 14605006),
(14605, 1, 14605007),
(14605, 1, 14605008),
(14605, 1, 14605009),
(14605, 1, 14605010),
(14605, 1, 14605011),
(14605, 1, 14605012),
(14605, 1, 14605013),
(14605, 1, 14605014),
(14605, 1, 14605015),
(14605, 1, 14605016),
(14605, 1, 14605017),
(14605, 1, 14605018),
(14605, 1, 14605019),
(14605, 1, 14605020),
(14605, 1, 14605021),
(14605, 1, 14605022),
(14605, 1, 14605023),
(14605, 1, 14605024),
(14605, 1, 14605025),
(14605, 1, 14605026),
(14605, 1, 14605027),
(14605, 1, 14605028),
(14605, 1, 14605029),
(14605, 1, 14605030),
(14605, 1, 14605031),
(14605, 1, 14605032);

-- What the city's demons do in a fight. How often is from the sniff, as far as it shows more than one cast.
UPDATE `creature_template` SET `AIName`='SmartAI', `ScriptName`='' WHERE `entry` IN (90506, 91967, 94189, 94190, 97510, 100621, 102696, 102701, 102703, 102704, 102705, 102706, 105205, 110614, 110616, 110617, 111074, 113130, 113131);
DELETE FROM `smart_scripts` WHERE `source_type`=0 AND `entryorguid` IN (90506, 91967, 94189, 94190, 97510, 100621, 102696, 102701, 102703, 102704, 102705, 102706, 105205, 110614, 110616, 110617, 111074, 113130, 113131);
INSERT INTO `smart_scripts` (`entryorguid`, `source_type`, `id`, `link`, `Difficulties`, `event_type`, `event_phase_mask`, `event_chance`, `event_flags`, `event_param1`, `event_param2`, `event_param3`, `event_param4`, `event_param5`, `event_param_string`, `action_type`, `action_param1`, `action_param2`, `target_type`, `comment`) VALUES
(102706, 0, 0, 0, '', 0, 0, 100, 0, 3000, 6000, 9000, 14000, 0, '', 11, 182566, 0, 2, 'Grinning Shadowstalker - In Combat - Cast Arcane Bite'),
(102706, 0, 1, 0, '', 0, 0, 100, 0, 3000, 6000, 16000, 18000, 0, '', 11, 204337, 0, 1, 'Grinning Shadowstalker - In Combat - Cast Mana Rage'),
(111074, 0, 0, 0, '', 0, 0, 100, 0, 3000, 6000, 9000, 14000, 0, '', 11, 182566, 0, 2, 'Grinning Shadowstalker - In Combat - Cast Arcane Bite'),
(111074, 0, 1, 0, '', 0, 0, 100, 0, 3000, 6000, 16000, 18000, 0, '', 11, 204337, 0, 1, 'Grinning Shadowstalker - In Combat - Cast Mana Rage'),
(110616, 0, 0, 0, '', 0, 0, 100, 0, 3000, 4500, 3000, 4500, 0, '', 11, 183345, 0, 2, 'Dark Worshipper - In Combat - Cast Shadow Bolt'),
(110616, 0, 1, 0, '', 0, 0, 100, 0, 3000, 6000, 20000, 30000, 0, '', 11, 202936, 0, 1, 'Dark Worshipper - In Combat - Cast Summon Lesser Demons'),
(110617, 0, 0, 0, '', 0, 0, 100, 0, 3000, 6000, 5000, 8000, 0, '', 11, 202821, 0, 2, 'Shadowsworn Harbinger - In Combat - Cast Shadowstrike'),
(110617, 0, 1, 0, '', 0, 0, 100, 0, 3000, 6000, 14000, 20000, 0, '', 11, 202703, 0, 1, 'Shadowsworn Harbinger - In Combat - Cast Defiled Consecration'),
(102703, 0, 0, 0, '', 0, 0, 100, 0, 3000, 6000, 7000, 11000, 0, '', 11, 218620, 0, 2, 'Fel Lord Dukaz - In Combat - Cast Fel Smash'),
(102704, 0, 0, 0, '', 0, 0, 100, 0, 3000, 6000, 7000, 11000, 0, '', 11, 218620, 0, 2, 'Fel Lord Zarnoz - In Combat - Cast Fel Smash'),
(102705, 0, 0, 0, '', 0, 0, 100, 0, 3000, 6000, 7000, 11000, 0, '', 11, 218620, 0, 2, 'Fel Lord Rakaz - In Combat - Cast Fel Smash'),
(94190, 0, 0, 0, '', 0, 0, 100, 0, 3000, 6000, 9000, 14000, 0, '', 11, 218621, 0, 2, 'Burning Sentry - In Combat - Cast Fel Eruption'),
(113130, 0, 0, 0, '', 0, 0, 100, 0, 3000, 6000, 9000, 14000, 0, '', 11, 218621, 0, 2, 'Burning Sentry - In Combat - Cast Fel Eruption'),
(94189, 0, 0, 0, '', 0, 0, 100, 0, 2400, 2800, 2400, 2800, 0, '', 11, 218763, 0, 2, 'Living Felblaze - In Combat - Cast Mass Incineration'),
(113131, 0, 0, 0, '', 0, 0, 100, 0, 2400, 2800, 2400, 2800, 0, '', 11, 218763, 0, 2, 'Living Felblaze - In Combat - Cast Mass Incineration'),
(91967, 0, 0, 0, '', 0, 0, 100, 0, 3000, 6000, 17000, 22000, 0, '', 11, 218765, 0, 1, 'Infernal Siegebreaker - In Combat - Cast Fel Immolation'),
(97510, 0, 0, 0, '', 0, 0, 100, 0, 3000, 6000, 9000, 13000, 0, '', 11, 183378, 0, 2, 'Soulbound Destructor - In Combat - Cast Torrent of Shadow'),
(100621, 0, 0, 0, '', 0, 0, 100, 0, 3000, 6000, 14000, 16000, 0, '', 11, 218760, 0, 1, 'Mother Virila - In Combat - Cast Fel Rain'),
(90506, 0, 0, 0, '', 0, 0, 100, 0, 3000, 6000, 5000, 7000, 0, '', 11, 180327, 0, 2, 'Felfire Imp - In Combat - Cast Felfire Bolt'),
(102696, 0, 0, 0, '', 0, 0, 100, 0, 3000, 6000, 5000, 8000, 0, '', 11, 203609, 0, 2, 'Felslag Imp - In Combat - Cast Immolating Blast'),
(102696, 0, 1, 0, '', 0, 0, 100, 0, 3000, 6000, 12000, 18000, 0, '', 11, 181947, 0, 2, 'Felslag Imp - In Combat - Cast Fel Slagblast'),
(110614, 0, 0, 0, '', 0, 0, 100, 0, 3000, 6000, 12000, 13000, 0, '', 11, 207422, 0, 2, 'Malificus - In Combat - Cast Shadow Bolt Volley'),
(110614, 0, 1, 0, '', 0, 0, 100, 0, 3000, 6000, 25000, 30000, 0, '', 11, 217003, 0, 1, 'Malificus - In Combat - Cast Slumber Fog'),
(110614, 0, 2, 0, '', 0, 0, 100, 0, 3000, 6000, 17000, 22000, 0, '', 11, 224981, 0, 2, 'Malificus - In Combat - Cast Carrion Swarm'),
(102701, 0, 0, 0, '', 0, 0, 100, 0, 3000, 6000, 12000, 12500, 0, '', 11, 183707, 0, 1, 'Mo''arg Painbringer - In Combat - Cast Erupting Slam'),
(105205, 0, 0, 0, '', 0, 0, 100, 0, 3000, 6000, 12000, 12500, 0, '', 11, 183707, 0, 1, 'Mo''arg Spinebreaker - In Combat - Cast Erupting Slam');

DELETE FROM `spell_script_names` WHERE `spell_id` IN (185595);
INSERT INTO `spell_script_names` (`spell_id`, `ScriptName`) VALUES
(185595, 'spell_broken_shore_gateway_destruction');

-- Broken Shore scenario (map 1460), Alliance side: Highlord Tirion Fordring, Krosus and Gul'dan, as in a retail sniff (12.1.7.71586). It is one
-- run, of a later version than this server's: what is here was checked against the client data of 7.3.5.

DELETE FROM `conversation_template` WHERE `Id` IN (1788, 1794, 3581, 3582, 3583, 3584, 3585, 3591);
DELETE FROM `conversation_actors` WHERE `ConversationId` IN (1788, 1794, 3581, 3582, 3583, 3584, 3585, 3591);
DELETE FROM `conversation_line_template` WHERE `Id` IN (3805, 7966, 3813, 3804, 7967, 3828, 3826, 8001, 8002, 8008, 8003, 8004, 8005, 8006, 8009, 8010, 8011, 8013, 8012, 8021, 8014, 8032, 8033, 8034);
INSERT INTO `conversation_template` (`Id`, `FirstLineID`, `LastLineEndTime`, `Flags`, `ScriptName`, `VerifiedBuild`) VALUES
(1788, 3805, 34949, 4, '', 0),
(1794, 7967, 16667, 4, '', 0),
(3581, 8001, 12939, 4, '', 0),
(3582, 8003, 8554, 4, '', 0),
(3583, 8005, 7926, 4, '', 0),
(3584, 8009, 13687, 4, '', 0),
(3585, 8013, 11887, 4, '', 0),
(3591, 8032, 27217, 4, '', 0);

INSERT INTO `conversation_actors` (`ConversationId`, `ConversationActorId`, `ConversationActorGuid`, `Idx`, `CreatureId`, `CreatureDisplayInfoId`, `NoActorObject`, `ActivePlayerObject`, `VerifiedBuild`) VALUES
(1788, 47730, 14600300, 0, 0, 0, 0, 0, 0), -- King Varian Wrynn
(1788, 48139, 14601400, 1, 0, 0, 0, 0, 0), -- Lady Sylvanas Windrunner
(1788, 48365, 14600600, 2, 0, 0, 0, 0, 0), -- Highlord Tirion Fordring
(1788, 52369, 14600601, 3, 0, 0, 0, 0, 0), -- Gul'dan
(1794, 48116, 14601401, 0, 0, 0, 0, 0, 0), -- Thrall
(1794, 47538, 14601100, 1, 0, 0, 0, 0, 0), -- Lady Jaina Proudmoore
(1794, 52369, 14600601, 2, 0, 0, 0, 0, 0), -- Gul'dan
(3581, 47730, 14600300, 0, 0, 0, 0, 0, 0), -- King Varian Wrynn
(3581, 48139, 14601400, 1, 0, 0, 0, 0, 0), -- Lady Sylvanas Windrunner
(3581, 47538, 14601100, 2, 0, 0, 0, 0, 0), -- Lady Jaina Proudmoore
(3582, 48139, 14601400, 0, 0, 0, 0, 0, 0), -- Lady Sylvanas Windrunner
(3582, 47730, 14600300, 1, 0, 0, 0, 0, 0), -- King Varian Wrynn
(3583, 47730, 14600300, 0, 0, 0, 0, 0, 0), -- King Varian Wrynn
(3583, 48139, 14601400, 1, 0, 0, 0, 0, 0), -- Lady Sylvanas Windrunner
(3584, 47730, 14600300, 0, 0, 0, 0, 0, 0), -- King Varian Wrynn
(3584, 48139, 14601400, 1, 0, 0, 0, 0, 0), -- Lady Sylvanas Windrunner
(3585, 48139, 14601400, 0, 0, 0, 0, 0, 0), -- Lady Sylvanas Windrunner
(3585, 47730, 14600300, 1, 0, 0, 0, 0, 0), -- King Varian Wrynn
(3591, 47730, 14600300, 0, 0, 0, 0, 0, 0), -- King Varian Wrynn
(3591, 48139, 14601400, 1, 0, 0, 0, 0, 0), -- Lady Sylvanas Windrunner
(3591, 52369, 14600601, 2, 0, 0, 0, 0, 0); -- Gul'dan

INSERT INTO `conversation_line_template` (`Id`, `StartTime`, `UiCameraID`, `ActorIdx`, `Flags`, `VerifiedBuild`) VALUES
(3805, 0, 0, 0, 0, 0),
(7966, 1990, 0, 1, 0, 0),
(3813, 6458, 0, 2, 0, 0),
(3804, 12128, 0, 3, 0, 0),
(7967, 0, 0, 0, 0, 0),
(3828, 2295, 0, 1, 0, 0),
(3826, 4116, 0, 2, 0, 0),
(8001, 0, 0, 0, 0, 0),
(8002, 3186, 0, 1, 0, 0),
(8008, 9055, 0, 2, 0, 0),
(8003, 0, 0, 0, 0, 0),
(8004, 3214, 0, 1, 0, 0),
(8005, 0, 0, 0, 0, 0),
(8006, 3617, 0, 1, 0, 0),
(8009, 0, 0, 0, 0, 0),
(8010, 3316, 0, 1, 0, 0),
(8011, 10299, 0, 0, 0, 0),
(8013, 0, 0, 0, 0, 0),
(8012, 3459, 0, 1, 0, 0),
(8021, 7121, 0, 0, 0, 0),
(8014, 9853, 0, 1, 0, 0),
(8032, 0, 0, 0, 0, 0),
(8033, 8401, 0, 1, 0, 0),
(8034, 12511, 0, 2, 0, 0);

DELETE FROM `creature_text` WHERE `CreatureID`=90713 AND `GroupID` IN (9, 10, 11, 13, 14, 15, 16, 17, 18, 19, 20, 23);
DELETE FROM `creature_text` WHERE `CreatureID`=90714 AND `GroupID` IN (15, 16, 17, 18);
DELETE FROM `creature_text` WHERE `CreatureID`=90709 AND `GroupID` IN (0, 1, 2, 3, 4, 5, 6, 7);
DELETE FROM `creature_text` WHERE `CreatureID`=90711 AND `GroupID` IN (0);
DELETE FROM `creature_text` WHERE `CreatureID`=91951 AND `GroupID` IN (0);
DELETE FROM `creature_text` WHERE `CreatureID`=94276 AND `GroupID` IN (0, 2, 5);

-- The three of the Legion's lords who speak
DELETE FROM `creature_text` WHERE `CreatureID` IN (105179, 91902, 90688, 93719);
INSERT INTO `creature_text` (`CreatureID`, `GroupID`, `ID`, `Text`, `Type`, `Language`, `Probability`, `Emote`, `Duration`, `Sound`, `BroadcastTextId`, `TextRange`, `comment`) VALUES
(105179, 0, 0, 'We return.', 14, 0, 100, 0, 0, 0, 99303, 0, 'Lord Jaraxxus - Stop Gul''dan'),
(91902, 0, 0, 'To conquer this puny world.', 14, 0, 100, 0, 0, 0, 99304, 0, 'Brutallus - Stop Gul''dan'),
(90688, 0, 0, 'And burn it to a husk.', 14, 0, 100, 0, 0, 0, 99305, 0, 'Tichondrius the Darkener - Stop Gul''dan');

-- What they carry
DELETE FROM `creature_equip_template` WHERE `ID`=1 AND `CreatureID` IN (90708, 90709, 90710, 90711, 91951, 97526, 105163, 105164, 105165, 105166, 105179, 105200, 105205, 105206, 112920, 113034, 114479);
INSERT INTO `creature_equip_template` (`CreatureID`, `ID`, `ItemID1`, `ItemID2`, `ItemID3`, `VerifiedBuild`) VALUES
(90708, 1, 140776, 0, 14118, 0), -- Vol'jin
(90709, 1, 2179, 0, 42775, 0), -- Lady Sylvanas Windrunner
(90710, 1, 58367, 0, 0, 0), -- Baine Bloodhoof
(90711, 1, 140777, 0, 0, 0), -- Thrall
(91951, 1, 13262, 0, 0, 0), -- Highlord Tirion Fordring
(97526, 1, 5286, 5286, 0, 0), -- Deathguard Elite
(105163, 1, 127648, 0, 0, 0), -- Destromath
(105164, 1, 138754, 0, 0, 0), -- Felgard Legionnaire
(105165, 1, 138755, 0, 0, 0), -- Felgard Legionnaire
(105166, 1, 127648, 0, 0, 0), -- Gorgonnash
(105179, 1, 43619, 0, 0, 0), -- Lord Jaraxxus
(105200, 1, 138753, 0, 0, 0), -- Felguard Invader
(105205, 1, 140159, 0, 0, 0), -- Mo'arg Spinebreaker
(105206, 1, 132920, 132920, 0, 0), -- Wrathguard Dreadblade
(112920, 1, 0, 0, 97227, 0), -- Dark Ranger
(113034, 1, 13631, 0, 0, 0), -- Darkspear Headhunter
(114479, 1, 53098, 0, 0, 0); -- Silvermoon Blood Knight

-- The Legion before Gul'dan, and the demons that Krosus's fel fire brings to the Alliance's ledge
UPDATE `creature_template` SET `faction`=2780 WHERE `entry` IN (105199, 105200, 105205, 105206, 111074, 113130, 113131, 113132);
UPDATE `creature_template_difficulty` SET `MinLevel`=98, `MaxLevel`=110, `LevelScalingMin`=98, `LevelScalingMax`=110 WHERE `DifficultyID`=0 AND `Entry` IN (105199, 105200, 105205, 105206, 111074, 113130, 113131, 113132);
UPDATE `creature_template` SET `faction`=2780 WHERE `entry` IN (90688, 91902, 92558, 105163, 105164, 105165, 105166, 105167, 105168, 105169, 105170, 105171, 105174, 105175, 105176, 105179, 105180, 105181, 105182, 105183, 105185, 105186, 105187, 105188, 105189, 105190, 105192, 105196, 105197, 111079, 111080, 111085, 111087, 111088, 111089, 111148, 111149, 111152, 111153, 111154, 111155, 111156, 111157, 111165, 111167, 111171, 111173, 111174, 111175);
UPDATE `creature_template_difficulty` SET `MinLevel`=98, `MaxLevel`=110, `LevelScalingMin`=98, `LevelScalingMax`=110 WHERE `DifficultyID`=0 AND `Entry` IN (90688, 91902, 92558, 105163, 105164, 105165, 105166, 105167, 105168, 105169, 105170, 105171, 105174, 105175, 105176, 105179, 105180, 105181, 105182, 105183, 105185, 105186, 105187, 105188, 105189, 105190, 105192, 105196, 105197, 111079, 111080, 111085, 111087, 111088, 111089, 111148, 111149, 111152, 111153, 111154, 111155, 111156, 111157, 111165, 111167, 111171, 111173, 111174, 111175);

-- Where Gul'dan's demons appear: 1 and 2 are the rows that are fought, 3 is the Legion behind them, and 4 to 7
-- are its lords, who come in four groups
DELETE FROM `creature_summon_groups` WHERE `summonerId`=1460 AND `summonerType`=2;
INSERT INTO `creature_summon_groups` (`summonerId`, `summonerType`, `groupId`, `entry`, `position_x`, `position_y`, `position_z`, `orientation`, `summonType`, `summonTime`, `Comment`) VALUES
(1460, 2, 1, 105200, 1647.69, 1689.23, 77.454, 2.557, 6, 60000, 'Felguard Invader'),
(1460, 2, 1, 105200, 1641.69, 1683.99, 77.613, 2.363, 6, 60000, 'Felguard Invader'),
(1460, 2, 1, 105200, 1635.53, 1679.14, 77.696, 2.164, 6, 60000, 'Felguard Invader'),
(1460, 2, 1, 105200, 1636.85, 1683.26, 77.556, 2.256, 6, 60000, 'Felguard Invader'),
(1460, 2, 1, 105200, 1624.78, 1670.66, 77.53, 1.84, 6, 60000, 'Felguard Invader'),
(1460, 2, 1, 105200, 1629.7, 1674.74, 77.311, 1.984, 6, 60000, 'Felguard Invader'),
(1460, 2, 1, 105200, 1653, 1693.53, 77.53, 2.707, 6, 60000, 'Felguard Invader'),
(1460, 2, 1, 105200, 1657.62, 1697.14, 77.53, 2.819, 6, 60000, 'Felguard Invader'),
(1460, 2, 1, 105200, 1662.31, 1700.83, 77.53, 2.919, 6, 60000, 'Felguard Invader'),
(1460, 2, 1, 105199, 1647.94, 1697.38, 77.53, 2.367, 6, 60000, 'Felstalker Dreadhound'),
(1460, 2, 1, 105199, 1615.27, 1671.27, 77.53, 2.244, 6, 60000, 'Felstalker Dreadhound'),
(1460, 2, 1, 111074, 1619.85, 1672.37, 77.53, 2.272, 6, 60000, 'Grinning Shadowstalker'),
(1460, 2, 1, 111074, 1609.96, 1665.35, 77.53, 2.353, 6, 60000, 'Grinning Shadowstalker'),
(1460, 2, 1, 105200, 1615.47, 1663.36, 77.53, 1.613, 6, 60000, 'Felguard Invader'),
(1460, 2, 1, 111074, 1661.76, 1706.44, 77.53, 2.378, 6, 60000, 'Grinning Shadowstalker'),
(1460, 2, 1, 111074, 1652.12, 1698.98, 77.53, 2.425, 6, 60000, 'Grinning Shadowstalker'),
(1460, 2, 1, 111074, 1631.63, 1683, 77.75, 2.309, 6, 60000, 'Grinning Shadowstalker'),
(1460, 2, 1, 105199, 1644.15, 1694.58, 77.425, 2.357, 6, 60000, 'Felstalker Dreadhound'),
(1460, 2, 1, 105199, 1654.11, 1702.06, 77.53, 2.229, 6, 60000, 'Felstalker Dreadhound'),
(1460, 2, 1, 105200, 1620.09, 1666.97, 77.53, 1.718, 6, 60000, 'Felguard Invader'),
(1460, 2, 1, 105199, 1624.8, 1677.91, 77.464, 2.303, 6, 60000, 'Felstalker Dreadhound'),
(1460, 2, 1, 105199, 1621.48, 1675.9, 77.53, 2.334, 6, 60000, 'Felstalker Dreadhound'),
(1460, 2, 1, 105199, 1611.69, 1668.72, 77.53, 2.412, 6, 60000, 'Felstalker Dreadhound'),
(1460, 2, 1, 105199, 1657.46, 1704.57, 77.53, 2.284, 6, 60000, 'Felstalker Dreadhound'),
(1460, 2, 1, 111074, 1637.72, 1688.25, 77.569, 2.218, 6, 60000, 'Grinning Shadowstalker'),
(1460, 2, 1, 105200, 1667.23, 1704.91, 77.53, 3.012, 6, 60000, 'Felguard Invader'),
(1460, 2, 1, 105200, 1610.15, 1659.06, 77.53, 1.509, 6, 60000, 'Felguard Invader'),
(1460, 2, 1, 105199, 1665.22, 1710.16, 77.53, 2.18, 6, 60000, 'Felstalker Dreadhound'),
(1460, 2, 1, 105199, 1606.07, 1663.54, 77.53, 2.281, 6, 60000, 'Felstalker Dreadhound'),
(1460, 2, 1, 105199, 1603.78, 1659.85, 77.53, 2.491, 6, 60000, 'Felstalker Dreadhound'),
(1460, 2, 1, 105199, 1668.94, 1711.16, 77.53, 2.257, 6, 60000, 'Felstalker Dreadhound'),
(1460, 2, 2, 105206, 1646.42, 1673.36, 77.73, 2.117, 6, 60000, 'Wrathguard Dreadblade'),
(1460, 2, 2, 105206, 1659.02, 1684.14, 77.53, 2.242, 6, 60000, 'Wrathguard Dreadblade'),
(1460, 2, 2, 105206, 1652.76, 1679.37, 77.5, 2.146, 6, 60000, 'Wrathguard Dreadblade'),
(1460, 2, 2, 105206, 1637.48, 1667.44, 77.833, 2.299, 6, 60000, 'Wrathguard Dreadblade'),
(1460, 2, 2, 105206, 1630.89, 1661.45, 77.53, 2.255, 6, 60000, 'Wrathguard Dreadblade'),
(1460, 2, 2, 105206, 1622.97, 1655.15, 77.53, 2.277, 6, 60000, 'Wrathguard Dreadblade'),
(1460, 2, 2, 105205, 1612.94, 1646.54, 77.53, 1.765, 6, 60000, 'Mo''arg Spinebreaker'),
(1460, 2, 2, 105206, 1665.42, 1689.71, 77.53, 2.699, 6, 60000, 'Wrathguard Dreadblade'),
(1460, 2, 2, 105205, 1675.13, 1696.59, 77.53, 2.624, 6, 60000, 'Mo''arg Spinebreaker'),
(1460, 2, 2, 105206, 1644.08, 1662.91, 77.816, 2.104, 6, 60000, 'Wrathguard Dreadblade'),
(1460, 2, 2, 105206, 1654.5, 1671.39, 77.961, 2.257, 6, 60000, 'Wrathguard Dreadblade'),
(1460, 2, 3, 105165, 1689.91, 1705.76, 77.616, 2.674, 6, 60000, 'Felgard Legionnaire'),
(1460, 2, 3, 105164, 1603.45, 1642.54, 77.53, 1.811, 6, 60000, 'Felgard Legionnaire'),
(1460, 2, 3, 111087, 1624.02, 1637.09, 77.53, 1.918, 6, 60000, 'Hakkar the Houndmaster'),
(1460, 2, 3, 105167, 1632.52, 1639.61, 77.53, 2.193, 6, 60000, 'Imp Mother Fecunda'),
(1460, 2, 3, 105196, 1672.01, 1673.23, 77.608, 2.397, 6, 60000, 'Brogozog'),
(1460, 2, 3, 111171, 1685.03, 1689.74, 77.53, 2.397, 6, 60000, 'Carnivore'),
(1460, 2, 3, 105164, 1633.51, 1655.89, 77.53, 2.099, 6, 60000, 'Felgard Legionnaire'),
(1460, 2, 3, 105165, 1668.28, 1680.93, 77.53, 2.429, 6, 60000, 'Felgard Legionnaire'),
(1460, 2, 3, 105164, 1684.76, 1701.42, 77.543, 2.628, 6, 60000, 'Felgard Legionnaire'),
(1460, 2, 3, 105165, 1685.37, 1695.25, 77.53, 2.591, 6, 60000, 'Felgard Legionnaire'),
(1460, 2, 3, 111088, 1683.84, 1682.08, 77.53, 2.547, 6, 60000, 'Lord Perdition'),
(1460, 2, 3, 105164, 1669.29, 1687.65, 77.53, 2.474, 6, 60000, 'Felgard Legionnaire'),
(1460, 2, 3, 105165, 1609.88, 1639.35, 77.53, 1.871, 6, 60000, 'Felgard Legionnaire'),
(1460, 2, 3, 105164, 1660.54, 1681.59, 77.53, 2.393, 6, 60000, 'Felgard Legionnaire'),
(1460, 2, 3, 105164, 1612.94, 1646.02, 77.53, 1.908, 6, 60000, 'Felgard Legionnaire'),
(1460, 2, 3, 105165, 1630.45, 1649.22, 77.53, 2.054, 6, 60000, 'Felgard Legionnaire'),
(1460, 2, 3, 111155, 1675.16, 1679.14, 77.53, 2.397, 6, 60000, 'Makaan the Malevolent'),
(1460, 2, 3, 105164, 1623.58, 1649.75, 77.53, 2.009, 6, 60000, 'Felgard Legionnaire'),
(1460, 2, 3, 105165, 1677.18, 1687.49, 77.53, 2.509, 6, 60000, 'Felgard Legionnaire'),
(1460, 2, 3, 105164, 1677.29, 1694.12, 77.53, 2.551, 6, 60000, 'Felgard Legionnaire'),
(1460, 2, 3, 111157, 1627.59, 1644.75, 77.53, 1.906, 6, 60000, 'Pilik'),
(1460, 2, 3, 105165, 1620.52, 1643.08, 77.53, 1.967, 6, 60000, 'Felgard Legionnaire'),
(1460, 2, 3, 111085, 1638.46, 1647.42, 77.53, 2.076, 6, 60000, 'Geth''xun'),
(1460, 2, 3, 105164, 1591.99, 1638.92, 77.53, 1.728, 6, 60000, 'Felgard Legionnaire'),
(1460, 2, 3, 111174, 1620.13, 1628.04, 77.53, 2.034, 6, 60000, 'Vaultwarden Umbra'),
(1460, 2, 3, 111156, 1605.35, 1629.07, 77.53, 1.713, 6, 60000, 'Fel Lord Dakuur'),
(1460, 2, 3, 105189, 1698.51, 1698.56, 77.553, 2.657, 6, 60000, 'Doomlord Kazrok'),
(1460, 2, 3, 105174, 1713.31, 1683.41, 77.53, 2.44, 6, 60000, 'Smashspite the Hateful'),
(1460, 2, 3, 105197, 1684.59, 1670.35, 77.53, 2.466, 6, 60000, 'Felwing'),
(1460, 2, 3, 105183, 1594.24, 1625.38, 77.53, 1.667, 6, 60000, 'Lord Kra''vos'),
(1460, 2, 3, 105175, 1610.11, 1615.78, 77.53, 1.781, 6, 60000, 'Blerg'),
(1460, 2, 3, 105165, 1600.4, 1635.86, 77.531, 1.779, 6, 60000, 'Felgard Legionnaire'),
(1460, 2, 3, 111167, 1693.96, 1689.92, 77.53, 2.384, 6, 60000, 'Lochaber'),
(1460, 2, 3, 105165, 1588.93, 1632.24, 77.53, 1.701, 6, 60000, 'Felgard Legionnaire'),
(1460, 2, 3, 111173, 1694.93, 1680.13, 77.53, 2.278, 6, 60000, 'Soulchaser'),
(1460, 2, 3, 111175, 1614.66, 1632.3, 77.53, 1.602, 6, 60000, 'The Overseer'),
(1460, 2, 4, 105180, 1666.61, 1638.38, 81.929, 1.972, 6, 60000, 'Grand Warlock Alythess'),
(1460, 2, 4, 105181, 1672.72, 1643.02, 81.837, 2.185, 6, 60000, 'Lady Sacrolash'),
(1460, 2, 4, 92558, 1663.53, 1620.82, 82.47, 1.907, 6, 60000, 'Arkethrax'),
(1460, 2, 4, 111152, 1700.84, 1653.01, 82.47, 2.172, 6, 60000, 'Grand Summoner Abraxeton'),
(1460, 2, 4, 105185, 1674.68, 1617.96, 82.47, 2.147, 6, 60000, 'Overseer Lykill'),
(1460, 2, 4, 105190, 1696.07, 1641.16, 82.47, 2.181, 6, 60000, 'Varedis Felsoul'),
(1460, 2, 4, 111153, 1652.35, 1616.04, 82.47, 1.93, 6, 60000, 'Aargoss'),
(1460, 2, 4, 105192, 1659.81, 1614.29, 82.47, 2.074, 6, 60000, 'Caria Felsoul'),
(1460, 2, 4, 105186, 1687.21, 1629.88, 82.47, 2.267, 6, 60000, 'Oublion'),
(1460, 2, 4, 105187, 1688.61, 1639.74, 82.469, 2.348, 6, 60000, 'Azoran'),
(1460, 2, 4, 105182, 1686.54, 1617.3, 82.47, 2.299, 6, 60000, 'Gravax the Desecrator'),
(1460, 2, 4, 105179, 1674.81, 1633.09, 82.021, 2.045, 6, 60000, 'Lord Jaraxxus'),
(1460, 2, 4, 105188, 1682.33, 1623.38, 82.47, 2.325, 6, 60000, 'Cordana Felsong'),
(1460, 2, 5, 105163, 1710.25, 1647.99, 82.47, 2.245, 6, 60000, 'Destromath'),
(1460, 2, 5, 111154, 1702.96, 1617.26, 82.47, 2.247, 6, 60000, 'Malgalor'),
(1460, 2, 5, 91902, 1726.46, 1636.67, 82.47, 2.258, 6, 60000, 'Brutallus'),
(1460, 2, 5, 105166, 1737.95, 1651.19, 82.47, 2.293, 6, 60000, 'Gorgonnash'),
(1460, 2, 5, 111089, 1707.77, 1632.02, 82.47, 2.285, 6, 60000, 'Malinoth'),
(1460, 2, 6, 105168, 1640.78, 1574.38, 82.47, 2.045, 6, 60000, 'Anetheron'),
(1460, 2, 6, 105170, 1668.44, 1606.8, 82.47, 2.171, 6, 60000, 'Balnazzar'),
(1460, 2, 6, 105169, 1674.8, 1597.47, 82.47, 2.187, 6, 60000, 'Mephistroth'),
(1460, 2, 6, 105171, 1630.65, 1586.33, 82.47, 2.068, 6, 60000, 'Mal''Ganis'),
(1460, 2, 6, 90688, 1650.28, 1593.28, 82.47, 2.202, 6, 60000, 'Tichondrius the Darkener'),
(1460, 2, 6, 111079, 1652.3, 1605.11, 82.47, 2.298, 6, 60000, 'Dantalionax'),
(1460, 2, 6, 105176, 1636.91, 1600.62, 82.47, 1.953, 6, 60000, 'Sathrovarr the Corruptor'),
(1460, 2, 7, 111149, 1667.49, 1628.98, 82.39, 2.097, 6, 60000, 'Talixae Flamewreath'),
(1460, 2, 7, 111080, 1640.66, 1613.59, 82.514, 2.298, 6, 60000, 'Kathra''natir'),
(1460, 2, 7, 111165, 1695.29, 1649.24, 82.47, 2.007, 6, 60000, 'Lady Keletress'),
(1460, 2, 7, 111148, 1681.25, 1638.51, 82.34, 2.226, 6, 60000, 'Lady Ran''zara');

-- Tirion, Gul'dan and Krosus where they are over the pool. Gul'dan is one creature now, who walks up to the tomb.
UPDATE `creature` SET `position_x`=1494.65, `position_y`=1750.54, `position_z`=40.33, `orientation`=5.4, `equipment_id`=1 WHERE `guid`=14600600;
UPDATE `creature` SET `position_x`=1537.4, `position_y`=1743.3, `position_z`=53, `orientation`=2.7 WHERE `guid`=14600601;
UPDATE `creature` SET `position_x`=1481.2, `position_y`=1715.6, `position_z`=35.2, `orientation`=1.2 WHERE `guid`=14600700;
UPDATE `creature` SET `equipment_id`=1 WHERE `guid` IN (14601400, 14601401, 14601402, 14601403);
DELETE FROM `creature` WHERE `guid`=14600800;
DELETE FROM `spawn_group` WHERE `spawnType`=0 AND `spawnId` IN (14600601, 14600800);
INSERT INTO `spawn_group` (`groupId`, `spawnType`, `spawnId`) VALUES (14608, 0, 14600601);

DELETE FROM `waypoint_path` WHERE `PathId` IN (14600601, 14601400);
DELETE FROM `waypoint_path_node` WHERE `PathId` IN (14600601, 14601400);
INSERT INTO `waypoint_path` (`PathId`, `MoveType`, `Flags`, `Velocity`, `Comment`) VALUES
(14600601, 0, 0, 3.5, 'Gul''dan - from the pool to the tomb'),
(14601400, 1, 0, NULL, 'The Horde - from its ledge to the ridge');
INSERT INTO `waypoint_path_node` (`PathId`, `NodeId`, `PositionX`, `PositionY`, `PositionZ`, `Orientation`, `Delay`) VALUES
(14600601, 0, 1560, 1751, 56, NULL, 0),
(14600601, 1, 1581, 1751, 66, NULL, 0),
(14600601, 2, 1596, 1738, 76, NULL, 0),
(14600601, 3, 1614, 1716, 77, NULL, 0),
(14600601, 4, 1632, 1692, 77, NULL, 0),
(14600601, 5, 1660.2, 1655.8, 79.3, NULL, 0),
(14601400, 0, 1452.4, 1697.5, 44, NULL, 0),
(14601400, 1, 1474.9, 1679.8, 51.4, NULL, 0),
(14601400, 2, 1485.2, 1666.7, 55.7, NULL, 0),
(14601400, 3, 1480, 1638.6, 63.8, NULL, 0),
(14601400, 4, 1476.2, 1610.2, 72, NULL, 0),
(14601400, 5, 1475.7, 1582, 79.6, NULL, 0),
(14601400, 6, 1477.3, 1550, 89.4, NULL, 0),
(14601400, 7, 1479.5, 1533.2, 95.4, NULL, 0),
(14601400, 8, 1464, 1514.1, 100.1, NULL, 0),
(14601400, 9, 1464.3, 1487.7, 109, NULL, 0),
(14601400, 10, 1491.8, 1477.7, 114.6, NULL, 0),
(14601400, 11, 1508.5, 1474.3, 118.2, NULL, 0),
(14601400, 12, 1520.3, 1495.3, 126, NULL, 0),
(14601400, 13, 1522.1, 1511.6, 129, NULL, 0),
(14601400, 14, 1523.9, 1527.9, 130.5, NULL, 0),
(14601400, 15, 1533.6, 1549.8, 137.9, NULL, 0),
(14601400, 16, 1553.2, 1555, 144.1, NULL, 0);

DELETE FROM `conditions` WHERE `SourceTypeOrReferenceId`=13 AND `SourceEntry`=186589;
INSERT INTO `conditions` (`SourceTypeOrReferenceId`, `SourceGroup`, `SourceEntry`, `SourceId`, `ElseGroup`, `ConditionTypeOrReference`, `ConditionTarget`, `ConditionValue1`, `ConditionValue2`, `ConditionValue3`, `ConditionStringValue1`, `NegativeCondition`, `ErrorType`, `ErrorTextId`, `ScriptName`, `Comment`) VALUES
(13, 1, 186589, 0, 0, 31, 0, 3, 91951, 0, '', 0, 0, 0, '', 'Fel Chains - Highlord Tirion Fordring');

-- What the Fel Lava in the pool sends at the Alliance's ledge, and where Krosus's Fel Storm
-- comes down. These are the middles of where they landed in one run; the spells add up to 15 and 10 yards.
DELETE FROM `spell_target_position` WHERE `ID` IN (225164, 225170, 225172, 221079, 221081);
INSERT INTO `spell_target_position` (`ID`, `EffectIndex`, `OrderIndex`, `MapID`, `PositionX`, `PositionY`, `PositionZ`, `Orientation`, `VerifiedBuild`) VALUES
(225164, 0, 0, 1460, 1490, 1828, 37.5, NULL, 0),
(225164, 0, 1, 1460, 1505, 1818, 37.5, NULL, 0),
(225164, 0, 2, 1460, 1520, 1818, 37.5, NULL, 0),
(225170, 0, 0, 1460, 1490, 1828, 37.5, NULL, 0),
(225170, 0, 1, 1460, 1505, 1818, 37.5, NULL, 0),
(225170, 0, 2, 1460, 1520, 1818, 37.5, NULL, 0),
(225172, 0, 0, 1460, 1490, 1828, 37.5, NULL, 0),
(225172, 0, 1, 1460, 1505, 1818, 37.5, NULL, 0),
(225172, 0, 2, 1460, 1520, 1818, 37.5, NULL, 0),
(221079, 0, 0, 1460, 1397, 1757, 34.3, NULL, 0),
(221079, 0, 1, 1460, 1403, 1781, 34.3, NULL, 0),
(221079, 0, 2, 1460, 1397, 1773, 34.3, NULL, 0),
(221079, 0, 3, 1460, 1412, 1769, 34.3, NULL, 0),
(221079, 0, 4, 1460, 1412, 1752, 34.3, NULL, 0),
(221079, 0, 5, 1460, 1429, 1757, 34.3, NULL, 0),
(221081, 0, 0, 1460, 1393, 1727, 34.3, NULL, 0),
(221081, 0, 1, 1460, 1405, 1710, 34.3, NULL, 0),
(221081, 0, 2, 1460, 1397, 1735, 34.3, NULL, 0),
(221081, 0, 3, 1460, 1412, 1733, 34.3, NULL, 0),
(221081, 0, 4, 1460, 1429, 1737, 34.3, NULL, 0),
(221081, 0, 5, 1460, 1411, 1742, 34.3, NULL, 0),
(221081, 0, 6, 1460, 1489.5, 1806, 37.4, NULL, 0);

DELETE FROM `spell_script_names` WHERE `spell_id`=221080;

UPDATE `creature_template` SET `faction`=2780, `AIName`='', `ScriptName`='npc_broken_shore_fel_lava', `unit_flags`=33554432 WHERE `entry` IN (113129);
UPDATE `creature_template_difficulty` SET `MinLevel`=110, `MaxLevel`=110 WHERE `DifficultyID`=0 AND `Entry`=113129;

UPDATE `creature_template` SET `faction`=2876 WHERE `entry` IN (112876, 112902, 112920, 112921, 113034, 113035, 114479, 97526);
UPDATE `creature_template_difficulty` SET `MinLevel`=98, `MaxLevel`=110, `LevelScalingMin`=98, `LevelScalingMax`=110 WHERE `DifficultyID`=0 AND `Entry` IN (112876, 112902, 112920, 112921, 113034, 113035, 114479, 97526);
UPDATE `creature_template` SET `faction`=2876 WHERE `entry` IN (112977);
UPDATE `creature_template_difficulty` SET `MinLevel`=98, `MaxLevel`=110, `LevelScalingMin`=98, `LevelScalingMax`=110 WHERE `DifficultyID`=0 AND `Entry` IN (112977);

DELETE FROM `spawn_group_template` WHERE `groupId` IN (14621);
INSERT INTO `spawn_group_template` (`groupId`, `groupName`, `groupFlags`) VALUES
(14621, 'Broken Shore Scenario - The Crevasse, for show (Alliance)', 4);

-- Those of the Horde who are with its leaders, the dead of the Argent Crusade on the way to the pool, the Alliance
-- Priests behind the ledge and before the tomb, and the Fel Lava
DELETE FROM `creature` WHERE `guid` BETWEEN 14601410 AND 14601499;
DELETE FROM `creature_addon` WHERE `guid` BETWEEN 14601410 AND 14601499;
DELETE FROM `spawn_group` WHERE `spawnType`=0 AND `spawnId` BETWEEN 14601410 AND 14601499;
DELETE FROM `creature` WHERE `guid` BETWEEN 14600610 AND 14600699;
DELETE FROM `creature_addon` WHERE `guid` BETWEEN 14600610 AND 14600699;
DELETE FROM `spawn_group` WHERE `spawnType`=0 AND `spawnId` BETWEEN 14600610 AND 14600699;
DELETE FROM `creature` WHERE `guid` BETWEEN 14600701 AND 14600701;
DELETE FROM `creature_addon` WHERE `guid` BETWEEN 14600701 AND 14600701;
DELETE FROM `spawn_group` WHERE `spawnType`=0 AND `spawnId` BETWEEN 14600701 AND 14600701;
INSERT INTO `creature` (`guid`, `id`, `map`, `zoneId`, `areaId`, `spawnDifficulties`, `phaseUseFlags`, `PhaseId`, `PhaseGroup`, `terrainSwapMap`, `modelid`, `equipment_id`, `position_x`, `position_y`, `position_z`, `orientation`, `spawntimesecs`, `wander_distance`, `currentwaypoint`, `curHealthPct`, `MovementType`, `npcflag`, `unit_flags`, `unit_flags2`, `unit_flags3`, `ScriptName`, `VerifiedBuild`) VALUES
(14601410, 112921, 1460, 7534, 8290, '12', 0, 0, 0, -1, 0, 0, 1423.76, 1755.86, 34.223, 0.611, 7200, 0, 0, 100, 0, NULL, 768, NULL, NULL, 'npc_broken_shore_scenery', 0), -- Bilgewater Blastmaster
(14601411, 112921, 1460, 7534, 8290, '12', 0, 0, 0, -1, 0, 0, 1418.91, 1752.6, 34.227, 0.685, 7200, 0, 0, 100, 0, NULL, 768, NULL, NULL, 'npc_broken_shore_scenery', 0), -- Bilgewater Blastmaster
(14601412, 114479, 1460, 7534, 8290, '12', 0, 0, 0, -1, 0, 1, 1426.5, 1745.56, 34.223, 5.388, 7200, 0, 0, 100, 0, NULL, 768, NULL, NULL, 'npc_broken_shore_scenery', 0), -- Silvermoon Blood Knight
(14601413, 112921, 1460, 7534, 8290, '12', 0, 0, 0, -1, 0, 0, 1426.64, 1750.61, 34.223, 5.861, 7200, 0, 0, 100, 0, NULL, 768, NULL, NULL, 'npc_broken_shore_scenery', 0), -- Bilgewater Blastmaster
(14601414, 114479, 1460, 7534, 8290, '12', 0, 0, 0, -1, 0, 1, 1421.55, 1748.13, 34.223, 5.388, 7200, 0, 0, 100, 0, NULL, 768, NULL, NULL, 'npc_broken_shore_scenery', 0), -- Silvermoon Blood Knight
(14601415, 114479, 1460, 7534, 8290, '12', 0, 0, 0, -1, 0, 1, 1421.7, 1753.18, 34.223, 6.096, 7200, 0, 0, 100, 0, NULL, 768, NULL, NULL, 'npc_broken_shore_scenery', 0), -- Silvermoon Blood Knight
(14601416, 114479, 1460, 7534, 8290, '12', 0, 0, 0, -1, 0, 1, 1424.27, 1742.44, 34.223, 5.388, 7200, 0, 0, 100, 0, NULL, 768, NULL, NULL, 'npc_broken_shore_scenery', 0), -- Silvermoon Blood Knight
(14601417, 112921, 1460, 7534, 8290, '12', 0, 0, 0, -1, 0, 0, 1426.89, 1742.92, 34.223, 5.388, 7200, 0, 0, 100, 0, NULL, 768, NULL, NULL, 'npc_broken_shore_scenery', 0), -- Bilgewater Blastmaster
(14601418, 112920, 1460, 7534, 8290, '12', 0, 0, 0, -1, 0, 1, 1423.78, 1749.41, 34.223, 0.543, 7200, 0, 0, 100, 0, NULL, 768, NULL, NULL, 'npc_broken_shore_scenery', 0), -- Dark Ranger
(14601419, 112876, 1460, 7534, 8290, '12', 0, 0, 0, -1, 0, 0, 1422.49, 1749.7, 34.223, 3.894, 7200, 0, 0, 100, 0, NULL, 768, NULL, NULL, 'npc_broken_shore_scenery', 0), -- Silvermoon Priest
(14601420, 113035, 1460, 7534, 8290, '12', 0, 0, 0, -1, 0, 0, 1425.42, 1754.52, 34.223, 2.53, 7200, 0, 0, 100, 0, NULL, 768, NULL, NULL, 'npc_broken_shore_scenery', 0), -- Darkspear Witch Doctor
(14601421, 113035, 1460, 7534, 8290, '12', 0, 0, 0, -1, 0, 0, 1420.88, 1752.91, 34.223, 3.954, 7200, 0, 0, 100, 0, NULL, 768, NULL, NULL, 'npc_broken_shore_scenery', 0), -- Darkspear Witch Doctor
(14601422, 112902, 1460, 7534, 8290, '12', 0, 0, 0, -1, 0, 0, 1426.61, 1758.67, 34.223, 0.315, 7200, 0, 0, 100, 0, NULL, 768, NULL, NULL, 'npc_broken_shore_scenery', 0), -- Earthen Ring Shaman
(14601423, 112902, 1460, 7534, 8290, '12', 0, 0, 0, -1, 0, 0, 1425.26, 1755.28, 34.223, 0.206, 7200, 0, 0, 100, 0, NULL, 768, NULL, NULL, 'npc_broken_shore_scenery', 0), -- Earthen Ring Shaman
(14601424, 113034, 1460, 7534, 8290, '12', 0, 0, 0, -1, 0, 1, 1427.35, 1748.22, 34.223, 0.138, 7200, 0, 0, 100, 0, NULL, 768, NULL, NULL, 'npc_broken_shore_scenery', 0), -- Darkspear Headhunter
(14601425, 112902, 1460, 7534, 8290, '12', 0, 0, 0, -1, 0, 0, 1432.38, 1758.14, 34.223, 0.246, 7200, 0, 0, 100, 0, NULL, 768, NULL, NULL, 'npc_broken_shore_scenery', 0), -- Earthen Ring Shaman
(14601426, 112977, 1460, 7534, 8290, '12', 0, 0, 0, -1, 0, 0, 1409.7, 1779.83, 34.307, 3.394, 7200, 0, 0, 100, 0, NULL, 768, 2049, 8192, 'npc_broken_shore_scenery', 0), -- Argent Lightbringer
(14601427, 112977, 1460, 7534, 8290, '12', 0, 0, 0, -1, 0, 0, 1432.47, 1779.06, 34.344, 2.221, 7200, 0, 0, 100, 0, NULL, 768, 2049, 8192, 'npc_broken_shore_scenery', 0), -- Argent Lightbringer
(14601428, 112977, 1460, 7534, 8290, '12', 0, 0, 0, -1, 0, 0, 1421.91, 1742.84, 34.307, 3.46, 7200, 0, 0, 100, 0, NULL, 768, 2049, 8192, 'npc_broken_shore_scenery', 0), -- Argent Lightbringer
(14601429, 112977, 1460, 7534, 8290, '12', 0, 0, 0, -1, 0, 0, 1372.05, 1749.41, 34.307, 3.661, 7200, 0, 0, 100, 0, NULL, 768, 2049, 8192, 'npc_broken_shore_scenery', 0), -- Argent Lightbringer
(14601430, 112977, 1460, 7534, 8290, '12', 0, 0, 0, -1, 0, 0, 1401.12, 1729.13, 34.307, 3.351, 7200, 0, 0, 100, 0, NULL, 768, 2049, 8192, 'npc_broken_shore_scenery', 0), -- Argent Lightbringer
(14601431, 112977, 1460, 7534, 8290, '12', 0, 0, 0, -1, 0, 0, 1376.85, 1728.87, 34.307, 4.19, 7200, 0, 0, 100, 0, NULL, 768, 2049, 8192, 'npc_broken_shore_scenery', 0), -- Argent Lightbringer
(14601432, 112977, 1460, 7534, 8290, '12', 0, 0, 0, -1, 0, 0, 1401.6, 1707.4, 34.307, 3.133, 7200, 0, 0, 100, 0, NULL, 768, 2049, 8192, 'npc_broken_shore_scenery', 0), -- Argent Lightbringer
(14600610, 110941, 1460, 7534, 8290, '12', 0, 0, 0, -1, 0, 0, 1423.69, 2063.93, 35.136, 4.404, 7200, 0, 0, 100, 0, NULL, 768, 2049, 8192, 'npc_broken_shore_scenery', 0), -- Desiccated Crusader
(14600611, 110941, 1460, 7534, 8290, '12', 0, 0, 0, -1, 0, 0, 1442.87, 2073.1, 42.173, 2.528, 7200, 0, 0, 100, 0, NULL, 768, 2049, 8192, 'npc_broken_shore_scenery', 0), -- Desiccated Crusader
(14600612, 110941, 1460, 7534, 8290, '12', 0, 0, 0, -1, 0, 0, 1446.77, 2081.1, 41.559, 4.288, 7200, 0, 0, 100, 0, NULL, 768, 2049, 8192, 'npc_broken_shore_scenery', 0), -- Desiccated Crusader
(14600613, 105217, 1460, 7534, 8290, '12', 0, 0, 0, -1, 0, 0, 1415.94, 2207.93, 20.639, 3.498, 7200, 0, 0, 100, 0, NULL, 768, 2049, 8192, 'npc_broken_shore_scenery', 0), -- Argent Dawnbringer
(14600614, 105217, 1460, 7534, 8290, '12', 0, 0, 0, -1, 0, 0, 1402.94, 2190.13, 19.041, 1.159, 7200, 0, 0, 100, 0, NULL, 768, 2049, 8192, 'npc_broken_shore_scenery', 0), -- Argent Dawnbringer
(14600615, 110941, 1460, 7534, 8290, '12', 0, 0, 0, -1, 0, 0, 1415.42, 2010.33, 26.158, 3.992, 7200, 0, 0, 100, 0, NULL, 768, 2049, 8192, 'npc_broken_shore_scenery', 0), -- Desiccated Crusader
(14600616, 105217, 1460, 7534, 8290, '12', 0, 0, 0, -1, 0, 0, 1416.32, 2193.44, 19.932, 2.263, 7200, 0, 0, 100, 0, NULL, 768, 2049, 8192, 'npc_broken_shore_scenery', 0), -- Argent Dawnbringer
(14600617, 110941, 1460, 7534, 8290, '12', 0, 0, 0, -1, 0, 0, 1442.9, 2079.99, 41.29, 5.675, 7200, 0, 0, 100, 0, NULL, 768, 2049, 8192, 'npc_broken_shore_scenery', 0), -- Desiccated Crusader
(14600618, 105217, 1460, 7534, 8290, '12', 0, 0, 0, -1, 0, 0, 1411.59, 2176.56, 20.427, 1.964, 7200, 0, 0, 100, 0, NULL, 768, 2049, 8192, 'npc_broken_shore_scenery', 0), -- Argent Dawnbringer
(14600619, 110941, 1460, 7534, 8290, '12', 0, 0, 0, -1, 0, 0, 1439.18, 1964.53, 27.577, 1.484, 7200, 0, 0, 100, 0, NULL, 768, 2049, 8192, 'npc_broken_shore_scenery', 0), -- Desiccated Crusader
(14600620, 110941, 1460, 7534, 8290, '12', 0, 0, 0, -1, 0, 0, 1445.82, 2076.23, 42.02, 2.318, 7200, 0, 0, 100, 0, NULL, 768, 2049, 8192, 'npc_broken_shore_scenery', 0), -- Desiccated Crusader
(14600621, 110941, 1460, 7534, 8290, '12', 0, 0, 0, -1, 0, 0, 1408.68, 2045.84, 29.18, 5.884, 7200, 0, 0, 100, 0, NULL, 768, 2049, 8192, 'npc_broken_shore_scenery', 0), -- Desiccated Crusader
(14600622, 110941, 1460, 7534, 8290, '12', 0, 0, 0, -1, 0, 0, 1429.34, 2001.32, 26.158, 0.645, 7200, 0, 0, 100, 0, NULL, 768, 2049, 8192, 'npc_broken_shore_scenery', 0), -- Desiccated Crusader
(14600623, 110941, 1460, 7534, 8290, '12', 0, 0, 0, -1, 0, 0, 1442.93, 2076.83, 41.845, 0.109, 7200, 0, 0, 100, 0, NULL, 768, 2049, 8192, 'npc_broken_shore_scenery', 0), -- Desiccated Crusader
(14600624, 110941, 1460, 7534, 8290, '12', 0, 0, 0, -1, 0, 0, 1464.27, 1944.07, 31.239, 1.66, 7200, 0, 0, 100, 0, NULL, 768, 2049, 8192, 'npc_broken_shore_scenery', 0), -- Desiccated Crusader
(14600625, 110941, 1460, 7534, 8290, '12', 0, 0, 0, -1, 0, 0, 1438.25, 1952.14, 29.086, 2.384, 7200, 0, 0, 100, 0, NULL, 768, 2049, 8192, 'npc_broken_shore_scenery', 0), -- Desiccated Crusader
(14600626, 105217, 1460, 7534, 8290, '12', 0, 0, 0, -1, 0, 0, 1483.23, 1871.73, 37.746, 3.434, 7200, 0, 0, 100, 0, NULL, 768, 2049, 8192, 'npc_broken_shore_scenery', 0), -- Argent Dawnbringer
(14600627, 105217, 1460, 7534, 8290, '12', 0, 0, 0, -1, 0, 0, 1474.56, 1850.67, 37.557, 4.608, 7200, 0, 0, 100, 0, NULL, 768, 2049, 8192, 'npc_broken_shore_scenery', 0), -- Argent Dawnbringer
(14600628, 105217, 1460, 7534, 8290, '12', 0, 0, 0, -1, 0, 0, 1513.47, 1849.16, 37.594, 4.673, 7200, 0, 0, 100, 0, NULL, 768, 2049, 8192, 'npc_broken_shore_scenery', 0), -- Argent Dawnbringer
(14600629, 105217, 1460, 7534, 8290, '12', 0, 0, 0, -1, 0, 0, 1489.88, 1804.75, 37.415, 4.874, 7200, 0, 0, 100, 0, NULL, 768, 2049, 8192, 'npc_broken_shore_scenery', 0), -- Argent Dawnbringer
(14600630, 105217, 1460, 7534, 8290, '12', 0, 0, 0, -1, 0, 0, 1519.05, 1824.88, 37.559, 4.564, 7200, 0, 0, 100, 0, NULL, 768, 2049, 8192, 'npc_broken_shore_scenery', 0), -- Argent Dawnbringer
(14600631, 105217, 1460, 7534, 8290, '12', 0, 0, 0, -1, 0, 0, 1510.8, 1802.07, 37.482, 5.403, 7200, 0, 0, 100, 0, NULL, 768, 2049, 8192, 'npc_broken_shore_scenery', 0), -- Argent Dawnbringer
(14600632, 105217, 1460, 7534, 8290, '12', 0, 0, 0, -1, 0, 0, 1539.57, 1817.75, 37.594, 4.346, 7200, 0, 0, 100, 0, NULL, 768, 2049, 8192, 'npc_broken_shore_scenery', 0), -- Argent Dawnbringer
(14600633, 92074, 1460, 7534, 8290, '12', 0, 0, 0, -1, 0, 1, 1509.05, 1884.6, 39.609, 2.956, 7200, 0, 0, 100, 0, NULL, 768, NULL, NULL, 'npc_broken_shore_scenery', 0), -- Alliance Priest
(14600634, 92074, 1460, 7534, 8290, '12', 0, 0, 0, -1, 0, 1, 1497.5, 1887.75, 38.924, 5.979, 7200, 0, 0, 100, 0, NULL, 768, NULL, NULL, 'npc_broken_shore_scenery', 0), -- Alliance Priest
(14600635, 92074, 1460, 7534, 8290, '12', 0, 0, 0, -1, 0, 1, 1566.67, 1716.34, 77.53, 0.51, 7200, 0, 0, 100, 0, NULL, 768, NULL, NULL, 'npc_broken_shore_scenery', 0), -- Alliance Priest
(14600636, 92074, 1460, 7534, 8290, '12', 0, 0, 0, -1, 0, 1, 1576.89, 1722.57, 77.53, 3.77, 7200, 0, 0, 100, 0, NULL, 768, NULL, NULL, 'npc_broken_shore_scenery', 0), -- Alliance Priest
(14600701, 113129, 1460, 7534, 8290, '12', 0, 0, 0, -1, 0, 0, 1532.8, 1781, 2.6, 3.7, 7200, 0, 0, 100, 0, NULL, NULL, NULL, NULL, '', 0); -- Fel Lava

INSERT INTO `creature_addon` (`guid`, `PathId`, `StandState`, `SheathState`, `emote`, `auras`) VALUES
(14601410, 0, 0, 1, 333, ''),
(14601411, 0, 0, 1, 333, ''),
(14601412, 0, 0, 1, 333, ''),
(14601413, 0, 0, 1, 333, ''),
(14601414, 0, 0, 1, 333, ''),
(14601415, 0, 0, 1, 333, ''),
(14601416, 0, 0, 1, 333, ''),
(14601417, 0, 0, 1, 333, ''),
(14601418, 0, 0, 1, 333, ''),
(14601419, 0, 0, 1, 333, ''),
(14601420, 0, 0, 1, 333, ''),
(14601421, 0, 0, 1, 333, ''),
(14601422, 0, 0, 1, 333, ''),
(14601423, 0, 0, 1, 333, ''),
(14601424, 0, 0, 1, 333, ''),
(14601425, 0, 0, 1, 333, ''),
(14601426, 0, 0, 1, 0, '186571'),
(14601427, 0, 0, 1, 0, '186571'),
(14601428, 0, 0, 1, 0, '186571'),
(14601429, 0, 0, 1, 0, '186571'),
(14601430, 0, 0, 1, 0, '186571'),
(14601431, 0, 0, 1, 0, '186571'),
(14601432, 0, 0, 1, 0, '186571'),
(14600610, 0, 0, 1, 0, '186571'),
(14600611, 0, 0, 1, 0, '186571'),
(14600612, 0, 0, 1, 0, '186571'),
(14600613, 0, 0, 1, 0, '186571'),
(14600614, 0, 0, 1, 0, '186571'),
(14600615, 0, 0, 1, 0, '186571'),
(14600616, 0, 0, 1, 0, '186571'),
(14600617, 0, 0, 1, 0, '186571'),
(14600618, 0, 0, 1, 0, '186571'),
(14600619, 0, 0, 1, 0, '186571'),
(14600620, 0, 0, 1, 0, '186571'),
(14600621, 0, 0, 1, 0, '186571'),
(14600622, 0, 0, 1, 0, '186571'),
(14600623, 0, 0, 1, 0, '186571'),
(14600624, 0, 0, 1, 0, '186571'),
(14600625, 0, 0, 1, 0, '186571'),
(14600626, 0, 0, 1, 0, '186571'),
(14600627, 0, 0, 1, 0, '186571'),
(14600628, 0, 0, 1, 0, '186571'),
(14600629, 0, 0, 1, 0, '186571'),
(14600630, 0, 0, 1, 0, '186571'),
(14600631, 0, 0, 1, 0, '186571'),
(14600632, 0, 0, 1, 0, '186571'),
(14600633, 0, 0, 1, 0, ''),
(14600634, 0, 0, 1, 0, ''),
(14600635, 0, 0, 1, 0, ''),
(14600636, 0, 0, 1, 0, '');

INSERT INTO `spawn_group` (`groupId`, `spawnType`, `spawnId`) VALUES
(14614, 0, 14601410),
(14614, 0, 14601411),
(14614, 0, 14601412),
(14614, 0, 14601413),
(14614, 0, 14601414),
(14614, 0, 14601415),
(14614, 0, 14601416),
(14614, 0, 14601417),
(14614, 0, 14601418),
(14614, 0, 14601419),
(14614, 0, 14601420),
(14614, 0, 14601421),
(14614, 0, 14601422),
(14614, 0, 14601423),
(14614, 0, 14601424),
(14614, 0, 14601425),
(14614, 0, 14601426),
(14614, 0, 14601427),
(14614, 0, 14601428),
(14614, 0, 14601429),
(14614, 0, 14601430),
(14614, 0, 14601431),
(14614, 0, 14601432),
(14621, 0, 14600610),
(14621, 0, 14600611),
(14621, 0, 14600612),
(14621, 0, 14600613),
(14621, 0, 14600614),
(14621, 0, 14600615),
(14621, 0, 14600616),
(14621, 0, 14600617),
(14621, 0, 14600618),
(14621, 0, 14600619),
(14621, 0, 14600620),
(14621, 0, 14600621),
(14621, 0, 14600622),
(14621, 0, 14600623),
(14621, 0, 14600624),
(14621, 0, 14600625),
(14621, 0, 14600626),
(14621, 0, 14600627),
(14621, 0, 14600628),
(14621, 0, 14600629),
(14621, 0, 14600630),
(14621, 0, 14600631),
(14621, 0, 14600632),
(14621, 0, 14600633),
(14621, 0, 14600634),
(14621, 0, 14600635),
(14621, 0, 14600636),
(14607, 0, 14600701);

-- Jaina's bridges of ice
UPDATE `gameobject` SET `position_x`=1420.85, `position_y`=2107.47, `position_z`=21.66, `orientation`=1.8736, `rotation2`=0.803883, `rotation3`=0.594787 WHERE `guid` IN (14600600, 14600601);
UPDATE `gameobject` SET `position_x`=1536.26, `position_y`=1776.98, `position_z`=37.26, `orientation`=2.0332, `rotation2`=0.850372, `rotation3`=0.526182 WHERE `guid` IN (14600800, 14600801);

-- Broken Shore scenario (map 1460), Alliance side: how far off some of its creatures are seen, as in a retail
-- sniff (12.1.7.71586). The Command Ships are seen from anywhere there, and Krosus and the leaders from afar.
DELETE FROM `creature_template_addon` WHERE `entry` IN (90544, 90708, 90709, 90710, 90711, 90713, 90716, 94276, 101103);
INSERT INTO `creature_template_addon` (`entry`, `visibilityDistanceType`, `auras`) VALUES
(90544, 4, ''), -- Krosus
(90708, 4, ''), -- Vol'jin
(90709, 4, ''), -- Lady Sylvanas Windrunner
(90710, 4, ''), -- Baine Bloodhoof
(90711, 4, ''), -- Thrall
(90713, 4, ''), -- King Varian Wrynn
(90716, 4, ''), -- Gelbin Mekkatorque
(94276, 4, ''), -- Gul'dan
(101103, 5, ''); -- Command Ship

-- Lady Jaina Proudmoore and Genn Greymane, who have rows of their own
UPDATE `creature_addon` SET `visibilityDistanceType`=4 WHERE `guid` IN (14601100, 14601101);

-- The Black City's demons are back after a minute instead of two. In the sniff the Horde razed its half of the
-- city at the same time, and that half is not here, so the Alliance's has to yield all the points. How long the
-- demons take on retail is not known.
UPDATE `creature` SET `spawntimesecs`=60 WHERE `guid` BETWEEN 14605000 AND 14605999 AND `spawntimesecs`=120;

-- Broken Shore scenario (map 1460), "Stop Gul'dan": the demons he brings before him stay until they are slain.
-- With a time they are gone after it, fought or not.
UPDATE `creature_summon_groups` SET `summonTime`=0 WHERE `summonerId`=1460 AND `summonerType`=2;
