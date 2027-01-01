-- Dalaran's portals in the Chamber of the Guardian and the Greyfang Enclave: the rotations worked out from the facings, as the
-- rounded ones (2027_01_01_01) are refused at startup. The portals face the same way.
UPDATE `gameobject` SET `rotation0`=0, `rotation1`=0, `rotation2`=SIN(`orientation`/2), `rotation3`=COS(`orientation`/2) WHERE `guid` IN (12203015,12203016,12203017,12203018,12203019,12203020,12203021,12203022,12203023,12203024);
