FallarborTown_MoveRelearnersHouse_MapScripts::
	map_script MAP_SCRIPT_ON_TRANSITION, FallarborTown_MoveRelearnersHouse_OnTransition
	.byte 0

FallarborTown_MoveRelearnersHouse_OnTransition:
	call_if_unset FLAG_DEFEATED_RAYQUAZA, FallarborTown_MoveRelearnersHouse_EventScript_HideSleeper
	end

FallarborTown_MoveRelearnersHouse_EventScript_HideSleeper::
	setflag FLAG_TEMP_11
	return

FallarborTown_MoveRelearnersHouse_EventScript_MoveRelearner::
	lockall
	applymovement LOCALID_MOVE_RELEARNER, Common_Movement_FacePlayer
	waitmovement 0
	goto_if_set FLAG_TEMP_1, FallarborTown_MoveRelearnersHouse_EventScript_AskTeachMove
	msgbox FallarborTown_MoveRelearnersHouse_Text_ImTheMoveTutor, MSGBOX_DEFAULT
	setflag FLAG_TEMP_1
	goto FallarborTown_MoveRelearnersHouse_EventScript_AskTeachMove
	end

FallarborTown_MoveRelearnersHouse_EventScript_AskTeachMove::
	checkitem ITEM_HEART_SCALE
	goto_if_eq VAR_RESULT, FALSE, FallarborTown_MoveRelearnersHouse_EventScript_ComeBackWithHeartScale
	msgbox FallarborTown_MoveRelearnersHouse_Text_ThatsAHeartScaleWantMeToTeachMove, MSGBOX_YESNO
	switch VAR_RESULT
	case NO, FallarborTown_MoveRelearnersHouse_EventScript_ComeBackWithHeartScale
	goto FallarborTown_MoveRelearnersHouse_EventScript_ChooseMon
	end

FallarborTown_MoveRelearnersHouse_EventScript_ChooseMon::
	msgbox FallarborTown_MoveRelearnersHouse_Text_TutorWhichMon, MSGBOX_DEFAULT
	setmoverelearnerstate MOVE_RELEARNER_LEVEL_UP_MOVES @ Specifically supposed to teach level up moves
	chooseboxmon SELECT_PC_MON_MOVE_RELEARNER
	waitstate
	goto_if_eq VAR_0x8004, PARTY_SLOT_CANCEL, FallarborTown_MoveRelearnersHouse_EventScript_ComeBackWithHeartScale
	special IsSelectedMonEgg
	goto_if_eq VAR_RESULT, TRUE, FallarborTown_MoveRelearnersHouse_EventScript_CantTeachEgg
	special Special_HasMoveToRelearn
	goto_if_eq VAR_RESULT, FALSE, FallarborTown_MoveRelearnersHouse_EventScript_NoMoveToTeachMon
	goto FallarborTown_MoveRelearnersHouse_EventScript_ChooseMove
	end

FallarborTown_MoveRelearnersHouse_EventScript_ChooseMove::
	msgbox FallarborTown_MoveRelearnersHouse_Text_TeachWhichMove, MSGBOX_DEFAULT
	special TeachMoveRelearnerMove
	goto_if_eq VAR_RESULT, FALSE, FallarborTown_MoveRelearnersHouse_EventScript_ChooseMon
	msgbox FallarborTown_MoveRelearnersHouse_Text_HandedOverHeartScale, MSGBOX_DEFAULT
	removeitem ITEM_HEART_SCALE
	goto FallarborTown_MoveRelearnersHouse_EventScript_ComeBackWithHeartScale
	end

FallarborTown_MoveRelearnersHouse_EventScript_NoMoveToTeachMon::
	msgbox FallarborTown_MoveRelearnersHouse_Text_DontHaveMoveToTeachPokemon, MSGBOX_DEFAULT
	goto FallarborTown_MoveRelearnersHouse_EventScript_ChooseMon
	end

FallarborTown_MoveRelearnersHouse_EventScript_CantTeachEgg::
	msgbox FallarborTown_MoveRelearnersHouse_Text_CantTeachEgg, MSGBOX_DEFAULT
	goto FallarborTown_MoveRelearnersHouse_EventScript_ChooseMon
	end

FallarborTown_MoveRelearnersHouse_EventScript_ComeBackWithHeartScale::
	msgbox FallarborTown_MoveRelearnersHouse_Text_ComeBackWithHeartScale, MSGBOX_DEFAULT
	releaseall
	end

FallarborTown_MoveRelearnersHouse_Text_ImTheMoveTutor:
	.string "I'm the MOVE TUTOR.\p"
	.string "I know all the moves that POKéMON\n"
	.string "learn--every one of them--and I can\l"
	.string "teach POKéMON those moves.\p"
	.string "I can teach a move to a POKéMON\n"
	.string "of yours if you'd like.\p"
	.string "I'll do it for a HEART SCALE.\n"
	.string "I'm collecting those now.$"

