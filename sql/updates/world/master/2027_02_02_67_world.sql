-- Demons Among Us (40593) as in a retail sniff (12.1.7.71586). "Show me the proof." now plays the client's own scene (1445), in
-- which Jace shows the demons among the guards; when it ends, the player stands in the middle of a battle. It has a phase of
-- its own (5552, as on retail), so the everyday Keep, the funeral and the demon hunter's version are left as they are.
DELETE FROM `spell_script_names` WHERE `spell_id` IN (225500, 225207);
INSERT INTO `spell_script_names` (`spell_id`, `ScriptName`) VALUES
(225500, 'spell_demons_among_us_reveal_the_enemy'),
(225207, 'spell_felblade_assassin_unwavering_assault');

-- Jace's words are the scene's
DELETE FROM `creature_text` WHERE `CreatureID` IN (100675, 101858) AND `GroupID` = 2;

DELETE FROM `phase_name` WHERE `ID` = 5552;
INSERT INTO `phase_name` (`ID`, `Name`) VALUES
(5552, 'Stormwind Keep: the battle of Demons Among Us');
DELETE FROM `phase_area` WHERE `AreaId` = 6292 AND `PhaseId` = 5552;
INSERT INTO `phase_area` (`AreaId`, `PhaseId`, `Comment`) VALUES
(6292, 5552, 'Stormwind Keep: the battle of Demons Among Us');
-- Retail leaves the battle on after the hand-in. Leaving the Keep hides it, and coming back shows it again. When it ends for
-- good is not in the sniffs; here it is with the hand-in of Illidari Allies.
DELETE FROM `conditions` WHERE `SourceTypeOrReferenceId` = 26 AND `SourceGroup` = 5552 AND `SourceEntry` = 6292;
INSERT INTO `conditions` (`SourceTypeOrReferenceId`, `SourceGroup`, `SourceEntry`, `SourceId`, `ElseGroup`, `ConditionTypeOrReference`, `ConditionTarget`, `ConditionValue1`, `ConditionValue2`, `ConditionValue3`, `ConditionStringValue1`, `NegativeCondition`, `ErrorType`, `ErrorTextId`, `ScriptName`, `Comment`) VALUES
(26, 5552, 6292, 0, 0, 48, 0, 285798, 0, 1, '', 0, 0, 0, '', 'Battle of Stormwind Keep: once Jace has revealed the enemy'),
(26, 5552, 6292, 0, 1, 47, 0, 40593, 64, 0, '', 0, 0, 0, '', 'Battle of Stormwind Keep: Demons Among Us turned in'),
(26, 5552, 6292, 0, 1, 47, 0, 44120, 64, 0, '', 1, 0, 0, '', 'Battle of Stormwind Keep: until Illidari Allies is turned in');

-- The guards wear the assassins down and are never beaten themselves (theirs stop at 85% on retail)
DELETE FROM `creature_template_sparring` WHERE `Entry` = 100449;
INSERT INTO `creature_template_sparring` (`Entry`, `NoNPCDamageBelowHealthPct`) VALUES
(100449, 85);

