-- Rebuilding the Council (40823): Ritssyn lies dead in the pit where the warlock was chained, at the reference spot, while
-- the quest is in the log; a Soulstone click brings him back for the objective, and he takes the quest in there
DELETE FROM `phase_area` WHERE `AreaId`=7875 AND `PhaseId`=6931;
INSERT INTO `phase_area` (`AreaId`, `PhaseId`, `Comment`) VALUES
(7875, 6931, 'Dreadscar Rift: Rebuilding the Council, Ritssyn in the pit');

DELETE FROM `conditions` WHERE `SourceTypeOrReferenceId`=26 AND `SourceGroup`=6931 AND `SourceEntry`=7875;
DELETE FROM `conditions` WHERE `SourceTypeOrReferenceId`=26 AND `SourceGroup`=6100 AND `SourceEntry`=7875 AND `ConditionValue1`=40823;
DELETE FROM `conditions` WHERE `SourceTypeOrReferenceId`=18 AND `SourceGroup`=101921 AND `SourceEntry`=201060;
INSERT INTO `conditions` (`SourceTypeOrReferenceId`, `SourceGroup`, `SourceEntry`, `SourceId`, `ElseGroup`, `ConditionTypeOrReference`, `ConditionTarget`, `ConditionValue1`, `ConditionValue2`, `ConditionValue3`, `NegativeCondition`, `Comment`) VALUES
(26, 6931, 7875, 0, 0, 47, 0, 40823, 10, 0, 0, 'Ritssyn in the pit while Rebuilding the Council is in the log'),
(26, 6100, 7875, 0, 0, 47, 0, 40823, 10, 0, 1, 'Ritssyn is not by his soul flame while he lies in the pit'),
(18, 101921, 201060, 0, 0, 47, 0, 40823, 8, 0, 0, 'Soulstone on Ritssyn while Rebuilding the Council is incomplete');

DELETE FROM `npc_spellclick_spells` WHERE `npc_entry`=101921 AND `spell_id`=201060;
INSERT INTO `npc_spellclick_spells` (`npc_entry`, `spell_id`, `cast_flags`, `user_type`) VALUES
(101921, 201060, 1, 0);

DELETE FROM `creature` WHERE `guid`=11070004;
INSERT INTO `creature` (`guid`, `id`, `map`, `zoneId`, `areaId`, `spawnDifficulties`, `PhaseId`, `PhaseGroup`, `position_x`, `position_y`, `position_z`, `orientation`, `spawntimesecs`, `npcflag`, `ScriptName`, `VerifiedBuild`) VALUES
(11070004, 101921, 1107, 7875, 7875, '0', 6931, 0, 2992.06, 1148.89, 209.768, 2.36028, 300, 16777218, 'npc_ritssyn_in_the_pit', 0);
DELETE FROM `creature_addon` WHERE `guid`=11070004;
INSERT INTO `creature_addon` (`guid`, `StandState`) VALUES (11070004, 7);

DELETE FROM `creature_text` WHERE `CreatureID`=101921 AND `GroupID` IN (10, 11, 12);
INSERT INTO `creature_text` (`CreatureID`, `GroupID`, `ID`, `Text`, `Type`, `Language`, `Probability`, `Emote`, `Duration`, `Sound`, `BroadcastTextId`, `TextRange`, `comment`) VALUES
(101921, 10, 0, 'I... live!', 12, 0, 100, 0, 0, 63885, 104292, 0, 'Ritssyn Flamescowl - revived'),
(101921, 11, 0, 'It seems not even a pit lord can keep you down, warlock!', 12, 0, 100, 1, 0, 63886, 104293, 0, 'Ritssyn Flamescowl - revived'),
(101921, 12, 0, 'But what of the rest of the council?', 12, 0, 100, 6, 0, 63887, 104294, 0, 'Ritssyn Flamescowl - revived');
