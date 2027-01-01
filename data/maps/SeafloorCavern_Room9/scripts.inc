SeafloorCavern_Room9_MapScripts::
	map_script MAP_SCRIPT_ON_RESUME, SeafloorCavern_Room9_OnResume
	map_script MAP_SCRIPT_ON_TRANSITION, SeafloorCavern_Room9_OnTransition
	.byte 0

@ Dreamwake: if the player stood with Vigilion in the Dreaming Hollow,
@ Somnyx retreats here once Circadra calms it, and can be caught at Lv70
@ after the Elite Four. It still uses Kyogre's overworld sprite.
SeafloorCavern_Room9_OnResume:
	call_if_set FLAG_SYS_CTRL_OBJ_DELETE, SeafloorCavern_Room9_EventScript_TryRemoveSomnyx
	end

SeafloorCavern_Room9_EventScript_TryRemoveSomnyx::
	specialvar VAR_RESULT, GetBattleOutcome
	goto_if_ne VAR_RESULT, B_OUTCOME_CAUGHT, Common_EventScript_NopReturn
	removeobject LOCALID_SEAFLOOR_CAVERN_KYOGRE
	return

SeafloorCavern_Room9_OnTransition:
	call SeafloorCavern_Room9_EventScript_TryShowSomnyx
	end

SeafloorCavern_Room9_EventScript_TryShowSomnyx::
	goto_if_unset FLAG_SYS_GAME_CLEAR, Common_EventScript_NopReturn
	goto_if_ne VAR_DREAMWAKE_LEGEND_CHOICE, DREAMWAKE_CHOICE_VIGILION, Common_EventScript_NopReturn
	goto_if_set FLAG_CAUGHT_OTHER_LEGENDARY, Common_EventScript_NopReturn
	clearflag FLAG_HIDE_SEAFLOOR_CAVERN_ROOM_9_KYOGRE
	setvar VAR_TEMP_1, 1
	return

SeafloorCavern_Room9_EventScript_Somnyx::
	lockall
	applymovement LOCALID_PLAYER, Common_Movement_WalkInPlaceFasterUp
	waitmovement 0
	waitse
	playmoncry SPECIES_SOMNYX, CRY_MODE_ENCOUNTER
	delay 40
	waitmoncry
	setvar VAR_LAST_TALKED, LOCALID_SEAFLOOR_CAVERN_KYOGRE
	setwildbattle SPECIES_SOMNYX, 70
	setflag FLAG_SYS_CTRL_OBJ_DELETE
	special BattleSetup_StartLegendaryBattle
	clearflag FLAG_SYS_CTRL_OBJ_DELETE
	setvar VAR_TEMP_1, 0
	specialvar VAR_RESULT, GetBattleOutcome
	goto_if_eq VAR_RESULT, B_OUTCOME_CAUGHT, SeafloorCavern_Room9_EventScript_CaughtSomnyx
	@ Fainted or ran: it leaves for now and is back next time you come in.
	setvar VAR_0x8004, SPECIES_SOMNYX
	goto Common_EventScript_LegendaryFlewAway
	end

SeafloorCavern_Room9_EventScript_CaughtSomnyx::
	setflag FLAG_CAUGHT_OTHER_LEGENDARY
	releaseall
	end

