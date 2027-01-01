@ Shared portable Fusion Dex and lab terminal.
EventScript_FusionDex::
	lockall
	specialvar VAR_RESULT, IsIronmonRun
	goto_if_eq VAR_RESULT, TRUE, FusionDexRestricted
	special FusionDexSummary
	msgbox FusionDexSummaryText
FusionDexBrowse::
	special FusionDexMenu
	waitstate
	goto_if_eq VAR_RESULT, 127, FusionDexExit
	special FusionDexDetail
	goto_if_eq VAR_RESULT, 2, FusionDexTwoParents
	goto_if_eq VAR_RESULT, 3, FusionDexThreeParents
	goto_if_eq VAR_RESULT, 5, FusionDexFiveParents
	goto FusionDexExit
FusionDexTwoParents::
	msgbox FusionDexTwoParentsText
	goto FusionDexBrowse
FusionDexThreeParents::
	msgbox FusionDexThreeParentsText
	goto FusionDexBrowse
FusionDexFiveParents::
    msgbox FusionDexFiveFirstText
    special FusionDexDetailFive
    msgbox FusionDexFiveSecondText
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
	.string "each recipe. ! means evolve. Create\l"
	.string "it to reveal the resulting species.$"
FusionDexTwoParentsText::
	.string "Parent 1: {STR_VAR_1}\n"
	.string "Parent 2: {STR_VAR_2}\p"
	.string "Result: {STR_VAR_3}\p"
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

@ Called by a locked NPC talk interaction. No recipe ownership is written.
FusionDexOverworldHint::
	special FusionDexHint
	goto_if_eq VAR_RESULT, 1, FusionDexHintPair
	goto_if_eq VAR_RESULT, 2, FusionDexHintPartial
	goto_if_eq VAR_RESULT, 3, FusionDexHintTriple
	goto_if_eq VAR_RESULT, 4, FusionDexHintTriplePartial
	goto_if_eq VAR_RESULT, 5, FusionDexHintFive
	goto_if_eq VAR_RESULT, 6, FusionDexHintFivePartial
	return
FusionDexHintPair::
	msgbox FusionDexHintPairText
	return
FusionDexHintPartial::
	msgbox FusionDexHintPartialText
	return
FusionDexHintTriple::
	msgbox FusionDexHintTripleText
	return
FusionDexHintTriplePartial::
	msgbox FusionDexHintTriplePartialText
	return
FusionDexHintPairText::
	.string "A rumor from the fusion registry:\n"
	.string "Entry {STR_VAR_1} may link a {STR_VAR_2}\l"
	.string "type with a {STR_VAR_3} type.$"
FusionDexHintPartialText::
	.string "I heard about entry {STR_VAR_1}...\p"
	.string "Your {STR_VAR_2} might resonate\n"
	.string "with a {STR_VAR_3}-type partner.$"
FusionDexHintTripleText::
	.string "Entry {STR_VAR_1} is strange.\p"
	.string "Three partners are needed. Two\n"
	.string "are {STR_VAR_2} and {STR_VAR_3} types.$"
FusionDexHintTriplePartialText::
	.string "Entry {STR_VAR_1} involves three mons.\p"
	.string "Your {STR_VAR_2} may bond with a\n"
	.string "{STR_VAR_3}-type. Keep investigating!$"

FusionDexFiveFirstText::
    .string "Parent 1: {STR_VAR_1}\n"
    .string "Parent 2: {STR_VAR_2}\p"
    .string "Parent 3: {STR_VAR_3}$"
FusionDexFiveSecondText::
    .string "Parent 4: {STR_VAR_1}\n"
    .string "Parent 5: {STR_VAR_2}\p"
    .string "All five must be in your party.\n"
    .string "Lv.40, 15 active wins, and Champion.$"
FusionDexHintFive::
    msgbox FusionDexHintFiveText
    return
FusionDexHintFivePartial::
    msgbox FusionDexHintFivePartialText
    return
FusionDexHintFiveText::
    .string "Entry {STR_VAR_1} has five signals.\p"
    .string "Two are {STR_VAR_2} and {STR_VAR_3} types.\n"
    .string "Their bond is a rare one.$"
FusionDexHintFivePartialText::
    .string "Entry {STR_VAR_1} links five guardians.\p"
    .string "Your {STR_VAR_2} may resonate with\n"
    .string "a {STR_VAR_3}-type partner.$"
