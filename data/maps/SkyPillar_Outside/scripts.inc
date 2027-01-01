SkyPillar_Outside_MapScripts::
	map_script MAP_SCRIPT_ON_TRANSITION, SkyPillar_Outside_OnTransition
	map_script MAP_SCRIPT_ON_LOAD, SkyPillar_Outside_OnLoad
	map_script MAP_SCRIPT_ON_FRAME_TABLE, SkyPillar_Outside_OnFrame
	.byte 0

SkyPillar_Outside_OnTransition:
	call SkyPillar_Outside_EventScript_HideFactionLeaders
	call_if_eq VAR_SOOTOPOLIS_CITY_STATE, 3, SkyPillar_Outside_EventScript_HideMapNamePopup
	call_if_ge VAR_SOOTOPOLIS_CITY_STATE, 4, SkyPillar_Outside_EventScript_CheckSetAbnormalWeather
	end

SkyPillar_Outside_EventScript_HideMapNamePopup::
	setflag FLAG_HIDE_MAP_NAME_POPUP
	return

SkyPillar_Outside_EventScript_CheckSetAbnormalWeather::
	call_if_set FLAG_SYS_WEATHER_CTRL, Common_EventScript_SetAbnormalWeather
	return

@ Dreamwake: the Sundial Spire door stays sealed until the player unlocks
@ it with the Sundial Key and beats the faction holding it.
SkyPillar_Outside_OnLoad:
	call_if_set FLAG_SPIRE_DOOR_OPENED, SkyPillar_Outside_EventScript_OpenDoor
	end

SkyPillar_Outside_EventScript_HideFactionLeaders::
	setflag FLAG_TEMP_12
	setflag FLAG_TEMP_13
	setflag FLAG_TEMP_14
	setflag FLAG_TEMP_15
	return

SkyPillar_Outside_EventScript_OpenDoor::
	setmetatile 14, 4, METATILE_Pacifidlog_SkyPillar_DoorOpen_Top, FALSE
	setmetatile 14, 5, METATILE_Pacifidlog_SkyPillar_DoorOpen_Bottom, FALSE
	return

SkyPillar_Outside_OnFrame:
	map_script_2 VAR_SOOTOPOLIS_CITY_STATE, 3, SkyPillar_Outside_EventScript_WallaceScene
	.2byte 0

SkyPillar_Outside_EventScript_WallaceScene::
	lockall
	applymovement LOCALID_SKY_PILLAR_WALLACE, SkyPillar_Outside_Movement_WallaceApproachPlayer
	waitmovement 0
	applymovement LOCALID_PLAYER, Common_Movement_WalkInPlaceFasterLeft
	waitmovement 0
	msgbox SkyPillar_Outside_Text_OpenedDoorToSkyPillar, MSGBOX_DEFAULT
	closemessage
	delay 30
	setvar VAR_0x8004, 1  @ vertical pan
	setvar VAR_0x8005, 1  @ horizontal pan
	setvar VAR_0x8006, 8  @ num shakes
	setvar VAR_0x8007, 3  @ shake delay
	special ShakeCamera
	waitstate
	delay 40
	msgbox SkyPillar_Outside_Text_EarthquakeNotMomentToWaste, MSGBOX_DEFAULT
	closemessage
	applymovement LOCALID_PLAYER, SkyPillar_Outside_Movement_PlayerClimbSkyPillar
	applymovement LOCALID_SKY_PILLAR_WALLACE, SkyPillar_Outside_Movement_WallaceClimbSkyPillar
	waitmovement 0
	setvar VAR_0x8004, 1   @ vertical pan
	setvar VAR_0x8005, 3   @ horizontal pan
	setvar VAR_0x8006, 20  @ num shakes
	setvar VAR_0x8007, 5   @ shake delay
	special ShakeCamera
	waitstate
	delay 20
	applymovement LOCALID_SKY_PILLAR_WALLACE, Common_Movement_WalkInPlaceFasterLeft
	waitmovement 0
	delay 10
	applymovement LOCALID_SKY_PILLAR_WALLACE, Common_Movement_WalkInPlaceFasterRight
	waitmovement 0
	delay 20
	applymovement LOCALID_SKY_PILLAR_WALLACE, Common_Movement_WalkInPlaceFasterDown
	waitmovement 0
	delay 30
	msgbox SkyPillar_Outside_Text_SituationGettingWorse, MSGBOX_DEFAULT
	closemessage
	setflag FLAG_SYS_WEATHER_CTRL
	setweather WEATHER_ABNORMAL
	doweather
	special WaitWeather
	delay 30
	msgbox SkyPillar_Outside_Text_GotToGoBackForSootopolis, MSGBOX_DEFAULT
	closemessage
	playse SE_EXIT
	fadescreenswapbuffers FADE_TO_BLACK
	clearflag FLAG_HIDE_MAP_NAME_POPUP
	setvar VAR_SOOTOPOLIS_CITY_STATE, 4
	removeobject LOCALID_SKY_PILLAR_WALLACE
	clearflag FLAG_HIDE_SOOTOPOLIS_CITY_WALLACE
	fadescreenswapbuffers FADE_FROM_BLACK
	applymovement LOCALID_PLAYER, SkyPillar_Outside_Movement_PlayerToDoor
	waitmovement 0
	goto_if_unset FLAG_RECEIVED_SUNDIAL_KEY, SkyPillar_Outside_EventScript_NoKeyYet
	goto SkyPillar_Outside_EventScript_UnlockDoor
	end

