-- The New Blood: the Torturer at the north pillar is hostile like the other two (faction 35 in the template, the spawn's
-- script sets it), without their captives' lines. Not seen in the recording, which does not pass them: the Incinerators,
-- the Blade-Twisters, the Rockshaper and this Torturer
UPDATE `creature` SET `ScriptName`='npc_dreadscar_scenario_hostile' WHERE `guid`=15220049;
