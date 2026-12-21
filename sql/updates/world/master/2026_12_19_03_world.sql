-- Thunder of the Titans (scenario 1068), the Beast Mastery hunter's Shield's Rest, from the sealed door to Warlord Volund:
-- Prustaga's Ritual of Unbinding on the three runes and the three waves that come out of the door, Volund's hoard (Grif wakes
-- XR9-47, the machines come to life, the Image of Mimiron finds Titanstrike) and Volund himself.
-- Sources: the client's DB2 data (the conversation spells' conversations; ConversationLine.db2's chains and speakers by the
-- broadcast texts; Volund's, the waves' and the machines' spells); LegionCore 7.3.5's world database of 2020-04-25
-- (github.com/dufernst/LegionCore-7.3.5, GPL 2.0): the waves' creatures, factions and spells, the order of the conversations,
-- each line's start time and speaker, the runes' order and what each spell targets.
-- Changed from LegionCore: a wave is over when its last creature dies (LegionCore moves on at the first death); the Image of
-- Mimiron is put in the conversation that names it; conversation lengths are estimated from the line texts.

-- The waves at the sealed door: Restless Tombguards, then Disturbed Worgs, then Disturbed Trackers (LegionCore)
UPDATE `creature_template` SET `faction`=14, `ScriptName`='npc_volunds_restless_dead' WHERE `entry`=106335;
UPDATE `creature_template` SET `faction`=16, `ScriptName`='npc_volunds_restless_dead' WHERE `entry` IN (106341, 106344);
-- The hoard's machines wake when XR9-47 reroutes their commands
UPDATE `creature_template` SET `ScriptName`='npc_volunds_hoard_machine' WHERE `entry` IN (106352, 106354);
-- Prustaga, XR9-47, the Image of Mimiron and Titanstrike walk and talk as the scenario says
UPDATE `creature_template` SET `ScriptName`='npc_thunder_of_the_titans_actor' WHERE `entry` IN (104949, 105016, 106376, 106428);
-- Titanstrike hangs above Volund's throne, out of reach (LegionCore)
UPDATE `creature_template` SET `unit_flags`=33555200 WHERE `entry`=106428;
UPDATE `creature_template` SET `ScriptName`='npc_warlord_volund' WHERE `entry`=104956;

UPDATE `creature_template_difficulty` SET `MinLevel`=110, `MaxLevel`=110, `LevelScalingMin`=98, `LevelScalingMax`=110
WHERE `DifficultyID`=0 AND `Entry` IN (106335, 106341, 106344, 106428);

-- Ritual of Unbinding: each cast takes the rune whose turn it is (LegionCore: 106324, then 106322, then 106323)
DELETE FROM `conditions` WHERE `SourceTypeOrReferenceId`=13 AND `SourceEntry` IN (210724, 210763, 210768);
INSERT INTO `conditions` (`SourceTypeOrReferenceId`, `SourceGroup`, `SourceEntry`, `SourceId`, `ElseGroup`, `ConditionTypeOrReference`, `ConditionTarget`, `ConditionValue1`, `ConditionValue2`, `ConditionValue3`, `NegativeCondition`, `ErrorType`, `ErrorTextId`, `ScriptName`, `Comment`) VALUES
(13, 1, 210724, 0, 0, 31, 0, 3, 106324, 0, 0, 0, 0, '', 'Ritual of Unbinding - first rune'),
(13, 1, 210763, 0, 0, 31, 0, 3, 106322, 0, 0, 0, 0, '', 'Ritual of Unbinding - second rune'),
(13, 1, 210768, 0, 0, 31, 0, 3, 106323, 0, 0, 0, 0, '', 'Ritual of Unbinding - third rune');

-- The conversations. Speakers by spawn: Grif 14950038, Prustaga 14950039, XR9-47 14950040. The Image of Mimiron (2055, index 2)
-- and Warlord Volund (2063-2069) are summoned and are put in by the script.
DELETE FROM `conversation_template` WHERE `Id` IN (2038, 2042, 2043, 2044, 2049, 2050, 2055, 2062, 2063, 2064, 2065, 2066, 2068, 2069);
INSERT INTO `conversation_template` (`Id`, `FirstLineId`, `LastLineEndTime`, `Flags`, `ScriptName`, `VerifiedBuild`) VALUES
(2038, 4296, 9000, 0, '', 0),  -- Prustaga at the runes
(2042, 4309, 4500, 0, '', 0),  -- the first rune
(2043, 4310, 4000, 0, '', 0),  -- the second rune
(2044, 4311, 3500, 0, '', 0),  -- the door opens
(2049, 4327, 20000, 0, '', 0), -- into the hoard
(2050, 4331, 23500, 0, '', 0), -- Grif wakes XR9-47
(2055, 4349, 68000, 0, '', 0), -- the Image of Mimiron
(2062, 4382, 6500, 0, '', 0),  -- Titanstrike found
(2063, 4383, 4500, 0, '', 0),  -- Volund rises
(2064, 4386, 3500, 0, '', 0),  -- Volund's aggro
(2065, 4387, 4500, 0, '', 0),  -- 75%
(2066, 4388, 4000, 0, '', 0),  -- 50%
(2068, 4390, 6000, 0, '', 0),  -- 25%
(2069, 4391, 3500, 0, '', 0);  -- Volund's death

