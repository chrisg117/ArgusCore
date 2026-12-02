-- Paladin: We Meet at Light's Hope (38576), A United Force (38566) and Rise, Champions (39696), in the Sanctum of Light
--
-- Sources: the client's DB2 data (quests, spells, broadcast texts, the pews and the stairs of the Sanctum's model), TDB's
-- templates, texts and quest POIs (42812's for the secret door), two recordings of the live game (youtube qzRfxyzKDOc and
-- tBDYdIpieEE), and warcraft.wiki.gg for the order of the lines and the seats of the mourners.
--
-- The secret door in the chapel's floor opens the way down and gives the credit (197423). Maxwell 100031 offers A United Force;
-- 103479, seen by one player, walks to the Libram and leads the ceremony, after which 91866 takes the quest.
--
-- Custom data, not from a sniff: quest starters, spawn guids 10000130-10000199 (creatures) and 10000106 (gameobject), the map marker
-- of 38576. Maxwell and the Libram stand on the quest POIs, the mourners on the pews of the model in the wiki's order, one seat
-- each; which end of a pew, the height of the Libram, the door's facing and 39696's place in the chain are estimated.
-- The door is the template without a condition (252662): 245526's player condition 37027 is in no client data, and a door with a
-- condition can't be clicked.
-- Liadrin and Boros leave their pews to kneel before the player as copies of their own (positions from the game, paths estimated),
-- and stand once the quest is turned in; the ones in the pews do not come back. The panel opens for a player who walks up to it from
-- below; the altar of Ancient Kings (the forge of the
-- next quest, 39722) stands on its platform below the Libram, left of the aisle. The mourners stay after the ceremony.
--
-- lint: texts pending 38576 progress text: none in any source
-- lint: texts pending 38566 progress text: none in any source
-- lint: texts pending 39696 progress text: none in any source
-- lint: z 10000133 floats on purpose
-- lint: z 10000106 the panel over the stairs: the floor around it is at 90.75
-- lint: z 10000140-10000199 on the pews, whose top is the navmesh

INSERT INTO `quest_template_addon` (`ID`, `AllowableClasses`, `PrevQuestID`) VALUES
(38566, 2, 38576),
(39696, 2, 38566)
ON DUPLICATE KEY UPDATE `AllowableClasses`=VALUES(`AllowableClasses`), `PrevQuestID`=VALUES(`PrevQuestID`);

DELETE FROM `creature_queststarter` WHERE (`id`=100031 AND `quest`=38566) OR (`id`=90259 AND `quest`=39696);
INSERT INTO `creature_queststarter` (`id`, `quest`, `VerifiedBuild`) VALUES
(100031, 38566, 0),
(90259, 39696, 0);

DELETE FROM `quest_poi` WHERE `QuestID`=38576;
INSERT INTO `quest_poi` (`QuestID`, `BlobIndex`, `Idx1`, `ObjectiveIndex`, `QuestObjectiveID`, `QuestObjectID`, `MapID`, `WorldMapAreaId`, `Floor`, `Priority`, `Flags`, `WorldEffectID`, `PlayerConditionID`, `SpawnTrackingID`, `AlwaysAllowMergingBlobs`, `VerifiedBuild`) VALUES
(38576, 0, 0, -1, 0, 0, 0, 23, 20, 0, 2, 0, 0, 0, 0, 0),
(38576, 0, 1, 2, 280824, 100337, 0, 23, 0, 0, 2, 0, 0, 0, 0, 0),
(38576, 1, 2, 2, 280824, 100337, 0, 23, 20, 0, 2, 0, 0, 0, 0, 0);
DELETE FROM `quest_poi_points` WHERE `QuestID`=38576;
INSERT INTO `quest_poi_points` (`QuestID`, `Idx1`, `Idx2`, `X`, `Y`, `VerifiedBuild`) VALUES
(38576, 0, 0, 2455, -5432, 0),
(38576, 1, 0, 2287, -5337, 0),
(38576, 2, 0, 2302, -5340, 0);

UPDATE `gameobject_template` SET `ScriptName`='go_lights_hope_secret_door' WHERE `entry`=252662;
UPDATE `creature_template` SET `ScriptName`='npc_lord_maxwell_tyrosus_sanctum' WHERE `entry`=100031;
UPDATE `creature_template` SET `ScriptName`='npc_lord_maxwell_tyrosus_ceremony' WHERE `entry`=103479;
UPDATE `creature_template` SET `ScriptName`='npc_lord_maxwell_tyrosus_champion' WHERE `entry`=90259;
UPDATE `creature_template` SET `ScriptName`='npc_sanctum_ceremony_pledger' WHERE `entry` IN (100239, 100240);
UPDATE `creature_template` SET `npcflag`=`npcflag`|16777216 WHERE `entry`=92403;

-- Level 1 in TDB
UPDATE `creature_template_difficulty` SET `MinLevel`=110, `MaxLevel`=110, `LevelScalingMin`=98, `LevelScalingMax`=110 WHERE `DifficultyID`=0 AND `Entry` IN (90259, 91866, 100031, 103479, 92403, 96553, 96554, 96596, 99924, 99925, 99926, 99927, 99943, 99944, 99945, 99946, 99947, 99972, 99976, 99978, 99980, 99982, 99983, 99984, 99987, 99988, 99990, 99992, 99994, 99995, 99996, 99997, 99998, 99999, 100001, 100002, 100006, 100008, 100070, 100071, 100072, 100073, 100074, 100075, 100076, 100077, 100078, 100080, 100081, 100082, 100084, 100085, 100086, 100087, 100088, 100089, 100090, 100091, 100092, 100093, 100094, 100095, 100239, 100240, 100241);

