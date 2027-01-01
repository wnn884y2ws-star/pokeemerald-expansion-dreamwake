Route119_WeatherInstitute_2F_MapScripts::
	map_script MAP_SCRIPT_ON_TRANSITION, Route119_WeatherInstitute_2F_OnTransition
	.byte 0

Route119_WeatherInstitute_2F_OnTransition:
	call_if_eq VAR_WEATHER_INSTITUTE_STATE, 0, Route119_WeatherInstitute_2F_EventScript_SetScientistPosAquaHere
	call_if_eq VAR_WEATHER_INSTITUTE_STATE, 1, Route119_WeatherInstitute_2F_EventScript_SetScientistPosAquaGone
	call_if_set FLAG_SYS_GAME_CLEAR, Route119_WeatherInstitute_2F_EventScript_SetScientistPosGameClear
	end

Route119_WeatherInstitute_2F_EventScript_SetScientistPosAquaHere::
	setobjectxyperm LOCALID_WEATHER_INSTITUTE_2F_SCIENTIST, 1, 6
	setobjectmovementtype LOCALID_WEATHER_INSTITUTE_2F_SCIENTIST, MOVEMENT_TYPE_FACE_RIGHT
	return

Route119_WeatherInstitute_2F_EventScript_SetScientistPosAquaGone::
	setobjectxyperm LOCALID_WEATHER_INSTITUTE_2F_SCIENTIST, 4, 6
	setobjectmovementtype LOCALID_WEATHER_INSTITUTE_2F_SCIENTIST, MOVEMENT_TYPE_FACE_RIGHT
	return

Route119_WeatherInstitute_2F_EventScript_SetScientistPosGameClear::
	setobjectxyperm LOCALID_WEATHER_INSTITUTE_2F_SCIENTIST, 2, 2
	setobjectmovementtype LOCALID_WEATHER_INSTITUTE_2F_SCIENTIST, MOVEMENT_TYPE_FACE_UP
	return

Route119_WeatherInstitute_2F_EventScript_Grunt5::
	trainerbattle_single TRAINER_GRUNT_WEATHER_INST_5, Route119_WeatherInstitute_2F_Text_Grunt5Intro, Route119_WeatherInstitute_2F_Text_Grunt5Defeat
	msgbox Route119_WeatherInstitute_2F_Text_Grunt5PostBattle, MSGBOX_AUTOCLOSE
	end

Route119_WeatherInstitute_2F_EventScript_Grunt2::
	trainerbattle_single TRAINER_GRUNT_WEATHER_INST_2, Route119_WeatherInstitute_2F_Text_Grunt2Intro, Route119_WeatherInstitute_2F_Text_Grunt2Defeat
	msgbox Route119_WeatherInstitute_2F_Text_Grunt2PostBattle, MSGBOX_AUTOCLOSE
	end

Route119_WeatherInstitute_2F_EventScript_Grunt3::
	trainerbattle_single TRAINER_GRUNT_WEATHER_INST_3, Route119_WeatherInstitute_2F_Text_Grunt3Intro, Route119_WeatherInstitute_2F_Text_Grunt3Defeat
	msgbox Route119_WeatherInstitute_2F_Text_Grunt3PostBattle, MSGBOX_AUTOCLOSE
	end

@ Dreamwake: ANALYST LUX's ace is the starter the DAWNWATCH stole from Birch.
@ If the player picked Rivetter, the Dawnwatch took Twiggit; otherwise they took Rivetter.
Route119_WeatherInstitute_2F_EventScript_Shelly::
	goto_if_eq VAR_STARTER_MON, 1, Route119_WeatherInstitute_2F_EventScript_LuxBokkenbark
	trainerbattle_single TRAINER_SHELLY_WEATHER_INSTITUTE, Route119_WeatherInstitute_2F_Text_ShellyIntro, Route119_WeatherInstitute_2F_Text_ShellyDefeat, Route119_WeatherInstitute_2F_EventScript_ShellyDefeated
	msgbox Route119_WeatherInstitute_2F_Text_ShellyPostBattle, MSGBOX_AUTOCLOSE
	end

Route119_WeatherInstitute_2F_EventScript_LuxBokkenbark::
	trainerbattle_single TRAINER_LUX_WEATHER_INSTITUTE_BOKKENBARK, Route119_WeatherInstitute_2F_Text_ShellyIntro, Route119_WeatherInstitute_2F_Text_ShellyDefeat, Route119_WeatherInstitute_2F_EventScript_ShellyDefeated
	msgbox Route119_WeatherInstitute_2F_Text_ShellyPostBattle, MSGBOX_AUTOCLOSE
	end

