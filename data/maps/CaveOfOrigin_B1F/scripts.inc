CaveOfOrigin_B1F_MapScripts::
	.byte 0

CaveOfOrigin_B1F_EventScript_Wallace::
	lock
	faceplayer
	goto_if_ne VAR_DREAMWAKE_LEGEND_CHOICE, DREAMWAKE_CHOICE_NONE, CaveOfOrigin_B1F_EventScript_AskWhereIsCircadra
	goto_if_set FLAG_HEARD_DREAMING_HOLLOW_STORY, CaveOfOrigin_B1F_EventScript_ReadyToChoose
	msgbox CaveOfOrigin_B1F_Text_WallaceStory, MSGBOX_DEFAULT
	setflag FLAG_HEARD_DREAMING_HOLLOW_STORY
	msgbox CaveOfOrigin_B1F_Text_YouMustChoose, MSGBOX_DEFAULT
	goto CaveOfOrigin_B1F_EventScript_ChooseLegendary
	end

CaveOfOrigin_B1F_EventScript_ReadyToChoose::
	msgbox CaveOfOrigin_B1F_Text_ReadyToChoose, MSGBOX_DEFAULT
	goto CaveOfOrigin_B1F_EventScript_ChooseLegendary
	end

@ Dreamwake: the legendary choice. The player battles and catches either
@ Somnyx or Vigilion here. VAR_DREAMWAKE_LEGEND_CHOICE is only set once the
@ catch succeeds, so fainting it or running away lets the player try again.
CaveOfOrigin_B1F_EventScript_ChooseLegendary::
	message CaveOfOrigin_B1F_Text_WhichWillYouStandWith
	waitmessage
	dynmultichoice 0, 0, FALSE, 3, 0, DYN_MULTICHOICE_CB_NONE, CaveOfOrigin_B1F_Text_OptionSomnyx, CaveOfOrigin_B1F_Text_OptionVigilion, CaveOfOrigin_B1F_Text_OptionNotYet
	switch VAR_RESULT
	case 0, CaveOfOrigin_B1F_EventScript_ChoseSomnyx
	case 1, CaveOfOrigin_B1F_EventScript_ChoseVigilion
	goto CaveOfOrigin_B1F_EventScript_NotReady
	end

CaveOfOrigin_B1F_EventScript_NotReady::
	msgbox CaveOfOrigin_B1F_Text_TakeYourTime, MSGBOX_DEFAULT
	release
	end

CaveOfOrigin_B1F_EventScript_ChoseSomnyx::
	msgbox CaveOfOrigin_B1F_Text_ConfirmSomnyx, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, CaveOfOrigin_B1F_EventScript_ChooseLegendary
	msgbox CaveOfOrigin_B1F_Text_SomnyxAnswers, MSGBOX_DEFAULT
	closemessage
	setvar VAR_TEMP_3, DREAMWAKE_CHOICE_SOMNYX
	setvar VAR_TEMP_4, SPECIES_SOMNYX
	call CaveOfOrigin_B1F_EventScript_LegendaryRises
	setwildbattle SPECIES_SOMNYX, 45
	goto CaveOfOrigin_B1F_EventScript_BattleChosenLegendary
	end

CaveOfOrigin_B1F_EventScript_ChoseVigilion::
	msgbox CaveOfOrigin_B1F_Text_ConfirmVigilion, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, CaveOfOrigin_B1F_EventScript_ChooseLegendary
	msgbox CaveOfOrigin_B1F_Text_VigilionAnswers, MSGBOX_DEFAULT
	closemessage
	setvar VAR_TEMP_3, DREAMWAKE_CHOICE_VIGILION
	setvar VAR_TEMP_4, SPECIES_VIGILION
	call CaveOfOrigin_B1F_EventScript_LegendaryRises
	setwildbattle SPECIES_VIGILION, 45
	goto CaveOfOrigin_B1F_EventScript_BattleChosenLegendary
	end

@ VAR_TEMP_4 = species, for its cry
CaveOfOrigin_B1F_EventScript_LegendaryRises::
	applymovement LOCALID_CAVE_OF_ORIGIN_WALLACE, Common_Movement_WalkInPlaceFasterUp
	applymovement LOCALID_PLAYER, Common_Movement_WalkInPlaceFasterUp
	waitmovement 0
	waitse
	playmoncry VAR_TEMP_4, CRY_MODE_ENCOUNTER
	setvar VAR_0x8004, 1  @ vertical pan
	setvar VAR_0x8005, 1  @ horizontal pan
	setvar VAR_0x8006, 8  @ num shakes
	setvar VAR_0x8007, 5  @ shake delay
	special ShakeCamera
	waitstate
	waitmoncry
	return

