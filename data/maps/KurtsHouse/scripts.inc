@ BEGIN ditto:import_crystal_events (generated, do not edit by hand)
@ Crystal's events for KurtsHouse, translated by tools/ditto/import_crystal_events.py.
@ Crystal map callback not ported: MAPCALLBACK_OBJECTS, KurtsHouseKurtCallback

KurtsHouse_MapScripts::
	.byte 0

@ Project Ditto placeholder: needs hand script (Crystal special: special FadeOutMusic; Crystal Kurt1)
KurtsHouse_Kurt1::
	msgbox KurtsHouse_KurtMakingBallsMustWaitText_Placeholder, MSGBOX_NPC
	end

@ Project Ditto placeholder: needs hand script (cutscene: turnobject; Crystal KurtsGranddaughter1)
KurtsHouse_KurtsGranddaughter1::
	msgbox KurtsHouse_KurtsGranddaughterSlowpokeGoneText_Placeholder, MSGBOX_NPC
	end

KurtsHouse_Slowpoke::
	lock
	faceplayer
	playmoncry SPECIES_SLOWPOKE, CRY_MODE_NORMAL
	msgbox KurtsHouse_SlowpokeText, MSGBOX_DEFAULT
	waitmoncry
	release
	end

@ Project Ditto placeholder: needs hand script (cutscene: turnobject; Crystal Kurt2)
KurtsHouse_Kurt2::
	msgbox KurtsHouse_KurtImCheckingItNowText_Placeholder, MSGBOX_NPC
	end

@ Project Ditto placeholder: needs hand script (cutscene: turnobject; Crystal KurtsGranddaughter2)
KurtsHouse_KurtsGranddaughter2::
	msgbox KurtsHouse_KurtsGranddaughterHelpText_Placeholder, MSGBOX_NPC
	end

@ Project Ditto placeholder: needs hand script (standard script Radio2Script; Crystal KurtsHouseRadio)
KurtsHouse_Radio::
	end

KurtsHouse_OakPhoto::
	msgbox KurtsHouse_OakPhotoText, MSGBOX_SIGN
	end

KurtsHouse_Bookshelf::
	goto DittoJohto_EventScript_DifficultBookshelf

KurtsHouse_CelebiStatue::
	msgbox KurtsHouse_CelebiStatueText, MSGBOX_SIGN
	end

KurtsHouse_KurtMakingBallsMustWaitText_Placeholder:
	.string "Hm? Who are you?$"

KurtsHouse_KurtsGranddaughterSlowpokeGoneText_Placeholder:
	.string "The SLOWPOKE are gone… Were they taken\n"
	.string "away by bad people?$"

KurtsHouse_SlowpokeText:
	.string "SLOWPOKE: … Yawn?$"

KurtsHouse_KurtImCheckingItNowText_Placeholder:
	.string "I'm checking it now.$"

KurtsHouse_KurtsGranddaughterHelpText_Placeholder:
	.string "I get to help Grandpa now!$"

KurtsHouse_OakPhotoText:
	.string "…A young PROF. OAK?$"

KurtsHouse_CelebiStatueText:
	.string "It's a statue of the forest's\n"
	.string "protector.$"
@ END ditto:import_crystal_events
