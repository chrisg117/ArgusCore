-- Demons Among Us (40593): the fighters in the Petitioner's Chamber follow the same rules as the rest of the battle, so the script
-- no longer needs to tell them apart.
UPDATE `creature` SET `StringId` = NULL WHERE `guid` BETWEEN 15190333 AND 15190339;
