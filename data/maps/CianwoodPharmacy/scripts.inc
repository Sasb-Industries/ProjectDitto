@ BEGIN ditto:import_crystal_events (generated, do not edit by hand)
@ Crystal's events for CianwoodPharmacy, translated by tools/ditto/import_crystal_events.py.
@ Crystal scene script not ported (story state): CianwoodPharmacyNoopScene

CianwoodPharmacy_MapScripts::
	.byte 0

@ Project Ditto placeholder: needs hand script (shop: pokemart MARTTYPE_PHARMACY; Crystal CianwoodPharmacist)
CianwoodPharmacy_CianwoodPharmacist::
	msgbox CianwoodPharmacy_PharmacistGiveSecretpotionText_Placeholder, MSGBOX_NPC
	end

CianwoodPharmacy_Bookshelf::
	goto DittoJohto_EventScript_DifficultBookshelf

CianwoodPharmacy_PharmacistGiveSecretpotionText_Placeholder:
	.string "Your POKéMON ap-pear to be fine.$"
@ END ditto:import_crystal_events
