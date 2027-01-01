-- A New Threat (42006): a clue can still be searched after one of its kind has been found, it only gives nothing more (a retail sniff,
-- 12.1.7.71586: the siphons and blades keep their click, and the portals stay free to use). A siphon or blade already found casts the
-- effect it wears anyway on itself (206815, 206845), which calls no image of Kalec.
DELETE FROM `npc_spellclick_spells` WHERE (`npc_entry`=104551 AND `spell_id`=206815) OR (`npc_entry`=104570 AND `spell_id`=206845);
INSERT INTO `npc_spellclick_spells` (`npc_entry`,`spell_id`,`cast_flags`,`user_type`) VALUES
(104551,206815,0,0),
(104570,206845,0,0);

DELETE FROM `conditions` WHERE `SourceTypeOrReferenceId`=18 AND ((`SourceGroup`=104551 AND `SourceEntry`=206815) OR (`SourceGroup`=104570 AND `SourceEntry`=206845));
INSERT INTO `conditions` (`SourceTypeOrReferenceId`,`SourceGroup`,`SourceEntry`,`SourceId`,`ElseGroup`,`ConditionTypeOrReference`,`ConditionTarget`,`ConditionValue1`,`ConditionValue2`,`ConditionValue3`,`NegativeCondition`,`ErrorType`,`ErrorTextId`,`ScriptName`,`Comment`) VALUES
(18,104551,206815,0,0,47,0,42006,10,0,0,0,0,'','Void Siphon: A New Threat taken or complete'),
(18,104551,206815,0,0,48,0,283341,0,1,0,0,0,'','Void Siphon: a siphon found already'),
(18,104570,206845,0,0,47,0,42006,10,0,0,0,0,'','Void-Tainted Blade: A New Threat taken or complete'),
(18,104570,206845,0,0,48,0,283342,0,1,0,0,0,'','Void-Tainted Blade: a blade found already');

-- Strange Portal: usable for as long as the quest runs, not only until one has been found
UPDATE `gameobject_template` SET `Data1`=42006 WHERE `entry`=248375;

-- The priest's quests for Light's Wrath are for priests, in their order. A Forgotten Enemy (41627) was offered to a mage at the same device
DELETE FROM `quest_template_addon` WHERE `ID` BETWEEN 41625 AND 41632 AND `ID`<>41626;
INSERT INTO `quest_template_addon` (`ID`,`AllowableClasses`,`PrevQuestID`) VALUES
(41625,16,0),
(41627,16,41626),
(41628,16,41627),
(41629,16,41628),
(41630,16,41629),
(41631,16,41630),
(41632,16,41631);
UPDATE `quest_template_addon` SET `AllowableClasses`=16, `PrevQuestID`=41625 WHERE `ID`=41626;
