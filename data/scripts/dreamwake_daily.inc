@ Pokémon Dreamwake: Daily day and night events (Task 05).
@ All 8 events follow Decision D5's default: active all game, paused while the
@ day-night cycle is broken (GetBrokenCycle() != BROKEN_CYCLE_NONE), with the
@ Sundial Spire light and faction patrols unlocked postgame (FLAG_SYS_GAME_CLEAR).

@ =============================================================================
@ 1. Dawn chorus (Route 119 + Fortree City, morning)
@ =============================================================================
Dreamwake_EventScript_DawnChorusBirdwatcher::
	lock
	faceplayer
	callnative Script_GetBrokenCycle
	goto_if_ne VAR_RESULT, 0, Dreamwake_EventScript_DawnChorusCycleBroken
	dotimebasedevents
	gettimeofday
	goto_if_ne VAR_0x8000, TIME_MORNING, Dreamwake_EventScript_DawnChorusWrongTime
	goto_if_set FLAG_DAILY_DAWN_CHORUS_GIFT, Dreamwake_EventScript_DawnChorusAlreadyGiven
	waitse
	playmoncry SPECIES_REVEILLARK, CRY_MODE_NORMAL
	msgbox Dreamwake_Text_DawnChorusMorning, MSGBOX_DEFAULT
	waitmoncry
	random 8
	switch VAR_RESULT
	case 0, Dreamwake_EventScript_DawnChorusGiveHealthFeather
	case 1, Dreamwake_EventScript_DawnChorusGiveMuscleFeather
	case 2, Dreamwake_EventScript_DawnChorusGiveResistFeather
	case 3, Dreamwake_EventScript_DawnChorusGiveGeniusFeather
	case 4, Dreamwake_EventScript_DawnChorusGiveCleverFeather
	case 5, Dreamwake_EventScript_DawnChorusGiveSwiftFeather
	case 6, Dreamwake_EventScript_DawnChorusGiveChestoBerry
	goto Dreamwake_EventScript_DawnChorusGiveSitrusBerry
	end

Dreamwake_EventScript_DawnChorusGiveHealthFeather::
	giveitem ITEM_HEALTH_FEATHER
	goto Dreamwake_EventScript_DawnChorusFinishGift
	end

Dreamwake_EventScript_DawnChorusGiveMuscleFeather::
	giveitem ITEM_MUSCLE_FEATHER
	goto Dreamwake_EventScript_DawnChorusFinishGift
	end

Dreamwake_EventScript_DawnChorusGiveResistFeather::
	giveitem ITEM_RESIST_FEATHER
	goto Dreamwake_EventScript_DawnChorusFinishGift
	end

Dreamwake_EventScript_DawnChorusGiveGeniusFeather::
	giveitem ITEM_GENIUS_FEATHER
	goto Dreamwake_EventScript_DawnChorusFinishGift
	end

Dreamwake_EventScript_DawnChorusGiveCleverFeather::
	giveitem ITEM_CLEVER_FEATHER
	goto Dreamwake_EventScript_DawnChorusFinishGift
	end

Dreamwake_EventScript_DawnChorusGiveSwiftFeather::
	giveitem ITEM_SWIFT_FEATHER
	goto Dreamwake_EventScript_DawnChorusFinishGift
	end

Dreamwake_EventScript_DawnChorusGiveChestoBerry::
	giveitem ITEM_CHESTO_BERRY
	goto Dreamwake_EventScript_DawnChorusFinishGift
	end

Dreamwake_EventScript_DawnChorusGiveSitrusBerry::
	giveitem ITEM_SITRUS_BERRY
	goto Dreamwake_EventScript_DawnChorusFinishGift
	end

Dreamwake_EventScript_DawnChorusFinishGift::
	goto_if_eq VAR_RESULT, FALSE, Common_EventScript_ShowBagIsFull
	setflag FLAG_DAILY_DAWN_CHORUS_GIFT
	msgbox Dreamwake_Text_DawnChorusThanks, MSGBOX_DEFAULT
	release
	end

