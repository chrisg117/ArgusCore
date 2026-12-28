-- The Fallen Lion (40517): when Varian's funeral ends, from a retail sniff (12.1.7.71586). It all lasted until Demons Among
-- Us was turned in, which was a guess.

-- Who sees the funeral: from taking the quest. The mourners and the wreaths go when Jace reveals the demons, in Demons Among
-- Us. The coffin and the flowers stay past that quest's hand-in, until the player leaves the Keep for Illidari Allies.
-- (The flowers outside the throne room go with the mourners there; one entry has one set of conditions here.)
DELETE FROM `conditions` WHERE `SourceTypeOrReferenceId` = 32 AND ((`SourceGroup` = 3 AND `SourceEntry` IN (100501, 100449)) OR (`SourceGroup` = 5 AND `SourceEntry` IN (245640, 245687, 245649)));
INSERT INTO `conditions` (`SourceTypeOrReferenceId`, `SourceGroup`, `SourceEntry`, `SourceId`, `ElseGroup`, `ConditionTypeOrReference`, `ConditionTarget`, `ConditionValue1`, `ConditionValue2`, `ConditionValue3`, `ConditionStringValue1`, `NegativeCondition`, `ErrorType`, `ErrorTextId`, `ScriptName`, `Comment`) VALUES
(32, 3, 100501, 0, 0, 47, 0, 40517, 74, 0, '', 0, 0, 0, '', 'Weary-Eyed Mourner: from The Fallen Lion on'),
(32, 3, 100501, 0, 0, 47, 0, 40593, 66, 0, '', 1, 0, 0, '', 'Weary-Eyed Mourner: not once Demons Among Us is done'),
(32, 3, 100501, 0, 0, 48, 0, 285798, 0, 1, '', 1, 0, 0, '', 'Weary-Eyed Mourner: until Jace reveals the enemy'),
(32, 3, 100449, 0, 0, 47, 0, 40517, 74, 0, '', 0, 0, 0, '', 'Stormwind Royal Guard (funeral): from The Fallen Lion on'),
(32, 3, 100449, 0, 0, 47, 0, 40593, 64, 0, '', 1, 0, 0, '', 'Stormwind Royal Guard (funeral): until Demons Among Us is turned in'),
(32, 5, 245687, 0, 0, 47, 0, 40517, 74, 0, '', 0, 0, 0, '', 'Large Wreath (funeral): from The Fallen Lion on'),
(32, 5, 245687, 0, 0, 47, 0, 40593, 66, 0, '', 1, 0, 0, '', 'Large Wreath (funeral): not once Demons Among Us is done'),
(32, 5, 245687, 0, 0, 48, 0, 285798, 0, 1, '', 1, 0, 0, '', 'Large Wreath (funeral): until Jace reveals the enemy'),
(32, 5, 245640, 0, 0, 47, 0, 40517, 74, 0, '', 0, 0, 0, '', 'Varian''s Coffin: from The Fallen Lion on'),
(32, 5, 245640, 0, 0, 47, 0, 44120, 64, 0, '', 1, 0, 0, '', 'Varian''s Coffin: until Illidari Allies is turned in'),
(32, 5, 245649, 0, 0, 47, 0, 40517, 74, 0, '', 0, 0, 0, '', 'Flowers (funeral): from The Fallen Lion on'),
(32, 5, 245649, 0, 0, 47, 0, 44120, 64, 0, '', 1, 0, 0, '', 'Flowers (funeral): until Illidari Allies is turned in');

