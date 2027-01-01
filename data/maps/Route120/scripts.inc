@ LOCALID_BRIDGE_KECLEON_SHADOW is a second object which is identical to LOCALID_BRIDGE_KECLEON but has a reflection palette tag for the bridge shadow
Route120_MapScripts::
	map_script MAP_SCRIPT_ON_RESUME, Route120_OnResume
	map_script MAP_SCRIPT_ON_TRANSITION, Route120_OnTransition
	map_script MAP_SCRIPT_ON_LOAD, Route120_OnLoad
	.byte 0

Route120_OnResume:
	call_if_set FLAG_SYS_CTRL_OBJ_DELETE, Route120_EventScript_RemoveKecleonObject
	end

Route120_EventScript_RemoveKecleonObject::
	call_if_eq VAR_0x8009, 0, Route120_EventScript_RemoveBridgeKecleon
	call_if_between VAR_0x8009, 1, 5, Route120_EventScript_RemoveKecleon
	return

@ Dreamwake: VAR_0x8009 == 0 now means the sleeping Dozecub
Route120_EventScript_RemoveBridgeKecleon::
	specialvar VAR_RESULT, GetBattleOutcome
	goto_if_ne VAR_RESULT, B_OUTCOME_CAUGHT, Common_EventScript_NopReturn
	removeobject LOCALID_ROUTE120_DOZECUB
	return

Route120_EventScript_RemoveKecleon::
	specialvar VAR_RESULT, GetBattleOutcome
	goto_if_ne VAR_RESULT, B_OUTCOME_CAUGHT, Common_EventScript_NopReturn
	removeobject VAR_LAST_TALKED
	return

Route120_OnLoad:
	call_if_unset FLAG_REGI_DOORS_OPENED, Route120_EventScript_CloseAncientTomb
	@ Dreamwake: no Kecleon weighs down the Fortree bridge any more
	call Route120_EventScript_SetBridgeClearMetatiles
	call_if_set FLAG_DOZECUB_WOKEN, Route120_EventScript_MoveDozecubOffPath
	end

@ Once Dozecub has been woken (and not caught), it naps beside the path instead of on it
Route120_EventScript_MoveDozecubOffPath::
	setobjectxyperm LOCALID_ROUTE120_DOZECUB, 38, 92
	return

Route120_EventScript_CloseAncientTomb::
	setmetatile 7, 54, METATILE_General_RockWall_RockBase, TRUE
	setmetatile 7, 55, METATILE_General_RockWall_SandBase, TRUE
	return

Route120_EventScript_SetBridgeClearMetatiles::
	setmetatile 13, 15, METATILE_Fortree_WoodBridge1_Top, FALSE
	setmetatile 12, 16, METATILE_Fortree_WoodBridge1_Bottom, FALSE
	setmetatile 12, 17, METATILE_General_ReflectiveWater, FALSE
	setmetatile 13, 17, METATILE_General_ReflectiveWater, FALSE
	return

Route120_OnTransition:
	call GabbyAndTy_EventScript_UpdateLocation
	call Route120_EventScript_SetShrineVisitors
	call Route120_EventScript_SetWeather
	end

@ Dreamwake: Steven, the Lullaby acolyte and the Dawnwatch lineman wait at
@ Dozecub's shrine from the sixth badge until Dozecub is first woken.
Route120_EventScript_SetShrineVisitors::
	goto_if_set FLAG_DOZECUB_WOKEN, Common_EventScript_NopReturn
	goto_if_unset FLAG_BADGE06_GET, Route120_EventScript_HideShrineVisitors
	clearflag FLAG_HIDE_ROUTE_120_STEVEN
	clearflag FLAG_HIDE_ROUTE_120_SHRINE_VISITORS
	return

Route120_EventScript_HideShrineVisitors::
	setflag FLAG_HIDE_ROUTE_120_STEVEN
	setflag FLAG_HIDE_ROUTE_120_SHRINE_VISITORS
	return

