FusionAbyssalGrotto_Frlg_MapScripts::
	map_script MAP_SCRIPT_ON_TRANSITION, FusionChamber_AbyssalGrotto_Transition
	.byte 0

FusionChamber_AbyssalGrotto_Transition::
	goto_if_set FLAG_FOUGHT_ARTICUNO, FusionChamber_AbyssalGrotto_Captured
	clearflag FLAG_HIDE_ARTICUNO
	end
FusionChamber_AbyssalGrotto_Captured::
	setflag FLAG_HIDE_ARTICUNO
	end

FusionExit_AbyssalGrotto::
	lock
	msgbox FusionExit_AbyssalGrotto_Text, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, FusionExit_AbyssalGrotto_Stay
	warp MAP_SEAFOAM_ISLANDS_B4F, 15, 9
	waitstate
FusionExit_AbyssalGrotto_Stay::
	release
	end
FusionExit_AbyssalGrotto_Text::
	.string "Return to the surface passage?$"

FusionLore_AbyssalGrotto::
	msgbox FusionLore_AbyssalGrotto_Text, MSGBOX_NPC
	end
FusionLore_AbyssalGrotto_Text::
	.string "The guardian is farther inside.\p"
	.string "Return to the statue near the\n"
	.string "entrance whenever you wish.$"
