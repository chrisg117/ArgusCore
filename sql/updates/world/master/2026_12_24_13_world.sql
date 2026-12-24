-- Broken Shore scenario (map 1460), Alliance side: Highlord Tirion Fordring, Krosus and Gul'dan, as in a retail sniff (12.1.7.71586). It is one
-- run, of a later version than this server's: what is here was checked against the client data of 7.3.5.

DELETE FROM `conversation_template` WHERE `Id` IN (1788, 1794, 3581, 3582, 3583, 3584, 3585, 3591);
DELETE FROM `conversation_actors` WHERE `ConversationId` IN (1788, 1794, 3581, 3582, 3583, 3584, 3585, 3591);
DELETE FROM `conversation_line_template` WHERE `Id` IN (3805, 7966, 3813, 3804, 7967, 3828, 3826, 8001, 8002, 8008, 8003, 8004, 8005, 8006, 8009, 8010, 8011, 8013, 8012, 8021, 8014, 8032, 8033, 8034);
INSERT INTO `conversation_template` (`Id`, `FirstLineID`, `LastLineEndTime`, `Flags`, `ScriptName`, `VerifiedBuild`) VALUES
(1788, 3805, 34949, 4, '', 0),
(1794, 7967, 16667, 4, '', 0),
(3581, 8001, 12939, 4, '', 0),
(3582, 8003, 8554, 4, '', 0),
(3583, 8005, 7926, 4, '', 0),
(3584, 8009, 13687, 4, '', 0),
(3585, 8013, 11887, 4, '', 0),
(3591, 8032, 27217, 4, '', 0);

INSERT INTO `conversation_actors` (`ConversationId`, `ConversationActorId`, `ConversationActorGuid`, `Idx`, `CreatureId`, `CreatureDisplayInfoId`, `NoActorObject`, `ActivePlayerObject`, `VerifiedBuild`) VALUES
(1788, 47730, 14600300, 0, 0, 0, 0, 0, 0), -- King Varian Wrynn
(1788, 48139, 14601400, 1, 0, 0, 0, 0, 0), -- Lady Sylvanas Windrunner
(1788, 48365, 14600600, 2, 0, 0, 0, 0, 0), -- Highlord Tirion Fordring
(1788, 52369, 14600601, 3, 0, 0, 0, 0, 0), -- Gul'dan
(1794, 48116, 14601401, 0, 0, 0, 0, 0, 0), -- Thrall
(1794, 47538, 14601100, 1, 0, 0, 0, 0, 0), -- Lady Jaina Proudmoore
(1794, 52369, 14600601, 2, 0, 0, 0, 0, 0), -- Gul'dan
(3581, 47730, 14600300, 0, 0, 0, 0, 0, 0), -- King Varian Wrynn
(3581, 48139, 14601400, 1, 0, 0, 0, 0, 0), -- Lady Sylvanas Windrunner
(3581, 47538, 14601100, 2, 0, 0, 0, 0, 0), -- Lady Jaina Proudmoore
(3582, 48139, 14601400, 0, 0, 0, 0, 0, 0), -- Lady Sylvanas Windrunner
(3582, 47730, 14600300, 1, 0, 0, 0, 0, 0), -- King Varian Wrynn
(3583, 47730, 14600300, 0, 0, 0, 0, 0, 0), -- King Varian Wrynn
(3583, 48139, 14601400, 1, 0, 0, 0, 0, 0), -- Lady Sylvanas Windrunner
(3584, 47730, 14600300, 0, 0, 0, 0, 0, 0), -- King Varian Wrynn
(3584, 48139, 14601400, 1, 0, 0, 0, 0, 0), -- Lady Sylvanas Windrunner
(3585, 48139, 14601400, 0, 0, 0, 0, 0, 0), -- Lady Sylvanas Windrunner
(3585, 47730, 14600300, 1, 0, 0, 0, 0, 0), -- King Varian Wrynn
(3591, 47730, 14600300, 0, 0, 0, 0, 0, 0), -- King Varian Wrynn
(3591, 48139, 14601400, 1, 0, 0, 0, 0, 0), -- Lady Sylvanas Windrunner
(3591, 52369, 14600601, 2, 0, 0, 0, 0, 0); -- Gul'dan

INSERT INTO `conversation_line_template` (`Id`, `StartTime`, `UiCameraID`, `ActorIdx`, `Flags`, `VerifiedBuild`) VALUES
(3805, 0, 0, 0, 0, 0),
(7966, 1990, 0, 1, 0, 0),
(3813, 6458, 0, 2, 0, 0),
(3804, 12128, 0, 3, 0, 0),
(7967, 0, 0, 0, 0, 0),
(3828, 2295, 0, 1, 0, 0),
(3826, 4116, 0, 2, 0, 0),
(8001, 0, 0, 0, 0, 0),
(8002, 3186, 0, 1, 0, 0),
(8008, 9055, 0, 2, 0, 0),
(8003, 0, 0, 0, 0, 0),
(8004, 3214, 0, 1, 0, 0),
(8005, 0, 0, 0, 0, 0),
(8006, 3617, 0, 1, 0, 0),
(8009, 0, 0, 0, 0, 0),
(8010, 3316, 0, 1, 0, 0),
(8011, 10299, 0, 0, 0, 0),
(8013, 0, 0, 0, 0, 0),
(8012, 3459, 0, 1, 0, 0),
(8021, 7121, 0, 0, 0, 0),
(8014, 9853, 0, 1, 0, 0),
(8032, 0, 0, 0, 0, 0),
(8033, 8401, 0, 1, 0, 0),
(8034, 12511, 0, 2, 0, 0);

DELETE FROM `creature_text` WHERE `CreatureID`=90713 AND `GroupID` IN (9, 10, 11, 13, 14, 15, 16, 17, 18, 19, 20, 23);
DELETE FROM `creature_text` WHERE `CreatureID`=90714 AND `GroupID` IN (15, 16, 17, 18);
DELETE FROM `creature_text` WHERE `CreatureID`=90709 AND `GroupID` IN (0, 1, 2, 3, 4, 5, 6, 7);
DELETE FROM `creature_text` WHERE `CreatureID`=90711 AND `GroupID` IN (0);
DELETE FROM `creature_text` WHERE `CreatureID`=91951 AND `GroupID` IN (0);
DELETE FROM `creature_text` WHERE `CreatureID`=94276 AND `GroupID` IN (0, 2, 5);

-- The three of the Legion's lords who speak
DELETE FROM `creature_text` WHERE `CreatureID` IN (105179, 91902, 90688, 93719);
INSERT INTO `creature_text` (`CreatureID`, `GroupID`, `ID`, `Text`, `Type`, `Language`, `Probability`, `Emote`, `Duration`, `Sound`, `BroadcastTextId`, `TextRange`, `comment`) VALUES
(105179, 0, 0, 'We return.', 14, 0, 100, 0, 0, 0, 99303, 0, 'Lord Jaraxxus - Stop Gul''dan'),
(91902, 0, 0, 'To conquer this puny world.', 14, 0, 100, 0, 0, 0, 99304, 0, 'Brutallus - Stop Gul''dan'),
(90688, 0, 0, 'And burn it to a husk.', 14, 0, 100, 0, 0, 0, 99305, 0, 'Tichondrius the Darkener - Stop Gul''dan');