-- The Libram hovers
UPDATE `creature_template_difficulty` SET `StaticFlags1`=`StaticFlags1`|536870912 WHERE `DifficultyID`=0 AND `Entry`=92403;

-- Maxwell's mace: from Creature.db2 (91866)
DELETE FROM `creature_equip_template` WHERE `CreatureID` IN (90259, 91866, 100031, 103479);
INSERT INTO `creature_equip_template` (`CreatureID`, `ID`, `ItemID1`, `AppearanceModID1`, `ItemVisual1`, `ItemID2`, `AppearanceModID2`, `ItemVisual2`, `ItemID3`, `AppearanceModID3`, `ItemVisual3`, `VerifiedBuild`) VALUES
(90259, 1, 108923, 0, 0, 0, 0, 0, 0, 0, 0, 0),
(91866, 1, 108923, 0, 0, 0, 0, 0, 0, 0, 0, 0),
(100031, 1, 108923, 0, 0, 0, 0, 0, 0, 0, 0, 0),
(103479, 1, 108923, 0, 0, 0, 0, 0, 0, 0, 0, 0);

DELETE FROM `creature` WHERE `guid` BETWEEN 10000130 AND 10000199;
INSERT INTO `creature` (`guid`, `id`, `map`, `zoneId`, `areaId`, `spawnDifficulties`, `PhaseId`, `PhaseGroup`, `modelid`, `equipment_id`, `position_x`, `position_y`, `position_z`, `orientation`, `spawntimesecs`, `wander_distance`, `currentwaypoint`, `MovementType`, `npcflag`, `unit_flags`, `unit_flags2`, `unit_flags3`, `VerifiedBuild`) VALUES
(10000130, 100031, 0, 0, 0, '0', 0, 0, 0, 1, 2455.00, -5433.00, 48.90, 2.37, 300, 0, 0, 0, NULL, NULL, NULL, NULL, 0), -- Lord Maxwell Tyrosus, at the hall's entrance
(10000131, 91866, 0, 0, 0, '0', 0, 0, 0, 1, 2506.90, -5480.00, 51.66, 2.37, 300, 0, 0, 0, NULL, NULL, NULL, NULL, 0), -- Lord Maxwell Tyrosus, by the Libram
(10000132, 90259, 0, 0, 0, '0', 0, 0, 0, 1, 2353.00, -5376.00, 54.12, 1.20, 300, 0, 0, 0, NULL, NULL, NULL, NULL, 0), -- Lord Maxwell Tyrosus, Sanctum
(10000133, 92403, 0, 0, 0, '0', 0, 0, 63025, 0, 2506.00, -5486.00, 53.00, 2.37, 300, 0, 0, 0, NULL, NULL, NULL, NULL, 0), -- Libram of Ancient Kings
(10000140, 99992, 0, 0, 0, '0', 0, 0, 0, 0, 2473.41, -5468.36, 47.05, 5.52, 300, 0, 0, 0, NULL, NULL, NULL, NULL, 0), -- Crusade Commander Eligor Dawnbringer
(10000141, 100239, 0, 0, 0, '0', 0, 0, 0, 0, 2468.97, -5472.93, 47.05, 5.52, 300, 0, 0, 0, NULL, NULL, NULL, NULL, 0), -- Lady Liadrin
(10000142, 100087, 0, 0, 0, '0', 0, 0, 0, 0, 2467.03, -5474.95, 47.05, 5.52, 300, 0, 0, 0, NULL, NULL, NULL, NULL, 0), -- Champion Cyssa Dawnrose
(10000143, 100241, 0, 0, 0, '0', 0, 0, 0, 0, 2462.55, -5479.49, 47.05, 5.52, 300, 0, 0, 0, NULL, NULL, NULL, NULL, 0), -- Aponi Brightmane
(10000144, 99995, 0, 0, 0, '0', 0, 0, 0, 0, 2487.89, -5453.76, 47.05, 5.52, 300, 0, 0, 0, NULL, NULL, NULL, NULL, 0), -- Justicar Julia Celeste
(10000145, 99976, 0, 0, 0, '0', 0, 0, 0, 0, 2489.84, -5451.74, 47.05, 5.52, 300, 0, 0, 0, NULL, NULL, NULL, NULL, 0), -- Crusader Lord Dalfors
(10000146, 100240, 0, 0, 0, '0', 0, 0, 0, 0, 2492.36, -5449.22, 47.05, 5.52, 300, 0, 0, 0, NULL, NULL, NULL, NULL, 0), -- Vindicator Boros
(10000147, 99947, 0, 0, 0, '0', 0, 0, 0, 0, 2496.80, -5444.64, 47.05, 5.52, 300, 0, 0, 0, NULL, NULL, NULL, NULL, 0), -- Lord Irulon Trueblade
(10000148, 100070, 0, 0, 0, '0', 0, 0, 0, 0, 2498.75, -5442.62, 47.05, 5.52, 300, 0, 0, 0, NULL, NULL, NULL, NULL, 0), -- Crusader Valus
(10000149, 99982, 0, 0, 0, '0', 0, 0, 0, 0, 2470.55, -5465.61, 47.05, 5.52, 300, 0, 0, 0, NULL, NULL, NULL, NULL, 0), -- Tiza Battleforge
(10000150, 99980, 0, 0, 0, '0', 0, 0, 0, 0, 2466.11, -5470.19, 47.05, 5.52, 300, 0, 0, 0, NULL, NULL, NULL, NULL, 0), -- Vindicator Corin
(10000151, 99978, 0, 0, 0, '0', 0, 0, 0, 0, 2464.17, -5472.20, 47.05, 5.52, 300, 0, 0, 0, NULL, NULL, NULL, NULL, 0), -- Mehlar Dawnblade
(10000152, 100071, 0, 0, 0, '0', 0, 0, 0, 0, 2459.70, -5476.74, 47.05, 5.52, 300, 0, 0, 0, NULL, NULL, NULL, NULL, 0), -- Orik Trueheart
(10000153, 99997, 0, 0, 0, '0', 0, 0, 0, 0, 2485.03, -5451.01, 47.05, 5.52, 300, 0, 0, 0, NULL, NULL, NULL, NULL, 0), -- Arator the Redeemer
(10000154, 99972, 0, 0, 0, '0', 0, 0, 0, 0, 2486.97, -5449.00, 47.05, 5.52, 300, 0, 0, 0, NULL, NULL, NULL, NULL, 0), -- Arthur the Faithful
(10000155, 100077, 0, 0, 0, '0', 0, 0, 0, 0, 2489.50, -5446.47, 47.05, 5.52, 300, 0, 0, 0, NULL, NULL, NULL, NULL, 0), -- Gidwin Goldbraids
(10000156, 100078, 0, 0, 0, '0', 0, 0, 0, 0, 2493.94, -5441.89, 47.05, 5.52, 300, 0, 0, 0, NULL, NULL, NULL, NULL, 0), -- Tarenar Sunstrike
(10000157, 100085, 0, 0, 0, '0', 0, 0, 0, 0, 2495.88, -5439.88, 47.05, 5.52, 300, 0, 0, 0, NULL, NULL, NULL, NULL, 0), -- Aenea
(10000158, 96553, 0, 0, 0, '0', 0, 0, 0, 0, 2467.49, -5462.51, 47.05, 5.52, 300, 0, 0, 0, NULL, NULL, NULL, NULL, 0), -- Katherine the Pure
(10000159, 100091, 0, 0, 0, '0', 0, 0, 0, 0, 2463.10, -5467.13, 47.05, 5.52, 300, 0, 0, 0, NULL, NULL, NULL, NULL, 0), -- Noellene
(10000160, 100074, 0, 0, 0, '0', 0, 0, 0, 0, 2456.72, -5473.73, 47.05, 5.52, 300, 0, 0, 0, NULL, NULL, NULL, NULL, 0), -- Crusader MacKellar
(10000161, 99984, 0, 0, 0, '0', 0, 0, 0, 0, 2482.05, -5447.99, 47.05, 5.52, 300, 0, 0, 0, NULL, NULL, NULL, NULL, 0), -- Brother Wilhelm
(10000162, 99925, 0, 0, 0, '0', 0, 0, 0, 0, 2486.48, -5443.41, 47.05, 5.52, 300, 0, 0, 0, NULL, NULL, NULL, NULL, 0), -- Vindicator Kuros
(10000163, 99943, 0, 0, 0, '0', 0, 0, 0, 0, 2488.43, -5441.40, 47.05, 5.52, 300, 0, 0, 0, NULL, NULL, NULL, NULL, 0), -- Champion Bachi
(10000164, 99996, 0, 0, 0, '0', 0, 0, 0, 0, 2492.82, -5436.78, 47.05, 5.52, 300, 0, 0, 0, NULL, NULL, NULL, NULL, 0), -- Leoric Von Zeldig
(10000165, 99987, 0, 0, 0, '0', 0, 0, 0, 0, 2464.61, -5459.80, 47.05, 5.52, 300, 0, 0, 0, NULL, NULL, NULL, NULL, 0), -- Brother Sammuel
(10000166, 99946, 0, 0, 0, '0', 0, 0, 0, 0, 2458.27, -5466.43, 47.05, 5.52, 300, 0, 0, 0, NULL, NULL, NULL, NULL, 0), -- Defender Sorli
(10000167, 100075, 0, 0, 0, '0', 0, 0, 0, 0, 2453.83, -5471.01, 47.05, 5.52, 300, 0, 0, 0, NULL, NULL, NULL, NULL, 0), -- Crusader Jonathan
(10000168, 100006, 0, 0, 0, '0', 0, 0, 0, 0, 2479.17, -5445.28, 47.05, 5.52, 300, 0, 0, 0, NULL, NULL, NULL, NULL, 0), -- Vindicator Baatun
(10000169, 99945, 0, 0, 0, '0', 0, 0, 0, 0, 2483.60, -5440.70, 47.05, 5.52, 300, 0, 0, 0, NULL, NULL, NULL, NULL, 0), -- Azar Stronghammer
(10000170, 99994, 0, 0, 0, '0', 0, 0, 0, 0, 2485.54, -5438.68, 47.05, 5.52, 300, 0, 0, 0, NULL, NULL, NULL, NULL, 0), -- Jorad Mace
(10000171, 100076, 0, 0, 0, '0', 0, 0, 0, 0, 2489.94, -5434.06, 47.05, 5.52, 300, 0, 0, 0, NULL, NULL, NULL, NULL, 0), -- Talren Highbeacon
(10000172, 99924, 0, 0, 0, '0', 0, 0, 0, 0, 2461.63, -5456.95, 47.05, 5.52, 300, 0, 0, 0, NULL, NULL, NULL, NULL, 0), -- Vindicator Aesom
(10000173, 100093, 0, 0, 0, '0', 0, 0, 0, 0, 2457.19, -5461.53, 47.05, 5.52, 300, 0, 0, 0, NULL, NULL, NULL, NULL, 0), -- Kavaan
(10000174, 100086, 0, 0, 0, '0', 0, 0, 0, 0, 2450.77, -5468.08, 47.05, 5.52, 300, 0, 0, 0, NULL, NULL, NULL, NULL, 0), -- Master Pyreanor
(10000175, 100081, 0, 0, 0, '0', 0, 0, 0, 0, 2476.11, -5442.35, 47.05, 5.52, 300, 0, 0, 0, NULL, NULL, NULL, NULL, 0), -- Captain Brandon
(10000176, 99944, 0, 0, 0, '0', 0, 0, 0, 0, 2480.58, -5437.81, 47.05, 5.52, 300, 0, 0, 0, NULL, NULL, NULL, NULL, 0), -- Defender Adrielle
(10000177, 99999, 0, 0, 0, '0', 0, 0, 0, 0, 2482.52, -5435.80, 47.05, 5.52, 300, 0, 0, 0, NULL, NULL, NULL, NULL, 0), -- Lord Solanar Bloodwrath
(10000178, 100002, 0, 0, 0, '0', 0, 0, 0, 0, 2486.96, -5431.22, 47.05, 5.52, 300, 0, 0, 0, NULL, NULL, NULL, NULL, 0), -- Sunwalker Reha
(10000179, 99988, 0, 0, 0, '0', 0, 0, 0, 0, 2458.76, -5454.21, 47.05, 5.52, 300, 0, 0, 0, NULL, NULL, NULL, NULL, 0), -- Bromos Grummner
(10000180, 99990, 0, 0, 0, '0', 0, 0, 0, 0, 2454.33, -5458.78, 47.05, 5.52, 300, 0, 0, 0, NULL, NULL, NULL, NULL, 0), -- Crusade Commander Entari
(10000181, 100001, 0, 0, 0, '0', 0, 0, 0, 0, 2447.91, -5465.34, 47.05, 5.52, 300, 0, 0, 0, NULL, NULL, NULL, NULL, 0), -- Sunwalker Atohmo
(10000182, 96554, 0, 0, 0, '0', 0, 0, 0, 0, 2473.24, -5439.60, 47.05, 5.52, 300, 0, 0, 0, NULL, NULL, NULL, NULL, 0), -- Valgar Highforge
(10000183, 99927, 0, 0, 0, '0', 0, 0, 0, 0, 2477.72, -5435.07, 47.05, 5.52, 300, 0, 0, 0, NULL, NULL, NULL, NULL, 0), -- Sunwalker Saern
(10000184, 100072, 0, 0, 0, '0', 0, 0, 0, 0, 2484.10, -5428.47, 47.05, 5.52, 300, 0, 0, 0, NULL, NULL, NULL, NULL, 0), -- Crusader Sunborn
(10000185, 100082, 0, 0, 0, '0', 0, 0, 0, 0, 2455.71, -5451.11, 47.05, 5.52, 300, 0, 0, 0, NULL, NULL, NULL, NULL, 0), -- Eadric the Pure
(10000186, 100008, 0, 0, 0, '0', 0, 0, 0, 0, 2453.76, -5453.12, 47.05, 5.52, 300, 0, 0, 0, NULL, NULL, NULL, NULL, 0), -- Commander Falstaav
(10000187, 100094, 0, 0, 0, '0', 0, 0, 0, 0, 2451.31, -5455.72, 47.05, 5.52, 300, 0, 0, 0, NULL, NULL, NULL, NULL, 0), -- Jol
(10000188, 100088, 0, 0, 0, '0', 0, 0, 0, 0, 2446.88, -5460.30, 47.05, 5.52, 300, 0, 0, 0, NULL, NULL, NULL, NULL, 0), -- Champion Vranesh
(10000189, 100092, 0, 0, 0, '0', 0, 0, 0, 0, 2444.93, -5462.32, 47.05, 5.52, 300, 0, 0, 0, NULL, NULL, NULL, NULL, 0), -- Osselan
(10000190, 99983, 0, 0, 0, '0', 0, 0, 0, 0, 2470.27, -5436.59, 47.05, 5.52, 300, 0, 0, 0, NULL, NULL, NULL, NULL, 0), -- Duthorian Rall
(10000191, 100073, 0, 0, 0, '0', 0, 0, 0, 0, 2474.70, -5432.01, 47.05, 5.52, 300, 0, 0, 0, NULL, NULL, NULL, NULL, 0), -- Crusader Rhydalla
(10000192, 100080, 0, 0, 0, '0', 0, 0, 0, 0, 2476.64, -5429.99, 47.05, 5.52, 300, 0, 0, 0, NULL, NULL, NULL, NULL, 0), -- Captain Arnath
(10000193, 100084, 0, 0, 0, '0', 0, 0, 0, 0, 2481.04, -5425.38, 47.05, 5.52, 300, 0, 0, 0, NULL, NULL, NULL, NULL, 0), -- Brandur Ironhammer
(10000194, 99998, 0, 0, 0, '0', 0, 0, 0, 0, 2452.82, -5448.39, 47.05, 5.52, 300, 0, 0, 0, NULL, NULL, NULL, NULL, 0), -- Knight-Lord Bloodvalor
(10000195, 100089, 0, 0, 0, '0', 0, 0, 0, 0, 2448.42, -5453.01, 47.05, 5.52, 300, 0, 0, 0, NULL, NULL, NULL, NULL, 0), -- Sangrias Stillblade
(10000196, 100095, 0, 0, 0, '0', 0, 0, 0, 0, 2442.05, -5459.60, 47.05, 5.52, 300, 0, 0, 0, NULL, NULL, NULL, NULL, 0), -- Aurelon
(10000197, 99926, 0, 0, 0, '0', 0, 0, 0, 0, 2467.38, -5433.87, 47.05, 5.52, 300, 0, 0, 0, NULL, NULL, NULL, NULL, 0), -- Sunwalker Dezco
(10000198, 100090, 0, 0, 0, '0', 0, 0, 0, 0, 2471.81, -5429.29, 47.05, 5.52, 300, 0, 0, 0, NULL, NULL, NULL, NULL, 0), -- Ithelis
(10000199, 96596, 0, 0, 0, '0', 0, 0, 0, 0, 2478.16, -5422.66, 47.05, 5.52, 300, 0, 0, 0, NULL, NULL, NULL, NULL, 0); -- Crusader Lord Lantinga

