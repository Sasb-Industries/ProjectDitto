@ Hand-written (Project Ditto, Johto area 3): the Day-Care's front yard and Officer Keith.
@ Crystal's callback (Route34EggCheckCallback): the man stands out here only while an egg is waiting
@ (FLAG_PENDING_DAYCARE_EGG), and each Pokémon left in care is seen in the yard.
Route34_MapScripts::
	map_script MAP_SCRIPT_ON_TRANSITION, Route34_OnTransition
	.byte 0

Route34_OnTransition:
	setflag FLAG_JOHTO_HIDE_DAY_CARE_MAN_ON_ROUTE_34
	setflag FLAG_JOHTO_HIDE_DAY_CARE_MON_1
	setflag FLAG_JOHTO_HIDE_DAY_CARE_MON_2
	specialvar VAR_RESULT, GetDaycareState
	goto_if_eq VAR_RESULT, DAYCARE_NO_MONS, Route34_OnTransition_Done
	clearflag FLAG_JOHTO_HIDE_DAY_CARE_MON_1
	goto_if_ge VAR_RESULT, DAYCARE_TWO_MONS, Route34_OnTransition_TwoMons
	goto_if_eq VAR_RESULT, DAYCARE_EGG_WAITING, Route34_OnTransition_TwoMons
	goto Route34_OnTransition_Done

Route34_OnTransition_TwoMons:
	clearflag FLAG_JOHTO_HIDE_DAY_CARE_MON_2
Route34_OnTransition_Done:
	goto_if_unset FLAG_PENDING_DAYCARE_EGG, Route34_OnTransition_End
	clearflag FLAG_JOHTO_HIDE_DAY_CARE_MAN_ON_ROUTE_34
Route34_OnTransition_End:
	end