-- What they carry
DELETE FROM `creature_equip_template` WHERE `ID`=1 AND `CreatureID` IN (90708, 90709, 90710, 90711, 91951, 97526, 105163, 105164, 105165, 105166, 105179, 105200, 105205, 105206, 112920, 113034, 114479);
INSERT INTO `creature_equip_template` (`CreatureID`, `ID`, `ItemID1`, `ItemID2`, `ItemID3`, `VerifiedBuild`) VALUES
(90708, 1, 140776, 0, 14118, 0), -- Vol'jin
(90709, 1, 2179, 0, 42775, 0), -- Lady Sylvanas Windrunner
(90710, 1, 58367, 0, 0, 0), -- Baine Bloodhoof
(90711, 1, 140777, 0, 0, 0), -- Thrall
(91951, 1, 13262, 0, 0, 0), -- Highlord Tirion Fordring
(97526, 1, 5286, 5286, 0, 0), -- Deathguard Elite
(105163, 1, 127648, 0, 0, 0), -- Destromath
(105164, 1, 138754, 0, 0, 0), -- Felgard Legionnaire
(105165, 1, 138755, 0, 0, 0), -- Felgard Legionnaire
(105166, 1, 127648, 0, 0, 0), -- Gorgonnash
(105179, 1, 43619, 0, 0, 0), -- Lord Jaraxxus
(105200, 1, 138753, 0, 0, 0), -- Felguard Invader
(105205, 1, 140159, 0, 0, 0), -- Mo'arg Spinebreaker
(105206, 1, 132920, 132920, 0, 0), -- Wrathguard Dreadblade
(112920, 1, 0, 0, 97227, 0), -- Dark Ranger
(113034, 1, 13631, 0, 0, 0), -- Darkspear Headhunter
(114479, 1, 53098, 0, 0, 0); -- Silvermoon Blood Knight

-- The Legion before Gul'dan, and the demons that Krosus's fel fire brings to the Alliance's ledge
UPDATE `creature_template` SET `faction`=2780 WHERE `entry` IN (105199, 105200, 105205, 105206, 111074, 113130, 113131, 113132);
UPDATE `creature_template_difficulty` SET `MinLevel`=98, `MaxLevel`=110, `LevelScalingMin`=98, `LevelScalingMax`=110 WHERE `DifficultyID`=0 AND `Entry` IN (105199, 105200, 105205, 105206, 111074, 113130, 113131, 113132);
UPDATE `creature_template` SET `faction`=2780 WHERE `entry` IN (90688, 91902, 92558, 105163, 105164, 105165, 105166, 105167, 105168, 105169, 105170, 105171, 105174, 105175, 105176, 105179, 105180, 105181, 105182, 105183, 105185, 105186, 105187, 105188, 105189, 105190, 105192, 105196, 105197, 111079, 111080, 111085, 111087, 111088, 111089, 111148, 111149, 111152, 111153, 111154, 111155, 111156, 111157, 111165, 111167, 111171, 111173, 111174, 111175);
UPDATE `creature_template_difficulty` SET `MinLevel`=98, `MaxLevel`=110, `LevelScalingMin`=98, `LevelScalingMax`=110 WHERE `DifficultyID`=0 AND `Entry` IN (90688, 91902, 92558, 105163, 105164, 105165, 105166, 105167, 105168, 105169, 105170, 105171, 105174, 105175, 105176, 105179, 105180, 105181, 105182, 105183, 105185, 105186, 105187, 105188, 105189, 105190, 105192, 105196, 105197, 111079, 111080, 111085, 111087, 111088, 111089, 111148, 111149, 111152, 111153, 111154, 111155, 111156, 111157, 111165, 111167, 111171, 111173, 111174, 111175);

