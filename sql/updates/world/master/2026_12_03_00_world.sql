-- Emerald Nightmare: Cenarius (104636, encounter 1877), Normal: templates, text, spell and
-- area trigger scripts, conditions. The spawns follow in their own file once the room is read.

-- Templates: scripts; energy bars (unit_class 4) where a DBM-keyed cast costs 100 energy
UPDATE `creature_template` SET `unit_class` = 4, `ScriptName` = 'boss_cenarius' WHERE `entry` = 104636;
UPDATE `creature_template` SET `ScriptName` = 'npc_cenarius_malfurion' WHERE `entry` = 106482;
UPDATE `creature_template` SET `ScriptName` = 'npc_cenarius_nightmare_seed' WHERE `entry` IN (106895, 106427, 106898, 106899);
UPDATE `creature_template` SET `ScriptName` = 'npc_cenarius_corrupted_wisp' WHERE `entry` = 106304;
UPDATE `creature_template` SET `unit_class` = 4, `ScriptName` = 'npc_cenarius_nightmare_ancient' WHERE `entry` = 105468;
UPDATE `creature_template` SET `unit_class` = 4, `ScriptName` = 'npc_cenarius_rotten_drake' WHERE `entry` = 105494;
UPDATE `creature_template` SET `ScriptName` = 'npc_cenarius_twisted_sister' WHERE `entry` = 105495;
UPDATE `creature_template` SET `ScriptName` = 'npc_cenarius_wisp' WHERE `entry` = 106659;
UPDATE `creature_template` SET `ScriptName` = 'npc_cenarius_cleansed_ancient' WHERE `entry` = 106667;
UPDATE `creature_template` SET `ScriptName` = 'npc_cenarius_emerald_drake' WHERE `entry` = 106809;
UPDATE `creature_template` SET `ScriptName` = 'npc_cenarius_redeemed_sister' WHERE `entry` = 106831;
UPDATE `creature_template` SET `ScriptName` = 'npc_cenarius_bramble_swarm' WHERE `entry` = 106167;
UPDATE `creature_template` SET `ScriptName` = 'npc_cenarius_entangling_roots' WHERE `entry` = 108040;

-- The level-1 entries (seeds, cleansed egg, wisps, swarm, roots, breath target) get level 110
UPDATE `creature_template_difficulty` SET `MinLevel` = 110, `MaxLevel` = 110
WHERE `Entry` IN (106895, 106427, 106898, 108424, 106899, 106659, 106167, 108040, 106562) AND `DifficultyID` = 0;

