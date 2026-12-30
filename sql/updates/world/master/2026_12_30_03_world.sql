-- The mage opens the Hall of the Guardian: The Champion's Return (41114), Unlocked Potential (41125), The Great Akazamzarak (41112),
-- The Only Way to Travel (41113), The Tirisgarde Reborn (41124) and A Conjuror's Duty (41141), with Akazamzarak's show in Dalaran and the
-- people of the hall before and after its opening.
-- Sources: a retail sniff (12.1.7.71586) of one player for places, words, times and phases; the client's DB2 data and the quest rows for
-- the rest. Retail no longer has 41125: its place in the chain is the 7.3.5 data's.
-- lint: texts pending 41125: none in the sniff

-- The quests
DELETE FROM `quest_template_addon` WHERE `ID` IN (41114, 41125, 41112, 41113, 41124, 41141);
INSERT INTO `quest_template_addon` (`ID`, `AllowableClasses`, `PrevQuestID`, `ScriptName`) VALUES
(41114, 128, 42011, 'quest_mage_hall_opening'),
(41125, 128, 41114, 'quest_mage_hall_opening'),
(41112, 128, 41125, 'quest_mage_hall_opening'),
(41113, 128, 41112, 'quest_mage_hall_opening'),
(41124, 128, 41113, 'quest_mage_hall_opening'),
(41141, 128, 41124, 'quest_mage_hall_opening');
DELETE FROM `creature_queststarter` WHERE `quest` IN (41114, 41125, 41112, 41113, 41124, 41141);
INSERT INTO `creature_queststarter` (`id`, `quest`, `VerifiedBuild`) VALUES
(105081, 41114, 0),
(102700, 41125, 0),
(102700, 41112, 0),
(103092, 41113, 0),
(102700, 41124, 0),
(103092, 41141, 0);
DELETE FROM `quest_offer_reward` WHERE `ID` IN (41114, 41112, 41113, 41124, 41141);
INSERT INTO `quest_offer_reward` (`ID`, `RewardText`, `VerifiedBuild`) VALUES
(41114, 'You learn quickly, $n. \n\nI think Kathra''natir will rue the day he made you his enemy.', 0),
(41112, 'You could say you''ve got my attention, pal!\n\nSo you''re looking to hire me on full-time, eh? Well if the future payoffs are anything like this, I''d say you''ve got yourself a deal.', 0),
(41113, 'I understand he may be unconventional, but I think this goblin is exactly what we''ll need to quickly get this new Tirisgarde up to snuff for the task at hand.\n\nI''ve already sent word to many talented mages who can help. They await transportation to the Hall, where they can begin their new purpose.\n\nShall we?', 0),
(41124, 'So you''re a Conjuror now, huh? Fan-cy!\n\nWe''ve got a good start with this Tirisgarde thing here, but I think we should keep up the recruiting if we actually plan on invading demon-town.\n\nFortunately for you, nobody negotiates contracts like a goblin!', 0),
(41141, 'Alright, then! I can get started recruiting, and you can get to taking the fight to the demons!\n\nYeah, I know I''m letting you take the easy job, but hey, what are friends for?', 0);

