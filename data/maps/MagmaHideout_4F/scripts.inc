MagmaHideout_4F_MapScripts::
	map_script MAP_SCRIPT_ON_RESUME, MagmaHideout_4F_OnResume
	map_script MAP_SCRIPT_ON_LOAD, MagmaHideout_4F_OnLoad
	map_script MAP_SCRIPT_ON_TRANSITION, MagmaHideout_4F_OnTransition
	.byte 0

@ Dreamwake: if the player stood with Somnyx in the Dreaming Hollow,
@ Vigilion retreats here to the Dawnwatch Vault once Circadra calms it,
@ and can be caught at Lv70 after the Elite Four. It still uses Groudon's
@ overworld sprite.
MagmaHideout_4F_OnResume:
	call_if_set FLAG_SYS_CTRL_OBJ_DELETE, MagmaHideout_4F_EventScript_TryRemoveVigilion
	end

MagmaHideout_4F_EventScript_TryRemoveVigilion::
	specialvar VAR_RESULT, GetBattleOutcome
	goto_if_ne VAR_RESULT, B_OUTCOME_CAUGHT, Common_EventScript_NopReturn
	removeobject LOCALID_MAGMA_HIDEOUT_4F_GROUDON
	return

MagmaHideout_4F_OnTransition:
	call MagmaHideout_4F_EventScript_TryShowVigilion
	end

MagmaHideout_4F_EventScript_TryShowVigilion::
	goto_if_unset FLAG_SYS_GAME_CLEAR, Common_EventScript_NopReturn
	goto_if_ne VAR_DREAMWAKE_LEGEND_CHOICE, DREAMWAKE_CHOICE_SOMNYX, Common_EventScript_NopReturn
	goto_if_set FLAG_CAUGHT_OTHER_LEGENDARY, Common_EventScript_NopReturn
	clearflag FLAG_HIDE_MAGMA_HIDEOUT_4F_GROUDON
	setvar VAR_TEMP_1, 1
	return

MagmaHideout_4F_EventScript_Vigilion::
	lockall
	applymovement LOCALID_PLAYER, Common_Movement_WalkInPlaceFasterUp
	waitmovement 0
	waitse
	playmoncry SPECIES_VIGILION, CRY_MODE_ENCOUNTER
	delay 40
	waitmoncry
	setvar VAR_LAST_TALKED, LOCALID_MAGMA_HIDEOUT_4F_GROUDON
	setwildbattle SPECIES_VIGILION, 70
	setflag FLAG_SYS_CTRL_OBJ_DELETE
	special BattleSetup_StartLegendaryBattle
	clearflag FLAG_SYS_CTRL_OBJ_DELETE
	setvar VAR_TEMP_1, 0
	specialvar VAR_RESULT, GetBattleOutcome
	goto_if_eq VAR_RESULT, B_OUTCOME_CAUGHT, MagmaHideout_4F_EventScript_CaughtVigilion
	@ Fainted or ran: it leaves for now and is back next time you come in.
	setvar VAR_0x8004, SPECIES_VIGILION
	goto Common_EventScript_LegendaryFlewAway
	end

MagmaHideout_4F_EventScript_CaughtVigilion::
	setflag FLAG_CAUGHT_OTHER_LEGENDARY
	releaseall
	end

