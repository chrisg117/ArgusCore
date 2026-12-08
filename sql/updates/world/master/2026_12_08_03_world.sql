-- The New Blood scenario (962), The Shattered Council: a map dot on each captive to free (the criteria trees, map 1522
-- and UiMap 1051 are the data's; each dot is one point on the captive's pillar)
DELETE FROM `scenario_poi` WHERE `CriteriaTreeID` IN (46021, 46022, 46023);
INSERT INTO `scenario_poi` (`CriteriaTreeID`, `BlobIndex`, `Idx1`, `MapID`, `WorldMapAreaId`, `Floor`, `Priority`, `Flags`, `WorldEffectID`, `PlayerConditionID`, `VerifiedBuild`) VALUES
(46021, 0, 0, 1522, 1051, 0, 0, 2, 0, 0, 0), -- Jubeka Shadowbreaker freed
(46022, 0, 0, 1522, 1051, 0, 0, 2, 0, 0, 0), -- Zinnin Smythe freed
(46023, 0, 0, 1522, 1051, 0, 0, 2, 0, 0, 0); -- Shinfel Blightsworn freed
DELETE FROM `scenario_poi_points` WHERE `CriteriaTreeID` IN (46021, 46022, 46023);
INSERT INTO `scenario_poi_points` (`CriteriaTreeID`, `Idx1`, `Idx2`, `X`, `Y`, `VerifiedBuild`) VALUES
(46021, 0, 0, 2978, 1207, 0),
(46022, 0, 0, 2899, 1102, 0),
(46023, 0, 0, 2966, 1066, 0);
