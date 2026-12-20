@ Pokémon Dreamwake: The Lantern Ward, the third dream of the Dream Realm.
@ A dream copy of the old ward on the Sleep Research Institute's 2F (rift at 7,6).
@ Every floor tile has wild Pokémon here (DreamRealm_IsWildTile).
@ The dreamer is WREN, one of the ten-year Long Sleep patients. The ghost nurse Bandwisp walks the ward.
@ Postgame: once Circadra is caught, talk to WREN so Bandwisp lights the way and WREN plus two ward
@ patients follow you to the rift.
@ FLAG_TEMP_11 hides far WREN once they follow you; FLAG_TEMP_12 hides the group at the rift until then.

DreamLanternWard_MapScripts::
	map_script MAP_SCRIPT_ON_TRANSITION, DreamLanternWard_OnTransition
	.byte 0

DreamLanternWard_OnTransition:
	setflag FLAG_TEMP_12
	call_if_set FLAG_SLEEPER_WREN_AWAKE, DreamLanternWard_EventScript_HideWren
	end

DreamLanternWard_EventScript_HideWren::
	setflag FLAG_TEMP_11
	return

DreamLanternWard_EventScript_Noel::
	trainerbattle_single TRAINER_DREAMER_NOEL, DreamLanternWard_Text_NoelIntro, DreamLanternWard_Text_NoelDefeat
	msgbox DreamLanternWard_Text_NoelPostBattle, MSGBOX_AUTOCLOSE
	end

DreamLanternWard_EventScript_Mara::
	trainerbattle_single TRAINER_DREAMER_MARA, DreamLanternWard_Text_MaraIntro, DreamLanternWard_Text_MaraDefeat
	msgbox DreamLanternWard_Text_MaraPostBattle, MSGBOX_AUTOCLOSE
	end

DreamLanternWard_EventScript_Theo::
	trainerbattle_single TRAINER_DREAMER_THEO, DreamLanternWard_Text_TheoIntro, DreamLanternWard_Text_TheoDefeat
	msgbox DreamLanternWard_Text_TheoPostBattle, MSGBOX_AUTOCLOSE
	end

DreamLanternWard_EventScript_Memory1::
	msgbox DreamLanternWard_Text_Memory1, MSGBOX_SIGN
	end

DreamLanternWard_EventScript_Memory2::
	msgbox DreamLanternWard_Text_Memory2, MSGBOX_SIGN
	end

DreamLanternWard_EventScript_Memory3::
	msgbox DreamLanternWard_Text_Memory3, MSGBOX_SIGN
	end

@ The ghost nurse doing her rounds. A one-time battle at Lv30.
DreamLanternWard_EventScript_Bandwisp::
	lock
	faceplayer
	msgbox DreamLanternWard_Text_NurseRounds, MSGBOX_DEFAULT
	closemessage
	playmoncry SPECIES_BANDWISP, CRY_MODE_ENCOUNTER
	waitmoncry
	setwildbattle SPECIES_BANDWISP, 30
	dowildbattle
	removeobject LOCALID_DREAM_WARD_BANDWISP
	setflag FLAG_DREAM_WARD_BANDWISP
	release
	end

DreamLanternWard_EventScript_Wren::
	lock
	faceplayer
	goto_if_set FLAG_DREAM_WARD_COMPLETE, DreamLanternWard_EventScript_WrenAfter
	msgbox DreamLanternWard_Text_WrenHello, MSGBOX_DEFAULT
	msgbox DreamLanternWard_Text_WrenNurse, MSGBOX_DEFAULT
	giveitem ITEM_SOOTHE_BELL
	goto_if_eq VAR_RESULT, FALSE, Common_EventScript_ShowBagIsFull
	setflag FLAG_DREAM_WARD_COMPLETE
	msgbox DreamLanternWard_Text_WrenFarewell, MSGBOX_DEFAULT
	closemessage
	msgbox DreamWhisperingWoods_Text_DreamFades, MSGBOX_DEFAULT
	closemessage
	goto DreamRealm_EventScript_WakeAtRift

