-- The Nexus Vault: who was just hit by an Arcane Nova (225221) is not hit again while its 3 s aura lasts, as in a
-- retail sniff (12.1.7.71586)
DELETE FROM `conditions` WHERE `SourceTypeOrReferenceId`=13 AND `SourceEntry`=225221;
INSERT INTO `conditions` (`SourceTypeOrReferenceId`, `SourceGroup`, `SourceEntry`, `SourceId`, `ElseGroup`, `ConditionTypeOrReference`, `ConditionTarget`, `ConditionValue1`, `ConditionValue2`, `ConditionValue3`, `NegativeCondition`, `Comment`) VALUES
(13, 7, 225221, 0, 0, 1, 0, 225221, 2, 0, 1, 'Arcane Nova - only hits who was not hit in the last 3 seconds');
