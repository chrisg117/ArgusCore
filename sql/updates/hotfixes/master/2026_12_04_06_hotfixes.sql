-- Emerald Nightmare, Il'gynoth: 2026_12_04_05 fixed broadcast_text 109470 Text1 (the Dominator's Ground
-- Slam whisper copied into the Dark Reconstitution warning). Every locale row carries the same bad copy.
UPDATE `broadcast_text_locale` SET `Text1_lang` = `Text_lang` WHERE `ID` = 109470;