SeafloorCavern_Room9_EventScript_ArchieAwakenKyogre::
	lockall
	setvar VAR_0x8004, LOCALID_SEAFLOOR_CAVERN_ARCHIE
	setvar VAR_0x8005, LOCALID_SEAFLOOR_CAVERN_MAXIE
	setvar VAR_0x8006, LOCALID_SEAFLOOR_CAVERN_GRUNT_1
	setvar VAR_0x8007, LOCALID_SEAFLOOR_CAVERN_GRUNT_2
	applymovement LOCALID_PLAYER, Common_Movement_WalkInPlaceFasterUp
	waitmovement 0
	applymovement LOCALID_PLAYER, SeafloorCavern_Room9_Movement_Delay32
	waitmovement 0
	playbgm MUS_ENCOUNTER_AQUA, FALSE
	msgbox SeafloorCavern_Room9_Text_ArchieHoldItRightThere, MSGBOX_DEFAULT
	closemessage
	addobject VAR_0x8004
	applymovement LOCALID_PLAYER, Common_Movement_WalkInPlaceFasterLeft
	waitmovement 0
	applymovement VAR_0x8004, SeafloorCavern_Room9_Movement_ArchieApproachPlayer
	waitmovement 0
	msgbox SeafloorCavern_Room9_Text_ArchieSoItWasYou, MSGBOX_DEFAULT
	applymovement VAR_0x8004, Common_Movement_WalkInPlaceFasterUp
	waitmovement 0
	msgbox SeafloorCavern_Room9_Text_ArchieBeholdKyogre, MSGBOX_DEFAULT
	applymovement VAR_0x8004, Common_Movement_FacePlayer
	waitmovement 0
	msgbox SeafloorCavern_Room9_Text_ArchieYouMustDisappear, MSGBOX_DEFAULT
	trainerbattle_no_intro TRAINER_ARCHIE, SeafloorCavern_Room9_Text_ArchieDefeat
	msgbox SeafloorCavern_Room9_Text_ArchieWithThisRedOrb, MSGBOX_DEFAULT
	setweather WEATHER_NONE
	doweather
	special Script_FadeOutMapMusic
	msgbox SeafloorCavern_Room9_Text_RedOrbShinesByItself, MSGBOX_DEFAULT
	special WaitWeather
	setvar VAR_RESULT, 1
	playse SE_M_DETECT
	dofieldeffectsparkle 16, 42, 0
	waitfieldeffect FLDEFF_SPARKLE
	closemessage
	setvar VAR_RESULT, 0
	playfanfare MUS_AWAKEN_LEGEND
	playse SE_ORB
	special DoOrbEffect
	applymovement VAR_0x8004, Common_Movement_WalkInPlaceFasterUp
	applymovement LOCALID_PLAYER, Common_Movement_WalkInPlaceFasterUp
	waitmovement 0
	delay 150
	removeobject LOCALID_SEAFLOOR_CAVERN_KYOGRE_SLEEPING
	addobject LOCALID_SEAFLOOR_CAVERN_KYOGRE
	waitstate
	delay 60
	applymovement LOCALID_SEAFLOOR_CAVERN_KYOGRE, SeafloorCavern_Room9_Movement_KyogreApproach
	waitmovement 0
	special FadeOutOrbEffect
	setvar VAR_0x8004, 1  @ vertical pan
	setvar VAR_0x8005, 1  @ horizontal pan
	setvar VAR_0x8006, 8  @ num shakes
	setvar VAR_0x8007, 5  @ shake delay
	special ShakeCamera
	waitstate
	applymovement LOCALID_SEAFLOOR_CAVERN_KYOGRE, SeafloorCavern_Room9_Movement_KyogreExit
	waitmovement 0
	removeobject LOCALID_SEAFLOOR_CAVERN_KYOGRE
	delay 4
	setvar VAR_0x8004, 2  @ vertical pan
	setvar VAR_0x8005, 2  @ horizontal pan
	setvar VAR_0x8006, 8  @ num shakes
	setvar VAR_0x8007, 5  @ shake delay
	special ShakeCamera
	waitstate
	delay 30
	setvar VAR_0x8004, LOCALID_SEAFLOOR_CAVERN_ARCHIE
	setvar VAR_0x8005, LOCALID_SEAFLOOR_CAVERN_MAXIE
	setvar VAR_0x8006, LOCALID_SEAFLOOR_CAVERN_GRUNT_1
	setvar VAR_0x8007, LOCALID_SEAFLOOR_CAVERN_GRUNT_2
	msgbox SeafloorCavern_Room9_Text_ArchieWhereDidKyogreGo, MSGBOX_DEFAULT
	playse SE_PC_LOGIN
	applymovement LOCALID_PLAYER, Common_Movement_WalkInPlaceFasterLeft
	waitmovement 0
	msgbox SeafloorCavern_Room9_Text_ArchieAMessageFromOutside, MSGBOX_DEFAULT
	closemessage
	applymovement VAR_0x8004, SeafloorCavern_Room9_Movement_ArchieListenMessage
	waitmovement 0
	msgbox SeafloorCavern_Room9_Text_ArchieWhatRainingTooHard, MSGBOX_DEFAULT
	closemessage
	playse SE_PC_OFF
	delay 20
	applymovement VAR_0x8004, Common_Movement_WalkInPlaceFasterDown
	waitmovement 0
	msgbox SeafloorCavern_Room9_Text_ArchieWhyDidKyogreDisappear, MSGBOX_DEFAULT
	closemessage
	addobject VAR_0x8005
	addobject VAR_0x8006
	addobject VAR_0x8007
	applymovement VAR_0x8007, SeafloorCavern_Room9_Movement_MagmaGruntArrive
	applymovement VAR_0x8006, SeafloorCavern_Room9_Movement_MagmaGruntArrive
	applymovement VAR_0x8005, SeafloorCavern_Room9_Movement_MaxieArrive
	waitmovement 0
	applymovement VAR_0x8004, Common_Movement_WalkInPlaceFasterLeft
	waitmovement 0
	msgbox SeafloorCavern_Room9_Text_MaxieWhatHaveYouWrought, MSGBOX_DEFAULT
	playse SE_PIN
	applymovement VAR_0x8004, Common_Movement_ExclamationMark
	waitmovement 0
	applymovement VAR_0x8004, Common_Movement_Delay48
	waitmovement 0
	msgbox SeafloorCavern_Room9_Text_ArchieDontGetAllHighAndMighty, MSGBOX_DEFAULT
	msgbox SeafloorCavern_Room9_Text_MaxieWeDontHaveTimeToArgue, MSGBOX_DEFAULT
	closemessage
	applymovement VAR_0x8005, SeafloorCavern_Room9_Movement_MaxieExit
	applymovement VAR_0x8004, SeafloorCavern_Room9_Movement_ArchieExit
	waitmovement 0
	msgbox SeafloorCavern_Room9_Text_MaxieComeOnPlayer, MSGBOX_DEFAULT
	setvar VAR_ROUTE128_STATE, 1
	setvar VAR_SOOTOPOLIS_CITY_STATE, 1
	clearflag FLAG_HIDE_SOOTOPOLIS_CITY_STEVEN
	clearflag FLAG_HIDE_SOOTOPOLIS_CITY_ARCHIE
	clearflag FLAG_HIDE_SOOTOPOLIS_CITY_MAXIE
	clearflag FLAG_HIDE_SOOTOPOLIS_CITY_RESIDENTS
	clearflag FLAG_HIDE_SOOTOPOLIS_CITY_GROUDON
	clearflag FLAG_HIDE_SOOTOPOLIS_CITY_KYOGRE
	setflag FLAG_HIDE_SOOTOPOLIS_CITY_MAN_1
	setflag FLAG_LEGENDARIES_IN_SOOTOPOLIS
	clearflag FLAG_HIDE_ROUTE_128_ARCHIE
	clearflag FLAG_HIDE_ROUTE_128_MAXIE
	setflag FLAG_SYS_WEATHER_CTRL
	setflag FLAG_KYOGRE_ESCAPED_SEAFLOOR_CAVERN
	setflag FLAG_HIDE_MOSSDEEP_CITY_STEVENS_HOUSE_STEVEN
	setvar VAR_STEVENS_HOUSE_STATE, 2
	setvar VAR_SEAFLOOR_CAVERN_STATE, 1
	setflag FLAG_HIDE_SEAFLOOR_CAVERN_ROOM_9_ARCHIE
	setflag FLAG_HIDE_SEAFLOOR_CAVERN_ROOM_9_MAXIE
	setflag FLAG_HIDE_SEAFLOOR_CAVERN_ROOM_9_MAGMA_GRUNTS
	setflag FLAG_HIDE_SEAFLOOR_CAVERN_ROOM_9_KYOGRE
	setflag FLAG_HIDE_SEAFLOOR_CAVERN_AQUA_GRUNTS
	setflag FLAG_HIDE_MAP_NAME_POPUP
	warp MAP_ROUTE128, 38, 22
	waitstate
	releaseall
	end