Route120_EventScript_SetWeather::
	getplayerxy VAR_TEMP_0, VAR_TEMP_1
	goto_if_le VAR_TEMP_1, 14, Route120_EventScript_SetSunnyWeather
	goto_if_le VAR_TEMP_1, 60, Route120_EventScript_TrySetRainyWeather
	goto_if_ge VAR_TEMP_1, 61, Route120_EventScript_SetCloudyWeather
	return

Route120_EventScript_SetCloudyWeather::
	setweather WEATHER_SUNNY_CLOUDS
	return

Route120_EventScript_SetSunnyWeather::
	setweather WEATHER_SUNNY
	return

Route120_EventScript_TrySetRainyWeather::
	goto_if_le VAR_TEMP_0, 7, Route120_EventScript_SetRainyWeather
	goto_if_le VAR_TEMP_0, 19, Route120_EventScript_SetSunnyWeather
	goto Route120_EventScript_SetRainyWeather
	end

Route120_EventScript_SetRainyWeather::
	setweather WEATHER_RAIN
	return

Route120_EventScript_BerryBeauty::
	lock
	faceplayer
	dotimebasedevents
	goto_if_set FLAG_DAILY_ROUTE_120_RECEIVED_BERRY, Route120_EventScript_ReceivedBerry
	msgbox Route120_Text_BerriesExpressionOfLoveIsntIt, MSGBOX_YESNO
	call_if_eq VAR_RESULT, YES, Route120_EventScript_BerryLove
	call_if_eq VAR_RESULT, NO, Route120_EventScript_BerryNotLove
	specialvar VAR_RESULT, GetPlayerTrainerIdOnesDigit
	switch VAR_RESULT
	case 0, Route120_EventScript_GiveFigyBerry
	case 5, Route120_EventScript_GiveFigyBerry
	case 1, Route120_EventScript_GiveWikiBerry
	case 6, Route120_EventScript_GiveWikiBerry
	case 2, Route120_EventScript_GiveMagoBerry
	case 7, Route120_EventScript_GiveMagoBerry
	case 3, Route120_EventScript_GiveAguavBerry
	case 8, Route120_EventScript_GiveAguavBerry
	case 4, Route120_EventScript_GiveIapapaBerry
	case 9, Route120_EventScript_GiveIapapaBerry
	end

Route120_EventScript_GiveFigyBerry::
	setvar VAR_0x8004, ITEM_FIGY_BERRY
	goto Route120_EventScript_GiveBerry
	end

Route120_EventScript_GiveWikiBerry::
	setvar VAR_0x8004, ITEM_WIKI_BERRY
	goto Route120_EventScript_GiveBerry
	end

Route120_EventScript_GiveMagoBerry::
	setvar VAR_0x8004, ITEM_MAGO_BERRY
	goto Route120_EventScript_GiveBerry
	end

Route120_EventScript_GiveAguavBerry::
	setvar VAR_0x8004, ITEM_AGUAV_BERRY
	goto Route120_EventScript_GiveBerry
	end

Route120_EventScript_GiveIapapaBerry::
	setvar VAR_0x8004, ITEM_IAPAPA_BERRY
	goto Route120_EventScript_GiveBerry
	end

Route120_EventScript_GiveBerry::
	giveitem VAR_0x8004
	goto_if_eq VAR_RESULT, FALSE, Common_EventScript_ShowBagIsFull
	setflag FLAG_DAILY_ROUTE_120_RECEIVED_BERRY
	msgbox Route120_Text_BerryIsRareRaiseItWithCare, MSGBOX_DEFAULT
	release
	end

Route120_EventScript_ReceivedBerry::
	msgbox Route120_Text_IllGetMoreBerriesFromBerryMaster, MSGBOX_DEFAULT
	release
	end

Route120_EventScript_BerryLove::
	msgbox Route120_Text_YesYouUnderstand, MSGBOX_DEFAULT
	return

Route120_EventScript_BerryNotLove::
	msgbox Route120_Text_MakeYourOwnImpressions, MSGBOX_DEFAULT
	return

