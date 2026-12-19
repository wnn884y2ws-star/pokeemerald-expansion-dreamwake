@ Pokémon Dreamwake: Fields of Rest, the fifth dream of the Dream Realm.
@ A dream of Mt. Pyre's summit, where the departed and the families who visit them meet (rift at 23,9).
@ Opens once the Dream Pearl and Dawn Ember are stolen (VAR_MT_PYRE_STATE >= 1).
@ The dreamer is MIRA, who fell asleep at her husband's grave ten years ago.

DreamFieldsOfRest_MapScripts::
	.byte 0

DreamFieldsOfRest_EventScript_Vesna::
	trainerbattle_single TRAINER_DREAMER_VESNA, DreamFieldsOfRest_Text_VesnaIntro, DreamFieldsOfRest_Text_VesnaDefeat
	msgbox DreamFieldsOfRest_Text_VesnaPostBattle, MSGBOX_AUTOCLOSE
	end

DreamFieldsOfRest_EventScript_Mira::
	lock
	faceplayer
	goto_if_set FLAG_DREAM_FIELDS_COMPLETE, DreamFieldsOfRest_EventScript_MiraAfter
	msgbox DreamFieldsOfRest_Text_MiraHello, MSGBOX_DEFAULT
	msgbox DreamFieldsOfRest_Text_MiraGift, MSGBOX_DEFAULT
	giveitem ITEM_TM30
	goto_if_eq VAR_RESULT, FALSE, Common_EventScript_ShowBagIsFull
	giveitem ITEM_SPELL_TAG
	setflag FLAG_DREAM_FIELDS_COMPLETE
	msgbox DreamFieldsOfRest_Text_MiraFarewell, MSGBOX_DEFAULT
	closemessage
	msgbox DreamWhisperingWoods_Text_DreamFades, MSGBOX_DEFAULT
	closemessage
	goto DreamRealm_EventScript_WakeAtRift

DreamFieldsOfRest_EventScript_MiraAfter::
	msgbox DreamFieldsOfRest_Text_MiraAfter, MSGBOX_DEFAULT
	release
	end

DreamFieldsOfRest_Text_VesnaIntro:
	.string "Fufufu… The departed are all around\n"
	.string "us. They want to see a good battle.$"

DreamFieldsOfRest_Text_VesnaDefeat:
	.string "The spirits are applauding you…$"

DreamFieldsOfRest_Text_VesnaPostBattle:
	.string "The old woman by the top keeps waiting\n"
	.string "for someone. She's been here longer\l"
	.string "than any of the ghosts.$"

DreamFieldsOfRest_Text_MiraHello:
	.string "Oh, a visitor. How kind.\p"
	.string "I'm MIRA. I came up here to tend my\n"
	.string "husband's grave, and sat down to rest\l"
	.string "for just a moment…\p"
	.string "Now he visits me every night, and I\n"
	.string "don't want to leave.$"

DreamFieldsOfRest_Text_MiraGift:
	.string "But my grandchildren must be grown by\n"
	.string "now. I'd like to see them again.\p"
	.string "Please, take these. The spirits here\n"
	.string "gave them to me for safekeeping.$"

DreamFieldsOfRest_Text_MiraFarewell:
	.string "When the long night ends, I'll wake up\n"
	.string "and walk down the mountain. I promise.$"

DreamFieldsOfRest_Text_MiraAfter:
	.string "MIRA: He says I'm allowed to go home\n"
	.string "now. I just need the morning.$"
