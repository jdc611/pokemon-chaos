CeladonCity_PokemonCenter_1F_Frlg_MapScripts::
	map_script MAP_SCRIPT_ON_TRANSITION, CeladonCity_PokemonCenter_1F_OnTransition
	map_script MAP_SCRIPT_ON_RESUME, CableClub_OnResume
	.byte 0

CeladonCity_PokemonCenter_1F_OnTransition::
	setrespawn HEAL_LOCATION_CELADON_CITY
	end

CeladonCity_PokemonCenter_1F_EventScript_Nurse::
	lock
	faceplayer
	call EventScript_PkmnCenterNurse_Frlg
	release
	end

CeladonCity_PokemonCenter_1F_EventScript_Gentleman::
	msgbox CeladonCity_PokemonCenter_1F_Text_PokeFluteAwakensSleepingMons, MSGBOX_NPC
	end

CeladonCity_PokemonCenter_1F_EventScript_CooltrainerF::
	msgbox CeladonCity_PokemonCenter_1F_Text_RodeHereFromFuchsia, MSGBOX_NPC
	end

CeladonCity_PokemonCenter_1F_EventScript_Youngster::
	msgbox CeladonCity_PokemonCenter_1F_Text_GoToCyclingRoadIfIHadBike, MSGBOX_NPC
	end

CeladonCity_PokemonCenter_1F_Text_PokeFluteAwakensSleepingMons::
	.string "A POKé FLUTE awakens sleeping\n"
	.string "POKéMON. You know that.\p"
	.string "It does so with a sound that only\n"
	.string "they can hear.$"

CeladonCity_PokemonCenter_1F_Text_RodeHereFromFuchsia::
	.string "I rode here from FUCHSIA.\p"
	.string "It's an uphill ride on CYCLING\n"
	.string "ROAD, so I'm exhausted.$"

CeladonCity_PokemonCenter_1F_Text_GoToCyclingRoadIfIHadBike::
	.string "If I had a BIKE, I would go to\n"
	.string "CYCLING ROAD!$"


@ New Fusion terminal. Uses the existing party picker and confirms irreversible consumption.
EventScript_FusionMachine::
	lockall
	msgbox FusionMachine_TextIntro, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, FusionMachine_Cancel
	setvar VAR_0x8008, 2
	goto_if_unset FLAG_SYS_GAME_CLEAR, FusionMachine_SelectFirst
    special FusionMachineFiveAvailable
    goto_if_eq VAR_RESULT, FALSE, FusionMachine_NormalChoice
    msgbox FusionMachine_TextFive, MSGBOX_YESNO
    goto_if_eq VAR_RESULT, YES, FusionMachine_FivePreview
FusionMachine_NormalChoice::
    msgbox FusionMachine_TextTriple, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, FusionMachine_SelectFirst
	setvar VAR_0x8008, 3
FusionMachine_SelectFirst::
	msgbox FusionMachine_TextFirst
	closemessage
	special ChoosePartyMon
	waitstate
	goto_if_eq VAR_0x8004, 0xFF, FusionMachine_Cancel
	copyvar VAR_0x8005, VAR_0x8004
	msgbox FusionMachine_TextSecond
	closemessage
	special ChoosePartyMon
	waitstate
	goto_if_eq VAR_0x8004, 0xFF, FusionMachine_Cancel
	copyvar VAR_0x8006, VAR_0x8004
	goto_if_eq VAR_0x8008, 2, FusionMachine_Preview
	msgbox FusionMachine_TextThird
	closemessage
	special ChoosePartyMon
	waitstate
	goto_if_eq VAR_0x8004, 0xFF, FusionMachine_Cancel
	copyvar VAR_0x8007, VAR_0x8004
    goto FusionMachine_Preview
FusionMachine_FivePreview::
    special FusionMachinePreviewFive
    goto FusionMachine_HandlePreview
FusionMachine_Preview::
    special FusionMachinePreview
FusionMachine_HandlePreview::
	goto_if_eq VAR_RESULT, 0, FusionMachine_Confirm
	goto_if_eq VAR_RESULT, 2, FusionMachine_Duplicate
	goto_if_eq VAR_RESULT, 3, FusionMachine_Eligibility
	goto_if_eq VAR_RESULT, 4, FusionMachine_NoRecipe
	goto_if_eq VAR_RESULT, 5, FusionMachine_Locked
	goto_if_eq VAR_RESULT, 8, FusionMachine_Items
	goto FusionMachine_Cancel
FusionMachine_Confirm::
	msgbox FusionMachine_TextConfirm, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, FusionMachine_Cancel
	closemessage
	special FusionMachineCommit
	goto_if_ne VAR_RESULT, 0, FusionMachine_Cancel
	msgbox FusionMachine_TextSuccess
	releaseall
	end
FusionMachine_Duplicate::
	msgbox FusionMachine_TextDuplicate
	releaseall
	end
FusionMachine_Eligibility::
	msgbox FusionMachine_TextEligibility
	releaseall
	end
FusionMachine_NoRecipe::
	msgbox FusionMachine_TextNoRecipe
	releaseall
	end
FusionMachine_Locked::
	msgbox FusionMachine_TextLocked
	releaseall
	end
FusionMachine_Items::
	msgbox FusionMachine_TextItems
	releaseall
	end
FusionMachine_Cancel::
	msgbox FusionMachine_TextCancel
	releaseall
	end

FusionMachine_TextIntro::
	.string "This terminal combines compatible\n"
	.string "partners into a new creature.\p"
	.string "Parents must be fully evolved,\n"
	.string "level 40 or higher, and have acted\l"
	.string "in 15 battles you won.\p"
	.string "The original parents are permanently\n"
	.string "consumed. Begin a fusion?$"
FusionMachine_TextTriple::
	.string "The Champion can attempt a rare\n"
	.string "three-parent fusion. Try that?$"
FusionMachine_TextFirst::
	.string "Select the first parent.$"
FusionMachine_TextSecond::
	.string "Select a different second parent.$"
FusionMachine_TextThird::
	.string "Select a different third parent.$"
FusionMachine_TextConfirm::
	.string "The result will be {STR_VAR_1}.\p"
	.string "The selected parents will be gone\n"
	.string "forever. Proceed with fusion?$"
FusionMachine_TextSuccess::
	.string "Fusion successful!\p"
	.string "{STR_VAR_1} joined your party.$"
FusionMachine_TextDuplicate::
	.string "Choose different individuals.$"
FusionMachine_TextEligibility::
	.string "A parent is not ready.\p"
	.string "Each must be healthy, fully evolved,\n"
	.string "level 40 or higher, and have acted\l"
	.string "in 15 battles you won.$"
FusionMachine_TextNoRecipe::
	.string "These partners do not have a\n"
	.string "compatible fusion recipe.$"
FusionMachine_TextLocked::
	.string "Legendary fusion is available only\n"
	.string "after defeating the Champion.$"
FusionMachine_TextItems::
	.string "Take the parents' held items\n"
	.string "before starting a fusion.$"
FusionMachine_TextCancel::
	.string "Fusion canceled. Your party and\n"
	.string "partners are unchanged.$"


FusionMachine_TextFive::
    .string "Five guardian signals detected!\p"
    .string "All five will be consumed if you\n"
    .string "confirm the legendary fusion.\p"
    .string "Attempt the five-part convergence?$"