@ ---------------------------------------------------------------------------
@ Dreamwake: the sleeping Dozecub of Route 120
@ ---------------------------------------------------------------------------

Route120_EventScript_Steven::
	lock
	faceplayer
	goto_if_set FLAG_RECEIVED_DAWN_CHIME, Route120_EventScript_StevenRingIt
	msgbox Route120_Text_StevenGiveDawnChime, MSGBOX_DEFAULT
	giveitem ITEM_DAWN_CHIME
	setflag FLAG_RECEIVED_DAWN_CHIME
	msgbox Route120_Text_StevenRingItWhenReady, MSGBOX_DEFAULT
	release
	end

Route120_EventScript_StevenRingIt::
	msgbox Route120_Text_StevenRingItWhenReady, MSGBOX_DEFAULT
	release
	end

Route120_EventScript_Dozecub::
	lock
	goto_if_set FLAG_RECEIVED_DAWN_CHIME, Route120_EventScript_AskRingDawnChime
	msgbox Route120_Text_DozecubFastAsleep, MSGBOX_DEFAULT
	release
	end

Route120_EventScript_AskRingDawnChime::
	msgbox Route120_Text_RingDawnChime, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, Route120_EventScript_LeaveDozecubAsleep
	call_if_unset FLAG_HIDE_ROUTE_120_SHRINE_VISITORS, Route120_EventScript_VisitorsObject
	msgbox Route120_Text_PlayerRangDawnChime, MSGBOX_DEFAULT
	closemessage
	playse SE_M_HEAL_BELL
	waitse
	delay 20
	applymovement LOCALID_ROUTE120_DOZECUB, Common_Movement_ExclamationMark
	waitmovement 0
	@ the sideways frame of Dozecub's overworld sprite is it sitting up, rubbing its eyes
	applymovement LOCALID_ROUTE120_DOZECUB, Common_Movement_FaceLeft
	waitmovement 0
	msgbox Route120_Text_DozecubWokeUp, MSGBOX_DEFAULT
	closemessage
	waitse
	playmoncry SPECIES_DOZECUB, CRY_MODE_ENCOUNTER
	delay 40
	waitmoncry
	setwildbattle SPECIES_DOZECUB, 28
	setvar VAR_0x8009, 0
	setflag FLAG_SYS_CTRL_OBJ_DELETE
	dowildbattle
	clearflag FLAG_SYS_CTRL_OBJ_DELETE
	specialvar VAR_RESULT, GetBattleOutcome
	copyvar VAR_0x8005, VAR_RESULT
	call_if_unset FLAG_HIDE_ROUTE_120_SHRINE_VISITORS, Route120_EventScript_ShrineAftermath
	setflag FLAG_DOZECUB_WOKEN
	goto Route120_EventScript_DozecubAfterBattle
	end

Route120_EventScript_LeaveDozecubAsleep::
	release
	end

Route120_EventScript_DozecubAfterBattle::
	goto_if_eq VAR_0x8005, B_OUTCOME_CAUGHT, Route120_EventScript_DozecubCaught
	fadescreen FADE_TO_BLACK
	setobjectxy LOCALID_ROUTE120_DOZECUB, 38, 92
	setobjectxyperm LOCALID_ROUTE120_DOZECUB, 38, 92
	fadescreen FADE_FROM_BLACK
	msgbox Route120_Text_DozecubNappingAgain, MSGBOX_DEFAULT
	release
	end

Route120_EventScript_DozecubCaught::
	msgbox Route120_Text_RoadToLilycoveOpen, MSGBOX_DEFAULT
	release
	end

