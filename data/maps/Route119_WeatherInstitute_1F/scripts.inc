Route119_WeatherInstitute_1F_MapScripts::
	map_script MAP_SCRIPT_ON_TRANSITION, Route119_WeatherInstitute_1F_OnTransition
	.byte 0

Route119_WeatherInstitute_1F_OnTransition:
	call_if_eq VAR_WEATHER_INSTITUTE_STATE, 0, Route119_WeatherInstitute_1F_EventScript_SetLittleBoyPos
	call_if_unset FLAG_SLEEPER_WREN_AWAKE, Route119_WeatherInstitute_1F_EventScript_HideAwakePatients
	call_if_unset FLAG_SLEEPERS_FINALE_DONE, Route119_WeatherInstitute_1F_EventScript_HideFinaleGuests
	call_if_unset FLAG_SLEEPER_MIRA_AWAKE, Route119_WeatherInstitute_1F_EventScript_HideFinaleMira
	end

Route119_WeatherInstitute_1F_EventScript_HideAwakePatients::
	setflag FLAG_TEMP_13
	return

Route119_WeatherInstitute_1F_EventScript_HideFinaleGuests::
	setflag FLAG_TEMP_14
	setflag FLAG_TEMP_15
	return

Route119_WeatherInstitute_1F_EventScript_HideFinaleMira::
	setflag FLAG_TEMP_15
	return

Route119_WeatherInstitute_1F_EventScript_SetLittleBoyPos::
	setobjectxyperm LOCALID_WEATHER_INSTITUTE_LITTLE_BOY, 0, 5
	setobjectmovementtype LOCALID_WEATHER_INSTITUTE_LITTLE_BOY, MOVEMENT_TYPE_FACE_RIGHT
	return

Route119_WeatherInstitute_1F_EventScript_LittleBoy::
	lock
	faceplayer
	special GetPlayerBigGuyGirlString
	goto_if_eq VAR_WEATHER_INSTITUTE_STATE, 0, Route119_WeatherInstitute_1F_EventScript_LittleBoyTeamAquaHere
	msgbox Route119_WeatherInstitute_1F_Text_WowYoureStrong, MSGBOX_DEFAULT
	release
	end

Route119_WeatherInstitute_1F_EventScript_LittleBoyTeamAquaHere::
	msgbox Route119_WeatherInstitute_1F_Text_EveryoneWentUpstairs, MSGBOX_DEFAULT
	release
	end

Route119_WeatherInstitute_1F_EventScript_InstituteWorker1::
	lock
	faceplayer
	goto_if_unset FLAG_SYS_GAME_CLEAR, Route119_WeatherInstitute_1F_EventScript_StudyingRain
	setvar VAR_0x8004, 0
	call_if_set FLAG_DEFEATED_KYOGRE, Route119_WeatherInstitute_1F_EventScript_LegendaryDefeated
	call_if_set FLAG_DEFEATED_GROUDON, Route119_WeatherInstitute_1F_EventScript_LegendaryDefeated
	goto_if_eq VAR_0x8004, 2, Route119_WeatherInstitute_1F_EventScript_StudyingRain  @ Both defeated
	msgbox Route119_WeatherInstitute_1F_Text_NoticingAbnormalWeather, MSGBOX_DEFAULT
	release
	end

Route119_WeatherInstitute_1F_EventScript_LegendaryDefeated::
	addvar VAR_0x8004, 1
	return

Route119_WeatherInstitute_1F_EventScript_StudyingRain::
	msgbox Route119_WeatherInstitute_1F_Text_ProfStudyingRain, MSGBOX_DEFAULT
	release
	end

@ Pokémon Dreamwake: this researcher only appears once the institute is saved.
Route119_WeatherInstitute_1F_EventScript_InstituteWorker2::
	lock
	faceplayer
	goto_if_set FLAG_RECEIVED_INSTITUTE_SUNDIAL_KIT, Route119_WeatherInstitute_1F_EventScript_InstituteWorker2After
	msgbox Route119_WeatherInstitute_1F_Text_SundialKitIntro, MSGBOX_DEFAULT
	checkitem ITEM_TM_SOLAR_SURGE
	goto_if_eq VAR_RESULT, TRUE, Route119_WeatherInstitute_1F_EventScript_InstituteWorker2Sundial
	giveitem ITEM_TM_SOLAR_SURGE
	goto_if_eq VAR_RESULT, FALSE, Common_EventScript_ShowBagIsFull