Route119_WeatherInstitute_2F_EventScript_ShellyDefeated::
	msgbox Route119_WeatherInstitute_2F_Text_ShellyPostBattle, MSGBOX_DEFAULT
	closemessage
	addobject LOCALID_WEATHER_INSTITUTE_2F_GRUNT_3
	applymovement LOCALID_WEATHER_INSTITUTE_2F_GRUNT_3, Route119_WeatherInstitute_2F_Movement_GruntApproachShelly
	applymovement LOCALID_PLAYER, Route119_WeatherInstitute_2F_Movement_ShovePlayerOutOfWay
	waitmovement 0
	msgbox Route119_WeatherInstitute_2F_Text_TeamMagmaJustPassedBy, MSGBOX_DEFAULT
	closemessage
	playse SE_PIN
	applymovement LOCALID_WEATHER_INSTITUTE_2F_SHELLY, Common_Movement_ExclamationMark
	waitmovement 0
	applymovement LOCALID_WEATHER_INSTITUTE_2F_SHELLY, Common_Movement_Delay48
	waitmovement 0
	msgbox Route119_WeatherInstitute_2F_Text_WeHaveToHurryToMtPyre, MSGBOX_DEFAULT
	closemessage
	setvar VAR_WEATHER_INSTITUTE_STATE, 1
	clearflag FLAG_HIDE_WEATHER_INSTITUTE_2F_WORKERS
	fadedefaultbgm
	fadescreen FADE_TO_BLACK
	setflag FLAG_HIDE_ROUTE_119_TEAM_AQUA
	setflag FLAG_HIDE_WEATHER_INSTITUTE_2F_AQUA_GRUNT_M
	removeobject LOCALID_WEATHER_INSTITUTE_2F_GRUNT_1
	removeobject LOCALID_WEATHER_INSTITUTE_2F_GRUNT_2
	removeobject LOCALID_WEATHER_INSTITUTE_2F_SHELLY
	removeobject LOCALID_WEATHER_INSTITUTE_2F_GRUNT_4
	removeobject LOCALID_WEATHER_INSTITUTE_2F_GRUNT_3
	applymovement LOCALID_PLAYER, Route119_WeatherInstitute_2F_Movement_PlayerReturnToPosition
	waitmovement 0
	fadescreen FADE_FROM_BLACK
	applymovement LOCALID_WEATHER_INSTITUTE_2F_SCIENTIST, Route119_WeatherInstitute_2F_Movement_ScientistApproachPlayer
	waitmovement 0
	copyobjectxytoperm LOCALID_WEATHER_INSTITUTE_2F_SCIENTIST
	call Dreamwake_EventScript_RescueStarter2
	goto Route119_WeatherInstitute_2F_EventScript_ReceiveCastform
	end

Route119_WeatherInstitute_2F_EventScript_ReceiveCastform::
	msgbox Route119_WeatherInstitute_2F_Text_ThanksPleaseTakePokemon, MSGBOX_DEFAULT
	setvar VAR_TEMP_TRANSFERRED_SPECIES, SPECIES_CASTFORM_NORMAL
	givemon SPECIES_CASTFORM_NORMAL, 25, ITEM_MYSTIC_WATER
	goto_if_eq VAR_RESULT, MON_GIVEN_TO_PARTY, Route119_WeatherInstitute_2F_EventScript_ReceiveCastformParty
	goto_if_eq VAR_RESULT, MON_GIVEN_TO_PC, Route119_WeatherInstitute_2F_EventScript_ReceiveCastformPC
	goto Common_EventScript_NoMoreRoomForPokemon
	end

Route119_WeatherInstitute_2F_EventScript_ReceiveCastformParty::
	call Route119_WeatherInstitute_2F_EventScript_ReceivedCastformFanfare
	msgbox gText_NicknameThisPokemon, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, Route119_WeatherInstitute_2F_EventScript_ExplainCastform
	call Common_EventScript_GetGiftMonPartySlot
	call Common_EventScript_NameReceivedPartyMon
	goto Route119_WeatherInstitute_2F_EventScript_ExplainCastform
	end

Route119_WeatherInstitute_2F_EventScript_ReceiveCastformPC::
	call Route119_WeatherInstitute_2F_EventScript_ReceivedCastformFanfare
	msgbox gText_NicknameThisPokemon, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, Route119_WeatherInstitute_2F_EventScript_SendCastformToPC
	call Common_EventScript_NameReceivedBoxMon
	goto Route119_WeatherInstitute_2F_EventScript_SendCastformToPC
	end

Route119_WeatherInstitute_2F_EventScript_SendCastformToPC::
	call Common_EventScript_TransferredToPC
	goto Route119_WeatherInstitute_2F_EventScript_ExplainCastform
	end

