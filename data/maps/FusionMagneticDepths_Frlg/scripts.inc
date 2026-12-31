FusionMagneticDepths_Frlg_MapScripts::
	map_script MAP_SCRIPT_ON_TRANSITION, FusionChamber_MagneticDepths_Transition
	.byte 0

FusionChamber_MagneticDepths_Transition::
	goto_if_set FLAG_FOUGHT_ZAPDOS, FusionChamber_MagneticDepths_Captured
	clearflag FLAG_HIDE_ZAPDOS
	end
FusionChamber_MagneticDepths_Captured::
	setflag FLAG_HIDE_ZAPDOS
	end

FusionExit_MagneticDepths::
	lock
	msgbox FusionExit_MagneticDepths_Text, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, FusionExit_MagneticDepths_Stay
	warp MAP_POWER_PLANT, 5, 12
	waitstate
FusionExit_MagneticDepths_Stay::
	release
	end
FusionExit_MagneticDepths_Text::
	.string "Return to the surface passage?$"

FusionLore_MagneticDepths::
	msgbox FusionLore_MagneticDepths_Text, MSGBOX_NPC
	end
FusionLore_MagneticDepths_Text::
	.string "The guardian is farther inside.\p"
	.string "Return to the statue near the\n"
	.string "entrance whenever you wish.$"
