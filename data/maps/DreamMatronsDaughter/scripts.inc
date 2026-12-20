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

DreamMatronsDaughter_EventScript_Selene::
	trainerbattle_single TRAINER_DREAMER_SELENE, DreamMatronsDaughter_Text_SeleneIntro, DreamMatronsDaughter_Text_SeleneDefeat
	msgbox DreamMatronsDaughter_Text_SelenePostBattle, MSGBOX_AUTOCLOSE
	end

DreamMatronsDaughter_EventScript_Gareth::
	trainerbattle_single TRAINER_DREAMER_GARETH, DreamMatronsDaughter_Text_GarethIntro, DreamMatronsDaughter_Text_GarethDefeat
	msgbox DreamMatronsDaughter_Text_GarethPostBattle, MSGBOX_AUTOCLOSE
	end

DreamMatronsDaughter_EventScript_Memory1::
	msgbox DreamMatronsDaughter_Text_Memory1, MSGBOX_SIGN
	end

DreamMatronsDaughter_EventScript_Memory2::
	msgbox DreamMatronsDaughter_Text_Memory2, MSGBOX_SIGN
	end

DreamMatronsDaughter_EventScript_Memory3::
	msgbox DreamMatronsDaughter_Text_Memory3, MSGBOX_SIGN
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

DreamMatronsDaughter_Text_SeleneIntro:
	.string "We promised the MATRON we would\n"
	.string "keep WILLA company in the quiet.\p"
	.string "If you've come to wake her, prove\n"
	.string "the dawn is worth the climb!$"

DreamMatronsDaughter_Text_SeleneDefeat:
	.string "Your team shines like noon light…\n"
	.string "Even this hush feels ready to end.$"

DreamMatronsDaughter_Text_SelenePostBattle:
	.string "LETHE built the whole LULLABY so\n"
	.string "her daughter wouldn't dream alone.$"

DreamMatronsDaughter_Text_GarethIntro:
	.string "The waking world can be loud and\n"
	.string "cold. Here, WILLA never hurts.\p"
	.string "I won't let you shatter her peace!$"

DreamMatronsDaughter_Text_GarethDefeat:
	.string "Wait… she wasn't hiding from the\n"
	.string "morning. She was waiting for it.$"

DreamMatronsDaughter_Text_GarethPostBattle:
	.string "Listen to the water echoing past\n"
	.string "the stone. It sounds like home.$"

DreamMatronsDaughter_Text_Memory1:
	.string "The clock face trembles with every\n"
	.string "soft note drifting from afar.\p"
	.string "Every night, LETHE sits beside the\n"
	.string "clinic bed and sings for WILLA.\p"
	.string "The song crossed into the dream,\n"
	.string "but never showed her the doorway.$"

DreamMatronsDaughter_Text_Memory2:
	.string "A child's small pillow rests here,\n"
	.string "folded neatly with violet ribbon.\p"
	.string "At first, WILLA liked the quiet\n"
	.string "when her fever finally faded.\p"
	.string "Then weeks stretched into years,\n"
	.string "and she forgot her mom's face.$"

DreamMatronsDaughter_Text_Memory3:
	.string "A streak of golden light lingers\n"
	.string "along this pillow's frayed edge.\p"
	.string "When CIRCADRA turned the sky again,\n"
	.string "WILLA felt morning warm her hands.\p"
	.string "She waited by the far wall, hoping\n"
	.string "someone would lead her to Mom.$"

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