-- Seated
DELETE FROM `creature_addon` WHERE `guid` BETWEEN 10000130 AND 10000199;
INSERT INTO `creature_addon` (`guid`, `StandState`) VALUES
(10000140, 5),
(10000141, 5),
(10000142, 5),
(10000143, 5),
(10000144, 5),
(10000145, 5),
(10000146, 5),
(10000147, 5),
(10000148, 5),
(10000149, 5),
(10000150, 5),
(10000151, 5),
(10000152, 5),
(10000153, 5),
(10000154, 5),
(10000155, 5),
(10000156, 5),
(10000157, 5),
(10000158, 5),
(10000159, 5),
(10000160, 5),
(10000161, 5),
(10000162, 5),
(10000163, 5),
(10000164, 5),
(10000165, 5),
(10000166, 5),
(10000167, 5),
(10000168, 5),
(10000169, 5),
(10000170, 5),
(10000171, 5),
(10000172, 5),
(10000173, 5),
(10000174, 5),
(10000175, 5),
(10000176, 5),
(10000177, 5),
(10000178, 5),
(10000179, 5),
(10000180, 5),
(10000181, 5),
(10000182, 5),
(10000183, 5),
(10000184, 5),
(10000185, 5),
(10000186, 5),
(10000187, 5),
(10000188, 5),
(10000189, 5),
(10000190, 5),
(10000191, 5),
(10000192, 5),
(10000193, 5),
(10000194, 5),
(10000195, 5),
(10000196, 5),
(10000197, 5),
(10000198, 5),
(10000199, 5);

