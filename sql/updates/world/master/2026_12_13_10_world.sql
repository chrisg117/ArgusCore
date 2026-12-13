-- The Heart of the Dreadscar (998): Mephistroth's three lines as talking heads with an actor template, like the scenario's
-- other conversations (the no-actor-object form showed nothing in the client)
UPDATE `conversation_actors` SET `ConversationActorId`=0, `NoActorObject`=0 WHERE `ConversationId` IN (1024, 1025, 1026);