SkyPillar_Outside_Movement_PlayerToDoor:
	walk_left
	face_up
	step_end

SkyPillar_Outside_EventScript_NoKeyYet::
	msgbox SkyPillar_Outside_Text_NeedSundialKey, MSGBOX_DEFAULT
	releaseall
	end

@ Interacting with the sealed door.
SkyPillar_Outside_EventScript_SpireDoor::
	lockall
	goto_if_lt VAR_SOOTOPOLIS_CITY_STATE, 4, SkyPillar_Outside_EventScript_DoorClosed
	goto_if_unset FLAG_RECEIVED_SUNDIAL_KEY, SkyPillar_Outside_EventScript_NoKeyYet
	goto SkyPillar_Outside_EventScript_UnlockDoor
	end

SkyPillar_Outside_EventScript_DoorClosed::
	msgbox SkyPillar_Outside_Text_DoorIsClosed, MSGBOX_DEFAULT
	releaseall
	end

@ The player is at the door (14, 6), facing it.
SkyPillar_Outside_EventScript_UnlockDoor::
	msgbox SkyPillar_Outside_Text_UsedSundialKey, MSGBOX_DEFAULT
	closemessage
	playse SE_UNLOCK
	waitse
	call SkyPillar_Outside_EventScript_OpenDoor
	special DrawWholeMapView
	playse SE_DOOR
	delay 30
	applymovement LOCALID_PLAYER, SkyPillar_Outside_Movement_PlayerStepBack
	waitmovement 0
	goto_if_eq VAR_DREAMWAKE_LEGEND_CHOICE, DREAMWAKE_CHOICE_VIGILION, SkyPillar_Outside_EventScript_LullabyHoldSpire
	goto SkyPillar_Outside_EventScript_DawnwatchHoldSpire
	end

SkyPillar_Outside_Movement_PlayerStepBack:
	lock_facing_direction
	walk_down
	unlock_facing_direction
	step_end

