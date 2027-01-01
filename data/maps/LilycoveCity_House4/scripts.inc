LilycoveCity_House4_MapScripts::
	map_script MAP_SCRIPT_ON_TRANSITION, LilycoveCity_House4_OnTransition
	.byte 0

LilycoveCity_House4_OnTransition:
	call_if_unset FLAG_DEFEATED_RAYQUAZA, LilycoveCity_House4_EventScript_HideSleeper
	end

LilycoveCity_House4_EventScript_HideSleeper::
	setflag FLAG_TEMP_11
	return

LilycoveCity_House4_EventScript_Man1::
	msgbox LilycoveCity_House4_Text_MysteriesAtBottomOfSea, MSGBOX_NPC
	end

LilycoveCity_House4_EventScript_Man2::
	msgbox LilycoveCity_House4_Text_UnderwaterTrenchMossdeepSootopolis, MSGBOX_NPC
	end

LilycoveCity_House4_Text_MysteriesAtBottomOfSea:
	.string "This planet's biggest mysteries are\n"
	.string "at the bottom of the sea.\p"
	.string "Somebody said that, but I don't know…$"

LilycoveCity_House4_Text_UnderwaterTrenchMossdeepSootopolis:
	.string "There's a deep underwater trench\n"
	.string "between STARGAZE and CALDERA MIRROR.\p"
	.string "That's what someone told me, anyway.$"

@ Pokémon Dreamwake: extra postgame Long Sleep sleeper (D4 default), woken at night with the Lucid Lens.
LilycoveCity_House4_EventScript_Sleeper::
	lock
	faceplayer
	goto_if_set FLAG_SLEEPER_LILYCOVE_AWAKE, LilycoveCity_House4_EventScript_SleeperAwake
	checkitem ITEM_LUCID_LENS
	goto_if_eq VAR_RESULT, FALSE, LilycoveCity_House4_EventScript_SleeperAsleep
	gettimeofday
	goto_if_eq VAR_0x8000, TIME_NIGHT, LilycoveCity_House4_EventScript_SleeperWakePrompt
	goto_if_eq VAR_0x8000, TIME_EVENING, LilycoveCity_House4_EventScript_SleeperWakePrompt
	msgbox LilycoveCity_House4_Text_SleeperNeedNight, MSGBOX_DEFAULT
	release
	end

LilycoveCity_House4_EventScript_SleeperAsleep::
	msgbox LilycoveCity_House4_Text_SleeperAsleep, MSGBOX_DEFAULT
	release
	end

LilycoveCity_House4_EventScript_SleeperWakePrompt::
	msgbox LilycoveCity_House4_Text_SleeperUseLens, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, LilycoveCity_House4_EventScript_SleeperEnd
	closemessage
	playse SE_M_SING
	fadescreen FADE_TO_BLACK
	delay 30
	fadescreen FADE_FROM_BLACK
	msgbox LilycoveCity_House4_Text_SleeperWakes, MSGBOX_DEFAULT
	giveitem ITEM_DREAM_BALL, 1
	goto_if_eq VAR_RESULT, FALSE, Common_EventScript_ShowBagIsFull
	setflag FLAG_SLEEPER_LILYCOVE_AWAKE
	call DreamRealm_EventScript_SleeperWoke
	msgbox LilycoveCity_House4_Text_SleeperAwake, MSGBOX_DEFAULT
	release
	end

LilycoveCity_House4_EventScript_SleeperAwake::
	msgbox LilycoveCity_House4_Text_SleeperAwake, MSGBOX_DEFAULT
LilycoveCity_House4_EventScript_SleeperEnd:
	release
	end

LilycoveCity_House4_Text_SleeperAsleep:
	.string "This woman is deep in the LONG SLEEP,\n"
	.string "humming a quiet harbor lullaby.$"

LilycoveCity_House4_Text_SleeperNeedNight:
	.string "She's still caught in a deep dream.\n"
	.string "The LUCID LENS might reach her once\l"
	.string "night falls.$"

LilycoveCity_House4_Text_SleeperUseLens:
	.string "Through the LUCID LENS, harbor lights\n"
	.string "shimmer in a still dream around her.\p"
	.string "Gently guide her awake?$"

LilycoveCity_House4_Text_SleeperWakes:
	.string "Oh! The harbor bells! I can hear\n"
	.string "the real MOONWELL ships again!\p"
	.string "Thank you for pulling me out of that\n"
	.string "dream. Please take this POKé BALL!$"

LilycoveCity_House4_Text_SleeperAwake:
	.string "I'm going to walk down to the cove\n"
	.string "and watch the sunrise tomorrow.$"

