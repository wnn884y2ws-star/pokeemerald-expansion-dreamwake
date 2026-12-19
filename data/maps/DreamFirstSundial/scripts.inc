@ Pokémon Dreamwake: The First Sundial, the second dream of the Dream Realm.
@ A dream copy of the desert on Route 111, opened at night at the Desert Ruins door (rift at 29,88).
@ The dreamer is an ancient sleeper, the SUNDIAL KEEPER, who watched Circadra being sealed away.

DreamFirstSundial_MapScripts::
	.byte 0

DreamFirstSundial_EventScript_Dustin::
	trainerbattle_single TRAINER_DREAMER_DUSTIN, DreamFirstSundial_Text_DustinIntro, DreamFirstSundial_Text_DustinDefeat
	msgbox DreamFirstSundial_Text_DustinPostBattle, MSGBOX_AUTOCLOSE
	end

DreamFirstSundial_EventScript_Keeper::
	lock
	faceplayer
	goto_if_set FLAG_DREAM_SUNDIAL_COMPLETE, DreamFirstSundial_EventScript_KeeperAfter
	msgbox DreamFirstSundial_Text_KeeperWho, MSGBOX_DEFAULT
	msgbox DreamFirstSundial_Text_KeeperSealing, MSGBOX_DEFAULT
	giveitem ITEM_GNOMON_SHARD
	goto_if_eq VAR_RESULT, FALSE, Common_EventScript_ShowBagIsFull
	setflag FLAG_DREAM_SUNDIAL_COMPLETE
	msgbox DreamFirstSundial_Text_KeeperFarewell, MSGBOX_DEFAULT
	closemessage
	msgbox DreamWhisperingWoods_Text_DreamFades, MSGBOX_DEFAULT
	closemessage
	goto DreamRealm_EventScript_WakeAtRift

DreamFirstSundial_EventScript_KeeperAfter::
	msgbox DreamFirstSundial_Text_KeeperAfter, MSGBOX_DEFAULT
	release
	end

DreamFirstSundial_Text_DustinIntro:
	.string "These ruins aren't sealed in here!\n"
	.string "I've dreamed of digging them up for\l"
	.string "years. Nobody's taking my spot!$"

DreamFirstSundial_Text_DustinDefeat:
	.string "Dug myself right into a hole…$"

DreamFirstSundial_Text_DustinPostBattle:
	.string "See that clock over the door? It only\n"
	.string "has one hand. It points at the sun,\l"
	.string "even though there isn't one.$"

DreamFirstSundial_Text_KeeperWho:
	.string "…A waking one. It has been a long\n"
	.string "time since anyone walked this sand.\p"
	.string "I kept the first sundial, when this\n"
	.string "desert was a city of hours.$"

DreamFirstSundial_Text_KeeperSealing:
	.string "I saw the great serpent of day and\n"
	.string "night, CIRCADRA, led into the spire.\p"
	.string "The people feared a world that never\n"
	.string "rested, and one that never woke.\p"
	.string "So they stopped the sundial, and the\n"
	.string "serpent slept with it.\p"
	.string "I fell asleep beside it, and I have\n"
	.string "dreamed this sand ever since.\p"
	.string "Take this. It broke off the sundial\n"
	.string "the day it stopped.$"

DreamFirstSundial_Text_KeeperFarewell:
	.string "If the sundial ever turns again, the\n"
	.string "serpent will wake. Be ready for it.$"

DreamFirstSundial_Text_KeeperAfter:
	.string "SUNDIAL KEEPER: The sun in here never\n"
	.string "moves. Still, I keep watching it.$"