@ The acolyte and the lineman both turn to the player as the chime is raised
Route120_EventScript_VisitorsObject::
	applymovement LOCALID_ROUTE120_ACOLYTE, Common_Movement_WalkInPlaceFasterUp
	waitmovement 0
	playse SE_PIN
	applymovement LOCALID_ROUTE120_ACOLYTE, Common_Movement_ExclamationMark
	waitmovement 0
	msgbox Route120_Text_AcolyteSacrilege, MSGBOX_DEFAULT
	applymovement LOCALID_ROUTE120_LINEMAN, Common_Movement_WalkInPlaceFasterDown
	waitmovement 0
	msgbox Route120_Text_LinemanDoIt, MSGBOX_DEFAULT
	call_if_unset FLAG_RECEIVED_SHRINE_ULTRA_BALLS, Route120_EventScript_AcolyteGiveUltraBalls
	closemessage
	applymovement LOCALID_ROUTE120_ACOLYTE, Common_Movement_WalkInPlaceFasterRight
	applymovement LOCALID_ROUTE120_LINEMAN, Common_Movement_WalkInPlaceFasterRight
	waitmovement 0
	return

@ The acolyte gives in, once, and makes sure the saint is caught with a proper ball
Route120_EventScript_AcolyteGiveUltraBalls::
	applymovement LOCALID_ROUTE120_ACOLYTE, Common_Movement_WalkInPlaceFasterUp
	waitmovement 0
	msgbox Route120_Text_AcolyteWorthyBall, MSGBOX_DEFAULT
	giveitem ITEM_ULTRA_BALL, 5
	goto_if_eq VAR_RESULT, FALSE, Common_EventScript_NopReturn
	setflag FLAG_RECEIVED_SHRINE_ULTRA_BALLS
	msgbox Route120_Text_AcolyteBeGentle, MSGBOX_DEFAULT
	return

@ The turning point: both factions react, then Steven warns the player and leaves
Route120_EventScript_ShrineAftermath::
	applymovement LOCALID_ROUTE120_ACOLYTE, Common_Movement_WalkInPlaceFasterUp
	waitmovement 0
	msgbox Route120_Text_AcolyteAftermath, MSGBOX_DEFAULT
	applymovement LOCALID_ROUTE120_LINEMAN, Common_Movement_WalkInPlaceFasterDown
	waitmovement 0
	msgbox Route120_Text_LinemanAftermath, MSGBOX_DEFAULT
	closemessage
	fadescreen FADE_TO_BLACK
	removeobject LOCALID_ROUTE120_ACOLYTE
	removeobject LOCALID_ROUTE120_LINEMAN
	fadescreen FADE_FROM_BLACK
	applymovement LOCALID_PLAYER, Common_Movement_WalkInPlaceFasterLeft
	waitmovement 0
	msgbox Route120_Text_StevenTurningPoint, MSGBOX_DEFAULT
	closemessage
	delay 30
	setfieldeffectargument 0, 1
	dofieldeffect FLDEFF_NPCFLY_OUT
	delay 15
	removeobject LOCALID_ROUTE120_STEVEN
	waitfieldeffect FLDEFF_NPCFLY_OUT
	return

Route120_EventScript_Acolyte::
	msgbox Route120_Text_AcolyteShrine, MSGBOX_NPC
	end

Route120_EventScript_Lineman::
	msgbox Route120_Text_LinemanAlarm, MSGBOX_NPC
	end

Route120_EventScript_ShrineKeeper::
	lock
	faceplayer
	goto_if_set FLAG_DOZECUB_WOKEN, Route120_EventScript_ShrineKeeperAfter
	msgbox Route120_Text_ShrineKeeperLore, MSGBOX_DEFAULT
	release
	end

Route120_EventScript_ShrineKeeperAfter::
	msgbox Route120_Text_ShrineKeeperAfter, MSGBOX_DEFAULT
	release
	end

Route120_EventScript_RouteSignFortree::
	msgbox Route120_Text_RouteSignFortree, MSGBOX_SIGN
	end

Route120_EventScript_RouteSign121::
	msgbox Route120_Text_RouteSign121, MSGBOX_SIGN
	end

Route120_EventScript_Colin::
	trainerbattle_single TRAINER_COLIN, Route120_Text_ColinIntro, Route120_Text_ColinDefeat
	msgbox Route120_Text_ColinPostBattle, MSGBOX_AUTOCLOSE
	end

