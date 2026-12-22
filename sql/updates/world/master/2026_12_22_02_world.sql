-- The Hall of Shadows (areas 8011 and 8012), the rogue's class hall: Honoring Success (40950), Right Tools for the Job (40994),
-- Injection of Power (40995), Delegation (40996) and Lethal Efficiency (40997), with the people of the hall.
--
-- Sources: the client's DB2 data (quests, spells, broadcast texts, models); LegionCore 7.3.5's world database of 2020-04-25
-- (github.com/dufernst/LegionCore-7.3.5, GPL 2.0): the spawns, weapons, poses, auras and greetings, who gives each quest, when
-- Marin and Nikki are there, Marin's menu, the quests' turn-in texts; a recording of Honoring Success (youtube tzkNsLQDqR8): when
-- each line is said, Vanessa VanCleef's health, spells and the health at which she speaks and yields.
--
-- Our own: Vanessa stands by Nikki's table once Honoring Success is handed in (LegionCore has her there for everyone). The people
-- of the later campaign, the gate before the Crucible, the order hall's shipments and the vendors' stock are not here yet.

-- The quests, in order, for rogues
INSERT INTO `quest_template_addon` (`ID`, `AllowableClasses`, `PrevQuestID`) VALUES
(40950, 8, 40849),
(40994, 8, 40950),
(40995, 8, 40994),
(40996, 8, 40995),
(40997, 8, 40996)
ON DUPLICATE KEY UPDATE `AllowableClasses`=VALUES(`AllowableClasses`), `PrevQuestID`=VALUES(`PrevQuestID`);

DELETE FROM `creature_queststarter` WHERE `quest` IN (40950, 40994, 40995, 40996, 40997);
INSERT INTO `creature_queststarter` (`id`, `quest`, `VerifiedBuild`) VALUES
(101513, 40950, 0),
(101513, 40994, 0),
(102594, 40995, 0),
(102594, 40996, 0),
(98092, 40997, 0);

-- Where to look for Nikki
DELETE FROM `quest_poi` WHERE `QuestID`=40996;
INSERT INTO `quest_poi` (`QuestID`, `BlobIndex`, `Idx1`, `ObjectiveIndex`, `MapID`, `WorldMapAreaId`, `Floor`, `SpawnTrackingID`, `VerifiedBuild`) VALUES
(40996, 0, 0, -1, 1220, 1014, 4, 1068975, 23877),
(40996, 0, 1, 32, 1220, 1014, 4, 1121891, 23877);
DELETE FROM `quest_poi_points` WHERE `QuestID`=40996;
INSERT INTO `quest_poi_points` (`QuestID`, `Idx1`, `Idx2`, `X`, `Y`, `VerifiedBuild`) VALUES
(40996, 0, 0, -890, 4560, 22908),
(40996, 1, 0, -942, 4582, 22908);

DELETE FROM `quest_offer_reward` WHERE `ID` IN (40950, 40994, 40995, 40996, 40997);
INSERT INTO `quest_offer_reward` (`ID`, `Emote1`, `Emote2`, `Emote3`, `Emote4`, `EmoteDelay1`, `EmoteDelay2`, `EmoteDelay3`, `EmoteDelay4`, `RewardText`, `VerifiedBuild`) VALUES
(40950, 1, 0, 0, 0, 0, 0, 0, 0, 'It seems you''ve struck a nerve.', 21108),
(40994, 0, 0, 0, 0, 0, 0, 0, 0, 'So, what can I do for you today $GMr.:Ms.; $n?', 21021),
(40995, 1, 0, 0, 0, 0, 0, 0, 0, 'Hey, don''t even mention it, pal. I''m here for ya any time you need anything!$B$BSeriously though, don''t mention it. There are some folks that would do anything to get their hands on this stuff.', 21021),
(40996, 1, 0, 0, 0, 0, 0, 0, 0, 'I don''t know nothin'' about nobody.$B$BOh, who I am I kidding, I know everything about everybody! How''s it goin'', Shadow $n?', 21021),
(40997, 1, 0, 0, 0, 0, 0, 0, 0, 'I''ll make sure Vanessa gets to work right away while you''re gone - she can be a bit... fiesty.', 21021);
DELETE FROM `quest_request_items` WHERE `ID` IN (40950, 40995);
INSERT INTO `quest_request_items` (`ID`, `EmoteOnComplete`, `EmoteOnIncomplete`, `EmoteOnCompleteDelay`, `EmoteOnIncompleteDelay`, `CompletionText`, `VerifiedBuild`) VALUES
(40950, 0, 0, 0, 0, 'It''s kill or be killed.', 21215),
(40995, 0, 0, 0, 0, 'It''s like my momma used to say - if you''ve got the coin, we''ve got a deal.', 21021);
DELETE FROM `quest_details` WHERE `ID` IN (40950, 40994, 40995, 40996, 40997);
INSERT INTO `quest_details` (`ID`, `Emote1`, `Emote2`, `Emote3`, `Emote4`, `EmoteDelay1`, `EmoteDelay2`, `EmoteDelay3`, `EmoteDelay4`, `VerifiedBuild`) VALUES
(40950, 1, 1, 0, 0, 0, 0, 0, 0, 21108),
(40994, 1, 0, 0, 0, 0, 0, 0, 0, 21021),
(40995, 1, 0, 0, 0, 0, 0, 0, 0, 21021),
(40996, 1, 1, 0, 0, 0, 0, 0, 0, 21021),
(40997, 1, 0, 0, 0, 0, 0, 0, 0, 21021);

