-- Dreadscar Rift (1107): the Felblood Altar takes the artifact forge's flags and camera from the reference template; it
-- rests as the pool alone, the centre block rises while a warlock has the forge open (go_felblood_altar)
UPDATE `gameobject_template` SET `Data3`=652 WHERE `entry`=1107001;
DELETE FROM `gameobject_template_addon` WHERE `entry`=1107001;
INSERT INTO `gameobject_template_addon` (`entry`, `faction`, `flags`) VALUES (1107001, 0, 270336);
UPDATE `gameobject` SET `state`=1 WHERE `guid`=11070000;
