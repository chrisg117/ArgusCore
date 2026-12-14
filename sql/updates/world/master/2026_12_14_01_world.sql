-- Warrior: An Important Mission (42814), A Desperate Plea (41052) and the class hall founding
--
-- Sources: the client's DB2 data (quests, POIs, spells, broadcast texts, creature weapons), TDB's templates, and
-- Wowhead's quest pages for the turn-in texts.
--
-- Neither quest has a starter in the data. The 7.0 Order Campaign aura in Dalaran (224240) already casts 216497 Summon
-- Dalton (108961) for an Alliance warrior and 216443 Summon Eitrigg (93775) for a Horde one: they now offer the quests.
-- The quests end with Danath Trollbane (96183) and High Overlord Saurfang (93773) at Krasus' Landing. Their reward spell
-- 210908 triggers 192190 (spell_order_hall_founding). "Speak with High Overlord Saurfang" is the conversation 114652,
-- 114653, 114660, 114663, 114668. RewardNextQuest only offers the next quest if the ender starts it too.
--
-- Custom data, not from a sniff: the quest starters, spawn guids 12206000-12206001, npc_text and gossip menu ids
-- 12206001-12206002. Danath and Saurfang stand at their quest POIs; the facings are estimated. Saurfang's display and
-- the weapons are those of the same characters' other entries.
--
-- lint: texts pending 42814 progress text: none in any source
-- lint: texts pending 42815 progress text: none in any source
-- lint: texts pending 38904 progress text: none in any source

-- Warriors only; Return to the Broken Shore follows each faction's call
INSERT INTO `quest_template_addon` (`ID`, `AllowableClasses`, `PrevQuestID`) VALUES
(42814, 1, 0),
(41052, 1, 0),
(42815, 1, 42814),
(38904, 1, 41052)
ON DUPLICATE KEY UPDATE `AllowableClasses`=VALUES(`AllowableClasses`), `PrevQuestID`=VALUES(`PrevQuestID`);

DELETE FROM `creature_queststarter` WHERE (`id`=108961 AND `quest`=42814) OR (`id`=93775 AND `quest`=41052) OR (`id`=96183 AND `quest`=42815) OR (`id`=93773 AND `quest`=38904);
INSERT INTO `creature_queststarter` (`id`, `quest`, `VerifiedBuild`) VALUES
(108961, 42814, 0),
(93775, 41052, 0),
(96183, 42815, 0),
(93773, 38904, 0);

DELETE FROM `quest_offer_reward` WHERE `ID` IN (38904, 41052, 42814, 42815);
INSERT INTO `quest_offer_reward` (`ID`, `RewardText`, `VerifiedBuild`) VALUES
(38904, 'Welcome to Skyhold, hero. Normally one must die to gain entrance, but times have changed.', 0),
(41052, 'Very well, let us see what awaits us on that ill-fated shore.$B$BAt the very least, a lot of dead demons! Hah!', 0),
(42814, 'I am relieved you survived the Broken Shore when so many brave heroes were lost.$B$B<Danath hangs his head in a moment of silence.>$B$BI have been recalled from Honor Hold to aid the Alliance in its darkest hour. It is crucial that we learn from our mistakes.$B$BDo you have time to speak?', 0),
(42815, 'Welcome to the Halls of Valor, hero. Normally one must die to gain entrance, but times have changed.', 0);
DELETE FROM `quest_request_items` WHERE `ID`=41052;
INSERT INTO `quest_request_items` (`ID`, `CompletionText`, `VerifiedBuild`) VALUES
(41052, 'Will you help?', 0);

-- TDB ships these at level 1
UPDATE `creature_template_difficulty` SET `MinLevel`=110, `MaxLevel`=110, `LevelScalingMin`=98, `LevelScalingMax`=110 WHERE `DifficultyID`=0 AND `Entry` IN (108961, 93775, 96183, 93773);

