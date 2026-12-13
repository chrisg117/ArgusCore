-- Dreadscar Rift (1107): the Dreadscar Battle Plans board is drawn by an object with the warlock mission board model (the
-- creature on that spot is not drawn by the client); the creature stays for its click
DELETE FROM `gameobject_template` WHERE `entry`=1107003;
INSERT INTO `gameobject_template` (`entry`, `type`, `displayId`, `name`, `IconName`, `castBarCaption`, `unk1`, `size`, `RequiredLevel`, `AIName`, `ScriptName`, `VerifiedBuild`) VALUES
(1107003, 5, 40016, 'Dreadscar Battle Plans', '', '', '', 1, 0, '', '', 0);
DELETE FROM `gameobject` WHERE `guid`=11070132;
INSERT INTO `gameobject` (`guid`, `id`, `map`, `zoneId`, `areaId`, `spawnDifficulties`, `PhaseId`, `PhaseGroup`, `position_x`, `position_y`, `position_z`, `orientation`, `rotation0`, `rotation1`, `rotation2`, `rotation3`, `spawntimesecs`, `animprogress`, `state`, `VerifiedBuild`) VALUES
(11070132, 1107003, 1107, 7875, 7875, '0', 0, 0, 3038.36, 887.68, 247.333, 0.55016, 0, 0, 0.271624, 0.962403, 300, 255, 1, 0);
