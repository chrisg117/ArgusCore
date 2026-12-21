-- Hunter: Stolen Thunder (41574). Huey flies the hunter from Krasus' Landing to Shield's Rest, and Grif introduces Prustaga at
-- his camp (scenario 1068, steps 2291 "Making Introductions" and 2300 "Tomb Raider")
--
-- Sources: the client's DB2 data (210411 "Fly to Stormheim" summons the ridden Huey 106236, vehicle 4732 with Grif's seat and the
-- rider's; its trigger 210433 summons Grif 106240; ConversationLine.db2 for every line's speaker, text and order; the conversation
-- spells 210407-210498 for the conversation ids; broadcast texts 107572 and 107575 for Grif's gossip; the conversation
-- spells 212250-212254 for Stormweaver Ingrida's lines 4636-4640; UiCamera 135 Default-Vrykul-Male-L for Volund's talking head); LegionCore 7.3.5
-- (github.com/dufernst/LegionCore-7.3.5, GPL 2.0, world database of 2020-04-25): Grif's gossip menu 19433 and text 28681, the
-- line start times and speakers of conversations 1703 and 2012-2014, Volund's talking-head actor; a Wowhead recording of the
-- quest (youtube.com/watch?v=7zRh7JGlwag, 3:50-6:30) for when each conversation plays and Grif's option text.
--
-- Estimated: the start of the second line and the end of conversations 2002-2004 (not in LegionCore), the end of the others,
-- which of the ride's conversations 2002-2004 carries which line (by their order).

-- Krasus' Landing: Huey beside Grif is clicked (vehicle cursor) and carries the hunter
UPDATE `creature_template` SET `npcflag`=16777216 WHERE `entry`=106235;
UPDATE `creature_template` SET `npcflag`=0, `VehicleId`=4732, `ScriptName`='npc_huey_stolen_thunder' WHERE `entry`=106236;
UPDATE `creature_template` SET `ScriptName`='npc_grif_wildheart_rider' WHERE `entry`=106240;
UPDATE `creature_template_difficulty` SET `MinLevel`=110, `MaxLevel`=110, `LevelScalingMin`=98, `LevelScalingMax`=110
WHERE `DifficultyID`=0 AND `Entry` IN (106235, 106236, 106240);

DELETE FROM `npc_spellclick_spells` WHERE `npc_entry`=106235;
INSERT INTO `npc_spellclick_spells` (`npc_entry`, `spell_id`, `cast_flags`, `user_type`) VALUES
(106235, 210411, 1, 0);

DELETE FROM `conditions` WHERE (`SourceTypeOrReferenceId`=18 AND `SourceGroup`=106235) OR (`SourceTypeOrReferenceId`=13 AND `SourceEntry` IN (210411, 210433));
INSERT INTO `conditions` (`SourceTypeOrReferenceId`, `SourceGroup`, `SourceEntry`, `SourceId`, `ElseGroup`, `ConditionTypeOrReference`, `ConditionTarget`, `ConditionValue1`, `ConditionValue2`, `ConditionValue3`, `NegativeCondition`, `Comment`) VALUES
(18, 106235, 210411, 0, 0, 47, 0, 41574, 8, 0, 0, 'Huey (Krasus'' Landing): Stolen Thunder incomplete'),
(13, 1, 210411, 0, 0, 31, 0, 3, 106235, 0, 0, 'Fly to Stormheim: the ridden Huey appears at the one that was clicked'),
(13, 1, 210433, 0, 0, 31, 0, 3, 106235, 0, 0, 'Fly to Stormheim: Grif appears at the clicked Huey');

UPDATE `quest_template_addon` SET `ScriptName`='quest_stolen_thunder' WHERE `ID`=41574;

