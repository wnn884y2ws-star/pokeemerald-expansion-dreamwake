MagmaHideout_3F_2R_MapScripts::
	.byte 0

MagmaHideout_3F_2R_EventScript_Grunt10::
	trainerbattle_single TRAINER_GRUNT_MAGMA_HIDEOUT_10, MagmaHideout_3F_2R_Text_Grunt10Intro, MagmaHideout_3F_2R_Text_Grunt10Defeat
	msgbox MagmaHideout_3F_2R_Text_Grunt10PostBattle, MSGBOX_AUTOCLOSE
	end

MagmaHideout_3F_2R_Text_Grunt10Intro:
	.string "I understand everything the\n"
	.string "DIRECTOR says. But you know what?\p"
	.string "Digging up a super-ancient\n"
	.string "POKéMON, ripping off someone's\l"
	.string "METEORITE, burying that sleep\l"
	.string "research…\p"
	.string "I think we're going a little too far.\n"
	.string "What do you think?$"

MagmaHideout_3F_2R_Text_Grunt10Defeat:
	.string "Yeah, I think we are doing something\n"
	.string "wrong somehow.$"

MagmaHideout_3F_2R_Text_Grunt10PostBattle:
	.string "You know, losing to you cleared my\n"
	.string "mind. Maybe I'm just tired.\p"
	.string "The next time I see the DIRECTOR,\n"
	.string "I'm going to ask him about what we\l"
	.string "do.$"

