-- Demonic Portal (110800), Calydus's portal out of Baradin Hold: no nameplate. TypeFlags 0x60000010 lacked
-- CREATURE_TYPE_FLAG_NO_NAME_PLATE (0x00100000), which its twin 103505 has (same name and display, 0x60100010), so the
-- portal showed a health bar with friendly nameplates on.
UPDATE `creature_template_difficulty` SET `TypeFlags`=`TypeFlags`|0x00100000 WHERE `Entry`=110800 AND `DifficultyID`=0;
