SaffronCity_Gym_Frlg_MapScripts::
	.byte 0

SaffronCity_Gym_EventScript_Sabrina::
	goto_if_set FLAG_SYS_GAME_CLEAR, SaffronCity_Gym_FusionPostgame
	call_if_set FLAG_BADGE06_GET, SaffronCity_Gym_EventScript_ClaimChaosStone
	famechecker FAMECHECKER_SABRINA, FCPICKSTATE_COLORED, UpdatePickStateFromSpecialVar8005
	trainerbattle_single TRAINER_LEADER_SABRINA, SaffronCity_Gym_Text_SabrinaIntro, SaffronCity_Gym_Text_SabrinaDefeat, SaffronCity_Gym_EventScript_DefeatedSabrina, NO_MUSIC
	goto_if_unset FLAG_GOT_TM04_FROM_SABRINA, SaffronCity_Gym_EventScript_GiveTM04
	msgbox SaffronCity_Gym_Text_ExplainTM04
	release
	end

SaffronCity_Gym_EventScript_DefeatedSabrina::
	famechecker FAMECHECKER_SABRINA, 2
	famechecker FAMECHECKER_SABRINA, 3
	clearflag FLAG_HIDE_SAFFRON_CITY_POKECENTER_SABRINA_JOURNALS
	setflag FLAG_DEFEATED_SABRINA
	setflag FLAG_BADGE06_GET
	setvar VAR_0x8004, 4
	call EventScript_ChaosClaimGymStone
	call_if_eq VAR_CHAOS_OAK_MEGA_REWARD, 0, EventScript_ChaosReadyOakMegaReward
	set_gym_trainers_frlg 6
	goto SaffronCity_Gym_EventScript_GiveTM04
	end

SaffronCity_Gym_EventScript_GiveTM04::
	specialvar VAR_RESULT, IsIronmonRun
	goto_if_eq VAR_RESULT, TRUE, SaffronCity_Gym_EventScript_GiveTM04Ironmon
	msgbox SaffronCity_Gym_Text_ExplainMarshBadgeTakeThis
	checkitemspace ITEM_TM04
	goto_if_eq VAR_RESULT, FALSE, SaffronCity_Gym_EventScript_NoRoomForTM04
	giveitem_msg SaffronCity_Gym_Text_ReceivedTM04FromSabrina, ITEM_TM04
	setflag FLAG_GOT_TM04_FROM_SABRINA
	msgbox SaffronCity_Gym_Text_SabrinaPostBattle
	release
	end

SaffronCity_Gym_EventScript_NoRoomForTM04::
	msgbox SaffronCity_Gym_Text_BagFullOfOtherItems
	release
	end

SaffronCity_Gym_EventScript_Johan::
	trainerbattle_single TRAINER_PSYCHIC_JOHAN, SaffronCity_Gym_Text_JohanIntro, SaffronCity_Gym_Text_JohanDefeat
	msgbox SaffronCity_Gym_Text_JohanPostBattle, MSGBOX_AUTOCLOSE
	end

SaffronCity_Gym_EventScript_Tyron::
	trainerbattle_single TRAINER_PSYCHIC_TYRON, SaffronCity_Gym_Text_TyronIntro, SaffronCity_Gym_Text_TyronDefeat
	famechecker FAMECHECKER_SABRINA, 5
	msgbox SaffronCity_Gym_Text_TyronPostBattle, MSGBOX_AUTOCLOSE
	end

SaffronCity_Gym_EventScript_Cameron::
	trainerbattle_single TRAINER_PSYCHIC_CAMERON, SaffronCity_Gym_Text_CameronIntro, SaffronCity_Gym_Text_CameronDefeat
	msgbox SaffronCity_Gym_Text_CameronPostBattle, MSGBOX_AUTOCLOSE
	end

SaffronCity_Gym_EventScript_Preston::
	trainerbattle_single TRAINER_PSYCHIC_PRESTON, SaffronCity_Gym_Text_PrestonIntro, SaffronCity_Gym_Text_PrestonDefeat
	msgbox SaffronCity_Gym_Text_PrestonPostBattle, MSGBOX_AUTOCLOSE
	end

SaffronCity_Gym_EventScript_Amanda::
	trainerbattle_single TRAINER_CHANNELER_AMANDA, SaffronCity_Gym_Text_AmandaIntro, SaffronCity_Gym_Text_AmandaDefeat
	msgbox SaffronCity_Gym_Text_AmandaPostBattle, MSGBOX_AUTOCLOSE
	end

