PacifidlogTown_House1_MapScripts::
	map_script MAP_SCRIPT_ON_TRANSITION, PacifidlogTown_House1_OnTransition
	.byte 0

PacifidlogTown_House1_OnTransition:
	call_if_unset FLAG_DEFEATED_RAYQUAZA, PacifidlogTown_House1_EventScript_HideSleeper
	end

PacifidlogTown_House1_EventScript_HideSleeper::
	setflag FLAG_TEMP_11
	return

PacifidlogTown_House1_EventScript_Man::
	msgbox PacifidlogTown_House1_Text_RegiStory, MSGBOX_NPC
	end

PacifidlogTown_House1_EventScript_Woman::
	msgbox PacifidlogTown_House1_Text_SixDotsOpenThreeDoors, MSGBOX_NPC
	end

PacifidlogTown_House1_Text_RegiStory:
	.string "In the NOCTARA region, there are three\n"
	.string "POKéMON that represent the power of\l"
	.string "rock, ice, and steel.\p"
	.string "Each of them is said to hide away deep\n"
	.string "inside caves.\p"
	.string "That's the story I heard when I was\n"
	.string "just a little kid.$"

PacifidlogTown_House1_Text_SixDotsOpenThreeDoors:
	.string "“Six dots open three doors.”\p"
	.string "Grandpa used to say that, but I don't\n"
	.string "know what he meant.$"

@ Pokémon Dreamwake: extra postgame Long Sleep sleeper (D4 default), woken at night with the Lucid Lens.
PacifidlogTown_House1_EventScript_Sleeper::
	lock
	faceplayer
	goto_if_set FLAG_SLEEPER_PACIFIDLOG_AWAKE, PacifidlogTown_House1_EventScript_SleeperAwake
	checkitem ITEM_LUCID_LENS
	goto_if_eq VAR_RESULT, FALSE, PacifidlogTown_House1_EventScript_SleeperAsleep
	gettimeofday
	goto_if_eq VAR_0x8000, TIME_NIGHT, PacifidlogTown_House1_EventScript_SleeperWakePrompt
	goto_if_eq VAR_0x8000, TIME_EVENING, PacifidlogTown_House1_EventScript_SleeperWakePrompt
	msgbox PacifidlogTown_House1_Text_SleeperNeedNight, MSGBOX_DEFAULT
	release
	end

PacifidlogTown_House1_EventScript_SleeperAsleep::
	msgbox PacifidlogTown_House1_Text_SleeperAsleep, MSGBOX_DEFAULT
	release
	end

PacifidlogTown_House1_EventScript_SleeperWakePrompt::
	msgbox PacifidlogTown_House1_Text_SleeperUseLens, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, PacifidlogTown_House1_EventScript_SleeperEnd
	closemessage
	playse SE_M_SING
	fadescreen FADE_TO_BLACK
	delay 30
	fadescreen FADE_FROM_BLACK
	msgbox PacifidlogTown_House1_Text_SleeperWakes, MSGBOX_DEFAULT
	giveitem ITEM_LUM_BERRY, 1
	goto_if_eq VAR_RESULT, FALSE, Common_EventScript_ShowBagIsFull
	setflag FLAG_SLEEPER_PACIFIDLOG_AWAKE
	call DreamRealm_EventScript_SleeperWoke
	msgbox PacifidlogTown_House1_Text_SleeperAwake, MSGBOX_DEFAULT
	release
	end

PacifidlogTown_House1_EventScript_SleeperAwake::
	msgbox PacifidlogTown_House1_Text_SleeperAwake, MSGBOX_DEFAULT
PacifidlogTown_House1_EventScript_SleeperEnd:
	release
	end

PacifidlogTown_House1_Text_SleeperAsleep:
	.string "This old sailor is fast asleep,\n"
	.string "rocking gently as if still at sea.$"

PacifidlogTown_House1_Text_SleeperNeedNight:
	.string "He's caught in a stubborn LONG SLEEP.\n"
	.string "The LUCID LENS might reach his dream\l"
	.string "once night falls.$"

PacifidlogTown_House1_Text_SleeperUseLens:
	.string "Through the LUCID LENS, a soft tide\n"
	.string "of moonlight drifts around him.\p"
	.string "Gently guide him awake?$"

PacifidlogTown_House1_Text_SleeperWakes:
	.string "…Huh? Am I back on the logs of\n"
	.string "PACIFIDLOG?\p"
	.string "I dreamed I was adrift on a glassy\n"
	.string "sea for years! Thank you, kid.\l"
	.string "Here, take this berry from my pack!$"

PacifidlogTown_House1_Text_SleeperAwake:
	.string "It's good to hear the waves under\n"
	.string "the floor again. No more drifting!$"

