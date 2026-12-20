@ Pokémon Dreamwake: "Sleep until a time" (task 06). The player's bed at home,
@ and the Sanctuary clinic's spare bed after the Elite Four, let the player sleep
@ until morning, day, evening or night. This moves the game's own clock forward
@ (see Dreamwake_SleepUntilTimeOfDay in src/dreamwake_cycle.c), never the real clock.
@ While the cycle is broken the clock is stuck, so the bed does nothing.
Common_EventScript_DreamwakeBed::
	lockall
	goto_if_unset FLAG_SYS_CLOCK_SET, DreamwakeBed_EventScript_NotSleepy
	callnative Dreamwake_CheckCycleBroken
	goto_if_eq VAR_RESULT, TRUE, DreamwakeBed_EventScript_CycleBroken
	message DreamwakeBed_Text_SleepUntil
	waitmessage
	dynmultichoice 0, 0, FALSE, 5, 0, DYN_MULTICHOICE_CB_NONE, DreamwakeBed_Text_OptionMorning, DreamwakeBed_Text_OptionDay, DreamwakeBed_Text_OptionEvening, DreamwakeBed_Text_OptionNight, DreamwakeBed_Text_OptionStayAwake
	@ Options 0-3 match TIME_MORNING, TIME_DAY, TIME_EVENING and TIME_NIGHT.
	goto_if_ge VAR_RESULT, 4, DreamwakeBed_EventScript_StayAwake
	copyvar VAR_0x8004, VAR_RESULT
	closemessage
	fadescreenswapbuffers FADE_TO_BLACK
	playfanfare MUS_HEAL
	waitfanfare
	special HealPlayerParty
	callnative Dreamwake_SleepUntilTimeOfDay
	fadescreenswapbuffers FADE_FROM_BLACK
	switch VAR_0x8004
	case 0, DreamwakeBed_EventScript_WokeMorning
	case 1, DreamwakeBed_EventScript_WokeDay
	case 2, DreamwakeBed_EventScript_WokeEvening
	msgbox DreamwakeBed_Text_WokeNight, MSGBOX_DEFAULT
	releaseall
	end

DreamwakeBed_EventScript_WokeMorning::
	msgbox DreamwakeBed_Text_WokeMorning, MSGBOX_DEFAULT
	releaseall
	end

DreamwakeBed_EventScript_WokeDay::
	msgbox DreamwakeBed_Text_WokeDay, MSGBOX_DEFAULT
	releaseall
	end

DreamwakeBed_EventScript_WokeEvening::
	msgbox DreamwakeBed_Text_WokeEvening, MSGBOX_DEFAULT
	releaseall
	end

DreamwakeBed_EventScript_StayAwake::
	closemessage
	releaseall
	end

DreamwakeBed_EventScript_NotSleepy::
	msgbox DreamwakeBed_Text_NotSleepy, MSGBOX_DEFAULT
	releaseall
	end

DreamwakeBed_EventScript_CycleBroken::
	msgbox DreamwakeBed_Text_CycleBroken, MSGBOX_DEFAULT
	releaseall
	end

DreamwakeBed_Text_SleepUntil:
	.string "A soft, warm bed.\n"
	.string "Sleep until when?$"

DreamwakeBed_Text_OptionMorning:
	.string "Morning$"

DreamwakeBed_Text_OptionDay:
	.string "Day$"

DreamwakeBed_Text_OptionEvening:
	.string "Evening$"

DreamwakeBed_Text_OptionNight:
	.string "Night$"

DreamwakeBed_Text_OptionStayAwake:
	.string "Stay awake$"

DreamwakeBed_Text_WokeMorning:
	.string "{PLAYER} slept soundly…\p"
	.string "Morning light! Your POKéMON\n"
	.string "are fully rested.$"

DreamwakeBed_Text_WokeDay:
	.string "{PLAYER} slept soundly…\p"
	.string "It's the middle of the day. Your\n"
	.string "POKéMON are fully rested.$"

DreamwakeBed_Text_WokeEvening:
	.string "{PLAYER} slept soundly…\p"
	.string "The sun is setting. Your POKéMON\n"
	.string "are fully rested.$"

DreamwakeBed_Text_WokeNight:
	.string "{PLAYER} slept soundly…\p"
	.string "It's night, and the stars are out.\n"
	.string "Your POKéMON are fully rested.$"

DreamwakeBed_Text_NotSleepy:
	.string "A soft, warm bed.\n"
	.string "You aren't sleepy yet.$"

DreamwakeBed_Text_CycleBroken:
	.string "You lie down, but sleep won't come.\p"
	.string "Time itself feels stuck. You can't\n"
	.string "sleep properly until it moves again.$"
