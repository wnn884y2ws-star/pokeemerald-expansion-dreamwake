FallarborTown_CozmosHouse_MapScripts::
	.byte 0

FallarborTown_CozmosHouse_EventScript_ProfCozmo::
	lock
	faceplayer
	call FallarborTown_CozmosHouse_EventScript_TryGnomonShards
	goto_if_set FLAG_RECEIVED_TM_RETURN, FallarborTown_CozmosHouse_EventScript_GaveMeteorite
	checkitem ITEM_METEORITE
	goto_if_eq VAR_RESULT, TRUE, FallarborTown_CozmosHouse_EventScript_PlayerHasMeteorite
	msgbox FallarborTown_CozmosHouse_Text_MeteoriteWillNeverBeMineNow, MSGBOX_DEFAULT
	release
	end

FallarborTown_CozmosHouse_EventScript_PlayerHasMeteorite::
	call_if_unset FLAG_TEMP_2, FallarborTown_CozmosHouse_EventScript_NoticeMeteorite
	call_if_set FLAG_TEMP_2, FallarborTown_CozmosHouse_EventScript_AskForMeteorite
	goto_if_eq VAR_RESULT, NO, FallarborTown_CozmosHouse_EventScript_DeclineGiveMeteorite
	msgbox FallarborTown_CozmosHouse_Text_PleaseUseThisTM, MSGBOX_DEFAULT
	giveitem ITEM_TM_RETURN
	goto_if_eq VAR_RESULT, FALSE, Common_EventScript_ShowBagIsFull
	setvar VAR_0x8004, ITEM_METEORITE
	call Common_EventScript_PlayerHandedOverTheItem
	setflag FLAG_RECEIVED_TM_RETURN
	msgbox FallarborTown_CozmosHouse_Text_ReallyGoingToHelpMyResearch, MSGBOX_DEFAULT
	release
	end

FallarborTown_CozmosHouse_EventScript_NoticeMeteorite::
	msgbox FallarborTown_CozmosHouse_Text_MeteoriteWillNeverBeMineNow, MSGBOX_DEFAULT
	msgbox FallarborTown_CozmosHouse_Text_IsThatMeteoriteMayIHaveIt, MSGBOX_YESNO
	return

FallarborTown_CozmosHouse_EventScript_AskForMeteorite::
	msgbox FallarborTown_CozmosHouse_Text_MayIHaveMeteorite, MSGBOX_YESNO
	return

FallarborTown_CozmosHouse_EventScript_DeclineGiveMeteorite::
	setflag FLAG_TEMP_2
	msgbox FallarborTown_CozmosHouse_Text_CrushedWithDisappointment, MSGBOX_DEFAULT
	release
	end

FallarborTown_CozmosHouse_EventScript_GaveMeteorite::
	msgbox FallarborTown_CozmosHouse_Text_ReallyGoingToHelpMyResearch, MSGBOX_DEFAULT
	release
	end

FallarborTown_CozmosHouse_EventScript_CozmosWife::
	lock
	faceplayer
	goto_if_set FLAG_RECEIVED_TM_RETURN, FallarborTown_CozmosHouse_EventScript_CozmoIsHappy
	goto_if_set FLAG_DEFEATED_EVIL_TEAM_MT_CHIMNEY, FallarborTown_CozmosHouse_EventScript_CozmoIsSad
	msgbox FallarborTown_CozmosHouse_Text_CozmoWentToMeteorFalls, MSGBOX_DEFAULT
	release
	end

FallarborTown_CozmosHouse_EventScript_CozmoIsSad::
	msgbox FallarborTown_CozmosHouse_Text_FeelSorryForCozmo, MSGBOX_DEFAULT
	release
	end

FallarborTown_CozmosHouse_EventScript_CozmoIsHappy::
	msgbox FallarborTown_CozmosHouse_Text_CozmoIsSoHappy, MSGBOX_DEFAULT
	release
	end

FallarborTown_CozmosHouse_Text_MeteoriteWillNeverBeMineNow:
	.string "PROF. COZMO: Oh… I never should\n"
	.string "have let the DAWNWATCH talk me\l"
	.string "into showing them where\l"
	.string "METEORITES fall…\p"
	.string "That METEORITE from METEOR\n"
	.string "FALLS… It's never going to be mine\l"
	.string "now…$"

FallarborTown_CozmosHouse_Text_IsThatMeteoriteMayIHaveIt:
	.string "Oh! Hah?\p"
	.string "That item…\p"
	.string "Could it be?\p"
	.string "Is it the METEORITE that the\n"
	.string "DAWNWATCH took from METEOR\l"
	.string "FALLS?\p"
	.string "Please, may I have it?\p"
	.string "I'm not asking for it for free. How\n"
	.string "about in exchange for this TM?$"

