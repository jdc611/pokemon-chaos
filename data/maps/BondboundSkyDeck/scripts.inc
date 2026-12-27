BondboundSkyDeck_MapScripts::
	.byte 0

BB_SideBack4::
	lockall
	warpsilent MAP_BONDBOUND_STORMREACH, 17, 14
	waitstate
	releaseall
	end

BB_Cache4::
	lockall
	setvar VAR_0x8004, 10
	specialvar VAR_RESULT, BondboundFieldAction
	compare VAR_RESULT, 0
	goto_if_eq BB_FieldDenied
	compare VAR_RESULT, 2
	goto_if_eq BB_Cache4_Repeat
	msgbox BB_Cache4_Text, MSGBOX_DEFAULT
	goto BB_Close
BB_Cache4_Repeat:
	msgbox BB_AlreadyExplored, MSGBOX_DEFAULT
	goto BB_Close
BB_Cache4_Text:
	.string "You recovered a Momentum\n"
	.string "Charm. Your bond grew. Equip\p"
	.string "the accessory at any field\n"
	.string "station.$"

BB_CacheLore4::
	lockall
	msgbox BB_CacheLore4_Text, MSGBOX_DEFAULT
	releaseall
	end
BB_CacheLore4_Text:
	.string "Sky Deck. Only a partner with\n"
	.string "the right field ability can\p"
	.string "reach this place.$"

