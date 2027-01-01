EverGrandeCity_PokemonLeague_1F_MapScripts::
	map_script MAP_SCRIPT_ON_TRANSITION, EverGrandeCity_PokemonLeague_1F_OnTransition
	map_script MAP_SCRIPT_ON_RESUME, CableClub_OnResume
	.byte 0

EverGrandeCity_PokemonLeague_1F_OnTransition:
	setrespawn HEAL_LOCATION_EVER_GRANDE_CITY_POKEMON_LEAGUE
	setflag FLAG_LANDMARK_POKEMON_LEAGUE
	call_if_unset FLAG_ENTERED_ELITE_FOUR, EverGrandeCity_PokemonLeague_1F_EventScript_GuardsBlockDoor
	end

EverGrandeCity_PokemonLeague_1F_EventScript_GuardsBlockDoor::
	setobjectxyperm LOCALID_LEAGUE_GUARD_1, 9, 2
	setobjectxyperm LOCALID_LEAGUE_GUARD_2, 10, 2
	return

EverGrandeCity_PokemonLeague_1F_EventScript_Nurse::
	setvar VAR_0x800B, LOCALID_LEAGUE_NURSE
	call Common_EventScript_PkmnCenterNurse
	waitmessage
	waitbuttonpress
	release
	end

EverGrandeCity_PokemonLeague_1F_EventScript_Clerk::
	lock
	faceplayer
	message gText_HowMayIServeYou
	waitmessage
	pokemart EverGrandeCity_PokemonLeague_1F_Pokemart
	msgbox gText_PleaseComeAgain, MSGBOX_DEFAULT
	release
	end

	.align 2
EverGrandeCity_PokemonLeague_1F_Pokemart:
	.2byte ITEM_ULTRA_BALL
	.2byte ITEM_HYPER_POTION
	.2byte ITEM_MAX_POTION
	.2byte ITEM_FULL_RESTORE
	.2byte ITEM_FULL_HEAL
	.2byte ITEM_REVIVE
	.2byte ITEM_MAX_REPEL
	pokemartlistend

@ The door guards only check for FLAG_BADGE06_GET because Winonas badge is the only one that can be skipped
@ Its assumed the player has the remaining badges
EverGrandeCity_PokemonLeague_1F_EventScript_DoorGuard::
	lockall
	goto_if_set FLAG_ENTERED_ELITE_FOUR, EverGrandeCity_PokemonLeague_1F_EventScript_GoForth
	getplayerxy VAR_TEMP_0, VAR_TEMP_1
	call_if_ge VAR_TEMP_0, 11, EverGrandeCity_PokemonLeague_1F_EventScript_PlayerMoveToFrontFromRight
	call_if_le VAR_TEMP_0, 8, EverGrandeCity_PokemonLeague_1F_EventScript_PlayerMoveToFrontFromLeft
	message EverGrandeCity_PokemonLeague_1F_Text_MustHaveAllGymBadges
	waitmessage
	delay 120
	goto_if_unset FLAG_BADGE06_GET, EverGrandeCity_PokemonLeague_1F_EventScript_NotAllBadges
	goto_if_unset FLAG_CLASSIC_E4_GAUNTLET_CLEARED, EverGrandeCity_PokemonLeague_1F_EventScript_ClassicE4Gauntlet
EverGrandeCity_PokemonLeague_1F_EventScript_OpenLeagueDoor::
	closemessage
	applymovement LOCALID_LEAGUE_GUARD_1, EverGrandeCity_PokemonLeague_1F_Movement_LeftGuardOutOfWay
	applymovement LOCALID_LEAGUE_GUARD_2, EverGrandeCity_PokemonLeague_1F_Movement_RightGuardOutOfWay
	waitmovement 0
	delay 10
	playfanfare MUS_OBTAIN_BADGE
	message EverGrandeCity_PokemonLeague_1F_Text_GoForth
	waitmessage
	waitfanfare
	closemessage
	copyobjectxytoperm LOCALID_LEAGUE_GUARD_1
	copyobjectxytoperm LOCALID_LEAGUE_GUARD_2
	setflag FLAG_ENTERED_ELITE_FOUR
	releaseall
	end

