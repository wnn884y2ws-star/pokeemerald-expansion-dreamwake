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
	call DreamwakeRest_EventScript_PassTime
	msgbox DreamwakeBed_Text_SleptSoundly, MSGBOX_DEFAULT
	call DreamwakeRest_EventScript_WokeAt
	releaseall
	end

@ Fade out, heal the party, move the game clock to the time of day in VAR_0x8004
@ (TIME_MORNING..TIME_NIGHT) and fade back in. Shared by the bed and the Pokémon Center nurse.
DreamwakeRest_EventScript_PassTime::
	fadescreenswapbuffers FADE_TO_BLACK
	playfanfare MUS_HEAL
	waitfanfare
	special HealPlayerParty
	callnative Dreamwake_SleepUntilTimeOfDay
	fadescreenswapbuffers FADE_FROM_BLACK
	return

DreamwakeRest_EventScript_WokeAt::
	switch VAR_0x8004
	case 0, DreamwakeRest_EventScript_WokeMorning
	case 1, DreamwakeRest_EventScript_WokeDay
	case 2, DreamwakeRest_EventScript_WokeEvening
	msgbox DreamwakeBed_Text_WokeNight, MSGBOX_DEFAULT
	return

DreamwakeRest_EventScript_WokeMorning::
	msgbox DreamwakeBed_Text_WokeMorning, MSGBOX_DEFAULT
	return

DreamwakeRest_EventScript_WokeDay::
	msgbox DreamwakeBed_Text_WokeDay, MSGBOX_DEFAULT
	return

DreamwakeRest_EventScript_WokeEvening::
	msgbox DreamwakeBed_Text_WokeEvening, MSGBOX_DEFAULT
	return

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

DreamwakeBed_Text_SleptSoundly:
	.string "{PLAYER} slept soundly…$"

DreamwakeBed_Text_WokeMorning:
	.string "Morning light! Your POKéMON\n"
	.string "are fully rested.$"

DreamwakeBed_Text_WokeDay:
	.string "It's the middle of the day. Your\n"
	.string "POKéMON are fully rested.$"

DreamwakeBed_Text_WokeEvening:
	.string "The sun is setting. Your POKéMON\n"
	.string "are fully rested.$"

DreamwakeBed_Text_WokeNight:
	.string "It's night, and the stars are out.\n"
	.string "Your POKéMON are fully rested.$"

DreamwakeBed_Text_NotSleepy:
	.string "A soft, warm bed.\n"
	.string "You aren't sleepy yet.$"

DreamwakeBed_Text_CycleBroken:
	.string "You lie down, but sleep won't come.\p"
	.string "Time itself feels stuck. You can't\n"
	.string "sleep properly until it moves again.$"

@ Dreamwake: the Pokémon Center nurse offers "Rest until…" as well as healing (owner, 2026-12-20).
@ Same clock move and heal as the bed. Called from data/scripts/pkmn_center_nurse.inc.
Common_EventScript_DreamwakeCenterRest::
	goto_if_unset FLAG_SYS_CLOCK_SET, DreamwakeCenterRest_EventScript_CantRest
	callnative Dreamwake_CheckCycleBroken
	goto_if_eq VAR_RESULT, TRUE, DreamwakeCenterRest_EventScript_CycleBroken
	message DreamwakeCenterRest_Text_RestUntil
	waitmessage
	dynmultichoice 0, 0, FALSE, 5, 0, DYN_MULTICHOICE_CB_NONE, DreamwakeBed_Text_OptionMorning, DreamwakeBed_Text_OptionDay, DreamwakeBed_Text_OptionEvening, DreamwakeBed_Text_OptionNight, DreamwakeCenterRest_Text_OptionNeverMind
	goto_if_ge VAR_RESULT, 4, DreamwakeCenterRest_EventScript_NeverMind
	copyvar VAR_0x8004, VAR_RESULT
	closemessage
	call DreamwakeRest_EventScript_PassTime
	msgbox DreamwakeCenterRest_Text_Rested, MSGBOX_DEFAULT
	call DreamwakeRest_EventScript_WokeAt
	message gText_WeHopeToSeeYouAgain
	waitmessage
	return

DreamwakeCenterRest_EventScript_NeverMind::
	message gText_WeHopeToSeeYouAgain
	waitmessage
	return

DreamwakeCenterRest_EventScript_CantRest::
	msgbox DreamwakeCenterRest_Text_CantRest, MSGBOX_DEFAULT
	return

DreamwakeCenterRest_EventScript_CycleBroken::
	msgbox DreamwakeCenterRest_Text_CycleBroken, MSGBOX_DEFAULT
	return

DreamwakeCenterRest_Text_RestUntil:
	.string "Our rest room is free.\n"
	.string "How long would you like to rest?$"

DreamwakeCenterRest_Text_OptionNeverMind:
	.string "Never mind$"

DreamwakeCenterRest_Text_Rested:
	.string "{PLAYER} rested in the back room…$"

DreamwakeCenterRest_Text_CantRest:
	.string "I'm sorry, our rest room isn't\n"
	.string "ready yet. Please come back later.$"

DreamwakeCenterRest_Text_CycleBroken:
	.string "I'm sorry… Nobody can sleep\n"
	.string "properly while time is stuck.\p"
	.string "Our rest room will open again\n"
	.string "once the sky starts moving.$"
