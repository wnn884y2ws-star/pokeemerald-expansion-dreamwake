MagmaHideout_2F_2R_MapScripts::
	.byte 0

MagmaHideout_2F_2R_EventScript_Grunt15::
	trainerbattle_single TRAINER_GRUNT_MAGMA_HIDEOUT_15, MagmaHideout_2F_2R_Text_Grunt15Intro, MagmaHideout_2F_2R_Text_Grunt15Defeat
	msgbox MagmaHideout_2F_2R_Text_Grunt15PostBattle, MSGBOX_AUTOCLOSE
	end

MagmaHideout_2F_2R_EventScript_Grunt6::
	trainerbattle_single TRAINER_GRUNT_MAGMA_HIDEOUT_6, MagmaHideout_2F_2R_Text_Grunt6Intro, MagmaHideout_2F_2R_Text_Grunt6Defeat
	msgbox MagmaHideout_2F_2R_Text_Grunt6PostBattle, MSGBOX_AUTOCLOSE
	end

MagmaHideout_2F_2R_EventScript_Grunt7::
	trainerbattle_single TRAINER_GRUNT_MAGMA_HIDEOUT_7, MagmaHideout_2F_2R_Text_Grunt7Intro, MagmaHideout_2F_2R_Text_Grunt7Defeat
	msgbox MagmaHideout_2F_2R_Text_Grunt7PostBattle, MSGBOX_AUTOCLOSE
	end

MagmaHideout_2F_2R_EventScript_Grunt8::
	trainerbattle_single TRAINER_GRUNT_MAGMA_HIDEOUT_8, MagmaHideout_2F_2R_Text_Grunt8Intro, MagmaHideout_2F_2R_Text_Grunt8Defeat
	msgbox MagmaHideout_2F_2R_Text_Grunt8PostBattle, MSGBOX_AUTOCLOSE
	end

MagmaHideout_2F_2R_Text_Grunt15Intro:
	.string "I don't have a problem with you. I'm\n"
	.string "just following the work order!$"

MagmaHideout_2F_2R_Text_Grunt15Defeat:
	.string "I may have lost, but…$"

MagmaHideout_2F_2R_Text_Grunt15PostBattle:
	.string "We dug up something beyond belief!\n"
	.string "And we got the DAWN EMBER!\p"
	.string "All that's left is for the DIRECTOR\n"
	.string "to throw the switch… Hahaha!$"

MagmaHideout_2F_2R_Text_Grunt6Intro:
	.string "I'm so tired. Maybe I should've\n"
	.string "joined the LULLABY instead…$"

MagmaHideout_2F_2R_Text_Grunt6Defeat:
	.string "Yeah, I really may not be cut out for\n"
	.string "the DAWNWATCH…$"

MagmaHideout_2F_2R_Text_Grunt6PostBattle:
	.string "Don't you ever miss sleeping in,\n"
	.string "working in a place like this?$"

MagmaHideout_2F_2R_Text_Grunt7Intro:
	.string "You can feel a hum through the floor\n"
	.string "sometimes.\p"
	.string "Could it be the generators? Or is it\n"
	.string "VIGIL…\p"
	.string "Whoops! No, no, never mind!$"

MagmaHideout_2F_2R_Text_Grunt7Defeat:
	.string "You're a fired-up battler. Like a\n"
	.string "power surge!$"

MagmaHideout_2F_2R_Text_Grunt7PostBattle:
	.string "You just happened to win this time,\n"
	.string "but that doesn't matter.\p"
	.string "The DAWNWATCH's goal is about to\n"
	.string "be reached!$"

MagmaHideout_2F_2R_Text_Grunt8Intro:
	.string "One of our guys was freaking out\n"
	.string "that he lost his DAWNWATCH PASS…\p"
	.string "Wait a minute! Was it you who found\n"
	.string "it?$"

MagmaHideout_2F_2R_Text_Grunt8Defeat:
	.string "I'm having trouble believing this…$"

MagmaHideout_2F_2R_Text_Grunt8PostBattle:
	.string "I'm getting this feeling that our plan\n"
	.string "is going to end in failure…$"

