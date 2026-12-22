
@ Project Ditto: this player already has the National Dex, so the prospector has struck gold.
ThreeIsland_DunsparceTunnel_EventScript_Prospector::
	lock
	faceplayer
	goto_if_set FLAG_KANTO_STORY_GOT_DUNSPARCE_NUGGET, ThreeIsland_DunsparceTunnel_EventScript_Nugget
	msgbox ThreeIsland_DunsparceTunnel_Text_StruckGoldThisIsForYou
	giveitem ITEM_NUGGET
	goto_if_eq VAR_RESULT, FALSE, ThreeIsland_DunsparceTunnel_EventScript_NoRoom
	setflag FLAG_KANTO_STORY_GOT_DUNSPARCE_NUGGET
ThreeIsland_DunsparceTunnel_EventScript_Nugget::
	msgbox ThreeIsland_DunsparceTunnel_Text_ThatsANugget
	release
	end

ThreeIsland_DunsparceTunnel_EventScript_NoRoom::
	msgbox ThreeIsland_DunsparceTunnel_Text_WhoopsBagCrammedFull
	release
	end

ThreeIsland_DunsparceTunnel_Text_StruckGoldThisIsForYou:
	.string "Hey, there! How's it going?\n"
	.string "Did you hear? I've struck gold!\p"
	.string "You remembered that I was\n"
	.string "prospecting, didn't you?\p"
	.string "You can't begin to imagine just\n"
	.string "how happy I am.\p"
	.string "So, I'll show you!\n"
	.string "This is for you!$"

ThreeIsland_DunsparceTunnel_Text_ThatsANugget:
	.string "That's a NUGGET!\p"
	.string "I can't give you any nuggets of\n"
	.string "wisdom, so that'll have to do!$"

ThreeIsland_DunsparceTunnel_Text_WhoopsBagCrammedFull:
	.string "Whoops, your BAG is crammed full!\n"
	.string "I'll give this to you later.$"

@ BEGIN ditto:import_frlg_events (generated, do not edit by hand)
@ FireRed's events for ThreeIsland_DunsparceTunnel, translated by tools/ditto/import_frlg_events.py.
@ FireRed map scripts not ported (story state): MAP_SCRIPT_ON_TRANSITION ThreeIsland_DunsparceTunnel_OnTransition

ThreeIsland_DunsparceTunnel_MapScripts::
	.byte 0
@ END ditto:import_frlg_events
