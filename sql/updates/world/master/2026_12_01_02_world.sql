-- Paladin: Uther's Tomb (42770 Seeking Guidance, 42771 Keeping the Peace, 42772 Sacred Ground, 42773 The Light Reveals,
-- 42774 Hope Prevails)
--
-- Sources: the client's DB2 data (quests, spells, broadcast texts, the text of scene package 1660 "Uther Ceremony"), TDB's
-- templates, Wowhead's map pins and quest pages, and the live-game videos of the single quests linked there (42771 youtube
-- 0Fx1wARO-2k, 42773 xX__ScbDNXQ).
--
-- The data gives the five quests no starters. 42771 and 42772 run side by side; the second turn-in of the two plays Maxwell's
-- talking head (216237, conversation 2587). The ninth exorcised resident brings Cannoneer Dargal. In the tomb the plaque
-- casts Deep Contemplation (216405 -> 216268), which plays scene 1334: the whole talk with Uther, with its own actors.
--
-- Custom data, not from a sniff: the quest starters, spawn guids 10000100-10000127 (creatures) and 10000100-10000105
-- (gameobjects). Positions are the map pins (about 5 yd exact), the scene's own coordinates in the tomb, and the quest POIs;
-- the west gravestone is at its twin on the client's map. The barrier, its channel's target and the south gravestone are
-- placed by eye. Facings, the talking head's camera and the
-- hostile faction of the residents and Dargal are estimated.
--
-- lint: texts pending 42770 progress text: none in any source
-- lint: texts pending 42771 progress text: none in any source
-- lint: texts pending 42772 progress text: none in any source
-- lint: texts pending 42773 progress text: none in any source
-- lint: z 10000100 on a real gravestone, its place read from the client map
-- lint: z 10000127 floats in the archway on purpose

INSERT INTO `quest_template_addon` (`ID`, `AllowableClasses`, `PrevQuestID`) VALUES
(42770, 2, 40408),
(42771, 2, 42770),
(42772, 2, 42770),
(42773, 2, 42771),
(42774, 2, 42773)
ON DUPLICATE KEY UPDATE `AllowableClasses`=VALUES(`AllowableClasses`), `PrevQuestID`=VALUES(`PrevQuestID`);

DELETE FROM `creature_queststarter` WHERE (`id`=90369 AND `quest`=42770) OR (`id`=108778 AND `quest`=42771) OR (`id`=108777 AND `quest`=42772) OR (`id`=108776 AND `quest` IN (42773, 42774));
INSERT INTO `creature_queststarter` (`id`, `quest`, `VerifiedBuild`) VALUES
(90369, 42770, 0),
(108778, 42771, 0),
(108777, 42772, 0),
(108776, 42773, 0),
(108776, 42774, 0);

-- Level 1 or without a scaling range in TDB; the residents and Dargal are friendly there
UPDATE `creature_template_difficulty` SET `MinLevel`=110, `MaxLevel`=110, `LevelScalingMin`=98, `LevelScalingMax`=110 WHERE `DifficultyID`=0 AND `Entry` IN (108776, 108777, 108778, 108783, 108824, 108847, 108845, 108846, 110635);
UPDATE `creature_template` SET `faction`=14 WHERE `entry` IN (108824, 108847, 110635);
UPDATE `creature_template` SET `ScriptName`='npc_disturbed_resident' WHERE `entry` IN (108824, 108847);
UPDATE `creature_template` SET `ScriptName`='npc_cannoneer_dargal' WHERE `entry`=110635;
UPDATE `creature_template` SET `ScriptName`='npc_lord_maxwell_tyrosus_uthers_tomb' WHERE `entry`=108776;
UPDATE `creature_template` SET `ScriptName`='npc_lord_maxwell_tyrosus_to_the_tomb' WHERE `entry`=108783;

