-- Order hall: Rogue, after a retail sniff (12.1.7.71586)

-- Scouting Map: hangs 5 yd above the floor, so with the default reach nobody got near enough to use it
UPDATE `creature_model_info` SET `BoundingRadius`=4.05, `CombatReach`=2.7 WHERE `DisplayID`=67678;

-- Marin Noggenfogger lies back in his chair, hands behind his head
DELETE FROM `creature_addon` WHERE `guid`=12209024;
INSERT INTO `creature_addon` (`guid`, `aiAnimKit`) VALUES
(12209024, 6581);
DELETE FROM `creature_equip_template` WHERE `CreatureID`=102594 AND `ID`=1;
INSERT INTO `creature_equip_template` (`CreatureID`, `ID`, `ItemID1`, `VerifiedBuild`) VALUES
(102594, 1, 45861, 71586);

-- Both keep to their place whatever is under them
DELETE FROM `creature_static_flags_override` WHERE `SpawnId` IN (12209012, 12209024);
INSERT INTO `creature_static_flags_override` (`SpawnId`, `DifficultyId`, `StaticFlags1`) VALUES
(12209012, 0, 0x20000100),
(12209024, 0, 0x20000100);

-- Fleet Admiral Tethys rests in the boat until the rogue sets off
DELETE FROM `creature_addon` WHERE `guid`=15450002;
INSERT INTO `creature_addon` (`guid`, `aiAnimKit`) VALUES
(15450002, 2885);

-- Generic Bunny: one of its two models can be seen, and it was picked half of the time
UPDATE `creature_template_model` SET `Probability`=0 WHERE `CreatureID`=54638 AND `CreatureDisplayID`=1126;
