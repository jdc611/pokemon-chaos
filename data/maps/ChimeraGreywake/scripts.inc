ChimeraGreywake_MapScripts::
	.byte 0

Chimera_Voss::
	lockall
	compare VAR_CHIMERA_STORY, 2
	goto_if_eq Chimera_VossAfter
	compare VAR_CHIMERA_STORY, 1
	goto_if_eq Chimera_VossBound
	msgbox Chimera_Text_Voss, MSGBOX_DEFAULT
	releaseall
	end
Chimera_VossBound::
	msgbox Chimera_Text_Bound, MSGBOX_DEFAULT
	releaseall
	end
Chimera_VossAfter::
	msgbox Chimera_Text_After, MSGBOX_DEFAULT
	releaseall
	end

Chimera_Morfex::
	lockall
	compare VAR_CHIMERA_STORY, 0
	goto_if_ne Chimera_AlreadyBound
	msgbox Chimera_Text_Morfex, MSGBOX_YESNO
	compare VAR_RESULT, 1
	goto_if_ne Chimera_Close
	setvar VAR_0x8004, 0
	goto Chimera_Bind

Chimera_Ursarok::
	lockall
	compare VAR_CHIMERA_STORY, 0
	goto_if_ne Chimera_AlreadyBound
	msgbox Chimera_Text_Ursarok, MSGBOX_YESNO
	compare VAR_RESULT, 1
	goto_if_ne Chimera_Close
	setvar VAR_0x8004, 1
	goto Chimera_Bind

Chimera_Solraith::
	lockall
	compare VAR_CHIMERA_STORY, 0
	goto_if_ne Chimera_AlreadyBound
	msgbox Chimera_Text_Solraith, MSGBOX_YESNO
	compare VAR_RESULT, 1
	goto_if_ne Chimera_Close
	setvar VAR_0x8004, 2
	goto Chimera_Bind

Chimera_Bind::
	specialvar VAR_RESULT, ChimeraBindStarter
	compare VAR_RESULT, 1
	goto_if_ne Chimera_AlreadyBound
	msgbox Chimera_Text_Chosen, MSGBOX_DEFAULT
	goto Chimera_Close

Chimera_AlreadyBound::
	msgbox Chimera_Text_Already, MSGBOX_DEFAULT
	goto Chimera_Close

Chimera_Trial::
	lockall
	compare VAR_CHIMERA_STORY, 2
	goto_if_eq Chimera_VossAfter
	specialvar VAR_RESULT, ChimeraCanTrial
	compare VAR_RESULT, 1
	goto_if_ne Chimera_TrialLocked
	msgbox Chimera_Text_Trial, MSGBOX_YESNO
	compare VAR_RESULT, 1
	goto_if_ne Chimera_Close
	closemessage
	special ChimeraStartInitiationTrial
	waitstate
	compare VAR_CHIMERA_STORY, 2
	goto_if_eq Chimera_TrialWon
	msgbox Chimera_Text_Retry, MSGBOX_DEFAULT
	goto Chimera_Close
Chimera_TrialWon::
	msgbox Chimera_Text_Won, MSGBOX_DEFAULT
	goto Chimera_Close
Chimera_TrialLocked::
	msgbox Chimera_Text_TrialLocked, MSGBOX_DEFAULT
	goto Chimera_Close

Chimera_Nia::
	lockall
	compare VAR_CHIMERA_STORY, 2
	goto_if_eq Chimera_NiaAfter
	msgbox Chimera_Text_Nia, MSGBOX_DEFAULT
	goto Chimera_Close
Chimera_NiaAfter::
	msgbox Chimera_Text_NiaAfter, MSGBOX_DEFAULT
	goto Chimera_Close

Chimera_Close::
	releaseall
	end

Chimera_Text_Voss:
	.string "VOSS: Welcome to Greywake.\p"
	.string "A Warden stands beside one Ling.\n"
	.string "Not a collection. A partner.\p"
	.string "Three are waiting to meet you.\n"
	.string "Choose the one you trust.\p"
	.string "Then report to the trial console.$"
Chimera_Text_Bound:
	.string "VOSS: Your link is established.\p"
	.string "The trial console is southeast.\n"
	.string "Let's see how you work together.$"
Chimera_Text_After:
	.string "VOSS: You're a Warden now.\p"
	.string "Stay close. The eastern relay\n"
	.string "has been acting strangely.\p"
	.string "Dispatch is not open yet.$"
Chimera_Text_Morfex:
	.string "MORFEX: Heavy armor, patient\n"
	.string "defense and measured strikes.\p"
	.string "Bind with Morfex?$"
Chimera_Text_Ursarok:
	.string "URSAROK: A fierce, resilient\n"
	.string "fighter with raw physical power.\p"
	.string "Bind with Ursarok?$"
Chimera_Text_Solraith:
	.string "SOLRAITH: An elusive spirit\n"
	.string "with unusual special attacks.\p"
	.string "Bind with Solraith?$"
Chimera_Text_Chosen:
	.string "VOSS: A good choice.\p"
	.string "You don't outgrow your partner.\n"
	.string "You learn to grow together.\p"
	.string "Go to the trial console.$"
Chimera_Text_Already:
	.string "Your bond is permanent.\n"
	.string "One Warden. One Ling.$"
Chimera_Text_Trial:
	.string "VOSS: This relay projects a\n"
	.string "practice echo of your partner.\p"
	.string "Win a one-on-one trial.\n"
	.string "Ready to begin?$"
Chimera_Text_TrialLocked:
	.string "Bind with your Ling first.$"
Chimera_Text_Retry:
	.string "VOSS: It's all right.\n"
	.string "Your partner is recovered.\p"
	.string "Think about your next move.\n"
	.string "Try again when you're ready.$"
Chimera_Text_Won:
	.string "VOSS: Trial completed.\n"
	.string "Your Warden license is active.\p"
	.string "Something odd just came in from\n"
	.string "the eastern relay. Speak to Nia.$"
Chimera_Text_Nia:
	.string "NIA: I work on the relay network.\p"
	.string "People think Lings are weapons.\n"
	.string "They're missing the point.$"
Chimera_Text_NiaAfter:
	.string "NIA: A relay just sent a signal\n"
	.string "without a Warden attached.\p"
	.string "That shouldn't be possible.\n"
	.string "We'll find out why.$"
