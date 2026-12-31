FuchsiaCity_Gym_Frlg_MapScripts::
	.byte 0

FuchsiaCity_Gym_EventScript_Koga::
	goto_if_set FLAG_SYS_GAME_CLEAR, FuchsiaCity_Gym_FusionPostgame
	call_if_set FLAG_BADGE05_GET, FuchsiaCity_Gym_EventScript_ClaimChaosStone
	goto_if_unset FLAG_BADGE06_GET, EventScript_ChaosKogaLocked
	specialvar VAR_RESULT, ChaosAllGymRematchesCleared
	goto_if_eq VAR_RESULT, FALSE, EventScript_ChaosKogaLocked
	checkitem ITEM_MEGA_RING
	goto_if_eq VAR_RESULT, FALSE, EventScript_ChaosKogaLocked
	famechecker FAMECHECKER_KOGA, FCPICKSTATE_COLORED, UpdatePickStateFromSpecialVar8005
	trainerbattle_double TRAINER_LEADER_KOGA, FuchsiaCity_Gym_Text_KogaIntro, FuchsiaCity_Gym_Text_KogaDefeat, Text_ChaosKogaNeedTwo, FuchsiaCity_Gym_EventScript_DefeatedKoga, NO_MUSIC
	goto_if_unset FLAG_GOT_TM06_FROM_KOGA, FuchsiaCity_Gym_EventScript_GiveTM06
	msgbox FuchsiaCity_Gym_Text_KogaPostBattle
	release
	end

FuchsiaCity_Gym_EventScript_DefeatedKoga::
	famechecker FAMECHECKER_KOGA, 1
	clearflag FLAG_HIDE_FAME_CHECKER_KOGA_JOURNAL
	setflag FLAG_DEFEATED_KOGA
	setflag FLAG_BADGE05_GET
	setvar VAR_0x8004, 3
	call EventScript_ChaosClaimGymStone
	set_gym_trainers_frlg 5
	goto FuchsiaCity_Gym_EventScript_GiveTM06
	end

FuchsiaCity_Gym_EventScript_GiveTM06::
	specialvar VAR_RESULT, IsIronmonRun
	goto_if_eq VAR_RESULT, TRUE, FuchsiaCity_Gym_EventScript_GiveTM06Ironmon
	msgbox FuchsiaCity_Gym_Text_KogaExplainSoulBadge
	checkitemspace ITEM_TM06
	goto_if_eq VAR_RESULT, FALSE, FuchsiaCity_Gym_EventScript_NoRoomForTM06
	giveitem_msg FuchsiaCity_Gym_Text_ReceivedTM06FromKoga, ITEM_TM06
	setflag FLAG_GOT_TM06_FROM_KOGA
	msgbox FuchsiaCity_Gym_Text_KogaExplainTM06
	release
	end

FuchsiaCity_Gym_EventScript_NoRoomForTM06::
	msgbox FuchsiaCity_Gym_Text_MakeSpaceForThis
	release
	end

FuchsiaCity_Gym_EventScript_Phil::
	trainerbattle_single TRAINER_TAMER_PHIL, FuchsiaCity_Gym_Text_PhilIntro, FuchsiaCity_Gym_Text_PhilDefeat
	msgbox FuchsiaCity_Gym_Text_PhilPostBattle, MSGBOX_AUTOCLOSE
	end

FuchsiaCity_Gym_EventScript_Edgar::
	trainerbattle_single TRAINER_TAMER_EDGAR, FuchsiaCity_Gym_Text_EdgarIntro, FuchsiaCity_Gym_Text_EdgarDefeat
	msgbox FuchsiaCity_Gym_Text_EdgarPostBattle, MSGBOX_AUTOCLOSE
	end

FuchsiaCity_Gym_EventScript_Kirk::
	trainerbattle_single TRAINER_JUGGLER_KIRK, FuchsiaCity_Gym_Text_KirkIntro, FuchsiaCity_Gym_Text_KirkDefeat
	famechecker FAMECHECKER_KOGA, 2
	msgbox FuchsiaCity_Gym_Text_KirkPostBattle, MSGBOX_AUTOCLOSE
	end

FuchsiaCity_Gym_EventScript_Shawn::
	trainerbattle_single TRAINER_JUGGLER_SHAWN, FuchsiaCity_Gym_Text_ShawnIntro, FuchsiaCity_Gym_Text_ShawnDefeat
	msgbox FuchsiaCity_Gym_Text_ShawnPostBattle, MSGBOX_AUTOCLOSE
	end

