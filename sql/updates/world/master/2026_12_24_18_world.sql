-- "Red" Jack Findle opens the way to the Hall of Shadows again for a rogue of the Uncrowned. Source: a retail sniff (12.1.7.71586)

-- "Red" Jack Findle opens the way to the hall for one of the Uncrowned, once the raven has called
DELETE FROM `gossip_menu_option` WHERE `MenuID`=19540 AND `OptionID`=1;
INSERT INTO `gossip_menu_option` (`MenuID`, `OptionID`, `OptionNpc`, `OptionText`, `OptionBroadcastTextID`, `VerifiedBuild`) VALUES
(19540, 1, 0, '<Lay your insignia on the table.>', 108796, 0);
DELETE FROM `conditions` WHERE `SourceTypeOrReferenceId`=15 AND `SourceGroup`=19540 AND `SourceEntry`=1;
INSERT INTO `conditions` (`SourceTypeOrReferenceId`, `SourceGroup`, `SourceEntry`, `SourceId`, `ElseGroup`, `ConditionTypeOrReference`, `ConditionTarget`, `ConditionValue1`, `ConditionValue2`, `ConditionValue3`, `NegativeCondition`, `Comment`) VALUES
(15, 19540, 1, 0, 0, 47, 0, 40839, 64, 0, 0, 'Lay your insignia on the table: The Final Shadow rewarded');
DELETE FROM `creature_text` WHERE `CreatureID`=97004 AND `GroupID`=2;
INSERT INTO `creature_text` (`CreatureID`, `GroupID`, `ID`, `Text`, `Type`, `Language`, `Probability`, `Emote`, `Duration`, `Sound`, `SoundPlayType`, `BroadcastTextId`, `TextRange`, `comment`) VALUES
(97004, 2, 0, 'Your order''s in the back room, $Gsir:madame;.', 12, 0, 100, 0, 0, 0, 0, 108799, 5, 'to Player'),
(97004, 2, 1, 'Hm, |5$r of your tastes might find our private selection in the back to your liking.', 12, 0, 100, 0, 0, 0, 0, 108801, 5, 'to Player');
DELETE FROM `smart_scripts` WHERE `entryorguid`=97004 AND `source_type`=0 AND `id` IN (3, 4, 5);
INSERT INTO `smart_scripts` (`entryorguid`, `source_type`, `id`, `link`, `event_type`, `event_phase_mask`, `event_chance`, `event_flags`, `event_param1`, `event_param2`, `action_type`, `action_param1`, `target_type`, `comment`) VALUES
(97004, 0, 3, 4, 62, 0, 100, 0, 19540, 1, 1, 2, 7, 'On gossip option 1 of menu 19540 selected - Talk 2 to invoker'),
(97004, 0, 4, 5, 61, 0, 100, 0, 0, 0, 85, 209893, 7, 'Linked - Invoker: Cast Activate Secret Door on self'),
(97004, 0, 5, 0, 61, 0, 100, 0, 0, 0, 72, 0, 7, 'Linked - Close gossip');