MagmaHideout_4F_EventScript_Maxie::
	lockall
	playbgm MUS_ENCOUNTER_MAGMA, FALSE
	msgbox MagmaHideout_4F_Text_MaxieAwakenGroudon, MSGBOX_DEFAULT
	closemessage
	delay 20
	setvar VAR_RESULT, 1
	playse SE_M_DETECT
	dofieldeffectsparkle 18, 42, 0
	waitfieldeffect FLDEFF_SPARKLE
	setvar VAR_RESULT, 1
	playfanfare MUS_AWAKEN_LEGEND
	playse SE_ORB
	special DoOrbEffect
	applymovement LOCALID_PLAYER, Common_Movement_WalkInPlaceFasterUp
	waitmovement 0
	delay 150
	removeobject LOCALID_MAGMA_HIDEOUT_4F_GROUDON_SLEEPING
	addobject LOCALID_MAGMA_HIDEOUT_4F_GROUDON
	waitstate
	delay 60
	applymovement LOCALID_MAGMA_HIDEOUT_4F_GROUDON, MagmaHideout_4F_Movement_GroudonApproach
	waitmovement 0
	special FadeOutOrbEffect
	setvar VAR_0x8004, 1  @ vertical pan
	setvar VAR_0x8005, 1  @ horizontal pan
	setvar VAR_0x8006, 8  @ num shakes
	setvar VAR_0x8007, 5  @ shake delay
	special ShakeCamera
	waitstate
	applymovement LOCALID_MAGMA_HIDEOUT_4F_GROUDON, MagmaHideout_4F_Movement_GroudonExit
	waitmovement 0
	removeobject LOCALID_MAGMA_HIDEOUT_4F_GROUDON
	delay 4
	setvar VAR_0x8004, 2  @ vertical pan
	setvar VAR_0x8005, 2  @ horizontal pan
	setvar VAR_0x8006, 8  @ num shakes
	setvar VAR_0x8007, 5  @ shake delay
	special ShakeCamera
	waitstate
	delay 30
	applymovement LOCALID_MAGMA_HIDEOUT_4F_MAXIE, MagmaHideout_4F_Movement_MaxieLookAround
	waitmovement 0
	msgbox MagmaHideout_4F_Text_MaxieGroudonWhatsWrong, MSGBOX_DEFAULT
	closemessage
	applymovement LOCALID_PLAYER, Common_Movement_WalkInPlaceFasterRight
	waitmovement 0
	delay 30
	applymovement LOCALID_MAGMA_HIDEOUT_4F_MAXIE, Common_Movement_FacePlayer
	waitmovement 0
	msgbox MagmaHideout_4F_Text_MaxieOhItWasYou, MSGBOX_DEFAULT
	closemessage
	trainerbattle_no_intro TRAINER_MAXIE_MAGMA_HIDEOUT, MagmaHideout_4F_Text_MaxieDefeat
	msgbox MagmaHideout_4F_Text_MaxieImGoingAfterGroudon, MSGBOX_DEFAULT
	closemessage
	clearflag FLAG_HIDE_SLATEPORT_CITY_CAPTAIN_STERN
	clearflag FLAG_HIDE_SLATEPORT_CITY_GABBY_AND_TY
	setvar VAR_SLATEPORT_CITY_STATE, 1
	setflag FLAG_GROUDON_AWAKENED_MAGMA_HIDEOUT
	setvar VAR_SLATEPORT_HARBOR_STATE, 1
	fadescreen FADE_TO_BLACK
	removeobject LOCALID_MAGMA_HIDEOUT_4F_MAXIE
	removeobject LOCALID_MAGMA_HIDEOUT_4F_GRUNT_1
	removeobject LOCALID_MAGMA_HIDEOUT_4F_GRUNT_2
	removeobject LOCALID_MAGMA_HIDEOUT_4F_GRUNT_3
	removeobject LOCALID_MAGMA_HIDEOUT_4F_TABITHA
	setflag FLAG_HIDE_MAGMA_HIDEOUT_GRUNTS
	fadescreen FADE_FROM_BLACK
	releaseall
	end

MagmaHideout_4F_Movement_GroudonApproach:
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

MagmaHideout_4F_Movement_GroudonExit:
	slide_up
	slide_up
	step_end

MagmaHideout_4F_Movement_MaxieLookAround:
	face_left
	delay_16
	face_right
	delay_16
	face_left
	delay_16
	face_right
	delay_16
	face_up
	delay_16
	delay_16
	step_end

MagmaHideout_4F_EventScript_Grunt11::
	trainerbattle_single TRAINER_GRUNT_MAGMA_HIDEOUT_11, MagmaHideout_4F_Text_Grunt11Intro, MagmaHideout_4F_Text_Grunt11Defeat
	msgbox MagmaHideout_4F_Text_Grunt11PostBattle, MSGBOX_AUTOCLOSE
	end

MagmaHideout_4F_EventScript_Grunt12::
	trainerbattle_single TRAINER_GRUNT_MAGMA_HIDEOUT_12, MagmaHideout_4F_Text_Grunt12Intro, MagmaHideout_4F_Text_Grunt12Defeat
	msgbox MagmaHideout_4F_Text_Grunt12PostBattle, MSGBOX_AUTOCLOSE
	end

MagmaHideout_4F_EventScript_Grunt13::
	trainerbattle_single TRAINER_GRUNT_MAGMA_HIDEOUT_13, MagmaHideout_4F_Text_Grunt13Intro, MagmaHideout_4F_Text_Grunt13Defeat
	msgbox MagmaHideout_4F_Text_Grunt13PostBattle, MSGBOX_AUTOCLOSE
	end

