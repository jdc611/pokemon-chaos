.equ NUM_BOULDERS_PRESENT, VAR_TEMP_2

SeafoamIslands_B4F_Frlg_MapScripts::
	map_script MAP_SCRIPT_ON_TRANSITION, SeafoamIslands_B4F_OnTransition
	map_script MAP_SCRIPT_ON_RESUME, SeafoamIslands_B4F_OnResume
	map_script MAP_SCRIPT_ON_LOAD, SeafoamIslands_B4F_OnLoad
	map_script MAP_SCRIPT_ON_WARP_INTO_MAP_TABLE, SeafoamIslands_B4F_OnWarp
	map_script MAP_SCRIPT_ON_FRAME_TABLE, SeafoamIslands_B4F_OnFrame
	.byte 0

SeafoamIslands_B4F_OnResume::
	call_if_set FLAG_SYS_CTRL_OBJ_DELETE, SeafoamIslands_B4F_EventScript_TryRemoveArticuno
	end

SeafoamIslands_B4F_EventScript_TryRemoveArticuno::
	specialvar VAR_RESULT, GetBattleOutcome
	goto_if_ne VAR_RESULT, B_OUTCOME_CAUGHT, Common_EventScript_NopReturn
	removeobject VAR_LAST_TALKED
	return

SeafoamIslands_B4F_OnTransition::
	call_if_unset FLAG_FOUGHT_ARTICUNO, SeafoamIslands_B4F_EventScript_ShowArticuno
	call_if_unset FLAG_STOPPED_SEAFOAM_B4F_CURRENT, SeafoamIslands_B4F_EventScript_CheckStoppedCurrent
	call_if_set FLAG_STOPPED_SEAFOAM_B4F_CURRENT, SeafoamIslands_B4F_EventScript_SetNoCurrentLayout
	end

SeafoamIslands_B4F_EventScript_CheckStoppedCurrent::
	setvar NUM_BOULDERS_PRESENT, 0
	call_if_unset FLAG_HIDE_SEAFOAM_B4F_BOULDER_1, SeafoamIslands_B4F_EventScript_AddBoulderPresent
	call_if_unset FLAG_HIDE_SEAFOAM_B4F_BOULDER_2, SeafoamIslands_B4F_EventScript_AddBoulderPresent
	call_if_eq NUM_BOULDERS_PRESENT, 2, SeafoamIslands_B4F_EventScript_StoppedCurrent
	return

SeafoamIslands_B4F_EventScript_StoppedCurrent::
	setflag FLAG_STOPPED_SEAFOAM_B4F_CURRENT
	return

SeafoamIslands_B4F_EventScript_SetNoCurrentLayout::
	setmaplayoutindex LAYOUT_SEAFOAM_ISLANDS_B4F_CURRENT_STOPPED
	return

SeafoamIslands_B4F_EventScript_ShowArticuno::
	clearflag FLAG_HIDE_ARTICUNO
	return

SeafoamIslands_B4F_OnLoad::
	setvar NUM_BOULDERS_PRESENT, 0
	call_if_unset FLAG_HIDE_SEAFOAM_B4F_BOULDER_1, SeafoamIslands_B4F_EventScript_AddBoulderPresent
	call_if_unset FLAG_HIDE_SEAFOAM_B4F_BOULDER_2, SeafoamIslands_B4F_EventScript_AddBoulderPresent
	goto_if_eq NUM_BOULDERS_PRESENT, 2, SeafoamIslands_B4F_EventScript_SetCalmWaterNearStairs
	end

SeafoamIslands_B4F_EventScript_SetCalmWaterNearStairs::
	setmetatile 12, 14, METATILE_GeneralFrlg_CalmWater, 0
	setmetatile 13, 14, METATILE_GeneralFrlg_CalmWater, 0
	end

SeafoamIslands_B4F_OnWarp::
	map_script_2 VAR_MAP_SCENE_SEAFOAM_ISLANDS_B4F, 1, SeafoamIslands_B4F_EventScript_WarpInOnCurrent
	.2byte 0

SeafoamIslands_B4F_EventScript_WarpInOnCurrent::
	turnobject LOCALID_PLAYER, DIR_NORTH
	special ForcePlayerToStartSurfing
	end

SeafoamIslands_B4F_OnFrame::
	map_script_2 VAR_MAP_SCENE_SEAFOAM_ISLANDS_B4F, 1, SeafoamIslands_B4F_EventScript_EnterOnCurrent
	map_script_2 VAR_TEMP_1, 1, SeafoamIslands_B4F_EventScript_EnterByFalling
	.2byte 0

