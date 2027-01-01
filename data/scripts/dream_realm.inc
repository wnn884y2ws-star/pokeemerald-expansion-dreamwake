@ Pokémon Dreamwake: the Dream Realm.
@ The Lucid Lens opens a dream at night when you stand on a rift (see src/dream_realm.c),
@ and wakes you up when you use it inside a dream.

@ VAR_0x8004 = the DREAM_RIFT_* you are standing on.
DreamRealm_EventScript_LensAtRift::
	lockall
	callnative DreamRealm_CanFastTravelFromRift
	goto_if_eq VAR_RESULT, TRUE, DreamRealm_EventScript_ClearedRiftNetwork
	gettimeofday
	goto_if_eq VAR_0x8000, TIME_NIGHT, DreamRealm_EventScript_RiftIsOpen
	goto_if_eq VAR_0x8000, TIME_EVENING, DreamRealm_EventScript_RiftIsOpen
	msgbox DreamRealm_Text_OnlyDaylight, MSGBOX_DEFAULT
	releaseall
	end

DreamRealm_EventScript_ClearedRiftNetwork::
	playse SE_M_SING
	gettimeofday
	goto_if_eq VAR_0x8000, TIME_NIGHT, DreamRealm_EventScript_ClearedRiftNight
	goto_if_eq VAR_0x8000, TIME_EVENING, DreamRealm_EventScript_ClearedRiftNight
	@ Daytime: entering a dream still needs evening/night, but fast-travel works any time.
	message DreamRealm_Text_DaylightNetwork
	waitmessage
	goto DreamRealm_EventScript_ChooseDestination

DreamRealm_EventScript_ClearedRiftNight::
	message DreamRealm_Text_RiftNetworkChoice
	waitmessage
	dynmultichoice 0, 0, FALSE, 3, 0, DYN_MULTICHOICE_CB_NONE, DreamRealm_Text_ChoiceEnterDream, DreamRealm_Text_ChoiceTravelDream, DreamRealm_Text_Cancel
	switch VAR_RESULT
	case 0, DreamRealm_EventScript_CloseAndEnterRift
	case 1, DreamRealm_EventScript_PromptChooseDestination
	closemessage
	releaseall
	end

DreamRealm_EventScript_CloseAndEnterRift::
	closemessage
	goto DreamRealm_EventScript_EnterRiftByVar

DreamRealm_EventScript_RiftIsOpen::
	playse SE_M_SING
	msgbox DreamRealm_Text_RiftShimmers, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, DreamRealm_EventScript_Release
DreamRealm_EventScript_EnterRiftByVar::
	switch VAR_0x8004
	case DREAM_RIFT_PETALBURG_WOODS, DreamRealm_EventScript_EnterWhisperingWoods
	case DREAM_RIFT_DESERT_RUINS, DreamRealm_EventScript_EnterFirstSundial
	case DREAM_RIFT_SLEEP_INSTITUTE, DreamRealm_EventScript_EnterLanternWard
	case DREAM_RIFT_DOZECUB_SHRINE, DreamRealm_EventScript_EnterSaintsDream
	case DREAM_RIFT_MT_PYRE_SUMMIT, DreamRealm_EventScript_EnterFieldsOfRest
	case DREAM_RIFT_LETHE_CLINIC, DreamRealm_EventScript_EnterMatronsDaughter
	releaseall
	end

DreamRealm_EventScript_StepIn::
	copyvar VAR_DREAM_RIFT, VAR_0x8004
	playse SE_WARP_IN
	return

DreamRealm_EventScript_EnterWhisperingWoods::
	call_if_unset FLAG_DREAM_BALLS_WOODS, DreamRealm_EventScript_DreamBallsWhisperingWoods
	call DreamRealm_EventScript_StepIn
	warp MAP_DREAM_WHISPERING_WOODS, 34, 9
	waitstate
	end

