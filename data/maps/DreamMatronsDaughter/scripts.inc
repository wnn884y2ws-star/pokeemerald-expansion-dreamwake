@ Pokémon Dreamwake: The Matron's Daughter, the last dream of the Dream Realm (postgame).
@ A dream of the Lullaby Sanctuary, opened beside the bed of Lethe's daughter WILLA in the
@ real clinic (rift at Aqua Hideout 1F 11,9) once Circadra is caught.
@ Find WILLA at the far end, then lead her back to the rift. Touching it with her wakes you both.
@ FLAG_TEMP_11 hides the far WILLA once she follows you; FLAG_TEMP_12 hides the WILLA by the rift until then.

DreamMatronsDaughter_MapScripts::
	map_script MAP_SCRIPT_ON_TRANSITION, DreamMatronsDaughter_OnTransition
	.byte 0

DreamMatronsDaughter_OnTransition:
	setflag FLAG_TEMP_12
	call_if_set FLAG_DREAM_MATRON_COMPLETE, DreamMatronsDaughter_EventScript_HideWilla
	end

DreamMatronsDaughter_EventScript_HideWilla::
	setflag FLAG_TEMP_11
	return

DreamMatronsDaughter_EventScript_Callum::
	trainerbattle_single TRAINER_DREAMER_CALLUM, DreamMatronsDaughter_Text_CallumIntro, DreamMatronsDaughter_Text_CallumDefeat
	msgbox DreamMatronsDaughter_Text_CallumPostBattle, MSGBOX_AUTOCLOSE
	end

DreamMatronsDaughter_EventScript_Willa::
	lock
	faceplayer
	msgbox DreamMatronsDaughter_Text_WillaFound, MSGBOX_DEFAULT
	msgbox DreamMatronsDaughter_Text_WillaFollow, MSGBOX_DEFAULT
	closemessage
	fadescreen FADE_TO_BLACK
	setflag FLAG_TEMP_11
	removeobject LOCALID_DREAM_MATRON_WILLA
	clearflag FLAG_TEMP_12
	addobject LOCALID_DREAM_MATRON_WILLA_AT_RIFT
	fadescreen FADE_FROM_BLACK
	msgbox DreamMatronsDaughter_Text_WillaGone, MSGBOX_DEFAULT
	release
	end

DreamMatronsDaughter_EventScript_WillaFollowing::
	lock
	faceplayer
	msgbox DreamMatronsDaughter_Text_WillaAtRift, MSGBOX_DEFAULT
	release
	end

@ The rift: with WILLA beside it, waking up takes her with you.
DreamMatronsDaughter_EventScript_Rift::
	goto_if_unset FLAG_TEMP_11, DreamRealm_EventScript_RiftObject
	goto_if_set FLAG_DREAM_MATRON_COMPLETE, DreamRealm_EventScript_RiftObject
	lock
	msgbox DreamMatronsDaughter_Text_WakeTogether, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, DreamRealm_EventScript_Release
	msgbox DreamMatronsDaughter_Text_WillaHearsMom, MSGBOX_DEFAULT
	closemessage
	setflag FLAG_DREAM_MATRON_COMPLETE
	call DreamRealm_EventScript_SleeperWoke
	msgbox DreamWhisperingWoods_Text_DreamFades, MSGBOX_DEFAULT
	closemessage
	goto DreamRealm_EventScript_WakeAtRift

DreamMatronsDaughter_Text_CallumIntro:
	.string "The MATRON sings to us every night.\n"
	.string "Why would anyone want to wake up?$"

DreamMatronsDaughter_Text_CallumDefeat:
	.string "That felt… almost like being awake.$"

DreamMatronsDaughter_Text_CallumPostBattle:
	.string "The little girl at the far end has\n"
	.string "been here the longest. She keeps\l"
	.string "humming the MATRON's lullaby.$"

DreamMatronsDaughter_Text_WillaFound:
	.string "…Mom? No. You're someone else.\p"
	.string "I'm WILLA. I've been waiting here a\n"
	.string "long, long time.\p"
	.string "Mom sings to me every night. I can\n"
	.string "hear her, but I can never find her.\p"
	.string "Something changed, though. The sky\n"
	.string "in here started getting lighter.$"

DreamMatronsDaughter_Text_WillaFollow:
	.string "Do you know the way out? I'll follow\n"
	.string "your footsteps. Don't walk too fast!$"

DreamMatronsDaughter_Text_WillaGone:
	.string "WILLA ran ahead. She must be waiting\n"
	.string "by the rift you came in through.$"

DreamMatronsDaughter_Text_WillaAtRift:
	.string "WILLA: Is this the way? It feels like\n"
	.string "morning on the other side.$"

DreamMatronsDaughter_Text_WakeTogether:
	.string "WILLA takes your hand.\n"
	.string "Step through the rift together?$"

DreamMatronsDaughter_Text_WillaHearsMom:
	.string "WILLA: I can hear her! Mom's right\n"
	.string "there. She's singing my name!$"
