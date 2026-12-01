-- Paladin: An Urgent Gathering (38710), the class hall founding and Weapons of Legend (40408)
--
-- Sources: the client's DB2 data (quest objectives and POIs, spells, broadcast texts), TDB's templates, and Wowhead's
-- "Retribution Paladin Artifact Acquisition Preview" (youtube UdUTYzhD1BU) for Maxwell's staging. That recording is from
-- the beta and has an older first quest, without Travard and Orik.
--
-- 38710 has no starter in the data. The 7.0 Order Campaign aura in Dalaran (224240) already casts 190886 Summon Lord
-- Maxwell Tyrosus (92909) for a paladin who has not taken it: that Maxwell now offers it, greets the paladin (93997),
-- reminds them (114358-114361) and, once it is taken, says 114364 and leaves. 38710's reward spell 210908 triggers 192190
-- (spell_order_hall_founding). 40408 opens choice 235 (197124) on accept; a gossip line opens it again.
--
-- Custom data, not from a sniff: the quest starters, spawn guids 12208000-12208005, npc_text and gossip menu ids
-- 12208001-12208003, response id 2351 and the choice's texts (its art is answer-paladinret). Maxwell, Travard and Orik
-- stand at their quest POIs, their companions beside them; the facings are estimated. Which of the broadcast texts are
-- Travard's (114388-114391) and Orik's (114400, 114401, 114412, 114413) follows from what they say.
--
-- lint: texts pending 38710 progress text: none in any source
-- lint: texts pending 40408 progress text: none in any source

-- Paladins only; Weapons of Legend follows An Urgent Gathering
INSERT INTO `quest_template_addon` (`ID`, `AllowableClasses`, `PrevQuestID`) VALUES
(38710, 2, 0),
(40408, 2, 38710)
ON DUPLICATE KEY UPDATE `AllowableClasses`=VALUES(`AllowableClasses`), `PrevQuestID`=VALUES(`PrevQuestID`);

DELETE FROM `creature_queststarter` WHERE (`id`=92909 AND `quest`=38710) OR (`id`=90369 AND `quest`=40408);
INSERT INTO `creature_queststarter` (`id`, `quest`, `VerifiedBuild`) VALUES
(92909, 38710, 0),
(90369, 40408, 0);

-- The Ashbringer comes from its own scenario (38376); this tracking quest is rewarded by the choice's spell and would
-- hand it over here
UPDATE `quest_template` SET `RewardItem1`=0, `RewardAmount1`=0 WHERE `ID`=40409;

-- TDB ships these at level 1 (108693 at 98-110 without a scaling range)
UPDATE `creature_template_difficulty` SET `MinLevel`=110, `MaxLevel`=110, `LevelScalingMin`=98, `LevelScalingMax`=110 WHERE `DifficultyID`=0 AND `Entry` IN (92909, 90369, 108692, 108693, 108696, 108697, 108698);

UPDATE `creature_template` SET `npcflag`=`npcflag`|2, `ScriptName`='npc_lord_maxwell_tyrosus_dalaran' WHERE `entry`=92909;
UPDATE `creature_template` SET `npcflag`=`npcflag`|3, `AIName`='SmartAI' WHERE `entry`=90369;
UPDATE `creature_template` SET `npcflag`=`npcflag`|1, `AIName`='SmartAI' WHERE `entry` IN (108692, 108693);

DELETE FROM `creature` WHERE `guid` BETWEEN 12208000 AND 12208005;
INSERT INTO `creature` (`guid`, `id`, `map`, `zoneId`, `areaId`, `spawnDifficulties`, `PhaseId`, `PhaseGroup`, `modelid`, `equipment_id`, `position_x`, `position_y`, `position_z`, `orientation`, `spawntimesecs`, `wander_distance`, `currentwaypoint`, `MovementType`, `npcflag`, `unit_flags`, `unit_flags2`, `unit_flags3`, `VerifiedBuild`) VALUES
(12208000, 90369, 1220, 0, 0, '0', 0, 0, 0, 0, -849.00, 4257.00, 746.28, 0.96, 300, 0, 0, 0, NULL, NULL, NULL, NULL, 0), -- Lord Maxwell Tyrosus, Krasus' Landing
(12208001, 108692, 1220, 0, 0, '0', 0, 0, 0, 0, -814.00, 4392.00, 739.27, 1.95, 300, 0, 0, 0, NULL, NULL, NULL, NULL, 0), -- Travard
(12208002, 108696, 1220, 0, 0, '0', 0, 0, 0, 0, -815.80, 4390.00, 739.27, 1.95, 300, 0, 0, 0, NULL, NULL, NULL, NULL, 0), -- Efrina
(12208003, 108698, 1220, 0, 0, '0', 0, 0, 0, 0, -817.00, 4394.00, 739.26, 1.95, 300, 0, 0, 0, NULL, NULL, NULL, NULL, 0), -- Dawnbreaker
(12208004, 108693, 1220, 0, 0, '0', 0, 0, 0, 0, -789.00, 4531.00, 731.02, 4.00, 300, 0, 0, 0, NULL, NULL, NULL, NULL, 0), -- Orik Trueheart
(12208005, 108697, 1220, 0, 0, '0', 0, 0, 0, 0, -786.50, 4529.50, 731.03, 2.60, 300, 0, 0, 0, NULL, NULL, NULL, NULL, 0); -- Tahu Sagewind

