-- Eyes of the Dragon, the mage's (42008), has no map markers. The priest's quest of the same name (41628) has the same three objectives in
-- the same places: its markers, with the mage's own objectives
DELETE FROM `quest_poi_points` WHERE `QuestID`=42008;
DELETE FROM `quest_poi` WHERE `QuestID`=42008;
INSERT INTO `quest_poi` (`QuestID`,`BlobIndex`,`Idx1`,`ObjectiveIndex`,`QuestObjectiveID`,`QuestObjectID`,`MapID`,`WorldMapAreaId`,`Floor`,`Priority`,`Flags`,`WorldEffectID`,`PlayerConditionID`,`SpawnTrackingID`,`AlwaysAllowMergingBlobs`,`VerifiedBuild`)
SELECT 42008,`BlobIndex`,`Idx1`,`ObjectiveIndex`,IF(`QuestObjectiveID`,`QuestObjectiveID`+579,0),`QuestObjectID`,`MapID`,`WorldMapAreaId`,`Floor`,`Priority`,`Flags`,`WorldEffectID`,`PlayerConditionID`,`SpawnTrackingID`,`AlwaysAllowMergingBlobs`,0
FROM `quest_poi` WHERE `QuestID`=41628;
INSERT INTO `quest_poi_points` (`QuestID`,`Idx1`,`Idx2`,`X`,`Y`,`VerifiedBuild`)
SELECT 42008,`Idx1`,`Idx2`,`X`,`Y`,0 FROM `quest_poi_points` WHERE `QuestID`=41628;
