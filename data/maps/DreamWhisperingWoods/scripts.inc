@ Pokémon Dreamwake: Whispering Woods, the first dream of the Dream Realm.
@ A dream copy of Petalburg Woods, opened with the Lucid Lens at night (rift at 34,9).
@ The dreamer is FERN, who fell asleep picking berries ten years ago (Long Sleep patient).
@ Postgame: once Circadra is caught, talk to FERN to lead her back to the rift and wake her.
@ FLAG_TEMP_11 hides the far FERN once she follows you; FLAG_TEMP_12 hides the FERN by the rift until then.

DreamWhisperingWoods_MapScripts::
	map_script MAP_SCRIPT_ON_TRANSITION, DreamWhisperingWoods_OnTransition
	.byte 0

DreamWhisperingWoods_OnTransition:
	setflag FLAG_TEMP_12
	call_if_set FLAG_SLEEPER_FERN_AWAKE, DreamWhisperingWoods_EventScript_HideFern
	end

DreamWhisperingWoods_EventScript_HideFern::
	setflag FLAG_TEMP_11
	return

@ The sleeping Chimecho heals your team and can wake you up.
DreamWhisperingWoods_EventScript_Chimecho::
	lock
	faceplayer
	playse SE_M_SING
	msgbox DreamWhisperingWoods_Text_ChimechoChimes, MSGBOX_DEFAULT
	call Common_EventScript_OutOfCenterPartyHeal
	msgbox DreamWhisperingWoods_Text_ChimechoWakeUp, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, YES, DreamRealm_EventScript_WakeAtRift
	release
	end

DreamWhisperingWoods_EventScript_Lyle::
	trainerbattle_single TRAINER_DREAMER_LYLE, DreamWhisperingWoods_Text_LyleIntro, DreamWhisperingWoods_Text_LyleDefeat
	msgbox DreamWhisperingWoods_Text_LylePostBattle, MSGBOX_AUTOCLOSE
	end

DreamWhisperingWoods_EventScript_James::
	trainerbattle_single TRAINER_DREAMER_JAMES, DreamWhisperingWoods_Text_JamesIntro, DreamWhisperingWoods_Text_JamesDefeat
	msgbox DreamWhisperingWoods_Text_JamesPostBattle, MSGBOX_AUTOCLOSE
	end

DreamWhisperingWoods_EventScript_Fern::
	lock
	faceplayer
	goto_if_set FLAG_DREAM_WOODS_COMPLETE, DreamWhisperingWoods_EventScript_FernAfter
	msgbox DreamWhisperingWoods_Text_FernAreYouReal, MSGBOX_DEFAULT
	msgbox DreamWhisperingWoods_Text_FernSkyNeverChanges, MSGBOX_DEFAULT
	giveitem ITEM_TM44
	goto_if_eq VAR_RESULT, FALSE, Common_EventScript_ShowBagIsFull
	giveitem ITEM_DREAM_BALL, 3
	setflag FLAG_DREAM_WOODS_COMPLETE
	msgbox DreamWhisperingWoods_Text_FernTellMySister, MSGBOX_DEFAULT
	closemessage
	msgbox DreamWhisperingWoods_Text_DreamFades, MSGBOX_DEFAULT
	closemessage
	goto DreamRealm_EventScript_WakeAtRift

DreamWhisperingWoods_EventScript_FernAfter::
	goto_if_set FLAG_DEFEATED_RAYQUAZA, DreamWhisperingWoods_EventScript_FernStartWakeWalk
	msgbox DreamWhisperingWoods_Text_FernWaiting, MSGBOX_DEFAULT
	release
	end

DreamWhisperingWoods_EventScript_FernStartWakeWalk::
	msgbox DreamWhisperingWoods_Text_FernMorningCame, MSGBOX_DEFAULT
	msgbox DreamWhisperingWoods_Text_FernFollow, MSGBOX_DEFAULT
	closemessage
	fadescreen FADE_TO_BLACK
	setflag FLAG_TEMP_11
	removeobject LOCALID_DREAM_WOODS_FERN
	clearflag FLAG_TEMP_12
	addobject LOCALID_DREAM_WOODS_FERN_AT_RIFT
	fadescreen FADE_FROM_BLACK
	msgbox DreamWhisperingWoods_Text_FernGoneToRift, MSGBOX_DEFAULT
	release
	end

DreamWhisperingWoods_EventScript_FernFollowing::
	lock
	faceplayer
	msgbox DreamWhisperingWoods_Text_FernAtRift, MSGBOX_DEFAULT
	release
	end

@ The rift: with FERN beside it, waking up takes her with you.
DreamWhisperingWoods_EventScript_Rift::
	goto_if_unset FLAG_TEMP_11, DreamRealm_EventScript_RiftObject
	goto_if_set FLAG_SLEEPER_FERN_AWAKE, DreamRealm_EventScript_RiftObject
	lock
	msgbox DreamWhisperingWoods_Text_WakeTogether, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, DreamRealm_EventScript_Release
	msgbox DreamWhisperingWoods_Text_FernHearsSister, MSGBOX_DEFAULT
	closemessage
	setflag FLAG_SLEEPER_FERN_AWAKE
	call DreamRealm_EventScript_SleeperWoke
	msgbox DreamWhisperingWoods_Text_DreamFades, MSGBOX_DEFAULT
	closemessage
	goto DreamRealm_EventScript_WakeAtRift