Route119_WeatherInstitute_1F_EventScript_InstituteWorker2Sundial::
	giveitem ITEM_POCKET_SUNDIAL
	goto_if_eq VAR_RESULT, FALSE, Common_EventScript_ShowBagIsFull
	setflag FLAG_RECEIVED_INSTITUTE_SUNDIAL_KIT
	msgbox Route119_WeatherInstitute_1F_Text_SundialKitAfter, MSGBOX_DEFAULT
	release
	end

Route119_WeatherInstitute_1F_EventScript_InstituteWorker2After::
	msgbox Route119_WeatherInstitute_1F_Text_WhatWereAquasUpTo, MSGBOX_DEFAULT
	release
	end

Route119_WeatherInstitute_1F_EventScript_Bed::
	lockall
	setvar VAR_0x8005, 1
	call Route119_WeatherInstitute_1F_EventScript_TryWardEcho
	msgbox Route119_WeatherInstitute_1F_Text_TakeRestInBed, MSGBOX_DEFAULT
	closemessage
	call Common_EventScript_OutOfCenterPartyHeal
	releaseall
	end

Route119_WeatherInstitute_1F_EventScript_Grunt1::
	trainerbattle_single TRAINER_GRUNT_WEATHER_INST_1, Route119_WeatherInstitute_1F_Text_Grunt1Intro, Route119_WeatherInstitute_1F_Text_Grunt1Defeat
	msgbox Route119_WeatherInstitute_1F_Text_Grunt1PostBattle, MSGBOX_AUTOCLOSE
	end

Route119_WeatherInstitute_1F_EventScript_Grunt4::
	trainerbattle_single TRAINER_GRUNT_WEATHER_INST_4, Route119_WeatherInstitute_1F_Text_Grunt4Intro, Route119_WeatherInstitute_1F_Text_Grunt4Defeat
	msgbox Route119_WeatherInstitute_1F_Text_Grunt4PostBattle, MSGBOX_AUTOCLOSE
	end

Route119_WeatherInstitute_1F_Text_Grunt1Intro:
	.string "DIRECTOR DAWSON wants the sleep\n"
	.string "research they've got going here.\l"
	.string "ANALYST LUX is upstairs collecting\l"
	.string "it now.\p"
	.string "Clock out, kid! You're not on this\n"
	.string "shift!$"

Route119_WeatherInstitute_1F_Text_Grunt1Defeat:
	.string "Blown fuse… Tripped by a kid…$"

Route119_WeatherInstitute_1F_Text_Grunt1PostBattle:
	.string "The DIRECTOR never sleeps. He's\n"
	.string "always three steps ahead.\p"
	.string "I'm just a lineman, though. I do what\n"
	.string "the work order says.$"

Route119_WeatherInstitute_1F_Text_Grunt4Intro:
	.string "Huh? Who scheduled a kid on this\n"
	.string "shift?$"

Route119_WeatherInstitute_1F_Text_Grunt4Defeat:
	.string "Huh? I lost?! I need more coffee!$"

Route119_WeatherInstitute_1F_Text_Grunt4PostBattle:
	.string "Oh, no… The DIRECTOR's going to\n"
	.string "write me up…\p"
	.string "Ugh, that bed looks so comfy. No! A\n"
	.string "DAWNWATCH lineman never naps!$"

Route119_WeatherInstitute_1F_Text_EveryoneWentUpstairs:
	.string "While I was sleeping, everyone went\n"
	.string "upstairs!$"

Route119_WeatherInstitute_1F_Text_WowYoureStrong:
	.string "Wow, you're really strong!\p"
	.string "I wish I could be a POKéMON TRAINER\n"
	.string "like you!$"

Route119_WeatherInstitute_1F_Text_ProfStudyingRain:
	.string "DR. SORREL loves a good nap.\n"
	.string "That's a fact.\p"
	.string "But if people never wake up, their\n"
	.string "families suffer. That's another fact.\p"
	.string "And thus, DR. SORREL is studying\n"
	.string "how sleep can heal instead of trap.$"

Route119_WeatherInstitute_1F_Text_NoticingAbnormalWeather:
	.string "On the 2nd floor of the INSTITUTE,\n"
	.string "we chart how people sleep all over\l"
	.string "the NOCTARA region.\p"
	.string "Lately we've had odd reports. Whole\n"
	.string "towns share one deep dream, or lie\l"
	.string "awake all night under a hot glow…$"

Route119_WeatherInstitute_1F_Text_WhatWereAquasUpTo:
	.string "Hello! We've been saved by your\n"
	.string "actions!\p"
	.string "What I don't understand is why the\n"
	.string "DAWNWATCH would want our sleep\l"
	.string "research. They're a power company!$"

Route119_WeatherInstitute_1F_Text_TakeRestInBed:
	.string "There's a bed…\n"
	.string "Let's take a rest.$"

