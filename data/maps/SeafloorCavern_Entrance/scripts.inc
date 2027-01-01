SeafloorCavern_Entrance_MapScripts::
	map_script MAP_SCRIPT_ON_RESUME, SeafloorCavern_Entrance_OnResume
	.byte 0

SeafloorCavern_Entrance_OnResume:
	setdivewarp MAP_UNDERWATER_SEAFLOOR_CAVERN, 6, 5
	setescapewarp MAP_UNDERWATER_SEAFLOOR_CAVERN, 6, 5
	end

SeafloorCavern_Entrance_EventScript_Grunt::
	lockall
	goto_if_eq VAR_HAS_TALKED_TO_SEAFLOOR_CAVERN_ENTRANCE_GRUNT, 1, SeafloorCavern_Entrance_EventScript_GruntSpeechShort
	waitse
	playse SE_PIN
	applymovement LOCALID_SEAFLOOR_CAVERN_ENTRANCE_GRUNT, Common_Movement_ExclamationMark
	waitmovement 0
	applymovement LOCALID_SEAFLOOR_CAVERN_ENTRANCE_GRUNT, Common_Movement_Delay48
	waitmovement 0
	delay 20
	call_if_eq VAR_FACING, DIR_WEST, SeafloorCavern_Entrance_EventScript_GruntFacePlayerWest
	call_if_eq VAR_FACING, DIR_EAST, SeafloorCavern_Entrance_EventScript_GruntFacePlayerEast
	call_if_eq VAR_FACING, DIR_NORTH, SeafloorCavern_Entrance_EventScript_GruntFacePlayerNorth
	delay 30
	setvar VAR_HAS_TALKED_TO_SEAFLOOR_CAVERN_ENTRANCE_GRUNT, 1
	copyobjectxytoperm LOCALID_SEAFLOOR_CAVERN_ENTRANCE_GRUNT
	msgbox SeafloorCavern_Entrance_Text_HearMagmaNearMossdeep, MSGBOX_DEFAULT
	closemessage
	applymovement LOCALID_SEAFLOOR_CAVERN_ENTRANCE_GRUNT, Common_Movement_WalkInPlaceFasterUp
	waitmovement 0
	releaseall
	end

SeafloorCavern_Entrance_EventScript_GruntSpeechShort::
	call_if_eq VAR_FACING, DIR_WEST, SeafloorCavern_Entrance_EventScript_GruntFacePlayerWest
	call_if_eq VAR_FACING, DIR_EAST, SeafloorCavern_Entrance_EventScript_GruntFacePlayerEast
	call_if_eq VAR_FACING, DIR_NORTH, SeafloorCavern_Entrance_EventScript_GruntFacePlayerNorth
	msgbox SeafloorCavern_Entrance_Text_HearMagmaNearMossdeepShort, MSGBOX_DEFAULT
	closemessage
	applymovement LOCALID_SEAFLOOR_CAVERN_ENTRANCE_GRUNT, Common_Movement_WalkInPlaceFasterUp
	waitmovement 0
	releaseall
	end

SeafloorCavern_Entrance_EventScript_GruntFacePlayerEast::
	applymovement LOCALID_SEAFLOOR_CAVERN_ENTRANCE_GRUNT, Common_Movement_WalkInPlaceFasterLeft
	waitmovement 0
	return

SeafloorCavern_Entrance_EventScript_GruntFacePlayerWest::
	applymovement LOCALID_SEAFLOOR_CAVERN_ENTRANCE_GRUNT, Common_Movement_WalkInPlaceFasterRight
	waitmovement 0
	return

SeafloorCavern_Entrance_EventScript_GruntFacePlayerNorth::
	applymovement LOCALID_SEAFLOOR_CAVERN_ENTRANCE_GRUNT, Common_Movement_WalkInPlaceFasterDown
	waitmovement 0
	return

SeafloorCavern_Entrance_Text_HearMagmaNearMossdeep:
	.string "Oh! I remember your face!\p"
	.string "If you're here, you must be about to\n"
	.string "wake us up again!\p"
	.string "A restless child like you, do you\n"
	.string "really think you can stop the\l"
	.string "LULLABY?\p"
	.string "You'd fit right in with the\n"
	.string "DAWNWATCH, never sleeping a wink!\p"
	.string "Speaking of the DAWNWATCH, I hear\n"
	.string "they were spotted near STARGAZE.\p"
	.string "All that noise… they'll scare the\n"
	.string "WAILMER.$"

SeafloorCavern_Entrance_Text_HearMagmaNearMossdeepShort:
	.string "A restless child like you, do you\n"
	.string "really think you can stop the\l"
	.string "LULLABY?\p"
	.string "You'd fit right in with the\n"
	.string "DAWNWATCH, never sleeping a wink!\p"
	.string "Speaking of the DAWNWATCH, I hear\n"
	.string "they were spotted near STARGAZE.\p"
	.string "All that noise… they'll scare the\n"
	.string "WAILMER.$"


SeafloorCavern_Entrance_EventScript_ShrineInscriptionWest::
	msgbox SeafloorCavern_Entrance_Text_ShrineInscriptionWest, MSGBOX_SIGN
	end

SeafloorCavern_Entrance_Text_ShrineInscriptionWest:
	.string "SLEEP SHRINE\p"
	.string "“Lay down your weariness, traveler.\n"
	.string "Beyond this door lies the sea where\l"
	.string "every dream is kept.”$"

SeafloorCavern_Entrance_EventScript_ShrineInscriptionEast::
	msgbox SeafloorCavern_Entrance_Text_ShrineInscriptionEast, MSGBOX_SIGN
	end

SeafloorCavern_Entrance_Text_ShrineInscriptionEast:
	.string "“Below, SOMNYX swims among the stars of\n"
	.string "the DREAM SEA.”\p"
	.string "“Let none wake the singer in anger, nor\n"
	.string "keep the sleepers from the morning.”$"

SeafloorCavern_Entrance_EventScript_ShrineKeeper::
	msgbox SeafloorCavern_Entrance_Text_ShrineKeeper, MSGBOX_NPC
	end

SeafloorCavern_Entrance_Text_ShrineKeeper:
	.string "Welcome to the SLEEP SHRINE, child.\p"
	.string "For generations, families came here to\n"
	.string "pray that their sleepers would have\l"
	.string "gentle dreams.\p"
	.string "Past that door the rock thins, and you\n"
	.string "walk into the DREAM SEA ABYSS itself.\l"
	.string "You'll see stars where there should be\l"
	.string "no sky.\p"
	.string "The singing you hear is not yet awake.\n"
	.string "Please… see that it stays gentle.$"
