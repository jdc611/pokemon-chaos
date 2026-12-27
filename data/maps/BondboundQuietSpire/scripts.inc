BondboundQuietSpire_MapScripts::
	.byte 0

BB_Story7::
	lockall
	specialvar VAR_RESULT, BondboundCheckpoint
	compare VAR_RESULT, 8
	goto_if_lt BB_RoadClosed
	goto_if_gt BB_Story7_After
	msgbox BB_Story7_Intro, MSGBOX_YESNO
	compare VAR_RESULT, 1
	goto_if_ne BB_Close
	closemessage
	setvar VAR_0x8004, 7
	special BondboundOpenStory
	waitstate
	specialvar VAR_RESULT, BondboundCheckpoint
	compare VAR_RESULT, 9
	goto_if_lt BB_Close
BB_Story7_After:
	msgbox BB_Story7_AfterText, MSGBOX_DEFAULT
	releaseall
	end
BB_Story7_Intro:
	.string "Nia: Vale is here. His relay\n"
	.string "is forcing the sentries to\p"
	.string "fight us. We have to break the\n"
	.string "signal, not their bonds.\p"
	.string "Ready? Together, like at the\n"
	.string "bridge. Ready?$"
BB_Story7_AfterText:
	.string "Vale: I believed I could make\n"
	.string "bonds stronger by removing\p"
	.string "doubt. I was wrong. Nia: It is\n"
	.string "over. You and your partner did\p"
	.string "it. The relays are free. Let\n"
	.string "us go home.$"

BB_Lore7::
	lockall
	msgbox BB_Lore7_Text, MSGBOX_DEFAULT
	releaseall
	end
BB_Lore7_Text:
	.string "The tower records a final\n"
	.string "message: A bond cannot be\p"
	.string "owned. It survives because\n"
	.string "both partners choose it.$"

BB_Place7::
	lockall
	msgbox BB_Place7_Text, MSGBOX_DEFAULT
	releaseall
	end
BB_Place7_Text:
	.string "Quiet Spire. The Severed Bond.\n"
	.string "Field station at the\p"
	.string "southwest.$"

BB_Back7::
	lockall
	warpsilent MAP_BONDBOUND_IRON_GATE, 22, 10
	waitstate
	releaseall
	end

BB_End::
	lockall
	msgbox BB_End_Text, MSGBOX_DEFAULT
	releaseall
	end
BB_End_Text:
	.string "The spire overlooks the whole\n"
	.string "valley. The road home remains\p"
	.string "open. Return to Greywake when\n"
	.string "you are ready.$"

