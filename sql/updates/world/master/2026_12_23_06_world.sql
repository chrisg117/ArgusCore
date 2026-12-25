-- Rogue, the Dreadblades scenario: Fleet Admiral Tethys (102179) has two seats on the shoulder and Crackers (102184) takes one, so a rogue
-- could click Tethys and ride on the other. Nobody can click Tethys now. The parrot is tied to the spawn and names the ride spell itself: a
-- row for the whole entry (vehicle_template_accessory) loads only for a creature that can be clicked
DELETE FROM `npc_spellclick_spells` WHERE `npc_entry`=102179;
DELETE FROM `vehicle_template_accessory` WHERE `entry`=102179 AND `accessory_entry`=102184;
DELETE FROM `vehicle_accessory` WHERE `guid`=15450002;
INSERT INTO `vehicle_accessory` (`guid`, `accessory_entry`, `seat_id`, `minion`, `description`, `summontype`, `summontimer`, `RideSpellID`) VALUES
(15450002, 102184, 0, 1, 'Fleet Admiral Tethys - Crackers', 8, 0, 46598);
