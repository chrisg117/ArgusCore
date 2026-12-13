-- The Path of the Dreadscar (40824): the Ritssyn who walks up to the Command Map is another of his entries, the warlock's
-- own summon, at the hall's level
UPDATE `creature_template` SET `ScriptName`='npc_ritssyn_leads_to_the_command_map' WHERE `entry`=106622;
UPDATE `creature_template_difficulty` SET `MinLevel`=110, `MaxLevel`=110, `LevelScalingMin`=98, `LevelScalingMax`=110 WHERE `Entry`=106622 AND `DifficultyID`=0;