-- Where Gul'dan's demons appear: 1 and 2 are the rows that are fought, 3 is the Legion behind them, and 4 to 7
-- are its lords, who come in four groups
DELETE FROM `creature_summon_groups` WHERE `summonerId`=1460 AND `summonerType`=2;
INSERT INTO `creature_summon_groups` (`summonerId`, `summonerType`, `groupId`, `entry`, `position_x`, `position_y`, `position_z`, `orientation`, `summonType`, `summonTime`, `Comment`) VALUES
(1460, 2, 1, 105200, 1647.69, 1689.23, 77.454, 2.557, 6, 60000, 'Felguard Invader'),
(1460, 2, 1, 105200, 1641.69, 1683.99, 77.613, 2.363, 6, 60000, 'Felguard Invader'),
(1460, 2, 1, 105200, 1635.53, 1679.14, 77.696, 2.164, 6, 60000, 'Felguard Invader'),
(1460, 2, 1, 105200, 1636.85, 1683.26, 77.556, 2.256, 6, 60000, 'Felguard Invader'),
(1460, 2, 1, 105200, 1624.78, 1670.66, 77.53, 1.84, 6, 60000, 'Felguard Invader'),
(1460, 2, 1, 105200, 1629.7, 1674.74, 77.311, 1.984, 6, 60000, 'Felguard Invader'),
(1460, 2, 1, 105200, 1653, 1693.53, 77.53, 2.707, 6, 60000, 'Felguard Invader'),
(1460, 2, 1, 105200, 1657.62, 1697.14, 77.53, 2.819, 6, 60000, 'Felguard Invader'),
(1460, 2, 1, 105200, 1662.31, 1700.83, 77.53, 2.919, 6, 60000, 'Felguard Invader'),
(1460, 2, 1, 105199, 1647.94, 1697.38, 77.53, 2.367, 6, 60000, 'Felstalker Dreadhound'),
(1460, 2, 1, 105199, 1615.27, 1671.27, 77.53, 2.244, 6, 60000, 'Felstalker Dreadhound'),
(1460, 2, 1, 111074, 1619.85, 1672.37, 77.53, 2.272, 6, 60000, 'Grinning Shadowstalker'),
(1460, 2, 1, 111074, 1609.96, 1665.35, 77.53, 2.353, 6, 60000, 'Grinning Shadowstalker'),
(1460, 2, 1, 105200, 1615.47, 1663.36, 77.53, 1.613, 6, 60000, 'Felguard Invader'),
(1460, 2, 1, 111074, 1661.76, 1706.44, 77.53, 2.378, 6, 60000, 'Grinning Shadowstalker'),
(1460, 2, 1, 111074, 1652.12, 1698.98, 77.53, 2.425, 6, 60000, 'Grinning Shadowstalker'),
(1460, 2, 1, 111074, 1631.63, 1683, 77.75, 2.309, 6, 60000, 'Grinning Shadowstalker'),
(1460, 2, 1, 105199, 1644.15, 1694.58, 77.425, 2.357, 6, 60000, 'Felstalker Dreadhound'),
(1460, 2, 1, 105199, 1654.11, 1702.06, 77.53, 2.229, 6, 60000, 'Felstalker Dreadhound'),
(1460, 2, 1, 105200, 1620.09, 1666.97, 77.53, 1.718, 6, 60000, 'Felguard Invader'),
(1460, 2, 1, 105199, 1624.8, 1677.91, 77.464, 2.303, 6, 60000, 'Felstalker Dreadhound'),
(1460, 2, 1, 105199, 1621.48, 1675.9, 77.53, 2.334, 6, 60000, 'Felstalker Dreadhound'),
(1460, 2, 1, 105199, 1611.69, 1668.72, 77.53, 2.412, 6, 60000, 'Felstalker Dreadhound'),
(1460, 2, 1, 105199, 1657.46, 1704.57, 77.53, 2.284, 6, 60000, 'Felstalker Dreadhound'),
(1460, 2, 1, 111074, 1637.72, 1688.25, 77.569, 2.218, 6, 60000, 'Grinning Shadowstalker'),
(1460, 2, 1, 105200, 1667.23, 1704.91, 77.53, 3.012, 6, 60000, 'Felguard Invader'),
(1460, 2, 1, 105200, 1610.15, 1659.06, 77.53, 1.509, 6, 60000, 'Felguard Invader'),
(1460, 2, 1, 105199, 1665.22, 1710.16, 77.53, 2.18, 6, 60000, 'Felstalker Dreadhound'),
(1460, 2, 1, 105199, 1606.07, 1663.54, 77.53, 2.281, 6, 60000, 'Felstalker Dreadhound'),
(1460, 2, 1, 105199, 1603.78, 1659.85, 77.53, 2.491, 6, 60000, 'Felstalker Dreadhound'),
(1460, 2, 1, 105199, 1668.94, 1711.16, 77.53, 2.257, 6, 60000, 'Felstalker Dreadhound'),
(1460, 2, 2, 105206, 1646.42, 1673.36, 77.73, 2.117, 6, 60000, 'Wrathguard Dreadblade'),
(1460, 2, 2, 105206, 1659.02, 1684.14, 77.53, 2.242, 6, 60000, 'Wrathguard Dreadblade'),
(1460, 2, 2, 105206, 1652.76, 1679.37, 77.5, 2.146, 6, 60000, 'Wrathguard Dreadblade'),
(1460, 2, 2, 105206, 1637.48, 1667.44, 77.833, 2.299, 6, 60000, 'Wrathguard Dreadblade'),
(1460, 2, 2, 105206, 1630.89, 1661.45, 77.53, 2.255, 6, 60000, 'Wrathguard Dreadblade'),
(1460, 2, 2, 105206, 1622.97, 1655.15, 77.53, 2.277, 6, 60000, 'Wrathguard Dreadblade'),
(1460, 2, 2, 105205, 1612.94, 1646.54, 77.53, 1.765, 6, 60000, 'Mo''arg Spinebreaker'),
(1460, 2, 2, 105206, 1665.42, 1689.71, 77.53, 2.699, 6, 60000, 'Wrathguard Dreadblade'),
(1460, 2, 2, 105205, 1675.13, 1696.59, 77.53, 2.624, 6, 60000, 'Mo''arg Spinebreaker'),
(1460, 2, 2, 105206, 1644.08, 1662.91, 77.816, 2.104, 6, 60000, 'Wrathguard Dreadblade'),
(1460, 2, 2, 105206, 1654.5, 1671.39, 77.961, 2.257, 6, 60000, 'Wrathguard Dreadblade'),
(1460, 2, 3, 105165, 1689.91, 1705.76, 77.616, 2.674, 6, 60000, 'Felgard Legionnaire'),
(1460, 2, 3, 105164, 1603.45, 1642.54, 77.53, 1.811, 6, 60000, 'Felgard Legionnaire'),
(1460, 2, 3, 111087, 1624.02, 1637.09, 77.53, 1.918, 6, 60000, 'Hakkar the Houndmaster'),
(1460, 2, 3, 105167, 1632.52, 1639.61, 77.53, 2.193, 6, 60000, 'Imp Mother Fecunda'),
(1460, 2, 3, 105196, 1672.01, 1673.23, 77.608, 2.397, 6, 60000, 'Brogozog'),
(1460, 2, 3, 111171, 1685.03, 1689.74, 77.53, 2.397, 6, 60000, 'Carnivore'),
(1460, 2, 3, 105164, 1633.51, 1655.89, 77.53, 2.099, 6, 60000, 'Felgard Legionnaire'),
(1460, 2, 3, 105165, 1668.28, 1680.93, 77.53, 2.429, 6, 60000, 'Felgard Legionnaire'),
(1460, 2, 3, 105164, 1684.76, 1701.42, 77.543, 2.628, 6, 60000, 'Felgard Legionnaire'),
(1460, 2, 3, 105165, 1685.37, 1695.25, 77.53, 2.591, 6, 60000, 'Felgard Legionnaire'),
(1460, 2, 3, 111088, 1683.84, 1682.08, 77.53, 2.547, 6, 60000, 'Lord Perdition'),
(1460, 2, 3, 105164, 1669.29, 1687.65, 77.53, 2.474, 6, 60000, 'Felgard Legionnaire'),
(1460, 2, 3, 105165, 1609.88, 1639.35, 77.53, 1.871, 6, 60000, 'Felgard Legionnaire'),
(1460, 2, 3, 105164, 1660.54, 1681.59, 77.53, 2.393, 6, 60000, 'Felgard Legionnaire'),
(1460, 2, 3, 105164, 1612.94, 1646.02, 77.53, 1.908, 6, 60000, 'Felgard Legionnaire'),
(1460, 2, 3, 105165, 1630.45, 1649.22, 77.53, 2.054, 6, 60000, 'Felgard Legionnaire'),
(1460, 2, 3, 111155, 1675.16, 1679.14, 77.53, 2.397, 6, 60000, 'Makaan the Malevolent'),
(1460, 2, 3, 105164, 1623.58, 1649.75, 77.53, 2.009, 6, 60000, 'Felgard Legionnaire'),
(1460, 2, 3, 105165, 1677.18, 1687.49, 77.53, 2.509, 6, 60000, 'Felgard Legionnaire'),
(1460, 2, 3, 105164, 1677.29, 1694.12, 77.53, 2.551, 6, 60000, 'Felgard Legionnaire'),
(1460, 2, 3, 111157, 1627.59, 1644.75, 77.53, 1.906, 6, 60000, 'Pilik'),
(1460, 2, 3, 105165, 1620.52, 1643.08, 77.53, 1.967, 6, 60000, 'Felgard Legionnaire'),
(1460, 2, 3, 111085, 1638.46, 1647.42, 77.53, 2.076, 6, 60000, 'Geth''xun'),
(1460, 2, 3, 105164, 1591.99, 1638.92, 77.53, 1.728, 6, 60000, 'Felgard Legionnaire'),
(1460, 2, 3, 111174, 1620.13, 1628.04, 77.53, 2.034, 6, 60000, 'Vaultwarden Umbra'),
(1460, 2, 3, 111156, 1605.35, 1629.07, 77.53, 1.713, 6, 60000, 'Fel Lord Dakuur'),
(1460, 2, 3, 105189, 1698.51, 1698.56, 77.553, 2.657, 6, 60000, 'Doomlord Kazrok'),
(1460, 2, 3, 105174, 1713.31, 1683.41, 77.53, 2.44, 6, 60000, 'Smashspite the Hateful'),
(1460, 2, 3, 105197, 1684.59, 1670.35, 77.53, 2.466, 6, 60000, 'Felwing'),
(1460, 2, 3, 105183, 1594.24, 1625.38, 77.53, 1.667, 6, 60000, 'Lord Kra''vos'),
(1460, 2, 3, 105175, 1610.11, 1615.78, 77.53, 1.781, 6, 60000, 'Blerg'),
(1460, 2, 3, 105165, 1600.4, 1635.86, 77.531, 1.779, 6, 60000, 'Felgard Legionnaire'),
(1460, 2, 3, 111167, 1693.96, 1689.92, 77.53, 2.384, 6, 60000, 'Lochaber'),
(1460, 2, 3, 105165, 1588.93, 1632.24, 77.53, 1.701, 6, 60000, 'Felgard Legionnaire'),
(1460, 2, 3, 111173, 1694.93, 1680.13, 77.53, 2.278, 6, 60000, 'Soulchaser'),
(1460, 2, 3, 111175, 1614.66, 1632.3, 77.53, 1.602, 6, 60000, 'The Overseer'),
(1460, 2, 4, 105180, 1666.61, 1638.38, 81.929, 1.972, 6, 60000, 'Grand Warlock Alythess'),
(1460, 2, 4, 105181, 1672.72, 1643.02, 81.837, 2.185, 6, 60000, 'Lady Sacrolash'),
(1460, 2, 4, 92558, 1663.53, 1620.82, 82.47, 1.907, 6, 60000, 'Arkethrax'),
(1460, 2, 4, 111152, 1700.84, 1653.01, 82.47, 2.172, 6, 60000, 'Grand Summoner Abraxeton'),
(1460, 2, 4, 105185, 1674.68, 1617.96, 82.47, 2.147, 6, 60000, 'Overseer Lykill'),
(1460, 2, 4, 105190, 1696.07, 1641.16, 82.47, 2.181, 6, 60000, 'Varedis Felsoul'),
(1460, 2, 4, 111153, 1652.35, 1616.04, 82.47, 1.93, 6, 60000, 'Aargoss'),
(1460, 2, 4, 105192, 1659.81, 1614.29, 82.47, 2.074, 6, 60000, 'Caria Felsoul'),
(1460, 2, 4, 105186, 1687.21, 1629.88, 82.47, 2.267, 6, 60000, 'Oublion'),
(1460, 2, 4, 105187, 1688.61, 1639.74, 82.469, 2.348, 6, 60000, 'Azoran'),
(1460, 2, 4, 105182, 1686.54, 1617.3, 82.47, 2.299, 6, 60000, 'Gravax the Desecrator'),
(1460, 2, 4, 105179, 1674.81, 1633.09, 82.021, 2.045, 6, 60000, 'Lord Jaraxxus'),
(1460, 2, 4, 105188, 1682.33, 1623.38, 82.47, 2.325, 6, 60000, 'Cordana Felsong'),
(1460, 2, 5, 105163, 1710.25, 1647.99, 82.47, 2.245, 6, 60000, 'Destromath'),
(1460, 2, 5, 111154, 1702.96, 1617.26, 82.47, 2.247, 6, 60000, 'Malgalor'),
(1460, 2, 5, 91902, 1726.46, 1636.67, 82.47, 2.258, 6, 60000, 'Brutallus'),
(1460, 2, 5, 105166, 1737.95, 1651.19, 82.47, 2.293, 6, 60000, 'Gorgonnash'),
(1460, 2, 5, 111089, 1707.77, 1632.02, 82.47, 2.285, 6, 60000, 'Malinoth'),
(1460, 2, 6, 105168, 1640.78, 1574.38, 82.47, 2.045, 6, 60000, 'Anetheron'),
(1460, 2, 6, 105170, 1668.44, 1606.8, 82.47, 2.171, 6, 60000, 'Balnazzar'),
(1460, 2, 6, 105169, 1674.8, 1597.47, 82.47, 2.187, 6, 60000, 'Mephistroth'),
(1460, 2, 6, 105171, 1630.65, 1586.33, 82.47, 2.068, 6, 60000, 'Mal''Ganis'),
(1460, 2, 6, 90688, 1650.28, 1593.28, 82.47, 2.202, 6, 60000, 'Tichondrius the Darkener'),
(1460, 2, 6, 111079, 1652.3, 1605.11, 82.47, 2.298, 6, 60000, 'Dantalionax'),
(1460, 2, 6, 105176, 1636.91, 1600.62, 82.47, 1.953, 6, 60000, 'Sathrovarr the Corruptor'),
(1460, 2, 7, 111149, 1667.49, 1628.98, 82.39, 2.097, 6, 60000, 'Talixae Flamewreath'),
(1460, 2, 7, 111080, 1640.66, 1613.59, 82.514, 2.298, 6, 60000, 'Kathra''natir'),
(1460, 2, 7, 111165, 1695.29, 1649.24, 82.47, 2.007, 6, 60000, 'Lady Keletress'),
(1460, 2, 7, 111148, 1681.25, 1638.51, 82.34, 2.226, 6, 60000, 'Lady Ran''zara');

