AquaHideout_1F_MapScripts::
	map_script MAP_SCRIPT_ON_TRANSITION, AquaHideout_1F_OnTransition
	map_script MAP_SCRIPT_ON_LOAD, AquaHideout_1F_OnLoad
	.byte 0

@ Dreamwake: after the Elite Four, Lethe reopens the Sanctuary as a real sleep clinic.
@ She sits beside her daughter WILLA, whose dream opens with the Lucid Lens (rift at 11,9).
AquaHideout_1F_OnTransition:
	call_if_set FLAG_SYS_GAME_CLEAR, AquaHideout_1F_EventScript_ShowClinic
	call_if_unset FLAG_SYS_GAME_CLEAR, AquaHideout_1F_EventScript_HideClinic
	call AquaHideout_1F_EventScript_InitLanterns
	end

AquaHideout_1F_EventScript_ShowClinic::
	clearflag FLAG_HIDE_SANCTUARY_CLINIC
	return

AquaHideout_1F_EventScript_HideClinic::
	setflag FLAG_HIDE_SANCTUARY_CLINIC
	return

AquaHideout_1F_EventScript_Lethe::
	lock
	faceplayer
	goto_if_set FLAG_DREAM_MATRON_COMPLETE, AquaHideout_1F_EventScript_LetheThanks
	goto_if_set FLAG_DEFEATED_RAYQUAZA, AquaHideout_1F_EventScript_LetheAsksForHelp
	msgbox AquaHideout_1F_Text_LetheClinic, MSGBOX_DEFAULT
	goto AquaHideout_1F_EventScript_LetheRematch

AquaHideout_1F_EventScript_LetheAsksForHelp::
	goto_if_lt VAR_SLEEPERS_AWAKE, DREAM_SLEEPERS_BEFORE_WILLA, AquaHideout_1F_EventScript_LetheWaitForOthers
	msgbox AquaHideout_1F_Text_LetheMorningCame, MSGBOX_DEFAULT
	goto AquaHideout_1F_EventScript_LetheRematch

AquaHideout_1F_EventScript_LetheWaitForOthers::
	msgbox AquaHideout_1F_Text_LetheDreamTooDeep, MSGBOX_DEFAULT
	goto AquaHideout_1F_EventScript_LetheRematch

AquaHideout_1F_EventScript_LetheThanks::
	goto_if_set FLAG_RECEIVED_MATRON_REWARD, AquaHideout_1F_EventScript_LetheAfter
	msgbox AquaHideout_1F_Text_LetheThankYou, MSGBOX_DEFAULT
	giveitem ITEM_SHINY_CHARM
	goto_if_eq VAR_RESULT, FALSE, Common_EventScript_ShowBagIsFull
	setflag FLAG_RECEIVED_MATRON_REWARD
	msgbox AquaHideout_1F_Text_LetheShinyCharm, MSGBOX_DEFAULT
	release
	end

AquaHideout_1F_EventScript_LetheAfter::
	msgbox AquaHideout_1F_Text_LetheAfter, MSGBOX_DEFAULT
	goto AquaHideout_1F_EventScript_LetheRematch

@ Dreamwake: task 06. The clinic's spare bed works like the bed at home
@ (sleep until a chosen time, see data/scripts/dreamwake_bed.inc).
AquaHideout_1F_EventScript_ClinicNurse::
	lock
	faceplayer
	msgbox AquaHideout_1F_Text_ClinicNurseOffer, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, AquaHideout_1F_EventScript_ClinicNurseDecline
	closemessage
	goto Common_EventScript_DreamwakeBed

AquaHideout_1F_EventScript_ClinicNurseDecline::
	msgbox AquaHideout_1F_Text_ClinicNurseDecline, MSGBOX_DEFAULT
	release
	end

AquaHideout_1F_EventScript_Willa::
	lock
	goto_if_set FLAG_DREAM_MATRON_COMPLETE, AquaHideout_1F_EventScript_WillaAwake
	msgbox AquaHideout_1F_Text_WillaAsleep, MSGBOX_DEFAULT
	release
	end

AquaHideout_1F_EventScript_WillaAwake::
	faceplayer
	msgbox AquaHideout_1F_Text_WillaAwake, MSGBOX_DEFAULT
	release
	end

