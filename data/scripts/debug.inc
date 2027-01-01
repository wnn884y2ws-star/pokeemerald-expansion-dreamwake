Debug_MessageEnd:
	waitmessage
	waitbuttonpress
	releaseall
	end

Debug_ShowFieldMessageStringVar4::
	special ShowFieldMessageStringVar4
	goto Debug_MessageEnd

Debug_CheatStart::
	setflag FLAG_SYS_POKEMON_GET
	setflag FLAG_RESCUED_BIRCH
	setflag FLAG_HIDE_ROUTE_101_BIRCH_ZIGZAGOON_BATTLE
	setflag FLAG_ADVENTURE_STARTED
	clearflag FLAG_HIDE_LITTLEROOT_TOWN_BIRCHS_LAB_BIRCH
	setflag FLAG_HIDE_ROUTE_101_BIRCH_STARTERS_BAG
	setvar VAR_BIRCH_LAB_STATE, 2
	setvar VAR_ROUTE101_STATE, 3
	givemon SPECIES_TREECKO, 20, ITEM_NONE
	givemon SPECIES_TORCHIC, 20, ITEM_NONE
	givemon SPECIES_MUDKIP, 20, ITEM_NONE
	givemon SPECIES_WAILMER, 20, ITEM_NONE, move1 = MOVE_SURF, move2 = MOVE_WATERFALL, move3 = MOVE_DIVE, move4 = MOVE_STRENGTH
	givemon SPECIES_TROPIUS, 20, ITEM_NONE, move1 = MOVE_FLY, move2 = MOVE_CUT, move3 = MOVE_ROCK_SMASH, move4 = MOVE_FLASH
	setflag FLAG_SYS_POKEDEX_GET
	special SetUnlockedPokedexFlags
	setflag FLAG_RECEIVED_POKEDEX_FROM_BIRCH
	setvar VAR_CABLE_CLUB_TUTORIAL_STATE, 2
	setflag FLAG_SYS_NATIONAL_DEX
	special EnableNationalPokedex
	setflag FLAG_RECEIVED_RUNNING_SHOES
	setflag FLAG_SYS_B_DASH
	setvar VAR_LITTLEROOT_TOWN_STATE, 4 @ 4: Received Running Shoes
	setvar VAR_LITTLEROOT_INTRO_STATE, 7 @ 7: Told to go meet rival
	setvar VAR_LITTLEROOT_HOUSES_STATE_BRENDAN, 2 @ 2: Met Rival's Mom (and is corresponding gender)
	setvar VAR_LITTLEROOT_HOUSES_STATE_MAY, 2 @ 2: Met Rival's Mom (and is corresponding gender)
	setvar VAR_LITTLEROOT_RIVAL_STATE, 4 @ 4: Received Pokedex
	setflag FLAG_RECEIVED_BIKE
	additem ITEM_ACRO_BIKE
	setvar VAR_BRINEY_HOUSE_STATE, 1
	setvar VAR_ROUTE116_STATE, 2
	setflag FLAG_HIDE_ROUTE_116_MR_BRINEY
	setflag FLAG_BADGE01_GET
	setflag FLAG_BADGE02_GET
	setflag FLAG_BADGE03_GET
	setflag FLAG_BADGE04_GET
	setflag FLAG_BADGE05_GET
	setflag FLAG_BADGE06_GET
	setflag FLAG_BADGE07_GET
	setflag FLAG_BADGE08_GET
	setflag FLAG_VISITED_LITTLEROOT_TOWN
	setflag FLAG_VISITED_OLDALE_TOWN
	setflag FLAG_VISITED_DEWFORD_TOWN
	setflag FLAG_VISITED_LAVARIDGE_TOWN
	setflag FLAG_VISITED_FALLARBOR_TOWN
	setflag FLAG_VISITED_VERDANTURF_TOWN
	setflag FLAG_VISITED_PACIFIDLOG_TOWN
	setflag FLAG_VISITED_PETALBURG_CITY
	setflag FLAG_VISITED_SLATEPORT_CITY
	setflag FLAG_VISITED_MAUVILLE_CITY
	setflag FLAG_VISITED_RUSTBORO_CITY
	setflag FLAG_VISITED_FORTREE_CITY
	setflag FLAG_VISITED_LILYCOVE_CITY
	setflag FLAG_VISITED_MOSSDEEP_CITY
	setflag FLAG_VISITED_SOOTOPOLIS_CITY
	setflag FLAG_VISITED_EVER_GRANDE_CITY
	setflag FLAG_LANDMARK_POKEMON_LEAGUE
	setflag FLAG_LANDMARK_BATTLE_FRONTIER
	clearflag FLAG_HIDE_BRINEYS_HOUSE_MR_BRINEY
	clearflag FLAG_HIDE_BRINEYS_HOUSE_PEEKO
	release
	end

Debug_CheatStartFrlg::
	setflag FLAG_SYS_POKEMON_GET
	setflag FLAG_PALLET_LADY_NOT_BLOCKING_SIGN
	setflag FLAG_OPENED_START_MENU
	setflag FLAG_VISITED_OAKS_LAB
	setflag FLAG_BEAT_RIVAL_IN_OAKS_LAB
	givemon SPECIES_BULBASAUR, 20, ITEM_NONE
	givemon SPECIES_CHARMANDER, 20, ITEM_NONE
	givemon SPECIES_SQUIRTLE, 20, ITEM_NONE
	givemon SPECIES_PSYDUCK, 20, ITEM_NONE, move1 = MOVE_SURF, move2 = MOVE_WATERFALL, move3 = MOVE_STRENGTH, move4 = MOVE_ROCK_SMASH
	givemon SPECIES_FARFETCHD, 20, ITEM_NONE, move1 = MOVE_FLY, move2 = MOVE_CUT, move3 = MOVE_FLASH, move4 = MOVE_FURY_ATTACK
	clearflag FLAG_HIDE_OAK_IN_HIS_LAB
	setflag FLAG_HIDE_RIVAL_IN_LAB
	setvar VAR_MAP_SCENE_PALLET_TOWN_OAK, 1 @ prevents Oak scene when trying to enter Route 1
	setflag FLAG_SYS_POKEDEX_GET
	special SetUnlockedPokedexFlags
	setvar VAR_MAP_SCENE_PALLET_TOWN_PROFESSOR_OAKS_LAB, 6 @ state after handing in parcel and getting pokedex
	setvar VAR_MAP_SCENE_VIRIDIAN_CITY_MART, 2
	setvar VAR_MAP_SCENE_VIRIDIAN_CITY_OLD_MAN, 1
	setvar VAR_MAP_SCENE_PALLET_TOWN_RIVALS_HOUSE, 1
	setvar VAR_MAP_SCENE_ROUTE22, 1
	setvar VAR_MAP_SCENE_POKEMON_CENTER_TEALA, 1 @ end
	setflag FLAG_SYS_NATIONAL_DEX
	special EnableNationalPokedex
	setflag FLAG_SYS_B_DASH
	setflag FLAG_BADGE01_GET
	setflag FLAG_BADGE02_GET
	setflag FLAG_BADGE03_GET
	setflag FLAG_BADGE04_GET
	setflag FLAG_BADGE05_GET
	setflag FLAG_BADGE06_GET
	setflag FLAG_BADGE07_GET
	setflag FLAG_BADGE08_GET
	setflag FLAG_GOT_BIKE_VOUCHER
	setflag FLAG_GOT_BICYCLE
	additem ITEM_BICYCLE
	setflag FLAG_WORLD_MAP_PALLET_TOWN
	setflag FLAG_WORLD_MAP_VIRIDIAN_CITY
	setflag FLAG_WORLD_MAP_PEWTER_CITY
	setflag FLAG_WORLD_MAP_ROUTE4_POKEMON_CENTER_1F
	setflag FLAG_WORLD_MAP_CERULEAN_CITY
	setflag FLAG_WORLD_MAP_VERMILION_CITY
	setflag FLAG_WORLD_MAP_ROUTE10_POKEMON_CENTER_1F
	setflag FLAG_WORLD_MAP_LAVENDER_TOWN
	setflag FLAG_WORLD_MAP_CELADON_CITY
	setflag FLAG_WORLD_MAP_FUCHSIA_CITY
	setflag FLAG_WORLD_MAP_SAFFRON_CITY
	setflag FLAG_WORLD_MAP_CINNABAR_ISLAND
	setflag FLAG_WORLD_MAP_INDIGO_PLATEAU_EXTERIOR
	setflag FLAG_WORLD_MAP_ONE_ISLAND
	setflag FLAG_WORLD_MAP_TWO_ISLAND
	setflag FLAG_WORLD_MAP_THREE_ISLAND
	setflag FLAG_WORLD_MAP_FOUR_ISLAND
	setflag FLAG_WORLD_MAP_FIVE_ISLAND
	setflag FLAG_WORLD_MAP_SIX_ISLAND
	setflag FLAG_WORLD_MAP_SEVEN_ISLAND
	release
	end

Debug_FlagsNotSetOverworldConfigMessage::
	message Debug_FlagsNotSetOverworldConfigMessage_Text
	goto Debug_MessageEnd

Debug_FlagsNotSetOverworldConfigMessage_Text:
	.string "Feature unavailable!\n"
	.string "Please define a usable flag in:\l"
	.string "'include/config/overworld.h'!$"

Debug_FlagsNotSetBattleConfigMessage::
	message Debug_FlagsNotSetBattleConfigMessage_Text
	goto Debug_MessageEnd

Debug_FlagsNotSetBattleConfigMessage_Text:
	.string "Feature unavailable!\n"
	.string "Please define a usable flag in:\l"
	.string "'include/config/battle.h'!$"

Debug_VarsNotSetBattleConfigMessage::
	message Debug_VarsNotSetBattleConfigMessage_Text
	goto Debug_MessageEnd

Debug_VarsNotSetBattleConfigMessage_Text:
	.string "Feature unavailable!\n"
	.string "Please define a usable var in:\l"
	.string "'include/config/battle.h'!$"

Debug_BoxFilledMessage::
	message Debug_BoxFilledMessage_Text
	goto Debug_MessageEnd

Debug_BoxFilledMessage_Text:
	.string "Storage boxes filled!$"

Debug_EventScript_CheckEVs::
	lockall
	getpartysize
	goto_if_eq VAR_RESULT, 0, Debug_NoPokemon
	special ChoosePartyMon
	goto_if_ge VAR_0x8004, PARTY_SIZE, Debug_EventScript_CheckEVs_End
	callnative Script_GetChosenMonOffensiveEVs
	msgbox Debug_EventScript_Text_OffensiveEVs, MSGBOX_DEFAULT
	callnative Script_GetChosenMonDefensiveEVs
	msgbox Debug_EventScript_Text_DefensiveEVs, MSGBOX_DEFAULT
Debug_EventScript_CheckEVs_End::
	releaseall
	end

Debug_EventScript_Text_OffensiveEVs:
	.string "ATK EVs: {STR_VAR_1}, SPATK EVs: {STR_VAR_2}, SPEED EVs: {STR_VAR_3}$"

Debug_EventScript_Text_DefensiveEVs:
	.string "HP EVs: {STR_VAR_1}, DEF EVs: {STR_VAR_2}, SPDEF EVs: {STR_VAR_3}$"

Debug_EventScript_CheckIVs::
	lockall
	getpartysize
	goto_if_eq VAR_RESULT, 0, Debug_NoPokemon
	special ChoosePartyMon
	goto_if_ge VAR_0x8004, PARTY_SIZE, Debug_EventScript_CheckIVs_End
	callnative Script_GetChosenMonOffensiveIVs
	msgbox Debug_EventScript_Text_OffensiveIVs, MSGBOX_DEFAULT
	callnative Script_GetChosenMonDefensiveIVs
	msgbox Debug_EventScript_Text_DefensiveIVs, MSGBOX_DEFAULT
Debug_EventScript_CheckIVs_End::
	releaseall
	end

Debug_EventScript_Text_OffensiveIVs:
	.string "ATK IVs: {STR_VAR_1}, SPATK IVs: {STR_VAR_2}, SPEED IVs: {STR_VAR_3}$"

Debug_EventScript_Text_DefensiveIVs:
	.string "HP IVs: {STR_VAR_1}, DEF IVs: {STR_VAR_2}, SPDEF IVs: {STR_VAR_3}$"

@ Dreamwake: jump straight to the Route 120 Dozecub event for testing.
@ Gives the sixth badge and some Ultra Balls, then warps next to the shrine.
Debug_EventScript_Script_1::
	setflag FLAG_BADGE01_GET
	setflag FLAG_BADGE02_GET
	setflag FLAG_BADGE03_GET
	setflag FLAG_BADGE04_GET
	setflag FLAG_BADGE05_GET
	setflag FLAG_BADGE06_GET
	giveitem ITEM_ULTRA_BALL, 10
	warp MAP_ROUTE120, 35, 90
	waitstate
	release
	end

@ Dreamwake: jump to the legendary choice in the Dreaming Hollow (Cave of
@ Origin B1F). Sets up the Sootopolis crisis as if Lethe had just woken
@ Somnyx, gives badges 1-7 and 20 Ultra Balls, and resets the choice.
Debug_EventScript_Script_2::
	call Debug_EventScript_Dreamwake_SetSootopolisCrisis
	setvar VAR_DREAMWAKE_LEGEND_CHOICE, DREAMWAKE_CHOICE_NONE
	clearflag FLAG_HEARD_DREAMING_HOLLOW_STORY
	clearflag FLAG_HIDE_CAVE_OF_ORIGIN_B1F_WALLACE
	clearflag FLAG_HIDE_SOOTOPOLIS_CITY_KYOGRE
	clearflag FLAG_HIDE_SOOTOPOLIS_CITY_GROUDON
	setvar VAR_SOOTOPOLIS_CITY_STATE, 2
	setflag FLAG_STEVEN_GUIDES_TO_CAVE_OF_ORIGIN
	giveitem ITEM_ULTRA_BALL, 20
	warp MAP_CAVE_OF_ORIGIN_B1F, 0
	waitstate
	release
	end

@ Dreamwake: jump to Circadra's test at the top of the Sundial Spire (Sky
@ Pillar). If no legendary was chosen yet, it pretends you caught Somnyx so
@ the Sootopolis scene afterwards makes sense.
Debug_EventScript_Script_3::
	call Debug_EventScript_Dreamwake_SetSootopolisCrisis
	call_if_eq VAR_DREAMWAKE_LEGEND_CHOICE, DREAMWAKE_CHOICE_NONE, Debug_EventScript_Dreamwake_PretendSomnyx
	setvar VAR_SOOTOPOLIS_CITY_STATE, 4
	setflag FLAG_WALLACE_GOES_TO_SKY_PILLAR
	setflag FLAG_HIDE_CAVE_OF_ORIGIN_B1F_WALLACE
	setvar VAR_SKY_PILLAR_STATE, 0
	setvar VAR_SKY_PILLAR_RAYQUAZA_CRY_DONE, 0
	clearflag FLAG_HIDE_SKY_PILLAR_TOP_RAYQUAZA
	setflag FLAG_HIDE_SKY_PILLAR_TOP_RAYQUAZA_STILL
	setflag FLAG_SPIRE_DOOR_OPENED
	warp MAP_SKY_PILLAR_TOP, 0
	waitstate
	release
	end

