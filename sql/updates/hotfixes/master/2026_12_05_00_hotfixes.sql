-- Nythendra: Malfurion's talking head after her death played text but no voice. His line (ConversationLine 8069,
-- BroadcastText 112984, SoundKit 61392) is not in the 7.3.5 client's BroadcastText file, so the client queried the
-- record when the conversation arrived and showed the text without starting the voice. Pushing the record through
-- hotfix_data (BroadcastText, table hash 0x021826BB) sends it at login, before the conversation.
DELETE FROM `hotfix_data` WHERE `Id`=15200001;
INSERT INTO `hotfix_data` (`Id`, `TableHash`, `RecordId`, `Deleted`, `VerifiedBuild`) VALUES
(15200001, 35137211, 112984, 0, 0); -- BroadcastText 112984, Malfurion after Nythendra
