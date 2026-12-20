@ BEGIN ditto:import_crystal_events (generated, do not edit by hand)
@ Crystal's events for Route34, translated by tools/ditto/import_crystal_events.py.
@ Crystal map callback not ported: MAPCALLBACK_OBJECTS, Route34EggCheckCallback

Route34_MapScripts::
	.byte 0

@ Project Ditto placeholder: needs hand script (trainer (phase 2); Crystal TrainerCamperTodd1)
Route34_TrainerCamperTodd1::
	msgbox Route34_CamperTodd1SeenText_Placeholder, MSGBOX_NPC
	end

@ Project Ditto placeholder: needs hand script (trainer (phase 2); Crystal TrainerYoungsterSamuel)
Route34_TrainerYoungsterSamuel::
	msgbox Route34_YoungsterSamuelSeenText_Placeholder, MSGBOX_NPC
	end

@ Project Ditto placeholder: needs hand script (trainer (phase 2); Crystal TrainerYoungsterIan)
Route34_TrainerYoungsterIan::
	msgbox Route34_YoungsterIanSeenText_Placeholder, MSGBOX_NPC
	end

@ Project Ditto placeholder: needs hand script (trainer (phase 2); Crystal TrainerPicnickerGina1)
Route34_TrainerPicnickerGina1::
	msgbox Route34_PicnickerGina1SeenText_Placeholder, MSGBOX_NPC
	end

@ Project Ditto placeholder: needs hand script (static encounter: startbattle; Crystal OfficerKeithScript)
Route34_OfficerKeithScript::
	msgbox Route34_OfficerKeithSeenText_Placeholder, MSGBOX_NPC
	end

@ Project Ditto placeholder: needs hand script (trainer (phase 2); Crystal TrainerPokefanmBrandon)
Route34_TrainerPokefanmBrandon::
	msgbox Route34_PokefanmBrandonSeenText_Placeholder, MSGBOX_NPC
	end

@ Project Ditto placeholder: needs hand script (Crystal special: special DayCareManOutside; Crystal DayCareManScript_Outside)
Route34_DayCareManScript_Outside::
	end

@ Project Ditto placeholder: needs hand script (Crystal special: special DayCareMon1; Crystal DayCareMon1Script)
Route34_DayCareMon1Script::
	end

@ Project Ditto placeholder: needs hand script (Crystal special: special DayCareMon2; Crystal DayCareMon2Script)
Route34_DayCareMon2Script::
	end

@ Project Ditto placeholder: needs hand script (trainer (phase 2); Crystal TrainerCooltrainerfIrene)
Route34_TrainerCooltrainerfIrene::
	msgbox Route34_CooltrainerfIreneSeenText_Placeholder, MSGBOX_NPC
	end

@ Project Ditto placeholder: needs hand script (trainer (phase 2); Crystal TrainerCooltrainerfJenn)
Route34_TrainerCooltrainerfJenn::
	msgbox Route34_CooltrainerfJennSeenText_Placeholder, MSGBOX_NPC
	end

@ Project Ditto placeholder: needs hand script (trainer (phase 2); Crystal TrainerCooltrainerfKate)
Route34_TrainerCooltrainerfKate::
	msgbox Route34_CooltrainerfKateSeenText_Placeholder, MSGBOX_NPC
	end

Route34_Nugget::
	finditem ITEM_NUGGET
	end

Route34_Sign::
	msgbox Route34_SignText, MSGBOX_SIGN
	end

Route34_TrainerTips::
	msgbox Route34_TrainerTipsText, MSGBOX_SIGN
	end

Route34_DayCareSign::
	msgbox Route34_DayCareSignText, MSGBOX_SIGN
	end

Route34_CamperTodd1SeenText_Placeholder:
	.string "I'm confident in my ability to raise\n"
	.string "POKéMON.$"

Route34_YoungsterSamuelSeenText_Placeholder:
	.string "This is where I do my training!$"

Route34_YoungsterIanSeenText_Placeholder:
	.string "I'm the best in my class at POKéMON.$"

Route34_PicnickerGina1SeenText_Placeholder:
	.string "Are you a trainer?$"

Route34_OfficerKeithSeenText_Placeholder:
	.string "Who goes there? What are you up to?$"

Route34_PokefanmBrandonSeenText_Placeholder:
	.string "I just got my POKéMON back from\n"
	.string "DAY-CARE.$"

Route34_CooltrainerfIreneSeenText_Placeholder:
	.string "IRENE: Kyaaah! Someone found us!$"

Route34_CooltrainerfJennSeenText_Placeholder:
	.string "JENN: You can't beat IRENE and go\n"
	.string "unpunished!$"

Route34_CooltrainerfKateSeenText_Placeholder:
	.string "KATE: You sure were mean to my little\n"
	.string "sisters!$"

Route34_SignText:
	.string "ROUTE 34\p"
	.string "GOLDENROD CITY -AZALEA TOWN\p"
	.string "ILEX FOREST SOMEWHERE BETWEEN$"

Route34_TrainerTipsText:
	.string "TRAINER TIPS\p"
	.string "BERRY trees grow new BERRIES every\n"
	.string "day.\p"
	.string "Make a note of which trees bear which\n"
	.string "BERRIES.$"

Route34_DayCareSignText:
	.string "DAY-CARE\p"
	.string "LET US RAISE YOUR POKéMON FOR YOU!$"
@ END ditto:import_crystal_events