@ Each later dream only lets you in once you are strong enough for it.
DreamRealm_EventScript_EnterFirstSundial::
	goto_if_unset FLAG_BADGE04_GET, DreamRealm_EventScript_RiftTooDeep
	call_if_unset FLAG_DREAM_BALLS_SUNDIAL, DreamRealm_EventScript_DreamBallsFirstSundial
	call DreamRealm_EventScript_StepIn
	warp MAP_DREAM_FIRST_SUNDIAL, 29, 88
	waitstate
	end

DreamRealm_EventScript_EnterLanternWard::
	goto_if_unset FLAG_BADGE05_GET, DreamRealm_EventScript_RiftTooDeep
	call_if_unset FLAG_DREAM_BALLS_WARD, DreamRealm_EventScript_DreamBallsLanternWard
	call DreamRealm_EventScript_StepIn
	warp MAP_DREAM_LANTERN_WARD, 7, 6
	waitstate
	end

DreamRealm_EventScript_EnterSaintsDream::
	goto_if_unset FLAG_BADGE06_GET, DreamRealm_EventScript_RiftTooDeep
	call_if_unset FLAG_DREAM_BALLS_SAINT, DreamRealm_EventScript_DreamBallsSaintsDream
	call DreamRealm_EventScript_StepIn
	warp MAP_DREAM_SAINTS_DREAM, 36, 90
	waitstate
	end

@ Opens once the Dream Pearl and Dawn Ember have been stolen from the summit.
DreamRealm_EventScript_EnterFieldsOfRest::
	goto_if_lt VAR_MT_PYRE_STATE, 1, DreamRealm_EventScript_RiftTooDeep
	call_if_unset FLAG_DREAM_BALLS_FIELDS, DreamRealm_EventScript_DreamBallsFieldsOfRest
	call DreamRealm_EventScript_StepIn
	warp MAP_DREAM_FIELDS_OF_REST, 23, 9
	waitstate
	end

@ Postgame (D1 default): only once Circadra is caught and every other sleeper is settled.
DreamRealm_EventScript_EnterMatronsDaughter::
	goto_if_unset FLAG_DEFEATED_RAYQUAZA, DreamRealm_EventScript_RiftTooDeep
	goto_if_set FLAG_DREAM_MATRON_COMPLETE, DreamRealm_EventScript_EnterMatronsDaughterOpen
	goto_if_lt VAR_SLEEPERS_AWAKE, DREAM_SLEEPERS_BEFORE_WILLA, DreamRealm_EventScript_WillaTooDeep
DreamRealm_EventScript_EnterMatronsDaughterOpen::
	call DreamRealm_EventScript_StepIn
	warp MAP_DREAM_MATRONS_DAUGHTER, 11, 9
	waitstate
	end

DreamRealm_EventScript_WillaTooDeep::
	msgbox DreamRealm_Text_WillaTooDeep, MSGBOX_DEFAULT
	releaseall
	end

DreamRealm_EventScript_RiftTooDeep::
	msgbox DreamRealm_Text_RiftTooDeep, MSGBOX_DEFAULT
	releaseall
	end

@ A rift in the real world. It is always faintly visible; the Lucid Lens opens it at night.
DreamRealm_EventScript_RealRift::
	lockall
	checkitem ITEM_LUCID_LENS
	goto_if_eq VAR_RESULT, FALSE, DreamRealm_EventScript_RealRiftNoLens
	msgbox DreamRealm_Text_RealRiftUseLens, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, DreamRealm_EventScript_Release
	callnative DreamRealm_GetRiftAtPlayer
	goto DreamRealm_EventScript_LensAtRift

DreamRealm_EventScript_RealRiftNoLens::
	msgbox DreamRealm_Text_RealRiftNoLens, MSGBOX_DEFAULT
	releaseall
	end