-- Who sees them: the gathering while An Urgent Gathering is in the log, Maxwell at the landing from its accept on
DELETE FROM `conditions` WHERE `SourceTypeOrReferenceId`=32 AND `SourceGroup`=3 AND `SourceEntry` IN (90369, 108692, 108693, 108696, 108697, 108698);
DELETE FROM `conditions` WHERE `SourceTypeOrReferenceId`=15 AND `SourceGroup` IN (12208001, 12208002, 12208003);
INSERT INTO `conditions` (`SourceTypeOrReferenceId`, `SourceGroup`, `SourceEntry`, `SourceId`, `ElseGroup`, `ConditionTypeOrReference`, `ConditionTarget`, `ConditionValue1`, `ConditionValue2`, `ConditionValue3`, `NegativeCondition`, `ErrorType`, `ErrorTextId`, `ScriptName`, `Comment`) VALUES
(32, 3, 90369, 0, 0, 47, 0, 38710, 74, 0, 0, 0, 0, '', 'Maxwell (Krasus'' Landing): An Urgent Gathering taken or rewarded'),
(32, 3, 108692, 0, 0, 47, 0, 38710, 10, 0, 0, 0, 0, '', 'Travard: An Urgent Gathering in the log'),
(32, 3, 108696, 0, 0, 47, 0, 38710, 10, 0, 0, 0, 0, '', 'Efrina: An Urgent Gathering in the log'),
(32, 3, 108698, 0, 0, 47, 0, 38710, 10, 0, 0, 0, 0, '', 'Dawnbreaker: An Urgent Gathering in the log'),
(32, 3, 108693, 0, 0, 47, 0, 38710, 10, 0, 0, 0, 0, '', 'Orik Trueheart: An Urgent Gathering in the log'),
(32, 3, 108697, 0, 0, 47, 0, 38710, 10, 0, 0, 0, 0, '', 'Tahu Sagewind: An Urgent Gathering in the log'),
(15, 12208001, 0, 0, 0, 47, 0, 40408, 8, 0, 0, 0, 0, '', 'Review weapons: Weapons of Legend in the log, no weapon chosen yet'),
(15, 12208002, 0, 0, 0, 47, 0, 38710, 8, 0, 0, 0, 0, '', 'Travard: An Urgent Gathering under way'),
(15, 12208002, 0, 0, 0, 48, 0, 284707, 0, 1, 1, 0, 0, '', 'Travard: not gathered yet'),
(15, 12208003, 0, 0, 0, 47, 0, 38710, 8, 0, 0, 0, 0, '', 'Orik: An Urgent Gathering under way'),
(15, 12208003, 0, 0, 0, 48, 0, 284708, 0, 1, 1, 0, 0, '', 'Orik: not gathered yet');

