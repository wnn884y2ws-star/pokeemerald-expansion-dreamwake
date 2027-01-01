@ Dreamwake: Mega Evolution progression.
@ - Mega Ring + one introductory Mega Stone, right after Badge 5 (Wally's house).
@ - Mega Stone dealer and Mega egg breeder on the Lilycove Dept. Store rooftop.
@ The 10 custom Dreamwake Mega Stones are sold by the dealer; the one matching the player's
@ starter also comes free with the Mega Ring. Still to add: the 3 Sleep boss Megas.

	.set DREAMWAKE_MEGA_EGG_PRICE, 5000

@ Safe to call again: does nothing once FLAG_RECEIVED_MEGA_RING is set. If the Bag has no
@ room for the stone, the flag stays unset so Wally's dad can offer it again.
Dreamwake_EventScript_GiveMegaRing::
	goto_if_set FLAG_RECEIVED_MEGA_RING, Dreamwake_EventScript_GiveMegaRingEnd
	checkitem ITEM_MEGA_RING
	goto_if_eq VAR_RESULT, TRUE, Dreamwake_EventScript_ChooseIntroStone
	msgbox Dreamwake_Text_SorrelParcel, MSGBOX_DEFAULT
	giveitem ITEM_MEGA_RING
Dreamwake_EventScript_ChooseIntroStone::
	msgbox Dreamwake_Text_PickAStone, MSGBOX_DEFAULT
	dynmultichoice 0, 0, TRUE, 4, 0, DYN_MULTICHOICE_CB_NONE, Dreamwake_Text_Gardevoirite, Dreamwake_Text_Manectite, Dreamwake_Text_Sharpedonite, Dreamwake_Text_Cameruptite
	switch VAR_RESULT
	case 0, Dreamwake_EventScript_IntroGardevoirite
	case 1, Dreamwake_EventScript_IntroManectite
	case 2, Dreamwake_EventScript_IntroSharpedonite
	setvar VAR_0x8004, ITEM_CAMERUPTITE
	goto Dreamwake_EventScript_GiveIntroStone

Dreamwake_EventScript_IntroGardevoirite::
	setvar VAR_0x8004, ITEM_GARDEVOIRITE
	goto Dreamwake_EventScript_GiveIntroStone

Dreamwake_EventScript_IntroManectite::
	setvar VAR_0x8004, ITEM_MANECTITE
	goto Dreamwake_EventScript_GiveIntroStone

Dreamwake_EventScript_IntroSharpedonite::
	setvar VAR_0x8004, ITEM_SHARPEDONITE

Dreamwake_EventScript_GiveIntroStone::
	giveitem VAR_0x8004
	goto_if_eq VAR_RESULT, FALSE, Common_EventScript_BagIsFull
	setflag FLAG_RECEIVED_MEGA_RING
	call Dreamwake_EventScript_GiveStarterStone
	msgbox Dreamwake_Text_HowToMegaEvolve, MSGBOX_DEFAULT
Dreamwake_EventScript_GiveMegaRingEnd::
	return

@ VAR_STARTER_MON: 0 = Embrit (Kyuurion), 1 = Rivetter (Dreadnaut), 2 = Twiggit (Bushidoak).
@ If the Bag is full the stone is skipped; the Lilycove dealer sells it too.
Dreamwake_EventScript_GiveStarterStone::
	setvar VAR_0x8004, ITEM_KYUURIONITE
	call_if_eq VAR_STARTER_MON, 1, Dreamwake_EventScript_ChooseDreadnautite
	call_if_eq VAR_STARTER_MON, 2, Dreamwake_EventScript_ChooseBushidoakite
	msgbox Dreamwake_Text_StarterStone, MSGBOX_DEFAULT
	giveitem VAR_0x8004
	return

Dreamwake_EventScript_ChooseDreadnautite::
	setvar VAR_0x8004, ITEM_DREADNAUTITE
	return

Dreamwake_EventScript_ChooseBushidoakite::
	setvar VAR_0x8004, ITEM_BUSHIDOAKITE
	return

Dreamwake_Text_StarterStone:
	.string "“And one more, for the partner who\n"
	.string "set out on this journey with you.”$"

Dreamwake_Text_SorrelParcel:
	.string "Oh! A parcel came for you, care of\n"
	.string "this house. It's from DR. SORREL.\p"
	.string "“Dreams can change a POKéMON's\n"
	.string "shape for a moment. With this RING\l"
	.string "and the right stone, so can you.”$"

Dreamwake_Text_PickAStone:
	.string "“I've enclosed one MEGA STONE.\n"
	.string "Which suits your team best?”$"

Dreamwake_Text_HowToMegaEvolve:
	.string "“Let the matching POKéMON hold it.\n"
	.string "In battle, press START while\l"
	.string "choosing a move to Mega Evolve.”\p"
	.string "“More stones are sold on the roof\n"
	.string "of LILYCOVE's DEPARTMENT STORE.”$"

Dreamwake_Text_Gardevoirite:
	.string "GARDEVOIRITE$"

Dreamwake_Text_Manectite:
	.string "MANECTITE$"

Dreamwake_Text_Sharpedonite:
	.string "SHARPEDONITE$"

Dreamwake_Text_Cameruptite:
	.string "CAMERUPTITE$"

@ ---------------------------------------------------------------------------
@ Lilycove Dept. Store rooftop: Mega Stone dealer.
@ Stocks every stone whose Pokémon can be obtained in Noctara, plus the two
@ evolution items the Mega breeder's lines need. Still unobtainable (Wave 3):
@ see "Mega Evolution coverage" in docs/design/v2-pokedex.md.
Dreamwake_EventScript_MegaStoneDealer::
	lock
	faceplayer
	checkitem ITEM_MEGA_RING
	goto_if_eq VAR_RESULT, FALSE, Dreamwake_EventScript_MegaStoneDealerNoRing
	message Dreamwake_Text_DealerWelcome
	waitmessage
	pokemart Dreamwake_Mega_StoneStock
	msgbox gText_PleaseComeAgain, MSGBOX_DEFAULT
	release
	end

Dreamwake_EventScript_MegaStoneDealerNoRing::
	msgbox Dreamwake_Text_DealerNoRing, MSGBOX_DEFAULT
	release
	end

	.align 2
Dreamwake_Mega_StoneStock::
	.2byte ITEM_VENUSAURITE
	.2byte ITEM_CHARIZARDITE_X
	.2byte ITEM_CHARIZARDITE_Y
	.2byte ITEM_BLASTOISINITE
	.2byte ITEM_SCEPTILITE
	.2byte ITEM_BLAZIKENITE
	.2byte ITEM_SWAMPERTITE
	.2byte ITEM_MEGANIUMITE
	.2byte ITEM_FERALIGITE
	.2byte ITEM_BEEDRILLITE
	.2byte ITEM_ALAKAZITE
	.2byte ITEM_GENGARITE
	.2byte ITEM_PINSIRITE
	.2byte ITEM_GYARADOSITE
	.2byte ITEM_SCIZORITE
	.2byte ITEM_HERACRONITE
	.2byte ITEM_SKARMORITE
	.2byte ITEM_STEELIXITE
	.2byte ITEM_TYRANITARITE
	.2byte ITEM_DRAGONINITE
	.2byte ITEM_GARCHOMPITE
	.2byte ITEM_GARCHOMPITE_Z
	.2byte ITEM_LUCARIONITE
	.2byte ITEM_LUCARIONITE_Z
	.2byte ITEM_ABOMASITE
	.2byte ITEM_GARDEVOIRITE
	.2byte ITEM_GALLADITE
	.2byte ITEM_MAWILITE
	.2byte ITEM_AGGRONITE
	.2byte ITEM_SABLENITE
	.2byte ITEM_MANECTITE
	.2byte ITEM_SHARPEDONITE
	.2byte ITEM_CAMERUPTITE
	.2byte ITEM_ALTARIANITE
	.2byte ITEM_BANETTITE
	.2byte ITEM_ABSOLITE
	.2byte ITEM_ABSOLITE_Z
	.2byte ITEM_HOUNDOOMINITE
	.2byte ITEM_AMPHAROSITE
	.2byte ITEM_GLALITITE
	.2byte ITEM_FROSLASSITE
	.2byte ITEM_STARMINITE
	.2byte ITEM_CHIMECHITE
	.2byte ITEM_RAICHUNITE_X
	.2byte ITEM_RAICHUNITE_Y
	.2byte ITEM_SALAMENCITE
	.2byte ITEM_METAGROSSITE
	.2byte ITEM_LATIASITE
	.2byte ITEM_LATIOSITE
	.2byte ITEM_LINKING_CORD
	.2byte ITEM_METAL_COAT
	@ Custom Dreamwake Mega Stones
	.2byte ITEM_KYUURIONITE
	.2byte ITEM_BUSHIDOAKITE
	.2byte ITEM_DREADNAUTITE
	.2byte ITEM_BEHEMOSSITE
	.2byte ITEM_TURTFLARITE
	.2byte ITEM_BLANKOPAWSITE
	.2byte ITEM_CHERRIHOGITE
	.2byte ITEM_VOLTEILLITE
	.2byte ITEM_KILNFORGITE
	.2byte ITEM_SUNDIALITHITE
	pokemartlistend

@ ---------------------------------------------------------------------------
@ Lilycove Dept. Store rooftop: Mega breeder. Sells eggs of Mega-capable lines that
@ Noctara's wild, gift, trade and Dream Realm pools don't have. Repeatable.
@ Wave 3 hook: Mega-capable lines added to wild tables later can be dropped from here.
Dreamwake_EventScript_MegaBreeder::
	lock
	faceplayer
	msgbox Dreamwake_Text_BreederOffer, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, Dreamwake_EventScript_MegaBreederBye
	message Dreamwake_Text_BreederWhich
	waitmessage
	dynmultichoice 0, 0, FALSE, 6, 0, DYN_MULTICHOICE_CB_NONE, Dreamwake_Text_EggBulbasaur, Dreamwake_Text_EggCharmander, Dreamwake_Text_EggSquirtle, Dreamwake_Text_EggTreecko, Dreamwake_Text_EggTorchic, Dreamwake_Text_EggMudkip, Dreamwake_Text_EggWeedle, Dreamwake_Text_EggGastly, Dreamwake_Text_EggOnix, Dreamwake_Text_EggScyther, Dreamwake_Text_EggSnover, Dreamwake_Text_EggLarvitar, Dreamwake_Text_EggDratini, Dreamwake_Text_EggGible, Dreamwake_Text_EggRiolu, Dreamwake_Text_EggCancel
	switch VAR_RESULT
	case 0, Dreamwake_EventScript_EggBulbasaur
	case 1, Dreamwake_EventScript_EggCharmander
	case 2, Dreamwake_EventScript_EggSquirtle
	case 3, Dreamwake_EventScript_EggTreecko
	case 4, Dreamwake_EventScript_EggTorchic
	case 5, Dreamwake_EventScript_EggMudkip
	case 6, Dreamwake_EventScript_EggWeedle
	case 7, Dreamwake_EventScript_EggGastly
	case 8, Dreamwake_EventScript_EggOnix
	case 9, Dreamwake_EventScript_EggScyther
	case 10, Dreamwake_EventScript_EggSnover
	case 11, Dreamwake_EventScript_EggLarvitar
	case 12, Dreamwake_EventScript_EggDratini
	case 13, Dreamwake_EventScript_EggGible
	case 14, Dreamwake_EventScript_EggRiolu
	goto Dreamwake_EventScript_MegaBreederBye

Dreamwake_EventScript_EggBulbasaur::
	setvar VAR_0x8004, SPECIES_BULBASAUR
	goto Dreamwake_EventScript_MegaBreederSell

Dreamwake_EventScript_EggCharmander::
	setvar VAR_0x8004, SPECIES_CHARMANDER
	goto Dreamwake_EventScript_MegaBreederSell

Dreamwake_EventScript_EggSquirtle::
	setvar VAR_0x8004, SPECIES_SQUIRTLE
	goto Dreamwake_EventScript_MegaBreederSell

Dreamwake_EventScript_EggTreecko::
	setvar VAR_0x8004, SPECIES_TREECKO
	goto Dreamwake_EventScript_MegaBreederSell

Dreamwake_EventScript_EggTorchic::
	setvar VAR_0x8004, SPECIES_TORCHIC
	goto Dreamwake_EventScript_MegaBreederSell

Dreamwake_EventScript_EggMudkip::
	setvar VAR_0x8004, SPECIES_MUDKIP
	goto Dreamwake_EventScript_MegaBreederSell

Dreamwake_EventScript_EggWeedle::
	setvar VAR_0x8004, SPECIES_WEEDLE
	goto Dreamwake_EventScript_MegaBreederSell

Dreamwake_EventScript_EggGastly::
	setvar VAR_0x8004, SPECIES_GASTLY
	goto Dreamwake_EventScript_MegaBreederSell

Dreamwake_EventScript_EggOnix::
	setvar VAR_0x8004, SPECIES_ONIX
	goto Dreamwake_EventScript_MegaBreederSell

Dreamwake_EventScript_EggScyther::
	setvar VAR_0x8004, SPECIES_SCYTHER
	goto Dreamwake_EventScript_MegaBreederSell

Dreamwake_EventScript_EggSnover::
	setvar VAR_0x8004, SPECIES_SNOVER
	goto Dreamwake_EventScript_MegaBreederSell

Dreamwake_EventScript_EggLarvitar::
	setvar VAR_0x8004, SPECIES_LARVITAR
	goto Dreamwake_EventScript_MegaBreederSell

Dreamwake_EventScript_EggDratini::
	setvar VAR_0x8004, SPECIES_DRATINI
	goto Dreamwake_EventScript_MegaBreederSell

Dreamwake_EventScript_EggGible::
	setvar VAR_0x8004, SPECIES_GIBLE
	goto Dreamwake_EventScript_MegaBreederSell

Dreamwake_EventScript_EggRiolu::
	setvar VAR_0x8004, SPECIES_RIOLU
	goto Dreamwake_EventScript_MegaBreederSell

Dreamwake_EventScript_MegaBreederSell::
	checkmoney DREAMWAKE_MEGA_EGG_PRICE
	goto_if_eq VAR_RESULT, FALSE, Dreamwake_EventScript_MegaBreederPoor
	giveegg VAR_0x8004
	goto_if_eq VAR_RESULT, MON_CANT_GIVE, Dreamwake_EventScript_MegaBreederFull
	removemoney DREAMWAKE_MEGA_EGG_PRICE
	playfanfare MUS_OBTAIN_ITEM
	msgbox Dreamwake_Text_BreederSold, MSGBOX_DEFAULT
	waitfanfare
	release
	end

Dreamwake_EventScript_MegaBreederPoor::
	msgbox Dreamwake_Text_BreederPoor, MSGBOX_DEFAULT
	release
	end

Dreamwake_EventScript_MegaBreederFull::
	msgbox Dreamwake_Text_BreederFull, MSGBOX_DEFAULT
	release
	end

Dreamwake_EventScript_MegaBreederBye::
	msgbox Dreamwake_Text_BreederBye, MSGBOX_DEFAULT
	release
	end

Dreamwake_Text_DealerWelcome:
	.string "MEGA STONES, fresh from the\n"
	.string "dream-struck hills. Have a look!$"

Dreamwake_Text_DealerNoRing:
	.string "These stones only wake up for someone\n"
	.string "wearing a MEGA RING.$"

Dreamwake_Text_BreederOffer:
	.string "I raise rare POKéMON that can\n"
	.string "Mega Evolve when fully grown.\p"
	.string "One EGG is ¥5,000.\n"
	.string "Would you like one?$"

Dreamwake_Text_BreederWhich:
	.string "Which EGG will it be?$"

Dreamwake_Text_BreederSold:
	.string "{PLAYER} received the EGG!$"

Dreamwake_Text_BreederPoor:
	.string "Oh… you don't have enough money.$"

Dreamwake_Text_BreederFull:
	.string "You've no room for it, in your party\n"
	.string "or in the PC.$"

Dreamwake_Text_BreederBye:
	.string "Come back any time.$"

Dreamwake_Text_EggBulbasaur:
	.string "BULBASAUR$"

Dreamwake_Text_EggCharmander:
	.string "CHARMANDER$"

Dreamwake_Text_EggSquirtle:
	.string "SQUIRTLE$"

Dreamwake_Text_EggTreecko:
	.string "TREECKO$"

Dreamwake_Text_EggTorchic:
	.string "TORCHIC$"

Dreamwake_Text_EggMudkip:
	.string "MUDKIP$"

Dreamwake_Text_EggWeedle:
	.string "WEEDLE$"

Dreamwake_Text_EggGastly:
	.string "GASTLY$"

Dreamwake_Text_EggOnix:
	.string "ONIX$"

Dreamwake_Text_EggScyther:
	.string "SCYTHER$"

Dreamwake_Text_EggSnover:
	.string "SNOVER$"

Dreamwake_Text_EggLarvitar:
	.string "LARVITAR$"

Dreamwake_Text_EggDratini:
	.string "DRATINI$"

Dreamwake_Text_EggGible:
	.string "GIBLE$"

Dreamwake_Text_EggRiolu:
	.string "RIOLU$"

Dreamwake_Text_EggCancel:
	.string "CANCEL$"