@ The rift you came in through. Touching it wakes you up (or fast-travels if cleared).
DreamRealm_EventScript_RiftObject::
	lockall
	callnative DreamRealm_CanFastTravelInDream
	goto_if_eq VAR_RESULT, TRUE, DreamRealm_EventScript_InsideDreamNetwork
	msgbox DreamRealm_Text_RiftObject, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, YES, DreamRealm_EventScript_WakeAtRift
	releaseall
	end

@ Pillows, floating stones and clocks that drift through the dreams.
DreamRealm_EventScript_DreamObject::
	msgbox DreamRealm_Text_DreamObject, MSGBOX_SIGN
	end

@ Blocking stones at dream exits, doors and map edges.
DreamRealm_EventScript_DreamEdge::
	msgbox DreamRealm_Text_DreamEdge, MSGBOX_SIGN
	end

DreamRealm_EventScript_Release::
	releaseall
	end

@ Dreamwake: adds 1 to the count of Long Sleep dreamers woken or settled.
DreamRealm_EventScript_SleeperWoke::
	addvar VAR_SLEEPERS_AWAKE, 1
	return

DreamRealm_EventScript_LensWakeUp::
	lockall
	callnative DreamRealm_CanFastTravelInDream
	goto_if_eq VAR_RESULT, TRUE, DreamRealm_EventScript_InsideDreamNetwork
	msgbox DreamRealm_Text_WakeUp, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, DreamRealm_EventScript_Release
	goto DreamRealm_EventScript_WakeAtRift

DreamRealm_EventScript_InsideDreamNetwork::
	playse SE_M_SING
	message DreamRealm_Text_InsideDreamNetwork
	waitmessage
	dynmultichoice 0, 0, FALSE, 3, 0, DYN_MULTICHOICE_CB_NONE, DreamRealm_Text_ChoiceWakeUp, DreamRealm_Text_ChoiceTravelDream, DreamRealm_Text_Cancel
	switch VAR_RESULT
	case 0, DreamRealm_EventScript_CloseAndWake
	case 1, DreamRealm_EventScript_PromptChooseDestination
	closemessage
	releaseall
	end

DreamRealm_EventScript_CloseAndWake::
	closemessage
	goto DreamRealm_EventScript_WakeAtRift

DreamRealm_EventScript_PromptChooseDestination::
	message DreamRealm_Text_WhereToTravel
	waitmessage
@ VAR_0x8004 = current DREAM_RIFT_* to exclude from the destination list.
DreamRealm_EventScript_ChooseDestination::
	call_if_ne VAR_0x8004, DREAM_RIFT_PETALBURG_WOODS, DreamRealm_EventScript_PushDestWoods
	call_if_ne VAR_0x8004, DREAM_RIFT_DESERT_RUINS, DreamRealm_EventScript_PushDestSundial
	call_if_ne VAR_0x8004, DREAM_RIFT_SLEEP_INSTITUTE, DreamRealm_EventScript_PushDestWard
	call_if_ne VAR_0x8004, DREAM_RIFT_DOZECUB_SHRINE, DreamRealm_EventScript_PushDestSaint
	call_if_ne VAR_0x8004, DREAM_RIFT_MT_PYRE_SUMMIT, DreamRealm_EventScript_PushDestFields
	call_if_ne VAR_0x8004, DREAM_RIFT_LETHE_CLINIC, DreamRealm_EventScript_PushDestMatron
	dynmultipush DreamRealm_Text_Cancel, DREAM_RIFT_NONE
	dynmultistack 0, 0, FALSE, 5, FALSE, 0, DYN_MULTICHOICE_CB_NONE
	closemessage
	switch VAR_RESULT
	case DREAM_RIFT_PETALBURG_WOODS, DreamRealm_EventScript_TravelToPetalburgWoods
	case DREAM_RIFT_DESERT_RUINS, DreamRealm_EventScript_TravelToDesertRuins
	case DREAM_RIFT_SLEEP_INSTITUTE, DreamRealm_EventScript_TravelToSleepInstitute
	case DREAM_RIFT_DOZECUB_SHRINE, DreamRealm_EventScript_TravelToDozecubShrine
	case DREAM_RIFT_MT_PYRE_SUMMIT, DreamRealm_EventScript_TravelToMtPyre
	case DREAM_RIFT_LETHE_CLINIC, DreamRealm_EventScript_TravelToClinic
	releaseall
	end