@ VAR_TEMP_3 = the DREAMWAKE_CHOICE_* to store if the catch succeeds
CaveOfOrigin_B1F_EventScript_BattleChosenLegendary::
	special BattleSetup_StartLegendaryBattle
	specialvar VAR_RESULT, GetBattleOutcome
	goto_if_eq VAR_RESULT, B_OUTCOME_CAUGHT, CaveOfOrigin_B1F_EventScript_CaughtChosenLegendary
	applymovement LOCALID_CAVE_OF_ORIGIN_WALLACE, Common_Movement_FacePlayer
	waitmovement 0
	msgbox CaveOfOrigin_B1F_Text_ItSankBackIntoTheHollow, MSGBOX_DEFAULT
	release
	end

CaveOfOrigin_B1F_EventScript_CaughtChosenLegendary::
	copyvar VAR_DREAMWAKE_LEGEND_CHOICE, VAR_TEMP_3
	call_if_eq VAR_DREAMWAKE_LEGEND_CHOICE, DREAMWAKE_CHOICE_SOMNYX, CaveOfOrigin_B1F_EventScript_HideSomnyxInSootopolis
	call_if_eq VAR_DREAMWAKE_LEGEND_CHOICE, DREAMWAKE_CHOICE_VIGILION, CaveOfOrigin_B1F_EventScript_HideVigilionInSootopolis
	applymovement LOCALID_CAVE_OF_ORIGIN_WALLACE, Common_Movement_FacePlayer
	waitmovement 0
	call_if_eq VAR_DREAMWAKE_LEGEND_CHOICE, DREAMWAKE_CHOICE_SOMNYX, CaveOfOrigin_B1F_EventScript_VigilionBreaksFree
	call_if_eq VAR_DREAMWAKE_LEGEND_CHOICE, DREAMWAKE_CHOICE_VIGILION, CaveOfOrigin_B1F_EventScript_SomnyxBreaksFree
	goto CaveOfOrigin_B1F_EventScript_AskWhereIsCircadra
	end

@ In Sootopolis, Somnyx and Vigilion sit in Kyogre's and Groudon's object slots
@ (the *_KYOGRE / *_GROUDON graphics draw them), so hide the one the player just caught.
CaveOfOrigin_B1F_EventScript_HideSomnyxInSootopolis::
	setflag FLAG_HIDE_SOOTOPOLIS_CITY_KYOGRE
	return

CaveOfOrigin_B1F_EventScript_HideVigilionInSootopolis::
	setflag FLAG_HIDE_SOOTOPOLIS_CITY_GROUDON
	return

CaveOfOrigin_B1F_EventScript_VigilionBreaksFree::
	msgbox CaveOfOrigin_B1F_Text_VigilionBreaksFree, MSGBOX_DEFAULT
	return

CaveOfOrigin_B1F_EventScript_SomnyxBreaksFree::
	msgbox CaveOfOrigin_B1F_Text_SomnyxBreaksFree, MSGBOX_DEFAULT
	return

CaveOfOrigin_B1F_EventScript_AskWhereIsCircadra::
	msgbox CaveOfOrigin_B1F_Text_CircadraLegend, MSGBOX_DEFAULT
	closemessage
	applymovement LOCALID_CAVE_OF_ORIGIN_WALLACE, Common_Movement_WalkInPlaceFasterUp
	waitmovement 0
	delay 60
	playse SE_PIN
	applymovement LOCALID_CAVE_OF_ORIGIN_WALLACE, Common_Movement_ExclamationMark
	waitmovement 0
	applymovement LOCALID_CAVE_OF_ORIGIN_WALLACE, Common_Movement_Delay48
	waitmovement 0
	delay 30
	applymovement LOCALID_CAVE_OF_ORIGIN_WALLACE, Common_Movement_FacePlayer
	waitmovement 0
	message CaveOfOrigin_B1F_Text_WhereIsRayquaza
	waitmessage
	goto CaveOfOrigin_B1F_EventScript_WheresRayquaza

CaveOfOrigin_B1F_EventScript_WheresRayquaza::
	multichoice 0, 0, MULTI_WHERES_RAYQUAZA, FALSE
	switch VAR_RESULT
	case 0, CaveOfOrigin_B1F_EventScript_AtCaveOfOrigin
	case 1, CaveOfOrigin_B1F_EventScript_AtMtPyre
	case 2, CaveOfOrigin_B1F_EventScript_AtSkyPillar
	case 3, CaveOfOrigin_B1F_EventScript_DontRemember
	goto CaveOfOrigin_B1F_EventScript_DontRemember
	end