DreamLanternWard_EventScript_WrenAfter::
	goto_if_set FLAG_DEFEATED_RAYQUAZA, DreamLanternWard_EventScript_WrenStartWakeWalk
	msgbox DreamLanternWard_Text_WrenAfter, MSGBOX_DEFAULT
	release
	end

DreamLanternWard_EventScript_WrenStartWakeWalk::
	msgbox DreamLanternWard_Text_WrenMorningCame, MSGBOX_DEFAULT
	msgbox DreamLanternWard_Text_WrenFollow, MSGBOX_DEFAULT
	closemessage
	fadescreen FADE_TO_BLACK
	setflag FLAG_TEMP_11
	removeobject LOCALID_DREAM_WARD_WREN
	clearflag FLAG_TEMP_12
	addobject LOCALID_DREAM_WARD_WREN_AT_RIFT
	addobject LOCALID_DREAM_WARD_PATIENT1_AT_RIFT
	addobject LOCALID_DREAM_WARD_PATIENT2_AT_RIFT
	addobject LOCALID_DREAM_WARD_BANDWISP_GUIDE
	fadescreen FADE_FROM_BLACK
	msgbox DreamLanternWard_Text_WrenGoneToRift, MSGBOX_DEFAULT
	release
	end

DreamLanternWard_EventScript_WrenFollowing::
	lock
	faceplayer
	msgbox DreamLanternWard_Text_WrenAtRift, MSGBOX_DEFAULT
	release
	end

DreamLanternWard_EventScript_PatientFollowing::
	lock
	faceplayer
	msgbox DreamLanternWard_Text_PatientAtRift, MSGBOX_DEFAULT
	release
	end

DreamLanternWard_EventScript_BandwispGuide::
	lock
	faceplayer
	playmoncry SPECIES_BANDWISP, CRY_MODE_NORMAL
	msgbox DreamLanternWard_Text_BandwispGuide, MSGBOX_DEFAULT
	waitmoncry
	release
	end

@ The rift: with WREN and the two patients beside it, waking up takes all three with you.
DreamLanternWard_EventScript_Rift::
	goto_if_unset FLAG_TEMP_11, DreamRealm_EventScript_RiftObject
	goto_if_set FLAG_SLEEPER_WREN_AWAKE, DreamRealm_EventScript_RiftObject
	lock
	msgbox DreamLanternWard_Text_WakeTogether, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, DreamRealm_EventScript_Release
	msgbox DreamLanternWard_Text_WrenThanksBandwisp, MSGBOX_DEFAULT
	closemessage
	setflag FLAG_SLEEPER_WREN_AWAKE
	call DreamRealm_EventScript_SleeperWoke
	msgbox DreamWhisperingWoods_Text_DreamFades, MSGBOX_DEFAULT
	closemessage
	goto DreamRealm_EventScript_WakeAtRift

DreamLanternWard_Text_NoelIntro:
	.string "I study sleep for a living. Imagine my\n"
	.string "joy at finally getting some!$"

DreamLanternWard_Text_NoelDefeat:
	.string "I'll write this loss up in my dream\n"
	.string "journal…$"

DreamLanternWard_Text_NoelPostBattle:
	.string "The pillows keep floating off the\n"
	.string "beds. Nobody in here minds.$"

DreamLanternWard_Text_MaraIntro:
	.string "Shh… Lights-out was years ago.\n"
	.string "The lantern nurse says stay put.\p"
	.string "If you're still awake, show me you\n"
	.string "aren't just a bad dream!$"

DreamLanternWard_Text_MaraDefeat:
	.string "You're warm… like morning sunlight\n"
	.string "through the ward curtains.$"

DreamLanternWard_Text_MaraPostBattle:
	.string "Whenever I cry in the dark, a soft\n"
	.string "blue bell rings beside my pillow.$"