@ Pokémon Dreamwake: the Long Sleep ward side quest.
@ After the second starter rescue, come back at night with the LUCID LENS.
@ Each bed shows a dream echo; after all three, Bandwisp drifts out and can be caught.
Route119_WeatherInstitute_1F_EventScript_WardBed2::
	lockall
	goto_if_set FLAG_SLEEPER_WREN_AWAKE, Route119_WeatherInstitute_1F_EventScript_BedPatientAwake
	setvar VAR_0x8005, 2
	call Route119_WeatherInstitute_1F_EventScript_TryWardEcho
	msgbox Route119_WeatherInstitute_1F_Text_PatientSleeping, MSGBOX_DEFAULT
	releaseall
	end

Route119_WeatherInstitute_1F_EventScript_WardBed3::
	lockall
	goto_if_set FLAG_SLEEPER_WREN_AWAKE, Route119_WeatherInstitute_1F_EventScript_BedPatientAwake
	setvar VAR_0x8005, 3
	call Route119_WeatherInstitute_1F_EventScript_TryWardEcho
	msgbox Route119_WeatherInstitute_1F_Text_PatientSleeping, MSGBOX_DEFAULT
	releaseall
	end

Route119_WeatherInstitute_1F_EventScript_BedPatientAwake::
	msgbox Route119_WeatherInstitute_1F_Text_BedMadeUp, MSGBOX_DEFAULT
	releaseall
	end

Route119_WeatherInstitute_1F_EventScript_Wren::
	lock
	faceplayer
	goto_if_set FLAG_RECEIVED_WREN_MAX_REVIVES, Route119_WeatherInstitute_1F_EventScript_WrenAfter
	msgbox Route119_WeatherInstitute_1F_Text_WrenAwake, MSGBOX_DEFAULT
	giveitem ITEM_MAX_REVIVE, 3
	goto_if_eq VAR_RESULT, FALSE, Common_EventScript_ShowBagIsFull
	setflag FLAG_RECEIVED_WREN_MAX_REVIVES
	msgbox Route119_WeatherInstitute_1F_Text_WrenAfter, MSGBOX_DEFAULT
	release
	end

Route119_WeatherInstitute_1F_EventScript_WrenAfter::
	goto_if_set FLAG_SLEEPERS_FINALE_DONE, Route119_WeatherInstitute_1F_EventScript_WrenFinale
	msgbox Route119_WeatherInstitute_1F_Text_WrenAfter, MSGBOX_DEFAULT
	release
	end

Route119_WeatherInstitute_1F_EventScript_WrenFinale::
	msgbox Route119_WeatherInstitute_1F_Text_WrenFinale, MSGBOX_DEFAULT
	release
	end

Route119_WeatherInstitute_1F_EventScript_Patient1::
	lock
	faceplayer
	goto_if_set FLAG_SLEEPERS_FINALE_DONE, Route119_WeatherInstitute_1F_EventScript_Patient1Finale
	msgbox Route119_WeatherInstitute_1F_Text_Patient1Awake, MSGBOX_DEFAULT
	release
	end

Route119_WeatherInstitute_1F_EventScript_Patient1Finale::
	msgbox Route119_WeatherInstitute_1F_Text_Patient1Finale, MSGBOX_DEFAULT
	release
	end

Route119_WeatherInstitute_1F_EventScript_Patient2::
	lock
	faceplayer
	goto_if_set FLAG_SLEEPERS_FINALE_DONE, Route119_WeatherInstitute_1F_EventScript_Patient2Finale
	msgbox Route119_WeatherInstitute_1F_Text_Patient2Awake, MSGBOX_DEFAULT
	release
	end

Route119_WeatherInstitute_1F_EventScript_Patient2Finale::
	msgbox Route119_WeatherInstitute_1F_Text_Patient2Finale, MSGBOX_DEFAULT
	release
	end

Route119_WeatherInstitute_1F_EventScript_FinaleFern::
	msgbox Route119_WeatherInstitute_1F_Text_FinaleFern, MSGBOX_NPC
	end

Route119_WeatherInstitute_1F_EventScript_FinaleWilla::
	msgbox Route119_WeatherInstitute_1F_Text_FinaleWilla, MSGBOX_NPC
	end

Route119_WeatherInstitute_1F_EventScript_FinaleMira::
	msgbox Route119_WeatherInstitute_1F_Text_FinaleMira, MSGBOX_NPC
	end