MagmaHideout_4F_EventScript_Tabitha::
	trainerbattle_single TRAINER_TABITHA_MAGMA_HIDEOUT, MagmaHideout_4F_Text_TabithaIntro, MagmaHideout_4F_Text_TabithaDefeat
	msgbox MagmaHideout_4F_Text_TabithaPostBattle, MSGBOX_AUTOCLOSE
	end

MagmaHideout_4F_Text_Grunt11Intro:
	.string "I want to see VIGILION, too, but\n"
	.string "they won't let me see even its mane…\p"
	.string "It's got me feeling really\n"
	.string "frustrated.\p"
	.string "Oh, no! I blabbed about VIGILION!$"

MagmaHideout_4F_Text_Grunt11Defeat:
	.string "I guess it's impossible to win if one\n"
	.string "doesn't have a calm mind…$"

MagmaHideout_4F_Text_Grunt11PostBattle:
	.string "I wonder if VIGILION's mane is\n"
	.string "really made of sunlight?$"

MagmaHideout_4F_Text_Grunt12Intro:
	.string "Hahaha! Soon! Very soon! The last\n"
	.string "night NOCTARA will ever have!$"

MagmaHideout_4F_Text_Grunt12Defeat:
	.string "Grrr…\n"
	.string "I've come so far, but now this?$"

MagmaHideout_4F_Text_Grunt12PostBattle:
	.string "DIRECTOR DAWSON, sir! An intruder\n"
	.string "is headed your way!$"

MagmaHideout_4F_Text_Grunt13Intro:
	.string "You're not finished yet!\n"
	.string "You're not getting by me easily!$"

MagmaHideout_4F_Text_Grunt13Defeat:
	.string "Was I that easy to knock down?$"

MagmaHideout_4F_Text_Grunt13PostBattle:
	.string "C-come on, one more match…$"

MagmaHideout_4F_Text_TabithaIntro:
	.string "Hahaha! You made it this far, so I'll\n"
	.string "tell you!\p"
	.string "That's right! Up ahead, VIGILION\n"
	.string "is sleeping!\p"
	.string "The DIRECTOR went to it just\n"
	.string "seconds ago!\p"
	.string "It's going to wake up any minute\n"
	.string "now! Hahaha!$"

MagmaHideout_4F_Text_TabithaDefeat:
	.string "Out of steam again… Hahaha…$"

MagmaHideout_4F_Text_TabithaPostBattle:
	.string "…And while you wasted time with me,\n"
	.string "the DIRECTOR should have woken\l"
	.string "VIGILION…$"

MagmaHideout_4F_Text_MaxieAwakenGroudon:
	.string "DAWSON: VIGILION…\p"
	.string "You've slept beneath this mountain\n"
	.string "for longer than anyone remembers…\p"
	.string "This DAWN EMBER is what you've\n"
	.string "been waiting for. Isn't it?\p"
	.string "The DAYBREAK ENGINE is running.\n"
	.string "Let the DAWN EMBER's light wake\l"
	.string "you!\p"
	.string "And show me… Show me a dawn that\n"
	.string "never ends!$"

MagmaHideout_4F_Text_MaxieGroudonWhatsWrong:
	.string "DAWSON: VIGILION! What's wrong?\p"
	.string "Wasn't the DAWN EMBER the key?\p"
	.string "VIGILION! Where are you going…$"

MagmaHideout_4F_Text_MaxieOhItWasYou:
	.string "DAWSON: Oh, so it was you?\p"
	.string "I've seen you clocking in uninvited\n"
	.string "here and there…\p"
	.string "I get it now! You must have\n"
	.string "sabotaged the engine!$"

MagmaHideout_4F_Text_MaxieDefeat:
	.string "How do you keep going like this?\n"
	.string "Don't you ever get tired?$"

MagmaHideout_4F_Text_MaxieImGoingAfterGroudon:
	.string "DAWSON: There has to be a reason\n"
	.string "VIGILION ran…\p"
	.string "That's what you're trying to say,\n"
	.string "isn't it?\p"
	.string "… … … … … … … … … … … …\p"
	.string "Humph… You think I didn't know\n"
	.string "that?\p"
	.string "Look outside. The sun is already\n"
	.string "refusing to set over the inland\l"
	.string "towns.\p"
	.string "With VIGILION awake, there is no\n"
	.string "more need for this VAULT.\p"
	.string "I am going after VIGILION, so this\n"
	.string "is where we part!$"

