
NoctharStory_Relic::
	goto_if_set FLAG_NOCTHAR_RELIC, NoctharStory_Done
	msgbox NoctharStory_Stone
	giveitem ITEM_NOCTHARITE, 1
	goto_if_ne VAR_RESULT, TRUE, NoctharStory_Done
	setflag FLAG_NOCTHAR_RELIC
NoctharStory_Done::
	return

NoctharStory_Intro::
	.string "OAK: This cub was found after a\n"
	.string "strange moonlit storm.\p"
	.string "It refused every trainer who came\n"
	.string "near the lab. Until you.\p"
	.string "That crescent just lit up!\n"
	.string "It seems to have chosen you.\p"
	.string "When you've earned four badges,\n"
	.string "come back. I have a hunch.$"

NoctharStory_Stone::
	.string "OAK: I've studied the crystal that\n"
	.string "was found beside your cub.\p"
	.string "It reacts to Nocthar's thoughts,\n"
	.string "not simply its strength.\p"
	.string "It can shed its dark coat and\n"
	.string "move like silver lightning.\p"
	.string "Take this relic. Its power belongs\n"
	.string "to the two of you.$"