DELETE FROM `creature` WHERE `guid` BETWEEN 10000100 AND 10000127;
INSERT INTO `creature` (`guid`, `id`, `map`, `zoneId`, `areaId`, `spawnDifficulties`, `PhaseId`, `PhaseGroup`, `modelid`, `equipment_id`, `position_x`, `position_y`, `position_z`, `orientation`, `spawntimesecs`, `wander_distance`, `currentwaypoint`, `MovementType`, `npcflag`, `unit_flags`, `unit_flags2`, `unit_flags3`, `VerifiedBuild`) VALUES
(10000100, 108776, 0, 0, 0, '0', 0, 0, 0, 0, 1100.60, -1800.00, 62.45, 1.20, 300, 0, 0, 0, NULL, NULL, NULL, NULL, 0), -- Lord Maxwell Tyrosus, cemetery
(10000101, 108776, 0, 0, 0, '0', 0, 0, 0, 0, 1018.00, -1803.00, 77.44, 0.10, 300, 0, 0, 0, NULL, NULL, NULL, NULL, 0), -- Lord Maxwell Tyrosus, outside the tomb
(10000102, 108776, 0, 0, 0, '0', 0, 0, 0, 0, 981.91, -1823.85, 80.49, 3.42, 300, 0, 0, 0, NULL, NULL, NULL, NULL, 0), -- Lord Maxwell Tyrosus, in the tomb
(10000103, 108777, 0, 0, 0, '0', 0, 0, 0, 0, 1101.70, -1794.80, 62.29, 0.40, 300, 0, 0, 0, NULL, NULL, NULL, NULL, 0), -- High Priest Thel'danis
(10000104, 108778, 0, 0, 0, '0', 0, 0, 0, 0, 1102.30, -1791.00, 62.18, 0.60, 300, 0, 0, 0, NULL, NULL, NULL, NULL, 0), -- Mehlar Dawnblade
(10000105, 90369, 0, 0, 0, '0', 0, 0, 0, 0, 2275.00, -5281.00, 82.13, 3.10, 300, 0, 0, 0, NULL, NULL, NULL, NULL, 0), -- Lord Maxwell Tyrosus, Light's Hope
(10000110, 108824, 0, 0, 0, '0', 0, 0, 0, 0, 1044.70, -1690.30, 61.67, 0.00, 60, 4, 0, 1, NULL, NULL, NULL, NULL, 0), -- Disturbed Resident
(10000111, 108847, 0, 0, 0, '0', 0, 0, 0, 0, 1079.10, -1698.90, 62.43, 1.70, 60, 4, 0, 1, NULL, NULL, NULL, NULL, 0), -- Disturbed Resident
(10000112, 108824, 0, 0, 0, '0', 0, 0, 0, 0, 1119.20, -1707.50, 62.18, 3.40, 60, 4, 0, 1, NULL, NULL, NULL, NULL, 0), -- Disturbed Resident
(10000113, 108847, 0, 0, 0, '0', 0, 0, 0, 0, 1113.50, -1716.10, 62.12, 5.10, 60, 4, 0, 1, NULL, NULL, NULL, NULL, 0), -- Disturbed Resident
(10000114, 108824, 0, 0, 0, '0', 0, 0, 0, 0, 1147.90, -1724.70, 61.89, 0.52, 60, 4, 0, 1, NULL, NULL, NULL, NULL, 0), -- Disturbed Resident
(10000115, 108847, 0, 0, 0, '0', 0, 0, 0, 0, 1056.10, -1741.90, 62.12, 2.22, 60, 4, 0, 1, NULL, NULL, NULL, NULL, 0), -- Disturbed Resident
(10000116, 108824, 0, 0, 0, '0', 0, 0, 0, 0, 1210.90, -1750.50, 63.19, 3.92, 60, 4, 0, 1, NULL, NULL, NULL, NULL, 0), -- Disturbed Resident
(10000117, 108847, 0, 0, 0, '0', 0, 0, 0, 0, 1067.60, -1752.50, 61.73, 5.62, 60, 4, 0, 1, NULL, NULL, NULL, NULL, 0), -- Disturbed Resident
(10000118, 108824, 0, 0, 0, '0', 0, 0, 0, 0, 1205.20, -1759.10, 62.46, 1.04, 60, 4, 0, 1, NULL, NULL, NULL, NULL, 0), -- Disturbed Resident
(10000119, 108847, 0, 0, 0, '0', 0, 0, 0, 0, 1073.30, -1759.10, 62.39, 2.74, 60, 4, 0, 1, NULL, NULL, NULL, NULL, 0), -- Disturbed Resident
(10000120, 108824, 0, 0, 0, '0', 0, 0, 0, 0, 1165.10, -1767.70, 61.32, 4.44, 60, 4, 0, 1, NULL, NULL, NULL, NULL, 0), -- Disturbed Resident
(10000121, 108847, 0, 0, 0, '0', 0, 0, 0, 0, 1142.10, -1767.70, 62.13, 6.14, 60, 4, 0, 1, NULL, NULL, NULL, NULL, 0), -- Disturbed Resident
(10000122, 108824, 0, 0, 0, '0', 0, 0, 0, 0, 1182.30, -1774.30, 61.76, 1.56, 60, 4, 0, 1, NULL, NULL, NULL, NULL, 0), -- Disturbed Resident
(10000123, 108847, 0, 0, 0, '0', 0, 0, 0, 0, 1130.70, -1827.90, 61.22, 3.26, 60, 4, 0, 1, NULL, NULL, NULL, NULL, 0), -- Disturbed Resident
(10000124, 108824, 0, 0, 0, '0', 0, 0, 0, 0, 1205.20, -1741.90, 61.95, 4.96, 60, 4, 0, 1, NULL, NULL, NULL, NULL, 0), -- Disturbed Resident
(10000125, 108847, 0, 0, 0, '0', 0, 0, 0, 0, 1142.10, -1759.10, 62.28, 0.38, 60, 4, 0, 1, NULL, NULL, NULL, NULL, 0), -- Disturbed Resident
(10000126, 108780, 0, 0, 0, '0', 0, 0, 0, 0, 1107.95, -1792.14, 61.58, 0.44, 300, 0, 0, 0, NULL, NULL, NULL, NULL, 0), -- Holy Barrier, in the archway
(10000127, 108780, 0, 0, 0, '0', 0, 0, 11686, 0, 1107.95, -1792.14, 65.08, 0.44, 300, 0, 0, 0, NULL, NULL, NULL, NULL, 0); -- Holy Barrier, invisible: the channel's target in mid-air

