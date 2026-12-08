-- The New Blood (40729): the ritual's gateway is the Summoning Portal (101433, display 68219), summoned by Ritssyn on the
-- quest's Ritual Performed POI (-869, 4439) on the grate's south-west edge, facing its centre. The ritual waits for
-- the warlock to click it (spellclick 199966, npc_new_blood_summoning_portal)
DELETE FROM `gameobject_template` WHERE `entry`=1220016;
UPDATE `creature_template` SET `npcflag`=16777216, `ScriptName`='npc_new_blood_summoning_portal' WHERE `entry`=101433;
DELETE FROM `npc_spellclick_spells` WHERE `npc_entry`=101433;
INSERT INTO `npc_spellclick_spells` (`npc_entry`, `spell_id`, `cast_flags`, `user_type`) VALUES
(101433, 199966, 1, 0);
DELETE FROM `conditions` WHERE `SourceTypeOrReferenceId`=18 AND `SourceGroup`=101433 AND `SourceEntry`=199966;
INSERT INTO `conditions` (`SourceTypeOrReferenceId`, `SourceGroup`, `SourceEntry`, `SourceId`, `ElseGroup`, `ConditionTypeOrReference`, `ConditionTarget`, `ConditionValue1`, `ConditionValue2`, `ConditionValue3`, `NegativeCondition`, `Comment`) VALUES
(18, 101433, 199966, 0, 0, 47, 0, 40729, 8, 0, 0, 'Summoning Portal: only with The New Blood incomplete');

-- The way into The Heart of the Dreadscar (40731) is a gateway in the same place
UPDATE `gameobject_template` SET `displayId`=34872, `size`=2 WHERE `entry`=1220015;
UPDATE `gameobject` SET `position_x`=-868.51, `position_y`=4438.60, `position_z`=696.66, `orientation`=0.89, `rotation0`=0, `rotation1`=0, `rotation2`=0.430457880, `rotation3`=0.902610665 WHERE `guid`=12205005 AND `id`=1220015;

-- Summoning: the warlock's channel (199967, forced by the click) and the council's (199971) on the Summoning Portal
DELETE FROM `conditions` WHERE `SourceTypeOrReferenceId`=13 AND `SourceEntry` IN (199967, 199971);
INSERT INTO `conditions` (`SourceTypeOrReferenceId`, `SourceGroup`, `SourceEntry`, `SourceId`, `ElseGroup`, `ConditionTypeOrReference`, `ConditionTarget`, `ConditionValue1`, `ConditionValue2`, `ConditionValue3`, `NegativeCondition`, `Comment`) VALUES
(13, 1, 199967, 0, 0, 31, 0, 3, 101433, 0, 0, 'Summoning: the Summoning Portal'),
(13, 1, 199971, 0, 0, 31, 0, 3, 101433, 0, 0, 'Summoning: the Summoning Portal');
