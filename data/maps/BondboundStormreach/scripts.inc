BondboundStormreach_MapScripts::
	.byte 0

BB_Story4::
	lockall
	specialvar VAR_RESULT, BondboundCheckpoint
	compare VAR_RESULT, 5
	goto_if_lt BB_RoadClosed
	goto_if_gt BB_Story4_After
	msgbox BB_Story4_Intro, MSGBOX_YESNO
	compare VAR_RESULT, 1
	goto_if_ne BB_Close
	closemessage
	setvar VAR_0x8004, 4
	special BondboundOpenStory
	waitstate
	specialvar VAR_RESULT, BondboundCheckpoint
	compare VAR_RESULT, 6
	goto_if_lt BB_Close
BB_Story4_After:
	msgbox BB_Story4_AfterText, MSGBOX_DEFAULT
	releaseall
	end
BB_Story4_Intro:
	.string "Ivo: The relay is still\n"
	.string "broadcasting. Two of Vale's\p"
	.string "sentries are guarding the\n"
	.string "switch. My partner and I can\p"
	.string "hold one side while you take\n"
	.string "the other. Ready?$"
BB_Story4_AfterText:
	.string "Ivo: The local signal is down,\n"
	.string "but the main tower is still\p"
	.string "active. The route through\n"
	.string "Redglass Ridge leads to it.\p"
	.string "Renn went there looking for\n"
	.string "Vale.$"

BB_Lore4::
	lockall
	msgbox BB_Lore4_Text, MSGBOX_DEFAULT
	releaseall
	end
BB_Lore4_Text:
	.string "Engineer Tamsin: We built\n"
	.string "relays to communicate. Vale\p"
	.string "has changed them into\n"
	.string "something that controls\p"
	.string "partners.$"

BB_Place4::
	lockall
	msgbox BB_Place4_Text, MSGBOX_DEFAULT
	releaseall
	end
BB_Place4_Text:
	.string "Stormreach. Storm Relay. Field\n"
	.string "station at the southwest.$"

BB_Back4::
	lockall
	warpsilent MAP_BONDBOUND_ARCHIVE, 22, 10
	waitstate
	releaseall
	end

BB_Forward4::
	lockall
	specialvar VAR_RESULT, BondboundCheckpoint
	compare VAR_RESULT, 6
	goto_if_lt BB_RoadClosed
	warpsilent MAP_BONDBOUND_REDGLASS, 2, 10
	waitstate
	releaseall
	end

BB_FieldGate4::
	lockall
	msgbox BB_FieldGate4_Text, MSGBOX_YESNO
	compare VAR_RESULT, 1
	goto_if_ne BB_Close
	setvar VAR_0x8004, 10
	specialvar VAR_RESULT, BondboundFieldCheck
	compare VAR_RESULT, 0
	goto_if_eq BB_FieldDenied
	msgbox BB_FieldGate4_Success, MSGBOX_DEFAULT
	warpsilent MAP_BONDBOUND_SKY_DECK, 2, 6
	waitstate
	releaseall
	end
BB_FieldGate4_Text:
	.string "A dead lift needs a surge of\n"
	.string "electricity. Try your partner?$"
BB_FieldGate4_Success:
	.string "Your partner powers the\n"
	.string "circuit. The lift rises.$"

