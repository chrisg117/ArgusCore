-- Weapons of the paladins met from An Urgent Gathering to Hope Prevails: TDB has none. The items are in the client's
-- Creature.db2, under another entry of the same NPC (Maxwell 91866, Liadrin 92346, Boros 93410, Travard 106337, Orik 105689)
DELETE FROM `creature_equip_template` WHERE `CreatureID` IN (90369, 92909, 108776, 108783, 90368, 93249, 108692, 108693);
INSERT INTO `creature_equip_template` (`CreatureID`, `ID`, `ItemID1`, `AppearanceModID1`, `ItemVisual1`, `ItemID2`, `AppearanceModID2`, `ItemVisual2`, `ItemID3`, `AppearanceModID3`, `ItemVisual3`, `VerifiedBuild`) VALUES
(90369, 1, 108923, 0, 0, 0, 0, 0, 0, 0, 0, 0),
(92909, 1, 108923, 0, 0, 0, 0, 0, 0, 0, 0, 0),
(108776, 1, 108923, 0, 0, 0, 0, 0, 0, 0, 0, 0),
(108783, 1, 108923, 0, 0, 0, 0, 0, 0, 0, 0, 0),
(90368, 1, 49767, 0, 0, 0, 0, 0, 0, 0, 0, 0),
(93249, 1, 105940, 0, 0, 126759, 0, 0, 0, 0, 0, 0),
(108692, 1, 111584, 0, 0, 109632, 0, 0, 0, 0, 0, 0),
(108693, 1, 85428, 0, 0, 0, 0, 0, 0, 0, 0, 0);
UPDATE `creature` SET `equipment_id`=1 WHERE `id` IN (90368, 90369, 93249, 108692, 108693, 108776);
