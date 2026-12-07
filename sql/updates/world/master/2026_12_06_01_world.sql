-- The Emerald Nightmare: the hub's Nightmare Iris and Malfurion, and the fog teleports.
--
-- 1. Hub and wing portals cast Blizzard's own teleports (224877-224880 to the wings,
--    224889/224891/224893/224894 back): TELEPORT_WITH_SPELL_VISUAL_KIT_LOADING_SCREEN, so the
--    client fills the screen with the Nightmare fog (kit 74270) for 4 s instead of a loading
--    screen. Targets are the client's "Transfer Loc - <wing>" / "Nexus - <wing>" WorldSafeLocs
--    spots, facings from the spells' own DB2 effect rows.
-- 2. The Nightmare Iris (251980, script go_en_nightmare_iris) in the hub (the user's ping).
--    Its goober spell 224881 "Teleport to Moonglade" goes to "Transfer Loc - Moonglade" (5689),
--    the Cenarius grove. The instance keeps it unclickable until the four wing bosses are dead.
-- 3. Malfurion (106482, tagged en_hub_malfurion, script npc_en_hub_malfurion) near it,
--    channelling Iris Cosmetic (225937) at the invisible Iris target (113575), giving
--    Piercing the Veil (44283/44284/44285, one per difficulty), lines 112987 / 113008.
-- 4. The wing return portals lead to Moonglade instead of the hub once the last of the four
--    wing bosses is dead (any order; user, from the retail full clears).

-- Teleport destinations
DELETE FROM `spell_target_position` WHERE `ID` IN (224877, 224878, 224879, 224880, 224881, 224889, 224891, 224893, 224894);
INSERT INTO `spell_target_position` (`ID`, `EffectIndex`, `OrderIndex`, `MapID`, `PositionX`, `PositionY`, `PositionZ`, `Orientation`, `VerifiedBuild`) VALUES
(224877, 0, 0, 1520, -13148.01, 12096.86, -256.34, 0.497768, 0), -- Teleport to Un'goro (5461)
(224878, 0, 0, 1520, 11316.61, 11054.39, 8.06, 1.32383, 0),       -- Teleport to Thunder Bluff (5688)
(224879, 0, 0, 1520, 454.29, -12743.68, 28.24, 5.62171, 0),       -- Teleport to Emerald Dreamway (5690)
(224880, 0, 0, 1520, -12372.21, -12957.01, 328.91, 3.81354, 0),   -- Teleport to Grizzly Hills (5691)
(224881, 0, 0, 1520, 11199.84, -12619.15, 548.72, 6.12261, 0),    -- Teleport to Moonglade (5689)
(224889, 0, 0, 1520, 1831.6, 1328.8, 597.47, 0.0247837, 0),       -- Teleport from Un'goro (5677)
(224891, 0, 0, 1520, 1852.9, 1280.65, 598.47, 1.06151, 0),        -- Teleport from Thunder Bluff (5678)
(224893, 0, 0, 1520, 1905.5, 1303.79, 601.91, 2.36527, 0),        -- Teleport from Emerald Dreamway (5679)
(224894, 0, 0, 1520, 1947.98, 1350.2, 581.02, 3.19779, 0);        -- Teleport from Grizzly Hills (5680)

-- Return triggers: at_en_wing_return casts the wing's "Teleport from" spell, or "Teleport to
-- Moonglade" once the four wing bosses are dead (it replaces their old teleport actions)
DELETE FROM `areatrigger_template_actions` WHERE `AreaTriggerId` IN (152007, 152008, 152009, 152010) AND `IsCustom` = 1;
UPDATE `areatrigger_create_properties` SET `ScriptName` = 'at_en_wing_return' WHERE `Id` IN (152007, 152008, 152009, 152010) AND `IsCustom` = 1;

-- The Nightmare Iris in the hub, at the user's in-game ping (2026-12-06, from the full-clear video)
DELETE FROM `gameobject` WHERE `guid` = 1520205;
INSERT INTO `gameobject` (`guid`, `id`, `map`, `zoneId`, `areaId`, `spawnDifficulties`, `phaseUseFlags`, `PhaseId`, `PhaseGroup`, `terrainSwapMap`, `position_x`, `position_y`, `position_z`, `orientation`, `rotation0`, `rotation1`, `rotation2`, `rotation3`, `spawntimesecs`, `animprogress`, `state`, `ScriptName`, `StringId`, `VerifiedBuild`) VALUES
(1520205, 251980, 1520, 0, 0, '14,15,16,17', 0, 0, 0, -1, 1875.33, 1327.57, 597.92, 4.8712, 0, 0, -0.6491, 0.7607, 604800, 255, 1, 'go_en_nightmare_iris', NULL, 0);

-- Malfurion at the quest's turn-in marker (1871, 1344), facing the Iris, and the Iris target on it
-- (forced to the invisible stalker model 11686: its template's other display, 1126, is an infernal)
DELETE FROM `creature` WHERE `guid` IN (1520129, 1520130);
INSERT INTO `creature` (`guid`, `id`, `map`, `zoneId`, `areaId`, `spawnDifficulties`, `PhaseId`, `PhaseGroup`, `modelid`, `equipment_id`, `position_x`, `position_y`, `position_z`, `orientation`, `spawntimesecs`, `wander_distance`, `currentwaypoint`, `MovementType`, `npcflag`, `unit_flags`, `unit_flags2`, `unit_flags3`, `ScriptName`, `StringId`, `VerifiedBuild`) VALUES
(1520129, 106482, 1520, 0, 0, '14,15,16,17', 0, 0, 0, 0, 1871.0, 1343.5, 598.1, 4.9778, 604800, 0, 0, 0, NULL, NULL, NULL, NULL, 'npc_en_hub_malfurion', 'en_hub_malfurion', 0),
(1520130, 113575, 1520, 0, 0, '14,15,16,17', 0, 0, 11686, 0, 1875.33, 1327.57, 599.4, 0, 604800, 0, 0, 0, NULL, 33554432, NULL, NULL, '', NULL, 0);

-- Iris Cosmetic: only the Iris target (an area-entry spell with no condition hits every unit in 45 yd)
DELETE FROM `conditions` WHERE `SourceTypeOrReferenceId` = 13 AND `SourceEntry` = 225937;
INSERT INTO `conditions` (`SourceTypeOrReferenceId`, `SourceGroup`, `SourceEntry`, `SourceId`, `ElseGroup`, `ConditionTypeOrReference`, `ConditionTarget`, `ConditionValue1`, `ConditionValue2`, `ConditionValue3`, `NegativeCondition`, `ErrorType`, `ErrorTextId`, `ScriptName`, `Comment`) VALUES
(13, 1, 225937, 0, 0, 31, 0, 3, 113575, 0, 0, 0, 0, '', 'Iris Cosmetic - only the Iris (113575)');

-- Piercing the Veil from Malfurion, the version for the instance's difficulty
DELETE FROM `creature_queststarter` WHERE `id` = 106482 AND `quest` IN (44283, 44284, 44285);
INSERT INTO `creature_queststarter` (`id`, `quest`, `VerifiedBuild`) VALUES
(106482, 44283, 0),
(106482, 44284, 0),
(106482, 44285, 0);

DELETE FROM `conditions` WHERE `SourceTypeOrReferenceId` = 19 AND `SourceEntry` IN (44283, 44284, 44285);
INSERT INTO `conditions` (`SourceTypeOrReferenceId`, `SourceGroup`, `SourceEntry`, `SourceId`, `ElseGroup`, `ConditionTypeOrReference`, `ConditionTarget`, `ConditionValue1`, `ConditionValue2`, `ConditionValue3`, `NegativeCondition`, `ErrorType`, `ErrorTextId`, `ScriptName`, `Comment`) VALUES
(19, 0, 44283, 0, 0, 49, 0, 14, 0, 0, 0, 0, 0, '', 'Piercing the Veil (Normal) - Normal difficulty only'),
(19, 0, 44284, 0, 0, 49, 0, 15, 0, 0, 0, 0, 0, '', 'Piercing the Veil (Heroic) - Heroic difficulty only'),
(19, 0, 44285, 0, 0, 49, 0, 16, 0, 0, 0, 0, 0, '', 'Piercing the Veil (Mythic) - Mythic difficulty only');

-- His hub lines (groups 7/8 of 106482; 0-6 are the Cenarius fight's)
DELETE FROM `creature_text` WHERE `CreatureID` = 106482 AND `GroupID` IN (7, 8);
INSERT INTO `creature_text` (`CreatureID`, `GroupID`, `ID`, `Text`, `Type`, `Language`, `Probability`, `Emote`, `Duration`, `Sound`, `SoundPlayType`, `BroadcastTextId`, `TextRange`, `comment`) VALUES
(106482, 7, 0, 'I sense the touch of Cenarius upon this Iris. It is a portal that leads to Moonglade, but the way has been sealed by dark magic. We must sever the tendrils of power that bind it.', 12, 0, 100, 0, 0, 61373, 0, 112987, 0, 'Malfurion Stormrage - hub - Iris sealed'),
(106482, 8, 0, 'Behold, the Iris opens! The way to Cenarius is clear.', 12, 0, 100, 0, 0, 61389, 0, 113008, 0, 'Malfurion Stormrage - hub - Iris opens');

-- Hub portal graphics on their triggers (the user's pings, 2026-12-06), 7 yd above the floor (still sunk at 3 and 4.5)
UPDATE `gameobject` SET `position_x` = 1793.278, `position_y` = 1332.526, `position_z` = 606.92 WHERE `guid` = 1520201; -- Un'goro Crater
UPDATE `gameobject` SET `position_x` = 1831.592, `position_y` = 1256.084, `position_z` = 608.0 WHERE `guid` = 1520202;  -- Thunder Bluff
UPDATE `gameobject` SET `position_x` = 1983.865, `position_y` = 1345.01, `position_z` = 578.61 WHERE `guid` = 1520203;  -- Grizzly Hills
UPDATE `gameobject` SET `position_x` = 1923.111, `position_y` = 1281.893, `position_z` = 624.75 WHERE `guid` = 1520204; -- The Emerald Dreamway