DELETE FROM `gameobject` WHERE `guid` BETWEEN 10000100 AND 10000105;
INSERT INTO `gameobject` (`guid`, `id`, `map`, `zoneId`, `areaId`, `spawnDifficulties`, `phaseUseFlags`, `PhaseId`, `PhaseGroup`, `terrainSwapMap`, `position_x`, `position_y`, `position_z`, `orientation`, `rotation0`, `rotation1`, `rotation2`, `rotation3`, `spawntimesecs`, `animprogress`, `state`, `ScriptName`, `StringId`, `VerifiedBuild`) VALUES
(10000100, 251336, 0, 0, 0, '0', 0, 0, 0, -1, 1181.490, -1779.260, 62.110, 5.411, 0, 0, 0.422401, -0.906409, 60, 255, 1, '', NULL, 0), -- Gravestone, west
(10000101, 251340, 0, 0, 0, '0', 0, 0, 0, -1, 1142.810, -1725.620, 61.800, 4.232, 0, 0, 0.855022, -0.518592, 60, 255, 1, '', NULL, 0), -- Gravestone, south
(10000102, 251341, 0, 0, 0, '0', 0, 0, 0, -1, 1067.600, -1748.400, 61.740, 0.000, 0, 0, 0.000000, 1.000000, 60, 255, 1, '', NULL, 0), -- Gravestone, north
(10000103, 251346, 0, 0, 0, '0', 0, 0, 0, -1, 979.383, -1822.806, 80.487, 0.288, 0, 0, 0.143503, 0.989650, 60, 255, 1, '', NULL, 0), -- Memorial Plaque
(10000104, 251350, 0, 0, 0, '0', 0, 0, 0, -1, 968.684, -1826.150, 77.013, 3.342, 0, 0, 0.994984, -0.100036, 60, 255, 1, '', NULL, 0), -- The Light
(10000105, 2082, 0, 0, 0, '0', 0, 0, 0, -1, 979.335, -1822.820, 80.487, 0.288, 0, 0, 0.143493, 0.989651, 60, 255, 1, '', NULL, 0); -- Uther's plaque, out of reach until Maxwell is joined
DELETE FROM `gameobject_overrides` WHERE `spawnId`=10000105;
INSERT INTO `gameobject_overrides` (`spawnId`, `faction`, `flags`) VALUES
(10000105, 0, 16);