-- The battle: 26 assassins, who come back (their script says when), against 24 guards; the leaders at the throne; the fallen of both sides
DELETE FROM `creature` WHERE `guid` BETWEEN 15190251 AND 15190339;
INSERT INTO `creature` (`guid`, `id`, `map`, `zoneId`, `areaId`, `spawnDifficulties`, `phaseUseFlags`, `PhaseId`, `PhaseGroup`, `equipment_id`, `position_x`, `position_y`, `position_z`, `orientation`, `spawntimesecs`, `wander_distance`, `MovementType`, `unit_flags`, `unit_flags2`, `unit_flags3`, `ScriptName`, `VerifiedBuild`) VALUES
(15190251, 100993, 0, 1519, 6292, '0', 0, 5552, 0, 1, -8371.92, 268.33, 155.43, 4.16, 45, 0, 0, NULL, NULL, NULL, 'npc_demons_among_us_felblade_assassin', 0), -- Felblade Assassin
(15190252, 100993, 0, 1519, 6292, '0', 0, 5552, 0, 1, -8400.30, 209.47, 155.43, 2.08, 45, 0, 0, NULL, NULL, NULL, 'npc_demons_among_us_felblade_assassin', 0), -- Felblade Assassin
(15190253, 100993, 0, 1519, 6292, '0', 0, 5552, 0, 1, -8391.04, 227.30, 155.43, 1.80, 45, 0, 0, NULL, NULL, NULL, 'npc_demons_among_us_felblade_assassin', 0), -- Felblade Assassin
(15190254, 100993, 0, 1519, 6292, '0', 0, 5552, 0, 1, -8389.56, 275.85, 153.73, 2.37, 45, 0, 0, NULL, NULL, NULL, 'npc_demons_among_us_felblade_assassin', 0), -- Felblade Assassin
(15190255, 100993, 0, 1519, 6292, '0', 0, 5552, 0, 1, -8357.30, 263.32, 155.43, 3.13, 45, 0, 0, NULL, NULL, NULL, 'npc_demons_among_us_felblade_assassin', 0), -- Felblade Assassin
(15190256, 100993, 0, 1519, 6292, '0', 0, 5552, 0, 1, -8399.16, 267.51, 153.87, 2.60, 45, 0, 0, NULL, NULL, NULL, 'npc_demons_among_us_felblade_assassin', 0), -- Felblade Assassin
(15190257, 100993, 0, 1519, 6292, '0', 0, 5552, 0, 1, -8324.41, 242.01, 155.43, 2.00, 45, 0, 0, NULL, NULL, NULL, 'npc_demons_among_us_felblade_assassin', 0), -- Felblade Assassin
(15190258, 100993, 0, 1519, 6292, '0', 0, 5552, 0, 1, -8393.41, 230.24, 155.39, 0.61, 45, 0, 0, NULL, NULL, NULL, 'npc_demons_among_us_felblade_assassin', 0), -- Felblade Assassin
(15190259, 100993, 0, 1519, 6292, '0', 0, 5552, 0, 1, -8330.62, 279.97, 156.92, 1.90, 45, 0, 0, NULL, NULL, NULL, 'npc_demons_among_us_felblade_assassin', 0), -- Felblade Assassin
(15190260, 100993, 0, 1519, 6292, '0', 0, 5552, 0, 1, -8366.31, 298.37, 155.43, 5.58, 45, 0, 0, NULL, NULL, NULL, 'npc_demons_among_us_felblade_assassin', 0), -- Felblade Assassin
(15190261, 100993, 0, 1519, 6292, '0', 0, 5552, 0, 1, -8412.98, 281.16, 149.05, 0.43, 45, 0, 0, NULL, NULL, NULL, 'npc_demons_among_us_felblade_assassin', 0), -- Felblade Assassin
(15190262, 100993, 0, 1519, 6292, '0', 0, 5552, 0, 1, -8312.23, 263.26, 155.43, 4.81, 45, 0, 0, NULL, NULL, NULL, 'npc_demons_among_us_felblade_assassin', 0), -- Felblade Assassin
(15190263, 100993, 0, 1519, 6292, '0', 0, 5552, 0, 1, -8401.83, 294.63, 148.15, 4.37, 45, 0, 0, NULL, NULL, NULL, 'npc_demons_among_us_felblade_assassin', 0), -- Felblade Assassin
(15190264, 100993, 0, 1519, 6292, '0', 0, 5552, 0, 1, -8426.99, 218.75, 155.43, 5.86, 45, 0, 0, NULL, NULL, NULL, 'npc_demons_among_us_felblade_assassin', 0), -- Felblade Assassin
(15190265, 100993, 0, 1519, 6292, '0', 0, 5552, 0, 1, -8417.82, 201.39, 155.43, 2.45, 45, 0, 0, NULL, NULL, NULL, 'npc_demons_among_us_felblade_assassin', 0), -- Felblade Assassin
(15190266, 100993, 0, 1519, 6292, '0', 0, 5552, 0, 1, -8330.62, 299.00, 156.92, 5.15, 45, 0, 0, NULL, NULL, NULL, 'npc_demons_among_us_felblade_assassin', 0), -- Felblade Assassin
(15190267, 100993, 0, 1519, 6292, '0', 0, 5552, 0, 1, -8285.70, 222.99, 155.43, 2.10, 45, 0, 0, NULL, NULL, NULL, 'npc_demons_among_us_felblade_assassin', 0), -- Felblade Assassin
(15190268, 100993, 0, 1519, 6292, '0', 0, 5552, 0, 1, -8280.96, 263.22, 155.43, 4.61, 45, 0, 0, NULL, NULL, NULL, 'npc_demons_among_us_felblade_assassin', 0), -- Felblade Assassin
(15190269, 100993, 0, 1519, 6292, '0', 0, 5552, 0, 1, -8315.00, 335.93, 155.39, 5.43, 45, 0, 0, NULL, NULL, NULL, 'npc_demons_among_us_felblade_assassin', 0), -- Felblade Assassin
(15190270, 100993, 0, 1519, 6292, '0', 0, 5552, 0, 1, -8332.23, 318.28, 155.39, 0.67, 45, 0, 0, NULL, NULL, NULL, 'npc_demons_among_us_felblade_assassin', 0), -- Felblade Assassin
(15190271, 100993, 0, 1519, 6292, '0', 0, 5552, 0, 1, -8306.05, 294.10, 156.92, 3.74, 45, 0, 0, NULL, NULL, NULL, 'npc_demons_among_us_felblade_assassin', 0), -- Felblade Assassin
(15190272, 100993, 0, 1519, 6292, '0', 0, 5552, 0, 1, -8286.75, 276.82, 155.39, 0.78, 45, 0, 0, NULL, NULL, NULL, 'npc_demons_among_us_felblade_assassin', 0), -- Felblade Assassin
(15190273, 100993, 0, 1519, 6292, '0', 0, 5552, 0, 1, -8275.58, 284.57, 155.43, 3.62, 45, 0, 0, NULL, NULL, NULL, 'npc_demons_among_us_felblade_assassin', 0), -- Felblade Assassin
(15190274, 100993, 0, 1519, 6292, '0', 0, 5552, 0, 1, -8291.58, 311.97, 155.43, 3.74, 45, 0, 0, NULL, NULL, NULL, 'npc_demons_among_us_felblade_assassin', 0), -- Felblade Assassin
(15190275, 100993, 0, 1519, 6292, '0', 0, 5552, 0, 1, -8413.55, 224.79, 155.43, 6.10, 45, 0, 0, NULL, NULL, NULL, 'npc_demons_among_us_felblade_assassin', 0), -- Felblade Assassin
(15190276, 100993, 0, 1519, 6292, '0', 0, 5552, 0, 1, -8350.23, 304.01, 155.43, 0.66, 45, 0, 0, NULL, NULL, NULL, 'npc_demons_among_us_felblade_assassin', 0), -- Felblade Assassin
(15190277, 100449, 0, 1519, 6292, '0', 0, 5552, 0, 1, -8359.75, 262.91, 155.43, 6.13, 300, 0, 0, NULL, NULL, NULL, 'npc_demons_among_us_royal_guard', 0), -- Stormwind Royal Guard
(15190278, 100449, 0, 1519, 6292, '0', 0, 5552, 0, 1, -8390.81, 230.60, 155.39, 3.40, 300, 0, 0, NULL, NULL, NULL, 'npc_demons_among_us_royal_guard', 0), -- Stormwind Royal Guard
(15190279, 100449, 0, 1519, 6292, '0', 0, 5552, 0, 1, -8373.00, 266.59, 155.43, 1.02, 300, 0, 0, NULL, NULL, NULL, 'npc_demons_among_us_royal_guard', 0), -- Stormwind Royal Guard
(15190280, 100449, 0, 1519, 6292, '0', 0, 5552, 0, 1, -8390.87, 277.66, 153.28, 5.43, 300, 0, 0, NULL, NULL, NULL, 'npc_demons_among_us_royal_guard', 0), -- Stormwind Royal Guard
(15190281, 100449, 0, 1519, 6292, '0', 0, 5552, 0, 1, -8401.89, 269.36, 153.17, 5.87, 300, 0, 0, NULL, NULL, NULL, 'npc_demons_among_us_royal_guard', 0), -- Stormwind Royal Guard
(15190282, 100449, 0, 1519, 6292, '0', 0, 5552, 0, 1, -8325.33, 244.01, 155.43, 5.04, 300, 0, 0, NULL, NULL, NULL, 'npc_demons_among_us_royal_guard', 0), -- Stormwind Royal Guard
(15190283, 100449, 0, 1519, 6292, '0', 0, 5552, 0, 1, -8330.14, 277.41, 156.92, 1.94, 300, 0, 0, NULL, NULL, NULL, 'npc_demons_among_us_royal_guard', 0), -- Stormwind Royal Guard
(15190284, 100449, 0, 1519, 6292, '0', 0, 5552, 0, 1, -8331.82, 283.50, 157.00, 5.22, 300, 0, 0, NULL, NULL, NULL, 'npc_demons_among_us_royal_guard', 0), -- Stormwind Royal Guard
(15190285, 100449, 0, 1519, 6292, '0', 0, 5552, 0, 1, -8330.07, 283.93, 157.00, 4.57, 300, 0, 0, NULL, NULL, NULL, 'npc_demons_among_us_royal_guard', 0), -- Stormwind Royal Guard
(15190286, 100449, 0, 1519, 6292, '0', 0, 5552, 0, 1, -8410.72, 281.57, 149.32, 3.01, 300, 0, 0, NULL, NULL, NULL, 'npc_demons_among_us_royal_guard', 0), -- Stormwind Royal Guard
(15190287, 100449, 0, 1519, 6292, '0', 0, 5552, 0, 1, -8313.62, 259.90, 155.39, 1.18, 300, 0, 0, NULL, NULL, NULL, 'npc_demons_among_us_royal_guard', 0), -- Stormwind Royal Guard
(15190288, 100449, 0, 1519, 6292, '0', 0, 5552, 0, 1, -8414.48, 203.60, 155.39, 3.73, 300, 0, 0, NULL, NULL, NULL, 'npc_demons_among_us_royal_guard', 0), -- Stormwind Royal Guard
(15190289, 100449, 0, 1519, 6292, '0', 0, 5552, 0, 1, -8424.98, 220.89, 155.39, 3.80, 300, 0, 0, NULL, NULL, NULL, 'npc_demons_among_us_royal_guard', 0), -- Stormwind Royal Guard
(15190290, 100449, 0, 1519, 6292, '0', 0, 5552, 0, 1, -8402.90, 291.30, 148.74, 1.26, 300, 0, 0, NULL, NULL, NULL, 'npc_demons_among_us_royal_guard', 0), -- Stormwind Royal Guard
(15190291, 100449, 0, 1519, 6292, '0', 0, 5552, 0, 1, -8419.60, 202.86, 155.43, 0.08, 300, 0, 0, NULL, NULL, NULL, 'npc_demons_among_us_royal_guard', 0), -- Stormwind Royal Guard
(15190292, 100449, 0, 1519, 6292, '0', 0, 5552, 0, 1, -8426.71, 217.12, 155.43, 1.32, 300, 0, 0, NULL, NULL, NULL, 'npc_demons_among_us_royal_guard', 0), -- Stormwind Royal Guard
(15190293, 100449, 0, 1519, 6292, '0', 0, 5552, 0, 1, -8287.28, 225.71, 155.43, 5.09, 300, 0, 0, NULL, NULL, NULL, 'npc_demons_among_us_royal_guard', 0), -- Stormwind Royal Guard
(15190294, 100449, 0, 1519, 6292, '0', 0, 5552, 0, 1, -8282.91, 224.60, 155.43, 3.93, 300, 0, 0, NULL, NULL, NULL, 'npc_demons_among_us_royal_guard', 0), -- Stormwind Royal Guard
(15190295, 100449, 0, 1519, 6292, '0', 0, 5552, 0, 1, -8282.45, 260.94, 155.43, 0.99, 300, 0, 0, NULL, NULL, NULL, 'npc_demons_among_us_royal_guard', 0), -- Stormwind Royal Guard
(15190296, 100449, 0, 1519, 6292, '0', 0, 5552, 0, 1, -8307.52, 293.10, 156.92, 0.46, 300, 0, 0, NULL, NULL, NULL, 'npc_demons_among_us_royal_guard', 0), -- Stormwind Royal Guard
(15190297, 100449, 0, 1519, 6292, '0', 0, 5552, 0, 1, -8284.13, 279.39, 155.39, 3.92, 300, 0, 0, NULL, NULL, NULL, 'npc_demons_among_us_royal_guard', 0), -- Stormwind Royal Guard
(15190298, 100449, 0, 1519, 6292, '0', 0, 5552, 0, 1, -8292.60, 308.20, 155.43, 1.20, 300, 0, 0, NULL, NULL, NULL, 'npc_demons_among_us_royal_guard', 0), -- Stormwind Royal Guard
(15190299, 100449, 0, 1519, 6292, '0', 0, 5552, 0, 1, -8294.97, 311.55, 155.43, 0.01, 300, 0, 0, NULL, NULL, NULL, 'npc_demons_among_us_royal_guard', 0), -- Stormwind Royal Guard
(15190300, 100449, 0, 1519, 6292, '0', 0, 5552, 0, 1, -8312.80, 333.41, 155.39, 2.29, 300, 0, 0, NULL, NULL, NULL, 'npc_demons_among_us_royal_guard', 0), -- Stormwind Royal Guard
(15190301, 100973, 0, 1519, 6292, '0', 0, 5552, 0, 1, -8363.59, 232.75, 157.07, 2.27, 300, 0, 0, 512, NULL, NULL, '', 0), -- Anduin Wrynn
(15190302, 100974, 0, 1519, 6292, '0', 0, 5552, 0, 0, -8360.78, 243.83, 155.41, 1.47, 300, 0, 0, 0, NULL, NULL, 'npc_demons_among_us_leader', 0), -- Aysa Cloudsinger
(15190303, 100975, 0, 1519, 6292, '0', 0, 5552, 0, 1, -8359.48, 238.39, 156.16, 1.51, 300, 0, 0, 0, NULL, NULL, 'npc_demons_among_us_leader', 0), -- Falstad Wildhammer
(15190304, 100977, 0, 1519, 6292, '0', 0, 5552, 0, 0, -8374.42, 233.51, 155.42, 2.68, 300, 0, 0, 0, NULL, NULL, 'npc_demons_among_us_leader', 0), -- Malfurion Stormrage
(15190305, 100978, 0, 1519, 6292, '0', 0, 5552, 0, 1, -8371.60, 238.23, 155.39, 2.87, 300, 0, 0, 0, NULL, NULL, 'npc_demons_among_us_leader', 0), -- Gelbin Mekkatorque
(15190306, 100979, 0, 1519, 6292, '0', 0, 5552, 0, 0, -8364.74, 237.82, 156.21, 1.96, 300, 0, 0, 0, NULL, NULL, 'npc_demons_among_us_leader', 0), -- Moira Thaurissan
(15190307, 100980, 0, 1519, 6292, '0', 0, 5552, 0, 1, -8369.16, 233.30, 156.21, 2.65, 300, 0, 0, 0, NULL, NULL, 'npc_demons_among_us_leader', 0), -- Tyrande Whisperwind
(15190308, 100981, 0, 1519, 6292, '0', 0, 5552, 0, 1, -8360.50, 234.10, 157.07, 2.79, 300, 0, 0, 0, NULL, NULL, 'npc_demons_among_us_leader', 0), -- Prophet Velen
(15190309, 102554, 0, 1519, 6292, '0', 0, 5552, 0, 1, -8365.85, 242.10, 155.40, 1.70, 300, 0, 0, 0, NULL, NULL, 'npc_demons_among_us_leader', 0), -- Muradin Bronzebeard
(15190310, 101055, 0, 1519, 6292, '0', 0, 5552, 0, 1, -8370.27, 240.84, 155.40, 2.29, 300, 0, 0, 0, NULL, NULL, 'npc_demons_among_us_leader', 0), -- Jace Darkweaver
(15190311, 100399, 0, 1519, 6292, '0', 0, 5552, 0, 1, -8268.33, 236.30, 155.43, 2.23, 300, 0, 0, 512, NULL, NULL, '', 0), -- Magus Solgaze
(15190312, 100993, 0, 1519, 6292, '0', 0, 5552, 0, 1, -8357.05, 244.14, 155.43, 5.00, 300, 0, 0, 768, 2049, NULL, '', 0), -- Felblade Assassin, fallen
(15190313, 100993, 0, 1519, 6292, '0', 0, 5552, 0, 1, -8380.24, 245.90, 155.43, 3.18, 300, 0, 0, 768, 2049, NULL, '', 0), -- Felblade Assassin, fallen
(15190314, 100993, 0, 1519, 6292, '0', 0, 5552, 0, 1, -8367.43, 248.30, 155.43, 1.82, 300, 0, 0, 768, 2049, NULL, '', 0), -- Felblade Assassin, fallen
(15190315, 100993, 0, 1519, 6292, '0', 0, 5552, 0, 1, -8370.98, 240.15, 155.40, 3.34, 300, 0, 0, 768, 2049, NULL, '', 0), -- Felblade Assassin, fallen
(15190316, 100993, 0, 1519, 6292, '0', 0, 5552, 0, 1, -8377.53, 231.02, 155.43, 2.82, 300, 0, 0, 768, 2049, NULL, '', 0), -- Felblade Assassin, fallen
(15190317, 100993, 0, 1519, 6292, '0', 0, 5552, 0, 1, -8372.75, 251.32, 155.43, 6.16, 300, 0, 0, 768, 2049, NULL, '', 0), -- Felblade Assassin, fallen
(15190318, 100993, 0, 1519, 6292, '0', 0, 5552, 0, 1, -8381.20, 234.15, 155.43, 0.03, 300, 0, 0, 768, 2049, NULL, '', 0), -- Felblade Assassin, fallen
(15190319, 100449, 0, 1519, 6292, '0', 0, 5552, 0, 1, -8377.60, 238.82, 155.43, 2.33, 300, 0, 0, 768, 2049, NULL, '', 0), -- Stormwind Royal Guard, fallen
(15190320, 100449, 0, 1519, 6292, '0', 0, 5552, 0, 1, -8366.65, 250.79, 155.43, 6.27, 300, 0, 0, 768, 2049, NULL, '', 0), -- Stormwind Royal Guard, fallen
(15190321, 100449, 0, 1519, 6292, '0', 0, 5552, 0, 1, -8369.48, 266.35, 155.43, 4.80, 300, 0, 0, 768, 2049, NULL, '', 0), -- Stormwind Royal Guard, fallen
(15190322, 100449, 0, 1519, 6292, '0', 0, 5552, 0, 1, -8391.76, 229.61, 155.43, 1.18, 300, 0, 0, 768, 2049, NULL, '', 0), -- Stormwind Royal Guard, fallen
(15190323, 100449, 0, 1519, 6292, '0', 0, 5552, 0, 1, -8346.61, 266.67, 155.43, 5.89, 300, 0, 0, 768, 2049, NULL, '', 0), -- Stormwind Royal Guard, fallen
(15190324, 100449, 0, 1519, 6292, '0', 0, 5552, 0, 1, -8391.99, 275.74, 153.38, 5.74, 300, 0, 0, 768, 2049, NULL, '', 0), -- Stormwind Royal Guard, fallen
(15190325, 100449, 0, 1519, 6292, '0', 0, 5552, 0, 1, -8342.91, 274.19, 155.43, 3.92, 300, 0, 0, 768, 2049, NULL, '', 0), -- Stormwind Royal Guard, fallen
(15190326, 100449, 0, 1519, 6292, '0', 0, 5552, 0, 1, -8400.06, 283.11, 150.68, 4.72, 300, 0, 0, 768, 2049, NULL, '', 0), -- Stormwind Royal Guard, fallen
(15190327, 100449, 0, 1519, 6292, '0', 0, 5552, 0, 1, -8419.42, 219.08, 155.43, 0.52, 300, 0, 0, 768, 2049, NULL, '', 0), -- Stormwind Royal Guard, fallen
(15190328, 100449, 0, 1519, 6292, '0', 0, 5552, 0, 1, -8415.37, 203.17, 155.43, 3.09, 300, 0, 0, 768, 2049, NULL, '', 0), -- Stormwind Royal Guard, fallen
(15190329, 100449, 0, 1519, 6292, '0', 0, 5552, 0, 1, -8412.94, 285.59, 148.19, 0.52, 300, 0, 0, 768, 2049, NULL, '', 0), -- Stormwind Royal Guard, fallen
(15190330, 100449, 0, 1519, 6292, '0', 0, 5552, 0, 1, -8410.11, 299.94, 147.10, 3.81, 300, 0, 0, 768, 2049, NULL, '', 0), -- Stormwind Royal Guard, fallen
(15190331, 100754, 0, 1519, 6292, '0', 0, 5552, 0, 1, -8393.57, 245.25, 155.43, 3.05, 300, 0, 0, 768, 2049, NULL, '', 0), -- Stormwind Royal Guard, fallen
(15190332, 100754, 0, 1519, 6292, '0', 0, 5552, 0, 1, -8392.50, 251.16, 155.43, 5.04, 300, 0, 0, 768, 2049, NULL, '', 0), -- Stormwind Royal Guard, fallen
-- The three fights in the Petitioner's Chamber. Retail has neither its portal nor these any more: number and places are from a video of
-- August 2016 (https://www.youtube.com/watch?v=pvE0wy1zNtU, 1:40 to 2:00), measured against the room's model; good to two or three yards.
(15190333, 100993, 0, 1519, 6292, '0', 0, 5552, 0, 1, -8391.83, 334.18, 147.09, 5.11, 45, 0, 0, NULL, NULL, NULL, 'npc_demons_among_us_felblade_assassin', 0), -- Felblade Assassin, far corner
(15190334, 100993, 0, 1519, 6292, '0', 0, 5552, 0, 1, -8383.36, 319.20, 147.09, 4.68, 45, 0, 0, NULL, NULL, NULL, 'npc_demons_among_us_felblade_assassin', 0), -- Felblade Assassin, at the portal
(15190335, 100993, 0, 1519, 6292, '0', 0, 5552, 0, 1, -8407.00, 323.53, 147.09, 5.83, 45, 0, 0, NULL, NULL, NULL, 'npc_demons_among_us_felblade_assassin', 0), -- Felblade Assassin, near corner
(15190336, 100449, 0, 1519, 6292, '0', 0, 5552, 0, 1, -8390.72, 331.49, 147.09, 1.96, 300, 0, 0, NULL, NULL, NULL, 'npc_demons_among_us_royal_guard', 0), -- Stormwind Royal Guard, far corner
(15190337, 100449, 0, 1519, 6292, '0', 0, 5552, 0, 1, -8388.27, 334.20, 147.09, 3.15, 300, 0, 0, NULL, NULL, NULL, 'npc_demons_among_us_royal_guard', 0), -- Stormwind Royal Guard, far corner
(15190338, 100449, 0, 1519, 6292, '0', 0, 5552, 0, 1, -8383.45, 316.57, 147.09, 1.54, 300, 0, 0, NULL, NULL, NULL, 'npc_demons_among_us_royal_guard', 0), -- Stormwind Royal Guard, at the portal
(15190339, 100449, 0, 1519, 6292, '0', 0, 5552, 0, 1, -8404.09, 322.13, 147.09, 2.69, 300, 0, 0, NULL, NULL, NULL, 'npc_demons_among_us_royal_guard', 0); -- Stormwind Royal Guard, near corner

-- The leaders were level 3, too low to hit an assassin. As Jace (101055), who stands with them.
UPDATE `creature_template_difficulty` SET `MinLevel` = 100, `MaxLevel` = 100, `LevelScalingMin` = 98, `LevelScalingMax` = 100, `HealthScalingExpansion` = 6
WHERE `Entry` IN (100974, 100975, 100977, 100978, 100979, 100980, 100981, 102554) AND `DifficultyID` = 0 AND `MaxLevel` = 3;

DELETE FROM `creature_addon` WHERE `guid` BETWEEN 15190251 AND 15190339;
INSERT INTO `creature_addon` (`guid`, `SheathState`, `emote`, `auras`) VALUES
(15190301, 1, 333, ''),
(15190302, 1, 510, ''),
(15190303, 1, 386, ''),
(15190304, 1, 333, ''),
(15190305, 1, 333, ''),
(15190306, 1, 333, ''),
(15190307, 1, 376, ''),
(15190308, 1, 425, ''),
(15190309, 1, 333, ''),
(15190310, 1, 333, ''),
(15190311, 1, 425, ''),
(15190312, 1, 0, '29266'),
(15190313, 1, 0, '29266'),
(15190314, 1, 0, '29266'),
(15190315, 1, 0, '29266'),
(15190316, 1, 0, '29266'),
(15190317, 1, 0, '29266'),
(15190318, 1, 0, '29266'),
(15190319, 1, 0, '29266'),
(15190320, 1, 0, '29266'),
(15190321, 1, 0, '29266'),
(15190322, 1, 0, '29266'),
(15190323, 1, 0, '29266'),
(15190324, 1, 0, '29266'),
(15190325, 1, 0, '29266'),
(15190326, 1, 0, '29266'),
(15190327, 1, 0, '29266'),
(15190328, 1, 0, '29266'),
(15190329, 1, 0, '29266'),
(15190330, 1, 0, '29266'),
(15190331, 1, 0, '29266'),
(15190332, 1, 0, '29266');

-- The portals belong to the battle. The Courtyard's is moved to its retail place. The other is not on retail any more, and stood just
-- inside the chamber's doorway; it belongs at the back of the room (the same video, 1:39 to 1:52; warcraft.wiki.gg gives the same
-- place, 80.6, 33.1). It faces as the Courtyard's does.
UPDATE `gameobject` SET `PhaseId` = 5552, `position_x` = -8318.19, `position_y` = 290.90, `position_z` = 156.83, `orientation` = 3.8, `rotation2` = 0.946300, `rotation3` = -0.323290 WHERE `guid` = 15190003 AND `id` = 246706;
UPDATE `gameobject` SET `PhaseId` = 5552, `position_x`=-8377.8, `position_y`=323.3, `position_z`=147.01, `orientation`=3.8135, `rotation0`=0, `rotation1`=0, `rotation2`=0.944096, `rotation3`=-0.32967 WHERE `guid`=15190004 AND `id`=246707;
-- Their animation (3761): opens, and stays open
DELETE FROM `gameobject_template_addon` WHERE `entry` IN (246706, 246707);
INSERT INTO `gameobject_template_addon` (`entry`, `AIAnimKitID`) VALUES
(246706, 3761),
(246707, 3761);

