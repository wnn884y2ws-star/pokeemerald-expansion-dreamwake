@ Pokémon Dreamwake: Whispering Woods, the first dream of the Dream Realm.
@ A dream copy of Petalburg Woods, opened with the Lucid Lens at night (rift at 34,9).
@ The dreamer is FERN, who fell asleep picking berries ten years ago (Long Sleep patient).

DreamWhisperingWoods_MapScripts::
	.byte 0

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
	msgbox DreamWhisperingWoods_Text_FernWaiting, MSGBOX_DEFAULT
	release
	end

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
