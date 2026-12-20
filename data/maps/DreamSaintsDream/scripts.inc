@ Pokémon Dreamwake: The Saint's Dream, the fourth dream of the Dream Realm.
@ Dozecub's own dream, which lingers in the moss of Route 120 even after it wakes (rift at 36,90).
@ Home of Dream Munchlax and Dream Snorlax. A great clock stands where Dozecub sleeps.

DreamSaintsDream_MapScripts::
	.byte 0

DreamSaintsDream_EventScript_Oren::
	trainerbattle_single TRAINER_DREAMER_OREN, DreamSaintsDream_Text_OrenIntro, DreamSaintsDream_Text_OrenDefeat
	msgbox DreamSaintsDream_Text_OrenPostBattle, MSGBOX_AUTOCLOSE
	end

DreamSaintsDream_EventScript_Alden::
	trainerbattle_single TRAINER_DREAMER_ALDEN, DreamSaintsDream_Text_AldenIntro, DreamSaintsDream_Text_AldenDefeat
	msgbox DreamSaintsDream_Text_AldenPostBattle, MSGBOX_AUTOCLOSE
	end

DreamSaintsDream_EventScript_Irene::
	trainerbattle_single TRAINER_DREAMER_IRENE, DreamSaintsDream_Text_IreneIntro, DreamSaintsDream_Text_IreneDefeat
	msgbox DreamSaintsDream_Text_IrenePostBattle, MSGBOX_AUTOCLOSE
	end

DreamSaintsDream_EventScript_Memory1::
	msgbox DreamSaintsDream_Text_Memory1, MSGBOX_SIGN
	end

DreamSaintsDream_EventScript_Memory2::
	msgbox DreamSaintsDream_Text_Memory2, MSGBOX_SIGN
	end

DreamSaintsDream_EventScript_Memory3::
	msgbox DreamSaintsDream_Text_Memory3, MSGBOX_SIGN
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

DreamSaintsDream_Text_AldenIntro:
	.string "I rested by the mossy shrine and\n"
	.string "the Saint lent me its quiet dream.\p"
	.string "Let's see if you can walk through\n"
	.string "its sleep without rushing.$"

DreamSaintsDream_Text_AldenDefeat:
	.string "Hah… even a big yawn couldn't slow\n"
	.string "your team down.$"

DreamSaintsDream_Text_AldenPostBattle:
	.string "The moss feels warmer here, like\n"
	.string "the Saint is guarding our naps.$"

DreamSaintsDream_Text_IreneIntro:
	.string "My pocket watch stopped the moment\n"
	.string "I knelt beside the pond.\p"
	.string "Maybe time belongs to the Saint\n"
	.string "when the sky forgets how to turn.$"

DreamSaintsDream_Text_IreneDefeat:
	.string "My watch ticked once! Just once,\n"
	.string "right when you won.$"

DreamSaintsDream_Text_IrenePostBattle:
	.string "Even asleep, DOZECUB keeps the\n"
	.string "hours steady for Route 120.$"

DreamSaintsDream_Text_Memory1:
	.string "The pillow is damp with cool dew\n"
	.string "and smells of rain-washed moss.\p"
	.string "Long before the Long Sleep, wild\n"
	.string "POKéMON curled beside the Saint.\p"
	.string "Its slow breathing turned the road\n"
	.string "into a haven from bad dreams.$"

DreamSaintsDream_Text_Memory2:
	.string "A tiny sundial spins inside the\n"
	.string "clock face, bathed in green mist.\p"
	.string "In its own dream, DOZECUB curls\n"
	.string "around a dial to hold back night.\p"
	.string "That is why people call it holy,\n"
	.string "and why waking it meant so much.$"

DreamSaintsDream_Text_Memory3:
	.string "Fluffy cloud-prints dent the pillow\n"
	.string "like a giant slept here awhile.\p"
	.string "Tired minds drift into the Saint's\n"
	.string "dream just to borrow a short rest.\p"
	.string "Yet the Saint dreams of mornings\n"
	.string "where every sleeper stretches free.$"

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
