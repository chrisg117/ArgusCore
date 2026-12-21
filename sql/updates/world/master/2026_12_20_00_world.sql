-- Fixes from the first play-through of the hunter's road to Titanstrike (Dalaran, Shield's Rest, Mimiron's workshop).
-- What is seen when and where follows a Wowhead recording of the quests (youtube.com/watch?v=7zRh7JGlwag).

-- Snowfeather hovers before the hunter and kept the hunter's own facing, her back turned: she looks at the hunter when she stops
DELETE FROM `smart_scripts` WHERE `entryorguid`=100786 AND `source_type`=0 AND `id`=2;
INSERT INTO `smart_scripts` (`entryorguid`, `source_type`, `id`, `link`, `event_type`, `event_phase_mask`, `event_chance`, `event_flags`, `event_param1`, `event_param2`, `action_type`, `target_type`, `comment`) VALUES
(100786, 0, 2, 0, 34, 0, 100, 0, 14, 4294967295, 66, 23, 'On follow movement finished - Self: Look at owner/summoner');

-- The second model of these is an editor's stand-in (an infernal for Titanstrike, an invisible one for the runes), and one of the
-- two was picked at random
UPDATE `creature_template_model` SET `Probability`=0 WHERE (`CreatureID`, `CreatureDisplayID`) IN ((106322, 11686), (106323, 11686), (106324, 11686), (106428, 42428), (106745, 42428), (106613, 1126));

-- What hangs in the air stays there (CREATURE_STATIC_FLAG_FLOATING): the sealed door's runes, the storms in the tomb, the Storm Cannon
-- over the Leviathan, and in the Trueshot Lodge the trophies, the owls in the trees and the bombardiers' targets
UPDATE `creature_template_difficulty` SET `StaticFlags1`=`StaticFlags1`|0x20000000 WHERE `DifficultyID`=0 AND `Entry` IN (106322, 106323, 106324, 96455, 106592,
103272, 103278, 103279, 103280, 103287, 103292, 103298, 103303, 103304, 103306, 103308, 103310, 103642, 105828, 105830, 105834, 113391, 113871);

-- Volund's dead are ghosts (Shadowy Ghost Visual, as Ingrida has it)
DELETE FROM `creature_template_addon` WHERE `entry` IN (104740, 105968, 106302, 106307, 106335, 106341, 106344);
INSERT INTO `creature_template_addon` (`entry`, `auras`) VALUES
(104740, '165114'), (105968, '165114'), (106302, '165114'), (106307, '165114'), (106335, '165114'), (106341, '165114'), (106344, '165114');

-- Mimiron looks at whoever comes into his workshop
UPDATE `creature` SET `orientation`=2.75679 WHERE `guid`=14950070;

-- The four matrix nodes: their models lie on their side (up is the model's Y axis) and have to be set upright. Lying down, three of
-- them were under the floor
UPDATE `gameobject` SET `rotation0`=-0.639087, `rotation1`=0.302603, `rotation2`=0.302603, `rotation3`=-0.639087 WHERE `guid`=15790032;
UPDATE `gameobject` SET `rotation0`=0.703731, `rotation1`=0.069010, `rotation2`=0.069010, `rotation3`=0.703731 WHERE `guid`=15790033;
UPDATE `gameobject` SET `rotation0`=-0.704584, `rotation1`=0.059681, `rotation2`=0.059681, `rotation3`=-0.704584 WHERE `guid`=15790034;
UPDATE `gameobject` SET `rotation0`=0.645762, `rotation1`=0.288081, `rotation2`=0.288081, `rotation3`=0.645762 WHERE `guid`=15790035;
