-- An Eye for a Scepter, scenario 1155 (Tol Barad copy, map 1630), rebuilt from the user's video 4XX5y6u7wn8
-- (docs/2026-12-10-tolbarad-video-positions.md). The scenario had only its 8 story NPCs.

-- The prison's own population: Tol Barad's D-Block creatures from TDB's map 732, same places (1630 shares 732's
-- terrain; navmesh z matches), at level 110 on the scenario difficulty only (rows for DifficultyID 12, so Cataclysm
-- Tol Barad keeps its level 85 rows).
DELETE FROM `creature_template_difficulty` WHERE `DifficultyID`=12 AND `Entry` IN (47540, 47542, 47544, 47548, 47549, 48537, 52369, 52389);
INSERT INTO `creature_template_difficulty` (`Entry`, `DifficultyID`, `MinLevel`, `MaxLevel`, `LevelScalingMin`, `LevelScalingMax`, `LevelScalingDeltaMin`, `LevelScalingDeltaMax`, `ContentTuningID`, `HealthScalingExpansion`, `HealthModifier`, `ManaModifier`, `ArmorModifier`, `DamageModifier`, `CreatureDifficultyID`, `TypeFlags`, `TypeFlags2`, `LootID`, `PickPocketLootID`, `SkinLootID`, `GoldMin`, `GoldMax`, `StaticFlags1`, `StaticFlags2`, `StaticFlags3`, `StaticFlags4`, `StaticFlags5`, `StaticFlags6`, `StaticFlags7`, `StaticFlags8`, `VerifiedBuild`)
SELECT `Entry`, 12, 110, 110, 98, 110, 0, 0, 0, 6, `HealthModifier`, `ManaModifier`, `ArmorModifier`, `DamageModifier`, `CreatureDifficultyID`, `TypeFlags`, `TypeFlags2`, 0, 0, 0, 0, 0, `StaticFlags1`, `StaticFlags2`, `StaticFlags3`, `StaticFlags4`, `StaticFlags5`, `StaticFlags6`, `StaticFlags7`, `StaticFlags8`, 0
FROM `creature_template_difficulty` WHERE `DifficultyID`=0 AND `Entry` IN (47540, 47542, 47544, 47548, 47549, 48537, 52369, 52389);