Dreamwake_EventScript_DawnChorusAlreadyGiven::
	msgbox Dreamwake_Text_DawnChorusAlreadyGiven, MSGBOX_DEFAULT
	release
	end

Dreamwake_EventScript_DawnChorusWrongTime::
	msgbox Dreamwake_Text_DawnChorusWrongTime, MSGBOX_DEFAULT
	release
	end

Dreamwake_EventScript_DawnChorusCycleBroken::
	msgbox Dreamwake_Text_DawnChorusCycleBroken, MSGBOX_DEFAULT
	release
	end

Dreamwake_Text_DawnChorusMorning:
	.string "Listen to that! The REVEILLARK flock\n"
	.string "is singing across the treetops.\p"
	.string "They always drop something nice\n"
	.string "during the dawn chorus. Here, take\l"
	.string "what I found this morning!$"

Dreamwake_Text_DawnChorusThanks:
	.string "Nothing wakes up CANOPY REST and\n"
	.string "ROUTE 119 like a morning song.$"

Dreamwake_Text_DawnChorusAlreadyGiven:
	.string "The REVEILLARK flock is settling\n"
	.string "down now. Come listen again\l"
	.string "tomorrow morning!$"

Dreamwake_Text_DawnChorusWrongTime:
	.string "A flock of REVEILLARK sings over\n"
	.string "ROUTE 119 and CANOPY REST every morning.\p"
	.string "Come back after sunrise if you want\n"
	.string "to hear the dawn chorus!$"

Dreamwake_Text_DawnChorusCycleBroken:
	.string "With the sky stuck like this, the\n"
	.string "REVEILLARK flock won't sing.\p"
	.string "I hope dawn comes back properly\n"
	.string "soon…$"

@ =============================================================================
@ 2. Slateport night market (Slateport City, evening)
@ =============================================================================
Dreamwake_EventScript_SlateportNightMarket::
	lock
	faceplayer
	callnative Script_GetBrokenCycle
	goto_if_ne VAR_RESULT, 0, Dreamwake_EventScript_NightMarketCycleBroken
	@ Open 6 PM to 9:59 PM ("evening" alone is only one hour).
	callnative Script_GetClockHour
	goto_if_lt VAR_RESULT, 18, Dreamwake_EventScript_NightMarketClosed
	goto_if_ge VAR_RESULT, 22, Dreamwake_EventScript_NightMarketClosed
	message Dreamwake_Text_NightMarketWelcome
	waitmessage
	callnative Script_GetClockDayParity
	goto_if_eq VAR_RESULT, 1, Dreamwake_EventScript_NightMarketStockB
	pokemart Dreamwake_Pokemart_NightMarketA
	msgbox Dreamwake_Text_NightMarketGoodbye, MSGBOX_DEFAULT
	release
	end

Dreamwake_EventScript_NightMarketStockB::
	pokemart Dreamwake_Pokemart_NightMarketB
	msgbox Dreamwake_Text_NightMarketGoodbye, MSGBOX_DEFAULT
	release
	end

Dreamwake_EventScript_NightMarketClosed::
	msgbox Dreamwake_Text_NightMarketClosed, MSGBOX_DEFAULT
	release
	end

Dreamwake_EventScript_NightMarketCycleBroken::
	msgbox Dreamwake_Text_NightMarketCycleBroken, MSGBOX_DEFAULT
	release
	end

	.align 2
Dreamwake_Pokemart_NightMarketA:
	.2byte ITEM_DUSK_BALL
	.2byte ITEM_DREAM_BALL
	.2byte ITEM_AWAKENING
	.2byte ITEM_CHESTO_BERRY
	.2byte ITEM_BLUE_FLUTE
	.2byte ITEM_SPELL_TAG
	.2byte ITEM_MENTAL_HERB
	pokemartlistend

	.align 2
Dreamwake_Pokemart_NightMarketB:
	.2byte ITEM_DUSK_BALL
	.2byte ITEM_DREAM_BALL
	.2byte ITEM_AWAKENING
	.2byte ITEM_CHESTO_BERRY
	.2byte ITEM_BLUE_FLUTE
	.2byte ITEM_BRIGHT_POWDER
	.2byte ITEM_WIDE_LENS
	.2byte ITEM_SOOTHE_BELL
	pokemartlistend

