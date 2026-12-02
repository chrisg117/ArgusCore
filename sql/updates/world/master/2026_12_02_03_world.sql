-- Emerald Nightmare return portals: each wing's return trigger leads back to that
-- wing's own spot in the hub (client WorldSafeLocs "7.0 Nightmare Raid - Nexus - <wing>"),
-- and stands 6 yd behind the wing's arrival point ("Transfer Loc - <wing>"), clear of
-- the trigger's 3 yd radius plus 1.5 yd combat reach. Un'goro (152007) was already right.
DELETE FROM `areatrigger_template_actions` WHERE `AreaTriggerId` IN (152008, 152009, 152010) AND `IsCustom` = 1;
INSERT INTO `areatrigger_template_actions` (`AreaTriggerId`, `IsCustom`, `ActionType`, `ActionParam`, `TargetType`) VALUES
(152008, 1, 2, 5679, 5), -- stands in the Emerald Dreamway -> Nexus - Four Dragons
(152009, 1, 2, 5680, 5), -- stands in Grizzly Hills -> Nexus - Grizzly Hills
(152010, 1, 2, 5678, 5); -- stands in Mulgore -> Nexus - Thunder Bluff

UPDATE `areatrigger` SET `PosX` = 451.20, `PosY` = -12738.54, `PosZ` = 28.24 WHERE `SpawnId` = 1520206; -- behind 5690
UPDATE `areatrigger` SET `PosX` = -12368.12, `PosY` = -12952.62, `PosZ` = 328.91 WHERE `SpawnId` = 1520207; -- behind 5691
UPDATE `areatrigger` SET `PosX` = 11314.57, `PosY` = 11048.75, `PosZ` = 8.06 WHERE `SpawnId` = 1520208; -- behind 5688
