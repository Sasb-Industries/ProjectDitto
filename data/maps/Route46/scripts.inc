@ BEGIN ditto:import_crystal_events (generated, do not edit by hand)
@ Crystal's events for Route46, translated by tools/ditto/import_crystal_events.py.

Route46_MapScripts::
	.byte 0

Route46_TrainerHikerBailey::
	trainerbattle_single TRAINER_JOHTO_HIKER_BAILEY, Route46_HikerBaileySeenText, Route46_HikerBaileyBeatenText
	msgbox Route46_HikerBaileyAfterBattleText, MSGBOX_AUTOCLOSE
	end

Route46_TrainerCamperTed::
	trainerbattle_single TRAINER_JOHTO_CAMPER_TED, Route46_CamperTedSeenText, Route46_CamperTedBeatenText
	msgbox Route46_CamperTedAfterBattleText, MSGBOX_AUTOCLOSE
	end

Route46_TrainerPicnickerErin1::
	trainerbattle_single TRAINER_JOHTO_PICNICKER_ERIN1, Route46_PicnickerErin1SeenText, Route46_PicnickerErin1BeatenText
	msgbox Route46_PicnickerErinAfterBattleText, MSGBOX_AUTOCLOSE
	end

Route46_FruitTree1::
	setvar VAR_0x8008, ITEM_ORAN_BERRY
	setvar VAR_0x8009, FALSE
	call_if_set FLAG_DAILY_JOHTO_FRUIT_ROUTE_46_1, Route46_FruitTree1_PickedToday
	goto Route46_FruitTree1_Bears

Route46_FruitTree1_Bears::
	call DittoJohto_EventScript_FruitTree
	goto_if_eq VAR_RESULT, TRUE, Route46_FruitTree1_Picked
	end

Route46_FruitTree1_Picked::
	setflag FLAG_DAILY_JOHTO_FRUIT_ROUTE_46_1
	end

Route46_FruitTree1_PickedToday::
	setvar VAR_0x8009, TRUE
	return

Route46_FruitTree2::
	setvar VAR_0x8008, ITEM_CHERI_BERRY
	setvar VAR_0x8009, FALSE
	call_if_set FLAG_DAILY_JOHTO_FRUIT_ROUTE_46_2, Route46_FruitTree2_PickedToday
	goto Route46_FruitTree2_Bears

Route46_FruitTree2_Bears::
	call DittoJohto_EventScript_FruitTree
	goto_if_eq VAR_RESULT, TRUE, Route46_FruitTree2_Picked
	end

Route46_FruitTree2_Picked::
	setflag FLAG_DAILY_JOHTO_FRUIT_ROUTE_46_2
	end

Route46_FruitTree2_PickedToday::
	setvar VAR_0x8009, TRUE
	return

Route46_XSpeed::
	finditem ITEM_CARBOS
	end

Route46_Sign::
	msgbox Route46_SignText, MSGBOX_SIGN
	end

Route46_HikerBaileySeenText:
	.string "Awright! I'll show you the power of\n"
	.string "mountain POKéMON!$"

Route46_HikerBaileyBeatenText:
	.string "Mercy! You showed me your power!$"

Route46_HikerBaileyAfterBattleText:
	.string "It's over. I don't mind. We HIKERS are\n"
	.string "like that.$"

Route46_CamperTedSeenText:
	.string "I'm raising POKéMON too!\p"
	.string "Will you battle with me?$"

Route46_CamperTedBeatenText:
	.string "Wha…?$"

Route46_CamperTedAfterBattleText:
	.string "I did my best but came up short.\p"
	.string "No excuses--I admit I lost.$"

Route46_PicnickerErin1SeenText:
	.string "I raise POKéMON too!\p"
	.string "Will you battle with me?$"

Route46_PicnickerErin1BeatenText:
	.string "Oh, rats!$"

Route46_PicnickerErinAfterBattleText:
	.string "I've been to many GYMS, but the GYM in\n"
	.string "GOLDENROD is my favorite.\p"
	.string "It's filled with pretty flowers!$"

Route46_SignText:
	.string "ROUTE 46\n"
	.string "MOUNTAIN RD. AHEAD$"
@ END ditto:import_crystal_events
