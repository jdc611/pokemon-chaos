FusionTemporalRuins_Frlg_MapScripts::
	map_script MAP_SCRIPT_ON_TRANSITION, FusionChamber_TemporalRuins_Transition
	.byte 0

FusionChamber_TemporalRuins_Transition::
	goto_if_set FLAG_FOUGHT_MEWTWO, FusionChamber_TemporalRuins_Captured
	clearflag FLAG_HIDE_MEWTWO
	end
FusionChamber_TemporalRuins_Captured::
	setflag FLAG_HIDE_MEWTWO
	end

FusionExit_TemporalRuins::
	lock
	msgbox FusionExit_TemporalRuins_Text, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, FusionExit_TemporalRuins_Stay
	warp MAP_CERULEAN_CAVE_B1F, 7, 13
	waitstate
FusionExit_TemporalRuins_Stay::
	release
	end
FusionExit_TemporalRuins_Text::
	.string "Return to the surface passage?$"

FusionLore_TemporalRuins::
	msgbox FusionLore_TemporalRuins_Text, MSGBOX_NPC
	end
FusionLore_TemporalRuins_Text::
	.string "The guardian is farther inside.\p"
	.string "Return to the statue near the\n"
	.string "entrance whenever you wish.$"
