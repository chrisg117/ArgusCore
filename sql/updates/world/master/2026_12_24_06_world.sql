-- The Fallen Lion (40517), after a first play: the court's gossip, the council, what follows the hand-in.
-- Source: a retail sniff (12.1.7.71586), checked against the 7.3.5 client data.

-- The leaders have a word for the player
UPDATE `creature_template` SET `npcflag` = `npcflag` | 1 WHERE `entry` IN (100395, 100454, 100455, 100456, 100457, 100458, 100460, 100471, 100472);
DELETE FROM `creature_template_gossip` WHERE `CreatureID` IN (100395, 100454, 100455, 100456, 100457, 100458, 100460, 100471, 100472);
INSERT INTO `creature_template_gossip` (`CreatureID`, `MenuID`, `VerifiedBuild`) VALUES
(100395, 19068, 0), -- Genn Greymane
(100454, 19250, 0), -- Muradin Bronzebeard
(100455, 19251, 0), -- Moira Thaurissan
(100456, 19252, 0), -- Falstad Wildhammer
(100457, 19247, 0), -- Malfurion Stormrage
(100458, 19248, 0), -- Tyrande Whisperwind
(100460, 19249, 0), -- Prophet Velen
(100471, 19246, 0), -- Gelbin Mekkatorque
(100472, 19245, 0); -- Aysa Cloudsinger

DELETE FROM `conditions` WHERE `SourceTypeOrReferenceId` = 15 AND `SourceGroup` = 19068;
INSERT INTO `conditions` (`SourceTypeOrReferenceId`, `SourceGroup`, `SourceEntry`, `SourceId`, `ElseGroup`, `ConditionTypeOrReference`, `ConditionTarget`, `ConditionValue1`, `ConditionValue2`, `ConditionValue3`, `ConditionStringValue1`, `NegativeCondition`, `ErrorType`, `ErrorTextId`, `ScriptName`, `Comment`) VALUES
(15, 19068, 0, 0, 0, 47, 0, 40517, 10, 0, '', 0, 0, 0, '', 'Genn Greymane, why not deliver the letter: while The Fallen Lion is in the log');

-- Aysa Cloudsinger was missing from the court
DELETE FROM `creature` WHERE `guid` = 15190033;
INSERT INTO `creature` (`guid`, `id`, `map`, `zoneId`, `areaId`, `spawnDifficulties`, `phaseUseFlags`, `PhaseId`, `modelid`, `equipment_id`, `position_x`, `position_y`, `position_z`, `orientation`, `spawntimesecs`, `wander_distance`, `currentwaypoint`, `MovementType`, `npcflag`, `unit_flags`, `unit_flags2`, `unit_flags3`, `VerifiedBuild`) VALUES
(15190033, 100472, 0, 1519, 6292, '0', 0, 0, 0, 0, -8381.35, 244.23, 155.43, 0.23, 300, 0, 0, 0, NULL, NULL, NULL, NULL, 0);

-- Jace stops in front of the throne
UPDATE `creature` SET `position_x` = -8369.70, `position_y` = 240.37, `position_z` = 155.43, `orientation` = 5.40 WHERE `guid` = 15190032;

