CeruleanCave_B1F_Frlg_MapScripts::
	map_script MAP_SCRIPT_ON_RESUME, CeruleanCave_B1F_OnResume
	map_script MAP_SCRIPT_ON_TRANSITION, CeruleanCave_B1F_OnTransition
	.byte 0

CeruleanCave_B1F_OnResume::
	call_if_set FLAG_SYS_CTRL_OBJ_DELETE, CeruleanCave_B1F_EventScript_TryRemoveMewtwo
	end

CeruleanCave_B1F_EventScript_TryRemoveMewtwo::
	specialvar VAR_RESULT, GetBattleOutcome
	goto_if_ne VAR_RESULT, B_OUTCOME_CAUGHT, Common_EventScript_NopReturn
	removeobject VAR_LAST_TALKED
	return

CeruleanCave_B1F_OnTransition::
	call_if_unset FLAG_FOUGHT_MEWTWO, CeruleanCave_B1F_EventScript_ShowMewtwo
	end

CeruleanCave_B1F_EventScript_ShowMewtwo::
	clearflag FLAG_HIDE_MEWTWO
	return

CeruleanCave_B1F_EventScript_Mewtwo::
	goto FusionEntrance_TemporalRuins
	end

FusionEncounter_TemporalRuins::
	lock
	faceplayer
	goto_if_eq VAR_FUSION_ORIGIN_PROGRESS, 0, CeruleanCave_B1F_FusionShrine_Dormant
	msgbox CeruleanCave_B1F_FusionShrine_Intro, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, CeruleanCave_B1F_FusionShrine_Leave
	waitse
	playmoncry SPECIES_ENTROVAR, CRY_MODE_ENCOUNTER
	message CeruleanCave_B1F_FusionShrine_Awakens
	waitmessage
	waitmoncry
	delay 20
	playbgm MUS_RG_ENCOUNTER_GYM_LEADER, 0
	waitbuttonpress
	setwildbattle SPECIES_ENTROVAR, 80
	setflag FLAG_SYS_CTRL_OBJ_DELETE
	special BattleSetup_StartLegendaryBattle
	clearflag FLAG_SYS_CTRL_OBJ_DELETE
	specialvar VAR_RESULT, GetBattleOutcome
	goto_if_eq VAR_RESULT, B_OUTCOME_WON, CeruleanCave_B1F_EventScript_DefeatedMewtwo
	goto_if_eq VAR_RESULT, B_OUTCOME_RAN, CeruleanCave_B1F_EventScript_RanFromMewtwo
	goto_if_eq VAR_RESULT, B_OUTCOME_PLAYER_TELEPORTED, CeruleanCave_B1F_EventScript_RanFromMewtwo
	goto_if_ne VAR_RESULT, B_OUTCOME_CAUGHT, CeruleanCave_B1F_FusionShrine_Leave
	setflag FLAG_FOUGHT_MEWTWO
	setflag FLAG_HIDE_MEWTWO
	removeobject 1
	setvar VAR_0x8004, 3
	special FusionOriginCaptured
	release
	end

CeruleanCave_B1F_EventScript_DefeatedMewtwo::
	msgbox CeruleanCave_B1F_FusionShrine_Retreat
	release
	end

CeruleanCave_B1F_EventScript_RanFromMewtwo::
	setvar VAR_0x8004, SPECIES_ENTROVAR
	goto EventScript_MonFlewAway
	end

CeruleanCave_B1F_Text_Mew::
	.string "Mew!$"


CeruleanCave_B1F_FusionShrine_Dormant::
	msgbox CeruleanCave_B1F_FusionShrine_DormantText
	goto CeruleanCave_B1F_FusionShrine_Leave
	end
CeruleanCave_B1F_FusionShrine_Leave::
	release
	end
CeruleanCave_B1F_FusionShrine_DormantText::
	.string "An ancient shrine. Its energy\n"
	.string "seems to be dormant.$"
CeruleanCave_B1F_FusionShrine_Intro::
	.string "Darkness pulses inside this shrine.\p"
	.string "Awaken ENTROVAR?$"
CeruleanCave_B1F_FusionShrine_Awakens::
	.string "The shrine awakens!$"
CeruleanCave_B1F_FusionShrine_Retreat::
	.string "Its energy returns to the shrine.\n"
	.string "You may challenge it again.$"

FusionEntrance_TemporalRuins::
	lock
	faceplayer
	goto_if_unset FLAG_SYS_GAME_CLEAR, FusionEntrance_TemporalRuins_Dormant
	goto_if_eq VAR_FUSION_ORIGIN_PROGRESS, 0, FusionEntrance_TemporalRuins_Dormant
	msgbox FusionEntrance_TemporalRuins_Text, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, FusionEntrance_TemporalRuins_Leave
	warp MAP_FUSION_TEMPORAL_RUINS, 14, 21
	waitstate
	release
	end
FusionEntrance_TemporalRuins_Dormant::
	msgbox FusionEntrance_TemporalRuins_DormantText
FusionEntrance_TemporalRuins_Leave::
	release
	end
FusionEntrance_TemporalRuins_Text::
	.string "The stone reveals an ancient path.\p"
	.string "Enter the hidden chamber?$"
FusionEntrance_TemporalRuins_DormantText::
	.string "The passage is dormant.$"