-- Tirion, Gul'dan and Krosus where they are over the pool. Gul'dan is one creature now, who walks up to the tomb.
UPDATE `creature` SET `position_x`=1494.65, `position_y`=1750.54, `position_z`=40.33, `orientation`=5.4, `equipment_id`=1 WHERE `guid`=14600600;
UPDATE `creature` SET `position_x`=1537.4, `position_y`=1743.3, `position_z`=53, `orientation`=2.7 WHERE `guid`=14600601;
UPDATE `creature` SET `position_x`=1481.2, `position_y`=1715.6, `position_z`=35.2, `orientation`=1.2 WHERE `guid`=14600700;
UPDATE `creature` SET `equipment_id`=1 WHERE `guid` IN (14601400, 14601401, 14601402, 14601403);
DELETE FROM `creature` WHERE `guid`=14600800;
DELETE FROM `spawn_group` WHERE `spawnType`=0 AND `spawnId` IN (14600601, 14600800);
INSERT INTO `spawn_group` (`groupId`, `spawnType`, `spawnId`) VALUES (14608, 0, 14600601);

DELETE FROM `waypoint_path` WHERE `PathId` IN (14600601, 14601400);
DELETE FROM `waypoint_path_node` WHERE `PathId` IN (14600601, 14601400);
INSERT INTO `waypoint_path` (`PathId`, `MoveType`, `Flags`, `Velocity`, `Comment`) VALUES
(14600601, 0, 0, 3.5, 'Gul''dan - from the pool to the tomb'),
(14601400, 1, 0, NULL, 'The Horde - from its ledge to the ridge');
INSERT INTO `waypoint_path_node` (`PathId`, `NodeId`, `PositionX`, `PositionY`, `PositionZ`, `Orientation`, `Delay`) VALUES
(14600601, 0, 1560, 1751, 56, NULL, 0),
(14600601, 1, 1581, 1751, 66, NULL, 0),
(14600601, 2, 1596, 1738, 76, NULL, 0),
(14600601, 3, 1614, 1716, 77, NULL, 0),
(14600601, 4, 1632, 1692, 77, NULL, 0),
(14600601, 5, 1660.2, 1655.8, 79.3, NULL, 0),
(14601400, 0, 1452.4, 1697.5, 44, NULL, 0),
(14601400, 1, 1474.9, 1679.8, 51.4, NULL, 0),
(14601400, 2, 1485.2, 1666.7, 55.7, NULL, 0),
(14601400, 3, 1480, 1638.6, 63.8, NULL, 0),
(14601400, 4, 1476.2, 1610.2, 72, NULL, 0),
(14601400, 5, 1475.7, 1582, 79.6, NULL, 0),
(14601400, 6, 1477.3, 1550, 89.4, NULL, 0),
(14601400, 7, 1479.5, 1533.2, 95.4, NULL, 0),
(14601400, 8, 1464, 1514.1, 100.1, NULL, 0),
(14601400, 9, 1464.3, 1487.7, 109, NULL, 0),
(14601400, 10, 1491.8, 1477.7, 114.6, NULL, 0),
(14601400, 11, 1508.5, 1474.3, 118.2, NULL, 0),
(14601400, 12, 1520.3, 1495.3, 126, NULL, 0),
(14601400, 13, 1522.1, 1511.6, 129, NULL, 0),
(14601400, 14, 1523.9, 1527.9, 130.5, NULL, 0),
(14601400, 15, 1533.6, 1549.8, 137.9, NULL, 0),
(14601400, 16, 1553.2, 1555, 144.1, NULL, 0);

