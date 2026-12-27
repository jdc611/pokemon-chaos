BondboundRedglass_MapScripts::
	.byte 0

BB_Story5::
	lockall
	specialvar VAR_RESULT, BondboundCheckpoint
	compare VAR_RESULT, 6
	goto_if_lt BB_RoadClosed
	goto_if_gt BB_Story5_After
	msgbox BB_Story5_Intro, MSGBOX_YESNO
	compare VAR_RESULT, 1
	goto_if_ne BB_Close
	closemessage
	setvar VAR_0x8004, 5
	special BondboundOpenStory
	waitstate
	specialvar VAR_RESULT, BondboundCheckpoint
	compare VAR_RESULT, 7
	goto_if_lt BB_Close
BB_Story5_After:
	msgbox BB_Story5_AfterText, MSGBOX_DEFAULT
	releaseall
	end
BB_Story5_Intro:
	.string "Renn: Vale offered me a way to\n"
	.string "make my partner stronger. I\p"
	.string "almost accepted. I need to\n"
	.string "know what a real bond looks\p"
	.string "like. One last battle, then we\n"
	.string "end this together. Ready?$"
BB_Story5_AfterText:
	.string "Renn: I get it now. We decide\n"
	.string "together. Not just me. I will\p"
	.string "meet you at the Iron Gate. I\n"
	.string "am not letting you go in\p"
	.string "alone.$"

BB_Lore5::
	lockall
	msgbox BB_Lore5_Text, MSGBOX_DEFAULT
	releaseall
	end
BB_Lore5_Text:
	.string "Scout Mara: Beyond the ridge\n"
	.string "is the old gate. Vale's guards\p"
	.string "are taking orders from the\n"
	.string "tower.$"

BB_Place5::
	lockall
	msgbox BB_Place5_Text, MSGBOX_DEFAULT
	releaseall
	end
BB_Place5_Text:
	.string "Redglass Ridge. Rival's\n"
	.string "Resolve. Field station at the\p"
	.string "southwest.$"

BB_Back5::
	lockall
	warpsilent MAP_BONDBOUND_STORMREACH, 22, 10
	waitstate
	releaseall
	end

BB_Forward5::
	lockall
	specialvar VAR_RESULT, BondboundCheckpoint
	compare VAR_RESULT, 7
	goto_if_lt BB_RoadClosed
	warpsilent MAP_BONDBOUND_IRON_GATE, 2, 10
	waitstate
	releaseall
	end

BB_FieldGate5::
	lockall
	msgbox BB_FieldGate5_Text, MSGBOX_YESNO
	compare VAR_RESULT, 1
	goto_if_ne BB_Close
	setvar VAR_0x8004, 11
	specialvar VAR_RESULT, BondboundFieldCheck
	compare VAR_RESULT, 0
	goto_if_eq BB_FieldDenied
	msgbox BB_FieldGate5_Success, MSGBOX_DEFAULT
	warpsilent MAP_BONDBOUND_EMBER_HOLLOW, 2, 6
	waitstate
	releaseall
	end
BB_FieldGate5_Text:
	.string "A frozen seal closes a\n"
	.string "forgotten tunnel. Try your\p"
	.string "partner?$"
BB_FieldGate5_Success:
	.string "Your partner melts the seal\n"
	.string "and opens the tunnel.$"

