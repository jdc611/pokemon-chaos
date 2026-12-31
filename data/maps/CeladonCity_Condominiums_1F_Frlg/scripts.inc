CeladonCity_Condominiums_1F_Frlg_MapScripts::
	.byte 0

CeladonCity_Condominiums_1F_EventScript_TeaWoman::
	lock
	faceplayer
	goto_if_set FLAG_TALKED_TO_TEA_LADY_AFTER_HOF, CeladonCity_Condominiums_1F_EventScript_TeaWomanAfterTea
	goto_if_set FLAG_SYS_GAME_CLEAR, CeladonCity_Condominiums_1F_EventScript_TeaWomanMentionDaisy
	goto_if_set FLAG_GOT_TEA, CeladonCity_Condominiums_1F_EventScript_TeaWomanAfterTea
	msgbox CeladonCity_Condominiums_1F_Text_TryThisDrinkInstead
	setflag FLAG_GOT_TEA
	giveitem ITEM_TEA
	goto_if_eq VAR_RESULT, FALSE, EventScript_BagIsFull
	msgbox CeladonCity_Condominiums_1F_Text_NothingBeatsThirstLikeTea
	release
	end

CeladonCity_Condominiums_1F_EventScript_TeaWomanAfterTea::
	msgbox CeladonCity_Condominiums_1F_Text_MyDearMonsKeepMeCompany
	release
	end

CeladonCity_Condominiums_1F_EventScript_TeaWomanMentionDaisy::
	famechecker FAMECHECKER_DAISY, 4
	setflag FLAG_TALKED_TO_TEA_LADY_AFTER_HOF
	msgbox CeladonCity_Condominiums_1F_Text_DaisyComesToBuyTea
	release
	end

CeladonCity_Condominiums_1F_EventScript_Meowth::
	lock
	faceplayer
	waitse
	playmoncry SPECIES_MEOWTH, CRY_MODE_NORMAL
	msgbox CeladonCity_Condominiums_1F_Text_Meowth
	waitmoncry
	release
	end

CeladonCity_Condominiums_1F_EventScript_Clefairy::
	lock
	faceplayer
	waitse
	playmoncry SPECIES_CLEFAIRY, CRY_MODE_NORMAL
	msgbox CeladonCity_Condominiums_1F_Text_Clefairy
	waitmoncry
	release
	end

CeladonCity_Condominiums_1F_EventScript_Nidoran::
	lock
	faceplayer
	waitse
	playmoncry SPECIES_NIDORAN_F, CRY_MODE_NORMAL
	msgbox CeladonCity_Condominiums_1F_Text_Nidoran
	waitmoncry
	release
	end

CeladonCity_Condominiums_1F_EventScript_SuiteSign::
	msgbox CeladonCity_Condominiums_1F_Text_ManagersSuite, MSGBOX_SIGN
	end

CeladonCity_Condominiums_1F_Text_Meowth::
	.string "MEOWTH: Meow!$"

CeladonCity_Condominiums_1F_Text_TryThisDrinkInstead::
	.string "You shouldn't spend all your money\n"
	.string "on drinks.\p"
	.string "Try this instead.$"

CeladonCity_Condominiums_1F_Text_NothingBeatsThirstLikeTea::
	.string "Nothing beats thirst like some hot\n"
	.string "TEA.\p"
	.string "It really is the best.$"

CeladonCity_Condominiums_1F_Text_MyDearMonsKeepMeCompany::
	.string "My dear POKéMON keep me company.\n"
	.string "MEOWTH even brings money home!$"

CeladonCity_Condominiums_1F_Text_DaisyComesToBuyTea::
	.string "Oh, hello, dearie.\n"
	.string "Did you enjoy my TEA?\p"
	.string "By the way, dear. Are you, by any\n"
	.string "chance, from PALLET TOWN?\p"
	.string "A girl from PALLET TOWN, DAISY,\n"
	.string "she enjoys TEA every day.\p"
	.string "She visits the CELADON DEPT. STORE\n"
	.string "to buy some TEA.$"

CeladonCity_Condominiums_1F_Text_Clefairy::
	.string "CLEFAIRY: Pi pippippi!$"

CeladonCity_Condominiums_1F_Text_Nidoran::
	.string "NIDORAN♀: Kya kyaoo!$"

CeladonCity_Condominiums_1F_Text_ManagersSuite::
	.string "CELADON MANSION\n"
	.string "Manager's Suite$"


EventScript_FusionRelicMerchant::
	lock
	faceplayer
	special FusionRelicBalance
	goto_if_eq VAR_RESULT, 1, FusionRelic_Restricted
	msgbox FusionRelic_TextIntro
FusionRelic_Choose::
	special FusionRelicBalance
	msgbox FusionRelic_TextBalance, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, FusionRelic_Exit
	closemessage
	special FusionRelicMenu
	waitstate
	special FusionRelicPreview
	goto_if_ne VAR_RESULT, 0, FusionRelic_Exit
	msgbox FusionRelic_TextConfirm, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, FusionRelic_Choose
	special FusionRelicBuy
	goto_if_eq VAR_RESULT, 1, FusionRelic_NotEnough
	goto_if_eq VAR_RESULT, 2, FusionRelic_NoRoom
	goto_if_eq VAR_RESULT, 4, FusionRelic_Filter
	goto_if_ne VAR_RESULT, 0, FusionRelic_Exit
	msgbox FusionRelic_TextSuccess
	goto FusionRelic_Choose
FusionRelic_NotEnough::
	msgbox FusionRelic_TextNotEnough
	goto FusionRelic_Choose
FusionRelic_NoRoom::
	msgbox FusionRelic_TextNoRoom
	release
	end
FusionRelic_Filter::
	msgbox FusionRelic_TextFilter
	goto FusionRelic_Choose
FusionRelic_Restricted::
	msgbox FusionRelic_TextRestricted
	release
	end
FusionRelic_Exit::
	release
	end

EventScript_FusionRelicCache::
	special FusionRelicCache
	goto_if_eq VAR_RESULT, 0, FusionRelic_CacheDone
	msgbox FusionRelic_TextCache
FusionRelic_CacheDone::
	return

FusionRelic_TextIntro::
	.string "I preserve genetic relics from\n"
	.string "before the natural fusions.\p"
	.string "Earn relics through gym victories,\n"
	.string "research and exploration.\p"
	.string "Trade them for original partners.\n"
	.string "Rare stock opens after the League.\p"
	.string "After the second championship,\n"
	.string "I can restore known rare species.\p"
	.string "They are new partners, not the\n"
	.string "individuals used in past fusions.$"
FusionRelic_TextBalance::
	.string "You have {STR_VAR_1} Fusion Relics.\n"
	.string "Browse available partners?$"
FusionRelic_TextConfirm::
	.string "Restore {STR_VAR_1} for {STR_VAR_2}\n"
	.string "Fusion Relics?$"
FusionRelic_TextSuccess::
	.string "{STR_VAR_1} has been restored.\n"
	.string "Check your party or PC.$"
FusionRelic_TextNotEnough::
	.string "You need more Fusion Relics.$"
FusionRelic_TextNoRoom::
	.string "Your party and storage are full.\n"
	.string "No relics were spent.$"
FusionRelic_TextFilter::
	.string "This partner does not fit your\n"
	.string "active run's ability rules.$"
FusionRelic_TextRestricted::
	.string "This service is unavailable under\n"
	.string "your challenge rules.$"
FusionRelic_TextCache::
	.string "A preserved fragment of ancestral\n"
	.string "genetic material!\p"
	.string "You found a Fusion Relic.$"

