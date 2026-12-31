-- The Violet Hold in The Dreadlord's Prize (41036): the Mark of the Guardian shows its orb above the Forge, not on the mage
DELETE FROM `spell_script_names` WHERE `spell_id`=203363 AND `ScriptName`='spell_mark_of_the_guardian_lift';
INSERT INTO `spell_script_names` (`spell_id`, `ScriptName`) VALUES
(203363, 'spell_mark_of_the_guardian_lift');

-- What lifts the mage (102915) is unseen: display 27823, as in a retail sniff (12.1.7.71586), never the rabbit 328
UPDATE `creature_template_model` SET `Probability`=0 WHERE `CreatureID`=102915 AND `CreatureDisplayID`=328;

-- Kathra'natir is out of sight for a moment where his Blink ends, not for the second before
DELETE FROM `spell_script_names` WHERE `spell_id`=207645 AND `ScriptName`='spell_kathranatir_blink_teleport';
INSERT INTO `spell_script_names` (`spell_id`, `ScriptName`) VALUES
(207645, 'spell_kathranatir_blink_teleport');
