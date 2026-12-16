-- Warrior: The Forgening (39530), The Forge of Odyn (39192), The Eye of Odyn (39214) and Thus Begins the War (40585),
-- and the Skyjump between Skyhold and Dalaran
--
-- Sources: the client's DB2 data (quests, criteria, spells, the override bar of Odyn's Gaze, the SkyJump scene package),
-- TDB's templates and quest POIs. From LegionCore 7.3.5 (github.com/dufernst/LegionCore-7.3.5, GPL 2.0, world database
-- of 2020-04-25): Skyseer Ghrent's position and facing, and the four quests' turn-in texts and giver emotes (the texts are
-- Blizzard's). From AshamaneCore (github.com/AshamaneProject/AshamaneCore, GPL 2.0): Aerylia as the Skyjump's giver, and
-- the Skyjump's jump point (in zone_orderhall_warrior.cpp).
--
-- Odyn offers The Forgening once Legacy of the Icebreaker is done; Master Smith Helgar takes it in and offers The Forge of
-- Odyn, whose forge gives the first trait's cost to a weapon nothing has been bought for (as at the other halls' forges),
-- then The Eye of Odyn. Skyseer Ghrent takes it in and offers Thus Begins the War: the Command Map (102589, display 64062,
-- as at the other halls) on the war table opens the adventure map, whose zone quests credit it.
-- Up: at Krasus' Landing, Odyn's Gaze (215997) puts Jump to Skyhold (192085) on the override bar. Down: Aerylia's Skyjump
-- to Dalaran (191473) leaps off Skyhold, 191474 lands at Krasus' Landing, and the SkyJump scene (1747) ends the stun.
--
-- Custom data, not from a sniff: the quest starters, spawn guids 12206060-12206061, gossip menu 12206003 and its text,
-- Odyn's Gaze's area and quest gate, the landing point at Krasus' Landing, the Command Map's height on the table, and the
-- SkyJump scene's flags.
--
-- lint: texts pending 39530 progress text: none in any source
-- lint: texts pending 39192 progress text: none in any source
-- lint: texts pending 39214 progress text: none in any source
-- lint: texts pending 40585 progress text: none in any source
-- lint: z 12206061 on the war table, above the floor
-- lint: poi 39192 no quest_poi row in the data, TDB or LegionCore's database
-- lint: poi 39214 no quest_poi row in the data, TDB or LegionCore's database
-- lint: level 96508 a kill credit of Legacy of the Icebreaker, never seen
-- lint: level 96532 a kill credit of Odyn and the Valarjar, never seen
-- lint: level 103036 a kill credit of Odyn and the Valarjar, never seen

-- Warriors only, one after another from Legacy of the Icebreaker
INSERT INTO `quest_template_addon` (`ID`, `AllowableClasses`, `PrevQuestID`) VALUES
(39530, 1, 39191),
(39192, 1, 39530),
(39214, 1, 39192),
(40585, 1, 39214)
ON DUPLICATE KEY UPDATE `AllowableClasses`=VALUES(`AllowableClasses`), `PrevQuestID`=VALUES(`PrevQuestID`);

DELETE FROM `creature_queststarter` WHERE (`id`=96469 AND `quest`=39530) OR (`id`=96586 AND `quest` IN (39192, 39214)) OR (`id`=100635 AND `quest`=40585);
INSERT INTO `creature_queststarter` (`id`, `quest`, `VerifiedBuild`) VALUES
(96469, 39530, 0),
(96586, 39192, 0),
(96586, 39214, 0),
(100635, 40585, 0);

UPDATE `gameobject_template` SET `ScriptName`='go_skyhold_forge_of_odyn' WHERE `entry`=245726;
UPDATE `creature_template` SET `ScriptName`='npc_aerylia_skyhold' WHERE `entry`=96679;

-- Level 1 in TDB
UPDATE `creature_template_difficulty` SET `MinLevel`=110, `MaxLevel`=110, `LevelScalingMin`=98, `LevelScalingMax`=110 WHERE `DifficultyID`=0 AND `Entry`=100635;

DELETE FROM `creature` WHERE `guid` IN (12206060, 12206061);
INSERT INTO `creature` (`guid`, `id`, `map`, `zoneId`, `areaId`, `spawnDifficulties`, `PhaseId`, `PhaseGroup`, `modelid`, `equipment_id`, `position_x`, `position_y`, `position_z`, `orientation`, `spawntimesecs`, `wander_distance`, `currentwaypoint`, `MovementType`, `npcflag`, `unit_flags`, `unit_flags2`, `unit_flags3`, `VerifiedBuild`) VALUES
(12206060, 100635, 1479, 7813, 7813, '0', 5997, 0, 0, 0, 1138.41, 7219.14, 101.90, 2.79852, 300, 0, 0, 0, NULL, NULL, NULL, NULL, 0), -- Skyseer Ghrent, by the war table
(12206061, 102589, 1479, 7813, 7813, '0', 5997, 0, 64062, 0, 1142.71, 7223.20, 103.00, 0, 300, 0, 0, 0, NULL, NULL, NULL, NULL, 0); -- Command Map, on the war table

