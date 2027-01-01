EverGrandeCity_MapScripts::
	map_script MAP_SCRIPT_ON_TRANSITION, EverGrandeCity_OnTransition
	.byte 0

EverGrandeCity_OnTransition:
	call_if_set FLAG_SYS_WEATHER_CTRL, Common_EventScript_SetAbnormalWeather
	call_if_unset FLAG_SYS_GAME_CLEAR, EverGrandeCity_EventScript_HideShuttlePilot
	end

EverGrandeCity_EventScript_HideShuttlePilot::
	setflag FLAG_TEMP_11
	return

@ Dreamwake: after the League, a shuttle runs from the summit to TWILIGHT TOWER.
@ It lands at the same harbour spot as the ferry, so the BATTLE FRONTIER's
@ first-visit welcome still happens at its front gate.
EverGrandeCity_EventScript_ShuttlePilot::
	lock
	faceplayer
	msgbox EverGrandeCity_Text_ShuttleOffer, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, EverGrandeCity_EventScript_ShuttleDeclined
	msgbox EverGrandeCity_Text_ShuttleDepart, MSGBOX_DEFAULT
	closemessage
	warp MAP_BATTLE_FRONTIER_OUTSIDE_WEST, 19, 67
	waitstate
	release
	end

EverGrandeCity_EventScript_ShuttleDeclined::
	msgbox EverGrandeCity_Text_ShuttleDeclined, MSGBOX_DEFAULT
	release
	end

EverGrandeCity_EventScript_ApexOverlook::
	msgbox EverGrandeCity_Text_ApexOverlook, MSGBOX_SIGN
	end

EverGrandeCity_EventScript_VictoryRoadSign::
	msgbox EverGrandeCity_Text_EnteringVictoryRoad, MSGBOX_SIGN
	end

EverGrandeCity_EventScript_CitySign::
	msgbox EverGrandeCity_Text_CitySign, MSGBOX_SIGN
	end

EverGrandeCity_EventScript_PokemonLeagueSign::
	msgbox EverGrandeCity_Text_EnteringPokemonLeague, MSGBOX_SIGN
	end

@ The first time up the falls, the 8-Badge Seal greets the player. Only the
@ eighth badge lets WATERFALL work here, so the falls are the seal.
EverGrandeCity_EventScript_SetVisitedEverGrande::
	goto_if_set FLAG_VISITED_EVER_GRANDE_CITY, EverGrandeCity_EventScript_VisitedEverGrandeDone
	lockall
	msgbox EverGrandeCity_Text_SealOpens, MSGBOX_DEFAULT
	setflag FLAG_VISITED_EVER_GRANDE_CITY
	releaseall
EverGrandeCity_EventScript_VisitedEverGrandeDone::
	setvar VAR_TEMP_1, 1
	end

EverGrandeCity_Text_EnteringVictoryRoad:
	.string "MOUNT GNOMON ASCENT\n"
	.string "The climb to the HIGH SUMMIT.$"

EverGrandeCity_Text_EnteringPokemonLeague:
	.string "NOCTARA POKéMON LEAGUE\p"
	.string "The HIGH APEX of the Sundial, where\n"
	.string "the ELITE FOUR and CHAMPION wait.$"

EverGrandeCity_Text_CitySign:
	.string "MOUNT GNOMON SUMMIT - THE 8-BADGE SEAL\p"
	.string "“Eight lights open the High Summit.\n"
	.string "The lower shoulder holds the SUNDIAL\l"
	.string "SPIRE. This height is not so freely\l"
	.string "given.”$"

EverGrandeCity_Text_SealOpens:
	.string "Your eight BADGES glow as you crest\n"
	.string "the falls…\p"
	.string "The 8-BADGE SEAL of MOUNT GNOMON\n"
	.string "recognizes you!$"

EverGrandeCity_Text_ApexOverlook:
	.string "THE HIGH APEX OF NOCTARA'S SUNDIAL\p"
	.string "All of NOCTARA rings the mountain,\n"
	.string "like the hours on a clock face.\p"
	.string "Far to the south, DAWNBREAK VILLAGE\n"
	.string "marks six o'clock, where you began.$"

EverGrandeCity_Text_ShuttleOffer:
	.string "PILOT: CHAMPION! I fly the summit\n"
	.string "shuttle to TWILIGHT TOWER.\p"
	.string "Sixteen of the region's best are\n"
	.string "waiting there at full strength.\p"
	.string "Shall we take off?$"

EverGrandeCity_Text_ShuttleDepart:
	.string "PILOT: Hold on tight. It's a long way\n"
	.string "down from the top of the world!$"

EverGrandeCity_Text_ShuttleDeclined:
	.string "PILOT: The shuttle waits whenever\n"
	.string "you're ready.$"
