BondboundMagnetVault_MapScripts::
	.byte 0

BB_SideBack0::
	lockall
	warpsilent MAP_BONDBOUND_ARCHIVE, 17, 14
	waitstate
	releaseall
	end

BB_Cache0::
	lockall
	setvar VAR_0x8004, 6
	specialvar VAR_RESULT, BondboundFieldAction
	compare VAR_RESULT, 0
	goto_if_eq BB_FieldDenied
	compare VAR_RESULT, 2
	goto_if_eq BB_Cache0_Repeat
	msgbox BB_Cache0_Text, MSGBOX_DEFAULT
	goto BB_Close
BB_Cache0_Repeat:
	msgbox BB_AlreadyExplored, MSGBOX_DEFAULT
	goto BB_Close
BB_Cache0_Text:
	.string "You recovered a Guard Clasp.\n"
	.string "Your bond grew. Equip the\p"
	.string "accessory at any field\n"
	.string "station.$"

BB_CacheLore0::
	lockall
	msgbox BB_CacheLore0_Text, MSGBOX_DEFAULT
	releaseall
	end
BB_CacheLore0_Text:
	.string "Magnet Vault. Only a partner\n"
	.string "with the right field ability\p"
	.string "can reach this place.$"

