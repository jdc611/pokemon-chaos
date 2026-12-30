PokemonLeague_AgathasRoom_Frlg_MapScripts::
	map_script MAP_SCRIPT_ON_RESUME, PokemonLeague_AgathasRoom_OnResume
	map_script MAP_SCRIPT_ON_LOAD, PokemonLeague_AgathasRoom_OnLoad
	map_script MAP_SCRIPT_ON_TRANSITION, PokemonLeague_AgathasRoom_OnTransition
	map_script MAP_SCRIPT_ON_WARP_INTO_MAP_TABLE, PokemonLeague_AgathasRoom_OnWarp
	map_script MAP_SCRIPT_ON_FRAME_TABLE, PokemonLeague_AgathasRoom_OnFrame
	.byte 0

PokemonLeague_AgathasRoom_OnResume::
	setvar VAR_0x8004, 2
	call PokemonLeague_EventScript_DoLightingEffect
	end

PokemonLeague_AgathasRoom_OnLoad::
	call_if_set FLAG_DEFEATED_AGATHA, PokemonLeague_AgathasRoom_EventScript_SetDoorOpen
	call_if_eq VAR_MAP_SCENE_POKEMON_LEAGUE, 3, PokemonLeague_AgathasRoom_EventScript_CloseEntry
	end

PokemonLeague_AgathasRoom_EventScript_CloseEntry::
	call PokemonLeague_EventScript_CloseEntry
	return

PokemonLeague_AgathasRoom_EventScript_SetDoorOpen::
	call PokemonLeague_EventScript_SetDoorOpen
	return

PokemonLeague_AgathasRoom_OnWarp::
	map_script_2 VAR_TEMP_1, 0, PokemonLeague_AgathasRoom_EventScript_TurnPlayerNorth
	.2byte 0

PokemonLeague_AgathasRoom_EventScript_TurnPlayerNorth::
	turnobject LOCALID_PLAYER, DIR_NORTH
	end

PokemonLeague_AgathasRoom_OnFrame::
	map_script_2 VAR_MAP_SCENE_POKEMON_LEAGUE, 2, PokemonLeague_AgathasRoom_EventScript_EnterRoom
	.2byte 0

PokemonLeague_AgathasRoom_EventScript_EnterRoom::
	lockall
	call PokemonLeague_EventScript_EnterRoom
	setvar VAR_MAP_SCENE_POKEMON_LEAGUE, 3
	releaseall
	end

PokemonLeague_AgathasRoom_EventScript_Agatha::
	lock
	faceplayer
	famechecker FAMECHECKER_AGATHA, FCPICKSTATE_COLORED, UpdatePickStateFromSpecialVar8005
	goto_if_set FLAG_DEFEATED_AGATHA, PokemonLeague_AgathasRoom_EventScript_PostBattle
	goto_if_set FLAG_SYS_GAME_CLEAR, PokemonLeague_AgathasRoom_FusionPairBattle
	famechecker FAMECHECKER_AGATHA, 0
	famechecker FAMECHECKER_AGATHA, 4
	famechecker FAMECHECKER_OAK, 4
	call PokemonLeague_AgathasRoom_EventScript_Intro
	setflag FLAG_TEMP_3
	setflag FLAG_TEMP_5
	call PokemonLeague_AgathasRoom_EventScript_Battle
	clearflag FLAG_TEMP_5
	goto PokemonLeague_AgathasRoom_EventScript_DefeatedAgatha
	end

PokemonLeague_AgathasRoom_EventScript_Intro::
	msgbox PokemonLeague_AgathasRoom_Text_Intro
	return

PokemonLeague_AgathasRoom_EventScript_Battle::
	trainerbattle_no_intro TRAINER_ELITE_FOUR_AGATHA, PokemonLeague_AgathasRoom_Text_Defeat
	return

PokemonLeague_AgathasRoom_EventScript_PostBattle::
	msgbox PokemonLeague_AgathasRoom_Text_PostBattle
	release
	end

PokemonLeague_AgathasRoom_EventScript_DefeatedAgatha::
	setflag FLAG_DEFEATED_AGATHA
	call PokemonLeague_EventScript_OpenDoor
	msgbox PokemonLeague_AgathasRoom_Text_PostBattle
	release
	end

PokemonLeague_AgathasRoom_Text_Intro::
	.string "I am AGATHA of the ELITE FOUR.\p"
	.string "I hear OAK's taken a lot of\n"
	.string "interest in you, child.\p"
	.string "That old duff was once tough and\n"
	.string "handsome.\p"
	.string "But that was decades ago.\n"
	.string "He's a shadow of his former self.\p"
	.string "Now he just wants to fiddle with\n"
	.string "his POKéDEX.\p"
	.string "He's wrong.\n"
	.string "POKéMON are for battling!\p"
	.string "{PLAYER}! I'll show you how a real\n"
	.string "TRAINER battles!{PLAY_BGM}{MUS_RG_ENCOUNTER_GYM_LEADER}$"