DreamRealm_EventScript_PushDestWoods::
	goto_if_unset FLAG_DREAM_WOODS_COMPLETE, DreamRealm_EventScript_Return
	dynmultipush DreamRealm_Text_DestWoods, DREAM_RIFT_PETALBURG_WOODS
	return

DreamRealm_EventScript_PushDestSundial::
	goto_if_unset FLAG_DREAM_SUNDIAL_COMPLETE, DreamRealm_EventScript_Return
	dynmultipush DreamRealm_Text_DestSundial, DREAM_RIFT_DESERT_RUINS
	return

DreamRealm_EventScript_PushDestWard::
	goto_if_unset FLAG_DREAM_WARD_COMPLETE, DreamRealm_EventScript_Return
	dynmultipush DreamRealm_Text_DestWard, DREAM_RIFT_SLEEP_INSTITUTE
	return

DreamRealm_EventScript_PushDestSaint::
	goto_if_unset FLAG_DREAM_SAINT_COMPLETE, DreamRealm_EventScript_Return
	dynmultipush DreamRealm_Text_DestSaint, DREAM_RIFT_DOZECUB_SHRINE
	return

DreamRealm_EventScript_PushDestFields::
	goto_if_unset FLAG_DREAM_FIELDS_COMPLETE, DreamRealm_EventScript_Return
	dynmultipush DreamRealm_Text_DestFields, DREAM_RIFT_MT_PYRE_SUMMIT
	return

DreamRealm_EventScript_PushDestMatron::
	goto_if_unset FLAG_DREAM_MATRON_COMPLETE, DreamRealm_EventScript_Return
	dynmultipush DreamRealm_Text_DestMatron, DREAM_RIFT_LETHE_CLINIC
	return

DreamRealm_EventScript_Return::
	return

DreamRealm_EventScript_TravelToPetalburgWoods::
	setvar VAR_DREAM_RIFT, DREAM_RIFT_NONE
	warpteleport MAP_PETALBURG_WOODS, 34, 10
	waitstate
	end

DreamRealm_EventScript_TravelToDesertRuins::
	setvar VAR_DREAM_RIFT, DREAM_RIFT_NONE
	warpteleport MAP_ROUTE111, 27, 89
	waitstate
	end

DreamRealm_EventScript_TravelToSleepInstitute::
	setvar VAR_DREAM_RIFT, DREAM_RIFT_NONE
	warpteleport MAP_ROUTE119_WEATHER_INSTITUTE_2F, 6, 5
	waitstate
	end

DreamRealm_EventScript_TravelToDozecubShrine::
	setvar VAR_DREAM_RIFT, DREAM_RIFT_NONE
	warpteleport MAP_ROUTE120, 36, 87
	waitstate
	end

DreamRealm_EventScript_TravelToMtPyre::
	setvar VAR_DREAM_RIFT, DREAM_RIFT_NONE
	warpteleport MAP_MT_PYRE_SUMMIT, 25, 9
	waitstate
	end

DreamRealm_EventScript_TravelToClinic::
	setvar VAR_DREAM_RIFT, DREAM_RIFT_NONE
	warpteleport MAP_AQUA_HIDEOUT_1F, 11, 10
	waitstate
	end

