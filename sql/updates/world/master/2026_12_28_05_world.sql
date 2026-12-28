-- The battle of Stormwind Keep: without a unit flag (32768) that does not belong in spawn data; the server only dropped it, with an error
UPDATE `creature` SET `unit_flags` = `unit_flags` & ~32768 WHERE `guid` BETWEEN 15190251 AND 15190332 AND `PhaseId` = 5552 AND `unit_flags` & 32768;