@ Dreamwake: postgame faction rematches. Lethe, Morpha and Hush each battle
@ once per day (daily flags reset at midnight on the clock).
AquaHideout_1F_EventScript_LetheRematch::
	goto_if_set FLAG_DAILY_LETHE_REMATCH, AquaHideout_1F_EventScript_LetheRested
	msgbox AquaHideout_1F_Text_LetheRematchAsk, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, AquaHideout_1F_EventScript_LetheDecline
	msgbox AquaHideout_1F_Text_LetheRematchStart, MSGBOX_DEFAULT
	cleartrainerflag TRAINER_LETHE_REMATCH
	trainerbattle_no_intro TRAINER_LETHE_REMATCH, AquaHideout_1F_Text_LetheRematchDefeat
	setflag FLAG_DAILY_LETHE_REMATCH
	msgbox AquaHideout_1F_Text_LetheRematchPost, MSGBOX_DEFAULT
	release
	end

AquaHideout_1F_EventScript_LetheRested::
	msgbox AquaHideout_1F_Text_LetheRested, MSGBOX_DEFAULT
	release
	end

AquaHideout_1F_EventScript_LetheDecline::
	msgbox AquaHideout_1F_Text_LetheDecline, MSGBOX_DEFAULT
	release
	end

AquaHideout_1F_EventScript_Morpha::
	lock
	faceplayer
	goto_if_set FLAG_DAILY_MORPHA_REMATCH, AquaHideout_1F_EventScript_MorphaRested
	msgbox AquaHideout_1F_Text_MorphaGreeting, MSGBOX_DEFAULT
	msgbox AquaHideout_1F_Text_MorphaRematchAsk, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, AquaHideout_1F_EventScript_MorphaDecline
	cleartrainerflag TRAINER_MORPHA_REMATCH
	trainerbattle_no_intro TRAINER_MORPHA_REMATCH, AquaHideout_1F_Text_MorphaRematchDefeat
	setflag FLAG_DAILY_MORPHA_REMATCH
	msgbox AquaHideout_1F_Text_MorphaRematchPost, MSGBOX_DEFAULT
	release
	end

AquaHideout_1F_EventScript_MorphaRested::
	msgbox AquaHideout_1F_Text_MorphaRested, MSGBOX_DEFAULT
	release
	end

AquaHideout_1F_EventScript_MorphaDecline::
	msgbox AquaHideout_1F_Text_MorphaDecline, MSGBOX_DEFAULT
	release
	end

AquaHideout_1F_EventScript_Hush::
	lock
	faceplayer
	goto_if_set FLAG_DAILY_HUSH_REMATCH, AquaHideout_1F_EventScript_HushRested
	msgbox AquaHideout_1F_Text_HushRematchAsk, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, AquaHideout_1F_EventScript_HushDecline
	cleartrainerflag TRAINER_HUSH_REMATCH
	trainerbattle_no_intro TRAINER_HUSH_REMATCH, AquaHideout_1F_Text_HushRematchDefeat
	setflag FLAG_DAILY_HUSH_REMATCH
	msgbox AquaHideout_1F_Text_HushRematchPost, MSGBOX_DEFAULT
	release
	end

AquaHideout_1F_EventScript_HushRested::
	msgbox AquaHideout_1F_Text_HushRested, MSGBOX_DEFAULT
	release
	end

AquaHideout_1F_EventScript_HushDecline::
	msgbox AquaHideout_1F_Text_HushDecline, MSGBOX_DEFAULT
	release
	end

AquaHideout_1F_Text_LetheRematchAsk:
	.string "LETHE: The patients sleep better\n"
	.string "when the SANCTUARY is lively.\p"
	.string "Would you battle me, {PLAYER}?\n"
	.string "Gently, now. Or not gently at all.$"

AquaHideout_1F_Text_LetheRematchStart:
	.string "LETHE: Then let me sing you\n"
	.string "something new.$"

AquaHideout_1F_Text_LetheRematchDefeat:
	.string "Wide awake, as always.\n"
	.string "I can't say I mind any more.$"

AquaHideout_1F_Text_LetheRematchPost:
	.string "LETHE: I fought to keep everyone\n"
	.string "asleep. Now I battle to stay sharp\l"
	.string "for the ones who are waking up.\p"
	.string "Come back tomorrow. I'll be ready.$"

AquaHideout_1F_Text_LetheRested:
	.string "LETHE: My team is resting now.\n"
	.string "Rest is how they get stronger.\p"
	.string "Visit again tomorrow, {PLAYER}.$"

AquaHideout_1F_Text_LetheDecline:
	.string "LETHE: Of course. There's no rush.\n"
	.string "There never was.$"

AquaHideout_1F_Text_MorphaGreeting:
	.string "MORPHA: I stayed on as a nurse.\n"
	.string "A real one this time.\p"
	.string "I still train every evening, though.\n"
	.string "Old habits.$"