DreamLanternWard_Text_TheoIntro:
	.string "I came here to log the Long Sleep\n"
	.string "charts, then nodded off on shift.\p"
	.string "Now my dreams won't clock out!$"

DreamLanternWard_Text_TheoDefeat:
	.string "Note to self: losing wakes the\n"
	.string "mind faster than coffee.$"

DreamLanternWard_Text_TheoPostBattle:
	.string "Every midnight, the ghost nurse\n"
	.string "checks our beds in exact order.$"

DreamLanternWard_Text_Memory1:
	.string "The ward clock is frozen at eleven.\n"
	.string "Its tick sounds like a slow breath.\p"
	.string "The night the Long Sleep began,\n"
	.string "every patient drifted off at once.\p"
	.string "Even the doctors forgot which side\n"
	.string "of the glass was real.$"

DreamLanternWard_Text_Memory2:
	.string "A cool pillow glows faintly with\n"
	.string "pale blue lantern light.\p"
	.string "Patients remember a quiet nurse\n"
	.string "gliding from bed to bed at night.\p"
	.string "One chime of her little bell sends\n"
	.string "every nightmare running away.$"

DreamLanternWard_Text_Memory3:
	.string "A clipboard lies beside the clock,\n"
	.string "every sleeper's name ticked neatly.\p"
	.string "She kept her rounds for ten long\n"
	.string "years, refusing to leave them.\p"
	.string "At the bottom, one note remains:\n"
	.string "“Wait for dawn. Guide them out.”$"

DreamLanternWard_Text_NurseRounds:
	.string "A nurse with a lantern-pale face is\n"
	.string "doing her rounds.\p"
	.string "She looks at you as if you aren't on\n"
	.string "her list…$"

DreamLanternWard_Text_WrenHello:
	.string "Are you a new patient? You don't look\n"
	.string "sleepy at all.\p"
	.string "I'm WREN. I've been in this ward since\n"
	.string "I was little. Ten years, they say.$"

DreamLanternWard_Text_WrenNurse:
	.string "Every night a nurse with a little\n"
	.string "lantern comes by and rings a bell.\p"
	.string "Then the bad dreams go away.\p"
	.string "She left this on my bed once. I think\n"
	.string "she'd want someone awake to have it.$"

DreamLanternWard_Text_WrenFarewell:
	.string "If you see DR. SORREL out there,\n"
	.string "tell her I'm being good.$"

DreamLanternWard_Text_WrenAfter:
	.string "WREN: The nurse came by again. She\n"
	.string "asked about you.$"

DreamLanternWard_Text_WrenMorningCame:
	.string "WREN: Look! The fog in the ward is\n"
	.string "lifting… Morning really came back!\p"
	.string "The ghost nurse lit her blue lantern\n"
	.string "and gathered the other two patients.$"

DreamLanternWard_Text_WrenFollow:
	.string "WREN: We'll follow right behind you\n"
	.string "in a line. Lead us back to the rift!$"

DreamLanternWard_Text_WrenGoneToRift:
	.string "BANDWISP's blue lantern lit a path.\n"
	.string "WREN and two patients are waiting\l"
	.string "by the rift.$"

DreamLanternWard_Text_WrenAtRift:
	.string "WREN: Is that the way back to the\n"
	.string "INSTITUTE? We're all right behind you!$"

DreamLanternWard_Text_PatientAtRift:
	.string "I can almost hear DR. SORREL's voice\n"
	.string "on the other side. Take us home!$"

DreamLanternWard_Text_BandwispGuide:
	.string "The ghost nurse holds her blue\n"
	.string "lantern high, lighting the exit.$"

DreamLanternWard_Text_WakeTogether:
	.string "WREN and the two ward patients wait\n"
	.string "in a line behind you.\p"
	.string "Step through the rift together?$"

DreamLanternWard_Text_WrenThanksBandwisp:
	.string "WREN: Goodbye, Nurse! Thank you for\n"
	.string "watching over us all those years!$"
