
@ Project Ditto placeholder: gives HM FLASH once.
@ FireRed's aide spot. FireRed also asked for 10 caught POKéMON first; that check is not here.
@ No flag: HMs cannot be sold or tossed, so the giver checks the bag and the PC.
Route2_EastBuilding_EventScript_FlashAide::
	lock
	faceplayer
	checkitem ITEM_HM_FLASH
	goto_if_eq VAR_RESULT, TRUE, Route2_EastBuilding_EventScript_FlashAide_HaveHM
	checkpcitem ITEM_HM_FLASH
	goto_if_eq VAR_RESULT, TRUE, Route2_EastBuilding_EventScript_FlashAide_HaveHM
	msgbox Route2_EastBuilding_Text_FlashAide_Intro, MSGBOX_DEFAULT
	giveitem ITEM_HM_FLASH
	goto_if_eq VAR_RESULT, FALSE, Common_EventScript_ShowBagIsFull
	msgbox Route2_EastBuilding_Text_FlashAide_Explain, MSGBOX_DEFAULT
	release
	end

Route2_EastBuilding_EventScript_FlashAide_HaveHM::
	msgbox Route2_EastBuilding_Text_FlashAide_Explain, MSGBOX_DEFAULT
	release
	end

Route2_EastBuilding_Text_FlashAide_Intro:
	.string "I'm one of PROF. OAK's AIDES.\p"
	.string "ROCK TUNNEL, past CERULEAN CITY,\n"
	.string "is pitch-black. You'll want this.$"

Route2_EastBuilding_Text_FlashAide_Explain:
	.string "HM05 is FLASH. It lights up dark\n"
	.string "caves like ROCK TUNNEL.$"

@ BEGIN ditto:import_frlg_events (generated, do not edit by hand)
@ FireRed's events for Route2_EastBuilding, translated by tools/ditto/import_frlg_events.py.

Route2_EastBuilding_MapScripts::
	.byte 0

Route2_EastBuilding_EventScript_Rocker::
	msgbox Route2_EastBuilding_Text_CanGetThroughRockTunnel, MSGBOX_NPC
	end

Route2_EastBuilding_Text_CanGetThroughRockTunnel:
	.string "Once a POKéMON learns FLASH, you\n"
	.string "can get through ROCK TUNNEL.$"
@ END ditto:import_frlg_events
