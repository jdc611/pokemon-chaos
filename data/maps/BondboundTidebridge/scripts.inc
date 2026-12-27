BondboundTidebridge_MapScripts::
	.byte 0

BB_Story2::
	lockall
	specialvar VAR_RESULT, BondboundCheckpoint
	compare VAR_RESULT, 3
	goto_if_lt BB_RoadClosed
	goto_if_gt BB_Story2_After
	msgbox BB_Story2_Intro, MSGBOX_YESNO
	compare VAR_RESULT, 1
	goto_if_ne BB_Close
	closemessage
	setvar VAR_0x8004, 2
	special BondboundOpenStory
	waitstate
	specialvar VAR_RESULT, BondboundCheckpoint
	compare VAR_RESULT, 4
	goto_if_lt BB_Close
BB_Story2_After:
	msgbox BB_Story2_AfterText, MSGBOX_DEFAULT
	releaseall
	end
BB_Story2_Intro:
	.string "Nia: Two guards have blocked\n"
	.string "the crossing. They said the\p"
	.string "relay must stay closed.\n"
	.string "Something is wrong. My partner\p"
	.string "and I will take the left side.\n"
	.string "You take the right. Ready?$"
BB_Story2_AfterText:
	.string "Nia: You saw that, right?\n"
	.string "Their partners hesitated when\p"
	.string "the relay sounded. That was\n"
	.string "not an ordinary command. The\p"
	.string "Hollow Archive might tell us\n"
	.string "why.$"

BB_Lore2::
	lockall
	msgbox BB_Lore2_Text, MSGBOX_DEFAULT
	releaseall
	end
BB_Lore2_Text:
	.string "Fisher Oren: I can repair this\n"
	.string "bridge. It is the behavior of\p"
	.string "the bonded guards that\n"
	.string "frightens me.$"

BB_Place2::
	lockall
	msgbox BB_Place2_Text, MSGBOX_DEFAULT
	releaseall
	end
BB_Place2_Text:
	.string "Tidebridge. Broken Bridge.\n"
	.string "Field station at the\p"
	.string "southwest.$"

BB_Back2::
	lockall
	warpsilent MAP_BONDBOUND_ASHLINE, 22, 10
	waitstate
	releaseall
	end

BB_Forward2::
	lockall
	specialvar VAR_RESULT, BondboundCheckpoint
	compare VAR_RESULT, 4
	goto_if_lt BB_RoadClosed
	warpsilent MAP_BONDBOUND_ARCHIVE, 2, 10
	waitstate
	releaseall
	end

BB_FieldGate3::
	lockall
	msgbox BB_FieldGate3_Text, MSGBOX_YESNO
	compare VAR_RESULT, 1
	goto_if_ne BB_Close
	setvar VAR_0x8004, 9
	specialvar VAR_RESULT, BondboundFieldCheck
	compare VAR_RESULT, 0
	goto_if_eq BB_FieldDenied
	msgbox BB_FieldGate3_Success, MSGBOX_DEFAULT
	warpsilent MAP_BONDBOUND_TIDAL_COVE, 2, 6
	waitstate
	releaseall
	end
BB_FieldGate3_Text:
	.string "A fast current hides a ledge\n"
	.string "on the other bank. Try your\p"
	.string "partner?$"
BB_FieldGate3_Success:
	.string "Your partner carries you\n"
	.string "safely across the current.$"

