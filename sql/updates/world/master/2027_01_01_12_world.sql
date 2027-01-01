-- Speakers who are not in the world: the client shows their talking head only when the actor is sent as one (type 1). These rows were
-- sent as an object of the world that is not there, and neither head nor line came up. In retail sniffs (12.1.7.71586) every one of
-- them is a talking head
UPDATE `conversation_actors` SET `NoActorObject`=0 WHERE `NoActorObject`=1 AND `ActivePlayerObject`=0 AND `CreatureId`<>0 AND `ConversationId` IN
(738, 740, 741, 742, 743, 744, 745, 749, 750, 751, 752, 753, 1240, 1247, 1248, 1249, 1423, 1424, 1620, 1621, 1622, 1648, 1667, 1701, 1704, 2148, 3444);