AquaHideout_1F_Text_MorphaRematchAsk:
	.string "Want to see how much I've learned\n"
	.string "since I stopped doubting myself?$"

AquaHideout_1F_Text_MorphaRematchDefeat:
	.string "No doubts about it.\n"
	.string "You're still the best.$"

AquaHideout_1F_Text_MorphaRematchPost:
	.string "MORPHA: You always did wake people\n"
	.string "up. Me included.\p"
	.string "Let's do this again tomorrow.$"

AquaHideout_1F_Text_MorphaRested:
	.string "MORPHA: My POKéMON are napping.\n"
	.string "Doctor's orders. Mine, actually.\p"
	.string "Come back tomorrow!$"

AquaHideout_1F_Text_MorphaDecline:
	.string "MORPHA: Okay. I'll be on my rounds\n"
	.string "if you change your mind.$"

AquaHideout_1F_Text_HushRematchAsk:
	.string "HUSH: …\p"
	.string "HUSH points at you, then at his\n"
	.string "POKé BALLS, and raises an eyebrow.\p"
	.string "He wants to battle.\n"
	.string "Will you accept?$"

AquaHideout_1F_Text_HushRematchDefeat:
	.string "…Good.$"

AquaHideout_1F_Text_HushRematchPost:
	.string "HUSH: …Saw DOZECUB awake.\n"
	.string "Best day of my life.\p"
	.string "…Again. Tomorrow.$"

AquaHideout_1F_Text_HushRested:
	.string "HUSH holds a finger to his lips.\n"
	.string "His SNORLAX is snoring beside him.\p"
	.string "Better come back tomorrow.$"

AquaHideout_1F_Text_HushDecline:
	.string "HUSH: …\n"
	.string "He nods slowly.$"

AquaHideout_1F_Text_LetheClinic:
	.string "LETHE: Welcome to the SANCTUARY.\n"
	.string "It's a sleep clinic now, a real one.\p"
	.string "This is my daughter, WILLA. She has\n"
	.string "slept for ten years.\p"
	.string "DR. SORREL says the Long Sleep can't\n"
	.string "lift while night and day are broken.$"

AquaHideout_1F_Text_LetheDreamTooDeep:
	.string "LETHE: You set night and day right\n"
	.string "again, and the LONG SLEEP is lifting…\p"
	.string "Yet WILLA's dream is still too deep.\n"
	.string "She has slept longer than anyone.\p"
	.string "While other sleepers across NOCTARA\n"
	.string "remain lost, her dream won't let\l"
	.string "anyone in.\p"
	.string "DR. SORREL at the SLEEP INSTITUTE\n"
	.string "is keeping track of them. Please,\l"
	.string "help the others first, then come\l"
	.string "back for WILLA.$"

AquaHideout_1F_Text_LetheMorningCame:
	.string "LETHE: Word reached the clinic…\n"
	.string "Every other sleeper in NOCTARA has\l"
	.string "found peace at last.\p"
	.string "And just now, the air beside WILLA's\n"
	.string "bed grew lighter.\p"
	.string "That strange lens of yours…\n"
	.string "Could you look for her tonight?\l"
	.string "Please, bring my daughter home.$"

AquaHideout_1F_Text_LetheThankYou:
	.string "LETHE: She woke up. She looked right\n"
	.string "at me and said she'd heard me singing.\p"
	.string "I tried to put the whole world to\n"
	.string "sleep so I could be where she was.\p"
	.string "And you simply went and brought her\n"
	.string "home. Thank you, {PLAYER}.\p"
	.string "Please take this. It was meant for\n"
	.string "her, for when she woke up.$"

AquaHideout_1F_Text_LetheShinyCharm:
	.string "LETHE: That charm draws rare and\n"
	.string "shining POKéMON close.\p"
	.string "You should tell DR. SORREL at the\n"
	.string "SLEEP INSTITUTE that WILLA is awake.\l"
	.string "She'll want to celebrate with you.\p"
	.string "May every morning you wake to be a\n"
	.string "bright one.$"

AquaHideout_1F_Text_LetheAfter:
	.string "LETHE: WILLA wants to see everything\n"
	.string "at once. I think I'll let her.$"

AquaHideout_1F_Text_WillaAsleep:
	.string "WILLA is fast asleep, humming softly\n"
	.string "in her sleep.$"

AquaHideout_1F_Text_WillaAwake:
	.string "WILLA: You're the one from my dream!\n"
	.string "I followed your footsteps all the\l"
	.string "way home.$"