FallarborTown_MoveRelearnersHouse_Text_ThatsAHeartScaleWantMeToTeachMove:
	.string "Oh! That's it! That's an honest to\n"
	.string "goodness HEART SCALE!\p"
	.string "Let me guess, you want me to teach\n"
	.string "a move?$"

FallarborTown_MoveRelearnersHouse_Text_TutorWhichMon:
	.string "Which POKéMON needs tutoring?$"

FallarborTown_MoveRelearnersHouse_Text_TeachWhichMove:
	.string "Which move should I teach?$"

FallarborTown_MoveRelearnersHouse_Text_DontHaveMoveToTeachPokemon:
	.string "Sorry…\p"
	.string "It doesn't appear as if I have any move\n"
	.string "I can teach that POKéMON.$"

FallarborTown_MoveRelearnersHouse_Text_HandedOverHeartScale:
	.string "{PLAYER} handed over one HEART SCALE\n"
	.string "in exchange.$"

FallarborTown_MoveRelearnersHouse_Text_ComeBackWithHeartScale:
	.string "If your POKéMON need to learn a move,\n"
	.string "come back with a HEART SCALE.$"

FallarborTown_MoveRelearnersHouse_Text_CantTeachEgg:
	.string "Hunh? There isn't a single move that\n"
	.string "I can teach an EGG.$"

@ Pokémon Dreamwake: extra postgame Long Sleep sleeper (D4 default), woken at night with the Lucid Lens.
FallarborTown_MoveRelearnersHouse_EventScript_Sleeper::
	lock
	faceplayer
	goto_if_set FLAG_SLEEPER_FALLARBOR_AWAKE, FallarborTown_MoveRelearnersHouse_EventScript_SleeperAwake
	checkitem ITEM_LUCID_LENS
	goto_if_eq VAR_RESULT, FALSE, FallarborTown_MoveRelearnersHouse_EventScript_SleeperAsleep
	gettimeofday
	goto_if_eq VAR_0x8000, TIME_NIGHT, FallarborTown_MoveRelearnersHouse_EventScript_SleeperWakePrompt
	goto_if_eq VAR_0x8000, TIME_EVENING, FallarborTown_MoveRelearnersHouse_EventScript_SleeperWakePrompt
	msgbox FallarborTown_MoveRelearnersHouse_Text_SleeperNeedNight, MSGBOX_DEFAULT
	release
	end

FallarborTown_MoveRelearnersHouse_EventScript_SleeperAsleep::
	msgbox FallarborTown_MoveRelearnersHouse_Text_SleeperAsleep, MSGBOX_DEFAULT
	release
	end

FallarborTown_MoveRelearnersHouse_EventScript_SleeperWakePrompt::
	msgbox FallarborTown_MoveRelearnersHouse_Text_SleeperUseLens, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, FallarborTown_MoveRelearnersHouse_EventScript_SleeperEnd
	closemessage
	playse SE_M_SING
	fadescreen FADE_TO_BLACK
	delay 30
	fadescreen FADE_FROM_BLACK
	msgbox FallarborTown_MoveRelearnersHouse_Text_SleeperWakes, MSGBOX_DEFAULT
	giveitem ITEM_DREAM_BALL, 1
	goto_if_eq VAR_RESULT, FALSE, Common_EventScript_ShowBagIsFull
	setflag FLAG_SLEEPER_FALLARBOR_AWAKE
	call DreamRealm_EventScript_SleeperWoke
	msgbox FallarborTown_MoveRelearnersHouse_Text_SleeperAwake, MSGBOX_DEFAULT
	release
	end

FallarborTown_MoveRelearnersHouse_EventScript_SleeperAwake::
	msgbox FallarborTown_MoveRelearnersHouse_Text_SleeperAwake, MSGBOX_DEFAULT
FallarborTown_MoveRelearnersHouse_EventScript_SleeperEnd:
	release
	end

FallarborTown_MoveRelearnersHouse_Text_SleeperAsleep:
	.string "This girl is fast asleep, muttering\n"
	.string "about falling ash and warm skies.$"

FallarborTown_MoveRelearnersHouse_Text_SleeperNeedNight:
	.string "She's still caught in the LONG SLEEP.\n"
	.string "The LUCID LENS might reach her dream\l"
	.string "once night falls.$"

FallarborTown_MoveRelearnersHouse_Text_SleeperUseLens:
	.string "Through the LUCID LENS, soft ash\n"
	.string "drifts like snow inside her dream.\p"
	.string "Gently guide her awake?$"

FallarborTown_MoveRelearnersHouse_Text_SleeperWakes:
	.string "…Oh! I'm awake! How long have I been\n"
	.string "asleep in FALLARBOR?\p"
	.string "Thank you for finding me in that\n"
	.string "dream. Please take this DREAM BALL!$"

FallarborTown_MoveRelearnersHouse_Text_SleeperAwake:
	.string "The volcanic air feels crisp and real\n"
	.string "again. I'm so glad to be awake!$"