FuchsiaCity_Gym_EventScript_Kayden::
	trainerbattle_single TRAINER_JUGGLER_KAYDEN, FuchsiaCity_Gym_Text_KaydenIntro, FuchsiaCity_Gym_Text_KaydenDefeat
	msgbox FuchsiaCity_Gym_Text_KaydenPostBattle, MSGBOX_AUTOCLOSE
	end

FuchsiaCity_Gym_EventScript_Nate::
	trainerbattle_single TRAINER_JUGGLER_NATE, FuchsiaCity_Gym_Text_NateIntro, FuchsiaCity_Gym_Text_NateDefeat
	msgbox FuchsiaCity_Gym_Text_NatePostBattle, MSGBOX_AUTOCLOSE
	end

FuchsiaCity_Gym_EventScript_GymGuy::
	lock
	faceplayer
	goto_if_set FLAG_DEFEATED_KOGA, FuchsiaCity_Gym_EventScript_GymGuyPostVictory
	msgbox FuchsiaCity_Gym_Text_GymGuyAdvice
	release
	end

FuchsiaCity_Gym_EventScript_GymGuyPostVictory::
	msgbox FuchsiaCity_Gym_Text_GymGuyPostVictory
	release
	end

FuchsiaCity_Gym_EventScript_GymStatue::
	lockall
	goto_if_set FLAG_BADGE05_GET, FuchsiaCity_Gym_EventScript_GymStatuePostVictory
	msgbox FuchsiaCity_Gym_Text_GymStatue
	releaseall
	end

FuchsiaCity_Gym_EventScript_GymStatuePostVictory::
	msgbox FuchsiaCity_Gym_Text_GymStatuePlayerWon
	releaseall
	end

FuchsiaCity_Gym_Text_KogaIntro::
	.string "KOGA: Fwahahaha!\p"
	.string "A mere child like you dares to\n"
	.string "challenge me?\p"
	.string "The very idea makes me shiver\n"
	.string "with mirth!\p"
	.string "Very well, I shall show you true\n"
	.string "terror as a ninja master.\p"
	.string "Poison brings steady doom.\n"
	.string "Sleep renders foes helpless.\p"
	.string "Despair to the creeping horror of\n"
	.string "POISON-type POKéMON!{PLAY_BGM}{MUS_RG_ENCOUNTER_GYM_LEADER}$"

FuchsiaCity_Gym_Text_KogaDefeat::
	.string "Humph!\n"
	.string "You have proven your worth!\p"
	.string "Here!\n"
	.string "Take the SOULBADGE!$"

FuchsiaCity_Gym_Text_KogaPostBattle::
	.string "When afflicted by TOXIC, a POKéMON\n"
	.string "suffers more and more.\p"
	.string "It suffers worsening damage as the\n"
	.string "battle wears on!\p"
	.string "It will surely terrorize foes!$"

FuchsiaCity_Gym_Text_KogaExplainSoulBadge::
	.string "Now that you have the SOULBADGE,\n"
	.string "the DEFENSE of your POKéMON rises.\p"
	.string "It also lets you SURF outside of\n"
	.string "battle.\p"
	.string "Ah!\n"
	.string "Take this, too!$"

FuchsiaCity_Gym_Text_ReceivedTM06FromKoga::
	.string "{PLAYER} received TM06\n"
	.string "from KOGA.$"

FuchsiaCity_Gym_Text_KogaExplainTM06::
	.string "Sealed within that TM06 lies\n"
	.string "TOXIC!\p"
	.string "It is a secret technique dating\n"
	.string "back some four hundred years.$"

FuchsiaCity_Gym_Text_MakeSpaceForThis::
	.string "Make space for this, child!$"

FuchsiaCity_Gym_Text_KaydenIntro::
	.string "Strength isn't the key for POKéMON.\n"
	.string "Do you understand this?\p"
	.string "POKéMON is about strategy!\p"
	.string "I'll show you how strategy can\n"
	.string "beat brute strength.$"

FuchsiaCity_Gym_Text_KaydenDefeat::
	.string "What?\n"
	.string "Extraordinary!$"

FuchsiaCity_Gym_Text_KaydenPostBattle::
	.string "So, you mix brawn with brains?\n"
	.string "Good strategy!\p"
	.string "That's remarkable for a child\n"
	.string "TRAINER.$"

FuchsiaCity_Gym_Text_KirkIntro::
	.string "I was a magician once upon a time.\p"
	.string "But I dreamt of becoming a ninja,\n"
	.string "so I joined this GYM.$"

FuchsiaCity_Gym_Text_KirkDefeat::
	.string "I'm done for!$"

