-- Emerald Nightmare, Il'gynoth: the raid boss emotes reach the whole raid. At TextRange 0 a raid
-- boss emote only reaches the text-emote listen range (about 25 yd), so the 45 s Dark
-- Reconstitution warning never reached the players outside the chamber (headless run 2026-12-04).
-- 105393 groups 5 and 6: the Dark Reconstitution and Final Torpor warnings. 105906 group 0: the
-- Horror emote (DBM 7.3.31 starts its Horror bar from this one).
UPDATE `creature_text` SET `TextRange` = 3 WHERE (`CreatureID` = 105393 AND `GroupID` IN (5, 6)) OR (`CreatureID` = 105906 AND `GroupID` = 0);
