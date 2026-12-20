@ BEGIN ditto:import_crystal_events (generated, do not edit by hand)
@ Crystal's events for BillsFamilysHouse, translated by tools/ditto/import_crystal_events.py.

BillsFamilysHouse_MapScripts::
	.byte 0

@ Project Ditto placeholder: needs hand script (gift Pokemon: givepoke; Crystal BillScript)
BillsFamilysHouse_BillScript::
	msgbox BillsFamilysHouse_BillTakeThisEeveeText_Placeholder, MSGBOX_NPC
	end

@ Project Ditto placeholder: needs hand script (depends on story state: checkevent; Crystal BillsMomScript)
BillsFamilysHouse_BillsMomScript::
	msgbox BillsFamilysHouse_BillsMomText_BeforeEcruteak_Placeholder, MSGBOX_NPC
	end

@ Project Ditto placeholder: needs hand script (phone: addcellnum; Crystal BillsYoungerSisterScript)
BillsFamilysHouse_BillsYoungerSisterScript::
	msgbox BillsFamilysHouse_BillsYoungerSisterUsefulNumberText_Placeholder, MSGBOX_NPC
	end

BillsFamilysHouse_BillsHouseBookshelf2::
	goto DittoJohto_EventScript_MagazineBookshelf

BillsFamilysHouse_BillsHouseBookshelf1::
	goto DittoJohto_EventScript_PictureBookshelf

@ Project Ditto placeholder: needs hand script (standard script Radio2Script; Crystal BillsHouseRadio)
BillsFamilysHouse_BillsHouseRadio::
	end

BillsFamilysHouse_BillTakeThisEeveeText_Placeholder:
	.string "BILL: Hi, {PLAYER}! Do us a favor and\n"
	.string "take this EEVEE.$"

BillsFamilysHouse_BillsMomText_BeforeEcruteak_Placeholder:
	.string "Oh, you collect POKéMON? My son BILL is\n"
	.string "an expert.$"

BillsFamilysHouse_BillsYoungerSisterUsefulNumberText_Placeholder:
	.string "Are you a trainer?$"
@ END ditto:import_crystal_events
