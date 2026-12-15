-- Shield's Rest, Legacy of the Icebreaker (39191): the tomb's objects turn the way they face.
-- Their rows had no rotation, so the client drew them all facing north: the wind door's
-- walls stood across the stairs beside the passage, not across it.
UPDATE `gameobject` SET `rotation0`=0, `rotation1`=0, `rotation2`=SIN(`orientation`/2), `rotation3`=COS(`orientation`/2)
WHERE `guid` BETWEEN 12206100 AND 12206109;
