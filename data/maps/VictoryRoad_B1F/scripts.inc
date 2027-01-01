VictoryRoad_B1F_MapScripts::
	map_script MAP_SCRIPT_ON_TRANSITION, VictoryRoad_B1F_OnTransition
	.byte 0

@ Dreamwake: B1F holds both the Lower Ridge and the higher saddle above the
@ Upper Ridge. The saddle gets pre-dawn colours; pick by the arrival warp.
VictoryRoad_B1F_OnTransition:
	getplayerxy VAR_TEMP_0, VAR_TEMP_1
	goto_if_eq VAR_TEMP_0, 17, VictoryRoad_B1F_EventScript_SetSaddleLayout  @ (17, 16)
	goto_if_eq VAR_TEMP_0, 20, VictoryRoad_B1F_EventScript_SetSaddleLayout  @ (20, 21)
	goto_if_eq VAR_TEMP_0, 5, VictoryRoad_B1F_EventScript_SetSaddleLayout   @ (5, 26)
	goto_if_eq VAR_TEMP_1, 2, VictoryRoad_B1F_EventScript_SetSaddleLayout   @ (42, 2)
	setmaplayoutindex LAYOUT_VICTORY_ROAD_B1F
	end

VictoryRoad_B1F_EventScript_SetSaddleLayout::
	setmaplayoutindex LAYOUT_VICTORY_ROAD_B1F_SADDLE
	end

VictoryRoad_B1F_EventScript_Samuel::
	trainerbattle_single TRAINER_SAMUEL, VictoryRoad_B1F_Text_SamuelIntro, VictoryRoad_B1F_Text_SamuelDefeat
	msgbox VictoryRoad_B1F_Text_SamuelPostBattle, MSGBOX_AUTOCLOSE
	end

VictoryRoad_B1F_EventScript_Shannon::
	trainerbattle_single TRAINER_SHANNON, VictoryRoad_B1F_Text_ShannonIntro, VictoryRoad_B1F_Text_ShannonDefeat
	msgbox VictoryRoad_B1F_Text_ShannonPostBattle, MSGBOX_AUTOCLOSE
	end

VictoryRoad_B1F_EventScript_Michelle::
	trainerbattle_single TRAINER_MICHELLE, VictoryRoad_B1F_Text_MichelleIntro, VictoryRoad_B1F_Text_MichelleDefeat
	msgbox VictoryRoad_B1F_Text_MichellePostBattle, MSGBOX_AUTOCLOSE
	end

VictoryRoad_B1F_EventScript_Mitchell::
	trainerbattle_single TRAINER_MITCHELL, VictoryRoad_B1F_Text_MitchellIntro, VictoryRoad_B1F_Text_MitchellDefeat
	msgbox VictoryRoad_B1F_Text_MitchellPostBattle, MSGBOX_AUTOCLOSE
	end

VictoryRoad_B1F_EventScript_Halle::
	trainerbattle_single TRAINER_HALLE, VictoryRoad_B1F_Text_HalleIntro, VictoryRoad_B1F_Text_HalleDefeat
	msgbox VictoryRoad_B1F_Text_HallePostBattle, MSGBOX_AUTOCLOSE
	end

VictoryRoad_B1F_Text_SamuelIntro:
	.string "The air's getting thin. That means the\n"
	.string "POKéMON LEAGUE is close…\p"
	.string "I'm getting stage fright…$"

VictoryRoad_B1F_Text_SamuelDefeat:
	.string "I couldn't do a thing…$"

VictoryRoad_B1F_Text_SamuelPostBattle:
	.string "The POKéMON LEAGUE became distant\n"
	.string "again… What a letdown…$"

VictoryRoad_B1F_Text_ShannonIntro:
	.string "To win your way through the POKéMON\n"
	.string "LEAGUE, you need the trust of your\l"
	.string "POKéMON.$"

VictoryRoad_B1F_Text_ShannonDefeat:
	.string "Your relationship is based on\n"
	.string "solid trust.$"

VictoryRoad_B1F_Text_ShannonPostBattle:
	.string "By being together all the time, trust\n"
	.string "grows between POKéMON and TRAINERS.$"

VictoryRoad_B1F_Text_MichelleIntro:
	.string "This ridge isn't the goal. It's only a\n"
	.string "ledge on the way to the summit.$"

VictoryRoad_B1F_Text_MichelleDefeat:
	.string "That's the way!$"

VictoryRoad_B1F_Text_MichellePostBattle:
	.string "You'll do fine, for sure!\n"
	.string "Your POKéMON are all eager to go!$"

VictoryRoad_B1F_Text_MitchellIntro:
	.string "My POKéMON are cosmically\n"
	.string "awe inspiring!$"

VictoryRoad_B1F_Text_MitchellDefeat:
	.string "I've never met anyone like you before.$"

VictoryRoad_B1F_Text_MitchellPostBattle:
	.string "Even outside of battle, I sense\n"
	.string "incredible power emanating from you\l"
	.string "and your POKéMON.$"

VictoryRoad_B1F_Text_HalleIntro:
	.string "Okay, no need to get your back up!\n"
	.string "Relax, let's take it easy!$"

VictoryRoad_B1F_Text_HalleDefeat:
	.string "Whoa!\n"
	.string "Wonderful!$"

VictoryRoad_B1F_Text_HallePostBattle:
	.string "Sure, this is MOUNT GNOMON.\p"
	.string "But it's just one more step up from\n"
	.string "the path you've taken so far.\p"
	.string "Try to enjoy the view on the way!$"

VictoryRoad_B1F_EventScript_LowerRidgeMarker::
	msgbox VictoryRoad_B1F_Text_LowerRidgeMarker, MSGBOX_SIGN
	end

VictoryRoad_B1F_Text_LowerRidgeMarker:
	.string "MOUNT GNOMON ASCENT - LOWER RIDGE\p"
	.string "“Hour of Night. The lamps of NOCTARA\n"
	.string "are small below you. Climb on.”$"

VictoryRoad_B1F_EventScript_SaddleMarker::
	msgbox VictoryRoad_B1F_Text_SaddleMarker, MSGBOX_SIGN
	end

VictoryRoad_B1F_Text_SaddleMarker:
	.string "MOUNT GNOMON ASCENT - THE SADDLE\p"
	.string "“The sky pales in the east.\n"
	.string "One last ladder to the summit.”$"
