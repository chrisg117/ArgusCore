-- Rogue, The Final Shadow (40839): the empty chair at the council's table was saved as already used (TDB's sniff was taken with
-- someone in it), and the client does not let a used object be clicked. The other chairs and the torches are saved as ready
UPDATE `gameobject` SET `state`=1 WHERE `guid`=6002892 AND `id`=246670;