DELETE FROM `gameobject` WHERE `guid` IN (10000106, 10000107);
INSERT INTO `gameobject` (`guid`, `id`, `map`, `zoneId`, `areaId`, `spawnDifficulties`, `phaseUseFlags`, `PhaseId`, `PhaseGroup`, `terrainSwapMap`, `position_x`, `position_y`, `position_z`, `orientation`, `rotation0`, `rotation1`, `rotation2`, `rotation3`, `spawntimesecs`, `animprogress`, `state`, `ScriptName`, `StringId`, `VerifiedBuild`) VALUES
(10000106, 252662, 0, 0, 0, '0', 0, 0, 0, -1, 2300.520, -5338.930, 90.420, 2.3736, 0, 0, 0.927184, 0.374607, 60, 255, 1, '', NULL, 0); -- Secret Door, Light's Hope Chapel
INSERT INTO `gameobject` (`guid`, `id`, `map`, `zoneId`, `areaId`, `spawnDifficulties`, `phaseUseFlags`, `PhaseId`, `PhaseGroup`, `terrainSwapMap`, `position_x`, `position_y`, `position_z`, `orientation`, `rotation0`, `rotation1`, `rotation2`, `rotation3`, `spawntimesecs`, `animprogress`, `state`, `ScriptName`, `StringId`, `VerifiedBuild`) VALUES
(10000107, 241144, 0, 0, 0, '0', 0, 0, 0, -1, 2494.500, -5474.580, 48.920, 2.4050, 0, 0, 0.932970, 0.359954, 60, 255, 1, '', NULL, 0); -- Altar of Ancient Kings, below the Libram

