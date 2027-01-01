@ Pokémon Dreamwake: Fields of Rest, the fifth dream of the Dream Realm.
@ A dream of Mt. Pyre's summit, where the departed and the families who visit them meet (rift at 23,9).
@ Opens once the Dream Pearl and Dawn Ember are stolen (VAR_MT_PYRE_STATE >= 1).
@ The dreamer is MIRA, who fell asleep at her husband's grave ten years ago.
@ Postgame (D2 default): once Circadra is caught, you may wake MIRA and guide her to the rift,
@ or let her keep dreaming peacefully with her husband (FLAG_SLEEPER_MIRA_RESTING). Both count as settled.
@ FLAG_TEMP_11 hides far MIRA once she follows you; FLAG_TEMP_12 hides MIRA by the rift until then.

DreamFieldsOfRest_MapScripts::
	map_script MAP_SCRIPT_ON_TRANSITION, DreamFieldsOfRest_OnTransition
	.byte 0

DreamFieldsOfRest_OnTransition:
	setflag FLAG_TEMP_12
	call_if_set FLAG_SLEEPER_MIRA_AWAKE, DreamFieldsOfRest_EventScript_HideMira
	end

DreamFieldsOfRest_EventScript_HideMira::
	setflag FLAG_TEMP_11
	return

DreamFieldsOfRest_EventScript_Vesna::
	trainerbattle_single TRAINER_DREAMER_VESNA, DreamFieldsOfRest_Text_VesnaIntro, DreamFieldsOfRest_Text_VesnaDefeat
	msgbox DreamFieldsOfRest_Text_VesnaPostBattle, MSGBOX_AUTOCLOSE
	end

DreamFieldsOfRest_EventScript_Linda::
	trainerbattle_single TRAINER_DREAMER_LINDA, DreamFieldsOfRest_Text_LindaIntro, DreamFieldsOfRest_Text_LindaDefeat
	msgbox DreamFieldsOfRest_Text_LindaPostBattle, MSGBOX_AUTOCLOSE
	end

DreamFieldsOfRest_EventScript_Elias::
	trainerbattle_single TRAINER_DREAMER_ELIAS, DreamFieldsOfRest_Text_EliasIntro, DreamFieldsOfRest_Text_EliasDefeat
	msgbox DreamFieldsOfRest_Text_EliasPostBattle, MSGBOX_AUTOCLOSE
	end

DreamFieldsOfRest_EventScript_Memory1::
	msgbox DreamFieldsOfRest_Text_Memory1, MSGBOX_SIGN
	end

DreamFieldsOfRest_EventScript_Memory2::
	msgbox DreamFieldsOfRest_Text_Memory2, MSGBOX_SIGN
	end

DreamFieldsOfRest_EventScript_Memory3::
	msgbox DreamFieldsOfRest_Text_Memory3, MSGBOX_SIGN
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
	goto_if_set FLAG_SLEEPER_MIRA_RESTING, DreamFieldsOfRest_EventScript_MiraResting
	goto_if_set FLAG_DEFEATED_RAYQUAZA, DreamFieldsOfRest_EventScript_MiraChoice
	msgbox DreamFieldsOfRest_Text_MiraAfter, MSGBOX_DEFAULT
	release
	end

DreamFieldsOfRest_EventScript_MiraResting::
	msgbox DreamFieldsOfRest_Text_MiraResting, MSGBOX_DEFAULT
	release
	end

DreamFieldsOfRest_EventScript_MiraChoice::
	msgbox DreamFieldsOfRest_Text_MiraMorningCame, MSGBOX_DEFAULT
	msgbox DreamFieldsOfRest_Text_WakeMiraPrompt, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, DreamFieldsOfRest_EventScript_MiraConfirmRest
	msgbox DreamFieldsOfRest_Text_MiraFollow, MSGBOX_DEFAULT
	closemessage
	fadescreen FADE_TO_BLACK
	setflag FLAG_TEMP_11
	removeobject LOCALID_DREAM_FIELDS_MIRA
	clearflag FLAG_TEMP_12
	addobject LOCALID_DREAM_FIELDS_MIRA_AT_RIFT
	fadescreen FADE_FROM_BLACK
	msgbox DreamFieldsOfRest_Text_MiraGoneToRift, MSGBOX_DEFAULT
	release
	end

@ Letting Mira rest is permanent, so ask once more in case of a stray button press.
DreamFieldsOfRest_EventScript_MiraConfirmRest::
	msgbox DreamFieldsOfRest_Text_ConfirmLetMiraRest, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, YES, DreamFieldsOfRest_EventScript_MiraLetRest
	msgbox DreamFieldsOfRest_Text_MiraTakeYourTime, MSGBOX_DEFAULT
	release
	end

DreamFieldsOfRest_EventScript_MiraLetRest::
	msgbox DreamFieldsOfRest_Text_MiraStaysPeacefully, MSGBOX_DEFAULT
	setflag FLAG_SLEEPER_MIRA_RESTING
	call DreamRealm_EventScript_SleeperWoke
	release
	end

DreamFieldsOfRest_EventScript_MiraFollowing::
	lock
	faceplayer
	msgbox DreamFieldsOfRest_Text_MiraAtRift, MSGBOX_DEFAULT
	release
	end

