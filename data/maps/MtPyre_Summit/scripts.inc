MtPyre_Summit_MapScripts::
	map_script MAP_SCRIPT_ON_TRANSITION, MtPyre_Summit_OnTransition
	.byte 0

MtPyre_Summit_OnTransition:
	call_if_eq VAR_MT_PYRE_STATE, 2, MtPyre_Summit_EventScript_SetArchieMaxiePositions
	call_if_unset FLAG_SLEEPER_MIRA_AWAKE, MtPyre_Summit_EventScript_HideMira
	end

MtPyre_Summit_EventScript_HideMira::
	setflag FLAG_TEMP_13
	return

MtPyre_Summit_EventScript_SetArchieMaxiePositions::
	setobjectxyperm LOCALID_MT_PYRE_SUMMIT_MAXIE, 23, 6
	setobjectxyperm LOCALID_MT_PYRE_SUMMIT_ARCHIE, 22, 6
	end

MtPyre_Summit_EventScript_TeamAquaTrigger0::
	lockall
	setvar VAR_0x8008, 0
	goto MtPyre_Summit_EventScript_TeamAquaExits
	end

MtPyre_Summit_EventScript_TeamAquaTrigger1::
	lockall
	setvar VAR_0x8008, 1
	goto MtPyre_Summit_EventScript_TeamAquaExits
	end

MtPyre_Summit_EventScript_TeamAquaTrigger2::
	lockall
	setvar VAR_0x8008, 2
	goto MtPyre_Summit_EventScript_TeamAquaExits
	end

MtPyre_Summit_EventScript_TeamAquaExits::
	playbgm MUS_ENCOUNTER_AQUA, FALSE
	applymovement LOCALID_PLAYER, Common_Movement_FaceUp
	waitmovement 0
	applymovement LOCALID_MT_PYRE_SUMMIT_ARCHIE, Common_Movement_WalkInPlaceFasterDown
	waitmovement 0
	delay 50
	call_if_eq VAR_0x8008, 0, MtPyre_Summit_EventScript_ArchieFacePlayer0
	call_if_eq VAR_0x8008, 1, MtPyre_Summit_EventScript_ArchieFacePlayer1
	call_if_eq VAR_0x8008, 2, MtPyre_Summit_EventScript_ArchieFacePlayer2
	msgbox MtPyre_Summit_Text_ArchieWeGotTheOrbLetsGo, MSGBOX_DEFAULT
	closemessage
	fadescreenswapbuffers FADE_TO_BLACK
	removeobject LOCALID_MT_PYRE_SUMMIT_ARCHIE
	removeobject LOCALID_MT_PYRE_SUMMIT_GRUNT_1
	removeobject LOCALID_MT_PYRE_SUMMIT_GRUNT_2
	removeobject LOCALID_MT_PYRE_SUMMIT_GRUNT_3
	removeobject LOCALID_MT_PYRE_SUMMIT_GRUNT_4
	setflag FLAG_HIDE_MT_PYRE_SUMMIT_ARCHIE
	setflag FLAG_HIDE_MT_PYRE_SUMMIT_TEAM_AQUA
	fadedefaultbgm
	fadescreenswapbuffers FADE_FROM_BLACK
	delay 20
	setvar VAR_MT_PYRE_STATE, 1
	call_if_eq VAR_0x8008, 0, MtPyre_Summit_EventScript_OldLadyApproachPlayer0
	call_if_eq VAR_0x8008, 1, MtPyre_Summit_EventScript_OldLadyApproachPlayer1
	call_if_eq VAR_0x8008, 2, MtPyre_Summit_EventScript_OldLadyApproachPlayer2
	msgbox MtPyre_Summit_Text_BothOrbsTakenMagmaLeftThis, MSGBOX_DEFAULT
	giveitem ITEM_MAGMA_EMBLEM
	setflag FLAG_RECEIVED_RED_OR_BLUE_ORB
	setflag FLAG_HIDE_JAGGED_PASS_MAGMA_GUARD
	releaseall
	end

MtPyre_Summit_EventScript_ArchieFacePlayer0::
	applymovement LOCALID_MT_PYRE_SUMMIT_ARCHIE, MtPyre_Summit_Movement_ArchieFacePlayer0
	waitmovement 0
	return

@ Archie is already facing player
MtPyre_Summit_EventScript_ArchieFacePlayer1::
	return

MtPyre_Summit_EventScript_ArchieFacePlayer2::
	applymovement LOCALID_MT_PYRE_SUMMIT_ARCHIE, MtPyre_Summit_Movement_ArchieFacePlayer2
	waitmovement 0
	return

MtPyre_Summit_EventScript_OldLadyApproachPlayer0::
	applymovement LOCALID_MT_PYRE_SUMMIT_OLD_LADY, MtPyre_Summit_Movement_OldLadyApproachPlayer0
	waitmovement 0
	applymovement LOCALID_PLAYER, Common_Movement_WalkInPlaceFasterRight
	waitmovement 0
	return