DELETE FROM `creature` WHERE `guid` BETWEEN 16300100 AND 16300149;
INSERT INTO `creature` (`guid`, `id`, `map`, `zoneId`, `areaId`, `spawnDifficulties`, `PhaseId`, `PhaseGroup`, `modelid`, `equipment_id`, `position_x`, `position_y`, `position_z`, `orientation`, `spawntimesecs`, `wander_distance`, `currentwaypoint`, `MovementType`, `npcflag`, `unit_flags`, `unit_flags2`, `unit_flags3`, `VerifiedBuild`) VALUES
(16300100, 47544, 1630, 0, 0, '12', 0, 0, 0, 0, -973.33, 1037.77, 84.58, 4.375, 120, 5, 0, 1, NULL, NULL, NULL, NULL, 0),
(16300101, 47540, 1630, 0, 0, '12', 0, 0, 0, 0, -932.27, 1211.32, 84.58, 3.457, 120, 5, 0, 1, NULL, NULL, NULL, NULL, 0),
(16300102, 47540, 1630, 0, 0, '12', 0, 0, 0, 0, -950.9, 1124.93, 84.58, 0.404, 120, 5, 0, 1, NULL, NULL, NULL, NULL, 0),
(16300103, 47540, 1630, 0, 0, '12', 0, 0, 0, 0, -967.26, 1215.21, 84.76, 1.373, 120, 5, 0, 1, NULL, NULL, NULL, NULL, 0),
(16300104, 47540, 1630, 0, 0, '12', 0, 0, 0, 0, -970.54, 1090.48, 84.58, 1.222, 120, 5, 0, 1, NULL, NULL, NULL, NULL, 0),
(16300105, 47540, 1630, 0, 0, '12', 0, 0, 0, 0, -975.38, 1166.21, 84.64, 3.473, 120, 5, 0, 1, NULL, NULL, NULL, NULL, 0),
(16300106, 47540, 1630, 0, 0, '12', 0, 0, 0, 0, -1001.36, 1125.12, 84.54, 3.383, 120, 5, 0, 1, NULL, NULL, NULL, NULL, 0),
(16300107, 47540, 1630, 0, 0, '12', 0, 0, 0, 0, -1090.85, 1173.59, 121.21, 0.505, 120, 5, 0, 1, NULL, NULL, NULL, NULL, 0),
(16300108, 47540, 1630, 0, 0, '12', 0, 0, 0, 0, -1095.88, 1130.87, 120.64, 1.682, 120, 5, 0, 1, NULL, NULL, NULL, NULL, 0),
(16300109, 47548, 1630, 0, 0, '12', 0, 0, 0, 0, -924.8, 1126.2, 84.56, 4.808, 120, 5, 0, 1, NULL, NULL, NULL, NULL, 0),
(16300110, 47548, 1630, 0, 0, '12', 0, 0, 0, 0, -951.23, 1217.01, 84.58, 3.485, 120, 5, 0, 1, NULL, NULL, NULL, NULL, 0),
(16300111, 47548, 1630, 0, 0, '12', 0, 0, 0, 0, -967.38, 1189.27, 84.58, 4.158, 120, 5, 0, 1, NULL, NULL, NULL, NULL, 0),
(16300112, 47548, 1630, 0, 0, '12', 0, 0, 0, 0, -968.69, 1143.25, 84.58, 5.573, 120, 5, 0, 1, NULL, NULL, NULL, NULL, 0),
(16300113, 47548, 1630, 0, 0, '12', 0, 0, 0, 0, -969.15, 1074.58, 84.58, 5.756, 120, 5, 0, 1, NULL, NULL, NULL, NULL, 0),
(16300114, 47548, 1630, 0, 0, '12', 0, 0, 0, 0, -972.28, 1112.39, 84.74, 4.608, 120, 5, 0, 1, NULL, NULL, NULL, NULL, 0),
(16300115, 47548, 1630, 0, 0, '12', 0, 0, 0, 0, -998.44, 1216.84, 84.58, 3.165, 120, 5, 0, 1, NULL, NULL, NULL, NULL, 0),
(16300116, 47548, 1630, 0, 0, '12', 0, 0, 0, 0, -1074.63, 1193.72, 123.77, 5.227, 120, 5, 0, 1, NULL, NULL, NULL, NULL, 0),
(16300117, 47548, 1630, 0, 0, '12', 0, 0, 0, 0, -1087.49, 1104.48, 123, 3.281, 120, 5, 0, 1, NULL, NULL, NULL, NULL, 0),
(16300118, 47548, 1630, 0, 0, '12', 0, 0, 0, 0, -1090.99, 1153.38, 120.6, 0.198, 120, 5, 0, 1, NULL, NULL, NULL, NULL, 0),
(16300119, 47549, 1630, 0, 0, '12', 0, 0, 0, 0, -985.27, 1087.6, 84.67, 0, 120, 5, 0, 1, NULL, NULL, NULL, NULL, 0),
(16300120, 47549, 1630, 0, 0, '12', 0, 0, 0, 0, -985.71, 1072.09, 84.67, 0, 120, 5, 0, 1, NULL, NULL, NULL, NULL, 0),
(16300121, 47549, 1630, 0, 0, '12', 0, 0, 0, 0, -981.26, 1169.88, 84.54, 0.545, 120, 5, 0, 1, NULL, NULL, NULL, NULL, 0),
(16300122, 47549, 1630, 0, 0, '12', 0, 0, 0, 0, -952.94, 1183.22, 84.59, 0.66, 120, 5, 0, 1, NULL, NULL, NULL, NULL, 0),
(16300123, 47549, 1630, 0, 0, '12', 0, 0, 0, 0, -913.6, 1138.66, 84.54, 0.755, 120, 5, 0, 1, NULL, NULL, NULL, NULL, 0),
(16300124, 47549, 1630, 0, 0, '12', 0, 0, 0, 0, -1057.17, 1188.64, 121.55, 0.091, 120, 5, 0, 1, NULL, NULL, NULL, NULL, 0),
(16300125, 47549, 1630, 0, 0, '12', 0, 0, 0, 0, -1069.79, 1173.96, 121.07, 0.883, 120, 5, 0, 1, NULL, NULL, NULL, NULL, 0),
(16300126, 47549, 1630, 0, 0, '12', 0, 0, 0, 0, -1086.98, 1198.49, 124.84, 1.663, 120, 5, 0, 1, NULL, NULL, NULL, NULL, 0),
(16300127, 47549, 1630, 0, 0, '12', 0, 0, 0, 0, -1087.82, 1089.06, 124.57, 1.437, 120, 5, 0, 1, NULL, NULL, NULL, NULL, 0),
(16300128, 47549, 1630, 0, 0, '12', 0, 0, 0, 0, -1111, 1107.14, 121.06, 0, 120, 5, 0, 1, NULL, NULL, NULL, NULL, 0),
(16300129, 47542, 1630, 0, 0, '12', 0, 0, 0, 0, -949.13, 1209.23, 84.58, 6.053, 120, 5, 0, 1, NULL, NULL, NULL, NULL, 0),
(16300130, 47542, 1630, 0, 0, '12', 0, 0, 0, 0, -966.17, 1163.42, 84.59, 4.412, 120, 5, 0, 1, NULL, NULL, NULL, NULL, 0),
(16300131, 47542, 1630, 0, 0, '12', 0, 0, 0, 0, -967.29, 1089.59, 84.58, 5.101, 120, 5, 0, 1, NULL, NULL, NULL, NULL, 0),
(16300132, 47542, 1630, 0, 0, '12', 0, 0, 0, 0, -969.72, 1196.15, 84.58, 1.344, 120, 5, 0, 1, NULL, NULL, NULL, NULL, 0),
(16300133, 47542, 1630, 0, 0, '12', 0, 0, 0, 0, -977.56, 1213.57, 84.58, 6.146, 120, 5, 0, 1, NULL, NULL, NULL, NULL, 0),
(16300134, 47542, 1630, 0, 0, '12', 0, 0, 0, 0, -978.32, 1114.74, 84.58, 5.203, 120, 5, 0, 1, NULL, NULL, NULL, NULL, 0),
(16300135, 47542, 1630, 0, 0, '12', 0, 0, 0, 0, -1097.13, 1120.07, 122.22, 1.902, 120, 5, 0, 1, NULL, NULL, NULL, NULL, 0),
(16300136, 47542, 1630, 0, 0, '12', 0, 0, 0, 0, -1102.26, 1151.38, 119.2, 4.666, 120, 5, 0, 1, NULL, NULL, NULL, NULL, 0),
(16300137, 47542, 1630, 0, 0, '12', 0, 0, 0, 0, -1068.84, 1101.93, 122.14, 3.073, 120, 5, 0, 1, NULL, NULL, NULL, NULL, 0),
(16300138, 47542, 1630, 0, 0, '12', 0, 0, 0, 0, -1080.14, 1184.08, 122.35, 3.138, 120, 5, 0, 1, NULL, NULL, NULL, NULL, 0),
(16300139, 48537, 1630, 0, 0, '12', 0, 0, 0, 0, -924.95, 1120.53, 84.58, 3.503, 120, 5, 0, 1, NULL, NULL, NULL, NULL, 0),
(16300140, 48537, 1630, 0, 0, '12', 0, 0, 0, 0, -952.55, 1181.73, 84.58, 4.786, 120, 5, 0, 1, NULL, NULL, NULL, NULL, 0),
(16300141, 48537, 1630, 0, 0, '12', 0, 0, 0, 0, -962.49, 1151.19, 84.58, 1.712, 120, 5, 0, 1, NULL, NULL, NULL, NULL, 0),
(16300142, 48537, 1630, 0, 0, '12', 0, 0, 0, 0, -978.77, 1147.39, 84.58, 0.503, 120, 5, 0, 1, NULL, NULL, NULL, NULL, 0),
(16300143, 48537, 1630, 0, 0, '12', 0, 0, 0, 0, -968.23, 1066.45, 84.57, 4.395, 120, 5, 0, 1, NULL, NULL, NULL, NULL, 0),
(16300144, 48537, 1630, 0, 0, '12', 0, 0, 0, 0, -961.54, 1177.17, 84.58, 4.67, 120, 5, 0, 1, NULL, NULL, NULL, NULL, 0),
(16300145, 48537, 1630, 0, 0, '12', 0, 0, 0, 0, -971.1, 1113.33, 84.69, 0.604, 120, 5, 0, 1, NULL, NULL, NULL, NULL, 0),
(16300146, 48537, 1630, 0, 0, '12', 0, 0, 0, 0, -983.49, 1166.89, 84.55, 4.713, 120, 5, 0, 1, NULL, NULL, NULL, NULL, 0),
(16300147, 48537, 1630, 0, 0, '12', 0, 0, 0, 0, -981.45, 1041.83, 84.58, 0.602, 120, 5, 0, 1, NULL, NULL, NULL, NULL, 0),
(16300148, 48537, 1630, 0, 0, '12', 0, 0, 0, 0, -985.35, 1073.3, 84.58, 0.182, 120, 5, 0, 1, NULL, NULL, NULL, NULL, 0),
(16300149, 48537, 1630, 0, 0, '12', 0, 0, 0, 0, -1002.32, 1132.83, 84.54, 1.879, 120, 5, 0, 1, NULL, NULL, NULL, NULL, 0);

