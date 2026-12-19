AquaHideout_1F_MapScripts::
	.byte 0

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

