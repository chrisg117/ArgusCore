-- The New Blood scenario (map 1522), the archive (The Pit Lord's Secrets): the Tome of Blighted Implements floats open
-- in the centre of the rune circle, and six open fel tomes lie on its outer ring facing it, in two groups of three
-- across the circle. All are the Legion fel book (7lg_legion_book01) in its open state. Places paced in game: the
-- ring is centred on 3095.99, 965.00; the outer tomes sit 14 yards out.
-- The central tome glows as a quest object the whole time but is never used: the tome is looted off Calydus (below).
-- It is a generic object whose condition (55569, always met; hotfixes 2026_12_09_01) makes the server mark it to sparkle
UPDATE `gameobject_template` SET `type`=5, `displayId`=26998, `size`=1, `Data0`=0, `Data1`=1, `Data6`=55569 WHERE `entry`=1522002;
UPDATE `gameobject_template_addon` SET `flags`=0 WHERE `entry`=1522002;
DELETE FROM `gameobject_loot_template` WHERE `Entry`=1522002;
UPDATE `gameobject` SET `position_x`=3095.99, `position_y`=965.00, `position_z`=259.20, `orientation`=1.5708, `rotation2`=0.707107, `rotation3`=0.707107, `state`=0 WHERE `guid`=15220002 AND `id`=1522002;

-- Once Calydus says to take it, a click on him casts Collecting (86855, 2 s) and opens his loot, the tome (the script
-- sets the click flag then and opens a loot of its own per player). No gossip menu: a test one is cleared here
DELETE FROM `gossip_menu` WHERE `MenuID`=1522001;
DELETE FROM `creature_template_gossip` WHERE `CreatureID`=101050;
DELETE FROM `npc_spellclick_spells` WHERE `npc_entry`=101050;
INSERT INTO `npc_spellclick_spells` (`npc_entry`, `spell_id`, `cast_flags`, `user_type`) VALUES
(101050, 86855, 1, 0);
DELETE FROM `creature_loot_template` WHERE `Entry`=1522001;
INSERT INTO `creature_loot_template` (`Entry`, `ItemType`, `Item`, `Chance`, `QuestRequired`, `LootMode`, `GroupId`, `MinCount`, `MaxCount`, `Comment`) VALUES
(1522001, 0, 132512, 100, 0, 1, 0, 1, 1, 'Calydus (101050), the archive: Tome of Blighted Implements');
DELETE FROM `spell_script_names` WHERE `spell_id`=86855 AND `ScriptName`='spell_dreadscar_collecting';
INSERT INTO `spell_script_names` (`spell_id`, `ScriptName`) VALUES
(86855, 'spell_dreadscar_collecting');

DELETE FROM `gameobject_template` WHERE `entry`=1522003;
INSERT INTO `gameobject_template` (`entry`, `type`, `displayId`, `name`, `IconName`, `castBarCaption`, `unk1`, `size`, `VerifiedBuild`) VALUES
(1522003, 5, 26998, 'Fel Tome', '', '', '', 1, 0); -- fork template: the archive's outer tomes (generic, not usable)

DELETE FROM `gameobject` WHERE `guid` BETWEEN 15220007 AND 15220012;
INSERT INTO `gameobject` (`guid`, `id`, `map`, `zoneId`, `areaId`, `spawnDifficulties`, `PhaseId`, `PhaseGroup`, `position_x`, `position_y`, `position_z`, `orientation`, `rotation0`, `rotation1`, `rotation2`, `rotation3`, `spawntimesecs`, `animprogress`, `state`, `VerifiedBuild`) VALUES
(15220007, 1522003, 1522, 0, 0, '12', 0, 0, 3109.58, 961.62, 257.38, 2.8972, 0, 0, 0.992546, 0.121869, 300, 255, 0, 0),
(15220008, 1522003, 1522, 0, 0, '12', 0, 0, 3107.99, 972.22, 257.38, 3.6826, 0, 0, 0.963630, -0.267238, 300, 255, 0, 0),
(15220009, 1522003, 1522, 0, 0, '12', 0, 0, 3088.77, 977.00, 257.38, 5.2534, 0, 0, 0.492424, -0.870356, 300, 255, 0, 0),
(15220010, 1522003, 1522, 0, 0, '12', 0, 0, 3082.40, 968.38, 257.38, 6.0388, 0, 0, 0.121869, -0.992546, 300, 255, 0, 0),
(15220011, 1522003, 1522, 0, 0, '12', 0, 0, 3083.99, 957.78, 257.38, 0.5411, 0, 0, 0.267238, 0.963630, 300, 255, 0, 0),
(15220012, 1522003, 1522, 0, 0, '12', 0, 0, 3103.21, 953.00, 257.38, 2.1118, 0, 0, 0.870356, 0.492424, 300, 255, 0, 0);

-- Two more fel walls close the archive's other ways out (south, toward the exit gateway, and west) and stay up.
-- Fork copies of the Jailbreak fel wall (243492): their own entries, so the Jailbreak script leaves them alone; the
-- south one is scaled up to span its 36-yard gap. Edges paced in game
DELETE FROM `gameobject_template` WHERE `entry` IN (1522004, 1522005);
INSERT INTO `gameobject_template` (`entry`, `type`, `displayId`, `name`, `IconName`, `castBarCaption`, `unk1`, `size`, `Data9`, `VerifiedBuild`) VALUES
(1522004, 0, 26055, 'Fel Wall', '', '', '', 1.15, 1, 0), -- fork template: the archive's south wall
(1522005, 0, 26055, 'Fel Wall', '', '', '', 0.94, 1, 0); -- fork template: the archive's west wall
DELETE FROM `gameobject_template_addon` WHERE `entry` IN (1522004, 1522005);
INSERT INTO `gameobject_template_addon` (`entry`, `faction`, `flags`) VALUES
(1522004, 0, 262196),
(1522005, 0, 262196);

DELETE FROM `gameobject` WHERE `guid` IN (15220013, 15220014);
INSERT INTO `gameobject` (`guid`, `id`, `map`, `zoneId`, `areaId`, `spawnDifficulties`, `PhaseId`, `PhaseGroup`, `position_x`, `position_y`, `position_z`, `orientation`, `rotation0`, `rotation1`, `rotation2`, `rotation3`, `spawntimesecs`, `animprogress`, `state`, `VerifiedBuild`) VALUES
(15220013, 1522004, 1522, 0, 0, '12', 0, 0, 3090.12, 932.26, 257.40, 4.7803, 0, 0, 0.682697, -0.730702, 300, 255, 1, 0),
(15220014, 1522005, 1522, 0, 0, '12', 0, 0, 3059.42, 966.82, 257.76, 0.0211, 0, 0, 0.010569, 0.999944, 300, 255, 1, 0);
