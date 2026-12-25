-- Rogue: Call of The Uncrowned (40832), The Final Shadow (40839) and A Worthy Blade (40840), Dalaran and the Hall of Shadows
--
-- Sources: the client's DB2 data (quest objectives and points; spells 210001 and 210518 "Sit in Chair", 201343 and 201346,
-- 210017, 210019, 210020, 211245; ConversationLine.db2 for every line's text and order; Vehicle 4727, a chair with one seat
-- that is not left at will; broadcast texts 108893-108904 for the gossip; the choice's art answer-roguecombat); TDB's
-- templates and its sniffed spawns of the council. From LegionCore 7.3.5 (github.com/dufernst/LegionCore-7.3.5, GPL 2.0, world
-- database of 2020-04-25): Red's npc flags, Tess Greymane's position, gossip menus 19220, 19545, 19547 and 19550 with their
-- texts, conversations 1191, 1192, 1973 and 1976 with their speakers and start times, response id 569, the quest starters
-- and the quests' texts.
--
-- Custom: menus 12209000-12209002 (the three plans), guid 12209000. The answer's description is our own wording. Estimated:
-- the end of each conversation, and that Taoshi's two greetings are chosen by the Isle of Thunder quest A Bold Idea.
--
-- lint: texts pending 40840 progress text: none in any source
-- lint: texts pending 40847 progress text: none in any source

-- Rogues only, one quest after the other. The Dreadblades' road opens only to who chose them (tracking quest 40843)
INSERT INTO `quest_template_addon` (`ID`, `AllowableClasses`, `PrevQuestID`, `ScriptName`) VALUES
(40832, 8, 0, ''),
(40839, 8, 40832, 'quest_the_final_shadow'),
(40840, 8, 40839, 'quest_a_worthy_blade'),
(40847, 8, 40840, '')
ON DUPLICATE KEY UPDATE `AllowableClasses`=VALUES(`AllowableClasses`), `PrevQuestID`=VALUES(`PrevQuestID`), `ScriptName`=VALUES(`ScriptName`);
DELETE FROM `conditions` WHERE `SourceTypeOrReferenceId`=19 AND `SourceEntry`=40847;
INSERT INTO `conditions` (`SourceTypeOrReferenceId`, `SourceGroup`, `SourceEntry`, `SourceId`, `ElseGroup`, `ConditionTypeOrReference`, `ConditionTarget`, `ConditionValue1`, `ConditionValue2`, `ConditionValue3`, `NegativeCondition`, `Comment`) VALUES
(19, 0, 40847, 0, 0, 8, 0, 40843, 0, 0, 0, 'A Friendly Accord: the Dreadblades chosen');

DELETE FROM `creature_queststarter` WHERE `quest` IN (40839, 40840, 40847);
INSERT INTO `creature_queststarter` (`id`, `quest`, `VerifiedBuild`) VALUES
(101513, 40839, 0),
(101513, 40840, 0),
(94159, 40847, 0);

-- The Dreadblades come from Dread Admiral Eliza; this tracking quest is rewarded by the choice's spell and would hand them over here
UPDATE `quest_template` SET `RewardItem1`=0, `RewardAmount1`=0 WHERE `ID`=40843;

DELETE FROM `quest_offer_reward` WHERE `ID` IN (40832, 40839, 40840, 40847);
INSERT INTO `quest_offer_reward` (`ID`, `Emote1`, `Emote2`, `Emote3`, `Emote4`, `EmoteDelay1`, `EmoteDelay2`, `EmoteDelay3`, `EmoteDelay4`, `RewardText`, `VerifiedBuild`) VALUES
(40832, 1, 0, 0, 0, 0, 0, 0, 0, 'Apologies for the secrecy - we simply could not risk the wrong person finding us here.', 21021),
(40839, 1, 0, 0, 0, 0, 0, 0, 0, 'Welcome to the Uncrowned, Shadow $n.', 21021),
(40840, 1, 0, 0, 0, 0, 0, 0, 0, 'Excellent choice. That blade will serve you well.', 21021),
(40847, 11, 0, 0, 0, 0, 0, 0, 0, 'Aha! I knew you''d come!', 21021);
DELETE FROM `quest_request_items` WHERE `ID` IN (40839);
INSERT INTO `quest_request_items` (`ID`, `EmoteOnComplete`, `EmoteOnIncomplete`, `EmoteOnCompleteDelay`, `EmoteOnIncompleteDelay`, `CompletionText`, `VerifiedBuild`) VALUES
(40839, 1, 0, 0, 0, 'It''s up to you, $n.', 21215);
DELETE FROM `quest_details` WHERE `ID` IN (40832, 40839, 40840, 40847);
INSERT INTO `quest_details` (`ID`, `Emote1`, `Emote2`, `Emote3`, `Emote4`, `EmoteDelay1`, `EmoteDelay2`, `EmoteDelay3`, `EmoteDelay4`, `VerifiedBuild`) VALUES
(40832, 1, 0, 0, 0, 0, 0, 0, 0, 21021),
(40839, 1, 1, 1, 6, 0, 0, 0, 0, 21021),
(40840, 1, 1, 1, 0, 0, 0, 0, 0, 21021),
(40847, 1, 0, 0, 0, 0, 0, 0, 0, 21021);

