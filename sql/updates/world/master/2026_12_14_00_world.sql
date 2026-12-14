-- Paladin: Rise, Champions (39696) follows A Sound Plan (39756), with Growing Power (42844) as its breadcrumb
--
-- Sources: the client's DB2 data (42844's text, its player-cast accept flag and level), TDB's templates, and the quest
-- series on Wowhead: A Sound Plan, Growing Power, Rise, Champions, The Blood Matriarch. Rise, Champions was chained to
-- A United Force before, a placement that was estimated.
--
-- 42844 has no giver: its accept is player-cast. player_paladin_growing_power gives it to a paladin done with A Sound Plan
-- who is away from Light's Hope; Maxwell in the Sanctum (90259) takes it in. Taking Rise, Champions first closes it.
--
-- lint: texts pending 42844 progress text: none in any source

INSERT INTO `quest_template_addon` (`ID`, `AllowableClasses`, `PrevQuestID`, `BreadcrumbForQuestId`) VALUES
(39696, 2, 39756, 0),
(42844, 2, 39756, 39696)
ON DUPLICATE KEY UPDATE `AllowableClasses`=VALUES(`AllowableClasses`), `PrevQuestID`=VALUES(`PrevQuestID`), `BreadcrumbForQuestId`=VALUES(`BreadcrumbForQuestId`);

DELETE FROM `creature_queststarter` WHERE `quest`=42844;
DELETE FROM `creature_questender` WHERE `quest`=42844;
INSERT INTO `creature_questender` (`id`, `quest`, `VerifiedBuild`) VALUES
(90259, 42844, 0);
