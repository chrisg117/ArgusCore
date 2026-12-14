-- Warrior: Odyn and the Valarjar (39654) and Weapons of Legend (40579), Skyhold
--
-- Sources: the client's DB2 data (quest objectives and POIs, spells 197999, 198011 and 211255, broadcast texts 101848 and 111493, the
-- choice's art answer-warriorprotection); TDB's templates. From LegionCore 7.3.5 (github.com/dufernst/LegionCore-7.3.5, GPL 2.0, world
-- database of 2020-04-25): the choice's question and Protection answer, its response id 492, Odyn's gossip menu id 19091 and the turn-in
-- texts of both quests.
--
-- 40579 has no starter in the data; it ends with Odyn, and its map point is his. Accepting it opens choice 236, and a gossip line opens
-- it again (both in npc_odyn). Custom: the quest starter, npc_text id 12206003.
--
-- lint: texts pending 39654 progress text: none in any source
-- lint: texts pending 40579 progress text: none in any source

-- Warriors only; Weapons of Legend follows Odyn and the Valarjar
INSERT INTO `quest_template_addon` (`ID`, `AllowableClasses`, `PrevQuestID`) VALUES
(39654, 1, 0),
(40579, 1, 39654)
ON DUPLICATE KEY UPDATE `AllowableClasses`=VALUES(`AllowableClasses`), `PrevQuestID`=VALUES(`PrevQuestID`);

DELETE FROM `creature_queststarter` WHERE `id`=96469 AND `quest`=40579;
INSERT INTO `creature_queststarter` (`id`, `quest`, `VerifiedBuild`) VALUES
(96469, 40579, 0);

-- The Scale of the Earth-Warder comes from its own scenario (39191); this tracking quest is rewarded by the choice's spell and would
-- hand it over here
UPDATE `quest_template` SET `RewardItem1`=0, `RewardAmount1`=0 WHERE `ID`=40580;

DELETE FROM `quest_offer_reward` WHERE `ID` IN (39654, 40579);
INSERT INTO `quest_offer_reward` (`ID`, `RewardText`, `VerifiedBuild`) VALUES
(39654, 'Now all here know who you are. It is time for armaments befitting my champion.', 0),
(40579, 'I knew you would pick that one. Let us be about it.', 0);

-- Level 1 in TDB; his other entry, 96589, has 111
UPDATE `creature_template_difficulty` SET `MinLevel`=111, `MaxLevel`=111 WHERE `DifficultyID`=0 AND `Entry`=96469;

DELETE FROM `npc_text` WHERE `ID`=12206003;
INSERT INTO `npc_text` (`ID`, `Probability0`, `BroadcastTextID0`, `VerifiedBuild`) VALUES
(12206003, 1, 111493, 0);
DELETE FROM `gossip_menu` WHERE `MenuID`=19091;
INSERT INTO `gossip_menu` (`MenuID`, `TextID`, `VerifiedBuild`) VALUES
(19091, 12206003, 0);
DELETE FROM `gossip_menu_option` WHERE `MenuID`=19091;
INSERT INTO `gossip_menu_option` (`MenuID`, `OptionID`, `OptionNpc`, `OptionText`, `OptionBroadcastTextID`, `ActionMenuID`, `ActionPoiID`, `BoxCoded`, `BoxMoney`, `BoxText`, `BoxBroadcastTextID`, `VerifiedBuild`) VALUES
(19091, 0, 0, 'I would like to review weapons we might pursue.', 101848, 0, 0, 0, 0, NULL, 0, 0);
DELETE FROM `creature_template_gossip` WHERE `CreatureID`=96469;
INSERT INTO `creature_template_gossip` (`CreatureID`, `MenuID`, `VerifiedBuild`) VALUES
(96469, 19091, 0);
DELETE FROM `conditions` WHERE `SourceTypeOrReferenceId`=15 AND `SourceGroup`=19091;
INSERT INTO `conditions` (`SourceTypeOrReferenceId`, `SourceGroup`, `SourceEntry`, `SourceId`, `ElseGroup`, `ConditionTypeOrReference`, `ConditionTarget`, `ConditionValue1`, `ConditionValue2`, `ConditionValue3`, `NegativeCondition`, `ErrorType`, `ErrorTextId`, `ScriptName`, `Comment`) VALUES
(15, 19091, 0, 0, 0, 47, 0, 40579, 8, 0, 0, 0, 0, '', 'Review weapons: Weapons of Legend in the log, no weapon chosen yet');

DELETE FROM `playerchoice` WHERE `ChoiceId`=236;
INSERT INTO `playerchoice` (`ChoiceId`, `UiTextureKitId`, `Question`, `HideWarboardHeader`, `MaxResponses`, `ScriptName`, `InfiniteRange`, `VerifiedBuild`) VALUES
(236, 0, 'Which weapon will you claim first?', 0, NULL, 'playerchoice_weapons_of_legend_warrior', 0, 0);
DELETE FROM `playerchoice_response` WHERE `ChoiceId`=236;
INSERT INTO `playerchoice_response` (`ChoiceId`, `ResponseId`, `Index`, `ChoiceArtFileId`, `Header`, `Answer`, `Description`, `Confirmation`, `VerifiedBuild`) VALUES
(236, 492, 0, 1389406, 'Protection', 'Select', 'An ancient vrykul king crafted a stolen scale of Neltharion, the Earth-Warder into a bulwark of immense power. This great shield now lies by his side, deep in a nearly forgotten tomb.\n\nReclaim this shield and you will reap not only an impenetrable guard, but also a glimpse of the mighty fiery powers of the dragon aspect himself.', 'CONFIRM_ARTIFACT_CHOICE', 0);

DELETE FROM `spell_script_names` WHERE `ScriptName`='spell_warrior_force_specialization';
INSERT INTO `spell_script_names` (`spell_id`, `ScriptName`) VALUES
(211253, 'spell_warrior_force_specialization'),
(211254, 'spell_warrior_force_specialization'),
(211255, 'spell_warrior_force_specialization');
