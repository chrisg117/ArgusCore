-- To Be Prepared: one of the three Light-Infused Crystals on the draenei table did nothing for the player. It cast Holy Enchantment
-- (215598, on its caster) on itself; the other two, the kegs and the food have the player cast theirs. Retail still has it that way
-- (a retail sniff, 12.1.7.71586), an oversight in its data.
UPDATE `gameobject_template` SET `Data23` = 1 WHERE `entry` = 251235;

-- The demon illusions in the recruits' tent can't be targeted (UNIT_FLAG2_UNTARGETABLE_BY_CLIENT), flags as in the same sniff
UPDATE `creature_template` SET `unit_flags2` = 67110912, `unit_flags3` = 1090519040 WHERE `entry` IN (108241, 108292, 108294, 108295, 108296, 108297, 108298, 108299, 108300, 108301);
