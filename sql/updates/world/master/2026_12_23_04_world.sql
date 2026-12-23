-- Rogue, A Friendly Accord (40847), from Wowhead's recording (vaovHMOP9fE, 6:41-6:51): the corsair at the gangway clears the way for the
-- rogue (broadcast text 104383), and Fleet Admiral Tethys yells for a toast at the helm (104394). Each is for that rogue only (text range 5)
DELETE FROM `creature_text` WHERE (`CreatureID`=102120 AND `GroupID`=2) OR `CreatureID`=102134;
INSERT INTO `creature_text` (`CreatureID`, `GroupID`, `ID`, `Text`, `Type`, `Language`, `Probability`, `Emote`, `Duration`, `Sound`, `BroadcastTextId`, `TextRange`, `comment`) VALUES
(102120, 2, 0, 'Listen up! Raise a mug for the outlaw that''s gonna take the Dreadblades from that blasted Eliza''s cold, dead hands!', 14, 0, 100, 0, 0, 63697, 104394, 5, 'Fleet Admiral Tethys to Player'),
(102134, 0, 0, 'Everybody back. $p be havin'' important business with da admiral.', 12, 0, 100, 0, 0, 0, 104383, 5, 'Bloodsail Corsair to Player');
UPDATE `creature_template` SET `ScriptName`='npc_corsair_gangway' WHERE `entry`=102134;