FuchsiaCity_Gym_Text_KirkPostBattle::
	.string "Even though I've lost, I will keep\n"
	.string "training according to the teachings\l"
	.string "of KOGA, my ninja master.$"

FuchsiaCity_Gym_Text_NateIntro::
	.string "Let's see you beat my special\n"
	.string "techniques!$"

FuchsiaCity_Gym_Text_NateDefeat::
	.string "You had me fooled!$"

FuchsiaCity_Gym_Text_NatePostBattle::
	.string "I like poison and sleep techniques,\n"
	.string "as they linger after battle!$"

FuchsiaCity_Gym_Text_PhilIntro::
	.string "Stop right there!\p"
	.string "The famed invisible walls of\n"
	.string "FUCHSIA GYM have you frustrated?$"

FuchsiaCity_Gym_Text_PhilDefeat::
	.string "Whoa!\n"
	.string "You've got it!$"

FuchsiaCity_Gym_Text_PhilPostBattle::
	.string "You impressed me!\n"
	.string "Here's a hint!\p"
	.string "Look very closely for gaps in the\n"
	.string "invisible walls!$"

FuchsiaCity_Gym_Text_EdgarIntro::
	.string "I also study the way of the ninja\n"
	.string "with Master KOGA!\p"
	.string "Ninja have a long history of using\n"
	.string "animals!$"

FuchsiaCity_Gym_Text_EdgarDefeat::
	.string "Awoo!$"

FuchsiaCity_Gym_Text_EdgarPostBattle::
	.string "I still have much to learn.$"

FuchsiaCity_Gym_Text_ShawnIntro::
	.string "Master KOGA comes from a long line\n"
	.string "of ninjas.\p"
	.string "What did you descend from?$"

FuchsiaCity_Gym_Text_ShawnDefeat::
	.string "You're more skilled than I'd\n"
	.string "thought!$"

FuchsiaCity_Gym_Text_ShawnPostBattle::
	.string "Where there is light, there is\n"
	.string "shadow!\p"
	.string "Light and shadow!\n"
	.string "Which do you choose?$"

FuchsiaCity_Gym_Text_GymGuyAdvice::
	.string "Yo!\n"
	.string "Champ in the making!\p"
	.string "FUCHSIA GYM is a tricked-up place.\n"
	.string "It's riddled with invisible walls!\p"
	.string "KOGA might appear close, but he's\n"
	.string "blocked off.\p"
	.string "You have to find gaps in the walls\n"
	.string "to reach him.$"

FuchsiaCity_Gym_Text_GymGuyPostVictory::
	.string "It's amazing how ninja can terrify,\n"
	.string "even now!$"

FuchsiaCity_Gym_Text_GymStatue::
	.string "FUCHSIA POKéMON GYM\n"
	.string "LEADER: KOGA\p"
	.string "WINNING TRAINERS:\n"
	.string "{RIVAL}$"

FuchsiaCity_Gym_Text_GymStatuePlayerWon::
	.string "FUCHSIA POKéMON GYM\n"
	.string "LEADER: KOGA\p"
	.string "WINNING TRAINERS:\n"
	.string "{RIVAL}, {PLAYER}$"


EventScript_ChaosKogaLocked::
	lock
	faceplayer
	msgbox Text_ChaosKogaRematchRequirement
	release
	end
Text_ChaosKogaRematchRequirement::
	.string "OAK has set a test for you.\p"
	.string "Receive his MEGA RING after\n"
	.string "defeating SABRINA. Then win the\p"
	.string "BROCK, MISTY, and LT. SURGE\n"
	.string "rematches before facing me!$"

Text_ChaosKogaNeedTwo::
	.string "Bring two battle-ready POKéMON.\n"
	.string "My challenge is a Double Battle!$"

FuchsiaCity_Gym_EventScript_ClaimChaosStone::
	setvar VAR_0x8004, 3
	call EventScript_ChaosClaimGymStone
	return

FuchsiaCity_Gym_EventScript_GiveTM06Ironmon::
    call Ironmon_Common_GymTMReward
    goto_if_eq VAR_RESULT, FALSE, FuchsiaCity_Gym_EventScript_NoRoomForTM06
    setflag FLAG_GOT_TM06_FROM_KOGA
    msgbox Ironmon_Text_RandomGymTM
    release
    end

