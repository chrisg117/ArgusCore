-- The Heart of the Dreadscar (40731): the way into 998 is the New Blood ritual's gateway (Summoning Portal 101433), left
-- standing open in the Circle with its vortex, and the warlock walks into it; the clickable Ritual Gateway object goes
DELETE FROM `gameobject` WHERE `guid`=12205005 AND `id`=1220015;
DELETE FROM `gameobject_template` WHERE `entry`=1220015;
DELETE FROM `conditions` WHERE `SourceTypeOrReferenceId`=32 AND `SourceGroup`=5 AND `SourceEntry`=1220015;

-- Phase 6765 in the Dalaran Sewers while The Heart of the Dreadscar is incomplete
DELETE FROM `phase_area` WHERE `AreaId`=8392 AND `PhaseId`=6765;
INSERT INTO `phase_area` (`AreaId`, `PhaseId`, `Comment`) VALUES
(8392, 6765, 'See the open Summoning Portal in the Circle of Wills (The Heart of the Dreadscar)');
DELETE FROM `conditions` WHERE `SourceTypeOrReferenceId`=26 AND `SourceGroup`=6765 AND `SourceEntry`=8392;
INSERT INTO `conditions` (`SourceTypeOrReferenceId`, `SourceGroup`, `SourceEntry`, `SourceId`, `ElseGroup`, `ConditionTypeOrReference`, `ConditionTarget`, `ConditionValue1`, `ConditionValue2`, `ConditionValue3`, `NegativeCondition`, `Comment`) VALUES
(26, 6765, 8392, 0, 0, 47, 0, 40731, 8, 0, 0, 'Circle of Wills open portal: The Heart of the Dreadscar incomplete');

-- The portal stands where the ritual summoned it, on the quest's Ritual Performed spot
DELETE FROM `creature` WHERE `guid`=12205326;
INSERT INTO `creature` (`guid`, `id`, `map`, `zoneId`, `areaId`, `spawnDifficulties`, `PhaseId`, `PhaseGroup`, `modelid`, `equipment_id`, `position_x`, `position_y`, `position_z`, `orientation`, `spawntimesecs`, `wander_distance`, `currentwaypoint`, `MovementType`, `npcflag`, `unit_flags`, `unit_flags2`, `unit_flags3`, `ScriptName`, `VerifiedBuild`) VALUES
(12205326, 101433, 1220, 0, 0, '0', 6765, 0, 0, 0, -868.51, 4438.60, 696.66, 0.89, 120, 0, 0, 0, 0, NULL, NULL, NULL, 'npc_heart_of_the_dreadscar_gateway', 0);