SaffronCity_Gym_EventScript_Stacy::
	trainerbattle_single TRAINER_CHANNELER_STACY, SaffronCity_Gym_Text_StacyIntro, SaffronCity_Gym_Text_StacyDefeat
	msgbox SaffronCity_Gym_Text_StacyPostBattle, MSGBOX_AUTOCLOSE
	end

SaffronCity_Gym_EventScript_Tasha::
	trainerbattle_single TRAINER_CHANNELER_TASHA, SaffronCity_Gym_Text_TashaIntro, SaffronCity_Gym_Text_TashaDefeat
	msgbox SaffronCity_Gym_Text_TashaPostBattle, MSGBOX_AUTOCLOSE
	end

SaffronCity_Gym_EventScript_GymGuy::
	lock
	faceplayer
	goto_if_set FLAG_DEFEATED_SABRINA, SaffronCity_Gym_EventScript_GymGuyPostVictory
	msgbox SaffronCity_Gym_Text_GymGuyAdvice
	release
	end

SaffronCity_Gym_EventScript_GymGuyPostVictory::
	msgbox SaffronCity_Gym_Text_GymGuyPostVictory
	release
	end

SaffronCity_Gym_EventScript_GymStatue::
	lockall
	goto_if_set FLAG_BADGE06_GET, SaffronCity_Gym_EventScript_GymStatuePostVictory
	msgbox SaffronCity_Gym_Text_GymStatue
	releaseall
	end

SaffronCity_Gym_EventScript_GymStatuePostVictory::
	msgbox SaffronCity_Gym_Text_GymStatuePlayerWon
	releaseall
	end

SaffronCity_Gym_Text_SabrinaIntro::
	.string "I had a vision of your arrival.\p"
	.string "I have had psychic powers since\n"
	.string "I was a child.\p"
	.string "It started when a spoon I\n"
	.string "carelessly tossed, bent.\p"
	.string "I dislike battling, but if you wish,\n"
	.string "I will show you my powers!{PLAY_BGM}{MUS_RG_ENCOUNTER_GYM_LEADER}$"

SaffronCity_Gym_Text_SabrinaDefeat::
	.string "This loss shocks me!\n"
	.string "But, a loss is a loss.\p"
	.string "I admit, I didn't work hard enough\n"
	.string "to win.\p"
	.string "Your victory has earned you the\n"
	.string "MARSHBADGE.$"

SaffronCity_Gym_Text_SabrinaPostBattle::
	.string "Psychic power isn't something that\n"
	.string "only a few people have.\p"
	.string "Everyone has psychic power.\n"
	.string "People just don't realize it.$"

SaffronCity_Gym_Text_ExplainMarshBadgeTakeThis::
	.string "The MARSHBADGE makes POKéMON up\n"
	.string "to Lv. 70 obey you.\p"
	.string "Stronger POKéMON will become wild,\n"
	.string "ignoring your orders in battle.\p"
	.string "Just don't raise your POKéMON too\n"
	.string "much to avoid that problem.\p"
	.string "Wait, please take this TM with you.$"

SaffronCity_Gym_Text_ReceivedTM04FromSabrina::
	.string "{PLAYER} received TM04 from\n"
	.string "SABRINA.$"

SaffronCity_Gym_Text_ExplainTM04::
	.string "TM04 is CALM MIND.\p"
	.string "It makes the POKéMON concentrate\n"
	.string "to raise both SP. ATK and SP. DEF.$"

SaffronCity_Gym_Text_BagFullOfOtherItems::
	.string "Your BAG is full of other items.$"

SaffronCity_Gym_Text_AmandaIntro::
	.string "SABRINA is far younger than I,\n"
	.string "but she has earned my respect.$"

SaffronCity_Gym_Text_AmandaDefeat::
	.string "Not good enough!$"

SaffronCity_Gym_Text_AmandaPostBattle::
	.string "In a battle of equals, the one\n"
	.string "with the stronger will wins.\p"
	.string "If you wish to beat SABRINA, focus\n"
	.string "and will yourself to victory.$"

SaffronCity_Gym_Text_JohanIntro::
	.string "Does our unseen power scare you?$"

SaffronCity_Gym_Text_JohanDefeat::
	.string "I never foresaw this!$"

