MeteorFalls_StevensCave_MapScripts::
	.byte 0

MeteorFalls_StevensCave_EventScript_Steven::
	lock
	goto_if_set FLAG_DEFEATED_METEOR_FALLS_STEVEN, MeteorFalls_StevensCave_EventScript_Defeated
	waitse
	playse SE_PIN
	applymovement LOCALID_METEOR_FALLS_STEVEN, Common_Movement_ExclamationMark
	waitmovement 0
	applymovement LOCALID_METEOR_FALLS_STEVEN, Common_Movement_Delay48
	waitmovement 0
	applymovement LOCALID_METEOR_FALLS_STEVEN, Common_Movement_FacePlayer
	waitmovement 0
	msgbox MeteorFalls_StevensCave_Text_ShouldKnowHowGoodIAmExpectWorst, MSGBOX_DEFAULT
	trainerbattle_no_intro TRAINER_STEVEN, MeteorFalls_StevensCave_Text_StevenDefeat
	msgbox MeteorFalls_StevensCave_Text_MyPredictionCameTrue, MSGBOX_DEFAULT
	setflag FLAG_DEFEATED_METEOR_FALLS_STEVEN
	call MeteorFalls_StevensCave_EventScript_TalkAboutLegendaries
	release
	end

@ Pokémon Dreamwake: Steven explains that Circadra chose the player, and
@ points them to the legendary they didn't pick if it's still uncaught.
MeteorFalls_StevensCave_EventScript_TalkAboutLegendaries::
	msgbox MeteorFalls_StevensCave_Text_CircadraChoseYou, MSGBOX_DEFAULT
	goto_if_set FLAG_CAUGHT_OTHER_LEGENDARY, Common_EventScript_NopReturn
	call_if_eq VAR_DREAMWAKE_LEGEND_CHOICE, DREAMWAKE_CHOICE_SOMNYX, MeteorFalls_StevensCave_EventScript_VigilionHint
	call_if_eq VAR_DREAMWAKE_LEGEND_CHOICE, DREAMWAKE_CHOICE_VIGILION, MeteorFalls_StevensCave_EventScript_SomnyxHint
	return

MeteorFalls_StevensCave_EventScript_VigilionHint::
	msgbox MeteorFalls_StevensCave_Text_VigilionHint, MSGBOX_DEFAULT
	return

MeteorFalls_StevensCave_EventScript_SomnyxHint::
	msgbox MeteorFalls_StevensCave_Text_SomnyxHint, MSGBOX_DEFAULT
	return

MeteorFalls_StevensCave_EventScript_Defeated::
	applymovement LOCALID_METEOR_FALLS_STEVEN, Common_Movement_FacePlayer
	waitmovement 0
	msgbox MeteorFalls_StevensCave_Text_MyPredictionCameTrue, MSGBOX_DEFAULT
	call MeteorFalls_StevensCave_EventScript_TalkAboutLegendaries
	release
	end

MeteorFalls_StevensCave_Text_ShouldKnowHowGoodIAmExpectWorst:
	.string "STEVEN: Oh, wow, {PLAYER}{KUN}.\n"
	.string "I'm amazed you knew where to find me.\p"
	.string "Do you, uh…maybe think of me as\n"
	.string "just a rock maniac?\p"
	.string "No, that can't be right.\p"
	.string "We battled alongside each other at\n"
	.string "the STARGAZE SPACE CENTER.\p"
	.string "You should have a very good idea\n"
	.string "about how good I am.\p"
	.string "Okay, {PLAYER}{KUN}, if you're going to mount\n"
	.string "a serious challenge, expect the worst!$"

MeteorFalls_StevensCave_Text_StevenDefeat:
	.string "You…\n"
	.string "I had no idea you'd become so strong…$"

MeteorFalls_StevensCave_Text_MyPredictionCameTrue:
	.string "STEVEN: Come to think of it, ever\n"
	.string "since our paths first crossed in\l"
	.string "UMBRA GROTTO in TIDEHUSH, I had this\l"
	.string "feeling.\p"
	.string "I thought that you would eventually\n"
	.string "become the CHAMPION.\p"
	.string "My predictions usually come true.\p"
	.string "And where will you go from here?\p"
	.string "… … … … … …\n"
	.string "… … … … … …\p"
	.string "Fufufu, even I couldn't tell you that.$"


MeteorFalls_StevensCave_Text_CircadraChoseYou:
	.string "STEVEN: There's something else I've\n"
	.string "been wondering about.\p"
	.string "CIRCADRA tested you on the SUNDIAL\n"
	.string "SPIRE, didn't it? Not WALLACE, not\l"
	.string "me. You.\p"
	.string "I think it chose you because you\n"
	.string "picked a side and still didn't let\l"
	.string "the other half of the sky go dark.\p"
	.string "It's said CIRCADRA rests at the top of\n"
	.string "the SPIRE now, waiting for someone\l"
	.string "worthy to walk beside it.$"

MeteorFalls_StevensCave_Text_VigilionHint:
	.string "And VIGILION… After CIRCADRA calmed\n"
	.string "it, it went back to where it woke.\p"
	.string "Deep in the DAWNWATCH VAULT, under\n"
	.string "JAGGED PASS. I'd guess it's still\l"
	.string "there, burning quietly.$"

MeteorFalls_StevensCave_Text_SomnyxHint:
	.string "And SOMNYX… After CIRCADRA calmed\n"
	.string "it, it went back to where it woke.\p"
	.string "The deepest chamber of the SEAFLOOR\n"
	.string "CAVERN. I'd guess it's still there,\l"
	.string "singing to itself.$"