-- Level 1 in TDB; Valeera Sanguinar has the same range as her other entries
UPDATE `creature_template_difficulty` SET `MinLevel`=110, `MaxLevel`=110, `LevelScalingMin`=98, `LevelScalingMax`=110
WHERE `DifficultyID`=0 AND `Entry` IN (102018, 101513, 94159, 94138, 98100, 98102);

-- Red answers to the raven and sells his goods
UPDATE `creature_template` SET `npcflag`=129 WHERE `entry`=97004;

-- Tess Greymane at the council's table
DELETE FROM `creature` WHERE `guid`=12209000;
INSERT INTO `creature` (`guid`, `id`, `map`, `zoneId`, `areaId`, `spawnDifficulties`, `PhaseId`, `PhaseGroup`, `modelid`, `equipment_id`, `position_x`, `position_y`, `position_z`, `orientation`, `spawntimesecs`, `wander_distance`, `currentwaypoint`, `MovementType`, `npcflag`, `unit_flags`, `unit_flags2`, `unit_flags3`, `VerifiedBuild`) VALUES
(12209000, 94138, 1220, 0, 0, '0', 0, 0, 0, 0, -952.767, 4545.63, 698.239, 1.48193, 120, 0, 0, 0, NULL, NULL, NULL, NULL, 0);

-- The chair: both seats are creatures the spells summon where the clicked chair stands. The first of their two models is an editor marker
UPDATE `creature_template` SET `VehicleId`=4727 WHERE `entry` IN (105949, 106259);
UPDATE `creature_template_model` SET `Probability`=0 WHERE `CreatureID` IN (105949, 106259) AND `CreatureDisplayID`=4626;
DELETE FROM `conditions` WHERE `SourceTypeOrReferenceId`=13 AND `SourceEntry` IN (210001, 210518);
INSERT INTO `conditions` (`SourceTypeOrReferenceId`, `SourceGroup`, `SourceEntry`, `SourceId`, `ElseGroup`, `ConditionTypeOrReference`, `ConditionTarget`, `ConditionValue1`, `ConditionValue2`, `ConditionValue3`, `NegativeCondition`, `Comment`) VALUES
(13, 1, 210001, 0, 0, 31, 0, 5, 246670, 0, 0, 'Sit in Chair: the seat appears at the chair'),
(13, 1, 210518, 0, 0, 31, 0, 5, 246670, 0, 0, 'Sit in Chair (inducted): the seat appears at the chair');
DELETE FROM `spell_script_names` WHERE `ScriptName` IN ('spell_rogue_sit_in_chair', 'spell_rogue_sit_in_chair_inducted', 'spell_rogue_force_specialization');
INSERT INTO `spell_script_names` (`spell_id`, `ScriptName`) VALUES
(210001, 'spell_rogue_sit_in_chair'),
(210518, 'spell_rogue_sit_in_chair_inducted'),
(211244, 'spell_rogue_force_specialization'),
(211245, 'spell_rogue_force_specialization'),
(211246, 'spell_rogue_force_specialization');

-- The conversations. The council are spawns: Jorach 6005276, Tethys 6005277, Valeera 6005278, Taoshi 6005279, Tess 12209000
DELETE FROM `conversation_template` WHERE `Id` IN (1191, 1192, 1973, 1976);
INSERT INTO `conversation_template` (`Id`, `FirstLineId`, `LastLineEndTime`, `Flags`, `ScriptName`, `VerifiedBuild`) VALUES
(1191, 2820, 9000, 0, '', 0),  -- "We're offering you a seat at our table, $p."
(1192, 2822, 87000, 0, '', 0), -- the induction
(1973, 4145, 24000, 0, '', 0), -- "Consider your choice carefully."
(1976, 4151, 5500, 0, '', 0);  -- "That insignia marks you as one of us."

