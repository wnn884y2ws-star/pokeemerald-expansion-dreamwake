@ ============================================================================
@ Pokémon Dreamwake v2 -- Badge-Numbered Dream Gym Gauntlets (24 Classic Leaders)
@ ============================================================================

DreamGymGauntlet_EventScript_NeedTwoMons::
	msgbox DreamGymGauntlet_Text_NeedTwoMons, MSGBOX_DEFAULT
	return

DreamGymGauntlet_EventScript_HealBetween::
	special HealPlayerParty
	playse SE_USE_ITEM
	msgbox DreamGymGauntlet_Text_RestoredBetween, MSGBOX_DEFAULT
	return

DreamGymGauntlet_EventScript_GauntletCleared::
	special HealPlayerParty
	playfanfare MUS_OBTAIN_ITEM
	msgbox DreamGymGauntlet_Text_GauntletCleared, MSGBOX_DEFAULT
	waitfanfare
	return

@ --- Badge 1 Gauntlet: Brock, Falkner, Roxanne ---
DreamGymGauntlet_EventScript_Gym1::
	special HasEnoughMonsForDoubleBattle
	goto_if_ne VAR_RESULT, PLAYER_HAS_TWO_USABLE_MONS, DreamGymGauntlet_EventScript_NeedTwoMons
	msgbox DreamGymGauntlet_Text_Gym1Prompt, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, DreamGymGauntlet_EventScript_Declined
	setflag FLAG_NOCTARA_DOUBLES_EXPLAINED
	msgbox DreamGymGauntlet_Text_EnterRift, MSGBOX_DEFAULT
	msgbox DreamGymGauntlet_Text_BrockIntro, MSGBOX_DEFAULT
	trainerbattle_no_intro TRAINER_DREAM_GAUNTLET_BROCK, DreamGymGauntlet_Text_BrockDefeat
	call DreamGymGauntlet_EventScript_HealBetween
	msgbox DreamGymGauntlet_Text_FalknerIntro, MSGBOX_DEFAULT
	trainerbattle_no_intro TRAINER_DREAM_GAUNTLET_FALKNER, DreamGymGauntlet_Text_FalknerDefeat
	call DreamGymGauntlet_EventScript_HealBetween
	msgbox DreamGymGauntlet_Text_RoxanneIntro, MSGBOX_DEFAULT
	trainerbattle_no_intro TRAINER_DREAM_GAUNTLET_ROXANNE, DreamGymGauntlet_Text_RoxanneDefeat
	setflag FLAG_DREAM_GAUNTLET_GYM1_CLEARED
	call DreamGymGauntlet_EventScript_GauntletCleared
	msgbox DreamGymGauntlet_Text_Gym1Gift, MSGBOX_DEFAULT
	giveitem ITEM_WIDE_LENS
	return

@ --- Badge 2 Gauntlet: Misty, Bugsy, Brawly ---
DreamGymGauntlet_EventScript_Gym2::
	special HasEnoughMonsForDoubleBattle
	goto_if_ne VAR_RESULT, PLAYER_HAS_TWO_USABLE_MONS, DreamGymGauntlet_EventScript_NeedTwoMons
	msgbox DreamGymGauntlet_Text_Gym2Prompt, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, DreamGymGauntlet_EventScript_Declined
	msgbox DreamGymGauntlet_Text_EnterRift, MSGBOX_DEFAULT
	msgbox DreamGymGauntlet_Text_MistyIntro, MSGBOX_DEFAULT
	trainerbattle_no_intro TRAINER_DREAM_GAUNTLET_MISTY, DreamGymGauntlet_Text_MistyDefeat
	call DreamGymGauntlet_EventScript_HealBetween
	msgbox DreamGymGauntlet_Text_BugsyIntro, MSGBOX_DEFAULT
	trainerbattle_no_intro TRAINER_DREAM_GAUNTLET_BUGSY, DreamGymGauntlet_Text_BugsyDefeat
	call DreamGymGauntlet_EventScript_HealBetween
	msgbox DreamGymGauntlet_Text_BrawlyIntro, MSGBOX_DEFAULT
	trainerbattle_no_intro TRAINER_DREAM_GAUNTLET_BRAWLY, DreamGymGauntlet_Text_BrawlyDefeat
	setflag FLAG_DREAM_GAUNTLET_GYM2_CLEARED
	call DreamGymGauntlet_EventScript_GauntletCleared
	msgbox DreamGymGauntlet_Text_Gym2Gift, MSGBOX_DEFAULT
	giveitem ITEM_EVIOLITE
	return