@ Caught Vigilion: Somnyx runs wild, so the Lullaby hold the Spire and
@ Dawson fights beside you.
SkyPillar_Outside_EventScript_LullabyHoldSpire::
	playbgm MUS_ENCOUNTER_AQUA, FALSE
	setvar VAR_0x8008, LOCALID_SPIRE_LETHE
	setvar VAR_0x8009, LOCALID_SPIRE_MORPHA
	setvar VAR_0x800A, LOCALID_SPIRE_DAWSON
	call SkyPillar_Outside_EventScript_FactionComesOut
	msgbox SkyPillar_Outside_Text_LetheHoldsSpire, MSGBOX_DEFAULT
	closemessage
	call SkyPillar_Outside_EventScript_PartnerArrives
	msgbox SkyPillar_Outside_Text_DawsonJoins, MSGBOX_DEFAULT
	closemessage
	call SkyPillar_Outside_EventScript_ChooseParty
	multi_2_vs_2 TRAINER_LETHE_SPIRE, SkyPillar_Outside_Text_LetheDefeat, TRAINER_MORPHA_SPIRE, SkyPillar_Outside_Text_MorphaDefeat, PARTNER_DAWSON
	goto_if_ne VAR_RESULT, 1, SkyPillar_Outside_EventScript_LostSpireBattle
	setvar VAR_0x8008, LOCALID_SPIRE_LETHE
	setvar VAR_0x8009, LOCALID_SPIRE_MORPHA
	setvar VAR_0x800A, LOCALID_SPIRE_DAWSON
	msgbox SkyPillar_Outside_Text_LetheAfter, MSGBOX_DEFAULT
	closemessage
	call SkyPillar_Outside_EventScript_FactionLeaves
	msgbox SkyPillar_Outside_Text_DawsonAfter, MSGBOX_DEFAULT
	goto SkyPillar_Outside_EventScript_SpireCleared
	end

@ Caught Somnyx: Vigilion runs wild, so the Dawnwatch hold the Spire and
@ Lethe fights beside you.
SkyPillar_Outside_EventScript_DawnwatchHoldSpire::
	playbgm MUS_ENCOUNTER_MAGMA, FALSE
	setvar VAR_0x8008, LOCALID_SPIRE_DAWSON
	setvar VAR_0x8009, LOCALID_SPIRE_BRAM
	setvar VAR_0x800A, LOCALID_SPIRE_LETHE
	call SkyPillar_Outside_EventScript_FactionComesOut
	msgbox SkyPillar_Outside_Text_DawsonHoldsSpire, MSGBOX_DEFAULT
	closemessage
	call SkyPillar_Outside_EventScript_PartnerArrives
	msgbox SkyPillar_Outside_Text_LetheJoins, MSGBOX_DEFAULT
	closemessage
	call SkyPillar_Outside_EventScript_ChooseParty
	multi_2_vs_2 TRAINER_DAWSON_SPIRE, SkyPillar_Outside_Text_DawsonDefeat, TRAINER_BRAM_SPIRE, SkyPillar_Outside_Text_BramDefeat, PARTNER_LETHE
	goto_if_ne VAR_RESULT, 1, SkyPillar_Outside_EventScript_LostSpireBattle
	setvar VAR_0x8008, LOCALID_SPIRE_DAWSON
	setvar VAR_0x8009, LOCALID_SPIRE_BRAM
	setvar VAR_0x800A, LOCALID_SPIRE_LETHE
	msgbox SkyPillar_Outside_Text_DawsonAfter2, MSGBOX_DEFAULT
	closemessage
	call SkyPillar_Outside_EventScript_FactionLeaves
	msgbox SkyPillar_Outside_Text_LetheAfter2, MSGBOX_DEFAULT
	goto SkyPillar_Outside_EventScript_SpireCleared
	end

@ VAR_0x8008 = desperate leader, VAR_0x8009 = their admin.
@ They step out of the open door and stand either side of it.
SkyPillar_Outside_EventScript_FactionComesOut::
	addobject VAR_0x8008
	applymovement VAR_0x8008, SkyPillar_Outside_Movement_LeaderComeOut
	waitmovement 0
	addobject VAR_0x8009
	applymovement VAR_0x8009, SkyPillar_Outside_Movement_AdminComeOut
	waitmovement 0
	applymovement LOCALID_PLAYER, Common_Movement_ExclamationMark
	waitmovement 0
	return

SkyPillar_Outside_Movement_LeaderComeOut:
	walk_down
	walk_left
	face_down
	step_end

SkyPillar_Outside_Movement_AdminComeOut:
	walk_down
	walk_right
	face_down
	step_end

@ VAR_0x800A = the other leader, who comes up the path to help.
SkyPillar_Outside_EventScript_PartnerArrives::
	setobjectxyperm VAR_0x800A, 13, 11
	addobject VAR_0x800A
	applymovement VAR_0x800A, SkyPillar_Outside_Movement_PartnerArrive
	applymovement LOCALID_PLAYER, SkyPillar_Outside_Movement_PlayerLookLeft
	waitmovement 0
	return

