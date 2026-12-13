-- Dreadscar Rift (1107): the Felblood Altar shows its centre block in its active state; the reference's Forge of Power on
-- that spot is only an invisible marker, so it goes again
UPDATE `gameobject` SET `state`=0 WHERE `guid`=11070000;
DELETE FROM `gameobject` WHERE `guid`=11070132;
