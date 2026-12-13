-- Extracting Heart (200095): the spell script that gives the heart
DELETE FROM `spell_script_names` WHERE `spell_id`=200095;
INSERT INTO `spell_script_names` (`spell_id`, `ScriptName`) VALUES
(200095, 'spell_dreadscar_extracting_heart');