-- What is said, for the ears of the rogue it is meant for (text range 5)
DELETE FROM `creature_text` WHERE `CreatureID` IN (94138, 94159, 98100, 98102, 101513, 102534, 102594);
INSERT INTO `creature_text` (`CreatureID`, `GroupID`, `ID`, `Text`, `Type`, `Language`, `Probability`, `Emote`, `Duration`, `Sound`, `SoundPlayType`, `BroadcastTextId`, `TextRange`, `comment`) VALUES
(101513, 0, 0, 'Hear! Hear! I''d like to propose a toast.', 12, 0, 100, 0, 0, 63616, 0, 104699, 5, 'Lord Jorach Ravenholdt to Player'),
(101513, 1, 0, 'Today, $p secured the legendary Dreadblades, and in doing so has enabled us to strike at the Legion directly.', 12, 0, 100, 0, 0, 63618, 0, 104703, 5, 'Lord Jorach Ravenholdt to Player'),
(101513, 2, 0, 'Join me in raising a glass not only to our newest Shadow, but to the dawn of a new era for the Uncrowned.', 12, 0, 100, 0, 0, 63620, 0, 109228, 5, 'Lord Jorach Ravenholdt to Player'),
(101513, 3, 0, 'VanCleef, the Uncrowned still have a use for you. You have a choice... live and serve as $p''s agent... or die where you stand.', 12, 0, 100, 0, 0, 63630, 0, 104822, 5, 'Lord Jorach Ravenholdt to Player'),
(101513, 4, 0, 'Then it''s settled. Congratulations, $p. VanCleef is one of our best, as you''ve seen firsthand.', 12, 0, 100, 0, 0, 63632, 0, 104812, 5, 'Lord Jorach Ravenholdt to Player'),
(101513, 5, 0, 'I trust you will be true to your word, Vanessa. I''d hate to imagine your father being disappointed in you.', 12, 0, 100, 0, 0, 63633, 0, 104813, 5, 'Lord Jorach Ravenholdt to Player'),
(98100, 0, 0, 'Well done!', 12, 0, 100, 0, 0, 63621, 0, 109236, 5, 'Taoshi to Player'),
(94159, 0, 0, 'Somethin''s off about this here brew...', 12, 0, 100, 0, 0, 63622, 0, 109229, 5, 'Fleet Admiral Tethys to Player'),
(94138, 0, 0, 'Vanessa...?', 12, 0, 100, 0, 0, 63623, 0, 109230, 5, 'Princess Tess Greymane to Player'),
(94138, 1, 0, 'Oh, my head... Valeera, you okay?', 12, 0, 100, 0, 0, 63629, 0, 109243, 5, 'Princess Tess Greymane to Player'),
(98102, 0, 0, 'Valeera nods.', 16, 0, 100, 273, 0, 0, 0, 109244, 5, 'Valeera Sanguinar to Player'),
(102534, 0, 0, 'They say I died in the Deadmines. Fools! It''s all too simple to mimic the effects of death when your assailants'' minds are addled with neurotoxins.', 12, 0, 100, 0, 0, 63626, 0, 104800, 5, 'Vanessa VanCleef to Player'),
(102534, 1, 0, 'Did you know that I was favored to become the final Shadow? Yet despite their assurances, every single one of them put their lot in with you instead!', 12, 0, 100, 0, 0, 63627, 0, 104790, 5, 'Vanessa VanCleef to Player'),
(102534, 2, 0, 'It''s a pity, really. Jorach did so much for me. He won''t be happy when he comes to and finds you dead.', 12, 0, 100, 0, 0, 63628, 0, 104792, 5, 'Vanessa VanCleef to Player'),
(102534, 3, 0, 'Let''s see how long you last.', 12, 0, 100, 0, 0, 63634, 0, 104791, 5, 'Vanessa VanCleef to Player'),
(102534, 4, 0, 'It''s nothing personal. This is purely business.', 12, 0, 100, 0, 0, 63635, 0, 104795, 5, 'Vanessa VanCleef to Player'),
(102534, 5, 0, 'Come on, show me the "legendary fighter" I''ve heard so much about!', 12, 0, 100, 0, 0, 63636, 0, 109241, 5, 'Vanessa VanCleef to Player'),
(102534, 6, 0, 'No! I''ve worked too hard to be undermined by the likes of you!', 12, 0, 100, 0, 0, 63637, 0, 109242, 5, 'Vanessa VanCleef to Player'),
(102534, 7, 0, 'Stop! Stop! No more!', 12, 0, 100, 0, 0, 63638, 0, 104798, 5, 'Vanessa VanCleef to Player'),
(102534, 8, 0, 'Shockingly, I''d prefer to live.', 12, 0, 100, 0, 0, 63631, 0, 104823, 5, 'Vanessa VanCleef to Player'),
(102594, 0, 0, 'Whoa, whoa, whoa. Is that the new Shadow I see walkin'' into my vault? Un-freakin''-believable!', 12, 0, 100, 0, 0, 63643, 0, 104888, 5, 'Marin Noggenfogger to Player'),
(102594, 1, 0, 'That''ll do just fine. Thank you kindly!', 12, 0, 100, 0, 0, 63640, 0, 104894, 5, 'Marin Noggenfogger to Player'),
(102594, 2, 0, 'Hey, hey, hey. I don''t want no trouble. Go right ahead, geez!', 12, 0, 100, 0, 0, 63641, 0, 104895, 5, 'Marin Noggenfogger to Player');

-- Lord Jorach Ravenholdt: a script for the toast; it opens the choice of weapons too, as his SmartAI did
DELETE FROM `smart_scripts` WHERE `entryorguid`=101513 AND `source_type`=0;
UPDATE `creature_template` SET `AIName`='', `ScriptName`='npc_lord_jorach_ravenholdt' WHERE `entry`=101513;
UPDATE `creature_template` SET `npcflag`=0, `unit_class`=4, `ScriptName`='npc_vanessa_vancleef_uncrowned' WHERE `entry`=102534;
UPDATE `creature_template` SET `npcflag`=`npcflag`|3, `ScriptName`='npc_marin_noggenfogger' WHERE `entry`=102594;
UPDATE `creature_template` SET `ScriptName`='npc_nikki_the_gossip' WHERE `entry`=98092;
UPDATE `creature_template` SET `npcflag`=137438953472 WHERE `entry`=98093; -- the map opens missions and the zone choice, as Command Map 102589 does
UPDATE `creature_template` SET `faction`=35 WHERE `entry`=102550; -- 2110 is hostile to players
UPDATE `gameobject_template` SET `ScriptName`='go_crucible_of_the_uncrowned' WHERE `entry`=249516;

-- Marin Noggenfogger wants a hundred gold, or a weapon at his throat
DELETE FROM `npc_text` WHERE `ID`=28277;
INSERT INTO `npc_text` (`ID`, `Probability0`, `BroadcastTextID0`, `VerifiedBuild`) VALUES (28277, 1, 104890, 0);
DELETE FROM `gossip_menu` WHERE `MenuID`=19255;
INSERT INTO `gossip_menu` (`MenuID`, `TextID`, `VerifiedBuild`) VALUES (19255, 28277, 0);
DELETE FROM `creature_template_gossip` WHERE `CreatureID`=102594;
INSERT INTO `creature_template_gossip` (`CreatureID`, `MenuID`, `VerifiedBuild`) VALUES (102594, 19255, 0);
DELETE FROM `gossip_menu_option` WHERE `MenuID`=19255;
INSERT INTO `gossip_menu_option` (`MenuID`, `OptionID`, `OptionNpc`, `OptionText`, `OptionBroadcastTextID`, `BoxMoney`, `BoxText`, `BoxBroadcastTextID`, `VerifiedBuild`) VALUES
(19255, 0, 0, 'Here''s 100 gold. Fair?', 104891, 1000000, 'Are you sure?', 104892, 0),
(19255, 1, 0, '<Hold a weapon to Marin''s throat.> How''s this for business?', 104893, 0, NULL, 0, 0);
DELETE FROM `conditions` WHERE `SourceTypeOrReferenceId`=15 AND `SourceGroup`=19255;
INSERT INTO `conditions` (`SourceTypeOrReferenceId`, `SourceGroup`, `SourceEntry`, `SourceId`, `ElseGroup`, `ConditionTypeOrReference`, `ConditionTarget`, `ConditionValue1`, `ConditionValue2`, `ConditionValue3`, `NegativeCondition`, `Comment`) VALUES
(15, 19255, 0, 0, 0, 47, 0, 40995, 8, 0, 0, 'Marin Noggenfogger - pay him: Injection of Power in progress'),
(15, 19255, 0, 0, 0, 48, 0, 281615, 0, 0, 0, 'Marin Noggenfogger - pay him: not convinced yet'),
(15, 19255, 1, 0, 0, 47, 0, 40995, 8, 0, 0, 'Marin Noggenfogger - threaten him: Injection of Power in progress'),
(15, 19255, 1, 0, 0, 48, 0, 281615, 0, 0, 0, 'Marin Noggenfogger - threaten him: not convinced yet');

-- Who is there when
DELETE FROM `conditions` WHERE `SourceTypeOrReferenceId`=32 AND `SourceGroup`=3 AND `SourceEntry` IN (98092, 98093, 102550, 102594);
INSERT INTO `conditions` (`SourceTypeOrReferenceId`, `SourceGroup`, `SourceEntry`, `SourceId`, `ElseGroup`, `ConditionTypeOrReference`, `ConditionTarget`, `ConditionValue1`, `ConditionValue2`, `ConditionValue3`, `NegativeCondition`, `Comment`) VALUES
(32, 3, 102594, 0, 0, 47, 0, 40994, 74, 0, 0, 'Marin Noggenfogger in the Hall of Shadows: Right Tools for the Job taken'),
(32, 3, 98092, 0, 0, 47, 0, 40996, 74, 0, 0, 'Nikki the Gossip in the Hall of Shadows: Delegation taken'),
(32, 3, 98093, 0, 0, 47, 0, 40996, 74, 0, 0, 'Scouting Map in the Hall of Shadows: Delegation taken'),
(32, 3, 102550, 0, 0, 47, 0, 40950, 64, 0, 0, 'Vanessa VanCleef by the Scouting Map: Honoring Success rewarded');