-- Stage 1 ends at the Shadow Council group, dead by the D-Block wall (video 3:44): two warlocks and two enforcers,
-- feigning death (29266), not selectable
DELETE FROM `creature` WHERE `guid` BETWEEN 16300200 AND 16300203;
INSERT INTO `creature` (`guid`, `id`, `map`, `zoneId`, `areaId`, `spawnDifficulties`, `PhaseId`, `PhaseGroup`, `modelid`, `equipment_id`, `position_x`, `position_y`, `position_z`, `orientation`, `spawntimesecs`, `wander_distance`, `currentwaypoint`, `MovementType`, `npcflag`, `unit_flags`, `unit_flags2`, `unit_flags3`, `VerifiedBuild`) VALUES
(16300200, 109952, 1630, 0, 0, '12', 0, 0, 0, 0, -1092.0, 1168.0, 121.91, 1.20, 300, 0, 0, 0, NULL, 33555200, NULL, NULL, 0),
(16300201, 109953, 1630, 0, 0, '12', 0, 0, 0, 0, -1096.0, 1163.0, 121.14, 4.10, 300, 0, 0, 0, NULL, 33555200, NULL, NULL, 0),
(16300202, 109952, 1630, 0, 0, '12', 0, 0, 0, 0, -1090.0, 1162.0, 122.80, 2.60, 300, 0, 0, 0, NULL, 33555200, NULL, NULL, 0),
(16300203, 109953, 1630, 0, 0, '12', 0, 0, 0, 0, -1097.0, 1170.0, 120.89, 5.50, 300, 0, 0, 0, NULL, 33555200, NULL, NULL, 0);
DELETE FROM `creature_addon` WHERE `guid` BETWEEN 16300200 AND 16300203;
INSERT INTO `creature_addon` (`guid`, `PathId`, `mount`, `MountCreatureID`, `StandState`, `AnimTier`, `VisFlags`, `SheathState`, `PvPFlags`, `emote`, `aiAnimKit`, `movementAnimKit`, `meleeAnimKit`, `visibilityDistanceType`, `auras`) VALUES
(16300200, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, '29266'),
(16300201, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, '29266'),
(16300202, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, '29266'),
(16300203, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, '29266');
UPDATE `creature_template_difficulty` SET `MinLevel`=110, `MaxLevel`=110, `LevelScalingMin`=98, `LevelScalingMax`=110, `HealthScalingExpansion`=6 WHERE `Entry`=109953 AND `DifficultyID`=0 AND `MinLevel`<110;

