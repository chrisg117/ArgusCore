-- The gunship over Stormwind Harbor after the Broken Shore. A retail sniff (12.1.7.71586) has the ship itself, which nothing
-- we had told: not the Skyfire (244823) lying north to south, but the Gunship (246274) lying east to west, 35 yards
-- away, with its deck under the place where players arrive. That is why Tess, Crowley and the gryphons were found
-- 4 to 6 yards away and 10 yards higher there: they stand on another ship's stern. The ship and everyone on it move
-- together. The 7.3.5 data has this ship and its hull.
DELETE FROM `gameobject_template_addon` WHERE `entry` = 246274;
INSERT INTO `gameobject_template_addon` (`entry`, `faction`, `flags`, `mingold`, `maxgold`, `artkit0`, `artkit1`, `artkit2`, `artkit3`, `artkit4`, `WorldEffectID`, `AIAnimKitID`) VALUES
(246274, 0, 1048608, 0, 0, 0, 0, 0, 0, 0, 0, 0); -- a map object that does not despawn, like the harbor's battleships

UPDATE `gameobject` SET `id` = 246274, `position_x` = -8412.868, `position_y` = 1376.467, `position_z` = 114.6912, `orientation` = 3.149405, `rotation0` = 0, `rotation1` = 0, `rotation2` = -0.999992, `rotation3` = 0.003906 WHERE `guid` = 14600900;

-- Genn faces the players who arrive
UPDATE `creature` SET `position_x` = -8400.12, `position_y` = 1373.89, `position_z` = 136.50, `orientation` = 1.57, `equipment_id` = 1 WHERE `guid` = 14600900;

-- Tess and Crowley stand by their gryphons, on either side of the player's
UPDATE `creature` SET `position_x` = -8386.34, `position_y` = 1352.83, `position_z` = 136.96, `orientation` = 4.66 WHERE `guid` = 15190029;
UPDATE `creature` SET `position_x` = -8390.03, `position_y` = 1355.40, `position_z` = 137.19, `orientation` = 2.35 WHERE `guid` = 15190030;
UPDATE `creature` SET `position_x` = -8384.00, `position_y` = 1355.88, `position_z` = 137.19, `orientation` = 2.35, `equipment_id` = 1 WHERE `guid` = 15190031;
DELETE FROM `creature_addon` WHERE `guid` IN (15190030, 15190031);

