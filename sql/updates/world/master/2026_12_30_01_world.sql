-- A Mage's Weapon (41085) and Aluneth, Greatstaff of the Magna (42001) in the Hall of the Guardian, and Kalec's and Meryl's words at each
-- hand-in up to The Nexus Vault. Source: a retail sniff (12.1.7.71586); broadcast texts 115988 and 105448 and the choice's spells are Legion's.
-- Fire and Frost are left out of the choice until their quests exist.
--
-- lint: texts pending 41085, 42001 progress text: none in the sniff

INSERT INTO `quest_template_addon` (`ID`, `AllowableClasses`, `PrevQuestID`) VALUES
(41085, 128, 41036),
(42001, 128, 41085)
ON DUPLICATE KEY UPDATE `AllowableClasses`=VALUES(`AllowableClasses`), `PrevQuestID`=VALUES(`PrevQuestID`);
DELETE FROM `creature_queststarter` WHERE `quest` IN (41085, 42001);
INSERT INTO `creature_queststarter` (`id`, `quest`, `VerifiedBuild`) VALUES
(102700, 41085, 0),
(102700, 42001, 0);
DELETE FROM `conditions` WHERE `SourceTypeOrReferenceId`=19 AND `SourceEntry`=42001;
INSERT INTO `conditions` (`SourceTypeOrReferenceId`, `SourceGroup`, `SourceEntry`, `SourceId`, `ElseGroup`, `ConditionTypeOrReference`, `ConditionTarget`, `ConditionValue1`, `ConditionValue2`, `ConditionValue3`, `NegativeCondition`, `Comment`) VALUES
(19, 0, 42001, 0, 0, 8, 0, 41079, 0, 0, 0, 'Aluneth, Greatstaff of the Magna: Aluneth chosen');

DELETE FROM `quest_offer_reward` WHERE `ID` IN (41036, 41085, 42001, 42006, 42007, 42008, 42009, 42010, 42011);
INSERT INTO `quest_offer_reward` (`ID`, `RewardText`, `VerifiedBuild`) VALUES
(41036, 'In times past, the Council of Tirisfal called upon the Tirisgarde, the protectors of Dalaran, to do battle in the Guardian''s absence.\n\nIt is clear now that the hall of the Tirisgarde must be rebuilt to face this new threat.\n\nI need your help to accomplish this. First of all, you''ll need to know how to get to this hall. I will show you.', 0),
(41085, 'This is a wise choice. \n\nIt should serve you well in our hunt for Kathra''natir.', 0),
(42001, 'So you seek Aluneth? A dangerous weapon, to be sure.\n\nLong ago the Kirin Tor entrusted the blue dragonflight with its safekeeping. It was locked away in the only place that could contain its rampant power  - the Nexus Vault.\n\nI have not been there in some time, however. After the blue dragonflight was dissolved, the Nexus was all but abandoned. There is no knowing whether the Nexus Vault is still intact - or what may be waiting in the Nexus itself.', 0),
(42006, 'This appears to be a communication device commonly utilized by the ethereals.\n\nPerhaps it could be the key to finding out who is behind the happenings at the Dragonshrine.', 0),
(42007, 'So the Ethereum has taken the Nexus... and yet, that seems the least of our worries.\n\nTheir plan to widen the breach into the Twisting Nether poses a threat to all of Azeroth. It seems fate has set you on this path for a reason, $n. Not only must you recover the weapon you seek, but you must put a stop to the Ethereum as well!\n\nI regret that I cannot assist you more directly, but I will guide you as I can.', 0),
(42008, 'It seems that the Ethereum has gleaned how to use Malygos''s surge needles to bore deeper into the Twisting Nether.\n\nI believe we might be able to use these devices against them.', 0),
(42009, 'I see you are able to harness the energies of Aluneth. It has been a long time since there was a $c that could control it.\n\nNow, are you prepared to unleash it?', 0),
(42010, 'Azuregos!\n\nHe must have returned to the Nexus to secure the vault. Malygos always trusted him to watch over the magical artifacts in the care of the flight.\n\nI''m afraid I must ask another favor of you, $n.', 0),
(42011, 'You have my gratitude for saving Azuregos, $n. I can rest easy knowing that the Nexus is under his care.\n\nAs for you, I can see you''re full of surprises. Never in my time have I seen a mage who can control the chaotic energies of Aluneth. \n\nThank you for what you have done for me and my kind today. You are truly the hero we need to face the Legion.', 0);
DELETE FROM `quest_request_items` WHERE `ID`=42006;
INSERT INTO `quest_request_items` (`ID`, `CompletionText`, `VerifiedBuild`) VALUES
(42006, 'The communication device is inactive.', 0);

DELETE FROM `creature_text` WHERE `CreatureID`=102700 AND `GroupID` IN (1, 2);
INSERT INTO `creature_text` (`CreatureID`, `GroupID`, `ID`, `Text`, `Type`, `Language`, `Probability`, `Emote`, `Duration`, `Sound`, `BroadcastTextId`, `TextRange`, `comment`) VALUES
(102700, 1, 0, 'Taming Aluneth will be no easy task. Take these scrolls. Aegwynn used them when she bound Aluneth to her will, perhaps you can do the same.', 12, 0, 100, 1, 0, 64299, 115988, 0, 'Meryl Felstorm: Aluneth, Greatstaff of the Magna taken'),
(102700, 2, 0, 'Return here once you have retrieved the artifact, $n. In the meantime, I''ll see about tidying up a bit.', 12, 0, 100, 1, 0, 61736, 105448, 0, 'Meryl Felstorm: 12.9 s later');

