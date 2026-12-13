-- Ritual Ruination: Gul'dan greets the warlock as in the recording uG0AT8FnkDM (39:15-39:45)
DELETE FROM `creature_text` WHERE `CreatureID`=110533 AND `GroupID` IN (0, 1);
INSERT INTO `creature_text` (`CreatureID`, `GroupID`, `ID`, `Text`, `Type`, `Language`, `Probability`, `Emote`, `Duration`, `Sound`, `SoundPlayType`, `BroadcastTextId`, `TextRange`, `comment`) VALUES
(110533, 0, 0, 'Ah, the Book is here at last... borne by one whose meddlesome handiwork I know well! Come to join the winning side, "hero"?', 14, 0, 100, 0, 0, 0, 0, 117564, 0, 'Gul''dan - the Book is here at last'),
(110533, 1, 0, 'You have both done well to acquire these artifacts. Your positions in the Shadow Council are all but assured.', 12, 0, 100, 0, 0, 0, 0, 117565, 0, 'Gul''dan - you have both done well');

-- The Scepter is collected with a cast, like the other artifacts (246436 The Scythe of Elune, 246698 Apocalypse): lock 1691
UPDATE `gameobject_template` SET `Data0`=1691, `castBarCaption`='Collecting' WHERE `entry`=1220019;