@ --- Badge 3 Gauntlet: Lt. Surge, Whitney, Wattson ---
DreamGymGauntlet_EventScript_Gym3::
	special HasEnoughMonsForDoubleBattle
	goto_if_ne VAR_RESULT, PLAYER_HAS_TWO_USABLE_MONS, DreamGymGauntlet_EventScript_NeedTwoMons
	msgbox DreamGymGauntlet_Text_Gym3Prompt, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, DreamGymGauntlet_EventScript_Declined
	msgbox DreamGymGauntlet_Text_EnterRift, MSGBOX_DEFAULT
	msgbox DreamGymGauntlet_Text_LtSurgeIntro, MSGBOX_DEFAULT
	trainerbattle_no_intro TRAINER_DREAM_GAUNTLET_LT_SURGE, DreamGymGauntlet_Text_LtSurgeDefeat
	call DreamGymGauntlet_EventScript_HealBetween
	msgbox DreamGymGauntlet_Text_WhitneyIntro, MSGBOX_DEFAULT
	trainerbattle_no_intro TRAINER_DREAM_GAUNTLET_WHITNEY, DreamGymGauntlet_Text_WhitneyDefeat
	call DreamGymGauntlet_EventScript_HealBetween
	msgbox DreamGymGauntlet_Text_WattsonIntro, MSGBOX_DEFAULT
	trainerbattle_no_intro TRAINER_DREAM_GAUNTLET_WATTSON, DreamGymGauntlet_Text_WattsonDefeat
	setflag FLAG_DREAM_GAUNTLET_GYM3_CLEARED
	call DreamGymGauntlet_EventScript_GauntletCleared
	msgbox DreamGymGauntlet_Text_Gym3Gift, MSGBOX_DEFAULT
	giveitem ITEM_AIR_BALLOON
	return

@ --- Badge 4 Gauntlet: Erika, Morty, Flannery ---
DreamGymGauntlet_EventScript_Gym4::
	special HasEnoughMonsForDoubleBattle
	goto_if_ne VAR_RESULT, PLAYER_HAS_TWO_USABLE_MONS, DreamGymGauntlet_EventScript_NeedTwoMons
	msgbox DreamGymGauntlet_Text_Gym4Prompt, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, DreamGymGauntlet_EventScript_Declined
	msgbox DreamGymGauntlet_Text_EnterRift, MSGBOX_DEFAULT
	msgbox DreamGymGauntlet_Text_ErikaIntro, MSGBOX_DEFAULT
	trainerbattle_no_intro TRAINER_DREAM_GAUNTLET_ERIKA, DreamGymGauntlet_Text_ErikaDefeat
	call DreamGymGauntlet_EventScript_HealBetween
	msgbox DreamGymGauntlet_Text_MortyIntro, MSGBOX_DEFAULT
	trainerbattle_no_intro TRAINER_DREAM_GAUNTLET_MORTY, DreamGymGauntlet_Text_MortyDefeat
	call DreamGymGauntlet_EventScript_HealBetween
	msgbox DreamGymGauntlet_Text_FlanneryIntro, MSGBOX_DEFAULT
	trainerbattle_no_intro TRAINER_DREAM_GAUNTLET_FLANNERY, DreamGymGauntlet_Text_FlanneryDefeat
	setflag FLAG_DREAM_GAUNTLET_GYM4_CLEARED
	call DreamGymGauntlet_EventScript_GauntletCleared
	msgbox DreamGymGauntlet_Text_Gym4Gift, MSGBOX_DEFAULT
	giveitem ITEM_ROCKY_HELMET
	return

