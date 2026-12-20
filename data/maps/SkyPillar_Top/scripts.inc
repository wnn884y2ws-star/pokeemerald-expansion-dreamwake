SkyPillar_Top_MapScripts::
	map_script MAP_SCRIPT_ON_RESUME, SkyPillar_Top_OnResume
	map_script MAP_SCRIPT_ON_TRANSITION, SkyPillar_Top_OnTransition
	map_script MAP_SCRIPT_ON_WARP_INTO_MAP_TABLE, SkyPillar_Top_OnWarp
	.byte 0

SkyPillar_Top_OnResume:
	call_if_set FLAG_SYS_CTRL_OBJ_DELETE, SkyPillar_Top_EventScript_TryRemoveRayquaza
	end

SkyPillar_Top_EventScript_TryRemoveRayquaza::
	specialvar VAR_RESULT, GetBattleOutcome
	goto_if_ne VAR_RESULT, B_OUTCOME_CAUGHT, Common_EventScript_NopReturn
	removeobject VAR_LAST_TALKED
	return

SkyPillar_Top_OnTransition:
	call SkyPillar_Top_EventScript_SetCircadraFormGfx
	call Dreamwake_EventScript_SetSundialSpireLight
	call_if_lt VAR_SKY_PILLAR_STATE, 2, SkyPillar_Top_EventScript_SetCleanLayout
	call_if_ge VAR_SKY_PILLAR_STATE, 2, SkyPillar_Top_EventScript_TryShowRayquaza
	end

SkyPillar_Top_EventScript_SetCleanLayout::
	setmaplayoutindex LAYOUT_SKY_PILLAR_TOP_CLEAN
	setobjectmovementtype LOCALID_RAYQUAZA_SLEEPING, MOVEMENT_TYPE_FACE_DOWN
	return

@ Dreamwake: Circadra only comes back to the top of the Sundial Spire after
@ the Elite Four, and it stays until it's caught.
SkyPillar_Top_EventScript_TryShowRayquaza::
	goto_if_unset FLAG_SYS_GAME_CLEAR, Common_EventScript_NopReturn
	call_if_unset FLAG_DEFEATED_RAYQUAZA, SkyPillar_Top_EventScript_ShowRayquaza
	return

@ Dreamwake: the postgame Circadra shows its Day or Night Form on the
@ overworld to match the clock, the same form the battle uses.
SkyPillar_Top_EventScript_SetCircadraFormGfx::
	setvar VAR_OBJ_GFX_ID_0, OBJ_EVENT_GFX_CIRCADRA_DAY
	gettimeofday
	call_if_eq VAR_0x8000, TIME_NIGHT, SkyPillar_Top_EventScript_SetCircadraNightGfx
	return

SkyPillar_Top_EventScript_SetCircadraNightGfx::
	setvar VAR_OBJ_GFX_ID_0, OBJ_EVENT_GFX_CIRCADRA_NIGHT
	return

SkyPillar_Top_EventScript_ShowRayquaza::
	clearflag FLAG_HIDE_SKY_PILLAR_TOP_RAYQUAZA_STILL
	return

SkyPillar_Top_OnWarp:
	map_script_2 VAR_SKY_PILLAR_STATE, 0, SkyPillar_Top_EventScript_RayquazaFaceDown
	.2byte 0

SkyPillar_Top_EventScript_RayquazaFaceDown::
	turnobject LOCALID_RAYQUAZA_SLEEPING, DIR_SOUTH
	end

SkyPillar_Top_EventScript_Rayquaza::
	lockall
	call_if_unset FLAG_SAW_CIRCADRA_SPLIT, SkyPillar_Top_EventScript_ExplainCircadraSplit
	waitse
	playmoncry SPECIES_CIRCADRA, CRY_MODE_ENCOUNTER
	delay 40
	waitmoncry
	setwildbattle SPECIES_CIRCADRA_DAY, 70
	gettimeofday
	call_if_eq VAR_0x8000, TIME_NIGHT, SkyPillar_Top_EventScript_SetCircadraNight
	setflag FLAG_SYS_CTRL_OBJ_DELETE
	special BattleSetup_StartLegendaryBattle
	clearflag FLAG_SYS_CTRL_OBJ_DELETE
	specialvar VAR_RESULT, GetBattleOutcome
	goto_if_eq VAR_RESULT, B_OUTCOME_WON, SkyPillar_Top_EventScript_DefeatedRayquaza
	goto_if_eq VAR_RESULT, B_OUTCOME_RAN, SkyPillar_Top_EventScript_RanFromRayquaza
	goto_if_eq VAR_RESULT, B_OUTCOME_PLAYER_TELEPORTED, SkyPillar_Top_EventScript_RanFromRayquaza
	setflag FLAG_DEFEATED_RAYQUAZA
	delay 20
	pokenavcall SkyPillar_Top_Text_SorrelCall
	waitmessage
	delay 30
	closemessage
	releaseall
	end

