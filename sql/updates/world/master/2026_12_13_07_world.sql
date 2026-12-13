-- The Heart of the Dreadscar (998): the heart is looted off Jagganoth's body (each warlock's own loot), not a spellclick
DELETE FROM `npc_spellclick_spells` WHERE `npc_entry`=101892;
DELETE FROM `conditions` WHERE `SourceTypeOrReferenceId`=18 AND `SourceGroup`=101892 AND `SourceEntry`=200095;
DELETE FROM `spell_script_names` WHERE `spell_id`=200095;
DELETE FROM `creature_loot_template` WHERE `Entry`=1522002;
INSERT INTO `creature_loot_template` (`Entry`, `ItemType`, `Item`, `Chance`, `QuestRequired`, `LootMode`, `GroupId`, `MinCount`, `MaxCount`, `Comment`) VALUES
(1522002, 0, 132880, 100, 0, 1, 0, 1, 1, 'Jagganoth (101892), 998: Heart of the Overlord');