Route119_WeatherInstitute_2F_EventScript_ReceivedCastformFanfare::
	playfanfare MUS_OBTAIN_ITEM
	message Route119_WeatherInstitute_2F_Text_PlayerReceivedCastform
	waitmessage
	waitfanfare
	bufferspeciesname STR_VAR_1, SPECIES_CASTFORM_NORMAL
	return

Route119_WeatherInstitute_2F_EventScript_ExplainCastform::
	msgbox Route119_WeatherInstitute_2F_Text_PokemonChangesWithWeather, MSGBOX_DEFAULT
	setflag FLAG_RECEIVED_CASTFORM
	release
	end

Route119_WeatherInstitute_2F_EventScript_ScientistMentionWeather::
	call Route119_WeatherInstitute_2F_EventScript_SorrelDreamwake
	goto_if_set FLAG_SYS_GAME_CLEAR, Route119_WeatherInstitute_2F_EventScript_TryStartAbnormalWeather
	msgbox Route119_WeatherInstitute_2F_Text_ChangingWeatherRidiculous, MSGBOX_DEFAULT
	call_if_set FLAG_RECEIVED_MEGA_RING, Route119_WeatherInstitute_2F_EventScript_SorrelMegaRing
	release
	end

Route119_WeatherInstitute_2F_EventScript_SorrelMegaRing::
	msgbox Route119_WeatherInstitute_2F_Text_SorrelMegaRing, MSGBOX_DEFAULT
	return

Route119_WeatherInstitute_2F_EventScript_TryStartAbnormalWeather::
	setvar VAR_0x8004, 0
	call_if_set FLAG_DEFEATED_KYOGRE, Route119_WeatherInstitute_2F_EventScript_LegendaryDefeated
	call_if_set FLAG_DEFEATED_GROUDON, Route119_WeatherInstitute_2F_EventScript_LegendaryDefeated
	goto_if_eq VAR_0x8004, 2, Route119_WeatherInstitute_2F_EventScript_NoAbnormalWeather  @ Both defeated
	call_if_unset FLAG_TEMP_2, Route119_WeatherInstitute_2F_EventScript_CreateAbnormalWeather
	specialvar VAR_RESULT, GetAbnormalWeatherMapNameAndType
	goto_if_eq VAR_RESULT, 1, Route119_WeatherInstitute_2F_EventScript_KyogreWeather
	msgbox Route119_WeatherInstitute_2F_Text_GroudonWeather, MSGBOX_DEFAULT
	release
	end

Route119_WeatherInstitute_2F_EventScript_KyogreWeather::
	msgbox Route119_WeatherInstitute_2F_Text_KyogreWeather, MSGBOX_DEFAULT
	release
	end

Route119_WeatherInstitute_2F_EventScript_CreateAbnormalWeather::
	special CreateAbnormalWeatherEvent
	setflag FLAG_TEMP_2
	return

Route119_WeatherInstitute_2F_EventScript_LegendaryDefeated::
	addvar VAR_0x8004, 1
	return

Route119_WeatherInstitute_2F_EventScript_NoAbnormalWeather::
	msgbox Route119_WeatherInstitute_2F_Text_NoAbnormalWeather, MSGBOX_DEFAULT
	release
	end

Route119_WeatherInstitute_2F_Movement_GruntApproachShelly:
	walk_fast_left
	walk_fast_left
	walk_fast_left
	walk_fast_left
	walk_fast_left
	walk_fast_left
	walk_fast_left
	walk_fast_left
	walk_fast_left
	walk_fast_left
	walk_fast_left
	step_end

Route119_WeatherInstitute_2F_Movement_ShovePlayerOutOfWay:
	delay_16
	delay_16
	delay_16
	delay_16
	delay_16
	ride_water_current_up
	walk_in_place_faster_down
	step_end

Route119_WeatherInstitute_2F_Movement_PlayerReturnToPosition:
	slide_down
	walk_in_place_faster_left
	step_end

Route119_WeatherInstitute_2F_Movement_ScientistApproachPlayer:
	walk_right
	walk_right
	walk_right
	step_end

Route119_WeatherInstitute_2F_EventScript_WeatherScientist::
	lock
	faceplayer
	goto_if_set FLAG_RECEIVED_CASTFORM, Route119_WeatherInstitute_2F_EventScript_ScientistMentionWeather
	goto Route119_WeatherInstitute_2F_EventScript_ReceiveCastform
	end

Route119_WeatherInstitute_2F_Text_Grunt2Intro:
	.string "This INSTITUTE has years of data\n"
	.string "on the LONG SLEEP. We're here to\l"
	.string "box it up and haul it out!$"

Route119_WeatherInstitute_2F_Text_Grunt2Defeat:
	.string "Power outage! Our plan's being shut\n"
	.string "off by a kid?$"