@ --- Badge 5 Gauntlet: Koga, Chuck, Norman ---
DreamGymGauntlet_EventScript_Gym5::
	special HasEnoughMonsForDoubleBattle
	goto_if_ne VAR_RESULT, PLAYER_HAS_TWO_USABLE_MONS, DreamGymGauntlet_EventScript_NeedTwoMons
	msgbox DreamGymGauntlet_Text_Gym5Prompt, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, DreamGymGauntlet_EventScript_Declined
	msgbox DreamGymGauntlet_Text_EnterRift, MSGBOX_DEFAULT
	msgbox DreamGymGauntlet_Text_KogaIntro, MSGBOX_DEFAULT
	trainerbattle_no_intro TRAINER_DREAM_GAUNTLET_KOGA, DreamGymGauntlet_Text_KogaDefeat
	call DreamGymGauntlet_EventScript_HealBetween
	msgbox DreamGymGauntlet_Text_ChuckIntro, MSGBOX_DEFAULT
	trainerbattle_no_intro TRAINER_DREAM_GAUNTLET_CHUCK, DreamGymGauntlet_Text_ChuckDefeat
	call DreamGymGauntlet_EventScript_HealBetween
	msgbox DreamGymGauntlet_Text_NormanIntro, MSGBOX_DEFAULT
	trainerbattle_no_intro TRAINER_DREAM_GAUNTLET_NORMAN, DreamGymGauntlet_Text_NormanDefeat
	setflag FLAG_DREAM_GAUNTLET_GYM5_CLEARED
	call DreamGymGauntlet_EventScript_GauntletCleared
	msgbox DreamGymGauntlet_Text_Gym5Gift, MSGBOX_DEFAULT
	giveitem ITEM_LIGHT_CLAY
	return

@ --- Badge 6 Gauntlet: Sabrina, Jasmine, Winona ---
DreamGymGauntlet_EventScript_Gym6::
	special HasEnoughMonsForDoubleBattle
	goto_if_ne VAR_RESULT, PLAYER_HAS_TWO_USABLE_MONS, DreamGymGauntlet_EventScript_NeedTwoMons
	msgbox DreamGymGauntlet_Text_Gym6Prompt, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, DreamGymGauntlet_EventScript_Declined
	msgbox DreamGymGauntlet_Text_EnterRift, MSGBOX_DEFAULT
	msgbox DreamGymGauntlet_Text_SabrinaIntro, MSGBOX_DEFAULT
	trainerbattle_no_intro TRAINER_DREAM_GAUNTLET_SABRINA, DreamGymGauntlet_Text_SabrinaDefeat
	call DreamGymGauntlet_EventScript_HealBetween
	msgbox DreamGymGauntlet_Text_JasmineIntro, MSGBOX_DEFAULT
	trainerbattle_no_intro TRAINER_DREAM_GAUNTLET_JASMINE, DreamGymGauntlet_Text_JasmineDefeat
	call DreamGymGauntlet_EventScript_HealBetween
	msgbox DreamGymGauntlet_Text_WinonaIntro, MSGBOX_DEFAULT
	trainerbattle_no_intro TRAINER_DREAM_GAUNTLET_WINONA, DreamGymGauntlet_Text_WinonaDefeat
	setflag FLAG_DREAM_GAUNTLET_GYM6_CLEARED
	call DreamGymGauntlet_EventScript_GauntletCleared
	msgbox DreamGymGauntlet_Text_Gym6Gift, MSGBOX_DEFAULT
	giveitem ITEM_EXPERT_BELT
	return