Dreamwake_Text_NightMarketWelcome:
	.string "Welcome to the dusk stall!\n"
	.string "Stock changes by the day. Browse?$"

Dreamwake_Text_NightMarketGoodbye:
	.string "Safe travels through the dusk!$"

Dreamwake_Text_NightMarketClosed:
	.string "I only unpack my lantern stall\n"
	.string "from 6 to 10 in the evening.\p"
	.string "Stop by at evening for DUSK and\n"
	.string "DREAM BALLS and sleepy-time goods!$"

Dreamwake_Text_NightMarketCycleBroken:
	.string "Can't tell when evening even is\n"
	.string "while the sky's frozen like this.\p"
	.string "My dusk stall's closed until the\n"
	.string "cycle moves again.$"

@ =============================================================================
@ 3. Dozecub shrine (Route 120, morning and night)
@ =============================================================================
Dreamwake_EventScript_DozecubShrineAcolyte::
	lock
	faceplayer
	callnative Script_GetBrokenCycle
	goto_if_ne VAR_RESULT, 0, Dreamwake_EventScript_DozecubShrineCycleBroken
	dotimebasedevents
	gettimeofday
	goto_if_eq VAR_0x8000, TIME_MORNING, Dreamwake_EventScript_DozecubShrineMorning
	goto_if_eq VAR_0x8000, TIME_NIGHT, Dreamwake_EventScript_DozecubShrineNight
	msgbox Dreamwake_Text_DozecubShrineDay, MSGBOX_DEFAULT
	release
	end

Dreamwake_EventScript_DozecubShrineMorning::
	goto_if_set FLAG_DAILY_DOZECUB_SHRINE_BERRY, Dreamwake_EventScript_DozecubShrineAlreadyGiven
	msgbox Dreamwake_Text_DozecubShrineMorningOffer, MSGBOX_DEFAULT
	random 4
	switch VAR_RESULT
	case 0, Dreamwake_EventScript_DozecubShrineGiveChesto
	case 1, Dreamwake_EventScript_DozecubShrineGiveLum
	case 2, Dreamwake_EventScript_DozecubShrineGiveSitrus
	goto Dreamwake_EventScript_DozecubShrineGiveLeppa
	end

Dreamwake_EventScript_DozecubShrineGiveChesto::
	giveitem ITEM_CHESTO_BERRY
	goto Dreamwake_EventScript_DozecubShrineFinishGift
	end

Dreamwake_EventScript_DozecubShrineGiveLum::
	giveitem ITEM_LUM_BERRY
	goto Dreamwake_EventScript_DozecubShrineFinishGift
	end

Dreamwake_EventScript_DozecubShrineGiveSitrus::
	giveitem ITEM_SITRUS_BERRY
	goto Dreamwake_EventScript_DozecubShrineFinishGift
	end

Dreamwake_EventScript_DozecubShrineGiveLeppa::
	giveitem ITEM_LEPPA_BERRY
	goto Dreamwake_EventScript_DozecubShrineFinishGift
	end

Dreamwake_EventScript_DozecubShrineFinishGift::
	goto_if_eq VAR_RESULT, FALSE, Common_EventScript_ShowBagIsFull
	setflag FLAG_DAILY_DOZECUB_SHRINE_BERRY
	msgbox Dreamwake_Text_DozecubShrineMorningDone, MSGBOX_DEFAULT
	release
	end

Dreamwake_EventScript_DozecubShrineAlreadyGiven::
	msgbox Dreamwake_Text_DozecubShrineAlreadyGiven, MSGBOX_DEFAULT
	release
	end

Dreamwake_EventScript_DozecubShrineNight::
	msgbox Dreamwake_Text_DozecubShrineNight, MSGBOX_DEFAULT
	release
	end

