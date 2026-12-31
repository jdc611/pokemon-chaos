PewterCity_Gym_Frlg_MapScripts::
	.byte 0

PewterCity_Gym_EventScript_Brock::
	goto_if_set FLAG_SYS_GAME_CLEAR, PewterCity_Gym_FusionPostgame
	goto_if_unset FLAG_BADGE01_GET, PewterCity_Gym_EventScript_BrockOriginal
	goto_if_eq VAR_CHAOS_OAK_MEGA_REWARD, 2, PewterCity_Gym_EventScript_BrockChaosRematch
PewterCity_Gym_EventScript_BrockOriginal::
	famechecker FAMECHECKER_BROCK, FCPICKSTATE_COLORED, UpdatePickStateFromSpecialVar8005
	trainerbattle_single TRAINER_LEADER_BROCK, PewterCity_Gym_Text_BrockIntro, PewterCity_Gym_Text_BrockDefeat, PewterCity_Gym_EventScript_DefeatedBrock, NO_MUSIC
	goto_if_unset FLAG_GOT_TM39_FROM_BROCK, PewterCity_Gym_EventScript_GiveTM39
	msgbox PewterCity_Gym_Text_BrockPostBattle
	release
	end

PewterCity_Gym_EventScript_DefeatedBrock::
	famechecker FAMECHECKER_BROCK, 1
	setflag FLAG_DEFEATED_BROCK
	setflag FLAG_BADGE01_GET
	setvar VAR_MAP_SCENE_PEWTER_CITY, 1
	setflag FLAG_HIDE_PEWTER_CITY_GYM_GUIDE
	clearflag FLAG_HIDE_PEWTER_CITY_RUNNING_SHOES_GUY
	set_gym_trainers_frlg 1
	goto PewterCity_Gym_EventScript_GiveTM39
	end

PewterCity_Gym_EventScript_GiveTM39::
	specialvar VAR_RESULT, IsIronmonRun
	goto_if_eq VAR_RESULT, TRUE, PewterCity_Gym_EventScript_GiveTM39Ironmon
	msgbox PewterCity_Gym_Text_TakeThisWithYou
	checkitemspace ITEM_TM39
	goto_if_eq VAR_RESULT, FALSE, PewterCity_Gym_EventScript_NoRoomForTM39
	giveitem_msg PewterCity_Gym_Text_ReceivedTM39FromBrock, ITEM_TM39
	setflag FLAG_GOT_TM39_FROM_BROCK
	msgbox PewterCity_Gym_Text_ExplainTM39
	release
	end

PewterCity_Gym_EventScript_NoRoomForTM39::
	msgbox PewterCity_Gym_Text_DontHaveRoomForThis
	release
	end

PewterCity_Gym_EventScript_Liam::
	trainerbattle_single TRAINER_CAMPER_LIAM, PewterCity_Gym_Text_LiamIntro, PewterCity_Gym_Text_LiamDefeat
	msgbox PewterCity_Gym_Text_LiamPostBattle, MSGBOX_AUTOCLOSE
	end

PewterCity_Gym_EventScript_GymGuy::
	lock
	faceplayer
	goto_if_set FLAG_DEFEATED_BROCK, PewterCity_Gym_EventScript_GymGuyPostVictory
	msgbox PewterCity_Gym_Text_LetMeTakeYouToTheTop, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, YES, PewterCity_Gym_EventScript_GymGuyTakeMeToTop
	goto_if_eq VAR_RESULT, NO, PewterCity_Gym_EventScript_GymGuyDontTakeMeToTop
	end

PewterCity_Gym_EventScript_GymGuyPostVictory::
	msgbox PewterCity_Gym_Text_YoureChampMaterial
	release
	end

PewterCity_Gym_EventScript_GymGuyTakeMeToTop::
	msgbox PewterCity_Gym_Text_LetsGetHappening
	goto PewterCity_Gym_EventScript_GymGuyAdvice
	end

PewterCity_Gym_EventScript_GymGuyDontTakeMeToTop::
	msgbox PewterCity_Gym_Text_ItsFreeLetsGetHappening
	goto PewterCity_Gym_EventScript_GymGuyAdvice
	end

PewterCity_Gym_EventScript_GymGuyAdvice::
	msgbox PewterCity_Gym_Text_TryDifferentPartyOrders
	release
	end

PewterCity_Gym_EventScript_GymStatue::
	lockall
	goto_if_set FLAG_BADGE01_GET, PewterCity_Gym_EventScript_GymStatuePostVictory
	msgbox PewterCity_Gym_Text_GymStatue
	releaseall
	end

PewterCity_Gym_EventScript_GymStatuePostVictory::
	msgbox PewterCity_Gym_Text_GymStatuePlayerWon
	releaseall
	end