-- What they say
DELETE FROM `creature_text` WHERE `CreatureID` IN (103092, 103120) OR (`CreatureID`=102700 AND `GroupID` BETWEEN 3 AND 12);
INSERT INTO `creature_text` (`CreatureID`, `GroupID`, `ID`, `Text`, `Type`, `Language`, `Probability`, `Emote`, `Duration`, `Sound`, `BroadcastTextId`, `TextRange`, `comment`) VALUES
(103092, 0, 0, 'Step right up! Behold the amazing magical talents of the Great Akazamzarak!', 12, 0, 100, 22, 0, 61692, 105635, 0, 'Akazamzarak: patter'),
(103092, 0, 1, 'Gather ''round and witness mystical wonders like you''ve never seen before!', 12, 0, 100, 1, 0, 61693, 105636, 0, 'Akazamzarak: patter'),
(103092, 0, 2, 'Let''s keep the show moving! The Great Akazamzarak appreciates your coin!', 12, 0, 100, 5, 0, 61694, 105637, 0, 'Akazamzarak: patter'),
(103092, 0, 3, 'Ladies and gentlemen, feast your eyes on these feats of prestidigitation!', 12, 0, 100, 1, 0, 61695, 105638, 0, 'Akazamzarak: patter'),
(103092, 1, 0, 'Gaze in astonishment as I produce a rabbit from this ordinary hat!', 12, 0, 100, 0, 0, 61700, 105639, 0, 'Akazamzarak: the rabbit'),
(103092, 2, 0, 'Thank you, thank you. Your tips are appreciated.', 12, 0, 100, 0, 0, 61701, 105640, 0, 'Akazamzarak: the rabbit is out'),
(103092, 3, 0, 'And now for my next trick! As you can see, there''s nothing up my sleeve...', 12, 0, 100, 0, 0, 61702, 105641, 0, 'Akazamzarak: the sleeve'),
(103092, 4, 0, 'And... bam!', 12, 0, 100, 0, 0, 61703, 105642, 0, 'Akazamzarak: the sleeve, done'),
(103092, 5, 0, 'Okay, for this trick I''ll need a volunteer.', 12, 0, 100, 1, 0, 61704, 105644, 0, 'Akazamzarak: the card'),
(103092, 6, 0, 'Pick a card, any card...', 12, 0, 100, 0, 0, 61705, 105645, 0, 'Akazamzarak: the card, 6 s later'),
(103092, 7, 0, 'Hey! Not that card! Give it back!', 12, 0, 100, 61, 0, 61706, 105647, 0, 'Akazamzarak: the card, given back'),
(103092, 8, 0, 'Now that''s what I call a tip!', 12, 0, 100, 5, 0, 61696, 105667, 0, 'Akazamzarak: the tip'),
(103092, 9, 0, 'Show''s over, folks! Go on, scram!', 12, 0, 100, 1, 0, 61697, 105668, 0, 'Akazamzarak: the show is over'),
(103092, 10, 0, 'Alright, let''s see if I can get a portal through those wards you''re talkin'' about.', 12, 0, 100, 1, 0, 61698, 105963, 0, 'Akazamzarak: The Only Way to Travel taken'),
(103092, 11, 0, 'Piece o'' cake! See ya on the other side!', 12, 0, 100, 1, 0, 61699, 105964, 0, 'Akazamzarak: the portal is there'),
(103092, 12, 0, 'No sweat, chum! I''ll get your mages here in a jiffy!', 12, 0, 100, 0, 0, 61739, 105823, 0, 'Akazamzarak: the hall, asked for portals'),
(103092, 13, 0, 'Portals are good to go, boss! Now if ya don''t mind, I''m gonna check out the digs here...', 12, 0, 100, 0, 0, 61741, 105892, 0, 'Akazamzarak: the hall, the portals are there'),
(103120, 0, 0, 'Wow! A golden Dr. Boom!', 12, 0, 100, 5, 0, 0, 105646, 0, 'Dalaran Citizen: the card'),
(102700, 3, 0, 'Alright Akazamzarak, you have the locations. Do you think you can manage the portals?', 12, 0, 100, 0, 0, 61738, 105822, 0, 'Meryl Felstorm: The Only Way to Travel handed in'),
(102700, 4, 0, 'Mages of Azeroth! I have summoned you here because we face a threat to the future of the world itself!', 12, 0, 100, 0, 0, 61740, 105824, 0, 'Meryl Felstorm: speech'),
(102700, 5, 0, 'The dreadlord Kathra''natir has escaped into the Twisting Nether, carrying with him the secrets of the Council of Tirisfal.', 12, 0, 100, 0, 0, 61742, 105825, 0, 'Meryl Felstorm: speech'),
(102700, 6, 0, 'We must hunt him down in the Twisting Nether. Only then will we know his knowledge cannot be used against us.', 12, 0, 100, 0, 0, 61743, 105826, 0, 'Meryl Felstorm: speech'),
(102700, 7, 0, 'To this end, I hereby reform the Tirisgarde. Will you join us and take up arms against the Legion?', 12, 0, 100, 0, 0, 61744, 105827, 0, 'Meryl Felstorm: speech'),
(102700, 8, 0, 'It is done, then.', 12, 0, 100, 1, 0, 61745, 105828, 0, 'Meryl Felstorm: speech'),
(102700, 9, 0, 'Very well. Here, in presence of many of Azeroth''s greatest mages, it is my honor to dub you $n, Conjuror of the Tirisgarde.', 12, 0, 100, 1, 0, 61746, 105829, 0, 'Meryl Felstorm: The Tirisgarde Reborn taken'),
(102700, 10, 0, 'This ancient title symbolizes the awesome responsibility borne by the Tirisgarde. May you carry it with honor.', 12, 0, 100, 1, 0, 61747, 105830, 0, 'Meryl Felstorm: the title'),
(102700, 11, 0, 'It is time to meet with our new goblin ally in the War Room. You can begin planning your next steps there.', 12, 0, 100, 0, 0, 61748, 105831, 0, 'Meryl Felstorm: the title, credit'),
(102700, 12, 0, 'I have some personal business to attend to...', 12, 0, 100, 0, 0, 61749, 105993, 0, 'Meryl Felstorm: she goes');

