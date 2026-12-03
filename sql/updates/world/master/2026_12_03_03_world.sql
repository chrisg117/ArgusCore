-- Elerethe Renferal: the bridges, the egg sacs, the Feather dive and the abilities left unscripted at the 2026-10-21 park.

DELETE FROM `spell_script_names` WHERE `ScriptName` IN ('spell_en_necrotic_venom_splash', 'spell_en_vile_ambush_landing',
    'spell_en_gathering_clouds_damage', 'spell_en_web_of_pain_link', 'spell_en_web_of_pain_beam', 'spell_en_web_crawlers',
    'spell_en_shimmering_feather');
INSERT INTO `spell_script_names` (`spell_id`, `ScriptName`) VALUES
(215459, 'spell_en_necrotic_venom_splash'),   -- the 7 yd splash to the poisoned player's allies
(214348, 'spell_en_vile_ambush_landing'),     -- damage falls off with distance from the impact
(212709, 'spell_en_gathering_clouds_damage'), -- more damage further from her
(215300, 'spell_en_web_of_pain_link'),        -- damage taken is dealt to the partner too
(215307, 'spell_en_web_of_pain_link'),
(215300, 'spell_en_web_of_pain_beam'),        -- Pain Lash on players standing in the beam
(210327, 'spell_en_web_crawlers'),            -- a spiderling every 4 s on the web, summoned by her
(212993, 'spell_en_shimmering_feather');      -- each Feather jump grants the dive (221913)

-- 221994 (the Feather dive landing: instakill + 95,000,000 within 9 yd) picks its targets with
-- TARGET_UNIT_SRC_AREA_ENTRY, which takes everyone unless conditions name the entries: only the two spiderlings.
DELETE FROM `conditions` WHERE `SourceTypeOrReferenceId` = 13 AND `SourceEntry` = 221994;
INSERT INTO `conditions` (`SourceTypeOrReferenceId`, `SourceGroup`, `SourceEntry`, `SourceId`, `ElseGroup`, `ConditionTypeOrReference`,
    `ConditionTarget`, `ConditionValue1`, `ConditionValue2`, `ConditionValue3`, `NegativeCondition`, `Comment`) VALUES
(13, 3, 221994, 0, 0, 31, 0, 3, 106311, 0, 0, 'Shimmering Feather dive - Venomous Spiderling'),
(13, 3, 221994, 0, 1, 31, 0, 3, 108542, 0, 0, 'Shimmering Feather dive - Skittering Spiderling');
