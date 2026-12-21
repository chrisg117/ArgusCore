-- Thunder of the Titans (scenario 1068), the Beast Mastery hunter's Shield's Rest, after Warlord Volund falls: Prustaga turns on
-- Grif and the hunter, takes Titanstrike and leaves through a portal; the Image of Mimiron powers a teleportation pad, and the pad
-- ends the scenario and takes the hunter to Mimiron in Ulduar (map 1579), who ends Stolen Thunder (41574).
-- Sources: the client's DB2 data (conversation spells 211046 and 211097, ConversationLine.db2's chains and speakers by the broadcast
-- texts; 211121 Teleporting sends the last step's event 50632 and triggers 211120, the teleport into dungeon 1251); LegionCore 7.3.5's
-- world database of 2020-04-25 (github.com/dufernst/LegionCore-7.3.5, GPL 2.0): the portal and the pad and where they appear, the
-- conversations' line times and speakers, 211120's place in Ulduar, Mimiron's place there.
-- Changed from LegionCore: the pad casts 211121, which sends the step's event, where LegionCore's casts 211120 and sends the event
-- from the Image's script. Whom Thunderous Crash stuns is estimated (Grif): no source has its targets.

DELETE FROM `gameobject_template` WHERE `entry` IN (249736, 249741);
INSERT INTO `gameobject_template` (`entry`, `type`, `displayId`, `name`, `IconName`, `castBarCaption`, `unk1`, `size`, `Data0`, `Data1`, `Data2`, `Data3`, `Data4`, `Data5`, `Data6`, `Data7`, `Data8`, `Data9`, `Data10`, `Data11`, `Data12`, `Data13`, `Data14`, `Data15`, `Data16`, `Data17`, `Data18`, `Data19`, `Data20`, `Data21`, `Data22`, `Data23`, `Data24`, `Data25`, `Data26`, `Data27`, `Data28`, `Data29`, `Data30`, `Data31`, `Data32`, `Data33`, `RequiredLevel`, `AIName`, `ScriptName`, `StringId`, `VerifiedBuild`) VALUES
(249736, 5, 9020, 'Portal', '', '', '', 1, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, '', '', NULL, 0),
(249741, 10, 8632, 'Teleportation Pad', 'questinteract', '', '', 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 211121, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, '', '', NULL, 0);

-- Thunderous Crash: Prustaga stuns Grif as she takes Titanstrike
DELETE FROM `conditions` WHERE `SourceTypeOrReferenceId`=13 AND `SourceEntry`=211083;
INSERT INTO `conditions` (`SourceTypeOrReferenceId`, `SourceGroup`, `SourceEntry`, `SourceId`, `ElseGroup`, `ConditionTypeOrReference`, `ConditionTarget`, `ConditionValue1`, `ConditionValue2`, `ConditionValue3`, `NegativeCondition`, `Comment`) VALUES
(13, 1, 211083, 0, 0, 31, 0, 3, 104904, 0, 0, 'Thunderous Crash - Grif Wildheart');

-- The pad's way to Ulduar (LegionCore)
DELETE FROM `spell_target_position` WHERE `ID`=211120;
INSERT INTO `spell_target_position` (`ID`, `EffectIndex`, `OrderIndex`, `MapID`, `PositionX`, `PositionY`, `PositionZ`, `Orientation`, `VerifiedBuild`) VALUES
(211120, 0, 0, 1579, 2340.76, 2575.42, 419.28, 6.26748, 0);
DELETE FROM `spell_script_names` WHERE `spell_id`=211120;
INSERT INTO `spell_script_names` (`spell_id`, `ScriptName`) VALUES (211120, 'spell_hunter_teleporting_to_ulduar');

-- The conversations: 2070 Grif (spawn 14950038) and Prustaga (14950039); 2071 the Image of Mimiron, summoned, put in by the script
DELETE FROM `conversation_template` WHERE `Id` IN (2070, 2071);
INSERT INTO `conversation_template` (`Id`, `FirstLineId`, `LastLineEndTime`, `Flags`, `ScriptName`, `VerifiedBuild`) VALUES
(2070, 4392, 27000, 0, '', 0),
(2071, 4397, 20000, 0, '', 0);
DELETE FROM `conversation_actors` WHERE `ConversationId` IN (2070, 2071);
INSERT INTO `conversation_actors` (`ConversationId`, `ConversationActorId`, `ConversationActorGuid`, `Idx`, `CreatureId`, `CreatureDisplayInfoId`, `NoActorObject`, `ActivePlayerObject`, `VerifiedBuild`) VALUES
(2070, 0, 14950038, 0, 0, 0, 0, 0, 0),
(2070, 0, 14950039, 1, 0, 0, 0, 0, 0);
DELETE FROM `conversation_line_template` WHERE `Id` IN (4392, 4393, 4394, 4397, 4398);
INSERT INTO `conversation_line_template` (`Id`, `StartTime`, `UiCameraID`, `ActorIdx`, `Flags`, `VerifiedBuild`) VALUES
(4392, 0, 0, 0, 0, 0),     -- Grif: That wasn't so bad! Okay, $n, grab Titanstrike so we can get out of here.
(4393, 9650, 0, 1, 0, 0),  -- Prustaga: You've played your part. Now I shall play mine!
(4394, 19000, 0, 1, 0, 0), -- Prustaga: The heart of this weapon will infuse me with the might of the titans. ...
(4397, 0, 0, 0, 0, 0),     -- Image of Mimiron: Not good, not good at all! You should both join me in my workshop in Ulduar at once. ...
(4398, 11600, 0, 0, 0, 0); -- Image of Mimiron: Oh, this is fortunate! Titanstrike's power has energized this teleportation pad. ...

-- Mimiron in his workshop in Ulduar, for the end of Stolen Thunder (LegionCore's spawn, outside its phase 6547)
DELETE FROM `creature` WHERE `guid`=14950070;
INSERT INTO `creature` (`guid`, `id`, `map`, `zoneId`, `areaId`, `spawnDifficulties`, `PhaseId`, `PhaseGroup`, `modelid`, `equipment_id`, `position_x`, `position_y`, `position_z`, `orientation`, `spawntimesecs`, `wander_distance`, `currentwaypoint`, `MovementType`, `npcflag`, `unit_flags`, `unit_flags2`, `unit_flags3`, `VerifiedBuild`) VALUES
(14950070, 106558, 1579, 0, 0, '12', 0, 0, 0, 0, 2778.02, 2549.33, 364.397, 5.89838, 86400, 0, 0, 0, NULL, NULL, NULL, NULL, 0);
UPDATE `creature_template_difficulty` SET `MinLevel`=110, `MaxLevel`=110, `LevelScalingMin`=98, `LevelScalingMax`=110
WHERE `DifficultyID`=0 AND `Entry`=106558;
