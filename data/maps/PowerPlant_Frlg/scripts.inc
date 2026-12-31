PowerPlant_Frlg_MapScripts::
	map_script MAP_SCRIPT_ON_RESUME, PowerPlant_OnResume
	map_script MAP_SCRIPT_ON_TRANSITION, PowerPlant_OnTransition
	.byte 0

PowerPlant_OnResume::
	call_if_set FLAG_SYS_CTRL_OBJ_DELETE, PowerPlant_EventScript_TryRemoveStaticMon
	end

PowerPlant_EventScript_TryRemoveStaticMon::
	specialvar VAR_RESULT, GetBattleOutcome
	goto_if_ne VAR_RESULT, B_OUTCOME_CAUGHT, Common_EventScript_NopReturn
	removeobject VAR_LAST_TALKED
	return

PowerPlant_OnTransition::
	call FusionMaster_SURGE_Visibility
	setworldmapflag FLAG_WORLD_MAP_POWER_PLANT
	call_if_unset FLAG_FOUGHT_ZAPDOS, PowerPlant_EventScript_ShowZapdos
	call_if_unset FLAG_FOUGHT_POWER_PLANT_ELECTRODE_1, PowerPlant_EventScript_ShowElectrode1
	call_if_unset FLAG_FOUGHT_POWER_PLANT_ELECTRODE_2, PowerPlant_EventScript_ShowElectrode2
	end

PowerPlant_EventScript_ShowZapdos::
	clearflag FLAG_HIDE_ZAPDOS
	return

PowerPlant_EventScript_ShowElectrode1::
	clearflag FLAG_HIDE_POWER_PLANT_ELECTRODE_1
	return

PowerPlant_EventScript_ShowElectrode2::
	clearflag FLAG_HIDE_POWER_PLANT_ELECTRODE_2
	return

PowerPlant_EventScript_Zapdos::
	goto FusionEntrance_MagneticDepths
	end

FusionEncounter_MagneticDepths::
	lock
	faceplayer
	goto_if_eq VAR_FUSION_ORIGIN_PROGRESS, 0, PowerPlant_FusionShrine_Dormant
	msgbox PowerPlant_FusionShrine_Intro, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, PowerPlant_FusionShrine_Leave
	setwildbattle SPECIES_MIRRATH, 75
	waitse
	playmoncry SPECIES_MIRRATH, CRY_MODE_ENCOUNTER
	message PowerPlant_FusionShrine_Awakens
	waitmessage
	waitmoncry
	delay 10
	playbgm MUS_RG_ENCOUNTER_GYM_LEADER, 0
	waitbuttonpress
	setflag FLAG_SYS_CTRL_OBJ_DELETE
	special BattleSetup_StartLegendaryBattle
	clearflag FLAG_SYS_CTRL_OBJ_DELETE
	specialvar VAR_RESULT, GetBattleOutcome
	goto_if_eq VAR_RESULT, B_OUTCOME_WON, PowerPlant_EventScript_DefeatedZapdos
	goto_if_eq VAR_RESULT, B_OUTCOME_RAN, PowerPlant_EventScript_RanFromZapdos
	goto_if_eq VAR_RESULT, B_OUTCOME_PLAYER_TELEPORTED, PowerPlant_EventScript_RanFromZapdos
	goto_if_ne VAR_RESULT, B_OUTCOME_CAUGHT, PowerPlant_FusionShrine_Leave
	setflag FLAG_FOUGHT_ZAPDOS
	setflag FLAG_HIDE_ZAPDOS
	removeobject 1
	setvar VAR_0x8004, 0
	special FusionOriginCaptured
	release
	end

PowerPlant_EventScript_DefeatedZapdos::
	msgbox PowerPlant_FusionShrine_Retreat
	release
	end

PowerPlant_EventScript_RanFromZapdos::
	setvar VAR_0x8004, SPECIES_MIRRATH
	goto EventScript_MonFlewAway
	end

PowerPlant_EventScript_Electrode1::
	lock
	faceplayer
	setwildbattle SPECIES_ELECTRODE, 34
	waitse
	playmoncry SPECIES_ELECTRODE, CRY_MODE_ENCOUNTER
	delay 40
	waitmoncry
	setflag FLAG_SYS_CTRL_OBJ_DELETE
	dowildbattle
	clearflag FLAG_SYS_CTRL_OBJ_DELETE
	specialvar VAR_RESULT, GetBattleOutcome
	goto_if_eq VAR_RESULT, B_OUTCOME_WON, PowerPlant_EventScript_FoughtElectrode1
	goto_if_eq VAR_RESULT, B_OUTCOME_RAN, PowerPlant_EventScript_FoughtElectrode1
	goto_if_eq VAR_RESULT, B_OUTCOME_PLAYER_TELEPORTED, PowerPlant_EventScript_FoughtElectrode1
	setflag FLAG_FOUGHT_POWER_PLANT_ELECTRODE_1
	release
	end

PowerPlant_EventScript_FoughtElectrode1::
	setflag FLAG_FOUGHT_POWER_PLANT_ELECTRODE_1
	goto EventScript_RemoveStaticMon
	end