Route119_WeatherInstitute_2F_Text_Grunt2PostBattle:
	.string "If people find out sleep can't be\n"
	.string "engineered away, nobody'll work\l"
	.string "double shifts anymore. That data has\l"
	.string "to disappear!$"

Route119_WeatherInstitute_2F_Text_Grunt3Intro:
	.string "We're the DAWNWATCH! We keep the\n"
	.string "lights on in NOCTARA, day and night!$"

Route119_WeatherInstitute_2F_Text_Grunt3Defeat:
	.string "You switched me off!$"

Route119_WeatherInstitute_2F_Text_Grunt3PostBattle:
	.string "You have no idea what the\n"
	.string "DAWNWATCH is building! Rest is\l"
	.string "wasted life, kid!$"

Route119_WeatherInstitute_2F_Text_Grunt5Intro:
	.string "Don't tell me you're after DR.\n"
	.string "SORREL's research, too?\p"
	.string "No way! We clocked in here first!$"

Route119_WeatherInstitute_2F_Text_Grunt5Defeat:
	.string "Oh, will you look at my POKéMON?\n"
	.string "Totally drained…$"

Route119_WeatherInstitute_2F_Text_Grunt5PostBattle:
	.string "Humph, so what? The data's just the\n"
	.string "start…\p"
	.string "What we really want is something\n"
	.string "that will wake the whole world.\l"
	.string "Hehehe…$"

Route119_WeatherInstitute_2F_Text_ShellyIntro:
	.string "ANALYST LUX of the DAWNWATCH.\n"
	.string "You're interrupting a scheduled data\l"
	.string "transfer.\p"
	.string "Probability that a child can stop me:\n"
	.string "low. Proceeding.$"

Route119_WeatherInstitute_2F_Text_ShellyDefeat:
	.string "…Unexpected result. Recalculating.$"

Route119_WeatherInstitute_2F_Text_ShellyPostBattle:
	.string "DR. SORREL's work says sleep is\n"
	.string "vital. That conclusion is\l"
	.string "inconvenient, so it must not leave\l"
	.string "this building.\p"
	.string "The LULLABY sleepwalk about, and\n"
	.string "now there's you. Two variables I\l"
	.string "didn't account for.$"

Route119_WeatherInstitute_2F_Text_TeamMagmaJustPassedBy:
	.string "ANALYST LUX! We've got a\n"
	.string "situation!\p"
	.string "A whole procession of LULLABY\n"
	.string "acolytes just passed the\l"
	.string "INSTITUTE, singing.\p"
	.string "They're headed for DUSK MEMORIAL!$"

Route119_WeatherInstitute_2F_Text_WeHaveToHurryToMtPyre:
	.string "The LULLABY? Then they're after the\n"
	.string "treasures on DUSK MEMORIAL.\p"
	.string "Abort the transfer. All crews to DUSK\n"
	.string "MEMORIAL. The DIRECTOR wants the DAWN\l"
	.string "EMBER before they can touch it.$"

Route119_WeatherInstitute_2F_Text_ThanksPleaseTakePokemon:
	.string "DR. SORREL: Thank you! I'm SORREL,\n"
	.string "the head of research here. You\l"
	.string "saved ten years of work.\p"
	.string "Ten years ago, the LONG SLEEP\n"
	.string "swept across NOCTARA. Hundreds of\l"
	.string "people fell asleep and never woke.\p"
	.string "A small hospice order cared for the\n"
	.string "sleepers. They became the LULLABY,\l"
	.string "and now they believe sleep forever is\l"
	.string "a mercy.\p"
	.string "The power company worked around\n"
	.string "the clock to keep the hospitals\l"
	.string "running. They became the\l"
	.string "DAWNWATCH, and now they think\l"
	.string "rest is weakness.\p"
	.string "Both started out doing good. My\n"
	.string "research is trying to find a real\l"
	.string "cure.\p"
	.string "It might be an odd way of thanking\n"
	.string "you, but please take this POKéMON.$"

@ Unused
Route119_WeatherInstitute_2F_Text_NoRoomForPokemon:
	.string "Hm? You don't seem to have any room\n"
	.string "for this POKéMON.$"

Route119_WeatherInstitute_2F_Text_PlayerReceivedCastform:
	.string "{PLAYER} received CASTFORM!$"

Route119_WeatherInstitute_2F_Text_PokemonChangesWithWeather:
	.string "That POKéMON changes shape according\n"
	.string "to the weather conditions.\p"
	.string "Our patients love watching it change\n"
	.string "with the sun and the rain. We keep a\l"
	.string "few here to cheer up the ward.\p"
	.string "Go ahead and take it.$"

