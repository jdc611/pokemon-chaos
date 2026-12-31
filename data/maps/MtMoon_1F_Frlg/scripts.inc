MtMoon_1F_Frlg_MapScripts::
	map_script MAP_SCRIPT_ON_TRANSITION, MtMoon_1F_OnTransition
	.byte 0

MtMoon_1F_OnTransition::
	call FusionMaster_BROCK_Visibility
	setworldmapflag FLAG_WORLD_MAP_MT_MOON_1F
	end

MtMoon_1F_EventScript_ZubatSign::
	msgbox MtMoon_1F_Text_ZubatIsABloodsucker, MSGBOX_SIGN
	end

MtMoon_1F_EventScript_Marcos::
	trainerbattle_single TRAINER_HIKER_MARCOS, MtMoon_1F_Text_MarcosIntro, MtMoon_1F_Text_MarcosDefeat
	msgbox MtMoon_1F_Text_MarcosPostBattle, MSGBOX_AUTOCLOSE
	end

MtMoon_1F_EventScript_Josh::
	trainerbattle_single TRAINER_YOUNGSTER_JOSH, MtMoon_1F_Text_JoshIntro, MtMoon_1F_Text_JoshDefeat
	msgbox MtMoon_1F_Text_JoshPostBattle, MSGBOX_AUTOCLOSE
	end

MtMoon_1F_EventScript_Miriam::
	trainerbattle_single TRAINER_LASS_MIRIAM, MtMoon_1F_Text_MiriamIntro, MtMoon_1F_Text_MiriamDefeat
	msgbox MtMoon_1F_Text_MiriamPostBattle, MSGBOX_AUTOCLOSE
	end

MtMoon_1F_EventScript_Iris::
	trainerbattle_single TRAINER_LASS_IRIS, MtMoon_1F_Text_IrisIntro, MtMoon_1F_Text_IrisDefeat
	msgbox MtMoon_1F_Text_IrisPostBattle, MSGBOX_AUTOCLOSE
	end

MtMoon_1F_EventScript_Jovan::
	trainerbattle_single TRAINER_SUPER_NERD_JOVAN, MtMoon_1F_Text_JovanIntro, MtMoon_1F_Text_JovanDefeat
	msgbox MtMoon_1F_Text_JovanPostBattle, MSGBOX_AUTOCLOSE
	end

MtMoon_1F_EventScript_Kent::
	trainerbattle_single TRAINER_BUG_CATCHER_KENT, MtMoon_1F_Text_KentIntro, MtMoon_1F_Text_KentDefeat
	msgbox MtMoon_1F_Text_KentPostBattle, MSGBOX_AUTOCLOSE
	end

MtMoon_1F_EventScript_Robby::
	trainerbattle_single TRAINER_BUG_CATCHER_ROBBY, MtMoon_1F_Text_RobbyIntro, MtMoon_1F_Text_RobbyDefeat
	msgbox MtMoon_1F_Text_RobbyPostBattle, MSGBOX_AUTOCLOSE
	end

MtMoon_1F_Text_MarcosIntro::
	.string "WHOA!\n"
	.string "You shocked me!\l"
	.string "…Oh, you're just a kid!$"

MtMoon_1F_Text_MarcosDefeat::
	.string "Wow!\n"
	.string "Shocked again!$"

MtMoon_1F_Text_MarcosPostBattle::
	.string "Kids like you shouldn't be\n"
	.string "wandering around here in the dark.$"

MtMoon_1F_Text_JoshIntro::
	.string "Did you come to explore the cave,\n"
	.string "too?$"

MtMoon_1F_Text_JoshDefeat::
	.string "Losing stinks!\n"
	.string "It's so uncool.$"

MtMoon_1F_Text_JoshPostBattle::
	.string "I came all the way down here to\n"
	.string "show off to girls.$"

MtMoon_1F_Text_MiriamIntro::
	.string "Wow! It's way bigger in here than\n"
	.string "I thought!$"

MtMoon_1F_Text_MiriamDefeat::
	.string "Oh!\n"
	.string "I lost it!$"