DELETE FROM `creature` WHERE `guid` BETWEEN 15190100 AND 15190129;
INSERT INTO `creature` (`guid`, `id`, `map`, `zoneId`, `areaId`, `spawnDifficulties`, `PhaseId`, `PhaseGroup`, `modelid`, `equipment_id`, `position_x`, `position_y`, `position_z`, `orientation`, `spawntimesecs`, `wander_distance`, `currentwaypoint`, `MovementType`, `npcflag`, `unit_flags`, `unit_flags2`, `unit_flags3`, `VerifiedBuild`) VALUES
(15190100, 101709, 0, 1519, 4411, '0', 6666, 0, 0, 0, -8389.30, 1352.67, 136.96, 4.66, 300, 0, 0, 0, NULL, NULL, NULL, NULL, 0), -- Tess's gryphon
(15190101, 101818, 0, 1519, 4411, '0', 6666, 0, 0, 0, -8383.22, 1353.06, 136.96, 4.66, 300, 0, 0, 0, NULL, NULL, NULL, NULL, 0), -- Crowley's gryphon
(15190102, 101747, 0, 1519, 4411, '0', 6666, 0, 0, 1, -8423.17, 1361.64, 135.63, 6.15, 300, 0, 0, 0, NULL, NULL, NULL, NULL, 0), -- Gilnean Footman
(15190103, 101747, 0, 1519, 4411, '0', 6666, 0, 0, 1, -8423.17, 1364.43, 135.63, 6.15, 300, 0, 0, 0, NULL, NULL, NULL, NULL, 0),
(15190104, 101747, 0, 1519, 4411, '0', 6666, 0, 0, 1, -8423.17, 1367.27, 135.63, 6.15, 300, 0, 0, 0, NULL, NULL, NULL, NULL, 0),
(15190105, 101747, 0, 1519, 4411, '0', 6666, 0, 0, 1, -8423.17, 1370.36, 135.63, 6.15, 300, 0, 0, 0, NULL, NULL, NULL, NULL, 0),
(15190106, 101747, 0, 1519, 4411, '0', 6666, 0, 0, 1, -8423.17, 1373.28, 135.63, 6.15, 300, 0, 0, 0, NULL, NULL, NULL, NULL, 0),
(15190107, 101747, 0, 1519, 4411, '0', 6666, 0, 0, 1, -8423.17, 1379.58, 135.63, 6.15, 300, 0, 0, 0, NULL, NULL, NULL, NULL, 0),
(15190108, 101747, 0, 1519, 4411, '0', 6666, 0, 0, 1, -8423.17, 1382.42, 135.63, 6.15, 300, 0, 0, 0, NULL, NULL, NULL, NULL, 0),
(15190109, 101747, 0, 1519, 4411, '0', 6666, 0, 0, 1, -8423.17, 1385.51, 135.63, 6.15, 300, 0, 0, 0, NULL, NULL, NULL, NULL, 0),
(15190110, 101747, 0, 1519, 4411, '0', 6666, 0, 0, 1, -8423.17, 1388.43, 135.63, 6.15, 300, 0, 0, 0, NULL, NULL, NULL, NULL, 0),
(15190111, 101747, 0, 1519, 4411, '0', 6666, 0, 0, 1, -8423.17, 1391.22, 135.63, 6.15, 300, 0, 0, 0, NULL, NULL, NULL, NULL, 0),
(15190112, 101747, 0, 1519, 4411, '0', 6666, 0, 0, 1, -8420.30, 1361.64, 135.63, 6.15, 300, 0, 0, 0, NULL, NULL, NULL, NULL, 0),
(15190113, 101747, 0, 1519, 4411, '0', 6666, 0, 0, 1, -8420.30, 1364.43, 135.63, 6.15, 300, 0, 0, 0, NULL, NULL, NULL, NULL, 0),
(15190114, 101747, 0, 1519, 4411, '0', 6666, 0, 0, 1, -8420.30, 1367.27, 135.63, 6.15, 300, 0, 0, 0, NULL, NULL, NULL, NULL, 0),
(15190115, 101747, 0, 1519, 4411, '0', 6666, 0, 0, 1, -8420.30, 1370.36, 135.63, 6.15, 300, 0, 0, 0, NULL, NULL, NULL, NULL, 0),
(15190116, 101747, 0, 1519, 4411, '0', 6666, 0, 0, 1, -8420.30, 1373.28, 135.63, 6.15, 300, 0, 0, 0, NULL, NULL, NULL, NULL, 0),
(15190117, 101747, 0, 1519, 4411, '0', 6666, 0, 0, 1, -8420.30, 1379.58, 135.63, 6.15, 300, 0, 0, 0, NULL, NULL, NULL, NULL, 0),
(15190118, 101747, 0, 1519, 4411, '0', 6666, 0, 0, 1, -8420.30, 1382.42, 135.63, 6.15, 300, 0, 0, 0, NULL, NULL, NULL, NULL, 0),
(15190119, 101747, 0, 1519, 4411, '0', 6666, 0, 0, 1, -8420.30, 1385.51, 135.63, 6.15, 300, 0, 0, 0, NULL, NULL, NULL, NULL, 0),
(15190120, 101747, 0, 1519, 4411, '0', 6666, 0, 0, 1, -8420.30, 1388.43, 135.63, 6.15, 300, 0, 0, 0, NULL, NULL, NULL, NULL, 0),
(15190121, 101747, 0, 1519, 4411, '0', 6666, 0, 0, 1, -8420.30, 1391.22, 135.63, 6.15, 300, 0, 0, 0, NULL, NULL, NULL, NULL, 0),
(15190122, 101747, 0, 1519, 4411, '0', 6666, 0, 0, 1, -8359.75, 1381.39, 139.35, 3.01, 300, 0, 0, 0, NULL, NULL, NULL, NULL, 0),
(15190123, 101747, 0, 1519, 4411, '0', 6666, 0, 0, 1, -8359.74, 1378.55, 139.35, 3.01, 300, 0, 0, 0, NULL, NULL, NULL, NULL, 0),
(15190124, 101747, 0, 1519, 4411, '0', 6666, 0, 0, 1, -8359.72, 1372.54, 139.35, 3.01, 300, 0, 0, 0, NULL, NULL, NULL, NULL, 0),
(15190125, 101747, 0, 1519, 4411, '0', 6666, 0, 0, 1, -8359.72, 1375.45, 139.35, 3.01, 300, 0, 0, 0, NULL, NULL, NULL, NULL, 0),
(15190126, 101747, 0, 1519, 4411, '0', 6666, 0, 0, 1, -8356.87, 1381.39, 139.35, 3.01, 300, 0, 0, 0, NULL, NULL, NULL, NULL, 0),
(15190127, 101747, 0, 1519, 4411, '0', 6666, 0, 0, 1, -8356.86, 1378.55, 139.35, 3.01, 300, 0, 0, 0, NULL, NULL, NULL, NULL, 0),
(15190128, 101747, 0, 1519, 4411, '0', 6666, 0, 0, 1, -8356.85, 1375.46, 139.35, 3.01, 300, 0, 0, 0, NULL, NULL, NULL, NULL, 0),
(15190129, 101747, 0, 1519, 4411, '0', 6666, 0, 0, 1, -8356.84, 1372.54, 139.35, 3.01, 300, 0, 0, 0, NULL, NULL, NULL, NULL, 0);