SkyPillar_Outside_Movement_PartnerArrive:
	walk_fast_up
	walk_fast_up
	walk_fast_up
	walk_fast_up
	face_right
	step_end

SkyPillar_Outside_Movement_PlayerLookLeft:
	delay_16
	delay_16
	face_left
	step_end

SkyPillar_Outside_EventScript_ChooseParty::
	special SavePlayerParty
	fadescreen FADE_TO_BLACK
	choosepartyforbattle 3
	goto_if_ne VAR_RESULT, 0, Common_EventScript_NopReturn
	special LoadPlayerParty
	msgbox SkyPillar_Outside_Text_PickThree, MSGBOX_DEFAULT
	closemessage
	goto SkyPillar_Outside_EventScript_ChooseParty
	end

SkyPillar_Outside_EventScript_LostSpireBattle::
	fadescreen FADE_TO_BLACK
	special SetCB2WhiteOut
	waitstate
	end

SkyPillar_Outside_EventScript_FactionLeaves::
	fadescreen FADE_TO_BLACK
	removeobject VAR_0x8008
	removeobject VAR_0x8009
	fadescreen FADE_FROM_BLACK
	applymovement VAR_0x800A, Common_Movement_FacePlayer
	applymovement LOCALID_PLAYER, SkyPillar_Outside_Movement_PlayerLookLeft
	waitmovement 0
	return

SkyPillar_Outside_EventScript_SpireCleared::
	closemessage
	fadescreen FADE_TO_BLACK
	removeobject VAR_0x800A
	fadescreen FADE_FROM_BLACK
	setflag FLAG_SPIRE_DOOR_OPENED
	fadedefaultbgm
	releaseall
	end

SkyPillar_Outside_Movement_WallaceApproachPlayer:
	walk_down
	walk_down
	walk_down
	walk_down
	walk_down
	walk_down
	walk_down
	walk_right
	walk_right
	walk_right
	step_end

SkyPillar_Outside_Movement_WallaceClimbSkyPillar:
	walk_left
	walk_left
	walk_left
	walk_up
	walk_up
	walk_up
	walk_up
	walk_right
	walk_up
	walk_up
	walk_up
	walk_up
	step_end

SkyPillar_Outside_Movement_PlayerClimbSkyPillar:
	walk_left
	walk_left
	walk_left
	walk_left
	walk_up
	walk_up
	walk_up
	walk_up
	walk_right
	walk_up
	walk_up
	walk_up
	step_end

SkyPillar_Outside_EventScript_Wallace::
	end

SkyPillar_Outside_EventScript_ClosedDoor::
	msgbox SkyPillar_Outside_Text_DoorIsClosed, MSGBOX_SIGN
	end

SkyPillar_Outside_Text_DoorIsClosed:
	.string "The door is closed.$"

SkyPillar_Outside_Text_NeedSundialKey:
	.string "The door is sealed. There's a\n"
	.string "keyhole shaped like a tiny sundial.\p"
	.string "PROFESSOR COZMO in ASHCLOCK TOWN\n"
	.string "studies the sundial legend. He might\l"
	.string "know how to make a key.$"

SkyPillar_Outside_Text_UsedSundialKey:
	.string "{PLAYER} fit the SUNDIAL KEY into the\n"
	.string "door. Its pointer turned toward the\l"
	.string "sun…$"

SkyPillar_Outside_Text_PickThree:
	.string "Choose three POKéMON to battle with.$"

SkyPillar_Outside_Text_LetheHoldsSpire:
	.string "LETHE: So the key turned for you.\p"
	.string "You chose VIGILION, and now SOMNYX\n"
	.string "sings all of NOCTARA to sleep.\p"
	.string "And you came to wake that serpent\n"
	.string "and take this gentle night away?\p"
	.string "No. The LULLABY hold this SPIRE.\n"
	.string "Nobody climbs it while I stand here.$"

SkyPillar_Outside_Text_DawsonJoins:
	.string "DAWSON: LETHE! Stand down!\p"
	.string "…{PLAYER}. I saw what VIGILION did to\n"
	.string "the city. Day without end, people\l"
	.string "who can't even close their eyes.\p"
	.string "The DAWNWATCH were wrong about this.\n"
	.string "So were the LULLABY.\p"
	.string "Let me fight beside you. Then go and\n"
	.string "find CIRCADRA.$"