@ Dreamwake: after the Elite Four, the legendary you didn't pick. Turns on
@ Game Clear, clears the story NPCs out of both lairs and warps you next to
@ it: the Dawnwatch Vault if you caught Somnyx, the Seafloor Cavern if you
@ caught Vigilion. With no choice made yet it pretends you caught Somnyx.
Debug_EventScript_Script_4::
	call Debug_EventScript_Dreamwake_SetPostgame
	call_if_eq VAR_DREAMWAKE_LEGEND_CHOICE, DREAMWAKE_CHOICE_NONE, Debug_EventScript_Dreamwake_PretendSomnyx
	clearflag FLAG_CAUGHT_OTHER_LEGENDARY
	giveitem ITEM_ULTRA_BALL, 20
	goto_if_eq VAR_DREAMWAKE_LEGEND_CHOICE, DREAMWAKE_CHOICE_VIGILION, Debug_EventScript_Dreamwake_WarpToSomnyx
	warp MAP_MAGMA_HIDEOUT_4F, 1
	waitstate
	release
	end

Debug_EventScript_Dreamwake_WarpToSomnyx::
	warp MAP_SEAFLOOR_CAVERN_ROOM9, 17, 43
	waitstate
	release
	end

@ Dreamwake: after the Elite Four, Circadra at the top of the Sundial Spire.
Debug_EventScript_Script_5::
	call Debug_EventScript_Dreamwake_SetPostgame
	clearflag FLAG_DEFEATED_RAYQUAZA
	giveitem ITEM_ULTRA_BALL, 20
	warp MAP_SKY_PILLAR_TOP, 0
	waitstate
	release
	end

@ Dreamwake: jump to the sealed Sundial Spire door with the Sundial Key.
@ Unlocking it starts the faction ambush and the tag battle. Which faction
@ holds the door depends on the legendary choice (Dawnwatch if you caught
@ Somnyx, Lullaby if you caught Vigilion). With no choice made yet it
@ pretends you caught Somnyx.
Debug_EventScript_Dreamwake_SpireDoor::
	call Debug_EventScript_Dreamwake_SetSootopolisCrisis
	call_if_eq VAR_DREAMWAKE_LEGEND_CHOICE, DREAMWAKE_CHOICE_NONE, Debug_EventScript_Dreamwake_PretendSomnyx
	setvar VAR_SOOTOPOLIS_CITY_STATE, 4
	setflag FLAG_WALLACE_GOES_TO_SKY_PILLAR
	setflag FLAG_HIDE_CAVE_OF_ORIGIN_B1F_WALLACE
	setflag FLAG_HIDE_SKY_PILLAR_WALLACE
	clearflag FLAG_SPIRE_DOOR_OPENED
	setvar VAR_SKY_PILLAR_STATE, 0
	setvar VAR_SKY_PILLAR_RAYQUAZA_CRY_DONE, 0
	clearflag FLAG_HIDE_SKY_PILLAR_TOP_RAYQUAZA
	setflag FLAG_HIDE_SKY_PILLAR_TOP_RAYQUAZA_STILL
	checkitem ITEM_SUNDIAL_KEY
	call_if_eq VAR_RESULT, FALSE, Debug_EventScript_Dreamwake_GiveSundialKey
	setflag FLAG_RECEIVED_SUNDIAL_KEY
	warp MAP_SKY_PILLAR_OUTSIDE, 14, 6
	waitstate
	release
	end

Debug_EventScript_Dreamwake_GiveSundialKey::
	giveitem ITEM_SUNDIAL_KEY
	return

Debug_EventScript_Dreamwake_PretendSomnyx::
	setvar VAR_DREAMWAKE_LEGEND_CHOICE, DREAMWAKE_CHOICE_SOMNYX
	setflag FLAG_HIDE_SOOTOPOLIS_CITY_KYOGRE
	return

@ The flags SeafloorCavern_Room9 sets once Somnyx wakes and heads for Sootopolis.
Debug_EventScript_Dreamwake_SetSootopolisCrisis::
	setflag FLAG_BADGE01_GET
	setflag FLAG_BADGE02_GET
	setflag FLAG_BADGE03_GET
	setflag FLAG_BADGE04_GET
	setflag FLAG_BADGE05_GET
	setflag FLAG_BADGE06_GET
	setflag FLAG_BADGE07_GET
	clearflag FLAG_SYS_GAME_CLEAR
	setvar VAR_ROUTE128_STATE, 1
	clearflag FLAG_HIDE_SOOTOPOLIS_CITY_STEVEN
	clearflag FLAG_HIDE_SOOTOPOLIS_CITY_ARCHIE
	clearflag FLAG_HIDE_SOOTOPOLIS_CITY_MAXIE
	clearflag FLAG_HIDE_SOOTOPOLIS_CITY_RESIDENTS
	setflag FLAG_HIDE_SOOTOPOLIS_CITY_MAN_1
	setflag FLAG_LEGENDARIES_IN_SOOTOPOLIS
	setflag FLAG_SYS_WEATHER_CTRL
	setflag FLAG_KYOGRE_ESCAPED_SEAFLOOR_CAVERN
	setvar VAR_SEAFLOOR_CAVERN_STATE, 1
	call Debug_EventScript_Dreamwake_ClearLairs
	return

Debug_EventScript_Dreamwake_SetPostgame::
	setflag FLAG_SYS_GAME_CLEAR
	setflag FLAG_SPIRE_DOOR_OPENED
	setvar VAR_SKY_PILLAR_STATE, 3
	setvar VAR_SKY_PILLAR_RAYQUAZA_CRY_DONE, 1
	setflag FLAG_HIDE_SKY_PILLAR_TOP_RAYQUAZA
	setvar VAR_SEAFLOOR_CAVERN_STATE, 1
	call Debug_EventScript_Dreamwake_ClearLairs
	return

@ Hide the faction leaders, grunts and sleeping legendaries from the story
@ scenes in Seafloor Cavern Room 9 and Magma Hideout 4F.
Debug_EventScript_Dreamwake_ClearLairs::
	setflag FLAG_HIDE_SEAFLOOR_CAVERN_ROOM_9_ARCHIE
	setflag FLAG_HIDE_SEAFLOOR_CAVERN_ROOM_9_MAXIE
	setflag FLAG_HIDE_SEAFLOOR_CAVERN_ROOM_9_MAGMA_GRUNTS
	setflag FLAG_HIDE_SEAFLOOR_CAVERN_ROOM_9_KYOGRE
	setflag FLAG_HIDE_SEAFLOOR_CAVERN_ROOM_9_KYOGRE_ASLEEP
	setflag FLAG_HIDE_MAGMA_HIDEOUT_GRUNTS
	setflag FLAG_HIDE_MAGMA_HIDEOUT_4F_GROUDON
	setflag FLAG_HIDE_MAGMA_HIDEOUT_4F_GROUDON_ASLEEP
	return

@ Dreamwake: test the Whispering Woods dream (Dream Realm).
@ Gives the Lucid Lens, badge 1, a level 18 team and Poké Balls, resets the
@ dream (Fern, dreamers, hidden items), sets the clock to 10 PM and puts you
@ on the rift in Petalburg Woods. Use the Lucid Lens from the bag to enter.
Debug_EventScript_Script_6::
	setflag FLAG_BADGE01_GET
	setflag FLAG_RECEIVED_LUCID_LENS
	checkitem ITEM_LUCID_LENS
	call_if_eq VAR_RESULT, FALSE, Debug_EventScript_Dreamwake_GiveLucidLens
	givemon SPECIES_FAEXEN, 18
	givemon SPECIES_BOKKENBARK, 18
	givemon SPECIES_TORQUOTTER, 18
	giveitem ITEM_POKE_BALL, 10
	@ Skip the Petalburg Woods grunt scene so it doesn't fire while testing.
	setvar VAR_PETALBURG_WOODS_STATE, 1
	setflag FLAG_HIDE_PETALBURG_WOODS_AQUA_GRUNT
	setflag FLAG_HIDE_PETALBURG_WOODS_DEVON_EMPLOYEE
	@ Reset the dream so it can be played again.
	clearflag FLAG_DREAM_WOODS_COMPLETE
	clearflag FLAG_DREAM_BALLS_WOODS
	clearflag FLAG_ITEM_DREAM_WOODS_CHESTO_BERRY
	cleartrainerflag TRAINER_DREAMER_LYLE
	cleartrainerflag TRAINER_DREAMER_JAMES
	clearflag FLAG_HIDDEN_ITEM_DREAM_WOODS_DREAM_BALL
	clearflag FLAG_HIDDEN_ITEM_DREAM_WOODS_AWAKENING
	callnative Debug_Dreamwake_SetClockHour
	.byte 22
	warp MAP_PETALBURG_WOODS, 34, 10
	waitstate
	release
	end

Debug_EventScript_Dreamwake_GiveLucidLens::
	giveitem ITEM_LUCID_LENS
	return

@ Dreamwake: set the clock to morning (7:00 AM). Takes effect on the next map change.
Debug_EventScript_Dreamwake_ClockMorning::
	callnative Debug_Dreamwake_SetClockHour
	.byte 7
	msgbox Debug_Text_Dreamwake_ClockMorning, MSGBOX_DEFAULT
	release
	end

Debug_Text_Dreamwake_ClockMorning:
	.string "The clock is now set to 7:00 AM\n"
	.string "(morning).$"

@ Dreamwake: set the clock to noon, to check the Lucid Lens's daytime message
@ or daytime wild Pokémon. Takes effect on the next map change.
Debug_EventScript_Script_7::
	callnative Debug_Dreamwake_SetClockHour
	.byte 12
	msgbox Debug_Text_Dreamwake_ClockNoon, MSGBOX_DEFAULT
	release
	end

Debug_Text_Dreamwake_ClockNoon:
	.string "The clock is now set to 12:00 noon.$"

@ Dreamwake: set the clock to evening (7:00 PM). Takes effect on the next map change.
Debug_EventScript_Dreamwake_ClockEvening::
	callnative Debug_Dreamwake_SetClockHour
	.byte 19
	msgbox Debug_Text_Dreamwake_ClockEvening, MSGBOX_DEFAULT
	release
	end

Debug_Text_Dreamwake_ClockEvening:
	.string "The clock is now set to 7:00 PM\n"
	.string "(evening).$"

@ Dreamwake: set the clock to midnight (12:00 AM). Takes effect on the next map change.
Debug_EventScript_Dreamwake_ClockMidnight::
	callnative Debug_Dreamwake_SetClockHour
	.byte 0
	msgbox Debug_Text_Dreamwake_ClockMidnight, MSGBOX_DEFAULT
	release
	end

Debug_Text_Dreamwake_ClockMidnight:
	.string "The clock is now set to 12:00 AM\n"
	.string "(midnight).$"

@ Dreamwake: reset all Task 05 daily event flags and pick a time of day to test.
Debug_EventScript_Dreamwake_DailyReset::
	lockall
	clearflag FLAG_DAILY_DAWN_CHORUS_GIFT
	clearflag FLAG_DAILY_DOZECUB_SHRINE_BERRY
	clearflag FLAG_DAILY_SPACE_CENTER_STARGAZING
	clearflag FLAG_DAILY_SUNDIAL_SPIRE_LIGHT
	dynmultipush Debug_Text_Dreamwake_DailyMorning, 0
	dynmultipush Debug_Text_Dreamwake_DailyNoon, 1
	dynmultipush Debug_Text_Dreamwake_DailyEvening, 2
	dynmultipush Debug_Text_Dreamwake_DailyMidnight, 3
	dynmultipush Debug_Text_Dreamwake_DailyKeepTime, 4
	dynmultistack 0, 0, FALSE, 5, FALSE, 0, NULL
	switch VAR_RESULT
	case 0, Debug_EventScript_Dreamwake_DailyResetMorning
	case 1, Debug_EventScript_Dreamwake_DailyResetNoon
	case 2, Debug_EventScript_Dreamwake_DailyResetEvening
	case 3, Debug_EventScript_Dreamwake_DailyResetMidnight
	msgbox Debug_Text_Dreamwake_DailyFlagsCleared, MSGBOX_DEFAULT
	releaseall
	end

Debug_EventScript_Dreamwake_DailyResetMorning::
	callnative Debug_Dreamwake_SetClockHour
	.byte 7
	msgbox Debug_Text_Dreamwake_DailyFlagsClearedMorning, MSGBOX_DEFAULT
	releaseall
	end

Debug_EventScript_Dreamwake_DailyResetNoon::
	callnative Debug_Dreamwake_SetClockHour
	.byte 12
	msgbox Debug_Text_Dreamwake_DailyFlagsClearedNoon, MSGBOX_DEFAULT
	releaseall
	end

Debug_EventScript_Dreamwake_DailyResetEvening::
	callnative Debug_Dreamwake_SetClockHour
	.byte 19
	msgbox Debug_Text_Dreamwake_DailyFlagsClearedEvening, MSGBOX_DEFAULT
	releaseall
	end

Debug_EventScript_Dreamwake_DailyResetMidnight::
	callnative Debug_Dreamwake_SetClockHour
	.byte 0
	msgbox Debug_Text_Dreamwake_DailyFlagsClearedMidnight, MSGBOX_DEFAULT
	releaseall
	end

Debug_Text_Dreamwake_DailyMorning:
	.string "Morning (7:00 AM)$"

Debug_Text_Dreamwake_DailyNoon:
	.string "Noon (12:00 PM)$"

Debug_Text_Dreamwake_DailyEvening:
	.string "Evening (7:00 PM)$"

Debug_Text_Dreamwake_DailyMidnight:
	.string "Midnight (12:00 AM)$"

Debug_Text_Dreamwake_DailyKeepTime:
	.string "Reset flags only$"

Debug_Text_Dreamwake_DailyFlagsCleared:
	.string "Daily event flags cleared!$"

Debug_Text_Dreamwake_DailyFlagsClearedMorning:
	.string "Daily event flags cleared!\n"
	.string "Clock set to 7:00 AM (morning).$"

Debug_Text_Dreamwake_DailyFlagsClearedNoon:
	.string "Daily event flags cleared!\n"
	.string "Clock set to 12:00 noon.$"

Debug_Text_Dreamwake_DailyFlagsClearedEvening:
	.string "Daily event flags cleared!\n"
	.string "Clock set to 7:00 PM (evening).$"

Debug_Text_Dreamwake_DailyFlagsClearedMidnight:
	.string "Daily event flags cleared!\n"
	.string "Clock set to 12:00 AM (midnight).$"

