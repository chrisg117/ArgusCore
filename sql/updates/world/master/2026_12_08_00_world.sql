-- Risstyn's Portal (103505, spellclick 204857): The Sixth (40716) has no objectives, so it is complete as soon as it is
-- accepted, and CONDITION_QUESTTAKEN (incomplete only) never let the portal be clicked. Quest state mask 10 = complete | incomplete.
DELETE FROM `conditions` WHERE `SourceTypeOrReferenceId`=18 AND `SourceGroup`=103505 AND `SourceEntry`=204857;
INSERT INTO `conditions` (`SourceTypeOrReferenceId`,`SourceGroup`,`SourceEntry`,`SourceId`,`ElseGroup`,`ConditionTypeOrReference`,`ConditionTarget`,`ConditionValue1`,`ConditionValue2`,`ConditionValue3`,`NegativeCondition`,`Comment`) VALUES
(18, 103505, 204857, 0, 0, 47, 0, 40716, 10, 0, 0, 'Risstyn''s Portal: only with The Sixth in the log');