DELETE FROM `conditions` WHERE `SourceTypeOrReferenceId`=13 AND `SourceEntry`=186589;
INSERT INTO `conditions` (`SourceTypeOrReferenceId`, `SourceGroup`, `SourceEntry`, `SourceId`, `ElseGroup`, `ConditionTypeOrReference`, `ConditionTarget`, `ConditionValue1`, `ConditionValue2`, `ConditionValue3`, `ConditionStringValue1`, `NegativeCondition`, `ErrorType`, `ErrorTextId`, `ScriptName`, `Comment`) VALUES
(13, 1, 186589, 0, 0, 31, 0, 3, 91951, 0, '', 0, 0, 0, '', 'Fel Chains - Highlord Tirion Fordring');

-- What the Fel Lava in the pool sends at the Alliance's ledge, and where Krosus's Fel Storm
-- comes down. These are the middles of where they landed in one run; the spells add up to 15 and 10 yards.
DELETE FROM `spell_target_position` WHERE `ID` IN (225164, 225170, 225172, 221079, 221081);
INSERT INTO `spell_target_position` (`ID`, `EffectIndex`, `OrderIndex`, `MapID`, `PositionX`, `PositionY`, `PositionZ`, `Orientation`, `VerifiedBuild`) VALUES
(225164, 0, 0, 1460, 1490, 1828, 37.5, NULL, 0),
(225164, 0, 1, 1460, 1505, 1818, 37.5, NULL, 0),
(225164, 0, 2, 1460, 1520, 1818, 37.5, NULL, 0),
(225170, 0, 0, 1460, 1490, 1828, 37.5, NULL, 0),
(225170, 0, 1, 1460, 1505, 1818, 37.5, NULL, 0),
(225170, 0, 2, 1460, 1520, 1818, 37.5, NULL, 0),
(225172, 0, 0, 1460, 1490, 1828, 37.5, NULL, 0),
(225172, 0, 1, 1460, 1505, 1818, 37.5, NULL, 0),
(225172, 0, 2, 1460, 1520, 1818, 37.5, NULL, 0),
(221079, 0, 0, 1460, 1397, 1757, 34.3, NULL, 0),
(221079, 0, 1, 1460, 1403, 1781, 34.3, NULL, 0),
(221079, 0, 2, 1460, 1397, 1773, 34.3, NULL, 0),
(221079, 0, 3, 1460, 1412, 1769, 34.3, NULL, 0),
(221079, 0, 4, 1460, 1412, 1752, 34.3, NULL, 0),
(221079, 0, 5, 1460, 1429, 1757, 34.3, NULL, 0),
(221081, 0, 0, 1460, 1393, 1727, 34.3, NULL, 0),
(221081, 0, 1, 1460, 1405, 1710, 34.3, NULL, 0),
(221081, 0, 2, 1460, 1397, 1735, 34.3, NULL, 0),
(221081, 0, 3, 1460, 1412, 1733, 34.3, NULL, 0),
(221081, 0, 4, 1460, 1429, 1737, 34.3, NULL, 0),
(221081, 0, 5, 1460, 1411, 1742, 34.3, NULL, 0),
(221081, 0, 6, 1460, 1489.5, 1806, 37.4, NULL, 0);

DELETE FROM `spell_script_names` WHERE `spell_id`=221080;

UPDATE `creature_template` SET `faction`=2780, `AIName`='', `ScriptName`='npc_broken_shore_fel_lava', `unit_flags`=33554432 WHERE `entry` IN (113129);
UPDATE `creature_template_difficulty` SET `MinLevel`=110, `MaxLevel`=110 WHERE `DifficultyID`=0 AND `Entry`=113129;

UPDATE `creature_template` SET `faction`=2876 WHERE `entry` IN (112876, 112902, 112920, 112921, 113034, 113035, 114479, 97526);
UPDATE `creature_template_difficulty` SET `MinLevel`=98, `MaxLevel`=110, `LevelScalingMin`=98, `LevelScalingMax`=110 WHERE `DifficultyID`=0 AND `Entry` IN (112876, 112902, 112920, 112921, 113034, 113035, 114479, 97526);
UPDATE `creature_template` SET `faction`=2876 WHERE `entry` IN (112977);
UPDATE `creature_template_difficulty` SET `MinLevel`=98, `MaxLevel`=110, `LevelScalingMin`=98, `LevelScalingMax`=110 WHERE `DifficultyID`=0 AND `Entry` IN (112977);

DELETE FROM `spawn_group_template` WHERE `groupId` IN (14621);
INSERT INTO `spawn_group_template` (`groupId`, `groupName`, `groupFlags`) VALUES
(14621, 'Broken Shore Scenario - The Crevasse, for show (Alliance)', 4);