@ ---------------------------------------------------------------------------
@ Breaker-switch puzzle: three electric gates stand between the Vault's
@ entrance and the Daybreak Engine. VAR_TEMP_2..4 = breaker 1..3 flipped.
@   Gate A is open if breaker 1 is flipped.
@   Gate B is open if breaker 2 is flipped.
@   Gate C is open if an odd number of breakers are flipped.
@ Once Dawson has been beaten the grid stays off for good.
@ ---------------------------------------------------------------------------
MagmaHideout_4F_OnLoad:
	call MagmaHideout_4F_EventScript_DrawGrid
	end

MagmaHideout_4F_EventScript_DrawGrid::
	setmetatile 44, 7, METATILE_DawnwatchVault_BreakerOn, TRUE
	call_if_eq VAR_TEMP_2, 1, MagmaHideout_4F_EventScript_Panel1Off
	setmetatile 40, 16, METATILE_DawnwatchVault_BreakerOn, TRUE
	call_if_eq VAR_TEMP_3, 1, MagmaHideout_4F_EventScript_Panel2Off
	setmetatile 12, 3, METATILE_DawnwatchVault_BreakerOn, TRUE
	call_if_eq VAR_TEMP_4, 1, MagmaHideout_4F_EventScript_Panel3Off
	call MagmaHideout_4F_EventScript_EnergizeA
	call MagmaHideout_4F_EventScript_EnergizeB
	call MagmaHideout_4F_EventScript_EnergizeC
	goto_if_set FLAG_GROUDON_AWAKENED_MAGMA_HIDEOUT, MagmaHideout_4F_EventScript_AllGatesOpen
	call_if_eq VAR_TEMP_2, 1, MagmaHideout_4F_EventScript_OpenA
	call_if_eq VAR_TEMP_3, 1, MagmaHideout_4F_EventScript_OpenB
	setvar VAR_0x8004, 0
	call_if_eq VAR_TEMP_2, 1, MagmaHideout_4F_EventScript_CountBreaker
	call_if_eq VAR_TEMP_3, 1, MagmaHideout_4F_EventScript_CountBreaker
	call_if_eq VAR_TEMP_4, 1, MagmaHideout_4F_EventScript_CountBreaker
	call_if_eq VAR_0x8004, 1, MagmaHideout_4F_EventScript_OpenC
	call_if_eq VAR_0x8004, 3, MagmaHideout_4F_EventScript_OpenC
	return

MagmaHideout_4F_EventScript_AllGatesOpen::
	call MagmaHideout_4F_EventScript_OpenA
	call MagmaHideout_4F_EventScript_OpenB
	call MagmaHideout_4F_EventScript_OpenC
	return

MagmaHideout_4F_EventScript_CountBreaker::
	addvar VAR_0x8004, 1
	return

MagmaHideout_4F_EventScript_Panel1Off::
	setmetatile 44, 7, METATILE_DawnwatchVault_BreakerOff, TRUE
	return

MagmaHideout_4F_EventScript_Panel2Off::
	setmetatile 40, 16, METATILE_DawnwatchVault_BreakerOff, TRUE
	return

MagmaHideout_4F_EventScript_Panel3Off::
	setmetatile 12, 3, METATILE_DawnwatchVault_BreakerOff, TRUE
	return

MagmaHideout_4F_EventScript_EnergizeA::
	setmetatile 45, 13, METATILE_DawnwatchVault_Gate, TRUE
	setmetatile 46, 13, METATILE_DawnwatchVault_Gate, TRUE
	return

MagmaHideout_4F_EventScript_OpenA::
	setmetatile 45, 13, METATILE_DawnwatchVault_Floor, FALSE
	setmetatile 46, 13, METATILE_DawnwatchVault_Floor, FALSE
	return

MagmaHideout_4F_EventScript_EnergizeB::
	setmetatile 30, 16, METATILE_DawnwatchVault_Gate, TRUE
	setmetatile 31, 16, METATILE_DawnwatchVault_Gate, TRUE
	setmetatile 32, 16, METATILE_DawnwatchVault_Gate, TRUE
	return

MagmaHideout_4F_EventScript_OpenB::
	setmetatile 30, 16, METATILE_DawnwatchVault_Floor, FALSE
	setmetatile 31, 16, METATILE_DawnwatchVault_Floor, FALSE
	setmetatile 32, 16, METATILE_DawnwatchVault_Floor, FALSE
	return

