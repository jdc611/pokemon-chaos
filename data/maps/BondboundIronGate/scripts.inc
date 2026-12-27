BondboundIronGate_MapScripts::
	.byte 0

BB_Story6::
	lockall
	specialvar VAR_RESULT, BondboundCheckpoint
	compare VAR_RESULT, 7
	goto_if_lt BB_RoadClosed
	goto_if_gt BB_Story6_After
	msgbox BB_Story6_Intro, MSGBOX_YESNO
	compare VAR_RESULT, 1
	goto_if_ne BB_Close
	closemessage
	setvar VAR_0x8004, 6
	special BondboundOpenStory
	waitstate
	specialvar VAR_RESULT, BondboundCheckpoint
	compare VAR_RESULT, 8
	goto_if_lt BB_Close
BB_Story6_After:
	msgbox BB_Story6_AfterText, MSGBOX_DEFAULT
	releaseall
	end
BB_Story6_Intro:
	.string "Renn: Those two are guarding\n"
	.string "the tower road. Last time I\p"
	.string "would have tried to take them\n"
	.string "alone. This time we do it\p"
	.string "together. Ready?$"
BB_Story6_AfterText:
	.string "Renn: The road is clear. Nia\n"
	.string "made it to the Quiet Spire.\p"
	.string "Finish this. I will stay here\n"
	.string "and help the guards shut down\p"
	.string "the other relays.$"

BB_Lore6::
	lockall
	msgbox BB_Lore6_Text, MSGBOX_DEFAULT
	releaseall
	end
BB_Lore6_Text:
	.string "A broken terminal shows a\n"
	.string "warning: Tower signal active.\p"
	.string "Local override unavailable.$"

BB_Place6::
	lockall
	msgbox BB_Place6_Text, MSGBOX_DEFAULT
	releaseall
	end
BB_Place6_Text:
	.string "Iron Gate. The Last Gate.\n"
	.string "Field station at the\p"
	.string "southwest.$"

BB_Back6::
	lockall
	warpsilent MAP_BONDBOUND_REDGLASS, 22, 10
	waitstate
	releaseall
	end

BB_Forward6::
	lockall
	specialvar VAR_RESULT, BondboundCheckpoint
	compare VAR_RESULT, 8
	goto_if_lt BB_RoadClosed
	warpsilent MAP_BONDBOUND_QUIET_SPIRE, 2, 10
	waitstate
	releaseall
	end

