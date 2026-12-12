-- Ritual Ruination, ruining the ritual as the recording uG0AT8FnkDM has it (42:50-43:46): the Scepter's altar is what is
-- used, no Legion Portal stands by it, and Calydus's portal opens down the path once the ritual is ruined.

-- The altar: the quest's own clickable Legion Altar at its own size, in the place of the plain one
DELETE FROM `gameobject_template` WHERE `entry`=252046;
INSERT INTO `gameobject_template` (`entry`, `type`, `displayId`, `name`, `IconName`, `size`, `Data3`, `Data13`, `ScriptName`, `VerifiedBuild`) VALUES
(252046, 10, 27636, 'Legion Altar', 'questinteract', 0.5, 3000, 1, 'go_ritual_ruination_altar', 0);
DELETE FROM `gameobject_template_addon` WHERE `entry`=252046;
INSERT INTO `gameobject_template_addon` (`entry`, `faction`, `flags`) VALUES
(252046, 0, 32);
UPDATE `gameobject` SET `id`=252046 WHERE `guid`=12205003;
UPDATE `creature` SET `position_z`=83.79 WHERE `guid`=12205006;

-- The Legion Portal goes, with the two ways to ruin the ritual through it
DELETE FROM `gameobject` WHERE `guid`=12205004;
UPDATE `gameobject_template` SET `ScriptName`='', `Data0`=93 WHERE `entry`=251763;
DELETE FROM `spell_script_names` WHERE `spell_id`=196586 AND `ScriptName`='spell_warlock_dimensional_rift_ritual';

-- 110476 Demonic Portal, the way out (219705 credits the escape and takes the player to Dalaran), on the quest's own marker.
-- No nameplate, like 110800
UPDATE `creature_template` SET `npcflag`=16777216 WHERE `entry`=110476;
UPDATE `creature_template_difficulty` SET `TypeFlags`=`TypeFlags`|0x00100000 WHERE `Entry`=110476 AND `DifficultyID`=0;
DELETE FROM `npc_spellclick_spells` WHERE `npc_entry`=110476;
INSERT INTO `npc_spellclick_spells` (`npc_entry`, `spell_id`, `cast_flags`, `user_type`) VALUES
(110476, 219705, 1, 0);
DELETE FROM `creature` WHERE `guid`=12205038;
INSERT INTO `creature` (`guid`, `id`, `map`, `zoneId`, `areaId`, `spawnDifficulties`, `PhaseId`, `PhaseGroup`, `modelid`, `equipment_id`, `position_x`, `position_y`, `position_z`, `orientation`, `spawntimesecs`, `wander_distance`, `currentwaypoint`, `MovementType`, `VerifiedBuild`) VALUES
(12205038, 110476, 1220, 0, 0, '0', 0, 0, 0, 0, -693.00, 2647.00, 78.50, 5.360, 120, 0, 0, 0, 0);

DELETE FROM `conditions` WHERE (`SourceTypeOrReferenceId`=32 AND ((`SourceGroup`=5 AND `SourceEntry` IN (251763, 251770, 252046)) OR (`SourceGroup`=3 AND `SourceEntry`=110476))) OR (`SourceTypeOrReferenceId`=18 AND `SourceGroup`=110476);
INSERT INTO `conditions` (`SourceTypeOrReferenceId`, `SourceGroup`, `SourceEntry`, `SourceId`, `ElseGroup`, `ConditionTypeOrReference`, `ConditionTarget`, `ConditionValue1`, `ConditionValue2`, `ConditionValue3`, `NegativeCondition`, `ErrorType`, `ErrorTextId`, `ScriptName`, `Comment`) VALUES
(32, 5, 252046, 0, 0, 47, 0, 43254, 8, 0, 0, 0, 0, '', 'Legion Altar (the ritual): Ritual Ruination incomplete'),
(32, 3, 110476, 0, 0, 47, 0, 43254, 8, 0, 0, 0, 0, '', 'Demonic Portal (the escape): Ritual Ruination incomplete'),
(32, 3, 110476, 0, 0, 48, 0, 285269, 0, 1, 0, 0, 0, '', 'Demonic Portal (the escape): the ritual is ruined'),
(18, 110476, 219705, 0, 0, 47, 0, 43254, 8, 0, 0, 0, 0, '', 'Demonic Portal (the escape): Ritual Ruination incomplete'),
(18, 110476, 219705, 0, 0, 48, 0, 285269, 0, 1, 0, 0, 0, '', 'Demonic Portal (the escape): the ritual is ruined');

-- Calydus calls from his portal: heard by the player he calls, at any distance
DELETE FROM `creature_text` WHERE `CreatureID`=109838 AND `GroupID`=0;
INSERT INTO `creature_text` (`CreatureID`, `GroupID`, `ID`, `Text`, `Type`, `Language`, `Probability`, `Emote`, `Duration`, `Sound`, `SoundPlayType`, `BroadcastTextId`, `TextRange`, `comment`) VALUES
(109838, 0, 0, 'Quick, quick, through my portal! Flee!', 12, 0, 100, 0, 0, 0, 0, 118551, 5, 'Calydus - through my portal');