MtPyre_Summit_EventScript_OldLadyApproachPlayer1::
	applymovement LOCALID_MT_PYRE_SUMMIT_OLD_LADY, MtPyre_Summit_Movement_OldLadyApproachPlayer1
	waitmovement 0
	return

MtPyre_Summit_EventScript_OldLadyApproachPlayer2::
	applymovement LOCALID_MT_PYRE_SUMMIT_OLD_LADY, MtPyre_Summit_Movement_OldLadyApproachPlayer2
	waitmovement 0
	applymovement LOCALID_PLAYER, Common_Movement_WalkInPlaceFasterLeft
	waitmovement 0
	return

MtPyre_Summit_Movement_OldLadyApproachPlayer0:
	walk_down
	walk_down
	walk_in_place_faster_left
	step_end

MtPyre_Summit_Movement_OldLadyApproachPlayer1:
	walk_down
	step_end

MtPyre_Summit_Movement_OldLadyApproachPlayer2:
	walk_down
	walk_down
	walk_in_place_faster_right
	step_end

MtPyre_Summit_Movement_ArchieFacePlayer0:
	walk_left
	walk_in_place_faster_down
	step_end

MtPyre_Summit_Movement_ArchieFacePlayer2:
	walk_right
	walk_in_place_faster_down
	step_end

MtPyre_Summit_EventScript_OldMan::
	lock
	faceplayer
	goto_if_set FLAG_SOOTOPOLIS_ARCHIE_MAXIE_LEAVE, MtPyre_Summit_EventScript_OldManAfterRayquaza
	msgbox MtPyre_Summit_Text_WillYouHearOutMyTale, MSGBOX_YESNO
	call_if_eq VAR_RESULT, YES, MtPyre_Summit_EventScript_OldManTale
	call_if_eq VAR_RESULT, NO, MtPyre_Summit_EventScript_DeclineOldManTale
	release
	end

MtPyre_Summit_EventScript_OldManAfterRayquaza::
	msgbox MtPyre_Summit_Text_HearTheNewLegendOfHoenn, MSGBOX_YESNO
	call_if_eq VAR_RESULT, YES, MtPyre_Summit_EventScript_OldManNewTale
	call_if_eq VAR_RESULT, NO, MtPyre_Summit_EventScript_DeclineOldManTale
	release
	end

MtPyre_Summit_EventScript_OldManTale::
	msgbox MtPyre_Summit_Text_GroudonKyogreTale, MSGBOX_DEFAULT
	return

MtPyre_Summit_EventScript_DeclineOldManTale::
	msgbox MtPyre_Summit_Text_WellThatTooIsFine, MSGBOX_DEFAULT
	return

MtPyre_Summit_EventScript_OldManNewTale::
	msgbox MtPyre_Summit_Text_HoennTrioTale, MSGBOX_DEFAULT
	return

MtPyre_Summit_EventScript_OldLady::
	lock
	faceplayer
	goto_if_set FLAG_RETURNED_RED_OR_BLUE_ORB, MtPyre_Summit_EventScript_OldLadyAfterOrbsReturned
	call_if_ge VAR_MT_PYRE_STATE, 3, MtPyre_Summit_EventScript_OldLadyOrbsReturned
	goto_if_set FLAG_KYOGRE_ESCAPED_SEAFLOOR_CAVERN, MtPyre_Summit_EventScript_OldLadyLegendariesAwake
	msgbox MtPyre_Summit_Text_OrbsHaveBeenTaken, MSGBOX_DEFAULT
	release
	end

@ Dreamwake: once the leaders bring the relics back, the old lady gives the
@ player the relic of the legendary they caught in the Dreaming Hollow.
MtPyre_Summit_EventScript_OldLadyOrbsReturned::
	msgbox MtPyre_Summit_Text_ThoseTwoMenReturnedOrbs, MSGBOX_DEFAULT
	goto_if_eq VAR_DREAMWAKE_LEGEND_CHOICE, DREAMWAKE_CHOICE_SOMNYX, MtPyre_Summit_EventScript_GiveDreamPearl
	goto_if_eq VAR_DREAMWAKE_LEGEND_CHOICE, DREAMWAKE_CHOICE_VIGILION, MtPyre_Summit_EventScript_GiveDawnEmber
	setflag FLAG_RETURNED_RED_OR_BLUE_ORB
	release
	end

MtPyre_Summit_EventScript_GiveDreamPearl::
	msgbox MtPyre_Summit_Text_TakeTheDreamPearl, MSGBOX_DEFAULT
	giveitem ITEM_DREAM_PEARL
	goto_if_eq VAR_RESULT, FALSE, Common_EventScript_ShowBagIsFull
	setflag FLAG_RETURNED_RED_OR_BLUE_ORB
	release
	end

