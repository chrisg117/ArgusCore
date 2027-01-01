-- The Pillars of Creation in Dalaran's Chamber of the Guardian stand there for everybody, and look like a placeholder until the
-- player's own quest for each is done. A retail sniff (12.1.7.71586) gives the objects' objectives and visuals for a player
-- without the quests (37794; the Hammer 50466). They are no longer hidden (2027_01_01_01).
DELETE FROM `conditions` WHERE `SourceTypeOrReferenceId`=32 AND `SourceGroup`=5 AND `SourceEntry` IN (246463,246465,246466,251992);

-- The Tears of Elune's objective has no tracking id in its POI data: the id of the quest's hand-in point is used
DELETE FROM `spawn_tracking_quest_objective` WHERE `SpawnTrackingId`=1118811 AND `QuestObjectiveId`=285087;
INSERT INTO `spawn_tracking_quest_objective` (`SpawnTrackingId`,`QuestObjectiveId`,`VerifiedBuild`) VALUES
(1118811,285087,0);

DELETE FROM `spawn_tracking` WHERE `SpawnType`=1 AND `SpawnId` IN (41500156,41500204,41500205,41500210);
INSERT INTO `spawn_tracking` (`SpawnTrackingId`,`SpawnType`,`SpawnId`,`QuestObjectiveIds`) VALUES
(1209676,1,41500156,'285226'), -- The Aegis of Aggramar: 43349
(1118811,1,41500204,'285087'), -- Tears of Elune: 40890
(1156175,1,41500205,'283928'), -- Tidestone of Golganneth: 42213
(1169241,1,41500210,'284276'); -- Hammer of Khaz'goroth: 42454

-- State 0: without the quest, 1: on it, 2: objective done or quest rewarded
DELETE FROM `spawn_tracking_state` WHERE `SpawnType`=1 AND `SpawnId` IN (41500156,41500204,41500205,41500210);
INSERT INTO `spawn_tracking_state` (`SpawnType`,`SpawnId`,`State`,`Visible`,`StateSpellVisualId`) VALUES
(1,41500156,0,1,37794),
(1,41500156,1,1,37794),
(1,41500156,2,1,NULL),
(1,41500204,0,1,37794),
(1,41500204,1,1,37794),
(1,41500204,2,1,NULL),
(1,41500205,0,1,37794),
(1,41500205,1,1,37794),
(1,41500205,2,1,NULL),
(1,41500210,0,1,50466),
(1,41500210,1,1,50466),
(1,41500210,2,1,NULL);