CaveOfOrigin_B1F_EventScript_AtCaveOfOrigin::
	message CaveOfOrigin_B1F_Text_ButWereInCaveOfOrigin
	waitmessage
	goto CaveOfOrigin_B1F_EventScript_WheresRayquaza

CaveOfOrigin_B1F_EventScript_AtMtPyre::
	message CaveOfOrigin_B1F_Text_OldLadyDidntMentionThat
	waitmessage
	goto CaveOfOrigin_B1F_EventScript_WheresRayquaza

CaveOfOrigin_B1F_EventScript_DontRemember::
	message CaveOfOrigin_B1F_Text_CantYouRememberSomehow
	waitmessage
	goto CaveOfOrigin_B1F_EventScript_WheresRayquaza

CaveOfOrigin_B1F_EventScript_AtSkyPillar::
	msgbox CaveOfOrigin_B1F_Text_WellHeadToSkyPillar, MSGBOX_DEFAULT
	closemessage
	playse SE_EXIT
	fadescreenspeed FADE_TO_BLACK, 4
	setflag FLAG_WALLACE_GOES_TO_SKY_PILLAR
	setvar VAR_SOOTOPOLIS_CITY_STATE, 3
	removeobject LOCALID_CAVE_OF_ORIGIN_WALLACE
	clearflag FLAG_HIDE_SKY_PILLAR_WALLACE
	fadescreen FADE_FROM_BLACK
	release
	end

CaveOfOrigin_B1F_Text_WallaceStory:
	.string "Ah, so you are {PLAYER}{KUN}? I've\n"
	.string "heard tales of your exploits.\p"
	.string "My name is WALLACE.\p"
	.string "I once guarded the shrine of CALDERA\n"
	.string "MIRROR, and now I serve the POKéMON\l"
	.string "LEAGUE as its emissary.\p"
	.string "When I left, I entrusted CALDERA GYM\n"
	.string "to AURELIUS.\p"
	.string "… … … … … … … … … … … …\p"
	.string "SOMNYX and VIGILION, the two\n"
	.string "POKéMON clashing here, are the\l"
	.string "ancient POKéMON of dreams and of\l"
	.string "waking.\p"
	.string "This hollow is where they first\n"
	.string "dreamed and first woke. Their power\l"
	.string "flows from here.\p"
	.string "Neither of them can win. Each one is\n"
	.string "only tearing the sky further apart.$"

CaveOfOrigin_B1F_Text_YouMustChoose:
	.string "WALLACE: Listen to me, {PLAYER}{KUN}.\p"
	.string "One of them is reaching for you\n"
	.string "through the hollow. Can you feel it?\p"
	.string "If a TRAINER stands with one of them,\n"
	.string "its power will settle.\p"
	.string "But the other one will break free,\n"
	.string "and nothing will hold it back.\p"
	.string "I can't make this choice for you.\n"
	.string "Only a TRAINER they trust can.$"

CaveOfOrigin_B1F_Text_ReadyToChoose:
	.string "WALLACE: {PLAYER}{KUN}, are you ready to\n"
	.string "choose?$"

CaveOfOrigin_B1F_Text_WhichWillYouStandWith:
	.string "Which POKéMON will you stand with?$"

CaveOfOrigin_B1F_Text_OptionSomnyx:
	.string "SOMNYX$"

CaveOfOrigin_B1F_Text_OptionVigilion:
	.string "VIGILION$"

CaveOfOrigin_B1F_Text_OptionNotYet:
	.string "NOT YET$"

CaveOfOrigin_B1F_Text_TakeYourTime:
	.string "WALLACE: I understand. It isn't a\n"
	.string "choice to make lightly.\p"
	.string "Prepare yourself, then come back\n"
	.string "and speak to me.$"

CaveOfOrigin_B1F_Text_ConfirmSomnyx:
	.string "SOMNYX, the POKéMON of dreams.\n"
	.string "The LULLABY's legend.\p"
	.string "If you stand with SOMNYX, VIGILION\n"
	.string "will break free and NOCTARA will burn\l"
	.string "in endless daylight.\p"
	.string "Will you stand with SOMNYX?$"

CaveOfOrigin_B1F_Text_ConfirmVigilion:
	.string "VIGILION, the POKéMON of waking.\n"
	.string "The DAWNWATCH's legend.\p"
	.string "If you stand with VIGILION, SOMNYX\n"
	.string "will break free and NOCTARA will sink\l"
	.string "into endless twilight.\p"
	.string "Will you stand with VIGILION?$"