MtMoon_1F_Text_MiriamPostBattle::
	.string "How do you get out of here?\n"
	.string "It's so big, I may get lost.$"

MtMoon_1F_Text_JovanIntro::
	.string "What!\n"
	.string "Don't sneak up on me!$"

MtMoon_1F_Text_JovanDefeat::
	.string "My POKéMON won't do!$"

MtMoon_1F_Text_JovanPostBattle::
	.string "I have to find stronger POKéMON.\n"
	.string "Where might they be?$"

MtMoon_1F_Text_IrisIntro::
	.string "What?\n"
	.string "I'm waiting for my friends to find\l"
	.string "me here.$"

MtMoon_1F_Text_IrisDefeat::
	.string "I lost?$"

MtMoon_1F_Text_IrisPostBattle::
	.string "I came because I heard there are\n"
	.string "some very rare fossils here.$"

MtMoon_1F_Text_KentIntro::
	.string "Suspicious men are in the cave.\n"
	.string "What about you?$"

MtMoon_1F_Text_KentDefeat::
	.string "You got me!$"

MtMoon_1F_Text_KentPostBattle::
	.string "I saw them!\n"
	.string "I'm sure they're from TEAM ROCKET!$"

MtMoon_1F_Text_RobbyIntro::
	.string "You need to go through this cave\n"
	.string "to get to CERULEAN CITY.$"

MtMoon_1F_Text_RobbyDefeat::
	.string "I lost.$"

MtMoon_1F_Text_RobbyPostBattle::
	.string "ZUBAT is tough!\n"
	.string "But if you can catch one, you'll\l"
	.string "be able to count on it.$"

MtMoon_1F_Text_ZubatIsABloodsucker::
	.string "Beware!\n"
	.string "ZUBAT is a bloodsucker!$"

MtMoon_1F_Text_BrockHelpsExcavateFossils::
	.string "Hi, I'm excavating for fossils here\n"
	.string "under MT. MOON.\p"
	.string "Sometimes, BROCK of PEWTER GYM\n"
	.string "lends me a hand.$"


FusionMaster_BROCK_Visibility::
	goto_if_set FLAG_SYS_GAME_CLEAR, FusionMaster_BROCK_Visibility_Open
	setflag FLAG_TEMP_10
	clearflag FLAG_TEMP_11
	return
FusionMaster_BROCK_Visibility_Open::
	clearflag FLAG_TEMP_10
	setflag FLAG_TEMP_11
	return

FusionMaster_BROCK::
	lock
	faceplayer
	goto_if_unset FLAG_SYS_GAME_CLEAR, FusionMaster_BROCK_Leave
	setvar VAR_0x8004, 8
	special FusionMasterTaskStatus
	goto_if_eq VAR_RESULT, TRUE, FusionMaster_BROCK_Done
	msgbox FusionMaster_BROCK_Offer, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, FusionMaster_BROCK_Leave
	goto_if_defeated TRAINER_FUSION_MASTER_BROCK, FusionMaster_BROCK_Won
	trainerbattle_single TRAINER_FUSION_MASTER_BROCK, FusionMaster_BROCK_Intro, FusionMaster_BROCK_Defeat, FusionMaster_BROCK_Won, NO_MUSIC
	goto FusionMaster_BROCK_Leave
	end
FusionMaster_BROCK_Intro::
	.string "Time for the field trial!$"
FusionMaster_BROCK_Defeat::
	.string "You've passed the trial.$"

FusionMaster_BROCK_Won::
	setvar VAR_0x8004, 8
	special FusionMasterTaskClaim
	msgbox FusionMaster_BROCK_Reward
	goto FusionMaster_BROCK_Leave
	end
FusionMaster_BROCK_Done::
	msgbox FusionMaster_BROCK_Reward
FusionMaster_BROCK_Leave::
	release
	end
FusionMaster_BROCK_Offer::
	.string "I study fused fossils. Help me test\nmy field team before you leave.\pReady for the challenge?$"
FusionMaster_BROCK_Reward::
	.string "My fossil research is complete.\nTell the rock master what we found.$"
