-- Sky Admiral Rogers and Nathanos Blightcaller wait in the Violet Citadel only for a player on their Stormheim quests:
-- in a retail sniff (12.1.7.71586) a mage without those quests never sees them, while other players there have them targeted
DELETE FROM `conditions` WHERE `SourceTypeOrReferenceId`=32 AND `SourceGroup`=3 AND `SourceEntry` IN (96644,96683);
INSERT INTO `conditions` (`SourceTypeOrReferenceId`, `SourceGroup`, `SourceEntry`, `SourceId`, `ElseGroup`, `ConditionTypeOrReference`, `ConditionTarget`, `ConditionValue1`, `ConditionValue2`, `ConditionValue3`, `NegativeCondition`, `Comment`) VALUES
(32, 3, 96644, 0, 0, 47, 0, 39735, 10, 0, 0, 'Sky Admiral Rogers is visible while quest 39735 (Stormheim) is in the log'),
(32, 3, 96644, 0, 1, 47, 0, 44700, 10, 0, 0, 'Sky Admiral Rogers is visible while quest 44700 (Stormheim) is in the log'),
(32, 3, 96644, 0, 2, 47, 0, 39735, 64, 0, 0, 'Sky Admiral Rogers is visible once quest 39735 (Stormheim) is rewarded'),
(32, 3, 96644, 0, 2, 47, 0, 38035, 64, 0, 1, 'Sky Admiral Rogers is visible until quest 38035 (A Royal Summons) is rewarded'),
(32, 3, 96644, 0, 3, 47, 0, 38035, 10, 0, 0, 'Sky Admiral Rogers is visible while quest 38035 (A Royal Summons) is in the log'),
(32, 3, 96683, 0, 0, 47, 0, 39864, 10, 0, 0, 'Nathanos Blightcaller is visible while quest 39864 (Stormheim) is in the log'),
(32, 3, 96683, 0, 1, 47, 0, 44701, 10, 0, 0, 'Nathanos Blightcaller is visible while quest 44701 (Stormheim) is in the log'),
(32, 3, 96683, 0, 2, 47, 0, 39864, 64, 0, 0, 'Nathanos Blightcaller is visible once quest 39864 (Stormheim) is rewarded'),
(32, 3, 96683, 0, 2, 47, 0, 38307, 64, 0, 1, 'Nathanos Blightcaller is visible until quest 38307 (The Warchief Beckons) is rewarded'),
(32, 3, 96683, 0, 3, 47, 0, 38307, 10, 0, 0, 'Nathanos Blightcaller is visible while quest 38307 (The Warchief Beckons) is in the log');
