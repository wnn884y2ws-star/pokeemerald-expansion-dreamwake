MtPyre_1F_MapScripts::
	.byte 0

MtPyre_1F_EventScript_CleanseTagWoman::
	lock
	faceplayer
	goto_if_set FLAG_RECEIVED_CLEANSE_TAG, MtPyre_1F_EventScript_ReceivedCleanseTag
	msgbox MtPyre_1F_Text_TakeThisForYourOwnGood, MSGBOX_DEFAULT
	giveitem ITEM_CLEANSE_TAG
	goto_if_eq VAR_RESULT, FALSE, Common_EventScript_ShowBagIsFull
	setflag FLAG_RECEIVED_CLEANSE_TAG
	release
	end

MtPyre_1F_EventScript_ReceivedCleanseTag::
	msgbox MtPyre_1F_Text_ExplainCleanseTag, MSGBOX_DEFAULT
	release
	end

MtPyre_1F_EventScript_PokefanF::
	msgbox MtPyre_1F_Text_ComeToPayRespects, MSGBOX_NPC
	end

MtPyre_1F_EventScript_Man::
	msgbox MtPyre_1F_Text_RestingPlaceOfZigzagoon, MSGBOX_NPC
	end

MtPyre_1F_Text_TakeThisForYourOwnGood:
	.string "All sorts of spirits wander DUSK\n"
	.string "MEMORIAL, where NOCTARA honors those\l"
	.string "lost to the Long Sleep…\p"
	.string "There is no telling what may happen.\n"
	.string "Take this. It's for your own good.$"

MtPyre_1F_Text_ExplainCleanseTag:
	.string "Have a POKéMON hold that\n"
	.string "CLEANSE TAG.\p"
	.string "It will help ward off wild POKéMON.$"

MtPyre_1F_Text_ComeToPayRespects:
	.string "Did you come to pay your respects to\n"
	.string "those the Long Sleep took from us?\p"
	.string "Their POKéMON rest here beside them.\n"
	.string "You must care for your own very much.$"

MtPyre_1F_Text_RestingPlaceOfZigzagoon:
	.string "My sister fell into the Long Sleep and\n"
	.string "never woke. Her ZIGZAGOON stayed by\l"
	.string "the bed to the very end.\p"
	.string "Now they rest here together. I\n"
	.string "cherished them both…$"


MtPyre_1F_EventScript_MemorialPlaque::
	msgbox MtPyre_1F_Text_MemorialPlaque, MSGBOX_SIGN
	end

MtPyre_1F_Text_MemorialPlaque:
	.string "DUSK MEMORIAL\p"
	.string "“For those of NOCTARA who lay down in\n"
	.string "the Long Sleep and did not rise.”\p"
	.string "“May their dreams be gentle.”$"

MtPyre_1F_EventScript_NamesWall::
	msgbox MtPyre_1F_Text_NamesWall, MSGBOX_SIGN
	end

MtPyre_1F_Text_NamesWall:
	.string "Rows of names are carved into the\n"
	.string "stone.\p"
	.string "Beside many of them is a small lantern,\n"
	.string "lit each evening so a sleeper can find\l"
	.string "the way home.$"

@ Pokémon Dreamwake: TM52 gift.
MtPyre_1F_EventScript_Attendant::
	lock
	faceplayer
	goto_if_set FLAG_RECEIVED_TM_REM_CYCLE, MtPyre_1F_EventScript_AttendantAfter
	msgbox MtPyre_1F_Text_AttendantIntro, MSGBOX_DEFAULT
	giveitem ITEM_TM_REM_CYCLE
	goto_if_eq VAR_RESULT, FALSE, Common_EventScript_ShowBagIsFull
	setflag FLAG_RECEIVED_TM_REM_CYCLE
MtPyre_1F_EventScript_AttendantAfter::
	msgbox MtPyre_1F_Text_AttendantAfter, MSGBOX_DEFAULT
	release
	end

MtPyre_1F_Text_AttendantIntro:
	.string "I tend the shrine lamps here.\p"
	.string "Not all sleep takes people from us.\n"
	.string "Some sleep mends. Please, take this.$"

MtPyre_1F_Text_AttendantAfter:
	.string "REM CYCLE restores half of a POKéMON's\n"
	.string "HP, then it naps for one turn.$"
