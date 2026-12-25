-- Rogue: how long everyone speaks, the lines that were missing, and the client's words for the Dreadblades. Source: a retail sniff (12.1.7.71586)

-- How long everyone speaks
UPDATE `conversation_template` SET `LastLineEndTime`=CASE `Id`
WHEN 1100 THEN 91000 WHEN 1101 THEN 22051 WHEN 1103 THEN 17970 WHEN 1191 THEN 8772 WHEN 1192 THEN 76362 WHEN 1976 THEN 5756 WHEN 1973 THEN 29285 WHEN 1114 THEN 26552 WHEN 1121 THEN 7937 WHEN 1122 THEN 16917 WHEN 1160 THEN 26026 WHEN 1178 THEN 5357 WHEN 1188 THEN 8134 WHEN 1387 THEN 8600 WHEN 1721 THEN 7517 ELSE `LastLineEndTime` END
WHERE `Id` IN (1100, 1101, 1103, 1191, 1192, 1976, 1973, 1114, 1121, 1122, 1160, 1178, 1188, 1387, 1721);
UPDATE `conversation_line_template` SET `StartTime`=CASE `Id`
WHEN 2700 THEN 17750 WHEN 2701 THEN 35900 WHEN 2702 THEN 54150 WHEN 2703 THEN 71950 WHEN 2705 THEN 5758 WHEN 2706 THEN 14887 WHEN 2710 THEN 5193 WHEN 4248 THEN 6193 WHEN 4249 THEN 11037 WHEN 2836 THEN 4501 WHEN 4143 THEN 11066 WHEN 2837 THEN 20424 WHEN 4144 THEN 30425 WHEN 2838 THEN 38175 WHEN 2823 THEN 49643 WHEN 2835 THEN 55590 WHEN 4251 THEN 64418 WHEN 4252 THEN 70151 WHEN 8142 THEN 70151 WHEN 4148 THEN 3600 WHEN 4149 THEN 12782 WHEN 4147 THEN 23757 WHEN 2725 THEN 5844 WHEN 2726 THEN 11044 WHEN 3669 THEN 19538 WHEN 3670 THEN 21488 WHEN 3671 THEN 25252 WHEN 2735 THEN 6086 WHEN 2736 THEN 13158 WHEN 2774 THEN 14688 ELSE `StartTime` END
WHERE `Id` IN (2700, 2701, 2702, 2703, 2705, 2706, 2710, 4248, 4249, 2836, 4143, 2837, 4144, 2838, 2823, 2835, 4251, 4252, 8142, 4148, 4149, 4147, 2725, 2726, 3669, 3670, 3671, 2735, 2736, 2774);

-- Tethys on A Friendly Accord and on the land mines, Nikki the Gossip on Lethal Efficiency. The scripts put in the speakers they have
DELETE FROM `conversation_template` WHERE `Id` IN (1113, 1205, 1206, 1210);
INSERT INTO `conversation_template` (`Id`, `FirstLineId`, `LastLineEndTime`, `Flags`, `ScriptName`, `VerifiedBuild`) VALUES
(1113, 2723, 6798, 0, '', 0),
(1205, 2856, 4150, 0, '', 0),
(1206, 2857, 4300, 0, '', 0),
(1210, 2865, 5949, 0, '', 0);
DELETE FROM `conversation_actors` WHERE `ConversationId` IN (1113, 1205, 1206, 1210);
INSERT INTO `conversation_actors` (`ConversationId`, `ConversationActorId`, `ConversationActorGuid`, `Idx`, `CreatureId`, `CreatureDisplayInfoId`, `NoActorObject`, `ActivePlayerObject`, `VerifiedBuild`) VALUES
(1113, 51127, 0, 0, 102212, 67215, 0, 0, 0);
DELETE FROM `conversation_line_template` WHERE `Id` IN (2723, 2856, 2857, 2865);
INSERT INTO `conversation_line_template` (`Id`, `StartTime`, `UiCameraID`, `ActorIdx`, `Flags`, `VerifiedBuild`) VALUES
(2723, 0, 82, 0, 0, 0),
(2856, 0, 0, 0, 0, 0),
(2857, 0, 0, 0, 0, 0),
(2865, 0, 0, 0, 0, 0);
UPDATE `quest_template_addon` SET `ScriptName`='quest_a_friendly_accord' WHERE `ID`=40847;

-- A Worthy Blade: the client's words for the Dreadblades
UPDATE `playerchoice_response` SET `Description`='The Dread Admiral Eliza is known as the scourge of the South Seas. Many have learned to fear her cursed blades.\n\nWe''ve tracked her anchored off the coast of Azsuna in the Broken Isles. Her blades can be yours if you hurry.' WHERE `ChoiceId`=262 AND `ResponseId`=569;
