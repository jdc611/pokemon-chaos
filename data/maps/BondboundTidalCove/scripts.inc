BondboundTidalCove_MapScripts::
	.byte 0

BB_SideBack3::
	lockall
	warpsilent MAP_BONDBOUND_TIDEBRIDGE, 17, 14
	waitstate
	releaseall
	end

BB_Cache3::
	lockall
	setvar VAR_0x8004, 9
	specialvar VAR_RESULT, BondboundFieldAction
	compare VAR_RESULT, 0
	goto_if_eq BB_FieldDenied
	compare VAR_RESULT, 2
	goto_if_eq BB_Cache3_Repeat
	msgbox BB_Cache3_Text, MSGBOX_DEFAULT
	goto BB_Close
BB_Cache3_Repeat:
	msgbox BB_AlreadyExplored, MSGBOX_DEFAULT
	goto BB_Close
BB_Cache3_Text:
	.string "You recovered a Guard Clasp.\n"
	.string "Your bond grew. Equip the\p"
	.string "accessory at any field\n"
	.string "station.$"

BB_CacheLore3::
	lockall
	msgbox BB_CacheLore3_Text, MSGBOX_DEFAULT
	releaseall
	end
BB_CacheLore3_Text:
	.string "Tidal Cove. Only a partner\n"
	.string "with the right field ability\p"
	.string "can reach this place.$"