MtPyre_Summit_EventScript_GiveDawnEmber::
	msgbox MtPyre_Summit_Text_TakeTheDawnEmber, MSGBOX_DEFAULT
	giveitem ITEM_DAWN_EMBER
	goto_if_eq VAR_RESULT, FALSE, Common_EventScript_ShowBagIsFull
	setflag FLAG_RETURNED_RED_OR_BLUE_ORB
	release
	end

MtPyre_Summit_EventScript_OldLadyLegendariesAwake::
	msgbox MtPyre_Summit_Text_GroudonKyogreAwakened, MSGBOX_DEFAULT
	release
	end

@ Dreamwake: once you've also caught the other legendary, she hands you its relic.
MtPyre_Summit_EventScript_OldLadyAfterOrbsReturned::
	goto_if_set FLAG_RECEIVED_SECOND_RELIC, MtPyre_Summit_EventScript_OldLadyTaughtUs
	goto_if_unset FLAG_CAUGHT_OTHER_LEGENDARY, MtPyre_Summit_EventScript_OldLadyTaughtUs
	goto_if_eq VAR_DREAMWAKE_LEGEND_CHOICE, DREAMWAKE_CHOICE_SOMNYX, MtPyre_Summit_EventScript_GiveSecondDawnEmber
	goto_if_eq VAR_DREAMWAKE_LEGEND_CHOICE, DREAMWAKE_CHOICE_VIGILION, MtPyre_Summit_EventScript_GiveSecondDreamPearl
MtPyre_Summit_EventScript_OldLadyTaughtUs::
	msgbox MtPyre_Summit_Text_SuperAncientPokemonTaughtUs, MSGBOX_DEFAULT
	release
	end

MtPyre_Summit_EventScript_GiveSecondDawnEmber::
	msgbox MtPyre_Summit_Text_TakeSecondDawnEmber, MSGBOX_DEFAULT
	giveitem ITEM_DAWN_EMBER
	goto_if_eq VAR_RESULT, FALSE, Common_EventScript_ShowBagIsFull
	setflag FLAG_RECEIVED_SECOND_RELIC
	release
	end

MtPyre_Summit_EventScript_GiveSecondDreamPearl::
	msgbox MtPyre_Summit_Text_TakeSecondDreamPearl, MSGBOX_DEFAULT
	giveitem ITEM_DREAM_PEARL
	goto_if_eq VAR_RESULT, FALSE, Common_EventScript_ShowBagIsFull
	setflag FLAG_RECEIVED_SECOND_RELIC
	release
	end

MtPyre_Summit_EventScript_ArchieMaxieTrigger0::
	lockall
	setvar VAR_0x8008, 0
	goto MtPyre_Summit_EventScript_ArchieMaxieReturnOrbs
	end

MtPyre_Summit_EventScript_ArchieMaxieTrigger1::
	lockall
	setvar VAR_0x8008, 1
	goto MtPyre_Summit_EventScript_ArchieMaxieReturnOrbs
	end

MtPyre_Summit_EventScript_ArchieMaxieTrigger2::
	lockall
	setvar VAR_0x8008, 2
	goto MtPyre_Summit_EventScript_ArchieMaxieReturnOrbs
	end

MtPyre_Summit_EventScript_ArchieMaxieReturnOrbs::
	applymovement LOCALID_PLAYER, Common_Movement_WalkInPlaceFasterUp
	waitmovement 0
	delay 60
	call_if_eq VAR_0x8008, 0, MtPyre_Summit_EventScript_ArchieMaxieBeginExit0
	call_if_eq VAR_0x8008, 1, MtPyre_Summit_EventScript_ArchieMaxieBeginExit1
	call_if_eq VAR_0x8008, 2, MtPyre_Summit_EventScript_ArchieMaxieBeginExit2
	playse SE_PIN
	applymovement LOCALID_MT_PYRE_SUMMIT_MAXIE, Common_Movement_ExclamationMark
	waitmovement 0
	applymovement LOCALID_MT_PYRE_SUMMIT_MAXIE, Common_Movement_Delay48
	waitmovement 0
	delay 30
	call_if_eq VAR_0x8008, 0, MtPyre_Summit_EventScript_MaxieApproachPlayer0
	call_if_eq VAR_0x8008, 1, MtPyre_Summit_EventScript_MaxieApproachPlayer1
	call_if_eq VAR_0x8008, 2, MtPyre_Summit_EventScript_MaxieApproachPlayer2
	msgbox MtPyre_Summit_Text_MaxieSilence, MSGBOX_DEFAULT
	closemessage
	call_if_eq VAR_0x8008, 0, MtPyre_Summit_EventScript_MaxieApproachArchie0
	call_if_eq VAR_0x8008, 1, MtPyre_Summit_EventScript_MaxieApproachArchie1
	call_if_eq VAR_0x8008, 2, MtPyre_Summit_EventScript_MaxieApproachArchie2
	delay 30
	applymovement LOCALID_MT_PYRE_SUMMIT_ARCHIE, MtPyre_Summit_Movement_ArchieExit
	applymovement LOCALID_MT_PYRE_SUMMIT_MAXIE, MtPyre_Summit_Movement_MaxieExit
	waitmovement 0
	removeobject LOCALID_MT_PYRE_SUMMIT_ARCHIE
	removeobject LOCALID_MT_PYRE_SUMMIT_MAXIE
	setvar VAR_MT_PYRE_STATE, 3
	releaseall
	end

