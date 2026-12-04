-- Emerald Nightmare, Il'gynoth: the heart (105393) and the Eye (105906) have no gender, and the core
-- sends a broadcast text's Text1 (the female line) to genderless speakers whenever it is filled in.
-- Two of their Text1 lines are bad copies in the client data, and they reached the raid (headless run 2026-12-04):
-- 109470 (Dark Reconstitution warning): Text1 is the Dominator Tentacle's Ground Slam whisper.
-- 111379 (the Horror emote): Text1 reads "Il'hynoth".
UPDATE `broadcast_text` SET `Text1` = `Text` WHERE `ID` IN (109470, 111379);