-- The court stays when the letter is delivered, but for Jaina, who leaves at the end of the council. Anduin sits until
-- Jace reveals the demons; only then does the standing one take his place. (The sniff ends before either of them goes.)
DELETE FROM `conditions` WHERE `SourceTypeOrReferenceId` = 32 AND `SourceGroup` = 3 AND `SourceEntry` IN (100428, 100429, 100454, 100455, 100456, 100457, 100458, 100460, 100471, 100472);
INSERT INTO `conditions` (`SourceTypeOrReferenceId`, `SourceGroup`, `SourceEntry`, `SourceId`, `ElseGroup`, `ConditionTypeOrReference`, `ConditionTarget`, `ConditionValue1`, `ConditionValue2`, `ConditionValue3`, `ConditionStringValue1`, `NegativeCondition`, `ErrorType`, `ErrorTextId`, `ScriptName`, `Comment`) VALUES
(32, 3, 100428, 0, 0, 47, 0, 40517, 10, 0, '', 0, 0, 0, '', 'Jaina (court): while The Fallen Lion is in the log'),
(32, 3, 100428, 0, 0, 48, 0, 280850, 0, 1, '', 1, 0, 0, '', 'Jaina (court): until the council is over'),
(32, 3, 100429, 0, 0, 47, 0, 40517, 74, 0, '', 0, 0, 0, '', 'Anduin (court): from The Fallen Lion on'),
(32, 3, 100429, 0, 0, 47, 0, 40593, 66, 0, '', 1, 0, 0, '', 'Anduin (court): not once Demons Among Us is done'),
(32, 3, 100429, 0, 0, 48, 0, 285798, 0, 1, '', 1, 0, 0, '', 'Anduin (court): until Jace reveals the enemy'),
(32, 3, 100454, 0, 0, 47, 0, 40517, 74, 0, '', 0, 0, 0, '', 'Muradin (court): from The Fallen Lion on'),
(32, 3, 100454, 0, 0, 47, 0, 40593, 64, 0, '', 1, 0, 0, '', 'Muradin (court): until Demons Among Us is turned in'),
(32, 3, 100455, 0, 0, 47, 0, 40517, 74, 0, '', 0, 0, 0, '', 'Moira (court): from The Fallen Lion on'),
(32, 3, 100455, 0, 0, 47, 0, 40593, 64, 0, '', 1, 0, 0, '', 'Moira (court): until Demons Among Us is turned in'),
(32, 3, 100456, 0, 0, 47, 0, 40517, 74, 0, '', 0, 0, 0, '', 'Falstad (court): from The Fallen Lion on'),
(32, 3, 100456, 0, 0, 47, 0, 40593, 64, 0, '', 1, 0, 0, '', 'Falstad (court): until Demons Among Us is turned in'),
(32, 3, 100457, 0, 0, 47, 0, 40517, 74, 0, '', 0, 0, 0, '', 'Malfurion (court): from The Fallen Lion on'),
(32, 3, 100457, 0, 0, 47, 0, 40593, 64, 0, '', 1, 0, 0, '', 'Malfurion (court): until Demons Among Us is turned in'),
(32, 3, 100458, 0, 0, 47, 0, 40517, 74, 0, '', 0, 0, 0, '', 'Tyrande (court): from The Fallen Lion on'),
(32, 3, 100458, 0, 0, 47, 0, 40593, 64, 0, '', 1, 0, 0, '', 'Tyrande (court): until Demons Among Us is turned in'),
(32, 3, 100460, 0, 0, 47, 0, 40517, 74, 0, '', 0, 0, 0, '', 'Velen (court): from The Fallen Lion on'),
(32, 3, 100460, 0, 0, 47, 0, 40593, 64, 0, '', 1, 0, 0, '', 'Velen (court): until Demons Among Us is turned in'),
(32, 3, 100471, 0, 0, 47, 0, 40517, 74, 0, '', 0, 0, 0, '', 'Gelbin (court): from The Fallen Lion on'),
(32, 3, 100471, 0, 0, 47, 0, 40593, 64, 0, '', 1, 0, 0, '', 'Gelbin (court): until Demons Among Us is turned in'),
(32, 3, 100472, 0, 0, 47, 0, 40517, 74, 0, '', 0, 0, 0, '', 'Aysa (court): from The Fallen Lion on'),
(32, 3, 100472, 0, 0, 47, 0, 40593, 64, 0, '', 1, 0, 0, '', 'Aysa (court): until Demons Among Us is turned in');

DELETE FROM `conditions` WHERE `SourceTypeOrReferenceId` = 32 AND `SourceGroup` = 3 AND `SourceEntry` = 100973 AND `ElseGroup` IN (1, 2);
INSERT INTO `conditions` (`SourceTypeOrReferenceId`, `SourceGroup`, `SourceEntry`, `SourceId`, `ElseGroup`, `ConditionTypeOrReference`, `ConditionTarget`, `ConditionValue1`, `ConditionValue2`, `ConditionValue3`, `ConditionStringValue1`, `NegativeCondition`, `ErrorType`, `ErrorTextId`, `ScriptName`, `Comment`) VALUES
(32, 3, 100973, 0, 1, 48, 0, 285798, 0, 1, '', 0, 0, 0, '', 'Anduin (quest version): once Jace has revealed the enemy'),
(32, 3, 100973, 0, 1, 47, 0, 44120, 1, 0, '', 0, 0, 0, '', 'Anduin (quest version): until Illidari Allies is taken'),
(32, 3, 100973, 0, 2, 47, 0, 40593, 66, 0, '', 0, 0, 0, '', 'Anduin (quest version): from Demons Among Us done on'),
(32, 3, 100973, 0, 2, 47, 0, 44120, 1, 0, '', 0, 0, 0, '', 'Anduin (quest version): until Illidari Allies is taken');

UPDATE `conditions` SET `ConditionValue2` = 74, `Comment` = 'Anduin (usual): not from The Fallen Lion on' WHERE `SourceTypeOrReferenceId` = 32 AND `SourceGroup` = 3 AND `SourceEntry` = 107574 AND `ElseGroup` = 0 AND `ConditionTypeOrReference` = 47 AND `ConditionValue1` = 40517;

-- What the court says as Jace arrives. The script sets the speakers.
DELETE FROM `creature_text` WHERE (`CreatureID` = 101858 AND `GroupID` = 0) OR (`CreatureID` = 107574 AND `GroupID` = 0);
DELETE FROM `conversation_template` WHERE `Id` IN (3053);
INSERT INTO `conversation_template` (`Id`, `FirstLineId`, `LastLineEndTime`, `Flags`, `ScriptName`, `VerifiedBuild`) VALUES
(3053, 6493, 21350, 0, '', 0);
DELETE FROM `conversation_line_template` WHERE `Id` IN (6493, 6494, 6497, 8103);
INSERT INTO `conversation_line_template` (`Id`, `StartTime`, `UiCameraID`, `ActorIdx`, `Flags`, `VerifiedBuild`) VALUES
(6493, 0, 0, 0, 0, 0), -- Malfurion: Having the Illidari among us makes me uneasy...
(6494, 6600, 0, 1, 0, 0), -- Tyrande: I understand, husband. But for Maiev to release them...
(6497, 13300, 0, 2, 0, 0), -- Jace: I bring urgent news, My King. Danger is all around you!
(8103, 17550, 0, 3, 0, 0); -- Anduin: I will hear what this demon hunter has to say.