MtPyre_Summit_EventScript_ArchieMaxieBeginExit0::
	applymovement LOCALID_PLAYER, MtPyre_Summit_Movement_PlayerWatchArchieMaxieExit0
	applymovement LOCALID_MT_PYRE_SUMMIT_ARCHIE, MtPyre_Summit_Movement_ArchieExit
	applymovement LOCALID_MT_PYRE_SUMMIT_MAXIE, MtPyre_Summit_Movement_MaxieExit
	waitmovement 0
	return

MtPyre_Summit_EventScript_ArchieMaxieBeginExit1::
	applymovement LOCALID_PLAYER, MtPyre_Summit_Movement_PlayerWatchArchieMaxieExit1
	applymovement LOCALID_MT_PYRE_SUMMIT_ARCHIE, MtPyre_Summit_Movement_ArchieExit
	applymovement LOCALID_MT_PYRE_SUMMIT_MAXIE, MtPyre_Summit_Movement_MaxieExit
	waitmovement 0
	return

MtPyre_Summit_EventScript_ArchieMaxieBeginExit2::
	applymovement LOCALID_PLAYER, MtPyre_Summit_Movement_PlayerWatchArchieMaxieExit2
	applymovement LOCALID_MT_PYRE_SUMMIT_ARCHIE, MtPyre_Summit_Movement_ArchieExit
	applymovement LOCALID_MT_PYRE_SUMMIT_MAXIE, MtPyre_Summit_Movement_MaxieExit
	waitmovement 0
	return

MtPyre_Summit_EventScript_MaxieApproachPlayer0::
	applymovement LOCALID_PLAYER, MtPyre_Summit_Movement_PlayerFaceMaxie0
	applymovement LOCALID_MT_PYRE_SUMMIT_ARCHIE, MtPyre_Summit_Movement_ArchieWatchMaxie
	applymovement LOCALID_MT_PYRE_SUMMIT_MAXIE, MtPyre_Summit_Movement_MaxieApproachPlayer0
	waitmovement 0
	return

MtPyre_Summit_EventScript_MaxieApproachPlayer1::
	applymovement LOCALID_PLAYER, MtPyre_Summit_Movement_PlayerFaceMaxie
	applymovement LOCALID_MT_PYRE_SUMMIT_ARCHIE, MtPyre_Summit_Movement_ArchieWatchMaxie
	applymovement LOCALID_MT_PYRE_SUMMIT_MAXIE, MtPyre_Summit_Movement_MaxieApproachPlayer1
	waitmovement 0
	return

MtPyre_Summit_EventScript_MaxieApproachPlayer2::
	applymovement LOCALID_PLAYER, MtPyre_Summit_Movement_PlayerFaceMaxie
	applymovement LOCALID_MT_PYRE_SUMMIT_ARCHIE, MtPyre_Summit_Movement_ArchieWatchMaxie
	applymovement LOCALID_MT_PYRE_SUMMIT_MAXIE, MtPyre_Summit_Movement_MaxieApproachPlayer2
	waitmovement 0
	return

MtPyre_Summit_EventScript_MaxieApproachArchie0::
	applymovement LOCALID_PLAYER, MtPyre_Summit_Movement_PlayerWatchMaxie
	applymovement LOCALID_MT_PYRE_SUMMIT_MAXIE, MtPyre_Summit_Movement_MaxieApproachArchie0
	waitmovement 0
	applymovement LOCALID_MT_PYRE_SUMMIT_ARCHIE, Common_Movement_WalkInPlaceFasterRight
	waitmovement 0
	return

MtPyre_Summit_EventScript_MaxieApproachArchie1::
	applymovement LOCALID_PLAYER, MtPyre_Summit_Movement_PlayerWatchMaxie
	applymovement LOCALID_MT_PYRE_SUMMIT_MAXIE, MtPyre_Summit_Movement_MaxieApproachArchie1
	waitmovement 0
	applymovement LOCALID_MT_PYRE_SUMMIT_ARCHIE, Common_Movement_WalkInPlaceFasterRight
	waitmovement 0
	return

