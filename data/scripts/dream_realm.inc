@ Pokémon Dreamwake: the Dream Realm.
@ The Lucid Lens opens a dream at night when you stand on a rift (see src/dream_realm.c),
@ and wakes you up when you use it inside a dream.

@ VAR_0x8004 = the DREAM_RIFT_* you are standing on.
DreamRealm_EventScript_LensAtRift::
	lockall
	gettimeofday
	goto_if_eq VAR_0x8000, TIME_NIGHT, DreamRealm_EventScript_RiftIsOpen
	goto_if_eq VAR_0x8000, TIME_EVENING, DreamRealm_EventScript_RiftIsOpen
	msgbox DreamRealm_Text_OnlyDaylight, MSGBOX_DEFAULT
	releaseall
	end

DreamRealm_EventScript_RiftIsOpen::
	playse SE_M_SING
	msgbox DreamRealm_Text_RiftShimmers, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, DreamRealm_EventScript_Release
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
	call DreamRealm_EventScript_StepIn
	warp MAP_DREAM_WHISPERING_WOODS, 34, 9
	waitstate
	end

@ Each later dream only lets you in once you are strong enough for it.
DreamRealm_EventScript_EnterFirstSundial::
	goto_if_unset FLAG_BADGE04_GET, DreamRealm_EventScript_RiftTooDeep
	call DreamRealm_EventScript_StepIn
	warp MAP_DREAM_FIRST_SUNDIAL, 29, 88
	waitstate
	end

DreamRealm_EventScript_EnterLanternWard::
	goto_if_unset FLAG_BADGE05_GET, DreamRealm_EventScript_RiftTooDeep
	call DreamRealm_EventScript_StepIn
	warp MAP_DREAM_LANTERN_WARD, 7, 6
	waitstate
	end

DreamRealm_EventScript_EnterSaintsDream::
	goto_if_unset FLAG_BADGE06_GET, DreamRealm_EventScript_RiftTooDeep
	call DreamRealm_EventScript_StepIn
	warp MAP_DREAM_SAINTS_DREAM, 36, 90
	waitstate
	end

@ Opens once the Dream Pearl and Dawn Ember have been stolen from the summit.
DreamRealm_EventScript_EnterFieldsOfRest::
	goto_if_lt VAR_MT_PYRE_STATE, 1, DreamRealm_EventScript_RiftTooDeep
	call DreamRealm_EventScript_StepIn
	warp MAP_DREAM_FIELDS_OF_REST, 23, 9
	waitstate
	end

@ Postgame: only once Circadra is caught and night and day work again.
DreamRealm_EventScript_EnterMatronsDaughter::
	goto_if_unset FLAG_DEFEATED_RAYQUAZA, DreamRealm_EventScript_RiftTooDeep
	call DreamRealm_EventScript_StepIn
	warp MAP_DREAM_MATRONS_DAUGHTER, 11, 9
	waitstate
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

@ The rift you came in through. Touching it wakes you up.
DreamRealm_EventScript_RiftObject::
	lock
	msgbox DreamRealm_Text_RiftObject, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, YES, DreamRealm_EventScript_WakeAtRift
	release
	end

@ Pillows, floating stones and clocks that drift through the dreams.
DreamRealm_EventScript_DreamObject::
	msgbox DreamRealm_Text_DreamObject, MSGBOX_SIGN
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
	msgbox DreamRealm_Text_WakeUp, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, DreamRealm_EventScript_Release
	goto DreamRealm_EventScript_WakeAtRift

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

DreamRealm_Text_RiftObject:
	.string "The rift you came through hums softly.\n"
	.string "Step back through and wake up?$"

DreamRealm_Text_DreamObject:
	.string "It drifts a little, as if it isn't\n"
	.string "quite sure it's really here.$"

DreamRealm_Text_RealRiftUseLens:
	.string "The air here shimmers, like heat over\n"
	.string "a road at night.\p"
	.string "Look through the LUCID LENS?$"

DreamRealm_Text_RealRiftNoLens:
	.string "The air here shimmers, like heat over\n"
	.string "a road at night.\p"
	.string "Something is on the other side, but\n"
	.string "you can't quite see it.$"
