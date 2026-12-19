@ Pokémon Dreamwake: the 20 dream echoes the Lucid Lens finds.
@ They are hidden items; after one is picked up, its dream line is shown.
EventScript_TryShowDreamEcho::
	goto_if_lt VAR_0x8004, FLAG_HIDDEN_ITEM_DREAM_ECHO_01, EventScript_DreamEchoReturn
	goto_if_gt VAR_0x8004, FLAG_HIDDEN_ITEM_DREAM_ECHO_20, EventScript_DreamEchoReturn
	switch VAR_0x8004
	case FLAG_HIDDEN_ITEM_DREAM_ECHO_01, EventScript_DreamEcho01
	case FLAG_HIDDEN_ITEM_DREAM_ECHO_02, EventScript_DreamEcho02
	case FLAG_HIDDEN_ITEM_DREAM_ECHO_03, EventScript_DreamEcho03
	case FLAG_HIDDEN_ITEM_DREAM_ECHO_04, EventScript_DreamEcho04
	case FLAG_HIDDEN_ITEM_DREAM_ECHO_05, EventScript_DreamEcho05
	case FLAG_HIDDEN_ITEM_DREAM_ECHO_06, EventScript_DreamEcho06
	case FLAG_HIDDEN_ITEM_DREAM_ECHO_07, EventScript_DreamEcho07
	case FLAG_HIDDEN_ITEM_DREAM_ECHO_08, EventScript_DreamEcho08
	case FLAG_HIDDEN_ITEM_DREAM_ECHO_09, EventScript_DreamEcho09
	case FLAG_HIDDEN_ITEM_DREAM_ECHO_10, EventScript_DreamEcho10
	case FLAG_HIDDEN_ITEM_DREAM_ECHO_11, EventScript_DreamEcho11
	case FLAG_HIDDEN_ITEM_DREAM_ECHO_12, EventScript_DreamEcho12
	case FLAG_HIDDEN_ITEM_DREAM_ECHO_13, EventScript_DreamEcho13
	case FLAG_HIDDEN_ITEM_DREAM_ECHO_14, EventScript_DreamEcho14
	case FLAG_HIDDEN_ITEM_DREAM_ECHO_15, EventScript_DreamEcho15
	case FLAG_HIDDEN_ITEM_DREAM_ECHO_16, EventScript_DreamEcho16
	case FLAG_HIDDEN_ITEM_DREAM_ECHO_17, EventScript_DreamEcho17
	case FLAG_HIDDEN_ITEM_DREAM_ECHO_18, EventScript_DreamEcho18
	case FLAG_HIDDEN_ITEM_DREAM_ECHO_19, EventScript_DreamEcho19
	case FLAG_HIDDEN_ITEM_DREAM_ECHO_20, EventScript_DreamEcho20
EventScript_DreamEchoReturn:
	return

EventScript_DreamEcho01:
	msgbox Text_DreamEcho01, MSGBOX_DEFAULT
	return

EventScript_DreamEcho02:
	msgbox Text_DreamEcho02, MSGBOX_DEFAULT
	return

EventScript_DreamEcho03:
	msgbox Text_DreamEcho03, MSGBOX_DEFAULT
	return

EventScript_DreamEcho04:
	msgbox Text_DreamEcho04, MSGBOX_DEFAULT
	return

EventScript_DreamEcho05:
	msgbox Text_DreamEcho05, MSGBOX_DEFAULT
	return

EventScript_DreamEcho06:
	msgbox Text_DreamEcho06, MSGBOX_DEFAULT
	return

EventScript_DreamEcho07:
	msgbox Text_DreamEcho07, MSGBOX_DEFAULT
	return

EventScript_DreamEcho08:
	msgbox Text_DreamEcho08, MSGBOX_DEFAULT
	return

EventScript_DreamEcho09:
	msgbox Text_DreamEcho09, MSGBOX_DEFAULT
	return

EventScript_DreamEcho10:
	msgbox Text_DreamEcho10, MSGBOX_DEFAULT
	return

EventScript_DreamEcho11:
	msgbox Text_DreamEcho11, MSGBOX_DEFAULT
	return

EventScript_DreamEcho12:
	msgbox Text_DreamEcho12, MSGBOX_DEFAULT
	return

EventScript_DreamEcho13:
	msgbox Text_DreamEcho13, MSGBOX_DEFAULT
	return

EventScript_DreamEcho14:
	msgbox Text_DreamEcho14, MSGBOX_DEFAULT
	return

