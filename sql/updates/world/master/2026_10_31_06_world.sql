-- The Dalaran order campaign aura (224240) only knew In the Blink of an Eye 44184; the built Stormwind chain rewards 44663, so its players never met their class messenger.
DELETE FROM `spell_area` WHERE `spell`=224240 AND `area`=7502 AND `quest_start`=44663;
INSERT INTO `spell_area` (`spell`, `area`, `quest_start`, `quest_end`, `aura_spell`, `racemask`, `gender`, `flags`, `quest_start_status`, `quest_end_status`) VALUES
(224240, 7502, 44663, 0, 0, 0, 2, 3, 64, 11);
