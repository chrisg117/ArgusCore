-- The Dreadblades: the guns of the Crimson Veil, the land mines and the way home. Source: a retail sniff (12.1.7.71586)

-- The guns of the Crimson Veil aim at one of three places; their last shots are for the giant himself
DELETE FROM `spell_target_position` WHERE `ID`=201871;
INSERT INTO `spell_target_position` (`ID`, `EffectIndex`, `OrderIndex`, `MapID`, `PositionX`, `PositionY`, `PositionZ`, `Orientation`, `VerifiedBuild`) VALUES
(201871, 0, 0, 1545, -1117.276, 6096.6396, 41.94577, 0, 0),
(201871, 0, 1, 1545, -1123.8264, 6142.936, 41.945423, 0, 0),
(201871, 0, 2, 1545, -1153.3733, 6113.9785, 43.83878, 0, 0);
DELETE FROM `conditions` WHERE `SourceTypeOrReferenceId`=13 AND `SourceEntry` IN (201906, 201908);
INSERT INTO `conditions` (`SourceTypeOrReferenceId`, `SourceGroup`, `SourceEntry`, `SourceId`, `ElseGroup`, `ConditionTypeOrReference`, `ConditionTarget`, `ConditionValue1`, `ConditionValue2`, `ConditionValue3`, `NegativeCondition`, `Comment`) VALUES
(13, 1, 201906, 0, 0, 31, 0, 3, 102239, 0, 0, 'Bloodsail Bombardment flies at Lord Brinebeard'),
(13, 1, 201908, 0, 0, 31, 0, 3, 102239, 0, 0, 'Bloodsail Bombardment hits Lord Brinebeard');
DELETE FROM `spell_script_names` WHERE `spell_id` IN (201690, 201871);
INSERT INTO `spell_script_names` (`spell_id`, `ScriptName`) VALUES
(201690, 'spell_dreadblades_land_mine'),
(201871, 'spell_bloodsail_bombardment_aim');
UPDATE `creature_template` SET `ScriptName`='npc_corsair_leaving' WHERE `entry` IN (102356, 102357);

-- "Impossible..." is a yell
UPDATE `creature_text` SET `Type`=14 WHERE `CreatureID`=102293 AND `GroupID`=4;