@ The current the player is forced in on from B3F
SeafoamIslands_B4F_EventScript_EnterOnCurrent::
	lockall
	applymovement LOCALID_PLAYER, SeafoamIslands_B4F_Movement_EnterOnCurrent
	waitmovement 0
	setvar VAR_MAP_SCENE_SEAFOAM_ISLANDS_B4F, 0
	releaseall
	end

SeafoamIslands_B4F_Movement_EnterOnCurrent::
	walk_fast_up
	walk_fast_up
	walk_fast_up
	step_end

@ The current the player lands on when entering the map by falling
SeafoamIslands_B4F_EventScript_EnterByFalling::
	lockall
	setvar NUM_BOULDERS_PRESENT, 0
	call_if_unset FLAG_HIDE_SEAFOAM_B4F_BOULDER_1, SeafoamIslands_B4F_EventScript_AddBoulderPresent
	call_if_unset FLAG_HIDE_SEAFOAM_B4F_BOULDER_2, SeafoamIslands_B4F_EventScript_AddBoulderPresent
	goto_if_eq NUM_BOULDERS_PRESENT, 2, SeafoamIslands_B4F_EventScript_CurrentBlocked
	getplayerxy VAR_0x8008, VAR_0x8009
	call_if_lt VAR_0x8008, 9, SeafoamIslands_B4F_EventScript_RideCurrentFar
	call_if_ge VAR_0x8008, 9, SeafoamIslands_B4F_EventScript_RideCurrentClose
	special SeafoamIslandsB4F_CurrentDumpsPlayerOnLand
	setvar VAR_TEMP_1, 0
	releaseall
	end

SeafoamIslands_B4F_EventScript_AddBoulderPresent::
	addvar NUM_BOULDERS_PRESENT, 1
	return

SeafoamIslands_B4F_EventScript_RideCurrentFar::
	applymovement LOCALID_PLAYER, SeafoamIslands_B4F_Movement_RideCurrentFar
	waitmovement 0
	return

SeafoamIslands_B4F_EventScript_RideCurrentClose::
	applymovement LOCALID_PLAYER, SeafoamIslands_B4F_Movement_RideCurrentClose
	waitmovement 0
	return

SeafoamIslands_B4F_EventScript_CurrentBlocked::
	setvar VAR_TEMP_1, 0
	releaseall
	end

SeafoamIslands_B4F_Movement_RideCurrentFar::
	walk_up
	walk_up
	walk_up
	walk_right
	walk_right
	walk_right
	walk_right
	walk_up
	step_end

SeafoamIslands_B4F_Movement_RideCurrentClose::
	walk_up
	walk_up
	walk_up
	walk_right
	walk_right
	walk_right
	walk_up
	step_end

@ Triggers blocking re-entry to B3F
SeafoamIslands_B4F_EventScript_UpwardCurrent::
	lockall
	applymovement LOCALID_PLAYER, SeafoamIslands_B4F_Movement_WalkUp
	waitmovement 0
	releaseall
	end

SeafoamIslands_B4F_Movement_WalkUp::
	walk_up
	step_end

SeafoamIslands_B4F_EventScript_Articuno::
	goto FusionEntrance_AbyssalGrotto
	end

FusionEncounter_AbyssalGrotto::
	lock
	faceplayer
	goto_if_eq VAR_FUSION_ORIGIN_PROGRESS, 0, SeafoamIslands_B4F_FusionShrine_Dormant
	msgbox SeafoamIslands_B4F_FusionShrine_Intro, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, SeafoamIslands_B4F_FusionShrine_Leave
	setwildbattle SPECIES_SOMNIMBUS, 75
	waitse
	playmoncry SPECIES_SOMNIMBUS, CRY_MODE_ENCOUNTER
	message SeafoamIslands_B4F_FusionShrine_Awakens
	waitmessage
	waitmoncry
	delay 10
	playbgm MUS_RG_ENCOUNTER_GYM_LEADER, 0
	waitbuttonpress
	setflag FLAG_SYS_CTRL_OBJ_DELETE
	special BattleSetup_StartLegendaryBattle
	clearflag FLAG_SYS_CTRL_OBJ_DELETE
	specialvar VAR_RESULT, GetBattleOutcome
	goto_if_eq VAR_RESULT, B_OUTCOME_WON, SeafoamIslands_B4F_EventScript_DefeatedArticuno
	goto_if_eq VAR_RESULT, B_OUTCOME_RAN, SeafoamIslands_B4F_EventScript_RanFromArticuno
	goto_if_eq VAR_RESULT, B_OUTCOME_PLAYER_TELEPORTED, SeafoamIslands_B4F_EventScript_RanFromArticuno
	goto_if_ne VAR_RESULT, B_OUTCOME_CAUGHT, SeafoamIslands_B4F_FusionShrine_Leave
	setflag FLAG_FOUGHT_ARTICUNO
	setflag FLAG_HIDE_ARTICUNO
	removeobject 1
	setvar VAR_0x8004, 1
	special FusionOriginCaptured
	release
	end

