BondboundVeilRoom_MapScripts::
	.byte 0

BB_SideBack2::
	lockall
	warpsilent MAP_BONDBOUND_ARCHIVE, 7, 16
	waitstate
	releaseall
	end

BB_Cache2::
	lockall
	setvar VAR_0x8004, 8
	specialvar VAR_RESULT, BondboundFieldAction
	compare VAR_RESULT, 0
	goto_if_eq BB_FieldDenied
	compare VAR_RESULT, 2
	goto_if_eq BB_Cache2_Repeat
	msgbox BB_Cache2_Text, MSGBOX_DEFAULT
	goto BB_Close
BB_Cache2_Repeat:
	msgbox BB_AlreadyExplored, MSGBOX_DEFAULT
	goto BB_Close
BB_Cache2_Text:
	.string "You recovered a Focus Lens.\n"
	.string "Your bond grew. Equip the\p"
	.string "accessory at any field\n"
	.string "station.$"

BB_CacheLore2::
	lockall
	msgbox BB_CacheLore2_Text, MSGBOX_DEFAULT
	releaseall
	end
BB_CacheLore2_Text:
	.string "Veil Room. Only a partner with\n"
	.string "the right field ability can\p"
	.string "reach this place.$"