DreamWhisperingWoods_EventScript_Memory1::
	msgbox DreamWhisperingWoods_Text_Memory1, MSGBOX_SIGN
	end

DreamWhisperingWoods_EventScript_Memory2::
	msgbox DreamWhisperingWoods_Text_Memory2, MSGBOX_SIGN
	end

DreamWhisperingWoods_Text_Memory1:
	.string "A woven basket lies half-buried in\n"
	.string "soft moss and fallen berries.\p"
	.string "Whoever dropped it meant to come\n"
	.string "back before the sun went down.$"

DreamWhisperingWoods_Text_Memory2:
	.string "The dial's shadow never leaves dusk.\n"
	.string "Not a single leaf stirs overhead.\p"
	.string "Ten years of twilight, waiting for\n"
	.string "a girl who only wanted to go home.$"

DreamWhisperingWoods_Text_ChimechoChimes:
	.string "A CHIMECHO is fast asleep, swaying\n"
	.string "on a branch that isn't there.\p"
	.string "Its chime rings softly…\n"
	.string "Your POKéMON look rested.$"

DreamWhisperingWoods_Text_ChimechoWakeUp:
	.string "The chime rings again, closer to your\n"
	.string "ear. Wake up now?$"

DreamWhisperingWoods_Text_LyleIntro:
	.string "LYLE…? No, I'm not LYLE.\n"
	.string "I'm what he dreams he'll be!\p"
	.string "My bugs never run out of POKé BALLS\n"
	.string "in here!$"

DreamWhisperingWoods_Text_LyleDefeat:
	.string "Even in a dream I lose?!$"

DreamWhisperingWoods_Text_LylePostBattle:
	.string "This forest has a girl in it who never\n"
	.string "wakes up. She's down south somewhere.\l"
	.string "She keeps asking which way is home.$"

DreamWhisperingWoods_Text_JamesIntro:
	.string "Shh… The SOMNIMOTH are sleeping.\n"
	.string "Battle quietly, okay?$"

DreamWhisperingWoods_Text_JamesDefeat:
	.string "Even my loss was quiet.$"

DreamWhisperingWoods_Text_JamesPostBattle:
	.string "Every path in here bends back to the\n"
	.string "same clearing. Weird, right?$"

DreamWhisperingWoods_Text_FernAreYouReal:
	.string "Oh! Hello… Are you real?\p"
	.string "I'm FERN. I was picking berries with my\n"
	.string "big sister, and I got so sleepy…\p"
	.string "Now every path leads back here.\n"
	.string "I can't find the way home.$"

DreamWhisperingWoods_Text_FernSkyNeverChanges:
	.string "Sometimes I hear my sister's voice.\n"
	.string "She says it's been ten years.\l"
	.string "That can't be right, can it?\p"
	.string "The sky in here never changes.\n"
	.string "It's always night.\p"
	.string "Maybe I can't wake up until morning\n"
	.string "comes back.\p"
	.string "Here, I found these by the berry\n"
	.string "bushes. They feel like sleeping.$"

DreamWhisperingWoods_Text_FernTellMySister:
	.string "If you ever find a way to make the\n"
	.string "morning come back, come find me.\p"
	.string "And please tell my sister I'm okay.$"

DreamWhisperingWoods_Text_DreamFades:
	.string "Everything goes soft and bright,\n"
	.string "like the edge of waking up…$"

DreamWhisperingWoods_Text_FernWaiting:
	.string "FERN: I'm still waiting for the\n"
	.string "morning.\p"
	.string "Did you tell my sister I'm okay?$"

DreamWhisperingWoods_Text_FernMorningCame:
	.string "FERN: Wait… Is the sky getting\n"
	.string "brighter? Morning really came back!\p"
	.string "I still can't find the way out past\n"
	.string "that sleepy CHIMECHO, though.$"

DreamWhisperingWoods_Text_FernFollow:
	.string "You know the way? I'll follow right\n"
	.string "behind you. Take me to my sister!$"

DreamWhisperingWoods_Text_FernGoneToRift:
	.string "FERN ran ahead. She must be waiting\n"
	.string "by the rift you came in through.$"

DreamWhisperingWoods_Text_FernAtRift:
	.string "FERN: Is that the way home? I can\n"
	.string "almost smell the berries!$"

DreamWhisperingWoods_Text_WakeTogether:
	.string "FERN takes your hand.\n"
	.string "Step through the rift together?$"

DreamWhisperingWoods_Text_FernHearsSister:
	.string "FERN: I can hear her! My sister's\n"
	.string "calling my name!$"
