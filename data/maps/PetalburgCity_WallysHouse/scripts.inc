PetalburgCity_WallysHouse_MapScripts::
	map_script MAP_SCRIPT_ON_TRANSITION, PetalburgCity_WallysHouse_OnTransition
	map_script MAP_SCRIPT_ON_FRAME_TABLE, PetalburgCity_WallysHouse_OnFrame
	map_script MAP_SCRIPT_ON_WARP_INTO_MAP_TABLE, PetalburgCity_WallysHouse_OnWarp
	.byte 0

PetalburgCity_WallysHouse_OnTransition:
	call_if_unset FLAG_DEFEATED_RAYQUAZA, PetalburgCity_WallysHouse_EventScript_HideWally
	end

PetalburgCity_WallysHouse_EventScript_HideWally::
	setflag FLAG_TEMP_11
	return

PetalburgCity_WallysHouse_OnWarp:
	map_script_2 VAR_PETALBURG_CITY_STATE, 4, PetalburgCity_WallysHouse_EventScript_PlayerWallysDadFaceEachOther
	.2byte 0

PetalburgCity_WallysHouse_EventScript_PlayerWallysDadFaceEachOther::
	turnobject LOCALID_PLAYER, DIR_EAST
	turnobject LOCALID_WALLYS_HOUSE_WALLYS_DAD, DIR_WEST
	end

PetalburgCity_WallysHouse_OnFrame:
	map_script_2 VAR_PETALBURG_CITY_STATE, 4, PetalburgCity_WallysHouse_EventScript_GiveHMSurf
	.2byte 0

PetalburgCity_WallysHouse_EventScript_GiveHMSurf::
	lockall
	msgbox PetalburgCity_WallysHouse_Text_PleaseExcuseUs, MSGBOX_DEFAULT
	giveitem ITEM_HM_SURF
	setflag FLAG_RECEIVED_HM_SURF
	msgbox PetalburgCity_WallysHouse_Text_SurfGoAllSortsOfPlaces, MSGBOX_DEFAULT
	call PetalburgCity_WallysHouse_EventScript_GiveWakingBell
	call Dreamwake_EventScript_GiveMegaRing
	setvar VAR_PETALBURG_CITY_STATE, 5
	releaseall
	end

PetalburgCity_WallysHouse_EventScript_WallysDad::
	lock
	faceplayer
	goto_if_unset FLAG_RECEIVED_HM_SURF, PetalburgCity_WallysHouse_EventScript_DadChecks
	goto_if_unset FLAG_RECEIVED_MEGA_RING, PetalburgCity_WallysHouse_EventScript_DadMegaRing
PetalburgCity_WallysHouse_EventScript_DadChecks::
	@ If the Bag and PC were full, the WAKING BELL is offered again here.
	goto_if_set FLAG_RECEIVED_WAKING_BELL, PetalburgCity_WallysHouse_EventScript_DadAfterBell
	goto_if_set FLAG_RECEIVED_HM_SURF, PetalburgCity_WallysHouse_EventScript_DadWakingBell
PetalburgCity_WallysHouse_EventScript_DadAfterBell::
	goto_if_set FLAG_DEFEATED_RAYQUAZA, PetalburgCity_WallysHouse_EventScript_DadWallyCured
	goto_if_set FLAG_DEFEATED_WALLY_VICTORY_ROAD, PetalburgCity_WallysHouse_EventScript_DefeatedWallyInVictoryRoad
	goto_if_set FLAG_RECEIVED_HM_SURF, PetalburgCity_WallysHouse_EventScript_ReceievedHMSurf
	goto_if_set FLAG_THANKED_FOR_PLAYING_WITH_WALLY, PetalburgCity_WallysHouse_EventScript_PlayedWithWally
	msgbox PetalburgCity_WallysHouse_Text_ThanksForPlayingWithWally, MSGBOX_DEFAULT
	setflag FLAG_THANKED_FOR_PLAYING_WITH_WALLY
	release
	end

PetalburgCity_WallysHouse_EventScript_DadWakingBell::
	call PetalburgCity_WallysHouse_EventScript_GiveWakingBell
	release
	end

PetalburgCity_WallysHouse_EventScript_DadMegaRing::
	call Dreamwake_EventScript_GiveMegaRing
	release
	end

PetalburgCity_WallysHouse_EventScript_ReceievedHMSurf::
	msgbox PetalburgCity_WallysHouse_Text_WallyIsComingHomeSoon, MSGBOX_DEFAULT
	release
	end

PetalburgCity_WallysHouse_EventScript_DefeatedWallyInVictoryRoad::
	msgbox PetalburgCity_WallysHouse_Text_YouMetWallyInEverGrandeCity, MSGBOX_DEFAULT
	release
	end

PetalburgCity_WallysHouse_EventScript_PlayedWithWally::
	msgbox PetalburgCity_WallysHouse_Text_WonderHowWallyIsDoing, MSGBOX_DEFAULT
	release
	end

