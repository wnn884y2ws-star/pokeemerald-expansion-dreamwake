@ Dreamwake: the two starters the player didn't pick.
@ Prof. Birch kept a spare egg of each line. While the player is out on
@ Route 103, the factions steal the two eggs the player didn't choose.
@ Rescue 1 (Lullaby, Oceanic Museum): the more mythic of the two, Lv 18.
@ Rescue 2 (Dawnwatch, Weather Institute): the more forge-like one, Lv 30.
@ Mythic order: fox > samurai > otter. Both come with their hidden ability.
@
@ VAR_STARTER_MON: 0 = Embrit (fox), 1 = Rivetter (otter), 2 = Twiggit (samurai)
@
@   You pick    Rescue 1      Rescue 2
@   Embrit      Bokkenbark    Torquotter
@   Rivetter    Faexen        Bokkenbark
@   Twiggit     Faexen        Torquotter

@ Buffers the stage 1 names of the two stolen eggs into STR_VAR_1 (Lullaby)
@ and STR_VAR_2 (Dawnwatch).
Dreamwake_EventScript_BufferStolenStarterNames::
	switch VAR_STARTER_MON
	case 0, Dreamwake_EventScript_BufferStolenNamesEmbrit
	case 1, Dreamwake_EventScript_BufferStolenNamesRivetter
	bufferspeciesname STR_VAR_1, SPECIES_EMBRIT
	bufferspeciesname STR_VAR_2, SPECIES_RIVETTER
	return

Dreamwake_EventScript_BufferStolenNamesEmbrit::
	bufferspeciesname STR_VAR_1, SPECIES_TWIGGIT
	bufferspeciesname STR_VAR_2, SPECIES_RIVETTER
	return

Dreamwake_EventScript_BufferStolenNamesRivetter::
	bufferspeciesname STR_VAR_1, SPECIES_EMBRIT
	bufferspeciesname STR_VAR_2, SPECIES_TWIGGIT
	return

@ Called from Prof. Birch's lab when he hands over the Pokédex.
Dreamwake_EventScript_BirchEggsStolen::
	call Dreamwake_EventScript_BufferStolenStarterNames
	msgbox Dreamwake_Text_BirchEggsStolen, MSGBOX_DEFAULT
	return

@ Called after the Oceanic Museum raid. Does nothing if already rescued.
Dreamwake_EventScript_RescueStarter1::
	goto_if_set FLAG_RESCUED_STARTER_1, Dreamwake_EventScript_RescueStarterReturn
	call Dreamwake_EventScript_SetRescue1SpeciesAndLevel
	call Dreamwake_EventScript_GiveRescuedStarter
	setflag FLAG_RESCUED_STARTER_1
	return

@ Called after the Weather Institute raid. Does nothing if already rescued.
Dreamwake_EventScript_RescueStarter2::
	goto_if_set FLAG_RESCUED_STARTER_2, Dreamwake_EventScript_RescueStarterReturn
	call Dreamwake_EventScript_SetRescue2SpeciesAndLevel
	call Dreamwake_EventScript_GiveRescuedStarter
	setflag FLAG_RESCUED_STARTER_2
	return

Dreamwake_EventScript_RescueStarterReturn::
	return

@ Sets VAR_TEMP_TRANSFERRED_SPECIES, VAR_0x8009 (level), and VAR_0x800A (evolution move) for rescue 1.
Dreamwake_EventScript_SetRescue1SpeciesAndLevel::
	setvar VAR_TEMP_TRANSFERRED_SPECIES, SPECIES_FAEXEN
	setvar VAR_0x800A, MOVE_MYSTICAL_FIRE
	call_if_eq VAR_STARTER_MON, 0, Dreamwake_EventScript_SetRescueSpeciesBokkenbark
	setvar VAR_0x8009, 18
	return

@ Sets VAR_TEMP_TRANSFERRED_SPECIES, VAR_0x8009 (level), and VAR_0x800A (evolution move) for rescue 2.
Dreamwake_EventScript_SetRescue2SpeciesAndLevel::
	setvar VAR_TEMP_TRANSFERRED_SPECIES, SPECIES_TORQUOTTER
	setvar VAR_0x800A, MOVE_RAZOR_SHELL
	call_if_eq VAR_STARTER_MON, 1, Dreamwake_EventScript_SetRescueSpeciesBokkenbark
	setvar VAR_0x8009, 30
	return