-- The appendix opens the choice; the portal comes with the hand-in of A Mage's Weapon
DELETE FROM `gameobject_template` WHERE `entry`=246952;
INSERT INTO `gameobject_template` (`entry`, `type`, `displayId`, `name`, `IconName`, `castBarCaption`, `unk1`, `size`, `Data3`, `Data10`, `Data22`, `Data23`, `AIName`, `ScriptName`, `VerifiedBuild`) VALUES
(246952, 10, 22454, 'Appendix of Azerothian Artifacts', 'questinteract', '', '', 1.5, 3000, 203654, 43139, 1, '', '', 0);
DELETE FROM `gameobject` WHERE `guid` IN (15130002, 15130003);
INSERT INTO `gameobject` (`guid`, `id`, `map`, `zoneId`, `areaId`, `spawnDifficulties`, `PhaseId`, `PhaseGroup`, `position_x`, `position_y`, `position_z`, `orientation`, `rotation0`, `rotation1`, `rotation2`, `rotation3`, `spawntimesecs`, `animprogress`, `state`) VALUES
(15130002, 246952, 1513, 7879, 7879, '0', 0, 0, -783.63544, 4689.01, 944.4333, 3.0146031, 0, 0, 0.9979849, 0.06345215, 7200, 255, 1),
(15130003, 244510, 1513, 7879, 7879, '0', 5985, 0, -832.6424, 4685.2646, 939.99243, 0.7582436, 0, 0, 0.3701048, 0.92899, 7200, 255, 1);
DELETE FROM `phase_area` WHERE `AreaId`=7879 AND `PhaseId`=5985;
INSERT INTO `phase_area` (`AreaId`, `PhaseId`, `Comment`) VALUES
(7879, 5985, 'See the Portal to Dalaran in the Hall of the Guardian');
DELETE FROM `conditions` WHERE `SourceTypeOrReferenceId`=26 AND `SourceGroup`=5985 AND `SourceEntry`=7879;
INSERT INTO `conditions` (`SourceTypeOrReferenceId`, `SourceGroup`, `SourceEntry`, `SourceId`, `ElseGroup`, `ConditionTypeOrReference`, `ConditionTarget`, `ConditionValue1`, `ConditionValue2`, `ConditionValue3`, `NegativeCondition`, `Comment`) VALUES
(26, 5985, 7879, 0, 0, 8, 0, 41085, 0, 0, 0, 'Portal to Dalaran in the Hall of the Guardian: A Mage''s Weapon done');

DELETE FROM `spell_script_names` WHERE `spell_id` IN (211211, 211214, 211215);
INSERT INTO `spell_script_names` (`spell_id`, `ScriptName`) VALUES
(211211, 'spell_mage_force_specialization'),
(211214, 'spell_mage_force_specialization'),
(211215, 'spell_mage_force_specialization');
DELETE FROM `playerchoice` WHERE `ChoiceId`=265;
INSERT INTO `playerchoice` (`ChoiceId`, `UiTextureKitId`, `Question`, `HideWarboardHeader`, `MaxResponses`, `ScriptName`, `InfiniteRange`, `VerifiedBuild`) VALUES
(265, 0, 'Which weapon should we pursue first?', 0, NULL, 'playerchoice_weapons_of_legend_mage', 0, 0);
DELETE FROM `playerchoice_response` WHERE `ChoiceId`=265;
INSERT INTO `playerchoice_response` (`ChoiceId`, `ResponseId`, `Index`, `ChoiceArtFileId`, `Header`, `Answer`, `Description`, `Confirmation`, `VerifiedBuild`) VALUES
(265, 584, 0, 1389389, 'Arcane', 'Select', 'Aluneth was most notably wielded for a time by Aegwynn, the only female Guardian of Tirisfal, although stories indicate that it is far older than she.\n\nToward the end of Aegwynn''s life, she entrusted the staff to the Blue Dragonflight. Deeming the staff too dangerous to use, they locked it away in a secret vault, where it remains still.', 'CONFIRM_ARTIFACT_CHOICE', 0);

-- The same portal in Trueshot Lodge (map 1220) is for hunters only; elsewhere it is for whoever sees it
DELETE FROM `conditions` WHERE `SourceTypeOrReferenceId`=32 AND `SourceGroup`=5 AND `SourceEntry`=244510 AND `ElseGroup`=1;
INSERT INTO `conditions` (`SourceTypeOrReferenceId`, `SourceGroup`, `SourceEntry`, `SourceId`, `ElseGroup`, `ConditionTypeOrReference`, `ConditionTarget`, `ConditionValue1`, `ConditionValue2`, `ConditionValue3`, `NegativeCondition`, `Comment`) VALUES
(32, 5, 244510, 0, 1, 22, 0, 1220, 0, 0, 1, 'Portal to Dalaran: not in the Broken Isles');
