-- Azsuna, the cave of the Cracked Ley Crystals: four Flashwyrms (107098, the user's revisit note 276). x and y from the
-- four Wowhead map dots (49.4,25.4  49.4,25.8  49.6,25.4  49.6,25.6; a dot is 4.4 by 6.6 yd), z from the navmesh. Faction
-- 190 (neutral) is the template's own, as in retail; opening a crystal draws the nearest (go_cracked_ley_crystal).
-- Phase 4438 (Azsuna, until The Nightborne Prince 37861 is rewarded): a Wowhead comment says they no longer spawn once the
-- quest line is done; that phase is our reading of it. Respawn 120 s is an estimate (the usual one in Azsuna; a comment
-- says "very quickly"). No loot rows.
DELETE FROM `creature` WHERE `guid` BETWEEN 12205322 AND 12205325;
INSERT INTO `creature` (`guid`, `id`, `map`, `zoneId`, `areaId`, `spawnDifficulties`, `PhaseId`, `PhaseGroup`, `modelid`, `equipment_id`, `position_x`, `position_y`, `position_z`, `orientation`, `spawntimesecs`, `wander_distance`, `currentwaypoint`, `MovementType`, `npcflag`, `unit_flags`, `unit_flags2`, `unit_flags3`, `VerifiedBuild`) VALUES
(12205322, 107098, 1220, 7334, 7340, '0', 4438, 0, 0, 0, 690.20, 6576.00, 64.68, 0, 120, 0, 0, 0, NULL, NULL, NULL, NULL, 0),
(12205323, 107098, 1220, 7334, 7340, '0', 4438, 0, 0, 0, 672.70, 6576.00, 65.41, 0, 120, 0, 0, 0, NULL, NULL, NULL, NULL, 0),
(12205324, 107098, 1220, 7334, 7340, '0', 4438, 0, 0, 0, 690.20, 6562.80, 63.61, 0, 120, 0, 0, 0, NULL, NULL, NULL, NULL, 0),
(12205325, 107098, 1220, 7334, 7340, '0', 4438, 0, 0, 0, 681.50, 6562.80, 63.67, 0, 120, 0, 0, 0, NULL, NULL, NULL, NULL, 0);
UPDATE `creature_template` SET `ScriptName` = 'npc_flashwyrm' WHERE `entry` = 107098;
UPDATE `gameobject_template` SET `ScriptName` = 'go_cracked_ley_crystal' WHERE `entry` = 240267;