SkyPillar_Outside_Text_LetheDefeat:
	.string "Then let it be your dawn…$"

SkyPillar_Outside_Text_MorphaDefeat:
	.string "Maybe… I wanted you to win.$"

SkyPillar_Outside_Text_LetheAfter:
	.string "LETHE: I only wanted no one to wake\n"
	.string "up alone ever again…\p"
	.string "If CIRCADRA can truly set night and\n"
	.string "day right… then go.$"

SkyPillar_Outside_Text_DawsonAfter:
	.string "DAWSON: The way is clear.\p"
	.string "I'll keep watch down here.\n"
	.string "I'm good at that, at least.\p"
	.string "CIRCADRA is waiting at the top.\n"
	.string "Go, {PLAYER}!$"

SkyPillar_Outside_Text_DawsonHoldsSpire:
	.string "DAWSON: So the key turned for you.\p"
	.string "You chose SOMNYX, and now VIGILION\n"
	.string "keeps NOCTARA awake. As it should be!\p"
	.string "And you came to wake that serpent\n"
	.string "and bring the night back?\p"
	.string "No. The DAWNWATCH hold this SPIRE.\n"
	.string "Nobody climbs it on my watch.$"

SkyPillar_Outside_Text_LetheJoins:
	.string "LETHE: DAWSON, enough!\p"
	.string "…{PLAYER}. I saw what SOMNYX did. A\n"
	.string "whole city asleep, and nobody chose\l"
	.string "that rest. Not one of them.\p"
	.string "That isn't care. The LULLABY were\n"
	.string "wrong. So are the DAWNWATCH.\p"
	.string "Let me fight beside you. Then go and\n"
	.string "find CIRCADRA.$"

SkyPillar_Outside_Text_DawsonDefeat:
	.string "Even a sun has to set, I suppose…$"

SkyPillar_Outside_Text_BramDefeat:
	.string "Shift's over, then.$"

SkyPillar_Outside_Text_DawsonAfter2:
	.string "DAWSON: I built a grid so nobody would\n"
	.string "ever sit in the dark again…\p"
	.string "If CIRCADRA can truly set night and\n"
	.string "day right… then go.$"

SkyPillar_Outside_Text_LetheAfter2:
	.string "LETHE: The way is clear.\p"
	.string "I'll stay down here and keep watch.\n"
	.string "I've had a lot of practice.\p"
	.string "CIRCADRA is waiting at the top.\n"
	.string "Go, {PLAYER}!$"

SkyPillar_Outside_Text_OpenedDoorToSkyPillar:
	.string "WALLACE: Oh, my, I'm terribly sorry!\p"
	.string "In my haste, I didn't notice that\n"
	.string "I'd left you behind!\p"
	.string "This is the SUNDIAL SPIRE, on the\n"
	.string "lower shoulder of MOUNT GNOMON.\p"
	.string "The summit above needs eight BADGES,\n"
	.string "but this door needs something else.\p"
	.string "It has been sealed for centuries.\p"
	.string "The legend says only a SUNDIAL KEY,\n"
	.string "carved from GNOMON stone, opens it.\p"
	.string "{PLAYER}{KUN}, let's get up to the door!$"

SkyPillar_Outside_Text_EarthquakeNotMomentToWaste:
	.string "WALLACE: It's an earthquake!\p"
	.string "There's not a moment to waste!\n"
	.string "We've got to hurry!$"

SkyPillar_Outside_Text_SituationGettingWorse:
	.string "WALLACE: Hmm…\n"
	.string "The situation is getting worse…$"

SkyPillar_Outside_Text_GotToGoBackForSootopolis:
	.string "WALLACE: This isn't good…\p"
	.string "The weather distortion is spreading\n"
	.string "even here…\p"
	.string "{PLAYER}{KUN}.\p"
	.string "CIRCADRA should be at the very top\n"
	.string "of the SPIRE.\p"
	.string "I'm worried about CALDERA MIRROR.\n"
	.string "I've got to go back.\p"
	.string "Everything is in your hands now.\n"
	.string "Don't fail us!$"