@ Puts you back at the rift you came in through.
DreamRealm_EventScript_WakeAtRift::
	playse SE_WARP_OUT
	switch VAR_DREAM_RIFT
	case DREAM_RIFT_PETALBURG_WOODS, DreamRealm_EventScript_WakeInPetalburgWoods
	case DREAM_RIFT_DESERT_RUINS, DreamRealm_EventScript_WakeAtDesertRuins
	case DREAM_RIFT_SLEEP_INSTITUTE, DreamRealm_EventScript_WakeInSleepInstitute
	case DREAM_RIFT_DOZECUB_SHRINE, DreamRealm_EventScript_WakeAtDozecubShrine
	case DREAM_RIFT_MT_PYRE_SUMMIT, DreamRealm_EventScript_WakeOnMtPyre
	case DREAM_RIFT_LETHE_CLINIC, DreamRealm_EventScript_WakeInClinic
	@ No rift remembered (should not happen): wake in the woods.
	goto DreamRealm_EventScript_WakeInPetalburgWoods

DreamRealm_EventScript_WakeInPetalburgWoods::
	setvar VAR_DREAM_RIFT, DREAM_RIFT_NONE
	warp MAP_PETALBURG_WOODS, 34, 10
	waitstate
	end

DreamRealm_EventScript_WakeAtDesertRuins::
	setvar VAR_DREAM_RIFT, DREAM_RIFT_NONE
	warp MAP_ROUTE111, 27, 89
	waitstate
	end

DreamRealm_EventScript_WakeInSleepInstitute::
	setvar VAR_DREAM_RIFT, DREAM_RIFT_NONE
	warp MAP_ROUTE119_WEATHER_INSTITUTE_2F, 6, 5
	waitstate
	end

DreamRealm_EventScript_WakeAtDozecubShrine::
	setvar VAR_DREAM_RIFT, DREAM_RIFT_NONE
	warp MAP_ROUTE120, 36, 87
	waitstate
	end

DreamRealm_EventScript_WakeInClinic::
	setvar VAR_DREAM_RIFT, DREAM_RIFT_NONE
	warp MAP_AQUA_HIDEOUT_1F, 11, 10
	waitstate
	end

DreamRealm_EventScript_WakeOnMtPyre::
	setvar VAR_DREAM_RIFT, DREAM_RIFT_NONE
	warp MAP_MT_PYRE_SUMMIT, 25, 9
	waitstate
	end

DreamRealm_Text_OnlyDaylight:
	.string "You look through the LUCID LENS…\p"
	.string "Something shimmers here, but the\n"
	.string "daylight washes it out.\p"
	.string "Maybe it would show more at night.$"

DreamRealm_Text_RiftShimmers:
	.string "Through the LUCID LENS, the air ripples\n"
	.string "like the surface of a pond.\p"
	.string "Someone's dream is very close.\n"
	.string "Step inside?$"

DreamRealm_Text_WakeUp:
	.string "Look through the LUCID LENS\n"
	.string "and wake up?$"

DreamRealm_Text_RiftTooDeep:
	.string "Through the LUCID LENS, the air ripples…\p"
	.string "But this dream is too deep. It pushes\n"
	.string "you back like a strong current.\p"
	.string "Maybe once you're a stronger TRAINER.$"

DreamRealm_Text_WillaTooDeep:
	.string "Through the LUCID LENS, the air\n"
	.string "ripples…\p"
	.string "But WILLA's dream is still too deep.\n"
	.string "The rest of the LONG SLEEP is\l"
	.string "weighing it down.\p"
	.string "Maybe once every other sleeper in\n"
	.string "NOCTARA has found peace…$"

DreamRealm_Text_RiftObject:
	.string "The rift you came through hums softly.\n"
	.string "Step back through and wake up?$"

DreamRealm_Text_DreamObject:
	.string "It drifts a little, as if it isn't\n"
	.string "quite sure it's really here.$"

DreamRealm_Text_DreamEdge:
	.string "The dream fades into mist here.$"

DreamRealm_Text_RealRiftUseLens:
	.string "The air here shimmers, like heat over\n"
	.string "a road at night.\p"
	.string "Look through the LUCID LENS?$"