UPDATE `creature_template` SET `npcflag`=`npcflag`|2, `ScriptName`='npc_sergeant_dalton_dalaran' WHERE `entry`=108961;
UPDATE `creature_template` SET `npcflag`=`npcflag`|2, `ScriptName`='npc_eitrigg_dalaran' WHERE `entry`=93775;
UPDATE `creature_template` SET `npcflag`=`npcflag`|2, `AIName`='SmartAI' WHERE `entry`=96183;
UPDATE `creature_template` SET `npcflag`=`npcflag`|3, `AIName`='SmartAI' WHERE `entry`=93773;

DELETE FROM `creature_template_model` WHERE `CreatureID`=93773;
INSERT INTO `creature_template_model` (`CreatureID`, `Idx`, `CreatureDisplayID`, `Probability`, `VerifiedBuild`) VALUES
(93773, 0, 14732, 1, 0);

DELETE FROM `creature_equip_template` WHERE `CreatureID` IN (93773, 93775, 96183, 108961);
INSERT INTO `creature_equip_template` (`CreatureID`, `ID`, `ItemID1`, `AppearanceModID1`, `ItemVisual1`, `ItemID2`, `AppearanceModID2`, `ItemVisual2`, `ItemID3`, `AppearanceModID3`, `ItemVisual3`, `VerifiedBuild`) VALUES
(93773, 1, 155857, 0, 0, 0, 0, 0, 0, 0, 0, 0),
(93775, 1, 10612, 0, 0, 107339, 0, 0, 0, 0, 0, 0),
(96183, 1, 29156, 0, 0, 117413, 0, 0, 0, 0, 0, 0),
(108961, 1, 28115, 0, 0, 0, 0, 0, 0, 0, 0, 0);

DELETE FROM `creature` WHERE `guid` BETWEEN 12206000 AND 12206001;
INSERT INTO `creature` (`guid`, `id`, `map`, `zoneId`, `areaId`, `spawnDifficulties`, `PhaseId`, `PhaseGroup`, `modelid`, `equipment_id`, `position_x`, `position_y`, `position_z`, `orientation`, `spawntimesecs`, `wander_distance`, `currentwaypoint`, `MovementType`, `npcflag`, `unit_flags`, `unit_flags2`, `unit_flags3`, `VerifiedBuild`) VALUES
(12206000, 96183, 1220, 0, 0, '0', 0, 0, 0, 1, -829.00, 4258.00, 746.25, 1.20, 300, 0, 0, 0, NULL, NULL, NULL, NULL, 0), -- Danath Trollbane, Krasus' Landing
(12206001, 93773, 1220, 0, 0, '0', 0, 0, 0, 1, -837.00, 4255.00, 746.28, 1.20, 300, 0, 0, 0, NULL, NULL, NULL, NULL, 0); -- High Overlord Saurfang, Krasus' Landing