@ Dreamwake: test the four later dreams. Gives the Lens, badges 1-6 and a Lv45 team,
@ resets every later dream, sets the clock to 10 PM and asks which rift to warp to.
@ Fields of Rest needs the orbs stolen, so this also marks Mt. Pyre's orb theft as done.
Debug_EventScript_Script_8::
	setflag FLAG_BADGE01_GET
	setflag FLAG_BADGE02_GET
	setflag FLAG_BADGE03_GET
	setflag FLAG_BADGE04_GET
	setflag FLAG_BADGE05_GET
	setflag FLAG_BADGE06_GET
	setflag FLAG_RECEIVED_LUCID_LENS
	checkitem ITEM_LUCID_LENS
	call_if_eq VAR_RESULT, FALSE, Debug_EventScript_Dreamwake_GiveLucidLens
	givemon SPECIES_FAEXEN, 45
	givemon SPECIES_BOKKENBARK, 45
	givemon SPECIES_TORQUOTTER, 45
	giveitem ITEM_ULTRA_BALL, 10
	call_if_lt VAR_MT_PYRE_STATE, 1, Debug_EventScript_Dreamwake_StealOrbs
	clearflag FLAG_DREAM_SUNDIAL_COMPLETE
	clearflag FLAG_DREAM_WARD_COMPLETE
	clearflag FLAG_DREAM_SAINT_COMPLETE
	clearflag FLAG_DREAM_FIELDS_COMPLETE
	clearflag FLAG_DREAM_WARD_BANDWISP
	clearflag FLAG_DREAM_BALLS_SUNDIAL
	clearflag FLAG_DREAM_BALLS_WARD
	clearflag FLAG_DREAM_BALLS_SAINT
	clearflag FLAG_DREAM_BALLS_FIELDS
	clearflag FLAG_ITEM_DREAM_SUNDIAL_STARDUST
	clearflag FLAG_ITEM_DREAM_WARD_REVIVE
	clearflag FLAG_ITEM_DREAM_SAINT_BIG_ROOT
	clearflag FLAG_ITEM_DREAM_FIELDS_PURE_INCENSE
	cleartrainerflag TRAINER_DREAMER_DUSTIN
	cleartrainerflag TRAINER_DREAMER_SOLEN
	cleartrainerflag TRAINER_DREAMER_AMARA
	cleartrainerflag TRAINER_DREAMER_NOEL
	cleartrainerflag TRAINER_DREAMER_MARA
	cleartrainerflag TRAINER_DREAMER_THEO
	cleartrainerflag TRAINER_DREAMER_OREN
	cleartrainerflag TRAINER_DREAMER_ALDEN
	cleartrainerflag TRAINER_DREAMER_IRENE
	cleartrainerflag TRAINER_DREAMER_VESNA
	cleartrainerflag TRAINER_DREAMER_LINDA
	cleartrainerflag TRAINER_DREAMER_ELIAS
	clearflag FLAG_HIDDEN_ITEM_DREAM_SUNDIAL_STAR_PIECE
	clearflag FLAG_HIDDEN_ITEM_DREAM_WARD_DREAM_BALL
	clearflag FLAG_HIDDEN_ITEM_DREAM_SAINT_BIG_MUSHROOM
	clearflag FLAG_HIDDEN_ITEM_DREAM_FIELDS_REVIVE
	callnative Debug_Dreamwake_SetClockHour
	.byte 22
	msgbox Debug_Text_Dreamwake_GoSundial, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, YES, Debug_EventScript_Dreamwake_GoSundial
	msgbox Debug_Text_Dreamwake_GoWard, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, YES, Debug_EventScript_Dreamwake_GoWard
	msgbox Debug_Text_Dreamwake_GoSaint, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, YES, Debug_EventScript_Dreamwake_GoSaint
	warp MAP_MT_PYRE_SUMMIT, 25, 9
	waitstate
	release
	end

@ Dreamwake: test The Matron's Daughter. Marks the game cleared and Circadra caught,
@ gives the Lens, Surf and a Lv65 team, resets the dream, sets 10 PM and warps beside WILLA.
Debug_EventScript_Dreamwake_MatronDream::
	setflag FLAG_SYS_GAME_CLEAR
	setflag FLAG_DEFEATED_RAYQUAZA
	setflag FLAG_BADGE05_GET
	setflag FLAG_RECEIVED_LUCID_LENS
	setflag FLAG_HIDE_AQUA_HIDEOUT_1F_GRUNT_1_BLOCKING_ENTRANCE
	setflag FLAG_HIDE_AQUA_HIDEOUT_1F_GRUNT_2_BLOCKING_ENTRANCE
	setflag FLAG_HIDE_AQUA_HIDEOUT_GRUNTS
	checkitem ITEM_LUCID_LENS
	call_if_eq VAR_RESULT, FALSE, Debug_EventScript_Dreamwake_GiveLucidLens
	givemon SPECIES_FAEXEN, 65
	givemon SPECIES_BOKKENBARK, 65
	givemon SPECIES_TORQUOTTER, 65
	giveitem ITEM_ULTRA_BALL, 10
	clearflag FLAG_DREAM_MATRON_COMPLETE
	clearflag FLAG_RECEIVED_MATRON_REWARD
	clearflag FLAG_ITEM_DREAM_MATRON_DREAM_BALLS
	cleartrainerflag TRAINER_DREAMER_CALLUM
	cleartrainerflag TRAINER_DREAMER_SELENE
	cleartrainerflag TRAINER_DREAMER_GARETH
	clearflag FLAG_HIDDEN_ITEM_DREAM_MATRON_PP_MAX
	callnative Debug_Dreamwake_SetClockHour
	.byte 22
	warp MAP_AQUA_HIDEOUT_1F, 11, 10
	waitstate
	release
	end

@ Dreamwake: test waking the sleepers after Circadra is caught.
@ Sets postgame + all dreams complete, gives the Lens and a Lv65 team, resets
@ all sleeper flags and counter, sets 10 PM and opens the sleeper warp menu.
Debug_EventScript_Dreamwake_WakeSleepers::
	setflag FLAG_SYS_GAME_CLEAR
	setflag FLAG_DEFEATED_RAYQUAZA
	setflag FLAG_BADGE01_GET
	setflag FLAG_BADGE02_GET
	setflag FLAG_BADGE03_GET
	setflag FLAG_BADGE04_GET
	setflag FLAG_BADGE05_GET
	setflag FLAG_BADGE06_GET
	setflag FLAG_RECEIVED_LUCID_LENS
	checkitem ITEM_LUCID_LENS
	call_if_eq VAR_RESULT, FALSE, Debug_EventScript_Dreamwake_GiveLucidLens
	givemon SPECIES_FAEXEN, 65
	givemon SPECIES_BOKKENBARK, 65
	givemon SPECIES_TORQUOTTER, 65
	giveitem ITEM_ULTRA_BALL, 10
	setvar VAR_PETALBURG_WOODS_STATE, 1
	setflag FLAG_HIDE_PETALBURG_WOODS_AQUA_GRUNT
	setflag FLAG_HIDE_PETALBURG_WOODS_DEVON_EMPLOYEE
	setflag FLAG_RECEIVED_MIRACLE_SEED
	setvar VAR_WEATHER_INSTITUTE_STATE, 1
	setflag FLAG_HIDE_ROUTE_119_TEAM_AQUA
	clearflag FLAG_HIDE_WEATHER_INSTITUTE_1F_WORKERS
	clearflag FLAG_HIDE_WEATHER_INSTITUTE_2F_WORKERS
	call_if_lt VAR_MT_PYRE_STATE, 1, Debug_EventScript_Dreamwake_StealOrbs
	setflag FLAG_DREAM_WOODS_COMPLETE
	setflag FLAG_DREAM_SUNDIAL_COMPLETE
	setflag FLAG_DREAM_WARD_COMPLETE
	setflag FLAG_DREAM_SAINT_COMPLETE
	setflag FLAG_DREAM_FIELDS_COMPLETE
	setflag FLAG_DREAM_MATRON_COMPLETE
	clearflag FLAG_SLEEPER_FERN_AWAKE
	clearflag FLAG_RECEIVED_FERN_DREAM_BALLS
	clearflag FLAG_SLEEPER_WREN_AWAKE
	clearflag FLAG_RECEIVED_WREN_MAX_REVIVES
	clearflag FLAG_SLEEPER_MIRA_AWAKE
	clearflag FLAG_SLEEPER_MIRA_RESTING
	clearflag FLAG_RECEIVED_MIRA_CLEANSE_TAG
	clearflag FLAG_RECEIVED_MIRA_EGG
	clearflag FLAG_SLEEPER_KEEPER_SETTLED
	clearflag FLAG_SLEEPER_WALLY_SETTLED
	clearflag FLAG_SLEEPER_FALLARBOR_AWAKE
	clearflag FLAG_SLEEPER_PACIFIDLOG_AWAKE
	clearflag FLAG_SLEEPER_LILYCOVE_AWAKE
	setvar VAR_SLEEPERS_AWAKE, 0
	callnative Debug_Dreamwake_SetClockHour
	.byte 22
	goto Debug_EventScript_Dreamwake_SleepersWarp

@ Dreamwake: test Sorrel's sleepers finale, Willa last (D1), Dream form egg (D3),
@ and both Dream Palace Brain versions. Marks every sleeper except Willa settled
@ (VAR_SLEEPERS_AWAKE = DREAM_SLEEPERS_BEFORE_WILLA), registers 3 sample Dream lines
@ in the Pokedex, sets 10 PM, and warps to Willa's dream entrance in Aqua Hideout 1F.
Debug_EventScript_Dreamwake_SleepersFinale::
	setflag FLAG_SYS_GAME_CLEAR
	setflag FLAG_DEFEATED_RAYQUAZA
	setflag FLAG_BADGE01_GET
	setflag FLAG_BADGE02_GET
	setflag FLAG_BADGE03_GET
	setflag FLAG_BADGE04_GET
	setflag FLAG_BADGE05_GET
	setflag FLAG_BADGE06_GET
	setflag FLAG_RECEIVED_LUCID_LENS
	setflag FLAG_HIDE_AQUA_HIDEOUT_1F_GRUNT_1_BLOCKING_ENTRANCE
	setflag FLAG_HIDE_AQUA_HIDEOUT_1F_GRUNT_2_BLOCKING_ENTRANCE
	setflag FLAG_HIDE_AQUA_HIDEOUT_GRUNTS
	setvar VAR_WEATHER_INSTITUTE_STATE, 1
	setflag FLAG_HIDE_ROUTE_119_TEAM_AQUA
	clearflag FLAG_HIDE_WEATHER_INSTITUTE_1F_WORKERS
	clearflag FLAG_HIDE_WEATHER_INSTITUTE_2F_WORKERS
	setflag FLAG_RECEIVED_CASTFORM
	checkitem ITEM_LUCID_LENS
	call_if_eq VAR_RESULT, FALSE, Debug_EventScript_Dreamwake_GiveLucidLens
	givemon SPECIES_FAEXEN, 65
	givemon SPECIES_BOKKENBARK, 65
	givemon SPECIES_TORQUOTTER, 65
	giveitem ITEM_ULTRA_BALL, 10
	setflag FLAG_DREAM_WOODS_COMPLETE
	setflag FLAG_DREAM_SUNDIAL_COMPLETE
	setflag FLAG_DREAM_WARD_COMPLETE
	setflag FLAG_DREAM_SAINT_COMPLETE
	setflag FLAG_DREAM_FIELDS_COMPLETE
	setflag FLAG_SLEEPER_FERN_AWAKE
	setflag FLAG_SLEEPER_WREN_AWAKE
	setflag FLAG_SLEEPER_MIRA_AWAKE
	clearflag FLAG_SLEEPER_MIRA_RESTING
	setflag FLAG_SLEEPER_KEEPER_SETTLED
	setflag FLAG_SLEEPER_WALLY_SETTLED
	setflag FLAG_SLEEPER_FALLARBOR_AWAKE
	setflag FLAG_SLEEPER_PACIFIDLOG_AWAKE
	setflag FLAG_SLEEPER_LILYCOVE_AWAKE
	setvar VAR_SLEEPERS_AWAKE, DREAM_SLEEPERS_BEFORE_WILLA
	clearflag FLAG_DREAM_MATRON_COMPLETE
	clearflag FLAG_RECEIVED_MATRON_REWARD
	clearflag FLAG_SLEEPERS_FINALE_DONE
	clearflag FLAG_RECEIVED_DREAM_FORM_EGG
	cleartrainerflag TRAINER_DREAMER_CALLUM
	cleartrainerflag TRAINER_DREAMER_SELENE
	cleartrainerflag TRAINER_DREAMER_GARETH
	callnative Debug_Dreamwake_RegisterSampleDreamLines
	callnative Debug_Dreamwake_SetClockHour
	.byte 22
	warp MAP_AQUA_HIDEOUT_1F, 11, 10
	waitstate
	release
	end

@ Dreamwake: warp to any sleeper location without resetting flags or counter.
Debug_EventScript_Dreamwake_SleepersWarp::
	lock
	msgbox Debug_Text_Dreamwake_PickSleeper, MSGBOX_DEFAULT
	dynmultichoice 0, 0, FALSE, 5, 0, DYN_MULTICHOICE_CB_NONE, Debug_Text_SleeperFern, Debug_Text_SleeperWren, Debug_Text_SleeperMira, Debug_Text_SleeperKeeper, Debug_Text_SleeperWally, Debug_Text_SleeperFallarbor, Debug_Text_SleeperPacifidlog, Debug_Text_SleeperLilycove
	switch VAR_RESULT
	case 0, Debug_EventScript_Dreamwake_WarpFern
	case 1, Debug_EventScript_Dreamwake_GoWard
	case 2, Debug_EventScript_Dreamwake_WarpMira
	case 3, Debug_EventScript_Dreamwake_GoSundial
	case 4, Debug_EventScript_Dreamwake_WarpWally
	case 5, Debug_EventScript_Dreamwake_WarpFallarbor
	case 6, Debug_EventScript_Dreamwake_WarpPacifidlog
	case 7, Debug_EventScript_Dreamwake_WarpLilycove
	release
	end

Debug_EventScript_Dreamwake_WarpFern::
	warp MAP_PETALBURG_WOODS, 34, 10
	waitstate
	release
	end

Debug_EventScript_Dreamwake_WarpMira::
	warp MAP_MT_PYRE_SUMMIT, 25, 9
	waitstate
	release
	end

Debug_EventScript_Dreamwake_WarpWally::
	warp MAP_PETALBURG_CITY_WALLYS_HOUSE, 4, 6
	waitstate
	release
	end

Debug_EventScript_Dreamwake_WarpFallarbor::
	warp MAP_FALLARBOR_TOWN_MOVE_RELEARNERS_HOUSE, 4, 6
	waitstate
	release
	end

Debug_EventScript_Dreamwake_WarpPacifidlog::
	warp MAP_PACIFIDLOG_TOWN_HOUSE1, 5, 7
	waitstate
	release
	end

Debug_EventScript_Dreamwake_WarpLilycove::
	warp MAP_LILYCOVE_CITY_HOUSE4, 4, 7
	waitstate
	release
	end

Debug_Text_Dreamwake_PickSleeper:
	.string "Warp to which sleeper?$"

Debug_Text_SleeperFern:
	.string "Fern (Woods)$"

Debug_Text_SleeperWren:
	.string "Wren (Ward)$"

