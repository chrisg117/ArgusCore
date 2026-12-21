-- Emmarel Shadewarden in the Hunter's Reach (phase 6084) is seen only after quest 44184, the launch-day
-- "In the Blink of an Eye". A hunter who arrives from the Broken Shore scenario gets 44663 instead, so she
-- never appeared and Needs of the Hunters could not be handed in. Same phase after either quest.
DELETE FROM `conditions` WHERE `SourceTypeOrReferenceId`=26 AND `SourceGroup`=6084 AND `SourceEntry`=0 AND `ElseGroup`=1;
INSERT INTO `conditions` (`SourceTypeOrReferenceId`,`SourceGroup`,`SourceEntry`,`SourceId`,`ElseGroup`,`ConditionTypeOrReference`,`ConditionTarget`,`ConditionValue1`,`ConditionValue2`,`ConditionValue3`,`NegativeCondition`,`ErrorType`,`ErrorTextId`,`ScriptName`,`Comment`) VALUES
(26,6084,0,0,1,15,0,4,0,0,0,0,0,'','Apply Phase 6084 if player is class Hunter'),
(26,6084,0,0,1,47,0,44663,74,0,0,0,0,'','Apply Phase 6084 if Quest 44663 is rewarded');
