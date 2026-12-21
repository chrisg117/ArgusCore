-- Trueshot Lodge (area 7877), the hunter's class hall: On Eagle's Wings (40953), The Unseen Path (40954), Oath of Service (40955),
-- A Strong Right Hand (40957), Altar of the Eternal Hunt (41053), Infused with Power (41047), Tactical Matters (40958) and
-- The Campaign Begins (40959), with the people of the lodge.
--
-- Sources: the client's DB2 data (quests, spells, the flight path, broadcast texts, models); LegionCore 7.3.5's world database of
-- 2020-04-25 (github.com/dufernst/LegionCore-7.3.5, GPL 2.0): the spawns, weapons, poses, auras, three gameobject kinds' data, who
-- gives each quest and when its giver is there, and the turn-in texts of 40953, 40954, 40958, 41047 and 41053; Wowhead's recording
-- of the artifact's quests (youtube 7zRh7JGlwag, 34:45-41:11): the turn-in texts of 40955, 40957 and 40959, who speaks by the fire.
--
-- Our own: Vereesa and Halduron are there from the start, as in the recording (LegionCore has them in a later campaign phase);
-- "The Unseen Path is reborn!" closes Emmarel's tale, where the recording has a line the 7.3.5 client lacks; Aludane's second
-- line, for the flights after the first one. The givers show by their quests (LegionCore's phases 5933, 5934, 5936 and 5937, which
-- are cosmetic here and would hide nobody).

-- The quests, in order, for hunters; A Strong Right Hand asks for level 101, so it holds up nothing
INSERT INTO `quest_template_addon` (`ID`, `AllowableClasses`, `PrevQuestID`) VALUES
(40953, 4, 42185),
(40954, 4, 40953),
(40955, 4, 40954),
(40957, 4, 40955),
(41053, 4, 40955),
(41047, 4, 41053),
(40958, 4, 41047),
(40959, 4, 40958)
ON DUPLICATE KEY UPDATE `AllowableClasses`=VALUES(`AllowableClasses`), `PrevQuestID`=VALUES(`PrevQuestID`);

DELETE FROM `creature_queststarter` WHERE `quest` IN (40953, 40954, 40955, 40957, 41053, 41047, 40958, 40959);
INSERT INTO `creature_queststarter` (`id`, `quest`, `VerifiedBuild`) VALUES
(102478, 40953, 0),
(102578, 40954, 0),
(102574, 40955, 0),
(102574, 40957, 0),
(102574, 41053, 0),
(102940, 41047, 0),
(102940, 40958, 0),
(103023, 40959, 0);

DELETE FROM `quest_offer_reward` WHERE `ID` IN (40953, 40954, 40955, 40957, 40958, 40959, 41047, 41053);
INSERT INTO `quest_offer_reward` (`ID`, `Emote1`, `Emote2`, `RewardText`, `VerifiedBuild`) VALUES
(40953, 1, 1, 'I''ve observed your skills for some time, $n. Watched you from a distance.$B$BWait, that sounds a little creepy. Sorry, my social skills are a tad rusty. Let me start again.$B$BOur order has been on the lookout for hunters who could lead the Unseen Path into a new era. No one is more qualified for that role than you.', 0),
(40954, 1, 6, 'The Legion has returned, and the Unseen Path needs new blood... new leadership.$B$BThe weapon you hold is proof there is no one better suited to this task.$B$BWill you take up the mantle? Will you fulfill the oath my order took so long ago?', 0),
(40955, 603, 1, 'Ohn''ahra has not appeared to us since the order''s founding!$B$BThis is surely a sign that with you guiding us, the Unseen Path will triumph over the Legion!', 0),
(40957, 1, 1, 'Even with the support of your fellow hunters, the crusade against the Legion will consume much of your time and attention. It is a war you cannot fight alone.$B$BI first served our order''s founder, Namuria Gladesong, acting as her eyes and ears when she was needed elsewhere. It would be my honor to do the same for you, $n.$B$BI pledge my loyalty to you, and to the Unseen Path, for all my days.', 0),
(40958, 1, 1, 'Hail, Pathfinder! It will be my honor to aid you in the fight against the Legion.', 0),
(40959, 1, 1, 'Excellent choice. The campaign against the Legion has begun!$B$BThe wings of the eagle spirit can carry you back to the Trueshot Lodge at your command. I will teach you how to call upon it.', 0),
(41047, 1, 1, 'Wondrous! The growing power of your artifact will strike fear into the hearts of the demon army!', 0),
(41053, 1, 1, 'Greetings, $n. It will be my honor to assist you with your artifact.', 0);

-- What is said
DELETE FROM `creature_text` WHERE `CreatureID` IN (96813, 98739, 98740, 100452, 102574, 102578, 103023);
INSERT INTO `creature_text` (`CreatureID`, `GroupID`, `ID`, `Text`, `Type`, `Language`, `Probability`, `Emote`, `Duration`, `Sound`, `SoundPlayType`, `BroadcastTextId`, `TextRange`, `comment`) VALUES
(102578, 0, 0, 'Please walk with me, $n.', 12, 0, 100, 0, 0, 61856, 0, 105041, 0, 'Emmarel Shadewarden to Player'),
(102578, 1, 0, 'The Unseen Path was founded after the War of the Ancients to safeguard the people of Azeroth. From these Broken Isles, we watched for the Legion''s return.', 12, 0, 100, 0, 0, 61857, 0, 105028, 0, 'Emmarel Shadewarden to Player'),
(102578, 2, 0, 'As we arrived here to build the Trueshot Lodge, the eagle spirit, Ohn''ahra, appeared and gave her blessing. From that day forth, we called this mountain Talon Peak.', 12, 0, 100, 0, 0, 61858, 0, 105029, 0, 'Emmarel Shadewarden to Player'),
(102578, 3, 0, 'Over the centuries, most of my fellow watchers have been lost. The few of us remaining sought out heroes worthy to heed the call when the Unseen Path was needed once again.', 12, 0, 100, 0, 0, 61859, 0, 105032, 0, 'Emmarel Shadewarden to Player'),
(102578, 4, 0, 'The Unseen Path is reborn!', 12, 0, 100, 0, 0, 61855, 0, 106381, 0, 'Emmarel Shadewarden to Player'),
(102574, 0, 0, 'We are the watchers in the wild.', 12, 0, 100, 1, 0, 61850, 0, 105146, 0, 'Emmarel Shadewarden to Player'),
(102574, 1, 0, 'We are the eagle on the wind.', 12, 0, 100, 1, 0, 61851, 0, 105147, 0, 'Emmarel Shadewarden to Player'),
(102574, 2, 0, 'We walk the lonely road...', 12, 0, 100, 1, 0, 61852, 0, 105148, 0, 'Emmarel Shadewarden to Player'),
(102574, 3, 0, 'For ours is the Unseen Path.', 12, 0, 100, 1, 0, 61853, 0, 105149, 0, 'Emmarel Shadewarden to Player'),
(102574, 4, 0, 'Up in the sky! Behold Ohn''ahra! The spirit of the eagle has returned!', 12, 0, 100, 5, 0, 61854, 0, 105184, 0, 'Emmarel Shadewarden to Player'),
(98740, 0, 0, 'The Silver Covenant stands with you!', 12, 0, 100, 0, 0, 61860, 0, 105216, 0, 'Vereesa Windrunner to Player'),
(98740, 1, 0, 'It''s so... beautiful!', 12, 0, 100, 0, 0, 61862, 0, 106256, 0, 'Vereesa Windrunner to Player'),
(98739, 0, 0, 'The Farstriders vow to fight at your side!', 12, 0, 100, 0, 0, 61861, 0, 105217, 0, 'Halduron Brightwing to Player'),
(103023, 0, 0, 'The portal to Dalaran is above the hall entrance. Take the ramp up.', 12, 0, 100, 0, 0, 0, 0, 106341, 0, 'Tactician Tinderfell to Player'),
(100452, 0, 0, 'The Dark Lady has lent her rangers to your cause, $ct.', 12, 0, 100, 0, 0, 0, 0, 105670, 0, 'Dark Ranger Velonara to Player'),
(96813, 0, 0, 'I have just the beast for this special task.', 12, 0, 100, 0, 0, 0, 0, 102319, 0, 'Aludane Whitecloud to Player');

