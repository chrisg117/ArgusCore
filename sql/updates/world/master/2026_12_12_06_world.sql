-- Ritual Ruination: the Fel Bat that flies off is the one that was clicked. The ridden bat (110480, summoned by 219877)
-- takes the place of the one at Krasus' Landing (110479) for its rider, instead of appearing as a second one; the bat is
-- back at its place when the ride is over.
DELETE FROM `spell_summon_replace` WHERE `SpellID`=219877;
INSERT INTO `spell_summon_replace` (`SpellID`, `ReplacedEntry`, `SearchRange`, `KeepReplacedHidden`, `Comment`) VALUES
(219877, 110479, 10, 0, 'Ritual Ruination: the ridden Fel Bat replaces the one at Krasus'' Landing');
