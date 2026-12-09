-- The New Blood scenario (map 1522), Jailbreak: the two Barrier Controls drop the fel wall when both are used, and each has a
-- scenario map dot like the captives before them. Their lock (1691) is not in the client data (57 is a plain Opening lock), and their condition
-- (5703) is one the server never meets: the script checks the step instead
UPDATE `gameobject_template` SET `Data0`=57, `Data22`=0, `castBarCaption`='Deactivating', `ScriptName`='go_dreadscar_barrier_control' WHERE `entry`=246565;
DELETE FROM `scenario_poi` WHERE `CriteriaTreeID`=46043;
INSERT INTO `scenario_poi` (`CriteriaTreeID`, `BlobIndex`, `Idx1`, `MapID`, `WorldMapAreaId`, `Floor`, `Priority`, `Flags`, `WorldEffectID`, `PlayerConditionID`, `VerifiedBuild`) VALUES
(46043, 0, 0, 1522, 1051, 0, 0, 2, 0, 55566, 0), -- each crystal until it is destroyed (hotfixed conditions)
(46043, 1, 1, 1522, 1051, 0, 0, 2, 0, 55567, 0),
(46043, 2, 2, 1522, 1051, 0, 0, 2, 0, 55568, 0); -- Calydus at the barrier, once both are
DELETE FROM `scenario_poi_points` WHERE `CriteriaTreeID`=46043;
INSERT INTO `scenario_poi_points` (`CriteriaTreeID`, `Idx1`, `Idx2`, `X`, `Y`, `VerifiedBuild`) VALUES
(46043, 0, 0, 3031, 1080, 0),
(46043, 1, 0, 3039, 1106, 0),
(46043, 2, 0, 3075, 1069, 0);
-- The fel wall is a door, which opens on a click: it is not clickable, only the crystals drop it
DELETE FROM `gameobject_overrides` WHERE `spawnId`=15220001;
INSERT INTO `gameobject_overrides` (`spawnId`, `faction`, `Flags`) VALUES (15220001, 0, 262196);