-- Yells: client broadcast text only (type 14 yell, 41 raid boss emote)
DELETE FROM `creature_text` WHERE `CreatureID` IN (104636, 106482);
INSERT INTO `creature_text` (`CreatureID`, `GroupID`, `ID`, `Text`, `Type`, `Language`, `Probability`, `Emote`, `Duration`, `Sound`, `SoundPlayType`, `BroadcastTextId`, `TextRange`, `comment`) VALUES
(104636, 0, 0, 'The impurity must be cleansed!', 14, 0, 100, 0, 0, 58873, 0, 109533, 3, 'Cenarius - Aggro'),
(104636, 1, 0, 'Come forth and fight for the Dream!', 14, 0, 17, 0, 0, 58859, 0, 109518, 3, 'Cenarius - Forces of Nightmare'),
(104636, 1, 1, 'Allies! To my side!', 14, 0, 17, 0, 0, 58860, 0, 109519, 3, 'Cenarius - Forces of Nightmare'),
(104636, 1, 2, 'Nature will rise against you!', 14, 0, 17, 0, 0, 58861, 0, 109520, 3, 'Cenarius - Forces of Nightmare'),
(104636, 1, 3, 'We must strike back at the Nightmare!', 14, 0, 17, 0, 0, 58862, 0, 109521, 3, 'Cenarius - Forces of Nightmare'),
(104636, 1, 4, 'Attack the corruptors!', 14, 0, 16, 0, 0, 58863, 0, 109522, 3, 'Cenarius - Forces of Nightmare'),
(104636, 1, 5, 'The battle is joined!', 14, 0, 16, 0, 0, 58864, 0, 109523, 3, 'Cenarius - Forces of Nightmare'),
(104636, 2, 0, '|TInterface\\Icons\\sha_spell_shadow_shadesofdarkness_nightmare:20|t%s begins to cast |cFFFF0000|Hspell:212726|h[Forces of Nightmare]|h|r!', 41, 0, 100, 0, 0, 0, 0, 111382, 3, 'Cenarius - Forces of Nightmare emote'),
(104636, 3, 0, 'Seeds of life, purge the wicked from this grove!', 14, 0, 100, 0, 0, 58866, 0, 109525, 3, 'Cenarius - Wisps cleansed'),
(104636, 4, 0, 'Noble ancient, stomp out the stain of their evil!', 14, 0, 100, 0, 0, 58865, 0, 109524, 3, 'Cenarius - Ancient cleansed'),
(104636, 5, 0, 'Champion of the Dream, strike with wing and claw!', 14, 0, 100, 0, 0, 58867, 0, 109526, 3, 'Cenarius - Drake cleansed'),
(104636, 6, 0, 'Beloved daughter, restore my strength!', 14, 0, 100, 0, 0, 58868, 0, 109527, 3, 'Cenarius - Sister cleansed'),
(104636, 7, 0, 'Sacred vines, entangle the corrupted!', 14, 0, 100, 0, 0, 58869, 0, 109528, 3, 'Cenarius - Nightmare Brambles'),
(104636, 8, 0, 'Deceiver! You corrupt the servants of the Dream!', 14, 0, 25, 0, 0, 58886, 0, 109549, 3, 'Cenarius - Malfurion cleanses'),
(104636, 8, 1, 'Filth! Defiler!', 14, 0, 25, 0, 0, 58887, 0, 109550, 3, 'Cenarius - Malfurion cleanses'),
(104636, 8, 2, 'What wickedness is this, Malfurion?', 14, 0, 25, 0, 0, 58888, 0, 109551, 3, 'Cenarius - Malfurion cleanses'),
(104636, 8, 3, 'Villains! You poison the children of the Dream!', 14, 0, 25, 0, 0, 58889, 0, 109552, 3, 'Cenarius - Malfurion cleanses'),
(104636, 9, 0, 'Yes, father! I will not fail you!', 14, 0, 100, 0, 0, 58885, 0, 109547, 3, 'Cenarius - Phase 2'),
(104636, 10, 0, 'Die, corrupter!', 14, 0, 25, 0, 0, 58870, 0, 109529, 3, 'Cenarius - Killed a player'),
(104636, 10, 1, 'The Dream must endure!', 14, 0, 25, 0, 0, 69974, 0, 109530, 3, 'Cenarius - Killed a player'),
(104636, 10, 2, 'Your death fortifies the Dream!', 14, 0, 25, 0, 0, 58871, 0, 109531, 3, 'Cenarius - Killed a player'),
(104636, 10, 3, 'Your Nightmare ends here!', 14, 0, 25, 0, 0, 58872, 0, 109532, 3, 'Cenarius - Killed a player'),
(104636, 11, 0, 'And so the Dream is preserved!', 14, 0, 50, 0, 0, 58874, 0, 109534, 3, 'Cenarius - Wipe'),
(104636, 11, 1, 'I mourn your deaths, but I could not let the Nightmare win.', 14, 0, 50, 0, 0, 58875, 0, 109535, 3, 'Cenarius - Wipe'),
(104636, 12, 0, 'Father! I have... failed you...', 14, 0, 100, 0, 0, 58876, 0, 109536, 3, 'Cenarius - Death'),
(104636, 13, 0, 'Thero''shan... how... could you?', 14, 0, 100, 0, 0, 58877, 0, 109537, 3, 'Cenarius - Death 2'),
(106482, 0, 0, 'Cenarius! It breaks my heart to see my shan''do twisted and torn this way. If we can subdue him, I will do everything in my power to purge the vile touch of Xavius from his spirit.', 14, 0, 100, 0, 0, 69638, 0, 109557, 3, 'Malfurion - Players arrive'),
(106482, 1, 0, 'Yes, Cenarius! We are here to save you!', 14, 0, 100, 0, 0, 58896, 0, 109560, 3, 'Malfurion - Aggro'),
(106482, 2, 0, 'I have purified one of them! They fight for us now!', 14, 0, 25, 0, 0, 58890, 0, 109553, 3, 'Malfurion - Cleansing Ground'),
(106482, 2, 1, 'Let the Nightmare be cleansed!', 14, 0, 25, 0, 0, 58891, 0, 109554, 3, 'Malfurion - Cleansing Ground'),
(106482, 2, 2, 'I will not lose you, shan''do!', 14, 0, 25, 0, 0, 58892, 0, 109555, 3, 'Malfurion - Cleansing Ground'),
(106482, 2, 3, 'Master, we fight to save them! To save you!', 14, 0, 25, 0, 0, 58893, 0, 109556, 3, 'Malfurion - Cleansing Ground'),
(106482, 3, 0, 'Hold your weapons! He begins to see the truth!', 14, 0, 100, 0, 0, 58897, 0, 109561, 3, 'Malfurion - Phase 2'),
(106482, 4, 0, 'It is done! Cenarius is beaten, but my great teacher lives. Now I must focus all of my strength to cleanse him.', 14, 0, 100, 0, 0, 58899, 0, 109563, 3, 'Malfurion - Outro 1'),
(106482, 5, 0, 'Xavius waits ahead in the Rift of Aln, the true heart of the Nightmare. Would that I could fight at your side, heroes, but... to this place, I cannot go.', 14, 0, 100, 0, 0, 58900, 0, 109564, 3, 'Malfurion - Outro 2'),
(106482, 6, 0, 'My bond with the Emerald Dream gives me great power... but it also makes me vulnerable to the rift''s darkness. I have peered inside it and know this to be true. Should I step within, I would be lost... just as Cenarius was.', 14, 0, 100, 0, 0, 69640, 0, 109565, 3, 'Malfurion - Outro 3');