PokemonLeague_AgathasRoom_Text_RematchIntro::
	.string "I am AGATHA of the ELITE FOUR.\p"
	.string "You're the child that OAK's taken\n"
	.string "under his wing, aren't you?\p"
	.string "That old duff was once tough and\n"
	.string "handsome.\p"
	.string "But that was decades ago.\n"
	.string "He's a shadow of his former self.\p"
	.string "Now he just wants to fiddle with\n"
	.string "his POKéDEX.\p"
	.string "He's wrong.\n"
	.string "POKéMON are for battling!\p"
	.string "{PLAYER}! I'll show you how a real\n"
	.string "TRAINER battles!{PLAY_BGM}{MUS_RG_ENCOUNTER_GYM_LEADER}$"

PokemonLeague_AgathasRoom_Text_Defeat::
	.string "Oh, my!\n"
	.string "You're something special, child!$"

PokemonLeague_AgathasRoom_Text_PostBattle::
	.string "You win!\p"
	.string "I see what the old duff sees in\n"
	.string "you now.\p"
	.string "I have nothing else to say.\n"
	.string "Run along now, child!$"


PokemonLeague_AgathasRoom_OnTransition::
	call PokemonLeague_AgathasRoom_FusionPartnerVisibility
	end

PokemonLeague_AgathasRoom_FusionPartnerVisibility::
	clearflag FLAG_TEMP_6
	call_if_unset FLAG_SYS_GAME_CLEAR, PokemonLeague_AgathasRoom_FusionHidePartner
	return

PokemonLeague_AgathasRoom_FusionHidePartner::
	setflag FLAG_TEMP_6
	return

PokemonLeague_AgathasRoom_FusionPairBattle::
	specialvar VAR_RESULT, IsIronmonRun
	goto_if_eq VAR_RESULT, TRUE, PokemonLeague_AgathasRoom_FusionPairReady
	special HasEnoughMonsForDoubleBattle
	goto_if_ne VAR_RESULT, PLAYER_HAS_TWO_USABLE_MONS, PokemonLeague_AgathasRoom_FusionPairNotReady
PokemonLeague_AgathasRoom_FusionPairReady::
	msgbox PokemonLeague_AgathasRoom_FusionTextPairIntro
	setflag FLAG_TEMP_3
	setflag FLAG_TEMP_5
	trainerbattle LOCALID_NONE, TRAINER_ELITE_FOUR_AGATHA_2, NULL, PokemonLeague_AgathasRoom_Text_Defeat, NULL, LOCALID_NONE, TRAINER_ELITE_FOUR_LANCE_2, NULL, PokemonLeague_LancesRoom_Text_Defeat, NULL, NULL, PokemonLeague_AgathasRoom_FusionTextPairNeedTwo, TRUE, TRUE, FALSE, FALSE, TRUE, FALSE, FALSE, TRUE
	clearflag FLAG_TEMP_5
	setflag FLAG_DEFEATED_AGATHA
	setflag FLAG_DEFEATED_LANCE
	call PokemonLeague_EventScript_OpenDoor
	msgbox PokemonLeague_AgathasRoom_FusionTextPairWon
	release
	end

PokemonLeague_AgathasRoom_FusionPairNotReady::
	msgbox PokemonLeague_AgathasRoom_FusionTextPairRetreat, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, YES, PokemonLeague_AgathasRoom_FusionPairRetreat
	release
	end

PokemonLeague_AgathasRoom_FusionPairRetreat::
	closemessage
	warp MAP_INDIGO_PLATEAU_POKEMON_CENTER_1F, 4, 3
	waitstate
	release
	end

PokemonLeague_AgathasRoom_FusionTextPairIntro::
	.string "AGATHA: You passed the first pair.\n"
	.string "LANCE and I will test your nerve.\p"
	.string "My shadows and his dragons\n"
	.string "will fight side by side.\p"
	.string "Ready, Champion?$"
PokemonLeague_AgathasRoom_FusionTextPairWon::
	.string "LANCE: We concede, Champion.\n"
	.string "AGATHA: OAK is waiting for you.\p"
	.string "Go on. Show him what you learned.$"
PokemonLeague_AgathasRoom_FusionTextPairNeedTwo::
	.string "You need two healthy partners.$"
PokemonLeague_AgathasRoom_FusionTextPairRetreat::
	.string "You need two healthy partners.\n"
	.string "Return to the lobby and restart?$"
