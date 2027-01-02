@ Project Ditto: the dairy farmer sells MOOMOO MILK for 500 yen once MILTANK is healed.
@ Crystal's SNORE TM has no Gen 3 TM: the farmer's wife gives TM44 (REST) instead.

Route39Farmhouse_PokefanM_DairyFarmer::
	lock
	faceplayer
	goto_if_set FLAG_JOHTO_STORY_HEALED_MOOMOO, Route39Farmhouse_SellMilk
	msgbox Route39Farmhouse_Text_SickCow, MSGBOX_DEFAULT
	setflag FLAG_JOHTO_STORY_TALKED_TO_FARMER
	release
	end

Route39Farmhouse_SellMilk:
	checkitem ITEM_MOOMOO_MILK
	goto_if_eq VAR_RESULT, TRUE, Route39Farmhouse_Milking
	showmoneybox 0, 0
	msgbox Route39Farmhouse_Text_BuyMilk, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, Route39Farmhouse_NoSale
	checkmoney 500
	goto_if_eq VAR_RESULT, FALSE, Route39Farmhouse_NoMoney
	checkitemspace ITEM_MOOMOO_MILK
	goto_if_eq VAR_RESULT, FALSE, Route39Farmhouse_NoRoom
	additem ITEM_MOOMOO_MILK
	removemoney 500
	updatemoneybox
	playse SE_SHOP
	waitse
	msgbox Route39Farmhouse_Text_GotMilk, MSGBOX_DEFAULT
	call EventScript_DittoSayIfSentToPC @ Project Ditto
	hidemoneybox
	release
	end

Route39Farmhouse_NoMoney:
	hidemoneybox
	msgbox Route39Farmhouse_Text_NoMoney, MSGBOX_DEFAULT
	release
	end

Route39Farmhouse_NoRoom:
	hidemoneybox
	msgbox Route39Farmhouse_Text_NoRoom, MSGBOX_DEFAULT
	release
	end

Route39Farmhouse_NoSale:
	hidemoneybox
	msgbox Route39Farmhouse_Text_NoSale, MSGBOX_DEFAULT
	release
	end

Route39Farmhouse_Milking:
	msgbox Route39Farmhouse_Text_Milking, MSGBOX_DEFAULT
	release
	end

Route39Farmhouse_PokefanF_SnoreFarmer::
	lock
	faceplayer
	goto_if_set FLAG_JOHTO_STORY_GOT_SNORE_SUBSTITUTE, Route39Farmhouse_GotSnore
	goto_if_set FLAG_JOHTO_STORY_HEALED_MOOMOO, Route39Farmhouse_GiveSnore
	msgbox Route39Farmhouse_Text_InTrouble, MSGBOX_DEFAULT
	release
	end

Route39Farmhouse_GiveSnore:
	msgbox Route39Farmhouse_Text_HealedMiltank, MSGBOX_DEFAULT
	checkitemspace ITEM_LEFTOVERS
	goto_if_eq VAR_RESULT, FALSE, Route39Farmhouse_NoRoomForSnore
	giveitem ITEM_LEFTOVERS
	setflag FLAG_JOHTO_STORY_GOT_SNORE_SUBSTITUTE
	msgbox Route39Farmhouse_Text_SnoreSpeech, MSGBOX_DEFAULT
	release
	end

Route39Farmhouse_GotSnore:
	msgbox Route39Farmhouse_Text_AfterGift, MSGBOX_DEFAULT
	release
	end

Route39Farmhouse_NoRoomForSnore:
	msgbox gText_TooBadBagIsFull, MSGBOX_DEFAULT
	release
	end

@ Project Ditto: NEW LINE for Sasha's review (replaces Crystal's SNORE speech; the reward is
@ LEFTOVERS: the TM REST it was before is free in HOENN and on the S.S. ANNE)
Route39Farmhouse_Text_SnoreSpeech:
	.string "That there's LEFTOVERS, from my own\n"
	.string "kitchen.\p"
	.string "A POKéMON that holds it nibbles its\n"
	.string "health back, bit by bit.$"

@ Project Ditto: NEW LINE for Sasha's review
Route39Farmhouse_Text_AfterGift:
	.string "Our MILTANK's givin' milk like a champ\n"
	.string "now, thanks to you, hon.$"

Route39Farmhouse_Text_SickCow:
	.string "My MILTANK ain't givin' me milk n'more.\p"
	.string "This here FARM's got famous milk.\p"
	.string "Most everyone wants a drink.\p"
	.string "It'll give me lots o' milk if'n I feed it\n"
	.string "lots o' BERRIES, I reckon.$"

Route39Farmhouse_Text_BuyMilk:
	.string "How'd you like my MOOMOO MILK?\p"
	.string "It's my pride and joy, there.\p"
	.string "Give it to POKéMON to restore HP!\p"
	.string "I'll give it to ya fer just ¥500.$"

Route39Farmhouse_Text_GotMilk:
	.string "Here ya go! Drink up'n enjoy!$"

Route39Farmhouse_Text_NoMoney:
	.string "Sorry, there. No cash, no sale!$"

@ Project Ditto: NEW LINE for Sasha's review (BAG, not PACK)
Route39Farmhouse_Text_NoRoom:
	.string "I reckon yer BAG's full.$"

Route39Farmhouse_Text_NoSale:
	.string "You don't want it? Come again, hear?$"

Route39Farmhouse_Text_Milking:
	.string "I best go do my milkin'.$"

Route39Farmhouse_Text_InTrouble:
	.string "Our milk even goes out to KANTO.\p"
	.string "So if our own MILTANK won't give us any\n"
	.string "milk, we're in trouble.$"

Route39Farmhouse_Text_HealedMiltank:
	.string "You fixed our MILTANK, hon. Now it gives\n"
	.string "MOOMOO MILK again.\p"
	.string "Here's somethin' fer your trouble.$"

@ BEGIN ditto:import_crystal_events (generated, do not edit by hand)
@ Crystal's events for Route39Farmhouse, translated by tools/ditto/import_crystal_events.py.

Route39Farmhouse_MapScripts::
	.byte 0

Route39Farmhouse_FarmhouseBookshelf::
	goto DittoJohto_EventScript_PictureBookshelf
@ END ditto:import_crystal_events