-- Grif at the camp
DELETE FROM `npc_text` WHERE `ID`=28681;
INSERT INTO `npc_text` (`ID`, `Probability0`, `BroadcastTextID0`, `VerifiedBuild`) VALUES
(28681, 1, 107572, 0);
DELETE FROM `gossip_menu` WHERE `MenuID`=19433;
INSERT INTO `gossip_menu` (`MenuID`, `TextID`, `VerifiedBuild`) VALUES
(19433, 28681, 0);
DELETE FROM `gossip_menu_option` WHERE `MenuID`=19433;
INSERT INTO `gossip_menu_option` (`MenuID`, `OptionID`, `OptionNpc`, `OptionText`, `OptionBroadcastTextID`, `ActionMenuID`, `ActionPoiID`, `BoxCoded`, `BoxMoney`, `BoxText`, `BoxBroadcastTextID`, `VerifiedBuild`) VALUES
(19433, 0, 0, 'I''m ready to get underway.', 107575, 0, 0, 0, 0, NULL, 0, 0);
UPDATE `creature_template` SET `ScriptName`='npc_grif_wildheart_shields_rest' WHERE `entry`=104904;
UPDATE `creature_template` SET `ScriptName`='npc_stormweaver_ingrida' WHERE `entry`=105122;

-- The conversations. Grif and Prustaga at the camp are spawns (14950038, 14950039); Grif on Huey is bound by the script
DELETE FROM `conversation_template` WHERE `Id` IN (1703, 2002, 2003, 2004, 2012, 2013, 2014);
INSERT INTO `conversation_template` (`Id`, `FirstLineId`, `LastLineEndTime`, `Flags`, `ScriptName`, `VerifiedBuild`) VALUES
(2002, 4220, 4500, 0, '', 0),   -- Grif, on taking the quest: "Hop on and let's get movin'."
(2003, 4223, 9500, 0, '', 0),   -- Huey takes off: "To Shield's Rest!"
(2004, 4228, 18000, 0, '', 0),  -- over Stormheim: Brann, Prustaga, Titanstrike
(2012, 4235, 4000, 0, '', 0),   -- at the camp: "I'll introduce ye to Prustaga when yer ready."
(2013, 4238, 35000, 0, '', 0),  -- the meeting
(1703, 3672, 14000, 0, '', 0),  -- Volund's talking head: "Defiler... Thief! Coveter!"
(2014, 4245, 11000, 0, '', 0);  -- "Pipe down!" / "Enough chatter. Move!"

DELETE FROM `conversation_actors` WHERE `ConversationId` IN (1703, 2002, 2003, 2004, 2012, 2013, 2014);
INSERT INTO `conversation_actors` (`ConversationId`, `ConversationActorId`, `ConversationActorGuid`, `Idx`, `CreatureId`, `CreatureDisplayInfoId`, `NoActorObject`, `ActivePlayerObject`, `VerifiedBuild`) VALUES
(2002, 0, 6005170, 0, 0, 0, 0, 0, 0),
(2012, 0, 14950038, 0, 0, 0, 0, 0, 0),
(2013, 0, 14950038, 0, 0, 0, 0, 0, 0),
(2013, 0, 14950039, 1, 0, 0, 0, 0, 0),
(1703, 52296, 0, 0, 104956, 68866, 0, 0, 0),
(2014, 0, 14950038, 0, 0, 0, 0, 0, 0),
(2014, 0, 14950039, 1, 0, 0, 0, 0, 0);

DELETE FROM `conversation_line_template` WHERE `Id` IN (4220, 4223, 4224, 4228, 4229, 4235, 4238, 4240, 4241, 4242, 3672, 3673, 4245, 4246);
INSERT INTO `conversation_line_template` (`Id`, `StartTime`, `UiCameraID`, `ActorIdx`, `Flags`, `VerifiedBuild`) VALUES
(4220, 0, 0, 0, 0, 0),
(4223, 0, 0, 0, 0, 0),
(4224, 5000, 0, 0, 0, 0),
(4228, 0, 0, 0, 0, 0),
(4229, 11000, 0, 0, 0, 0),
(4235, 0, 0, 0, 0, 0),
(4238, 0, 0, 0, 0, 0),
(4240, 10100, 0, 0, 0, 0),
(4241, 18550, 0, 1, 0, 0),
(4242, 29550, 0, 0, 0, 0),
(3672, 0, 135, 0, 0, 0),
(3673, 11450, 135, 0, 0, 0),
(4245, 0, 0, 0, 0, 0),
(4246, 9000, 0, 1, 0, 0);

