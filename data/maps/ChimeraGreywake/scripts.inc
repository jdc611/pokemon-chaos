ChimeraGreywake_MapScripts::
	.byte 0

Chimera_Voss::
	lockall
	msgbox Chimera_Text_Voss, MSGBOX_DEFAULT
	releaseall
	end

Chimera_Morfex::
Chimera_Ursarok::
Chimera_Solraith::
Chimera_Trial::
Chimera_Nia::
	lockall
	special BondboundOpenRelay
	waitstate
	releaseall
	end

Chimera_Text_Voss:
	.string "VOSS: Welcome to Greywake.\p"
	.string "One bond. One partner.\n"
	.string "Choose each other, not a team.\p"
	.string "Visit any relay console to bond,\n"
	.string "train, or begin your trial.\p"
	.string "Save at Greywake after each relay.$"