@ Returns if the ward quest isn't active; otherwise shows the echo for bed VAR_0x8005 and ends the script.
Route119_WeatherInstitute_1F_EventScript_TryWardEcho::
	goto_if_set FLAG_CAUGHT_WARD_BANDWISP, Route119_WeatherInstitute_1F_EventScript_WardReturn
	goto_if_unset FLAG_RECEIVED_LUCID_LENS, Route119_WeatherInstitute_1F_EventScript_WardReturn
	goto_if_unset FLAG_RESCUED_STARTER_2, Route119_WeatherInstitute_1F_EventScript_WardReturn
	gettimeofday
	goto_if_ne VAR_0x8000, 3, Route119_WeatherInstitute_1F_EventScript_WardReturn  @ TIME_NIGHT
	switch VAR_0x8005
	case 1, Route119_WeatherInstitute_1F_EventScript_WardEcho1
	case 2, Route119_WeatherInstitute_1F_EventScript_WardEcho2
	case 3, Route119_WeatherInstitute_1F_EventScript_WardEcho3
Route119_WeatherInstitute_1F_EventScript_WardReturn:
	return

Route119_WeatherInstitute_1F_EventScript_WardEcho1::
	goto_if_set FLAG_WARD_ECHO_1, Route119_WeatherInstitute_1F_EventScript_WardEchoFaded
	msgbox Route119_WeatherInstitute_1F_Text_WardEcho1, MSGBOX_DEFAULT
	setflag FLAG_WARD_ECHO_1
	goto Route119_WeatherInstitute_1F_EventScript_TryWardBandwisp

Route119_WeatherInstitute_1F_EventScript_WardEcho2::
	goto_if_set FLAG_WARD_ECHO_2, Route119_WeatherInstitute_1F_EventScript_WardEchoFaded
	msgbox Route119_WeatherInstitute_1F_Text_WardEcho2, MSGBOX_DEFAULT
	setflag FLAG_WARD_ECHO_2
	goto Route119_WeatherInstitute_1F_EventScript_TryWardBandwisp

Route119_WeatherInstitute_1F_EventScript_WardEcho3::
	goto_if_set FLAG_WARD_ECHO_3, Route119_WeatherInstitute_1F_EventScript_WardEchoFaded
	msgbox Route119_WeatherInstitute_1F_Text_WardEcho3, MSGBOX_DEFAULT
	setflag FLAG_WARD_ECHO_3
	goto Route119_WeatherInstitute_1F_EventScript_TryWardBandwisp

Route119_WeatherInstitute_1F_EventScript_WardEchoFaded::
	msgbox Route119_WeatherInstitute_1F_Text_WardEchoFaded, MSGBOX_DEFAULT
	goto Route119_WeatherInstitute_1F_EventScript_TryWardBandwisp

Route119_WeatherInstitute_1F_EventScript_TryWardBandwisp::
	goto_if_unset FLAG_WARD_ECHO_1, Route119_WeatherInstitute_1F_EventScript_WardWaitForMore
	goto_if_unset FLAG_WARD_ECHO_2, Route119_WeatherInstitute_1F_EventScript_WardWaitForMore
	goto_if_unset FLAG_WARD_ECHO_3, Route119_WeatherInstitute_1F_EventScript_WardWaitForMore
	msgbox Route119_WeatherInstitute_1F_Text_BandwispAppears, MSGBOX_DEFAULT
	playmoncry SPECIES_BANDWISP, CRY_MODE_ENCOUNTER
	waitmoncry
	setwildbattle SPECIES_BANDWISP, 30
	dowildbattle
	specialvar VAR_RESULT, GetBattleOutcome
	goto_if_eq VAR_RESULT, B_OUTCOME_CAUGHT, Route119_WeatherInstitute_1F_EventScript_WardBandwispCaught
	msgbox Route119_WeatherInstitute_1F_Text_BandwispDriftedBack, MSGBOX_DEFAULT
	releaseall
	end

Route119_WeatherInstitute_1F_EventScript_WardBandwispCaught::
	setflag FLAG_CAUGHT_WARD_BANDWISP
	msgbox Route119_WeatherInstitute_1F_Text_PatientsSleepEasier, MSGBOX_DEFAULT
	releaseall
	end

Route119_WeatherInstitute_1F_EventScript_WardWaitForMore::
	releaseall
	end

Route119_WeatherInstitute_1F_Text_PatientSleeping:
	.string "A LONG SLEEP patient is sleeping\n"
	.string "here. They look peaceful.$"

Route119_WeatherInstitute_1F_Text_WardEcho1:
	.string "The LUCID LENS shows a dream echo\n"
	.string "above the bed…\p"
	.string "“A nurse with a blue lantern came\n"
	.string "again tonight. She checked my\l"
	.string "pulse and hummed a little song…”$"

