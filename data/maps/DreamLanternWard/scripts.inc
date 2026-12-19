@ Pokémon Dreamwake: The Lantern Ward, the third dream of the Dream Realm.
@ A dream copy of the old ward on the Sleep Research Institute's 2F (rift at 7,6).
@ Every floor tile has wild Pokémon here (DreamRealm_IsWildTile).
@ The dreamer is WREN, one of the ten-year Long Sleep patients. The ghost nurse Bandwisp walks the ward.

DreamLanternWard_MapScripts::
	.byte 0

DreamLanternWard_EventScript_Noel::
	trainerbattle_single TRAINER_DREAMER_NOEL, DreamLanternWard_Text_NoelIntro, DreamLanternWard_Text_NoelDefeat
	msgbox DreamLanternWard_Text_NoelPostBattle, MSGBOX_AUTOCLOSE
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
	msgbox DreamLanternWard_Text_WrenAfter, MSGBOX_DEFAULT
	release
	end

DreamLanternWard_Text_NoelIntro:
	.string "I study sleep for a living. Imagine my\n"
	.string "joy at finally getting some!$"

DreamLanternWard_Text_NoelDefeat:
	.string "I'll write this loss up in my dream\n"
	.string "journal…$"

DreamLanternWard_Text_NoelPostBattle:
	.string "The pillows keep floating off the\n"
	.string "beds. Nobody in here minds.$"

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
