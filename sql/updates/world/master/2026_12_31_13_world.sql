-- Dalaran (Broken Isles): the imported people hold their weapons and tools. Retail sniffs (12.1.7.71586) show the same items in hand;
-- Prince Farondis (106843) has nothing in hand there
UPDATE `creature` c JOIN `creature_equip_template` e ON e.`CreatureID`=c.`id` AND e.`ID`=1 SET c.`equipment_id`=1 WHERE c.`guid` BETWEEN 40000000 AND 40000665 AND c.`equipment_id`=0 AND c.`id`<>106843;
