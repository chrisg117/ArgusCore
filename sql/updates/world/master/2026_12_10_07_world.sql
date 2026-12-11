-- Finding the Scepter papers at Caer Darrow: the generic upright quest paper (display 9669, worgen_paper_quest.m2,
-- model 306360) in place of 14799, which draws nothing visible; look from the user's retail screenshot 2026-12-10
UPDATE `gameobject_template` SET `displayId`=9669, `size`=1 WHERE `entry` IN (251696, 251697, 251698);
