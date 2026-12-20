MagmaHideout_1F_MapScripts::
	map_script MAP_SCRIPT_ON_TRANSITION, MagmaHideout_1F_OnTransition
	.byte 0

MagmaHideout_1F_OnTransition:
	setvar VAR_JAGGED_PASS_ASH_WEATHER, 0
	call_if_set FLAG_SYS_GAME_CLEAR, MagmaHideout_1F_EventScript_ShowNightShift
	call_if_unset FLAG_SYS_GAME_CLEAR, MagmaHideout_1F_EventScript_HideNightShift
	end

@ Dreamwake: after the Elite Four the Vault runs night shifts again, and
@ Dawson, Bram and Lux each take a rematch once per day (daily flags).
MagmaHideout_1F_EventScript_ShowNightShift::
	clearflag FLAG_HIDE_VAULT_NIGHT_SHIFT
	return

MagmaHideout_1F_EventScript_HideNightShift::
	setflag FLAG_HIDE_VAULT_NIGHT_SHIFT
	return

MagmaHideout_1F_EventScript_Dawson::
	lock
	faceplayer
	goto_if_set FLAG_DAILY_DAWSON_REMATCH, MagmaHideout_1F_EventScript_DawsonRested
	msgbox MagmaHideout_1F_Text_DawsonGreeting, MSGBOX_DEFAULT
	call_if_eq VAR_DREAMWAKE_LEGEND_CHOICE, DREAMWAKE_CHOICE_VIGILION, MagmaHideout_1F_EventScript_DawsonVigilionLine
	msgbox MagmaHideout_1F_Text_DawsonRematchAsk, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, MagmaHideout_1F_EventScript_DawsonDecline
	msgbox MagmaHideout_1F_Text_DawsonRematchStart, MSGBOX_DEFAULT
	cleartrainerflag TRAINER_DAWSON_REMATCH
	trainerbattle_no_intro TRAINER_DAWSON_REMATCH, MagmaHideout_1F_Text_DawsonRematchDefeat
	setflag FLAG_DAILY_DAWSON_REMATCH
	msgbox MagmaHideout_1F_Text_DawsonRematchPost, MSGBOX_DEFAULT
	release
	end

MagmaHideout_1F_EventScript_DawsonVigilionLine::
	msgbox MagmaHideout_1F_Text_DawsonVigilion, MSGBOX_DEFAULT
	return

MagmaHideout_1F_EventScript_DawsonRested::
	msgbox MagmaHideout_1F_Text_DawsonRested, MSGBOX_DEFAULT
	release
	end

MagmaHideout_1F_EventScript_DawsonDecline::
	msgbox MagmaHideout_1F_Text_DawsonDecline, MSGBOX_DEFAULT
	release
	end

MagmaHideout_1F_EventScript_Bram::
	lock
	faceplayer
	goto_if_set FLAG_DAILY_BRAM_REMATCH, MagmaHideout_1F_EventScript_BramRested
	msgbox MagmaHideout_1F_Text_BramRematchAsk, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, MagmaHideout_1F_EventScript_BramDecline
	cleartrainerflag TRAINER_BRAM_REMATCH
	trainerbattle_no_intro TRAINER_BRAM_REMATCH, MagmaHideout_1F_Text_BramRematchDefeat
	setflag FLAG_DAILY_BRAM_REMATCH
	msgbox MagmaHideout_1F_Text_BramRematchPost, MSGBOX_DEFAULT
	release
	end

MagmaHideout_1F_EventScript_BramRested::
	msgbox MagmaHideout_1F_Text_BramRested, MSGBOX_DEFAULT
	release
	end

MagmaHideout_1F_EventScript_BramDecline::
	msgbox MagmaHideout_1F_Text_BramDecline, MSGBOX_DEFAULT
	release
	end