Route120_EventScript_Robert::
	trainerbattle_single TRAINER_ROBERT_1, Route120_Text_RobertIntro, Route120_Text_RobertDefeat, Route120_EventScript_RegisterRobert
	specialvar VAR_RESULT, ShouldTryRematchBattle
	goto_if_eq VAR_RESULT, TRUE, Route120_EventScript_RematchRobert
	msgbox Route120_Text_RobertPostBattle, MSGBOX_DEFAULT
	release
	end

Route120_EventScript_RegisterRobert::
	special PlayerFaceTrainerAfterBattle
	waitmovement 0
	msgbox Route120_Text_RobertRegister, MSGBOX_DEFAULT
	register_matchcall TRAINER_ROBERT_1
	release
	end

Route120_EventScript_RematchRobert::
	trainerbattle_rematch TRAINER_ROBERT_1, Route120_Text_RobertRematchIntro, Route120_Text_RobertRematchDefeat
	msgbox Route120_Text_RobertPostRematch, MSGBOX_AUTOCLOSE
	end

Route120_EventScript_Lorenzo::
	trainerbattle_single TRAINER_LORENZO, Route120_Text_LorenzoIntro, Route120_Text_LorenzoDefeat
	msgbox Route120_Text_LorenzoPostBattle, MSGBOX_AUTOCLOSE
	end

Route120_EventScript_Jenna::
	trainerbattle_single TRAINER_JENNA, Route120_Text_JennaIntro, Route120_Text_JennaDefeat
	msgbox Route120_Text_JennaPostBattle, MSGBOX_AUTOCLOSE
	end

Route120_EventScript_Jeffrey::
	trainerbattle_single TRAINER_JEFFREY_1, Route120_Text_JeffreyIntro, Route120_Text_JeffreyDefeat, Route120_EventScript_RegisterJeffrey
	specialvar VAR_RESULT, ShouldTryRematchBattle
	goto_if_eq VAR_RESULT, TRUE, Route120_EventScript_RematchJeffrey
	msgbox Route120_Text_JeffreyPostBattle, MSGBOX_DEFAULT
	release
	end

Route120_EventScript_RegisterJeffrey::
	special PlayerFaceTrainerAfterBattle
	waitmovement 0
	msgbox Route120_Text_JeffreyRegister, MSGBOX_DEFAULT
	register_matchcall TRAINER_JEFFREY_1
	release
	end

Route120_EventScript_RematchJeffrey::
	trainerbattle_rematch TRAINER_JEFFREY_1, Route120_Text_JeffreyRematchIntro, Route120_Text_JeffreyRematchDefeat
	msgbox Route120_Text_JeffreyPostRematch, MSGBOX_AUTOCLOSE
	end

Route120_EventScript_Jennifer::
	trainerbattle_single TRAINER_JENNIFER, Route120_Text_JenniferIntro, Route120_Text_JenniferDefeat
	msgbox Route120_Text_JenniferPostBattle, MSGBOX_AUTOCLOSE
	end

Route120_EventScript_Chip::
	trainerbattle_single TRAINER_CHIP, Route120_Text_ChipIntro, Route120_Text_ChipDefeat
	msgbox Route120_Text_ChipPostBattle, MSGBOX_AUTOCLOSE
	end

Route120_EventScript_Clarissa::
	trainerbattle_single TRAINER_CLARISSA, Route120_Text_ClarissaIntro, Route120_Text_ClarissaDefeat
	msgbox Route120_Text_ClarissaPostBattle, MSGBOX_AUTOCLOSE
	end

Route120_EventScript_Angelica::
	trainerbattle_single TRAINER_ANGELICA, Route120_Text_AngelicaIntro, Route120_Text_AngelicaDefeat
	msgbox Route120_Text_AngelicaPostBattle, MSGBOX_AUTOCLOSE
	end

Route120_EventScript_Keigo::
	trainerbattle_single TRAINER_KEIGO, Route120_Text_KeigoIntro, Route120_Text_KeigoDefeat
	msgbox Route120_Text_KeigoPostBattle, MSGBOX_AUTOCLOSE
	end