SaffronCity_Gym_Text_JohanPostBattle::
	.string "PSYCHIC POKéMON fear only ghosts\n"
	.string "and bugs!$"

SaffronCity_Gym_Text_StacyIntro::
	.string "POKéMON take on the appearance of\n"
	.string "their TRAINERS.\p"
	.string "Your POKéMON must be tough, then!$"

SaffronCity_Gym_Text_StacyDefeat::
	.string "I knew it!$"

SaffronCity_Gym_Text_StacyPostBattle::
	.string "I have much to learn still…\p"
	.string "I must master PSYCHIC and teach it\n"
	.string "to my POKéMON…$"

SaffronCity_Gym_Text_TyronIntro::
	.string "You understand, don't you?\p"
	.string "That power alone isn't enough to\n"
	.string "win in the world of POKéMON?$"

SaffronCity_Gym_Text_TyronDefeat::
	.string "I don't believe this!$"

SaffronCity_Gym_Text_TyronPostBattle::
	.string "SABRINA just wiped out the KARATE\n"
	.string "MASTER next door.$"

SaffronCity_Gym_Text_TashaIntro::
	.string "You and I, our POKéMON shall\n"
	.string "battle!$"

SaffronCity_Gym_Text_TashaDefeat::
	.string "I lost after all!$"

SaffronCity_Gym_Text_TashaPostBattle::
	.string "I knew that this was going to take\n"
	.string "place.$"

SaffronCity_Gym_Text_CameronIntro::
	.string "SABRINA is young, but she's also\n"
	.string "our highly skilled LEADER.\p"
	.string "You won't reach her easily!$"

SaffronCity_Gym_Text_CameronDefeat::
	.string "Ow!\n"
	.string "Down and out!$"

SaffronCity_Gym_Text_CameronPostBattle::
	.string "There used to be two POKéMON GYMS\n"
	.string "in SAFFRON.\p"
	.string "The FIGHTING DOJO next door lost\n"
	.string "its GYM status, though.\p"
	.string "We simply creamed them when we\n"
	.string "decided to have just one GYM.$"

SaffronCity_Gym_Text_PrestonIntro::
	.string "SAFFRON POKéMON GYM is famous for\n"
	.string "training psychics.\p"
	.string "You want to see SABRINA, don't\n"
	.string "you? I can tell!$"

SaffronCity_Gym_Text_PrestonDefeat::
	.string "Arrrgh!$"

SaffronCity_Gym_Text_PrestonPostBattle::
	.string "That's right! I used telepathy to\n"
	.string "read your mind!$"

SaffronCity_Gym_Text_GymGuyAdvice::
	.string "Yo!\n"
	.string "Champ in the making!\p"
	.string "SABRINA's POKéMON use psychic\n"
	.string "power instead of force.\p"
	.string "FIGHTING POKéMON are especially\n"
	.string "weak against PSYCHIC POKéMON.\p"
	.string "They'll get destroyed before they\n"
	.string "can even aim a punch!$"

SaffronCity_Gym_Text_GymGuyPostVictory::
	.string "Psychic power, huh?\p"
	.string "If I had that, I'd make a bundle\n"
	.string "at the slots!$"

SaffronCity_Gym_Text_GymStatue::
	.string "SAFFRON POKéMON GYM\n"
	.string "LEADER: SABRINA\p"
	.string "WINNING TRAINERS:\n"
	.string "{RIVAL}$"

SaffronCity_Gym_Text_GymStatuePlayerWon::
	.string "SAFFRON POKéMON GYM\n"
	.string "LEADER: SABRINA\p"
	.string "WINNING TRAINERS:\n"
	.string "{RIVAL}, {PLAYER}$"


EventScript_ChaosReadyOakMegaReward::
	setvar VAR_CHAOS_OAK_MEGA_REWARD, 1
	return

SaffronCity_Gym_EventScript_ClaimChaosStone::
	setvar VAR_0x8004, 4
	call EventScript_ChaosClaimGymStone
	return

SaffronCity_Gym_EventScript_GiveTM04Ironmon::
    call Ironmon_Common_GymTMReward
    goto_if_eq VAR_RESULT, FALSE, SaffronCity_Gym_EventScript_NoRoomForTM04
    setflag FLAG_GOT_TM04_FROM_SABRINA
    msgbox Ironmon_Text_RandomGymTM
    release
    end