Debug_Text_SleeperMira:
	.string "Mira (Memorial)$"

Debug_Text_SleeperKeeper:
	.string "Keeper (Desert)$"

Debug_Text_SleeperWally:
	.string "Wally (House)$"

Debug_Text_SleeperFallarbor:
	.string "Fallarbor$"

Debug_Text_SleeperPacifidlog:
	.string "Pacifidlog$"

Debug_Text_SleeperLilycove:
	.string "Lilycove$"

@ Dreamwake: test the bed (task 06). Makes sure the clock has been set, then warps
@ beside the bed in your room at home. Face the bed and press A. To test the clinic bed,
@ use "Matron's dream" and talk to the nurse on the left.
Debug_EventScript_Dreamwake_BedTest::
	goto_if_set FLAG_SYS_CLOCK_SET, Debug_EventScript_Dreamwake_BedWarp
	callnative Dreamwake_DebugInitClock
Debug_EventScript_Dreamwake_BedWarp::
	checkplayergender
	goto_if_eq VAR_RESULT, FEMALE, Debug_EventScript_Dreamwake_BedWarpMay
	warp MAP_LITTLEROOT_TOWN_BRENDANS_HOUSE_2F, 3, 5
	waitstate
	release
	end

Debug_EventScript_Dreamwake_BedWarpMay::
	warp MAP_LITTLEROOT_TOWN_MAYS_HOUSE_2F, 5, 5
	waitstate
	release
	end

@ Dreamwake: test any of the 7 Frontier Brains (Silver or Gold), either via an
@ instant battle or by setting the win streak and warping to the facility lobby.
Debug_EventScript_Dreamwake_FrontierBrains::
	lockall
	setflag FLAG_SYS_GAME_CLEAR
	setflag FLAG_SYS_FRONTIER_PASS
	getpartysize
	call_if_lt VAR_RESULT, 3, Debug_EventScript_Dreamwake_GiveFrontierTeam
	dynmultichoice 0, 0, FALSE, 5, 0, DYN_MULTICHOICE_CB_NONE, Debug_Text_Dreamwake_BrainTower, Debug_Text_Dreamwake_BrainDome, Debug_Text_Dreamwake_BrainPalace, Debug_Text_Dreamwake_BrainArena, Debug_Text_Dreamwake_BrainFactory, Debug_Text_Dreamwake_BrainPike, Debug_Text_Dreamwake_BrainPyramid
	goto_if_eq VAR_RESULT, MULTI_B_PRESSED, Debug_EventScript_Dreamwake_FrontierBrainsEnd
	copyvar VAR_0x8004, VAR_RESULT
	dynmultichoice 0, 0, FALSE, 2, 0, DYN_MULTICHOICE_CB_NONE, Debug_Text_Dreamwake_BrainSilver, Debug_Text_Dreamwake_BrainGold
	goto_if_eq VAR_RESULT, MULTI_B_PRESSED, Debug_EventScript_Dreamwake_FrontierBrainsEnd
	copyvar VAR_0x8005, VAR_RESULT
	goto_if_eq VAR_0x8004, FRONTIER_FACILITY_PYRAMID, Debug_EventScript_Dreamwake_PickKeeperState
Debug_EventScript_Dreamwake_FrontierBrainsSetup::
	callnative Debug_Dreamwake_SetupFrontierBrain
	dynmultichoice 0, 0, FALSE, 2, 0, DYN_MULTICHOICE_CB_NONE, Debug_Text_Dreamwake_BrainFightNow, Debug_Text_Dreamwake_BrainWarpLobby
	goto_if_eq VAR_RESULT, MULTI_B_PRESSED, Debug_EventScript_Dreamwake_FrontierBrainsEnd
	goto_if_eq VAR_RESULT, 1, Debug_EventScript_Dreamwake_FrontierBrainsWarp
	special HealPlayerParty
	dofacilitytrainerbattle FACILITY_BATTLE_TOWER
	waitstate
	special HealPlayerParty
	releaseall
	end

Debug_EventScript_Dreamwake_PickKeeperState::
	dynmultichoice 0, 0, FALSE, 2, 0, DYN_MULTICHOICE_CB_NONE, Debug_Text_Dreamwake_KeeperUnsettled, Debug_Text_Dreamwake_KeeperSettled
	goto_if_eq VAR_RESULT, MULTI_B_PRESSED, Debug_EventScript_Dreamwake_FrontierBrainsEnd
	goto_if_eq VAR_RESULT, 1, Debug_EventScript_Dreamwake_KeeperSetSettled
	clearflag FLAG_SLEEPER_KEEPER_SETTLED
	goto Debug_EventScript_Dreamwake_FrontierBrainsSetup

Debug_EventScript_Dreamwake_KeeperSetSettled::
	setflag FLAG_SLEEPER_KEEPER_SETTLED
	goto Debug_EventScript_Dreamwake_FrontierBrainsSetup

Debug_EventScript_Dreamwake_GiveFrontierTeam::
	givemon SPECIES_KYUURION, 50
	givemon SPECIES_BUSHIDOAK, 50
	givemon SPECIES_DREADNAUT, 50
	return

Debug_EventScript_Dreamwake_FrontierBrainsWarp::
	switch VAR_0x8004
	case FRONTIER_FACILITY_TOWER, Debug_EventScript_Dreamwake_WarpTower
	case FRONTIER_FACILITY_DOME, Debug_EventScript_Dreamwake_WarpDome
	case FRONTIER_FACILITY_PALACE, Debug_EventScript_Dreamwake_WarpPalace
	case FRONTIER_FACILITY_ARENA, Debug_EventScript_Dreamwake_WarpArena
	case FRONTIER_FACILITY_FACTORY, Debug_EventScript_Dreamwake_WarpFactory
	case FRONTIER_FACILITY_PIKE, Debug_EventScript_Dreamwake_WarpPike
	case FRONTIER_FACILITY_PYRAMID, Debug_EventScript_Dreamwake_WarpPyramid
Debug_EventScript_Dreamwake_FrontierBrainsEnd::
	releaseall
	end

Debug_EventScript_Dreamwake_WarpTower::
	warp MAP_BATTLE_FRONTIER_BATTLE_TOWER_LOBBY, 6, 8
	waitstate
	releaseall
	end

Debug_EventScript_Dreamwake_WarpDome::
	warp MAP_BATTLE_FRONTIER_BATTLE_DOME_LOBBY, 11, 10
	waitstate
	releaseall
	end

Debug_EventScript_Dreamwake_WarpPalace::
	warp MAP_BATTLE_FRONTIER_BATTLE_PALACE_LOBBY, 5, 9
	waitstate
	releaseall
	end

Debug_EventScript_Dreamwake_WarpArena::
	warp MAP_BATTLE_FRONTIER_BATTLE_ARENA_LOBBY, 7, 9
	waitstate
	releaseall
	end

Debug_EventScript_Dreamwake_WarpFactory::
	warp MAP_BATTLE_FRONTIER_BATTLE_FACTORY_LOBBY, 4, 10
	waitstate
	releaseall
	end

Debug_EventScript_Dreamwake_WarpPike::
	warp MAP_BATTLE_FRONTIER_BATTLE_PIKE_LOBBY, 5, 8
	waitstate
	releaseall
	end

Debug_EventScript_Dreamwake_WarpPyramid::
	warp MAP_BATTLE_FRONTIER_BATTLE_PYRAMID_LOBBY, 7, 13
	waitstate
	releaseall
	end

Debug_Text_Dreamwake_BrainTower:
	.string "TOWER: WALLY$"

Debug_Text_Dreamwake_BrainDome:
	.string "DOME: PROF. COZMO$"

Debug_Text_Dreamwake_BrainPalace:
	.string "PALACE: WILLA$"

Debug_Text_Dreamwake_BrainArena:
	.string "ARENA: TESSA$"

Debug_Text_Dreamwake_BrainFactory:
	.string "FACTORY: DR. SORREL$"

Debug_Text_Dreamwake_BrainPike:
	.string "PIKE: VESPER$"

Debug_Text_Dreamwake_BrainPyramid:
	.string "PYRAMID: KEEPER$"

Debug_Text_Dreamwake_KeeperUnsettled:
	.string "KEEPER: UNSETTLED$"

Debug_Text_Dreamwake_KeeperSettled:
	.string "KEEPER: SETTLED$"

Debug_Text_Dreamwake_BrainSilver:
	.string "SILVER TEAM$"

Debug_Text_Dreamwake_BrainGold:
	.string "GOLD TEAM$"

Debug_Text_Dreamwake_BrainFightNow:
	.string "FIGHT NOW$"

Debug_Text_Dreamwake_BrainWarpLobby:
	.string "WARP TO LOBBY$"

@ Dreamwake: give a pile of Battle Points and warp to the Frontier exchange corner.
Debug_EventScript_Dreamwake_FrontierBPShop::
	setvar VAR_0x8004, 1000
	special GiveFrontierBattlePoints
	warp MAP_BATTLE_FRONTIER_EXCHANGE_SERVICE_CORNER, 7, 8
	waitstate
	release
	end

@ Dreamwake: test the Dreamwake Frontier twists. Marks the game cleared, gives the Lens and a
@ Lv65 team, then warps to the chosen facility's lobby. For the Pyramid it also sets the
@ win streak to round 5 (Levitate), where CHIMECHO and CLAYDOL appear in their Dream forms.
Debug_EventScript_Dreamwake_FrontierTwists::
	setflag FLAG_SYS_GAME_CLEAR
	setflag FLAG_RECEIVED_LUCID_LENS
	checkitem ITEM_LUCID_LENS
	call_if_eq VAR_RESULT, FALSE, Debug_EventScript_Dreamwake_GiveLucidLens
	getpartysize
	call_if_lt VAR_RESULT, 3, Debug_EventScript_Dreamwake_FrontierTeam
	dynmultichoice 0, 0, FALSE, 4, 0, DYN_MULTICHOICE_CB_NONE, Debug_Text_Dreamwake_TwilightTower, Debug_Text_Dreamwake_DreamPalace, Debug_Text_Dreamwake_LanternPike, Debug_Text_Dreamwake_DreamPyramid
	switch VAR_RESULT
	case 0, Debug_EventScript_Dreamwake_GoTower
	case 1, Debug_EventScript_Dreamwake_GoPalace
	case 2, Debug_EventScript_Dreamwake_GoPike
	case 3, Debug_EventScript_Dreamwake_GoPyramid
	release
	end

Debug_EventScript_Dreamwake_FrontierTeam::
	givemon SPECIES_FAEXEN, 65
	givemon SPECIES_BOKKENBARK, 65
	givemon SPECIES_TORQUOTTER, 65
	return

Debug_EventScript_Dreamwake_GoTower::
	warp MAP_BATTLE_FRONTIER_BATTLE_TOWER_LOBBY, 6, 6
	waitstate
	release
	end

Debug_EventScript_Dreamwake_GoPalace::
	warp MAP_BATTLE_FRONTIER_BATTLE_PALACE_LOBBY, 5, 7
	waitstate
	release
	end

Debug_EventScript_Dreamwake_GoPike::
	warp MAP_BATTLE_FRONTIER_BATTLE_PIKE_LOBBY, 5, 6
	waitstate
	release
	end

Debug_EventScript_Dreamwake_GoPyramid::
	callnative Debug_Dreamwake_SetPyramidDreamRound
	warp MAP_BATTLE_FRONTIER_BATTLE_PYRAMID_LOBBY, 7, 13
	waitstate
	release
	end

Debug_Text_Dreamwake_TwilightTower:
	.string "Twilight Tower$"
Debug_Text_Dreamwake_DreamPalace:
	.string "Dream Palace$"
Debug_Text_Dreamwake_LanternPike:
	.string "Lantern Pike$"
Debug_Text_Dreamwake_DreamPyramid:
	.string "Dream Pyramid$"

@ Dreamwake: give EXP. ALL (if missing), turn it on, and add a mixed low-level party
@ so the battle EXP split can be checked in one wild battle.
Debug_EventScript_Dreamwake_ExpAllTest::
	checkitem ITEM_EXP_SHARE
	call_if_eq VAR_RESULT, FALSE, Debug_EventScript_Dreamwake_GiveExpAll
	setflag FLAG_EXP_ALL_ON
	getpartysize
	call_if_lt VAR_RESULT, 4, Debug_EventScript_Dreamwake_ExpAllTeam
	msgbox Debug_Text_Dreamwake_ExpAllReady, MSGBOX_DEFAULT
	release
	end

Debug_EventScript_Dreamwake_GiveExpAll::
	giveitem ITEM_EXP_SHARE
	return

Debug_EventScript_Dreamwake_ExpAllTeam::
	givemon SPECIES_ZIGZAGOON, 8
	givemon SPECIES_POOCHYENA, 6
	givemon SPECIES_TAILLOW, 4
	return

Debug_Text_Dreamwake_ExpAllReady:
	.string "EXP. ALL is ON with a mixed team.\n"
	.string "Battle a wild POKéMON, then toggle\l"
	.string "it off in your BAG to compare EXP.$"

@ Dreamwake: replay the opening TV news report or the witnessed lab raid.
Debug_EventScript_Dreamwake_OpeningIntro::
	dynmultichoice 0, 0, FALSE, 2, 0, DYN_MULTICHOICE_CB_NONE, Debug_Text_Dreamwake_IntroTV, Debug_Text_Dreamwake_IntroRaid
	switch VAR_RESULT
	case 0, Debug_EventScript_Dreamwake_ReplayIntroTV
	case 1, Debug_EventScript_Dreamwake_ReplayIntroRaid
	release
	end

Debug_EventScript_Dreamwake_ReplayIntroTV::
	clearflag FLAG_SYS_TV_HOME
	setvar VAR_LITTLEROOT_INTRO_STATE, 6
	checkplayergender
	goto_if_eq VAR_RESULT, FEMALE, Debug_EventScript_Dreamwake_ReplayIntroTVFemale
	warp MAP_LITTLEROOT_TOWN_BRENDANS_HOUSE_1F, 8, 2
	waitstate
	release
	end

Debug_EventScript_Dreamwake_ReplayIntroTVFemale::
	warp MAP_LITTLEROOT_TOWN_MAYS_HOUSE_1F, 2, 2
	waitstate
	release
	end

Debug_EventScript_Dreamwake_ReplayIntroRaid::
	setvar VAR_LITTLEROOT_INTRO_STATE, 7
	setvar VAR_BIRCH_LAB_STATE, 4
	setvar VAR_LITTLEROOT_TOWN_STATE, 2
	setflag FLAG_RESCUED_BIRCH
	setflag FLAG_HIDE_LITTLEROOT_TOWN_BRENDANS_HOUSE_TRUCK
	setflag FLAG_HIDE_LITTLEROOT_TOWN_MAYS_HOUSE_TRUCK
	setflag FLAG_HIDE_LITTLEROOT_TOWN_MOM_OUTSIDE
	clearflag FLAG_HIDE_LITTLEROOT_TOWN_FAT_MAN
	clearflag FLAG_HIDE_LITTLEROOT_TOWN_BIRCHS_LAB_RIVAL
	warp MAP_LITTLEROOT_TOWN, 10, 10
	waitstate
	release
	end