@ Dreamwake: fainting Circadra doesn't lose it for good. It leaves until
@ the player comes back up the Spire, like running away does.
SkyPillar_Top_EventScript_DefeatedRayquaza::
	setvar VAR_0x8004, SPECIES_CIRCADRA
	goto SkyPillar_Top_EventScript_RanFromRayquaza2
	end

SkyPillar_Top_EventScript_RanFromRayquaza::
	setvar VAR_0x8004, SPECIES_CIRCADRA
	goto SkyPillar_Top_EventScript_RanFromRayquaza2
	end

SkyPillar_Top_EventScript_RanFromRayquaza2::
	fadescreenswapbuffers FADE_TO_BLACK
	removeobject VAR_LAST_TALKED
	fadescreenswapbuffers FADE_FROM_BLACK
	bufferspeciesname STR_VAR_1, VAR_0x8004
	msgbox gText_LegendaryFlewAway, MSGBOX_DEFAULT
	releaseall
	end

@ Dreamwake: the first time the player meets the postgame Circadra, explain
@ why it no longer looks like the Equinox ring from the Spire test.
SkyPillar_Top_EventScript_ExplainCircadraSplit::
	msgbox SkyPillar_Top_Text_CircadraSplit, MSGBOX_DEFAULT
	gettimeofday
	call_if_eq VAR_0x8000, TIME_NIGHT, SkyPillar_Top_EventScript_ExplainCircadraNight
	call_if_ne VAR_0x8000, TIME_NIGHT, SkyPillar_Top_EventScript_ExplainCircadraDay
	setflag FLAG_SAW_CIRCADRA_SPLIT
	return

SkyPillar_Top_EventScript_ExplainCircadraDay::
	msgbox SkyPillar_Top_Text_CircadraDayForm, MSGBOX_DEFAULT
	return

SkyPillar_Top_EventScript_ExplainCircadraNight::
	msgbox SkyPillar_Top_Text_CircadraNightForm, MSGBOX_DEFAULT
	return

@ Dreamwake: after the Elite Four Circadra waits in whichever form matches the clock.
SkyPillar_Top_EventScript_SetCircadraNight::
	setwildbattle SPECIES_CIRCADRA_NIGHT, 70
	return

@ Dreamwake: Circadra's test. It battles the player at Lv50 before the
@ Elite Four in its fused Equinox Form, but FLAG_DREAMWAKE_NO_CATCHING (WE_FLAG_NO_CATCHING) stops
@ Poké Balls from working. The player has to win to move the story on.
SkyPillar_Top_EventScript_AwakenRayquaza::
	lockall
	fadeoutbgm 1
	applymovement LOCALID_PLAYER, Common_Movement_FaceUp
	waitmovement 0
	special SpawnCameraObject
	applymovement LOCALID_CAMERA, SkyPillar_Top_Movement_CameraPanUp
	waitmovement 0
	special RemoveCameraObject
	applymovement LOCALID_RAYQUAZA_SLEEPING, SkyPillar_Top_Movement_RayquazaStir
	waitmovement 0
	waitse
	playmoncry SPECIES_CIRCADRA, CRY_MODE_ENCOUNTER
	setvar VAR_0x8004, 1  @ vertical pan
	setvar VAR_0x8005, 1  @ horizontal pan
	setvar VAR_0x8006, 8  @ num shakes
	setvar VAR_0x8007, 3  @ shake delay
	special ShakeCamera
	waitstate
	waitmoncry
	msgbox SkyPillar_Top_Text_CircadraTestsYou, MSGBOX_DEFAULT
	closemessage
	setflag FLAG_DREAMWAKE_NO_CATCHING
	setwildbattle SPECIES_CIRCADRA_EQUINOX, 50
	special BattleSetup_StartLegendaryBattle
	clearflag FLAG_DREAMWAKE_NO_CATCHING
	specialvar VAR_RESULT, GetBattleOutcome
	goto_if_ne VAR_RESULT, B_OUTCOME_WON, SkyPillar_Top_EventScript_CircadraTestNotPassed
	special SpawnCameraObject
	applymovement LOCALID_CAMERA, SkyPillar_Top_Movement_CameraPanUp
	waitmovement 0
	special RemoveCameraObject
	msgbox SkyPillar_Top_Text_CircadraAcceptsYou, MSGBOX_DEFAULT
	closemessage
	waitse
	playmoncry SPECIES_CIRCADRA, CRY_MODE_ENCOUNTER
	setvar VAR_0x8004, 1  @ vertical pan
	setvar VAR_0x8005, 2  @ horizontal pan
	setvar VAR_0x8006, 8  @ num shakes
	setvar VAR_0x8007, 5  @ shake delay
	special ShakeCamera
	waitstate
	waitmoncry
	applymovement LOCALID_RAYQUAZA_SLEEPING, SkyPillar_Top_Movement_RayquazaFlyOff
	waitmovement 0
	removeobject LOCALID_RAYQUAZA_SLEEPING
	msgbox SkyPillar_Top_Text_RayquazaFlewOff, MSGBOX_DEFAULT
	closemessage
	delay 20
	fadeinbgm 1
	special SpawnCameraObject
	applymovement LOCALID_CAMERA, SkyPillar_Top_Movement_CameraPanDown
	waitmovement 0
	special RemoveCameraObject
	setvar VAR_SOOTOPOLIS_CITY_STATE, 5
	setvar VAR_SKY_PILLAR_STATE, 1
	setvar VAR_SKY_PILLAR_RAYQUAZA_CRY_DONE, 1
	releaseall
	end