SaffronCity_Gym_FusionPostgame::
	lock
	faceplayer
	special FusionFinalGymStatus
	goto_if_ne VAR_RESULT, FALSE, SaffronCity_Gym_FusionFinal
	setvar VAR_0x8004, 4
	special FusionMasterAssignment
	goto_if_eq VAR_RESULT, FALSE, SaffronCity_Gym_FusionPostgame_Assignment
	msgbox SaffronCity_Gym_FusionPostgame_Challenge, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, SaffronCity_Gym_FusionPostgame_Leave
	trainerbattle_single TRAINER_FUSION_POSTGYM_SABRINA, SaffronCity_Gym_FusionPostgame_Intro, SaffronCity_Gym_FusionPostgame_Defeat, SaffronCity_Gym_FusionPostgame_Won, NO_MUSIC
	goto SaffronCity_Gym_FusionPostgame_Leave
	end

SaffronCity_Gym_FusionPostgame_Won::
	setvar VAR_0x8004, 4
	special FusionPostgameGymWin
	cleartrainerflag TRAINER_FUSION_POSTGYM_SABRINA
	goto_if_eq VAR_RESULT, 0, SaffronCity_Gym_FusionPostgame_RepeatWin
	msgbox SaffronCity_Gym_FusionPostgame_Reward
	goto SaffronCity_Gym_FusionPostgame_Leave
	end

SaffronCity_Gym_FusionPostgame_RepeatWin::
	msgbox SaffronCity_Gym_FusionPostgame_Again
	goto SaffronCity_Gym_FusionPostgame_Leave
	end

SaffronCity_Gym_FusionPostgame_Leave::
	release
	end

SaffronCity_Gym_FusionPostgame_Challenge::
	.string "I sense a deeper power awakening\nbeneath the region.\p"
	.string "Ready for a master's challenge?$"
SaffronCity_Gym_FusionPostgame_Intro::
	.string "Let's see how far you have come!$"
SaffronCity_Gym_FusionPostgame_Defeat::
	.string "You've surpassed my expectations!$"
SaffronCity_Gym_FusionPostgame_Reward::
	.string "You've earned two Fusion Relics.\p"
	.string "Keep challenging the other masters!$"
SaffronCity_Gym_FusionPostgame_Again::
	.string "Excellent. Come back anytime.$"

SaffronCity_Gym_FusionPostgame_Assignment::
	msgbox SaffronCity_Gym_FusionPostgame_AssignmentText
	goto SaffronCity_Gym_FusionPostgame_Leave
	end
SaffronCity_Gym_FusionPostgame_AssignmentText::
	.string "A spectral disturbance lingers in\nthe tower at Lavender. Help the seer.\pReturn once the task is complete.$"

SaffronCity_Gym_FusionFinal::
	goto_if_defeated TRAINER_FUSION_FINALGYM_SABRINA, SaffronCity_Gym_FusionFinal_Done
	msgbox SaffronCity_Gym_FusionFinal_Offer, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, SaffronCity_Gym_FusionFinal_Leave
	trainerbattle_single TRAINER_FUSION_FINALGYM_SABRINA, SaffronCity_Gym_FusionFinal_Intro, SaffronCity_Gym_FusionFinal_Defeat, SaffronCity_Gym_FusionFinal_Won, NO_MUSIC
	goto SaffronCity_Gym_FusionFinal_Leave
	end
SaffronCity_Gym_FusionFinal_Won::
	special FusionFinalGymWin
	msgbox SaffronCity_Gym_FusionFinal_WonText
	goto SaffronCity_Gym_FusionFinal_Leave
	end
SaffronCity_Gym_FusionFinal_Done::
	msgbox SaffronCity_Gym_FusionFinal_DoneText
SaffronCity_Gym_FusionFinal_Leave::
	release
	end
SaffronCity_Gym_FusionFinal_Offer::
	.string "You bested the League masters.\p"
	.string "My final team is ready.\n"
	.string "Will you take on my ultimate trial?$"
SaffronCity_Gym_FusionFinal_Intro::
	.string "This is everything I have learned!$"
SaffronCity_Gym_FusionFinal_Defeat::
	.string "You have truly surpassed me.$"
SaffronCity_Gym_FusionFinal_WonText::
	.string "Three Fusion Relics are yours.\p"
	.string "Visit Oak once all masters fall.$"
SaffronCity_Gym_FusionFinal_DoneText::
	.string "You have finished my final trial.\p"
	.string "The future of fusion is yours.$"
