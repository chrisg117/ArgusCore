-- Warrior: Danica the Reclaimer (100622) calls a warrior done with the Forge of Odyn, and flies ahead to Skyseer Ghrent with
-- The Eye of Odyn (39214)
--
-- Sources: the client's broadcast texts; LegionCore 7.3.5 (github.com/dufernst/LegionCore-7.3.5, GPL 2.0, world database of
-- 2020-04-25) for which lines she says and how (a yell, then two says); a recording of the live game (youtube rG9os7O5ORg)
-- for when she says them, her flight to Ghrent and her size beside him.
--
-- Custom data, not from a sniff: her scale (estimated from the recording, where she stands as tall as Ghrent), her way to
-- Ghrent and back (in zone_orderhall_warrior.cpp).

UPDATE `creature_template` SET `scale`=1.8, `ScriptName`='npc_danica_the_reclaimer_forge' WHERE `entry`=100622;

DELETE FROM `creature_text` WHERE `CreatureID`=100622;
INSERT INTO `creature_text` (`CreatureID`, `GroupID`, `ID`, `Text`, `Type`, `Language`, `Probability`, `Emote`, `Duration`, `Sound`, `SoundPlayType`, `BroadcastTextId`, `TextRange`, `comment`) VALUES
(100622, 0, 0, 'Champion, if you are finished honing your weapons, I have something I wish to show you.', 14, 0, 100, 0, 0, 0, 0, 105599, 0, 'Danica the Reclaimer - a warrior done with the forge'),
(100622, 1, 0, 'If you will follow me. The Eye of Odyn is a powerful scrying and communication device. With it you will be able to see the Broken Isles, send orders to your champions, and enact your own special operations. Skyseer Ghrent will help you manage the Eye.', 12, 0, 100, 0, 0, 0, 0, 105603, 0, 'Danica the Reclaimer - The Eye of Odyn accepted'),
(100622, 2, 0, 'Here is Skyseer Ghrent and the Eye of Odyn. May your orders come swift and your battles victorious, $ct!', 12, 0, 100, 0, 0, 0, 0, 105604, 0, 'Danica the Reclaimer - beside Ghrent');
