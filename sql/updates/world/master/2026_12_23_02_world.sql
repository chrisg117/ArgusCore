-- Rogue, Call of The Uncrowned (40832): no "class-specific solo adventure" window at the turn-in, where a recording of the quest
-- shows none. The quest's own reward spell 210908 founds the hall (192190) and opens that window (210839): only the first stays
UPDATE `quest_template` SET `RewardSpell`=192190 WHERE `ID`=40832 AND `RewardSpell`=210908;