DELETE FROM `npc_text` WHERE `ID` BETWEEN 12208001 AND 12208003;
INSERT INTO `npc_text` (`ID`, `Probability0`, `BroadcastTextID0`, `VerifiedBuild`) VALUES
(12208001, 1, 101847, 0),
(12208002, 1, 114389, 0),
(12208003, 1, 114413, 0);
DELETE FROM `gossip_menu` WHERE `MenuID` BETWEEN 12208001 AND 12208003;
INSERT INTO `gossip_menu` (`MenuID`, `TextID`, `VerifiedBuild`) VALUES
(12208001, 12208001, 0),
(12208002, 12208002, 0),
(12208003, 12208003, 0);
DELETE FROM `gossip_menu_option` WHERE `MenuID` BETWEEN 12208001 AND 12208003;
INSERT INTO `gossip_menu_option` (`MenuID`, `OptionID`, `OptionNpc`, `OptionText`, `OptionBroadcastTextID`, `ActionMenuID`, `ActionPoiID`, `BoxCoded`, `BoxMoney`, `BoxText`, `BoxBroadcastTextID`, `VerifiedBuild`) VALUES
(12208001, 0, 0, 'I would like to review weapons we might pursue.', 101848, 0, 0, 0, 0, NULL, 0, 0),
(12208002, 0, 0, 'Come to Krasus'' Landing. We may be able to help your order.', 114390, 0, 0, 0, 0, NULL, 0, 0),
(12208003, 0, 0, 'You''re needed urgently at Krasus'' Landing first. Tyrosus sent me.', 114412, 0, 0, 0, 0, NULL, 0, 0);
DELETE FROM `creature_template_gossip` WHERE `CreatureID` IN (90369, 108692, 108693);
INSERT INTO `creature_template_gossip` (`CreatureID`, `MenuID`, `VerifiedBuild`) VALUES
(90369, 12208001, 0),
(108692, 12208002, 0),
(108693, 12208003, 0);

-- Lines, from the client's broadcast texts
DELETE FROM `creature_text` WHERE `CreatureID` IN (92909, 108692, 108693);
INSERT INTO `creature_text` (`CreatureID`, `GroupID`, `ID`, `Text`, `Type`, `Language`, `Probability`, `Emote`, `Duration`, `Sound`, `SoundPlayType`, `BroadcastTextId`, `TextRange`, `comment`) VALUES
(92909, 0, 0, '$p, thank the Light I found you. I must speak with you at once.', 12, 0, 100, 1, 0, 52004, 0, 93997, 0, 'Maxwell Tyrosus - greeting'),
(92909, 1, 0, 'I require your aid with a matter of the utmost importance.', 12, 0, 100, 1, 0, 63766, 0, 114358, 0, 'Maxwell Tyrosus - reminder'),
(92909, 1, 1, 'My sincere apologies for the insistence, $p, but we must speak immediately.', 12, 0, 100, 1, 0, 63767, 0, 114359, 0, 'Maxwell Tyrosus - reminder'),
(92909, 1, 2, 'Your counsel is paramount to our next move against the Legion.', 12, 0, 100, 1, 0, 63768, 0, 114360, 0, 'Maxwell Tyrosus - reminder'),
(92909, 1, 3, 'I am here when you are ready.', 12, 0, 100, 1, 0, 63769, 0, 114361, 0, 'Maxwell Tyrosus - reminder'),
(92909, 2, 0, 'Excellent. Meet me at Krasus'' Landing when you are ready.', 12, 0, 100, 66, 0, 63770, 0, 114364, 0, 'Maxwell Tyrosus - An Urgent Gathering accepted'),
(108692, 0, 0, 'Even if no one here will help us, we must fulfill our duty. Let us pray that what remains of our order will be enough.', 12, 0, 100, 0, 0, 63771, 0, 114388, 0, 'Travard - player near'),
(108692, 1, 0, 'If there is any chance of finding aid, Efrina and I will come. Stay, Dawnbreaker.', 12, 0, 100, 2, 0, 63776, 0, 114391, 0, 'Travard - gathered'),
(108693, 0, 0, 'Tyrosus, now he''s a good man. Count me in! There''s too much danger about to turn down a wee bit o'' help!', 12, 0, 100, 1, 6000, 63773, 0, 114400, 0, 'Orik Trueheart - gathered'),
(108693, 1, 0, 'We may not be alone in this after all, Tahu! Let''s see what Tyrosus has ta say.', 12, 0, 100, 1, 0, 63774, 0, 114401, 0, 'Orik Trueheart - gathered, to Tahu');