PewterCity_Gym_Text_BrockIntro::
	.string "So, you're here. I'm BROCK.\n"
	.string "I'm PEWTER's GYM LEADER.\p"
	.string "My rock-hard willpower is evident\n"
	.string "even in my POKéMON.\p"
	.string "My POKéMON are all rock hard, and\n"
	.string "have true-grit determination.\p"
	.string "That's right - my POKéMON are all\n"
	.string "the ROCK type!\p"
	.string "Fuhaha! You're going to challenge\n"
	.string "me knowing that you'll lose?\p"
	.string "That's the TRAINER's honor that\n"
	.string "compels you to challenge me.\p"
	.string "Fine, then!\n"
	.string "Show me your best!{PLAY_BGM}{MUS_RG_ENCOUNTER_GYM_LEADER}$"

PewterCity_Gym_Text_BrockDefeat::
	.string "I took you for granted, and so\n"
	.string "I lost.\p"
	.string "As proof of your victory, I confer\n"
	.string "on you this…the official POKéMON\l"
	.string "LEAGUE BOULDERBADGE.\p"
	.string "{FONT_NORMAL}{PLAYER} received the BOULDERBADGE\n"
	.string "from BROCK!{PAUSE_MUSIC}{PLAY_BGM}{MUS_OBTAIN_BADGE}{PAUSE 0xFE}{PAUSE 0x56}{RESUME_MUSIC}\p"
	.string "{FONT_MALE}Just having the BOULDERBADGE makes\n"
	.string "your POKéMON more powerful.\p"
	.string "It also enables the use of the\n"
	.string "move FLASH outside of battle.\p"
	.string "Of course, a POKéMON must know the\n"
	.string "move FLASH to use it.$"

PewterCity_Gym_Text_TakeThisWithYou::
	.string "Wait!\n"
	.string "Take this with you.$"

PewterCity_Gym_Text_ReceivedTM39FromBrock::
	.string "{PLAYER} received TM39\n"
	.string "from BROCK.$"

PewterCity_Gym_Text_ExplainTM39::
	.string "A TM, Technical Machine, contains a\n"
	.string "technique for POKéMON.\p"
	.string "Using a TM teaches the move it\n"
	.string "contains to a POKéMON.\p"
	.string "You can reuse a TM as often\n"
	.string "as you like.\p"
	.string "So, when you use one, pick the\n"
	.string "POKéMON carefully.\p"
	.string "Anyways…\n"
	.string "TM39 contains ROCK TOMB.\p"
	.string "It hurls boulders at the foe and\n"
	.string "lowers its SPEED.$"

PewterCity_Gym_Text_BrockPostBattle::
	.string "There are all kinds of TRAINERS in\n"
	.string "this huge world of ours.\p"
	.string "You appear to be very gifted as a\n"
	.string "POKéMON TRAINER.\p"
	.string "So let me make a suggestion.\p"
	.string "Go to the GYM in CERULEAN and test\n"
	.string "your abilities.$"

PewterCity_Gym_Text_DontHaveRoomForThis::
	.string "You don't have room for this.$"

PewterCity_Gym_Text_LiamIntro::
	.string "Stop right there, kid!\p"
	.string "You're ten thousand light-years \n"
	.string "from facing BROCK!$"

PewterCity_Gym_Text_LiamDefeat::
	.string "Darn!\p"
	.string "Light-years isn't time…\n"
	.string "It measures distance!$"

PewterCity_Gym_Text_LiamPostBattle::
	.string "You're pretty hot.\n"
	.string "…But not as hot as BROCK!$"

PewterCity_Gym_Text_LetMeTakeYouToTheTop::
	.string "Hiya!\n"
	.string "Do you want to dream big?\p"
	.string "Do you dare to dream of becoming\n"
	.string "the POKéMON champ?\p"
	.string "I'm no TRAINER, but I can advise\n"
	.string "you on how to win.\p"
	.string "Let me take you to the top!$"

PewterCity_Gym_Text_LetsGetHappening::
	.string "All right!\n"
	.string "Let's get happening!$"

PewterCity_Gym_Text_TryDifferentPartyOrders::
	.string "The first POKéMON out in a match is\n"
	.string "at the left of the POKéMON LIST.\p"
	.string "By changing the order of POKéMON,\n"
	.string "you may gain an advantage.\p"
	.string "Try different orders to suit your\n"
	.string "opponent's party.$"

PewterCity_Gym_Text_ItsFreeLetsGetHappening::
	.string "It's a free service!\n"
	.string "Let's get happening!$"

PewterCity_Gym_Text_YoureChampMaterial::
	.string "Just as I thought!\n"
	.string "You're POKéMON champ material!$"

PewterCity_Gym_Text_GymStatue::
	.string "PEWTER POKéMON GYM\n"
	.string "LEADER: BROCK\p"
	.string "WINNING TRAINERS:\n"
	.string "{RIVAL}$"

PewterCity_Gym_Text_GymStatuePlayerWon::
	.string "PEWTER POKéMON GYM\n"
	.string "LEADER: BROCK\p"
	.string "WINNING TRAINERS:\n"
	.string "{RIVAL}, {PLAYER}$"


PewterCity_Gym_EventScript_BrockChaosRematch::
	trainerbattle_single TRAINER_LEADER_BROCK_REMATCH, Text_ChaosRematchIntro, Text_ChaosRematchDefeat, PewterCity_Gym_EventScript_BrockChaosRematchWon, NO_MUSIC
	setvar VAR_0x8004, 0
	call EventScript_ChaosClaimGymStone
	msgbox Text_ChaosRematchAlreadyWon
	release
	end