MtPyre_Summit_EventScript_MaxieApproachArchie2::
	applymovement LOCALID_PLAYER, MtPyre_Summit_Movement_PlayerWatchMaxie
	applymovement LOCALID_MT_PYRE_SUMMIT_MAXIE, MtPyre_Summit_Movement_MaxieApproachArchie2
	waitmovement 0
	applymovement LOCALID_MT_PYRE_SUMMIT_ARCHIE, Common_Movement_WalkInPlaceFasterRight
	waitmovement 0
	return

MtPyre_Summit_Movement_PlayerFaceMaxie0:
	delay_16
	delay_16
	walk_in_place_faster_right
	step_end

MtPyre_Summit_Movement_PlayerFaceMaxie:
	delay_16
	delay_16
	walk_in_place_faster_left
	step_end

MtPyre_Summit_Movement_ArchieExit:
	walk_down
	walk_down
	walk_down
	walk_down
	walk_down
	walk_down
	step_end

MtPyre_Summit_Movement_MaxieExit:
	walk_down
	walk_down
	walk_down
	walk_down
	walk_down
	walk_down
	step_end

MtPyre_Summit_Movement_PlayerWatchArchieMaxieExit0:
	delay_16
	delay_8
	walk_left
	walk_in_place_faster_right
	delay_16
	walk_in_place_faster_down
	step_end

MtPyre_Summit_Movement_PlayerWatchArchieMaxieExit1:
	delay_16
	delay_8
	walk_right
	walk_in_place_faster_left
	delay_16
	walk_in_place_faster_down
	step_end

MtPyre_Summit_Movement_PlayerWatchArchieMaxieExit2:
	delay_16
	delay_8
	walk_in_place_faster_left
	delay_16
	walk_in_place_faster_down
	step_end

MtPyre_Summit_Movement_MaxieApproachPlayer0:
	walk_up
	walk_up
	walk_up
	walk_left
	step_end

MtPyre_Summit_Movement_MaxieApproachPlayer1:
	walk_up
	walk_up
	walk_up
	walk_in_place_faster_right
	step_end

MtPyre_Summit_Movement_MaxieApproachPlayer2:
	walk_up
	walk_up
	walk_up
	walk_in_place_faster_right
	step_end

MtPyre_Summit_Movement_ArchieWatchMaxie:
	delay_16
	walk_in_place_faster_up
	step_end

MtPyre_Summit_Movement_PlayerWatchMaxie:
	delay_16
	walk_in_place_faster_down
	step_end

MtPyre_Summit_Movement_MaxieApproachArchie0:
	walk_down
	walk_right
	walk_down
	walk_down
	walk_in_place_faster_left
	step_end

MtPyre_Summit_Movement_MaxieApproachArchie1:
	walk_down
	walk_down
	walk_down
	walk_in_place_faster_left
	step_end

MtPyre_Summit_Movement_MaxieApproachArchie2:
	walk_down
	walk_down
	walk_down
	walk_in_place_faster_left
	step_end

MtPyre_Summit_EventScript_Grunt1::
	trainerbattle_single TRAINER_GRUNT_MT_PYRE_1, MtPyre_Summit_Text_Grunt1Intro, MtPyre_Summit_Text_Grunt1Defeat
	msgbox MtPyre_Summit_Text_Grunt1PostBattle, MSGBOX_AUTOCLOSE
	end

MtPyre_Summit_EventScript_Grunt2::
	trainerbattle_single TRAINER_GRUNT_MT_PYRE_2, MtPyre_Summit_Text_Grunt2Intro, MtPyre_Summit_Text_Grunt2Defeat
	msgbox MtPyre_Summit_Text_Grunt2PostBattle, MSGBOX_AUTOCLOSE
	end

MtPyre_Summit_EventScript_Grunt3::
	trainerbattle_single TRAINER_GRUNT_MT_PYRE_3, MtPyre_Summit_Text_Grunt3Intro, MtPyre_Summit_Text_Grunt3Defeat
	msgbox MtPyre_Summit_Text_Grunt3PostBattle, MSGBOX_AUTOCLOSE
	end

MtPyre_Summit_EventScript_Grunt4::
	trainerbattle_single TRAINER_GRUNT_MT_PYRE_4, MtPyre_Summit_Text_Grunt4Intro, MtPyre_Summit_Text_Grunt4Defeat
	msgbox MtPyre_Summit_Text_Grunt4PostBattle, MSGBOX_AUTOCLOSE
	end

MtPyre_Summit_Text_Grunt1Intro:
	.string "Shh! Those noisy DAWNWATCH\n"
	.string "linemen got here ahead of us!\p"
	.string "We can't let them win!$"

MtPyre_Summit_Text_Grunt1Defeat:
	.string "I thought you were one of those\n"
	.string "linemen coming back for more coffee…$"