Debug_Text_Dreamwake_IntroTV:
	.string "TV news report$"
Debug_Text_Dreamwake_IntroRaid:
	.string "Lab raid scene$"

@ Dreamwake: give all 8 HMs, all 8 badges, key Fly flags, and warp next to a cuttable tree on Route 116.
Debug_EventScript_Dreamwake_HmUnlockTest::
	checkitem ITEM_HM01
	call_if_eq VAR_RESULT, FALSE, Debug_EventScript_Dreamwake_GiveHM01
	checkitem ITEM_HM02
	call_if_eq VAR_RESULT, FALSE, Debug_EventScript_Dreamwake_GiveHM02
	checkitem ITEM_HM03
	call_if_eq VAR_RESULT, FALSE, Debug_EventScript_Dreamwake_GiveHM03
	checkitem ITEM_HM04
	call_if_eq VAR_RESULT, FALSE, Debug_EventScript_Dreamwake_GiveHM04
	checkitem ITEM_HM05
	call_if_eq VAR_RESULT, FALSE, Debug_EventScript_Dreamwake_GiveHM05
	checkitem ITEM_HM06
	call_if_eq VAR_RESULT, FALSE, Debug_EventScript_Dreamwake_GiveHM06
	checkitem ITEM_HM07
	call_if_eq VAR_RESULT, FALSE, Debug_EventScript_Dreamwake_GiveHM07
	checkitem ITEM_HM08
	call_if_eq VAR_RESULT, FALSE, Debug_EventScript_Dreamwake_GiveHM08
	setflag FLAG_BADGE01_GET
	setflag FLAG_BADGE02_GET
	setflag FLAG_BADGE03_GET
	setflag FLAG_BADGE04_GET
	setflag FLAG_BADGE05_GET
	setflag FLAG_BADGE06_GET
	setflag FLAG_BADGE07_GET
	setflag FLAG_BADGE08_GET
	setflag FLAG_VISITED_RUSTBORO_CITY
	setflag FLAG_VISITED_DEWFORD_TOWN
	setflag FLAG_VISITED_MAUVILLE_CITY
	setflag FLAG_VISITED_LAVARIDGE_TOWN
	setflag FLAG_VISITED_MOSSDEEP_CITY
	setflag FLAG_VISITED_SOOTOPOLIS_CITY
	setflag FLAG_VISITED_EVER_GRANDE_CITY
	@ Smashing a Rusturf Tunnel rock plays Wanda's reunion scene, which needs her boyfriend in the
	@ tunnel. The story places them at Devon Corp 3F, so do that here if the tunnel isn't open yet.
	call_if_unset FLAG_RUSTURF_TUNNEL_OPENED, Debug_EventScript_Dreamwake_RusturfReady
	warp MAP_ROUTE116, 24, 10
	waitstate
	release
	end

Debug_EventScript_Dreamwake_RusturfReady::
	setflag FLAG_HIDE_ROUTE_116_WANDAS_BOYFRIEND
	clearflag FLAG_HIDE_RUSTURF_TUNNEL_WANDAS_BOYFRIEND
	clearflag FLAG_HIDE_RUSTURF_TUNNEL_WANDA
	return

@ Dreamwake: unlock Portable PC, fill the Items pocket, and gift a Rare Candy to verify overflow to PC Storage.
Debug_EventScript_Dreamwake_PortablePCTest::
	lock
	setflag FLAG_SYS_POKEMON_GET
	callnative Debug_FillItemsPocket
	giveitem ITEM_RARE_CANDY, 1
	msgbox Debug_Text_Dreamwake_PortablePCTestDone, MSGBOX_DEFAULT
	release
	end

Debug_Text_Dreamwake_PortablePCTestDone:
	.string "Open START > PC to check POKéMON\n"
	.string "Storage and Item Storage!$"

Debug_EventScript_Dreamwake_GiveHM01::
	additem ITEM_HM01
	return

Debug_EventScript_Dreamwake_GiveHM02::
	additem ITEM_HM02
	return

Debug_EventScript_Dreamwake_GiveHM03::
	additem ITEM_HM03
	return

Debug_EventScript_Dreamwake_GiveHM04::
	additem ITEM_HM04
	return

Debug_EventScript_Dreamwake_GiveHM05::
	additem ITEM_HM05
	return

Debug_EventScript_Dreamwake_GiveHM06::
	additem ITEM_HM06
	return

Debug_EventScript_Dreamwake_GiveHM07::
	additem ITEM_HM07
	return

Debug_EventScript_Dreamwake_GiveHM08::
	additem ITEM_HM08
	return

Debug_EventScript_Dreamwake_StealOrbs::
	setvar VAR_MT_PYRE_STATE, 1
	setflag FLAG_HIDE_MT_PYRE_SUMMIT_ARCHIE
	setflag FLAG_HIDE_MT_PYRE_SUMMIT_MAXIE
	setflag FLAG_HIDE_MT_PYRE_SUMMIT_TEAM_AQUA
	return

@ Dreamwake: test Dream Network fast-travel. Gives the Lucid Lens, clears 3 dreams
@ (Whispering Woods, First Sundial, Fields of Rest), sets Badges 1-6 + Mt. Pyre state,
@ and warps to The First Sundial rift on Route 111.
Debug_EventScript_Dreamwake_DreamNetworkTest::
	setflag FLAG_RECEIVED_LUCID_LENS
	checkitem ITEM_LUCID_LENS
	call_if_eq VAR_RESULT, FALSE, Debug_EventScript_Dreamwake_GiveLucidLens
	setflag FLAG_BADGE01_GET
	setflag FLAG_BADGE02_GET
	setflag FLAG_BADGE03_GET
	setflag FLAG_BADGE04_GET
	setflag FLAG_BADGE05_GET
	setflag FLAG_BADGE06_GET
	call_if_lt VAR_MT_PYRE_STATE, 1, Debug_EventScript_Dreamwake_StealOrbs
	setflag FLAG_DREAM_WOODS_COMPLETE
	setflag FLAG_DREAM_SUNDIAL_COMPLETE
	setflag FLAG_DREAM_FIELDS_COMPLETE
	warp MAP_ROUTE111, 27, 89
	waitstate
	release
	end

Debug_EventScript_Dreamwake_GoSundial::
	warp MAP_ROUTE111, 27, 89
	waitstate
	release
	end

Debug_EventScript_Dreamwake_GoWard::
	warp MAP_ROUTE119_WEATHER_INSTITUTE_2F, 6, 5
	waitstate
	release
	end

Debug_EventScript_Dreamwake_GoSaint::
	warp MAP_ROUTE120, 36, 87
	waitstate
	release
	end

Debug_Text_Dreamwake_GoSundial:
	.string "Go to The First Sundial rift\n"
	.string "(Desert Ruins door)?$"

Debug_Text_Dreamwake_GoWard:
	.string "Go to The Lantern Ward rift\n"
	.string "(Sleep Institute 2F)?$"

Debug_Text_Dreamwake_GoSaint:
	.string "Go to The Saint's Dream rift\n"
	.string "(Dozecub's shrine)? NO = Memorial.$"

Debug_CheckSaveBlock::
	callnative CheckSaveBlock1Size
	msgbox Debug_SaveBlock1Size, MSGBOX_DEFAULT
	callnative CheckSaveBlock2Size
	msgbox Debug_SaveBlock2Size, MSGBOX_DEFAULT
	callnative CheckSaveBlock3Size
	msgbox Debug_SaveBlock3Size, MSGBOX_DEFAULT
	callnative CheckPokemonStorageSize
	msgbox Debug_PokemonStorageSize, MSGBOX_DEFAULT
	release
	end

Debug_SaveBlock1Size::
	.string "SaveBlock1 size: {STR_VAR_1}b/{STR_VAR_2}b.\n"
	.string "Free space: {STR_VAR_3}b.$"

Debug_SaveBlock2Size::
	.string "SaveBlock2 size: {STR_VAR_1}b/{STR_VAR_2}b.\n"
	.string "Free space: {STR_VAR_3}b.$"

Debug_SaveBlock3Size::
	.string "SaveBlock3 size: {STR_VAR_1}b/{STR_VAR_2}b.\n"
	.string "Free space: {STR_VAR_3}b.$"

Debug_PokemonStorageSize::
	.string "{PKMN}Storage size: {STR_VAR_1}b/{STR_VAR_2}b.\n"
	.string "Free space: {STR_VAR_3}b.$"

Debug_CheckROMSpace::
	callnative CheckROMSize
	msgbox Debug_ROMSize, MSGBOX_DEFAULT
	release
	end

Debug_ROMSize::
	.string "ROM size: {STR_VAR_1}MB/32MB.\n"
	.string "Free space: {STR_VAR_2}MB.$"

Debug_HatchAnEgg::
	lockall
	getpartysize
	goto_if_eq VAR_RESULT, 0, Debug_NoPokemon
	special ChoosePartyMon
	goto_if_ge VAR_0x8004, PARTY_SIZE, Debug_HatchAnEgg_End
	specialvar VAR_RESULT, ScriptGetPartyMonSpecies
	goto_if_ne VAR_RESULT, SPECIES_EGG, DebugScript_HatchAnEgg_CantForceHatch
	special EggHatch
Debug_HatchAnEgg_End::
	releaseall
	end

Debug_NoPokemon::
	msgbox DebugScript_Text_EmptyParty, MSGBOX_DEFAULT
	releaseall
	end

DebugScript_HatchAnEgg_CantForceHatch::
	msgbox DebugScript_HatchAnEgg_Text_NotAnEgg, MSGBOX_DEFAULT
	releaseall
	end

DebugScript_Text_EmptyParty::
	.string "You have no Pokémon nor Eggs.$"

DebugScript_HatchAnEgg_Text_NotAnEgg::
	.string "That's not a Pokémon Egg.$"

DebugScript_ZeroDaycareMons::
	msgbox DebugText_DaycareNoPokemon, MSGBOX_DEFAULT
	releaseall
	end

DebugScript_OneDaycareMons::
	msgbox DebugText_DaycareOnePokemon, MSGBOX_DEFAULT
	releaseall
	end

DebugScript_DaycareMonsNotCompatible::
	msgbox DebugText_DaycarePokemonNotCompatible, MSGBOX_DEFAULT
	releaseall
	end

DebugText_DaycareNoPokemon:
	.string "You have no Pokémon at Daycare.$"

DebugText_DaycareOnePokemon:
	.string "You have only one Pokémon at Daycare.$"

DebugText_DaycarePokemonNotCompatible:
	.string "Your Pokémon at Daycare can't\nhave babies together!$"

Debug_ShowExpansionVersion::
	callnative BufferExpansionVersion
	msgbox Debug_ExpansionVersion, MSGBOX_DEFAULT
	release
	end

Debug_ExpansionVersion:
	.string "pokeemerald-expansion {STR_VAR_1}$"

Debug_Follower_NPC_Not_Enabled::
	msgbox Debug_Enable_To_Use_Follower_NPCs, MSGBOX_DEFAULT
	release
	end

Debug_Enable_To_Use_Follower_NPCs:
	.string "Feature unavailable.\nSet FNPC_ENABLE_NPC_FOLLOWERS to\lTRUE in 'include/config/follower_npc.h'.$"

Debug_Follower_NPC_Event_Script::
	lock
	facefollowernpc
	msgbox Debug_Follower_NPC_Test_Message, MSGBOX_DEFAULT
	releaseall
	end

Debug_Follower_NPC_Test_Message:
	.string "This is a Follower NPC test.$"

Debug_EventScript_Mining_Minigame::
	fadescreen FADE_TO_BLACK
	special StartMining
	release
	end

Debug_EventScript_Steven_Multi::
	call MossdeepCity_SpaceCenter_2F_EventScript_ChoosePartyForMultiBattle
	release
	end

Debug_EventScript_WallyTutorial::
	special SavePlayerParty
	special LoadWallyZigzagoon
	special StartWallyTutorialBattle
	special LoadPlayerParty
	release
	end

Debug_BerryPestsDisabled::
	msgbox DebugText_BerryPestsDisabled, MSGBOX_DEFAULT
	release
	end

DebugText_BerryPestsDisabled:
	.string "OW_BERRY_PESTS is disabled.\n"
	.string "Unable to force pests onto berry trees.$"

Debug_BerryWeedsDisabled::
	msgbox DebugText_BerryWeedsDisabled, MSGBOX_DEFAULT
	release
	end

DebugText_BerryWeedsDisabled:
	.string "OW_BERRY_WEEDS is disabled.\n"
	.string "Unable to force weeds onto berry trees.$"

Debug_EventScript_InflictStatus1::
	lockall
	getpartysize
	goto_if_eq VAR_RESULT, 0, Debug_NoPokemon
	dynmultipush Debug_EventScript_InflictStatus1_Text_Single, 0
	dynmultipush Debug_EventScript_InflictStatus1_Text_PartyWide, 1
	dynmultipush Debug_EventScript_InflictStatus1_Text_Close, 2
	dynmultistack 0, 0, FALSE, 3 FALSE, 0, NULL
	switch VAR_RESULT
	case 0, Debug_EventScript_InflictStatus1_Single
	case 1, Debug_EventScript_InflictStatus1_Party
	case 2, Debug_EventScript_InflictStatus1_Close
Debug_EventScript_InflictStatus1_Close:
	releaseall
	end

Debug_EventScript_InflictStatus1_Single:
	special ChoosePartyMon
	goto_if_ge VAR_0x8004, PARTY_SIZE, Debug_EventScript_InflictStatus1_Close
	specialvar VAR_RESULT, ScriptGetPartyMonSpecies
	goto_if_eq VAR_RESULT, SPECIES_EGG, Debug_EventScript_InflictStatus1_Close
	dynmultipush Debug_EventScript_InflictStatus1_Text_Poison, 0
	dynmultipush Debug_EventScript_InflictStatus1_Text_Paralysis, 1
	dynmultipush Debug_EventScript_InflictStatus1_Text_Sleep, 2
	dynmultipush Debug_EventScript_InflictStatus1_Text_Burn, 3
	dynmultipush Debug_EventScript_InflictStatus1_Text_Freeze, 4
	dynmultipush Debug_EventScript_InflictStatus1_Text_Frostbite, 5
	dynmultipush Debug_EventScript_InflictStatus1_Text_Close, 6
	dynmultistack 0, 0, FALSE, 7, FALSE, 0, NULL
	switch VAR_RESULT
	case 0, Debug_EventScript_InflictStatus1_Single_Poison
	case 1, Debug_EventScript_InflictStatus1_Single_Paralysis
	case 2, Debug_EventScript_InflictStatus1_Single_Sleep
	case 3, Debug_EventScript_InflictStatus1_Single_Burn
	case 4, Debug_EventScript_InflictStatus1_Single_Freeze
	case 5, Debug_EventScript_InflictStatus1_Single_Frostbite
	case 6, Debug_EventScript_InflictStatus1_Close
	case MULTI_B_PRESSED, Debug_EventScript_InflictStatus1_Close
	releaseall
	end