-- Aerylia's Skyjump
DELETE FROM `gossip_menu` WHERE `MenuID`=12206003;
INSERT INTO `gossip_menu` (`MenuID`, `TextID`, `VerifiedBuild`) VALUES
(12206003, 68, 0);
DELETE FROM `gossip_menu_option` WHERE `MenuID`=12206003;
INSERT INTO `gossip_menu_option` (`MenuID`, `OptionID`, `OptionNpc`, `OptionText`, `OptionBroadcastTextID`, `ActionMenuID`, `ActionPoiID`, `BoxCoded`, `BoxMoney`, `BoxText`, `BoxBroadcastTextID`, `VerifiedBuild`) VALUES
(12206003, 0, 0, 'Skyjump to Dalaran.', 0, 0, 0, 0, 0, NULL, 0, 0);
DELETE FROM `creature_template_gossip` WHERE `CreatureID`=96679;
INSERT INTO `creature_template_gossip` (`CreatureID`, `MenuID`, `VerifiedBuild`) VALUES
(96679, 12206003, 0);

DELETE FROM `spell_script_names` WHERE `spell_id`=191473 AND `ScriptName`='spell_warrior_skyjump_to_dalaran';
INSERT INTO `spell_script_names` (`spell_id`, `ScriptName`) VALUES
(191473, 'spell_warrior_skyjump_to_dalaran');

-- 191474 lands at Krasus' Landing, facing as its data says
DELETE FROM `spell_target_position` WHERE `ID`=191474;
INSERT INTO `spell_target_position` (`ID`, `EffectIndex`, `OrderIndex`, `MapID`, `PositionX`, `PositionY`, `PositionZ`, `Orientation`, `VerifiedBuild`) VALUES
(191474, 0, 0, 1220, -830.00, 4262.00, 746.25, 1.7654, 0);

-- The landing (247832): package 1929 "7.2.5 - Warrior - SkyJump (RKS)"
DELETE FROM `scene_template` WHERE `SceneId`=1747;
INSERT INTO `scene_template` (`SceneId`, `Flags`, `ScriptPackageID`, `ScriptName`) VALUES
(1747, 20, 1929, '');

-- Odyn's Gaze at Krasus' Landing, once the warrior has reached Skyhold
DELETE FROM `spell_area` WHERE `spell`=215997;
INSERT INTO `spell_area` (`spell`, `area`, `quest_start`, `quest_end`, `aura_spell`, `racemask`, `gender`, `flags`, `quest_start_status`, `quest_end_status`) VALUES
(215997, 7505, 39654, 0, 0, 0, 2, 3, 64, 11);

-- Turn-in texts and giver emotes (LegionCore)
DELETE FROM `quest_offer_reward` WHERE `ID` IN (39192, 39214, 39530, 40585);
INSERT INTO `quest_offer_reward` (`ID`, `Emote1`, `Emote2`, `Emote3`, `Emote4`, `EmoteDelay1`, `EmoteDelay2`, `EmoteDelay3`, `EmoteDelay4`, `RewardText`, `VerifiedBuild`) VALUES
(39192, 0, 0, 0, 0, 0, 0, 0, 0, 'Your weapon has untold potential! You will need to get more acquainted with it first and we can work on it some more.', 21108),
(39214, 0, 0, 0, 0, 0, 0, 0, 0, 'It has been a while since I''ve talked to the living. I hope you don''t mind if I assist you. Being slain in combat has given me a calmer outlook in this emergency than other warriors.', 21108),
(39530, 5, 0, 0, 0, 0, 0, 0, 0, 'That artifact is amazing, I can already see the potential we can unlock.', 21108),
(40585, 1, 0, 0, 0, 0, 0, 0, 0, 'An excellent choice, $ct. As more opportunities arise, I will bring them to your attention. Good luck in battle!', 21108);
DELETE FROM `quest_details` WHERE `ID` IN (39192, 39214, 39530, 40585);
INSERT INTO `quest_details` (`ID`, `Emote1`, `Emote2`, `Emote3`, `Emote4`, `EmoteDelay1`, `EmoteDelay2`, `EmoteDelay3`, `EmoteDelay4`, `VerifiedBuild`) VALUES
(39192, 1, 0, 0, 0, 0, 0, 0, 0, 21108),
(39214, 0, 0, 0, 0, 0, 0, 0, 0, 21108),
(39530, 0, 0, 0, 0, 0, 0, 0, 0, 21108),
(40585, 1, 1, 0, 0, 0, 0, 0, 0, 21108);