-- Aludane Whitecloud's eagle to the lodge: Teach Taxi Path to Hunter Lodge (202752) teaches it, credits the flight master and flies
DELETE FROM `gossip_menu_option` WHERE `MenuID`=18723 AND `OptionID` IN (2, 6);
INSERT INTO `gossip_menu_option` (`MenuID`, `OptionID`, `OptionNpc`, `OptionText`, `OptionBroadcastTextID`, `VerifiedBuild`) VALUES
(18723, 2, 0, 'I need to fly to the Trueshot Lodge.', 104935, 0),
(18723, 6, 0, 'I''d like an eagle to Trueshot Lodge.', 114538, 0);
DELETE FROM `conditions` WHERE `SourceTypeOrReferenceId`=15 AND `SourceGroup`=18723 AND `SourceEntry` IN (2, 6);
INSERT INTO `conditions` (`SourceTypeOrReferenceId`, `SourceGroup`, `SourceEntry`, `SourceId`, `ElseGroup`, `ConditionTypeOrReference`, `ConditionTarget`, `ConditionValue1`, `ConditionValue2`, `ConditionValue3`, `NegativeCondition`, `Comment`) VALUES
(15, 18723, 2, 0, 0, 47, 0, 40953, 10, 0, 0, 'Aludane Whitecloud - first eagle to the Trueshot Lodge: On Eagle''s Wings taken'),
(15, 18723, 6, 0, 0, 47, 0, 40953, 64, 0, 0, 'Aludane Whitecloud - eagle to the Trueshot Lodge: On Eagle''s Wings rewarded');
UPDATE `creature_template` SET `AIName`='SmartAI' WHERE `entry`=96813;
DELETE FROM `smart_scripts` WHERE `entryorguid`=96813 AND `source_type`=0;
INSERT INTO `smart_scripts` (`entryorguid`, `source_type`, `id`, `link`, `event_type`, `event_chance`, `event_param1`, `event_param2`, `action_type`, `action_param1`, `action_param2`, `target_type`, `comment`) VALUES
(96813, 0, 0, 2, 62, 100, 18723, 2, 72, 0, 0, 7, 'Aludane Whitecloud - On Gossip Option 2 Selected - Close Gossip'),
(96813, 0, 1, 2, 62, 100, 18723, 6, 72, 0, 0, 7, 'Aludane Whitecloud - On Gossip Option 6 Selected - Close Gossip'),
(96813, 0, 2, 3, 61, 100, 0, 0, 1, 0, 0, 7, 'Aludane Whitecloud - Linked - Say Line 0'),
(96813, 0, 3, 0, 61, 100, 0, 0, 134, 202752, 2, 7, 'Aludane Whitecloud - Linked - Invoker casts Teach Taxi Path to Hunter Lodge');

-- The statue of Ohn'ahra: kneeling before it is the oath; the eagle spirit appears at it
DELETE FROM `npc_spellclick_spells` WHERE `npc_entry`=102694;
INSERT INTO `npc_spellclick_spells` (`npc_entry`, `spell_id`, `cast_flags`, `user_type`) VALUES (102694, 203240, 1, 0);
DELETE FROM `conditions` WHERE (`SourceTypeOrReferenceId`=18 AND `SourceGroup`=102694) OR (`SourceTypeOrReferenceId`=13 AND `SourceEntry`=202640);
INSERT INTO `conditions` (`SourceTypeOrReferenceId`, `SourceGroup`, `SourceEntry`, `SourceId`, `ElseGroup`, `ConditionTypeOrReference`, `ConditionTarget`, `ConditionValue1`, `ConditionValue2`, `ConditionValue3`, `NegativeCondition`, `Comment`) VALUES
(18, 102694, 203240, 0, 0, 47, 0, 40955, 8, 0, 0, 'Visage of Ohn''ahra - Take Oath of Service: Oath of Service in progress'),
(13, 1, 202640, 0, 0, 31, 0, 3, 102694, 0, 0, 'Summon Ohn''ahra - at the Visage of Ohn''ahra');

-- Who is there when
DELETE FROM `conditions` WHERE `SourceTypeOrReferenceId`=32 AND `SourceGroup`=3 AND `SourceEntry` IN (102578, 102574, 102940, 103023, 102669);
INSERT INTO `conditions` (`SourceTypeOrReferenceId`, `SourceGroup`, `SourceEntry`, `SourceId`, `ElseGroup`, `ConditionTypeOrReference`, `ConditionTarget`, `ConditionValue1`, `ConditionValue2`, `ConditionValue3`, `NegativeCondition`, `Comment`) VALUES
(32, 3, 102578, 0, 0, 47, 0, 40953, 74, 0, 0, 'Emmarel Shadewarden at the landing: On Eagle''s Wings taken'),
(32, 3, 102578, 0, 0, 47, 0, 40954, 66, 0, 1, 'Emmarel Shadewarden at the landing: until The Unseen Path is complete'),
(32, 3, 102574, 0, 0, 47, 0, 40954, 66, 0, 0, 'Emmarel Shadewarden by the bonfire: The Unseen Path complete'),
(32, 3, 102940, 0, 0, 47, 0, 41053, 74, 0, 0, 'Altar Keeper Biehn: Altar of the Eternal Hunt taken'),
(32, 3, 103023, 0, 0, 47, 0, 40958, 74, 0, 0, 'Tactician Tinderfell: Tactical Matters taken'),
(32, 3, 102669, 0, 0, 47, 0, 40958, 74, 0, 0, 'Scouting Map in the Trueshot Lodge: Tactical Matters taken');

UPDATE `creature_template` SET `npcflag`=`npcflag`|16777216, `ScriptName`='npc_visage_of_ohnahra' WHERE `entry`=102694;
UPDATE `creature_template` SET `npcflag`=137438953472 WHERE `entry`=102669; -- the map opens missions and the zone choice, as Command Map 102589 does
UPDATE `creature_template` SET `npcflag`=8192 WHERE `entry`=98968; -- Odan Battlebow, the lodge's flight master
UPDATE `creature_template` SET `ScriptName`='npc_emmarel_shadewarden_landing' WHERE `entry`=102578;
UPDATE `creature_template` SET `ScriptName`='npc_ohnahra_oath_of_service' WHERE `entry`=102772;
UPDATE `creature_template` SET `ScriptName`='npc_dark_ranger_velonara_lodge' WHERE `entry`=100452;
UPDATE `creature_template` SET `ScriptName`='npc_tactician_tinderfell' WHERE `entry`=103023;
UPDATE `gameobject_template` SET `ScriptName`='go_altar_of_the_eternal_hunt' WHERE `entry`=245037;

-- The trophies on the walls cannot be selected or fought
UPDATE `creature_template` SET `unit_flags`=33555200, `unit_flags2`=67110912 WHERE `entry` IN (103272, 103278, 103279, 103280, 103287, 103292, 103298, 103303, 103304, 103306, 103308, 103310, 103642, 105828, 105830, 105834);

-- Most of them are level 1 in TDB
UPDATE `creature_template_difficulty` SET `MinLevel`=110, `MaxLevel`=110, `LevelScalingMin`=98, `LevelScalingMax`=110 WHERE `DifficultyID`=0 AND `Entry` IN (102772, 98731, 98737, 98739, 98740, 98968, 100447, 100452, 100491, 100493, 100494, 100530, 100534, 100633, 100661, 100672, 100673, 100677, 100678, 100685, 100686, 100687, 100689, 100690, 100691, 100692, 100693, 100694, 100695, 100697, 100698, 100699, 100702, 100709, 102574, 102578, 102669, 102694, 102940, 103023, 103048, 103121, 103272, 103278, 103279, 103280, 103287, 103292, 103298, 103303, 103304, 103306, 103308, 103310, 103322, 103325, 103334, 103371, 103403, 103427, 103438, 103439, 103444, 103642, 103654, 103657, 103659, 103693, 103698, 103699, 103700, 103702, 103706, 103707, 103708, 103710, 103716, 103718, 103719, 103721, 103776, 105828, 105830, 105834, 109572, 110789, 110799, 111959, 111963, 111964, 111966, 111967, 111968, 111969, 111970, 111971, 111972, 111973);

