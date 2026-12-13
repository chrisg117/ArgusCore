-- The Heart of the Dreadscar (998): the heart is cut out with a quest click on Jagganoth's corpse, and placed on the
-- outline of the heart on the Seat of the Overlord

-- Jagganoth's corpse: the client offers a click on a dead unit only with INTERACT_WHILE_DEAD (0x80)
UPDATE `creature_template_difficulty` SET `TypeFlags`=`TypeFlags`|0x80 WHERE `Entry`=101892;
DELETE FROM `creature_loot_template` WHERE `Entry`=1522002;
DELETE FROM `npc_spellclick_spells` WHERE `npc_entry`=101892;
INSERT INTO `npc_spellclick_spells` (`npc_entry`, `spell_id`, `cast_flags`, `user_type`) VALUES
(101892, 200095, 1, 0);
DELETE FROM `conditions` WHERE `SourceTypeOrReferenceId`=18 AND `SourceGroup`=101892 AND `SourceEntry`=200095;
INSERT INTO `conditions` (`SourceTypeOrReferenceId`, `SourceGroup`, `SourceEntry`, `SourceId`, `ElseGroup`, `ConditionTypeOrReference`, `ConditionTarget`, `ConditionValue1`, `ConditionValue2`, `ConditionValue3`, `NegativeCondition`, `Comment`) VALUES
(18, 101892, 200095, 0, 0, 47, 0, 40731, 8, 0, 0, 'Jagganoth: Extracting Heart while The Heart of the Dreadscar is incomplete'),
(18, 101892, 200095, 0, 0, 2, 0, 132880, 1, 0, 1, 'Jagganoth: Extracting Heart without the Heart of the Overlord');
DELETE FROM `spell_script_names` WHERE `spell_id`=200095;
INSERT INTO `spell_script_names` (`spell_id`, `ScriptName`) VALUES
(200095, 'spell_dreadscar_extracting_heart');

-- The Heart of the Ruler (246148): the outline to click, with the Placing cast; it replaces the fork's floor altar
DELETE FROM `gameobject_template` WHERE `entry` IN (246148, 1522001);
INSERT INTO `gameobject_template` (`entry`, `type`, `displayId`, `name`, `IconName`, `castBarCaption`, `unk1`, `size`, `Data0`, `Data13`, `RequiredLevel`, `AIName`, `ScriptName`, `VerifiedBuild`) VALUES
(246148, 10, 30858, 'The Heart of the Ruler', 'questinteract', 'Placing', '', 1, 1691, 1, 0, '', 'go_seat_of_the_overlord_altar', 26972);
UPDATE `gameobject` SET `id`=246148, `position_x`=3148.45, `position_y`=1146.18, `position_z`=291.897, `orientation`=3.97992,
    `rotation0`=0, `rotation1`=0, `rotation2`=0.913380, `rotation3`=-0.407108 WHERE `guid`=15220000;