SeafoamIslands_B4F_EventScript_DefeatedArticuno::
	msgbox SeafoamIslands_B4F_FusionShrine_Retreat
	release
	end

SeafoamIslands_B4F_EventScript_RanFromArticuno::
	setvar VAR_0x8004, SPECIES_SOMNIMBUS
	goto EventScript_MonFlewAway
	end

SeafoamIslands_B4F_EventScript_BoulderHintSign::
	msgbox SeafoamIslands_B4F_Text_BouldersMightChangeWaterFlow, MSGBOX_SIGN
	setvar VAR_0x8004, 1
	call EventScript_FusionRelicCache
	end

SeafoamIslands_B4F_EventScript_FastCurrentSign::
	msgbox SeafoamIslands_B4F_Text_DangerFastCurrent, MSGBOX_SIGN
	end

Text_RockSlideTeach::
	.string "When you're up on a rocky mountain\n"
	.string "like this, rockslides are a threat.\p"
	.string "Can you imagine?\n"
	.string "Boulders tumbling down on you?\p"
	.string "That'd be, like, waaaaaaaaaaah!\n"
	.string "Total terror!\p"
	.string "You don't seem to be scared.\n"
	.string "Want to try using ROCK SLIDE?$"

Text_RockSlideDeclined::
	.string "Oh, so you are scared after all.$"

Text_RockSlideWhichMon::
	.string "Which POKéMON should I teach\n"
	.string "ROCK SLIDE?$"

Text_RockSlideTaught::
	.string "It might be scary to use it in this\n"
	.string "tunnel…$"

SeafoamIslands_B4F_Text_BouldersMightChangeWaterFlow::
	.string "Hint: Boulders might change the\n"
	.string "flow of water.$"

SeafoamIslands_B4F_Text_DangerFastCurrent::
	.string "DANGER\n"
	.string "Fast current!$"


SeafoamIslands_B4F_FusionShrine_Dormant::
	msgbox SeafoamIslands_B4F_FusionShrine_DormantText
	goto SeafoamIslands_B4F_FusionShrine_Leave
	end
SeafoamIslands_B4F_FusionShrine_Leave::
	release
	end
SeafoamIslands_B4F_FusionShrine_DormantText::
	.string "An ancient shrine. Its energy\n"
	.string "seems to be dormant.$"
SeafoamIslands_B4F_FusionShrine_Intro::
	.string "A dormant cloud spirit rests within.\p"
	.string "Awaken SOMNIMBUS?$"
SeafoamIslands_B4F_FusionShrine_Awakens::
	.string "The shrine awakens!$"
SeafoamIslands_B4F_FusionShrine_Retreat::
	.string "Its energy returns to the shrine.\n"
	.string "You may challenge it again.$"

FusionEntrance_AbyssalGrotto::
	lock
	faceplayer
	goto_if_unset FLAG_SYS_GAME_CLEAR, FusionEntrance_AbyssalGrotto_Dormant
	goto_if_eq VAR_FUSION_ORIGIN_PROGRESS, 0, FusionEntrance_AbyssalGrotto_Dormant
	msgbox FusionEntrance_AbyssalGrotto_Text, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, FusionEntrance_AbyssalGrotto_Leave
	warp MAP_FUSION_ABYSSAL_GROTTO, 13, 20
	waitstate
	release
	end
FusionEntrance_AbyssalGrotto_Dormant::
	msgbox FusionEntrance_AbyssalGrotto_DormantText
FusionEntrance_AbyssalGrotto_Leave::
	release
	end
FusionEntrance_AbyssalGrotto_Text::
	.string "A hidden passage opens below.\p"
	.string "Enter the hidden chamber?$"
FusionEntrance_AbyssalGrotto_DormantText::
	.string "The passage is dormant.$"