@ The below two entrance guards give hints about what to do to progress the story
AquaHideout_1F_EventScript_HideoutEntranceGrunt1::
	lock
	faceplayer
	goto_if_set FLAG_GROUDON_AWAKENED_MAGMA_HIDEOUT, AquaHideout_1F_EventScript_SlateportHint1
	goto_if_set FLAG_RECEIVED_RED_OR_BLUE_ORB, AquaHideout_1F_EventScript_MagmaHideoutHint1
	msgbox AquaHideout_1F_Text_OurBossIsSnatchingSomething, MSGBOX_DEFAULT
	release
	end

AquaHideout_1F_EventScript_MagmaHideoutHint1::
	msgbox AquaHideout_1F_Text_WhereMightMagmaHideoutBe, MSGBOX_DEFAULT
	release
	end

AquaHideout_1F_EventScript_SlateportHint1::
	msgbox AquaHideout_1F_Text_BossWentToJackASubmarine, MSGBOX_DEFAULT
	release
	end

AquaHideout_1F_EventScript_HideoutEntranceGrunt2::
	lock
	faceplayer
	goto_if_set FLAG_GROUDON_AWAKENED_MAGMA_HIDEOUT, AquaHideout_1F_EventScript_SlateportHint2
	goto_if_set FLAG_RECEIVED_RED_OR_BLUE_ORB, AquaHideout_1F_EventScript_MagmaHideoutHint2
	msgbox AquaHideout_1F_Text_BossIsOnRoute122, MSGBOX_DEFAULT
	release
	end

AquaHideout_1F_EventScript_MagmaHideoutHint2::
	msgbox AquaHideout_1F_Text_TeamMagmaAtMtChimney, MSGBOX_DEFAULT
	release
	end

AquaHideout_1F_EventScript_SlateportHint2::
	msgbox AquaHideout_1F_Text_BossIsInSlateportCity, MSGBOX_DEFAULT
	release
	end

AquaHideout_1F_EventScript_Grunt1::
	trainerbattle_single TRAINER_GRUNT_AQUA_HIDEOUT_1, AquaHideout_1F_Text_Grunt1Intro, AquaHideout_1F_Text_Grunt1Defeat, AquaHideout_1F_EventScript_Grunt1Defeated
	msgbox AquaHideout_1F_Text_Grunt1PostBattle, MSGBOX_AUTOCLOSE
	end

AquaHideout_1F_EventScript_Grunt1Defeated::
	msgbox AquaHideout_1F_Text_Grunt1PostBattle, MSGBOX_DEFAULT
	release
	end

AquaHideout_1F_Text_OurBossIsSnatchingSomething:
	.string "Shh! Patients are sleeping. What do\n"
	.string "you want with the LULLABY?\p"
	.string "The MATRON isn't here. She's gone\n"
	.string "to fetch something very precious.\p"
	.string "… … Where did she go?\p"
	.string "Hehe… Do you really think I'd\n"
	.string "whisper something that important?$"

AquaHideout_1F_Text_WhereMightMagmaHideoutBe:
	.string "Shh! Are you a DAWNWATCH\n"
	.string "lineworker? You're so loud.\p"
	.string "I hear the DAWNWATCH want to wake\n"
	.string "an awesome POKéMON inside their\l"
	.string "VAULT.\p"
	.string "But where might their VAULT be?$"

AquaHideout_1F_Text_BossWentToJackASubmarine:
	.string "Shh! Patients are sleeping. What do\n"
	.string "you want with the LULLABY?\p"
	.string "The MATRON isn't here. She's gone\n"
	.string "to borrow a submarine.\p"
	.string "… … Where did she go?\p"
	.string "Hehe… Do you really think I'd\n"
	.string "whisper something that important?$"

AquaHideout_1F_Text_BossIsOnRoute122:
	.string "Shh! Patients are sleeping. What do\n"
	.string "you want with the LULLABY?\p"
	.string "The MATRON isn't here. She's on her way\n"
	.string "to DUSK MEMORIAL on ROUTE 122.\p"
	.string "… … Why did she go?\p"
	.string "Hehe… Do you really think I'd\n"
	.string "whisper something that important?$"

AquaHideout_1F_Text_TeamMagmaAtMtChimney:
	.string "Shh! Are you a DAWNWATCH\n"
	.string "lineworker? You're so loud.\p"
	.string "I hear the DAWNWATCH are building\n"
	.string "some kind of machine on MT.\l"
	.string "CHIMNEY.\p"
	.string "What could they want with it?$"