-- Who sees what: Maxwell stands in four places under two entries, so his conditions name the spawn
DELETE FROM `conditions` WHERE `SourceTypeOrReferenceId`=32 AND ((`SourceGroup`=3 AND `SourceEntry` IN (90369, 108776, 108777, 108778, 108824, 108847)) OR (`SourceGroup`=5 AND `SourceEntry` IN (2082, 251336, 251340, 251341, 251346, 251350)));
DELETE FROM `conditions` WHERE (`SourceTypeOrReferenceId`=13 AND `SourceEntry`=216037) OR (`SourceTypeOrReferenceId`=17 AND `SourceEntry`=216237) OR (`SourceTypeOrReferenceId`=19 AND `SourceEntry` IN (42770, 42773));
INSERT INTO `conditions` (`SourceTypeOrReferenceId`, `SourceGroup`, `SourceEntry`, `SourceId`, `ElseGroup`, `ConditionTypeOrReference`, `ConditionTarget`, `ConditionValue1`, `ConditionValue2`, `ConditionValue3`, `NegativeCondition`, `ErrorType`, `ErrorTextId`, `ScriptName`, `Comment`) VALUES
(32, 3, 90369, 0, 0, 31, 1, 3, 90369, 12208000, 0, 0, 0, '', 'Maxwell, Krasus'' Landing'),
(32, 3, 90369, 0, 0, 47, 0, 38710, 74, 0, 0, 0, 0, '', 'Maxwell, Krasus'' Landing: An Urgent Gathering taken or rewarded'),
(32, 3, 90369, 0, 0, 47, 0, 42770, 9, 0, 0, 0, 0, '', 'Maxwell, Krasus'' Landing: until he is met at Uther''s Tomb'),
(32, 3, 90369, 0, 1, 31, 1, 3, 90369, 10000105, 0, 0, 0, '', 'Maxwell, Light''s Hope'),
(32, 3, 90369, 0, 1, 47, 0, 42774, 74, 0, 0, 0, 0, '', 'Maxwell, Light''s Hope: Hope Prevails taken or rewarded'),
(32, 3, 108776, 0, 0, 31, 1, 3, 108776, 10000100, 0, 0, 0, '', 'Maxwell, cemetery'),
(32, 3, 108776, 0, 0, 47, 0, 42770, 10, 0, 0, 0, 0, '', 'Maxwell, cemetery: Seeking Guidance in the log'),
(32, 3, 108776, 0, 1, 31, 1, 3, 108776, 10000101, 0, 0, 0, '', 'Maxwell, outside the tomb'),
(32, 3, 108776, 0, 1, 47, 0, 42771, 64, 0, 0, 0, 0, '', 'Maxwell, outside the tomb: Keeping the Peace rewarded'),
(32, 3, 108776, 0, 1, 47, 0, 42772, 64, 0, 0, 0, 0, '', 'Maxwell, outside the tomb: Sacred Ground rewarded'),
(32, 3, 108776, 0, 1, 47, 0, 42773, 1, 0, 0, 0, 0, '', 'Maxwell, outside the tomb: until The Light Reveals is taken'),
(32, 3, 108776, 0, 2, 31, 1, 3, 108776, 10000102, 0, 0, 0, '', 'Maxwell, in the tomb'),
(32, 3, 108776, 0, 2, 47, 0, 42773, 66, 0, 0, 0, 0, '', 'Maxwell, in the tomb: The Light Reveals complete or rewarded'),
(32, 3, 108776, 0, 2, 47, 0, 42774, 9, 0, 0, 0, 0, '', 'Maxwell, in the tomb: until Hope Prevails is complete'),
(32, 3, 108777, 0, 0, 47, 0, 42770, 74, 0, 0, 0, 0, '', 'Thel''danis: Seeking Guidance taken or rewarded'),
(32, 3, 108777, 0, 0, 47, 0, 42774, 11, 0, 0, 0, 0, '', 'Thel''danis: until Hope Prevails is rewarded'),
(32, 3, 108778, 0, 0, 47, 0, 42770, 74, 0, 0, 0, 0, '', 'Mehlar: Seeking Guidance taken or rewarded'),
(32, 3, 108778, 0, 0, 47, 0, 42774, 11, 0, 0, 0, 0, '', 'Mehlar: until Hope Prevails is rewarded'),
(32, 3, 108824, 0, 0, 47, 0, 42771, 10, 0, 0, 0, 0, '', 'Disturbed Resident: Keeping the Peace in the log'),
(32, 3, 108847, 0, 0, 47, 0, 42771, 10, 0, 0, 0, 0, '', 'Disturbed Resident: Keeping the Peace in the log'),
(32, 5, 251336, 0, 0, 47, 0, 42772, 8, 0, 0, 0, 0, '', 'Gravestone: Sacred Ground under way'),
(32, 5, 251336, 0, 0, 48, 0, 284756, 0, 1, 1, 0, 0, '', 'Gravestone: not purified yet'),
(32, 5, 251340, 0, 0, 47, 0, 42772, 8, 0, 0, 0, 0, '', 'Gravestone: Sacred Ground under way'),
(32, 5, 251340, 0, 0, 48, 0, 284757, 0, 1, 1, 0, 0, '', 'Gravestone: not purified yet'),
(32, 5, 251341, 0, 0, 47, 0, 42772, 8, 0, 0, 0, 0, '', 'Gravestone: Sacred Ground under way'),
(32, 5, 251341, 0, 0, 48, 0, 284758, 0, 1, 1, 0, 0, '', 'Gravestone: not purified yet'),
(32, 5, 251346, 0, 0, 47, 0, 42773, 8, 0, 0, 0, 0, '', 'Memorial Plaque: The Light Reveals under way'),
(32, 5, 251346, 0, 0, 48, 0, 284765, 0, 1, 0, 0, 0, '', 'Memorial Plaque: Maxwell joined in the tomb'),
(32, 5, 2082, 0, 0, 31, 1, 5, 2082, 202730, 0, 0, 0, '', 'Uther''s plaque'),
(32, 5, 2082, 0, 0, 47, 0, 42773, 8, 0, 1, 0, 0, '', 'Uther''s plaque: not while The Light Reveals is under way'),
(32, 5, 2082, 0, 1, 31, 1, 5, 2082, 10000105, 0, 0, 0, '', 'Uther''s plaque, out of reach'),
(32, 5, 2082, 0, 1, 47, 0, 42773, 8, 0, 0, 0, 0, '', 'Uther''s plaque, out of reach: The Light Reveals under way'),
(32, 5, 2082, 0, 1, 48, 0, 284765, 0, 1, 1, 0, 0, '', 'Uther''s plaque, out of reach: Maxwell not joined yet'),
(32, 5, 251350, 0, 0, 1, 0, 216268, 0, 0, 0, 0, 0, '', 'The Light: during the ceremony'),
(13, 1, 216037, 0, 0, 31, 0, 3, 108776, 0, 0, 0, 0, '', 'Summon Lord Maxwell Tyrosus: at Maxwell'),
(17, 0, 216237, 0, 0, 47, 0, 42771, 64, 0, 0, 0, 0, '', 'Maxwell''s talking head: Keeping the Peace rewarded'),
(17, 0, 216237, 0, 0, 47, 0, 42772, 64, 0, 0, 0, 0, '', 'Maxwell''s talking head: Sacred Ground rewarded'),
(19, 0, 42770, 0, 0, 8, 0, 40409, 0, 0, 0, 0, 0, '', 'Seeking Guidance: the Ashbringer chosen'),
(19, 0, 42773, 0, 0, 8, 0, 42772, 0, 0, 0, 0, 0, '', 'The Light Reveals: Sacred Ground rewarded');

