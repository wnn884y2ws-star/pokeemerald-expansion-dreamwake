PacifidlogTown_MapScripts::
	map_script MAP_SCRIPT_ON_TRANSITION, PacifidlogTown_OnTransition
	map_script MAP_SCRIPT_ON_RESUME, PacifidlogTown_OnResume
	.byte 0

PacifidlogTown_OnTransition:
	setflag FLAG_VISITED_PACIFIDLOG_TOWN
	end

PacifidlogTown_OnResume:
	setstepcallback STEP_CB_PACIFIDLOG_BRIDGE
	end

PacifidlogTown_EventScript_NinjaBoy::
	msgbox PacifidlogTown_Text_NeatHousesOnWater, MSGBOX_NPC
	end

PacifidlogTown_EventScript_Girl::
	msgbox PacifidlogTown_Text_FastRunningCurrent, MSGBOX_NPC
	end

PacifidlogTown_EventScript_Fisherman::
	msgbox PacifidlogTown_Text_SkyPillarTooScary, MSGBOX_NPC
	end

PacifidlogTown_EventScript_TownSign::
	msgbox PacifidlogTown_Text_TownSign, MSGBOX_SIGN
	end

PacifidlogTown_Text_FastRunningCurrent:
	.string "The sea between DRIFTWAKE and EQUINOX\n"
	.string "has a fast-running tide.\p"
	.string "At evening it turns, and you can see\n"
	.string "lanterns riding it out to the sleepers.\p"
	.string "If you SURF then, you could end up\n"
	.string "swept away somewhere else.$"

PacifidlogTown_Text_NeatHousesOnWater:
	.string "See, isn't it neat?\n"
	.string "These houses are on water!\p"
	.string "I was born here!$"

PacifidlogTown_Text_SkyPillarTooScary:
	.string "The SUNDIAL SPIRE?\p"
	.string "…Oh, you must mean that tall, tall tower\n"
	.string "a little further out.\p"
	.string "It stands on the low southern shoulder\n"
	.string "of MOUNT GNOMON. Follow the causeway\l"
	.string "of rocks west on ROUTE 131.\p"
	.string "But the door stays sealed. Climbing it\n"
	.string "isn't something you do on a whim.\p"
	.string "Life at sea level in DRIFTWAKE, that\n"
	.string "suits me fine.$"

PacifidlogTown_Text_TownSign:
	.string "DRIFTWAKE FLOAT\p"
	.string "“Where the evening tide carries every\n"
	.string "lantern home.”$"


PacifidlogTown_EventScript_CausewayWarden::
	msgbox PacifidlogTown_Text_CausewayWarden, MSGBOX_NPC
	end

PacifidlogTown_Text_CausewayWarden:
	.string "I tend the ropes on the old causeway,\n"
	.string "dear.\p"
	.string "West of here, past ROUTE 131, the rocks\n"
	.string "rise toward the SUNDIAL SPIRE on MOUNT\l"
	.string "GNOMON's lower shoulder.\p"
	.string "But the true ascent of MOUNT GNOMON is\n"
	.string "another matter. The 8-BADGE SEAL holds\l"
	.string "it shut.\p"
	.string "Only a TRAINER who has bested all eight\n"
	.string "GYMS, even the DRAGONS of CALDERA\l"
	.string "MIRROR, may climb to the summit.$"