AquaHideout_1F_Text_BossIsInSlateportCity:
	.string "Shh! Patients are sleeping. What do\n"
	.string "you want with the LULLABY?\p"
	.string "The MATRON isn't here. She's on her\n"
	.string "way to EQUINOX HARBOR.\p"
	.string "… … Why did she go?\p"
	.string "Hehe… Do you really think I'd\n"
	.string "whisper something that important?$"

AquaHideout_1F_Text_Grunt1Intro:
	.string "Shh! An intruder in the SANCTUM!\n"
	.string "You'll wake the patients!$"

AquaHideout_1F_Text_Grunt1Defeat:
	.string "Oh… I lost…$"

AquaHideout_1F_Text_Grunt1PostBattle:
	.string "I lost, but I kept you quiet for a\n"
	.string "while… That's my job.$"

AquaHideout_1F_Text_ClinicNurseOffer:
	.string "Welcome to the clinic. These days\n"
	.string "we help people sleep, and wake.\p"
	.string "A spare bed is free. Would you\n"
	.string "like to rest a while?$"

AquaHideout_1F_Text_ClinicNurseDecline:
	.string "Sleep well tonight, then.$"

@ ---------------------------------------------------------------------------
@ The Slumber Ward: lantern-switch stealth puzzle (rows 11-23 of the map).
@ VAR_TEMP_2..4 = lantern 1..3 (0 = dim, its acolyte sleeps; 1 = lit, awake).
@ A lit acolyte watches the three floor tiles in front of them (coord events).
@ Beaten acolytes stay beaten; the lanterns reset when you come back.
@ ---------------------------------------------------------------------------

AquaHideout_1F_EventScript_InitLanterns::
	goto_if_set FLAG_HIDE_AQUA_HIDEOUT_GRUNTS, Common_EventScript_NopReturn
	@ Coming down from upstairs: everything stays dim so the way out is open.
	getplayerxy VAR_0x8004, VAR_0x8005
	goto_if_lt VAR_0x8005, 12, Common_EventScript_NopReturn
	setvar VAR_TEMP_2, 1
	call AquaHideout_1F_EventScript_Face1
	call AquaHideout_1F_EventScript_Face2
	call AquaHideout_1F_EventScript_Face3
	return

AquaHideout_1F_EventScript_Face1::
	goto_if_eq VAR_TEMP_2, 1, AquaHideout_1F_EventScript_FaceLit1
	setobjectmovementtype LOCALID_SANCTUARY_WATCH_1, MOVEMENT_TYPE_FACE_UP
	return

AquaHideout_1F_EventScript_FaceLit1::
	setobjectmovementtype LOCALID_SANCTUARY_WATCH_1, MOVEMENT_TYPE_FACE_DOWN
	return

AquaHideout_1F_EventScript_Face2::
	goto_if_eq VAR_TEMP_3, 1, AquaHideout_1F_EventScript_FaceLit2
	setobjectmovementtype LOCALID_SANCTUARY_WATCH_2, MOVEMENT_TYPE_FACE_UP
	return

AquaHideout_1F_EventScript_FaceLit2::
	setobjectmovementtype LOCALID_SANCTUARY_WATCH_2, MOVEMENT_TYPE_FACE_DOWN
	return

AquaHideout_1F_EventScript_Face3::
	goto_if_eq VAR_TEMP_4, 1, AquaHideout_1F_EventScript_FaceLit3
	setobjectmovementtype LOCALID_SANCTUARY_WATCH_3, MOVEMENT_TYPE_FACE_UP
	return

AquaHideout_1F_EventScript_FaceLit3::
	setobjectmovementtype LOCALID_SANCTUARY_WATCH_3, MOVEMENT_TYPE_FACE_DOWN
	return

AquaHideout_1F_OnLoad:
	call AquaHideout_1F_EventScript_DrawLanterns
	end

AquaHideout_1F_EventScript_DrawLanterns::
	call AquaHideout_1F_EventScript_Draw1
	call AquaHideout_1F_EventScript_Draw2
	call AquaHideout_1F_EventScript_Draw3
	return

AquaHideout_1F_EventScript_Draw1::
	setmetatile 11, 19, METATILE_LullabySanctuary_LanternOff, TRUE
	setmetatile 10, 20, METATILE_LullabySanctuary_FloorShadow, FALSE
	setmetatile 10, 21, METATILE_LullabySanctuary_Floor, FALSE
	setmetatile 10, 22, METATILE_LullabySanctuary_Floor, FALSE
	goto_if_ne VAR_TEMP_2, 1, Common_EventScript_NopReturn
	goto_if_defeated TRAINER_SANCTUARY_WATCH_1, Common_EventScript_NopReturn
	setmetatile 11, 19, METATILE_LullabySanctuary_LanternLit, TRUE
	setmetatile 10, 20, METATILE_LullabySanctuary_FloorLit, FALSE
	setmetatile 10, 21, METATILE_LullabySanctuary_FloorLit, FALSE
	setmetatile 10, 22, METATILE_LullabySanctuary_FloorLit, FALSE
	return

