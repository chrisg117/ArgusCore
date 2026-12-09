-- The New Blood scenario (map 1522), the archive: a condition every player meets (55569, unused ID), for the Tome of
-- Blighted Implements, a generic object that glows as a quest object only when it has a condition the player meets.
-- Gender, the expansion bounds, specialization, role and power type are -1 (any), as in the client's own rows
DELETE FROM `player_condition` WHERE `ID`=55569;
INSERT INTO `player_condition` (`ID`, `Gender`, `NativeGender`, `MinExpansionLevel`, `MaxExpansionLevel`, `MinExpansionTier`, `MaxExpansionTier`, `ChrSpecializationIndex`, `ChrSpecializationRole`, `PowerType`, `VerifiedBuild`) VALUES
(55569, -1, -1, -1, -1, -1, -1, -1, -1, -1, 0);

DELETE FROM `hotfix_data` WHERE `Id`=12209010;
INSERT INTO `hotfix_data` (`Id`, `TableHash`, `RecordId`, `Deleted`, `VerifiedBuild`) VALUES
(12209010, 3108775943, 55569, 0, 0); -- PlayerCondition (table hash 0xB94C2807)
