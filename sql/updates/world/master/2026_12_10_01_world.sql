-- The New Blood: the archive's north fel wall, raised by the script once the tome is taken
DELETE FROM `gameobject_template` WHERE `entry`=1522006;
DROP TEMPORARY TABLE IF EXISTS `tmp_fel_wall`;
CREATE TEMPORARY TABLE `tmp_fel_wall` AS SELECT * FROM `gameobject_template` WHERE `entry`=1522004;
UPDATE `tmp_fel_wall` SET `entry`=1522006, `size`=1.10;
INSERT INTO `gameobject_template` SELECT * FROM `tmp_fel_wall`;
DROP TEMPORARY TABLE `tmp_fel_wall`;

DELETE FROM `gameobject_template_addon` WHERE `entry`=1522006;
INSERT INTO `gameobject_template_addon` (`entry`, `faction`, `flags`) VALUES (1522006, 0, 262196);