Dreamwake_EventScript_DozecubShrineCycleBroken::
	msgbox Dreamwake_Text_DozecubShrineCycleBroken, MSGBOX_DEFAULT
	release
	end

Dreamwake_Text_DozecubShrineMorningOffer:
	.string "At dawn we pray at DOZECUB's shrine\n"
	.string "and share a berry offering.\p"
	.string "Please, take today's berry for\n"
	.string "your journey.$"

Dreamwake_Text_DozecubShrineMorningDone:
	.string "May your POKéMON rest well and\n"
	.string "wake strong.$"

Dreamwake_Text_DozecubShrineAlreadyGiven:
	.string "Today's dawn offering has already\n"
	.string "been shared.\p"
	.string "Return tomorrow morning, or stop by\n"
	.string "at night when the lanterns glow.$"

Dreamwake_Text_DozecubShrineNight:
	.string "See how the shrine lanterns glow\n"
	.string "after dark?\p"
	.string "People whisper that a DREAM\n"
	.string "MUNCHLAX wanders near the offerings\l"
	.string "on quiet nights like this.$"

Dreamwake_Text_DozecubShrineDay:
	.string "We tend DOZECUB's shrine all day.\p"
	.string "At dawn we share an offering berry,\n"
	.string "and at night we light the lanterns.$"

Dreamwake_Text_DozecubShrineCycleBroken:
	.string "Our dawn prayers wait on the sun,\n"
	.string "and our lanterns wait on the dark.\p"
	.string "While the sky stands still, the\n"
	.string "shrine keeps silent.$"

@ =============================================================================
@ 4. Stargazing (Mossdeep Space Center 2F, night)
@ =============================================================================
Dreamwake_EventScript_SpaceCenterStargazer::
	lock
	faceplayer
	goto_if_set FLAG_SYS_GAME_CLEAR, Dreamwake_EventScript_StargazerCheckCycle
	goto_if_eq VAR_MOSSDEEP_CITY_STATE, 2, Dreamwake_EventScript_StargazerRaid
Dreamwake_EventScript_StargazerCheckCycle:
	callnative Script_GetBrokenCycle
	goto_if_ne VAR_RESULT, 0, Dreamwake_EventScript_StargazerCycleBroken
	dotimebasedevents
	gettimeofday
	goto_if_ne VAR_0x8000, TIME_NIGHT, Dreamwake_EventScript_StargazerDay
	goto_if_set FLAG_DAILY_SPACE_CENTER_STARGAZING, Dreamwake_EventScript_StargazerAlreadyGiven
	random 10
	goto_if_eq VAR_RESULT, 0, Dreamwake_EventScript_StargazerLuckyMoonStone
	msgbox Dreamwake_Text_StargazerStardust, MSGBOX_DEFAULT
	giveitem ITEM_STARDUST
	goto_if_eq VAR_RESULT, FALSE, Common_EventScript_ShowBagIsFull
	setflag FLAG_DAILY_SPACE_CENTER_STARGAZING
	msgbox Dreamwake_Text_StargazerAfterGift, MSGBOX_DEFAULT
	release
	end

Dreamwake_EventScript_StargazerLuckyMoonStone::
	msgbox Dreamwake_Text_StargazerMoonStone, MSGBOX_DEFAULT
	giveitem ITEM_MOON_STONE
	goto_if_eq VAR_RESULT, FALSE, Common_EventScript_ShowBagIsFull
	setflag FLAG_DAILY_SPACE_CENTER_STARGAZING
	msgbox Dreamwake_Text_StargazerAfterGift, MSGBOX_DEFAULT
	release
	end

Dreamwake_EventScript_StargazerAlreadyGiven::
	msgbox Dreamwake_Text_StargazerAlreadyGiven, MSGBOX_DEFAULT
	release
	end

Dreamwake_EventScript_StargazerDay::
	msgbox Dreamwake_Text_StargazerDay, MSGBOX_DEFAULT
	release
	end

Dreamwake_EventScript_StargazerCycleBroken::
	msgbox Dreamwake_Text_StargazerCycleBroken, MSGBOX_DEFAULT
	release
	end