-- Who sees them: from the faction's call on, until Return to the Broken Shore is done
DELETE FROM `conditions` WHERE `SourceTypeOrReferenceId`=32 AND `SourceGroup`=3 AND `SourceEntry` IN (96183, 93773);
DELETE FROM `conditions` WHERE `SourceTypeOrReferenceId`=15 AND `SourceGroup` IN (12206001, 12206002);
DELETE FROM `conditions` WHERE `SourceTypeOrReferenceId`=22 AND `SourceEntry`=93773 AND `SourceId`=0;
INSERT INTO `conditions` (`SourceTypeOrReferenceId`, `SourceGroup`, `SourceEntry`, `SourceId`, `ElseGroup`, `ConditionTypeOrReference`, `ConditionTarget`, `ConditionValue1`, `ConditionValue2`, `ConditionValue3`, `NegativeCondition`, `ErrorType`, `ErrorTextId`, `ScriptName`, `Comment`) VALUES
(32, 3, 96183, 0, 0, 47, 0, 42814, 74, 0, 0, 0, 0, '', 'Danath Trollbane: An Important Mission taken or rewarded'),
(32, 3, 96183, 0, 0, 47, 0, 42815, 64, 0, 1, 0, 0, '', 'Danath Trollbane: Return to the Broken Shore not rewarded'),
(32, 3, 93773, 0, 0, 47, 0, 41052, 74, 0, 0, 0, 0, '', 'High Overlord Saurfang: A Desperate Plea taken or rewarded'),
(32, 3, 93773, 0, 0, 47, 0, 38904, 64, 0, 1, 0, 0, '', 'High Overlord Saurfang: Return to the Broken Shore not rewarded'),
(15, 12206001, 0, 0, 0, 47, 0, 41052, 8, 0, 0, 0, 0, '', 'Saurfang, What must you do: A Desperate Plea under way'),
(15, 12206002, 0, 0, 0, 47, 0, 41052, 8, 0, 0, 0, 0, '', 'Saurfang, Then I will go with you: A Desperate Plea under way'),
(22, 1, 93773, 0, 0, 47, 0, 41052, 8, 0, 0, 0, 0, '', 'Saurfang greets: A Desperate Plea under way'),
(22, 3, 93773, 0, 0, 47, 0, 41052, 8, 0, 0, 0, 0, '', 'Saurfang credit: A Desperate Plea under way');

DELETE FROM `npc_text` WHERE `ID` BETWEEN 12206001 AND 12206002;
INSERT INTO `npc_text` (`ID`, `Probability0`, `BroadcastTextID0`, `VerifiedBuild`) VALUES
(12206001, 1, 114652, 0),
(12206002, 1, 114660, 0);
DELETE FROM `gossip_menu` WHERE `MenuID` BETWEEN 12206001 AND 12206002;
INSERT INTO `gossip_menu` (`MenuID`, `TextID`, `VerifiedBuild`) VALUES
(12206001, 12206001, 0),
(12206002, 12206002, 0);
DELETE FROM `gossip_menu_option` WHERE `MenuID` BETWEEN 12206001 AND 12206002;
INSERT INTO `gossip_menu_option` (`MenuID`, `OptionID`, `OptionNpc`, `OptionText`, `OptionBroadcastTextID`, `ActionMenuID`, `ActionPoiID`, `BoxCoded`, `BoxMoney`, `BoxText`, `BoxBroadcastTextID`, `VerifiedBuild`) VALUES
(12206001, 0, 0, 'What must you do?', 114653, 12206002, 0, 0, 0, NULL, 0, 0),
(12206002, 0, 0, 'Then I will go with you. No one should fight alone.', 114663, 0, 0, 0, 0, NULL, 0, 0);
DELETE FROM `creature_template_gossip` WHERE `CreatureID`=93773;
INSERT INTO `creature_template_gossip` (`CreatureID`, `MenuID`, `VerifiedBuild`) VALUES
(93773, 12206001, 0);

