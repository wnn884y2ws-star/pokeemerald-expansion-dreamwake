GraniteCave_1F_MapScripts::
	.byte 0

GraniteCave_1F_EventScript_DozingHiker::
	msgbox GraniteCave_1F_Text_DozingHiker, MSGBOX_NPC
	end

GraniteCave_1F_EventScript_Hiker::
	lock
	faceplayer
	goto_if_set FLAG_RECEIVED_HM_FLASH, GraniteCave_1F_EventScript_ReceivedFlash
	msgbox GraniteCave_1F_Text_GetsDarkAheadHereYouGo, MSGBOX_DEFAULT
	giveitem ITEM_HM_FLASH
	setflag FLAG_RECEIVED_HM_FLASH
	msgbox GraniteCave_1F_Text_ExplainFlash, MSGBOX_DEFAULT
	release
	end

GraniteCave_1F_EventScript_ReceivedFlash::
	msgbox GraniteCave_1F_Text_ExplainFlash, MSGBOX_DEFAULT
	release
	end

GraniteCave_1F_Text_GetsDarkAheadHereYouGo:
	.string "Hey, you. This is UMBRA GROTTO.\p"
	.string "It gets awfully dark ahead. Dark\n"
	.string "enough that you might nod right off.\p"
	.string "That guy who came by earlier…\n"
	.string "STEVEN, I think it was.\p"
	.string "He knew how to use FLASH, so he\n"
	.string "ought to be all right, but…\p"
	.string "Well, for us HIKERS, helping out\n"
	.string "those that we meet is our motto.\p"
	.string "Here you go, I'll pass this on to\n"
	.string "you.$"

GraniteCave_1F_Text_ExplainFlash:
	.string "Teach that hidden move FLASH to\n"
	.string "a POKéMON and use it.\p"
	.string "It lights up even the inky darkness\n"
	.string "of caves.\p"
	.string "But, to use it, you need the GYM BADGE\n"
	.string "from TIDEHUSH's POKéMON GYM.$"


GraniteCave_1F_Text_DozingHiker:
	.string "Yaaawn… The dark in here is so soft,\n"
	.string "and the tide hums through the rock.\p"
	.string "I only sat down for a minute. What\n"
	.string "day is it?$"

@ Pokémon Dreamwake: grotto sleep researcher.
GraniteCave_1F_EventScript_Researcher::
	lock
	faceplayer
	goto_if_set FLAG_RECEIVED_GROTTO_BLANKET_KIT, GraniteCave_1F_EventScript_ResearcherAfter
	msgbox GraniteCave_1F_Text_ResearcherIntro, MSGBOX_DEFAULT
	checkitem ITEM_TM_LULLABY_PULSE
	goto_if_eq VAR_RESULT, TRUE, GraniteCave_1F_EventScript_ResearcherHeldItem
	giveitem ITEM_TM_LULLABY_PULSE
	goto_if_eq VAR_RESULT, FALSE, Common_EventScript_ShowBagIsFull
GraniteCave_1F_EventScript_ResearcherHeldItem::
	giveitem ITEM_WEIGHTED_BLANKET
	goto_if_eq VAR_RESULT, FALSE, Common_EventScript_ShowBagIsFull
	setflag FLAG_RECEIVED_GROTTO_BLANKET_KIT
GraniteCave_1F_EventScript_ResearcherAfter::
	msgbox GraniteCave_1F_Text_ResearcherAfter, MSGBOX_DEFAULT
	release
	end

GraniteCave_1F_Text_ResearcherIntro:
	.string "I study how POKéMON sleep down here,\n"
	.string "where it's nice and dark.\p"
	.string "I've got more gear than I can carry.\n"
	.string "Would you try some of it?$"

GraniteCave_1F_Text_ResearcherAfter:
	.string "LULLABY PULSE hits sleepy foes twice\n"
	.string "as hard.\p"
	.string "A WEIGHTED BLANKET protects and heals\n"
	.string "a POKéMON while it sleeps.$"
