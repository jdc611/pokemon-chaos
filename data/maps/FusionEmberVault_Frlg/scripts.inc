FusionEmberVault_Frlg_MapScripts::
	map_script MAP_SCRIPT_ON_TRANSITION, FusionChamber_EmberVault_Transition
	.byte 0

FusionChamber_EmberVault_Transition::
	goto_if_set FLAG_FOUGHT_MOLTRES, FusionChamber_EmberVault_Captured
	clearflag FLAG_HIDE_MOLTRES
	end
FusionChamber_EmberVault_Captured::
	setflag FLAG_HIDE_MOLTRES
	end

FusionExit_EmberVault::
	lock
	msgbox FusionExit_EmberVault_Text, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, FusionExit_EmberVault_Stay
	warp MAP_MT_EMBER_SUMMIT, 9, 15
	waitstate
FusionExit_EmberVault_Stay::
	release
	end
FusionExit_EmberVault_Text::
	.string "Return to the surface passage?$"

FusionLore_EmberVault::
	msgbox FusionLore_EmberVault_Text, MSGBOX_NPC
	end
FusionLore_EmberVault_Text::
	.string "The guardian is farther inside.\p"
	.string "Return to the statue near the\n"
	.string "entrance whenever you wish.$"
