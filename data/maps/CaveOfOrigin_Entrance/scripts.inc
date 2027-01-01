CaveOfOrigin_Entrance_MapScripts::
	map_script MAP_SCRIPT_ON_RESUME, CaveOfOrigin_Entrance_OnResume
	.byte 0

CaveOfOrigin_Entrance_OnResume:
	setescapewarp MAP_SOOTOPOLIS_CITY, 31, 17
	end


CaveOfOrigin_Entrance_EventScript_InscriptionWest::
	msgbox CaveOfOrigin_Entrance_Text_InscriptionWest, MSGBOX_SIGN
	end

CaveOfOrigin_Entrance_Text_InscriptionWest:
	.string "Ancient letters circle a carving of a\n"
	.string "great DRAGON.\p"
	.string "“Here the CYCLE GUARDIAN laid its first\n"
	.string "coil.”$"

CaveOfOrigin_Entrance_EventScript_InscriptionEast::
	msgbox CaveOfOrigin_Entrance_Text_InscriptionEast, MSGBOX_SIGN
	end

CaveOfOrigin_Entrance_Text_InscriptionEast:
	.string "“Only those who honor both the night\n"
	.string "and the day may walk down into the\l"
	.string "DREAMING HOLLOW.”$"
