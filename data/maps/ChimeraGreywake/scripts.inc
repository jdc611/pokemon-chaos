ChimeraGreywake_MapScripts::
	.byte 0

BB_Service::
	lockall
	special BondboundOpenRelay
	waitstate
	releaseall
	end
BB_Close::
	releaseall
	end
BB_RoadClosed::
	msgbox BB_RoadText, MSGBOX_DEFAULT
	releaseall
	end
BB_FieldDenied::
	msgbox BB_FieldDeniedText, MSGBOX_DEFAULT
	releaseall
	end
BB_RoadText:
	.string "The path is closed for now.\n"
	.string "Complete the local story\p"
	.string "encounter first.$"
BB_FieldDeniedText:
	.string "Your partner cannot open this\n"
	.string "passage. Other paths remain\p"
	.string "available.$"

BB_Story0::
	lockall
	specialvar VAR_RESULT, BondboundCheckpoint
	compare VAR_RESULT, 1
	goto_if_lt BB_RoadClosed
	goto_if_gt BB_Story0_After
	msgbox BB_Story0_Intro, MSGBOX_YESNO
	compare VAR_RESULT, 1
	goto_if_ne BB_Close
	closemessage
	setvar VAR_0x8004, 0
	special BondboundOpenStory
	waitstate
	specialvar VAR_RESULT, BondboundCheckpoint
	compare VAR_RESULT, 2
	goto_if_lt BB_Close
BB_Story0_After:
	specialvar VAR_RESULT, BondboundCheckpoint
	compare VAR_RESULT, 9
	goto_if_eq BB_Epilogue
	msgbox BB_Story0_AfterText, MSGBOX_DEFAULT
	releaseall
	end
BB_Story0_Intro:
	.string "Voss: The relays keep our\n"
	.string "towns connected. Last night\p"
	.string "the eastern line went silent.\n"
	.string "Your partner chose you. Show\p"
	.string "me that you can trust each\n"
	.string "other before leaving. Ready?$"
BB_Story0_AfterText:
	.string "Voss: Good. Nia Sable is\n"
	.string "heading for Tidebridge. Take\p"
	.string "the Ashline road. Keep your\n"
	.string "partner close, and save at the\p"
	.string "field stations.$"

BB_Epilogue::
	msgbox BB_EpilogueText, MSGBOX_DEFAULT
	releaseall
	end
BB_EpilogueText:
	.string "Voss: The relays are working\n"
	.string "again. Nia, Renn and Ivo told\p"
	.string "me what you did. Your partner\n"
	.string "chose well. Greywake will\p"
	.string "always be your home.$"

BB_Lore0::
	lockall
	msgbox BB_Lore0_Text, MSGBOX_DEFAULT
	releaseall
	end
BB_Lore0_Text:
	.string "Nia: I am going on ahead. Meet\n"
	.string "me at the bridge. And please,\p"
	.string "do not let Renn talk you into\n"
	.string "anything reckless.$"

BB_Place0::
	lockall
	msgbox BB_Place0_Text, MSGBOX_DEFAULT
	releaseall
	end
BB_Place0_Text:
	.string "Greywake. First Trial. Field\n"
	.string "station at the southwest.$"

BB_Forward0::
	lockall
	specialvar VAR_RESULT, BondboundCheckpoint
	compare VAR_RESULT, 2
	goto_if_lt BB_RoadClosed
	warpsilent MAP_BONDBOUND_ASHLINE, 2, 10
	waitstate
	releaseall
	end

BB_YardGate::
	lockall
	specialvar VAR_RESULT, BondboundCheckpoint
	compare VAR_RESULT, 1
	goto_if_lt BB_RoadClosed
	warpsilent MAP_BONDBOUND_FIELD_YARD, 2, 6
	waitstate
	releaseall
	end

