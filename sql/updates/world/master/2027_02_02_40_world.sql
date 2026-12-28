-- The Legion's cannons in the Black City (Broken Shore scenario, map 1460): their script is on their own three
-- spawns. The creature they are, 55091, is a helper that is used in End Time and the Well of Eternity as well.
UPDATE `creature_template` SET `ScriptName`='' WHERE `entry`=55091 AND `ScriptName`='npc_broken_shore_siege_cannon';
UPDATE `creature` SET `ScriptName`='npc_broken_shore_siege_cannon' WHERE `guid` IN (14605010, 14605011, 14605012) AND `id`=55091 AND `map`=1460;
