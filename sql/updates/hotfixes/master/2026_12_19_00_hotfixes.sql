-- Conversation 2134, the Aerial Command Unit's flight to the Temple of Storms (Never Hunt Alone, 42185): the client's
-- ConversationLine.db2 of build 26972 has its second line without a text and not its third. Both texts are in broadcast_text
-- (110295, 110296); LegionCore 7.3.5's world database (github.com/dufernst/LegionCore-7.3.5, GPL 2.0) has the third line's place
-- in the chain (4529). The records go to the client as hotfixes.
DELETE FROM `conversation_line` WHERE `ID` IN (4528, 4529) AND `VerifiedBuild`=0;
INSERT INTO `conversation_line` (`ID`, `BroadcastTextID`, `SpellVisualKitID`, `AdditionalDuration`, `NextConversationLineID`, `AnimKitID`, `SpeechType`, `StartAnimation`, `EndAnimation`, `VerifiedBuild`) VALUES
(4528, 110295, 0, 1000, 4529, 0, 0, 60, 60, 0), -- Grif: Really now? 'Twill be nice to be around one of our own... even if he's a bit tall for my likin'.
(4529, 110296, 0, 1000, 0, 0, 0, 60, 60, 0);    -- Image of Mimiron: Indeed, Bronzebeard. Now hold on! I'm taking you in.
DELETE FROM `hotfix_data` WHERE `Id` IN (12209011, 12209012);
INSERT INTO `hotfix_data` (`Id`, `TableHash`, `RecordId`, `Deleted`, `VerifiedBuild`) VALUES
(12209011, 3348406326, 4528, 0, 0),
(12209012, 3348406326, 4529, 0, 0);
