
@ Project Ditto: Diglett's Cave blockers (docs/ditto/kanto_gates.md, "Blockers added 2026-12-20").
@ The player arrives with Cut, so the two cut trees that lead into the pocket round the cave's north
@ door ((18,26) from the east strip, (11,13) from the north) would skip Mt. Moon and Cerulean through
@ the cave. A hiker stands just inside each tree until the Thunder Badge (FireRed reaches this pocket
@ with Cut from the S.S. Anne, before Lt. Surge). The objects are hidden by FLAG_BADGE_KANTO_3_GET.
Route2_EventScript_CaveGuardEast::
	msgbox Route2_Text_CaveGuard, MSGBOX_NPC
	end

Route2_EventScript_CaveGuardWest::
	msgbox Route2_Text_CaveGuard, MSGBOX_NPC
	end

Route2_Text_CaveGuard:
	.string "Sorry, kid. The way to DIGLETT'S\n"
	.string "CAVE is closed right now.\p"
	.string "Come back once you've beaten\n"
	.string "LT. SURGE.$"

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