Dreamwake_EventScript_StargazerRaid::
	msgbox Dreamwake_Text_StargazerRaid, MSGBOX_DEFAULT
	release
	end

Dreamwake_Text_StargazerStardust:
	.string "The night sky over STARGAZE is\n"
	.string "crystal clear tonight!\p"
	.string "A tiny meteor shower left this\n"
	.string "STARDUST on the observation deck.\l"
	.string "You can have it!$"

Dreamwake_Text_StargazerMoonStone:
	.string "Whoa, what a lucky night! A bright\n"
	.string "meteor just streaked past the moon!\p"
	.string "I found a whole MOON STONE out on\n"
	.string "the observation deck. Take it!$"

Dreamwake_Text_StargazerAfterGift:
	.string "Come stargaze with me again\n"
	.string "tomorrow night!$"

Dreamwake_Text_StargazerAlreadyGiven:
	.string "I already gave you tonight's\n"
	.string "stargazing find.\p"
	.string "Drop by again tomorrow night!$"

Dreamwake_Text_StargazerDay:
	.string "I love watching the stars from up here\n"
	.string "at the OBSERVATORY.\p"
	.string "Come back at night and we'll see what\n"
	.string "falls from the sky!$"

Dreamwake_Text_StargazerCycleBroken:
	.string "The sky is frozen right now, so\n"
	.string "there's no proper stargazing.\p"
	.string "Let's wait until day and night\n"
	.string "turn normally again.$"

Dreamwake_Text_StargazerRaid:
	.string "Ack! Now is definitely not the\n"
	.string "time for stargazing!$"

@ =============================================================================
@ 5. Night shift nurse (Petalburg, Mauville, Lilycove Pokémon Centers, night)
@ =============================================================================
Dreamwake_EventScript_SetNightShiftNocturse::
	setflag FLAG_TEMP_8
	callnative Script_GetBrokenCycle
	goto_if_ne VAR_RESULT, 0, Common_EventScript_NopReturn
	gettimeofday
	goto_if_ne VAR_0x8000, TIME_NIGHT, Common_EventScript_NopReturn
	clearflag FLAG_TEMP_8
	return

Dreamwake_EventScript_NightShiftNocturse::
	lock
	faceplayer
	waitse
	playmoncry SPECIES_NOCTURSE, CRY_MODE_NORMAL
	msgbox Dreamwake_Text_NightShiftNocturse, MSGBOX_DEFAULT
	waitmoncry
	release
	end

Dreamwake_Text_NightShiftNocturse:
	.string "NOCTURSE sways its blue lantern\n"
	.string "softly beside the counter.\p"
	.string "It helps the nurse through the\n"
	.string "night shift, watching over anyone\l"
	.string "still weary from the Long Sleep.$"

@ =============================================================================
@ 6. Sundial Spire light (Sky Pillar Top, postgame only, noon and midnight)
@ =============================================================================
Dreamwake_EventScript_SetSundialSpireLight::
	setflag FLAG_TEMP_8
	goto_if_unset FLAG_SYS_GAME_CLEAR, Common_EventScript_NopReturn
	clearflag FLAG_TEMP_8
	return

Dreamwake_EventScript_SundialSpireLight::
	lock
	callnative Script_GetBrokenCycle
	goto_if_ne VAR_RESULT, 0, Dreamwake_EventScript_SundialCycleBroken
	dotimebasedevents
	goto_if_set FLAG_DAILY_SUNDIAL_SPIRE_LIGHT, Dreamwake_EventScript_SundialAlreadyGiven
	callnative Script_GetClockHour
	goto_if_ge VAR_RESULT, 11, Dreamwake_EventScript_SundialCheckNoonUpper
	goto_if_le VAR_RESULT, 1, Dreamwake_EventScript_SundialMidnight
	goto Dreamwake_EventScript_SundialWrongHour
	end

Dreamwake_EventScript_SundialCheckNoonUpper::
	goto_if_le VAR_RESULT, 13, Dreamwake_EventScript_SundialNoon
	goto_if_ge VAR_RESULT, 23, Dreamwake_EventScript_SundialMidnight
	goto Dreamwake_EventScript_SundialWrongHour
	end

