-- The New Blood scenario (962): Ritssyn has his own Jailer Cage beside the warlock's, where the warlock showed it in game, instead of
-- sharing the warlock's cell
UPDATE `creature` SET `position_x`=2964.96, `position_y`=1121.69, `position_z`=206.70, `orientation`=0.83 WHERE `guid`=15220000 AND `id`=98771;
DELETE FROM `gameobject` WHERE `guid`=15220004 AND `id`=242989;
INSERT INTO `gameobject` (`guid`, `id`, `map`, `zoneId`, `areaId`, `spawnDifficulties`, `phaseUseFlags`, `PhaseId`, `PhaseGroup`, `terrainSwapMap`, `position_x`, `position_y`, `position_z`, `orientation`, `rotation0`, `rotation1`, `rotation2`, `rotation3`, `spawntimesecs`, `animprogress`, `state`, `ScriptName`, `StringId`, `VerifiedBuild`) VALUES
(15220004, 242989, 1522, 0, 0, '12', 0, 0, 0, -1, 2964.96, 1121.69, 206.70, 0, 0, 0, 0, 1, 86400, 255, 1, '', NULL, 0);
-- not part of 998, like the warlock's cell
DELETE FROM `conditions` WHERE `SourceTypeOrReferenceId`=32 AND `SourceGroup`=5 AND `SourceEntry`=242989;
INSERT INTO `conditions` (`SourceTypeOrReferenceId`, `SourceGroup`, `SourceEntry`, `SourceId`, `ElseGroup`, `ConditionTypeOrReference`, `ConditionTarget`, `ConditionValue1`, `ConditionValue2`, `ConditionValue3`, `NegativeCondition`, `ErrorType`, `ErrorTextId`, `ScriptName`, `Comment`) VALUES
(32, 5, 242989, 0, 0, 47, 0, 40731, 8, 0, 1, 0, 0, '', '962 Ritssyn Jailer Cage: not in 998');

-- The cells are scenery here (Mardum's copies of these cages keep their keys): no interaction or highlight
-- (GO_FLAG_INTERACT_COND | GO_FLAG_NOT_SELECTABLE on top of the template's 0x40020)
DELETE FROM `gameobject_overrides` WHERE `spawnId` IN (15220003, 15220004);
INSERT INTO `gameobject_overrides` (`spawnId`, `faction`, `flags`) VALUES
(15220003, 0, 262196),
(15220004, 0, 262196);

-- The Dreadscar Sunderer past Calydus stood under the floor (navmesh 218.16 there)
UPDATE `creature` SET `position_z`=218.20 WHERE `guid`=15220011 AND `id`=99397;

-- Ritssyn's staff (the data's equipment for 98771)
DELETE FROM `creature_equip_template` WHERE `CreatureID`=98771;
INSERT INTO `creature_equip_template` (`CreatureID`, `ID`, `ItemID1`, `AppearanceModID1`, `ItemVisual1`, `ItemID2`, `AppearanceModID2`, `ItemVisual2`, `ItemID3`, `AppearanceModID3`, `ItemVisual3`, `VerifiedBuild`) VALUES
(98771, 1, 110248, 0, 0, 0, 0, 0, 0, 0, 0, 0);
UPDATE `creature` SET `equipment_id`=1 WHERE `guid`=15220000 AND `id`=98771;

-- Ritssyn is a caster (the data's class 2, with mana): as class 1 he had no mana for his spells
UPDATE `creature_template` SET `unit_class`=2 WHERE `entry`=98771;
