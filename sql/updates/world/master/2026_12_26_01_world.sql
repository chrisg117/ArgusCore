-- The ship ride to the Broken Shore (map 1460), and the ships in Stormwind Harbor while the cutscene before it plays.
-- Who is on the ship, where, what they say and which phase shows the ships is from a retail sniff (12.1.7.71586). All
-- ids, lines and the ships' paths were checked against the client data of 7.3.5.

-- The battleships in the harbor are in the phase that a player loses while the cutscene of the departure plays
-- (216356). It has ships of its own, which sail where these lie.
UPDATE `gameobject` SET `PhaseId`=6821 WHERE `id`=250660 AND `map`=0 AND `PhaseId`=6666;

DELETE FROM `conditions` WHERE `SourceTypeOrReferenceId`=26 AND `SourceGroup`=6821 AND `SourceEntry`=4411 AND `ConditionTypeOrReference`=1;
DELETE FROM `conditions` WHERE `SourceTypeOrReferenceId`=26 AND `SourceGroup`=6967 AND `SourceEntry`=7534;
INSERT INTO `conditions` (`SourceTypeOrReferenceId`, `SourceGroup`, `SourceEntry`, `SourceId`, `ElseGroup`, `ConditionTypeOrReference`, `ConditionTarget`, `ConditionValue1`, `ConditionValue2`, `ConditionValue3`, `NegativeCondition`, `ErrorType`, `ErrorTextId`, `ScriptName`, `Comment`) VALUES
(26, 6821, 4411, 0, 0, 1, 0, 216356, 0, 0, 1, 0, 0, '', 'Apply Phase 6821 if the player does not have aura 216356 (Leave for Broken Shore Client Scene)'),
(26, 6967, 7534, 0, 0, 1, 0, 217781, 0, 0, 1, 0, 0, '', 'Apply Phase 6967 if the player does not have aura 217781 (Phase Update)');

-- At the Broken Shore the ships are seen until the landing
DELETE FROM `phase_name` WHERE `ID`=6967;
INSERT INTO `phase_name` (`ID`, `Name`) VALUES
(6967, 'Broken Shore Scenario - Ships at Sea');

DELETE FROM `phase_area` WHERE `AreaId`=7534 AND `PhaseId`=6967;
INSERT INTO `phase_area` (`AreaId`, `PhaseId`, `Comment`) VALUES
(7534, 6967, 'Broken Shore Scenario - Ships at Sea');

DELETE FROM `transports` WHERE `guid` IN (1460001, 1460002) OR `entry` IN (251513, 254124);
INSERT INTO `transports` (`guid`, `entry`, `name`, `phaseUseFlags`, `phaseid`, `phasegroup`, `ScriptName`) VALUES
(1460001, 251513, 'Broken Shore Scenario (Alliance Battleship)', 0, 6967, 0, ''),
(1460002, 254124, 'Broken Shore Scenario (Horde Battleship)', 0, 6967, 0, '');

-- The crew. Map 1628 is the deck of the Alliance's ship.
DELETE FROM `creature` WHERE `guid` BETWEEN 14600710 AND 14600718;
INSERT INTO `creature` (`guid`, `id`, `map`, `spawnDifficulties`, `PhaseId`, `modelid`, `equipment_id`, `position_x`, `position_y`, `position_z`, `orientation`, `spawntimesecs`, `wander_distance`, `MovementType`, `ScriptName`, `VerifiedBuild`) VALUES
(14600710, 101084, 1628, '12', 6967, 0, 0, 3.89936, -7.497417, 5.134593, 3.985488, 7200, 0, 0, 'npc_broken_shore_ship_crew', 0), -- Captain Angelica
(14600711, 101086, 1628, '12', 6967, 0, 0, -0.389509, -4.764038, 5.237185, 1.113379, 7200, 0, 0, 'npc_broken_shore_ship_crew', 0), -- First Mate Tidesong
(14600712, 109412, 1628, '12', 6967, 0, 1, 12.77642, 0.236882, 5.25238, 3.171777, 7200, 0, 0, '', 0), -- Lorcan Flintedge
(14600713, 108921, 1628, '12', 6967, 0, 0, -12.86129, 1.34065, 5.488916, 4.603153, 7200, 0, 0, '', 0), -- Deck Hand, going back and forth
(14600714, 108921, 1628, '12', 6967, 0, 0, 15.42809, 0.921593, 11.12191, 4.631901, 7200, 0, 0, '', 0), -- Deck Hand, kneeling
(14600715, 108921, 1628, '12', 6967, 0, 0, 36.1462, 0.095514, 12.03766, 2.90086, 7200, 0, 0, '', 0), -- Deck Hand
(14600716, 107823, 1628, '12', 6967, 70299, 0, 2.444264, 8.922719, 5.110281, 2.403401, 7200, 0, 0, '', 0),
(14600717, 107835, 1628, '12', 6967, 70320, 0, 8.071369, 8.249311, 5.088893, 1.632573, 7200, 0, 0, '', 0),
(14600718, 107841, 1628, '12', 6967, 70329, 0, 14.1382, -7.83619, 5.053363, 4.935163, 7200, 0, 0, '', 0);

