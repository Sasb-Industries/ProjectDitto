@ BEGIN ditto:import_frlg_events (generated, do not edit by hand)
@ FireRed's events for SevenIsland_SevaultCanyon_House, translated by tools/ditto/import_frlg_events.py.

SevenIsland_SevaultCanyon_House_MapScripts::
	.byte 0

@ Project Ditto placeholder: needs hand script (depends on DID_CHANSEY_DANCE; FireRed SevenIsland_SevaultCanyon_House_EventScript_ChanseyDanceMan)
SevenIsland_SevaultCanyon_House_EventScript_ChanseyDanceMan::
	msgbox SevenIsland_SevaultCanyon_House_Text_ChanseyDanceJoinIn_Placeholder, MSGBOX_NPC
	end

SevenIsland_SevaultCanyon_House_EventScript_Chansey::
	lock
	faceplayer
	waitse
	playmoncry SPECIES_CHANSEY, CRY_MODE_NORMAL
	msgbox SevenIsland_SevaultCanyon_House_Text_Chansey
	waitmoncry
	release
	end

SevenIsland_SevaultCanyon_House_EventScript_ItemLuckyPunch::
	finditem ITEM_LUCKY_PUNCH
	end

SevenIsland_SevaultCanyon_House_Text_ChanseyDanceJoinIn_Placeholder:
	.string "Dance, dance!\n"
	.string "CHANSEY Dance!$"

SevenIsland_SevaultCanyon_House_Text_Chansey:
	.string "CHANSEY: Chansi! Chansi!$"
@ END ditto:import_frlg_events