-- The court stays when the letter is delivered, but for Jaina, who leaves at the end of the council. It goes when Jace
-- reveals the demons, and the standing Anduin takes the place of the seated one.
-- (Malfurion's and Tyrande's other condition group is the demon hunter's.)
DELETE FROM `conditions` WHERE `SourceTypeOrReferenceId` = 32 AND `SourceGroup` = 3 AND `SourceEntry` IN (100428, 100429, 100454, 100455, 100456, 100457, 100458, 100460, 100471, 100472) AND `ElseGroup` = 0;
INSERT INTO `conditions` (`SourceTypeOrReferenceId`, `SourceGroup`, `SourceEntry`, `SourceId`, `ElseGroup`, `ConditionTypeOrReference`, `ConditionTarget`, `ConditionValue1`, `ConditionValue2`, `ConditionValue3`, `ConditionStringValue1`, `NegativeCondition`, `ErrorType`, `ErrorTextId`, `ScriptName`, `Comment`) VALUES
(32, 3, 100428, 0, 0, 47, 0, 40517, 10, 0, '', 0, 0, 0, '', 'Jaina (court): while The Fallen Lion is in the log'),
(32, 3, 100428, 0, 0, 48, 0, 280850, 0, 1, '', 1, 0, 0, '', 'Jaina (court): until the council is over'),
(32, 3, 100429, 0, 0, 47, 0, 40517, 74, 0, '', 0, 0, 0, '', 'Anduin (court): from The Fallen Lion on'),
(32, 3, 100429, 0, 0, 47, 0, 40593, 66, 0, '', 1, 0, 0, '', 'Anduin (court): not once Demons Among Us is done'),
(32, 3, 100429, 0, 0, 48, 0, 285798, 0, 1, '', 1, 0, 0, '', 'Anduin (court): until Jace reveals the enemy'),
(32, 3, 100454, 0, 0, 47, 0, 40517, 74, 0, '', 0, 0, 0, '', 'Muradin (court): from The Fallen Lion on'),
(32, 3, 100454, 0, 0, 47, 0, 40593, 66, 0, '', 1, 0, 0, '', 'Muradin (court): not once Demons Among Us is done'),
(32, 3, 100454, 0, 0, 48, 0, 285798, 0, 1, '', 1, 0, 0, '', 'Muradin (court): until Jace reveals the enemy'),
(32, 3, 100455, 0, 0, 47, 0, 40517, 74, 0, '', 0, 0, 0, '', 'Moira (court): from The Fallen Lion on'),
(32, 3, 100455, 0, 0, 47, 0, 40593, 66, 0, '', 1, 0, 0, '', 'Moira (court): not once Demons Among Us is done'),
(32, 3, 100455, 0, 0, 48, 0, 285798, 0, 1, '', 1, 0, 0, '', 'Moira (court): until Jace reveals the enemy'),
(32, 3, 100456, 0, 0, 47, 0, 40517, 74, 0, '', 0, 0, 0, '', 'Falstad (court): from The Fallen Lion on'),
(32, 3, 100456, 0, 0, 47, 0, 40593, 66, 0, '', 1, 0, 0, '', 'Falstad (court): not once Demons Among Us is done'),
(32, 3, 100456, 0, 0, 48, 0, 285798, 0, 1, '', 1, 0, 0, '', 'Falstad (court): until Jace reveals the enemy'),
(32, 3, 100457, 0, 0, 47, 0, 40517, 74, 0, '', 0, 0, 0, '', 'Malfurion (court): from The Fallen Lion on'),
(32, 3, 100457, 0, 0, 47, 0, 40593, 66, 0, '', 1, 0, 0, '', 'Malfurion (court): not once Demons Among Us is done'),
(32, 3, 100457, 0, 0, 48, 0, 285798, 0, 1, '', 1, 0, 0, '', 'Malfurion (court): until Jace reveals the enemy'),
(32, 3, 100458, 0, 0, 47, 0, 40517, 74, 0, '', 0, 0, 0, '', 'Tyrande (court): from The Fallen Lion on'),
(32, 3, 100458, 0, 0, 47, 0, 40593, 66, 0, '', 1, 0, 0, '', 'Tyrande (court): not once Demons Among Us is done'),
(32, 3, 100458, 0, 0, 48, 0, 285798, 0, 1, '', 1, 0, 0, '', 'Tyrande (court): until Jace reveals the enemy'),
(32, 3, 100460, 0, 0, 47, 0, 40517, 74, 0, '', 0, 0, 0, '', 'Velen (court): from The Fallen Lion on'),
(32, 3, 100460, 0, 0, 47, 0, 40593, 66, 0, '', 1, 0, 0, '', 'Velen (court): not once Demons Among Us is done'),
(32, 3, 100460, 0, 0, 48, 0, 285798, 0, 1, '', 1, 0, 0, '', 'Velen (court): until Jace reveals the enemy'),
(32, 3, 100471, 0, 0, 47, 0, 40517, 74, 0, '', 0, 0, 0, '', 'Gelbin (court): from The Fallen Lion on'),
(32, 3, 100471, 0, 0, 47, 0, 40593, 66, 0, '', 1, 0, 0, '', 'Gelbin (court): not once Demons Among Us is done'),
(32, 3, 100471, 0, 0, 48, 0, 285798, 0, 1, '', 1, 0, 0, '', 'Gelbin (court): until Jace reveals the enemy'),
(32, 3, 100472, 0, 0, 47, 0, 40517, 74, 0, '', 0, 0, 0, '', 'Aysa (court): from The Fallen Lion on'),
(32, 3, 100472, 0, 0, 47, 0, 40593, 66, 0, '', 1, 0, 0, '', 'Aysa (court): not once Demons Among Us is done'),
(32, 3, 100472, 0, 0, 48, 0, 285798, 0, 1, '', 1, 0, 0, '', 'Aysa (court): until Jace reveals the enemy');