-- Who is where when. The scenes are the mage's own; the people they leave behind come when a scene is over
DELETE FROM `phase_area` WHERE `PhaseId` IN (5896, 5895, 5897, 5907, 5918, 5922, 5917, 5921, 6949);
INSERT INTO `phase_area` (`AreaId`, `PhaseId`, `Comment`) VALUES
(7502, 5896, 'See The Great Akazamzarak''s show in Dalaran'),
(7502, 5895, 'See The Great Akazamzarak after the show in Dalaran'),
(7502, 5897, 'See the Portal to the Hall of the Guardian in Dalaran'),
(7879, 5907, 'See the brooms, tomes and first people in the Hall of the Guardian'),
(7879, 5918, 'See Meryl Felstorm before the mages come'),
(7879, 5922, 'See The Great Akazamzarak at the forge'),
(7879, 5917, 'See Meryl Felstorm and the mages after her speech'),
(7879, 5921, 'See the people of the opened Hall of the Guardian'),
(7879, 6949, 'See Meryl Felstorm and Alodi at the forge');
DELETE FROM `conditions` WHERE `SourceTypeOrReferenceId`=26 AND `SourceGroup` IN (5896, 5895, 5897, 5907, 5918, 5922, 5917, 5921, 6949);
INSERT INTO `conditions` (`SourceTypeOrReferenceId`, `SourceGroup`, `SourceEntry`, `SourceId`, `ElseGroup`, `ConditionTypeOrReference`, `ConditionTarget`, `ConditionValue1`, `ConditionValue2`, `ConditionValue3`, `NegativeCondition`, `ScriptName`, `Comment`) VALUES
(26, 5896, 7502, 0, 0, 47, 0, 41112, 66, 0, 1, '', 'The Great Akazamzarak not done'),
(26, 5895, 7502, 0, 0, 47, 0, 41112, 66, 0, 0, '', 'The Great Akazamzarak done'),
(26, 5895, 7502, 0, 0, 47, 0, 41113, 1, 0, 0, 'condition_mage_scene_over', 'The Only Way to Travel not taken, and no scene of the mage is running'),
(26, 5897, 7502, 0, 0, 47, 0, 41113, 74, 0, 0, 'condition_mage_scene_over', 'The Only Way to Travel taken, and no scene of the mage is running'),
(26, 5907, 7879, 0, 0, 47, 0, 41114, 1, 0, 1, '', 'The Champion''s Return taken'),
(26, 5918, 7879, 0, 0, 47, 0, 41114, 1, 0, 1, '', 'The Champion''s Return taken'),
(26, 5918, 7879, 0, 0, 47, 0, 41113, 64, 0, 1, '', 'The Only Way to Travel not handed in'),
(26, 5922, 7879, 0, 0, 47, 0, 41113, 10, 0, 0, '', 'The Only Way to Travel in the log'),
(26, 5917, 7879, 0, 0, 47, 0, 41113, 64, 0, 0, '', 'The Only Way to Travel handed in'),
(26, 5917, 7879, 0, 0, 47, 0, 41124, 9, 0, 0, 'condition_mage_scene_over', 'The Tirisgarde Reborn not done, and no scene of the mage is running'),
(26, 5921, 7879, 0, 0, 47, 0, 41124, 66, 0, 0, 'condition_mage_scene_over', 'The Tirisgarde Reborn done, and no scene of the mage is running'),
(26, 6949, 7879, 0, 0, 47, 0, 41114, 1, 0, 0, '', 'The Champion''s Return not taken'),
(26, 6949, 7879, 0, 1, 47, 0, 41141, 64, 0, 0, '', 'A Conjuror''s Duty handed in');
-- The portal among the ruins of the hall gives way to the one at its entrance
DELETE FROM `conditions` WHERE `SourceTypeOrReferenceId`=26 AND `SourceGroup`=5985 AND `ConditionTypeOrReference`=47;
INSERT INTO `conditions` (`SourceTypeOrReferenceId`, `SourceGroup`, `SourceEntry`, `SourceId`, `ElseGroup`, `ConditionTypeOrReference`, `ConditionTarget`, `ConditionValue1`, `ConditionValue2`, `ConditionValue3`, `NegativeCondition`, `Comment`) VALUES
(26, 5985, 7879, 0, 0, 47, 0, 41114, 1, 0, 0, 'Portal to Dalaran in the Hall of the Guardian: The Champion''s Return not taken');

