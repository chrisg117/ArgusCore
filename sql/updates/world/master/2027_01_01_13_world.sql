-- The Nexus Vault: the Unstable Energy on the ground, which has the larger of the two bursts (211748); the others, mostly higher up,
-- have the smaller one (211755). From a retail sniff (12.1.7.71586), where each keeps to its spell
UPDATE `creature` SET `StringId`='UnstableEnergyGround' WHERE `id`=106751 AND `map`=1583 AND `guid` IN
(15830046, 15830048, 15830051, 15830053, 15830054, 15830058, 15830059, 15830060, 15830067, 15830069, 15830073, 15830076, 15830079, 15830080, 15830084, 15830088);
