BondboundStoneCache_MapScripts::
	.byte 0

BB_SideBack1::
	lockall
	warpsilent MAP_BONDBOUND_ASHLINE, 17, 14
	waitstate
	releaseall
	end

BB_Cache1::
	lockall
	setvar VAR_0x8004, 7
	specialvar VAR_RESULT, BondboundFieldAction
	compare VAR_RESULT, 0
	goto_if_eq BB_FieldDenied
	compare VAR_RESULT, 2
	goto_if_eq BB_Cache1_Repeat
	msgbox BB_Cache1_Text, MSGBOX_DEFAULT
	goto BB_Close
BB_Cache1_Repeat:
	msgbox BB_AlreadyExplored, MSGBOX_DEFAULT
	goto BB_Close
BB_Cache1_Text:
	.string "You recovered a Stance Band.\n"
	.string "Your bond grew. Equip the\p"
	.string "accessory at any field\n"
	.string "station.$"

BB_CacheLore1::
	lockall
	msgbox BB_CacheLore1_Text, MSGBOX_DEFAULT
	releaseall
	end
BB_CacheLore1_Text:
	.string "Stone Cache. Only a partner\n"
	.string "with the right field ability\p"
	.string "can reach this place.$"