AquaHideout_1F_EventScript_Toggle1::
	goto_if_eq VAR_TEMP_2, 1, AquaHideout_1F_EventScript_Douse1
	setvar VAR_TEMP_2, 1
	goto AquaHideout_1F_EventScript_Turn1

AquaHideout_1F_EventScript_Douse1::
	setvar VAR_TEMP_2, 0
	goto AquaHideout_1F_EventScript_Turn1

AquaHideout_1F_EventScript_Turn1::
	call AquaHideout_1F_EventScript_Face1
	goto_if_set FLAG_HIDE_AQUA_HIDEOUT_GRUNTS, Common_EventScript_NopReturn
	goto_if_eq VAR_TEMP_2, 1, AquaHideout_1F_EventScript_TurnLit1
	turnobject LOCALID_SANCTUARY_WATCH_1, DIR_NORTH
	return

AquaHideout_1F_EventScript_TurnLit1::
	turnobject LOCALID_SANCTUARY_WATCH_1, DIR_SOUTH
	return

@ Stepped into the light.
AquaHideout_1F_EventScript_Sight1::
	goto_if_set FLAG_HIDE_AQUA_HIDEOUT_GRUNTS, AquaHideout_1F_EventScript_SightNothing
	goto_if_defeated TRAINER_SANCTUARY_WATCH_1, AquaHideout_1F_EventScript_SightNothing
	lockall
	playse SE_PIN
	applymovement LOCALID_SANCTUARY_WATCH_1, Common_Movement_ExclamationMark
	waitmovement 0
	msgbox AquaHideout_1F_Text_WatchSpotted, MSGBOX_DEFAULT
	goto AquaHideout_1F_EventScript_Fight1

@ Bumped into a sleeper (or talked to one who is awake).
AquaHideout_1F_EventScript_Watch1::
	lock
	faceplayer
	goto_if_defeated TRAINER_SANCTUARY_WATCH_1, AquaHideout_1F_EventScript_WatchBeaten
	playse SE_PIN
	applymovement LOCALID_SANCTUARY_WATCH_1, Common_Movement_ExclamationMark
	waitmovement 0
	msgbox AquaHideout_1F_Text_WatchBumped, MSGBOX_DEFAULT
	goto AquaHideout_1F_EventScript_Fight1

AquaHideout_1F_EventScript_Fight1::
	closemessage
	trainerbattle_no_intro TRAINER_SANCTUARY_WATCH_1, AquaHideout_1F_Text_WatchDefeat
	call AquaHideout_1F_EventScript_Draw1
	special DrawWholeMapView
	msgbox AquaHideout_1F_Text_WatchBeaten, MSGBOX_DEFAULT
	releaseall
	end

AquaHideout_1F_EventScript_Draw2::
	setmetatile 17, 15, METATILE_LullabySanctuary_LanternOff, TRUE
	setmetatile 16, 16, METATILE_LullabySanctuary_FloorShadow, FALSE
	setmetatile 16, 17, METATILE_LullabySanctuary_Floor, FALSE
	setmetatile 16, 18, METATILE_LullabySanctuary_Floor, FALSE
	goto_if_ne VAR_TEMP_3, 1, Common_EventScript_NopReturn
	goto_if_defeated TRAINER_SANCTUARY_WATCH_2, Common_EventScript_NopReturn
	setmetatile 17, 15, METATILE_LullabySanctuary_LanternLit, TRUE
	setmetatile 16, 16, METATILE_LullabySanctuary_FloorLit, FALSE
	setmetatile 16, 17, METATILE_LullabySanctuary_FloorLit, FALSE
	setmetatile 16, 18, METATILE_LullabySanctuary_FloorLit, FALSE
	return

AquaHideout_1F_EventScript_Toggle2::
	goto_if_eq VAR_TEMP_3, 1, AquaHideout_1F_EventScript_Douse2
	setvar VAR_TEMP_3, 1
	goto AquaHideout_1F_EventScript_Turn2

AquaHideout_1F_EventScript_Douse2::
	setvar VAR_TEMP_3, 0
	goto AquaHideout_1F_EventScript_Turn2