-- The people
UPDATE `creature_template_difficulty` SET `MinLevel`=110, `MaxLevel`=110, `LevelScalingMin`=98, `LevelScalingMax`=110 WHERE `DifficultyID`=0 AND `Entry` IN (98695, 103033, 103092, 103098, 103116, 103118, 103119, 103120, 103153, 103161, 103163, 103164, 103165, 103166, 103167, 103169, 103170, 103187, 103189, 103191, 103192, 103380, 103397, 103402, 103404, 107452, 107482, 108515, 109642, 110624, 112062, 112069, 112081, 112082, 112083, 112084, 112085, 112086, 112087, 112088, 112163, 112164, 112165, 112166, 112169, 112422, 112440, 113556, 113932, 116613, 116971);
UPDATE `creature_template` SET `faction`=35 WHERE `entry` IN (112164, 112165); -- 2110 is hostile to players
UPDATE `creature_template` SET `unit_flags`=`unit_flags`|768 WHERE `entry` IN (103092, 112163, 112164, 112165, 112166, 103163, 103164, 103165, 103166, 103167, 103170, 107482, 108515, 109642, 103161, 113556, 113932, 116613, 98695, 112169, 103187, 103189, 103191, 103192, 112062, 112069, 112081, 112082, 112083, 112084, 112085, 112086, 112087, 112088, 112422);
UPDATE `creature_template` SET `unit_flags`=`unit_flags`|33554432 WHERE `entry` IN (112169, 103187, 103189, 103191, 103192); -- portals nobody can select
UPDATE `creature_template` SET `npcflag`=3 WHERE `entry` IN (107452, 108515, 110624, 112440);
UPDATE `creature_template` SET `npcflag`=1 WHERE `entry`=107482;
UPDATE `creature_template` SET `npcflag`=137438953472 WHERE `entry`=98695; -- the map opens missions and the zone choice, as Command Map 102589 does
UPDATE `creature_template` SET `faction`=7, `unit_flags`=131072, `ScriptName`='npc_training_dummy' WHERE `entry` IN (103397, 103402, 103404);
DELETE FROM `creature_template_gossip` WHERE `CreatureID` IN (107452, 107482, 108515, 110624, 112440);
INSERT INTO `creature_template_gossip` (`CreatureID`, `MenuID`, `VerifiedBuild`) VALUES
(107452, 19716, 0),
(107482, 19772, 0),
(108515, 19904, 0),
(110624, 20086, 0),
(112440, 20362, 0);
DELETE FROM `creature_equip_template` WHERE `CreatureID` IN (107452, 107482, 108515, 112164, 112165, 112166);
INSERT INTO `creature_equip_template` (`CreatureID`, `ID`, `ItemID1`, `ItemID2`, `ItemID3`, `VerifiedBuild`) VALUES
(107452, 1, 0, 12868, 0, 0),
(107482, 1, 28456, 0, 0, 0),
(108515, 1, 1728, 0, 0, 0),
(112164, 1, 35781, 0, 0, 0),
(112165, 1, 28456, 0, 0, 0),
(112166, 1, 1728, 0, 0, 0);
UPDATE `creature` SET `zoneId`=7879, `areaId`=7879, `PhaseId`=6949 WHERE `guid` IN (15130001, 15130002); -- Meryl and Alodi by the forge
DELETE FROM `creature` WHERE `guid` BETWEEN 12209120 AND 12209125 OR `guid` BETWEEN 15130003 AND 15130080;
INSERT INTO `creature` (`guid`, `id`, `map`, `zoneId`, `areaId`, `spawnDifficulties`, `PhaseId`, `PhaseGroup`, `modelid`, `equipment_id`, `position_x`, `position_y`, `position_z`, `orientation`, `spawntimesecs`, `wander_distance`, `currentwaypoint`, `MovementType`, `ScriptName`) VALUES
(12209120, 103092, 1220, 7502, 7595, '0', 5896, 0, 0, 0, -933.6736, 4475.3716, 736.2452, 0.48936, 300, 0, 0, 0, 'npc_akazamzarak_show'), -- The Great Akazamzarak, on his stairs
(12209121, 103116, 1220, 7502, 7595, '0', 5896, 0, 0, 0, -928.5700, 4473.6600, 733.8400, 2.97000, 300, 0, 0, 0, 'npc_akazamzarak_spectator'), -- Dalaran Citizen
(12209122, 103118, 1220, 7502, 7595, '0', 5896, 0, 0, 0, -928.0100, 4476.7500, 733.9100, 3.38000, 300, 0, 0, 0, 'npc_akazamzarak_spectator'), -- Dalaran Citizen
(12209123, 103119, 1220, 7502, 7595, '0', 5896, 0, 0, 0, -930.4700, 4480.3300, 733.8400, 4.11000, 300, 0, 0, 0, 'npc_akazamzarak_spectator'), -- Dalaran Citizen
(12209124, 103120, 1220, 7502, 7595, '0', 5896, 0, 0, 0, -930.1900, 4478.4400, 733.7500, 3.69000, 300, 0, 0, 0, 'npc_akazamzarak_spectator'), -- Dalaran Citizen
(12209125, 103092, 1220, 7502, 7595, '0', 5895, 0, 0, 0, -931.1719, 4474.0444, 733.8076, 0.57226, 300, 0, 0, 0, ''), -- The Great Akazamzarak, hired
(15130003, 102700, 1513, 7879, 7879, '0', 5918, 0, 0, 1, -798.9618, 4702.4507, 940.0676, 6.14125, 300, 0, 0, 0, ''), -- Meryl Felstorm
(15130004, 102700, 1513, 7879, 7879, '0', 5917, 0, 0, 1, -800.5886, 4691.0703, 940.0756, 3.05517, 300, 0, 0, 0, 'npc_meryl_tirisgarde'), -- Meryl Felstorm
(15130005, 103092, 1513, 7879, 7879, '0', 5922, 0, 0, 0, -808.6111, 4693.9946, 939.7467, 6.10912, 300, 0, 0, 0, ''), -- The Great Akazamzarak
(15130006, 112163, 1513, 7879, 7879, '0', 5917, 0, 0, 0, -813.8177, 4694.5130, 939.7467, 6.14483, 300, 0, 0, 0, ''), -- Archmage Kalec
(15130007, 112164, 1513, 7879, 7879, '0', 5917, 0, 0, 1, -813.8542, 4690.8926, 939.7467, 0.12892, 300, 0, 0, 0, ''), -- Archmage Modera
(15130008, 112165, 1513, 7879, 7879, '0', 5917, 0, 0, 1, -813.3333, 4687.7600, 939.7467, 0.41910, 300, 0, 0, 0, ''), -- Archmage Vargoth
(15130009, 112166, 1513, 7879, 7879, '0', 5917, 0, 0, 1, -812.2014, 4697.4316, 939.7467, 5.38998, 300, 0, 0, 0, ''), -- Archmage Melis
(15130010, 103163, 1513, 7879, 7879, '0', 5917, 0, 0, 0, -811.6962, 4685.7466, 939.7467, 0.79578, 300, 0, 0, 0, ''), -- Juli Stormkettle
(15130011, 103165, 1513, 7879, 7879, '0', 5917, 0, 0, 0, -808.1337, 4684.6160, 939.8754, 1.11184, 300, 0, 0, 0, ''), -- Edirah
(15130012, 103169, 1513, 7879, 7879, '0', 5917, 0, 0, 0, -809.8820, 4699.3315, 939.7467, 5.20729, 300, 0, 0, 0, ''), -- Uthel''nay
(15130013, 103170, 1513, 7879, 7879, '0', 5917, 0, 0, 0, -806.9080, 4699.7256, 939.8754, 5.02212, 300, 0, 0, 0, ''), -- Magister Varenthas
(15130014, 107482, 1513, 7879, 7879, '0', 5907, 0, 0, 1, -864.3000, 4640.0260, 918.1910, 3.30000, 300, 0, 0, 2, ''), -- Archmage Vargoth
(15130015, 107452, 1513, 7879, 7879, '0', 5907, 0, 0, 1, -813.7656, 4711.8160, 940.0757, 4.59807, 300, 0, 0, 0, ''), -- Old Fillmaff
(15130016, 113556, 1513, 7879, 7879, '0', 5907, 0, 0, 0, -833.2188, 4718.1510, 940.0758, 6.19252, 300, 0, 0, 0, ''), -- Tirisgarde Apprentice
(15130017, 112062, 1513, 7879, 7879, '0', 5907, 0, 21342, 0, -809.4757, 4642.2334, 917.9184, 3.88589, 300, 0, 0, 0, ''), -- Arcanist regalia
(15130018, 112069, 1513, 7879, 7879, '0', 5907, 0, 21342, 0, -808.4722, 4640.4220, 917.9396, 3.82017, 300, 0, 0, 0, ''), -- Netherwind regalia
(15130019, 112081, 1513, 7879, 7879, '0', 5907, 0, 21342, 0, -806.8768, 4636.8560, 917.9376, 3.64849, 300, 0, 0, 0, ''), -- Aldor regalia
(15130020, 112082, 1513, 7879, 7879, '0', 5907, 0, 21342, 0, -806.5643, 4635.0894, 917.9303, 3.36126, 300, 0, 0, 0, ''), -- Tirisfal regalia
(15130021, 112083, 1513, 7879, 7879, '0', 5907, 0, 21342, 0, -828.1077, 4617.5713, 917.9083, 2.16344, 300, 0, 0, 0, ''), -- Tempest regalia
(15130022, 112084, 1513, 7879, 7879, '0', 5907, 0, 21342, 0, -830.1372, 4617.1196, 917.9222, 1.83580, 300, 0, 0, 0, ''), -- Heroes'' Frostfire regalia
(15130023, 112085, 1513, 7879, 7879, '0', 5907, 0, 21342, 0, -832.1128, 4616.5767, 917.9103, 1.98608, 300, 0, 0, 0, ''), -- Valorous Kirin Tor regalia
(15130024, 112086, 1513, 7879, 7879, '0', 5907, 0, 21342, 0, -833.9930, 4616.4785, 917.8680, 1.70841, 300, 0, 0, 0, ''), -- Khadgar''s regalia
(15130025, 112087, 1513, 7879, 7879, '0', 5907, 0, 21342, 0, -833.9930, 4616.4565, 917.8881, 1.73911, 300, 0, 0, 0, ''), -- Sunstrider''s regalia
(15130026, 112088, 1513, 7879, 7879, '0', 5907, 0, 21342, 0, -835.7674, 4616.5737, 917.8815, 1.40992, 300, 0, 0, 0, ''), -- Bloodmage''s regalia
(15130027, 112422, 1513, 7879, 7879, '0', 5907, 0, 21342, 0, -807.4878, 4638.6060, 917.9357, 3.64995, 300, 0, 0, 0, ''), -- Enigma regalia
(15130028, 103153, 1513, 7879, 7879, '0', 5907, 0, 0, 0, -876.9393, 4691.8840, 933.1420, 2.96468, 300, 0, 0, 0, ''), -- Arcane Protector
(15130029, 103153, 1513, 7879, 7879, '0', 5907, 0, 0, 0, -875.4601, 4707.0580, 933.1052, 3.04519, 300, 0, 0, 0, ''), -- Arcane Protector
(15130030, 103153, 1513, 7879, 7879, '0', 5907, 0, 0, 0, -932.3160, 4713.5444, 928.6860, 5.93729, 300, 0, 0, 0, ''), -- Arcane Protector
(15130031, 103153, 1513, 7879, 7879, '0', 5907, 0, 0, 0, -897.7257, 4730.2320, 926.8276, 3.83713, 300, 0, 0, 0, ''), -- Arcane Protector
(15130032, 103153, 1513, 7879, 7879, '0', 5907, 0, 0, 0, -903.8750, 4674.7980, 926.8276, 2.16719, 300, 0, 0, 0, ''), -- Arcane Protector
(15130033, 103153, 1513, 7879, 7879, '0', 5907, 0, 0, 0, -849.2882, 4728.1235, 940.0757, 6.10491, 300, 0, 0, 0, ''), -- Arcane Protector
(15130034, 103153, 1513, 7879, 7879, '0', 5907, 0, 0, 0, -934.4097, 4698.3013, 928.6825, 0.40307, 300, 0, 0, 0, ''), -- Arcane Protector
(15130035, 103153, 1513, 7879, 7879, '0', 5907, 0, 0, 0, -856.2622, 4666.4320, 940.0757, 6.16929, 300, 0, 0, 0, ''), -- Arcane Protector
(15130036, 103153, 1513, 7879, 7879, '0', 5921, 0, 0, 0, -883.9618, 4653.6978, 919.2439, 5.17195, 300, 0, 0, 0, ''), -- Arcane Protector
(15130037, 103153, 1513, 7879, 7879, '0', 5921, 0, 0, 0, -855.0729, 4659.8480, 917.3128, 4.61419, 300, 0, 0, 0, ''), -- Arcane Protector
(15130038, 103153, 1513, 7879, 7879, '0', 5921, 0, 0, 0, -839.0868, 4658.2220, 917.3129, 4.38993, 300, 0, 0, 0, ''), -- Arcane Protector
(15130039, 103153, 1513, 7879, 7879, '0', 5921, 0, 0, 0, -845.8316, 4731.8213, 917.3128, 1.36960, 300, 0, 0, 0, ''), -- Arcane Protector
(15130040, 103153, 1513, 7879, 7879, '0', 5921, 0, 0, 0, -831.6389, 4730.1895, 917.3129, 1.52608, 300, 0, 0, 0, ''), -- Arcane Protector
(15130041, 103033, 1513, 7879, 7879, '0', 5907, 0, 0, 0, -844.9498, 4703.2570, 917.3938, 3.08428, 300, 7, 0, 1, ''), -- Enchanted Broom
(15130042, 103033, 1513, 7879, 7879, '0', 5907, 0, 0, 0, -846.4583, 4722.0070, 940.0757, 1.70096, 300, 0, 0, 0, ''), -- Enchanted Broom
(15130043, 103033, 1513, 7879, 7879, '0', 5907, 0, 0, 0, -918.9887, 4673.1885, 926.8000, 4.49210, 300, 7, 0, 1, ''), -- Enchanted Broom
(15130044, 103033, 1513, 7879, 7879, '0', 5907, 0, 0, 0, -912.6197, 4723.9233, 926.8001, 0.50282, 300, 7, 0, 1, ''), -- Enchanted Broom
(15130045, 103033, 1513, 7879, 7879, '0', 5907, 0, 0, 0, -846.8967, 4665.7944, 939.9876, 2.54395, 300, 7, 0, 1, ''), -- Enchanted Broom
(15130046, 103033, 1513, 7879, 7879, '0', 5907, 0, 0, 0, -842.1946, 4759.0960, 917.4628, 5.16152, 300, 7, 0, 1, ''), -- Enchanted Broom
(15130047, 103033, 1513, 7879, 7879, '0', 5907, 0, 0, 0, -833.6858, 4733.9062, 940.0757, 0.00000, 300, 0, 0, 0, ''), -- Enchanted Broom
(15130048, 103033, 1513, 7879, 7879, '0', 5907, 0, 0, 0, -806.8003, 4753.9130, 918.1249, 0.00000, 300, 7, 0, 1, ''), -- Enchanted Broom
(15130049, 103033, 1513, 7879, 7879, '0', 5921, 0, 0, 0, -824.1925, 4639.8080, 918.1906, 1.03164, 300, 7, 0, 1, ''), -- Enchanted Broom
(15130050, 103033, 1513, 7879, 7879, '0', 5921, 0, 0, 0, -872.7375, 4643.4870, 918.1907, 3.11414, 300, 7, 0, 1, ''), -- Enchanted Broom
(15130051, 103380, 1513, 7879, 7879, '0', 5907, 0, 68031, 0, -822.2197, 4707.4380, 944.4044, 0.35529, 300, 0, 0, 0, ''), -- Enchanted Tome
(15130052, 103380, 1513, 7879, 7879, '0', 5907, 0, 68029, 0, -821.5081, 4707.1245, 951.9896, 0.32518, 300, 0, 0, 0, ''), -- Enchanted Tome
(15130053, 103380, 1513, 7879, 7879, '0', 5907, 0, 68031, 0, -807.7487, 4702.4297, 949.1107, 2.41728, 300, 0, 0, 0, ''), -- Enchanted Tome
(15130054, 103380, 1513, 7879, 7879, '0', 5907, 0, 68029, 0, -810.8080, 4704.6610, 949.2591, 1.47371, 300, 0, 0, 0, 'npc_enchanted_tome_flying'), -- Enchanted Tome
(15130055, 103380, 1513, 7879, 7879, '0', 5907, 0, 68029, 0, -822.9344, 4702.7285, 943.9166, 0.92891, 300, 0, 0, 0, 'npc_enchanted_tome_flying'), -- Enchanted Tome
(15130056, 103380, 1513, 7879, 7879, '0', 5907, 0, 68031, 0, -824.7794, 4683.6390, 944.5014, 0.85685, 300, 0, 0, 0, 'npc_enchanted_tome_flying'), -- Enchanted Tome
(15130057, 103380, 1513, 7879, 7879, '0', 5907, 0, 68031, 0, -814.0755, 4678.6270, 948.3195, 4.26886, 300, 0, 0, 0, 'npc_enchanted_tome_flying'), -- Enchanted Tome
(15130058, 103092, 1513, 7879, 7879, '0', 5921, 0, 0, 0, -879.8299, 4628.7524, 918.4416, 1.11433, 300, 0, 0, 0, ''), -- The Great Akazamzarak
(15130059, 98695, 1513, 7879, 7879, '0', 5921, 0, 71171, 0, -881.8507, 4628.1270, 918.4416, 1.03804, 300, 0, 0, 0, ''), -- Scouting Map
(15130060, 108515, 1513, 7879, 7879, '0', 5921, 0, 0, 1, -885.5920, 4631.3247, 918.5817, 0.91832, 300, 0, 0, 0, ''), -- Archmage Melis
(15130061, 103166, 1513, 7879, 7879, '0', 5921, 0, 0, 0, -831.1268, 4719.5366, 940.0758, 6.06477, 300, 0, 0, 0, ''), -- Pierce Shackleton
(15130062, 109642, 1513, 7879, 7879, '0', 5921, 0, 0, 0, -806.1111, 4682.6380, 939.8754, 5.48009, 300, 0, 0, 0, ''), -- Magister Varenthas
(15130063, 112440, 1513, 7879, 7879, '0', 5921, 0, 0, 0, -844.9601, 4735.9585, 940.0757, 5.26956, 300, 0, 0, 0, ''), -- Jackson Watkins
(15130064, 103164, 1513, 7879, 7879, '0', 5921, 0, 0, 0, -911.5643, 4697.4307, 926.8304, 3.07732, 300, 0, 0, 0, ''), -- Tarelvir
(15130065, 103404, 1513, 7879, 7879, '0', 5921, 0, 0, 0, -851.2917, 4754.3213, 920.8489, 3.04135, 300, 0, 0, 0, ''), -- Dungeoneer''s Training Dummy
(15130066, 103397, 1513, 7879, 7879, '0', 5921, 0, 0, 0, -865.5364, 4770.2700, 922.5871, 5.04858, 300, 0, 0, 0, ''), -- Raider''s Training Dummy
(15130067, 116613, 1513, 7879, 7879, '0', 5921, 0, 0, 0, -842.4983, 4737.8604, 940.0757, 4.67145, 300, 0, 0, 0, ''), -- Tirisgarde Armor
(15130068, 103161, 1513, 7879, 7879, '0', 5921, 0, 0, 0, -857.1771, 4630.2803, 917.3937, 3.02000, 300, 0, 0, 2, ''), -- High Sorceror Andromath
(15130069, 103167, 1513, 7879, 7879, '0', 5921, 0, 0, 0, -864.2160, 4754.9580, 918.3130, 1.65700, 300, 0, 0, 0, ''), -- Marud
(15130070, 103163, 1513, 7879, 7879, '0', 5921, 0, 0, 0, -828.5000, 4791.6860, 917.3130, 0.63800, 300, 0, 0, 0, ''), -- Juli Stormkettle
(15130071, 103402, 1513, 7879, 7879, '0', 5921, 0, 0, 0, -850.5503, 4765.0957, 921.4275, 3.04706, 300, 0, 0, 0, ''), -- Training Dummy
(15130072, 103402, 1513, 7879, 7879, '0', 5921, 0, 0, 0, -852.7986, 4743.5176, 921.4299, 3.04612, 300, 0, 0, 0, ''), -- Training Dummy
(15130073, 116971, 1513, 7879, 7879, '0', 5921, 0, 70984, 0, -815.0781, 4768.7030, 918.1216, 2.65873, 300, 0, 0, 0, ''), -- Tirisgarde Apprentice
(15130074, 116971, 1513, 7879, 7879, '0', 5921, 0, 70984, 0, -817.4062, 4769.8350, 918.1216, 5.85851, 300, 0, 0, 0, ''), -- Tirisgarde Apprentice
(15130075, 116971, 1513, 7879, 7879, '0', 5921, 0, 72350, 0, -822.2483, 4730.8203, 918.1226, 4.77722, 300, 0, 0, 0, ''), -- Tirisgarde Apprentice
(15130076, 116971, 1513, 7879, 7879, '0', 5921, 0, 70984, 0, -859.4653, 4762.7230, 918.1216, 2.04462, 300, 0, 0, 0, ''), -- Tirisgarde Apprentice
(15130077, 116971, 1513, 7879, 7879, '0', 5921, 0, 72352, 0, -867.9323, 4761.3535, 918.1241, 1.53774, 300, 0, 0, 0, ''), -- Tirisgarde Apprentice
(15130078, 116971, 1513, 7879, 7879, '0', 5921, 0, 72337, 0, -863.0955, 4760.3525, 918.1229, 1.78332, 300, 0, 0, 0, ''), -- Tirisgarde Apprentice
(15130079, 110624, 1513, 7879, 7879, '0', 5921, 0, 0, 0, -830.4167, 4679.2017, 940.0757, 3.80666, 300, 0, 0, 0, ''), -- Edirah
(15130080, 113932, 1513, 7879, 7879, '0', 5921, 0, 0, 0, -837.6649, 4760.8110, 917.3128, 0.00000, 300, 0, 0, 0, ''); -- Invoker Threadgold
-- Two who walk up and down
DELETE FROM `waypoint_path_node` WHERE `PathId` IN (151300140, 151300680);
DELETE FROM `waypoint_path` WHERE `PathId` IN (151300140, 151300680);
INSERT INTO `waypoint_path` (`PathId`, `MoveType`, `Flags`, `Comment`) VALUES
(151300140, 0, 0, 'Archmage Vargoth in the War Room'),
(151300680, 0, 0, 'High Sorceror Andromath in the War Room');
INSERT INTO `waypoint_path_node` (`PathId`, `NodeId`, `PositionX`, `PositionY`, `PositionZ`, `Orientation`, `Delay`) VALUES
(151300140, 0, -864.3, 4640.026, 918.191, NULL, 12000),
(151300140, 1, -881.611, 4637.151, 918.191, NULL, 0),
(151300140, 2, -890.158, 4634.216, 918.191, NULL, 7500),
(151300140, 3, -872.137, 4631.497, 918.191, NULL, 0),
(151300140, 4, -868.564, 4623.65, 918.191, NULL, 21900),
(151300140, 5, -869.549, 4634.643, 918.191, NULL, 0),
(151300680, 0, -857.177, 4630.28, 917.394, NULL, 10300),
(151300680, 1, -843.632, 4628.627, 917.394, NULL, 10400);
-- Jackson Watkins calls out to who comes by
DELETE FROM `creature_text` WHERE `CreatureID`=112440;
INSERT INTO `creature_text` (`CreatureID`, `GroupID`, `ID`, `Text`, `Type`, `Language`, `Probability`, `Emote`, `Duration`, `Sound`, `BroadcastTextId`, `TextRange`, `comment`) VALUES
(112440, 0, 0, '$n! If I might have a moment, I have a few things in stock that I think you might be interested in.', 12, 0, 100, 0, 0, 0, 122723, 0, 'Jackson Watkins: somebody comes by');
UPDATE `creature_template` SET `AIName`='SmartAI' WHERE `entry`=112440;
DELETE FROM `smart_scripts` WHERE `entryorguid`=112440 AND `source_type`=0;
INSERT INTO `smart_scripts` (`entryorguid`, `source_type`, `id`, `link`, `event_type`, `event_phase_mask`, `event_chance`, `event_flags`, `event_param1`, `event_param2`, `event_param3`, `event_param4`, `event_param5`, `action_type`, `action_param1`, `action_param2`, `action_param3`, `target_type`, `comment`) VALUES
(112440, 0, 0, 0, 10, 0, 100, 0, 1, 10, 120000, 120000, 1, 1, 0, 0, 0, 7, 'Jackson Watkins - Player Within 10 Yards Out of Combat - Say Line 0');

