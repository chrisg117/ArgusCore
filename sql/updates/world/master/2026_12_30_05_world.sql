-- The skip of the Broken Shore introduction: Recruiter Lee's option while The Legion Returns is in the log. Holgar Stormaxe has the same
-- for the Horde. Source: retail sniffs (12.1.7.71586); Holgar's option was seen but not used. The spell is 7.3.5's own.
--
-- lint: giver 40519 offered by the player script
UPDATE `creature_template` SET `npcflag`=`npcflag`|1, `AIName`='SmartAI' WHERE `entry` IN (107934, 4311);
DELETE FROM `creature_template_gossip` WHERE `CreatureID` IN (107934, 4311, 113873);
INSERT INTO `creature_template_gossip` (`CreatureID`, `MenuID`, `VerifiedBuild`) VALUES
(107934, 20486, 0),
(4311, 20487, 0),
(113873, 20489, 0);
DELETE FROM `npc_text` WHERE `ID`=7502003;
INSERT INTO `npc_text` (`ID`, `Probability0`, `BroadcastTextID0`, `VerifiedBuild`) VALUES
(7502003, 1, 123134, 0);
DELETE FROM `gossip_menu` WHERE `MenuID`=20487;
INSERT INTO `gossip_menu` (`MenuID`, `TextID`, `VerifiedBuild`) VALUES
(20487, 7502003, 0);
DELETE FROM `gossip_menu_option` WHERE `MenuID` IN (20486, 20487);
INSERT INTO `gossip_menu_option` (`MenuID`, `OptionID`, `OptionNpc`, `OptionText`, `OptionBroadcastTextID`, `ActionMenuID`, `ActionPoiID`, `BoxCoded`, `BoxMoney`, `BoxText`, `BoxBroadcastTextID`, `VerifiedBuild`) VALUES
(20486, 0, 0, 'I''ve heard this tale before... <Skip the Legion introductory quests and begin your journey in Dalaran.>', 123132, 0, 0, 0, 0, 'Are you sure you want to skip the Broken Shore introduction? \nThis quest can be reacquired from Archivist Elysiana in Dalaran City in the Broken Isles.', 123133, 0),
(20487, 0, 0, 'I''ve heard this tale before... <Skip the Legion introductory quests and begin your journey in Dalaran.>', 123132, 0, 0, 0, 0, 'Are you sure you want to skip the Broken Shore introduction? \nThis quest can be reacquired from Archivist Elysiana in Dalaran City in the Broken Isles.', 123133, 0);
DELETE FROM `conditions` WHERE `SourceTypeOrReferenceId`=15 AND `SourceGroup` IN (20486, 20487);
INSERT INTO `conditions` (`SourceTypeOrReferenceId`, `SourceGroup`, `SourceEntry`, `SourceId`, `ElseGroup`, `ConditionTypeOrReference`, `ConditionTarget`, `ConditionValue1`, `ConditionValue2`, `ConditionValue3`, `NegativeCondition`, `Comment`) VALUES
(15, 20486, 0, 0, 0, 47, 0, 40519, 10, 0, 0, 'Skip the introduction: The Legion Returns in the log'),
(15, 20487, 0, 0, 0, 47, 0, 43926, 10, 0, 0, 'Skip the introduction: The Legion Returns in the log');
DELETE FROM `smart_scripts` WHERE `entryorguid` IN (107934, 4311) AND `source_type`=0;
INSERT INTO `smart_scripts` (`entryorguid`, `source_type`, `id`, `link`, `event_type`, `event_phase_mask`, `event_chance`, `event_flags`, `event_param1`, `event_param2`, `action_type`, `action_param1`, `target_type`, `comment`) VALUES
(107934, 0, 0, 1, 62, 0, 100, 0, 20486, 0, 72, 0, 7, 'Recruiter Lee - On gossip skip the introduction - Close gossip'),
(107934, 0, 1, 0, 61, 0, 100, 0, 0, 0, 85, 227951, 7, 'Recruiter Lee - Linked - Player: cast Skip Broken Shore Introduction'),
(4311, 0, 0, 1, 62, 0, 100, 0, 20487, 0, 72, 0, 7, 'Holgar Stormaxe - On gossip skip the introduction - Close gossip'),
(4311, 0, 1, 0, 61, 0, 100, 0, 0, 0, 85, 227951, 7, 'Holgar Stormaxe - Linked - Player: cast Skip Broken Shore Introduction');
DELETE FROM `spell_script_names` WHERE `spell_id`=227951;
INSERT INTO `spell_script_names` (`spell_id`, `ScriptName`) VALUES
(227951, 'spell_skip_broken_shore_introduction');

-- Archivist Elysiana in Dalaran. Her tales are not built, so she only greets: the one option our data has is hidden
UPDATE `creature_template` SET `faction`=2007, `npcflag`=`npcflag`|1 WHERE `entry`=113873;
DELETE FROM `creature` WHERE `guid`=12209141;
INSERT INTO `creature` (`guid`, `id`, `map`, `zoneId`, `areaId`, `spawnDifficulties`, `PhaseId`, `PhaseGroup`, `modelid`, `equipment_id`, `position_x`, `position_y`, `position_z`, `orientation`, `spawntimesecs`, `wander_distance`, `currentwaypoint`, `MovementType`, `VerifiedBuild`) VALUES
(12209141, 113873, 1220, 7502, 7502, '0', 0, 0, 0, 1, -864.1094, 4624.1740, 749.7243, 6.2036, 300, 0, 0, 0, 0); -- Archivist Elysiana
DELETE FROM `creature_addon` WHERE `guid`=12209141;
INSERT INTO `creature_addon` (`guid`, `PathId`, `mount`, `StandState`, `AnimTier`, `SheathState`, `emote`, `auras`) VALUES
(12209141, 0, 0, 0, 0, 1, 0, '');
DELETE FROM `gossip_menu_option` WHERE `MenuID`=20489;