Route119_WeatherInstitute_2F_Text_ChangingWeatherRidiculous:
	.string "I've been researching sleep for many\n"
	.string "years. Thinking people can get rid of\l"
	.string "it, or make it last forever, is\l"
	.string "ridiculous.\p"
	.string "We need sleep, and we need to wake.\n"
	.string "Both of them.$"

Route119_WeatherInstitute_2F_Text_SorrelMegaRing:
	.string "I see my parcel found you through\n"
	.string "WALLY's family. That MEGA RING\l"
	.string "suits you!$"

Route119_WeatherInstitute_2F_Text_GroudonWeather:
	.string "I chart how people sleep all over\n"
	.string "the NOCTARA region.\p"
	.string "Right now, nobody in {STR_VAR_1}\n"
	.string "can sleep. The nights there are hot\l"
	.string "and strangely bright.\p"
	.string "Could that mean, somewhere near\n"
	.string "{STR_VAR_1}…$"

Route119_WeatherInstitute_2F_Text_KyogreWeather:
	.string "I chart how people sleep all over\n"
	.string "the NOCTARA region.\p"
	.string "Right now, everyone in {STR_VAR_1}\n"
	.string "keeps dozing off in the rain, all\l"
	.string "dreaming the same dream.\p"
	.string "Could that mean, somewhere near\n"
	.string "{STR_VAR_1}…$"

Route119_WeatherInstitute_2F_Text_NoAbnormalWeather:
	.string "Strange sleep is no longer being\n"
	.string "reported anywhere in NOCTARA.\p"
	.string "A good night's rest and a bright\n"
	.string "morning. That's a blessing, really.$"

@ Pokémon Dreamwake: DR. SORREL tracks woken sleepers, plays the finale when all
@ sleepers are settled, points you to the Long Sleep ward and counts your dream echoes.
Route119_WeatherInstitute_2F_EventScript_SorrelDreamwake::
	goto_if_unset FLAG_DEFEATED_RAYQUAZA, Route119_WeatherInstitute_2F_EventScript_SorrelAfterSleepers
	goto_if_set FLAG_SLEEPERS_FINALE_DONE, Route119_WeatherInstitute_2F_EventScript_SorrelPostFinale
	goto_if_ge VAR_SLEEPERS_AWAKE, DREAM_SLEEPERS_TOTAL, Route119_WeatherInstitute_2F_EventScript_SorrelFinale
	call Route119_WeatherInstitute_2F_EventScript_SorrelSleeperCount
Route119_WeatherInstitute_2F_EventScript_SorrelAfterSleepers::
	call_if_set FLAG_SLEEPER_KEEPER_SETTLED, Route119_WeatherInstitute_2F_EventScript_SorrelCapstone
	goto_if_unset FLAG_RECEIVED_LUCID_LENS, Route119_WeatherInstitute_2F_EventScript_SorrelReturn
	goto_if_unset FLAG_CAUGHT_WARD_BANDWISP, Route119_WeatherInstitute_2F_EventScript_SorrelWardHint
	goto_if_set FLAG_RECEIVED_DREAM_ECHO_REWARD, Route119_WeatherInstitute_2F_EventScript_SorrelReturn
	specialvar VAR_RESULT, CountDreamEchoes
	goto_if_eq VAR_RESULT, 20, Route119_WeatherInstitute_2F_EventScript_SorrelEchoReward
	buffernumberstring STR_VAR_1, VAR_RESULT
	msgbox Route119_WeatherInstitute_2F_Text_SorrelEchoCount, MSGBOX_DEFAULT
	release
	end

Route119_WeatherInstitute_2F_EventScript_SorrelFinale::
	msgbox Route119_WeatherInstitute_2F_Text_SorrelFinale, MSGBOX_DEFAULT
	setflag FLAG_SLEEPERS_FINALE_DONE
	goto Route119_WeatherInstitute_2F_EventScript_SorrelOfferDreamEgg

Route119_WeatherInstitute_2F_EventScript_SorrelPostFinale::
	goto_if_unset FLAG_RECEIVED_DREAM_FORM_EGG, Route119_WeatherInstitute_2F_EventScript_SorrelOfferDreamEgg
	msgbox Route119_WeatherInstitute_2F_Text_SorrelAfterFinale, MSGBOX_DEFAULT
	goto Route119_WeatherInstitute_2F_EventScript_SorrelAfterSleepers