@ Ran away (or teleported). Circadra settles back down and waits, and
@ the player is stepped back so walking up again restarts the test.
SkyPillar_Top_EventScript_CircadraTestNotPassed::
	special SpawnCameraObject
	applymovement LOCALID_CAMERA, SkyPillar_Top_Movement_CameraPanUp
	waitmovement 0
	special RemoveCameraObject
	msgbox SkyPillar_Top_Text_CircadraStillWaiting, MSGBOX_DEFAULT
	closemessage
	fadeinbgm 1
	special SpawnCameraObject
	applymovement LOCALID_CAMERA, SkyPillar_Top_Movement_CameraPanDown
	waitmovement 0
	special RemoveCameraObject
	applymovement LOCALID_PLAYER, SkyPillar_Top_Movement_PlayerStepBack
	waitmovement 0
	releaseall
	end

SkyPillar_Top_Movement_PlayerStepBack:
	lock_facing_direction
	walk_down
	unlock_facing_direction
	step_end

@ Rayquaza has unusual movement frames
@ See comments, or sAnimTable_Rayquaza
SkyPillar_Top_Movement_RayquazaStir:
	delay_16
	walk_in_place_fast_left  @ Coiled, awake
	delay_16
	delay_16
	delay_16
	delay_16
	delay_16
	walk_in_place_left  @ Coiled, mouth open
	delay_16
	walk_in_place_right  @ Normal, awake
	delay_16
	delay_16
	delay_16
	delay_16
	delay_16
	delay_16
	step_end

SkyPillar_Top_Movement_RayquazaFlyOff:
	delay_16
	walk_in_place_down  @ Coiled, asleep
	delay_8
	walk_in_place_right  @ Normal, awake
	delay_8
	walk_faster_up  @ Fly up
	slide_up
	slide_up
	slide_up
	slide_up
	slide_up
	slide_up
	step_end

SkyPillar_Top_Movement_CameraPanUp:
	walk_slow_up
	walk_slow_up
	walk_slow_up
	step_end

SkyPillar_Top_Movement_CameraPanDown:
	walk_slow_down
	walk_slow_down
	walk_slow_down
	step_end

SkyPillar_Top_Text_CircadraTestsYou:
	.string "CIRCADRA uncoiled, one eye bright as\n"
	.string "noon and one dark as midnight…\p"
	.string "It's testing you!$"

SkyPillar_Top_Text_CircadraAcceptsYou:
	.string "CIRCADRA lowered its head.\p"
	.string "It seems to have accepted you.$"

SkyPillar_Top_Text_CircadraStillWaiting:
	.string "CIRCADRA coiled back up, watching\n"
	.string "you without blinking…\p"
	.string "It's still waiting to test you.$"

SkyPillar_Top_Text_RayquazaFlewOff:
	.string "CIRCADRA flew off toward\n"
	.string "SOOTOPOLIS CITY…\p"
	.string "As it climbed, the ring loosened.\n"
	.string "Its golden half and its blue half\l"
	.string "began to pull apart…$"

SkyPillar_Top_Text_CircadraSplit:
	.string "CIRCADRA is back at the SPIRE,\n"
	.string "but it isn't a ring anymore.\p"
	.string "Healing the cycle took all its\n"
	.string "strength. Now it can only hold one\l"
	.string "half of itself at a time.$"

SkyPillar_Top_Text_CircadraDayForm:
	.string "While the sun is up, CIRCADRA keeps\n"
	.string "its Day Form, gold and wide awake.\p"
	.string "After dark, it should rest in its\n"
	.string "Night Form instead.$"

SkyPillar_Top_Text_CircadraNightForm:
	.string "While it's night, CIRCADRA keeps\n"
	.string "its Night Form, blue and drowsy.\p"
	.string "Once the sun rises, it should wake\n"
	.string "in its Day Form instead.$"

SkyPillar_Top_Text_SorrelCall:
	.string "DR. SORREL: {PLAYER}! Can you hear\n"
	.string "me? It's DR. SORREL!\p"
	.string "The LONG SLEEP is finally lifting!\n"
	.string "The sky is moving again!\p"
	.string "But after ten years, the dreamers\n"
	.string "can't find their own way out.\p"
	.string "If you visit them at night with the\n"
	.string "LUCID LENS, you can walk them home.\p"
	.string "Come see me at the SLEEP RESEARCH\n"
	.string "INSTITUTE when you can. I'll keep\l"
	.string "count as they wake!$"

