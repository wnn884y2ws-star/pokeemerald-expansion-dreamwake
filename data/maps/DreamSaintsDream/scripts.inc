@ Pokémon Dreamwake: The Saint's Dream, the fourth dream of the Dream Realm.
@ Dozecub's own dream, which lingers in the moss of Route 120 even after it wakes (rift at 36,90).
@ Home of Dream Munchlax and Dream Snorlax. A great clock stands where Dozecub sleeps.

DreamSaintsDream_MapScripts::
	.byte 0

DreamSaintsDream_EventScript_Oren::
	trainerbattle_single TRAINER_DREAMER_OREN, DreamSaintsDream_Text_OrenIntro, DreamSaintsDream_Text_OrenDefeat
	msgbox DreamSaintsDream_Text_OrenPostBattle, MSGBOX_AUTOCLOSE
	end

DreamSaintsDream_EventScript_Saint::
	lock
	faceplayer
	playmoncry SPECIES_DOZECUB, CRY_MODE_NORMAL
	waitmoncry
	goto_if_set FLAG_DREAM_SAINT_COMPLETE, DreamSaintsDream_EventScript_SaintAfter
	msgbox DreamSaintsDream_Text_SaintSpeaks, MSGBOX_DEFAULT
	giveitem ITEM_LEFTOVERS
	goto_if_eq VAR_RESULT, FALSE, Common_EventScript_ShowBagIsFull
	setflag FLAG_DREAM_SAINT_COMPLETE
	msgbox DreamSaintsDream_Text_SaintFarewell, MSGBOX_DEFAULT
	closemessage
	msgbox DreamWhisperingWoods_Text_DreamFades, MSGBOX_DEFAULT
	closemessage
	goto DreamRealm_EventScript_WakeAtRift

DreamSaintsDream_EventScript_SaintAfter::
	msgbox DreamSaintsDream_Text_SaintAfter, MSGBOX_DEFAULT
	release
	end

DreamSaintsDream_Text_OrenIntro:
	.string "I walked here every year to pray to\n"
	.string "the Saint. Now I get to dream with it!$"

DreamSaintsDream_Text_OrenDefeat:
	.string "The Saint would tell me to take a nap\n"
	.string "and try again.$"

DreamSaintsDream_Text_OrenPostBattle:
	.string "The big sleepy ones around here only\n"
	.string "show up in this dream. They're like\l"
	.string "the Saint's dreams of its friends.$"

DreamSaintsDream_Text_SaintSpeaks:
	.string "The little moss bear yawns, and you\n"
	.string "hear its voice in your head.\p"
	.string "…Oh. You're the one who woke me.\n"
	.string "Or will wake me. It's hard to tell\l"
	.string "when, in here.\p"
	.string "I slept a long time so this road\n"
	.string "would stay quiet. I was guarding\l"
	.string "something.\p"
	.string "Here. I was saving this for later,\n"
	.string "but you'll need it more.$"

DreamSaintsDream_Text_SaintFarewell:
	.string "Sleep is a good thing. Just not\n"
	.string "forever. Remember that for me.$"

DreamSaintsDream_Text_SaintAfter:
	.string "The moss bear is snoring softly.\n"
	.string "It smiles in its sleep.$"