SeafloorCavern_Room9_Movement_ArchieApproachPlayer:
	walk_right
	walk_right
	walk_right
	walk_right
	walk_right
	walk_right
	walk_right
	step_end

SeafloorCavern_Room9_Movement_Unused1:
	walk_left
	walk_left
	step_end

SeafloorCavern_Room9_Movement_ArchieListenMessage:
	walk_left
	delay_16
	step_end

SeafloorCavern_Room9_Movement_Unused2:
	walk_right
	step_end

SeafloorCavern_Room9_Movement_ArchieExit:
	face_up
	lock_facing_direction
	walk_down
	unlock_facing_direction
	walk_in_place_faster_right
	step_end

SeafloorCavern_Room9_Movement_KyogreApproach:
	delay_16
	delay_16
	walk_slow_down
	delay_16
	delay_16
	delay_16
	walk_slow_down
	delay_16
	delay_16
	delay_16
	step_end

SeafloorCavern_Room9_Movement_KyogreExit:
	slide_up
	slide_up
	step_end

SeafloorCavern_Room9_Movement_MaxieArrive:
	walk_fast_right
	walk_fast_right
	walk_fast_right
	walk_fast_right
	walk_fast_right
	step_end

SeafloorCavern_Room9_Movement_MaxieExit:
	walk_right
	walk_right
	step_end

SeafloorCavern_Room9_Movement_MagmaGruntArrive:
	walk_fast_right
	walk_fast_right
	walk_fast_right
	walk_fast_right
	step_end