DELETE FROM `conversation_actors` WHERE `ConversationId` IN (2038, 2042, 2043, 2044, 2049, 2050, 2055, 2062);
INSERT INTO `conversation_actors` (`ConversationId`, `ConversationActorId`, `ConversationActorGuid`, `Idx`, `CreatureId`, `CreatureDisplayInfoId`, `NoActorObject`, `ActivePlayerObject`, `VerifiedBuild`) VALUES
(2038, 0, 14950039, 0, 0, 0, 0, 0, 0),
(2038, 0, 14950038, 1, 0, 0, 0, 0, 0),
(2042, 0, 14950038, 0, 0, 0, 0, 0, 0),
(2043, 0, 14950039, 0, 0, 0, 0, 0, 0),
(2044, 0, 14950038, 0, 0, 0, 0, 0, 0),
(2049, 0, 14950039, 0, 0, 0, 0, 0, 0),
(2049, 0, 14950038, 1, 0, 0, 0, 0, 0),
(2050, 0, 14950038, 0, 0, 0, 0, 0, 0),
(2050, 0, 14950040, 1, 0, 0, 0, 0, 0),
(2050, 0, 14950039, 2, 0, 0, 0, 0, 0),
(2055, 0, 14950040, 0, 0, 0, 0, 0, 0),
(2055, 0, 14950038, 1, 0, 0, 0, 0, 0),
(2055, 0, 14950039, 3, 0, 0, 0, 0, 0),
(2062, 0, 14950038, 0, 0, 0, 0, 0, 0);

DELETE FROM `conversation_line_template` WHERE `Id` IN (4296, 4297, 4309, 4310, 4311, 4327, 4328, 4329, 4331, 4332, 4333, 4349, 4350, 4351,
    4361, 4362, 4363, 4364, 4382, 4383, 4386, 4387, 4388, 4390, 4391);
INSERT INTO `conversation_line_template` (`Id`, `StartTime`, `UiCameraID`, `ActorIdx`, `Flags`, `VerifiedBuild`) VALUES
(4296, 0, 0, 0, 0, 0),     -- Prustaga: I will dispel the runes. Protect me!
(4297, 5800, 0, 1, 0, 0),  -- Grif: Will do, Prust!
(4309, 0, 0, 0, 0, 0),     -- Grif: That's the spirit! One down, two to go!
(4310, 0, 0, 0, 0, 0),     -- Prustaga: They grow in strength. Be ready!
(4311, 0, 0, 0, 0, 0),     -- Grif: Look! The door's openin'!
(4327, 0, 0, 0, 0, 0),     -- Prustaga: Titanstrike is close.
(4328, 5050, 0, 1, 0, 0),  -- Grif: By Magni's beard! ...
(4329, 13250, 0, 1, 0, 0), -- Grif: Lookee here... a mechagnome! ...
(4331, 0, 0, 0, 0, 0),     -- Grif: Now let's see... plug this in over here...
(4332, 8400, 0, 1, 0, 0),  -- XR9-47: Remote relay observer unit XR9-47 active. ...
(4333, 20050, 0, 2, 0, 0), -- Prustaga: They're coming to life!
(4349, 0, 0, 0, 0, 0),     -- XR9-47: System status: functional. ...
(4350, 8250, 0, 1, 0, 0),  -- Grif: Maker? Oh no... please don't be him...
(4351, 14150, 0, 2, 0, 0), -- Image of Mimiron: Bronzebeard? Ah yes, there you are! ...
(4361, 28650, 0, 1, 0, 0), -- Grif: For the last time, I'm not Brann!
(4362, 34300, 0, 3, 0, 0), -- Prustaga: Where is Titanstrike, little tinkerer?
(4363, 40200, 0, 2, 0, 0), -- Image of Mimiron: The gun is there? Most curious! ...
(4364, 58750, 0, 2, 0, 0), -- Image of Mimiron: Oh my stars! Yes, this is it! ...
(4382, 0, 0, 0, 0, 0),     -- Grif: There it is! Mission accomplished!
(4383, 0, 0, 0, 0, 0),     -- Volund: Thieves! Your heads will decorate my throne!
(4386, 0, 0, 0, 0, 0),     -- Volund: None challenge me and live.
(4387, 0, 0, 0, 0, 0),     -- Volund: You of flesh are not worthy to wield the storms!
(4388, 0, 0, 0, 0, 0),     -- Volund: Insolent whelps. Taste my steel!
(4390, 0, 0, 0, 0, 0),     -- Volund: I am the scourge of a thousand plains. The terror of the isles!
(4391, 0, 0, 0, 0, 0);     -- Volund: You... cannot control...