PetalburgCity_WallysHouse_EventScript_WallysMom::
	lock
	faceplayer
	goto_if_set FLAG_DEFEATED_RAYQUAZA, PetalburgCity_WallysHouse_EventScript_MomWallyCured
	goto_if_set FLAG_RECEIVED_HM_SURF, PetalburgCity_WallysHouse_EventScript_ReceivedHMSurf
	msgbox PetalburgCity_WallysHouse_Text_WallyWasReallyHappy, MSGBOX_DEFAULT
	release
	end

PetalburgCity_WallysHouse_EventScript_ReceivedHMSurf::
	msgbox PetalburgCity_WallysHouse_Text_WallyLeftWithoutTelling, MSGBOX_DEFAULT
	release
	end

PetalburgCity_WallysHouse_Text_ThanksForPlayingWithWally:
	.string "You're…\n"
	.string "Ah, you must be {PLAYER}{KUN}, right?\p"
	.string "Thank you for playing with WALLY a\n"
	.string "little while ago.\p"
	.string "He's been frail and sickly ever\n"
	.string "since he was a baby.\p"
	.string "We've sent him to stay with my relatives\n"
	.string "in HUSHMEADOW TOWN for a while.\p"
	.string "The air is a lot cleaner there\n"
	.string "than it is here.\p"
	.string "What's that? Where's WALLY?\n"
	.string "He's already left, our WALLY.\p"
	.string "I wonder where he could have\n"
	.string "gotten by now?$"

PetalburgCity_WallysHouse_Text_WonderHowWallyIsDoing:
	.string "I wonder how our WALLY is doing?$"

PetalburgCity_WallysHouse_Text_PleaseExcuseUs:
	.string "{PLAYER}{KUN}! Please excuse us for\n"
	.string "dragging you here this way.\p"
	.string "But our WALLY's become very healthy\n"
	.string "since he went to HUSHMEADOW TOWN.\p"
	.string "We owe it all to you!\p"
	.string "When WALLY left town, you helped\n"
	.string "him catch a POKéMON, right?\p"
	.string "I think that made WALLY really\n"
	.string "happy.\p"
	.string "Actually, not just WALLY.\n"
	.string "It made me, his father, happy too.\p"
	.string "Happy that he's gained such a great\n"
	.string "friend as you.\p"
	.string "This isn't a bribe or anything, but\n"
	.string "I'd really like you to have this.$"

PetalburgCity_WallysHouse_Text_SurfGoAllSortsOfPlaces:
	.string "If your POKéMON can SURF, you'll be\n"
	.string "able to go to all sorts of places.$"

PetalburgCity_WallysHouse_Text_WallyIsComingHomeSoon:
	.string "WALLY's coming home soon.\n"
	.string "I'm looking forward to that.$"

PetalburgCity_WallysHouse_Text_YouMetWallyInEverGrandeCity:
	.string "Oh? You met WALLY in\n"
	.string "GNOMON SUMMIT?\p"
	.string "Oh, {PLAYER}{KUN}, don't be silly.\p"
	.string "He may have gotten healthy, but he\n"
	.string "can't go somewhere far away like\l"
	.string "that all by himself.$"

PetalburgCity_WallysHouse_Text_WallyWasReallyHappy:
	.string "WALLY was really happy when he told\n"
	.string "us that he caught a POKéMON.\p"
	.string "It's been ages since I've seen him\n"
	.string "smile like that.$"

PetalburgCity_WallysHouse_Text_WallyLeftWithoutTelling:
	.string "I want you to keep this a secret\n"
	.string "from my husband…\p"
	.string "But our WALLY left HUSHMEADOW TOWN\n"
	.string "without telling anyone.\p"
	.string "You know, WALLY is frail, but\n"
	.string "he's surprisingly strong-willed.\p"
	.string "I'm sure that he'll come back safe\n"
	.string "and sound one day!$"

@ Pokémon Dreamwake: Wally's parents give you the Waking Bell after badge 5.
PetalburgCity_WallysHouse_EventScript_GiveWakingBell::
	goto_if_set FLAG_RECEIVED_WAKING_BELL, PetalburgCity_WallysHouse_EventScript_GiveWakingBellEnd
	msgbox PetalburgCity_WallysHouse_Text_WallysLongSleep, MSGBOX_DEFAULT
	giveitem ITEM_WAKING_BELL
	goto_if_eq VAR_RESULT, FALSE, PetalburgCity_WallysHouse_EventScript_GiveWakingBellEnd
	setflag FLAG_RECEIVED_WAKING_BELL
	msgbox PetalburgCity_WallysHouse_Text_WakingBellHelpSomeoneElse, MSGBOX_DEFAULT
PetalburgCity_WallysHouse_EventScript_GiveWakingBellEnd:
	return

PetalburgCity_WallysHouse_Text_WallysLongSleep:
	.string "There's something else you should know.\p"
	.string "WALLY's illness is a mild case of\n"
	.string "the Long Sleep.\p"
	.string "Some mornings he wouldn't wake no\n"
	.string "matter what we did.\p"
	.string "This little bell was the only thing\n"
	.string "that ever woke him.\p"
	.string "He's well enough not to need it now.\n"
	.string "Please, take it with you.$"