EverGrandeCity_PokemonLeague_1F_EventScript_ClassicE4Gauntlet::
	msgbox EverGrandeCity_PokemonLeague_1F_Text_GauntletIntro, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, EverGrandeCity_PokemonLeague_1F_EventScript_GauntletDeclined
	goto_if_defeated TRAINER_DREAM_E4_AGATHA, EverGrandeCity_PokemonLeague_1F_EventScript_CheckKaren
	msgbox EverGrandeCity_PokemonLeague_1F_Text_EchoAgathaIntro, MSGBOX_DEFAULT
	trainerbattle_no_intro TRAINER_DREAM_E4_AGATHA, EverGrandeCity_PokemonLeague_1F_Text_EchoAgathaDefeat
	call EverGrandeCity_PokemonLeague_1F_EventScript_GauntletHeal
EverGrandeCity_PokemonLeague_1F_EventScript_CheckKaren::
	goto_if_defeated TRAINER_DREAM_E4_KAREN, EverGrandeCity_PokemonLeague_1F_EventScript_CheckPhoebe
	msgbox EverGrandeCity_PokemonLeague_1F_Text_EchoKarenIntro, MSGBOX_DEFAULT
	trainerbattle_no_intro TRAINER_DREAM_E4_KAREN, EverGrandeCity_PokemonLeague_1F_Text_EchoKarenDefeat
	call EverGrandeCity_PokemonLeague_1F_EventScript_GauntletHeal
EverGrandeCity_PokemonLeague_1F_EventScript_CheckPhoebe::
	goto_if_defeated TRAINER_DREAM_E4_PHOEBE, EverGrandeCity_PokemonLeague_1F_EventScript_CheckLance
	msgbox EverGrandeCity_PokemonLeague_1F_Text_EchoPhoebeIntro, MSGBOX_DEFAULT
	trainerbattle_no_intro TRAINER_DREAM_E4_PHOEBE, EverGrandeCity_PokemonLeague_1F_Text_EchoPhoebeDefeat
	call EverGrandeCity_PokemonLeague_1F_EventScript_GauntletHeal
EverGrandeCity_PokemonLeague_1F_EventScript_CheckLance::
	goto_if_defeated TRAINER_DREAM_E4_LANCE, EverGrandeCity_PokemonLeague_1F_EventScript_GauntletCleared
	msgbox EverGrandeCity_PokemonLeague_1F_Text_EchoLanceIntro, MSGBOX_DEFAULT
	trainerbattle_no_intro TRAINER_DREAM_E4_LANCE, EverGrandeCity_PokemonLeague_1F_Text_EchoLanceDefeat
	call EverGrandeCity_PokemonLeague_1F_EventScript_GauntletHeal
EverGrandeCity_PokemonLeague_1F_EventScript_GauntletCleared::
	setflag FLAG_CLASSIC_E4_GAUNTLET_CLEARED
	msgbox EverGrandeCity_PokemonLeague_1F_Text_GauntletCleared, MSGBOX_DEFAULT
	goto EverGrandeCity_PokemonLeague_1F_EventScript_OpenLeagueDoor

EverGrandeCity_PokemonLeague_1F_EventScript_GauntletHeal::
	special HealPlayerParty
	playse SE_USE_ITEM
	msgbox DreamGymGauntlet_Text_RestoredBetween, MSGBOX_DEFAULT
	return

EverGrandeCity_PokemonLeague_1F_EventScript_GauntletDeclined::
	msgbox EverGrandeCity_PokemonLeague_1F_Text_GauntletDeclined, MSGBOX_DEFAULT
	releaseall
	end

EverGrandeCity_PokemonLeague_1F_EventScript_PlayerMoveToFrontFromRight::
	applymovement LOCALID_PLAYER, EverGrandeCity_PokemonLeague_1F_Movement_MoveToFrontFromRight
	waitmovement 0
	return

EverGrandeCity_PokemonLeague_1F_EventScript_PlayerMoveToFrontFromLeft::
	applymovement LOCALID_PLAYER, EverGrandeCity_PokemonLeague_1F_Movement_MoveToFrontFromLeft
	waitmovement 0
	return

EverGrandeCity_PokemonLeague_1F_EventScript_NotAllBadges::
	playse SE_FAILURE
	msgbox EverGrandeCity_PokemonLeague_1F_Text_HaventObtainedAllBadges, MSGBOX_DEFAULT
	releaseall
	end

EverGrandeCity_PokemonLeague_1F_EventScript_GoForth::
	applymovement VAR_LAST_TALKED, Common_Movement_FacePlayer
	waitmovement 0
	msgbox EverGrandeCity_PokemonLeague_1F_Text_GoForth, MSGBOX_DEFAULT
	closemessage
	applymovement VAR_LAST_TALKED, Common_Movement_FaceOriginalDirection
	waitmovement 0
	releaseall
	end