@ --- Badge 7 Gauntlet: Blaine, Pryce, Tate & Liza ---
DreamGymGauntlet_EventScript_Gym7::
	special HasEnoughMonsForDoubleBattle
	goto_if_ne VAR_RESULT, PLAYER_HAS_TWO_USABLE_MONS, DreamGymGauntlet_EventScript_NeedTwoMons
	msgbox DreamGymGauntlet_Text_Gym7Prompt, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, DreamGymGauntlet_EventScript_Declined
	msgbox DreamGymGauntlet_Text_EnterRift, MSGBOX_DEFAULT
	msgbox DreamGymGauntlet_Text_BlaineIntro, MSGBOX_DEFAULT
	trainerbattle_no_intro TRAINER_DREAM_GAUNTLET_BLAINE, DreamGymGauntlet_Text_BlaineDefeat
	call DreamGymGauntlet_EventScript_HealBetween
	msgbox DreamGymGauntlet_Text_PryceIntro, MSGBOX_DEFAULT
	trainerbattle_no_intro TRAINER_DREAM_GAUNTLET_PRYCE, DreamGymGauntlet_Text_PryceDefeat
	call DreamGymGauntlet_EventScript_HealBetween
	msgbox DreamGymGauntlet_Text_TateAndLizaIntro, MSGBOX_DEFAULT
	trainerbattle_no_intro TRAINER_DREAM_GAUNTLET_TATE_AND_LIZA, DreamGymGauntlet_Text_TateAndLizaDefeat
	setflag FLAG_DREAM_GAUNTLET_GYM7_CLEARED
	call DreamGymGauntlet_EventScript_GauntletCleared
	msgbox DreamGymGauntlet_Text_Gym7Gift, MSGBOX_DEFAULT
	giveitem ITEM_FOCUS_SASH
	return

@ --- Badge 8 Gauntlet: Giovanni, Clair, Wallace ---
DreamGymGauntlet_EventScript_Gym8::
	special HasEnoughMonsForDoubleBattle
	goto_if_ne VAR_RESULT, PLAYER_HAS_TWO_USABLE_MONS, DreamGymGauntlet_EventScript_NeedTwoMons
	msgbox DreamGymGauntlet_Text_Gym8Prompt, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, DreamGymGauntlet_EventScript_Declined
	msgbox DreamGymGauntlet_Text_EnterRift, MSGBOX_DEFAULT
	msgbox DreamGymGauntlet_Text_GiovanniIntro, MSGBOX_DEFAULT
	trainerbattle_no_intro TRAINER_DREAM_GAUNTLET_GIOVANNI, DreamGymGauntlet_Text_GiovanniDefeat
	call DreamGymGauntlet_EventScript_HealBetween
	msgbox DreamGymGauntlet_Text_ClairIntro, MSGBOX_DEFAULT
	trainerbattle_no_intro TRAINER_DREAM_GAUNTLET_CLAIR, DreamGymGauntlet_Text_ClairDefeat
	call DreamGymGauntlet_EventScript_HealBetween
	msgbox DreamGymGauntlet_Text_WallaceIntro, MSGBOX_DEFAULT
	trainerbattle_no_intro TRAINER_DREAM_GAUNTLET_WALLACE, DreamGymGauntlet_Text_WallaceDefeat
	setflag FLAG_DREAM_GAUNTLET_GYM8_CLEARED
	call DreamGymGauntlet_EventScript_GauntletCleared
	msgbox DreamGymGauntlet_Text_Gym8Gift, MSGBOX_DEFAULT
	giveitem ITEM_LIFE_ORB
	return

DreamGymGauntlet_EventScript_Declined::
	msgbox DreamGymGauntlet_Text_Declined, MSGBOX_DEFAULT
	return

DreamGymGauntlet_Text_Gym1Gift:
	.string "A lens lingers where the echoes stood.\n"
	.string "It helps a move find its mark.$"