-- Those of the Horde who are with its leaders, the dead of the Argent Crusade on the way to the pool, the Alliance
-- Priests behind the ledge and before the tomb, and the Fel Lava
DELETE FROM `creature` WHERE `guid` BETWEEN 14601410 AND 14601499;
DELETE FROM `creature_addon` WHERE `guid` BETWEEN 14601410 AND 14601499;
DELETE FROM `spawn_group` WHERE `spawnType`=0 AND `spawnId` BETWEEN 14601410 AND 14601499;
DELETE FROM `creature` WHERE `guid` BETWEEN 14600610 AND 14600699;
DELETE FROM `creature_addon` WHERE `guid` BETWEEN 14600610 AND 14600699;
DELETE FROM `spawn_group` WHERE `spawnType`=0 AND `spawnId` BETWEEN 14600610 AND 14600699;
DELETE FROM `creature` WHERE `guid` BETWEEN 14600701 AND 14600701;
DELETE FROM `creature_addon` WHERE `guid` BETWEEN 14600701 AND 14600701;
DELETE FROM `spawn_group` WHERE `spawnType`=0 AND `spawnId` BETWEEN 14600701 AND 14600701;
INSERT INTO `creature` (`guid`, `id`, `map`, `zoneId`, `areaId`, `spawnDifficulties`, `phaseUseFlags`, `PhaseId`, `PhaseGroup`, `terrainSwapMap`, `modelid`, `equipment_id`, `position_x`, `position_y`, `position_z`, `orientation`, `spawntimesecs`, `wander_distance`, `currentwaypoint`, `curHealthPct`, `MovementType`, `npcflag`, `unit_flags`, `unit_flags2`, `unit_flags3`, `ScriptName`, `VerifiedBuild`) VALUES
(14601410, 112921, 1460, 7534, 8290, '12', 0, 0, 0, -1, 0, 0, 1423.76, 1755.86, 34.223, 0.611, 7200, 0, 0, 100, 0, NULL, 768, NULL, NULL, 'npc_broken_shore_scenery', 0), -- Bilgewater Blastmaster
(14601411, 112921, 1460, 7534, 8290, '12', 0, 0, 0, -1, 0, 0, 1418.91, 1752.6, 34.227, 0.685, 7200, 0, 0, 100, 0, NULL, 768, NULL, NULL, 'npc_broken_shore_scenery', 0), -- Bilgewater Blastmaster
(14601412, 114479, 1460, 7534, 8290, '12', 0, 0, 0, -1, 0, 1, 1426.5, 1745.56, 34.223, 5.388, 7200, 0, 0, 100, 0, NULL, 768, NULL, NULL, 'npc_broken_shore_scenery', 0), -- Silvermoon Blood Knight
(14601413, 112921, 1460, 7534, 8290, '12', 0, 0, 0, -1, 0, 0, 1426.64, 1750.61, 34.223, 5.861, 7200, 0, 0, 100, 0, NULL, 768, NULL, NULL, 'npc_broken_shore_scenery', 0), -- Bilgewater Blastmaster
(14601414, 114479, 1460, 7534, 8290, '12', 0, 0, 0, -1, 0, 1, 1421.55, 1748.13, 34.223, 5.388, 7200, 0, 0, 100, 0, NULL, 768, NULL, NULL, 'npc_broken_shore_scenery', 0), -- Silvermoon Blood Knight
(14601415, 114479, 1460, 7534, 8290, '12', 0, 0, 0, -1, 0, 1, 1421.7, 1753.18, 34.223, 6.096, 7200, 0, 0, 100, 0, NULL, 768, NULL, NULL, 'npc_broken_shore_scenery', 0), -- Silvermoon Blood Knight
(14601416, 114479, 1460, 7534, 8290, '12', 0, 0, 0, -1, 0, 1, 1424.27, 1742.44, 34.223, 5.388, 7200, 0, 0, 100, 0, NULL, 768, NULL, NULL, 'npc_broken_shore_scenery', 0), -- Silvermoon Blood Knight
(14601417, 112921, 1460, 7534, 8290, '12', 0, 0, 0, -1, 0, 0, 1426.89, 1742.92, 34.223, 5.388, 7200, 0, 0, 100, 0, NULL, 768, NULL, NULL, 'npc_broken_shore_scenery', 0), -- Bilgewater Blastmaster
(14601418, 112920, 1460, 7534, 8290, '12', 0, 0, 0, -1, 0, 1, 1423.78, 1749.41, 34.223, 0.543, 7200, 0, 0, 100, 0, NULL, 768, NULL, NULL, 'npc_broken_shore_scenery', 0), -- Dark Ranger
(14601419, 112876, 1460, 7534, 8290, '12', 0, 0, 0, -1, 0, 0, 1422.49, 1749.7, 34.223, 3.894, 7200, 0, 0, 100, 0, NULL, 768, NULL, NULL, 'npc_broken_shore_scenery', 0), -- Silvermoon Priest
(14601420, 113035, 1460, 7534, 8290, '12', 0, 0, 0, -1, 0, 0, 1425.42, 1754.52, 34.223, 2.53, 7200, 0, 0, 100, 0, NULL, 768, NULL, NULL, 'npc_broken_shore_scenery', 0), -- Darkspear Witch Doctor
(14601421, 113035, 1460, 7534, 8290, '12', 0, 0, 0, -1, 0, 0, 1420.88, 1752.91, 34.223, 3.954, 7200, 0, 0, 100, 0, NULL, 768, NULL, NULL, 'npc_broken_shore_scenery', 0), -- Darkspear Witch Doctor
(14601422, 112902, 1460, 7534, 8290, '12', 0, 0, 0, -1, 0, 0, 1426.61, 1758.67, 34.223, 0.315, 7200, 0, 0, 100, 0, NULL, 768, NULL, NULL, 'npc_broken_shore_scenery', 0), -- Earthen Ring Shaman
(14601423, 112902, 1460, 7534, 8290, '12', 0, 0, 0, -1, 0, 0, 1425.26, 1755.28, 34.223, 0.206, 7200, 0, 0, 100, 0, NULL, 768, NULL, NULL, 'npc_broken_shore_scenery', 0), -- Earthen Ring Shaman
(14601424, 113034, 1460, 7534, 8290, '12', 0, 0, 0, -1, 0, 1, 1427.35, 1748.22, 34.223, 0.138, 7200, 0, 0, 100, 0, NULL, 768, NULL, NULL, 'npc_broken_shore_scenery', 0), -- Darkspear Headhunter
(14601425, 112902, 1460, 7534, 8290, '12', 0, 0, 0, -1, 0, 0, 1432.38, 1758.14, 34.223, 0.246, 7200, 0, 0, 100, 0, NULL, 768, NULL, NULL, 'npc_broken_shore_scenery', 0), -- Earthen Ring Shaman
(14601426, 112977, 1460, 7534, 8290, '12', 0, 0, 0, -1, 0, 0, 1409.7, 1779.83, 34.307, 3.394, 7200, 0, 0, 100, 0, NULL, 768, 2049, 8192, 'npc_broken_shore_scenery', 0), -- Argent Lightbringer
(14601427, 112977, 1460, 7534, 8290, '12', 0, 0, 0, -1, 0, 0, 1432.47, 1779.06, 34.344, 2.221, 7200, 0, 0, 100, 0, NULL, 768, 2049, 8192, 'npc_broken_shore_scenery', 0), -- Argent Lightbringer
(14601428, 112977, 1460, 7534, 8290, '12', 0, 0, 0, -1, 0, 0, 1421.91, 1742.84, 34.307, 3.46, 7200, 0, 0, 100, 0, NULL, 768, 2049, 8192, 'npc_broken_shore_scenery', 0), -- Argent Lightbringer
(14601429, 112977, 1460, 7534, 8290, '12', 0, 0, 0, -1, 0, 0, 1372.05, 1749.41, 34.307, 3.661, 7200, 0, 0, 100, 0, NULL, 768, 2049, 8192, 'npc_broken_shore_scenery', 0), -- Argent Lightbringer
(14601430, 112977, 1460, 7534, 8290, '12', 0, 0, 0, -1, 0, 0, 1401.12, 1729.13, 34.307, 3.351, 7200, 0, 0, 100, 0, NULL, 768, 2049, 8192, 'npc_broken_shore_scenery', 0), -- Argent Lightbringer
(14601431, 112977, 1460, 7534, 8290, '12', 0, 0, 0, -1, 0, 0, 1376.85, 1728.87, 34.307, 4.19, 7200, 0, 0, 100, 0, NULL, 768, 2049, 8192, 'npc_broken_shore_scenery', 0), -- Argent Lightbringer
(14601432, 112977, 1460, 7534, 8290, '12', 0, 0, 0, -1, 0, 0, 1401.6, 1707.4, 34.307, 3.133, 7200, 0, 0, 100, 0, NULL, 768, 2049, 8192, 'npc_broken_shore_scenery', 0), -- Argent Lightbringer
(14600610, 110941, 1460, 7534, 8290, '12', 0, 0, 0, -1, 0, 0, 1423.69, 2063.93, 35.136, 4.404, 7200, 0, 0, 100, 0, NULL, 768, 2049, 8192, 'npc_broken_shore_scenery', 0), -- Desiccated Crusader
(14600611, 110941, 1460, 7534, 8290, '12', 0, 0, 0, -1, 0, 0, 1442.87, 2073.1, 42.173, 2.528, 7200, 0, 0, 100, 0, NULL, 768, 2049, 8192, 'npc_broken_shore_scenery', 0), -- Desiccated Crusader
(14600612, 110941, 1460, 7534, 8290, '12', 0, 0, 0, -1, 0, 0, 1446.77, 2081.1, 41.559, 4.288, 7200, 0, 0, 100, 0, NULL, 768, 2049, 8192, 'npc_broken_shore_scenery', 0), -- Desiccated Crusader
(14600613, 105217, 1460, 7534, 8290, '12', 0, 0, 0, -1, 0, 0, 1415.94, 2207.93, 20.639, 3.498, 7200, 0, 0, 100, 0, NULL, 768, 2049, 8192, 'npc_broken_shore_scenery', 0), -- Argent Dawnbringer
(14600614, 105217, 1460, 7534, 8290, '12', 0, 0, 0, -1, 0, 0, 1402.94, 2190.13, 19.041, 1.159, 7200, 0, 0, 100, 0, NULL, 768, 2049, 8192, 'npc_broken_shore_scenery', 0), -- Argent Dawnbringer
(14600615, 110941, 1460, 7534, 8290, '12', 0, 0, 0, -1, 0, 0, 1415.42, 2010.33, 26.158, 3.992, 7200, 0, 0, 100, 0, NULL, 768, 2049, 8192, 'npc_broken_shore_scenery', 0), -- Desiccated Crusader
(14600616, 105217, 1460, 7534, 8290, '12', 0, 0, 0, -1, 0, 0, 1416.32, 2193.44, 19.932, 2.263, 7200, 0, 0, 100, 0, NULL, 768, 2049, 8192, 'npc_broken_shore_scenery', 0), -- Argent Dawnbringer
(14600617, 110941, 1460, 7534, 8290, '12', 0, 0, 0, -1, 0, 0, 1442.9, 2079.99, 41.29, 5.675, 7200, 0, 0, 100, 0, NULL, 768, 2049, 8192, 'npc_broken_shore_scenery', 0), -- Desiccated Crusader
(14600618, 105217, 1460, 7534, 8290, '12', 0, 0, 0, -1, 0, 0, 1411.59, 2176.56, 20.427, 1.964, 7200, 0, 0, 100, 0, NULL, 768, 2049, 8192, 'npc_broken_shore_scenery', 0), -- Argent Dawnbringer
(14600619, 110941, 1460, 7534, 8290, '12', 0, 0, 0, -1, 0, 0, 1439.18, 1964.53, 27.577, 1.484, 7200, 0, 0, 100, 0, NULL, 768, 2049, 8192, 'npc_broken_shore_scenery', 0), -- Desiccated Crusader
(14600620, 110941, 1460, 7534, 8290, '12', 0, 0, 0, -1, 0, 0, 1445.82, 2076.23, 42.02, 2.318, 7200, 0, 0, 100, 0, NULL, 768, 2049, 8192, 'npc_broken_shore_scenery', 0), -- Desiccated Crusader
(14600621, 110941, 1460, 7534, 8290, '12', 0, 0, 0, -1, 0, 0, 1408.68, 2045.84, 29.18, 5.884, 7200, 0, 0, 100, 0, NULL, 768, 2049, 8192, 'npc_broken_shore_scenery', 0), -- Desiccated Crusader
(14600622, 110941, 1460, 7534, 8290, '12', 0, 0, 0, -1, 0, 0, 1429.34, 2001.32, 26.158, 0.645, 7200, 0, 0, 100, 0, NULL, 768, 2049, 8192, 'npc_broken_shore_scenery', 0), -- Desiccated Crusader
(14600623, 110941, 1460, 7534, 8290, '12', 0, 0, 0, -1, 0, 0, 1442.93, 2076.83, 41.845, 0.109, 7200, 0, 0, 100, 0, NULL, 768, 2049, 8192, 'npc_broken_shore_scenery', 0), -- Desiccated Crusader
(14600624, 110941, 1460, 7534, 8290, '12', 0, 0, 0, -1, 0, 0, 1464.27, 1944.07, 31.239, 1.66, 7200, 0, 0, 100, 0, NULL, 768, 2049, 8192, 'npc_broken_shore_scenery', 0), -- Desiccated Crusader
(14600625, 110941, 1460, 7534, 8290, '12', 0, 0, 0, -1, 0, 0, 1438.25, 1952.14, 29.086, 2.384, 7200, 0, 0, 100, 0, NULL, 768, 2049, 8192, 'npc_broken_shore_scenery', 0), -- Desiccated Crusader
(14600626, 105217, 1460, 7534, 8290, '12', 0, 0, 0, -1, 0, 0, 1483.23, 1871.73, 37.746, 3.434, 7200, 0, 0, 100, 0, NULL, 768, 2049, 8192, 'npc_broken_shore_scenery', 0), -- Argent Dawnbringer
(14600627, 105217, 1460, 7534, 8290, '12', 0, 0, 0, -1, 0, 0, 1474.56, 1850.67, 37.557, 4.608, 7200, 0, 0, 100, 0, NULL, 768, 2049, 8192, 'npc_broken_shore_scenery', 0), -- Argent Dawnbringer
(14600628, 105217, 1460, 7534, 8290, '12', 0, 0, 0, -1, 0, 0, 1513.47, 1849.16, 37.594, 4.673, 7200, 0, 0, 100, 0, NULL, 768, 2049, 8192, 'npc_broken_shore_scenery', 0), -- Argent Dawnbringer
(14600629, 105217, 1460, 7534, 8290, '12', 0, 0, 0, -1, 0, 0, 1489.88, 1804.75, 37.415, 4.874, 7200, 0, 0, 100, 0, NULL, 768, 2049, 8192, 'npc_broken_shore_scenery', 0), -- Argent Dawnbringer
(14600630, 105217, 1460, 7534, 8290, '12', 0, 0, 0, -1, 0, 0, 1519.05, 1824.88, 37.559, 4.564, 7200, 0, 0, 100, 0, NULL, 768, 2049, 8192, 'npc_broken_shore_scenery', 0), -- Argent Dawnbringer
(14600631, 105217, 1460, 7534, 8290, '12', 0, 0, 0, -1, 0, 0, 1510.8, 1802.07, 37.482, 5.403, 7200, 0, 0, 100, 0, NULL, 768, 2049, 8192, 'npc_broken_shore_scenery', 0), -- Argent Dawnbringer
(14600632, 105217, 1460, 7534, 8290, '12', 0, 0, 0, -1, 0, 0, 1539.57, 1817.75, 37.594, 4.346, 7200, 0, 0, 100, 0, NULL, 768, 2049, 8192, 'npc_broken_shore_scenery', 0), -- Argent Dawnbringer
(14600633, 92074, 1460, 7534, 8290, '12', 0, 0, 0, -1, 0, 1, 1509.05, 1884.6, 39.609, 2.956, 7200, 0, 0, 100, 0, NULL, 768, NULL, NULL, 'npc_broken_shore_scenery', 0), -- Alliance Priest
(14600634, 92074, 1460, 7534, 8290, '12', 0, 0, 0, -1, 0, 1, 1497.5, 1887.75, 38.924, 5.979, 7200, 0, 0, 100, 0, NULL, 768, NULL, NULL, 'npc_broken_shore_scenery', 0), -- Alliance Priest
(14600635, 92074, 1460, 7534, 8290, '12', 0, 0, 0, -1, 0, 1, 1566.67, 1716.34, 77.53, 0.51, 7200, 0, 0, 100, 0, NULL, 768, NULL, NULL, 'npc_broken_shore_scenery', 0), -- Alliance Priest
(14600636, 92074, 1460, 7534, 8290, '12', 0, 0, 0, -1, 0, 1, 1576.89, 1722.57, 77.53, 3.77, 7200, 0, 0, 100, 0, NULL, 768, NULL, NULL, 'npc_broken_shore_scenery', 0), -- Alliance Priest
(14600701, 113129, 1460, 7534, 8290, '12', 0, 0, 0, -1, 0, 0, 1532.8, 1781, 2.6, 3.7, 7200, 0, 0, 100, 0, NULL, NULL, NULL, NULL, '', 0); -- Fel Lava

