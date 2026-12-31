Route15_Frlg_MapScripts::
	map_script MAP_SCRIPT_ON_TRANSITION, FusionMaster_NINJA3_Transition
	.byte 0

Route15_EventScript_RouteSign::
	msgbox Route15_Text_RouteSign, MSGBOX_SIGN
	end

Route15_Text_KindraIntro::
	.string "I just got some POKéMON in trades.\n"
	.string "Can I try them out on you?$"

Route15_Text_KindraDefeat::
	.string "Not good enough!$"

Route15_Text_KindraPostBattle::
	.string "You can't change the nickname of\n"
	.string "any POKéMON you get in a trade.\p"
	.string "Only the Original TRAINER can get\n"
	.string "the nickname changed.$"

Route15_Text_BeckyIntro::
	.string "You look gentle, so I think I can\n"
	.string "beat you.\p"
	.string "I'll give it a go!$"

Route15_Text_BeckyDefeat::
	.string "No, wrong!$"

Route15_Text_BeckyPostBattle::
	.string "I'm afraid of BIKERS. They look so\n"
	.string "ugly and mean!$"

Route15_Text_EdwinIntro::
	.string "When I whistle, I can summon bird\n"
	.string "POKéMON.$"

Route15_Text_EdwinDefeat::
	.string "Ow!\n"
	.string "That's tragic!$"

Route15_Text_EdwinPostBattle::
	.string "Maybe I'm not cut out for battles.\n"
	.string "I'm not the right type, I guess.$"

Route15_Text_ChesterIntro::
	.string "Hmm? My birds are shivering!\n"
	.string "You're good, aren't you?$"

Route15_Text_ChesterDefeat::
	.string "Just as I thought!$"

Route15_Text_ChesterPostBattle::
	.string "This is so obvious, you should know\n"
	.string "this, but…\p"
	.string "Moves like EARTHQUAKE and FISSURE\n"
	.string "have no effect on bird POKéMON.$"

Route15_Text_GraceIntro::
	.string "Oh, you're a little cutie!\n"
	.string "So like a darling POKéMON!$"

Route15_Text_GraceDefeat::
	.string "You looked so cute, too!$"

Route15_Text_GracePostBattle::
	.string "I forgive you.\n"
	.string "I can take it.\l"
	.string "I'm a big girl now.$"

Route15_Text_OliviaIntro::
	.string "I raise POKéMON for protection\n"
	.string "because I live alone.$"

Route15_Text_OliviaDefeat::
	.string "POKéMON isn't about winning or\n"
	.string "losing for me.$"

Route15_Text_OliviaPostBattle::
	.string "I love having my POKéMON greet me\n"
	.string "when I get home.\p"
	.string "It's so reassuring.$"

Route15_Text_ErnestIntro::
	.string "Hey, kid! C'mon!\n"
	.string "I just got these off some loser!$"

Route15_Text_ErnestDefeat::
	.string "Why not?$"

Route15_Text_ErnestPostBattle::
	.string "Life's too short.\n"
	.string "It's cool to live as an outlaw.\l"
	.string "TEAM ROCKET RULES!$"

Route15_Text_AlexIntro::
	.string "Fork over all your cash when you\n"
	.string "lose to me, kid!$"

Route15_Text_AlexDefeat::
	.string "That can't be true!$"

Route15_Text_AlexPostBattle::
	.string "I was just joking about the money.\n"
	.string "Don't take me all serious.$"

Route15_Text_CeliaIntro::
	.string "What's cool and happening?\n"
	.string "Trading POKéMON!$"

Route15_Text_CeliaDefeat::
	.string "I said trade!$"

Route15_Text_CeliaPostBattle::
	.string "I trade POKéMON with my friends\n"
	.string "all the time.$"

Route15_Text_YazminIntro::
	.string "Want to play with my POKéMON?$"

Route15_Text_YazminDefeat::
	.string "I was too impatient!$"

Route15_Text_YazminPostBattle::
	.string "I'll go train with weaker people.$"

Route15_Text_RouteSign::
	.string "ROUTE 15\n"
	.string "West to FUCHSIA CITY$"

Route15_Text_MyaIntro::
	.string "MYA: You're perfect.\n"
	.string "Help me train my little brother?$"

Route15_Text_MyaDefeat::
	.string "MYA: RON, you have to focus!\n"
	.string "Concentrate on what you're doing!$"

Route15_Text_MyaPostBattle::
	.string "MYA: Okay, we'll turn it up.\n"
	.string "I'll add to our training menu!$"

Route15_Text_MyaNotEnoughMons::
	.string "MYA: Do you want to challenge us?\n"
	.string "You'll need two POKéMON, though.$"

Route15_Text_RonIntro::
	.string "RON: My sister gets scary when we\n"
	.string "lose.$"

Route15_Text_RonDefeat::
	.string "RON: Oh, no, no…\n"
	.string "Sis, I'm sorry!$"

Route15_Text_RonPostBattle::
	.string "RON: Oh, bleah…\n"
	.string "I wish I had a nice sister…$"

Route15_Text_RonNotEnoughMons::
	.string "RON: Did you want to battle with\n"
	.string "my sister and me?\p"
	.string "You need two POKéMON, then.$"


FusionMaster_NINJA3_Transition::
	call FusionMaster_NINJA3_Visibility
	end

FusionMaster_NINJA3_Visibility::
	goto_if_set FLAG_SYS_GAME_CLEAR, FusionMaster_NINJA3_Visibility_Open
	setflag FLAG_TEMP_10
	clearflag FLAG_TEMP_11
	return
FusionMaster_NINJA3_Visibility_Open::
	clearflag FLAG_TEMP_10
	setflag FLAG_TEMP_11
	return

FusionMaster_NINJA3::
	lock
	faceplayer
	goto_if_unset FLAG_SYS_GAME_CLEAR, FusionMaster_NINJA3_Leave
	setvar VAR_0x8004, 7
	special FusionMasterTaskStatus
	goto_if_eq VAR_RESULT, TRUE, FusionMaster_NINJA3_Done
	msgbox FusionMaster_NINJA3_Offer, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, FusionMaster_NINJA3_Leave
	goto_if_defeated TRAINER_FUSION_MASTER_NINJA3, FusionMaster_NINJA3_Won
	trainerbattle_single TRAINER_FUSION_MASTER_NINJA3, FusionMaster_NINJA3_Intro, FusionMaster_NINJA3_Defeat, FusionMaster_NINJA3_Won, NO_MUSIC
	goto FusionMaster_NINJA3_Leave
	end
FusionMaster_NINJA3_Intro::
	.string "Time for the field trial!$"
FusionMaster_NINJA3_Defeat::
	.string "You've passed the trial.$"

FusionMaster_NINJA3_Won::
	setvar VAR_0x8004, 7
	special FusionMasterTaskClaim
	msgbox FusionMaster_NINJA3_Reward
	goto FusionMaster_NINJA3_Leave
	end
FusionMaster_NINJA3_Done::
	msgbox FusionMaster_NINJA3_Reward
FusionMaster_NINJA3_Leave::
	release
	end
FusionMaster_NINJA3_Offer::
	.string "You found the third shadow scout.\nTime to demonstrate your technique.\pReady for the challenge?$"
FusionMaster_NINJA3_Reward::
	.string "One shadow seal is yours.\nReport once all three are yours.$"