MagmaHideout_4F_EventScript_EnergizeC::
	setmetatile 4, 14, METATILE_DawnwatchVault_Gate, TRUE
	setmetatile 5, 14, METATILE_DawnwatchVault_Gate, TRUE
	setmetatile 6, 14, METATILE_DawnwatchVault_Gate, TRUE
	return

MagmaHideout_4F_EventScript_OpenC::
	setmetatile 4, 14, METATILE_DawnwatchVault_Floor, FALSE
	setmetatile 5, 14, METATILE_DawnwatchVault_Floor, FALSE
	setmetatile 6, 14, METATILE_DawnwatchVault_Floor, FALSE
	return

MagmaHideout_4F_EventScript_Breaker1::
	lockall
	goto_if_set FLAG_GROUDON_AWAKENED_MAGMA_HIDEOUT, MagmaHideout_4F_EventScript_GridDead
	msgbox MagmaHideout_4F_Text_Breaker1, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, MagmaHideout_4F_EventScript_BreakerLeave
	goto_if_eq VAR_TEMP_2, 1, MagmaHideout_4F_EventScript_Reset1
	setvar VAR_TEMP_2, 1
	goto MagmaHideout_4F_EventScript_BreakerThrown

MagmaHideout_4F_EventScript_Reset1::
	setvar VAR_TEMP_2, 0
	goto MagmaHideout_4F_EventScript_BreakerThrown

MagmaHideout_4F_EventScript_Breaker2::
	lockall
	goto_if_set FLAG_GROUDON_AWAKENED_MAGMA_HIDEOUT, MagmaHideout_4F_EventScript_GridDead
	msgbox MagmaHideout_4F_Text_Breaker2, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, MagmaHideout_4F_EventScript_BreakerLeave
	goto_if_eq VAR_TEMP_3, 1, MagmaHideout_4F_EventScript_Reset2
	setvar VAR_TEMP_3, 1
	goto MagmaHideout_4F_EventScript_BreakerThrown

MagmaHideout_4F_EventScript_Reset2::
	setvar VAR_TEMP_3, 0
	goto MagmaHideout_4F_EventScript_BreakerThrown

MagmaHideout_4F_EventScript_Breaker3::
	lockall
	goto_if_set FLAG_GROUDON_AWAKENED_MAGMA_HIDEOUT, MagmaHideout_4F_EventScript_GridDead
	msgbox MagmaHideout_4F_Text_Breaker3, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, MagmaHideout_4F_EventScript_BreakerLeave
	goto_if_eq VAR_TEMP_4, 1, MagmaHideout_4F_EventScript_Reset3
	setvar VAR_TEMP_4, 1
	goto MagmaHideout_4F_EventScript_BreakerThrown

MagmaHideout_4F_EventScript_Reset3::
	setvar VAR_TEMP_4, 0
	goto MagmaHideout_4F_EventScript_BreakerThrown

MagmaHideout_4F_EventScript_BreakerThrown::
	playse SE_SWITCH
	call MagmaHideout_4F_EventScript_DrawGrid
	special DrawWholeMapView
	playse SE_DOOR
	msgbox MagmaHideout_4F_Text_GridHums, MSGBOX_DEFAULT
	releaseall
	end

MagmaHideout_4F_EventScript_GridDead::
	msgbox MagmaHideout_4F_Text_GridDead, MSGBOX_DEFAULT
	releaseall
	end

MagmaHideout_4F_EventScript_BreakerLeave::
	releaseall
	end

MagmaHideout_4F_Text_Breaker1:
	.string "DAWNWATCH BREAKER 1\n"
	.string "Feeds: GATE A and GATE C.\p"
	.string "Throw the switch?$"

MagmaHideout_4F_Text_Breaker2:
	.string "DAWNWATCH BREAKER 2\n"
	.string "Feeds: GATE B and GATE C.\p"
	.string "Throw the switch?$"

MagmaHideout_4F_Text_Breaker3:
	.string "DAWNWATCH BREAKER 3\n"
	.string "Feeds: GATE C only.\p"
	.string "Throw the switch?$"

MagmaHideout_4F_Text_GridHums:
	.string "Somewhere down the catwalk, the\n"
	.string "electric gates crackle and shift.$"

MagmaHideout_4F_Text_GridDead:
	.string "The DAYBREAK ENGINE's grid is off.\n"
	.string "The switch does nothing.$"
