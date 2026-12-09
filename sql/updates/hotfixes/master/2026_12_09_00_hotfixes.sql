-- The New Blood scenario (map 1522), Jailbreak: conditions for the scenario map dots, pushed to the client. The two
-- Barrier Control dots show until their crystal is destroyed (55566, 55567: without the hidden marker aura, 223211 or
-- 223212, that the script puts on the player), and Calydus's shows once both are (55568: both auras). The IDs are unused.
-- Gender, the expansion bounds, specialization, role and power type are -1 (any), as in the client's own rows
DELETE FROM `player_condition` WHERE `ID` IN (55566, 55567, 55568);
INSERT INTO `player_condition` (`ID`, `Gender`, `NativeGender`, `MinExpansionLevel`, `MaxExpansionLevel`, `MinExpansionTier`, `MaxExpansionTier`, `ChrSpecializationIndex`, `ChrSpecializationRole`, `PowerType`, `AuraSpellLogic`, `AuraSpellID1`, `AuraSpellID2`, `VerifiedBuild`) VALUES
(55566, -1, -1, -1, -1, -1, -1, -1, -1, -1, 65536, 223211, 0, 0), -- the first aura check negated
(55567, -1, -1, -1, -1, -1, -1, -1, -1, -1, 65536, 223212, 0, 0),
(55568, -1, -1, -1, -1, -1, -1, -1, -1, -1, 1, 223211, 223212, 0); -- first AND second

DELETE FROM `hotfix_data` WHERE `Id` BETWEEN 12209001 AND 12209009;
INSERT INTO `hotfix_data` (`Id`, `TableHash`, `RecordId`, `Deleted`, `VerifiedBuild`) VALUES
(12209007, 3108775943, 55566, 0, 0), -- PlayerCondition (table hash 0xB94C2807)
(12209008, 3108775943, 55567, 0, 0),
(12209009, 3108775943, 55568, 0, 0);