-- Stormweaver Ingrida, Keeper of the Tombs: each of her lines is a conversation of its own, cast at aggro (212250), at 70% (212251),
-- 50% (212252, estimated: LegionCore leaves it out), 35% (212253) and at her death (212254)
DELETE FROM `creature_text` WHERE `CreatureID`=105122;
DELETE FROM `conversation_template` WHERE `Id` BETWEEN 2188 AND 2192;
INSERT INTO `conversation_template` (`Id`, `FirstLineId`, `LastLineEndTime`, `Flags`, `ScriptName`, `VerifiedBuild`) VALUES
(2188, 4636, 4000, 0, '', 0), -- "You will find only death here!"
(2189, 4637, 5000, 0, '', 0), -- "Flee now, and you may yet leave with your fragile lives."
(2190, 4638, 4500, 0, '', 0), -- "So be it. Then you will rot in these halls."
(2191, 4639, 4500, 0, '', 0), -- "Fool! You do not understand the forces you tempt!"
(2192, 4640, 4000, 0, '', 0); -- "My warlord... we have... guests..."
DELETE FROM `conversation_actors` WHERE `ConversationId` BETWEEN 2188 AND 2192;
INSERT INTO `conversation_actors` (`ConversationId`, `ConversationActorId`, `ConversationActorGuid`, `Idx`, `CreatureId`, `CreatureDisplayInfoId`, `NoActorObject`, `ActivePlayerObject`, `VerifiedBuild`) VALUES
(2188, 0, 14950041, 0, 0, 0, 0, 0, 0),
(2189, 0, 14950041, 0, 0, 0, 0, 0, 0),
(2190, 0, 14950041, 0, 0, 0, 0, 0, 0),
(2191, 0, 14950041, 0, 0, 0, 0, 0, 0),
(2192, 0, 14950041, 0, 0, 0, 0, 0, 0);
DELETE FROM `conversation_line_template` WHERE `Id` BETWEEN 4636 AND 4640;
INSERT INTO `conversation_line_template` (`Id`, `StartTime`, `UiCameraID`, `ActorIdx`, `Flags`, `VerifiedBuild`) VALUES
(4636, 0, 0, 0, 0, 0),
(4637, 0, 0, 0, 0, 0),
(4638, 0, 0, 0, 0, 0),
(4639, 0, 0, 0, 0, 0),
(4640, 0, 0, 0, 0, 0);

-- Grif at the hall before the sealed door: "There, up ahead! That door's glowin'..." (line 4295; conversation 2037 by the order of
-- the conversation spells, estimated)
DELETE FROM `conversation_template` WHERE `Id`=2037;
INSERT INTO `conversation_template` (`Id`, `FirstLineId`, `LastLineEndTime`, `Flags`, `ScriptName`, `VerifiedBuild`) VALUES
(2037, 4295, 6000, 0, '', 0);
DELETE FROM `conversation_actors` WHERE `ConversationId`=2037;
INSERT INTO `conversation_actors` (`ConversationId`, `ConversationActorId`, `ConversationActorGuid`, `Idx`, `CreatureId`, `CreatureDisplayInfoId`, `NoActorObject`, `ActivePlayerObject`, `VerifiedBuild`) VALUES
(2037, 0, 14950038, 0, 0, 0, 0, 0, 0);
DELETE FROM `conversation_line_template` WHERE `Id`=4295;
INSERT INTO `conversation_line_template` (`Id`, `StartTime`, `UiCameraID`, `ActorIdx`, `Flags`, `VerifiedBuild`) VALUES
(4295, 0, 0, 0, 0, 0);

-- The two Restless Tombguards at the tomb's door hold it shut (LegionCore); the windshapers fight as the warrior's do
UPDATE `creature_template` SET `ScriptName`='npc_restless_tombguard' WHERE `entry`=106302;
UPDATE `creature_template` SET `ScriptName`='npc_spectral_windshaper' WHERE `entry`=105968;
