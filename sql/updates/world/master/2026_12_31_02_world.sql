-- The Dreadlord's Prize and Felstorm's Plea. Texts, models and visuals from a retail sniff (12.1.7.71586)
-- Meryl's words when Felstorm's Plea is handed in
DELETE FROM `quest_offer_reward` WHERE `ID`=41035;
INSERT INTO `quest_offer_reward` (`ID`, `RewardText`, `VerifiedBuild`) VALUES
(41035, 'I was a fool. I thought that I could banish Kathra''natir once and for all, but instead the dreadlord broke free.$B$BIn the years he spent trapped within my body, he must have been privy to my secrets... such as those of the Council of Tirisfal.$b$bThe damage he could do with this knowledge is unthinkable. He must be stopped.', 0);

-- The invisible doors of the Violet Hold: display 7299 is the collision wall with a checkered test texture, which retail hides with
-- a spell visual (8742). 6391 is the same wall without the texture
UPDATE `gameobject_template` SET `displayId`=6391 WHERE `entry`=246935;

-- The Invisible Men there: the template's first model is an infernal, retail shows the invisible one
UPDATE `creature` SET `modelid`=23767 WHERE `guid` IN (14940020, 14940021, 14940022) AND `id`=64367;

-- Cells, seals, doors and pedestals of the Violet Hold: without retail's faction (hostile) and flags the client offers them for a click,
-- and the big force fields take the mouse from what stands before them
DELETE FROM `gameobject_template_addon` WHERE `entry` IN (246935, 246990, 246992, 246993, 246994, 246995, 246996, 246997, 246998, 246999, 247000, 247002, 247005, 247385, 247544, 253073);
INSERT INTO `gameobject_template_addon` (`entry`, `faction`, `flags`) VALUES
(246935, 114, 0), -- Invisible Door
(246990, 114, 32), -- Cell
(246992, 114, 32),
(246993, 114, 32),
(246994, 114, 32),
(246995, 114, 32),
(246996, 114, 32),
(246997, 114, 32),
(246998, 114, 32),
(246999, 114, 32),
(247000, 114, 32),
(247002, 1375, 32), -- Prison Seal
(247005, 0, 32), -- Prison Barrier
(247385, 114, 32), -- Cell
(247544, 114, 0), -- Trapdoor
(253073, 114, 0); -- Pedestal

-- The Forge of the Guardian there: retail's animation
UPDATE `creature_addon` SET `aiAnimKit`=5460 WHERE `guid`=14940004;