-- Spell scripts
DELETE FROM `spell_script_names` WHERE `ScriptName` IN ('spell_cenarius_dread_thorns', 'spell_cenarius_desiccating_stomp', 'spell_cenarius_rotten_breath_pick', 'spell_cenarius_rotten_breath', 'spell_cenarius_scorned_touch', 'spell_cenarius_scorned_touch_spread', 'spell_cenarius_spear_of_nightmares');
INSERT INTO `spell_script_names` (`spell_id`, `ScriptName`) VALUES
(210340, 'spell_cenarius_dread_thorns'),
(211073, 'spell_cenarius_desiccating_stomp'),
(211189, 'spell_cenarius_rotten_breath_pick'),
(211192, 'spell_cenarius_rotten_breath'),
(211471, 'spell_cenarius_scorned_touch'),
(211472, 'spell_cenarius_scorned_touch_spread'),
(214529, 'spell_cenarius_spear_of_nightmares');

-- Entry-area targets hit every unit in range without a condition on this core
DELETE FROM `conditions` WHERE `SourceTypeOrReferenceId` = 13 AND `SourceEntry` IN (212630, 211878, 212639, 214454, 214505, 217368);
INSERT INTO `conditions` (`SourceTypeOrReferenceId`, `SourceGroup`, `SourceEntry`, `SourceId`, `ElseGroup`, `ConditionTypeOrReference`, `ConditionTarget`, `ConditionValue1`, `ConditionValue2`, `ConditionValue3`, `NegativeCondition`, `ErrorType`, `ErrorTextId`, `ScriptName`, `Comment`) VALUES
(13, 1, 212630, 0, 0, 31, 0, 3, 106895, 0, 0, 0, 0, '', 'Cleansing Ground - Tormented Souls'),
(13, 1, 212630, 0, 1, 31, 0, 3, 106427, 0, 0, 0, 0, '', 'Cleansing Ground - Nightmare Sapling'),
(13, 1, 212630, 0, 2, 31, 0, 3, 106898, 0, 0, 0, 0, '', 'Cleansing Ground - Corrupted Emerald Egg'),
(13, 1, 212630, 0, 3, 31, 0, 3, 106899, 0, 0, 0, 0, '', 'Cleansing Ground - Corrupted Nature'),
(13, 2, 211878, 0, 0, 31, 0, 4, 0, 0, 0, 0, 0, '', 'Cleansing Detonate - players only'),
(13, 2, 212639, 0, 0, 31, 0, 4, 0, 0, 0, 0, 0, '', 'Cleansed Ground - players only'),
(13, 1, 214454, 0, 0, 31, 0, 3, 106482, 0, 0, 0, 0, '', 'Entangling Nightmares - Malfurion'),
(13, 3, 214505, 0, 0, 31, 0, 3, 106482, 0, 0, 0, 0, '', 'Entangling Nightmares - Malfurion'),
(13, 1, 217368, 0, 0, 31, 0, 4, 0, 0, 0, 0, 0, '', 'Overwhelming Nightmare - players only');

