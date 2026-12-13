-- Ritual Ruination (43254): the meeting as the recording uG0AT8FnkDM plays it (39:39-42:50). Gul'dan leaves through the portal
-- before the fight, so what he says after it belongs to his image in the Communicator. The red bubbles are yells.
UPDATE `creature_text` SET `Type`=14 WHERE (`CreatureID`=110533 AND `GroupID` IN (2,3,4)) OR (`CreatureID`=110556 AND `GroupID`=0);

DELETE FROM `creature_text` WHERE (`CreatureID`=110533 AND `GroupID` IN (5,6)) OR (`CreatureID`=110556 AND `GroupID` IN (1,2,3)) OR `CreatureID`=110548;
INSERT INTO `creature_text` (`CreatureID`, `GroupID`, `ID`, `Text`, `Type`, `Language`, `Probability`, `Emote`, `Duration`, `Sound`, `SoundPlayType`, `BroadcastTextId`, `TextRange`, `comment`) VALUES
(110556, 1, 0, 'It seems we are to be foes after all. Pity, you would have made an excellent servant!', 14, 0, 100, 0, 0, 0, 0, 117582, 0, 'Allaris Narassin - foes after all'),
(110556, 2, 0, 'You have yet to experience my true power!', 14, 0, 100, 0, 0, 0, 0, 117586, 0, 'Allaris Narassin - at half health'),
(110556, 3, 0, 'Slain... by a lowborn... how beneath me...', 12, 0, 100, 0, 0, 0, 0, 117588, 0, 'Allaris Narassin - death'),
(110548, 0, 0, 'Not surprising that you came out the victor. I considered aiding Allaris against you, but your resourcefulness may prove useful. Consider this... a promotion. Do not disappoint me!', 12, 0, 100, 0, 0, 0, 0, 117590, 0, 'Image of Gul''dan - you came out the victor'),
(110548, 1, 0, 'Let us begin. Take up the scepter and try not to kill yourself with it. It has proven... challenging to control.', 12, 0, 100, 0, 0, 0, 0, 120133, 0, 'Image of Gul''dan - take up the scepter'),
(110548, 2, 0, 'The time has come! Begin the incantations. Focus the scepter on the altar. Today we usher in the end of this world!', 14, 0, 100, 0, 0, 0, 0, 117591, 0, 'Image of Gul''dan - the time has come');

UPDATE `creature_template` SET `ScriptName`='npc_image_of_guldan_ritual_ruination' WHERE `entry`=110548;