Debug_EventScript_KoPokemon::
	special ChoosePartyMon
	goto_if_ge VAR_0x8004, PARTY_SIZE, Debug_EventScript_InflictStatus1_Close
	specialvar VAR_RESULT, ScriptGetPartyMonSpecies
	goto_if_eq VAR_RESULT, SPECIES_EGG, Debug_EventScript_InflictStatus1_Close
	setko VAR_0x8004
	releaseall
	end

Debug_EventScript_SetHiddenNature::
	special ChoosePartyMon
	goto_if_ge VAR_0x8004, PARTY_SIZE, Debug_EventScript_InflictStatus1_Close
	specialvar VAR_RESULT, ScriptGetPartyMonSpecies
	goto_if_eq VAR_RESULT, SPECIES_EGG, Debug_EventScript_InflictStatus1_Close
	dynmultipush Debug_EventScript_ChangeNature_Text_Hardy, 0
	dynmultipush Debug_EventScript_ChangeNature_Text_Lonely, 1
	dynmultipush Debug_EventScript_ChangeNature_Text_Brave, 2
	dynmultipush Debug_EventScript_ChangeNature_Text_Adamant, 3
	dynmultipush Debug_EventScript_ChangeNature_Text_Naughty, 4
	dynmultipush Debug_EventScript_ChangeNature_Text_Bold, 5
	dynmultipush Debug_EventScript_ChangeNature_Text_Docile, 6
	dynmultipush Debug_EventScript_ChangeNature_Text_Relaxed, 7
	dynmultipush Debug_EventScript_ChangeNature_Text_Impish, 8
	dynmultipush Debug_EventScript_ChangeNature_Text_Lax, 9
	dynmultipush Debug_EventScript_ChangeNature_Text_Timid, 10
	dynmultipush Debug_EventScript_ChangeNature_Text_Hasty, 11
	dynmultipush Debug_EventScript_ChangeNature_Text_Serious, 12
	dynmultipush Debug_EventScript_ChangeNature_Text_Jolly, 13
	dynmultipush Debug_EventScript_ChangeNature_Text_Naive, 14
	dynmultipush Debug_EventScript_ChangeNature_Text_Modest, 15
	dynmultipush Debug_EventScript_ChangeNature_Text_Mild, 16
	dynmultipush Debug_EventScript_ChangeNature_Text_Quiet, 17
	dynmultipush Debug_EventScript_ChangeNature_Text_Bashful, 18
	dynmultipush Debug_EventScript_ChangeNature_Text_Rash, 19
	dynmultipush Debug_EventScript_ChangeNature_Text_Calm, 20
	dynmultipush Debug_EventScript_ChangeNature_Text_Gentle, 21
	dynmultipush Debug_EventScript_ChangeNature_Text_Sassy, 22
	dynmultipush Debug_EventScript_ChangeNature_Text_Careful, 23
	dynmultipush Debug_EventScript_ChangeNature_Text_Quirky, 24
	dynmultistack 0, 0, TRUE, 7, FALSE, 0, NULL
	switch VAR_RESULT
	case MULTI_B_PRESSED, Debug_EventScript_InflictStatus1_Close
	special SetHiddenNature
	releaseall
	end

Debug_EventScript_SetAbility::
	special ChoosePartyMon
	callnative DebugNative_GetAbilityNames
	dynmultipush gStringVar1, 0
	dynmultipush gStringVar2, 1
	dynmultipush gStringVar3, 2
	dynmultistack 0, 0, FALSE, 3 FALSE, 0, NULL
	switch VAR_RESULT
	case MULTI_B_PRESSED, Debug_EventScript_SetAbilityClose
	special SetAbility
Debug_EventScript_SetAbilityClose:
	releaseall
	end

Debug_EventScript_SetFriendship::
	special ChoosePartyMon
	callnative DebugNative_Party_SetFriendship
	releaseall
	end

Debug_EventScript_GivePokerus::
	special ChoosePartyMon
	callnative DebugNative_Party_SetPokerus
	releaseall
	end

Debug_EventScript_InflictStatus1_Single_Poison:
	setstatus1 STATUS1_POISON, VAR_0x8004
	releaseall
	end

Debug_EventScript_InflictStatus1_Single_Paralysis:
	setstatus1 STATUS1_PARALYSIS, VAR_0x8004
	releaseall
	end

Debug_EventScript_InflictStatus1_Single_Sleep:
	setstatus1 STATUS1_SLEEP, VAR_0x8004
	releaseall
	end

Debug_EventScript_InflictStatus1_Single_Burn:
	setstatus1 STATUS1_BURN, VAR_0x8004
	releaseall
	end

Debug_EventScript_InflictStatus1_Single_Freeze:
	setstatus1 STATUS1_FREEZE, VAR_0x8004
	releaseall
	end

Debug_EventScript_InflictStatus1_Single_Frostbite:
	setstatus1 STATUS1_FROSTBITE, VAR_0x8004
	releaseall
	end

Debug_EventScript_InflictStatus1_Party:
	dynmultipush Debug_EventScript_InflictStatus1_Text_Poison, 0
	dynmultipush Debug_EventScript_InflictStatus1_Text_Paralysis, 1
	dynmultipush Debug_EventScript_InflictStatus1_Text_Sleep, 2
	dynmultipush Debug_EventScript_InflictStatus1_Text_Burn, 3
	dynmultipush Debug_EventScript_InflictStatus1_Text_Freeze, 4
	dynmultipush Debug_EventScript_InflictStatus1_Text_Frostbite, 5
	dynmultipush Debug_EventScript_InflictStatus1_Text_Close, 6
	dynmultistack 0, 0, FALSE, 7, FALSE, 0, NULL
	switch VAR_RESULT
	case 0, Debug_EventScript_InflictStatus1_Party_Poison
	case 1, Debug_EventScript_InflictStatus1_Party_Paralysis
	case 2, Debug_EventScript_InflictStatus1_Party_Sleep
	case 3, Debug_EventScript_InflictStatus1_Party_Burn
	case 4, Debug_EventScript_InflictStatus1_Party_Freeze
	case 5, Debug_EventScript_InflictStatus1_Party_Frostbite
	case 6, Debug_EventScript_InflictStatus1_Close
	case MULTI_B_PRESSED, Debug_EventScript_InflictStatus1_Close
	releaseall
	end

Debug_EventScript_InflictStatus1_Party_Poison:
	setstatus1 STATUS1_POISON, PARTY_SIZE
	releaseall
	end

Debug_EventScript_InflictStatus1_Party_Paralysis:
	setstatus1 STATUS1_PARALYSIS, PARTY_SIZE
	releaseall
	end

Debug_EventScript_InflictStatus1_Party_Sleep:
	setstatus1 STATUS1_SLEEP, PARTY_SIZE
	releaseall
	end

Debug_EventScript_InflictStatus1_Party_Burn:
	setstatus1 STATUS1_BURN, PARTY_SIZE
	releaseall
	end

Debug_EventScript_InflictStatus1_Party_Freeze:
	setstatus1 STATUS1_FREEZE, PARTY_SIZE
	releaseall
	end

Debug_EventScript_InflictStatus1_Party_Frostbite:
	setstatus1 STATUS1_FROSTBITE, PARTY_SIZE
	releaseall
	end

Debug_EventScript_InflictStatus1_Text_Single:
	.string "Single$"

Debug_EventScript_InflictStatus1_Text_PartyWide:
	.string "Party-wide$"

Debug_EventScript_InflictStatus1_Text_Close:
	.string "Close$"

Debug_EventScript_InflictStatus1_Text_Poison:
	.string "Poison$"

Debug_EventScript_InflictStatus1_Text_Paralysis:
	.string "Paralysis$"

Debug_EventScript_InflictStatus1_Text_Sleep:
	.string "Sleep$"

Debug_EventScript_InflictStatus1_Text_Burn:
	.string "Burn$"

Debug_EventScript_InflictStatus1_Text_Freeze:
	.string "Freeze$"

Debug_EventScript_InflictStatus1_Text_Frostbite:
	.string "Frostbite$"

Debug_EventScript_InflictStatus1_Text_KO:
	.string "KO$"

Debug_EventScript_ChangeNature_Text_Hardy:
	.string "Hardy$"
Debug_EventScript_ChangeNature_Text_Lonely:
	.string "Lonely$"
Debug_EventScript_ChangeNature_Text_Brave:
	.string "Brave$"
Debug_EventScript_ChangeNature_Text_Adamant:
	.string "Adamant$"
Debug_EventScript_ChangeNature_Text_Naughty:
	.string "Naughty$"
Debug_EventScript_ChangeNature_Text_Bold:
	.string "Bold$"
Debug_EventScript_ChangeNature_Text_Docile:
	.string "Docile$"
Debug_EventScript_ChangeNature_Text_Relaxed:
	.string "Relaxed$"
Debug_EventScript_ChangeNature_Text_Impish:
	.string "Impish$"
Debug_EventScript_ChangeNature_Text_Lax:
	.string "Lax$"
Debug_EventScript_ChangeNature_Text_Timid:
	.string "Timid$"
Debug_EventScript_ChangeNature_Text_Hasty:
	.string "Hasty$"
Debug_EventScript_ChangeNature_Text_Serious:
	.string "Serious$"
Debug_EventScript_ChangeNature_Text_Jolly:
	.string "Jolly$"
Debug_EventScript_ChangeNature_Text_Naive:
	.string "Naive$"
Debug_EventScript_ChangeNature_Text_Modest:
	.string "Modest$"
Debug_EventScript_ChangeNature_Text_Mild:
	.string "Mild$"
Debug_EventScript_ChangeNature_Text_Quiet:
	.string "Quiet$"
Debug_EventScript_ChangeNature_Text_Bashful:
	.string "Bashful$"
Debug_EventScript_ChangeNature_Text_Rash:
	.string "Rash$"
Debug_EventScript_ChangeNature_Text_Calm:
	.string "Calm$"
Debug_EventScript_ChangeNature_Text_Gentle:
	.string "Gentle$"
Debug_EventScript_ChangeNature_Text_Sassy:
	.string "Sassy$"
Debug_EventScript_ChangeNature_Text_Careful:
	.string "Careful$"
Debug_EventScript_ChangeNature_Text_Quirky:
	.string "Quirky$"

Debug_EventScript_EWRAMCounters::
	callnative CheckEWRAMCounters
	msgbox Debug_EventScript_EWRAMCounters_Text, MSGBOX_DEFAULT
	release
	end

Debug_EventScript_EWRAMCounters_Text::
	.string "Follower Steps: {STR_VAR_1}.\n"
	.string "Fishing Chain: {STR_VAR_2}.$"

Debug_EventScript_FontTest_Text_1::
	.string "{FONT_SMALL_NARROWER}"                 @ Edit this to test your font
	.string "Angel Adept Blind Bodice Clique\n"
	.string "Coast Dunce Docile Enact Eosin\l"
	.string "Furlong Focal Gnome Gondola Human\l"
	.string "Hoist Inlet Iodine Justin Jocose\l"
	.string "Knoll Koala Linden Loads Milliner\l"
	.string "Modal Number Nodule Onset Oddball\l"
	.string "Pneumo Poncho Quanta Qophs Rhone\l"
	.string "Roman Snout Sodium Tundra Tocsin\l"
	.string "Uncle Udder Vulcan Vocal Whale\l"
	.string "Woman Xmas Xenon Yunnan Young\l"
	.string "Zloty Zodiac.$"

Debug_EventScript_FontTest_Text_2::
	.string "{FONT_SMALL_NARROWER}"                 @ Edit this to test your font
	.string "Angel angel adept for the nuance loads\n"
	.string "of the arena cocoa and quaalude. Blind\l"
	.string "blind bodice for the submit oboe of the\l"
	.string "club snob and abbot. Clique clique\l"
	.string "coast for the pouch loco of the franc\l"
	.string "assoc and accede. Dunce dunce docile\l"
	.string "for the loudness mastodon of the\l"
	.string "loud statehood and huddle.$"

Debug_EventScript_FontTest_Text_3::
	.string "{FONT_SMALL_NARROWER}"                 @ Edit this to test your font
	.string "Enact enact eosin for the quench coed\n"
	.string "of the pique canoe and bleep. Furlong\l"
	.string "furlong focal for the genuflect\l"
	.string "profound of the motif aloof and offers.\l"
	.string "Gnome gnome gondola for the impugn\l"
	.string "logos of the unplug analog and smuggle.\l"
	.string "Human human hoist for the buddhist\l"
	.string "alcohol of the riyadh caliph and\l"
	.string "bathhouse.$"

Debug_EventScript_FontTest_Text_4::
	.string "{FONT_SMALL_NARROWER}"                 @ Edit this to test your font
	.string "Inlet inlet iodine for the quince\n"
	.string "champion of the ennui scampi and shiite.\l"
	.string "Justin justin jocose for the djibouti\l"
	.string "sojourn of the oranj raj and hajjis.\l"
	.string "Knoll knoll koala for the banknote\l"
	.string "lookout of the dybbuk outlook and\l"
	.string "trekked. Linden linden loads for the\l"
	.string "ulna monolog of the consul menthol and\l"
	.string "shallot.$"

Debug_EventScript_FontTest_Text_5::
	.string "{FONT_SMALL_NARROWER}"                 @ Edit this to test your font
	.string "Milliner milliner modal for the alumna\n"
	.string "solomon of the album custom and summon.\l"
	.string "Number number nodule for the unmade\l"
	.string "economic of the shotgun bison and\l"
	.string "tunnel. Onset onset oddball for the\l"
	.string "abandon podium of the antiquo tempo\l"
	.string "and moonlit. Pneumo pneumo poncho for\l"
	.string "the dauphin opossum of the holdup\l"
	.string "bishop and supplies.$"

Debug_EventScript_FontTest_Text_6::
	.string "{FONT_SMALL_NARROWER}"                 @ Edit this to test your font
	.string "Quanta quanta qophs for the inquest\n"
	.string "sheqel of the cinq coq and suqqu. Rhone\l"
	.string "rhone roman for the burnt porous of the\l"
	.string "lemur clamor and carrot. Snout snout\l"
	.string "sodium for the ensnare bosom of the\l"
	.string "genus pathos and missing. Tundra\l"
	.string "tundra tocsin for the nutmeg isotope\l"
	.string "of the peasant ingot and ottoman.$"

Debug_EventScript_FontTest_Text_7::
	.string "{FONT_SMALL_NARROWER}"                 @ Edit this to test your font
	.string "Uncle uncle udder for the dunes cloud\n"
	.string "of the hindu thou and continuum. Vulcan\l"
	.string "vulcan vocal for the alluvial ovoid of\l"
	.string "the yugoslav chekhov and revved. Whale\l"
	.string "whale woman for the meanwhile blowout\l"
	.string "of the forepaw meadow and glowworm.\l"
	.string "Xmas xmas xenon for the bauxite\l"
	.string "doxology of the tableaux equinox and\l"
	.string "exxon.$"

