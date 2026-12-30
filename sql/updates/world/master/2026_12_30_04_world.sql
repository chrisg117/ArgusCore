-- The death knight in Dalaran: Duke Lankral's guard on Krasus' Landing, the Lich King's words on taking The Call To War (40714) and
-- the weapon choice of A Pact of Necessity (40715). Source: a retail sniff (12.1.7.71586); the texts are in the 7.3.5 data, but for
-- the choice's own, which is the sniff's. Blood and Unholy stay out of the choice until their quests exist.
--
-- lint: giver 40714 200023, cast by the Dalaran aura 224240
UPDATE `creature` SET `position_x`=-840.5833, `position_y`=4271.512, `position_z`=746.3439, `orientation`=1.701271, `equipment_id`=1 WHERE `guid`=12204150;
UPDATE `creature_template` SET `faction`=2050 WHERE `entry` IN (101441, 102403);
DELETE FROM `creature_equip_template` WHERE `CreatureID` IN (93471, 101441);
INSERT INTO `creature_equip_template` (`CreatureID`, `ID`, `ItemID1`, `ItemID2`, `ItemID3`, `VerifiedBuild`) VALUES
(93471, 1, 49886, 0, 0, 0),
(93471, 2, 50221, 0, 0, 0),
(93471, 3, 65663, 0, 0, 0),
(93471, 4, 72243, 0, 0, 0),
(93471, 5, 117049, 0, 0, 0),
(101441, 1, 28125, 0, 0, 0);

