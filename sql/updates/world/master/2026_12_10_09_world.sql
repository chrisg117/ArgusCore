-- Finding the Scepter: the Shadow Council camp at Caer Darrow, which TDB never spawned (the Dark-Sworn templates have no
-- spawns anywhere). One tent at each paper, its mouth on the paper (the user, from the retail recording 2026-12-10), a
-- banner and a torch beside it, and a Dark-Sworn Warlock and Enforcer in front. All of it only while the quest is in
-- progress, as the papers and Jergosh. Positions are a first layout around the papers, to be placed by eye in game.
UPDATE `creature_template_difficulty` SET `MinLevel`=110, `MaxLevel`=110, `LevelScalingMin`=98, `LevelScalingMax`=110 WHERE `Entry` IN (109601, 109603) AND `DifficultyID`=0;
UPDATE `creature_template` SET `faction`=14 WHERE `entry` IN (109601, 109603);

-- Fork copies of the Outland Shadow Council camp objects, so their visibility rule leaves the Outland camps alone
DELETE FROM `gameobject_template` WHERE `entry` IN (1220016, 1220017, 1220018);
INSERT INTO `gameobject_template` (`entry`, `type`, `displayId`, `name`, `IconName`, `castBarCaption`, `unk1`, `size`, `ScriptName`, `VerifiedBuild`) VALUES
(1220016, 5, 7253, 'Shadow Council Tent', '', '', '', 1, '', 0),
(1220017, 5, 7261, 'Shadow Council Banner', '', '', '', 1, '', 0),
(1220018, 5, 7255, 'Shadow Council Torch', '', '', '', 1, '', 0);

DELETE FROM `gameobject` WHERE `guid` BETWEEN 10000110 AND 10000118;
INSERT INTO `gameobject` (`guid`, `id`, `map`, `zoneId`, `areaId`, `spawnDifficulties`, `phaseUseFlags`, `PhaseId`, `PhaseGroup`, `terrainSwapMap`, `position_x`, `position_y`, `position_z`, `orientation`, `rotation0`, `rotation1`, `rotation2`, `rotation3`, `spawntimesecs`, `animprogress`, `state`, `ScriptName`, `StringId`, `VerifiedBuild`) VALUES
(10000110, 1220016, 0, 0, 0, '0', 0, 0, 0, -1, 1084.60, -2554.60, 61.15, 0.00, 0, 0, 0.000000, 1.000000, 120, 255, 1, '', NULL, 0), -- tent at the Council Notice
(10000111, 1220017, 0, 0, 0, '0', 0, 0, 0, -1, 1084.60, -2550.10, 60.70, 0.00, 0, 0, 0.000000, 1.000000, 120, 255, 1, '', NULL, 0), -- banner at the Council Notice
(10000112, 1220018, 0, 0, 0, '0', 0, 0, 0, -1, 1084.60, -2559.10, 61.60, 0.00, 0, 0, 0.000000, 1.000000, 120, 255, 1, '', NULL, 0), -- torch at the Council Notice
(10000113, 1220016, 0, 0, 0, '0', 0, 0, 0, -1, 1149.32, -2568.20, 60.64, 2.91, 0, 0, 0.993303, 0.115538, 120, 255, 1, '', NULL, 0), -- tent at the Forgotten Letter
(10000114, 1220017, 0, 0, 0, '0', 0, 0, 0, -1, 1148.27, -2572.57, 60.86, 2.91, 0, 0, 0.993303, 0.115538, 120, 255, 1, '', NULL, 0), -- banner at the Forgotten Letter
(10000115, 1220018, 0, 0, 0, '0', 0, 0, 0, -1, 1150.36, -2563.82, 60.42, 2.91, 0, 0, 0.993303, 0.115538, 120, 255, 1, '', NULL, 0), -- torch at the Forgotten Letter
(10000116, 1220016, 0, 0, 0, '0', 0, 0, 0, -1, 1149.27, -2549.41, 60.14, 3.44, 0, 0, 0.988890, -0.148651, 120, 255, 1, '', NULL, 0), -- tent at the Logbook of Ur'dan
(10000117, 1220017, 0, 0, 0, '0', 0, 0, 0, -1, 1150.59, -2553.71, 60.14, 3.44, 0, 0, 0.988890, -0.148651, 120, 255, 1, '', NULL, 0), -- banner at the Logbook of Ur'dan
(10000118, 1220018, 0, 0, 0, '0', 0, 0, 0, -1, 1147.94, -2545.12, 60.40, 3.44, 0, 0, 0.988890, -0.148651, 120, 255, 1, '', NULL, 0); -- torch at the Logbook of Ur'dan