DreamGymGauntlet_Text_Gym2Gift:
	.string "The echoes leave a violet stone behind.\n"
	.string "It shields a still-growing POKéMON.$"

DreamGymGauntlet_Text_Gym3Gift:
	.string "Something drifts down from the rift…\n"
	.string "A balloon to float above the ground.$"

DreamGymGauntlet_Text_Gym4Gift:
	.string "The echoes set down a rugged helmet.\n"
	.string "Attackers that touch it get hurt.$"

DreamGymGauntlet_Text_Gym5Gift:
	.string "A lump of clay rests on the arena.\n"
	.string "It makes your screens last longer.$"

DreamGymGauntlet_Text_Gym6Gift:
	.string "A champion's belt remains in the rift.\n"
	.string "It rewards super-effective hits.$"

DreamGymGauntlet_Text_Gym7Gift:
	.string "A sash flutters out of the dream.\n"
	.string "It helps hang on after a big hit.$"

DreamGymGauntlet_Text_Gym8Gift:
	.string "The last echo leaves a glowing orb.\n"
	.string "Great power, at a little cost of HP.$"

DreamGymGauntlet_Text_NeedTwoMons:
	.string "The DREAM GYM GAUNTLET is fought in\n"
	.string "NOCTARA's official DOUBLE BATTLE format.\p"
	.string "Bring at least two healthy POKéMON\n"
	.string "before stepping into the Dream Rift!$"

DreamGymGauntlet_Text_EnterRift:
	.string "The LUCID LENS shimmers…\n"
	.string "Dream echoes of past GYM LEADERS\l"
	.string "gather around the arena!$"

DreamGymGauntlet_Text_RestoredBetween:
	.string "The dream echo fades cleanly.\n"
	.string "Your POKéMON were restored for the\l"
	.string "next echo!$"

DreamGymGauntlet_Text_GauntletCleared:
	.string "The DREAM GYM GAUNTLET is cleared!\n"
	.string "The dream disturbance has settled,\l"
	.string "and the GYM LEADER awaits your match!$"

DreamGymGauntlet_Text_Declined:
	.string "Take your time to prepare your pair.\n"
	.string "The Dream Rift will wait for you.$"

DreamGymGauntlet_Text_LeaderGate:
	.string "Before I can grant an official BADGE\n"
	.string "match, the echoes of past GYM LEADERS\l"
	.string "in this GYM's DREAM GAUNTLET must be\l"
	.string "calmed.$"

DreamGymGauntlet_Text_Gym1Prompt:
	.string "Enter the BADGE 1 DREAM GYM GAUNTLET?\n"
	.string "Echoes: BROCK, FALKNER, and ROXANNE.$"

DreamGymGauntlet_Text_Gym2Prompt:
	.string "Enter the BADGE 2 DREAM GYM GAUNTLET?\n"
	.string "Echoes: MISTY, BUGSY, and BRAWLY.$"

DreamGymGauntlet_Text_Gym3Prompt:
	.string "Enter the BADGE 3 DREAM GYM GAUNTLET?\n"
	.string "Echoes: LT. SURGE, WHITNEY, and WATTSON.$"

DreamGymGauntlet_Text_Gym4Prompt:
	.string "Enter the BADGE 4 DREAM GYM GAUNTLET?\n"
	.string "Echoes: ERIKA, MORTY, and FLANNERY.$"

DreamGymGauntlet_Text_Gym5Prompt:
	.string "Enter the BADGE 5 DREAM GYM GAUNTLET?\n"
	.string "Echoes: KOGA, CHUCK, and NORMAN.$"

DreamGymGauntlet_Text_Gym6Prompt:
	.string "Enter the BADGE 6 DREAM GYM GAUNTLET?\n"
	.string "Echoes: SABRINA, JASMINE, and WINONA.$"

