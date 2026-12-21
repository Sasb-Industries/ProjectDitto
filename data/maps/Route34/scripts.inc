@ BEGIN ditto:import_crystal_events (generated, do not edit by hand)
@ Crystal's events for Route34, translated by tools/ditto/import_crystal_events.py.
@ Crystal map callback not ported: MAPCALLBACK_OBJECTS, Route34EggCheckCallback

Route34_MapScripts::
	.byte 0

Route34_TrainerCamperTodd1::
	trainerbattle_single TRAINER_JOHTO_CAMPER_TODD1, Route34_CamperTodd1SeenText, Route34_CamperTodd1BeatenText
	msgbox Route34_CamperTodd1AfterText, MSGBOX_AUTOCLOSE
	end

Route34_TrainerYoungsterSamuel::
	trainerbattle_single TRAINER_JOHTO_YOUNGSTER_SAMUEL, Route34_YoungsterSamuelSeenText, Route34_YoungsterSamuelBeatenText
	msgbox Route34_YoungsterSamuelAfterText, MSGBOX_AUTOCLOSE
	end

Route34_TrainerYoungsterIan::
	trainerbattle_single TRAINER_JOHTO_YOUNGSTER_IAN, Route34_YoungsterIanSeenText, Route34_YoungsterIanBeatenText
	msgbox Route34_YoungsterIanAfterText, MSGBOX_AUTOCLOSE
	end

Route34_TrainerPicnickerGina1::
	trainerbattle_single TRAINER_JOHTO_PICNICKER_GINA1, Route34_PicnickerGina1SeenText, Route34_PicnickerGina1BeatenText
	msgbox Route34_PicnickerGina1AfterText, MSGBOX_AUTOCLOSE
	end

@ Project Ditto placeholder: needs hand script (static encounter: startbattle; Crystal OfficerKeithScript)
Route34_OfficerKeithScript::
	msgbox Route34_OfficerKeithSeenText_Placeholder, MSGBOX_NPC
	end

Route34_TrainerPokefanmBrandon::
	trainerbattle_single TRAINER_JOHTO_POKEFANM_BRANDON, Route34_PokefanmBrandonSeenText, Route34_PokefanmBrandonBeatenText
	msgbox Route34_PokefanmBrandonAfterText, MSGBOX_AUTOCLOSE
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

Route34_TrainerCooltrainerfIrene::
	trainerbattle_single TRAINER_JOHTO_COOLTRAINERF_IRENE, Route34_CooltrainerfIreneSeenText, Route34_CooltrainerfIreneBeatenText
	msgbox Route34_CooltrainerfIreneAfterText1, MSGBOX_AUTOCLOSE
	end

Route34_TrainerCooltrainerfJenn::
	trainerbattle_single TRAINER_JOHTO_COOLTRAINERF_JENN, Route34_CooltrainerfJennSeenText, Route34_CooltrainerfJennBeatenText
	msgbox Route34_CooltrainerfJennAfterText1, MSGBOX_AUTOCLOSE
	end

Route34_TrainerCooltrainerfKate::
	trainerbattle_single TRAINER_JOHTO_COOLTRAINERF_KATE, Route34_CooltrainerfKateSeenText, Route34_CooltrainerfKateBeatenText
	msgbox Route34_CooltrainerfKateOfferSoftSandText, MSGBOX_AUTOCLOSE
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

Route34_CamperTodd1SeenText:
	.string "I'm confident in my ability to raise\n"
	.string "POKéMON.\p"
	.string "Want to see?$"

Route34_CamperTodd1BeatenText:
	.string "Did I screw up my training?$"

Route34_CamperTodd1AfterText:
	.string "Maybe I should take one to a DAY- CARE.\n"
	.string "Or maybe use some items…$"

Route34_YoungsterSamuelSeenText:
	.string "This is where I do my training!$"

Route34_YoungsterSamuelBeatenText:
	.string "Beaten by a passing stranger!$"

Route34_YoungsterSamuelAfterText:
	.string "I'm going to train even harder.\p"
	.string "After all, I'm trying to become a GYM\n"
	.string "LEADER.$"

Route34_YoungsterIanSeenText:
	.string "I'm the best in my class at POKéMON.$"

Route34_YoungsterIanBeatenText:
	.string "No! There are better trainers…$"

Route34_YoungsterIanAfterText:
	.string "I'm trying hard so I can be the star in\n"
	.string "my class.$"

Route34_PicnickerGina1SeenText:
	.string "Are you a trainer?\p"
	.string "Let's have a practice battle.$"

Route34_PicnickerGina1BeatenText:
	.string "Oh, no! I just can't win…$"

Route34_PicnickerGina1AfterText:
	.string "You're too strong to be a practice\n"
	.string "partner.$"

Route34_OfficerKeithSeenText_Placeholder:
	.string "Who goes there? What are you up to?$"

Route34_PokefanmBrandonSeenText:
	.string "I just got my POKéMON back from\n"
	.string "DAY-CARE.\p"
	.string "Let's see how much stronger it got!$"

Route34_PokefanmBrandonBeatenText:
	.string "Why does it end this way?$"

Route34_PokefanmBrandonAfterText:
	.string "My POKéMON knew moves I didn't know it\n"
	.string "had.\p"
	.string "That confounded me to no end!$"

Route34_CooltrainerfIreneSeenText:
	.string "IRENE: Kyaaah! Someone found us!$"

Route34_CooltrainerfIreneBeatenText:
	.string "IRENE: Ohhh! Too strong!$"

Route34_CooltrainerfIreneAfterText1:
	.string "IRENE: My sister KATE will get you for\n"
	.string "this!$"

Route34_CooltrainerfJennSeenText:
	.string "JENN: You can't beat IRENE and go\n"
	.string "unpunished!$"

Route34_CooltrainerfJennBeatenText:
	.string "JENN: So sorry, IRENE! Sis!$"

Route34_CooltrainerfJennAfterText1:
	.string "JENN: Don't get cocky! My sister KATE is\n"
	.string "tough!$"

Route34_CooltrainerfKateSeenText:
	.string "KATE: You sure were mean to my little\n"
	.string "sisters!$"

Route34_CooltrainerfKateBeatenText:
	.string "KATE: No! I can't believe I lost.$"

Route34_CooltrainerfKateOfferSoftSandText:
	.string "KATE: You're too strong. I didn't stand\n"
	.string "a chance.\p"
	.string "Here. You deserve this.$"

Route34_SignText:
	.string "ROUTE 34 GOLDENROD CITY - AZALEA TOWN\n"
	.string "ILEX FOREST SOMEWHERE BETWEEN$"

Route34_TrainerTipsText:
	.string "TRAINER TIPS BERRY trees grow new\n"
	.string "BERRIES every day.\p"
	.string "Make a note of which trees bear which\n"
	.string "BERRIES.$"

Route34_DayCareSignText:
	.string "DAY-CARE LET US RAISE YOUR POKéMON\n"
	.string "FOR YOU!$"
@ END ditto:import_crystal_events