Route119_WeatherInstitute_2F_EventScript_SorrelOfferDreamEgg::
	setvar VAR_0x8005, 0
	setvar VAR_0x8004, DREAM_FORM_LINE_SLAKOTH
	callnative DreamRealm_HasCaughtDreamLine
	call_if_eq VAR_RESULT, TRUE, Route119_WeatherInstitute_2F_EventScript_PushSlakoth
	setvar VAR_0x8004, DREAM_FORM_LINE_WHISMUR
	callnative DreamRealm_HasCaughtDreamLine
	call_if_eq VAR_RESULT, TRUE, Route119_WeatherInstitute_2F_EventScript_PushWhismur
	setvar VAR_0x8004, DREAM_FORM_LINE_BALTOY
	callnative DreamRealm_HasCaughtDreamLine
	call_if_eq VAR_RESULT, TRUE, Route119_WeatherInstitute_2F_EventScript_PushBaltoy
	setvar VAR_0x8004, DREAM_FORM_LINE_CHINGLING
	callnative DreamRealm_HasCaughtDreamLine
	call_if_eq VAR_RESULT, TRUE, Route119_WeatherInstitute_2F_EventScript_PushChingling
	setvar VAR_0x8004, DREAM_FORM_LINE_MUNCHLAX
	callnative DreamRealm_HasCaughtDreamLine
	call_if_eq VAR_RESULT, TRUE, Route119_WeatherInstitute_2F_EventScript_PushMunchlax
	goto_if_eq VAR_0x8005, 0, Route119_WeatherInstitute_2F_EventScript_NoDreamLinesCaught
	dynmultipush Route119_WeatherInstitute_2F_Text_EggMaybeLater, DREAM_FORM_LINE_COUNT
	msgbox Route119_WeatherInstitute_2F_Text_SorrelPickDreamEgg, MSGBOX_DEFAULT
	dynmultistack 0, 0, FALSE, 6, FALSE, 0, DYN_MULTICHOICE_CB_NONE
	switch VAR_RESULT
	case DREAM_FORM_LINE_SLAKOTH, Route119_WeatherInstitute_2F_EventScript_GiveSlakothEgg
	case DREAM_FORM_LINE_WHISMUR, Route119_WeatherInstitute_2F_EventScript_GiveWhismurEgg
	case DREAM_FORM_LINE_BALTOY, Route119_WeatherInstitute_2F_EventScript_GiveBaltoyEgg
	case DREAM_FORM_LINE_CHINGLING, Route119_WeatherInstitute_2F_EventScript_GiveChinglingEgg
	case DREAM_FORM_LINE_MUNCHLAX, Route119_WeatherInstitute_2F_EventScript_GiveMunchlaxEgg
	goto Route119_WeatherInstitute_2F_EventScript_DeclineDreamEgg

Route119_WeatherInstitute_2F_EventScript_PushSlakoth::
	dynmultipush Route119_WeatherInstitute_2F_Text_EggSlakoth, DREAM_FORM_LINE_SLAKOTH
	addvar VAR_0x8005, 1
	return

Route119_WeatherInstitute_2F_EventScript_PushWhismur::
	dynmultipush Route119_WeatherInstitute_2F_Text_EggWhismur, DREAM_FORM_LINE_WHISMUR
	addvar VAR_0x8005, 1
	return

Route119_WeatherInstitute_2F_EventScript_PushBaltoy::
	dynmultipush Route119_WeatherInstitute_2F_Text_EggBaltoy, DREAM_FORM_LINE_BALTOY
	addvar VAR_0x8005, 1
	return

Route119_WeatherInstitute_2F_EventScript_PushChingling::
	dynmultipush Route119_WeatherInstitute_2F_Text_EggChingling, DREAM_FORM_LINE_CHINGLING
	addvar VAR_0x8005, 1
	return

Route119_WeatherInstitute_2F_EventScript_PushMunchlax::
	dynmultipush Route119_WeatherInstitute_2F_Text_EggMunchlax, DREAM_FORM_LINE_MUNCHLAX
	addvar VAR_0x8005, 1
	return

Route119_WeatherInstitute_2F_EventScript_GiveSlakothEgg::
	setvar VAR_0x8004, SPECIES_SLAKOTH_DREAM
	goto Route119_WeatherInstitute_2F_EventScript_GiveDreamEgg

Route119_WeatherInstitute_2F_EventScript_GiveWhismurEgg::
	setvar VAR_0x8004, SPECIES_WHISMUR_DREAM
	goto Route119_WeatherInstitute_2F_EventScript_GiveDreamEgg

Route119_WeatherInstitute_2F_EventScript_GiveBaltoyEgg::
	setvar VAR_0x8004, SPECIES_BALTOY_DREAM
	goto Route119_WeatherInstitute_2F_EventScript_GiveDreamEgg

Route119_WeatherInstitute_2F_EventScript_GiveChinglingEgg::
	setvar VAR_0x8004, SPECIES_CHINGLING_DREAM
	goto Route119_WeatherInstitute_2F_EventScript_GiveDreamEgg

Route119_WeatherInstitute_2F_EventScript_GiveMunchlaxEgg::
	setvar VAR_0x8004, SPECIES_MUNCHLAX_DREAM
	goto Route119_WeatherInstitute_2F_EventScript_GiveDreamEgg

