MagmaHideout_1F_MapScripts::
	map_script MAP_SCRIPT_ON_TRANSITION, MagmaHideout_1F_OnTransition
	.byte 0

MagmaHideout_1F_OnTransition:
	setvar VAR_JAGGED_PASS_ASH_WEATHER, 0
	end

MagmaHideout_1F_EventScript_Grunt1::
	trainerbattle_single TRAINER_GRUNT_MAGMA_HIDEOUT_1, MagmaHideout_1F_Text_Grunt1Intro, MagmaHideout_1F_Text_Grunt1Defeat
	msgbox MagmaHideout_1F_Text_Grunt1PostBattle, MSGBOX_AUTOCLOSE
	end

MagmaHideout_1F_EventScript_Grunt2::
	trainerbattle_single TRAINER_GRUNT_MAGMA_HIDEOUT_2, MagmaHideout_1F_Text_Grunt2Intro, MagmaHideout_1F_Text_Grunt2Defeat
	msgbox MagmaHideout_1F_Text_Grunt2PostBattle, MSGBOX_AUTOCLOSE
	end

MagmaHideout_1F_Text_Grunt1Intro:
	.string "At DAWNWATCH shift change, we get\n"
	.string "posts in the order we clock in.\p"
	.string "That's why I'm stuck in this corner.\n"
	.string "I always clock in late!$"

MagmaHideout_1F_Text_Grunt1Defeat:
	.string "I'm always late for safety briefings,\n"
	.string "too!\p"
	.string "I hate to say it, but I'm running on\n"
	.string "empty…$"

MagmaHideout_1F_Text_Grunt1PostBattle:
	.string "Okay, I'll set three alarms from now\n"
	.string "on… Wait, we're not supposed to\l"
	.string "sleep at all.$"

MagmaHideout_1F_Text_Grunt2Intro:
	.string "The DIRECTOR told us to dig into\n"
	.string "MT. CHIMNEY, so we dug and dug,\l"
	.string "around the clock.\p"
	.string "And down here, we found something\n"
	.string "that blew our minds!\p"
	.string "What did we find?\p"
	.string "Hahaha! I'll tell you if you beat me!$"

MagmaHideout_1F_Text_Grunt2Defeat:
	.string "Arrgh! Breaker tripped!$"

MagmaHideout_1F_Text_Grunt2PostBattle:
	.string "I won't tell you after all. You'll find\n"
	.string "out when you get there!\p"
	.string "It's better to save surprises for\n"
	.string "the end of the shift, don't you\l"
	.string "think?$"