@ Gramps outside with an egg: asks, gives it (Emerald's egg engine), then walks back into the house.
Route34_DayCareManScript_Outside::
	lock
	faceplayer
	msgbox Route117_Text_DoYouWantEgg, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, YES, Route34_DayCareMan_AcceptEgg
	msgbox Route117_Text_IWillKeepDoYouWantIt, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, YES, Route34_DayCareMan_AcceptEgg
	msgbox Route117_Text_IllKeepIt, MSGBOX_DEFAULT
	clearflag FLAG_PENDING_DAYCARE_EGG
	special RejectEggFromDayCare
	goto Route34_DayCareMan_WalkBack
	end

Route34_DayCareMan_AcceptEgg::
	specialvar VAR_RESULT, DittoHasRoomForEgg
	goto_if_eq VAR_RESULT, TRUE, Route34_DayCareMan_ReceiveEgg
	msgbox Route117_Text_YouHaveNoRoomForIt, MSGBOX_DEFAULT
	release
	end

Route34_DayCareMan_ReceiveEgg::
	message Route117_Text_ReceivedEgg
	playfanfare MUS_LEVEL_UP
	waitfanfare
	waitbuttonpress
	msgbox Route117_Text_TakeGoodCareOfIt, MSGBOX_DEFAULT
	special GiveEggFromDaycare
	call DittoIncubator_EventScript_TellWhereSent
	clearflag FLAG_PENDING_DAYCARE_EGG
	goto Route34_DayCareMan_WalkBack
	end

Route34_DayCareMan_WalkBack::
	closemessage
	specialvar VAR_RESULT, GetPlayerFacingDirection
	goto_if_eq VAR_RESULT, DIR_EAST, Route34_DayCareMan_WalkAround
	applymovement LOCALID_ROUTE34_DAY_CARE_MAN, Route34_Movement_ManWalksBackInside
	waitmovement 0
	playse SE_EXIT
	setflag FLAG_JOHTO_HIDE_DAY_CARE_MAN_ON_ROUTE_34
	removeobject LOCALID_ROUTE34_DAY_CARE_MAN
	release
	end

Route34_DayCareMan_WalkAround::
	applymovement LOCALID_ROUTE34_DAY_CARE_MAN, Route34_Movement_ManWalksBackInsideAroundPlayer
	waitmovement 0
	playse SE_EXIT
	setflag FLAG_JOHTO_HIDE_DAY_CARE_MAN_ON_ROUTE_34
	removeobject LOCALID_ROUTE34_DAY_CARE_MAN
	release
	end

Route34_Movement_ManWalksBackInside:
	walk_left
	walk_left
	walk_up
	step_end

Route34_Movement_ManWalksBackInsideAroundPlayer:
	walk_down
	walk_left
	walk_left
	walk_up
	walk_up
	step_end

@ The Pokémon in the yard (Crystal's DayCareMon1/2): the first was left with the man, the second with the lady.
Route34_DayCareMon1Script::
	lock
	faceplayer
	special GetDaycareMonNicknames
	msgbox Route34_Text_LeftWithMan, MSGBOX_DEFAULT
	release
	end

Route34_DayCareMon2Script::
	lock
	faceplayer
	special GetDaycareMonNicknames
	msgbox Route34_Text_LeftWithLady, MSGBOX_DEFAULT
	release
	end

Route34_Text_LeftWithMan:
	.string "It's {STR_VAR_1} that was left with\n"
	.string "the DAY-CARE MAN.$"

Route34_Text_LeftWithLady:
	.string "It's {STR_VAR_2} that was left with\n"
	.string "the DAY-CARE LADY.$"

@ Officer Keith fights only at night; by day he is on patrol.
Route34_OfficerKeithScript::
	lock
	faceplayer
	gettimeofday
	goto_if_ne VAR_RESULT, TIME_NIGHT, Route34_OfficerKeith_Daytime
	goto_if_defeated TRAINER_JOHTO_OFFICER_KEITH, Route34_OfficerKeith_After
	trainerbattle_single TRAINER_JOHTO_OFFICER_KEITH, Route34_Text_OfficerKeithSeen, Route34_Text_OfficerKeithBeaten
Route34_OfficerKeith_After::
	msgbox Route34_Text_OfficerKeithAfter, MSGBOX_DEFAULT
	release
	end

Route34_OfficerKeith_Daytime::
	msgbox Route34_Text_OfficerKeithDaytime, MSGBOX_DEFAULT
	release
	end

Route34_Text_OfficerKeithSeen:
	.string "Who goes there?\n"
	.string "What are you up to?$"

Route34_Text_OfficerKeithBeaten:
	.string "You're a tough little kid.$"

Route34_Text_OfficerKeithAfter:
	.string "Yep, I see nothing wrong today. You be\n"
	.string "good and stay out of trouble.$"

Route34_Text_OfficerKeithDaytime:
	.string "I'm on patrol for suspicious\n"
	.string "individuals.$"

@ Crystal's KATE gives SOFT SAND when spoken to after the battle, and from then on the three sisters chat.
Route34_TrainerCooltrainerfKate::
	trainerbattle_single TRAINER_JOHTO_COOLTRAINERF_KATE, Route34_CooltrainerfKateSeenText, Route34_CooltrainerfKateBeatenText
	lock
	faceplayer
	goto_if_set FLAG_JOHTO_STORY_GOT_SOFT_SAND_FROM_KATE, Route34_Kate_After
	msgbox Route34_CooltrainerfKateOfferSoftSandText, MSGBOX_DEFAULT
	checkitemspace ITEM_SOFT_SAND
	goto_if_eq VAR_RESULT, FALSE, Route34_Kate_NoRoom
	giveitem ITEM_SOFT_SAND
	setflag FLAG_JOHTO_STORY_GOT_SOFT_SAND_FROM_KATE
Route34_Kate_After::
	msgbox Route34_Text_KateAfter, MSGBOX_DEFAULT
Route34_Kate_NoRoom::
	release
	end

Route34_TrainerCooltrainerfIrene::
	trainerbattle_single TRAINER_JOHTO_COOLTRAINERF_IRENE, Route34_CooltrainerfIreneSeenText, Route34_CooltrainerfIreneBeatenText
	lock
	faceplayer
	goto_if_set FLAG_JOHTO_STORY_GOT_SOFT_SAND_FROM_KATE, Route34_Irene_After
	msgbox Route34_CooltrainerfIreneAfterText1, MSGBOX_DEFAULT
	release
	end

Route34_Irene_After::
	msgbox Route34_Text_IreneAfter2, MSGBOX_DEFAULT
	release
	end

Route34_TrainerCooltrainerfJenn::
	trainerbattle_single TRAINER_JOHTO_COOLTRAINERF_JENN, Route34_CooltrainerfJennSeenText, Route34_CooltrainerfJennBeatenText
	lock
	faceplayer
	goto_if_set FLAG_JOHTO_STORY_GOT_SOFT_SAND_FROM_KATE, Route34_Jenn_After
	msgbox Route34_CooltrainerfJennAfterText1, MSGBOX_DEFAULT
	release
	end

Route34_Jenn_After::
	msgbox Route34_Text_JennAfter2, MSGBOX_DEFAULT
	release
	end

Route34_CooltrainerfKateSeenText:
	.string "KATE: You sure were mean to my little\n"
	.string "sisters!$"

Route34_CooltrainerfKateBeatenText:
	.string "KATE: No! I can't believe I lost.$"

Route34_CooltrainerfKateOfferSoftSandText:
	.string "KATE: You're too strong. I didn't stand\n"
	.string "a chance.\p"
	.string "Here. You deserve this.$"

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

Route34_Text_KateAfter:
	.string "KATE: I'm sorry we jumped you.\p"
	.string "We never expected anyone to find us\n"
	.string "here. You sure startled us.$"

Route34_Text_IreneAfter2:
	.string "IRENE: Isn't this beach great?\p"
	.string "It's our secret little getaway!$"

Route34_Text_JennAfter2:
	.string "JENN: Sunlight makes your body\n"
	.string "stronger.$"

@ BEGIN ditto:import_crystal_events (generated, do not edit by hand)
@ Crystal's events for Route34, translated by tools/ditto/import_crystal_events.py.
@ Crystal map callback not ported: MAPCALLBACK_OBJECTS, Route34EggCheckCallback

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

Route34_TrainerPokefanmBrandon::
	trainerbattle_single TRAINER_JOHTO_POKEFANM_BRANDON, Route34_PokefanmBrandonSeenText, Route34_PokefanmBrandonBeatenText
	msgbox Route34_PokefanmBrandonAfterText, MSGBOX_AUTOCLOSE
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
	.string "Maybe I should take one to a DAY-CARE.\n"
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

Route34_SignText:
	.string "ROUTE 34\n"
	.string "GOLDENROD CITY - AZALEA TOWN\p"
	.string "ILEX FOREST SOMEWHERE BETWEEN$"

Route34_TrainerTipsText:
	.string "TRAINER TIPS\p"
	.string "BERRY trees grow new BERRIES every\n"
	.string "day.\p"
	.string "Make a note of which trees bear which\n"
	.string "BERRIES.$"

Route34_DayCareSignText:
	.string "DAY-CARE\n"
	.string "LET US RAISE YOUR POKéMON FOR YOU!$"
@ END ditto:import_crystal_events