Route119_WeatherInstitute_2F_EventScript_GiveDreamEgg::
	getpartysize
	goto_if_eq VAR_RESULT, PARTY_SIZE, Route119_WeatherInstitute_2F_EventScript_NoRoomForDreamEgg
	setflag FLAG_RECEIVED_DREAM_FORM_EGG
	playfanfare MUS_OBTAIN_ITEM
	message Route119_WeatherInstitute_2F_Text_ReceivedDreamEgg
	waitfanfare
	giveegg VAR_0x8004
	msgbox Route119_WeatherInstitute_2F_Text_SorrelEggGiven, MSGBOX_DEFAULT
	release
	end

Route119_WeatherInstitute_2F_EventScript_NoRoomForDreamEgg::
	msgbox Route119_WeatherInstitute_2F_Text_SorrelNoRoomForEgg, MSGBOX_DEFAULT
	release
	end

Route119_WeatherInstitute_2F_EventScript_NoDreamLinesCaught::
	msgbox Route119_WeatherInstitute_2F_Text_SorrelNoDreamLinesCaught, MSGBOX_DEFAULT
	release
	end

Route119_WeatherInstitute_2F_EventScript_DeclineDreamEgg::
	msgbox Route119_WeatherInstitute_2F_Text_SorrelDeclineEgg, MSGBOX_DEFAULT
	release
	end

Route119_WeatherInstitute_2F_EventScript_SorrelWardHint::
	msgbox Route119_WeatherInstitute_2F_Text_SorrelWardHint, MSGBOX_DEFAULT
	release
	end

Route119_WeatherInstitute_2F_EventScript_SorrelEchoReward::
	msgbox Route119_WeatherInstitute_2F_Text_SorrelAllEchoes, MSGBOX_DEFAULT
	giveitem ITEM_ABILITY_PATCH
	goto_if_eq VAR_RESULT, FALSE, Common_EventScript_ShowBagIsFull
	setflag FLAG_RECEIVED_DREAM_ECHO_REWARD
	msgbox Route119_WeatherInstitute_2F_Text_SorrelEchoThanks, MSGBOX_DEFAULT
	release
	end

Route119_WeatherInstitute_2F_EventScript_SorrelSleeperCount::
	buffernumberstring STR_VAR_1, VAR_SLEEPERS_AWAKE
	buffernumberstring STR_VAR_2, DREAM_SLEEPERS_TOTAL
	msgbox Route119_WeatherInstitute_2F_Text_SorrelSleeperCount, MSGBOX_DEFAULT
	call_if_eq VAR_SLEEPERS_AWAKE, DREAM_SLEEPERS_BEFORE_WILLA, Route119_WeatherInstitute_2F_EventScript_SorrelHintWilla
	return

Route119_WeatherInstitute_2F_EventScript_SorrelHintWilla::
	msgbox Route119_WeatherInstitute_2F_Text_SorrelHintWilla, MSGBOX_DEFAULT
	return

Route119_WeatherInstitute_2F_EventScript_SorrelCapstone::
	msgbox Route119_WeatherInstitute_2F_Text_SorrelCapstone, MSGBOX_DEFAULT
	return

Route119_WeatherInstitute_2F_EventScript_SorrelReturn:
	return

Route119_WeatherInstitute_2F_Text_SorrelSleeperCount:
	.string "DR. SORREL: The LONG SLEEP is\n"
	.string "lifting, one dreamer at a time.\p"
	.string "Sleepers settled so far: {STR_VAR_1}\n"
	.string "of {STR_VAR_2}. Please keep helping\l"
	.string "them find peace!$"

Route119_WeatherInstitute_2F_Text_SorrelHintWilla:
	.string "DR. SORREL: Only WILLA at LETHE's\n"
	.string "clinic remains!\p"
	.string "Now that the other sleepers are\n"
	.string "settled, her dream should finally\l"
	.string "open to your LUCID LENS tonight.$"

Route119_WeatherInstitute_2F_Text_SorrelFinale:
	.string "DR. SORREL: {PLAYER}… you did it!\n"
	.string "Every single sleeper in NOCTARA has\l"
	.string "woken up, or found peace at last.\p"
	.string "Even WILLA is back with her mother\n"
	.string "after ten long years!\p"
	.string "Today, we're closing the LONG SLEEP\n"
	.string "ward downstairs--for good.\p"
	.string "It's reopening as a normal hospital\n"
	.string "wing, where people come to heal and\l"
	.string "go home to their families.\p"
	.string "Some of the woken patients even\n"
	.string "stopped by the first floor to\l"
	.string "celebrate! Go say hello.\p"
	.string "Before you go, I saved one last\n"
	.string "thank-you from my research.$"

