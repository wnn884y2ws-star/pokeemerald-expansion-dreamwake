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
	copyvar VAR_DREAM_RIFT, VAR_0x8004
	playse SE_WARP_IN
	switch VAR_DREAM_RIFT
	case DREAM_RIFT_PETALBURG_WOODS, DreamRealm_EventScript_EnterWhisperingWoods
	releaseall
	end

DreamRealm_EventScript_EnterWhisperingWoods::
	warp MAP_DREAM_WHISPERING_WOODS, 34, 9
	waitstate
	end

DreamRealm_EventScript_Release::
	releaseall
	end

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
	@ No rift remembered (should not happen): wake in the woods.
	goto DreamRealm_EventScript_WakeInPetalburgWoods

DreamRealm_EventScript_WakeInPetalburgWoods::
	setvar VAR_DREAM_RIFT, DREAM_RIFT_NONE
	warp MAP_PETALBURG_WOODS, 34, 9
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