-- Lines, from the client's broadcast texts
DELETE FROM `creature_text` WHERE `CreatureID` IN (90369, 108776, 108783, 110635);
INSERT INTO `creature_text` (`CreatureID`, `GroupID`, `ID`, `Text`, `Type`, `Language`, `Probability`, `Emote`, `Duration`, `Sound`, `SoundPlayType`, `BroadcastTextId`, `TextRange`, `comment`) VALUES
(90369, 0, 0, 'Brothers and sisters, we must not forget the Ashbringer. Tirion may be gone, but the highblade is still out there somewhere.', 12, 0, 100, 0, 0, 63775, 0, 114468, 0, 'Maxwell Tyrosus - Weapons of Legend rewarded'),
(90369, 1, 0, 'We should leave for Uther''s Tomb at once.', 12, 0, 100, 1, 0, 63795, 0, 114469, 0, 'Maxwell Tyrosus - Seeking Guidance accepted'),
(108776, 0, 0, 'If Tirion is still alive, we will save him... or die trying.', 12, 0, 100, 0, 0, 63813, 0, 114622, 0, 'Maxwell Tyrosus - The Light Reveals rewarded'),
(108783, 0, 0, 'It seems the Highlord''s absence has affected more than just the living.', 12, 0, 100, 3, 0, 63814, 0, 114476, 0, 'Maxwell Tyrosus - cemetery'),
(108783, 1, 0, 'I will prepare the ceremony while you assist our allies.', 12, 0, 100, 1, 0, 63815, 0, 114490, 0, 'Maxwell Tyrosus - cemetery, leaving'),
(108783, 2, 0, 'Uther''s resting place lies just ahead.', 12, 0, 100, 0, 0, 63817, 0, 114565, 0, 'Maxwell Tyrosus - leading into the tomb'),
(108783, 3, 0, 'Begin when you are ready.', 12, 0, 100, 0, 0, 63818, 0, 114575, 0, 'Maxwell Tyrosus - at the plaque'),
(110635, 0, 0, 'Ye won''t be takin'' this son of Ironforge. Eat lead!', 12, 0, 100, 0, 0, 0, 0, 118697, 0, 'Cannoneer Dargal - aggro'),
(110635, 1, 0, 'Is that all ye''ve got? I could do this all day!', 12, 0, 100, 0, 0, 0, 0, 118698, 0, 'Cannoneer Dargal - combat'),
(110635, 1, 1, 'There''s nae hope left for any of us, don''t ye see that?', 12, 0, 100, 0, 0, 0, 0, 118701, 0, 'Cannoneer Dargal - combat'),
(110635, 2, 0, 'Thank... ye...', 12, 0, 100, 0, 0, 0, 0, 118702, 0, 'Cannoneer Dargal - death');