-- The coffin and the flowers around it stand in the battle too
UPDATE `gameobject` SET `phaseUseFlags` = 1 WHERE (`guid` = 15190200 AND `id` = 245640) OR (`guid` BETWEEN 15190314 AND 15190397 AND `id` = 245649);

-- Who sees what: the court and the funeral go as the scene starts; the battle's own come with its phase
DELETE FROM `conditions` WHERE `SourceTypeOrReferenceId` = 32 AND ((`SourceGroup` = 3 AND `SourceEntry` = 100449) OR (`SourceGroup` = 5 AND `SourceEntry` IN (245640, 245649)));
DELETE FROM `conditions` WHERE `SourceTypeOrReferenceId` = 32 AND `ElseGroup` = 0 AND `ConditionTypeOrReference` = 1 AND `ConditionValue1` = 225500;
DELETE FROM `conditions` WHERE `SourceTypeOrReferenceId` = 32 AND `SourceGroup` = 3 AND ((`SourceEntry` IN (100993, 100978, 100980, 100981) AND `ElseGroup` = 1) OR (`SourceEntry` = 100973 AND `ElseGroup` = 3));
INSERT INTO `conditions` (`SourceTypeOrReferenceId`, `SourceGroup`, `SourceEntry`, `SourceId`, `ElseGroup`, `ConditionTypeOrReference`, `ConditionTarget`, `ConditionValue1`, `ConditionValue2`, `ConditionValue3`, `ConditionStringValue1`, `NegativeCondition`, `ErrorType`, `ErrorTextId`, `ScriptName`, `Comment`) VALUES
(32, 3, 100429, 0, 0, 1, 0, 225500, 0, 0, '', 1, 0, 0, '', 'Anduin (court): not while Jace reveals the enemy'),
(32, 3, 100454, 0, 0, 1, 0, 225500, 0, 0, '', 1, 0, 0, '', 'Muradin (court): not while Jace reveals the enemy'),
(32, 3, 100455, 0, 0, 1, 0, 225500, 0, 0, '', 1, 0, 0, '', 'Moira (court): not while Jace reveals the enemy'),
(32, 3, 100456, 0, 0, 1, 0, 225500, 0, 0, '', 1, 0, 0, '', 'Falstad (court): not while Jace reveals the enemy'),
(32, 3, 100457, 0, 0, 1, 0, 225500, 0, 0, '', 1, 0, 0, '', 'Malfurion (court): not while Jace reveals the enemy'),
(32, 3, 100458, 0, 0, 1, 0, 225500, 0, 0, '', 1, 0, 0, '', 'Tyrande (court): not while Jace reveals the enemy'),
(32, 3, 100460, 0, 0, 1, 0, 225500, 0, 0, '', 1, 0, 0, '', 'Velen (court): not while Jace reveals the enemy'),
(32, 3, 100471, 0, 0, 1, 0, 225500, 0, 0, '', 1, 0, 0, '', 'Gelbin (court): not while Jace reveals the enemy'),
(32, 3, 100472, 0, 0, 1, 0, 225500, 0, 0, '', 1, 0, 0, '', 'Aysa (court): not while Jace reveals the enemy'),
(32, 3, 100501, 0, 0, 1, 0, 225500, 0, 0, '', 1, 0, 0, '', 'Weary-Eyed Mourner: not while Jace reveals the enemy'),
(32, 3, 100675, 0, 0, 1, 0, 225500, 0, 0, '', 1, 0, 0, '', 'Jace (standing): not while he reveals the enemy'),
(32, 5, 245687, 0, 0, 1, 0, 225500, 0, 0, '', 1, 0, 0, '', 'Large Wreath (funeral): not while Jace reveals the enemy'),
(32, 3, 100449, 0, 0, 47, 0, 40517, 74, 0, '', 0, 0, 0, '', 'Stormwind Royal Guard: from The Fallen Lion on'),
(32, 3, 100449, 0, 0, 47, 0, 40593, 66, 0, '', 1, 0, 0, '', 'Stormwind Royal Guard: not once Demons Among Us is done'),
(32, 3, 100449, 0, 0, 48, 0, 285798, 0, 1, '', 1, 0, 0, '', 'Stormwind Royal Guard: until Jace reveals the enemy'),
(32, 3, 100449, 0, 0, 1, 0, 225500, 0, 0, '', 1, 0, 0, '', 'Stormwind Royal Guard: not while Jace reveals the enemy'),
(32, 3, 100449, 0, 1, 26, 0, 5552, 0, 0, '', 0, 0, 0, '', 'Stormwind Royal Guard: in the battle of the Keep'),
(32, 5, 245640, 0, 0, 47, 0, 40517, 74, 0, '', 0, 0, 0, '', 'Varian''s Coffin: from The Fallen Lion on'),
(32, 5, 245640, 0, 0, 47, 0, 40593, 66, 0, '', 1, 0, 0, '', 'Varian''s Coffin: not once Demons Among Us is done'),
(32, 5, 245640, 0, 0, 48, 0, 285798, 0, 1, '', 1, 0, 0, '', 'Varian''s Coffin: until Jace reveals the enemy'),
(32, 5, 245640, 0, 0, 1, 0, 225500, 0, 0, '', 1, 0, 0, '', 'Varian''s Coffin: not while Jace reveals the enemy'),
(32, 5, 245640, 0, 1, 26, 0, 5552, 0, 0, '', 0, 0, 0, '', 'Varian''s Coffin: in the battle of the Keep'),
(32, 5, 245649, 0, 0, 47, 0, 40517, 74, 0, '', 0, 0, 0, '', 'Flowers (funeral): from The Fallen Lion on'),
(32, 5, 245649, 0, 0, 47, 0, 40593, 66, 0, '', 1, 0, 0, '', 'Flowers (funeral): not once Demons Among Us is done'),
(32, 5, 245649, 0, 0, 48, 0, 285798, 0, 1, '', 1, 0, 0, '', 'Flowers (funeral): until Jace reveals the enemy'),
(32, 5, 245649, 0, 0, 1, 0, 225500, 0, 0, '', 1, 0, 0, '', 'Flowers (funeral): not while Jace reveals the enemy'),
(32, 5, 245649, 0, 1, 26, 0, 5552, 0, 0, '', 0, 0, 0, '', 'Flowers (funeral): in the battle of the Keep'),
(32, 3, 100993, 0, 1, 26, 0, 5552, 0, 0, '', 0, 0, 0, '', 'Felblade Assassin: in the battle of the Keep'),
(32, 3, 100973, 0, 3, 26, 0, 5552, 0, 0, '', 0, 0, 0, '', 'Anduin: in the battle of the Keep'),
(32, 3, 100978, 0, 1, 26, 0, 5552, 0, 0, '', 0, 0, 0, '', 'Gelbin Mekkatorque: in the battle of the Keep'),
(32, 3, 100980, 0, 1, 26, 0, 5552, 0, 0, '', 0, 0, 0, '', 'Tyrande Whisperwind: in the battle of the Keep'),
(32, 3, 100981, 0, 1, 26, 0, 5552, 0, 0, '', 0, 0, 0, '', 'Prophet Velen: in the battle of the Keep');