FuchsiaCity_Gym_FusionPostgame::
	lock
	faceplayer
	special FusionFinalGymStatus
	goto_if_ne VAR_RESULT, FALSE, FuchsiaCity_Gym_FusionFinal
	setvar VAR_0x8004, 5
	special FusionMasterAssignment
	goto_if_eq VAR_RESULT, FALSE, FuchsiaCity_Gym_FusionPostgame_Assignment
	msgbox FuchsiaCity_Gym_FusionPostgame_Challenge, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, FuchsiaCity_Gym_FusionPostgame_Leave
	trainerbattle_double TRAINER_FUSION_POSTGYM_KOGA, FuchsiaCity_Gym_FusionPostgame_Intro, FuchsiaCity_Gym_FusionPostgame_Defeat, Text_ChaosKogaNeedTwo, FuchsiaCity_Gym_FusionPostgame_Won, NO_MUSIC
	goto FuchsiaCity_Gym_FusionPostgame_Leave
	end

FuchsiaCity_Gym_FusionPostgame_Won::
	setvar VAR_0x8004, 5
	special FusionPostgameGymWin
	cleartrainerflag TRAINER_FUSION_POSTGYM_KOGA
	goto_if_eq VAR_RESULT, 0, FuchsiaCity_Gym_FusionPostgame_RepeatWin
	msgbox FuchsiaCity_Gym_FusionPostgame_Reward
	goto FuchsiaCity_Gym_FusionPostgame_Leave
	end

FuchsiaCity_Gym_FusionPostgame_RepeatWin::
	msgbox FuchsiaCity_Gym_FusionPostgame_Again
	goto FuchsiaCity_Gym_FusionPostgame_Leave
	end

FuchsiaCity_Gym_FusionPostgame_Leave::
	release
	end

FuchsiaCity_Gym_FusionPostgame_Challenge::
	.string "A true master adapts to danger.\nLet us test your coordination.\p"
	.string "Ready for a master's challenge?$"
FuchsiaCity_Gym_FusionPostgame_Intro::
	.string "Let's see how far you have come!$"
FuchsiaCity_Gym_FusionPostgame_Defeat::
	.string "You've surpassed my expectations!$"
FuchsiaCity_Gym_FusionPostgame_Reward::
	.string "You've earned two Fusion Relics.\p"
	.string "Keep challenging the other masters!$"
FuchsiaCity_Gym_FusionPostgame_Again::
	.string "Excellent. Come back anytime.$"

FuchsiaCity_Gym_FusionPostgame_Assignment::
	msgbox FuchsiaCity_Gym_FusionPostgame_AssignmentText
	goto FuchsiaCity_Gym_FusionPostgame_Leave
	end
FuchsiaCity_Gym_FusionPostgame_AssignmentText::
	.string "My three scouts hide on Routes 13,\n14 and 15. Win all three shadow seals.\pReturn once the task is complete.$"

FuchsiaCity_Gym_FusionFinal::
	goto_if_defeated TRAINER_FUSION_FINALGYM_KOGA, FuchsiaCity_Gym_FusionFinal_Done
	msgbox FuchsiaCity_Gym_FusionFinal_Offer, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, FuchsiaCity_Gym_FusionFinal_Leave
	trainerbattle_double TRAINER_FUSION_FINALGYM_KOGA, FuchsiaCity_Gym_FusionFinal_Intro, FuchsiaCity_Gym_FusionFinal_Defeat, Text_ChaosKogaNeedTwo, FuchsiaCity_Gym_FusionFinal_Won, NO_MUSIC
	goto FuchsiaCity_Gym_FusionFinal_Leave
	end
FuchsiaCity_Gym_FusionFinal_Won::
	special FusionFinalGymWin
	msgbox FuchsiaCity_Gym_FusionFinal_WonText
	goto FuchsiaCity_Gym_FusionFinal_Leave
	end
FuchsiaCity_Gym_FusionFinal_Done::
	msgbox FuchsiaCity_Gym_FusionFinal_DoneText
FuchsiaCity_Gym_FusionFinal_Leave::
	release
	end
FuchsiaCity_Gym_FusionFinal_Offer::
	.string "You bested the League masters.\p"
	.string "My final team is ready.\n"
	.string "Will you take on my ultimate trial?$"
FuchsiaCity_Gym_FusionFinal_Intro::
	.string "This is everything I have learned!$"
FuchsiaCity_Gym_FusionFinal_Defeat::
	.string "You have truly surpassed me.$"
FuchsiaCity_Gym_FusionFinal_WonText::
	.string "Three Fusion Relics are yours.\p"
	.string "Visit Oak once all masters fall.$"
FuchsiaCity_Gym_FusionFinal_DoneText::
	.string "You have finished my final trial.\p"
	.string "The future of fusion is yours.$"