DreamGymGauntlet_Text_Gym7Prompt:
	.string "Enter the BADGE 7 DREAM GYM GAUNTLET?\n"
	.string "Echoes: BLAINE, PRYCE, and TATE & LIZA.$"

DreamGymGauntlet_Text_Gym8Prompt:
	.string "Enter the BADGE 8 DREAM GYM GAUNTLET?\n"
	.string "Echoes: GIOVANNI, CLAIR, and WALLACE.$"

DreamGymGauntlet_Text_BrockIntro:
	.string "ECHO OF BROCK: My rock-hard willpower\n"
	.string "doesn't crumble, even in a dream!$"

DreamGymGauntlet_Text_BrockDefeat:
	.string "I took you for granted--well fought!$"

DreamGymGauntlet_Text_FalknerIntro:
	.string "ECHO OF FALKNER: Let's see how your\n"
	.string "pair handles the winds of VIOLET GYM!$"

DreamGymGauntlet_Text_FalknerDefeat:
	.string "My bird POKéMON were outmaneuvered!$"

DreamGymGauntlet_Text_RoxanneIntro:
	.string "ECHO OF ROXANNE: Show me the study\n"
	.string "and strategy behind your DOUBLE team!$"

DreamGymGauntlet_Text_RoxanneDefeat:
	.string "Excellent teamwork--you are ready!$"

DreamGymGauntlet_Text_MistyIntro:
	.string "ECHO OF MISTY: My all-out WATER-type\n"
	.string "offense will sweep you off your feet!$"

DreamGymGauntlet_Text_MistyDefeat:
	.string "Whoa! You rode that wave right out!$"

DreamGymGauntlet_Text_BugsyIntro:
	.string "ECHO OF BUGSY: Don't underestimate\n"
	.string "BUG-type synergy in DOUBLES!$"

DreamGymGauntlet_Text_BugsyDefeat:
	.string "Amazing! I have more to research!$"

DreamGymGauntlet_Text_BrawlyIntro:
	.string "ECHO OF BRAWLY: Catch the rhythm of\n"
	.string "my FIGHTING-type wave, challenger!$"

DreamGymGauntlet_Text_BrawlyDefeat:
	.string "Whoa, what a splash! You're the real\n"
	.string "deal!$"

DreamGymGauntlet_Text_LtSurgeIntro:
	.string "ECHO OF LT. SURGE: Hey, kid! Ready to\n"
	.string "get zapped by high-voltage DOUBLES?$"

DreamGymGauntlet_Text_LtSurgeDefeat:
	.string "Whoa! You're shockingly tough!$"

DreamGymGauntlet_Text_WhitneyIntro:
	.string "ECHO OF WHITNEY: My super-cute team\n"
	.string "is tougher than you think! Watch out!$"

DreamGymGauntlet_Text_WhitneyDefeat:
	.string "Waaah! You beat my MILTANK!$"

DreamGymGauntlet_Text_WattsonIntro:
	.string "ECHO OF WATTSON: Wahahaha! Let's spark\n"
	.string "some lively voltage in this dream!$"

DreamGymGauntlet_Text_WattsonDefeat:
	.string "Wahahaha! You shorted out my circuit!$"

DreamGymGauntlet_Text_ErikaIntro:
	.string "ECHO OF ERIKA: A lovely dream calls\n"
	.string "for a graceful GRASS-type match.$"

DreamGymGauntlet_Text_ErikaDefeat:
	.string "Oh! I concede defeat most gracefully.$"

DreamGymGauntlet_Text_MortyIntro:
	.string "ECHO OF MORTY: In the haze between\n"
	.string "waking and sleep, GHOSTS reign supreme.$"

DreamGymGauntlet_Text_MortyDefeat:
	.string "Your spirit sees right through the\n"
	.string "mist!$"

DreamGymGauntlet_Text_FlanneryIntro:
	.string "ECHO OF FLANNERY: Feel the blazing\n"
	.string "heat of EMBERSPRING's old flame!$"

