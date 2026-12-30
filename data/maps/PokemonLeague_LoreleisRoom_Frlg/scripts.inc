PokemonLeague_LoreleisRoom_Frlg_MapScripts::
	map_script MAP_SCRIPT_ON_RESUME, PokemonLeague_LoreleisRoom_OnResume
	map_script MAP_SCRIPT_ON_LOAD, PokemonLeague_LoreleisRoom_OnLoad
	map_script MAP_SCRIPT_ON_TRANSITION, PokemonLeague_LoreleisRoom_OnTransition
	map_script MAP_SCRIPT_ON_WARP_INTO_MAP_TABLE, PokemonLeague_LoreleisRoom_OnWarp
	map_script MAP_SCRIPT_ON_FRAME_TABLE, PokemonLeague_LoreleisRoom_OnFrame
	.byte 0

PokemonLeague_LoreleisRoom_OnResume::
	setvar VAR_0x8004, 0
	call PokemonLeague_EventScript_DoLightingEffect
	end

PokemonLeague_LoreleisRoom_OnLoad::
	call_if_set FLAG_DEFEATED_LORELEI, PokemonLeague_LoreleisRoom_EventScript_SetDoorOpen
	call_if_eq VAR_MAP_SCENE_POKEMON_LEAGUE, 1, PokemonLeague_LoreleisRoom_EventScript_CloseEntry
	end

PokemonLeague_LoreleisRoom_EventScript_CloseEntry::
	call PokemonLeague_EventScript_CloseEntry
	return

PokemonLeague_LoreleisRoom_EventScript_SetDoorOpen::
	call PokemonLeague_EventScript_SetDoorOpen
	return

PokemonLeague_LoreleisRoom_OnTransition::
	setworldmapflag FLAG_WORLD_MAP_POKEMON_LEAGUE_LORELEIS_ROOM
	call PokemonLeague_LoreleisRoom_FusionPartnerVisibility
	end

PokemonLeague_LoreleisRoom_OnWarp::
	map_script_2 VAR_TEMP_1, 0, PokemonLeague_LoreleisRoom_EventScript_TurnPlayerNorth
	.2byte 0

PokemonLeague_LoreleisRoom_EventScript_TurnPlayerNorth::
	turnobject LOCALID_PLAYER, DIR_NORTH
	end

PokemonLeague_LoreleisRoom_OnFrame::
	map_script_2 VAR_MAP_SCENE_POKEMON_LEAGUE, 0, PokemonLeague_LoreleisRoom_EventScript_EnterRoom
	.2byte 0

PokemonLeague_LoreleisRoom_EventScript_EnterRoom::
	lockall
	call PokemonLeague_EventScript_EnterRoom
	setvar VAR_MAP_SCENE_POKEMON_LEAGUE, 1
	releaseall
	end

PokemonLeague_LoreleisRoom_EventScript_Lorelei::
	lock
	faceplayer
	famechecker FAMECHECKER_LORELEI, FCPICKSTATE_COLORED, UpdatePickStateFromSpecialVar8005
	goto_if_set FLAG_DEFEATED_LORELEI, PokemonLeague_LoreleisRoom_EventScript_PostBattle
	goto_if_set FLAG_SYS_GAME_CLEAR, PokemonLeague_LoreleisRoom_FusionPairBattle
	famechecker FAMECHECKER_LORELEI, 0
	famechecker FAMECHECKER_LORELEI, 1
	call PokemonLeague_LoreleisRoom_EventScript_Intro
	setflag FLAG_TEMP_3
	setflag FLAG_TEMP_5
	call PokemonLeague_LoreleisRoom_EventScript_Battle
	clearflag FLAG_TEMP_5
	goto PokemonLeague_LoreleisRoom_EventScript_DefeatedLorelei
	end

PokemonLeague_LoreleisRoom_EventScript_Intro::
	msgbox PokemonLeague_LoreleisRoom_Text_Intro
	return

PokemonLeague_LoreleisRoom_EventScript_Battle::
	trainerbattle_no_intro TRAINER_ELITE_FOUR_LORELEI, PokemonLeague_LoreleisRoom_Text_Defeat
	return

PokemonLeague_LoreleisRoom_EventScript_PostBattle::
	msgbox PokemonLeague_LoreleisRoom_Text_PostBattle
	release
	end

PokemonLeague_LoreleisRoom_EventScript_DefeatedLorelei::
	setflag FLAG_DEFEATED_LORELEI
	call PokemonLeague_EventScript_OpenDoor
	msgbox PokemonLeague_LoreleisRoom_Text_PostBattle
	release
	end

