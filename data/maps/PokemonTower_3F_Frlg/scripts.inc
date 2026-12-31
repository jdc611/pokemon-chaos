PokemonTower_3F_Frlg_MapScripts::
	map_script MAP_SCRIPT_ON_TRANSITION, FusionMaster_SABRINA_Transition
	.byte 0

PokemonTower_3F_EventScript_Patricia::
	trainerbattle_single TRAINER_CHANNELER_PATRICIA, PokemonTower_3F_Text_PatriciaIntro, PokemonTower_3F_Text_PatriciaDefeat
	msgbox PokemonTower_3F_Text_PatriciaPostBattle, MSGBOX_AUTOCLOSE
	end

PokemonTower_3F_EventScript_Carly::
	trainerbattle_single TRAINER_CHANNELER_CARLY, PokemonTower_3F_Text_CarlyIntro, PokemonTower_3F_Text_CarlyDefeat
	msgbox PokemonTower_3F_Text_CarlyPostBattle, MSGBOX_AUTOCLOSE
	end

PokemonTower_3F_EventScript_Hope::
	trainerbattle_single TRAINER_CHANNELER_HOPE, PokemonTower_3F_Text_HopeIntro, PokemonTower_3F_Text_HopeDefeat
	msgbox PokemonTower_3F_Text_HopePostBattle, MSGBOX_AUTOCLOSE
	end

PokemonTower_3F_Text_HopeIntro::
	.string "Urrg… Awaa…\n"
	.string "Huhu… Graa…$"

PokemonTower_3F_Text_HopeDefeat::
	.string "Hwa!\n"
	.string "I'm saved!$"

PokemonTower_3F_Text_HopePostBattle::
	.string "The ghosts can be identified by\n"
	.string "the SILPH SCOPE.$"

PokemonTower_3F_Text_CarlyIntro::
	.string "Kekeke…\n"
	.string "Kwaaah!$"

PokemonTower_3F_Text_CarlyDefeat::
	.string "Hmm?\n"
	.string "What am I doing?$"

PokemonTower_3F_Text_CarlyPostBattle::
	.string "Sorry!\n"
	.string "I was possessed!$"

PokemonTower_3F_Text_PatriciaIntro::
	.string "Be gone!\n"
	.string "Malevolent spirit!$"

PokemonTower_3F_Text_PatriciaDefeat::
	.string "Whew!\n"
	.string "The spirit left!$"

PokemonTower_3F_Text_PatriciaPostBattle::
	.string "The others above…\n"
	.string "They must have been possessed.$"



FusionMaster_SABRINA_Transition::
	call FusionMaster_SABRINA_Visibility
	end

FusionMaster_SABRINA_Visibility::
	goto_if_set FLAG_SYS_GAME_CLEAR, FusionMaster_SABRINA_Visibility_Open
	setflag FLAG_TEMP_10
	clearflag FLAG_TEMP_11
	return
FusionMaster_SABRINA_Visibility_Open::
	clearflag FLAG_TEMP_10
	setflag FLAG_TEMP_11
	return

FusionMaster_SABRINA::
	lock
	faceplayer
	goto_if_unset FLAG_SYS_GAME_CLEAR, FusionMaster_SABRINA_Leave
	setvar VAR_0x8004, 12
	special FusionMasterTaskStatus
	goto_if_eq VAR_RESULT, TRUE, FusionMaster_SABRINA_Done
	msgbox FusionMaster_SABRINA_Offer, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, FusionMaster_SABRINA_Leave
	goto_if_defeated TRAINER_FUSION_MASTER_SABRINA, FusionMaster_SABRINA_Won
	trainerbattle_single TRAINER_FUSION_MASTER_SABRINA, FusionMaster_SABRINA_Intro, FusionMaster_SABRINA_Defeat, FusionMaster_SABRINA_Won, NO_MUSIC
	goto FusionMaster_SABRINA_Leave
	end
FusionMaster_SABRINA_Intro::
	.string "Time for the field trial!$"
FusionMaster_SABRINA_Defeat::
	.string "You've passed the trial.$"

FusionMaster_SABRINA_Won::
	setvar VAR_0x8004, 12
	special FusionMasterTaskClaim
	msgbox FusionMaster_SABRINA_Reward
	goto FusionMaster_SABRINA_Leave
	end
FusionMaster_SABRINA_Done::
	msgbox FusionMaster_SABRINA_Reward
FusionMaster_SABRINA_Leave::
	release
	end
FusionMaster_SABRINA_Offer::
	.string "The shadows have been restless.\nHelp me settle this spectral team.\pReady for the challenge?$"
FusionMaster_SABRINA_Reward::
	.string "The disturbance has calmed.\nReport what happened to the seer.$"
