-- The Chamber of the Guardian and the Greyfang Enclave in Dalaran
--
-- The portals stand where a sniff of the time had them, in place of estimates from map pins. The places are upstream ArgusCore's
-- (VerifiedBuild 22624); those of Karazhan, Wyrmrest Temple and Stormwind are the same in a retail sniff (12.1.7.71586).
UPDATE `gameobject` SET `position_x`=-880.408, `position_y`=4511.73, `position_z`=580.458, `orientation`=4.5715, `rotation0`=0, `rotation1`=0, `rotation2`=0.7551, `rotation3`=-0.6556 WHERE `guid`=12203015 AND `id`=246008; -- Portal to Dalaran Crater, Chamber of the Guardian
UPDATE `gameobject` SET `position_x`=-892.734, `position_y`=4506.43, `position_z`=580.458, `orientation`=5.5616, `rotation0`=0, `rotation1`=0, `rotation2`=0.353, `rotation3`=-0.9356 WHERE `guid`=12203016 AND `id`=246013; -- Portal to Wyrmrest Temple, Chamber of the Guardian
UPDATE `gameobject` SET `position_x`=-884.354, `position_y`=4485.43, `position_z`=580.458, `orientation`=1.4752, `rotation0`=0, `rotation1`=0, `rotation2`=0.6725, `rotation3`=0.7401 WHERE `guid`=12203017 AND `id`=246005; -- Portal to Caverns of Time, Chamber of the Guardian
UPDATE `gameobject` SET `position_x`=-894.521, `position_y`=4493.54, `position_z`=580.458, `orientation`=0.4008, `rotation0`=0, `rotation1`=0, `rotation2`=0.1991, `rotation3`=0.98 WHERE `guid`=12203018 AND `id`=246010; -- Portal to Shattrath, Chamber of the Guardian, Alliance
UPDATE `gameobject` SET `position_x`=-949.745, `position_y`=4563.41, `position_z`=729.271, `orientation`=0.6335, `rotation0`=0, `rotation1`=0, `rotation2`=0.3115, `rotation3`=0.9502 WHERE `guid`=12203020 AND `id`=246003; -- Portal to Exodar, Greyfang Enclave
UPDATE `gameobject` SET `position_x`=-936.689, `position_y`=4553.03, `position_z`=729.24, `orientation`=0.8653, `rotation0`=0, `rotation1`=0, `rotation2`=0.4193, `rotation3`=0.9079 WHERE `guid`=12203021 AND `id`=245998; -- Portal to Ironforge, Greyfang Enclave
UPDATE `gameobject` SET `position_x`=-930.149, `position_y`=4547.72, `position_z`=729.23, `orientation`=0.8974, `rotation0`=0, `rotation1`=0, `rotation2`=0.4338, `rotation3`=0.901 WHERE `guid`=12203022 AND `id`=246002; -- Portal to Stormwind, Greyfang Enclave
UPDATE `gameobject` SET `position_x`=-943.062, `position_y`=4558.17, `position_z`=729.249, `orientation`=0.7743, `rotation0`=0, `rotation1`=0, `rotation2`=0.3775, `rotation3`=0.926 WHERE `guid`=12203023 AND `id`=245997; -- Portal to Darnassus, Greyfang Enclave
UPDATE `gameobject` SET `position_x`=-951.174, `position_y`=4572.5, `position_z`=729.328, `orientation`=5.5408, `rotation0`=0, `rotation1`=0, `rotation2`=0.3627, `rotation3`=-0.9319 WHERE `guid`=12203024 AND `id`=246006; -- Portal to Vale of Eternal Blossoms, Greyfang Enclave
UPDATE `gameobject` SET `position_x`=-894.521, `position_y`=4493.54, `position_z`=580.458, `orientation`=0.4008, `rotation0`=0, `rotation1`=0, `rotation2`=0.1991, `rotation3`=0.98 WHERE `guid`=12203019 AND `id`=246011; -- Portal to Shattrath, Horde: the same alcove

-- One portal to Karazhan: the one that can be used (258721), in the place of the one that cannot (246009)
DELETE FROM `gameobject` WHERE `guid`=41500218 AND `id`=246009;
UPDATE `gameobject` SET `position_x`=-869.948, `position_y`=4503.12, `position_z`=580.458, `orientation`=3.56691, `rotation0`=0, `rotation1`=0, `rotation2`=0.977473, `rotation3`=-0.211059 WHERE `guid`=12203014 AND `id`=258721;

-- The Pillars of Creation stand here once the player has brought them: each is where its quest is handed in
DELETE FROM `conditions` WHERE `SourceTypeOrReferenceId`=32 AND `SourceGroup`=5 AND `SourceEntry` IN (246463,246465,246466,251992);
INSERT INTO `conditions` (`SourceTypeOrReferenceId`, `SourceGroup`, `SourceEntry`, `SourceId`, `ElseGroup`, `ConditionTypeOrReference`, `ConditionTarget`, `ConditionValue1`, `ConditionValue2`, `ConditionValue3`, `NegativeCondition`, `Comment`) VALUES
(32, 5, 246463, 0, 0, 47, 0, 42454, 66, 0, 0, 'Hammer of Khaz\'goroth is visible once quest 42454 (The Hammer of Khaz\'goroth) is complete or rewarded'),
(32, 5, 246465, 0, 0, 47, 0, 42213, 66, 0, 0, 'Tidestone of Golganneth is visible once quest 42213 (Eye of Azshara: The Tidestone of Golganneth) is complete or rewarded'),
(32, 5, 246466, 0, 0, 47, 0, 40890, 66, 0, 0, 'Tears of Elune is visible once quest 40890 (The Tears of Elune) is complete or rewarded'),
(32, 5, 251992, 0, 0, 47, 0, 43349, 66, 0, 0, 'The Aegis of Aggramar is visible once quest 43349 (The Aegis of Aggramar) is complete or rewarded');

-- Unseen helpers and quest markers in Dalaran have a second model for the editor, which half of them showed (Prince Farondis was a
-- fel elemental). A retail sniff (12.1.7.71586) never has it; the Invisible Stalker 23033 is not in the sniff and follows the rest.
UPDATE `creature_template_model` SET `Probability`=0 WHERE `CreatureDisplayID`=328 AND `CreatureID` IN (34527, 108076, 109985, 110409);
UPDATE `creature_template_model` SET `Probability`=0 WHERE `CreatureDisplayID`=22903 AND `CreatureID` IN (41200);
UPDATE `creature_template_model` SET `Probability`=0 WHERE `CreatureDisplayID`=1126 AND `CreatureID` IN (23033, 43359);
UPDATE `creature_template_model` SET `Probability`=0 WHERE `CreatureDisplayID`=64062 AND `CreatureID` IN (106196);
UPDATE `creature_template_model` SET `Probability`=0 WHERE `CreatureDisplayID`=19725 AND `CreatureID` IN (106843);
UPDATE `creature_template_model` SET `Probability`=0 WHERE `CreatureDisplayID`=66313 AND `CreatureID` IN (107590, 109739);
UPDATE `creature_template_model` SET `Probability`=0 WHERE `CreatureDisplayID`=65062 AND `CreatureID` IN (112229, 112230, 112232, 112233, 112234, 112235, 112236, 112238, 112239, 112240, 112428);