-- Area triggers: the client ids carry no shape in 7.3.5's data, so shapes and decals are
-- calibrate values. Bramble patches and wisp patches keep their own life after their
-- creator is gone (ActionSetFlags 0x800 DontDespawnWithCreator); 8801 and 6895 are
-- attached to their caster (Flags 0x4). 152014 is the custom Spear of Nightmares void zone.
DELETE FROM `areatrigger_template` WHERE (`Id` IN (6766, 8801, 7013, 6928, 6895) AND `IsCustom` = 0) OR (`Id` = 152014 AND `IsCustom` = 1);
INSERT INTO `areatrigger_template` (`Id`, `IsCustom`, `Flags`, `ActionSetId`, `ActionSetFlags`, `VerifiedBuild`) VALUES
(6766, 0, 0, 0, 0x800, 0),
(8801, 0, 0, 0, 0, 0),
(7013, 0, 0, 0, 0, 0),
(6928, 0, 0, 0, 0x800, 0),
(6895, 0, 0, 0, 0, 0),
(152014, 1, 0, 0, 0, 0);

DELETE FROM `areatrigger_create_properties` WHERE (`Id` IN (6766, 8801, 7013, 6928, 6895) AND `IsCustom` = 0) OR (`Id` = 152014 AND `IsCustom` = 1);
INSERT INTO `areatrigger_create_properties` (`Id`, `IsCustom`, `AreaTriggerId`, `IsAreatriggerCustom`, `Flags`, `Shape`, `ShapeData0`, `ShapeData1`, `DecalPropertiesId`, `ScriptName`, `VerifiedBuild`) VALUES
(6766, 0, 6766, 0, 0, 0, 2.5, 2.5, 31, 'at_cenarius_bramble_patch', 0),
(8801, 0, 8801, 0, 4, 0, 20, 20, 0, 'at_cenarius_dread_thorns', 0),
(7013, 0, 7013, 0, 0, 0, 12, 12, 24, 'at_cenarius_cleansed_ground', 0),
(6928, 0, 6928, 0, 0, 0, 8, 8, 24, 'at_cenarius_cleansed_ground', 0),
(6895, 0, 6895, 0, 4, 0, 8, 8, 0, 'at_cenarius_replenishing_roots', 0),
(152014, 1, 152014, 1, 0, 0, 4, 4, 20, 'at_cenarius_spear_zone', 0);