PowerPlant_EventScript_Electrode2::
	lock
	faceplayer
	setwildbattle SPECIES_ELECTRODE, 34
	waitse
	playmoncry SPECIES_ELECTRODE, CRY_MODE_ENCOUNTER
	delay 40
	waitmoncry
	setflag FLAG_SYS_CTRL_OBJ_DELETE
	dowildbattle
	clearflag FLAG_SYS_CTRL_OBJ_DELETE
	specialvar VAR_RESULT, GetBattleOutcome
	goto_if_eq VAR_RESULT, B_OUTCOME_WON, PowerPlant_EventScript_FoughtElectrode2
	goto_if_eq VAR_RESULT, B_OUTCOME_RAN, PowerPlant_EventScript_FoughtElectrode2
	goto_if_eq VAR_RESULT, B_OUTCOME_PLAYER_TELEPORTED, PowerPlant_EventScript_FoughtElectrode2
	setflag FLAG_FOUGHT_POWER_PLANT_ELECTRODE_2
	release
	end

PowerPlant_EventScript_FoughtElectrode2::
	setflag FLAG_FOUGHT_POWER_PLANT_ELECTRODE_2
	goto EventScript_RemoveStaticMon
	end

PowerPlant_FusionShrine_Dormant::
	msgbox PowerPlant_FusionShrine_DormantText
	goto PowerPlant_FusionShrine_Leave
	end
PowerPlant_FusionShrine_Leave::
	release
	end
PowerPlant_FusionShrine_DormantText::
	.string "An ancient shrine. Its energy\n"
	.string "seems to be dormant.$"
PowerPlant_FusionShrine_Intro::
	.string "A forgotten mirror guardian awaits.\p"
	.string "Awaken MIRRATH?$"
PowerPlant_FusionShrine_Awakens::
	.string "The shrine awakens!$"
PowerPlant_FusionShrine_Retreat::
	.string "Its energy returns to the shrine.\n"
	.string "You may challenge it again.$"

FusionMaster_SURGE_Visibility::
	goto_if_set FLAG_SYS_GAME_CLEAR, FusionMaster_SURGE_Visibility_Open
	setflag FLAG_TEMP_10
	clearflag FLAG_TEMP_11
	return
FusionMaster_SURGE_Visibility_Open::
	clearflag FLAG_TEMP_10
	setflag FLAG_TEMP_11
	return

FusionMaster_SURGE::
	lock
	faceplayer
	goto_if_unset FLAG_SYS_GAME_CLEAR, FusionMaster_SURGE_Leave
	setvar VAR_0x8004, 10
	special FusionMasterTaskStatus
	goto_if_eq VAR_RESULT, TRUE, FusionMaster_SURGE_Done
	msgbox FusionMaster_SURGE_Offer, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, FusionMaster_SURGE_Leave
	goto_if_defeated TRAINER_FUSION_MASTER_SURGE, FusionMaster_SURGE_Won
	trainerbattle_single TRAINER_FUSION_MASTER_SURGE, FusionMaster_SURGE_Intro, FusionMaster_SURGE_Defeat, FusionMaster_SURGE_Won, NO_MUSIC
	goto FusionMaster_SURGE_Leave
	end
FusionMaster_SURGE_Intro::
	.string "Time for the field trial!$"
FusionMaster_SURGE_Defeat::
	.string "You've passed the trial.$"

FusionMaster_SURGE_Won::
	setvar VAR_0x8004, 10
	special FusionMasterTaskClaim
	msgbox FusionMaster_SURGE_Reward
	goto FusionMaster_SURGE_Leave
	end
FusionMaster_SURGE_Done::
	msgbox FusionMaster_SURGE_Reward
FusionMaster_SURGE_Leave::
	release
	end
FusionMaster_SURGE_Offer::
	.string "The damaged energy core is secured.\nHelp me test the containment team.\pReady for the challenge?$"
FusionMaster_SURGE_Reward::
	.string "Take this sealed energy core back\nto the electric master.$"

FusionEntrance_MagneticDepths::
	lock
	faceplayer
	goto_if_unset FLAG_SYS_GAME_CLEAR, FusionEntrance_MagneticDepths_Dormant
	goto_if_eq VAR_FUSION_ORIGIN_PROGRESS, 0, FusionEntrance_MagneticDepths_Dormant
	msgbox FusionEntrance_MagneticDepths_Text, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, FusionEntrance_MagneticDepths_Leave
	warp MAP_FUSION_MAGNETIC_DEPTHS, 12, 19
	waitstate
	release
	end
FusionEntrance_MagneticDepths_Dormant::
	msgbox FusionEntrance_MagneticDepths_DormantText
FusionEntrance_MagneticDepths_Leave::
	release
	end
FusionEntrance_MagneticDepths_Text::
	.string "A magnetic pulse opens a passage.\p"
	.string "Enter the hidden chamber?$"
FusionEntrance_MagneticDepths_DormantText::
	.string "The passage is dormant.$"