Route120_EventScript_Riley::
	trainerbattle_single TRAINER_RILEY, Route120_Text_RileyIntro, Route120_Text_RileyDefeat
	msgbox Route120_Text_RileyPostBattle, MSGBOX_AUTOCLOSE
	end

Route120_EventScript_Leonel::
	trainerbattle_single TRAINER_LEONEL, Route120_Text_LeonelIntro, Route120_Text_LeonelDefeat
	msgbox Route120_Text_LeonelPostBattle, MSGBOX_AUTOCLOSE
	end

Route120_EventScript_Callie::
	trainerbattle_single TRAINER_CALLIE, Route120_Text_CallieIntro, Route120_Text_CallieDefeat
	msgbox Route120_Text_CalliePostBattle, MSGBOX_AUTOCLOSE
	end

Route120_Text_StevenGiveDawnChime:
	.string "STEVEN: Hm? {PLAYER}{KUN}, hi.\n"
	.string "It's been a while.\p"
	.string "I heard you earned WINONA's badge.\n"
	.string "Congratulations.\p"
	.string "Have you met the little one sleeping\n"
	.string "on the path? That's DOZECUB.\p"
	.string "He's napped on this spot for longer\n"
	.string "than anyone in CANOPY REST can remember.\p"
	.string "People gave up on getting past him\n"
	.string "long ago. They go around by boat.\p"
	.string "Now the LULLABY pray at his feet,\n"
	.string "and the DAWNWATCH want to blast him\l"
	.string "awake with a giant alarm.\p"
	.string "Neither of them should get to decide\n"
	.string "what happens to him. So…\p"
	.string "I'd like you to have this.$"

Route120_Text_StevenRingItWhenReady:
	.string "STEVEN: That's the DAWN CHIME.\n"
	.string "Its note can wake any sleeper.\p"
	.string "Ring it beside DOZECUB when your\n"
	.string "POKéMON are ready.\p"
	.string "Once he's awake, he'll battle.\n"
	.string "If you can catch him, the road to\l"
	.string "MOONWELL CITY opens up again.$"

Route120_Text_DozecubFastAsleep:
	.string "A DOZECUB is curled up asleep right\n"
	.string "in the middle of the path.\p"
	.string "Berries and wildflowers are piled\n"
	.string "around its leaf pillow.\p"
	.string "It's snoring softly. It won't budge\n"
	.string "an inch.$"

Route120_Text_RingDawnChime:
	.string "DOZECUB is sleeping soundly.\p"
	.string "Ring the DAWN CHIME?$"

Route120_Text_AcolyteSacrilege:
	.string "LULLABY ACOLYTE: Stop! You would wake\n"
	.string "the saint?\p"
	.string "He has slept without one bad dream\n"
	.string "for a hundred years! It's sacrilege!$"

Route120_Text_LinemanDoIt:
	.string "DAWNWATCH LINEMAN: Ha! Ignore her,\n"
	.string "kid. Ring it!\p"
	.string "Show everyone that anything can be\n"
	.string "woken up!$"

Route120_Text_AcolyteWorthyBall:
	.string "LULLABY ACOLYTE: …So you will wake\n"
	.string "him no matter what I say.\p"
	.string "Then at least do it properly.\n"
	.string "The saint deserves a worthy ball.$"

Route120_Text_AcolyteBeGentle:
	.string "LULLABY ACOLYTE: Be gentle with him.\n"
	.string "He hasn't been awake in a century.$"

Route120_Text_PlayerRangDawnChime:
	.string "{PLAYER} rang the DAWN CHIME!\p"
	.string "A clear, bright note rang out\n"
	.string "across the route…$"

Route120_Text_DozecubWokeUp:
	.string "DOZECUB's eyes slowly opened…\p"
	.string "DOZECUB stretched, yawned, and\n"
	.string "grumpily rolled off its pillow!$"

