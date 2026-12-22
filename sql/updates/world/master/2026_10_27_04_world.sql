-- Archmage Khadgar outside Stormwind Keep gives The Call of War (2026_10_27_02) but had no quest giver flag, so he
-- offered nothing.
UPDATE `creature_template` SET `npcflag` = 2 WHERE `entry` = 97296;
