@ Dreamwake: Mega Evolution progression.
@ - Mega Ring + one introductory Mega Stone, right after Badge 5 (Wally's house).
@ - Mega Stone dealer and Mega egg breeder on the Lilycove Dept. Store rooftop.
@ Wave 3 hook: add the custom Dreamwake Mega Stones (starters, Behemoss, guests, 3 Sleep
@ and 3 Awake boss Megas) to Dreamwake_Mega_StoneStock below, or hand them out as boss rewards.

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
	msgbox Dreamwake_Text_HowToMegaEvolve, MSGBOX_DEFAULT
Dreamwake_EventScript_GiveMegaRingEnd::
	return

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