-- The Libram, to whoever has walked with Maxwell
DELETE FROM `npc_spellclick_spells` WHERE `npc_entry`=92403;
INSERT INTO `npc_spellclick_spells` (`npc_entry`, `spell_id`, `cast_flags`, `user_type`) VALUES
(92403, 183124, 3, 0);

DELETE FROM `conditions` WHERE (`SourceTypeOrReferenceId`=18 AND `SourceGroup`=92403) OR (`SourceTypeOrReferenceId`=32 AND `SourceGroup`=3 AND `SourceEntry` IN (90259, 91866, 100031, 96553, 96554, 96596, 99924, 99925, 99926, 99927, 99943, 99944, 99945, 99946, 99947, 99972, 99976, 99978, 99980, 99982, 99983, 99984, 99987, 99988, 99990, 99992, 99994, 99995, 99996, 99997, 99998, 99999, 100001, 100002, 100006, 100008, 100070, 100071, 100072, 100073, 100074, 100075, 100076, 100077, 100078, 100080, 100081, 100082, 100084, 100085, 100086, 100087, 100088, 100089, 100090, 100091, 100092, 100093, 100094, 100095, 100239, 100240, 100241));
INSERT INTO `conditions` (`SourceTypeOrReferenceId`, `SourceGroup`, `SourceEntry`, `SourceId`, `ElseGroup`, `ConditionTypeOrReference`, `ConditionTarget`, `ConditionValue1`, `ConditionValue2`, `ConditionValue3`, `NegativeCondition`, `ErrorType`, `ErrorTextId`, `ScriptName`, `Comment`) VALUES
(18, 92403, 183124, 0, 0, 47, 0, 38566, 8, 0, 0, 0, 0, '', 'Libram of Ancient Kings: A United Force under way'),
(18, 92403, 183124, 0, 0, 48, 0, 280781, 0, 1, 0, 0, 0, '', 'Libram of Ancient Kings: Maxwell accompanied'),
(32, 3, 100031, 0, 0, 47, 0, 38576, 74, 0, 0, 0, 0, '', 'Maxwell, the hall''s entrance: We Meet at Light''s Hope taken or rewarded'),
(32, 3, 100031, 0, 0, 47, 0, 38566, 1, 0, 0, 0, 0, '', 'Maxwell, the hall''s entrance: until A United Force is taken'),
(32, 3, 91866, 0, 0, 47, 0, 38566, 66, 0, 0, 0, 0, '', 'Maxwell, by the Libram: A United Force complete or rewarded'),
(32, 3, 90259, 0, 0, 47, 0, 38566, 64, 0, 0, 0, 0, '', 'Maxwell, Sanctum: A United Force rewarded'),
(32, 3, 96553, 0, 0, 47, 0, 38576, 74, 0, 0, 0, 0, '', 'Katherine the Pure: We Meet at Light''s Hope taken or rewarded'),
(32, 3, 96554, 0, 0, 47, 0, 38576, 74, 0, 0, 0, 0, '', 'Valgar Highforge: We Meet at Light''s Hope taken or rewarded'),
(32, 3, 96596, 0, 0, 47, 0, 38576, 74, 0, 0, 0, 0, '', 'Crusader Lord Lantinga: We Meet at Light''s Hope taken or rewarded'),
(32, 3, 99924, 0, 0, 47, 0, 38576, 74, 0, 0, 0, 0, '', 'Vindicator Aesom: We Meet at Light''s Hope taken or rewarded'),
(32, 3, 99925, 0, 0, 47, 0, 38576, 74, 0, 0, 0, 0, '', 'Vindicator Kuros: We Meet at Light''s Hope taken or rewarded'),
(32, 3, 99926, 0, 0, 47, 0, 38576, 74, 0, 0, 0, 0, '', 'Sunwalker Dezco: We Meet at Light''s Hope taken or rewarded'),
(32, 3, 99927, 0, 0, 47, 0, 38576, 74, 0, 0, 0, 0, '', 'Sunwalker Saern: We Meet at Light''s Hope taken or rewarded'),
(32, 3, 99943, 0, 0, 47, 0, 38576, 74, 0, 0, 0, 0, '', 'Champion Bachi: We Meet at Light''s Hope taken or rewarded'),
(32, 3, 99944, 0, 0, 47, 0, 38576, 74, 0, 0, 0, 0, '', 'Defender Adrielle: We Meet at Light''s Hope taken or rewarded'),
(32, 3, 99945, 0, 0, 47, 0, 38576, 74, 0, 0, 0, 0, '', 'Azar Stronghammer: We Meet at Light''s Hope taken or rewarded'),
(32, 3, 99946, 0, 0, 47, 0, 38576, 74, 0, 0, 0, 0, '', 'Defender Sorli: We Meet at Light''s Hope taken or rewarded'),
(32, 3, 99947, 0, 0, 47, 0, 38576, 74, 0, 0, 0, 0, '', 'Lord Irulon Trueblade: We Meet at Light''s Hope taken or rewarded'),
(32, 3, 99972, 0, 0, 47, 0, 38576, 74, 0, 0, 0, 0, '', 'Arthur the Faithful: We Meet at Light''s Hope taken or rewarded'),
(32, 3, 99976, 0, 0, 47, 0, 38576, 74, 0, 0, 0, 0, '', 'Crusader Lord Dalfors: We Meet at Light''s Hope taken or rewarded'),
(32, 3, 99978, 0, 0, 47, 0, 38576, 74, 0, 0, 0, 0, '', 'Mehlar Dawnblade: We Meet at Light''s Hope taken or rewarded'),
(32, 3, 99980, 0, 0, 47, 0, 38576, 74, 0, 0, 0, 0, '', 'Vindicator Corin: We Meet at Light''s Hope taken or rewarded'),
(32, 3, 99982, 0, 0, 47, 0, 38576, 74, 0, 0, 0, 0, '', 'Tiza Battleforge: We Meet at Light''s Hope taken or rewarded'),
(32, 3, 99983, 0, 0, 47, 0, 38576, 74, 0, 0, 0, 0, '', 'Duthorian Rall: We Meet at Light''s Hope taken or rewarded'),
(32, 3, 99984, 0, 0, 47, 0, 38576, 74, 0, 0, 0, 0, '', 'Brother Wilhelm: We Meet at Light''s Hope taken or rewarded'),
(32, 3, 99987, 0, 0, 47, 0, 38576, 74, 0, 0, 0, 0, '', 'Brother Sammuel: We Meet at Light''s Hope taken or rewarded'),
(32, 3, 99988, 0, 0, 47, 0, 38576, 74, 0, 0, 0, 0, '', 'Bromos Grummner: We Meet at Light''s Hope taken or rewarded'),
(32, 3, 99990, 0, 0, 47, 0, 38576, 74, 0, 0, 0, 0, '', 'Crusade Commander Entari: We Meet at Light''s Hope taken or rewarded'),
(32, 3, 99992, 0, 0, 47, 0, 38576, 74, 0, 0, 0, 0, '', 'Crusade Commander Eligor Dawnbringer: We Meet at Light''s Hope taken or rewarded'),
(32, 3, 99994, 0, 0, 47, 0, 38576, 74, 0, 0, 0, 0, '', 'Jorad Mace: We Meet at Light''s Hope taken or rewarded'),
(32, 3, 99995, 0, 0, 47, 0, 38576, 74, 0, 0, 0, 0, '', 'Justicar Julia Celeste: We Meet at Light''s Hope taken or rewarded'),
(32, 3, 99996, 0, 0, 47, 0, 38576, 74, 0, 0, 0, 0, '', 'Leoric Von Zeldig: We Meet at Light''s Hope taken or rewarded'),
(32, 3, 99997, 0, 0, 47, 0, 38576, 74, 0, 0, 0, 0, '', 'Arator the Redeemer: We Meet at Light''s Hope taken or rewarded'),
(32, 3, 99998, 0, 0, 47, 0, 38576, 74, 0, 0, 0, 0, '', 'Knight-Lord Bloodvalor: We Meet at Light''s Hope taken or rewarded'),
(32, 3, 99999, 0, 0, 47, 0, 38576, 74, 0, 0, 0, 0, '', 'Lord Solanar Bloodwrath: We Meet at Light''s Hope taken or rewarded'),
(32, 3, 100001, 0, 0, 47, 0, 38576, 74, 0, 0, 0, 0, '', 'Sunwalker Atohmo: We Meet at Light''s Hope taken or rewarded'),
(32, 3, 100002, 0, 0, 47, 0, 38576, 74, 0, 0, 0, 0, '', 'Sunwalker Reha: We Meet at Light''s Hope taken or rewarded'),
(32, 3, 100006, 0, 0, 47, 0, 38576, 74, 0, 0, 0, 0, '', 'Vindicator Baatun: We Meet at Light''s Hope taken or rewarded'),
(32, 3, 100008, 0, 0, 47, 0, 38576, 74, 0, 0, 0, 0, '', 'Commander Falstaav: We Meet at Light''s Hope taken or rewarded'),
(32, 3, 100070, 0, 0, 47, 0, 38576, 74, 0, 0, 0, 0, '', 'Crusader Valus: We Meet at Light''s Hope taken or rewarded'),
(32, 3, 100071, 0, 0, 47, 0, 38576, 74, 0, 0, 0, 0, '', 'Orik Trueheart: We Meet at Light''s Hope taken or rewarded'),
(32, 3, 100072, 0, 0, 47, 0, 38576, 74, 0, 0, 0, 0, '', 'Crusader Sunborn: We Meet at Light''s Hope taken or rewarded'),
(32, 3, 100073, 0, 0, 47, 0, 38576, 74, 0, 0, 0, 0, '', 'Crusader Rhydalla: We Meet at Light''s Hope taken or rewarded'),
(32, 3, 100074, 0, 0, 47, 0, 38576, 74, 0, 0, 0, 0, '', 'Crusader MacKellar: We Meet at Light''s Hope taken or rewarded'),
(32, 3, 100075, 0, 0, 47, 0, 38576, 74, 0, 0, 0, 0, '', 'Crusader Jonathan: We Meet at Light''s Hope taken or rewarded'),
(32, 3, 100076, 0, 0, 47, 0, 38576, 74, 0, 0, 0, 0, '', 'Talren Highbeacon: We Meet at Light''s Hope taken or rewarded'),
(32, 3, 100077, 0, 0, 47, 0, 38576, 74, 0, 0, 0, 0, '', 'Gidwin Goldbraids: We Meet at Light''s Hope taken or rewarded'),
(32, 3, 100078, 0, 0, 47, 0, 38576, 74, 0, 0, 0, 0, '', 'Tarenar Sunstrike: We Meet at Light''s Hope taken or rewarded'),
(32, 3, 100080, 0, 0, 47, 0, 38576, 74, 0, 0, 0, 0, '', 'Captain Arnath: We Meet at Light''s Hope taken or rewarded'),
(32, 3, 100081, 0, 0, 47, 0, 38576, 74, 0, 0, 0, 0, '', 'Captain Brandon: We Meet at Light''s Hope taken or rewarded'),
(32, 3, 100082, 0, 0, 47, 0, 38576, 74, 0, 0, 0, 0, '', 'Eadric the Pure: We Meet at Light''s Hope taken or rewarded'),
(32, 3, 100084, 0, 0, 47, 0, 38576, 74, 0, 0, 0, 0, '', 'Brandur Ironhammer: We Meet at Light''s Hope taken or rewarded'),
(32, 3, 100085, 0, 0, 47, 0, 38576, 74, 0, 0, 0, 0, '', 'Aenea: We Meet at Light''s Hope taken or rewarded'),
(32, 3, 100086, 0, 0, 47, 0, 38576, 74, 0, 0, 0, 0, '', 'Master Pyreanor: We Meet at Light''s Hope taken or rewarded'),
(32, 3, 100087, 0, 0, 47, 0, 38576, 74, 0, 0, 0, 0, '', 'Champion Cyssa Dawnrose: We Meet at Light''s Hope taken or rewarded'),
(32, 3, 100088, 0, 0, 47, 0, 38576, 74, 0, 0, 0, 0, '', 'Champion Vranesh: We Meet at Light''s Hope taken or rewarded'),
(32, 3, 100089, 0, 0, 47, 0, 38576, 74, 0, 0, 0, 0, '', 'Sangrias Stillblade: We Meet at Light''s Hope taken or rewarded'),
(32, 3, 100090, 0, 0, 47, 0, 38576, 74, 0, 0, 0, 0, '', 'Ithelis: We Meet at Light''s Hope taken or rewarded'),
(32, 3, 100091, 0, 0, 47, 0, 38576, 74, 0, 0, 0, 0, '', 'Noellene: We Meet at Light''s Hope taken or rewarded'),
(32, 3, 100092, 0, 0, 47, 0, 38576, 74, 0, 0, 0, 0, '', 'Osselan: We Meet at Light''s Hope taken or rewarded'),
(32, 3, 100093, 0, 0, 47, 0, 38576, 74, 0, 0, 0, 0, '', 'Kavaan: We Meet at Light''s Hope taken or rewarded'),
(32, 3, 100094, 0, 0, 47, 0, 38576, 74, 0, 0, 0, 0, '', 'Jol: We Meet at Light''s Hope taken or rewarded'),
(32, 3, 100095, 0, 0, 47, 0, 38576, 74, 0, 0, 0, 0, '', 'Aurelon: We Meet at Light''s Hope taken or rewarded'),
(32, 3, 100241, 0, 0, 47, 0, 38576, 74, 0, 0, 0, 0, '', 'Aponi Brightmane: We Meet at Light''s Hope taken or rewarded'),
(32, 3, 100239, 0, 1, 47, 0, 38576, 74, 0, 0, 0, 0, '', 'Lady Liadrin: We Meet at Light''s Hope taken or rewarded'),
(32, 3, 100239, 0, 1, 47, 0, 38566, 1, 0, 0, 0, 0, '', 'Lady Liadrin: A United Force not taken'),
(32, 3, 100239, 0, 1, 57, 1, 0, 0, 0, 1, 0, 0, '', 'Lady Liadrin: in the pews'),
(32, 3, 100239, 0, 2, 47, 0, 38576, 74, 0, 0, 0, 0, '', 'Lady Liadrin: We Meet at Light''s Hope taken or rewarded'),
(32, 3, 100239, 0, 2, 48, 0, 278031, 0, 0, 0, 0, 0, '', 'Lady Liadrin: the Libram not signed'),
(32, 3, 100239, 0, 2, 57, 1, 0, 0, 0, 1, 0, 0, '', 'Lady Liadrin: in the pews'),
(32, 3, 100239, 0, 3, 57, 1, 0, 0, 0, 0, 0, 0, '', 'Lady Liadrin: the player''s own, at the ceremony'),
(32, 3, 100240, 0, 1, 47, 0, 38576, 74, 0, 0, 0, 0, '', 'Vindicator Boros: We Meet at Light''s Hope taken or rewarded'),
(32, 3, 100240, 0, 1, 47, 0, 38566, 1, 0, 0, 0, 0, '', 'Vindicator Boros: A United Force not taken'),
(32, 3, 100240, 0, 1, 57, 1, 0, 0, 0, 1, 0, 0, '', 'Vindicator Boros: in the pews'),
(32, 3, 100240, 0, 2, 47, 0, 38576, 74, 0, 0, 0, 0, '', 'Vindicator Boros: We Meet at Light''s Hope taken or rewarded'),
(32, 3, 100240, 0, 2, 48, 0, 278031, 0, 0, 0, 0, 0, '', 'Vindicator Boros: the Libram not signed'),
(32, 3, 100240, 0, 2, 57, 1, 0, 0, 0, 1, 0, 0, '', 'Vindicator Boros: in the pews'),
(32, 3, 100240, 0, 3, 57, 1, 0, 0, 0, 0, 0, 0, '', 'Vindicator Boros: the player''s own, at the ceremony');

