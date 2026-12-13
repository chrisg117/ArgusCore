-- Rebuilding the Council (40823): Ritssyn's hall entry is also seen while the quest is incomplete, for his body in the pit
-- (his other hall spawns are phased off at that point)
UPDATE `conditions` SET `ConditionValue2`=74, `Comment`='Ritssyn Flamescowl (hall): Rebuilding the Council in the log or rewarded'
WHERE `SourceTypeOrReferenceId`=32 AND `SourceGroup`=3 AND `SourceEntry`=101921 AND `ConditionTypeOrReference`=47 AND `ConditionValue1`=40823;