CaveOfOrigin_B1F_Text_SomnyxAnswers:
	.string "A soft, sleepy song echoes up from\n"
	.string "the depths of the hollow…\p"
	.string "SOMNYX is coming!$"

CaveOfOrigin_B1F_Text_VigilionAnswers:
	.string "A blinding flash of gold lights up\n"
	.string "the depths of the hollow…\p"
	.string "VIGILION is coming!$"

CaveOfOrigin_B1F_Text_ItSankBackIntoTheHollow:
	.string "WALLACE: It sank back into the\n"
	.string "depths of the hollow…\p"
	.string "It's still close. It's still waiting\n"
	.string "for you.\p"
	.string "Speak to me when you're ready to try\n"
	.string "again.$"

CaveOfOrigin_B1F_Text_VigilionBreaksFree:
	.string "WALLACE: You did it! SOMNYX has\n"
	.string "chosen you, {PLAYER}{KUN}.\p"
	.string "…But listen. That roar…\p"
	.string "VIGILION has broken free! It's\n"
	.string "carrying endless daylight across\l"
	.string "NOCTARA!$"

CaveOfOrigin_B1F_Text_SomnyxBreaksFree:
	.string "WALLACE: You did it! VIGILION has\n"
	.string "chosen you, {PLAYER}{KUN}.\p"
	.string "…But listen. That song…\p"
	.string "SOMNYX has broken free! It's pulling\n"
	.string "NOCTARA into endless twilight!$"

CaveOfOrigin_B1F_Text_CircadraLegend:
	.string "WALLACE: There is only one POKéMON that\n"
	.string "can stop it now.\p"
	.string "A great serpent named CIRCADRA, one\n"
	.string "half sunlit and one half moonlit.\p"
	.string "It carved this very crater when it made\n"
	.string "its nest here, before there was ever a\l"
	.string "CALDERA MIRROR.\p"
	.string "It's said that CIRCADRA once coiled\n"
	.string "around the two of them and set night\l"
	.string "and day back in order.\p"
	.string "But even I have no clue as to\n"
	.string "CIRCADRA's whereabouts…$"

CaveOfOrigin_B1F_Text_WhereIsRayquaza:
	.string "WALLACE: {PLAYER}{KUN}, do you\n"
	.string "perhaps know where CIRCADRA is\l"
	.string "now?\p"
	.string "If you do, please tell me.$"

CaveOfOrigin_B1F_Text_ButWereInCaveOfOrigin:
	.string "WALLACE: The DREAMING HOLLOW?\p"
	.string "But that's right here!\n"
	.string "I need you to do better than that!\p"
	.string "Please, I need you to think about\n"
	.string "where CIRCADRA might be right now.$"

CaveOfOrigin_B1F_Text_OldLadyDidntMentionThat:
	.string "WALLACE: DUSK MEMORIAL?\p"
	.string "But when I met the old lady there\n"
	.string "earlier, she made no mention of it.\p"
	.string "I very much doubt that the old lady\n"
	.string "would try to hide something from me…\p"
	.string "{PLAYER}{KUN}, could you think about this\n"
	.string "more carefully for me?$"

CaveOfOrigin_B1F_Text_CantYouRememberSomehow:
	.string "WALLACE: Huh? You don't remember?\n"
	.string "Hmm… That's a problem…\p"
	.string "Can't you remember somehow?$"

CaveOfOrigin_B1F_Text_WellHeadToSkyPillar:
	.string "WALLACE: The SUNDIAL SPIRE?\p"
	.string "That's it!\n"
	.string "It must be the SUNDIAL SPIRE!\p"
	.string "{PLAYER}{KUN}, there's not a moment to lose!\n"
	.string "We'll head to the SUNDIAL SPIRE right\l"
	.string "away!$"


CaveOfOrigin_B1F_EventScript_NestInscription::
	msgbox CaveOfOrigin_B1F_Text_NestInscription, MSGBOX_SIGN
	end

CaveOfOrigin_B1F_Text_NestInscription:
	.string "The stone is worn into long, smooth\n"
	.string "curves, like the bed of something\l"
	.string "enormous.\p"
	.string "“CIRCADRA's nest. Where it rested\n"
	.string "between each turning of day and night.”$"

CaveOfOrigin_B1F_EventScript_TrialInscription::
	msgbox CaveOfOrigin_B1F_Text_TrialInscription, MSGBOX_SIGN
	end

CaveOfOrigin_B1F_Text_TrialInscription:
	.string "“The GUARDIAN left its DRAGON kin to\n"
	.string "keep this sanctuary.”\p"
	.string "“Their keeper shall be the last to try\n"
	.string "any who climb toward the SUNDIAL.”$"