-- Moved to the video's places: stage 1's trigger to the dead group; stage 7's trigger and Allaris to where she waits
-- (10:28); Occul'tharon into Occu'thar's room (757's Occu'thar shifted by 3989 -> 5579: -513.15, -5865.97)
UPDATE `areatrigger` SET `PosX`=-1094.0, `PosY`=1166.0, `PosZ`=121.84 WHERE `SpawnId`=16300000;
UPDATE `areatrigger` SET `PosX`=-972.0, `PosY`=1150.0, `PosZ`=84.77 WHERE `SpawnId`=16300003;
UPDATE `creature` SET `position_x`=-972.0, `position_y`=1150.0, `position_z`=84.77, `orientation`=5.80 WHERE `guid`=16300005;
UPDATE `creature` SET `position_x`=-244.65, `position_y`=-4312.17, `position_z`=180.20, `orientation`=4.71 WHERE `guid`=16300007;

-- Stage 9: the warlock walks into Baradin Hold through the fortress's own portal (AreaTrigger 6664 on map 732 at
-- -1274.0, 1050.1, 110.0; the WMO shows the portal, 1630 has no trigger for it). Ours, at the portal floor
DELETE FROM `areatrigger_template` WHERE `Id`=16300005 AND `IsCustom`=1;
INSERT INTO `areatrigger_template` (`Id`, `IsCustom`, `Flags`, `ActionSetId`, `ActionSetFlags`, `VerifiedBuild`) VALUES
(16300005, 1, 1, 0, 0, 0);
DELETE FROM `areatrigger_create_properties` WHERE `Id`=16300005 AND `IsCustom`=1;
INSERT INTO `areatrigger_create_properties` (`Id`, `IsCustom`, `AreaTriggerId`, `IsAreatriggerCustom`, `Flags`, `MoveCurveId`, `ScaleCurveId`, `MorphCurveId`, `FacingCurveId`, `AnimId`, `AnimKitId`, `DecalPropertiesId`, `SpellForVisuals`, `TimeToTargetScale`, `Speed`, `Shape`, `ShapeData0`, `ShapeData1`, `ShapeData2`, `ShapeData3`, `ShapeData4`, `ShapeData5`, `ScriptName`, `VerifiedBuild`) VALUES
(16300005, 1, 16300005, 1, 0, 0, 0, 0, 0, -1, 0, 0, NULL, 0, 1, 0, 5, 5, 0, 0, 0, 0, '', 0);
DELETE FROM `areatrigger` WHERE `SpawnId`=16300005;
INSERT INTO `areatrigger` (`SpawnId`, `AreaTriggerCreatePropertiesId`, `IsCustom`, `MapId`, `SpawnDifficulties`, `PosX`, `PosY`, `PosZ`, `Orientation`, `PhaseUseFlags`, `PhaseId`, `PhaseGroup`, `ScriptName`, `Comment`, `VerifiedBuild`) VALUES
(16300005, 16300005, 1, 1630, '12', -1270.00, 1050.00, 107.20, 0, 0, 0, 0, 'at_tol_barad_baradin_hold_portal', 'Tol Barad (warlock scenario 1155) - the Baradin Hold portal: Baradin Hold', 0);

