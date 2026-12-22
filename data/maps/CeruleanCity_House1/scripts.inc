
@ FireRed's badge man. FireRed's lines describe its own badge powers (and Emerald's stat
@ boosts follow the Hoenn badges here), so he tells this game's field moves instead.
CeruleanCity_House1_EventScript_BadgeGuy::
	lock
	faceplayer
	msgbox CeruleanCity_House1_Text_Secrets, MSGBOX_DEFAULT
	@ Project Ditto: NEW LINE for Sasha's review
	msgbox CeruleanCity_House1_Text_Fields, MSGBOX_DEFAULT
	release
	end

CeruleanCity_House1_Text_Secrets:
	.string "Only skilled TRAINERS can collect\n"
	.string "POKéMON BADGES.\p"
	.string "I see you have at least one.\p"
	.string "Those BADGES have amazing secrets,\n"
	.string "did you know?$"

CeruleanCity_House1_Text_Fields:
	.string "BOULDERBADGE: your POKéMON can use\n"
	.string "FLASH outside battle.\p"
	.string "THUNDERBADGE: they can use FLY.\p"
	.string "SOULBADGE: they can use STRENGTH.\p"
	.string "VOLCANOBADGE: they can use\n"
	.string "WATERFALL.$"

@ BEGIN ditto:import_frlg_events (generated, do not edit by hand)
@ FireRed's events for CeruleanCity_House1, translated by tools/ditto/import_frlg_events.py.

CeruleanCity_House1_MapScripts::
	.byte 0

CeruleanCity_House1_Text_AnyInterestInBerries_Placeholder:
	.string "I concoct a variety of medicine\n"
	.string "from BERRY POWDER.$"
@ END ditto:import_frlg_events