MagmaHideout_1F_EventScript_Lux::
	lock
	faceplayer
	goto_if_set FLAG_DAILY_LUX_REMATCH, MagmaHideout_1F_EventScript_LuxRested
	msgbox MagmaHideout_1F_Text_LuxRematchAsk, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, MagmaHideout_1F_EventScript_LuxDecline
	cleartrainerflag TRAINER_LUX_REMATCH
	trainerbattle_no_intro TRAINER_LUX_REMATCH, MagmaHideout_1F_Text_LuxRematchDefeat
	setflag FLAG_DAILY_LUX_REMATCH
	msgbox MagmaHideout_1F_Text_LuxRematchPost, MSGBOX_DEFAULT
	release
	end

MagmaHideout_1F_EventScript_LuxRested::
	msgbox MagmaHideout_1F_Text_LuxRested, MSGBOX_DEFAULT
	release
	end

MagmaHideout_1F_EventScript_LuxDecline::
	msgbox MagmaHideout_1F_Text_LuxDecline, MSGBOX_DEFAULT
	release
	end

MagmaHideout_1F_Text_DawsonGreeting:
	.string "DAWSON: The VAULT runs on shifts\n"
	.string "again. Day crew, night crew, and\l"
	.string "everyone goes home to sleep.\p"
	.string "Productivity is up. I hate that\n"
	.string "the sleep people were right.$"

MagmaHideout_1F_Text_DawsonVigilion:
	.string "DAWSON: And VIGILION rests with\n"
	.string "you now. I'm told it naps.\l"
	.string "…Good for it.$"

MagmaHideout_1F_Text_DawsonRematchAsk:
	.string "DAWSON: I still don't do anything\n"
	.string "halfway. Care to test my team?$"

MagmaHideout_1F_Text_DawsonRematchStart:
	.string "DAWSON: Full power, then.\n"
	.string "Lights on!$"

MagmaHideout_1F_Text_DawsonRematchDefeat:
	.string "Outmatched again.\n"
	.string "I'll take notes. After I sleep.$"

MagmaHideout_1F_Text_DawsonRematchPost:
	.string "DAWSON: My shift ends soon.\n"
	.string "Strange, looking forward to that.\p"
	.string "Come back tomorrow, {PLAYER}.$"

MagmaHideout_1F_Text_DawsonRested:
	.string "DAWSON: My team is off the clock.\n"
	.string "New policy. Mine, in fact.\p"
	.string "Tomorrow, {PLAYER}.$"

MagmaHideout_1F_Text_DawsonDecline:
	.string "DAWSON: Hmph. Then I'll get back\n"
	.string "to the grid.$"

MagmaHideout_1F_Text_BramRematchAsk:
	.string "BRAM: Hey, it's the kid who beat\n"
	.string "me on my own dig site!\p"
	.string "I'm on night shift and I've had\n"
	.string "exactly one coffee. Battle me?$"

MagmaHideout_1F_Text_BramRematchDefeat:
	.string "Ha! Knocked flat again!\n"
	.string "Best part of the shift!$"

MagmaHideout_1F_Text_BramRematchPost:
	.string "BRAM: The boss makes us clock out\n"
	.string "and sleep now. Can you believe it?\p"
	.string "…I feel amazing, honestly.\n"
	.string "Round two tomorrow!$"

MagmaHideout_1F_Text_BramRested:
	.string "BRAM: My crew's on break.\n"
	.string "Union rules! Come back tomorrow!$"

MagmaHideout_1F_Text_BramDecline:
	.string "BRAM: Aw. I'll go refill my\n"
	.string "thermos, then.$"

MagmaHideout_1F_Text_LuxRematchAsk:
	.string "LUX: I reran DR. SORREL's data.\n"
	.string "Sleep matters. She was right.\p"
	.string "I have new battle numbers too.\n"
	.string "Shall we test them?$"

MagmaHideout_1F_Text_LuxRematchDefeat:
	.string "Outside my error margins.\n"
	.string "Fascinating.$"

MagmaHideout_1F_Text_LuxRematchPost:
	.string "LUX: Another data point. I'll need\n"
	.string "more. Same time tomorrow.$"

MagmaHideout_1F_Text_LuxRested:
	.string "LUX: My team needs eight hours\n"
	.string "of rest. The data is clear.\p"
	.string "Tomorrow.$"

MagmaHideout_1F_Text_LuxDecline:
	.string "LUX: Noted.$"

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