PokemonLeague_LoreleisRoom_Text_Intro::
	.string "Welcome to the POKéMON LEAGUE.\p"
	.string "I am LORELEI of the ELITE FOUR.\p"
	.string "No one can best me when it comes\n"
	.string "to icy POKéMON.\p"
	.string "Freezing moves are powerful.\p"
	.string "Your POKéMON will be at my mercy\n"
	.string "when they are frozen solid.\p"
	.string "Hahaha!\n"
	.string "Are you ready?{PLAY_BGM}{MUS_RG_ENCOUNTER_GYM_LEADER}$"

PokemonLeague_LoreleisRoom_Text_RematchIntro::
	.string "Welcome to the POKéMON LEAGUE.\p"
	.string "I, LORELEI of the ELITE FOUR,\n"
	.string "have returned!\p"
	.string "You know how it goes.\n"
	.string "No one can best me when it comes\l"
	.string "to icy POKéMON.\p"
	.string "Freezing moves are powerful.\p"
	.string "Your POKéMON will be at my mercy\n"
	.string "when they are frozen solid.\p"
	.string "Hahaha!\n"
	.string "Are you ready?{PLAY_BGM}{MUS_RG_ENCOUNTER_GYM_LEADER}$"

PokemonLeague_LoreleisRoom_Text_Defeat::
	.string "…Things shouldn't be this way!$"

PokemonLeague_LoreleisRoom_Text_PostBattle::
	.string "You're better than I thought.\n"
	.string "Go on ahead.\p"
	.string "You only got a taste of the\n"
	.string "POKéMON LEAGUE's power.$"


PokemonLeague_LoreleisRoom_FusionPartnerVisibility::
	clearflag FLAG_TEMP_6
	call_if_unset FLAG_SYS_GAME_CLEAR, PokemonLeague_LoreleisRoom_FusionHidePartner
	return

PokemonLeague_LoreleisRoom_FusionHidePartner::
	setflag FLAG_TEMP_6
	return

PokemonLeague_LoreleisRoom_FusionPairBattle::
	specialvar VAR_RESULT, IsIronmonRun
	goto_if_eq VAR_RESULT, TRUE, PokemonLeague_LoreleisRoom_FusionPairReady
	special HasEnoughMonsForDoubleBattle
	goto_if_ne VAR_RESULT, PLAYER_HAS_TWO_USABLE_MONS, PokemonLeague_LoreleisRoom_FusionPairNotReady
PokemonLeague_LoreleisRoom_FusionPairReady::
	msgbox PokemonLeague_LoreleisRoom_FusionTextPairIntro
	setflag FLAG_TEMP_3
	setflag FLAG_TEMP_5
	trainerbattle LOCALID_NONE, TRAINER_ELITE_FOUR_LORELEI_2, NULL, PokemonLeague_LoreleisRoom_Text_Defeat, NULL, LOCALID_NONE, TRAINER_ELITE_FOUR_BRUNO_2, NULL, PokemonLeague_BrunosRoom_Text_Defeat, NULL, NULL, PokemonLeague_LoreleisRoom_FusionTextPairNeedTwo, TRUE, TRUE, FALSE, FALSE, TRUE, FALSE, FALSE, TRUE
	clearflag FLAG_TEMP_5
	setflag FLAG_DEFEATED_LORELEI
	setflag FLAG_DEFEATED_BRUNO
	call PokemonLeague_EventScript_OpenDoor
	msgbox PokemonLeague_LoreleisRoom_FusionTextPairWon
	release
	end

PokemonLeague_LoreleisRoom_FusionPairNotReady::
	msgbox PokemonLeague_LoreleisRoom_FusionTextPairRetreat, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, YES, PokemonLeague_LoreleisRoom_FusionPairRetreat
	release
	end

PokemonLeague_LoreleisRoom_FusionPairRetreat::
	closemessage
	warp MAP_INDIGO_PLATEAU_POKEMON_CENTER_1F, 4, 3
	waitstate
	release
	end

PokemonLeague_LoreleisRoom_FusionTextPairIntro::
	.string "LORELEI: Welcome back, Champion.\p"
	.string "BRUNO and I fight as one team now.\n"
	.string "My snow will shield his power.\n"
	.string "Show us how well your partners\n"
	.string "work together!$"
PokemonLeague_LoreleisRoom_FusionTextPairWon::
	.string "BRUNO: A fine display of teamwork!\p"
	.string "LORELEI: Both of us concede.\n"
	.string "The next pair is waiting.$"
PokemonLeague_LoreleisRoom_FusionTextPairNeedTwo::
	.string "You need two healthy partners.$"
PokemonLeague_LoreleisRoom_FusionTextPairRetreat::
	.string "You need two healthy partners.\p"
	.string "Return to the lobby and restart?$"
