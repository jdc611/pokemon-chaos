@ Shared portable Fusion Dex and lab terminal.
EventScript_FusionDex::
	lockall
	specialvar VAR_RESULT, IsIronmonRun
	goto_if_eq VAR_RESULT, TRUE, FusionDexRestricted
	special FusionDexSummary
	msgbox FusionDexSummaryText
FusionDexBrowse::
	special FusionDexMenu
	goto_if_eq VAR_RESULT, 127, FusionDexExit
	special FusionDexDetail
	goto_if_eq VAR_RESULT, 2, FusionDexTwoParents
	goto_if_eq VAR_RESULT, 3, FusionDexThreeParents
	goto FusionDexExit
FusionDexTwoParents::
	msgbox FusionDexTwoParentsText
	goto FusionDexBrowse
FusionDexThreeParents::
	msgbox FusionDexThreeParentsText
	goto FusionDexBrowse
FusionDexRestricted::
	msgbox FusionDexRestrictedText
FusionDexExit::
	releaseall
	end

FusionDexSummaryText::
	.string "FUSION DEX\n"
	.string "Recipes discovered: {STR_VAR_1}/{STR_VAR_3}\p"
	.string "Fusions registered: {STR_VAR_2}/{STR_VAR_3}\p"
	.string "Catch or evolve partners to reveal\n"
	.string "each recipe. Create it to reveal\l"
	.string "the resulting species.$"
FusionDexTwoParentsText::
	.string "Parent 1: {STR_VAR_1}\n"
	.string "Parent 2: {STR_VAR_2}\p"
	.string "Use separate, fully evolved mons.\n"
	.string "Each needs Lv.40 and 15 active wins.$"
FusionDexThreeParentsText::
	.string "Parent 1: {STR_VAR_1}\n"
	.string "Parent 2: {STR_VAR_2}\p"
	.string "Parent 3: {STR_VAR_3}\p"
	.string "Three-part fusions unlock after\n"
	.string "the first League victory.\p"
	.string "Each needs Lv.40 and 15 active wins.$"
FusionDexRestrictedText::
	.string "Fusion research is unavailable\n"
	.string "in this challenge run.$"