DELETE FROM `smart_scripts` WHERE `entryorguid`=90369 AND `source_type`=0 AND `id` IN (3, 4);
INSERT INTO `smart_scripts` (`entryorguid`, `source_type`, `id`, `link`, `event_type`, `event_phase_mask`, `event_chance`, `event_flags`, `event_param1`, `event_param2`, `event_param3`, `event_param4`, `event_param5`, `action_type`, `action_param1`, `action_param2`, `action_param3`, `action_param4`, `action_param5`, `action_param6`, `target_type`, `target_param1`, `target_param2`, `target_param3`, `target_x`, `target_y`, `target_z`, `target_o`, `comment`) VALUES
(90369, 0, 3, 0, 20, 0, 100, 0, 40408, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 7, 0, 0, 0, 0, 0, 0, 0, 'Maxwell Tyrosus - On quest Weapons of Legend rewarded - Say line 0'),
(90369, 0, 4, 0, 19, 0, 100, 0, 42770, 0, 0, 0, 0, 1, 1, 0, 0, 0, 0, 0, 7, 0, 0, 0, 0, 0, 0, 0, 'Maxwell Tyrosus - On quest Seeking Guidance accepted - Say line 1');

DELETE FROM `conversation_template` WHERE `Id`=2587;
INSERT INTO `conversation_template` (`Id`, `FirstLineId`, `LastLineEndTime`, `Flags`, `ScriptName`, `VerifiedBuild`) VALUES
(2587, 5429, 6000, 0, '', 0);
DELETE FROM `conversation_actors` WHERE `ConversationId`=2587;
INSERT INTO `conversation_actors` (`ConversationId`, `ConversationActorId`, `ConversationActorGuid`, `Idx`, `CreatureId`, `CreatureDisplayInfoId`, `NoActorObject`, `ActivePlayerObject`, `VerifiedBuild`) VALUES
(2587, 0, 0, 0, 108776, 62762, 0, 0, 0);
DELETE FROM `conversation_line_template` WHERE `Id`=5429;
INSERT INTO `conversation_line_template` (`Id`, `StartTime`, `UiCameraID`, `ActorIdx`, `Flags`, `VerifiedBuild`) VALUES
(5429, 0, 82, 0, 0, 0);

