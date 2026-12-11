-- An Eye for a Scepter, scenario 1155 (map 1630): the way out (video 4XX5y6u7wn8 17:20). After Occul'tharon falls,
-- Calydus speaks in a talking head (ConversationLine 6185, broadcast text 117138, "All done, friend?... Calydus open
-- portal for you") and a portal opens where the user pinged (2026-12-11, -126.99, -4529.67, 170.19); a click takes the
-- warlock to Krasus' Landing (WorldSafeLocs 5711). Replaces the 20 s teleport.
-- The look: the user calls it a "warlock summon closet": the Ritual of Summoning portal (spell 698 summons 194108,
-- display 7358). Unpreviewed alternatives: 1327 (the older summoning portal), 8548.
DELETE FROM `gameobject_template` WHERE `entry`=16300000;
INSERT INTO `gameobject_template` (`entry`, `type`, `displayId`, `name`, `IconName`, `castBarCaption`, `unk1`, `size`, `Data0`, `Data1`, `Data2`, `Data3`, `Data4`, `Data5`, `Data6`, `Data7`, `Data8`, `Data9`, `Data10`, `Data11`, `Data12`, `Data13`, `Data14`, `Data15`, `Data16`, `Data17`, `Data18`, `Data19`, `Data20`, `Data21`, `Data22`, `Data23`, `Data24`, `Data25`, `Data26`, `Data27`, `Data28`, `Data29`, `Data30`, `Data31`, `Data32`, `Data33`, `RequiredLevel`, `AIName`, `ScriptName`, `VerifiedBuild`) VALUES
(16300000, 10, 7358, 'Portal to Dalaran', 'Interact', '', '', 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, '', 'go_tol_barad_calydus_portal', 0);

DELETE FROM `conversation_template` WHERE `Id`=1630001;
INSERT INTO `conversation_template` (`Id`, `FirstLineId`, `LastLineEndTime`, `Flags`, `ScriptName`, `VerifiedBuild`) VALUES
(1630001, 6185, 9000, 0, '', 0);
DELETE FROM `conversation_actors` WHERE `ConversationId`=1630001;
INSERT INTO `conversation_actors` (`ConversationId`, `ConversationActorId`, `ConversationActorGuid`, `Idx`, `CreatureId`, `CreatureDisplayInfoId`, `NoActorObject`, `ActivePlayerObject`, `VerifiedBuild`) VALUES
(1630001, 0, 0, 0, 109698, 64476, 0, 0, 0); -- Calydus
-- no camera: UiCamera.db2 has none for an imp (no Default-Imp), and CreatureDispXUiCamera has no row for 64476
DELETE FROM `conversation_line_template` WHERE `Id`=6185;
INSERT INTO `conversation_line_template` (`Id`, `StartTime`, `UiCameraID`, `ActorIdx`, `Flags`, `VerifiedBuild`) VALUES
(6185, 0, 0, 0, 0, 0); -- All done, friend? Good, good! Calydus open portal for you. Back to Dalaran, quick, quick!
