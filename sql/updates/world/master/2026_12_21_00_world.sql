-- Stolen Thunder (41574): what Mimiron says at the hand-in was missing.
-- Source: the quest's texts on Wowhead (wowhead.com/quest=41574); LegionCore 7.3.5's world database (github.com/dufernst/LegionCore-7.3.5)
-- has the same hand-in text in Russian. Estimated: the emote.
DELETE FROM `quest_offer_reward` WHERE `ID`=41574;
INSERT INTO `quest_offer_reward` (`ID`, `Emote1`, `RewardText`, `VerifiedBuild`) VALUES
(41574, 1, 'You might feel a bit dizzy after going through that teleporter. The Broken Isles isn''t exactly next door, after all.', 0);
DELETE FROM `quest_request_items` WHERE `ID`=41574;
INSERT INTO `quest_request_items` (`ID`, `CompletionText`, `VerifiedBuild`) VALUES
(41574, 'It''s a good thing you found my observation relay! It''s been missing for at least a thousand years.', 0);

-- Titanstrike, over Volund's chest (106428) and over Thorim's throne (106745), hangs in the air from the moment it appears
-- (CREATURE_STATIC_FLAG_FLOATING). It was put in the air a moment later, and at the throne its model did not show
UPDATE `creature_template_difficulty` SET `StaticFlags1`=`StaticFlags1`|0x20000000 WHERE `DifficultyID`=0 AND `Entry` IN (106428, 106745);