Route119_WeatherInstitute_2F_Text_SorrelAfterFinale:
	.string "DR. SORREL: The ward downstairs is\n"
	.string "now a normal hospital wing.\p"
	.string "Ten years of research, and all it\n"
	.string "needed was a TRAINER who knew how\l"
	.string "to walk people home.$"

Route119_WeatherInstitute_2F_Text_SorrelPickDreamEgg:
	.string "DR. SORREL: I found a rare DREAM\n"
	.string "FORM EGG in the wake of the rifts.\p"
	.string "Which caught line would you like\n"
	.string "a DREAM FORM EGG from?$"

Route119_WeatherInstitute_2F_Text_EggSlakoth:
	.string "SLAKOTH (Dream)$"

Route119_WeatherInstitute_2F_Text_EggWhismur:
	.string "WHISMUR (Dream)$"

Route119_WeatherInstitute_2F_Text_EggBaltoy:
	.string "BALTOY (Dream)$"

Route119_WeatherInstitute_2F_Text_EggChingling:
	.string "CHINGLING (Dream)$"

Route119_WeatherInstitute_2F_Text_EggMunchlax:
	.string "MUNCHLAX (Dream)$"

Route119_WeatherInstitute_2F_Text_EggMaybeLater:
	.string "Maybe later$"

Route119_WeatherInstitute_2F_Text_ReceivedDreamEgg:
	.string "{PLAYER} received the DREAM FORM\n"
	.string "EGG from DR. SORREL!$"

Route119_WeatherInstitute_2F_Text_SorrelEggGiven:
	.string "DR. SORREL: Take good care of that\n"
	.string "EGG! It carries a gentle piece of\l"
	.string "the DREAM REALM into the waking\l"
	.string "world.$"

Route119_WeatherInstitute_2F_Text_SorrelNoRoomForEgg:
	.string "DR. SORREL: Oh, your party is full!\n"
	.string "Make room for one POKéMON and come\l"
	.string "back for your DREAM FORM EGG.$"

Route119_WeatherInstitute_2F_Text_SorrelNoDreamLinesCaught:
	.string "DR. SORREL: I'd love to give you a\n"
	.string "DREAM FORM EGG from a line you've\l"
	.string "caught: SLAKOTH, WHISMUR, BALTOY,\l"
	.string "CHINGLING, or MUNCHLAX.\p"
	.string "Catch any of them and come back--\n"
	.string "I'll keep the EGG safe for you!$"

Route119_WeatherInstitute_2F_Text_SorrelDeclineEgg:
	.string "DR. SORREL: Take your time! Come\n"
	.string "back whenever you're ready to pick\l"
	.string "your DREAM FORM EGG.$"

Route119_WeatherInstitute_2F_Text_SorrelCapstone:
	.string "DR. SORREL: When the KEEPER gave you\n"
	.string "that stone, the last GNOMON SHARD\l"
	.string "split right in two.\p"
	.string "My team set the other half into the\n"
	.string "DREAM PYRAMID's capstone as a lucid\l"
	.string "anchor.\p"
	.string "That's why your LUCID LENS lights\n"
	.string "its dark floors… and why the KEEPER\l"
	.string "echoes at the peak.$"

Route119_WeatherInstitute_2F_Text_SorrelWardHint:
	.string "DR. SORREL: That LUCID LENS…\n"
	.string "MERIDIAN made it for my research!\p"
	.string "The LONG SLEEP ward is on the first\n"
	.string "floor. Every patient's chart notes\l"
	.string "the same dream: a nurse with a\l"
	.string "lantern who tucks them in at night.\p"
	.string "Would you look at the beds at night\n"
	.string "with the lens? I'd love to know\l"
	.string "what they're dreaming.$"

Route119_WeatherInstitute_2F_Text_SorrelEchoCount:
	.string "DR. SORREL: Dream echoes are left\n"
	.string "wherever a sleeper's dream once\l"
	.string "wandered. There are 20 across\l"
	.string "NOCTARA.\p"
	.string "You've found {STR_VAR_1} so far.\n"
	.string "Please bring me every one!$"

Route119_WeatherInstitute_2F_Text_SorrelAllEchoes:
	.string "DR. SORREL: All 20 dream echoes!\p"
	.string "They all share one thing. Every\n"
	.string "sleeper dreams of the sky turning,\l"
	.string "day into night and back again.\p"
	.string "I think the LONG SLEEP is tied to\n"
	.string "the day-night cycle itself.\p"
	.string "Please take this. It's the least I\n"
	.string "can do.$"

Route119_WeatherInstitute_2F_Text_SorrelEchoThanks:
	.string "DR. SORREL: It changes a POKéMON's\n"
	.string "ability to its rarest one. Use it\l"
	.string "well!$"