-- The people of the hall have a word for whoever asks (their trainers' menus in LegionCore are its own and stay out)
DELETE FROM `npc_text` WHERE `ID` IN (30547, 30401, 30031, 24362, 28897, 30475, 30464, 30477, 30474, 30479, 30478, 30476, 30480, 28899, 29656);
INSERT INTO `npc_text` (`ID`, `Probability0`, `BroadcastTextID0`, `VerifiedBuild`) VALUES
(30547, 1, 122591, 0),
(30401, 1, 122118, 0),
(30031, 1, 120320, 0),
(24362, 1, 85107, 0),
(28897, 1, 108925, 0),
(30475, 1, 122349, 0),
(30464, 1, 122300, 0),
(30477, 1, 122352, 0),
(30474, 1, 122348, 0),
(30479, 1, 122354, 0),
(30478, 1, 122353, 0),
(30476, 1, 122350, 0),
(30480, 1, 122355, 0),
(28899, 1, 108932, 0),
(29656, 1, 115616, 0);
DELETE FROM `gossip_menu` WHERE `MenuID` IN (16767, 19552, 19553, 19949, 20179, 20322, 20371, 20380, 20381, 20382, 20383, 20384, 20385, 20386, 20423);
INSERT INTO `gossip_menu` (`MenuID`, `TextID`, `VerifiedBuild`) VALUES
(16767, 24362, 0),
(19552, 28897, 0),
(19553, 28899, 0),
(19949, 29656, 0),
(20179, 30031, 0),
(20322, 30401, 0),
(20371, 30464, 0),
(20380, 30474, 0),
(20381, 30475, 0),
(20382, 30476, 0),
(20383, 30477, 0),
(20384, 30478, 0),
(20385, 30479, 0),
(20386, 30480, 0),
(20423, 30547, 0);
DELETE FROM `creature_template_gossip` WHERE `CreatureID` IN (94141, 94456, 98092, 98093, 102641, 103792, 103829, 105984, 105986, 105987, 105988, 105989, 105990, 105992, 106002, 106030, 106038, 109609);
INSERT INTO `creature_template_gossip` (`CreatureID`, `MenuID`, `VerifiedBuild`) VALUES
(94141, 20423, 0),
(94456, 11755, 0),
(98092, 20322, 0),
(98093, 18747, 0),
(102641, 20179, 0),
(103792, 16767, 0),
(103829, 19552, 0),
(105984, 20381, 0),
(105986, 20371, 0),
(105987, 20383, 0),
(105988, 20380, 0),
(105989, 20385, 0),
(105990, 20384, 0),
(105992, 20382, 0),
(106002, 20386, 0),
(106030, 19553, 0),
(106038, 2189, 0),
(109609, 19949, 0);
UPDATE `creature_template` SET `npcflag`=`npcflag`|1 WHERE `entry` IN (94141, 94456, 98092, 98093, 102641, 103792, 103829, 105984, 105986, 105987, 105988, 105989, 105990, 105992, 106002, 106030, 106038, 109609);

-- The armor sets on show cannot be selected or fought
UPDATE `creature_template` SET `unit_flags`=33555200, `unit_flags2`=67110912 WHERE `entry` IN (112229, 112230, 112232, 112233, 112234, 112235, 112236, 112238, 112239, 112240, 112428);

-- The training dummies stand and take it
UPDATE `creature_template` SET `ScriptName`='npc_training_dummy' WHERE `entry` IN (92164, 92165, 92166);

-- Most of them are level 1 in TDB
UPDATE `creature_template_difficulty` SET `MinLevel`=110, `MaxLevel`=110, `LevelScalingMin`=98, `LevelScalingMax`=110 WHERE `DifficultyID`=0 AND `Entry` IN (94141, 94162, 94328, 94456, 94458, 98092, 98115, 99863, 101471, 101490, 101500, 102134, 102145, 102534, 102550, 102594, 102603, 102604, 102605, 102641, 103789, 103791, 103792, 103828, 103829, 103830, 103834, 103839, 105854, 105855, 105904, 105974, 105975, 105976, 105977, 105978, 105982, 105983, 105984, 105985, 105986, 105987, 105988, 105989, 105990, 105992, 105993, 105997, 106000, 106002, 106004, 106023, 106030, 106034, 106038, 106040, 106044, 106045, 106046, 106050, 106051, 106054, 106056, 106063, 106064, 106066, 106075, 106079, 106081, 106084, 106125, 108221, 109609, 111897, 113852, 121282);

-- Vanessa VanCleef has 1.01 million health at level 100 in the recording
UPDATE `creature_template_difficulty` SET `HealthModifier`=1 WHERE `DifficultyID`=0 AND `Entry`=102534;

DELETE FROM `creature_equip_template` WHERE `CreatureID` IN (94141, 94456, 94458, 98092, 98115, 101471, 101490, 102534, 102550, 102594, 103789, 103829, 103830, 105854, 105855, 105975, 105977, 105982, 105983, 105984, 105985, 105986, 105987, 105988, 105989, 105990, 105993, 105997, 106000, 106002, 106004, 106030, 106038, 106040, 106044, 106046, 106050, 106051, 106056, 106075, 106079, 106081, 106084, 109609, 113852, 121282);
INSERT INTO `creature_equip_template` (`CreatureID`, `ID`, `ItemID1`, `ItemID2`, `ItemID3`, `VerifiedBuild`) VALUES
(94141, 1, 61297, 0, 61297, 0),
(94456, 1, 1897, 0, 0, 0),
(94458, 1, 12791, 0, 0, 0),
(98092, 1, 54827, 0, 0, 0),
(98115, 1, 122088, 0, 122089, 0),
(101471, 1, 107409, 0, 0, 0),
(101490, 1, 113918, 0, 113918, 0),
(102534, 1, 18816, 0, 18816, 0),
(102550, 1, 18816, 0, 18816, 0),
(102594, 1, 45861, 0, 0, 0),
(103789, 1, 0, 0, 2704, 0),
(103829, 1, 2199, 0, 3695, 0),
(103830, 1, 1117, 0, 0, 0),
(105854, 1, 101487, 0, 101487, 0),
(105855, 1, 101487, 0, 101487, 0),
(105975, 1, 2703, 0, 13859, 0),
(105977, 1, 2716, 0, 0, 0),
(105982, 1, 12332, 0, 3698, 0),
(105983, 1, 12332, 0, 3698, 0),
(105984, 1, 2179, 0, 5285, 0),
(105985, 1, 1900, 0, 5284, 0),
(105986, 1, 34282, 0, 0, 0),
(105987, 1, 2179, 0, 5285, 0),
(105988, 1, 5281, 0, 0, 0),
(105989, 1, 2184, 0, 0, 0),
(105990, 1, 1900, 0, 5281, 0),
(105993, 1, 2180, 0, 5285, 0),
(105997, 1, 17282, 0, 17283, 0),
(106000, 1, 37075, 0, 37075, 0),
(106002, 1, 5281, 0, 0, 0),
(106004, 1, 1117, 0, 0, 0),
(106030, 1, 12298, 0, 0, 0),
(106038, 1, 2711, 0, 10619, 0),
(106040, 1, 5285, 0, 0, 0),
(106044, 1, 5285, 0, 3694, 0),
(106046, 1, 2201, 0, 3698, 0),
(106050, 1, 3364, 0, 12332, 0),
(106051, 1, 12862, 0, 0, 0),
(106056, 1, 2147, 0, 0, 0),
(106075, 1, 1900, 0, 5284, 0),
(106079, 1, 22215, 0, 22215, 0),
(106081, 1, 57195, 0, 57195, 0),
(106084, 1, 12856, 0, 0, 0),
(109609, 1, 80971, 0, 80971, 0),
(113852, 1, 19352, 0, 19351, 0),
(121282, 1, 4994, 0, 0, 0);

DELETE FROM `creature_template_addon` WHERE `entry` IN (92164, 92165, 92166, 94141, 98115, 101490, 101500, 102605, 105904, 105978, 105983, 105985, 106030, 106040, 106075, 108221, 111897, 112229, 112230, 112232, 112233, 112234, 112235, 112236, 112238, 112239, 112240, 112428);
INSERT INTO `creature_template_addon` (`entry`, `StandState`, `AnimTier`, `VisFlags`, `SheathState`, `emote`, `auras`) VALUES
(92164, 0, 0, 0, 1, 0, '98892'),
(92165, 0, 0, 0, 1, 0, '98892'),
(92166, 0, 3, 0, 1, 0, '98892'),
(94141, 0, 0, 0, 1, 0, '10022'),
(98115, 0, 0, 4, 1, 0, '166794'),
(101490, 0, 0, 2, 1, 0, '30831'),
(101500, 0, 0, 0, 1, 0, '90699'),
(102605, 0, 0, 2, 1, 0, '30831'),
(105904, 0, 3, 0, 1, 0, ''),
(105978, 3, 0, 0, 1, 0, ''),
(105983, 8, 0, 0, 1, 0, ''),
(105985, 0, 0, 0, 1, 0, '10022'),
(106030, 0, 0, 0, 1, 0, '189742'),
(106040, 1, 0, 0, 1, 0, ''),
(106075, 0, 0, 0, 1, 0, '174794'),
(108221, 0, 0, 0, 1, 0, '179795'),
(111897, 0, 0, 0, 1, 0, '222857'),
(112229, 0, 3, 0, 1, 0, '223477'),
(112230, 0, 3, 0, 1, 0, '223480'),
(112232, 0, 3, 0, 1, 0, '223483'),
(112233, 0, 3, 0, 1, 0, '223484'),
(112234, 0, 3, 0, 1, 0, '223485'),
(112235, 0, 3, 0, 1, 0, '223486'),
(112236, 0, 3, 0, 1, 0, '223487'),
(112238, 0, 3, 0, 1, 0, '223492'),
(112239, 0, 3, 0, 1, 0, '223495'),
(112240, 0, 3, 0, 1, 0, '223496'),
(112428, 0, 3, 0, 1, 0, '223772');

-- Who is there. The armor sets keep their second model: the first is an editor's stand-in
DELETE FROM `creature` WHERE `guid` BETWEEN 12209001 AND 12209106;
INSERT INTO `creature` (`guid`, `id`, `map`, `zoneId`, `areaId`, `spawnDifficulties`, `PhaseId`, `PhaseGroup`, `modelid`, `equipment_id`, `position_x`, `position_y`, `position_z`, `orientation`, `spawntimesecs`, `wander_distance`, `currentwaypoint`, `MovementType`, `npcflag`, `unit_flags`, `unit_flags2`, `unit_flags3`, `VerifiedBuild`) VALUES
(12209001, 92164, 1220, 0, 0, '0', 0, 0, 0, 0, -861.523, 4598.46, 704.227, 5.8237, 300, 0, 0, 0, NULL, NULL, NULL, NULL, 0), -- Training Dummy
(12209002, 92164, 1220, 0, 0, '0', 0, 0, 0, 0, -849.967, 4606.57, 704.227, 3.41453, 300, 0, 0, 0, NULL, NULL, NULL, NULL, 0), -- Training Dummy
(12209003, 92164, 1220, 0, 0, '0', 0, 0, 0, 0, -849.396, 4604.35, 704.227, 3.41453, 300, 0, 0, 0, NULL, NULL, NULL, NULL, 0), -- Training Dummy
(12209004, 92165, 1220, 0, 0, '0', 0, 0, 0, 0, -851.503, 4596.54, 704.227, 2.92377, 300, 0, 0, 0, NULL, NULL, NULL, NULL, 0), -- Dungeoneer's Training Dummy
(12209005, 92166, 1220, 0, 0, '0', 0, 0, 0, 0, -858.269, 4606.9, 703.424, 5.80767, 300, 0, 0, 0, NULL, NULL, NULL, NULL, 0), -- Raider's Training Dummy
(12209006, 94141, 1220, 0, 0, '0', 0, 0, 0, 1, -950.163, 4545.66, 698.239, 1.27704, 300, 0, 0, 0, NULL, NULL, NULL, NULL, 0), -- Garona Halforcen
(12209007, 94162, 1220, 0, 0, '0', 0, 0, 0, 0, -887.502, 4546.67, 706.135, 4.10914, 300, 0, 0, 0, NULL, NULL, NULL, NULL, 0), -- Wailing Mary Smitts
(12209008, 94328, 1220, 0, 0, '0', 0, 0, 0, 0, -894.111, 4539.23, 706.099, 0.946698, 300, 0, 0, 0, NULL, NULL, NULL, NULL, 0), -- Agent Springslip
(12209009, 94456, 1220, 0, 0, '0', 0, 0, 0, 1, -913.427, 4471.22, 706.618, 5.89979, 300, 0, 0, 0, NULL, NULL, NULL, NULL, 0), -- Bloodsail Corsair
(12209010, 94458, 1220, 0, 0, '0', 0, 0, 0, 1, -914.042, 4469.6, 706.618, 5.95431, 300, 0, 0, 0, NULL, NULL, NULL, NULL, 0), -- Bloodsail Hooch-Hound
(12209011, 98092, 1220, 0, 0, '0', 0, 0, 0, 1, -890.436, 4560.37, 706.177, 5.63576, 300, 0, 0, 0, NULL, NULL, NULL, NULL, 0), -- Nikki the Gossip
(12209012, 98093, 1220, 0, 0, '0', 0, 0, 0, 0, -890.842, 4562.65, 711.206, 5.54824, 300, 0, 0, 0, NULL, NULL, NULL, NULL, 0), -- Scouting Map
(12209013, 98115, 1220, 0, 0, '0', 0, 0, 0, 1, -895.793, 4519.12, 700.831, 1.74653, 300, 0, 0, 0, NULL, NULL, NULL, NULL, 0), -- Unwary Adventurer
(12209014, 99863, 1220, 0, 0, '0', 0, 0, 0, 0, -881.566, 4509.42, 706.812, 2.44728, 300, 0, 0, 0, NULL, NULL, NULL, NULL, 0), -- Jenri
(12209015, 101471, 1220, 0, 0, '0', 0, 0, 0, 1, -913.627, 4564.44, 705.05, 4.03369, 300, 0, 0, 0, NULL, NULL, NULL, NULL, 0), -- Vault Guard
(12209016, 101471, 1220, 0, 0, '0', 0, 0, 0, 1, -909.93, 4557.52, 704.967, 5.58966, 300, 0, 0, 0, NULL, NULL, NULL, NULL, 0), -- Vault Guard
(12209017, 101471, 1220, 0, 0, '0', 0, 0, 0, 1, -902.792, 4546.96, 706.156, 0.82566, 300, 0, 0, 0, NULL, NULL, NULL, NULL, 0), -- Vault Guard
(12209018, 101471, 1220, 0, 0, '0', 0, 0, 0, 1, -898.953, 4551.57, 706.188, 4.03369, 300, 0, 0, 0, NULL, NULL, NULL, NULL, 0), -- Vault Guard
(12209019, 101490, 1220, 0, 0, '0', 0, 0, 0, 1, -885.986, 4499.52, 706.897, 5.21904, 300, 0, 0, 0, NULL, NULL, NULL, NULL, 0), -- Shred
(12209020, 101500, 1220, 0, 0, '0', 0, 0, 0, 0, -965.257, 4553.15, 698.239, 5.75319, 300, 0, 0, 0, NULL, NULL, NULL, NULL, 0), -- Hired Bard
(12209021, 102134, 1220, 0, 0, '0', 0, 0, 0, 1, -902.023, 4528.36, 706.047, 5.62391, 300, 0, 0, 0, NULL, NULL, NULL, NULL, 0), -- Bloodsail Corsair
(12209022, 102145, 1220, 0, 0, '0', 0, 0, 0, 1, -931.852, 4497.41, 700.831, 3.93489, 300, 0, 0, 0, NULL, NULL, NULL, NULL, 0), -- Bloodsail Deckhand
(12209023, 102550, 1220, 0, 0, '0', 0, 0, 0, 1, -886.693, 4562.84, 706.167, 4.94997, 300, 0, 0, 0, NULL, NULL, NULL, NULL, 0), -- Vanessa VanCleef
(12209024, 102594, 1220, 0, 0, '0', 0, 0, 0, 1, -941.505, 4582.08, 706.297, 5.70006, 300, 0, 0, 0, NULL, NULL, NULL, NULL, 0), -- Marin Noggenfogger
(12209025, 102603, 1220, 0, 0, '0', 0, 0, 0, 0, -943.12, 4580.92, 706.287, 6.2646, 300, 0, 0, 0, NULL, NULL, NULL, NULL, 0), -- Sweat Regulator
(12209026, 102604, 1220, 0, 0, '0', 0, 0, 0, 0, -940.66, 4584.1, 706.213, 4.64727, 300, 0, 0, 0, NULL, NULL, NULL, NULL, 0), -- Sweat Regulator
(12209027, 102605, 1220, 0, 0, '0', 0, 0, 0, 1, -894.429, 4494.46, 706.735, 5.4718, 300, 0, 0, 0, NULL, NULL, NULL, NULL, 0), -- Tear
(12209028, 102641, 1220, 0, 0, '0', 0, 0, 0, 0, -940.773, 4559.56, 698.972, 0.790193, 300, 0, 0, 0, NULL, NULL, NULL, NULL, 0), -- Filius Sparkstache
(12209029, 103789, 1220, 0, 0, '0', 0, 0, 0, 1, -893.498, 4547.36, 706.14, 0.839683, 300, 0, 0, 0, NULL, NULL, NULL, NULL, 0), -- Grim Patron
(12209030, 103789, 1220, 0, 0, '0', 0, 0, 0, 1, -891.523, 4549.77, 706.141, 4.03191, 300, 0, 0, 0, NULL, NULL, NULL, NULL, 0), -- Grim Patron
(12209031, 103791, 1220, 0, 0, '0', 0, 0, 0, 0, -892.618, 4498.56, 706.808, 5.34192, 300, 0, 0, 0, NULL, NULL, NULL, NULL, 0), -- Madam Gosu
(12209032, 103792, 1220, 0, 0, '0', 0, 0, 0, 0, -854.474, 4536.24, 706.874, 5.18528, 300, 0, 0, 0, NULL, NULL, NULL, NULL, 0), -- Griftah
(12209033, 103828, 1220, 0, 0, '0', 0, 0, 0, 0, -898.925, 4525.84, 706.1, 2.45332, 300, 0, 0, 0, NULL, NULL, NULL, NULL, 0), -- Forsaken Blightspreader
(12209034, 103829, 1220, 0, 0, '0', 0, 0, 0, 1, -840.104, 4622.32, 705.117, 0.523008, 300, 7, 0, 1, NULL, NULL, NULL, NULL, 0), -- Master Apothecary Faranell
(12209035, 103830, 1220, 0, 0, '0', 0, 0, 0, 1, -929.339, 4495.19, 700.831, 4.00106, 300, 0, 0, 0, NULL, NULL, NULL, NULL, 0), -- Darkspear Throatslicer
(12209036, 103834, 1220, 0, 0, '0', 0, 0, 0, 0, -902.481, 4469.39, 706.536, 2.46083, 300, 1, 0, 1, NULL, NULL, NULL, NULL, 0), -- Lily Locksprocket
(12209037, 103839, 1220, 0, 0, '0', 0, 0, 0, 0, -845.236, 4528.44, 706.534, 2.38446, 300, 0, 0, 0, NULL, NULL, NULL, NULL, 0), -- Tako Whisperpaw
(12209038, 105854, 1220, 0, 0, '0', 0, 0, 0, 1, -866.561, 4574.31, 706.133, 4.0677, 300, 0, 0, 0, NULL, NULL, NULL, NULL, 0), -- Uncrowned Peacekeeper
(12209039, 105855, 1220, 0, 0, '0', 0, 0, 0, 1, -929.804, 4540.7, 699.598, 6.16978, 300, 0, 0, 0, NULL, NULL, NULL, NULL, 0), -- Uncrowned Peacekeeper
(12209040, 105855, 1220, 0, 0, '0', 0, 0, 0, 1, -928.608, 4548.21, 699.598, 5.97885, 300, 0, 0, 0, NULL, NULL, NULL, NULL, 0), -- Uncrowned Peacekeeper
(12209041, 105855, 1220, 0, 0, '0', 0, 0, 0, 1, -900.938, 4518.02, 706.067, 4.5193, 300, 0, 0, 0, NULL, NULL, NULL, NULL, 0), -- Uncrowned Peacekeeper
(12209042, 105855, 1220, 0, 0, '0', 0, 0, 0, 1, -861.16, 4528.12, 706.618, 5.64654, 300, 0, 0, 0, NULL, NULL, NULL, NULL, 0), -- Uncrowned Peacekeeper
(12209043, 105855, 1220, 0, 0, '0', 0, 0, 0, 1, -849.174, 4536.35, 706.103, 1.0148, 300, 0, 0, 0, NULL, NULL, NULL, NULL, 0), -- Uncrowned Peacekeeper
(12209044, 105904, 1220, 0, 0, '0', 0, 0, 0, 0, -915.812, 4464.23, 711.865, 5.80086, 300, 0, 0, 0, NULL, NULL, NULL, NULL, 0), -- Raven
(12209045, 105904, 1220, 0, 0, '0', 0, 0, 0, 0, -904.033, 4511.29, 707.675, 1.7913, 300, 0, 0, 0, NULL, NULL, NULL, NULL, 0), -- Raven
(12209046, 105904, 1220, 0, 0, '0', 0, 0, 0, 0, -893.543, 4531.93, 711.972, 5.53708, 300, 0, 0, 0, NULL, NULL, NULL, NULL, 0), -- Raven
(12209047, 105904, 1220, 0, 0, '0', 0, 0, 0, 0, -878.038, 4559.89, 713.256, 6.19758, 300, 0, 0, 0, NULL, NULL, NULL, NULL, 0), -- Raven
(12209048, 105904, 1220, 0, 0, '0', 0, 0, 0, 0, -849.128, 4529.08, 711.827, 2.44082, 300, 0, 0, 0, NULL, NULL, NULL, NULL, 0), -- Raven
(12209049, 105904, 1220, 0, 0, '0', 0, 0, 0, 0, -847.818, 4602.07, 706.73, 2.85671, 300, 0, 0, 0, NULL, NULL, NULL, NULL, 0), -- Raven
(12209050, 105974, 1220, 0, 0, '0', 0, 0, 0, 0, -899.543, 4523.93, 706.07, 3.94961, 300, 0, 0, 0, NULL, NULL, NULL, NULL, 0), -- Miragohn Mixmaster
(12209051, 105975, 1220, 0, 0, '0', 0, 0, 0, 1, -882.835, 4559.78, 706.045, 0.905022, 300, 0, 0, 0, NULL, NULL, NULL, NULL, 0), -- Sanzi
(12209052, 105976, 1220, 0, 0, '0', 0, 0, 0, 1, -899.721, 4544.75, 706.05, 3.23323, 300, 0, 0, 0, NULL, NULL, NULL, NULL, 0), -- Vinemaster Suntouched
(12209053, 105977, 1220, 0, 0, '0', 0, 0, 0, 1, -906.165, 4531.58, 706.037, 5.43962, 300, 0, 0, 0, NULL, NULL, NULL, NULL, 0), -- Elling Trias
(12209054, 105978, 1220, 0, 0, '0', 0, 0, 0, 0, -966.667, 4546.45, 698.619, 0.818849, 300, 0, 0, 0, NULL, NULL, NULL, NULL, 0), -- Salome
(12209055, 105982, 1220, 0, 0, '0', 0, 0, 0, 1, -888.323, 4477.89, 706.534, 6.11831, 300, 4, 0, 1, NULL, NULL, NULL, NULL, 0), -- Smudge Thunderwood
(12209056, 105983, 1220, 0, 0, '0', 0, 0, 0, 1, -892.377, 4483.41, 706.534, 0.174533, 300, 0, 0, 0, NULL, NULL, NULL, NULL, 0), -- Dirk Thunderwood
(12209057, 105984, 1220, 0, 0, '0', 0, 0, 0, 1, -844.104, 4592.03, 705.2, 2.62739, 300, 0, 0, 0, NULL, NULL, NULL, NULL, 0), -- Erion Shadewhisper
(12209058, 105985, 1220, 0, 0, '0', 0, 0, 0, 1, -856.21, 4599.75, 704.227, 0.431624, 300, 0, 0, 0, NULL, NULL, NULL, NULL, 0), -- Lord Tony Romano
(12209059, 105986, 1220, 0, 0, '0', 0, 0, 0, 1, -873.219, 4592.89, 705.33, 5.83974, 300, 0, 0, 0, NULL, NULL, NULL, NULL, 0), -- Kelsey Steelspark
(12209060, 105987, 1220, 0, 0, '0', 0, 0, 0, 1, -841.479, 4595.6, 705.69, 2.85309, 300, 0, 0, 0, NULL, NULL, NULL, NULL, 0), -- Hulfdan Blackbeard
(12209061, 105988, 1220, 0, 0, '0', 0, 0, 0, 1, -850.54, 4593.22, 706.037, 2.42912, 300, 0, 0, 0, NULL, NULL, NULL, NULL, 0), -- Fenthwick
(12209062, 105989, 1220, 0, 0, '0', 0, 0, 0, 1, -847.451, 4610.05, 705.217, 3.84409, 300, 0, 0, 0, NULL, NULL, NULL, NULL, 0), -- Loren the Fence
(12209063, 105990, 1220, 0, 0, '0', 0, 0, 0, 1, -841.597, 4600.77, 705.2, 2.96276, 300, 0, 0, 0, NULL, NULL, NULL, NULL, 0), -- Gordul
(12209064, 105992, 1220, 0, 0, '0', 0, 0, 0, 0, -840.8, 4592.46, 705.97, 2.77674, 300, 0, 0, 0, NULL, NULL, NULL, NULL, 0), -- Zelanis
(12209065, 105993, 1220, 0, 0, '0', 0, 0, 0, 1, -854.302, 4600.56, 704.227, 3.96556, 300, 0, 0, 0, NULL, NULL, NULL, NULL, 0), -- Gregory Charles
(12209066, 105997, 1220, 0, 0, '0', 0, 0, 0, 1, -951.17, 4562.95, 698.155, 1.29819, 300, 0, 0, 0, NULL, NULL, NULL, NULL, 0), -- Myrokos Silentform
(12209067, 106000, 1220, 0, 0, '0', 0, 0, 0, 1, -887.299, 4489.41, 706.637, 5.39085, 300, 4, 0, 1, NULL, NULL, NULL, NULL, 0), -- Jasper Fel
(12209068, 106002, 1220, 0, 0, '0', 0, 0, 0, 1, -861.835, 4604.76, 705.2, 5.84281, 300, 0, 0, 0, NULL, NULL, NULL, NULL, 0), -- Frahun Shadewhisper
(12209069, 106004, 1220, 0, 0, '0', 0, 0, 0, 1, -925.286, 4494.04, 701.628, 5.64989, 300, 0, 0, 0, NULL, NULL, NULL, NULL, 0), -- Wiley the Black
(12209070, 106023, 1220, 0, 0, '0', 0, 0, 0, 0, -906.477, 4460.33, 706.551, 6.01678, 300, 0, 0, 0, NULL, NULL, NULL, NULL, 0), -- Walter Soref
(12209071, 106030, 1220, 0, 0, '0', 0, 0, 0, 1, -929.122, 4506.73, 700.831, 5.85237, 300, 0, 0, 0, NULL, NULL, NULL, NULL, 0), -- Kaplak
(12209072, 106034, 1220, 0, 0, '0', 0, 0, 0, 0, -860.128, 4513.42, 706.618, 1.32604, 300, 0, 0, 0, NULL, NULL, NULL, NULL, 0), -- Tactical Officer Kilrath
(12209073, 106038, 1220, 0, 0, '0', 0, 0, 0, 1, -859.602, 4515.91, 706.618, 4.53358, 300, 0, 0, 0, NULL, NULL, NULL, NULL, 0), -- Jes'rimon
(12209074, 106040, 1220, 0, 0, '0', 0, 0, 0, 1, -900.903, 4539.89, 706.045, 5.54819, 300, 0, 0, 0, NULL, NULL, NULL, NULL, 0), -- Renzik "The Shiv"
(12209075, 106044, 1220, 0, 0, '0', 0, 0, 0, 1, -839.793, 4619.5, 705.2, 0.501498, 300, 0, 0, 0, NULL, NULL, NULL, NULL, 0), -- Kyrai
(12209076, 106045, 1220, 0, 0, '0', 0, 0, 0, 0, -865.795, 4620.66, 705.117, 2.25148, 300, 0, 0, 0, NULL, NULL, NULL, NULL, 0), -- Apothecary Keever
(12209077, 106046, 1220, 0, 0, '0', 0, 0, 0, 1, -859.097, 4618.55, 705.2, 5.88366, 300, 0, 0, 0, NULL, NULL, NULL, NULL, 0), -- Darlia
(12209078, 106050, 1220, 0, 0, '0', 0, 0, 0, 1, -853.503, 4533.5, 706.103, 1.16239, 300, 0, 0, 0, NULL, NULL, NULL, NULL, 0), -- Boss Mida
(12209079, 106051, 1220, 0, 0, '0', 0, 0, 0, 1, -909.347, 4467.02, 706.237, 1.27474, 300, 0, 0, 0, NULL, NULL, NULL, NULL, 0), -- Kazit
(12209080, 106054, 1220, 0, 0, '0', 0, 0, 0, 2, -908.259, 4447.42, 706.534, 0.067474, 300, 0, 0, 0, NULL, NULL, NULL, NULL, 0), -- Kareth
(12209081, 106056, 1220, 0, 0, '0', 0, 0, 0, 1, -906.203, 4449.78, 706.618, 3.35423, 300, 0, 0, 0, NULL, NULL, NULL, NULL, 0), -- Charles Seaton
(12209082, 106063, 1220, 0, 0, '0', 0, 0, 0, 0, -861.616, 4623.34, 705.237, 2.16983, 300, 0, 0, 0, NULL, NULL, NULL, NULL, 0), -- Elwynn Sheep
(12209083, 106064, 1220, 0, 0, '0', 0, 0, 0, 0, -866.988, 4622.11, 705.2, 5.51272, 300, 0, 0, 0, NULL, NULL, NULL, NULL, 0), -- Seething Leper
(12209084, 106066, 1220, 0, 0, '0', 0, 0, 0, 0, -868.502, 4615.74, 705.2, 0.196795, 300, 0, 0, 0, NULL, NULL, NULL, NULL, 0), -- Stonevault Rockchewer
(12209085, 106075, 1220, 0, 0, '0', 0, 0, 0, 1, -882.571, 4562.49, 706.115, 3.37661, 300, 0, 0, 0, NULL, NULL, NULL, NULL, 0), -- Arthur Huwe
(12209086, 106079, 1220, 0, 0, '0', 0, 0, 0, 1, -861.832, 4589.24, 705.242, 1.00595, 300, 0, 0, 0, NULL, NULL, NULL, NULL, 0), -- Aleric Hawkins
(12209087, 106081, 1220, 0, 0, '0', 0, 0, 0, 1, -889.252, 4544.37, 706.135, 0.940678, 300, 0, 0, 0, NULL, NULL, NULL, NULL, 0), -- Deathstalker Commander Belmont
(12209088, 106084, 1220, 0, 0, '0', 0, 0, 0, 1, -864.413, 4501.08, 706.534, 0.263347, 300, 6, 0, 1, NULL, NULL, NULL, NULL, 0), -- Alessandro Luca
(12209089, 106125, 1220, 0, 0, '0', 0, 0, 0, 0, -853.402, 4621.07, 705.237, 3.37755, 300, 0, 0, 0, NULL, NULL, NULL, NULL, 0), -- Slime
(12209090, 106125, 1220, 0, 0, '0', 0, 0, 0, 0, -849.052, 4620.07, 705.237, 4.73864, 300, 0, 0, 0, NULL, NULL, NULL, NULL, 0), -- Slime
(12209091, 108221, 1220, 0, 0, '0', 0, 0, 0, 0, -838.92, 4598.66, 705.988, 2.9386, 300, 0, 0, 0, NULL, NULL, NULL, NULL, 0), -- Jorrix Powerspark
(12209092, 109609, 1220, 0, 0, '0', 0, 0, 0, 1, -910.856, 4583.22, 705.05, 3.91592, 300, 0, 0, 0, NULL, NULL, NULL, NULL, 0), -- Lorena Belle
(12209093, 111897, 1220, 0, 0, '0', 0, 0, 0, 0, -901.889, 4575.3, 706.551, 2.7303, 300, 0, 0, 0, NULL, NULL, NULL, NULL, 0), -- Dagg
(12209094, 112229, 1220, 0, 0, '0', 0, 0, 21342, 0, -933.7, 4439.5, 706.414, 5.69967, 300, 0, 0, 0, NULL, NULL, NULL, NULL, 0), -- Nightslayer Armor Set
(12209095, 112230, 1220, 0, 0, '0', 0, 0, 21342, 0, -925.804, 4433.11, 706.42, 2.46982, 300, 0, 0, 0, NULL, NULL, NULL, NULL, 0), -- Bloodfang Armor Set
(12209096, 112232, 1220, 0, 0, '0', 0, 0, 21342, 0, -924.191, 4435.08, 706.385, 2.58603, 300, 0, 0, 0, NULL, NULL, NULL, NULL, 0), -- Netherblade Set
(12209097, 112233, 1220, 0, 0, '0', 0, 0, 21342, 0, -930.535, 4443.37, 706.417, 5.63085, 300, 0, 0, 0, NULL, NULL, NULL, NULL, 0), -- Deathmantle Set
(12209098, 112234, 1220, 0, 0, '0', 0, 0, 21342, 0, -922.615, 4436.95, 706.42, 2.69203, 300, 0, 0, 0, NULL, NULL, NULL, NULL, 0), -- Slayer's Armor Set
(12209099, 112235, 1220, 0, 0, '0', 0, 0, 21342, 0, -929.18, 4445.19, 706.378, 5.70875, 300, 0, 0, 0, NULL, NULL, NULL, NULL, 0), -- Heroes' Bonescythe Battlegear Set
(12209100, 112236, 1220, 0, 0, '0', 0, 0, 21342, 0, -920.988, 4438.87, 706.386, 2.48034, 300, 0, 0, 0, NULL, NULL, NULL, NULL, 0), -- Valorous Terrorblade Battlegear Set
(12209101, 112238, 1220, 0, 0, '0', 0, 0, 21342, 0, -927.474, 4447.15, 706.395, 5.69456, 300, 0, 0, 0, NULL, NULL, NULL, NULL, 0), -- VanCleef's Battlegear of Conquest Set
(12209102, 112239, 1220, 0, 0, '0', 0, 0, 21342, 0, -927.502, 4447.16, 706.396, 5.76804, 300, 0, 0, 0, NULL, NULL, NULL, NULL, 0), -- Garona's Battlegear of Conquest Set
(12209103, 112240, 1220, 0, 0, '0', 0, 0, 21342, 0, -919.55, 4440.72, 706.359, 2.43494, 300, 0, 0, 0, NULL, NULL, NULL, NULL, 0), -- Shadowblade's Battlegear Set
(12209104, 112428, 1220, 0, 0, '0', 0, 0, 21342, 0, -932.073, 4441.47, 706.335, 5.73585, 300, 0, 0, 0, NULL, NULL, NULL, NULL, 0), -- Deathdealer's Embrace
(12209105, 113852, 1220, 0, 0, '0', 0, 0, 0, 1, -867.995, 4604.88, 705.2, 2.7883, 300, 0, 0, 0, NULL, NULL, NULL, NULL, 0), -- Tearir
(12209106, 121282, 1220, 0, 0, '0', 0, 0, 0, 1, -965.436, 4545.39, 698.239, 0.179189, 300, 0, 0, 0, NULL, NULL, NULL, NULL, 0); -- Zan Shivsproket

-- Seats and chests TDB lacks
DELETE FROM `gameobject_template` WHERE `entry` IN (246198, 247545, 247546, 247547, 259399, 259405, 259409, 259412, 259413, 259414, 259425, 259428, 259429, 259430, 259432, 259436);
INSERT INTO `gameobject_template` (`entry`, `type`, `displayId`, `name`, `size`, `Data0`, `Data1`, `Data2`, `VerifiedBuild`) VALUES
(246198, 5, 15578, 'Weapons Chest', 1, 0, 0, 0, 0),
(247545, 5, 13635, 'Chest', 0.85, 0, 0, 0, 0),
(247546, 5, 14240, 'Chest', 1, 0, 0, 0, 0),
(247547, 5, 12441, 'Chest', 0.65, 0, 0, 0, 0),
(259399, 7, 32290, 'Chair', 1, 1, 1, 0, 0),
(259405, 7, 32290, 'Chair', 1, 1, 1, 0, 0),
(259409, 7, 38132, 'Bench', 1.12, 1, 2, 0, 0),
(259412, 7, 32290, 'Chair', 1, 1, 1, 0, 0),
(259413, 7, 32290, 'Chair', 1, 1, 1, 0, 0),
(259414, 7, 32290, 'Chair', 1, 1, 1, 0, 0),
(259425, 7, 32290, 'Chair', 1, 1, 1, 0, 0),
(259428, 7, 32290, 'Chair', 1, 1, 1, 0, 0),
(259429, 7, 32290, 'Chair', 1, 1, 1, 0, 0),
(259430, 7, 32290, 'Chair', 1, 1, 1, 0, 0),
(259432, 7, 32290, 'Chair', 1, 1, 1, 0, 0),
(259436, 7, 15617, 'Chair', 1, 1, 1, 0, 0);

DELETE FROM `gameobject` WHERE `guid` BETWEEN 12209001 AND 12209047;
INSERT INTO `gameobject` (`guid`, `id`, `map`, `zoneId`, `areaId`, `spawnDifficulties`, `PhaseId`, `PhaseGroup`, `position_x`, `position_y`, `position_z`, `orientation`, `rotation0`, `rotation1`, `rotation2`, `rotation3`, `spawntimesecs`, `animprogress`, `state`, `VerifiedBuild`) VALUES
(12209001, 244798, 1220, 0, 0, '0', 0, 0, -930.477, 4594.23, 706.096, 4.02299, 0, 0, 0.904454, -0.426571, 300, 255, 1, 0), -- Bloodied Trophy
(12209002, 244798, 1220, 0, 0, '0', 0, 0, -928.703, 4597.3, 706.096, 4.02299, 0, 0, 0.904454, -0.426571, 300, 255, 1, 0), -- Bloodied Trophy
(12209003, 244798, 1220, 0, 0, '0', 0, 0, -924.748, 4598.54, 706.088, 4.02299, 0, 0, 0.904454, -0.426571, 300, 255, 1, 0), -- Bloodied Trophy
(12209004, 244798, 1220, 0, 0, '0', 0, 0, -920.979, 4598.05, 706.096, 4.02299, 0, 0, 0.904454, -0.426571, 300, 255, 1, 0), -- Bloodied Trophy
(12209005, 244798, 1220, 0, 0, '0', 0, 0, -918.691, 4595.79, 706.096, 4.02299, 0, 0, 0.904454, -0.426571, 300, 255, 1, 0), -- Bloodied Trophy
(12209006, 246198, 1220, 0, 0, '0', 0, 0, -887.745, 4500.06, 706.67, 4.97098, 0, 0, 0.610033, -0.792376, 300, 255, 1, 0), -- Weapons Chest
(12209007, 247320, 1220, 0, 0, '0', 0, 0, -924.295, 4592.42, 706.362, 4.83118, 0, 0, 0.663886, -0.747834, 300, 255, 1, 0), -- Forge of Power
(12209008, 247545, 1220, 0, 0, '0', 0, 0, -894.667, 4498.48, 706.654, 5.40094, 0, 0, 0.426955, -0.904273, 300, 255, 1, 0), -- Chest
(12209009, 247546, 1220, 0, 0, '0', 0, 0, -891.467, 4500.21, 706.698, 5.23346, 0, 0, 0.501094, -0.865393, 300, 255, 1, 0), -- Chest
(12209010, 247547, 1220, 0, 0, '0', 0, 0, -896.009, 4495.04, 707.679, 0.115029, 0, 0, 0.057483, 0.998346, 300, 255, 1, 0), -- Chest
(12209011, 249516, 1220, 0, 0, '0', 0, 0, -924.162, 4591.89, 706.466, 4.81711, 0, 0, 0.669130, -0.743145, 300, 255, 1, 0), -- Crucible of the Uncrowned
(12209012, 253044, 1220, 0, 0, '0', 0, 0, -941.934, 4582.37, 706.422, 5.64358, 0, 0, 0.314379, -0.949297, 300, 255, 1, 0), -- Pillow
(12209013, 259095, 1220, 0, 0, '0', 0, 0, -891.856, 4563.48, 706.112, 0, 0, 0, 0.000000, 1.000000, 300, 255, 1, 0), -- [DNT] Command Table Collision Cylinder
(12209014, 259269, 1220, 0, 0, '0', 0, 0, -901.632, 4427.53, 702.081, 2.46091, 0, 0, 0.942641, 0.333809, 300, 255, 1, 0), -- Stool
(12209015, 259270, 1220, 0, 0, '0', 0, 0, -902.455, 4426.48, 702.081, 3.03684, 0, 0, 0.998629, 0.052352, 300, 255, 1, 0), -- Stool
(12209016, 259271, 1220, 0, 0, '0', 0, 0, -903.346, 4425.37, 702.081, 2.04203, 0, 0, 0.852639, 0.522501, 300, 255, 1, 0), -- Stool
(12209017, 259272, 1220, 0, 0, '0', 0, 0, -891.047, 4418.79, 702.078, 3.54302, 0, 0, 0.979925, -0.199369, 300, 255, 1, 0), -- Chair
(12209018, 259273, 1220, 0, 0, '0', 0, 0, -893.583, 4418.4, 702.078, 6.26573, 0, 0, 0.008728, -0.999962, 300, 255, 1, 0), -- Chair
(12209019, 259274, 1220, 0, 0, '0', 0, 0, -883.659, 4409.95, 702.102, 2.68781, 0, 0, 0.974370, 0.224950, 300, 255, 1, 0), -- Chair
(12209020, 259275, 1220, 0, 0, '0', 0, 0, -885.057, 4410.77, 702.102, 0.925024, 0, 0, 0.446198, 0.894934, 300, 255, 1, 0), -- Chair
(12209021, 259276, 1220, 0, 0, '0', 0, 0, -885.348, 4419.54, 708.275, 0.209439, 0, 0, 0.104528, 0.994522, 300, 255, 1, 0), -- Chair
(12209022, 259277, 1220, 0, 0, '0', 0, 0, -889.632, 4412.2, 708.253, 0.890117, 0, 0, 0.430511, 0.902585, 300, 255, 1, 0), -- Bench
(12209023, 259278, 1220, 0, 0, '0', 0, 0, -892.455, 4408.71, 708.253, 0.890117, 0, 0, 0.430511, 0.902585, 300, 255, 1, 0), -- Bench
(12209024, 259279, 1220, 0, 0, '0', 0, 0, -892.39, 4401.61, 702.078, 6.26573, 0, 0, 0.008728, -0.999962, 300, 255, 1, 0), -- Chair
(12209025, 259280, 1220, 0, 0, '0', 0, 0, -889.854, 4402.01, 702.078, 3.54302, 0, 0, 0.979925, -0.199369, 300, 255, 1, 0), -- Chair
(12209026, 259399, 1220, 0, 0, '0', 0, 0, -864.493, 4578.35, 705.116, 1.04719, 0, 0, 0.499997, 0.866027, 300, 255, 1, 0), -- Chair
(12209027, 259400, 1220, 0, 0, '0', 0, 0, -844.942, 4590.21, 705.116, 2.46091, 0, 0, 0.942641, 0.333809, 300, 255, 1, 0), -- Chair
(12209028, 259404, 1220, 0, 0, '0', 0, 0, -843.308, 4589.03, 705.97, 2.66163, 0, 0, 0.971342, 0.237684, 300, 255, 1, 0), -- Chair
(12209029, 259405, 1220, 0, 0, '0', 0, 0, -842.166, 4602.68, 705.116, 3.05433, 0, 0, 0.999048, 0.043617, 300, 255, 1, 0), -- Chair
(12209030, 259409, 1220, 0, 0, '0', 0, 0, -842.592, 4596.29, 705.116, 2.83616, 0, 0, 0.988362, 0.152123, 300, 255, 1, 0), -- Bench
(12209031, 259412, 1220, 0, 0, '0', 0, 0, -838.739, 4616.25, 705.116, 3.17653, 0, 0, 0.999847, -0.017468, 300, 255, 1, 0), -- Chair
(12209032, 259413, 1220, 0, 0, '0', 0, 0, -849.873, 4618.77, 705.116, 5.3058, 0, 0, 0.469472, -0.882947, 300, 255, 1, 0), -- Chair
(12209033, 259414, 1220, 0, 0, '0', 0, 0, -870.439, 4595.4, 705.116, 5.27962, 0, 0, 0.480989, -0.876727, 300, 255, 1, 0), -- Chair
(12209034, 259425, 1220, 0, 0, '0', 0, 0, -927.624, 4423.63, 706.339, 2.80125, 0, 0, 0.985556, 0.169351, 300, 255, 1, 0), -- Chair
(12209035, 259426, 1220, 0, 0, '0', 0, 0, -884.945, 4403.48, 696.553, 1.26536, 0, 0, 0.591308, 0.806446, 300, 255, 1, 0), -- Chair
(12209036, 259427, 1220, 0, 0, '0', 0, 0, -905.923, 4449.83, 706.534, 3.25506, 0, 0, 0.998391, -0.056703, 300, 255, 1, 0), -- Chair
(12209037, 259428, 1220, 0, 0, '0', 0, 0, -893.344, 4474.94, 706.534, 1.85005, 0, 0, 0.798636, 0.601815, 300, 255, 1, 0), -- Chair
(12209038, 259429, 1220, 0, 0, '0', 0, 0, -886.212, 4500.69, 706.67, 4.69494, 0, 0, 0.713249, -0.700911, 300, 255, 1, 0), -- Chair
(12209039, 259430, 1220, 0, 0, '0', 0, 0, -864.76, 4499.3, 706.674, 2.45218, 0, 0, 0.941175, 0.337920, 300, 255, 1, 0), -- Chair
(12209040, 259431, 1220, 0, 0, '0', 0, 0, -882.194, 4562.15, 706.053, 4.25861, 0, 0, 0.848046, -0.529922, 300, 255, 1, 0), -- Chair
(12209041, 259432, 1220, 0, 0, '0', 0, 0, -852.021, 4525.15, 706.534, 3.06302, 0, 0, 0.999228, 0.039276, 300, 255, 1, 0), -- Chair
(12209042, 259433, 1220, 0, 0, '0', 0, 0, -887.474, 4546.71, 706.019, 4.04044, 0, 0, 0.900698, -0.434447, 300, 255, 1, 0), -- Chair
(12209043, 259434, 1220, 0, 0, '0', 0, 0, -889.316, 4544.44, 706.016, 0.890114, 0, 0, 0.430509, 0.902586, 300, 255, 1, 0), -- Chair
(12209044, 259435, 1220, 0, 0, '0', 0, 0, -894.022, 4539.22, 706.014, 0.890114, 0, 0, 0.430509, 0.902586, 300, 255, 1, 0), -- Chair
(12209045, 259436, 1220, 0, 0, '0', 0, 0, -892.181, 4541.49, 706.016, 4.04044, 0, 0, 0.900698, -0.434447, 300, 255, 1, 0), -- Chair
(12209046, 259437, 1220, 0, 0, '0', 0, 0, -893.391, 4547.4, 706.019, 0.890114, 0, 0, 0.430509, 0.902586, 300, 255, 1, 0), -- Chair
(12209047, 259438, 1220, 0, 0, '0', 0, 0, -891.502, 4549.67, 706.01, 4.04044, 0, 0, 0.900698, -0.434447, 300, 255, 1, 0); -- Chair
