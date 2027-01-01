@ Pokémon Dreamwake: the DOUBLES TACTICIAN held item shop.
@ Used in Equinox Harbor (Slateport) and Moonwell Bay (Lilycove Dept. Store 4F).
@ MIDGAME GEAR opens with BADGE 4, HIGH-TIER GEAR with BADGE 6.

Dreamwake_EventScript_TacticianClerk::
	lock
	faceplayer
	msgbox Dreamwake_Text_TacticianWelcome, MSGBOX_DEFAULT
	goto_if_set FLAG_BADGE04_GET, Dreamwake_EventScript_TacticianMenu
	message gText_HowMayIServeYou
	waitmessage
	pokemart Dreamwake_Pokemart_TacticianEssentials
	goto Dreamwake_EventScript_TacticianGoodbye
	end

Dreamwake_EventScript_TacticianMenu::
	dynmultipush Dreamwake_Text_TacticianEssentials, 0
	dynmultipush Dreamwake_Text_TacticianMidgame, 1
	call_if_set FLAG_BADGE06_GET, Dreamwake_EventScript_TacticianAddHighTier
	dynmultipush Dreamwake_Text_TacticianExit, 3
	message Dreamwake_Text_TacticianWhichShelf
	waitmessage
	dynmultistack 0, 0, FALSE, 4, FALSE, 0, DYN_MULTICHOICE_CB_NONE
	switch VAR_RESULT
	case 0, Dreamwake_EventScript_TacticianEssentials
	case 1, Dreamwake_EventScript_TacticianMidgame
	case 2, Dreamwake_EventScript_TacticianHighTier
	goto Dreamwake_EventScript_TacticianGoodbye
	end

Dreamwake_EventScript_TacticianAddHighTier::
	dynmultipush Dreamwake_Text_TacticianHighTier, 2
	return

Dreamwake_EventScript_TacticianEssentials::
	message gText_HowMayIServeYou
	waitmessage
	pokemart Dreamwake_Pokemart_TacticianEssentials
	goto Dreamwake_EventScript_TacticianMenu
	end

Dreamwake_EventScript_TacticianMidgame::
	message gText_HowMayIServeYou
	waitmessage
	pokemart Dreamwake_Pokemart_TacticianMidgame
	goto Dreamwake_EventScript_TacticianMenu
	end

Dreamwake_EventScript_TacticianHighTier::
	message gText_HowMayIServeYou
	waitmessage
	pokemart Dreamwake_Pokemart_TacticianHighTier
	goto Dreamwake_EventScript_TacticianMenu
	end

Dreamwake_EventScript_TacticianGoodbye::
	msgbox gText_PleaseComeAgain, MSGBOX_DEFAULT
	release
	end

	.align 2
Dreamwake_Pokemart_TacticianEssentials:
	.2byte ITEM_EVIOLITE
	.2byte ITEM_MUSCLE_BAND
	.2byte ITEM_WISE_GLASSES
	.2byte ITEM_LIGHT_CLAY
	.2byte ITEM_WIDE_LENS
	.2byte ITEM_MENTAL_HERB
	.2byte ITEM_WHITE_HERB
	.2byte ITEM_AIR_BALLOON
	.2byte ITEM_SAFETY_GOGGLES
	.2byte ITEM_PROTECTIVE_PADS
	.2byte ITEM_CLEAR_AMULET
	.2byte ITEM_COVERT_CLOAK
	.2byte ITEM_CHESTO_BERRY
	.2byte ITEM_SITRUS_BERRY
	.2byte ITEM_LUM_BERRY
	pokemartlistend

	.align 2
Dreamwake_Pokemart_TacticianMidgame:
	.2byte ITEM_EXPERT_BELT
	.2byte ITEM_ROCKY_HELMET
	.2byte ITEM_FOCUS_SASH
	.2byte ITEM_BLACK_SLUDGE
	.2byte ITEM_LOADED_DICE
	.2byte ITEM_HEAVY_DUTY_BOOTS
	.2byte ITEM_THROAT_SPRAY
	.2byte ITEM_METRONOME
	.2byte ITEM_HEAT_ROCK
	.2byte ITEM_DAMP_ROCK
	.2byte ITEM_SMOOTH_ROCK
	.2byte ITEM_ICY_ROCK
	.2byte ITEM_FAIRY_FEATHER
	.2byte ITEM_DRAGON_FANG
	.2byte ITEM_BLACK_BELT
	.2byte ITEM_POISON_BARB
	.2byte ITEM_SHARP_BEAK
	.2byte ITEM_SILVER_POWDER
	.2byte ITEM_TWISTED_SPOON
	pokemartlistend

	.align 2
Dreamwake_Pokemart_TacticianHighTier:
	.2byte ITEM_LEFTOVERS
	.2byte ITEM_LIFE_ORB
	.2byte ITEM_ASSAULT_VEST
	.2byte ITEM_CHOICE_BAND
	.2byte ITEM_CHOICE_SPECS
	.2byte ITEM_CHOICE_SCARF
	.2byte ITEM_WEAKNESS_POLICY
	.2byte ITEM_FLAME_ORB
	.2byte ITEM_TOXIC_ORB
	.2byte ITEM_SCOPE_LENS
	.2byte ITEM_POWER_HERB
	.2byte ITEM_ESPRESSO_SHOT
	.2byte ITEM_WEIGHTED_BLANKET
	.2byte ITEM_POCKET_SUNDIAL
	.2byte ITEM_ALARM_CHARM
	pokemartlistend

Dreamwake_Text_TacticianWelcome:
	.string "I'm the DOUBLES TACTICIAN!\p"
	.string "The right held item can turn a pair\n"
	.string "into a real team.\p"
	.string "My stock grows as you earn BADGES.$"

Dreamwake_Text_TacticianWhichShelf:
	.string "Which shelf would you like to see?$"

Dreamwake_Text_TacticianEssentials:
	.string "ESSENTIALS$"

Dreamwake_Text_TacticianMidgame:
	.string "MIDGAME GEAR$"

Dreamwake_Text_TacticianHighTier:
	.string "HIGH-TIER GEAR$"

Dreamwake_Text_TacticianExit:
	.string "EXIT$"