Dreamwake_EventScript_SetRescueSpeciesBokkenbark::
	setvar VAR_TEMP_TRANSFERRED_SPECIES, SPECIES_BOKKENBARK
	setvar VAR_0x800A, MOVE_TROP_KICK
	return

@ Species in VAR_TEMP_TRANSFERRED_SPECIES, level in VAR_0x8009, evo move in VAR_0x800A.
@ abilityNum 2 = hidden ability (Magic Guard, Sharpness or Heavy Metal).
Dreamwake_EventScript_GiveRescuedStarter::
	bufferspeciesname STR_VAR_1, VAR_TEMP_TRANSFERRED_SPECIES
	msgbox Dreamwake_Text_StolenStarterLeftBehind, MSGBOX_DEFAULT
	givemon VAR_TEMP_TRANSFERRED_SPECIES, VAR_0x8009, abilityNum=2, move1=VAR_0x800A
	goto_if_eq VAR_RESULT, MON_GIVEN_TO_PARTY, Dreamwake_EventScript_RescuedStarterParty
	goto_if_eq VAR_RESULT, MON_GIVEN_TO_PC, Dreamwake_EventScript_RescuedStarterPC
	msgbox Dreamwake_Text_NoRoomForRescuedStarter, MSGBOX_DEFAULT
	return

Dreamwake_EventScript_RescuedStarterParty::
	call Dreamwake_EventScript_RescuedStarterFanfare
	msgbox gText_NicknameThisPokemon, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, Dreamwake_EventScript_RescuedStarterDone
	call Common_EventScript_GetGiftMonPartySlot
	call Common_EventScript_NameReceivedPartyMon
	goto Dreamwake_EventScript_RescuedStarterDone

Dreamwake_EventScript_RescuedStarterPC::
	call Dreamwake_EventScript_RescuedStarterFanfare
	msgbox gText_NicknameThisPokemon, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, Dreamwake_EventScript_RescuedStarterSendToPC
	call Common_EventScript_NameReceivedBoxMon
Dreamwake_EventScript_RescuedStarterSendToPC::
	call Common_EventScript_TransferredToPC
	goto Dreamwake_EventScript_RescuedStarterDone

Dreamwake_EventScript_RescuedStarterFanfare::
	playfanfare MUS_OBTAIN_ITEM
	message Dreamwake_Text_PlayerReceivedRescuedStarter
	waitmessage
	waitfanfare
	bufferspeciesname STR_VAR_1, VAR_TEMP_TRANSFERRED_SPECIES
	return

Dreamwake_EventScript_RescuedStarterDone::
	bufferspeciesname STR_VAR_1, VAR_TEMP_TRANSFERRED_SPECIES
	msgbox Dreamwake_Text_RescuedStarterTellBirch, MSGBOX_DEFAULT
	return

Dreamwake_Text_BirchEggsStolen:
	.string "PROF. BIRCH: …There's one more\n"
	.string "thing, and it's bad news.\p"
	.string "You saw them running out, too?\n"
	.string "They broke into my incubator!\p"
	.string "I keep a spare egg of each of the\n"
	.string "three POKéMON in there.\p"
	.string "The LULLABY took the {STR_VAR_1}\n"
	.string "egg. The DAWNWATCH took the\l"
	.string "{STR_VAR_2} egg.\p"
	.string "I can't believe those two groups\n"
	.string "would steal from a LAB…\p"
	.string "If you cross their paths on your\n"
	.string "journey, please look out for those\l"
	.string "eggs, {PLAYER}{KUN}.$"

Dreamwake_Text_StolenStarterLeftBehind:
	.string "A POKé BALL was left behind, and\n"
	.string "it's wobbling on the floor…\p"
	.string "It's a {STR_VAR_1}! It must have\n"
	.string "hatched from the egg stolen from\l"
	.string "PROF. BIRCH's lab.\p"
	.string "It refused to go back with the admin\n"
	.string "who raised it!$"

Dreamwake_Text_PlayerReceivedRescuedStarter:
	.string "{PLAYER} received {STR_VAR_1}!$"

Dreamwake_Text_RescuedStarterTellBirch:
	.string "{STR_VAR_1} seems happy to be with\n"
	.string "you. PROF. BIRCH will be relieved!$"

Dreamwake_Text_NoRoomForRescuedStarter:
	.string "There's no room for {STR_VAR_1}…\p"
	.string "It slipped away into the crowd.$"
