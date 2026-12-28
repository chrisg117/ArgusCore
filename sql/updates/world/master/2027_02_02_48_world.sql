-- The Battle for Broken Shore: Gelbin Mekkatorque sits in his mech. 90716 is the mech, a vehicle, and Gelbin himself
-- (114250) rides in its only seat. The vehicle, the seat, the ride spell and the flags are from a retail sniff
-- (12.1.7.71586); the 7.3.5 client has the vehicle (1320, seat 9088) and the spell.
UPDATE `creature_template` SET `VehicleId`=1320 WHERE `entry`=90716;
UPDATE `creature_template` SET `unit_flags`=33555200 WHERE `entry`=114250; -- immune to players and NPCs, can not be selected

DELETE FROM `vehicle_template_accessory` WHERE `entry`=90716;
INSERT INTO `vehicle_template_accessory` (`entry`, `accessory_entry`, `seat_id`, `minion`, `description`, `summontype`, `summontimer`) VALUES
(90716, 114250, 0, 1, 'Gelbin Mekkatorque - in his mech', 8, 0);

DELETE FROM `npc_spellclick_spells` WHERE `npc_entry`=90716;
INSERT INTO `npc_spellclick_spells` (`npc_entry`, `spell_id`, `cast_flags`, `user_type`) VALUES
(90716, 46598, 1, 0); -- Ride Vehicle Hardcoded

-- He is seen from as far away as the mech he rides in (90716)
DELETE FROM `creature_template_addon` WHERE `entry`=114250;
INSERT INTO `creature_template_addon` (`entry`, `PathId`, `mount`, `MountCreatureID`, `StandState`, `AnimTier`, `VisFlags`, `SheathState`, `PvPFlags`, `emote`, `aiAnimKit`, `movementAnimKit`, `meleeAnimKit`, `visibilityDistanceType`, `auras`) VALUES
(114250, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 4, NULL);
