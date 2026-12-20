@ Pokémon Dreamwake: The First Sundial, the second dream of the Dream Realm.
@ A dream copy of the desert on Route 111, opened at night at the Desert Ruins door (rift at 29,88).
@ The dreamer is an ancient sleeper, the SUNDIAL KEEPER, who watched Circadra being sealed away.

DreamFirstSundial_MapScripts::
	.byte 0

DreamFirstSundial_EventScript_Dustin::
	trainerbattle_single TRAINER_DREAMER_DUSTIN, DreamFirstSundial_Text_DustinIntro, DreamFirstSundial_Text_DustinDefeat
	msgbox DreamFirstSundial_Text_DustinPostBattle, MSGBOX_AUTOCLOSE
	end

DreamFirstSundial_EventScript_Solen::
	trainerbattle_single TRAINER_DREAMER_SOLEN, DreamFirstSundial_Text_SolenIntro, DreamFirstSundial_Text_SolenDefeat
	msgbox DreamFirstSundial_Text_SolenPostBattle, MSGBOX_AUTOCLOSE
	end

DreamFirstSundial_EventScript_Amara::
	trainerbattle_single TRAINER_DREAMER_AMARA, DreamFirstSundial_Text_AmaraIntro, DreamFirstSundial_Text_AmaraDefeat
	msgbox DreamFirstSundial_Text_AmaraPostBattle, MSGBOX_AUTOCLOSE
	end

DreamFirstSundial_EventScript_Memory1::
	msgbox DreamFirstSundial_Text_Memory1, MSGBOX_SIGN
	end

DreamFirstSundial_EventScript_Memory2::
	msgbox DreamFirstSundial_Text_Memory2, MSGBOX_SIGN
	end

DreamFirstSundial_EventScript_Memory3::
	msgbox DreamFirstSundial_Text_Memory3, MSGBOX_SIGN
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
	goto_if_set FLAG_DEFEATED_RAYQUAZA, DreamFirstSundial_EventScript_KeeperPostgame
	msgbox DreamFirstSundial_Text_KeeperAfter, MSGBOX_DEFAULT
	release
	end

DreamFirstSundial_EventScript_KeeperPostgame::
	msgbox DreamFirstSundial_Text_KeeperCycleTurns, MSGBOX_DEFAULT
	msgbox DreamFirstSundial_Text_KeeperLore, MSGBOX_DEFAULT
	msgbox DreamFirstSundial_Text_KeeperChooseStone, MSGBOX_DEFAULT
	dynmultichoice 0, 0, FALSE, 3, 0, DYN_MULTICHOICE_CB_NONE, DreamFirstSundial_Text_OptionSunStone, DreamFirstSundial_Text_OptionMoonStone, DreamFirstSundial_Text_OptionLater
	switch VAR_RESULT
	case 0, DreamFirstSundial_EventScript_GiveSunStone
	case 1, DreamFirstSundial_EventScript_GiveMoonStone
	msgbox DreamFirstSundial_Text_KeeperWait, MSGBOX_DEFAULT
	release
	end

DreamFirstSundial_EventScript_GiveSunStone::
	giveitem ITEM_SUN_STONE
	goto_if_eq VAR_RESULT, FALSE, Common_EventScript_ShowBagIsFull
	goto DreamFirstSundial_EventScript_KeeperFade

DreamFirstSundial_EventScript_GiveMoonStone::
	giveitem ITEM_MOON_STONE
	goto_if_eq VAR_RESULT, FALSE, Common_EventScript_ShowBagIsFull
	goto DreamFirstSundial_EventScript_KeeperFade

DreamFirstSundial_EventScript_KeeperFade::
	msgbox DreamFirstSundial_Text_KeeperFarewellFade, MSGBOX_DEFAULT
	closemessage
	fadescreen FADE_TO_BLACK
	playse SE_M_SING
	removeobject LOCALID_DREAM_SUNDIAL_KEEPER
	setflag FLAG_SLEEPER_KEEPER_SETTLED
	fadescreen FADE_FROM_BLACK
	call DreamRealm_EventScript_SleeperWoke
	msgbox DreamFirstSundial_Text_KeeperFaded, MSGBOX_DEFAULT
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