DELETE FROM `creature_equip_template` WHERE `CreatureID` IN (98737, 100452, 100491, 100493, 100494, 100530, 100534, 100633, 100672, 100673, 100677, 100678, 100685, 100687, 100689, 100690, 100693, 100694, 100695, 100697, 100702, 100709, 102574, 102578, 103023, 103048, 103121, 103322, 103325, 103334, 103427, 103438, 103439, 103444, 103654, 103657, 103659, 103693, 103698, 103699, 103700, 103702, 103706, 103707, 103708, 103716, 103719, 103721, 103776, 110789, 110799);
INSERT INTO `creature_equip_template` (`CreatureID`, `ID`, `ItemID1`, `ItemID2`, `ItemID3`, `VerifiedBuild`) VALUES
(98737, 1, 3433, 0, 0, 0),
(100452, 1, 45085, 0, 34269, 0),
(100491, 1, 0, 0, 65972, 0),
(100493, 1, 0, 0, 112578, 0),
(100494, 1, 0, 0, 65972, 0),
(100530, 1, 0, 0, 65972, 0),
(100534, 1, 3433, 0, 0, 0),
(100633, 1, 0, 0, 28581, 0),
(100672, 1, 110164, 0, 0, 0),
(100673, 1, 0, 0, 40759, 0),
(100677, 1, 0, 0, 56567, 0),
(100678, 1, 0, 0, 18680, 0),
(100685, 1, 0, 0, 32876, 0),
(100687, 1, 127685, 0, 0, 0),
(100689, 1, 0, 0, 25270, 0),
(100690, 1, 3432, 0, 13147, 0),
(100693, 1, 50145, 0, 50150, 0),
(100694, 1, 3433, 0, 0, 0),
(100695, 1, 3433, 0, 19993, 0),
(100697, 1, 0, 0, 34196, 0),
(100702, 1, 127685, 0, 0, 0),
(100709, 1, 0, 0, 65972, 0),
(102574, 1, 0, 0, 65972, 0),
(102578, 1, 0, 0, 65972, 0),
(103023, 1, 0, 0, 65972, 0),
(103048, 1, 2023, 0, 5870, 0),
(103121, 1, 0, 0, 52692, 0),
(103322, 1, 45123, 0, 89315, 0),
(103325, 1, 0, 0, 5262, 0),
(103334, 1, 128092, 0, 0, 0),
(103427, 1, 2715, 0, 0, 0),
(103438, 1, 0, 0, 65972, 0),
(103439, 1, 0, 0, 65972, 0),
(103444, 1, 0, 0, 112578, 0),
(103654, 1, 0, 0, 112578, 0),
(103657, 1, 0, 0, 45870, 0),
(103659, 1, 0, 0, 118237, 0),
(103693, 1, 0, 0, 28581, 0),
(103698, 1, 71361, 0, 0, 0),
(103699, 1, 118409, 0, 0, 0),
(103700, 1, 71361, 0, 0, 0),
(103702, 1, 0, 0, 91554, 0),
(103706, 1, 0, 0, 39119, 0),
(103707, 1, 0, 0, 21616, 0),
(103708, 1, 0, 0, 59367, 0),
(103716, 1, 0, 0, 42495, 0),
(103719, 1, 0, 0, 112578, 0),
(103721, 1, 0, 0, 112578, 0),
(103776, 1, 0, 0, 65972, 0),
(110789, 1, 0, 0, 40385, 0),
(110799, 1, 0, 0, 30456, 0);

DELETE FROM `creature_template_addon` WHERE `entry` IN (98731, 100452, 100534, 100698, 100699, 100709, 103048, 103278, 103292, 103298, 103303, 103304, 103306, 103308, 103310, 103642, 103700, 103706, 103718, 105828, 105834, 110789, 111959, 111963, 111964, 111966, 111967, 111968, 111969, 111970, 111971, 111972, 111973, 113391, 113858, 113859, 113860, 113862, 113863, 113864, 113871);
INSERT INTO `creature_template_addon` (`entry`, `StandState`, `AnimTier`, `VisFlags`, `SheathState`, `emote`, `auras`) VALUES
(98731, 0, 3, 0, 1, 0, ''),
(100452, 0, 0, 0, 1, 0, '197825'),
(100534, 0, 0, 0, 1, 0, '225836'),
(100698, 1, 0, 0, 1, 0, ''),
(100699, 3, 0, 0, 1, 0, ''),
(100709, 0, 0, 0, 1, 0, '198212'),
(103048, 0, 0, 0, 1, 0, '225836'),
(103278, 0, 0, 0, 1, 0, '110674'),
(103292, 0, 0, 0, 1, 0, '110674'),
(103298, 0, 0, 0, 1, 0, '110674'),
(103303, 0, 0, 0, 1, 0, '110674'),
(103304, 0, 0, 0, 1, 0, '110674'),
(103306, 0, 0, 0, 1, 0, '110674'),
(103308, 0, 0, 0, 1, 0, '110674'),
(103310, 0, 0, 0, 1, 0, '110674'),
(103642, 0, 0, 0, 1, 0, '110674'),
(103700, 0, 0, 0, 1, 0, '225836'),
(103706, 0, 0, 0, 1, 0, '225836'),
(103718, 8, 0, 0, 1, 0, ''),
(105828, 0, 0, 0, 1, 0, '110674'),
(105834, 0, 0, 0, 1, 0, '110674'),
(110789, 8, 0, 0, 1, 0, '225836'),
(111959, 0, 3, 0, 1, 0, '222960'),
(111963, 0, 3, 0, 1, 0, '222969'),
(111964, 0, 3, 0, 1, 0, '222970'),
(111966, 0, 3, 0, 1, 0, '222974'),
(111967, 0, 3, 0, 1, 0, '222976'),
(111968, 0, 3, 0, 1, 0, '222979'),
(111969, 0, 3, 0, 1, 0, '222980'),
(111970, 0, 3, 0, 1, 0, '222989'),
(111971, 0, 3, 0, 1, 0, '222990'),
(111972, 0, 3, 0, 1, 0, '222991'),
(111973, 0, 3, 0, 1, 0, '222993'),
(113391, 0, 3, 0, 1, 0, ''),
(113858, 0, 0, 0, 1, 0, '98892'),
(113859, 0, 0, 0, 1, 0, '98892'),
(113860, 0, 0, 0, 1, 0, '98892'),
(113862, 0, 0, 0, 1, 0, '98892'),
(113863, 0, 0, 0, 1, 0, '98892'),
(113864, 0, 0, 0, 1, 0, '98892'),
(113871, 0, 0, 0, 1, 0, '98892');