DreamRealm_Text_RealRiftNoLens:
	.string "The air here shimmers, like heat\n"
	.string "over a road at night.\p"
	.string "It's a DREAM RIFT. Something is on\n"
	.string "the other side, but you can't quite\l"
	.string "see it.\p"
	.string "Maybe the right lens would help…$"

@ Dreamwake: the first time you enter each dream, a few Dream Balls drift out of the rift,
@ so you have some before you start exploring. The Whispering Woods (first dream) gives more.
DreamRealm_EventScript_DreamBallsWhisperingWoods::
	setflag FLAG_DREAM_BALLS_WOODS
	msgbox DreamRealm_Text_DreamBallsFirst, MSGBOX_DEFAULT
	giveitem ITEM_DREAM_BALL, 5
	msgbox DreamRealm_Text_DreamBallsTip, MSGBOX_DEFAULT
	msgbox DreamRealm_Text_MemoriesTip, MSGBOX_DEFAULT
	closemessage
	return

DreamRealm_EventScript_DreamBallsFirstSundial::
	setflag FLAG_DREAM_BALLS_SUNDIAL
	goto DreamRealm_EventScript_DreamBallsThree

DreamRealm_EventScript_DreamBallsLanternWard::
	setflag FLAG_DREAM_BALLS_WARD
	goto DreamRealm_EventScript_DreamBallsThree

DreamRealm_EventScript_DreamBallsSaintsDream::
	setflag FLAG_DREAM_BALLS_SAINT
	goto DreamRealm_EventScript_DreamBallsThree

DreamRealm_EventScript_DreamBallsFieldsOfRest::
	setflag FLAG_DREAM_BALLS_FIELDS
	goto DreamRealm_EventScript_DreamBallsThree

DreamRealm_EventScript_DreamBallsThree::
	msgbox DreamRealm_Text_DreamBallsAgain, MSGBOX_DEFAULT
	giveitem ITEM_DREAM_BALL, 3
	closemessage
	return

DreamRealm_Text_DreamBallsFirst:
	.string "Something soft drifts out of the\n"
	.string "rift and lands in your hands…$"

DreamRealm_Text_DreamBallsTip:
	.string "DREAM BALLS work best on POKéMON\n"
	.string "that are fast asleep.$"

DreamRealm_Text_MemoriesTip:
	.string "Some of the clocks and pillows\n"
	.string "drifting here hold memories.\p"
	.string "Press A beside one to look closer.$"

DreamRealm_Text_DreamBallsAgain:
	.string "A few DREAM BALLS drift out of\n"
	.string "the rift to meet you…$"

DreamRealm_Text_DaylightNetwork:
	.string "Daylight washes out this dream, but\n"
	.string "cleared rifts still answer the LENS.$"

DreamRealm_Text_RiftNetworkChoice:
	.string "Through the LUCID LENS, this rift\n"
	.string "hums with other cleared dreams.$"

DreamRealm_Text_InsideDreamNetwork:
	.string "The rift hums with other cleared\n"
	.string "dreams. What will you do?$"

DreamRealm_Text_WhereToTravel:
	.string "Which cleared dream's rift will\n"
	.string "you travel to?$"

DreamRealm_Text_ChoiceEnterDream:
	.string "Enter Dream$"

DreamRealm_Text_ChoiceWakeUp:
	.string "Wake up here$"

DreamRealm_Text_ChoiceTravelDream:
	.string "Travel to another Dream$"

DreamRealm_Text_Cancel:
	.string "Cancel$"

DreamRealm_Text_DestWoods:
	.string "Whispering Woods (Stillbrook)$"

DreamRealm_Text_DestSundial:
	.string "First Sundial (Route 111)$"

DreamRealm_Text_DestWard:
	.string "Lantern Ward (Route 119)$"

DreamRealm_Text_DestSaint:
	.string "Saint's Dream (Route 120)$"

DreamRealm_Text_DestFields:
	.string "Fields of Rest (Dusk Memorial)$"

DreamRealm_Text_DestMatron:
	.string "Matron's Daughter (Moonwell)$"