EverGrandeCity_PokemonLeague_1F_Movement_MoveToFrontFromRight:
	walk_down
	walk_left
	walk_in_place_faster_up
	step_end

EverGrandeCity_PokemonLeague_1F_Movement_MoveToFrontFromLeft:
	walk_down
	walk_right
	walk_in_place_faster_up
	step_end

EverGrandeCity_PokemonLeague_1F_Movement_LeftGuardOutOfWay:
	walk_left
	walk_in_place_faster_down
	step_end

EverGrandeCity_PokemonLeague_1F_Movement_RightGuardOutOfWay:
	walk_right
	walk_in_place_faster_down
	step_end

EverGrandeCity_PokemonLeague_1F_Text_MustHaveAllGymBadges:
	.string "Beyond this point, only those TRAINERS\n"
	.string "who have collected all the GYM BADGES\l"
	.string "are permitted to enter.\p"
	.string "TRAINER, let us confirm that you have\n"
	.string "all the GYM BADGES.$"

EverGrandeCity_PokemonLeague_1F_Text_HaventObtainedAllBadges:
	.string "You haven't obtained all the BADGES.\p"
	.string "If you're bound for the POKéMON\n"
	.string "LEAGUE, you must return with them.$"

EverGrandeCity_PokemonLeague_1F_Text_GoForth:
	.string "TRAINER! Believe in yourself and your\n"
	.string "POKéMON, and go forth!$"

EverGrandeCity_PokemonLeague_1F_Text_GauntletIntro:
	.string "You carry all eight NOCTARA BADGES!\n"
	.string "However, lingering Dream Echoes of\l"
	.string "classic ELITE FOUR legends still seal\l"
	.string "the League Hall doors.\p"
	.string "To unlock NOCTARA's ELITE FOUR,\n"
	.string "you must calm four Doubles echoes:\l"
	.string "AGATHA, KAREN, PHOEBE, and LANCE.\p"
	.string "Are you ready to enter the Classic\n"
	.string "ELITE FOUR Dream Gauntlet?$"

EverGrandeCity_PokemonLeague_1F_Text_GauntletDeclined:
	.string "Take your time to prepare at the\n"
	.string "healing counter. We'll be waiting.$"

EverGrandeCity_PokemonLeague_1F_Text_EchoAgathaIntro:
	.string "A chill mist curls across the lobby…\p"
	.string "DREAM ECHO AGATHA: Heheh… You think\n"
	.string "you're ready for a LEAGUE? Show an old\l"
	.string "master how you handle shadows!$"

EverGrandeCity_PokemonLeague_1F_Text_EchoAgathaDefeat:
	.string "AGATHA: Oh ho! You're something\n"
	.string "special, child!$"

EverGrandeCity_PokemonLeague_1F_Text_EchoKarenIntro:
	.string "The mist shifts to moonlit indigo…\p"
	.string "DREAM ECHO KAREN: Strong POKéMON.\n"
	.string "Weak POKéMON. Truly skilled TRAINERS\l"
	.string "win with their favorites. Show me!$"

EverGrandeCity_PokemonLeague_1F_Text_EchoKarenDefeat:
	.string "KAREN: Well, aren't you good.\n"
	.string "I like your style!$"

EverGrandeCity_PokemonLeague_1F_Text_EchoPhoebeIntro:
	.string "Warm lantern light flickers softly…\p"
	.string "DREAM ECHO PHOEBE: Ahahaha! The bond\n"
	.string "you share with your POKéMON--let's see\l"
	.string "if it can outshine my spirits!$"

EverGrandeCity_PokemonLeague_1F_Text_EchoPhoebeDefeat:
	.string "PHOEBE: Oh, wow! Your bond really is\n"
	.string "the real deal!$"

EverGrandeCity_PokemonLeague_1F_Text_EchoLanceIntro:
	.string "A roaring wind shakes the grand hall…\p"
	.string "DREAM ECHO LANCE: One final trial\n"
	.string "before NOCTARA's ELITE FOUR. Face my\l"
	.string "dragons with everything you have!$"

EverGrandeCity_PokemonLeague_1F_Text_EchoLanceDefeat:
	.string "LANCE: Magnificent! Your POKéMON\n"
	.string "fought with true champion spirit.$"

EverGrandeCity_PokemonLeague_1F_Text_GauntletCleared:
	.string "The Dream Echoes fade into calm light!\p"
	.string "You have cleared the Classic ELITE\n"
	.string "FOUR Dream Gauntlet! The doors to the\l"
	.string "NOCTARA POKéMON LEAGUE are now open!$"

