-- Hunter Dalaran opening: the Force Specialization spells of the Weapons of Legend choice switch the hunter
-- to the chosen spec, and the people of the opening stand at Legion levels instead of TDB's level 1.
DELETE FROM `spell_script_names` WHERE `ScriptName`='spell_hunter_force_specialization';
INSERT INTO `spell_script_names` (`spell_id`,`ScriptName`) VALUES
(211232,'spell_hunter_force_specialization'),
(211233,'spell_hunter_force_specialization'),
(211234,'spell_hunter_force_specialization');

-- Snowfeather, Courier Larkspur, Grif Wildheart (Dalaran and Krasus' Landing), Emmarel Shadewarden
UPDATE `creature_template_difficulty` SET `MinLevel`=110, `MaxLevel`=110, `LevelScalingMin`=98, `LevelScalingMax`=110
WHERE `DifficultyID`=0 AND `Entry` IN (100786,100171,100810,104381,102478);
