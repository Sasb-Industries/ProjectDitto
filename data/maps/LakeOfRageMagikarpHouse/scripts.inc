@ BEGIN ditto:import_crystal_events (generated, do not edit by hand)
@ Crystal's events for LakeOfRageMagikarpHouse, translated by tools/ditto/import_crystal_events.py.

LakeOfRageMagikarpHouse_MapScripts::
	.byte 0

@ Project Ditto placeholder: needs hand script (Crystal special: special FindPartyMonThatSpecies; Crystal MagikarpLengthRaterScript)
LakeOfRageMagikarpHouse_MagikarpLengthRaterScript::
	msgbox LakeOfRageMagikarpHouse_MagikarpLengthRaterText_LakeOfRageHistory_Placeholder, MSGBOX_NPC
	end

LakeOfRageMagikarpHouse_MagikarpHouseBookshelf::
	goto DittoJohto_EventScript_DifficultBookshelf

LakeOfRageMagikarpHouse_MagikarpLengthRaterText_LakeOfRageHistory_Placeholder:
	.string "LAKE OF RAGE is actually a crater made\n"
	.string "by rampaging GYARADOS.$"
@ END ditto:import_crystal_events
