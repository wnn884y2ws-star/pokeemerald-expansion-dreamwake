MagmaHideout_3F_1R_MapScripts::
	.byte 0

MagmaHideout_3F_1R_EventScript_Grunt9::
	trainerbattle_single TRAINER_GRUNT_MAGMA_HIDEOUT_9, MagmaHideout_3F_1R_Text_Grunt9Intro, MagmaHideout_3F_1R_Text_Grunt9Defeat
	msgbox MagmaHideout_3F_1R_Text_Grunt9PostBattle, MSGBOX_AUTOCLOSE
	end

MagmaHideout_3F_1R_EventScript_Grunt16::
	trainerbattle_single TRAINER_GRUNT_MAGMA_HIDEOUT_16, MagmaHideout_3F_1R_Text_Grunt16Intro, MagmaHideout_3F_1R_Text_Grunt16Defeat
	msgbox MagmaHideout_3F_1R_Text_Grunt16PostBattle, MSGBOX_AUTOCLOSE
	end

MagmaHideout_3F_1R_Text_Grunt9Intro:
	.string "What did I do to deserve this\n"
	.string "posting? Third double shift this\l"
	.string "week!\p"
	.string "My eyes are burning up!$"

MagmaHideout_3F_1R_Text_Grunt9Defeat:
	.string "I'm getting heat exhaustion… and\n"
	.string "regular exhaustion…$"

MagmaHideout_3F_1R_Text_Grunt9PostBattle:
	.string "Do you think it's odd that we wear\n"
	.string "headlamps in a volcano full of glowing\l"
	.string "magma?$"

MagmaHideout_3F_1R_Text_Grunt16Intro:
	.string "We joined to help the DIRECTOR\n"
	.string "build his tireless new world.\p"
	.string "I don't care if you're with the\n"
	.string "LULLABY or just some kid passing\l"
	.string "by.\p"
	.string "No one slows us down and gets away\n"
	.string "with it!$"

MagmaHideout_3F_1R_Text_Grunt16Defeat:
	.string "Oh, no!\n"
	.string "You're not to be trusted at all!$"

MagmaHideout_3F_1R_Text_Grunt16PostBattle:
	.string "Listen to me. The DAWNWATCH is\n"
	.string "right!\p"
	.string "Don't listen to the LULLABY. They'll\n"
	.string "sing you to sleep and never let you\l"
	.string "wake!$"