INSERT INTO `creature_addon` (`guid`, `PathId`, `StandState`, `SheathState`, `emote`, `auras`) VALUES
(14601410, 0, 0, 1, 333, ''),
(14601411, 0, 0, 1, 333, ''),
(14601412, 0, 0, 1, 333, ''),
(14601413, 0, 0, 1, 333, ''),
(14601414, 0, 0, 1, 333, ''),
(14601415, 0, 0, 1, 333, ''),
(14601416, 0, 0, 1, 333, ''),
(14601417, 0, 0, 1, 333, ''),
(14601418, 0, 0, 1, 333, ''),
(14601419, 0, 0, 1, 333, ''),
(14601420, 0, 0, 1, 333, ''),
(14601421, 0, 0, 1, 333, ''),
(14601422, 0, 0, 1, 333, ''),
(14601423, 0, 0, 1, 333, ''),
(14601424, 0, 0, 1, 333, ''),
(14601425, 0, 0, 1, 333, ''),
(14601426, 0, 0, 1, 0, '186571'),
(14601427, 0, 0, 1, 0, '186571'),
(14601428, 0, 0, 1, 0, '186571'),
(14601429, 0, 0, 1, 0, '186571'),
(14601430, 0, 0, 1, 0, '186571'),
(14601431, 0, 0, 1, 0, '186571'),
(14601432, 0, 0, 1, 0, '186571'),
(14600610, 0, 0, 1, 0, '186571'),
(14600611, 0, 0, 1, 0, '186571'),
(14600612, 0, 0, 1, 0, '186571'),
(14600613, 0, 0, 1, 0, '186571'),
(14600614, 0, 0, 1, 0, '186571'),
(14600615, 0, 0, 1, 0, '186571'),
(14600616, 0, 0, 1, 0, '186571'),
(14600617, 0, 0, 1, 0, '186571'),
(14600618, 0, 0, 1, 0, '186571'),
(14600619, 0, 0, 1, 0, '186571'),
(14600620, 0, 0, 1, 0, '186571'),
(14600621, 0, 0, 1, 0, '186571'),
(14600622, 0, 0, 1, 0, '186571'),
(14600623, 0, 0, 1, 0, '186571'),
(14600624, 0, 0, 1, 0, '186571'),
(14600625, 0, 0, 1, 0, '186571'),
(14600626, 0, 0, 1, 0, '186571'),
(14600627, 0, 0, 1, 0, '186571'),
(14600628, 0, 0, 1, 0, '186571'),
(14600629, 0, 0, 1, 0, '186571'),
(14600630, 0, 0, 1, 0, '186571'),
(14600631, 0, 0, 1, 0, '186571'),
(14600632, 0, 0, 1, 0, '186571'),
(14600633, 0, 0, 1, 0, ''),
(14600634, 0, 0, 1, 0, ''),
(14600635, 0, 0, 1, 0, ''),
(14600636, 0, 0, 1, 0, '');