DELETE FROM `creature` WHERE `guid` BETWEEN 12209126 AND 12209140;
INSERT INTO `creature` (`guid`, `id`, `map`, `zoneId`, `areaId`, `spawnDifficulties`, `PhaseId`, `PhaseGroup`, `modelid`, `equipment_id`, `position_x`, `position_y`, `position_z`, `orientation`, `spawntimesecs`, `wander_distance`, `currentwaypoint`, `MovementType`, `VerifiedBuild`) VALUES
(12209126, 102403, 1220, 7502, 7505, '0', 0, 0, 0, 0, -846.1805, 4269.4710, 746.3509, 1.1090, 300, 0, 0, 0, 0), -- Zeomus
(12209127, 93471, 1220, 7502, 7505, '0', 0, 0, 0, 1, -840.7674, 4302.2275, 754.9986, 4.7480, 300, 0, 0, 0, 0), -- Knight of the Ebon Blade, in the air
(12209128, 93471, 1220, 7502, 7505, '0', 0, 0, 0, 2, -840.6753, 4296.2134, 746.3661, 5.4806, 300, 0, 0, 0, 0), -- Knight of the Ebon Blade
(12209129, 93471, 1220, 7502, 7505, '0', 0, 0, 0, 5, -843.8195, 4293.4165, 746.3661, 5.4806, 300, 0, 0, 0, 0), -- Knight of the Ebon Blade
(12209130, 93471, 1220, 7502, 7505, '0', 0, 0, 0, 2, -839.4462, 4292.3213, 746.3661, 5.4806, 300, 0, 0, 0, 0), -- Knight of the Ebon Blade
(12209131, 93471, 1220, 7502, 7505, '0', 0, 0, 0, 1, -853.0122, 4295.0290, 746.3663, 5.6197, 300, 0, 0, 0, 0), -- Knight of the Ebon Blade
(12209132, 93471, 1220, 7502, 7505, '0', 0, 0, 0, 1, -842.5903, 4289.5225, 746.3661, 5.4806, 300, 0, 0, 0, 0), -- Knight of the Ebon Blade
(12209133, 93471, 1220, 7502, 7505, '0', 0, 0, 0, 2, -847.0312, 4290.3125, 746.3649, 5.4806, 300, 0, 0, 0, 0), -- Knight of the Ebon Blade
(12209134, 93471, 1220, 7502, 7505, '0', 0, 0, 0, 2, -845.8021, 4286.4204, 746.3649, 5.4806, 300, 0, 0, 0, 0), -- Knight of the Ebon Blade
(12209135, 93471, 1220, 7502, 7505, '0', 0, 0, 0, 5, -850.2500, 4287.1875, 746.3647, 5.4806, 300, 0, 0, 0, 0), -- Knight of the Ebon Blade
(12209136, 93471, 1220, 7502, 7505, '0', 0, 0, 0, 1, -849.0208, 4283.2925, 746.3647, 5.4806, 300, 0, 0, 0, 0), -- Knight of the Ebon Blade
(12209137, 93471, 1220, 7502, 7505, '0', 0, 0, 0, 1, -853.2222, 4284.3228, 746.3654, 5.4806, 300, 0, 0, 0, 0), -- Knight of the Ebon Blade
(12209138, 93471, 1220, 7502, 7505, '0', 0, 0, 0, 3, -859.1736, 4286.2420, 752.9184, 6.1947, 300, 0, 0, 0, 0), -- Knight of the Ebon Blade, in the air
(12209139, 93471, 1220, 7502, 7505, '0', 0, 0, 0, 4, -851.9930, 4280.4287, 746.3654, 5.4806, 300, 0, 0, 0, 0), -- Knight of the Ebon Blade
(12209140, 93471, 1220, 7502, 7505, '0', 0, 0, 0, 3, -856.8316, 4266.3940, 762.7183, 0.0000, 300, 0, 0, 2, 0); -- Knight of the Ebon Blade, circling
DELETE FROM `creature_addon` WHERE `guid` BETWEEN 12209126 AND 12209140;
INSERT INTO `creature_addon` (`guid`, `PathId`, `mount`, `StandState`, `AnimTier`, `SheathState`, `emote`, `auras`) VALUES
(12209126, 0, 0, 0, 0, 1, 0, ''),
(12209127, 0, 26303, 0, 0, 1, 0, ''),
(12209128, 0, 0, 0, 0, 1, 0, ''),
(12209129, 0, 0, 0, 0, 1, 0, ''),
(12209130, 0, 0, 0, 0, 1, 0, ''),
(12209131, 0, 26303, 0, 0, 1, 0, ''),
(12209132, 0, 0, 0, 0, 1, 0, ''),
(12209133, 0, 0, 0, 0, 1, 0, ''),
(12209134, 0, 0, 0, 0, 1, 0, ''),
(12209135, 0, 0, 0, 0, 1, 0, ''),
(12209136, 0, 0, 0, 0, 1, 0, ''),
(12209137, 0, 0, 0, 0, 1, 0, ''),
(12209138, 0, 26303, 0, 0, 1, 0, ''),
(12209139, 0, 0, 0, 0, 1, 0, ''),
(12209140, 122091400, 26303, 0, 0, 1, 0, '');
-- CREATURE_STATIC_FLAG_FLOATING: three of the mounted knights are in the air
DELETE FROM `creature_static_flags_override` WHERE `SpawnId` BETWEEN 12209126 AND 12209140;
INSERT INTO `creature_static_flags_override` (`SpawnId`, `DifficultyId`, `StaticFlags1`) VALUES
(12209127, 0, 536870912),
(12209138, 0, 536870912),
(12209140, 0, 536870912);
-- A lap in 23.4 seconds
DELETE FROM `waypoint_path` WHERE `PathId`=122091400;
INSERT INTO `waypoint_path` (`PathId`, `MoveType`, `Flags`, `Velocity`, `Comment`) VALUES
(122091400, 1, 2, 8, 'Knight of the Ebon Blade - circles over Krasus'' Landing');
DELETE FROM `waypoint_path_node` WHERE `PathId`=122091400;
INSERT INTO `waypoint_path_node` (`PathId`, `NodeId`, `PositionX`, `PositionY`, `PositionZ`, `Orientation`, `Delay`) VALUES
(122091400, 0, -856.8316, 4266.3940, 762.7183, NULL, 0),
(122091400, 1, -846.7121, 4260.5107, 762.7183, NULL, 0),
(122091400, 2, -835.1114, 4258.9478, 762.7183, NULL, 0),
(122091400, 3, -823.7958, 4261.9434, 762.7183, NULL, 0),
(122091400, 4, -814.4878, 4269.0415, 762.7183, NULL, 0),
(122091400, 5, -808.6046, 4279.1606, 762.7183, NULL, 0),
(122091400, 6, -807.0418, 4290.7610, 762.7183, NULL, 0),
(122091400, 7, -810.0373, 4302.0770, 762.7183, NULL, 0),
(122091400, 8, -817.1351, 4311.3853, 762.7183, NULL, 0),
(122091400, 9, -827.2546, 4317.2680, 762.7183, NULL, 0),
(122091400, 10, -838.8552, 4318.8310, 762.7183, NULL, 0),
(122091400, 11, -850.1709, 4315.8354, 762.7183, NULL, 0),
(122091400, 12, -859.4788, 4308.7380, 762.7183, NULL, 0),
(122091400, 13, -865.3621, 4298.6180, 762.7183, NULL, 0),
(122091400, 14, -866.9249, 4287.0176, 762.7183, NULL, 0),
(122091400, 15, -863.9294, 4275.7020, 762.7183, NULL, 0);

DELETE FROM `conditions` WHERE `SourceTypeOrReferenceId`=32 AND `SourceGroup`=3 AND `SourceEntry` IN (93471, 102403);
INSERT INTO `conditions` (`SourceTypeOrReferenceId`, `SourceGroup`, `SourceEntry`, `SourceId`, `ElseGroup`, `ConditionTypeOrReference`, `ConditionTarget`, `ConditionValue1`, `ConditionValue2`, `ConditionValue3`, `NegativeCondition`, `Comment`) VALUES
(32, 3, 93471, 0, 0, 15, 0, 32, 0, 0, 0, 'Knight of the Ebon Blade (Krasus'' Landing): death knights only'),
(32, 3, 102403, 0, 0, 15, 0, 32, 0, 0, 0, 'Zeomus (Krasus'' Landing): death knights only');

