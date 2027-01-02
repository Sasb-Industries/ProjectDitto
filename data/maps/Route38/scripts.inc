@ Project Ditto: NEW LINE for Sasha's review
Route38_BirdKeeperTobyAfterBattleText:
	.string "I plan to train by the sea in\n"
	.string "CIANWOOD CITY. The wind there is\l"
	.string "great for my bird POKéMON.$"

@ BEGIN ditto:import_crystal_events (generated, do not edit by hand)
@ Crystal's events for Route38, translated by tools/ditto/import_crystal_events.py.

Route38_MapScripts::
	.byte 0

Route38_TrainerSchoolboyChad1::
	trainerbattle_single TRAINER_JOHTO_SCHOOLBOY_CHAD1, Route38_SchoolboyChad1SeenText, Route38_SchoolboyChad1BeatenText
	msgbox Route38_SchoolboyChadSoManyTestsText, MSGBOX_AUTOCLOSE
	end

Route38_TrainerLassDana1::
	trainerbattle_single TRAINER_JOHTO_LASS_DANA1, Route38_LassDana1SeenText, Route38_LassDana1BeatenText
	msgbox Route38_LassDanaMoomooMilkText, MSGBOX_AUTOCLOSE
	end

Route38_TrainerBirdKeeperToby::
	trainerbattle_single TRAINER_JOHTO_BIRD_KEEPER_TOBY, Route38_BirdKeeperTobySeenText, Route38_BirdKeeperTobyBeatenText
	msgbox Route38_BirdKeeperTobyAfterBattleText, MSGBOX_AUTOCLOSE
	end

Route38_TrainerBeautyValerie::
	trainerbattle_single TRAINER_JOHTO_BEAUTY_VALERIE, Route38_BeautyValerieSeenText, Route38_BeautyValerieBeatenText
	msgbox Route38_BeautyValerieAfterBattleText, MSGBOX_AUTOCLOSE
	end

Route38_TrainerSailorHarry::
	trainerbattle_single TRAINER_JOHTO_SAILOR_HARRY, Route38_SailorHarrySeenText, Route38_SailorHarryBeatenText
	msgbox Route38_SailorHarryAfterBattleText, MSGBOX_AUTOCLOSE
	end

Route38_FruitTree::
	setvar VAR_0x8008, ITEM_ORAN_BERRY
	setvar VAR_0x8009, FALSE
	call_if_set FLAG_DAILY_JOHTO_FRUIT_ROUTE_38, Route38_FruitTree_PickedToday
	goto Route38_FruitTree_Bears

Route38_FruitTree_Bears::
	call DittoJohto_EventScript_FruitTree
	goto_if_eq VAR_RESULT, TRUE, Route38_FruitTree_Picked
	end

Route38_FruitTree_Picked::
	setflag FLAG_DAILY_JOHTO_FRUIT_ROUTE_38
	end

Route38_FruitTree_PickedToday::
	setvar VAR_0x8009, TRUE
	return

Route38_TrainerBeautyOlivia::
	trainerbattle_single TRAINER_JOHTO_BEAUTY_OLIVIA, Route38_BeautyOliviaSeenText, Route38_BeautyOliviaBeatenText
	msgbox Route38_BeautyOliviaAfterBattleText, MSGBOX_AUTOCLOSE
	end

Route38_Sign::
	msgbox Route38_SignText, MSGBOX_SIGN
	end

Route38_TrainerTips::
	msgbox Route38_TrainerTipsText, MSGBOX_SIGN
	end

Route38_SchoolboyChad1SeenText:
	.string "Let me try something I learned today.$"

Route38_SchoolboyChad1BeatenText:
	.string "I didn't study enough, I guess.$"

Route38_SchoolboyChadSoManyTestsText:
	.string "I have to take so many tests, I don't\n"
	.string "have much time for POKéMON.\p"
	.string "So when I do get to play, I really\n"
	.string "concentrate.$"

Route38_LassDana1SeenText:
	.string "You seem to be good at POKéMON.\p"
	.string "If you are, how about giving me some\n"
	.string "advice?$"

Route38_LassDana1BeatenText:
	.string "I see. So you can battle that way.$"

Route38_LassDanaMoomooMilkText:
	.string "I know something good!\p"
	.string "MOOMOO FARM's milk is famous for its\n"
	.string "flavor.$"

Route38_BirdKeeperTobySeenText:
	.string "Fly high into the sky, my beloved bird\n"
	.string "POKéMON!$"

Route38_BirdKeeperTobyBeatenText:
	.string "I feel like just flying away now.$"

Route38_BeautyValerieSeenText:
	.string "Hi! Aren't you a cute trainer!\p"
	.string "May I see your POKéMON?$"

Route38_BeautyValerieBeatenText:
	.string "I'm glad I got to see your POKéMON!$"

Route38_BeautyValerieAfterBattleText:
	.string "When I see POKéMON, it seems to soothe\n"
	.string "my nerves.$"

Route38_SailorHarrySeenText:
	.string "I've been overseas, so I know about all\n"
	.string "sorts of POKéMON!$"

Route38_SailorHarryBeatenText:
	.string "Your skill is world class!$"

Route38_SailorHarryAfterBattleText:
	.string "All kinds of people around the world\n"
	.string "live happily with POKéMON.$"

Route38_BeautyOliviaSeenText:
	.string "Don't you think my POKéMON and I are\n"
	.string "beautiful?$"

Route38_BeautyOliviaBeatenText:
	.string "We drink MOOMOO MILK every day.$"

Route38_BeautyOliviaAfterBattleText:
	.string "MOOMOO MILK is good for beauty and\n"
	.string "health, but inconveniently, they only\l"
	.string "sell a bottle at a time.$"

Route38_SignText:
	.string "ROUTE 38\p"
	.string "OLIVINE CITY - ECRUTEAK CITY$"

Route38_TrainerTipsText:
	.string "TRAINER TIPS\p"
	.string "If a POKéMON is trying to evolve, you\n"
	.string "can stop it.\p"
	.string "Press the B Button during evolution.\p"
	.string "That startles the POKéMON and stops\n"
	.string "its evolution.$"
@ END ditto:import_crystal_events