PetalburgCity_WallysHouse_Text_WakingBellHelpSomeoneElse:
	.string "If a POKéMON holding it falls asleep,\n"
	.string "the bell rings and wakes it right up.\p"
	.string "I hope it helps someone else\n"
	.string "the way it helped WALLY.$"

@ Pokémon Dreamwake: postgame cured WALLY at home in Petalburg.
@ Reuses his strongest existing rematch (TRAINER_WALLY_VR_5) so no new trainer slot is needed.
PetalburgCity_WallysHouse_EventScript_DadWallyCured::
	msgbox PetalburgCity_WallysHouse_Text_DadWallyCured, MSGBOX_DEFAULT
	release
	end

PetalburgCity_WallysHouse_EventScript_MomWallyCured::
	msgbox PetalburgCity_WallysHouse_Text_MomWallyCured, MSGBOX_DEFAULT
	release
	end

PetalburgCity_WallysHouse_EventScript_Wally::
	lock
	faceplayer
	goto_if_set FLAG_SLEEPER_WALLY_SETTLED, PetalburgCity_WallysHouse_EventScript_WallyRematch
	msgbox PetalburgCity_WallysHouse_Text_WallyCuredIntro, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, PetalburgCity_WallysHouse_EventScript_WallyWait
	msgbox PetalburgCity_WallysHouse_Text_WallyBattleStart, MSGBOX_DEFAULT
	trainerbattle_no_intro TRAINER_WALLY_VR_5, PetalburgCity_WallysHouse_Text_WallyDefeat
	setflag FLAG_SLEEPER_WALLY_SETTLED
	call DreamRealm_EventScript_SleeperWoke
	msgbox PetalburgCity_WallysHouse_Text_WallyAfterFirstBattle, MSGBOX_DEFAULT
	release
	end

PetalburgCity_WallysHouse_EventScript_WallyRematch::
	msgbox PetalburgCity_WallysHouse_Text_WallyRematchPrompt, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, PetalburgCity_WallysHouse_EventScript_WallyWait
	msgbox PetalburgCity_WallysHouse_Text_WallyBattleStart, MSGBOX_DEFAULT
	trainerbattle_no_intro TRAINER_WALLY_VR_5, PetalburgCity_WallysHouse_Text_WallyDefeat
	msgbox PetalburgCity_WallysHouse_Text_WallyAfterRematch, MSGBOX_DEFAULT
	release
	end

PetalburgCity_WallysHouse_EventScript_WallyWait::
	msgbox PetalburgCity_WallysHouse_Text_WallyWait, MSGBOX_DEFAULT
	release
	end

PetalburgCity_WallysHouse_Text_DadWallyCured:
	.string "Our WALLY is finally home, and he's\n"
	.string "slept right through every morning\l"
	.string "since the sky cleared!\p"
	.string "The LONG SLEEP is gone for good.\n"
	.string "We can't thank you enough, {PLAYER}{KUN}!$"

PetalburgCity_WallysHouse_Text_MomWallyCured:
	.string "WALLY wakes up before I do now!\n"
	.string "He's been eager to show you how\l"
	.string "strong he and his team have grown.$"

PetalburgCity_WallysHouse_Text_WallyCuredIntro:
	.string "WALLY: {PLAYER}! I'm so glad you\n"
	.string "came by!\p"
	.string "Ever since the day and night cycle\n"
	.string "came back, that heavy sleepiness is\l"
	.string "completely gone. I'm really cured!\p"
	.string "I don't even need the WAKING BELL\n"
	.string "anymore. To celebrate, will you\l"
	.string "battle me at full strength?$"

PetalburgCity_WallysHouse_Text_WallyRematchPrompt:
	.string "WALLY: Hi, {PLAYER}! My team and I\n"
	.string "are feeling great today.\p"
	.string "Want to have another battle?$"

PetalburgCity_WallysHouse_Text_WallyBattleStart:
	.string "WALLY: Alright! I'm not holding\n"
	.string "anything back this time!$"

PetalburgCity_WallysHouse_Text_WallyDefeat:
	.string "Whoa… You're still even stronger\n"
	.string "than I imagined, {PLAYER}!$"

PetalburgCity_WallysHouse_Text_WallyAfterFirstBattle:
	.string "WALLY: Whew! That was amazing!\n"
	.string "I used to get worn out halfway\l"
	.string "through a match, and now I feel\l"
	.string "like I could battle all day.\p"
	.string "Come back anytime you want a rematch,\n"
	.string "{PLAYER}!$"

PetalburgCity_WallysHouse_Text_WallyAfterRematch:
	.string "WALLY: Thanks for the battle, {PLAYER}!\n"
	.string "I'll keep training so I can beat you\l"
	.string "next time!$"

PetalburgCity_WallysHouse_Text_WallyWait:
	.string "WALLY: Sure thing! I'll be right\n"
	.string "here whenever you're ready.$"