MtPyre_Summit_Text_Grunt1PostBattle:
	.string "Yes, you're strong… But there are\n"
	.string "so many of us, humming in the fog.$"

MtPyre_Summit_Text_Grunt2Intro:
	.string "Oh, poor thing!\p"
	.string "If you'd come earlier, you'd only\n"
	.string "have had to face the\l"
	.string "over-caffeinated DAWNWATCH.\p"
	.string "But now you have to face the\n"
	.string "LULLABY!$"

MtPyre_Summit_Text_Grunt2Defeat:
	.string "Urgh… I should've let you wear\n"
	.string "yourself out on the DAWNWATCH\l"
	.string "first…$"

MtPyre_Summit_Text_Grunt2PostBattle:
	.string "You don't understand our pain. So\n"
	.string "why are you meddling with us?$"

MtPyre_Summit_Text_Grunt3Intro:
	.string "You… We saw you at MT. GNOMON.\p"
	.string "You don't belong to either side, so\n"
	.string "why are you here?$"

MtPyre_Summit_Text_Grunt3Defeat:
	.string "If you must wake someone up, go wake\n"
	.string "the DAWNWATCH… Oh wait, they\l"
	.string "never sleep.$"

MtPyre_Summit_Text_Grunt3PostBattle:
	.string "Heh, it doesn't matter! We bought\n"
	.string "the MATRON some time!\p"
	.string "She should have what she came for by\n"
	.string "now!$"

MtPyre_Summit_Text_Grunt4Intro:
	.string "BROTHER HUSH: …\p"
	.string "… … … … … …\p"
	.string "…The saint of ROUTE 120. You woke\n"
	.string "him.\p"
	.string "… … … … … …\p"
	.string "Then I will not let you wake anything\n"
	.string "else.$"

MtPyre_Summit_Text_Grunt4Defeat:
	.string "BROTHER HUSH: … … …\p"
	.string "…Strong.$"

MtPyre_Summit_Text_Grunt4PostBattle:
	.string "BROTHER HUSH: …The MATRON will\n"
	.string "make everyone sleep as soundly as he\l"
	.string "did. Then you will understand.$"

MtPyre_Summit_Text_ArchieWeGotTheOrbLetsGo:
	.string "LETHE: DAWSON's people took the\n"
	.string "DAWN EMBER before us, but we have\l"
	.string "what we came for.\p"
	.string "The DREAM PEARL, kept here at DUSK\n"
	.string "MEMORIAL… It rests in my hands now.\p"
	.string "Shh… Now the long, gentle night can\n"
	.string "begin.\p"
	.string "Come, my children. We're going home.$"

MtPyre_Summit_Text_BothOrbsTakenMagmaLeftThis:
	.string "Oh, no… This cannot happen…\p"
	.string "Not only the DAWN EMBER, but now\n"
	.string "the DREAM PEARL has been taken as\l"
	.string "well…\p"
	.string "The DAWN EMBER and the DREAM\n"
	.string "PEARL must never be separated. Day\l"
	.string "and night belong together.\p"
	.string "What are those people trying to do\n"
	.string "with the two treasures?\p"
	.string "… … … … … … … … … … … …\p"
	.string "Oh, yes. Was it the DAWNWATCH who\n"
	.string "came and took the DAWN EMBER\l"
	.string "first?\p"
	.string "Well, in their haste, they left this\n"
	.string "behind.\p"
	.string "I couldn't imagine what exactly it\n"
	.string "could be.\p"
	.string "I would like you to have it. Perhaps\n"
	.string "it will be useful in some way.$"

MtPyre_Summit_Text_OrbsHaveBeenTaken:
	.string "The DAWN EMBER and the DREAM\n"
	.string "PEARL, taken by those two groups…\p"
	.string "They must never be apart… I fear\n"
	.string "the days and nights will come\l"
	.string "undone…$"

MtPyre_Summit_Text_GroudonKyogreAwakened:
	.string "Oh, my goodness…\p"
	.string "You say that both SOMNYX and\n"
	.string "VIGILION have been awakened?\p"
	.string "It is said that the DAWN EMBER and\n"
	.string "the DREAM PEARL once kept the two\l"
	.string "POKéMON in balance…\p"
	.string "It is also said that the true keeper\n"
	.string "of the treasures still exists.\p"
	.string "A great serpent that turns the sky\n"
	.string "from day to night, sealed away long\l"
	.string "ago…\p"
	.string "But no one knows where it sleeps\n"
	.string "now.$"

MtPyre_Summit_Text_ThoseTwoMenReturnedOrbs:
	.string "The two leaders who took the\n"
	.string "treasures came back to return them\l"
	.string "on their own.\p"
	.string "Those two… Perhaps they only lost\n"
	.string "their way after all…$"