Debug_EventScript_FontTest_Text_8::
	.string "{FONT_SMALL_NARROWER}"                 @ Edit this to test your font
	.string "Yunnan yunnan young for the dynamo\n"
	.string "coyote of the obloquy employ and\l"
	.string "sayyid. Zloty zloty zodiac for the gizmo\l"
	.string "ozone of the franz laissez and buzzing.$"


Debug_EventScript_FontTest_Text_9::                 @ Special thanks to Nintendo for this nice pangram to test other glyphs
	.string "{FONT_SMALL_NARROWER}"                 @ Edit this to test your font
	.string "42 × 138 = 5796.\n"
	.string "Mr Jock, TV quiz PhD: bags 20% fewer\l"
	.string "lynx at a café; voilà, they're “worth”\l"
	.string "♂1/♀1 = ¥1. That's 10 + 9 - 8 = 11\l"
	.string "Nintendo GBA can connect to a Nintendo\l"
	.string "GameCube console! He claimed-though I don't\l"
	.string "believe him-to have done so in an eyes-shut\l"
	.string "state…?$"

Debug_PrintFontTest::
	msgbox Debug_EventScript_FontTest_Text_1, MSGBOX_DEFAULT
	msgbox Debug_EventScript_FontTest_Text_2, MSGBOX_DEFAULT
	msgbox Debug_EventScript_FontTest_Text_3, MSGBOX_DEFAULT
	msgbox Debug_EventScript_FontTest_Text_4, MSGBOX_DEFAULT
	msgbox Debug_EventScript_FontTest_Text_5, MSGBOX_DEFAULT
	msgbox Debug_EventScript_FontTest_Text_6, MSGBOX_DEFAULT
	msgbox Debug_EventScript_FontTest_Text_7, MSGBOX_DEFAULT
	msgbox Debug_EventScript_FontTest_Text_8, MSGBOX_DEFAULT
	msgbox Debug_EventScript_FontTest_Text_9, MSGBOX_DEFAULT
	releaseall
	end

Debug_EventScript_FontTest::
	lockall
	goto Debug_PrintFontTest
@	goto_if_eq VAR_RESULT, 0, Debug_NoPokemon
@	dynmultipush Debug_EventScript_InflictStatus1_Text_Single, 0
@	dynmultipush Debug_EventScript_InflictStatus1_Text_PartyWide, 1
@	dynmultipush Debug_EventScript_InflictStatus1_Text_Close, 2
@	dynmultistack 0, 0, FALSE, 3 FALSE, 0, NULL
@	switch VAR_RESULT
@	case 0, Debug_EventScript_InflictStatus1_Single
@	case 1, Debug_EventScript_InflictStatus1_Party
@	case 2, Debug_EventScript_InflictStatus1_Close
@Debug_EventScript_InflictStatus1_Close:
@	releaseall
@	end

Debug_EventScript_TellTheTime::
	callnative DebugMenu_CalculateTime
	msgbox Debug_EventScript_TellTheTime_Text_0, MSGBOX_DEFAULT
	releaseall
	end

Debug_EventScript_PrintTimeOfDay::
	callnative DebugMenu_CalculateTimeOfDay
	msgbox DebugEventScript_PrintWeekday_Text_0, MSGBOX_DEFAULT
	releaseall
	end

Debug_EventScript_FakeRTCNotEnabled::
	msgbox Debug_EventScript_FakeRTCNotEnabled_Text_0, MSGBOX_DEFAULT
	releaseall
	end

Debug_EventScript_FakeRTCNotEnabled_Text_0:
	.string "You currently do not have Fake RTC\nenabled. Please enable it in include/\lconfig/overworld.h$"


Debug_EventScript_TellTheTime_Text_0:
	.string "Time and date:\n"
	.string "{STR_VAR_1}, {STR_VAR_2}:{STR_VAR_3}$"

DebugEventScript_PrintWeekday_Text_0:
	.string "Time of day: {STR_VAR_1}$"

Debug_EventScript_Dreamwake_DifficultyNuzlocke::
	lockall
	specialvar VAR_RESULT, Special_DreamwakeGetLevelCap
	buffernumberstring STR_VAR_1, VAR_RESULT
	dynmultichoice 0, 0, FALSE, 5, 0, DYN_MULTICHOICE_CB_NONE, Debug_Text_Dreamwake_DiffLevelCap, Debug_Text_Dreamwake_DiffBossItems, Debug_Text_Dreamwake_DiffNuzlocke, Debug_Text_Dreamwake_DiffResetNuz, Debug_Text_Dreamwake_DiffClose
	switch VAR_RESULT
	case 0, Debug_EventScript_Dreamwake_ToggleLevelCap
	case 1, Debug_EventScript_Dreamwake_ToggleBossItems
	case 2, Debug_EventScript_Dreamwake_ToggleNuzlocke
	case 3, Debug_EventScript_Dreamwake_ResetNuzlocke
	releaseall
	end

Debug_EventScript_Dreamwake_ToggleLevelCap::
	goto_if_set FLAG_LEVEL_CAP_ON, Debug_EventScript_Dreamwake_LevelCapOff
	setflag FLAG_LEVEL_CAP_ON
	specialvar VAR_RESULT, Special_DreamwakeGetLevelCap
	buffernumberstring STR_VAR_1, VAR_RESULT
	msgbox Debug_Text_Dreamwake_LevelCapEnabled, MSGBOX_DEFAULT
	releaseall
	end

Debug_EventScript_Dreamwake_LevelCapOff::
	clearflag FLAG_LEVEL_CAP_ON
	msgbox Debug_Text_Dreamwake_LevelCapDisabled, MSGBOX_DEFAULT
	releaseall
	end

Debug_EventScript_Dreamwake_ToggleBossItems::
	goto_if_set FLAG_BOSS_ITEM_LIMIT_ON, Debug_EventScript_Dreamwake_BossItemsOff
	setflag FLAG_BOSS_ITEM_LIMIT_ON
	msgbox Debug_Text_Dreamwake_BossItemsEnabled, MSGBOX_DEFAULT
	releaseall
	end

Debug_EventScript_Dreamwake_BossItemsOff::
	clearflag FLAG_BOSS_ITEM_LIMIT_ON
	msgbox Debug_Text_Dreamwake_BossItemsDisabled, MSGBOX_DEFAULT
	releaseall
	end

Debug_EventScript_Dreamwake_ToggleNuzlocke::
	goto_if_set FLAG_NUZLOCKE_MODE, Debug_EventScript_Dreamwake_NuzlockeOff
	setflag FLAG_NUZLOCKE_MODE
	msgbox Debug_Text_Dreamwake_NuzlockeEnabled, MSGBOX_DEFAULT
	releaseall
	end

Debug_EventScript_Dreamwake_NuzlockeOff::
	clearflag FLAG_NUZLOCKE_MODE
	msgbox Debug_Text_Dreamwake_NuzlockeDisabled, MSGBOX_DEFAULT
	releaseall
	end

Debug_EventScript_Dreamwake_ResetNuzlocke::
	special Special_DreamwakeResetNuzlockeData
	msgbox Debug_Text_Dreamwake_NuzlockeReset, MSGBOX_DEFAULT
	releaseall
	end

Debug_Text_Dreamwake_DiffLevelCap:
	.string "Toggle Level Cap (Cap: {STR_VAR_1})$"

Debug_Text_Dreamwake_DiffBossItems:
	.string "Toggle Boss Item Limit$"

Debug_Text_Dreamwake_DiffNuzlocke:
	.string "Toggle Nuzlocke Mode$"

Debug_Text_Dreamwake_DiffResetNuz:
	.string "Reset Nuzlocke Areas/Fallen$"

Debug_Text_Dreamwake_DiffClose:
	.string "Cancel$"

Debug_Text_Dreamwake_LevelCapEnabled:
	.string "Level Cap ON.\nCurrent level cap: {STR_VAR_1}.$"

Debug_Text_Dreamwake_LevelCapDisabled:
	.string "Level Cap OFF.$"

Debug_Text_Dreamwake_BossItemsEnabled:
	.string "Boss Item Limit ON (max 2 healing\nitems per boss battle).$"

Debug_Text_Dreamwake_BossItemsDisabled:
	.string "Boss Item Limit OFF.$"

Debug_Text_Dreamwake_NuzlockeEnabled:
	.string "Nuzlocke Mode ON.$"

Debug_Text_Dreamwake_NuzlockeDisabled:
	.string "Nuzlocke Mode OFF.$"

Debug_Text_Dreamwake_NuzlockeReset:
	.string "Cleared Nuzlocke encountered areas\nand fallen flags.$"

Debug_EventScript_Dreamwake_FiveStageTest::
	lockall
	setflag FLAG_BADGE02_GET
	clearflag FLAG_RECEIVED_BLANKIT_EGG
	givemon SPECIES_BLANKIT, 19, ITEM_EVIOLITE
	givemon SPECIES_AETHERON, 79, ITEM_EVIOLITE
	giveitem ITEM_RARE_CANDY, 5
	msgbox Debug_Text_Dreamwake_FiveStageReady, MSGBOX_DEFAULT
	warp MAP_DEWFORD_TOWN, 6, 17
	waitstate
	releaseall
	end

Debug_Text_Dreamwake_FiveStageReady:
	.string "5-stage line test ready!\p"
	.string "Badge 2 set, Blankit (Lv 19) and\n"
	.string "Aetheron (Lv 79) + 5 Rare Candies\l"
	.string "added. Talk to the Caretaker in\l"
	.string "Dewford for the Blankit Egg.$"

@ Dreamwake v2: the new TMs and held items, for testing.
Debug_EventScript_Dreamwake_MechanicsKit::
	lockall
	additem ITEM_TM_SILK_SNARE
	additem ITEM_TM_ECLIPSE_FEINT
	additem ITEM_TM_ARC_WELD
	additem ITEM_TM_THERMAL_TREMOR
	additem ITEM_TM_LUCID_RIBBON
	additem ITEM_TM_BRIAR_TONIC
	additem ITEM_TM_ASTRAL_LANTERN
	additem ITEM_TM_EQUINOX_ROAR
	additem ITEM_TM_CAFFEINATE
	additem ITEM_TM_REM_CYCLE
	additem ITEM_TM_LULLABY_PULSE
	additem ITEM_TM_RUDE_AWAKENING
	additem ITEM_TM_MIDNIGHT_TOLL
	additem ITEM_TM_SOLAR_SURGE
	additem ITEM_TM_WAKE_UP_CALL
	additem ITEM_ESPRESSO_SHOT
	additem ITEM_WEIGHTED_BLANKET
	additem ITEM_POCKET_SUNDIAL
	additem ITEM_ALARM_CHARM
	msgbox Debug_Text_Dreamwake_MechanicsKit, MSGBOX_DEFAULT
	releaseall
	end

Debug_Text_Dreamwake_MechanicsKit:
	.string "Got TM51-TM65 and the four new\nheld items.$"

@ Dreamwake: test Doubles-first battles. Use a test save, as this changes story flags.
Debug_EventScript_Dreamwake_DoublesTest::
	lockall
	getpartysize
	call_if_lt VAR_RESULT, 2, Debug_EventScript_Dreamwake_DoublesGiveMons
	special HealPlayerParty
	dynmultichoice 0, 0, FALSE, 4, 0, DYN_MULTICHOICE_CB_NONE, Debug_Text_Dreamwake_DoublesGym, Debug_Text_Dreamwake_DoublesOn, Debug_Text_Dreamwake_DoublesOff, Debug_Text_Dreamwake_DiffClose
	switch VAR_RESULT
	case 0, Debug_EventScript_Dreamwake_DoublesVisitGym
	case 1, Debug_EventScript_Dreamwake_DoublesEnable
	case 2, Debug_EventScript_Dreamwake_DoublesDisable
	releaseall
	end

Debug_EventScript_Dreamwake_DoublesGiveMons:
	givemon SPECIES_POOCHYENA, 12
	givemon SPECIES_ZIGZAGOON, 12
	return

@ Replays the Gym 1 explanation.
Debug_EventScript_Dreamwake_DoublesVisitGym::
	clearflag FLAG_NOCTARA_DOUBLES_EXPLAINED
	clearflag FLAG_BADGE01_GET
	warp MAP_RUSTBORO_CITY_GYM, 5, 19
	waitstate
	releaseall
	end

Debug_EventScript_Dreamwake_DoublesEnable::
	setflag FLAG_NOCTARA_DOUBLES_EXPLAINED
	setflag FLAG_BADGE01_GET
	msgbox Debug_Text_Dreamwake_DoublesEnabled, MSGBOX_DEFAULT
	releaseall
	end

Debug_EventScript_Dreamwake_DoublesDisable::
	clearflag FLAG_NOCTARA_DOUBLES_EXPLAINED
	clearflag FLAG_BADGE01_GET
	msgbox Debug_Text_Dreamwake_DoublesDisabled, MSGBOX_DEFAULT
	releaseall
	end

Debug_Text_Dreamwake_DoublesGym:
	.string "Warp to Gym 1 (replay rule)$"

Debug_Text_Dreamwake_DoublesOn:
	.string "Doubles ON + Badge 1$"

Debug_Text_Dreamwake_DoublesOff:
	.string "Doubles OFF, no Badge 1$"

Debug_Text_Dreamwake_DoublesEnabled:
	.string "Trainers and wild grass can now\n"
	.string "start Double Battles.$"

Debug_Text_Dreamwake_DoublesDisabled:
	.string "Back to Single Battles.$"

@ Dreamwake: test Mega Evolution. "MEGA TEAM" gives the Mega Ring and three holders
@ (press START on the move menu). "BADGE 5 GIFT" replays the story gift. "ROOFTOP"
@ warps to the stone dealer and egg breeder with money to spend.
Debug_EventScript_Dreamwake_MegaEvolutionTest::
	lockall
	dynmultichoice 0, 0, FALSE, 4, 0, DYN_MULTICHOICE_CB_NONE, Debug_Text_Dreamwake_MegaTeam, Debug_Text_Dreamwake_MegaGift, Debug_Text_Dreamwake_MegaRooftop, Debug_Text_Dreamwake_MegaClose
	switch VAR_RESULT
	case 0, Debug_EventScript_Dreamwake_MegaTeam
	case 1, Debug_EventScript_Dreamwake_MegaGift
	case 2, Debug_EventScript_Dreamwake_MegaRooftop
	releaseall
	end

Debug_EventScript_Dreamwake_MegaTeam::
	call Debug_EventScript_Dreamwake_MegaRing
	givemon SPECIES_GARDEVOIR, 50, ITEM_GARDEVOIRITE
	givemon SPECIES_MANECTRIC, 50, ITEM_MANECTITE
	givemon SPECIES_LUCARIO, 50, ITEM_LUCARIONITE
	givemon SPECIES_KYUURION, 50, ITEM_KYUURIONITE
	givemon SPECIES_BEHEMOSS, 50, ITEM_BEHEMOSSITE
	givemon SPECIES_VOLTEILLE, 50, ITEM_VOLTEILLITE
	msgbox Debug_Text_Dreamwake_MegaReady, MSGBOX_DEFAULT
	releaseall
	end

