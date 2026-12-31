Route13_Frlg_MapScripts::
	map_script MAP_SCRIPT_ON_TRANSITION, FusionMaster_NINJA1_Transition
	.byte 0

Route13_EventScript_TrainerTips1::
	msgbox Route13_Text_LookToLeftOfThatPost, MSGBOX_SIGN
	end

Route13_EventScript_TrainerTips2::
	msgbox Route13_Text_SelectToSwitchItems, MSGBOX_SIGN
	end

Route13_EventScript_RouteSign::
	msgbox Route13_Text_RouteSign, MSGBOX_SIGN
	end

Route13_Text_SebastianIntro::
	.string "My bird POKéMON want to battle\n"
	.string "with you!$"

Route13_Text_SebastianDefeat::
	.string "My PIDGEY and PIDGEOTTO combo\n"
	.string "lost?$"

Route13_Text_SebastianPostBattle::
	.string "My POKéMON look happy even though\n"
	.string "they lost.$"

Route13_Text_SusieIntro::
	.string "I'm told I'm good for a kid.$"

Route13_Text_SusieDefeat::
	.string "Ohh!\n"
	.string "I lost!$"

Route13_Text_SusiePostBattle::
	.string "I want to become a good TRAINER.\n"
	.string "I'll train hard, just watch.$"

Route13_Text_ValerieIntro::
	.string "Wow!\n"
	.string "Your BADGES are too cool!$"

Route13_Text_ValerieDefeat::
	.string "Not enough!$"

Route13_Text_ValeriePostBattle::
	.string "You got those BADGES from GYM\n"
	.string "LEADERS. I know!$"

Route13_Text_GwenIntro::
	.string "My cute POKéMON wish to make your\n"
	.string "acquaintance.$"

Route13_Text_GwenDefeat::
	.string "Good going!\n"
	.string "You totally won!$"

Route13_Text_GwenPostBattle::
	.string "You have to make POKéMON battle\n"
	.string "to toughen them up.$"

Route13_Text_AlmaIntro::
	.string "I found CARBOS in a cave once\n"
	.string "while I was spelunking.$"

Route13_Text_AlmaDefeat::
	.string "Oh, too bad!\n"
	.string "I just messed up!$"

Route13_Text_AlmaPostBattle::
	.string "CARBOS boosted the SPEED of my\n"
	.string "POKéMON.$"

Route13_Text_PerryIntro::
	.string "I'm not going to lose.\n"
	.string "Not when the wind's blowing my way!$"

Route13_Text_PerryDefeat::
	.string "The wind turned!$"

Route13_Text_PerryPostBattle::
	.string "I'm beat.\n"
	.string "I guess I'll FLY home.$"

Route13_Text_LolaIntro::
	.string "Sure, I'll play with you, sweetie.$"

Route13_Text_LolaDefeat::
	.string "Oh!\n"
	.string "You little beast!$"

Route13_Text_LolaPostBattle::
	.string "I wonder which is stronger, male or\n"
	.string "female POKéMON?$"

Route13_Text_SheilaIntro::
	.string "Do you want to battle some\n"
	.string "POKéMON with me?$"

Route13_Text_SheilaDefeat::
	.string "It's over already?$"

Route13_Text_SheilaPostBattle::
	.string "I don't know anything about\n"
	.string "POKéMON actually.\p"
	.string "The ones I use… I picked them\n"
	.string "for their looks!$"

Route13_Text_JaredIntro::
	.string "What're you lookin' at?$"

Route13_Text_JaredDefeat::
	.string "Dang!\n"
	.string "Stripped gears!$"

Route13_Text_JaredPostBattle::
	.string "Get lost!$"

Route13_Text_RobertIntro::
	.string "I always go with bird POKéMON.\n"
	.string "I've dedicated myself to them.$"

Route13_Text_RobertDefeat::
	.string "Out of power!$"

Route13_Text_RobertPostBattle::
	.string "I wish I could fly like PIDGEY and\n"
	.string "PIDGEOTTO…$"

Route13_Text_LookToLeftOfThatPost::
	.string "TRAINER TIPS\p"
	.string "Look, look!\n"
	.string "Look to the left of that post!$"

Route13_Text_SelectToSwitchItems::
	.string "TRAINER TIPS\p"
	.string "Use SELECT to switch items in the\n"
	.string "ITEMS window.$"

Route13_Text_RouteSign::
	.string "ROUTE 13\n"
	.string "North to SILENCE BRIDGE$"



FusionMaster_NINJA1_Transition::
	call FusionMaster_NINJA1_Visibility
	end

FusionMaster_NINJA1_Visibility::
	goto_if_set FLAG_SYS_GAME_CLEAR, FusionMaster_NINJA1_Visibility_Open
	setflag FLAG_TEMP_10
	clearflag FLAG_TEMP_11
	return
FusionMaster_NINJA1_Visibility_Open::
	clearflag FLAG_TEMP_10
	setflag FLAG_TEMP_11
	return

FusionMaster_NINJA1::
	lock
	faceplayer
	goto_if_unset FLAG_SYS_GAME_CLEAR, FusionMaster_NINJA1_Leave
	setvar VAR_0x8004, 13
	special FusionMasterTaskStatus
	goto_if_eq VAR_RESULT, TRUE, FusionMaster_NINJA1_Done
	msgbox FusionMaster_NINJA1_Offer, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, FusionMaster_NINJA1_Leave
	goto_if_defeated TRAINER_FUSION_MASTER_NINJA1, FusionMaster_NINJA1_Won
	trainerbattle_single TRAINER_FUSION_MASTER_NINJA1, FusionMaster_NINJA1_Intro, FusionMaster_NINJA1_Defeat, FusionMaster_NINJA1_Won, NO_MUSIC
	goto FusionMaster_NINJA1_Leave
	end
FusionMaster_NINJA1_Intro::
	.string "Time for the field trial!$"
FusionMaster_NINJA1_Defeat::
	.string "You've passed the trial.$"

FusionMaster_NINJA1_Won::
	setvar VAR_0x8004, 13
	special FusionMasterTaskClaim
	msgbox FusionMaster_NINJA1_Reward
	goto FusionMaster_NINJA1_Leave
	end
FusionMaster_NINJA1_Done::
	msgbox FusionMaster_NINJA1_Reward
FusionMaster_NINJA1_Leave::
	release
	end
FusionMaster_NINJA1_Offer::
	.string "You found the first shadow scout.\nShow me how you handle pressure.\pReady for the challenge?$"
FusionMaster_NINJA1_Reward::
	.string "One shadow seal is yours.\nFind my other two comrades.$"