MtPyre_Summit_Text_TakeTheDreamPearl:
	.string "And you… SOMNYX chose to stand with\n"
	.string "you, didn't it?\p"
	.string "Then the DREAM PEARL belongs with\n"
	.string "you both. Please, take it.$"

MtPyre_Summit_Text_TakeTheDawnEmber:
	.string "And you… VIGILION chose to stand\n"
	.string "with you, didn't it?\p"
	.string "Then the DAWN EMBER belongs with\n"
	.string "you both. Please, take it.$"

MtPyre_Summit_Text_TakeSecondDawnEmber:
	.string "I can feel VIGILION's warmth beside\n"
	.string "you now, too.\p"
	.string "Then the DAWN EMBER should travel\n"
	.string "with you. Please, take it.$"

MtPyre_Summit_Text_TakeSecondDreamPearl:
	.string "I can feel SOMNYX's calm beside\n"
	.string "you now, too.\p"
	.string "Then the DREAM PEARL should travel\n"
	.string "with you. Please, take it.$"

MtPyre_Summit_Text_SuperAncientPokemonTaughtUs:
	.string "The embodiments of dreams, of\n"
	.string "waking, and of the turning sky…\p"
	.string "That is said to be the identities of\n"
	.string "the super-ancient POKéMON…\p"
	.string "In the same way that we humans and\n"
	.string "POKéMON have life, our world, too,\l"
	.string "is alive…\p"
	.string "The super-ancient POKéMON have\n"
	.string "taught us that…$"

MtPyre_Summit_Text_WillYouHearOutMyTale:
	.string "DUSK MEMORIAL is where we calm the\n"
	.string "spirits of all who were lost to the Long\l"
	.string "Sleep…\p"
	.string "This is a high place where one can see\n"
	.string "all of NOCTARA…\p"
	.string "The spirits of sleepers and their\n"
	.string "POKéMON must find solace here…\p"
	.string "Is it coincidence that you are here…\p"
	.string "Will you hear out my tale? A tale long\n"
	.string "told in the NOCTARA region?$"

MtPyre_Summit_Text_GroudonKyogreTale:
	.string "It happened long, long ago…\p"
	.string "The world was torn between a\n"
	.string "POKéMON of dreams and a POKéMON\l"
	.string "of waking…\p"
	.string "The POKéMON of dreams swam\n"
	.string "through a sea of clouds and lulled\l"
	.string "the land into endless twilight…\p"
	.string "The POKéMON of waking roared with\n"
	.string "the sunrise and burned away every\l"
	.string "night…\p"
	.string "Their duel raged without end. No one\n"
	.string "could rest, and no one could wake.\p"
	.string "Then a great serpent coiled around\n"
	.string "them both, one half sunlit and one\l"
	.string "half moonlit.\p"
	.string "It gave its power to two treasures,\n"
	.string "the DAWN EMBER and the DREAM\l"
	.string "PEARL, so night and day would always\l"
	.string "follow one another.\p"
	.string "The pair, made calm, sank into the\n"
	.string "deep and the dark, where eventually\l"
	.string "they were forgotten…$"

MtPyre_Summit_Text_WellThatTooIsFine:
	.string "I see…\n"
	.string "Well, that, too, is fine…$"

MtPyre_Summit_Text_MaxieSilence:
	.string "DAWSON: {PLAYER}…\p"
	.string "… … … … … … … … … … … …$"

MtPyre_Summit_Text_HearTheNewLegendOfHoenn:
	.string "It is my role to pass on the legends\n"
	.string "of NOCTARA to future generations.\p"
	.string "And the crisis that just ended in\n"
	.string "CALDERA MIRROR rewrote a legend…\p"
	.string "Have you the time to hear the new\n"
	.string "legend of NOCTARA?$"

MtPyre_Summit_Text_HoennTrioTale:
	.string "It happened long, long ago…\p"
	.string "The world was wracked by a ferocious\n"
	.string "clash between the POKéMON of the land\l"
	.string "and the POKéMON of the sea…\p"
	.string "The POKéMON of the land raised\n"
	.string "mountains and created continents…\p"
	.string "The POKéMON of the sea raised huge\n"
	.string "waves and carved out oceans…\p"
	.string "Their fierce duel raged without end.\p"
	.string "The world was engulfed in massive\n"
	.string "fires and vicious storms.\p"
	.string "It was then that the POKéMON of\n"
	.string "the sky descended from a storm.\p"
	.string "The POKéMON, shining a vivid green,\n"
	.string "becalmed the two enraged POKéMON.\p"
	.string "Then, its duty done, the green POKéMON\n"
	.string "flew off into the wild blue yonder…$"

