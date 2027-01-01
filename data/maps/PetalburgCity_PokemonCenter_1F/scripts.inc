PetalburgCity_PokemonCenter_1F_MapScripts::
	map_script MAP_SCRIPT_ON_TRANSITION, PetalburgCity_PokemonCenter_1F_OnTransition
	map_script MAP_SCRIPT_ON_RESUME, CableClub_OnResume
	.byte 0

PetalburgCity_PokemonCenter_1F_OnTransition:
	setrespawn HEAL_LOCATION_PETALBURG_CITY
	call Common_EventScript_UpdateBrineyLocation
	call Dreamwake_EventScript_SetNightShiftNocturse
	end

PetalburgCity_PokemonCenter_1F_EventScript_Nurse::
	setvar VAR_0x800B, LOCALID_PETALBURG_NURSE
	call Common_EventScript_PkmnCenterNurse
	waitmessage
	waitbuttonpress
	release
	end

PetalburgCity_PokemonCenter_1F_EventScript_FatMan::
	msgbox PetalburgCity_PokemonCenter_1F_Text_PCStorageSystem, MSGBOX_NPC
	end

PetalburgCity_PokemonCenter_1F_EventScript_Youngster::
	msgbox PetalburgCity_PokemonCenter_1F_Text_OranBerryRegainedHP, MSGBOX_NPC
	end

PetalburgCity_PokemonCenter_1F_EventScript_Woman::
	lock
	faceplayer
	msgbox PetalburgCity_PokemonCenter_1F_Text_ManyTypesOfPokemon, MSGBOX_DEFAULT
	specialvar VAR_RESULT, IsStarterInParty
	goto_if_eq VAR_RESULT, TRUE, PetalburgCity_PokemonCenter_1F_EventScript_SayStarterTypeInfo
	release
	end

PetalburgCity_PokemonCenter_1F_EventScript_SayStarterTypeInfo::
	call_if_eq VAR_STARTER_MON, 0, PetalburgCity_PokemonCenter_1F_EventScript_SayEmbritType
	call_if_eq VAR_STARTER_MON, 1, PetalburgCity_PokemonCenter_1F_EventScript_SayRivetterType
	call_if_eq VAR_STARTER_MON, 2, PetalburgCity_PokemonCenter_1F_EventScript_SayTwiggitType
	release
	end

PetalburgCity_PokemonCenter_1F_EventScript_SayEmbritType::
	msgbox PetalburgCity_PokemonCenter_1F_Text_EmbritIsFairyType, MSGBOX_DEFAULT
	return

PetalburgCity_PokemonCenter_1F_EventScript_SayRivetterType::
	msgbox PetalburgCity_PokemonCenter_1F_Text_RivetterIsSteelType, MSGBOX_DEFAULT
	return

PetalburgCity_PokemonCenter_1F_EventScript_SayTwiggitType::
	msgbox PetalburgCity_PokemonCenter_1F_Text_TwiggitIsFightingType, MSGBOX_DEFAULT
	return

PetalburgCity_PokemonCenter_1F_Text_PCStorageSystem:
	.string "That PC-based POKéMON Storage\n"
	.string "System…\p"
	.string "Whoever made it must be some kind\n"
	.string "of a scientific wizard!$"

PetalburgCity_PokemonCenter_1F_Text_OranBerryRegainedHP:
	.string "When my POKéMON ate an\n"
	.string "ORAN BERRY, it regained HP!$"

PetalburgCity_PokemonCenter_1F_Text_ManyTypesOfPokemon:
	.string "There are many types of POKéMON.\p"
	.string "All types have their strengths and\n"
	.string "weaknesses against other types.\p"
	.string "Depending on the types of POKéMON,\n"
	.string "a battle could be easy or hard.$"

PetalburgCity_PokemonCenter_1F_Text_EmbritIsFairyType:
	.string "For example, your EMBRIT\n"
	.string "is a FAIRY type.\p"
	.string "It's strong against the FIGHTING,\n"
	.string "DRAGON, and DARK types.\p"
	.string "But, it's weak against POISON-type\n"
	.string "and STEEL-type POKéMON.$"

PetalburgCity_PokemonCenter_1F_Text_RivetterIsSteelType:
	.string "For example, your RIVETTER\n"
	.string "is a STEEL type.\p"
	.string "It's strong against the ICE, ROCK,\n"
	.string "and FAIRY types.\p"
	.string "But, it's weak against FIRE-type,\n"
	.string "FIGHTING-type, and GROUND-type\l"
	.string "POKéMON.$"

PetalburgCity_PokemonCenter_1F_Text_TwiggitIsFightingType:
	.string "For example, your TWIGGIT\n"
	.string "is a FIGHTING type.\p"
	.string "It's strong against the NORMAL,\n"
	.string "ROCK, and STEEL types.\p"
	.string "But, it's weak against FLYING-type,\n"
	.string "PSYCHIC-type, and FAIRY-type\l"
	.string "POKéMON.$"

