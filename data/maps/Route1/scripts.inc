@ BEGIN ditto:import_frlg_events (generated, do not edit by hand)
@ FireRed's events for Route1, translated by tools/ditto/import_frlg_events.py.

Route1_MapScripts::
	.byte 0

@ Project Ditto placeholder: needs hand script (gives or checks items: checkitemspace; FireRed Route1_EventScript_MartClerk)
Route1_EventScript_MartClerk::
	msgbox Route1_Text_WorkAtPokeMartTakeSample_Placeholder, MSGBOX_NPC
	end

Route1_EventScript_Boy::
	msgbox Route1_Text_CanJumpFromLedges, MSGBOX_NPC
	end

Route1_EventScript_RouteSign::
	msgbox Route1_Text_RouteSign, MSGBOX_SIGN
	end

Route1_Text_WorkAtPokeMartTakeSample_Placeholder:
	.string "Hi!\n"
	.string "I work at a POKéMON MART.$"

Route1_Text_CanJumpFromLedges:
	.string "See those ledges along the road?\p"
	.string "It's a bit scary, but you can jump\n"
	.string "from them.\p"
	.string "You can get back to PALLET TOWN\n"
	.string "quicker that way.$"

Route1_Text_RouteSign:
	.string "ROUTE 1\n"
	.string "PALLET TOWN - VIRIDIAN CITY$"
@ END ditto:import_frlg_events
