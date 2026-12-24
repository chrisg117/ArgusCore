-- The Fallen Lion (40517): each mourner who walks up to Varian's coffin bows on reaching it, and does nothing else on
-- the way. Source: a retail sniff (12.1.7.71586).
DELETE FROM `smart_scripts` WHERE `source_type` = 0 AND `entryorguid` BETWEEN -15190243 AND -15190234;
INSERT INTO `smart_scripts` (`entryorguid`, `source_type`, `id`, `link`, `event_type`, `event_phase_mask`, `event_chance`, `event_flags`, `event_param1`, `event_param2`, `action_type`, `action_param1`, `target_type`, `comment`) VALUES
(-15190234, 0, 0, 0, 40, 0, 100, 0, 46, 151902340, 5, 2, 1, 'Weary-Eyed Mourner - On Reaching the Coffin - Bow'),
(-15190235, 0, 0, 0, 40, 0, 100, 0, 63, 151902350, 5, 2, 1, 'Weary-Eyed Mourner - On Reaching the Coffin - Bow'),
(-15190236, 0, 0, 0, 40, 0, 100, 0, 91, 151902360, 5, 2, 1, 'Weary-Eyed Mourner - On Reaching the Coffin - Bow'),
(-15190237, 0, 0, 0, 40, 0, 100, 0, 60, 151902370, 5, 2, 1, 'Weary-Eyed Mourner - On Reaching the Coffin - Bow'),
(-15190238, 0, 0, 0, 40, 0, 100, 0, 63, 151902380, 5, 2, 1, 'Weary-Eyed Mourner - On Reaching the Coffin - Bow'),
(-15190239, 0, 0, 0, 40, 0, 100, 0, 48, 151902390, 5, 2, 1, 'Weary-Eyed Mourner - On Reaching the Coffin - Bow'),
(-15190240, 0, 0, 0, 40, 0, 100, 0, 63, 151902400, 5, 2, 1, 'Weary-Eyed Mourner - On Reaching the Coffin - Bow'),
(-15190241, 0, 0, 0, 40, 0, 100, 0, 45, 151902410, 5, 2, 1, 'Weary-Eyed Mourner - On Reaching the Coffin - Bow'),
(-15190242, 0, 0, 0, 40, 0, 100, 0, 67, 151902420, 5, 2, 1, 'Weary-Eyed Mourner - On Reaching the Coffin - Bow'),
(-15190243, 0, 0, 0, 40, 0, 100, 0, 65, 151902430, 5, 2, 1, 'Weary-Eyed Mourner - On Reaching the Coffin - Bow');
