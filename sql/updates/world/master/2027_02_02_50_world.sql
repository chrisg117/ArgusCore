-- The Battle for Broken Shore: a player is told of gaining For the Alliance! (broadcast text 115911)
DELETE FROM `spell_script_names` WHERE `ScriptName`='spell_broken_shore_for_the_alliance';
INSERT INTO `spell_script_names` (`spell_id`, `ScriptName`) VALUES
(185265, 'spell_broken_shore_for_the_alliance');