DELETE FROM `creature_text` WHERE `CreatureID` IN (90259, 100239, 100240, 103479);
INSERT INTO `creature_text` (`CreatureID`, `GroupID`, `ID`, `Text`, `Type`, `Language`, `Probability`, `Emote`, `Duration`, `Sound`, `SoundPlayType`, `BroadcastTextId`, `TextRange`, `comment`) VALUES
(103479, 0, 0, 'These fine men and women need a leader, $p. Your deeds prove you are the clear choice to bear that burden. Come, I will address them on your behalf.', 12, 0, 100, 0, 0, 63831, 0, 94425, 0, 'Maxwell Tyrosus'),
(103479, 1, 0, 'Paladins of Azeroth, you''ve gathered to mourn the loss of Highlord Tirion Fordring. Many of you looked to him as an ideal, the paragon of what we all strive to be.', 14, 0, 100, 0, 0, 63832, 0, 94426, 0, 'Maxwell Tyrosus'),
(103479, 2, 0, 'Let us observe a moment of silence for a great soldier, leader, and friend. In the Light we are one, brother. Always.', 14, 0, 100, 0, 0, 63833, 0, 98557, 0, 'Maxwell Tyrosus'),
(103479, 3, 0, 'Inscribe your name into the Libram of Ancient Kings so that we may begin the ceremony.', 12, 0, 100, 0, 0, 63834, 0, 101715, 0, 'Maxwell Tyrosus'),
(103479, 4, 0, 'You all know the noble deeds of the champion at my side. $p has been chosen by the Light to succeed Tirion as Highlord. Under our new leader, this order shall become a mighty weapon brought to bear against the Legion!', 14, 0, 100, 0, 0, 63835, 0, 94427, 0, 'Maxwell Tyrosus'),
(103479, 5, 0, 'We must stand together against the coming darkness. We must cast aside the shackles of race and kingdom. We must unite as one!', 14, 0, 100, 0, 0, 63836, 0, 98559, 0, 'Maxwell Tyrosus'),
(103479, 6, 0, 'On this day, the Order of the Silver Hand is reborn! Together, Sargeras himself shall shudder at our might!', 14, 0, 100, 0, 0, 63839, 0, 94428, 0, 'Maxwell Tyrosus'),
(100239, 0, 0, 'The Blood Knights stand by you, Highlord $p. Azeroth will not fall!', 12, 0, 100, 0, 0, 63837, 0, 98600, 1, 'Lady Liadrin'),
(100240, 0, 0, 'We pledge ourselves to your cause, Highlord!', 12, 0, 100, 0, 0, 63838, 0, 98602, 1, 'Vindicator Boros'),
(90259, 0, 0, 'My life for the Silver Hand, Highlord.', 12, 0, 100, 0, 0, 70172, 0, 120614, 0, 'Maxwell Tyrosus');