AquaHideout_1F_EventScript_Turn2::
	call AquaHideout_1F_EventScript_Face2
	goto_if_set FLAG_HIDE_AQUA_HIDEOUT_GRUNTS, Common_EventScript_NopReturn
	goto_if_eq VAR_TEMP_3, 1, AquaHideout_1F_EventScript_TurnLit2
	turnobject LOCALID_SANCTUARY_WATCH_2, DIR_NORTH
	return

AquaHideout_1F_EventScript_TurnLit2::
	turnobject LOCALID_SANCTUARY_WATCH_2, DIR_SOUTH
	return

@ Stepped into the light.
AquaHideout_1F_EventScript_Sight2::
	goto_if_set FLAG_HIDE_AQUA_HIDEOUT_GRUNTS, AquaHideout_1F_EventScript_SightNothing
	goto_if_defeated TRAINER_SANCTUARY_WATCH_2, AquaHideout_1F_EventScript_SightNothing
	lockall
	playse SE_PIN
	applymovement LOCALID_SANCTUARY_WATCH_2, Common_Movement_ExclamationMark
	waitmovement 0
	msgbox AquaHideout_1F_Text_WatchSpotted, MSGBOX_DEFAULT
	goto AquaHideout_1F_EventScript_Fight2

@ Bumped into a sleeper (or talked to one who is awake).
AquaHideout_1F_EventScript_Watch2::
	lock
	faceplayer
	goto_if_defeated TRAINER_SANCTUARY_WATCH_2, AquaHideout_1F_EventScript_WatchBeaten
	playse SE_PIN
	applymovement LOCALID_SANCTUARY_WATCH_2, Common_Movement_ExclamationMark
	waitmovement 0
	msgbox AquaHideout_1F_Text_WatchBumped, MSGBOX_DEFAULT
	goto AquaHideout_1F_EventScript_Fight2

AquaHideout_1F_EventScript_Fight2::
	closemessage
	trainerbattle_no_intro TRAINER_SANCTUARY_WATCH_2, AquaHideout_1F_Text_WatchDefeat
	call AquaHideout_1F_EventScript_Draw2
	special DrawWholeMapView
	msgbox AquaHideout_1F_Text_WatchBeaten, MSGBOX_DEFAULT
	releaseall
	end

AquaHideout_1F_EventScript_Draw3::
	setmetatile 9, 11, METATILE_LullabySanctuary_LanternOff, TRUE
	setmetatile 8, 12, METATILE_LullabySanctuary_FloorShadow, FALSE
	setmetatile 8, 13, METATILE_LullabySanctuary_Floor, FALSE
	setmetatile 8, 14, METATILE_LullabySanctuary_Floor, FALSE
	goto_if_ne VAR_TEMP_4, 1, Common_EventScript_NopReturn
	goto_if_defeated TRAINER_SANCTUARY_WATCH_3, Common_EventScript_NopReturn
	setmetatile 9, 11, METATILE_LullabySanctuary_LanternLit, TRUE
	setmetatile 8, 12, METATILE_LullabySanctuary_FloorLit, FALSE
	setmetatile 8, 13, METATILE_LullabySanctuary_FloorLit, FALSE
	setmetatile 8, 14, METATILE_LullabySanctuary_FloorLit, FALSE
	return

AquaHideout_1F_EventScript_Toggle3::
	goto_if_eq VAR_TEMP_4, 1, AquaHideout_1F_EventScript_Douse3
	setvar VAR_TEMP_4, 1
	goto AquaHideout_1F_EventScript_Turn3

AquaHideout_1F_EventScript_Douse3::
	setvar VAR_TEMP_4, 0
	goto AquaHideout_1F_EventScript_Turn3

AquaHideout_1F_EventScript_Turn3::
	call AquaHideout_1F_EventScript_Face3
	goto_if_set FLAG_HIDE_AQUA_HIDEOUT_GRUNTS, Common_EventScript_NopReturn
	goto_if_eq VAR_TEMP_4, 1, AquaHideout_1F_EventScript_TurnLit3
	turnobject LOCALID_SANCTUARY_WATCH_3, DIR_NORTH
	return

AquaHideout_1F_EventScript_TurnLit3::
	turnobject LOCALID_SANCTUARY_WATCH_3, DIR_SOUTH
	return

@ Stepped into the light.
AquaHideout_1F_EventScript_Sight3::
	goto_if_set FLAG_HIDE_AQUA_HIDEOUT_GRUNTS, AquaHideout_1F_EventScript_SightNothing
	goto_if_defeated TRAINER_SANCTUARY_WATCH_3, AquaHideout_1F_EventScript_SightNothing
	lockall
	playse SE_PIN
	applymovement LOCALID_SANCTUARY_WATCH_3, Common_Movement_ExclamationMark
	waitmovement 0
	msgbox AquaHideout_1F_Text_WatchSpotted, MSGBOX_DEFAULT
	goto AquaHideout_1F_EventScript_Fight3