Debug_EventScript_Dreamwake_MegaGift::
	clearflag FLAG_RECEIVED_MEGA_RING
	call Dreamwake_EventScript_GiveMegaRing
	releaseall
	end

Debug_EventScript_Dreamwake_MegaRooftop::
	call Debug_EventScript_Dreamwake_MegaRing
	addmoney 200000
	warp MAP_LILYCOVE_CITY_DEPARTMENT_STORE_ROOFTOP, 3, 3
	waitstate
	releaseall
	end

Debug_EventScript_Dreamwake_MegaRing::
	checkitem ITEM_MEGA_RING
	goto_if_eq VAR_RESULT, TRUE, Debug_EventScript_Dreamwake_MegaRingEnd
	additem ITEM_MEGA_RING
Debug_EventScript_Dreamwake_MegaRingEnd::
	return

Debug_Text_Dreamwake_MegaTeam:
	.string "MEGA TEAM$"

Debug_Text_Dreamwake_MegaGift:
	.string "BADGE 5 GIFT$"

Debug_Text_Dreamwake_MegaRooftop:
	.string "ROOFTOP$"

Debug_Text_Dreamwake_MegaClose:
	.string "CLOSE$"

Debug_Text_Dreamwake_MegaReady:
	.string "MEGA RING and holders added.\n"
	.string "Press START on the move menu.$"


@ Dreamwake: Badge 3, fresh Sub-Station Zero quest, warp beside the lift Lineman in Voltworks.
Debug_EventScript_Dreamwake_SubStationZero::
	setflag FLAG_BADGE01_GET
	setflag FLAG_BADGE02_GET
	setflag FLAG_BADGE03_GET
	setflag FLAG_DEFEATED_MAUVILLE_GYM
	setflag FLAG_DREAM_GAUNTLET_GYM3_CLEARED
	setflag FLAG_SYS_B_DASH
	setvar VAR_NEW_MAUVILLE_STATE, 0
	checkitem ITEM_BASEMENT_KEY
	call_if_eq VAR_RESULT, FALSE, Debug_EventScript_Dreamwake_GiveBasementKey
	setflag FLAG_GOT_BASEMENT_KEY_FROM_WATTSON
	warp MAP_MAUVILLE_CITY, 17, 6
	waitstate
	release
	end

Debug_EventScript_Dreamwake_GiveBasementKey::
	additem ITEM_BASEMENT_KEY
	return

Debug_EventScript_Dreamwake_DreamGymGauntlets::
	lockall
	dynmultichoice 0, 0, FALSE, 6, 0, DYN_MULTICHOICE_CB_NONE, Debug_Text_Gauntlet1, Debug_Text_Gauntlet2, Debug_Text_Gauntlet3, Debug_Text_Gauntlet4, Debug_Text_Gauntlet5, Debug_Text_Gauntlet6, Debug_Text_Gauntlet7, Debug_Text_Gauntlet8, Debug_Text_GauntletClearAll, Debug_Text_GauntletSetAll, Debug_Text_GauntletClose
	switch VAR_RESULT
	case 0, Debug_EventScript_Dreamwake_Gauntlet1
	case 1, Debug_EventScript_Dreamwake_Gauntlet2
	case 2, Debug_EventScript_Dreamwake_Gauntlet3
	case 3, Debug_EventScript_Dreamwake_Gauntlet4
	case 4, Debug_EventScript_Dreamwake_Gauntlet5
	case 5, Debug_EventScript_Dreamwake_Gauntlet6
	case 6, Debug_EventScript_Dreamwake_Gauntlet7
	case 7, Debug_EventScript_Dreamwake_Gauntlet8
	case 8, Debug_EventScript_Dreamwake_GauntletClearAll
	case 9, Debug_EventScript_Dreamwake_GauntletSetAll
	releaseall
	end

Debug_EventScript_Dreamwake_Gauntlet1::
	call DreamGymGauntlet_EventScript_Gym1
	releaseall
	end

Debug_EventScript_Dreamwake_Gauntlet2::
	call DreamGymGauntlet_EventScript_Gym2
	releaseall
	end

Debug_EventScript_Dreamwake_Gauntlet3::
	call DreamGymGauntlet_EventScript_Gym3
	releaseall
	end

Debug_EventScript_Dreamwake_Gauntlet4::
	call DreamGymGauntlet_EventScript_Gym4
	releaseall
	end

Debug_EventScript_Dreamwake_Gauntlet5::
	call DreamGymGauntlet_EventScript_Gym5
	releaseall
	end

Debug_EventScript_Dreamwake_Gauntlet6::
	call DreamGymGauntlet_EventScript_Gym6
	releaseall
	end

Debug_EventScript_Dreamwake_Gauntlet7::
	call DreamGymGauntlet_EventScript_Gym7
	releaseall
	end

Debug_EventScript_Dreamwake_Gauntlet8::
	call DreamGymGauntlet_EventScript_Gym8
	releaseall
	end

Debug_EventScript_Dreamwake_GauntletClearAll::
	clearflag FLAG_DREAM_GAUNTLET_GYM1_CLEARED
	clearflag FLAG_DREAM_GAUNTLET_GYM2_CLEARED
	clearflag FLAG_DREAM_GAUNTLET_GYM3_CLEARED
	clearflag FLAG_DREAM_GAUNTLET_GYM4_CLEARED
	clearflag FLAG_DREAM_GAUNTLET_GYM5_CLEARED
	clearflag FLAG_DREAM_GAUNTLET_GYM6_CLEARED
	clearflag FLAG_DREAM_GAUNTLET_GYM7_CLEARED
	clearflag FLAG_DREAM_GAUNTLET_GYM8_CLEARED
	msgbox Debug_Text_GauntletFlagsCleared, MSGBOX_DEFAULT
	releaseall
	end

Debug_EventScript_Dreamwake_GauntletSetAll::
	setflag FLAG_DREAM_GAUNTLET_GYM1_CLEARED
	setflag FLAG_DREAM_GAUNTLET_GYM2_CLEARED
	setflag FLAG_DREAM_GAUNTLET_GYM3_CLEARED
	setflag FLAG_DREAM_GAUNTLET_GYM4_CLEARED
	setflag FLAG_DREAM_GAUNTLET_GYM5_CLEARED
	setflag FLAG_DREAM_GAUNTLET_GYM6_CLEARED
	setflag FLAG_DREAM_GAUNTLET_GYM7_CLEARED
	setflag FLAG_DREAM_GAUNTLET_GYM8_CLEARED
	msgbox Debug_Text_GauntletFlagsSet, MSGBOX_DEFAULT
	releaseall
	end

Debug_Text_Gauntlet1:
	.string "BADGE 1 GAUNTLET$"

Debug_Text_Gauntlet2:
	.string "BADGE 2 GAUNTLET$"

Debug_Text_Gauntlet3:
	.string "BADGE 3 GAUNTLET$"

Debug_Text_Gauntlet4:
	.string "BADGE 4 GAUNTLET$"

Debug_Text_Gauntlet5:
	.string "BADGE 5 GAUNTLET$"

Debug_Text_Gauntlet6:
	.string "BADGE 6 GAUNTLET$"

Debug_Text_Gauntlet7:
	.string "BADGE 7 GAUNTLET$"

Debug_Text_Gauntlet8:
	.string "BADGE 8 GAUNTLET$"

Debug_Text_GauntletClearAll:
	.string "CLEAR ALL FLAGS$"

Debug_Text_GauntletSetAll:
	.string "SET ALL FLAGS$"

Debug_Text_GauntletClose:
	.string "CLOSE$"

Debug_Text_GauntletFlagsCleared:
	.string "All 8 Dream Gym Gauntlet flags\n"
	.string "were cleared.$"

Debug_Text_GauntletFlagsSet:
	.string "All 8 Dream Gym Gauntlet flags\n"
	.string "were set.$"

Debug_EventScript_Dreamwake_NoctaraE4Rematch::
	lockall
	msgbox Debug_Text_Dreamwake_E4RematchPrompt, MSGBOX_DEFAULT
	dynmultichoice 0, 0, FALSE, 5, 0, DYN_MULTICHOICE_CB_NONE, Debug_Text_Dreamwake_E4LobbyGauntlet, Debug_Text_Dreamwake_E4Room1, Debug_Text_Dreamwake_E4Champion, Debug_Text_Dreamwake_TowerRematch, Debug_Text_Dreamwake_DiffClose
	switch VAR_RESULT
	case 0, Debug_EventScript_Dreamwake_WarpLeagueLobby
	case 1, Debug_EventScript_Dreamwake_WarpNoctaraE4
	case 2, Debug_EventScript_Dreamwake_WarpChampion
	case 3, Debug_EventScript_Dreamwake_WarpTowerLobby
	releaseall
	end

Debug_EventScript_Dreamwake_WarpLeagueLobby::
	setflag FLAG_BADGE01_GET
	setflag FLAG_BADGE02_GET
	setflag FLAG_BADGE03_GET
	setflag FLAG_BADGE04_GET
	setflag FLAG_BADGE05_GET
	setflag FLAG_BADGE06_GET
	setflag FLAG_BADGE07_GET
	setflag FLAG_BADGE08_GET
	clearflag FLAG_ENTERED_ELITE_FOUR
	clearflag FLAG_CLASSIC_E4_GAUNTLET_CLEARED
	cleartrainerflag TRAINER_DREAM_E4_AGATHA
	cleartrainerflag TRAINER_DREAM_E4_KAREN
	cleartrainerflag TRAINER_DREAM_E4_PHOEBE
	cleartrainerflag TRAINER_DREAM_E4_LANCE
	warp MAP_EVER_GRANDE_CITY_POKEMON_LEAGUE_1F, 9, 6
	waitstate
	releaseall
	end

Debug_EventScript_Dreamwake_WarpNoctaraE4::
	setflag FLAG_BADGE06_GET
	setflag FLAG_CLASSIC_E4_GAUNTLET_CLEARED
	setflag FLAG_ENTERED_ELITE_FOUR
	clearflag FLAG_DEFEATED_ELITE_4_SIDNEY
	clearflag FLAG_DEFEATED_ELITE_4_PHOEBE
	clearflag FLAG_DEFEATED_ELITE_4_GLACIA
	clearflag FLAG_DEFEATED_ELITE_4_DRAKE
	setvar VAR_ELITE_4_STATE, 0
	warp MAP_EVER_GRANDE_CITY_SIDNEYS_ROOM, 6, 12
	waitstate
	releaseall
	end

Debug_EventScript_Dreamwake_WarpChampion::
	warp MAP_EVER_GRANDE_CITY_CHAMPIONS_ROOM, 6, 12
	waitstate
	releaseall
	end

Debug_EventScript_Dreamwake_WarpTowerLobby::
	setflag FLAG_SYS_GAME_CLEAR
	warp MAP_BATTLE_FRONTIER_BATTLE_TOWER_LOBBY, 8, 9
	waitstate
	releaseall
	end

Debug_Text_Dreamwake_E4RematchPrompt:
	.string "Noctara E4 & Dream Rematch test.\n"
	.string "Where would you like to warp?$"

Debug_Text_Dreamwake_E4LobbyGauntlet:
	.string "League Lobby (E4 Gauntlet)$"

Debug_Text_Dreamwake_E4Room1:
	.string "Noctara E4 1 (Vera)$"

Debug_Text_Dreamwake_E4Champion:
	.string "Champion Room (Solaris)$"

Debug_Text_Dreamwake_TowerRematch:
	.string "Twilight Tower Rematches$"

@ Dreamwake: test the Slumber Ward lantern puzzle. Resets the three night
@ watch, gives a team, and warps to the landing inside the Lullaby Sanctuary.
Debug_EventScript_Dreamwake_LullabySanctuary::
	setflag FLAG_BADGE01_GET
	setflag FLAG_BADGE05_GET
	setflag FLAG_HIDE_AQUA_HIDEOUT_1F_GRUNT_1_BLOCKING_ENTRANCE
	setflag FLAG_HIDE_AQUA_HIDEOUT_1F_GRUNT_2_BLOCKING_ENTRANCE
	clearflag FLAG_HIDE_AQUA_HIDEOUT_GRUNTS
	cleartrainerflag TRAINER_SANCTUARY_WATCH_1
	cleartrainerflag TRAINER_SANCTUARY_WATCH_2
	cleartrainerflag TRAINER_SANCTUARY_WATCH_3
	givemon SPECIES_FAEXEN, 45
	givemon SPECIES_BOKKENBARK, 45
	warp MAP_AQUA_HIDEOUT_1F, 13, 24
	waitstate
	release
	end

@ Dreamwake: test the breaker puzzle and the Daybreak Engine. Puts Dawson and
@ the Linemen back, gives a team, and warps to the top floor of the Vault.
Debug_EventScript_Dreamwake_DawnwatchVault::
	setflag FLAG_BADGE01_GET
	setflag FLAG_BADGE05_GET
	clearflag FLAG_GROUDON_AWAKENED_MAGMA_HIDEOUT
	clearflag FLAG_HIDE_MAGMA_HIDEOUT_GRUNTS
	clearflag FLAG_HIDE_MAGMA_HIDEOUT_4F_GROUDON_ASLEEP
	setflag FLAG_HIDE_MAGMA_HIDEOUT_4F_GROUDON
	cleartrainerflag TRAINER_MAXIE_MAGMA_HIDEOUT
	givemon SPECIES_FAEXEN, 45
	givemon SPECIES_BOKKENBARK, 45
	warp MAP_MAGMA_HIDEOUT_4F, 46, 8
	waitstate
	release
	end

@ Dreamwake: warp into your DAWNBREAK home just after NORMAN wakes, to test the
@ reunion. Only use on a throwaway save.
Debug_EventScript_Dreamwake_DadWakes::
	setflag FLAG_SYS_POKEMON_GET
	setflag FLAG_SYS_POKENAV_GET
	setflag FLAG_RESCUED_BIRCH
	setflag FLAG_HIDE_LITTLEROOT_TOWN_PLAYERS_HOUSE_VIGOROTH_1
	setflag FLAG_HIDE_LITTLEROOT_TOWN_PLAYERS_HOUSE_VIGOROTH_2
	setvar VAR_LITTLEROOT_INTRO_STATE, 7
	setvar VAR_LITTLEROOT_HOUSES_STATE_MAY, 2
	setvar VAR_LITTLEROOT_HOUSES_STATE_BRENDAN, 2
	setvar VAR_SKY_PILLAR_STATE, 3
	setflag FLAG_NORMAN_AWAKENED
	clearflag FLAG_VISITED_AWAKENED_NORMAN
	checkplayergender
	goto_if_eq VAR_RESULT, FEMALE, Debug_EventScript_Dreamwake_DadWakesFemale
	warp MAP_LITTLEROOT_TOWN_BRENDANS_HOUSE_1F, 8, 8
	waitstate
	release
	end

Debug_EventScript_Dreamwake_DadWakesFemale::
	warp MAP_LITTLEROOT_TOWN_MAYS_HOUSE_1F, 2, 8
	waitstate
	release
	end
