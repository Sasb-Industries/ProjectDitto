
@ Project Ditto placeholder: gives HM FLY once.
@ FireRed's spot for the woman who gives Fly.
@ No flag: HMs cannot be sold or tossed, so the giver checks the bag and the PC.
Route16_House_EventScript_FlyWoman::
	lock
	faceplayer
	checkitem ITEM_HM_FLY
	goto_if_eq VAR_RESULT, TRUE, Route16_House_EventScript_FlyWoman_HaveHM
	checkpcitem ITEM_HM_FLY
	goto_if_eq VAR_RESULT, TRUE, Route16_House_EventScript_FlyWoman_HaveHM
	msgbox Route16_House_Text_FlyWoman_Intro, MSGBOX_DEFAULT
	giveitem ITEM_HM_FLY
	goto_if_eq VAR_RESULT, FALSE, Common_EventScript_ShowBagIsFull
	msgbox Route16_House_Text_FlyWoman_Explain, MSGBOX_DEFAULT
	release
	end

Route16_House_EventScript_FlyWoman_HaveHM::
	msgbox Route16_House_Text_FlyWoman_Explain, MSGBOX_DEFAULT
	release
	end

Route16_House_Text_FlyWoman_Intro:
	.string "Oh, you found my secret retreat!\p"
	.string "Please keep it quiet. Here, take\n"
	.string "this as a gift.$"

Route16_House_Text_FlyWoman_Explain:
	.string "HM02 is FLY. It takes you to any\n"
	.string "town you have visited.$"

@ BEGIN ditto:import_frlg_events (generated, do not edit by hand)
@ FireRed's events for Route16_House, translated by tools/ditto/import_frlg_events.py.

Route16_House_MapScripts::
	.byte 0

Route16_House_EventScript_Fearow::
	lock
	faceplayer
	waitse
	playmoncry SPECIES_FEAROW, CRY_MODE_NORMAL
	msgbox Route16_House_Text_Fearow
	waitmoncry
	release
	end

Route16_House_Text_Fearow:
	.string "FEAROW: Kyueen!$"
@ END ditto:import_frlg_events
