SeafloorCavern_Room3_MapScripts::
	.byte 0

SeafloorCavern_Room3_EventScript_Shelly::
	trainerbattle_single TRAINER_SHELLY_SEAFLOOR_CAVERN, SeafloorCavern_Room3_Text_ShellyIntro, SeafloorCavern_Room3_Text_ShellyDefeat
	msgbox SeafloorCavern_Room3_Text_ShellyPostBattle, MSGBOX_AUTOCLOSE
	end

SeafloorCavern_Room3_EventScript_Grunt5::
	trainerbattle_single TRAINER_GRUNT_SEAFLOOR_CAVERN_5, SeafloorCavern_Room3_Text_Grunt5Intro, SeafloorCavern_Room3_Text_Grunt5Defeat
	msgbox SeafloorCavern_Room3_Text_Grunt5PostBattle, MSGBOX_AUTOCLOSE
	end

SeafloorCavern_Room3_Text_ShellyIntro:
	.string "SISTER MORPHA: Oh… It's you.\p"
	.string "How did you get down here without a\n"
	.string "submarine? You're amazing, you know.\p"
	.string "The MATRON is just ahead. She's\n"
	.string "about to wake the one who brings\l"
	.string "eternal dreams.\p"
	.string "I… I should stop you. That's my\n"
	.string "duty.\p"
	.string "Please forgive me.$"

SeafloorCavern_Room3_Text_ShellyDefeat:
	.string "SISTER MORPHA: Ah…\p"
	.string "Of course.$"

SeafloorCavern_Room3_Text_ShellyPostBattle:
	.string "SISTER MORPHA: You're so strong.\n"
	.string "I'm sorry you never joined us.\p"
	.string "But… lately, when I tuck the\n"
	.string "patients in at the SANCTUM, I\l"
	.string "wonder.\p"
	.string "Are they really at peace? Or did we\n"
	.string "just stop asking them?\p"
	.string "Never mind. Go. The MATRON is\n"
	.string "waiting.$"

SeafloorCavern_Room3_Text_Grunt5Intro:
	.string "For our dream to come true, we need\n"
	.string "the power of POKéMON.\p"
	.string "But meddlers like you use POKéMON\n"
	.string "to wake us up, even down here!\p"
	.string "Why won't the world just let us\n"
	.string "rest?$"

SeafloorCavern_Room3_Text_Grunt5Defeat:
	.string "Gwah!$"

SeafloorCavern_Room3_Text_Grunt5PostBattle:
	.string "You know, we never question the\n"
	.string "MATRON.\p"
	.string "But here you are, just a kid,\n"
	.string "standing up to her.\p"
	.string "Maybe… there's something to you…$"

