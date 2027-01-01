AquaHideout_1F_MapScripts::
	map_script MAP_SCRIPT_ON_TRANSITION, AquaHideout_1F_OnTransition
	.byte 0

@ Dreamwake: after the Elite Four, Lethe reopens the Sanctuary as a real sleep clinic.
@ She sits beside her daughter WILLA, whose dream opens with the Lucid Lens (rift at 11,9).
AquaHideout_1F_OnTransition:
	call_if_set FLAG_SYS_GAME_CLEAR, AquaHideout_1F_EventScript_ShowClinic
	call_if_unset FLAG_SYS_GAME_CLEAR, AquaHideout_1F_EventScript_HideClinic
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
	.string "The MATRON isn't here. She's on her\n"
	.string "way to MT. PYRE on ROUTE 122.\p"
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
	.string "way to SLATEPORT CITY.\p"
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