DELETE FROM `creature_equip_template` WHERE `CreatureID` IN (100395, 101713, 101747) AND `ID` = 1;
INSERT INTO `creature_equip_template` (`CreatureID`, `ID`, `ItemID1`, `ItemID2`, `ItemID3`, `VerifiedBuild`) VALUES
(100395, 1, 46737, 0, 0, 0), -- Genn Greymane
(101713, 1, 30147, 61512, 110180, 0), -- Commander Lorna Crowley
(101747, 1, 65492, 111717, 0, 0); -- Gilnean Footman

-- Who sees Tess, Crowley and the gryphons: from the arrival (and not only once the quest is taken) until the ride
DELETE FROM `conditions` WHERE `SourceTypeOrReferenceId` = 32 AND `SourceGroup` = 3 AND `SourceEntry` IN (100696, 101708, 101713, 101709, 101818);
INSERT INTO `conditions` (`SourceTypeOrReferenceId`, `SourceGroup`, `SourceEntry`, `SourceId`, `ElseGroup`, `ConditionTypeOrReference`, `ConditionTarget`, `ConditionValue1`, `ConditionValue2`, `ConditionValue3`, `ConditionStringValue1`, `NegativeCondition`, `ErrorType`, `ErrorTextId`, `ScriptName`, `Comment`) VALUES
(32, 3, 100696, 0, 0, 47, 0, 42740, 66, 0, '', 0, 0, 0, '', 'Gilnean Gryphon (gunship): once The Battle for Broken Shore is won'),
(32, 3, 100696, 0, 0, 47, 0, 40517, 66, 0, '', 1, 0, 0, '', 'Gilnean Gryphon (gunship): until the letter is delivered'),
(32, 3, 100696, 0, 0, 48, 0, 281187, 0, 1, '', 1, 0, 0, '', 'Gilnean Gryphon (gunship): not yet ridden to the Keep'),
(32, 3, 100696, 0, 1, 47, 0, 43806, 66, 0, '', 0, 0, 0, '', 'Gilnean Gryphon (gunship): or its other version is'),
(32, 3, 100696, 0, 1, 47, 0, 40517, 66, 0, '', 1, 0, 0, '', 'Gilnean Gryphon (gunship): until the letter is delivered'),
(32, 3, 100696, 0, 1, 48, 0, 281187, 0, 1, '', 1, 0, 0, '', 'Gilnean Gryphon (gunship): not yet ridden to the Keep'),
(32, 3, 100696, 0, 2, 47, 0, 40517, 8, 0, '', 0, 0, 0, '', 'Gilnean Gryphon (gunship): or with The Fallen Lion in progress'),
(32, 3, 100696, 0, 2, 47, 0, 40517, 66, 0, '', 1, 0, 0, '', 'Gilnean Gryphon (gunship): until the letter is delivered'),
(32, 3, 100696, 0, 2, 48, 0, 281187, 0, 1, '', 1, 0, 0, '', 'Gilnean Gryphon (gunship): not yet ridden to the Keep'),
(32, 3, 101708, 0, 0, 47, 0, 42740, 66, 0, '', 0, 0, 0, '', 'Tess (gunship): once The Battle for Broken Shore is won'),
(32, 3, 101708, 0, 0, 47, 0, 40517, 66, 0, '', 1, 0, 0, '', 'Tess (gunship): until the letter is delivered'),
(32, 3, 101708, 0, 0, 48, 0, 281187, 0, 1, '', 1, 0, 0, '', 'Tess (gunship): not yet ridden to the Keep'),
(32, 3, 101708, 0, 1, 47, 0, 43806, 66, 0, '', 0, 0, 0, '', 'Tess (gunship): or its other version is'),
(32, 3, 101708, 0, 1, 47, 0, 40517, 66, 0, '', 1, 0, 0, '', 'Tess (gunship): until the letter is delivered'),
(32, 3, 101708, 0, 1, 48, 0, 281187, 0, 1, '', 1, 0, 0, '', 'Tess (gunship): not yet ridden to the Keep'),
(32, 3, 101708, 0, 2, 47, 0, 40517, 8, 0, '', 0, 0, 0, '', 'Tess (gunship): or with The Fallen Lion in progress'),
(32, 3, 101708, 0, 2, 47, 0, 40517, 66, 0, '', 1, 0, 0, '', 'Tess (gunship): until the letter is delivered'),
(32, 3, 101708, 0, 2, 48, 0, 281187, 0, 1, '', 1, 0, 0, '', 'Tess (gunship): not yet ridden to the Keep'),
(32, 3, 101713, 0, 0, 47, 0, 42740, 66, 0, '', 0, 0, 0, '', 'Crowley (gunship): once The Battle for Broken Shore is won'),
(32, 3, 101713, 0, 0, 47, 0, 40517, 66, 0, '', 1, 0, 0, '', 'Crowley (gunship): until the letter is delivered'),
(32, 3, 101713, 0, 0, 48, 0, 281187, 0, 1, '', 1, 0, 0, '', 'Crowley (gunship): not yet ridden to the Keep'),
(32, 3, 101713, 0, 1, 47, 0, 43806, 66, 0, '', 0, 0, 0, '', 'Crowley (gunship): or its other version is'),
(32, 3, 101713, 0, 1, 47, 0, 40517, 66, 0, '', 1, 0, 0, '', 'Crowley (gunship): until the letter is delivered'),
(32, 3, 101713, 0, 1, 48, 0, 281187, 0, 1, '', 1, 0, 0, '', 'Crowley (gunship): not yet ridden to the Keep'),
(32, 3, 101713, 0, 2, 47, 0, 40517, 8, 0, '', 0, 0, 0, '', 'Crowley (gunship): or with The Fallen Lion in progress'),
(32, 3, 101713, 0, 2, 47, 0, 40517, 66, 0, '', 1, 0, 0, '', 'Crowley (gunship): until the letter is delivered'),
(32, 3, 101713, 0, 2, 48, 0, 281187, 0, 1, '', 1, 0, 0, '', 'Crowley (gunship): not yet ridden to the Keep'),
(32, 3, 101709, 0, 0, 47, 0, 42740, 66, 0, '', 0, 0, 0, '', 'Tess''s gryphon (gunship): once The Battle for Broken Shore is won'),
(32, 3, 101709, 0, 0, 47, 0, 40517, 66, 0, '', 1, 0, 0, '', 'Tess''s gryphon (gunship): until the letter is delivered'),
(32, 3, 101709, 0, 0, 48, 0, 281187, 0, 1, '', 1, 0, 0, '', 'Tess''s gryphon (gunship): not yet ridden to the Keep'),
(32, 3, 101709, 0, 1, 47, 0, 43806, 66, 0, '', 0, 0, 0, '', 'Tess''s gryphon (gunship): or its other version is'),
(32, 3, 101709, 0, 1, 47, 0, 40517, 66, 0, '', 1, 0, 0, '', 'Tess''s gryphon (gunship): until the letter is delivered'),
(32, 3, 101709, 0, 1, 48, 0, 281187, 0, 1, '', 1, 0, 0, '', 'Tess''s gryphon (gunship): not yet ridden to the Keep'),
(32, 3, 101709, 0, 2, 47, 0, 40517, 8, 0, '', 0, 0, 0, '', 'Tess''s gryphon (gunship): or with The Fallen Lion in progress'),
(32, 3, 101709, 0, 2, 47, 0, 40517, 66, 0, '', 1, 0, 0, '', 'Tess''s gryphon (gunship): until the letter is delivered'),
(32, 3, 101709, 0, 2, 48, 0, 281187, 0, 1, '', 1, 0, 0, '', 'Tess''s gryphon (gunship): not yet ridden to the Keep'),
(32, 3, 101818, 0, 0, 47, 0, 42740, 66, 0, '', 0, 0, 0, '', 'Crowley''s gryphon (gunship): once The Battle for Broken Shore is won'),
(32, 3, 101818, 0, 0, 47, 0, 40517, 66, 0, '', 1, 0, 0, '', 'Crowley''s gryphon (gunship): until the letter is delivered'),
(32, 3, 101818, 0, 0, 48, 0, 281187, 0, 1, '', 1, 0, 0, '', 'Crowley''s gryphon (gunship): not yet ridden to the Keep'),
(32, 3, 101818, 0, 1, 47, 0, 43806, 66, 0, '', 0, 0, 0, '', 'Crowley''s gryphon (gunship): or its other version is'),
(32, 3, 101818, 0, 1, 47, 0, 40517, 66, 0, '', 1, 0, 0, '', 'Crowley''s gryphon (gunship): until the letter is delivered'),
(32, 3, 101818, 0, 1, 48, 0, 281187, 0, 1, '', 1, 0, 0, '', 'Crowley''s gryphon (gunship): not yet ridden to the Keep'),
(32, 3, 101818, 0, 2, 47, 0, 40517, 8, 0, '', 0, 0, 0, '', 'Crowley''s gryphon (gunship): or with The Fallen Lion in progress'),
(32, 3, 101818, 0, 2, 47, 0, 40517, 66, 0, '', 1, 0, 0, '', 'Crowley''s gryphon (gunship): until the letter is delivered'),
(32, 3, 101818, 0, 2, 48, 0, 281187, 0, 1, '', 1, 0, 0, '', 'Crowley''s gryphon (gunship): not yet ridden to the Keep');

