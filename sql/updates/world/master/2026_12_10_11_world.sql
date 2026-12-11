-- An Eye for a Scepter, scenario 1155 (Tol Barad copy, map 1630): map dots for the steps (none in the data; the
-- user found no marker for "Where Are They?", 2026-12-10). One point per step on WorldMapArea 1090, at the place the
-- step happens. Keyed by the step's child tree, which the client asks for (as New Blood's 46021). Baradin Hold's inside (-354, -4528) lies outside 1090's bounds, so "Baradin Hold"
-- points at the fortress portal (AreaTrigger 6664 on 732), and "The Eye of the Beast" has no dot. Places from the
-- video 4XX5y6u7wn8 (docs/2026-12-10-tolbarad-video-positions.md).
DELETE FROM `scenario_poi` WHERE `CriteriaTreeID` IN (49406, 49484, 49486, 49488, 49492, 49494, 49515, 49517, 49519);
INSERT INTO `scenario_poi` (`CriteriaTreeID`, `BlobIndex`, `Idx1`, `MapID`, `WorldMapAreaId`, `Floor`, `Priority`, `Flags`, `WorldEffectID`, `PlayerConditionID`, `VerifiedBuild`) VALUES
(49406, 0, 0, 1630, 1090, 0, 0, 2, 0, 0, 0), -- Where Are They?: the dead council group at the D-Block wall
(49484, 0, 0, 1630, 1090, 0, 0, 2, 0, 0, 0), -- The Other Players: Allaris and Nagaz
(49486, 0, 0, 1630, 1090, 0, 0, 2, 0, 0, 0), -- The Third One: Tyranis
(49488, 0, 0, 1630, 1090, 0, 0, 2, 0, 0, 0), -- An Unfortunate Accident: Tyranis
(49492, 0, 0, 1630, 1090, 0, 0, 2, 0, 0, 0), -- Back to Searching: the rest of the cell block
(49494, 0, 0, 1630, 1090, 0, 0, 2, 0, 0, 0), -- A Secret Meeting: Nagaz
(49515, 0, 0, 1630, 1090, 0, 0, 2, 0, 0, 0), -- Back to the Manifest: Allaris, waiting in D-Block
(49517, 0, 0, 1630, 1090, 0, 0, 2, 0, 0, 0), -- The Final Wing: the manifest, west end of D-Block
(49519, 0, 0, 1630, 1090, 0, 0, 2, 0, 0, 0); -- Baradin Hold: the fortress portal
DELETE FROM `scenario_poi_points` WHERE `CriteriaTreeID` IN (49406, 49484, 49486, 49488, 49492, 49494, 49515, 49517, 49519);
INSERT INTO `scenario_poi_points` (`CriteriaTreeID`, `Idx1`, `Idx2`, `X`, `Y`, `VerifiedBuild`) VALUES
(49406, 0, 0, -1094, 1166, 0),
(49484, 0, 0, -1029, 1133, 0),
(49486, 0, 0, -981, 1033, 0),
(49488, 0, 0, -981, 1033, 0),
(49492, 0, 0, -965, 1108, 0),
(49494, 0, 0, -965, 1108, 0),
(49515, 0, 0, -972, 1150, 0),
(49517, 0, 0, -1004, 1221, 0),
(49519, 0, 0, -1274, 1050, 0);