DELETE FROM `creature` WHERE `guid` BETWEEN 10000202 AND 10000207;
INSERT INTO `creature` (`guid`, `id`, `map`, `zoneId`, `areaId`, `spawnDifficulties`, `PhaseId`, `PhaseGroup`, `modelid`, `equipment_id`, `position_x`, `position_y`, `position_z`, `orientation`, `spawntimesecs`, `wander_distance`, `currentwaypoint`, `MovementType`, `npcflag`, `unit_flags`, `unit_flags2`, `unit_flags3`, `VerifiedBuild`) VALUES
(10000202, 109601, 0, 0, 0, '0', 0, 0, 0, 0, 1090.60, -2551.60, 60.44, 0.00, 60, 0, 0, 0, NULL, NULL, NULL, NULL, 0), -- warlock at the Council Notice
(10000203, 109603, 0, 0, 0, '0', 0, 0, 0, 0, 1090.60, -2557.60, 61.04, 0.00, 60, 0, 0, 0, NULL, NULL, NULL, NULL, 0), -- enforcer at the Council Notice
(10000204, 109601, 0, 0, 0, '0', 0, 0, 0, 0, 1142.79, -2569.72, 61.49, 2.91, 60, 0, 0, 0, NULL, NULL, NULL, NULL, 0), -- warlock at the Forgotten Letter
(10000205, 109603, 0, 0, 0, '0', 0, 0, 0, 0, 1144.18, -2563.89, 60.60, 2.91, 60, 0, 0, 0, NULL, NULL, NULL, NULL, 0), -- enforcer at the Forgotten Letter
(10000206, 109601, 0, 0, 0, '0', 0, 0, 0, 0, 1144.42, -2554.05, 60.14, 3.44, 60, 0, 0, 0, NULL, NULL, NULL, NULL, 0), -- warlock at the Logbook of Ur'dan
(10000207, 109603, 0, 0, 0, '0', 0, 0, 0, 0, 1142.65, -2548.32, 60.46, 3.44, 60, 0, 0, 0, NULL, NULL, NULL, NULL, 0); -- enforcer at the Logbook of Ur'dan

DELETE FROM `conditions` WHERE `SourceTypeOrReferenceId`=32 AND ((`SourceGroup`=3 AND `SourceEntry` IN (109601, 109603)) OR (`SourceGroup`=5 AND `SourceEntry` IN (1220016, 1220017, 1220018)));
INSERT INTO `conditions` (`SourceTypeOrReferenceId`, `SourceGroup`, `SourceEntry`, `SourceId`, `ElseGroup`, `ConditionTypeOrReference`, `ConditionTarget`, `ConditionValue1`, `ConditionValue2`, `ConditionValue3`, `NegativeCondition`, `ErrorType`, `ErrorTextId`, `ScriptName`, `Comment`) VALUES
(32, 3, 109601, 0, 0, 47, 0, 43100, 8, 0, 0, 0, 0, '', 'Dark-Sworn Warlock (Caer Darrow): Finding the Scepter incomplete'),
(32, 3, 109603, 0, 0, 47, 0, 43100, 8, 0, 0, 0, 0, '', 'Dark-Sworn Enforcer (Caer Darrow): Finding the Scepter incomplete'),
(32, 5, 1220016, 0, 0, 47, 0, 43100, 8, 0, 0, 0, 0, '', 'Shadow Council Tent (Caer Darrow): Finding the Scepter incomplete'),
(32, 5, 1220017, 0, 0, 47, 0, 43100, 8, 0, 0, 0, 0, '', 'Shadow Council Banner (Caer Darrow): Finding the Scepter incomplete'),
(32, 5, 1220018, 0, 0, 47, 0, 43100, 8, 0, 0, 0, 0, '', 'Shadow Council Torch (Caer Darrow): Finding the Scepter incomplete');
