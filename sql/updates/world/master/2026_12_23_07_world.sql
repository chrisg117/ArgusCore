-- Rogue, the Dreadblades scenario: the guards at the first two fires on the beach (248575) stand by them, as in the Wowhead recording
-- (vaovHMOP9fE, 8:02-8:10), and no longer wander into the way past them. The guards on the path and the hounds still walk
UPDATE `creature` SET `wander_distance`=0, `MovementType`=0 WHERE `guid` IN (15450022, 15450059, 15450062, 15450064, 15450066) AND `map`=1545;
