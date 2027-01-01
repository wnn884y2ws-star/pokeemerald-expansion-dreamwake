NewMauville_Entrance_MapScripts::
	map_script MAP_SCRIPT_ON_LOAD, NewMauville_Entrance_OnLoad
	map_script MAP_SCRIPT_ON_TRANSITION, NewMauville_Entrance_OnTransition
	.byte 0

NewMauville_Entrance_OnLoad:
	call_if_eq VAR_NEW_MAUVILLE_STATE, 0, NewMauville_Entrance_EventScript_CloseDoor
	end

NewMauville_Entrance_EventScript_CloseDoor::
	setmetatile 3, 0, METATILE_Facility_NewMauvilleDoor_Closed_Tile0, TRUE
	setmetatile 4, 0, METATILE_Facility_NewMauvilleDoor_Closed_Tile1, TRUE
	setmetatile 5, 0, METATILE_Facility_NewMauvilleDoor_Closed_Tile2, TRUE
	setmetatile 3, 1, METATILE_Facility_NewMauvilleDoor_Closed_Tile3, TRUE
	setmetatile 4, 1, METATILE_Facility_NewMauvilleDoor_Closed_Tile4, TRUE
	setmetatile 5, 1, METATILE_Facility_NewMauvilleDoor_Closed_Tile5, TRUE
	return

NewMauville_Entrance_OnTransition:
	setflag FLAG_LANDMARK_NEW_MAUVILLE
	end

NewMauville_Entrance_EventScript_Door::
	lockall
	applymovement LOCALID_PLAYER, Common_Movement_WalkInPlaceFasterUp
	waitmovement 0
	msgbox NewMauville_Entrance_Text_DoorIsLocked, MSGBOX_DEFAULT
	checkitem ITEM_BASEMENT_KEY
	goto_if_eq VAR_RESULT, FALSE, NewMauville_Entrance_EventScript_DontOpenDoor
	msgbox NewMauville_Entrance_Text_UseBasementKey, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, NewMauville_Entrance_EventScript_DontOpenDoor
	msgbox NewMauville_Entrance_Text_UsedBasementKey, MSGBOX_DEFAULT
	setmetatile 3, 0, METATILE_Facility_NewMauvilleDoor_Open_Tile0, FALSE
	setmetatile 4, 0, METATILE_Facility_NewMauvilleDoor_Open_Tile1, FALSE
	setmetatile 5, 0, METATILE_Facility_NewMauvilleDoor_Open_Tile2, FALSE
	setmetatile 3, 1, METATILE_Facility_NewMauvilleDoor_Open_Tile3, TRUE
	setmetatile 4, 1, METATILE_Facility_NewMauvilleDoor_Open_Tile4, FALSE
	setmetatile 5, 1, METATILE_Facility_NewMauvilleDoor_Open_Tile5, TRUE
	special DrawWholeMapView
	playse SE_BANG
	setvar VAR_NEW_MAUVILLE_STATE, 1
	releaseall
	end

NewMauville_Entrance_EventScript_DontOpenDoor::
	releaseall
	end

@ Dreamwake: a player who can't SURF off the ROUTE 110 landing would be stranded, so ride back.
NewMauville_Entrance_EventScript_Exit::
	goto_if_unset FLAG_BADGE05_GET, NewMauville_Entrance_EventScript_ForceLift
	checkfieldmove FIELD_MOVE_SURF
	goto_if_eq VAR_RESULT, PARTY_SIZE, NewMauville_Entrance_EventScript_ForceLift
	end

NewMauville_Entrance_EventScript_ForceLift::
	lockall
	msgbox NewMauville_Entrance_Text_RideLiftBack, MSGBOX_DEFAULT
	goto NewMauville_Entrance_EventScript_RideLift
	end

NewMauville_Entrance_EventScript_RideLift::
	closemessage
	warp MAP_MAUVILLE_CITY, 17, 6
	waitstate
	releaseall
	end

NewMauville_Entrance_EventScript_Lineman::
	lock
	faceplayer
	goto_if_ge VAR_NEW_MAUVILLE_STATE, 2, NewMauville_Entrance_EventScript_LinemanDone
	msgbox NewMauville_Entrance_Text_LinemanSurge, MSGBOX_DEFAULT
	goto NewMauville_Entrance_EventScript_LinemanOfferLift
	end

NewMauville_Entrance_EventScript_LinemanDone::
	msgbox NewMauville_Entrance_Text_LinemanSteady, MSGBOX_DEFAULT
	goto NewMauville_Entrance_EventScript_LinemanOfferLift
	end

NewMauville_Entrance_EventScript_LinemanOfferLift::
	msgbox NewMauville_Entrance_Text_AskLiftBack, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, YES, NewMauville_Entrance_EventScript_RideLift
	release
	end

NewMauville_Entrance_Text_DoorIsLocked:
	.string "SUB-STATION ZERO\n"
	.string "DAWNWATCH PERSONNEL ONLY\p"
	.string "The door is locked.$"

NewMauville_Entrance_Text_UseBasementKey:
	.string "Use the BASEMENT KEY?$"

NewMauville_Entrance_Text_UsedBasementKey:
	.string "{PLAYER} used the BASEMENT KEY.\p"
	.string "The door opened!$"


NewMauville_Entrance_Text_RideLiftBack:
	.string "You take the maintenance lift back to\n"
	.string "VOLTWORKS CITY.$"

NewMauville_Entrance_Text_AskLiftBack:
	.string "Take the maintenance lift back to\n"
	.string "VOLTWORKS CITY?$"

NewMauville_Entrance_Text_LinemanSurge:
	.string "DAWNWATCH LINEMAN: Watch out! The\n"
	.string "generator back there is running wild.\p"
	.string "It's feeding the whole surge, and the\n"
	.string "POKéMON down here are gorging on it.\p"
	.string "Hit the floor switches to get through\n"
	.string "the charged doors.$"

NewMauville_Entrance_Text_LinemanSteady:
	.string "DAWNWATCH LINEMAN: Listen to that.\n"
	.string "A nice, even hum.\p"
	.string "Go tell FERRO at the GYM. They'll want\n"
	.string "to thank you in person.$"