@ Bumped into a sleeper (or talked to one who is awake).
AquaHideout_1F_EventScript_Watch3::
	lock
	faceplayer
	goto_if_defeated TRAINER_SANCTUARY_WATCH_3, AquaHideout_1F_EventScript_WatchBeaten
	playse SE_PIN
	applymovement LOCALID_SANCTUARY_WATCH_3, Common_Movement_ExclamationMark
	waitmovement 0
	msgbox AquaHideout_1F_Text_WatchBumped, MSGBOX_DEFAULT
	goto AquaHideout_1F_EventScript_Fight3

AquaHideout_1F_EventScript_Fight3::
	closemessage
	trainerbattle_no_intro TRAINER_SANCTUARY_WATCH_3, AquaHideout_1F_Text_WatchDefeat
	call AquaHideout_1F_EventScript_Draw3
	special DrawWholeMapView
	msgbox AquaHideout_1F_Text_WatchBeaten, MSGBOX_DEFAULT
	releaseall
	end

AquaHideout_1F_EventScript_SightNothing::
	end

AquaHideout_1F_EventScript_WatchBeaten::
	msgbox AquaHideout_1F_Text_WatchBeaten, MSGBOX_DEFAULT
	release
	end

AquaHideout_1F_EventScript_SwitchA::
	lockall
	msgbox AquaHideout_1F_Text_LanternSwitch, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, AquaHideout_1F_EventScript_SwitchLeave
	playse SE_SWITCH
	call AquaHideout_1F_EventScript_Toggle1
	call AquaHideout_1F_EventScript_Toggle2
	goto AquaHideout_1F_EventScript_SwitchDone

AquaHideout_1F_EventScript_SwitchB::
	lockall
	msgbox AquaHideout_1F_Text_LanternSwitch, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, AquaHideout_1F_EventScript_SwitchLeave
	playse SE_SWITCH
	call AquaHideout_1F_EventScript_Toggle2
	call AquaHideout_1F_EventScript_Toggle3
	goto AquaHideout_1F_EventScript_SwitchDone

AquaHideout_1F_EventScript_SwitchC::
	lockall
	msgbox AquaHideout_1F_Text_LanternSwitch, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, AquaHideout_1F_EventScript_SwitchLeave
	playse SE_SWITCH
	call AquaHideout_1F_EventScript_Toggle1
	call AquaHideout_1F_EventScript_Toggle3
	goto AquaHideout_1F_EventScript_SwitchDone

@ The night nurse's switch by the gate: puts every lantern out.
AquaHideout_1F_EventScript_SwitchMaster::
	lockall
	msgbox AquaHideout_1F_Text_MasterSwitch, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, AquaHideout_1F_EventScript_SwitchLeave
	playse SE_SWITCH
	setvar VAR_TEMP_2, 0
	setvar VAR_TEMP_3, 0
	setvar VAR_TEMP_4, 0
	call AquaHideout_1F_EventScript_Turn1
	call AquaHideout_1F_EventScript_Turn2
	call AquaHideout_1F_EventScript_Turn3
	goto AquaHideout_1F_EventScript_SwitchDone

AquaHideout_1F_EventScript_SwitchDone::
	call AquaHideout_1F_EventScript_DrawLanterns
	special DrawWholeMapView
	releaseall
	end

AquaHideout_1F_EventScript_SwitchLeave::
	releaseall
	end

AquaHideout_1F_Text_LanternSwitch:
	.string "A lantern switch. The wires run to\n"
	.string "more than one lamp in the ward.\p"
	.string "Flip it?$"

AquaHideout_1F_Text_MasterSwitch:
	.string "The night nurse's switch.\p"
	.string "Put every lantern out?$"

AquaHideout_1F_Text_WatchSpotted:
	.string "ACOLYTE: Mmh… That light…\p"
	.string "You! Nobody walks the SLUMBER WARD\n"
	.string "while we keep the night!$"

AquaHideout_1F_Text_WatchBumped:
	.string "ACOLYTE: Zzz… zz… Huh?!\p"
	.string "Did you just wake me up?$"

AquaHideout_1F_Text_WatchDefeat:
	.string "So bright… I can't keep up…$"

AquaHideout_1F_Text_WatchBeaten:
	.string "ACOLYTE: The sleepers didn't stir.\n"
	.string "Go on, but walk softly.$"