@ The rift: with MIRA beside it, waking up takes her with you.
DreamFieldsOfRest_EventScript_Rift::
	goto_if_unset FLAG_TEMP_11, DreamRealm_EventScript_RiftObject
	goto_if_set FLAG_SLEEPER_MIRA_AWAKE, DreamRealm_EventScript_RiftObject
	lock
	msgbox DreamFieldsOfRest_Text_WakeTogether, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, DreamRealm_EventScript_Release
	msgbox DreamFieldsOfRest_Text_MiraFarewellHusband, MSGBOX_DEFAULT
	closemessage
	setflag FLAG_SLEEPER_MIRA_AWAKE
	call DreamRealm_EventScript_SleeperWoke
	msgbox DreamWhisperingWoods_Text_DreamFades, MSGBOX_DEFAULT
	closemessage
	goto DreamRealm_EventScript_WakeAtRift

DreamFieldsOfRest_Text_VesnaIntro:
	.string "Fufufu… The departed are all around\n"
	.string "us. They want to see a good battle.$"

DreamFieldsOfRest_Text_VesnaDefeat:
	.string "The spirits are applauding you…$"

DreamFieldsOfRest_Text_VesnaPostBattle:
	.string "The old woman by the top keeps waiting\n"
	.string "for someone. She's been here longer\l"
	.string "than any of the ghosts.$"

DreamFieldsOfRest_Text_LindaIntro:
	.string "I climbed up at dusk to speak with\n"
	.string "my grandmother one more time.\p"
	.string "The chimes kept us together here.$"

DreamFieldsOfRest_Text_LindaDefeat:
	.string "I still remember her laugh… even\n"
	.string "when the mist drifts away.$"

DreamFieldsOfRest_Text_LindaPostBattle:
	.string "Not every dreamer here is trapped.\n"
	.string "Some of us just missed goodbye.$"

DreamFieldsOfRest_Text_EliasIntro:
	.string "My wife still waits on the terrace\n"
	.string "when evening settles on the peak.\p"
	.string "Do you blame folks who listen to\n"
	.string "the LULLABY's sweet promise?$"

DreamFieldsOfRest_Text_EliasDefeat:
	.string "You fight with a living heart.\n"
	.string "Perhaps the waking need us too.$"

DreamFieldsOfRest_Text_EliasPostBattle:
	.string "We can carry them in memory once\n"
	.string "the morning sun returns.$"

DreamFieldsOfRest_Text_Memory1:
	.string "Pressed white flowers sit tucked\n"
	.string "beneath this drifting pillow.\p"
	.string "Every evening, families still climb DUSK\n"
	.string "MEMORIAL to visit the departed.\p"
	.string "When the Long Sleep fell, some\n"
	.string "met their loved ones in the fog.$"

DreamFieldsOfRest_Text_Memory2:
	.string "A glass chime sways inside the\n"
	.string "clock, ringing without any wind.\p"
	.string "The sound helps wandering dreamers\n"
	.string "find the stones they came to tend.\p"
	.string "It rings softly for both the lost\n"
	.string "and the ones still missing them.$"

DreamFieldsOfRest_Text_Memory3:
	.string "A faded lullaby sheet clings to\n"
	.string "the pillow's stitched corner.\p"
	.string "Here, grief turns quiet, and lost\n"
	.string "voices feel only a step away.\p"
	.string "That gentle ache is why so many\n"
	.string "are tempted to stay asleep.$"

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

DreamFieldsOfRest_Text_MiraMorningCame:
	.string "MIRA: Oh… The mist is thinning.\n"
	.string "Morning really has come back.\p"
	.string "I promised I'd walk down the mountain\n"
	.string "to see my grandchildren…\p"
	.string "Still, my husband is right here beside\n"
	.string "me. It's so peaceful in this dream.$"

DreamFieldsOfRest_Text_ConfirmLetMiraRest:
	.string "Let MIRA keep dreaming with her\n"
	.string "husband? You won't be able to\l"
	.string "wake her later.$"

DreamFieldsOfRest_Text_MiraTakeYourTime:
	.string "MIRA: Take your time, dear.\n"
	.string "We're not going anywhere.$"

DreamFieldsOfRest_Text_WakeMiraPrompt:
	.string "Wake MIRA and guide her home?$"

DreamFieldsOfRest_Text_MiraFollow:
	.string "MIRA: You're right. He'll still be\n"
	.string "waiting in my heart, and my family\l"
	.string "needs me down below.\p"
	.string "Lead the way, dear. I'll follow you\n"
	.string "to the rift.$"

DreamFieldsOfRest_Text_MiraGoneToRift:
	.string "MIRA walked slowly ahead. She must be\n"
	.string "waiting by the rift you came through.$"

DreamFieldsOfRest_Text_MiraStaysPeacefully:
	.string "MIRA: You'll let me stay with him?\n"
	.string "Oh, bless your kind heart…\p"
	.string "Tell DR. SORREL not to worry about\n"
	.string "this old woman. I am at peace.$"

DreamFieldsOfRest_Text_MiraResting:
	.string "MIRA smiles softly, resting beside\n"
	.string "a quiet memory of her husband.$"

DreamFieldsOfRest_Text_MiraAtRift:
	.string "MIRA: The air on the other side feels\n"
	.string "like a clear mountain morning.$"

DreamFieldsOfRest_Text_WakeTogether:
	.string "MIRA takes your arm.\n"
	.string "Step through the rift together?$"

DreamFieldsOfRest_Text_MiraFarewellHusband:
	.string "MIRA: Goodbye for now, my love.\n"
	.string "I'll bring fresh flowers in the sun.$"