Dreamwake_EventScript_SundialNoon::
	waitse
	playmoncry SPECIES_CIRCADRA, CRY_MODE_NORMAL
	msgbox Dreamwake_Text_SundialNoonEcho, MSGBOX_DEFAULT
	waitmoncry
	giveitem ITEM_SUN_STONE
	goto_if_eq VAR_RESULT, FALSE, Common_EventScript_ShowBagIsFull
	setflag FLAG_DAILY_SUNDIAL_SPIRE_LIGHT
	release
	end

Dreamwake_EventScript_SundialMidnight::
	waitse
	playmoncry SPECIES_CIRCADRA, CRY_MODE_NORMAL
	msgbox Dreamwake_Text_SundialMidnightEcho, MSGBOX_DEFAULT
	waitmoncry
	giveitem ITEM_MOON_STONE
	goto_if_eq VAR_RESULT, FALSE, Common_EventScript_ShowBagIsFull
	setflag FLAG_DAILY_SUNDIAL_SPIRE_LIGHT
	release
	end

Dreamwake_EventScript_SundialAlreadyGiven::
	msgbox Dreamwake_Text_SundialAlreadyGiven, MSGBOX_DEFAULT
	release
	end

Dreamwake_EventScript_SundialWrongHour::
	msgbox Dreamwake_Text_SundialWrongHour, MSGBOX_DEFAULT
	release
	end

Dreamwake_EventScript_SundialCycleBroken::
	msgbox Dreamwake_Text_SundialCycleBroken, MSGBOX_DEFAULT
	release
	end

Dreamwake_Text_SundialNoonEcho:
	.string "The summit sundial blazes in the\n"
	.string "high noon light!\p"
	.string "An echo of CIRCADRA's Day Form\n"
	.string "shimmers and leaves a warm stone.$"

Dreamwake_Text_SundialMidnightEcho:
	.string "The summit sundial gleams under\n"
	.string "the midnight sky!\p"
	.string "An echo of CIRCADRA's Night Form\n"
	.string "shimmers and leaves a pale stone.$"

Dreamwake_Text_SundialAlreadyGiven:
	.string "The sundial's light is quiet now.\n"
	.string "Return tomorrow at noon or midnight.$"

Dreamwake_Text_SundialWrongHour:
	.string "A faint light rests on the sundial.\n"
	.string "Its shadow is slanted.\p"
	.string "It seems to shine strongest near\n"
	.string "noon and midnight.$"

Dreamwake_Text_SundialCycleBroken:
	.string "The sundial is dull and still while\n"
	.string "the day-night cycle is broken.$"

@ =============================================================================
@ 7. Faction patrols (Slateport Lullaby at night, Lavaridge Dawnwatch at morning)
@    Postgame only (FLAG_SYS_GAME_CLEAR). Talk only, no battles.
@ =============================================================================
Dreamwake_EventScript_SetSlateportLullabyPatrol::
	setflag FLAG_TEMP_8
	goto_if_unset FLAG_SYS_GAME_CLEAR, Common_EventScript_NopReturn
	callnative Script_GetBrokenCycle
	goto_if_ne VAR_RESULT, 0, Common_EventScript_NopReturn
	gettimeofday
	goto_if_ne VAR_0x8000, TIME_NIGHT, Common_EventScript_NopReturn
	clearflag FLAG_TEMP_8
	return

Dreamwake_EventScript_SlateportLullabyPatrol::
	msgbox Dreamwake_Text_SlateportLullabyPatrol, MSGBOX_NPC
	end

Dreamwake_Text_SlateportLullabyPatrol:
	.string "Evening, Champion. Don't worry, we\n"
	.string "aren't causing trouble anymore.\p"
	.string "The LULLABY walks a quiet night\n"
	.string "patrol in EQUINOX now, making\l"
	.string "sure folks get home to rest.\p"
	.string "No battles on duty! If you want a\n"
	.string "match, LETHE and the others still\l"
	.string "welcome rematches at the SANCTUARY.$"

