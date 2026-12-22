-- A Weapon of the Alliance (44473) ends at Elerion Bladedancer with RewardNextQuest In the Blink of an Eye (44663), but
-- Player::GetNextQuest only offers the next quest when the ender also starts it, so nothing came up after the turn-in.
DELETE FROM `creature_queststarter` WHERE `id` = 101004 AND `quest` = 44663;
INSERT INTO `creature_queststarter` (`id`, `quest`, `VerifiedBuild`) VALUES (101004, 44663, 0);