DreamGymGauntlet_Text_FlanneryDefeat:
	.string "Whew! You cooled us down completely!$"

DreamGymGauntlet_Text_KogaIntro:
	.string "ECHO OF KOGA: Fwahahaha! Endure my\n"
	.string "POISON-type techniques if you can!$"

DreamGymGauntlet_Text_KogaDefeat:
	.string "Humph! You saw through every toxin!$"

DreamGymGauntlet_Text_ChuckIntro:
	.string "ECHO OF CHUCK: Oooaaah! Feel the\n"
	.string "crushing weight of our training!$"

DreamGymGauntlet_Text_ChuckDefeat:
	.string "Wha--?! I'm beat! You've got real grit!$"

DreamGymGauntlet_Text_NormanIntro:
	.string "ECHO OF NORMAN: …{PLAYER}? Is that\n"
	.string "really you?\p"
	.string "I've been dreaming of this GYM. Come\n"
	.string "on. Show me how far you've grown!$"

DreamGymGauntlet_Text_NormanDefeat:
	.string "I'm so proud of you. Tell your\n"
	.string "mother I'm still trying to wake up.$"

DreamGymGauntlet_Text_SabrinaIntro:
	.string "ECHO OF SABRINA: I foresaw your\n"
	.string "arrival in this dream. Show your mind.$"

DreamGymGauntlet_Text_SabrinaDefeat:
	.string "Your bond broke past my prediction…$"

DreamGymGauntlet_Text_JasmineIntro:
	.string "ECHO OF JASMINE: Um… My STEEL-type\n"
	.string "POKéMON are stronger than they look.$"

DreamGymGauntlet_Text_JasmineDefeat:
	.string "You are a truly remarkable TRAINER.$"

DreamGymGauntlet_Text_WinonaIntro:
	.string "ECHO OF WINONA: Let our FLYING-type\n"
	.string "choreography test your wings!$"

DreamGymGauntlet_Text_WinonaDefeat:
	.string "You soared higher than even us!$"

DreamGymGauntlet_Text_BlaineIntro:
	.string "ECHO OF BLAINE: Hah! Better have BURN\n"
	.string "HEAL ready for this scorching dream!$"

DreamGymGauntlet_Text_BlaineDefeat:
	.string "I've burned out! Not even ashes left!$"

DreamGymGauntlet_Text_PryceIntro:
	.string "ECHO OF PRYCE: Winter's chill tests\n"
	.string "every TRAINER's resolve. Begin!$"

DreamGymGauntlet_Text_PryceDefeat:
	.string "Warmth and skill--you melted the frost.$"

DreamGymGauntlet_Text_TateAndLizaIntro:
	.string "ECHO OF TATE & LIZA: Two minds as one!\n"
	.string "Can you match our PSYCHIC combination?$"

DreamGymGauntlet_Text_TateAndLizaDefeat:
	.string "Our combination was outshone!$"

DreamGymGauntlet_Text_GiovanniIntro:
	.string "ECHO OF GIOVANNI: You dare step before\n"
	.string "the might of GROUND-type power?$"

DreamGymGauntlet_Text_GiovanniDefeat:
	.string "Ha! What a formidable challenger.$"

DreamGymGauntlet_Text_ClairIntro:
	.string "ECHO OF CLAIR: I am the master of\n"
	.string "DRAGONS. Prove you can stand with us!$"

DreamGymGauntlet_Text_ClairDefeat:
	.string "Unbelievable… You truly have what it\n"
	.string "takes.$"

DreamGymGauntlet_Text_WallaceIntro:
	.string "ECHO OF WALLACE: Allow my WATER-type\n"
	.string "symphony to be your final dream test!$"

DreamGymGauntlet_Text_WallaceDefeat:
	.string "Bravo! A dazzling performance indeed!$"