DELETE FROM `smart_scripts` WHERE `entryorguid` IN (90369, 108692, 108693) AND `source_type`=0;
INSERT INTO `smart_scripts` (`entryorguid`, `source_type`, `id`, `link`, `event_type`, `event_phase_mask`, `event_chance`, `event_flags`, `event_param1`, `event_param2`, `event_param3`, `event_param4`, `event_param5`, `action_type`, `action_param1`, `action_param2`, `action_param3`, `action_param4`, `action_param5`, `action_param6`, `target_type`, `target_param1`, `target_param2`, `target_param3`, `target_x`, `target_y`, `target_z`, `target_o`, `comment`) VALUES
(90369, 0, 0, 0, 19, 0, 100, 0, 40408, 0, 0, 0, 0, 85, 197124, 0, 0, 0, 0, 0, 7, 0, 0, 0, 0, 0, 0, 0, 'Maxwell Tyrosus - On quest Weapons of Legend accepted - Player: cast Player Choice'),
(90369, 0, 1, 0, 62, 0, 100, 0, 12208001, 0, 0, 0, 0, 72, 0, 0, 0, 0, 0, 0, 7, 0, 0, 0, 0, 0, 0, 0, 'Maxwell Tyrosus - On gossip review weapons - Close gossip'),
(90369, 0, 2, 0, 62, 0, 100, 0, 12208001, 0, 0, 0, 0, 85, 197124, 0, 0, 0, 0, 0, 7, 0, 0, 0, 0, 0, 0, 0, 'Maxwell Tyrosus - On gossip review weapons - Player: cast Player Choice'),
(108692, 0, 0, 0, 62, 0, 100, 0, 12208002, 0, 0, 0, 0, 72, 0, 0, 0, 0, 0, 0, 7, 0, 0, 0, 0, 0, 0, 0, 'Travard - On gossip - Close gossip'),
(108692, 0, 1, 0, 62, 0, 100, 0, 12208002, 0, 0, 0, 0, 33, 108692, 0, 0, 0, 0, 0, 7, 0, 0, 0, 0, 0, 0, 0, 'Travard - On gossip - Credit Travard gathered'),
(108692, 0, 2, 0, 62, 0, 100, 0, 12208002, 0, 0, 0, 0, 1, 1, 0, 0, 0, 0, 0, 7, 0, 0, 0, 0, 0, 0, 0, 'Travard - On gossip - Say line 1'),
(108692, 0, 3, 0, 10, 0, 100, 0, 1, 15, 90000, 90000, 1, 1, 0, 0, 0, 0, 0, 0, 7, 0, 0, 0, 0, 0, 0, 0, 'Travard - Player near - Say line 0'),
(108693, 0, 0, 0, 62, 0, 100, 0, 12208003, 0, 0, 0, 0, 72, 0, 0, 0, 0, 0, 0, 7, 0, 0, 0, 0, 0, 0, 0, 'Orik Trueheart - On gossip - Close gossip'),
(108693, 0, 1, 0, 62, 0, 100, 0, 12208003, 0, 0, 0, 0, 33, 108693, 0, 0, 0, 0, 0, 7, 0, 0, 0, 0, 0, 0, 0, 'Orik Trueheart - On gossip - Credit Orik Trueheart gathered'),
(108693, 0, 2, 0, 62, 0, 100, 0, 12208003, 0, 0, 0, 0, 1, 0, 6000, 0, 0, 0, 0, 7, 0, 0, 0, 0, 0, 0, 0, 'Orik Trueheart - On gossip - Say line 0'),
(108693, 0, 3, 0, 52, 0, 100, 0, 0, 108693, 0, 0, 0, 1, 1, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 'Orik Trueheart - Line 0 over - Say line 1');

DELETE FROM `playerchoice` WHERE `ChoiceId`=235;
INSERT INTO `playerchoice` (`ChoiceId`, `UiTextureKitId`, `Question`, `HideWarboardHeader`, `MaxResponses`, `ScriptName`, `InfiniteRange`, `VerifiedBuild`) VALUES
(235, 0, 'Which weapon should we pursue first?', 0, NULL, 'playerchoice_weapons_of_legend_paladin', 0, 0);
DELETE FROM `playerchoice_response` WHERE `ChoiceId`=235;
INSERT INTO `playerchoice_response` (`ChoiceId`, `ResponseId`, `Index`, `ChoiceArtFileId`, `Header`, `Answer`, `Description`, `Confirmation`, `VerifiedBuild`) VALUES
(235, 2351, 0, 1271768, 'Retribution', 'Select', 'Highlord Tirion Fordring and the Ashbringer were lost to the Legion on the Broken Shore.\n\nFind the Highlord and take up the blade that demons and the undead alike have learned to fear.', 'CONFIRM_ARTIFACT_CHOICE', 0);

DELETE FROM `spell_script_names` WHERE `ScriptName`='spell_paladin_force_specialization';
INSERT INTO `spell_script_names` (`spell_id`, `ScriptName`) VALUES
(211238, 'spell_paladin_force_specialization'),
(211239, 'spell_paladin_force_specialization'),
(211240, 'spell_paladin_force_specialization');
