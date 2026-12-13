-- Rebuilding the Council (40823): the click on Ritssyn's body is instant (spell_warlock_soulstone_ritssyn)
DELETE FROM `spell_script_names` WHERE `spell_id`=201060 AND `ScriptName`='spell_warlock_soulstone_ritssyn';
INSERT INTO `spell_script_names` (`spell_id`, `ScriptName`) VALUES (201060, 'spell_warlock_soulstone_ritssyn');
