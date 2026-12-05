-- The Emerald Nightmare: Nythendra lies asleep in her room until the Gelatinized Decays there are dead,
-- then gets up (her script and the instance's); Malfurion speaks a talking head line after her death.
-- What happens and when is taken from a retail Normal full-clear video; the line, the camera and the
-- spells are the client's.

-- The Gelatinized Decays in her room. Six are fought in the video (five in turn by its player, from
-- the entrance to the last kill at about 2:28, a sixth still alive at 2:31). Two spots are sniffed;
-- the other four are estimated from the video, all inside the 55 yd circle of her room around
-- (1881.5, 1311.0), which the script counts. They respawn only with the instance.
DELETE FROM `creature` WHERE `guid` IN (43010000, 43010001) OR `guid` BETWEEN 1520125 AND 1520128;
INSERT INTO `creature` (`guid`, `id`, `map`, `zoneId`, `areaId`, `spawnDifficulties`, `PhaseId`, `PhaseGroup`, `modelid`, `equipment_id`, `position_x`, `position_y`, `position_z`, `orientation`, `spawntimesecs`, `wander_distance`, `currentwaypoint`, `MovementType`, `npcflag`, `unit_flags`, `unit_flags2`, `unit_flags3`, `VerifiedBuild`) VALUES
(43010000, 111004, 1520, 0, 0, '14,15,16,17', 0, 0, 0, 0, 1838.59, 1322.02, 369.506, 6.2327, 604800, 0, 0, 0, NULL, NULL, NULL, NULL, 26124), -- sniffed
(43010001, 111004, 1520, 0, 0, '14,15,16,17', 0, 0, 0, 0, 1905.55, 1335.18, 369.506, 1.5619, 604800, 0, 0, 0, NULL, NULL, NULL, NULL, 26124), -- sniffed
(1520125, 111004, 1520, 0, 0, '14,15,16,17', 0, 0, 0, 0, 1870.00, 1330.00, 369.506, 5.30, 604800, 0, 0, 0, NULL, NULL, NULL, NULL, 0), -- estimated from the video
(1520126, 111004, 1520, 0, 0, '14,15,16,17', 0, 0, 0, 0, 1885.00, 1350.00, 369.506, 4.60, 604800, 0, 0, 0, NULL, NULL, NULL, NULL, 0), -- estimated from the video
(1520127, 111004, 1520, 0, 0, '14,15,16,17', 0, 0, 0, 0, 1858.00, 1350.00, 369.506, 5.20, 604800, 0, 0, 0, NULL, NULL, NULL, NULL, 0), -- estimated from the video
(1520128, 111004, 1520, 0, 0, '14,15,16,17', 0, 0, 0, 0, 1850.00, 1305.00, 369.506, 0.20, 604800, 0, 0, 0, NULL, NULL, NULL, NULL, 0); -- estimated from the video

-- Hostile, and level 111 on Normal as in the video's tooltip (Heroic, Mythic and Raid Finder fall back
-- to the Normal row). Health stays the template's.
UPDATE `creature_template` SET `faction`=14, `ScriptName`='npc_gelatinized_decay' WHERE `entry`=111004;

DELETE FROM `creature_template_difficulty` WHERE `Entry`=111004 AND `DifficultyID`=14;
DROP TEMPORARY TABLE IF EXISTS `gelatinized_decay_difficulty`;
CREATE TEMPORARY TABLE `gelatinized_decay_difficulty` SELECT * FROM `creature_template_difficulty` WHERE `Entry`=111004 AND `DifficultyID`=0;
UPDATE `gelatinized_decay_difficulty` SET `DifficultyID`=14, `MinLevel`=111, `MaxLevel`=111, `VerifiedBuild`=0;
INSERT INTO `creature_template_difficulty` SELECT * FROM `gelatinized_decay_difficulty`;
DROP TEMPORARY TABLE `gelatinized_decay_difficulty`;

-- Unstable Decay erupts when it runs out or is dispelled (its script); the eruption hits players only.
DELETE FROM `spell_script_names` WHERE `spell_id`=221028;
INSERT INTO `spell_script_names` (`spell_id`, `ScriptName`) VALUES
(221028, 'spell_gelatinized_decay_unstable_decay');

DELETE FROM `conditions` WHERE `SourceTypeOrReferenceId`=13 AND `SourceEntry`=221029;
INSERT INTO `conditions` (`SourceTypeOrReferenceId`, `SourceGroup`, `SourceEntry`, `SourceId`, `ElseGroup`, `ConditionTypeOrReference`, `ConditionTarget`, `ConditionValue1`, `ConditionValue2`, `ConditionValue3`, `ConditionStringValue1`, `NegativeCondition`, `ErrorType`, `ErrorTextId`, `ScriptName`, `Comment`) VALUES
(13, 3, 221029, 0, 0, 32, 0, 0x10, 0, 0, '', 0, 0, 0, '', 'Unstable Decay eruption - players only');

-- Malfurion's talking head after her death: the client's line (ConversationLine 8069, broadcast text
-- 112984), his talking-head camera (UiCamera 581, Default-Malfurion-R) and his display. The ids of
-- conversations made for this raid start at 1520001.
DELETE FROM `conversation_template` WHERE `Id`=1520001;
INSERT INTO `conversation_template` (`Id`, `FirstLineId`, `LastLineEndTime`, `Flags`, `ScriptName`, `VerifiedBuild`) VALUES
(1520001, 8069, 12000, 0, '', 0);

DELETE FROM `conversation_actors` WHERE `ConversationId`=1520001;
INSERT INTO `conversation_actors` (`ConversationId`, `ConversationActorId`, `ConversationActorGuid`, `Idx`, `CreatureId`, `CreatureDisplayInfoId`, `NoActorObject`, `ActivePlayerObject`, `VerifiedBuild`) VALUES
(1520001, 0, 0, 0, 106482, 70004, 0, 0, 0); -- Malfurion Stormrage

DELETE FROM `conversation_line_template` WHERE `Id`=8069;
INSERT INTO `conversation_line_template` (`Id`, `StartTime`, `UiCameraID`, `ActorIdx`, `Flags`, `VerifiedBuild`) VALUES
(8069, 0, 581, 0, 0, 0); -- Alas, poor Nythendra! She served faithfully as Guardian of the Dream, only to be perverted into a gatekeeper of corruption.
