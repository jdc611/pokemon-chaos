BondboundAshline_MapScripts::
	.byte 0

BB_Story1::
	lockall
	specialvar VAR_RESULT, BondboundCheckpoint
	compare VAR_RESULT, 2
	goto_if_lt BB_RoadClosed
	goto_if_gt BB_Story1_After
	msgbox BB_Story1_Intro, MSGBOX_YESNO
	compare VAR_RESULT, 1
	goto_if_ne BB_Close
	closemessage
	setvar VAR_0x8004, 1
	special BondboundOpenStory
	waitstate
	specialvar VAR_RESULT, BondboundCheckpoint
	compare VAR_RESULT, 3
	goto_if_lt BB_Close
BB_Story1_After:
	msgbox BB_Story1_AfterText, MSGBOX_DEFAULT
	releaseall
	end
BB_Story1_Intro:
	.string "Renn: You finally made it.\n"
	.string "Everyone is worried about the\p"
	.string "dead relay. I want to know we\n"
	.string "are ready before we cross the\p"
	.string "coast. One match. No excuses.\n"
	.string "Ready?$"
BB_Story1_AfterText:
	.string "Renn: Not bad. I thought being\n"
	.string "stronger meant I had to win\p"
	.string "every time. Nia is waiting at\n"
	.string "Tidebridge. Go on. I will\p"
	.string "catch up.$"

BB_Lore1::
	lockall
	msgbox BB_Lore1_Text, MSGBOX_DEFAULT
	releaseall
	end
BB_Lore1_Text:
	.string "Mira: The last shipment\n"
	.string "vanished near the coast. The\p"
	.string "bridges are still open, but no\n"
	.string "one is bringing supplies back.$"

BB_Place1::
	lockall
	msgbox BB_Place1_Text, MSGBOX_DEFAULT
	releaseall
	end
BB_Place1_Text:
	.string "Ashline Market. Crossing\n"
	.string "Paths. Field station at the\p"
	.string "southwest.$"

BB_Back1::
	lockall
	warpsilent MAP_CHIMERA_GREYWAKE, 22, 10
	waitstate
	releaseall
	end

BB_Forward1::
	lockall
	specialvar VAR_RESULT, BondboundCheckpoint
	compare VAR_RESULT, 3
	goto_if_lt BB_RoadClosed
	warpsilent MAP_BONDBOUND_TIDEBRIDGE, 2, 10
	waitstate
	releaseall
	end

BB_FieldGate1::
	lockall
	msgbox BB_FieldGate1_Text, MSGBOX_YESNO
	compare VAR_RESULT, 1
	goto_if_ne BB_Close
	setvar VAR_0x8004, 7
	specialvar VAR_RESULT, BondboundFieldCheck
	compare VAR_RESULT, 0
	goto_if_eq BB_FieldDenied
	msgbox BB_FieldGate1_Success, MSGBOX_DEFAULT
	warpsilent MAP_BONDBOUND_STONE_CACHE, 2, 6
	waitstate
	releaseall
	end
BB_FieldGate1_Text:
	.string "A mass of fallen stone blocks\n"
	.string "a supply tunnel. Try your\p"
	.string "partner?$"
BB_FieldGate1_Success:
	.string "Your partner breaks the rubble\n"
	.string "and clears a path.$"

