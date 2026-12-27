BondboundEmberHollow_MapScripts::
	.byte 0

BB_SideBack5::
	lockall
	warpsilent MAP_BONDBOUND_REDGLASS, 17, 14
	waitstate
	releaseall
	end

BB_Cache5::
	lockall
	setvar VAR_0x8004, 11
	specialvar VAR_RESULT, BondboundFieldAction
	compare VAR_RESULT, 0
	goto_if_eq BB_FieldDenied
	compare VAR_RESULT, 2
	goto_if_eq BB_Cache5_Repeat
	msgbox BB_Cache5_Text, MSGBOX_DEFAULT
	goto BB_Close
BB_Cache5_Repeat:
	msgbox BB_AlreadyExplored, MSGBOX_DEFAULT
	goto BB_Close
BB_Cache5_Text:
	.string "You recovered a Stance Band.\n"
	.string "Your bond grew. Equip the\p"
	.string "accessory at any field\n"
	.string "station.$"

BB_CacheLore5::
	lockall
	msgbox BB_CacheLore5_Text, MSGBOX_DEFAULT
	releaseall
	end
BB_CacheLore5_Text:
	.string "Ember Hollow. Only a partner\n"
	.string "with the right field ability\p"
	.string "can reach this place.$"