DELETE FROM `conversation_actors` WHERE `ConversationId` IN (1191, 1192, 1973, 1976);
INSERT INTO `conversation_actors` (`ConversationId`, `ConversationActorId`, `ConversationActorGuid`, `Idx`, `CreatureId`, `CreatureDisplayInfoId`, `NoActorObject`, `ActivePlayerObject`, `VerifiedBuild`) VALUES
(1191, 0, 6005276, 0, 0, 0, 0, 0, 0),
(1192, 0, 6005278, 0, 0, 0, 0, 0, 0),
(1192, 0, 6005276, 1, 0, 0, 0, 0, 0),
(1192, 0, 12209000, 2, 0, 0, 0, 0, 0),
(1192, 0, 6005277, 3, 0, 0, 0, 0, 0),
(1192, 0, 6005279, 4, 0, 0, 0, 0, 0),
(1973, 0, 6005276, 0, 0, 0, 0, 0, 0),
(1973, 0, 6005277, 1, 0, 0, 0, 0, 0),
(1973, 0, 6005278, 2, 0, 0, 0, 0, 0),
(1973, 0, 12209000, 3, 0, 0, 0, 0, 0),
(1976, 0, 6005276, 0, 0, 0, 0, 0, 0);

DELETE FROM `conversation_line_template` WHERE `Id` IN (2820, 2822, 2823, 2835, 2836, 2837, 2838, 4143, 4144, 4145, 4147, 4148, 4149, 4151, 4251, 4252, 8142);
INSERT INTO `conversation_line_template` (`Id`, `StartTime`, `UiCameraID`, `ActorIdx`, `Flags`, `VerifiedBuild`) VALUES
(2820, 0, 0, 0, 0, 0),
(2822, 0, 0, 0, 0, 0),
(2836, 4650, 0, 1, 0, 0),
(4143, 13600, 0, 1, 0, 0),
(2837, 23300, 0, 1, 0, 0),
(4144, 33750, 0, 1, 0, 0),
(2838, 44250, 0, 1, 0, 0),
(2823, 58100, 0, 1, 0, 0),
(2835, 63850, 0, 2, 0, 0),
(4251, 74050, 0, 3, 0, 0),
(4252, 80200, 0, 4, 0, 0),
(8142, 80200, 0, 4, 0, 0),
(4145, 0, 0, 0, 0, 0),
(4148, 2300, 0, 1, 0, 0),
(4149, 12000, 0, 2, 0, 0),
(4147, 18050, 0, 3, 0, 0),
(4151, 0, 0, 0, 0, 0);

-- Taoshi greets an old friend from the Isle of Thunder, or a stranger she has heard of
DELETE FROM `conditions` WHERE `SourceTypeOrReferenceId`=29 AND `SourceEntry` IN (4252, 8142);
INSERT INTO `conditions` (`SourceTypeOrReferenceId`, `SourceGroup`, `SourceEntry`, `SourceId`, `ElseGroup`, `ConditionTypeOrReference`, `ConditionTarget`, `ConditionValue1`, `ConditionValue2`, `ConditionValue3`, `NegativeCondition`, `Comment`) VALUES
(29, 0, 4252, 0, 0, 8, 0, 32655, 0, 0, 0, 'Taoshi, "I have missed our adventures together": A Bold Idea rewarded'),
(29, 0, 8142, 0, 0, 8, 0, 32655, 0, 0, 1, 'Taoshi, "I''ve heard many tales": A Bold Idea not rewarded');

