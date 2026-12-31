MtEmber_Summit_Frlg_MapScripts::
	map_script MAP_SCRIPT_ON_TRANSITION, MtEmber_Summit_OnTransition
	map_script MAP_SCRIPT_ON_RESUME, MtEmber_Summit_OnResume
	.byte 0

MtEmber_Summit_OnResume::
	call_if_set FLAG_SYS_CTRL_OBJ_DELETE, MtEmber_Summit_EventScript_TryRemoveMoltres
	end

MtEmber_Summit_EventScript_TryRemoveMoltres::
	specialvar VAR_RESULT, GetBattleOutcome
	goto_if_ne VAR_RESULT, B_OUTCOME_CAUGHT, Common_EventScript_NopReturn
	removeobject VAR_LAST_TALKED
	return

MtEmber_Summit_OnTransition::
	call_if_unset FLAG_FOUGHT_MOLTRES, MtEmber_Summit_EventScript_ShowMoltres
	end

MtEmber_Summit_EventScript_ShowMoltres::
	clearflag FLAG_HIDE_MOLTRES
	return

MtEmber_Summit_EventScript_Moltres::
	goto FusionEntrance_EmberVault
	end

FusionEncounter_EmberVault::
	lock
	faceplayer
	goto_if_eq VAR_FUSION_ORIGIN_PROGRESS, 0, MtEmber_Summit_FusionShrine_Dormant
	msgbox MtEmber_Summit_FusionShrine_Intro, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, MtEmber_Summit_FusionShrine_Leave
	setwildbattle SPECIES_AEVORYN, 80
	waitse
	playmoncry SPECIES_AEVORYN, CRY_MODE_ENCOUNTER
	message MtEmber_Summit_FusionShrine_Awakens
	waitmessage
	waitmoncry
	delay 10
	playbgm MUS_RG_ENCOUNTER_GYM_LEADER, 0
	waitbuttonpress
	setflag FLAG_SYS_CTRL_OBJ_DELETE
	special BattleSetup_StartLegendaryBattle
	clearflag FLAG_SYS_CTRL_OBJ_DELETE
	specialvar VAR_RESULT, GetBattleOutcome
	goto_if_eq VAR_RESULT, B_OUTCOME_WON, MtEmber_Summit_EventScript_DefeatedMoltres
	goto_if_eq VAR_RESULT, B_OUTCOME_RAN, MtEmber_Summit_EventScript_RanFromMoltres
	goto_if_eq VAR_RESULT, B_OUTCOME_PLAYER_TELEPORTED, MtEmber_Summit_EventScript_RanFromMoltres
	goto_if_ne VAR_RESULT, B_OUTCOME_CAUGHT, MtEmber_Summit_FusionShrine_Leave
	setflag FLAG_FOUGHT_MOLTRES
	setflag FLAG_HIDE_MOLTRES
	removeobject 1
	setvar VAR_0x8004, 2
	special FusionOriginCaptured
	release
	end

MtEmber_Summit_EventScript_DefeatedMoltres::
	msgbox MtEmber_Summit_FusionShrine_Retreat
	release
	end

MtEmber_Summit_EventScript_RanFromMoltres::
	setvar VAR_0x8004, SPECIES_AEVORYN
	goto EventScript_MonFlewAway
	end

MtEmber_Summit_FusionShrine_Dormant::
	msgbox MtEmber_Summit_FusionShrine_DormantText
	goto MtEmber_Summit_FusionShrine_Leave
	end
MtEmber_Summit_FusionShrine_Leave::
	release
	end
MtEmber_Summit_FusionShrine_DormantText::
	.string "An ancient shrine. Its energy\n"
	.string "seems to be dormant.$"
MtEmber_Summit_FusionShrine_Intro::
	.string "Light radiates from this shrine.\p"
	.string "Awaken AEVORYN?$"
MtEmber_Summit_FusionShrine_Awakens::
	.string "The shrine awakens!$"
MtEmber_Summit_FusionShrine_Retreat::
	.string "Its energy returns to the shrine.\n"
	.string "You may challenge it again.$"

FusionEntrance_EmberVault::
	lock
	faceplayer
	goto_if_unset FLAG_SYS_GAME_CLEAR, FusionEntrance_EmberVault_Dormant
	goto_if_eq VAR_FUSION_ORIGIN_PROGRESS, 0, FusionEntrance_EmberVault_Dormant
	msgbox FusionEntrance_EmberVault_Text, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, FusionEntrance_EmberVault_Leave
	warp MAP_FUSION_EMBER_VAULT, 12, 19
	waitstate
	release
	end
FusionEntrance_EmberVault_Dormant::
	msgbox FusionEntrance_EmberVault_DormantText
FusionEntrance_EmberVault_Leave::
	release
	end
FusionEntrance_EmberVault_Text::
	.string "Warm air rises from a hidden vault.\p"
	.string "Enter the hidden chamber?$"
FusionEntrance_EmberVault_DormantText::
	.string "The passage is dormant.$"