EventScript_DreamEcho15:
	msgbox Text_DreamEcho15, MSGBOX_DEFAULT
	return

EventScript_DreamEcho16:
	msgbox Text_DreamEcho16, MSGBOX_DEFAULT
	return

EventScript_DreamEcho17:
	msgbox Text_DreamEcho17, MSGBOX_DEFAULT
	return

EventScript_DreamEcho18:
	msgbox Text_DreamEcho18, MSGBOX_DEFAULT
	return

EventScript_DreamEcho19:
	msgbox Text_DreamEcho19, MSGBOX_DEFAULT
	return

EventScript_DreamEcho20:
	msgbox Text_DreamEcho20, MSGBOX_DEFAULT
	return

Text_DreamEcho01:
	.string "A dream echo lingers here…\p"
	.string "“…Five more minutes, Mom…\n"
	.string "The grass is so soft out here…”$"

Text_DreamEcho02:
	.string "A dream echo lingers here…\p"
	.string "“…I caught one! A real POKéMON!\n"
	.string "Wait for me, I'll be right back…”$"

Text_DreamEcho03:
	.string "A dream echo lingers here…\p"
	.string "“…The sea is so calm tonight.\n"
	.string "Why does it feel like it's\l"
	.string "still the same night…?”$"

Text_DreamEcho04:
	.string "A dream echo lingers here…\p"
	.string "“…Grandpa, row us out a little\n"
	.string "farther. Just until sunrise…”$"

Text_DreamEcho05:
	.string "A dream echo lingers here…\p"
	.string "“…The trees keep whispering\n"
	.string "lullabies. I can't find the path\l"
	.string "home anymore…”$"

Text_DreamEcho06:
	.string "A dream echo lingers here…\p"
	.string "“…The tunnel's almost done.\n"
	.string "One more dig, then I'll rest…”$"

Text_DreamEcho07:
	.string "A dream echo lingers here…\p"
	.string "“…My exam is tomorrow. I'll\n"
	.string "just close my eyes and study\l"
	.string "in my dream…”$"

Text_DreamEcho08:
	.string "A dream echo lingers here…\p"
	.string "“…Pedal faster! If I stop\n"
	.string "the bike, I'll fall asleep…”$"

Text_DreamEcho09:
	.string "A dream echo lingers here…\p"
	.string "“…The ship's horn… is that the\n"
	.string "morning call? No… still dark…”$"

Text_DreamEcho10:
	.string "A dream echo lingers here…\p"
	.string "“…The lights are all on, but\n"
	.string "nobody is awake to see them…”$"

Text_DreamEcho11:
	.string "A dream echo lingers here…\p"
	.string "“…Our egg is warm. When it\n"
	.string "hatches, someone wake me…”$"

Text_DreamEcho12:
	.string "A dream echo lingers here…\p"
	.string "“…The ash falls like snow.\n"
	.string "Snow means winter, and winter\l"
	.string "means sleep…”$"

Text_DreamEcho13:
	.string "A dream echo lingers here…\p"
	.string "“…I counted the stars. One\n"
	.string "keeps moving, like a serpent\l"
	.string "turning the sky…”$"

Text_DreamEcho14:
	.string "A dream echo lingers here…\p"
	.string "“…A sundial with no sun.\n"
	.string "The shadow points at me and\l"
	.string "says it's never morning…”$"

Text_DreamEcho15:
	.string "A dream echo lingers here…\p"
	.string "“…The hot spring is so warm.\n"
	.string "I'll float here forever…”$"

Text_DreamEcho16:
	.string "A dream echo lingers here…\p"
	.string "“…Somewhere a lion roars,\n"
	.string "and somewhere a whale sings.\l"
	.string "Which one do I follow…?”$"

Text_DreamEcho17:
	.string "A dream echo lingers here…\p"
	.string "“…A nurse with a blue lantern\n"
	.string "tucks me in every night.\l"
	.string "She says I'll wake soon…”$"

Text_DreamEcho18:
	.string "A dream echo lingers here…\p"
	.string "“…The tree house sways.\n"
	.string "Rock-a-bye… rock-a-bye…”$"

Text_DreamEcho19:
	.string "A dream echo lingers here…\p"
	.string "“…A bear is sleeping on the\n"
	.string "road ahead. If he wakes up,\l"
	.string "maybe I can too…”$"

Text_DreamEcho20:
	.string "A dream echo lingers here…\p"
	.string "“…Lethe? Is that you?\n"
	.string "You're still holding my hand.\l"
	.string "Thank you for waiting…”$"