-- A Worthy Blade: the three plans, then the choice
DELETE FROM `npc_text` WHERE `ID` BETWEEN 28888 AND 28894;
INSERT INTO `npc_text` (`ID`, `Probability0`, `BroadcastTextID0`, `VerifiedBuild`) VALUES
(28888, 1, 108893, 0),
(28889, 1, 108895, 0),
(28890, 1, 108897, 0),
(28891, 1, 108899, 0),
(28892, 1, 108902, 0),
(28893, 1, 108903, 0),
(28894, 1, 108904, 0);
DELETE FROM `gossip_menu` WHERE `MenuID` IN (19220, 19545, 19547, 19550, 12209000, 12209001, 12209002);
INSERT INTO `gossip_menu` (`MenuID`, `TextID`, `VerifiedBuild`) VALUES
(19545, 28888, 0),
(19220, 28889, 0),
(12209000, 28890, 0),
(19547, 28891, 0),
(12209001, 28892, 0),
(19550, 28893, 0),
(12209002, 28894, 0);
DELETE FROM `gossip_menu_option` WHERE `MenuID` IN (19220, 19545, 19547, 19550);
INSERT INTO `gossip_menu_option` (`MenuID`, `OptionID`, `OptionNpc`, `OptionText`, `OptionBroadcastTextID`, `ActionMenuID`, `ActionPoiID`, `BoxCoded`, `BoxMoney`, `BoxText`, `BoxBroadcastTextID`, `VerifiedBuild`) VALUES
(19220, 0, 0, 'Tell me about your plan.', 108896, 12209000, 0, 0, 0, NULL, 0, 0),
(19547, 0, 0, 'Tell me about your plan.', 108896, 12209001, 0, 0, 0, NULL, 0, 0),
(19550, 0, 0, 'Tell me about your plan.', 108896, 12209002, 0, 0, 0, NULL, 0, 0),
(19545, 0, 0, 'I''m ready to make a decision.', 108894, 0, 0, 0, 0, NULL, 0, 0);
DELETE FROM `creature_template_gossip` WHERE `CreatureID` IN (94138, 94159, 98102, 101513);
INSERT INTO `creature_template_gossip` (`CreatureID`, `MenuID`, `VerifiedBuild`) VALUES
(94138, 19220, 0),
(94159, 19547, 0),
(98102, 19550, 0),
(101513, 19545, 0);
UPDATE `creature_template` SET `npcflag`=`npcflag`|3 WHERE `entry`=101513;
DELETE FROM `conditions` WHERE `SourceTypeOrReferenceId`=15 AND `SourceGroup` IN (19220, 19545, 19547, 19550);
INSERT INTO `conditions` (`SourceTypeOrReferenceId`, `SourceGroup`, `SourceEntry`, `SourceId`, `ElseGroup`, `ConditionTypeOrReference`, `ConditionTarget`, `ConditionValue1`, `ConditionValue2`, `ConditionValue3`, `NegativeCondition`, `Comment`) VALUES
(15, 19220, 0, 0, 0, 47, 0, 40840, 8, 0, 0, 'Tess''s plan: A Worthy Blade incomplete'),
(15, 19547, 0, 0, 0, 47, 0, 40840, 8, 0, 0, 'Tethys''s plan: A Worthy Blade incomplete'),
(15, 19550, 0, 0, 0, 47, 0, 40840, 8, 0, 0, 'Valeera''s plan: A Worthy Blade incomplete'),
(15, 19545, 0, 0, 0, 47, 0, 40840, 8, 0, 0, 'Ready to decide: A Worthy Blade incomplete'),
(15, 19545, 0, 0, 0, 48, 0, 281294, 0, 1, 0, 'Ready to decide: Tess''s plan considered'),
(15, 19545, 0, 0, 0, 48, 0, 283504, 0, 1, 0, 'Ready to decide: Tethys''s plan considered'),
(15, 19545, 0, 0, 0, 48, 0, 283505, 0, 1, 0, 'Ready to decide: Valeera''s plan considered');

UPDATE `creature_template` SET `AIName`='SmartAI' WHERE `entry` IN (94138, 94159, 98102, 101513);
DELETE FROM `smart_scripts` WHERE `source_type`=0 AND `entryorguid` IN (94138, 94159, 98102, 101513);
INSERT INTO `smart_scripts` (`entryorguid`, `source_type`, `id`, `link`, `event_type`, `event_phase_mask`, `event_chance`, `event_flags`, `event_param1`, `event_param2`, `action_type`, `action_param1`, `target_type`, `comment`) VALUES
(94138, 0, 0, 0, 62, 0, 100, 0, 19220, 0, 134, 210017, 7, 'On gossip option 0 selected - Invoker: Cast 210017 on self (plan considered)'),
(94159, 0, 0, 0, 62, 0, 100, 0, 19547, 0, 134, 210019, 7, 'On gossip option 0 selected - Invoker: Cast 210019 on self (plan considered)'),
(98102, 0, 0, 0, 62, 0, 100, 0, 19550, 0, 134, 210020, 7, 'On gossip option 0 selected - Invoker: Cast 210020 on self (plan considered)'),
(101513, 0, 0, 1, 62, 0, 100, 0, 19545, 0, 72, 0, 7, 'On gossip option 0 selected - Close gossip'),
(101513, 0, 1, 0, 61, 0, 100, 0, 0, 0, 134, 201343, 7, 'Linked - Invoker: Cast 201343 on self (the choice)');

-- Outlaw is the one answer: the Kingslayers and the Fangs of the Devourer have no quests yet
DELETE FROM `playerchoice` WHERE `ChoiceId`=262;
INSERT INTO `playerchoice` (`ChoiceId`, `UiTextureKitId`, `Question`, `HideWarboardHeader`, `MaxResponses`, `ScriptName`, `InfiniteRange`, `VerifiedBuild`) VALUES
(262, 0, 'Which weapon should we pursue first?', 0, NULL, 'playerchoice_weapons_of_legend_rogue', 0, 0);
DELETE FROM `playerchoice_response` WHERE `ChoiceId`=262;
INSERT INTO `playerchoice_response` (`ChoiceId`, `ResponseId`, `Index`, `ChoiceArtFileId`, `Header`, `Answer`, `Description`, `Confirmation`, `VerifiedBuild`) VALUES
(262, 569, 0, 1389396, 'Outlaw', 'Select', 'The Dread Admiral Eliza is the scourge of the South Seas, and many a sailor has learned to fear her cursed blades.\n\nHer ship has been sighted at anchor off the coast of Azsuna in the Broken Isles. Move quickly, and the Dreadblades can be yours.', 'CONFIRM_ARTIFACT_CHOICE', 0);
