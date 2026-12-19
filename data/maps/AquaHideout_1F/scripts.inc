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
	release
	end

AquaHideout_1F_EventScript_LetheAsksForHelp::
	msgbox AquaHideout_1F_Text_LetheMorningCame, MSGBOX_DEFAULT
	release
	end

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

AquaHideout_1F_Text_LetheClinic:
	.string "LETHE: Welcome to the SANCTUARY.\n"
	.string "It's a sleep clinic now, a real one.\p"
	.string "This is my daughter, WILLA. She has\n"
	.string "slept for ten years.\p"
	.string "DR. SORREL says the Long Sleep can't\n"
	.string "lift while night and day are broken.$"

AquaHideout_1F_Text_LetheMorningCame:
	.string "LETHE: You set night and day right\n"
	.string "again. The others are waking, one by\l"
	.string "one… but not WILLA.\p"
	.string "I think she's lost somewhere she\n"
	.string "can't find her way back from.\p"
	.string "That strange lens of yours…\n"
	.string "Could you look for her? Please.$"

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

