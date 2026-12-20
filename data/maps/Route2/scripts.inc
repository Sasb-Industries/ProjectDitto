@ BEGIN ditto:import_frlg_events (generated, do not edit by hand)
@ FireRed's events for Route2, translated by tools/ditto/import_frlg_events.py.

Route2_MapScripts::
	.byte 0

Route2_EventScript_ItemEther::
	finditem ITEM_ETHER
	end

Route2_EventScript_ItemParalyzeHeal::
	finditem ITEM_PARALYZE_HEAL
	end

Route2_EventScript_DiglettsCaveSign::
	msgbox Route2_Text_DiglettsCave, MSGBOX_SIGN
	end

Route2_EventScript_RouteSign::
	msgbox Route2_Text_RouteSign, MSGBOX_SIGN
	end

Route2_Text_DiglettsCave:
	.string "DIGLETT'S CAVE$"

Route2_Text_RouteSign:
	.string "ROUTE 2\n"
	.string "VIRIDIAN CITY - PEWTER CITY$"
@ END ditto:import_frlg_events