Dreamwake_EventScript_SetLavaridgeDawnwatchPatrol::
	setflag FLAG_TEMP_8
	goto_if_unset FLAG_SYS_GAME_CLEAR, Common_EventScript_NopReturn
	callnative Script_GetBrokenCycle
	goto_if_ne VAR_RESULT, 0, Common_EventScript_NopReturn
	gettimeofday
	goto_if_ne VAR_0x8000, TIME_MORNING, Common_EventScript_NopReturn
	clearflag FLAG_TEMP_8
	return

Dreamwake_EventScript_LavaridgeDawnwatchPatrol::
	msgbox Dreamwake_Text_LavaridgeDawnwatchPatrol, MSGBOX_NPC
	end

Dreamwake_Text_LavaridgeDawnwatchPatrol:
	.string "Morning, Champion! The DAWNWATCH\n"
	.string "runs a sunrise patrol here now.\p"
	.string "We check the mountain roads and\n"
	.string "help early travelers get moving.\p"
	.string "No fights in town. If you want a\n"
	.string "rematch, DAWSON and the admins are\l"
	.string "back at the VAULT.$"

@ =============================================================================
@ 8. Evening tide (Pacifidlog Town / Route 132, evening tip)
@ =============================================================================
Dreamwake_EventScript_PacifidlogEveningTide::
	lock
	faceplayer
	callnative Script_GetBrokenCycle
	goto_if_ne VAR_RESULT, 0, Dreamwake_EventScript_EveningTideCycleBroken
	@ 6 PM to 9:59 PM, same as the night market ("evening" alone is only one hour).
	callnative Script_GetClockHour
	goto_if_lt VAR_RESULT, 18, Dreamwake_EventScript_EveningTideWrongTime
	goto_if_ge VAR_RESULT, 22, Dreamwake_EventScript_EveningTideWrongTime
	msgbox Dreamwake_Text_EveningTideTip, MSGBOX_DEFAULT
	release
	end

Dreamwake_EventScript_EveningTideWrongTime::
	msgbox Dreamwake_Text_EveningTideWrongTime, MSGBOX_DEFAULT
	release
	end

Dreamwake_EventScript_EveningTideCycleBroken::
	msgbox Dreamwake_Text_EveningTideCycleBroken, MSGBOX_DEFAULT
	release
	end

Dreamwake_Text_EveningTideTip:
	.string "Feel that breeze? That's the\n"
	.string "evening tide turning!\p"
	.string "Around dusk, the fast currents\n"
	.string "between DRIFTWAKE and ROUTE 132\l"
	.string "settle down just enough for rare\l"
	.string "POKéMON to rise near the surface.\p"
	.string "Old anglers swear it's the finest\n"
	.string "time to cast a line out west.$"

Dreamwake_Text_EveningTideWrongTime:
	.string "The currents between DRIFTWAKE and\n"
	.string "ROUTE 132 run wild most of the day.\p"
	.string "Come stand on this dock between\n"
	.string "6 and 10 in the evening to see\l"
	.string "the evening tide calm down.$"

Dreamwake_Text_EveningTideCycleBroken:
	.string "The tide's all out of sorts while\n"
	.string "the sky won't turn.\p"
	.string "There's no proper evening tide\n"
	.string "until the sun and moon move again.$"

@ =============================================================================
@ Twilight mist on the strait (Stargaze City, Routes 124-125): evening and night.
@ Call before the abnormal weather check so the legends' clash still wins.
@ =============================================================================
Dreamwake_EventScript_TwilightStraitMist::
	dotimebasedevents
	gettimeofday
	goto_if_eq VAR_0x8000, TIME_EVENING, Dreamwake_EventScript_SetTwilightStraitMist
	goto_if_eq VAR_0x8000, TIME_NIGHT, Dreamwake_EventScript_SetTwilightStraitMist
	return

Dreamwake_EventScript_SetTwilightStraitMist::
	setweather WEATHER_FOG_HORIZONTAL
	return
