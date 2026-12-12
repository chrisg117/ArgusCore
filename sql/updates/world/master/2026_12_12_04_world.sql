-- Ritual Ruination (43254): the Fel Bat at Krasus' Landing is a ride, not a teleport. The client has both bats: 110479 is
-- clicked (vehicle cursor) and its spell 219917 "Fly to Finale" summons 110480, which carries the warlock along the
-- client's TaxiPath 5747 (npc_fel_bat_ritual_ruination). Vehicle 4964: one seat, the rider sits as on a mount.
UPDATE `creature` SET `id`=110479 WHERE `guid`=12205003 AND `id`=110480;
UPDATE `creature_template` SET `npcflag`=16777216 WHERE `entry`=110479;
UPDATE `creature_template` SET `npcflag`=0, `VehicleId`=4964 WHERE `entry`=110480;
UPDATE `creature_template_difficulty` SET `MinLevel`=110, `MaxLevel`=110, `LevelScalingMin`=98, `LevelScalingMax`=110 WHERE `Entry`=110479 AND `DifficultyID`=0;

DELETE FROM `npc_spellclick_spells` WHERE `npc_entry`=110479;
INSERT INTO `npc_spellclick_spells` (`npc_entry`, `spell_id`, `cast_flags`, `user_type`) VALUES
(110479, 219917, 1, 0);

DELETE FROM `conditions` WHERE (`SourceTypeOrReferenceId`=32 AND `SourceGroup`=3 AND `SourceEntry` IN (110479, 110480)) OR (`SourceTypeOrReferenceId`=18 AND `SourceGroup`=110479) OR (`SourceTypeOrReferenceId`=13 AND `SourceEntry`=219877);
INSERT INTO `conditions` (`SourceTypeOrReferenceId`, `SourceGroup`, `SourceEntry`, `SourceId`, `ElseGroup`, `ConditionTypeOrReference`, `ConditionTarget`, `ConditionValue1`, `ConditionValue2`, `ConditionValue3`, `NegativeCondition`, `Comment`) VALUES
(32, 3, 110479, 0, 0, 47, 0, 43254, 8, 0, 0, 'Fel Bat (Krasus'' Landing): Ritual Ruination incomplete'),
(18, 110479, 219917, 0, 0, 47, 0, 43254, 8, 0, 0, 'Fel Bat (Krasus'' Landing): Ritual Ruination incomplete'),
(13, 1, 219877, 0, 0, 31, 0, 3, 110479, 0, 0, 'Fly to Finale: the ridden Fel Bat appears at the one that was clicked');