-- 200226 plays conversation 745, "Destiny calls to you"
UPDATE `quest_template_addon` SET `SourceSpellID`=200226 WHERE `ID`=40714;
DELETE FROM `conversation_template` WHERE `Id`=745;
INSERT INTO `conversation_template` (`Id`, `FirstLineId`, `LastLineEndTime`, `Flags`, `ScriptName`, `VerifiedBuild`) VALUES
(745, 1774, 10065, 0, '', 0);
DELETE FROM `conversation_actors` WHERE `ConversationId`=745;
INSERT INTO `conversation_actors` (`ConversationId`, `ConversationActorId`, `ConversationActorGuid`, `Idx`, `CreatureId`, `CreatureDisplayInfoId`, `NoActorObject`, `ActivePlayerObject`, `VerifiedBuild`) VALUES
(745, 48432, 0, 0, 99456, 64011, 1, 0, 0);
DELETE FROM `conversation_line_template` WHERE `Id`=1774;
INSERT INTO `conversation_line_template` (`Id`, `StartTime`, `UiCameraID`, `ActorIdx`, `Flags`, `VerifiedBuild`) VALUES
(1774, 0, 270, 0, 0, 0);

-- Lankral's own menu in place of the fork's; the weapon can be picked again until the hand-in
DELETE FROM `npc_text` WHERE `ID`=7502002;
INSERT INTO `npc_text` (`ID`, `Probability0`, `BroadcastTextID0`, `VerifiedBuild`) VALUES
(7502002, 1, 103822, 0);
DELETE FROM `gossip_menu` WHERE `MenuID` IN (7502002, 19169);
INSERT INTO `gossip_menu` (`MenuID`, `TextID`, `VerifiedBuild`) VALUES
(19169, 7502002, 0);
DELETE FROM `gossip_menu_option` WHERE `MenuID` IN (7502002, 19169);
INSERT INTO `gossip_menu_option` (`MenuID`, `OptionID`, `OptionNpc`, `OptionText`, `OptionBroadcastTextID`, `ActionMenuID`, `ActionPoiID`, `BoxCoded`, `BoxMoney`, `BoxText`, `BoxBroadcastTextID`, `VerifiedBuild`) VALUES
(19169, 0, 0, 'I''ve changed my mind. Let me pick a different artifact.', 103823, 0, 0, 0, 0, NULL, 0, 0);
UPDATE `creature_template_gossip` SET `MenuID`=19169 WHERE `CreatureID`=101441;
DELETE FROM `conditions` WHERE `SourceTypeOrReferenceId`=15 AND `SourceGroup` IN (7502002, 19169);
INSERT INTO `conditions` (`SourceTypeOrReferenceId`, `SourceGroup`, `SourceEntry`, `SourceId`, `ElseGroup`, `ConditionTypeOrReference`, `ConditionTarget`, `ConditionValue1`, `ConditionValue2`, `ConditionValue3`, `NegativeCondition`, `Comment`) VALUES
(15, 19169, 0, 0, 0, 47, 0, 40715, 10, 0, 0, 'Pick a different artifact: A Pact of Necessity in the log');
UPDATE `smart_scripts` SET `event_param1`=19169 WHERE `entryorguid`=101441 AND `source_type`=0 AND `event_type`=62 AND `event_param1`=7502002;

DELETE FROM `playerchoice_response` WHERE `ChoiceId`=253;
INSERT INTO `playerchoice_response` (`ChoiceId`, `ResponseId`, `Index`, `ChoiceArtFileId`, `Header`, `Answer`, `Description`, `Confirmation`, `VerifiedBuild`) VALUES
(253, 542, 0, 1390098, 'Frost', 'Select', 'The legendary Frostmourne, even four years after its destruction within Icecrown Citadel, remains one of the most infamous weapons in all of Azeroth.\n\nWith a bit of necromantic power, the broken shards could be reforged into a set of runeblades that have the potential to be as powerful as their predecessor, if not surpass it entirely.', 'CONFIRM_ARTIFACT_CHOICE', 0);
DELETE FROM `playerchoice_response_reward` WHERE `ChoiceId`=253;
INSERT INTO `playerchoice_response_reward` (`ChoiceId`, `ResponseId`, `VerifiedBuild`) VALUES
(253, 542, 0);
DELETE FROM `playerchoice_response_reward_item` WHERE `ChoiceId`=253;
INSERT INTO `playerchoice_response_reward_item` (`ChoiceId`, `ResponseId`, `Index`, `ItemId`, `BonusListIDs`, `Quantity`, `VerifiedBuild`) VALUES
(253, 542, 0, 128292, '', 1, 0);

-- The gate of The Call of Icecrown goes when its owner does
UPDATE `creature_template` SET `ScriptName`='npc_dk_the_call_of_icecrown_death_gate' WHERE `entry`=95854;
