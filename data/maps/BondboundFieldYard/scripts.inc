BondboundFieldYard_MapScripts::
	.byte 0

BB_YardBack::
	lockall
	warpsilent MAP_CHIMERA_GREYWAKE, 17, 13
	waitstate
	releaseall
	end

BB_Yard0::
	lockall
	setvar VAR_0x8004, 0
	specialvar VAR_RESULT, BondboundFieldAction
	compare VAR_RESULT, 0
	goto_if_eq BB_FieldDenied
	compare VAR_RESULT, 2
	goto_if_eq BB_Yard0_Repeat
	msgbox BB_Yard0_Text, MSGBOX_DEFAULT
	goto BB_Close
BB_Yard0_Repeat:
	msgbox BB_AlreadyExplored, MSGBOX_DEFAULT
	goto BB_Close
BB_Yard0_Text:
	.string "Your partner lifts the lock\n"
	.string "with magnetic force. Your bond\p"
	.string "grew.$"

BB_Yard1::
	lockall
	setvar VAR_0x8004, 1
	specialvar VAR_RESULT, BondboundFieldAction
	compare VAR_RESULT, 0
	goto_if_eq BB_FieldDenied
	compare VAR_RESULT, 2
	goto_if_eq BB_Yard1_Repeat
	msgbox BB_Yard1_Text, MSGBOX_DEFAULT
	goto BB_Close
BB_Yard1_Repeat:
	msgbox BB_AlreadyExplored, MSGBOX_DEFAULT
	goto BB_Close
BB_Yard1_Text:
	.string "Your partner breaks the rubble\n"
	.string "and clears a path. Your bond\p"
	.string "grew.$"

BB_Yard2::
	lockall
	setvar VAR_0x8004, 2
	specialvar VAR_RESULT, BondboundFieldAction
	compare VAR_RESULT, 0
	goto_if_eq BB_FieldDenied
	compare VAR_RESULT, 2
	goto_if_eq BB_Yard2_Repeat
	msgbox BB_Yard2_Text, MSGBOX_DEFAULT
	goto BB_Close
BB_Yard2_Repeat:
	msgbox BB_AlreadyExplored, MSGBOX_DEFAULT
	goto BB_Close
BB_Yard2_Text:
	.string "Your partner reveals the\n"
	.string "passage through the veil. Your\p"
	.string "bond grew.$"

BB_Yard3::
	lockall
	setvar VAR_0x8004, 3
	specialvar VAR_RESULT, BondboundFieldAction
	compare VAR_RESULT, 0
	goto_if_eq BB_FieldDenied
	compare VAR_RESULT, 2
	goto_if_eq BB_Yard3_Repeat
	msgbox BB_Yard3_Text, MSGBOX_DEFAULT
	goto BB_Close
BB_Yard3_Repeat:
	msgbox BB_AlreadyExplored, MSGBOX_DEFAULT
	goto BB_Close
BB_Yard3_Text:
	.string "Your partner carries you\n"
	.string "safely across the current.\p"
	.string "Your bond grew.$"

BB_Yard4::
	lockall
	setvar VAR_0x8004, 4
	specialvar VAR_RESULT, BondboundFieldAction
	compare VAR_RESULT, 0
	goto_if_eq BB_FieldDenied
	compare VAR_RESULT, 2
	goto_if_eq BB_Yard4_Repeat
	msgbox BB_Yard4_Text, MSGBOX_DEFAULT
	goto BB_Close
BB_Yard4_Repeat:
	msgbox BB_AlreadyExplored, MSGBOX_DEFAULT
	goto BB_Close
BB_Yard4_Text:
	.string "Your partner powers the\n"
	.string "circuit. The lift rises. Your\p"
	.string "bond grew.$"

BB_Yard5::
	lockall
	setvar VAR_0x8004, 5
	specialvar VAR_RESULT, BondboundFieldAction
	compare VAR_RESULT, 0
	goto_if_eq BB_FieldDenied
	compare VAR_RESULT, 2
	goto_if_eq BB_Yard5_Repeat
	msgbox BB_Yard5_Text, MSGBOX_DEFAULT
	goto BB_Close
BB_Yard5_Repeat:
	msgbox BB_AlreadyExplored, MSGBOX_DEFAULT
	goto BB_Close
BB_Yard5_Text:
	.string "Your partner melts the seal\n"
	.string "and opens the tunnel. Your\p"
	.string "bond grew.$"

BB_AlreadyExplored:
	.string "You have already explored this\n"
	.string "spot with your partner.$"