-- Lines, as the client's conversation chains order them (ConversationLine 6069, 6071, 6085) and the video's chat
-- shows them. Fixed speakers: 116456-116459 are Nagaz's (were on Allaris and Tyranis); Tyranis's last is 116395
DELETE FROM `creature_text` WHERE `CreatureID` IN (109955, 109964) OR (`CreatureID`=109956 AND `GroupID` IN (0, 1, 2, 3, 4, 5, 6, 11, 12));
INSERT INTO `creature_text` (`CreatureID`, `GroupID`, `ID`, `Text`, `Type`, `Language`, `Probability`, `Emote`, `Duration`, `Sound`, `SoundPlayType`, `BroadcastTextId`, `TextRange`, `comment`) VALUES
(109956, 0, 0, 'It matters not. Gul''dan knows the Eye is here, but Tol Barad is huge and overrun. I believe an important document, a manifest of prisoners, is located in this block.', 12, 0, 100, 0, 0, 0, 0, 116383, 0, 'Allaris Narassin - the manifest'),
(109956, 1, 0, 'In his infinite wisdom, Nagaz here sent his only remaining disciple to scout below. I suggest you find out what happened to him while we search elsewhere.', 12, 0, 100, 0, 0, 0, 0, 116385, 0, 'Allaris Narassin - Nagaz''s disciple'),
(109956, 3, 0, 'Came up empty? No Nagaz either, I see. Not to worry, we all know how the lower echelons of our group scramble for position. Enough nonsense. What we seek is here!', 12, 0, 100, 0, 0, 0, 0, 116484, 0, 'Allaris Narassin - back to the manifest'),
(109956, 4, 0, 'Hmm... yes, I see. This entry clearly speaks of a void terror. It must have consumed the Eye in the Twisting Nether. Its purpose here is irrelevant. Quickly, let us get to Baradin Hold!', 12, 0, 100, 0, 0, 0, 0, 116489, 0, 'Allaris Narassin - the manifest read'),
(109956, 5, 0, 'It is here the most dangerous prisoners were kept. Best not wander about. No telling what may lurk in the shadows.', 12, 0, 100, 0, 0, 0, 0, 116967, 0, 'Allaris Narassin - Baradin Hold'),
(109956, 6, 0, 'To think the Horde and Alliance once waged war to control this prison. As usual, their small-minded efforts were misguided and futile.', 12, 0, 100, 0, 0, 0, 0, 116968, 0, 'Allaris Narassin - Baradin Hold'),
(109956, 11, 0, 'Insolent orc! You should have awaited my arrival!', 14, 0, 100, 0, 0, 0, 0, 116350, 0, 'Allaris Narassin - the warlock reaches the dead'),
(109956, 12, 0, 'Ah, reinforcements at last. You have the Book of Medivh? I expected Jergosh, but you will do. Still, your timing could have been better.', 12, 0, 100, 0, 0, 0, 0, 116381, 0, 'Allaris Narassin - greets the warlock'),
(109955, 0, 0, 'Hmmph... I saw Tyranis go off to the right before I was forced to retreat.', 12, 0, 100, 0, 0, 0, 0, 116387, 0, 'Nagaz - Tyranis went right'),
(109955, 1, 0, 'I had things well in hand. Those fools were weak! We are better off without them!', 14, 0, 100, 0, 0, 0, 0, 116357, 0, 'Nagaz - the warlock reaches the dead'),
(109955, 2, 0, 'Jergosh and the others didn''t make it? How... convenient.', 12, 0, 100, 0, 0, 0, 0, 116382, 0, 'Nagaz - convenient'),
(109955, 3, 0, 'Found Tyranis too late, did you? Pity...', 12, 0, 100, 0, 0, 0, 0, 116456, 0, 'Nagaz - after Tyranis'),
(109955, 4, 0, 'Anyway, follow me! There''s something over here I... need your help with.', 12, 0, 100, 0, 0, 0, 0, 116457, 0, 'Nagaz - follow me'),
(109955, 5, 0, 'I''ll have that book now... and you''ll be having a little "accident"!', 12, 0, 100, 0, 0, 0, 0, 116458, 0, 'Nagaz - the trap'),
(109955, 6, 0, 'I should be... the one... at Gul''dan''s side...', 12, 0, 100, 0, 0, 0, 0, 116459, 0, 'Nagaz - dies'),
(109964, 0, 0, 'You there! Aid me! But carefully, or it will pull you in, too!', 12, 0, 100, 0, 0, 0, 0, 116391, 0, 'Tyranis Malem - chained'),
(109964, 1, 0, 'You... aren''t you some sort of hero? Why are you helping the Shadow Cou-- nevermind! Pull me out! I will vouch for you, I swear!', 12, 0, 100, 0, 0, 0, 0, 116392, 0, 'Tyranis Malem - pull me out'),
(109964, 2, 0, 'What are you...  NOOOOoooo...', 12, 0, 100, 0, 0, 0, 0, 116395, 0, 'Tyranis Malem - pulled in');