Route120_Text_AcolyteAftermath:
	.string "LULLABY ACOLYTE: He… woke.\n"
	.string "The saint woke up…\p"
	.string "Then no sleep is safe. Not even his.\p"
	.string "MATRON LETHE must hear of this.\n"
	.string "Only SOMNYX can make the dream last\l"
	.string "forever now.$"

Route120_Text_LinemanAftermath:
	.string "DAWNWATCH LINEMAN: Proof! If that bear\n"
	.string "can wake, anyone can!\p"
	.string "DIRECTOR DAWSON's going to love this.\n"
	.string "Time to wake up the whole region!$"

Route120_Text_StevenTurningPoint:
	.string "STEVEN: Did you see their faces?\p"
	.string "To the LULLABY, DOZECUB was a promise\n"
	.string "that sleep could last forever.\p"
	.string "To the DAWNWATCH, he was proof that\n"
	.string "anything can be woken.\p"
	.string "You just answered both of them at\n"
	.string "once. I don't think either side will\l"
	.string "wait any longer.\p"
	.string "Keep your guard up, {PLAYER}{KUN}.\n"
	.string "Let's meet again somewhere.$"

Route120_Text_DozecubNappingAgain:
	.string "DOZECUB lumbered off the path and\n"
	.string "curled up in the grass nearby.\p"
	.string "It's already fast asleep again…\p"
	.string "At least the road to MOONWELL CITY\n"
	.string "is open now.$"

Route120_Text_RoadToLilycoveOpen:
	.string "The path where DOZECUB slept is\n"
	.string "clear. The road to MOONWELL CITY is\l"
	.string "open again!$"

Route120_Text_AcolyteShrine:
	.string "LULLABY ACOLYTE: Hush…\n"
	.string "The saint is sleeping.\p"
	.string "He has dreamed here, untroubled,\n"
	.string "since before CANOPY REST was built.\p"
	.string "He is proof that sleep need never\n"
	.string "end. We of the LULLABY keep his\l"
	.string "shrine. Do not disturb him.$"

Route120_Text_LinemanAlarm:
	.string "DAWNWATCH LINEMAN: We're rigging the\n"
	.string "loudest alarm NOCTARA has ever heard.\p"
	.string "If the DAWNWATCH can wake this bear,\n"
	.string "we can wake anybody.\p"
	.string "…If those acolytes would quit\n"
	.string "unplugging it, anyway.$"

Route120_Text_ShrineKeeperLore:
	.string "This little one has napped on this\n"
	.string "path since before my grandmother\l"
	.string "was born.\p"
	.string "We stopped trying to get past him\n"
	.string "long ago. CANOPY REST folk take the long\l"
	.string "way round by boat now.\p"
	.string "We leave him berries and flowers.\n"
	.string "Children are told never to wake him.\p"
	.string "They say as long as DOZECUB sleeps,\n"
	.string "NOCTARA dreams sweetly.$"

Route120_Text_ShrineKeeperAfter:
	.string "You woke him…\n"
	.string "I never thought I'd see his eyes.\p"
	.string "Maybe it was time. Even a saint has\n"
	.string "to wake up someday.\p"
	.string "I'll keep leaving berries all the\n"
	.string "same. Old habits, dear.$"

Kecleon_Text_SomethingUnseeable:
	.string "Something unseeable is in the way.$"

Kecleon_Text_WantToUseDevonScope:
	.string "Something unseeable is in the way.\p"
	.string "Want to ring the DAWN CHIME?$"

Kecleon_Text_UseDevonScopeMonAttacked:
	.string "{PLAYER} rang the DAWN CHIME.\p"
	.string "The clear note startled an invisible\n"
	.string "POKéMON into view!\p"
	.string "The startled POKéMON attacked!$"

Route120_Text_RouteSignFortree:
	.string "ROUTE 120\n"
	.string "{LEFT_ARROW} CANOPY REST$"

Route120_Text_RouteSign121:
	.string "{RIGHT_ARROW} ROUTE 121\n"
	.string "{LEFT_ARROW} ROUTE 120$"
