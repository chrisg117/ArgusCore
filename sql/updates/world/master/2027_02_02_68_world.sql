-- Demons Among Them (44463) and A Weapon of the Alliance (44473) belong to the demon hunter's arrival in Stormwind. Their
-- place in the chain was lost when their rows were made anew (2026_12_22_05), so Anduin offered the second to everybody.
UPDATE `quest_template_addon` SET `PrevQuestID` = 44471 WHERE `ID` = 44463;
UPDATE `quest_template_addon` SET `PrevQuestID` = 44463 WHERE `ID` = 44473;
