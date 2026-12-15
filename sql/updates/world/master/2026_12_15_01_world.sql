-- Legacy of the Icebreaker (39191), Shield's Rest (map 1495): from the tomb door to Magnar and Odyn's portal home.
-- Copied from LegionCore 7.3.5 (github.com/dufernst/LegionCore-7.3.5, world database, GPL 2.0): the guards' sleeping auras,
-- Reylar's SmartAI row, the Scale of the Earth-Warder's object, and who speaks each conversation line and when.
-- The object's English name is from the item it gives (LegionCore has it only in Russian).

-- Hruthnir's gossip in Magnar's chamber ("I will protect you, Hruthnir.", menu written in 2026_12_15_00)
DELETE FROM `creature_template_gossip` WHERE `CreatureID`=96468;
INSERT INTO `creature_template_gossip` (`CreatureID`, `MenuID`, `VerifiedBuild`) VALUES
(96468, 18743, 0);

-- Magnar's guards stand as ghostly statues until he wakes them
DELETE FROM `creature_template_addon` WHERE `entry` IN (94707, 97123);
INSERT INTO `creature_template_addon` (`entry`, `auras`) VALUES
(94707, '165114 191821'),
(97123, '165114 191821');

UPDATE `creature_template` SET `ScriptName`='npc_spectral_windshaper' WHERE `entry`=94813;
UPDATE `creature_template` SET `ScriptName`='npc_swirling_storms' WHERE `entry`=96455;
UPDATE `creature_template` SET `ScriptName`='npc_magnar_icebreaker' WHERE `entry`=96034;

-- Reylar the Stormcaller: Crackling Lightning every 11 s
UPDATE `creature_template` SET `AIName`='SmartAI', `ScriptName`='' WHERE `entry`=96433;
DELETE FROM `smart_scripts` WHERE `source_type`=0 AND `entryorguid`=96433;
INSERT INTO `smart_scripts` (`entryorguid`, `source_type`, `id`, `link`, `event_type`, `event_phase_mask`, `event_chance`, `event_flags`, `event_param1`, `event_param2`, `event_param3`, `event_param4`, `action_type`, `action_param1`, `action_param2`, `target_type`, `comment`) VALUES
(96433, 0, 0, 0, 0, 0, 100, 0, 11000, 11000, 11000, 11000, 11, 191213, 0, 2, 'Reylar the Stormcaller - In combat - Cast Crackling Lightning');

-- Scale of the Earth-Warder: where the armaments lie once Magnar has fallen
DELETE FROM `gameobject_template` WHERE `entry`=248831;
INSERT INTO `gameobject_template` (`entry`, `type`, `displayId`, `name`, `IconName`, `castBarCaption`, `unk1`, `size`, `Data0`, `Data14`, `ScriptName`, `VerifiedBuild`) VALUES
(248831, 3, 9806, 'Scale of the Earth-Warder', 'questinteract', 'Wielding', '', 2, 1691, 107711, 'go_scale_of_the_earth_warder', 0);

-- The warrior takes up the shield (package 1575 "Prot - Loot Scene")
DELETE FROM `scene_template` WHERE `SceneId`=1215;
INSERT INTO `scene_template` (`SceneId`, `Flags`, `ScriptPackageID`, `ScriptName`) VALUES
(1215, 21, 1575, 'scene_warrior_scale_of_the_earth_warder');

DELETE FROM `spell_script_names` WHERE `spell_id` IN (208562, 192085);
INSERT INTO `spell_script_names` (`spell_id`, `ScriptName`) VALUES
(208562, 'spell_warrior_scale_of_the_earthwarden'),
(192085, 'spell_warrior_jump_to_skyhold');

-- Conversations: 497 when Hruthnir speaks to his father, 498 from the throne, 504 when Magnar falls.
-- Actors are the spawned Hruthnir (12206159) and Magnar (12206150); lines from ConversationLine.db2, start times LegionCore's
DELETE FROM `conversation_template` WHERE `Id` IN (497, 498, 504);
INSERT INTO `conversation_template` (`Id`, `FirstLineId`, `LastLineEndTime`, `Flags`, `ScriptName`, `VerifiedBuild`) VALUES
(497, 1324, 44000, 0, '', 0),
(498, 1335, 12300, 0, '', 0),
(504, 1341, 27350, 0, '', 0);

DELETE FROM `conversation_actors` WHERE `ConversationId` IN (497, 498, 504);
INSERT INTO `conversation_actors` (`ConversationId`, `ConversationActorId`, `ConversationActorGuid`, `Idx`, `CreatureId`, `CreatureDisplayInfoId`, `NoActorObject`, `ActivePlayerObject`, `VerifiedBuild`) VALUES
(497, 0, 12206159, 0, 0, 0, 0, 0, 0),
(497, 0, 12206150, 1, 0, 0, 0, 0, 0),
(498, 0, 12206150, 0, 0, 0, 0, 0, 0),
(498, 0, 12206159, 1, 0, 0, 0, 0, 0),
(504, 0, 12206150, 0, 0, 0, 0, 0, 0),
(504, 0, 12206159, 1, 0, 0, 0, 0, 0);

DELETE FROM `conversation_line_template` WHERE `Id` IN (1324, 1325, 1331, 1326, 1327, 1328, 1329, 1330, 1332, 1335, 1336, 1337, 1341, 1342, 1343, 1344);
INSERT INTO `conversation_line_template` (`Id`, `StartTime`, `UiCameraID`, `ActorIdx`, `Flags`, `VerifiedBuild`) VALUES
(1324, 0, 0, 0, 0, 0),
(1325, 7000, 0, 1, 0, 0),
(1331, 10000, 0, 1, 0, 0),
(1326, 12000, 0, 0, 0, 0),
(1327, 19000, 0, 1, 0, 0),
(1328, 22000, 0, 0, 0, 0),
(1329, 30000, 0, 1, 0, 0),
(1330, 32000, 0, 0, 0, 0),
(1332, 40000, 0, 1, 0, 0),
(1335, 0, 0, 0, 0, 0),
(1336, 2350, 0, 1, 0, 0),
(1337, 7300, 0, 0, 0, 0),
(1341, 0, 0, 0, 0, 0),
(1342, 3950, 0, 1, 0, 0),
(1343, 12900, 0, 0, 0, 0),
(1344, 21350, 0, 1, 0, 0);