PewterCity_Gym_EventScript_BrockChaosRematchWon::
	setvar VAR_0x8004, 1
	special ChaosMarkGymRematch
	setvar VAR_0x8004, 0
	call EventScript_ChaosClaimGymStone
	msgbox Text_ChaosRematchWon
	release
	end

PewterCity_Gym_EventScript_GiveTM39Ironmon::
    call Ironmon_Common_GymTMReward
    goto_if_eq VAR_RESULT, FALSE, PewterCity_Gym_EventScript_NoRoomForTM39
    setflag FLAG_GOT_TM39_FROM_BROCK
    msgbox Ironmon_Text_RandomGymTM
    release
    end

PewterCity_Gym_FusionPostgame::
	lock
	faceplayer
	special FusionFinalGymStatus
	goto_if_ne VAR_RESULT, FALSE, PewterCity_Gym_FusionFinal
	setvar VAR_0x8004, 0
	special FusionMasterAssignment
	goto_if_eq VAR_RESULT, FALSE, PewterCity_Gym_FusionPostgame_Assignment
	msgbox PewterCity_Gym_FusionPostgame_Challenge, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, PewterCity_Gym_FusionPostgame_Leave
	trainerbattle_single TRAINER_FUSION_POSTGYM_BROCK, PewterCity_Gym_FusionPostgame_Intro, PewterCity_Gym_FusionPostgame_Defeat, PewterCity_Gym_FusionPostgame_Won, NO_MUSIC
	goto PewterCity_Gym_FusionPostgame_Leave
	end

PewterCity_Gym_FusionPostgame_Won::
	setvar VAR_0x8004, 0
	special FusionPostgameGymWin
	cleartrainerflag TRAINER_FUSION_POSTGYM_BROCK
	goto_if_eq VAR_RESULT, 0, PewterCity_Gym_FusionPostgame_RepeatWin
	msgbox PewterCity_Gym_FusionPostgame_Reward
	goto PewterCity_Gym_FusionPostgame_Leave
	end

PewterCity_Gym_FusionPostgame_RepeatWin::
	msgbox PewterCity_Gym_FusionPostgame_Again
	goto PewterCity_Gym_FusionPostgame_Leave
	end

PewterCity_Gym_FusionPostgame_Leave::
	release
	end

PewterCity_Gym_FusionPostgame_Challenge::
	.string "The relics beneath this region are\nmore than stones.\p"
	.string "Ready for a master's challenge?$"
PewterCity_Gym_FusionPostgame_Intro::
	.string "Let's see how far you have come!$"
PewterCity_Gym_FusionPostgame_Defeat::
	.string "You've surpassed my expectations!$"
PewterCity_Gym_FusionPostgame_Reward::
	.string "You've earned two Fusion Relics.\p"
	.string "Keep challenging the other masters!$"
PewterCity_Gym_FusionPostgame_Again::
	.string "Excellent. Come back anytime.$"

PewterCity_Gym_FusionPostgame_Assignment::
	msgbox PewterCity_Gym_FusionPostgame_AssignmentText
	goto PewterCity_Gym_FusionPostgame_Leave
	end
PewterCity_Gym_FusionPostgame_AssignmentText::
	.string "A fossil specialist is in Mt. Moon.\nFind him and finish his field trial.\pReturn once the task is complete.$"

PewterCity_Gym_FusionFinal::
	goto_if_defeated TRAINER_FUSION_FINALGYM_BROCK, PewterCity_Gym_FusionFinal_Done
	msgbox PewterCity_Gym_FusionFinal_Offer, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, PewterCity_Gym_FusionFinal_Leave
	trainerbattle_single TRAINER_FUSION_FINALGYM_BROCK, PewterCity_Gym_FusionFinal_Intro, PewterCity_Gym_FusionFinal_Defeat, PewterCity_Gym_FusionFinal_Won, NO_MUSIC
	goto PewterCity_Gym_FusionFinal_Leave
	end
PewterCity_Gym_FusionFinal_Won::
	special FusionFinalGymWin
	msgbox PewterCity_Gym_FusionFinal_WonText
	goto PewterCity_Gym_FusionFinal_Leave
	end
PewterCity_Gym_FusionFinal_Done::
	msgbox PewterCity_Gym_FusionFinal_DoneText
PewterCity_Gym_FusionFinal_Leave::
	release
	end
PewterCity_Gym_FusionFinal_Offer::
	.string "You bested the League masters.\p"
	.string "My final team is ready.\n"
	.string "Will you take on my ultimate trial?$"
PewterCity_Gym_FusionFinal_Intro::
	.string "This is everything I have learned!$"
PewterCity_Gym_FusionFinal_Defeat::
	.string "You have truly surpassed me.$"
PewterCity_Gym_FusionFinal_WonText::
	.string "Three Fusion Relics are yours.\p"
	.string "Visit Oak once all masters fall.$"
PewterCity_Gym_FusionFinal_DoneText::
	.string "You have finished my final trial.\p"
	.string "The future of fusion is yours.$"