-- The trophies and the armor sets keep their second model: the first is an editor's stand-in (an infernal, a human)
DELETE FROM `creature` WHERE `guid` BETWEEN 12208010 AND 12208178;
INSERT INTO `creature` (`guid`, `id`, `map`, `zoneId`, `areaId`, `spawnDifficulties`, `PhaseId`, `PhaseGroup`, `modelid`, `equipment_id`, `position_x`, `position_y`, `position_z`, `orientation`, `spawntimesecs`, `wander_distance`, `currentwaypoint`, `MovementType`, `npcflag`, `unit_flags`, `unit_flags2`, `unit_flags3`, `VerifiedBuild`) VALUES
(12208010, 98731, 1220, 0, 0, '0', 0, 0, 0, 0, 4686.61, 5281.6, 905.826, 3.54509, 300, 0, 0, 0, NULL, NULL, NULL, NULL, 0), -- Leokk
(12208011, 98737, 1220, 0, 0, '0', 0, 0, 0, 1, 4495.99, 5213.41, 862.393, 3.36054, 300, 0, 0, 0, NULL, NULL, NULL, NULL, 0), -- Holt Thunderhorn
(12208012, 98739, 1220, 0, 0, '0', 0, 0, 0, 0, 4651.55, 5276.47, 840.723, 1.83952, 300, 0, 0, 0, NULL, NULL, NULL, NULL, 0), -- Halduron Brightwing
(12208013, 98740, 1220, 0, 0, '0', 0, 0, 0, 0, 4653.69, 5277.06, 840.743, 1.72194, 300, 0, 0, 0, NULL, NULL, NULL, NULL, 0), -- Vereesa Windrunner
(12208014, 98968, 1220, 0, 0, '0', 0, 0, 0, 0, 4635.4, 5344.44, 849.14, 4.91518, 300, 0, 0, 0, NULL, NULL, NULL, NULL, 0), -- Odan Battlebow
(12208015, 100447, 1220, 0, 0, '0', 0, 0, 0, 0, 4614.89, 5184.65, 854.387, 5.91443, 300, 3, 0, 1, NULL, NULL, NULL, NULL, 0), -- Tamed Black Bear
(12208016, 100447, 1220, 0, 0, '0', 0, 0, 0, 0, 4623.02, 5172.64, 854.387, 4.16294, 300, 2, 0, 1, NULL, NULL, NULL, NULL, 0), -- Tamed Black Bear
(12208017, 100452, 1220, 0, 0, '0', 0, 0, 0, 1, 4575.96, 5247.62, 860.14, 5.30834, 300, 0, 0, 0, NULL, NULL, NULL, NULL, 0), -- Dark Ranger Velonara
(12208018, 100491, 1220, 0, 0, '0', 0, 0, 0, 1, 4628.31, 5105.41, 876.553, 5.21909, 300, 0, 0, 0, NULL, NULL, NULL, NULL, 0), -- Sentry Sprydash
(12208019, 100493, 1220, 0, 0, '0', 0, 0, 0, 1, 4520.14, 5209.65, 862.768, 3.92054, 300, 0, 0, 0, NULL, NULL, NULL, NULL, 0), -- Sentry Dverga
(12208020, 100494, 1220, 0, 0, '0', 0, 0, 0, 1, 4554.48, 5236.2, 862.097, 3.09273, 300, 0, 0, 0, NULL, NULL, NULL, NULL, 0), -- Sentry Magzinga
(12208021, 100530, 1220, 0, 0, '0', 0, 0, 0, 1, 4602.62, 5207.15, 856.414, 2.14459, 300, 0, 0, 0, NULL, NULL, NULL, NULL, 0), -- Tyrathan Khort
(12208022, 100534, 1220, 0, 0, '0', 0, 0, 0, 1, 4578.44, 5165.29, 858.628, 3.85986, 300, 0, 0, 0, NULL, NULL, NULL, NULL, 0), -- Gharset the Aimtrue
(12208023, 100633, 1220, 0, 0, '0', 0, 0, 0, 1, 4517.26, 5212.9, 862.213, 5.17688, 300, 0, 0, 0, NULL, NULL, NULL, NULL, 0), -- Death Hunter Moorgoth
(12208024, 100661, 1220, 0, 0, '0', 0, 0, 0, 0, 4613.99, 5164.48, 855.354, 3.23436, 300, 0, 0, 0, NULL, NULL, NULL, NULL, 0), -- Pan the Kind Hand
(12208025, 100672, 1220, 0, 0, '0', 0, 0, 0, 1, 4657.86, 5275.53, 841.009, 2.58079, 300, 0, 0, 0, NULL, NULL, NULL, NULL, 0), -- Beastmaster Tagh
(12208026, 100673, 1220, 0, 0, '0', 0, 0, 0, 1, 4654.58, 5266.41, 841.336, 2.09394, 300, 0, 0, 0, NULL, NULL, NULL, NULL, 0), -- Kari the Beastmaster
(12208027, 100677, 1220, 0, 0, '0', 0, 0, 0, 1, 4646.27, 5266.03, 840.731, 1.07734, 300, 0, 0, 0, NULL, NULL, NULL, NULL, 0), -- Dark Ranger Alina
(12208028, 100678, 1220, 0, 0, '0', 0, 0, 0, 1, 4645.84, 5263.23, 840.704, 0.826625, 300, 0, 0, 0, NULL, NULL, NULL, NULL, 0), -- Dark Ranger Lyana
(12208029, 100685, 1220, 0, 0, '0', 0, 0, 0, 1, 4644.19, 5268.2, 840.71, 1.31313, 300, 0, 0, 0, NULL, NULL, NULL, NULL, 0), -- Ranger Arepheon
(12208030, 100686, 1220, 0, 0, '0', 0, 0, 0, 0, 4654.45, 5271.18, 840.913, 2.21019, 300, 0, 0, 0, NULL, NULL, NULL, NULL, 0), -- Ranger Lilatha
(12208031, 100687, 1220, 0, 0, '0', 0, 0, 0, 1, 4652.61, 5270.3, 840.88, 2.29919, 300, 0, 0, 0, NULL, NULL, NULL, NULL, 0), -- Ranger Captain Venn'ren
(12208032, 100689, 1220, 0, 0, '0', 0, 0, 0, 1, 4657.62, 5278.93, 841.188, 3.24241, 300, 0, 0, 0, NULL, NULL, NULL, NULL, 0), -- Initiate Sasha
(12208033, 100690, 1220, 0, 0, '0', 0, 0, 0, 1, 4648.79, 5264.57, 841.099, 1.28525, 300, 0, 0, 0, NULL, NULL, NULL, NULL, 0), -- Raene Wolfrunner
(12208034, 100691, 1220, 0, 0, '0', 0, 0, 0, 0, 4647.71, 5262.19, 841.497, 1.51505, 300, 0, 0, 0, NULL, NULL, NULL, NULL, 0), -- Korra
(12208035, 100692, 1220, 0, 0, '0', 0, 0, 0, 0, 4650.26, 5263.05, 841.958, 1.86718, 300, 0, 0, 0, NULL, NULL, NULL, NULL, 0), -- Dagri
(12208036, 100693, 1220, 0, 0, '0', 0, 0, 0, 1, 4651.52, 5272.67, 840.818, 1.85192, 300, 0, 0, 0, NULL, NULL, NULL, NULL, 0), -- Bamm Megabomb
(12208037, 100694, 1220, 0, 0, '0', 0, 0, 0, 1, 4649.63, 5269.84, 840.819, 1.24259, 300, 0, 0, 0, NULL, NULL, NULL, NULL, 0), -- Daera Brightspear
(12208038, 100695, 1220, 0, 0, '0', 0, 0, 0, 1, 4647.75, 5271.79, 840.763, 2.26635, 300, 0, 0, 0, NULL, NULL, NULL, NULL, 0), -- Huntress Kuzari
(12208039, 100697, 1220, 0, 0, '0', 0, 0, 0, 1, 4621.02, 5221.8, 856.209, 3.43106, 300, 0, 0, 0, NULL, NULL, NULL, NULL, 0), -- Nimi Brightcastle
(12208040, 100698, 1220, 0, 0, '0', 0, 0, 0, 0, 4618.3, 5222.88, 856.211, 5.32745, 300, 0, 0, 0, NULL, NULL, NULL, NULL, 0), -- Sif
(12208041, 100699, 1220, 0, 0, '0', 0, 0, 0, 0, 4624.16, 5223.62, 856.167, 3.60645, 300, 0, 0, 0, NULL, NULL, NULL, NULL, 0), -- Nel
(12208042, 100702, 1220, 0, 0, '0', 0, 0, 0, 1, 4754.66, 5266.81, 815.867, 5.47138, 300, 0, 0, 0, NULL, NULL, NULL, NULL, 0), -- Scout Brightspear
(12208043, 100709, 1220, 0, 0, '0', 0, 0, 0, 1, 4754.89, 5293.96, 843.977, 6.20921, 300, 0, 0, 0, NULL, NULL, NULL, NULL, 0), -- Sentry Seamster
(12208044, 102574, 1220, 0, 0, '0', 0, 0, 0, 1, 4650.71, 5284.17, 840.774, 5.09636, 300, 0, 0, 0, NULL, NULL, NULL, NULL, 0), -- Emmarel Shadewarden
(12208045, 102578, 1220, 0, 0, '0', 0, 0, 0, 1, 4627.37, 5337.93, 849.254, 0.119857, 300, 0, 0, 0, NULL, NULL, NULL, NULL, 0), -- Emmarel Shadewarden
(12208046, 102669, 1220, 0, 0, '0', 0, 0, 0, 0, 4536.39, 5292.93, 866.545, 4.5789, 300, 0, 0, 0, NULL, NULL, NULL, NULL, 0), -- Scouting Map
(12208047, 102694, 1220, 0, 0, '0', 0, 0, 0, 0, 4634.74, 5278.45, 840.703, 6.1625, 300, 0, 0, 0, NULL, NULL, NULL, NULL, 0), -- Visage of Ohn'ahra
(12208048, 102940, 1220, 0, 0, '0', 0, 0, 0, 0, 4498.04, 5254.65, 863.798, 6.08437, 300, 0, 0, 0, NULL, NULL, NULL, NULL, 0), -- Altar Keeper Biehn
(12208049, 103023, 1220, 0, 0, '0', 0, 0, 0, 1, 4534.79, 5289.72, 862.213, 5.31761, 300, 0, 0, 0, NULL, NULL, NULL, NULL, 0), -- Tactician Tinderfell
(12208050, 103046, 1220, 0, 0, '0', 0, 0, 0, 0, 4616.56, 5154.19, 854.986, 0.886073, 300, 0, 0, 0, NULL, NULL, NULL, NULL, 0), -- Stabled Horse
(12208051, 103046, 1220, 0, 0, '0', 0, 0, 0, 0, 4608.03, 5149.79, 854.998, 4.66164, 300, 0, 0, 0, NULL, NULL, NULL, NULL, 0), -- Stabled Horse
(12208052, 103048, 1220, 0, 0, '0', 0, 0, 0, 1, 4575.09, 5162.08, 858.587, 0.7809, 300, 0, 0, 0, NULL, NULL, NULL, NULL, 0), -- Slrglrglr "Stabby" Glrslrslr
(12208053, 103121, 1220, 0, 0, '0', 0, 0, 0, 1, 4640.6, 5273.78, 840.703, 1.21419, 300, 0, 0, 0, NULL, NULL, NULL, NULL, 0), -- Che Wildwalker
(12208054, 103272, 1220, 0, 0, '0', 0, 0, 68112, 0, 4529.88, 5200.09, 865.939, 1.4623, 300, 0, 0, 0, NULL, NULL, NULL, NULL, 0), -- Thori'dal, the Stars' Fury
(12208055, 103278, 1220, 0, 0, '0', 0, 0, 68113, 0, 4522.02, 5281.22, 867.293, 6.13309, 300, 0, 0, 0, NULL, NULL, NULL, NULL, 0), -- Arrowsong
(12208056, 103279, 1220, 0, 0, '0', 0, 0, 68115, 0, 4553.09, 5256.4, 872.553, 4.6272, 300, 0, 0, 0, NULL, NULL, NULL, NULL, 0), -- Black Bow of the Betrayer
(12208057, 103280, 1220, 0, 0, '0', 0, 0, 68117, 0, 4550.12, 5232.09, 871.844, 1.49215, 300, 0, 0, 0, NULL, NULL, NULL, NULL, 0), -- Zod's Repeating Longbow
(12208058, 103287, 1220, 0, 0, '0', 0, 0, 68118, 0, 4522.94, 5200.89, 867.009, 1.46744, 300, 0, 0, 0, NULL, NULL, NULL, NULL, 0), -- Bristleblitz Striker
(12208059, 103292, 1220, 0, 0, '0', 0, 0, 68120, 0, 4540.04, 5218.3, 866.283, 3.00799, 300, 0, 0, 0, NULL, NULL, NULL, NULL, 0), -- Hellscream's Warbow
(12208060, 103298, 1220, 0, 0, '0', 0, 0, 68122, 0, 4539.59, 5210.31, 866.276, 6.10549, 300, 0, 0, 0, NULL, NULL, NULL, NULL, 0), -- Flintlocke's Blasthammer
(12208061, 103303, 1220, 0, 0, '0', 0, 0, 68123, 0, 4532.81, 5293.16, 872.767, 1.43379, 300, 0, 0, 0, NULL, NULL, NULL, NULL, 0), -- Gar'an's Brutal Spear Launcher
(12208062, 103304, 1220, 0, 0, '0', 0, 0, 68124, 0, 4546.67, 5273.92, 871.771, 6.2095, 300, 0, 0, 0, NULL, NULL, NULL, NULL, 0), -- Bo-Ris, Horror in the Night
(12208063, 103306, 1220, 0, 0, '0', 0, 0, 68126, 0, 4558.68, 5235.96, 866.319, 6.16013, 300, 0, 0, 0, NULL, NULL, NULL, NULL, 0), -- Wolfslayer Sniper Rifle
(12208064, 103308, 1220, 0, 0, '0', 0, 0, 68129, 0, 4560.49, 5250.21, 866.587, 6.00077, 300, 0, 0, 0, NULL, NULL, NULL, NULL, 0), -- Scythe of the Unseen Path
(12208065, 103310, 1220, 0, 0, '0', 0, 0, 68135, 0, 4526.72, 5200.4, 872.852, 4.61047, 300, 0, 0, 0, NULL, NULL, NULL, NULL, 0), -- Archon Glaive
(12208066, 103322, 1220, 0, 0, '0', 0, 0, 0, 1, 4522.7, 5161.51, 862.63, 0, 300, 0, 0, 0, NULL, NULL, NULL, NULL, 0), -- Kofa the Swift
(12208067, 103325, 1220, 0, 0, '0', 0, 0, 0, 1, 4518.23, 5163.05, 862.614, 1.34671, 300, 0, 0, 0, NULL, NULL, NULL, NULL, 0), -- Uthrok
(12208068, 103334, 1220, 0, 0, '0', 0, 0, 0, 1, 4503.65, 5171.81, 862.654, 1.24874, 300, 0, 0, 0, NULL, NULL, NULL, NULL, 0), -- Se'Jib
(12208069, 103371, 1220, 0, 0, '0', 0, 0, 0, 0, 4691.78, 5313.77, 840.068, 4.74388, 300, 0, 0, 0, NULL, NULL, NULL, NULL, 0), -- Remembrance of the Fallen
(12208070, 103403, 1220, 0, 0, '0', 0, 0, 0, 0, 4516.93, 5205.71, 862.211, 0.672042, 300, 0, 0, 0, NULL, NULL, NULL, NULL, 0), -- Bartender Tomro
(12208071, 103427, 1220, 0, 0, '0', 0, 0, 0, 1, 4506.11, 5168.6, 862.653, 1.67011, 300, 0, 0, 0, NULL, NULL, NULL, NULL, 0), -- Ros'eleth
(12208072, 103438, 1220, 0, 0, '0', 0, 0, 0, 1, 4403.56, 5283.95, 891.284, 0.230869, 300, 0, 0, 0, NULL, NULL, NULL, NULL, 0), -- Sentry Wendade
(12208073, 103439, 1220, 0, 0, '0', 0, 0, 0, 1, 4408.54, 5296.16, 890.53, 5.24129, 300, 0, 0, 0, NULL, NULL, NULL, NULL, 0), -- Sentry Dangard
(12208074, 103444, 1220, 0, 0, '0', 0, 0, 0, 1, 4389.93, 5301.64, 930.991, 1.84155, 300, 0, 0, 0, NULL, NULL, NULL, NULL, 0), -- Sentry Frazblink
(12208075, 103642, 1220, 0, 0, '0', 0, 0, 68297, 0, 4515.64, 5217.59, 871.852, 3.03246, 300, 0, 0, 0, NULL, NULL, NULL, NULL, 0), -- Ranseur of Hatred
(12208076, 103654, 1220, 0, 0, '0', 0, 0, 0, 1, 4541.53, 5234.88, 862.211, 0.768995, 300, 0, 0, 0, NULL, NULL, NULL, NULL, 0), -- Drupala Nearmiss
(12208077, 103657, 1220, 0, 0, '0', 0, 0, 0, 1, 4543.31, 5235.75, 862.206, 3.91838, 300, 0, 0, 0, NULL, NULL, NULL, NULL, 0), -- Practicus Rozzbin
(12208078, 103659, 1220, 0, 0, '0', 0, 0, 0, 1, 4558.61, 5160.84, 858.688, 2.50854, 300, 4, 0, 1, NULL, NULL, NULL, NULL, 0), -- Sentry Sumner
(12208079, 103693, 1220, 0, 0, '0', 0, 0, 0, 1, 4524.6, 5275.92, 862.3, 6.25564, 300, 0, 0, 0, NULL, NULL, NULL, NULL, 0), -- Outfitter Reynolds
(12208080, 103698, 1220, 0, 0, '0', 0, 0, 0, 1, 4560.48, 5214.92, 860.399, 4.00043, 300, 0, 0, 0, NULL, NULL, NULL, NULL, 0), -- Rumelda Bloodslur
(12208081, 103699, 1220, 0, 0, '0', 0, 0, 0, 1, 4518.6, 5224.97, 862.217, 5.04168, 300, 0, 0, 0, NULL, NULL, NULL, NULL, 0), -- Anaeli
(12208082, 103700, 1220, 0, 0, '0', 0, 0, 0, 1, 4584.71, 5158.21, 858.2, 2.49872, 300, 0, 0, 0, NULL, NULL, NULL, NULL, 0), -- Samantha Thornton
(12208083, 103702, 1220, 0, 0, '0', 0, 0, 0, 1, 4568.48, 5170.09, 858.513, 5.5453, 300, 0, 0, 0, NULL, NULL, NULL, NULL, 0), -- Coggeye Aimbot
(12208084, 103706, 1220, 0, 0, '0', 0, 0, 0, 1, 4565.74, 5160.63, 858.451, 0.423908, 300, 0, 0, 0, NULL, NULL, NULL, NULL, 0), -- Rangiro
(12208085, 103707, 1220, 0, 0, '0', 0, 0, 0, 1, 4581.6, 5172.3, 858.292, 3.69836, 300, 0, 0, 0, NULL, NULL, NULL, NULL, 0), -- Erohaan
(12208086, 103708, 1220, 0, 0, '0', 0, 0, 0, 1, 4558.37, 5212.25, 860.4, 0.855477, 300, 0, 0, 0, NULL, NULL, NULL, NULL, 0), -- Noreen Trueflint
(12208087, 103710, 1220, 0, 0, '0', 0, 0, 0, 0, 4386.09, 5293.2, 893.466, 5.53364, 300, 0, 0, 0, NULL, NULL, NULL, NULL, 0), -- Karga Quickshot
(12208088, 103716, 1220, 0, 0, '0', 0, 0, 0, 1, 4566.43, 5266.99, 859.839, 1.73016, 300, 0, 0, 0, NULL, NULL, NULL, NULL, 0), -- Nathaniel Beastbreaker
(12208089, 103718, 1220, 0, 0, '0', 0, 0, 0, 0, 4523.98, 5271.62, 862.216, 2.14931, 300, 0, 0, 0, NULL, NULL, NULL, NULL, 0), -- Abigail Wilson
(12208090, 103719, 1220, 0, 0, '0', 0, 0, 0, 1, 4573.29, 5304.37, 860.997, 2.68149, 300, 0, 0, 0, NULL, NULL, NULL, NULL, 0), -- Kew Wyldheart
(12208091, 103721, 1220, 0, 0, '0', 0, 0, 0, 1, 4570.78, 5305.8, 861.106, 6.11164, 300, 0, 0, 0, NULL, NULL, NULL, NULL, 0), -- Lee Olesky
(12208092, 103776, 1220, 0, 0, '0', 0, 0, 0, 1, 4655.35, 5273.61, 840.894, 2.54674, 300, 0, 0, 0, NULL, NULL, NULL, NULL, 0), -- Brand Evenvow
(12208093, 105828, 1220, 0, 0, '0', 0, 0, 69308, 0, 4516.3, 5224.79, 871.081, 3.00431, 300, 0, 0, 0, NULL, NULL, NULL, NULL, 0), -- Hemet's Trophy Gun
(12208094, 105830, 1220, 0, 0, '0', 0, 0, 69310, 0, 4513.87, 5214.06, 865.335, 6.17611, 300, 0, 0, 0, NULL, NULL, NULL, NULL, 0), -- Fang Kung
(12208095, 105834, 1220, 0, 0, '0', 0, 0, 69312, 0, 4521.04, 5272.14, 867.078, 6.15408, 300, 0, 0, 0, NULL, NULL, NULL, NULL, 0), -- Ancient Amani Longbow
(12208096, 109572, 1220, 0, 0, '0', 0, 0, 0, 0, 4630.38, 5312.53, 852.94, 1.61538, 300, 0, 0, 0, NULL, NULL, NULL, NULL, 0), -- Great Eagle
(12208097, 110789, 1220, 0, 0, '0', 0, 0, 0, 1, 4737.73, 5295.19, 843.977, 3.13893, 300, 0, 0, 0, NULL, NULL, NULL, NULL, 0), -- Kettric
(12208098, 110799, 1220, 0, 0, '0', 0, 0, 0, 1, 4613.93, 5213.47, 856.879, 2.31389, 300, 0, 0, 0, NULL, NULL, NULL, NULL, 0), -- Gedrah
(12208099, 111959, 1220, 0, 0, '0', 0, 0, 21342, 0, 4508.57, 5238.04, 862.164, 1.64837, 300, 0, 0, 0, NULL, NULL, NULL, NULL, 0), -- Giantstalker Armor Set
(12208100, 111963, 1220, 0, 0, '0', 0, 0, 21342, 0, 4500.74, 5239.04, 862.011, 1.5351, 300, 0, 0, 0, NULL, NULL, NULL, NULL, 0), -- Dragonstalker Armor Set
(12208101, 111964, 1220, 0, 0, '0', 0, 0, 21342, 0, 4496.02, 5239.65, 862.082, 1.54777, 300, 0, 0, 0, NULL, NULL, NULL, NULL, 0), -- Striker's Garb Set
(12208102, 111966, 1220, 0, 0, '0', 0, 0, 21342, 0, 4488.35, 5240.53, 861.879, 1.60656, 300, 0, 0, 0, NULL, NULL, NULL, NULL, 0), -- Demon Stalker Armor Set
(12208103, 111967, 1220, 0, 0, '0', 0, 0, 21342, 0, 4482.9, 5247.87, 862.458, 0, 300, 0, 0, 0, NULL, NULL, NULL, NULL, 0), -- Rift Stalker Armor Set
(12208104, 111968, 1220, 0, 0, '0', 0, 0, 21342, 0, 4483.92, 5256.99, 862.444, 0.0207913, 300, 0, 0, 0, NULL, NULL, NULL, NULL, 0), -- Gronnstalker's Armor Set
(12208105, 111969, 1220, 0, 0, '0', 0, 0, 21342, 0, 4490.84, 5262.99, 861.896, 4.72892, 300, 0, 0, 0, NULL, NULL, NULL, NULL, 0), -- Heroes' Cryptstalker Battlegear Set
(12208106, 111970, 1220, 0, 0, '0', 0, 0, 21342, 0, 4498.69, 5262.14, 862.44, 4.62654, 300, 0, 0, 0, NULL, NULL, NULL, NULL, 0), -- Valorous Scourgestalker Battlegear Set
(12208107, 111971, 1220, 0, 0, '0', 0, 0, 21342, 0, 4503.39, 5261.57, 862.134, 4.69485, 300, 0, 0, 0, NULL, NULL, NULL, NULL, 0), -- Windrunner's Battlegear of Conquest Set
(12208108, 111972, 1220, 0, 0, '0', 0, 0, 21342, 0, 4503.38, 5261.5, 862.146, 4.46066, 300, 0, 0, 0, NULL, NULL, NULL, NULL, 0), -- Windrunner's Pursuit of Conquest Set
(12208109, 111973, 1220, 0, 0, '0', 0, 0, 21342, 0, 4511.08, 5260.61, 862.007, 4.68098, 300, 0, 0, 0, NULL, NULL, NULL, NULL, 0), -- Ahn'Kahar Blood Hunter's Battlegear Set
(12208110, 113390, 1220, 0, 0, '0', 0, 0, 0, 0, 4509.99, 5310.4, 867.888, 2.41905, 300, 0, 0, 0, NULL, NULL, NULL, NULL, 0), -- Protected Rabbit
(12208111, 113390, 1220, 0, 0, '0', 0, 0, 0, 0, 4453.13, 5253.25, 864.921, 0.824673, 300, 0, 0, 0, NULL, NULL, NULL, NULL, 0), -- Protected Rabbit
(12208112, 113390, 1220, 0, 0, '0', 0, 0, 0, 0, 4501.41, 5194.58, 862.984, 4.0346, 300, 0, 0, 0, NULL, NULL, NULL, NULL, 0), -- Protected Rabbit
(12208113, 113390, 1220, 0, 0, '0', 0, 0, 0, 0, 4543.86, 5330.82, 865.501, 1.65532, 300, 4, 0, 1, NULL, NULL, NULL, NULL, 0), -- Protected Rabbit
(12208114, 113390, 1220, 0, 0, '0', 0, 0, 0, 0, 4509.32, 5152.83, 868.044, 2.64673, 300, 2, 0, 1, NULL, NULL, NULL, NULL, 0), -- Protected Rabbit
(12208115, 113390, 1220, 0, 0, '0', 0, 0, 0, 0, 4572.05, 5321.22, 865.474, 3.54653, 300, 4, 0, 1, NULL, NULL, NULL, NULL, 0), -- Protected Rabbit
(12208116, 113390, 1220, 0, 0, '0', 0, 0, 0, 0, 4587.04, 5309.89, 861.616, 4.90229, 300, 1, 0, 1, NULL, NULL, NULL, NULL, 0), -- Protected Rabbit
(12208117, 113390, 1220, 0, 0, '0', 0, 0, 0, 0, 4561.15, 5148.28, 859.785, 6.25214, 300, 5, 0, 1, NULL, NULL, NULL, NULL, 0), -- Protected Rabbit
(12208118, 113390, 1220, 0, 0, '0', 0, 0, 0, 0, 4621.77, 5293.08, 855.713, 4.97183, 300, 1, 0, 1, NULL, NULL, NULL, NULL, 0), -- Protected Rabbit
(12208119, 113390, 1220, 0, 0, '0', 0, 0, 0, 0, 4644.76, 5229.3, 846.388, 5.20614, 300, 2, 0, 1, NULL, NULL, NULL, NULL, 0), -- Protected Rabbit
(12208120, 113390, 1220, 0, 0, '0', 0, 0, 0, 0, 4610.01, 5327.05, 853.896, 5.30148, 300, 0, 0, 0, NULL, NULL, NULL, NULL, 0), -- Protected Rabbit
(12208121, 113390, 1220, 0, 0, '0', 0, 0, 0, 0, 4563.06, 5359.86, 875.011, 5.29356, 300, 1, 0, 1, NULL, NULL, NULL, NULL, 0), -- Protected Rabbit
(12208122, 113390, 1220, 0, 0, '0', 0, 0, 0, 0, 4658.9, 5261.55, 841.988, 1.10715, 300, 5, 0, 1, NULL, NULL, NULL, NULL, 0), -- Protected Rabbit
(12208123, 113390, 1220, 0, 0, '0', 0, 0, 0, 0, 4664.33, 5194.46, 850.016, 0.740122, 300, 0, 0, 0, NULL, NULL, NULL, NULL, 0), -- Protected Rabbit
(12208124, 113390, 1220, 0, 0, '0', 0, 0, 0, 0, 4596.92, 5127.7, 859.348, 4.77103, 300, 0, 0, 0, NULL, NULL, NULL, NULL, 0), -- Protected Rabbit
(12208125, 113390, 1220, 0, 0, '0', 0, 0, 0, 0, 4486.79, 5114.63, 943.035, 5.55578, 300, 7, 0, 1, NULL, NULL, NULL, NULL, 0), -- Protected Rabbit
(12208126, 113390, 1220, 0, 0, '0', 0, 0, 0, 0, 4441.96, 5131.48, 959.501, 3.01444, 300, 1, 0, 1, NULL, NULL, NULL, NULL, 0), -- Protected Rabbit
(12208127, 113390, 1220, 0, 0, '0', 0, 0, 0, 0, 4409.97, 5152.88, 970.5, 4.07251, 300, 2, 0, 1, NULL, NULL, NULL, NULL, 0), -- Protected Rabbit
(12208128, 113390, 1220, 0, 0, '0', 0, 0, 0, 0, 4398.04, 5276.66, 893.558, 3.30337, 300, 1, 0, 1, NULL, NULL, NULL, NULL, 0), -- Protected Rabbit
(12208129, 113390, 1220, 0, 0, '0', 0, 0, 0, 0, 4417.83, 5296.43, 891.481, 3.61695, 300, 1, 0, 1, NULL, NULL, NULL, NULL, 0), -- Protected Rabbit
(12208130, 113390, 1220, 0, 0, '0', 0, 0, 0, 0, 4388.07, 5238, 932.064, 1.01188, 300, 0, 0, 0, NULL, NULL, NULL, NULL, 0), -- Protected Rabbit
(12208131, 113390, 1220, 0, 0, '0', 0, 0, 0, 0, 4636.54, 5323.79, 851, 5.28796, 300, 2, 0, 1, NULL, NULL, NULL, NULL, 0), -- Protected Rabbit
(12208132, 113390, 1220, 0, 0, '0', 0, 0, 0, 0, 4665.06, 5311.15, 844.609, 0.814616, 300, 4, 0, 1, NULL, NULL, NULL, NULL, 0), -- Protected Rabbit
(12208133, 113390, 1220, 0, 0, '0', 0, 0, 0, 0, 4682.06, 5242.49, 830.298, 3.50505, 300, 2, 0, 1, NULL, NULL, NULL, NULL, 0), -- Protected Rabbit
(12208134, 113390, 1220, 0, 0, '0', 0, 0, 0, 0, 4712.5, 5313.89, 837.824, 1.28815, 300, 1, 0, 1, NULL, NULL, NULL, NULL, 0), -- Protected Rabbit
(12208135, 113390, 1220, 0, 0, '0', 0, 0, 0, 0, 4721.43, 5262.4, 825.319, 0.793032, 300, 1, 0, 1, NULL, NULL, NULL, NULL, 0), -- Protected Rabbit
(12208136, 113390, 1220, 0, 0, '0', 0, 0, 0, 0, 4634.9, 5127.87, 853.761, 4.71628, 300, 2, 0, 1, NULL, NULL, NULL, NULL, 0), -- Protected Rabbit
(12208137, 113390, 1220, 0, 0, '0', 0, 0, 0, 0, 4624.44, 5100.26, 859.563, 1.58957, 300, 0, 0, 0, NULL, NULL, NULL, NULL, 0), -- Protected Rabbit
(12208138, 113391, 1220, 0, 0, '0', 0, 0, 0, 0, 4454.82, 5284.88, 890.585, 4.15515, 300, 0, 0, 0, NULL, NULL, NULL, NULL, 0), -- Protected Owl
(12208139, 113391, 1220, 0, 0, '0', 0, 0, 0, 0, 4568.1, 5222.94, 876.013, 5.39476, 300, 0, 0, 0, NULL, NULL, NULL, NULL, 0), -- Protected Owl
(12208140, 113391, 1220, 0, 0, '0', 0, 0, 0, 0, 4419.83, 5263.29, 898.77, 0, 300, 0, 0, 0, NULL, NULL, NULL, NULL, 0), -- Protected Owl
(12208141, 113391, 1220, 0, 0, '0', 0, 0, 0, 0, 4597.44, 5263.08, 868.875, 4.03465, 300, 0, 0, 0, NULL, NULL, NULL, NULL, 0), -- Protected Owl
(12208142, 113391, 1220, 0, 0, '0', 0, 0, 0, 0, 4562.97, 5322.92, 873.497, 3.75376, 300, 0, 0, 0, NULL, NULL, NULL, NULL, 0), -- Protected Owl
(12208143, 113391, 1220, 0, 0, '0', 0, 0, 0, 0, 4586.69, 5204.52, 866.032, 5.39476, 300, 0, 0, 0, NULL, NULL, NULL, NULL, 0), -- Protected Owl
(12208144, 113391, 1220, 0, 0, '0', 0, 0, 0, 0, 4512.62, 5165.33, 876.203, 4.15524, 300, 0, 0, 0, NULL, NULL, NULL, NULL, 0), -- Protected Owl
(12208145, 113391, 1220, 0, 0, '0', 0, 0, 0, 0, 4613.64, 5213.25, 856.903, 2.2311, 300, 0, 0, 0, NULL, NULL, NULL, NULL, 0), -- Protected Owl
(12208146, 113391, 1220, 0, 0, '0', 0, 0, 0, 0, 4558.24, 5165.97, 865.611, 0, 300, 0, 0, 0, NULL, NULL, NULL, NULL, 0), -- Protected Owl
(12208147, 113391, 1220, 0, 0, '0', 0, 0, 0, 0, 4635.88, 5271.5, 841.458, 0.473565, 300, 0, 0, 0, NULL, NULL, NULL, NULL, 0), -- Protected Owl
(12208148, 113391, 1220, 0, 0, '0', 0, 0, 0, 0, 4609.67, 5299.62, 860.876, 2.89343, 300, 0, 0, 0, NULL, NULL, NULL, NULL, 0), -- Protected Owl
(12208149, 113391, 1220, 0, 0, '0', 0, 0, 0, 0, 4604.56, 5358.45, 874.471, 4.15991, 300, 0, 0, 0, NULL, NULL, NULL, NULL, 0), -- Protected Owl
(12208150, 113391, 1220, 0, 0, '0', 0, 0, 0, 0, 4648.1, 5239.87, 844.5, 0, 300, 0, 0, 0, NULL, NULL, NULL, NULL, 0), -- Protected Owl
(12208151, 113391, 1220, 0, 0, '0', 0, 0, 0, 0, 4619.29, 5156.4, 864.435, 0.997052, 300, 0, 0, 0, NULL, NULL, NULL, NULL, 0), -- Protected Owl
(12208152, 113391, 1220, 0, 0, '0', 0, 0, 0, 0, 4660.1, 5174.17, 857.232, 1.32922, 300, 0, 0, 0, NULL, NULL, NULL, NULL, 0), -- Protected Owl
(12208153, 113391, 1220, 0, 0, '0', 0, 0, 0, 0, 4416.51, 5200.12, 962.078, 5.15568, 300, 0, 0, 0, NULL, NULL, NULL, NULL, 0), -- Protected Owl
(12208154, 113391, 1220, 0, 0, '0', 0, 0, 0, 0, 4424.47, 5129.87, 982.814, 5.81257, 300, 0, 0, 0, NULL, NULL, NULL, NULL, 0), -- Protected Owl
(12208155, 113391, 1220, 0, 0, '0', 0, 0, 0, 0, 4396.17, 5301.48, 930.296, 0, 300, 0, 0, 0, NULL, NULL, NULL, NULL, 0), -- Protected Owl
(12208156, 113391, 1220, 0, 0, '0', 0, 0, 0, 0, 4694.57, 5260.78, 849.534, 4.33098, 300, 0, 0, 0, NULL, NULL, NULL, NULL, 0), -- Protected Owl
(12208157, 113391, 1220, 0, 0, '0', 0, 0, 0, 0, 4710.12, 5295.56, 845.75, 1.48232, 300, 0, 0, 0, NULL, NULL, NULL, NULL, 0), -- Protected Owl
(12208158, 113391, 1220, 0, 0, '0', 0, 0, 0, 0, 4612.73, 5111.4, 884.511, 2.29594, 300, 0, 0, 0, NULL, NULL, NULL, NULL, 0), -- Protected Owl
(12208159, 113399, 1220, 0, 0, '0', 0, 0, 0, 0, 4410.12, 5160.92, 967.864, 1.56787, 300, 0, 0, 0, NULL, NULL, NULL, NULL, 0), -- Protected Calf
(12208160, 113399, 1220, 0, 0, '0', 0, 0, 0, 0, 4407.15, 5172.08, 965.428, 1.65783, 300, 9, 0, 1, NULL, NULL, NULL, NULL, 0), -- Protected Calf
(12208161, 113858, 1220, 0, 0, '0', 0, 0, 0, 0, 4538.52, 5189.65, 862.007, 4.8647, 300, 0, 0, 0, NULL, NULL, NULL, NULL, 0), -- Training Dummy
(12208162, 113858, 1220, 0, 0, '0', 0, 0, 0, 0, 4533.65, 5183.91, 862.275, 6.23119, 300, 0, 0, 0, NULL, NULL, NULL, NULL, 0), -- Training Dummy
(12208163, 113859, 1220, 0, 0, '0', 0, 0, 0, 0, 4525.1, 5181.72, 863.079, 4.63919, 300, 0, 0, 0, NULL, NULL, NULL, NULL, 0), -- Dungeoneer's Training Dummy
(12208164, 113860, 1220, 0, 0, '0', 0, 0, 0, 0, 4509.51, 5191.21, 862.369, 4.31754, 300, 0, 0, 0, NULL, NULL, NULL, NULL, 0), -- Raider's Training Dummy
(12208165, 113862, 1220, 0, 0, '0', 0, 0, 0, 0, 4559.65, 5269.86, 862.877, 6.26129, 300, 0, 0, 0, NULL, NULL, NULL, NULL, 0), -- Training Dummy
(12208166, 113862, 1220, 0, 0, '0', 0, 0, 0, 0, 4559.38, 5278.38, 863.606, 0.0256974, 300, 0, 0, 0, NULL, NULL, NULL, NULL, 0), -- Training Dummy
(12208167, 113863, 1220, 0, 0, '0', 0, 0, 0, 0, 4555.18, 5282.88, 866.224, 6.238, 300, 0, 0, 0, NULL, NULL, NULL, NULL, 0), -- Dungeoneer's Training Dummy
(12208168, 113863, 1220, 0, 0, '0', 0, 0, 0, 0, 4554.79, 5273.7, 865.373, 0, 300, 0, 0, 0, NULL, NULL, NULL, NULL, 0), -- Dungeoneer's Training Dummy
(12208169, 113864, 1220, 0, 0, '0', 0, 0, 0, 0, 4552.29, 5270.18, 868.541, 6.17489, 300, 0, 0, 0, NULL, NULL, NULL, NULL, 0), -- Raider's Training Dummy
(12208170, 113864, 1220, 0, 0, '0', 0, 0, 0, 0, 4556.28, 5288.44, 868.541, 6.15889, 300, 0, 0, 0, NULL, NULL, NULL, NULL, 0), -- Raider's Training Dummy
(12208171, 113871, 1220, 0, 0, '0', 0, 0, 0, 0, 4534.26, 5300.37, 865.446, 1.46513, 300, 0, 0, 0, NULL, NULL, NULL, NULL, 0), -- Bombardier's Training Dummy
(12208172, 113871, 1220, 0, 0, '0', 0, 0, 0, 0, 4533.1, 5300.51, 865.836, 1.46513, 300, 0, 0, 0, NULL, NULL, NULL, NULL, 0), -- Bombardier's Training Dummy
(12208173, 113871, 1220, 0, 0, '0', 0, 0, 0, 0, 4533.98, 5300.4, 866.623, 1.46513, 300, 0, 0, 0, NULL, NULL, NULL, NULL, 0), -- Bombardier's Training Dummy
(12208174, 113871, 1220, 0, 0, '0', 0, 0, 0, 0, 4533.29, 5300.5, 864.673, 1.46513, 300, 0, 0, 0, NULL, NULL, NULL, NULL, 0), -- Bombardier's Training Dummy
(12208175, 113871, 1220, 0, 0, '0', 0, 0, 0, 0, 4542.98, 5300, 865.836, 1.49748, 300, 0, 0, 0, NULL, NULL, NULL, NULL, 0), -- Bombardier's Training Dummy
(12208176, 113871, 1220, 0, 0, '0', 0, 0, 0, 0, 4543.18, 5300, 864.673, 1.49748, 300, 0, 0, 0, NULL, NULL, NULL, NULL, 0), -- Bombardier's Training Dummy
(12208177, 113871, 1220, 0, 0, '0', 0, 0, 0, 0, 4544.15, 5299.9, 865.446, 1.49748, 300, 0, 0, 0, NULL, NULL, NULL, NULL, 0), -- Bombardier's Training Dummy
(12208178, 113871, 1220, 0, 0, '0', 0, 0, 0, 0, 4543.87, 5299.92, 866.623, 1.49748, 300, 0, 0, 0, NULL, NULL, NULL, NULL, 0); -- Bombardier's Training Dummy