DELETE FROM `scene_template` WHERE `SceneId`=1334;
INSERT INTO `scene_template` (`SceneId`, `Flags`, `ScriptPackageID`, `ScriptName`) VALUES
(1334, 16, 1660, 'scene_paladin_uther_ceremony');

DELETE FROM `spell_script_names` WHERE `ScriptName`='spell_paladin_deep_contemplation';
INSERT INTO `spell_script_names` (`spell_id`, `ScriptName`) VALUES
(216268, 'spell_paladin_deep_contemplation');

-- Sacred Ground's map markers: the gravestones' pins and Thel'danis (no rows in the data)
DELETE FROM `quest_poi` WHERE `QuestID`=42772;
INSERT INTO `quest_poi` (`QuestID`, `BlobIndex`, `Idx1`, `ObjectiveIndex`, `QuestObjectiveID`, `QuestObjectID`, `MapID`, `WorldMapAreaId`, `Floor`, `Priority`, `Flags`, `WorldEffectID`, `PlayerConditionID`, `SpawnTrackingID`, `AlwaysAllowMergingBlobs`, `VerifiedBuild`) VALUES
(42772, 0, 0, -1, 0, 0, 0, 22, 0, 0, 0, 0, 0, 0, 0, 0),
(42772, 0, 1, 0, 284747, 108814, 0, 22, 0, 0, 0, 0, 0, 0, 0, 0),
(42772, 1, 2, 0, 284747, 108814, 0, 22, 0, 0, 0, 0, 0, 0, 0, 0),
(42772, 2, 3, 0, 284747, 108814, 0, 22, 0, 0, 0, 0, 0, 0, 0, 0);
DELETE FROM `quest_poi_points` WHERE `QuestID`=42772;
INSERT INTO `quest_poi_points` (`QuestID`, `Idx1`, `Idx2`, `X`, `Y`, `VerifiedBuild`) VALUES
(42772, 0, 0, 1102, -1795, 0),
(42772, 1, 0, 1179, -1779, 0),
(42772, 2, 0, 1143, -1726, 0),
(42772, 3, 0, 1068, -1748, 0);

-- The table and the two at Krasus' Landing go with Maxwell
DELETE FROM `conditions` WHERE `SourceTypeOrReferenceId`=32 AND `ConditionTypeOrReference`=47 AND `ConditionValue1`=42770 AND ((`SourceGroup`=3 AND `SourceEntry` IN (90368, 93249)) OR (`SourceGroup`=5 AND `SourceEntry`=245474));
INSERT INTO `conditions` (`SourceTypeOrReferenceId`, `SourceGroup`, `SourceEntry`, `SourceId`, `ElseGroup`, `ConditionTypeOrReference`, `ConditionTarget`, `ConditionValue1`, `ConditionValue2`, `ConditionValue3`, `NegativeCondition`, `ErrorType`, `ErrorTextId`, `ScriptName`, `Comment`) VALUES
(32, 3, 90368, 0, 0, 47, 0, 42770, 9, 0, 0, 0, 0, '', 'Lady Liadrin (Krasus'' Landing): until Maxwell is met at Uther''s Tomb'),
(32, 3, 93249, 0, 0, 47, 0, 42770, 9, 0, 0, 0, 0, '', 'Vindicator Boros (Krasus'' Landing): until Maxwell is met at Uther''s Tomb'),
(32, 5, 245474, 0, 0, 47, 0, 42770, 9, 0, 0, 0, 0, '', 'Table (Krasus'' Landing): until Maxwell is met at Uther''s Tomb');