@ Pokémon Dreamwake: awake MIRA on Mt. Pyre Summit by her husband's grave.
MtPyre_Summit_EventScript_Mira::
	lock
	faceplayer
	goto_if_set FLAG_RECEIVED_MIRA_EGG, MtPyre_Summit_EventScript_MiraAfter
	goto_if_set FLAG_RECEIVED_MIRA_CLEANSE_TAG, MtPyre_Summit_EventScript_MiraOfferEgg
	msgbox MtPyre_Summit_Text_MiraAwake, MSGBOX_DEFAULT
	giveitem ITEM_CLEANSE_TAG
	goto_if_eq VAR_RESULT, FALSE, Common_EventScript_ShowBagIsFull
	setflag FLAG_RECEIVED_MIRA_CLEANSE_TAG
MtPyre_Summit_EventScript_MiraOfferEgg::
	msgbox MtPyre_Summit_Text_MiraOfferEgg, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, MtPyre_Summit_EventScript_MiraDeclineEgg
	getpartysize
	goto_if_eq VAR_RESULT, PARTY_SIZE, MtPyre_Summit_EventScript_MiraNoRoomForEgg
	setflag FLAG_RECEIVED_MIRA_EGG
	playfanfare MUS_OBTAIN_ITEM
	message MtPyre_Summit_Text_ReceivedMiraEgg
	waitfanfare
	giveegg SPECIES_CHIMECHO
	msgbox MtPyre_Summit_Text_MiraEggGiven, MSGBOX_DEFAULT
	release
	end

MtPyre_Summit_EventScript_MiraDeclineEgg::
	msgbox MtPyre_Summit_Text_MiraDeclineEgg, MSGBOX_DEFAULT
	release
	end

MtPyre_Summit_EventScript_MiraNoRoomForEgg::
	msgbox MtPyre_Summit_Text_MiraNoRoomForEgg, MSGBOX_DEFAULT
	release
	end

MtPyre_Summit_EventScript_MiraAfter::
	msgbox MtPyre_Summit_Text_MiraAfter, MSGBOX_DEFAULT
	release
	end

MtPyre_Summit_Text_MiraAwake:
	.string "MIRA: Look at the view from up here.\n"
	.string "It really is morning again!\p"
	.string "I left fresh flowers by my husband's\n"
	.string "grave. Soon I'll head down the\l"
	.string "mountain to see my grandchildren.\p"
	.string "First, please take this charm.\n"
	.string "It keeps restless spirits gentle.$"

MtPyre_Summit_Text_MiraOfferEgg:
	.string "MIRA: One more thing, dear.\n"
	.string "My husband's old partner POKéMON\l"
	.string "left an EGG by his stone.\p"
	.string "Will you raise it and show it the\n"
	.string "sunlight?$"

MtPyre_Summit_Text_ReceivedMiraEgg:
	.string "{PLAYER} received the EGG from MIRA!$"

MtPyre_Summit_Text_MiraEggGiven:
	.string "MIRA: Its chimes always brought him\n"
	.string "peace. I know it's in good hands.$"

MtPyre_Summit_Text_MiraDeclineEgg:
	.string "MIRA: Whenever you're ready, dear.\n"
	.string "I'll hold onto it a little longer.$"

MtPyre_Summit_Text_MiraNoRoomForEgg:
	.string "MIRA: Oh, your party is full!\n"
	.string "Make room for one more and come\l"
	.string "right back, dear.$"

MtPyre_Summit_Text_MiraAfter:
	.string "MIRA: My grandchildren are going to\n"
	.string "be so surprised when I walk up the\l"
	.string "path. Thank you for waking me.$"


MtPyre_Summit_EventScript_PearlPedestal::
	msgbox MtPyre_Summit_Text_PearlPedestal, MSGBOX_SIGN
	end

MtPyre_Summit_Text_PearlPedestal:
	.string "The resting place of the DREAM PEARL.\p"
	.string "“So that those who sleep may dream in\n"
	.string "peace.”$"

MtPyre_Summit_EventScript_EmberPedestal::
	msgbox MtPyre_Summit_Text_EmberPedestal, MSGBOX_SIGN
	end

MtPyre_Summit_Text_EmberPedestal:
	.string "The resting place of the DAWN EMBER.\p"
	.string "“So that those who sleep may one day\n"
	.string "wake.”$"

MtPyre_Summit_EventScript_SummitStoneWest::
	msgbox MtPyre_Summit_Text_SummitStoneWest, MSGBOX_SIGN
	end

MtPyre_Summit_Text_SummitStoneWest:
	.string "“Here NOCTARA remembers the victims of\n"
	.string "the Long Sleep, and the POKéMON who\l"
	.string "watched over them.”$"

MtPyre_Summit_EventScript_SummitStoneEast::
	msgbox MtPyre_Summit_Text_SummitStoneEast, MSGBOX_SIGN
	end

MtPyre_Summit_Text_SummitStoneEast:
	.string "“Night and day are kept side by side\n"
	.string "upon this peak, as they were in the\l"
	.string "turning of the CYCLE.”$"