SeafloorCavern_Room9_Movement_Delay32:
	delay_16
	delay_16
	step_end

SeafloorCavern_Room9_Text_ArchieHoldItRightThere:
	.string "LETHE: Shh. Stay right there, little\n"
	.string "one.$"

SeafloorCavern_Room9_Text_ArchieSoItWasYou:
	.string "LETHE: Ah… So it was you, after all.$"

SeafloorCavern_Room9_Text_ArchieBeholdKyogre:
	.string "LETHE: Look.\p"
	.string "Stars beneath the sea… Every one of\n"
	.string "them is someone's dream.\p"
	.string "And there, sleeping among them, the\n"
	.string "ancient POKéMON SOMNYX.\p"
	.string "The whale who swims through a sea of\n"
	.string "dreams… I have waited ten long years\l"
	.string "for this night.$"

SeafloorCavern_Room9_Text_ArchieYouMustDisappear:
	.string "LETHE: It surprises me that you\n"
	.string "followed me all the way down here.\p"
	.string "But it's over now.\p"
	.string "For everyone's sake, it's time for\n"
	.string "you to sleep.$"

SeafloorCavern_Room9_Text_ArchieDefeat:
	.string "Oh… I lost to a child…$"

SeafloorCavern_Room9_Text_ArchieWithThisRedOrb:
	.string "LETHE: Well done…\p"
	.string "You truly are gifted. I can see that\n"
	.string "now.\p"
	.string "But I have this with me.\p"
	.string "With the DREAM PEARL, I can wake\n"
	.string "SOMNYX…$"

SeafloorCavern_Room9_Text_RedOrbShinesByItself:
	.string "The DREAM PEARL suddenly began to\n"
	.string "glow on its own!$"

SeafloorCavern_Room9_Text_ArchieWhereDidKyogreGo:
	.string "LETHE: What?!\p"
	.string "I didn't do anything. Why did the\n"
	.string "DREAM PEARL…\p"
	.string "Where did SOMNYX go?$"

SeafloorCavern_Room9_Text_ArchieAMessageFromOutside:
	.string "LETHE: Hm? A message from the\n"
	.string "acolytes outside…$"

SeafloorCavern_Room9_Text_ArchieWhatRainingTooHard:
	.string "LETHE: Yes, my dear? What is it?\p"
	.string "Hm… Twilight is falling over the\n"
	.string "coast, and people are falling asleep?\p"
	.string "Good… That is what we wanted. That\n"
	.string "is why we woke SOMNYX, so all of\l"
	.string "NOCTARA could rest.\p"
	.string "What?!\p"
	.string "They're falling asleep where they\n"
	.string "stand? On the docks… in the\l"
	.string "streets… even the children? And\l"
	.string "they won't wake?\p"
	.string "That can't be… That isn't peace…\p"
	.string "Stay with them. Keep them warm. I'm\n"
	.string "coming.$"

SeafloorCavern_Room9_Text_ArchieWhyDidKyogreDisappear:
	.string "LETHE: Something is wrong…\p"
	.string "The DREAM PEARL was supposed to\n"
	.string "wake SOMNYX and guide it gently…\p"
	.string "But… why? Why did SOMNYX leave?\p"
	.string "Why?!$"

SeafloorCavern_Room9_Text_MaxieWhatHaveYouWrought:
	.string "DAWSON: What have you done?\p"
	.string "LETHE… You've finally woken\n"
	.string "SOMNYX, haven't you?\p"
	.string "What happens if this twilight never\n"
	.string "lifts? Who will run the hospitals?\l"
	.string "Who will wake the sleepers?\p"
	.string "Half of NOCTARA is already asleep on\n"
	.string "its feet…$"

SeafloorCavern_Room9_Text_ArchieDontGetAllHighAndMighty:
	.string "LETHE: Don't you lecture me,\n"
	.string "DAWSON!\p"
	.string "Wasn't it you who set VIGILION\n"
	.string "loose, burning the nights away?\p"
	.string "As long as I have the DREAM PEARL,\n"
	.string "I can calm SOMNYX…\p"
	.string "I should be able to…$"

SeafloorCavern_Room9_Text_MaxieWeDontHaveTimeToArgue:
	.string "DAWSON: We don't have time to argue\n"
	.string "about this!\p"
	.string "Go outside and see for yourself!\p"
	.string "See if what you've done is the world\n"
	.string "either of us wanted!$"

SeafloorCavern_Room9_Text_MaxieComeOnPlayer:
	.string "DAWSON: {PLAYER}, come on, you\n"
	.string "have to get out of here, too!$"
