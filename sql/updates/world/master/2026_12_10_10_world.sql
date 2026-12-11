-- Finding the Scepter at Caer Darrow, from the client's own texts (the user's run, 2026-12-10):
-- Braelyn Firehand stands with Jergosh; they talk as the warlock comes (115699, 115700), Jergosh sees something is
-- wrong (115701) and both fight. Calydus's own gossip replaces the fork's: "Calydus is here to help!" (115703) and
-- "<Tell Calydus about the ritual and the Scepter.>" (115704); he answers 115705, then 115708.
UPDATE `creature_template_difficulty` SET `MinLevel`=110, `MaxLevel`=110, `LevelScalingMin`=98, `LevelScalingMax`=110 WHERE `Entry`=109605 AND `DifficultyID`=0;

DELETE FROM `creature` WHERE `guid`=10000208;
INSERT INTO `creature` (`guid`, `id`, `map`, `zoneId`, `areaId`, `spawnDifficulties`, `PhaseId`, `PhaseGroup`, `modelid`, `equipment_id`, `position_x`, `position_y`, `position_z`, `orientation`, `spawntimesecs`, `wander_distance`, `currentwaypoint`, `MovementType`, `npcflag`, `unit_flags`, `unit_flags2`, `unit_flags3`, `VerifiedBuild`) VALUES
(10000208, 109605, 0, 0, 0, '0', 0, 0, 0, 0, 1239.25, -2591.50, 90.80, 3.00, 120, 0, 0, 0, NULL, NULL, NULL, NULL, 0); -- Braelyn Firehand at Jergosh's side

DELETE FROM `conditions` WHERE `SourceTypeOrReferenceId`=32 AND `SourceGroup`=3 AND `SourceEntry`=109605;
INSERT INTO `conditions` (`SourceTypeOrReferenceId`, `SourceGroup`, `SourceEntry`, `SourceId`, `ElseGroup`, `ConditionTypeOrReference`, `ConditionTarget`, `ConditionValue1`, `ConditionValue2`, `ConditionValue3`, `NegativeCondition`, `ErrorType`, `ErrorTextId`, `ScriptName`, `Comment`) VALUES
(32, 3, 109605, 0, 0, 47, 0, 43100, 8, 0, 0, 0, 0, '', 'Braelyn Firehand (Caer Darrow): Finding the Scepter incomplete');

DELETE FROM `creature_text` WHERE (`CreatureID`=109608 AND `GroupID`=1) OR (`CreatureID`=109605 AND `GroupID`=0) OR (`CreatureID`=109698 AND `GroupID`=1);
INSERT INTO `creature_text` (`CreatureID`, `GroupID`, `ID`, `Text`, `Type`, `Language`, `Probability`, `Emote`, `Duration`, `Sound`, `SoundPlayType`, `BroadcastTextId`, `TextRange`, `comment`) VALUES
(109608, 1, 0, 'Hmmph! Wait... something is wrong!', 12, 0, 100, 0, 0, 0, 0, 115701, 0, 'Jergosh the Invoker - sees the warlock'),
(109605, 0, 0, 'Not worth the effort, dear! Let them rot in their crypt. The fires of the Legion will come for them soon enough.', 12, 0, 100, 0, 0, 0, 0, 115700, 0, 'Braelyn Firehand - answers Jergosh'),
(109698, 1, 0, 'Gul''dan will use Scepter, Eye, and Book to make portals bigger and stronger. Many, many demons pour through! Friend not want that, I think.', 12, 0, 100, 0, 0, 0, 0, 115705, 0, 'Calydus (Caer Darrow) - told of the ritual and the Scepter');

DELETE FROM `npc_text` WHERE `ID`=10000001;
INSERT INTO `npc_text` (`ID`, `Probability0`, `BroadcastTextID0`, `VerifiedBuild`) VALUES
(10000001, 1, 115703, 0);
DELETE FROM `gossip_menu` WHERE `MenuID`=10000001;
INSERT INTO `gossip_menu` (`MenuID`, `TextID`, `VerifiedBuild`) VALUES
(10000001, 10000001, 0);
DELETE FROM `gossip_menu_option` WHERE `MenuID`=10000001;
INSERT INTO `gossip_menu_option` (`MenuID`, `OptionID`, `OptionNpc`, `OptionText`, `OptionBroadcastTextID`, `ActionMenuID`, `ActionPoiID`, `BoxCoded`, `BoxMoney`, `BoxText`, `BoxBroadcastTextID`, `VerifiedBuild`) VALUES
(10000001, 0, 0, '<Tell Calydus about the ritual and the Scepter.>', 115704, 0, 0, 0, 0, NULL, 0, 0);
DELETE FROM `creature_template_gossip` WHERE `CreatureID`=109698;
INSERT INTO `creature_template_gossip` (`CreatureID`, `MenuID`, `VerifiedBuild`) VALUES
(109698, 10000001, 0);
