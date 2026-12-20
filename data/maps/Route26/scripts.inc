@ BEGIN ditto:import_crystal_events (generated, do not edit by hand)
@ Crystal's events for Route26, translated by tools/ditto/import_crystal_events.py.

Route26_MapScripts::
	.byte 0

@ Project Ditto placeholder: needs hand script (trainer (phase 2); Crystal TrainerCooltrainermJake)
Route26_TrainerCooltrainermJake::
	msgbox Route26_CooltrainermJakeSeenText_Placeholder, MSGBOX_NPC
	end

@ Project Ditto placeholder: needs hand script (trainer (phase 2); Crystal TrainerCooltrainermGaven3)
Route26_TrainerCooltrainermGaven3::
	msgbox Route26_CooltrainermGaven3SeenText_Placeholder, MSGBOX_NPC
	end

@ Project Ditto placeholder: needs hand script (trainer (phase 2); Crystal TrainerCooltrainerfJoyce)
Route26_TrainerCooltrainerfJoyce::
	msgbox Route26_CooltrainerfJoyceSeenText_Placeholder, MSGBOX_NPC
	end

@ Project Ditto placeholder: needs hand script (trainer (phase 2); Crystal TrainerCooltrainerfBeth1)
Route26_TrainerCooltrainerfBeth1::
	msgbox Route26_CooltrainerfBeth1SeenText_Placeholder, MSGBOX_NPC
	end

@ Project Ditto placeholder: needs hand script (trainer (phase 2); Crystal TrainerPsychicRichard)
Route26_TrainerPsychicRichard::
	msgbox Route26_PsychicRichardSeenText_Placeholder, MSGBOX_NPC
	end

@ Project Ditto placeholder: needs hand script (trainer (phase 2); Crystal TrainerFisherScott)
Route26_TrainerFisherScott::
	msgbox Route26_FisherScottSeenText_Placeholder, MSGBOX_NPC
	end

@ Project Ditto placeholder: needs hand script (fruit tree: fruittree FRUITTREE_ROUTE_26; Crystal Route26FruitTree)
Route26_FruitTree::
	end

Route26_MaxElixer::
	finditem ITEM_MAX_ELIXIR
	end

Route26_Sign::
	msgbox Route26_SignText, MSGBOX_SIGN
	end

Route26_CooltrainermJakeSeenText_Placeholder:
	.string "I'm making my final preparations for the\n"
	.string "POKéMON LEAGUE.$"

Route26_CooltrainermGaven3SeenText_Placeholder:
	.string "By experiencing tough battles, you gain\n"
	.string "power.$"

Route26_CooltrainerfJoyceSeenText_Placeholder:
	.string "Since you've come this far, you must be\n"
	.string "good.$"

Route26_CooltrainerfBeth1SeenText_Placeholder:
	.string "I lost to a trainer named ???.$"

Route26_PsychicRichardSeenText_Placeholder:
	.string "Wow, look at all those BADGES! I'm\n"
	.string "impressed.$"

Route26_FisherScottSeenText_Placeholder:
	.string "I'm feeling great today!$"

Route26_SignText:
	.string "ROUTE 26 POKéMON LEAGUE RECEPTION\n"
	.string "GATE$"
@ END ditto:import_crystal_events
