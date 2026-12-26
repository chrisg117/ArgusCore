-- Broken Shore scenario (map 1460), "Stop Gul'dan": the demons he brings before him stay until they are slain.
-- With a time they are gone after it, fought or not.
UPDATE `creature_summon_groups` SET `summonTime`=0 WHERE `summonerId`=1460 AND `summonerType`=2;