-- Lines, from the client's broadcast texts
DELETE FROM `creature_text` WHERE `CreatureID` IN (108961, 93775, 96183, 93773);
INSERT INTO `creature_text` (`CreatureID`, `GroupID`, `ID`, `Text`, `Type`, `Language`, `Probability`, `Emote`, `Duration`, `Sound`, `SoundPlayType`, `BroadcastTextId`, `TextRange`, `comment`) VALUES
(108961, 0, 0, 'Commander! I have a message for you!', 12, 0, 100, 5, 0, 63534, 0, 114677, 0, 'Sergeant Dalton - greeting'),
(108961, 1, 0, 'I bear an important message from Danath Trollbane!', 12, 0, 100, 1, 0, 63535, 0, 114678, 0, 'Sergeant Dalton - the message'),
(108961, 2, 0, 'If you please, this is an urgent matter that requires your attention!', 12, 0, 100, 1, 0, 63536, 0, 114679, 0, 'Sergeant Dalton - reminder'),
(108961, 3, 0, 'Excellent, commander. Danath awaits you on Krasus'' Landing.', 12, 0, 100, 66, 0, 63537, 0, 114680, 0, 'Sergeant Dalton - An Important Mission accepted'),
(93775, 0, 0, '$n, I must speak with you, the matter is urgent!', 12, 0, 100, 5, 0, 63538, 0, 114646, 0, 'Eitrigg - greeting'),
(93775, 1, 0, 'It concerns High Overlord Saurfang! I fear he plans to bring doom upon himself!', 12, 0, 100, 1, 0, 63539, 0, 114647, 0, 'Eitrigg - the message'),
(93775, 2, 0, 'This matter cannot wait, we must speak now!', 12, 0, 100, 1, 0, 63540, 0, 114648, 0, 'Eitrigg - reminder'),
(93775, 3, 0, 'My thanks, champion. I will seek out Thrall and see if he can help.', 12, 0, 100, 1, 0, 63541, 0, 114649, 0, 'Eitrigg - A Desperate Plea accepted'),
(96183, 0, 0, 'Look there, upon that terrible sight. How many disasters must we face before we can at last find peace?', 12, 0, 100, 6, 0, 63543, 0, 114697, 0, 'Danath Trollbane - Return to the Broken Shore accepted'),
(93773, 0, 0, 'Ah, I''ll wager Eitrigg sent you. His concern is noble, but unnecessary.', 12, 0, 100, 1, 0, 75603, 0, 114651, 0, 'High Overlord Saurfang - player near'),
(93773, 1, 0, 'Death is our likely end on those shores. You know this, yet I can see the determination in your eyes. Perhaps you have honor to regain there as well.', 12, 0, 100, 1, 0, 75604, 0, 114668, 0, 'High Overlord Saurfang - the player comes along');

DELETE FROM `smart_scripts` WHERE `entryorguid` IN (96183, 93773) AND `source_type`=0;
INSERT INTO `smart_scripts` (`entryorguid`, `source_type`, `id`, `link`, `event_type`, `event_phase_mask`, `event_chance`, `event_flags`, `event_param1`, `event_param2`, `event_param3`, `event_param4`, `event_param5`, `action_type`, `action_param1`, `action_param2`, `action_param3`, `action_param4`, `action_param5`, `action_param6`, `target_type`, `target_param1`, `target_param2`, `target_param3`, `target_x`, `target_y`, `target_z`, `target_o`, `comment`) VALUES
(96183, 0, 0, 0, 19, 0, 100, 0, 42815, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 7, 0, 0, 0, 0, 0, 0, 0, 'Danath Trollbane - On quest Return to the Broken Shore accepted - Say line 0'),
(93773, 0, 0, 0, 10, 0, 100, 0, 1, 15, 90000, 90000, 1, 1, 0, 0, 0, 0, 0, 0, 7, 0, 0, 0, 0, 0, 0, 0, 'High Overlord Saurfang - Player near - Say line 0'),
(93773, 0, 1, 0, 62, 0, 100, 0, 12206002, 0, 0, 0, 0, 72, 0, 0, 0, 0, 0, 0, 7, 0, 0, 0, 0, 0, 0, 0, 'High Overlord Saurfang - On gossip Then I will go with you - Close gossip'),
(93773, 0, 2, 3, 62, 0, 100, 0, 12206002, 0, 0, 0, 0, 33, 93773, 0, 0, 0, 0, 0, 7, 0, 0, 0, 0, 0, 0, 0, 'High Overlord Saurfang - On gossip Then I will go with you - Credit Speak with High Overlord Saurfang'),
(93773, 0, 3, 0, 61, 0, 100, 0, 0, 0, 0, 0, 0, 1, 1, 0, 0, 0, 0, 0, 7, 0, 0, 0, 0, 0, 0, 0, 'High Overlord Saurfang - Linked - Say line 1');