-- What is said on the ship and during the ride: the conversations' own ids and timing instead of ours. Lines 6470 and
-- 6474 have no text and, there, no speaker; the core wants one.
DELETE FROM `conversation_template` WHERE `Id` IN (782, 1076, 1077, 3042, 1519002, 1519003, 1519004);
INSERT INTO `conversation_template` (`Id`, `FirstLineId`, `LastLineEndTime`, `Flags`, `ScriptName`, `VerifiedBuild`) VALUES
(782, 1853, 14600, 0, '', 0), -- Genn's send-off
(1076, 2643, 16500, 0, '', 0), -- Tess and Crowley, taking off (their actors are added by the script: they are the rider's own)
(3042, 6471, 14850, 0, '', 0), -- on the way
(1077, 2650, 7500, 0, '', 0); -- at the Keep

DELETE FROM `conversation_actors` WHERE `ConversationId` IN (782, 1076, 1077, 3042, 1519002, 1519003, 1519004);
INSERT INTO `conversation_actors` (`ConversationId`, `ConversationActorId`, `ConversationActorGuid`, `Idx`, `CreatureId`, `CreatureDisplayInfoId`, `NoActorObject`, `ActivePlayerObject`, `VerifiedBuild`) VALUES
(782, 0, 14600900, 0, 0, 0, 0, 0, 0); -- Genn Greymane

DELETE FROM `conversation_line_template` WHERE `Id` IN (1853, 3947, 2643, 2644, 2645, 6470, 6471, 6472, 6473, 6474, 2650, 2651);
INSERT INTO `conversation_line_template` (`Id`, `StartTime`, `UiCameraID`, `ActorIdx`, `Flags`, `VerifiedBuild`) VALUES
(1853, 0, 0, 0, 0, 0), -- Genn: Tess and Commander Crowley will escort you to the Keep...
(3947, 9800, 0, 0, 0, 0), -- Genn: When you deliver the letter, please give Prin... King Anduin my condolences.
(2643, 0, 0, 0, 0, 0), -- Tess: I've seen my father angry before, but never like this...
(2644, 6300, 0, 1, 0, 0), -- Crowley: All Gilneans have a rage inside us, Tess...
(2645, 11250, 0, 0, 0, 0), -- Tess: Indeed. It's sometimes hard to know where the rage ends and the man begins.
(6470, 16500, 0, 0, 0, 0), -- (no text)
(6471, 0, 0, 0, 0, 0), -- Crowley: My father stands with the king...
(6472, 5400, 0, 1, 0, 0), -- Tess: I fear there will soon be more funerals.
(6473, 8900, 0, 0, 0, 0), -- Crowley: Such is the cost of vengeance...
(6474, 13850, 0, 0, 0, 0), -- (no text)
(2650, 0, 0, 0, 0, 0), -- Tess: We're almost at the keep. Please tell King Anduin he's in our thoughts, $n.
(2651, 4250, 0, 1, 0, 0); -- Crowley: Quickly, Tess! The gunship will be ready to leave soon!
