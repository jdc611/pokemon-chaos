BondboundArchive_MapScripts::
	.byte 0

BB_Story3::
	lockall
	specialvar VAR_RESULT, BondboundCheckpoint
	compare VAR_RESULT, 4
	goto_if_lt BB_RoadClosed
	goto_if_gt BB_Story3_After
	msgbox BB_Story3_Intro, MSGBOX_YESNO
	compare VAR_RESULT, 1
	goto_if_ne BB_Close
	closemessage
	setvar VAR_0x8004, 3
	special BondboundOpenStory
	waitstate
	specialvar VAR_RESULT, BondboundCheckpoint
	compare VAR_RESULT, 5
	goto_if_lt BB_Close
BB_Story3_After:
	msgbox BB_Story3_AfterText, MSGBOX_DEFAULT
	releaseall
	end
BB_Story3_Intro:
	.string "Archivist Esme: The vault\n"
	.string "guardian is unstable. It\p"
	.string "attacks anyone who approaches.\n"
	.string "Calm it and I can show you\p"
	.string "what the relay records reveal.\n"
	.string "Ready?$"
BB_Story3_AfterText:
	.string "Esme: Director Vale tried to\n"
	.string "force a second bond. The\p"
	.string "signal stole the partner's\n"
	.string "ability to refuse. He plans to\p"
	.string "send that command to every\n"
	.string "relay. Stormreach is next.$"

BB_Lore3::
	lockall
	msgbox BB_Lore3_Text, MSGBOX_DEFAULT
	releaseall
	end
BB_Lore3_Text:
	.string "A plaque reads: A true bond\n"
	.string "can never be demanded. It is\p"
	.string "offered freely, and may be\n"
	.string "refused.$"

BB_Place3::
	lockall
	msgbox BB_Place3_Text, MSGBOX_DEFAULT
	releaseall
	end
BB_Place3_Text:
	.string "Hollow Archive. The Silent\n"
	.string "Vault. Field station at the\p"
	.string "southwest.$"

BB_Back3::
	lockall
	warpsilent MAP_BONDBOUND_TIDEBRIDGE, 22, 10
	waitstate
	releaseall
	end

BB_Forward3::
	lockall
	specialvar VAR_RESULT, BondboundCheckpoint
	compare VAR_RESULT, 5
	goto_if_lt BB_RoadClosed
	warpsilent MAP_BONDBOUND_STORMREACH, 2, 10
	waitstate
	releaseall
	end

BB_FieldGate0::
	lockall
	msgbox BB_FieldGate0_Text, MSGBOX_YESNO
	compare VAR_RESULT, 1
	goto_if_ne BB_Close
	setvar VAR_0x8004, 6
	specialvar VAR_RESULT, BondboundFieldCheck
	compare VAR_RESULT, 0
	goto_if_eq BB_FieldDenied
	msgbox BB_FieldGate0_Success, MSGBOX_DEFAULT
	warpsilent MAP_BONDBOUND_MAGNET_VAULT, 2, 6
	waitstate
	releaseall
	end
BB_FieldGate0_Text:
	.string "A heavy magnetic lock blocks a\n"
	.string "passage. Try your partner?$"
BB_FieldGate0_Success:
	.string "Your partner lifts the lock\n"
	.string "with magnetic force.$"

BB_FieldGate2::
	lockall
	msgbox BB_FieldGate2_Text, MSGBOX_YESNO
	compare VAR_RESULT, 1
	goto_if_ne BB_Close
	setvar VAR_0x8004, 8
	specialvar VAR_RESULT, BondboundFieldCheck
	compare VAR_RESULT, 0
	goto_if_eq BB_FieldDenied
	msgbox BB_FieldGate2_Success, MSGBOX_DEFAULT
	warpsilent MAP_BONDBOUND_VEIL_ROOM, 2, 6
	waitstate
	releaseall
	end
BB_FieldGate2_Text:
	.string "A thin veil hides a passage\n"
	.string "beyond the wall. Try your\p"
	.string "partner?$"
BB_FieldGate2_Success:
	.string "Your partner reveals the\n"
	.string "passage through the veil.$"

