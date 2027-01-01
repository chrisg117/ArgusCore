-- The Nexus Vault, before the Librarium: two Nexus-Stalkers and two Arcane Aberrants fight each other, pair by pair, and the
-- Aberrants cast. From a retail sniff (12.1.7.71586)
UPDATE `creature_template` SET `ScriptName`='npc_nexus_vault_aberrant' WHERE `entry`=106569;
UPDATE `creature` SET `StringId`='NexusVaultTunnelFight' WHERE `map`=1583 AND `guid` IN (15830091, 15830092, 15830093, 15830094);