FallarborTown_CozmosHouse_Text_PleaseUseThisTM:
	.string "PROF. COZMO: This TM, it represents\n"
	.string "my feeling of gratitude.\l"
	.string "Please use it!$"

FallarborTown_CozmosHouse_Text_ReallyGoingToHelpMyResearch:
	.string "PROF. COZMO: Oh, I can't believe it.\n"
	.string "This is really, really great!\p"
	.string "This is really going to help my research!$"

FallarborTown_CozmosHouse_Text_CrushedWithDisappointment:
	.string "PROF. COZMO: Oh, but…\n"
	.string "I'm crushed with disappointment…$"

FallarborTown_CozmosHouse_Text_MayIHaveMeteorite:
	.string "PROF. COZMO: Please, may I have that\n"
	.string "METEORITE?\p"
	.string "I'm not asking for it for free.\n"
	.string "How about in exchange for this TM?$"

FallarborTown_CozmosHouse_Text_CozmoWentToMeteorFalls:
	.string "PROF. COZMO went off to METEOR\n"
	.string "FALLS on ROUTE 114 with some\l"
	.string "people from the DAWNWATCH power\l"
	.string "company.$"

FallarborTown_CozmosHouse_Text_FeelSorryForCozmo:
	.string "Poor PROF. COZMO…\n"
	.string "He's so depressed… I feel sorry for him.$"

FallarborTown_CozmosHouse_Text_CozmoIsSoHappy:
	.string "Look at PROF. COZMO…\n"
	.string "He's so happy! I think it's cute.$"

@ Pokémon Dreamwake: bring PROF. COZMO the three Gnomon Shards and he fits them into the Sundial Key.
FallarborTown_CozmosHouse_EventScript_TryGnomonShards::
	goto_if_set FLAG_RECEIVED_SUNDIAL_KEY, FallarborTown_CozmosHouse_EventScript_ShardsReturn
	checkitem ITEM_GNOMON_SHARD, 3
	goto_if_eq VAR_RESULT, TRUE, FallarborTown_CozmosHouse_EventScript_MakeSundialKey
	checkitem ITEM_GNOMON_SHARD
	goto_if_eq VAR_RESULT, TRUE, FallarborTown_CozmosHouse_EventScript_NeedMoreShards
FallarborTown_CozmosHouse_EventScript_ShardsReturn:
	return

FallarborTown_CozmosHouse_EventScript_NeedMoreShards::
	msgbox FallarborTown_CozmosHouse_Text_NeedMoreShards, MSGBOX_DEFAULT
	release
	end

FallarborTown_CozmosHouse_EventScript_MakeSundialKey::
	msgbox FallarborTown_CozmosHouse_Text_ThreeShards, MSGBOX_DEFAULT
	closemessage
	fadescreen FADE_TO_BLACK
	playse SE_PIN
	delay 30
	fadescreen FADE_FROM_BLACK
	removeitem ITEM_GNOMON_SHARD, 3
	giveitem ITEM_SUNDIAL_KEY
	setflag FLAG_RECEIVED_SUNDIAL_KEY
	msgbox FallarborTown_CozmosHouse_Text_SundialKeyOpensSpire, MSGBOX_DEFAULT
	release
	end

FallarborTown_CozmosHouse_Text_NeedMoreShards:
	.string "PROF. COZMO: Oh! That's a GNOMON\n"
	.string "SHARD! The carvings tell the legend\l"
	.string "of the serpent that turns the sky.\p"
	.string "The legend says three shards make a\n"
	.string "key. GNOMON shed them in the\l"
	.string "ROUTE 111 desert. One might even\l"
	.string "be inside the DESERT RUINS.$"

FallarborTown_CozmosHouse_Text_ThreeShards:
	.string "PROF. COZMO: All three GNOMON\n"
	.string "SHARDS! Look, the carvings line up\l"
	.string "into one picture.\p"
	.string "The sun, the moon and a serpent\n"
	.string "coiled between them…\p"
	.string "Let me fit them together. Just a\n"
	.string "moment!$"

FallarborTown_CozmosHouse_Text_SundialKeyOpensSpire:
	.string "PROF. COZMO: There! A SUNDIAL KEY.\p"
	.string "The old texts say it opens the\n"
	.string "SUNDIAL SPIRE, where the serpent\l"
	.string "sleeps between day and night.\p"
	.string "I'd love to see it myself, but my\n"
	.string "knees aren't up to that climb.\l"
	.string "Tell me everything!$"