-- Thel'danis keeps up the barrier in the archway (216023 at the Holy Barrier 108780, seen in the video)
UPDATE `creature_template_difficulty` SET `MinLevel`=110, `MaxLevel`=110, `LevelScalingMin`=98, `LevelScalingMax`=110, `StaticFlags1`=`StaticFlags1`|536870912 WHERE `DifficultyID`=0 AND `Entry`=108780; -- floating
UPDATE `creature_template` SET `unit_flags`=`unit_flags`|33554432, `AIName`='' WHERE `entry`=108780;
UPDATE `creature_template` SET `AIName`='SmartAI' WHERE `entry`=108777;
DELETE FROM `smart_scripts` WHERE `entryorguid`=108777 AND `source_type`=0;
INSERT INTO `smart_scripts` (`entryorguid`, `source_type`, `id`, `link`, `event_type`, `event_phase_mask`, `event_chance`, `event_flags`, `event_param1`, `event_param2`, `event_param3`, `event_param4`, `event_param5`, `action_type`, `action_param1`, `action_param2`, `action_param3`, `action_param4`, `action_param5`, `action_param6`, `target_type`, `target_param1`, `target_param2`, `target_param3`, `target_x`, `target_y`, `target_z`, `target_o`, `comment`) VALUES
(108777, 0, 0, 0, 60, 0, 100, 0, 1000, 1000, 60000, 60000, 0, 11, 216023, 2, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 'High Priest Thel''danis - Every minute - Cast Holy Barrier');
DELETE FROM `conditions` WHERE (`SourceTypeOrReferenceId`=13 AND `SourceEntry`=216023) OR (`SourceTypeOrReferenceId`=32 AND `SourceGroup`=3 AND `SourceEntry`=108780);
INSERT INTO `conditions` (`SourceTypeOrReferenceId`, `SourceGroup`, `SourceEntry`, `SourceId`, `ElseGroup`, `ConditionTypeOrReference`, `ConditionTarget`, `ConditionValue1`, `ConditionValue2`, `ConditionValue3`, `NegativeCondition`, `ErrorType`, `ErrorTextId`, `ScriptName`, `Comment`) VALUES
(13, 1, 216023, 0, 0, 31, 0, 3, 108780, 10000127, 0, 0, 0, '', 'Holy Barrier: at the invisible one in the middle of the archway'),
(32, 3, 108780, 0, 0, 47, 0, 42770, 74, 0, 0, 0, 0, '', 'Holy Barrier: Seeking Guidance taken or rewarded'),
(32, 3, 108780, 0, 0, 47, 0, 42774, 11, 0, 0, 0, 0, '', 'Holy Barrier: until Hope Prevails is rewarded'),
(32, 3, 108780, 0, 1, 31, 0, 3, 108777, 0, 0, 0, 0, '', 'Holy Barrier: for High Priest Thel''danis, who channels on it');

-- The Thel'danis of the old world (1854), in the tomb, is away while his Legion self is at the archway
DELETE FROM `conditions` WHERE `SourceTypeOrReferenceId`=32 AND `SourceGroup`=3 AND `SourceEntry`=1854;
INSERT INTO `conditions` (`SourceTypeOrReferenceId`, `SourceGroup`, `SourceEntry`, `SourceId`, `ElseGroup`, `ConditionTypeOrReference`, `ConditionTarget`, `ConditionValue1`, `ConditionValue2`, `ConditionValue3`, `NegativeCondition`, `ErrorType`, `ErrorTextId`, `ScriptName`, `Comment`) VALUES
(32, 3, 1854, 0, 0, 47, 0, 42770, 74, 0, 1, 0, 0, '', 'Thel''danis (tomb): before Seeking Guidance is taken'),
(32, 3, 1854, 0, 1, 47, 0, 42774, 64, 0, 0, 0, 0, '', 'Thel''danis (tomb): once Hope Prevails is rewarded');