DreamFirstSundial_Text_SolenIntro:
	.string "I carved the first sundial's stones\n"
	.string "in this city of hours.\p"
	.string "Even asleep, my hands remember the\n"
	.string "lines of dusk and dawn.$"

DreamFirstSundial_Text_SolenDefeat:
	.string "A sharp shadow… just like the old\n"
	.string "noons we used to fear.$"

DreamFirstSundial_Text_SolenPostBattle:
	.string "Before the Long Sleep, our elders\n"
	.string "built the Spire to still the sky.$"

DreamFirstSundial_Text_AmaraIntro:
	.string "We sang CIRCADRA into the Spire so\n"
	.string "nobody would burn or freeze again.\p"
	.string "I still hum that lullaby whenever\n"
	.string "the sand grows quiet.$"

DreamFirstSundial_Text_AmaraDefeat:
	.string "Your voice broke my rhythm… Maybe\n"
	.string "the morning song is louder now.$"

DreamFirstSundial_Text_AmaraPostBattle:
	.string "When the gnomon broke, we all laid\n"
	.string "down beside it and forgot to wake.$"

DreamFirstSundial_Text_Memory1:
	.string "A cracked stone dial hums faintly\n"
	.string "beneath the drifting sand.\p"
	.string "This desert once held a proud city\n"
	.string "that measured life by one shadow.\p"
	.string "Its people feared endless glare\n"
	.string "as much as endless night.$"

DreamFirstSundial_Text_Memory2:
	.string "A choir's echo lingers inside the\n"
	.string "hollow face of the clock.\p"
	.string "To stop the sky's wild swings, the\n"
	.string "elders led CIRCADRA to the Spire.\p"
	.string "They sang it between sun and moon\n"
	.string "until the great serpent slept.$"

DreamFirstSundial_Text_Memory3:
	.string "A soft pillow rests near the stone\n"
	.string "doorway, warm like sunset sand.\p"
	.string "The moment the gnomon snapped, the\n"
	.string "city fell asleep mid-sentence.\p"
	.string "Its shadow never moved again, and\n"
	.string "its keeper waited in the dunes.$"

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

DreamFirstSundial_Text_KeeperCycleTurns:
	.string "SUNDIAL KEEPER: …Ah! Look at the\n"
	.string "shadow on the sand. It moves again!\p"
	.string "You woke CIRCADRA, and the sky turns\n"
	.string "from dawn to dusk once more.$"

DreamFirstSundial_Text_KeeperLore:
	.string "Long ago, our city feared both endless\n"
	.string "glare and endless night. We built the\l"
	.string "SUNDIAL SPIRE and sang CIRCADRA to\l"
	.string "rest between sun and moon.\p"
	.string "I stayed behind as its keeper, an\n"
	.string "ancient echo guarding the stopped\l"
	.string "clock. I have no waking body left.\p"
	.string "Now my watch is over. The last shard\n"
	.string "of the first sundial is yours.$"

DreamFirstSundial_Text_KeeperChooseStone:
	.string "SUNDIAL KEEPER: It shines with both\n"
	.string "day and night. Which half will you\l"
	.string "take?$"

DreamFirstSundial_Text_OptionSunStone:
	.string "SUN STONE$"

DreamFirstSundial_Text_OptionMoonStone:
	.string "MOON STONE$"

DreamFirstSundial_Text_OptionLater:
	.string "Not yet$"

DreamFirstSundial_Text_KeeperWait:
	.string "SUNDIAL KEEPER: Take your time.\n"
	.string "I have waited centuries already.$"

DreamFirstSundial_Text_KeeperFarewellFade:
	.string "SUNDIAL KEEPER: Thank you, waking one.\n"
	.string "Keep the hours turning.\p"
	.string "At last, I may put down my watch…$"

DreamFirstSundial_Text_KeeperFaded:
	.string "The SUNDIAL KEEPER smiled and faded\n"
	.string "into the warm morning sand.$"