DELETE FROM `creature_addon` WHERE `guid` BETWEEN 14600710 AND 14600718;
INSERT INTO `creature_addon` (`guid`, `StandState`, `SheathState`, `emote`, `aiAnimKit`) VALUES
(14600711, 0, 1, 483, 0), -- reads
(14600714, 8, 1, 0, 0),
(14600716, 0, 1, 0, 7685),
(14600717, 0, 1, 0, 7685),
(14600718, 0, 1, 0, 7685);

DELETE FROM `creature_equip_template` WHERE `CreatureID`=109412 AND `ID`=1;
INSERT INTO `creature_equip_template` (`CreatureID`, `ID`, `ItemID1`, `ItemID2`, `ItemID3`, `VerifiedBuild`) VALUES
(109412, 1, 33754, 33756, 0, 0); -- Lorcan Flintedge

DELETE FROM `gameobject` WHERE `guid` IN (14600710, 14600711);
INSERT INTO `gameobject` (`guid`, `id`, `map`, `spawnDifficulties`, `PhaseId`, `position_x`, `position_y`, `position_z`, `orientation`, `rotation2`, `rotation3`, `spawntimesecs`, `animprogress`, `state`, `VerifiedBuild`) VALUES
(14600710, 211319, 1628, '12', 6967, 16.06536, -7.808877, 4.946405, 2.712685, 0.977083, 0.212861, 7200, 255, 1, 0), -- Relief Bucket
(14600711, 211319, 1628, '12', 6967, 16.07438, 7.850539, 4.946268, 4.011874, 0.906774, -0.421618, 7200, 255, 1, 0); -- Relief Bucket

-- What the captain and her first mate say
DELETE FROM `conversation_template` WHERE `Id` IN (923, 924, 925);
INSERT INTO `conversation_template` (`Id`, `FirstLineID`, `LastLineEndTime`, `Flags`, `ScriptName`, `VerifiedBuild`) VALUES
(923, 2290, 10011, 4, '', 0),
(924, 2293, 7681, 4, '', 0),
(925, 2297, 31385, 4, '', 0);

DELETE FROM `conversation_actors` WHERE `ConversationId` IN (923, 924, 925);
INSERT INTO `conversation_actors` (`ConversationId`, `ConversationActorId`, `ConversationActorGuid`, `Idx`, `CreatureId`, `CreatureDisplayInfoId`, `NoActorObject`, `ActivePlayerObject`, `VerifiedBuild`) VALUES
(923, 50669, 14600710, 0, 0, 0, 0, 0, 0), -- Captain Angelica
(923, 50670, 14600711, 1, 0, 0, 0, 0, 0), -- First Mate Tidesong
(924, 50669, 14600710, 0, 0, 0, 0, 0, 0), -- Captain Angelica
(924, 50670, 14600711, 1, 0, 0, 0, 0, 0), -- First Mate Tidesong
(925, 50669, 14600710, 0, 0, 0, 0, 0, 0), -- Captain Angelica
(925, 50670, 14600711, 1, 0, 0, 0, 0, 0); -- First Mate Tidesong

DELETE FROM `conversation_line_template` WHERE `Id` IN (2290, 2291, 2293, 2294, 2297, 2295, 2296);
INSERT INTO `conversation_line_template` (`Id`, `StartTime`, `UiCameraID`, `ActorIdx`, `Flags`, `VerifiedBuild`) VALUES
(2290, 0, 0, 0, 0, 0),
(2291, 4446, 0, 1, 0, 0),
(2293, 0, 0, 0, 0, 0),
(2294, 3941, 0, 1, 0, 0),
(2297, 0, 0, 0, 0, 0),
(2295, 22702, 0, 0, 0, 0),
(2296, 25582, 0, 1, 0, 0);