INSERT INTO `spawn_group` (`groupId`, `spawnType`, `spawnId`) VALUES
(14614, 0, 14601410),
(14614, 0, 14601411),
(14614, 0, 14601412),
(14614, 0, 14601413),
(14614, 0, 14601414),
(14614, 0, 14601415),
(14614, 0, 14601416),
(14614, 0, 14601417),
(14614, 0, 14601418),
(14614, 0, 14601419),
(14614, 0, 14601420),
(14614, 0, 14601421),
(14614, 0, 14601422),
(14614, 0, 14601423),
(14614, 0, 14601424),
(14614, 0, 14601425),
(14614, 0, 14601426),
(14614, 0, 14601427),
(14614, 0, 14601428),
(14614, 0, 14601429),
(14614, 0, 14601430),
(14614, 0, 14601431),
(14614, 0, 14601432),
(14621, 0, 14600610),
(14621, 0, 14600611),
(14621, 0, 14600612),
(14621, 0, 14600613),
(14621, 0, 14600614),
(14621, 0, 14600615),
(14621, 0, 14600616),
(14621, 0, 14600617),
(14621, 0, 14600618),
(14621, 0, 14600619),
(14621, 0, 14600620),
(14621, 0, 14600621),
(14621, 0, 14600622),
(14621, 0, 14600623),
(14621, 0, 14600624),
(14621, 0, 14600625),
(14621, 0, 14600626),
(14621, 0, 14600627),
(14621, 0, 14600628),
(14621, 0, 14600629),
(14621, 0, 14600630),
(14621, 0, 14600631),
(14621, 0, 14600632),
(14621, 0, 14600633),
(14621, 0, 14600634),
(14621, 0, 14600635),
(14621, 0, 14600636),
(14607, 0, 14600701);

-- Jaina's bridges of ice
UPDATE `gameobject` SET `position_x`=1420.85, `position_y`=2107.47, `position_z`=21.66, `orientation`=1.8736, `rotation2`=0.803883, `rotation3`=0.594787 WHERE `guid` IN (14600600, 14600601);
UPDATE `gameobject` SET `position_x`=1536.26, `position_y`=1776.98, `position_z`=37.26, `orientation`=2.0332, `rotation2`=0.850372, `rotation3`=0.526182 WHERE `guid` IN (14600800, 14600801);