Route119_WeatherInstitute_1F_Text_WardEcho2:
	.string "The LUCID LENS shows a dream echo\n"
	.string "above the bed…\p"
	.string "“Her sleeves are bandages. They\n"
	.string "feel cool, like a hand on a\l"
	.string "fever…”$"

Route119_WeatherInstitute_1F_Text_WardEcho3:
	.string "The LUCID LENS shows a dream echo\n"
	.string "above the bed…\p"
	.string "“Someone else is watching us now.\n"
	.string "Nurse, who is that by my bed?”$"

Route119_WeatherInstitute_1F_Text_WardEchoFaded:
	.string "The dream echo here has faded.$"

Route119_WeatherInstitute_1F_Text_BandwispAppears:
	.string "A small blue flame flickers out\n"
	.string "of the patient's dream…\p"
	.string "It's a POKéMON wrapped in\n"
	.string "bandages!$"

Route119_WeatherInstitute_1F_Text_BandwispDriftedBack:
	.string "BANDWISP drifted back into the\n"
	.string "dream. It might come out again\l"
	.string "another night.$"

Route119_WeatherInstitute_1F_Text_PatientsSleepEasier:
	.string "The patients' breathing slows.\n"
	.string "They seem to be sleeping a little\l"
	.string "easier tonight.$"

Route119_WeatherInstitute_1F_Text_BedMadeUp:
	.string "The bed is neatly made. Its patient\n"
	.string "is wide awake and stretching!$"

Route119_WeatherInstitute_1F_Text_WrenAwake:
	.string "WREN: You really got us out! All\n"
	.string "three of us woke up at once!\p"
	.string "DR. SORREL cried when she saw us\n"
	.string "sitting up. We've been asleep for\l"
	.string "so long…\p"
	.string "The staff kept these ready for when\n"
	.string "we woke up. You need them more than\l"
	.string "I do!$"

Route119_WeatherInstitute_1F_Text_WrenAfter:
	.string "WREN: I'm still getting my sea legs\n"
	.string "back, so I'm staying by the ward\l"
	.string "a little longer.\p"
	.string "I hope that lantern nurse is resting\n"
	.string "easy now, too.$"

Route119_WeatherInstitute_1F_Text_Patient1Awake:
	.string "Ten years in a foggy hallway, and\n"
	.string "then a blue lantern led us home.\p"
	.string "Thank you for coming to get us!$"

Route119_WeatherInstitute_1F_Text_Patient2Awake:
	.string "The sunlight through these windows\n"
	.string "feels wonderful. I can't wait to\l"
	.string "see my family again!$"

Route119_WeatherInstitute_1F_Text_WrenFinale:
	.string "WREN: DR. SORREL says this ward is\n"
	.string "a normal hospital wing from today!\p"
	.string "No more LONG SLEEP. Just ordinary\n"
	.string "naps and bright mornings.$"

Route119_WeatherInstitute_1F_Text_Patient1Finale:
	.string "Everyone from the LONG SLEEP came\n"
	.string "by to see the ward reopen!\p"
	.string "It feels good to stand here awake.$"

Route119_WeatherInstitute_1F_Text_Patient2Finale:
	.string "We're all heading home soon, now\n"
	.string "that DR. SORREL gave us a clean\l"
	.string "bill of health. Thank you, {PLAYER}!$"

Route119_WeatherInstitute_1F_Text_FinaleFern:
	.string "FERN: My sister walked me all the\n"
	.string "way here from SLUMBERGLADE!\p"
	.string "I brought LUM BERRIES for everyone\n"
	.string "in the new hospital wing!$"

Route119_WeatherInstitute_1F_Text_FinaleWilla:
	.string "WILLA: Hi, {PLAYER}! Mom let me\n"
	.string "visit the INSTITUTE with everyone!\p"
	.string "Now that I'm wide awake, I'm going\n"
	.string "to battle for real at the DREAM\l"
	.string "PALACE. Come challenge me!$"

Route119_WeatherInstitute_1F_Text_FinaleMira:
	.string "MIRA: Walking down DUSK MEMORIAL to\n"
	.string "see all these bright faces…\p"
	.string "My husband would have loved today.\n"
	.string "Thank you for bringing me back.$"

Route119_WeatherInstitute_1F_Text_SundialKitIntro:
	.string "You saved our research!\n"
	.string "Please accept some of our field gear.$"

Route119_WeatherInstitute_1F_Text_SundialKitAfter:
	.string "The POCKET SUNDIAL powers up certain\n"
	.string "types by day and others by night.\p"
	.string "SOLAR SURGE hits harder in daylight.$"