DELETE FROM `gameobject_template` WHERE `entry` IN (245039, 250965, 250976, 252009, 252166, 258963, 258965);
INSERT INTO `gameobject_template` (`entry`, `type`, `displayId`, `name`, `IconName`, `size`, `Data0`, `Data1`, `Data2`, `VerifiedBuild`) VALUES
(245039, 9, 33033, 'Hunting tales', '', 0.6, 5121, 0, 1, 0),
(250965, 8, 16847, 'Campfire', '', 1.02, 4, 10, 2061, 0),
(250976, 8, 32263, 'Cookpot', '', 0.53, 4, 10, 0, 0),
(252009, 5, 29574, 'Projector', '', 1, 0, 0, 0, 0),
(252166, 9, 18715, 'The Hunters Guide to Being Useful', '', 0.5, 5331, 0, 0, 0),
(258963, 5, 37681, 'Rope', '', 0.65, 0, 0, 0, 0),
(258965, 5, 7047, 'Stand', '', 1.5, 0, 0, 0, 0);
DELETE FROM `gameobject` WHERE `guid` BETWEEN 12208010 AND 12208024;
INSERT INTO `gameobject` (`guid`, `id`, `map`, `zoneId`, `areaId`, `spawnDifficulties`, `PhaseId`, `PhaseGroup`, `position_x`, `position_y`, `position_z`, `orientation`, `rotation0`, `rotation1`, `rotation2`, `rotation3`, `spawntimesecs`, `animprogress`, `state`, `VerifiedBuild`) VALUES
(12208010, 244510, 1220, 0, 0, '0', 0, 0, 4552.77, 5244.07, 880.768, 2.85735, 0, 0, 0.989918, 0.141643, 300, 255, 1, 0), -- Portal to Dalaran
(12208011, 245037, 1220, 0, 0, '0', 0, 0, 4499.83, 5250.55, 863.714, 6.12926, 0, 0, 0.076887, -0.997040, 300, 255, 1, 0), -- Altar of the Eternal Hunt
(12208012, 245039, 1220, 0, 0, '0', 0, 0, 4497.46, 5221.15, 864.13, 3.8322, 0, 0, 0.940973, -0.338482, 300, 255, 1, 0), -- Hunting tales
(12208013, 247320, 1220, 0, 0, '0', 0, 0, 4499.32, 5250.6, 862.128, 6.13819, 0, 0, 0.072434, -0.997373, 300, 255, 1, 0), -- Forge of Power
(12208014, 247539, 1220, 0, 0, '0', 0, 0, 4691.79, 5313.16, 840.513, 4.71443, 0, 0, 0.706385, -0.707828, 300, 255, 1, 0), -- Plaque
(12208015, 250965, 1220, 0, 0, '0', 0, 0, 4606.26, 5218.72, 856.075, 2.73144, 0, 0, 0.979045, 0.203642, 300, 255, 1, 0), -- Campfire
(12208016, 250976, 1220, 0, 0, '0', 0, 0, 4612.94, 5210.46, 856.853, 0.98611, 0, 0, 0.473319, 0.880891, 300, 255, 1, 0), -- Cookpot
(12208017, 251620, 1220, 0, 0, '0', 0, 0, 4631.02, 5316.63, 851.765, 0, 0, 0, 0.000000, 1.000000, 300, 255, 1, 0), -- Eagle's Nest
(12208018, 252009, 1220, 0, 0, '0', 0, 0, 4545.09, 5277.02, 862.13, 0, 0, 0, 0.000000, 1.000000, 300, 255, 1, 0), -- Projector
(12208019, 252166, 1220, 0, 0, '0', 0, 0, 4616.56, 5207.75, 856.956, 0, 0, 0, 0.000000, 1.000000, 300, 255, 1, 0), -- The Hunters Guide to Being Useful
(12208020, 254132, 1220, 0, 0, '0', 0, 0, 4645.95, 5278.38, 840.781, 1.37008, 0, 0, 0.632704, 0.774394, 300, 255, 1, 0), -- Bonfire
(12208021, 258963, 1220, 0, 0, '0', 0, 0, 4552.37, 5270.24, 871.295, 6.13329, 0, 0, 0.074878, -0.997193, 300, 255, 1, 0), -- Rope
(12208022, 258963, 1220, 0, 0, '0', 0, 0, 4556.33, 5288.5, 871.021, 6.09987, 0, 0, 0.091529, -0.995802, 300, 255, 1, 0), -- Rope
(12208023, 258965, 1220, 0, 0, '0', 0, 0, 4533.7, 5299.69, 863.162, 1.48851, 0, 0, 0.677424, 0.735593, 300, 255, 1, 0), -- Stand
(12208024, 258965, 1220, 0, 0, '0', 0, 0, 4543.62, 5299.21, 863.162, 1.52086, 0, 0, 0.689233, 0.724540, 300, 255, 1, 0); -- Stand

-- The portal down to Dalaran is the hunters'
DELETE FROM `conditions` WHERE `SourceTypeOrReferenceId`=32 AND `SourceGroup`=5 AND `SourceEntry`=244510;
INSERT INTO `conditions` (`SourceTypeOrReferenceId`, `SourceGroup`, `SourceEntry`, `SourceId`, `ElseGroup`, `ConditionTypeOrReference`, `ConditionTarget`, `ConditionValue1`, `ConditionValue2`, `ConditionValue3`, `NegativeCondition`, `Comment`) VALUES
(32, 5, 244510, 0, 0, 15, 0, 4, 0, 0, 0, 'Trueshot Lodge - Portal to Dalaran: hunters');
