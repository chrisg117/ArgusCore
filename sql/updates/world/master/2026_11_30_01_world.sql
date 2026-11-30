-- Azsuna, Agapanthus's dialogue around Their Dying Breaths (42271, the user's revisit note 276). Order and moments from
-- retail videos (37991: youtube xuKlaZjfI7Q, 42271: youtube 8nU4kCJMGNM) and the Warcraft Wiki.
-- 1. Conversation 12200001 (our id: neither the client data nor TDB 1210 names it): ConversationLine 928 -> 929 -> 930
--    (broadcast 92999-93001), the client's one chain with these lines, as the player reaches her for Agapanthus (37991).
--    StartTime and LastLineEndTime are estimates from the video.
DELETE FROM `conversation_template` WHERE `Id` = 12200001;
INSERT INTO `conversation_template` (`Id`, `FirstLineId`, `LastLineEndTime`, `Flags`, `ScriptName`, `VerifiedBuild`) VALUES
(12200001, 928, 11000, 0, '', 0);
DELETE FROM `conversation_line_template` WHERE `Id` BETWEEN 928 AND 930;
INSERT INTO `conversation_line_template` (`Id`, `StartTime`, `UiCameraID`, `ActorIdx`, `Flags`, `VerifiedBuild`) VALUES
(928,    0, 0, 0, 0, 0),
(929, 2300, 0, 0, 0, 0),
(930, 5600, 0, 0, 0, 0);
DELETE FROM `conversation_actors` WHERE `ConversationId` = 12200001;
INSERT INTO `conversation_actors` (`ConversationId`, `ConversationActorId`, `ConversationActorGuid`, `Idx`, `CreatureId`, `CreatureDisplayInfoId`, `NoActorObject`, `ActivePlayerObject`, `VerifiedBuild`) VALUES
(12200001, 0, 651472, 0, 0, 0, 0, 0, 0);

-- 2. The fourth whelpling is revived (90543), and the player has lifted it (90896, the copy that leaves; the speaker is
--    inferred, see the script)
DELETE FROM `creature_text` WHERE `CreatureID` IN (90543, 90896);
INSERT INTO `creature_text` (`CreatureID`, `GroupID`, `ID`, `Text`, `Type`, `Language`, `Probability`, `Emote`, `Duration`, `Sound`, `SoundPlayType`, `BroadcastTextId`, `TextRange`, `comment`) VALUES
(90543, 0, 0, 'Ahh... I feared we might lose that one. He was so weak when I found him. Pick him up and take him to Senegos.', 12, 0, 100, 0, 0, 52581, 0, 93196, 0, 'Agapanthus - Their Dying Breaths, fourth whelpling revived'),
(90896, 0, 0, 'My keepers are overrun. We will require aid.', 12, 0, 100, 0, 0, 52580, 0, 93121, 0, 'Agapanthus (leaving) - Their Dying Breaths, whelpling lifted');
UPDATE `creature_template` SET `ScriptName` = 'npc_their_dying_breaths_agapanthus_leaving' WHERE `entry` = 90896;
DELETE FROM `spell_script_names` WHERE `spell_id` = 180527;
INSERT INTO `spell_script_names` (`spell_id`, `ScriptName`) VALUES
(180527, 'spell_their_dying_breaths_create_whelpling');