DELETE FROM `creature_addon` WHERE `guid` IN (15130079, 15130080, 15130014, 15130068);
INSERT INTO `creature_addon` (`guid`, `PathId`, `mount`, `StandState`, `SheathState`, `emote`, `auras`) VALUES
(15130079, 0, 0, 0, 1, 69, ''),
(15130080, 0, 0, 0, 1, 426, ''),
(15130014, 151300140, 0, 0, 1, 0, ''),
(15130068, 151300680, 0, 0, 1, 0, '');

-- The things about the show, and the portals. Akazamzarak's own portal was in Dalaran for every mage before (a map pin of Wowhead's)
UPDATE `gameobject_template` SET `ScriptName`='go_forge_of_the_guardian' WHERE `entry`=245006;
DELETE FROM `gameobject` WHERE `guid` BETWEEN 12209050 AND 12209053 OR `guid` IN (12203034, 15130004);
INSERT INTO `gameobject` (`guid`, `id`, `map`, `zoneId`, `areaId`, `spawnDifficulties`, `PhaseId`, `PhaseGroup`, `position_x`, `position_y`, `position_z`, `orientation`, `rotation0`, `rotation1`, `rotation2`, `rotation3`, `spawntimesecs`, `animprogress`, `state`, `ScriptName`) VALUES
(12209050, 247013, 1220, 7502, 7595, '0', 0, 0, -932.4253, 4475.8670, 733.5250, 4.98715, 0.00000000, 0.00000000, -0.60360910, 0.79728043, 300, 255, 1, ''), -- Stairs
(12209051, 247015, 1220, 7502, 7595, '0', 0, 0, -933.3386, 4476.8270, 733.7064, 6.03309, 0.00000000, 0.00000000, -0.12472343, 0.99219155, 300, 255, 1, ''), -- Luggage
(12209052, 247018, 1220, 7502, 7595, '0', 0, 0, -931.6771, 4474.9653, 733.7183, 0.42154, 0.00000000, 0.00000000, 0.20921326, 0.97787005, 300, 255, 1, ''), -- Tip Bucket
(12209053, 247019, 1220, 7502, 7595, '0', 0, 0, -932.5886, 4474.7524, 733.7047, 5.04502, 0.00000000, 0.00000000, -0.58028984, 0.81441003, 300, 255, 1, ''), -- Sack
(12203034, 247024, 1220, 7502, 7595, '0', 5897, 0, -930.4500, 4472.5100, 733.7400, 0.96000, 0, 0, 0.46177918, 0.88699492, 300, 255, 1, ''), -- Portal to the Hall of the Guardian
(15130004, 244510, 1513, 7879, 7879, '0', 5907, 0, -944.4427, 4707.3740, 928.9707, 6.14451, 0.00000000, 0.00000000, -0.06928253, 0.99759710, 300, 255, 1, 'go_portal_to_dalaran_mage_hall'); -- Portal to Dalaran
