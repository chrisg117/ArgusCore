-- Ritual Ruination: the Broken Shore (zone 7543) had no graveyard linked, so a warlock who died at the ritual was released
-- in Westfall. 5580 is the client's own, "7.0 Artifacts - Warlock - Dest - GY", beside the Fel Bat's landing.
DELETE FROM `graveyard_zone` WHERE `ID`=5580 AND `GhostZone`=7543;
INSERT INTO `graveyard_zone` (`ID`, `GhostZone`, `Comment`) VALUES
(5580, 7543, 'Broken Shore, Warlock Destruction artifact GY');
