GoldenrodMagnetTrainStation_MapScripts::
	.byte 0

@ BEGIN ditto:import_crystal_events (generated, do not edit by hand)
@ Crystal's events for GoldenrodMagnetTrainStation, translated by tools/ditto/import_crystal_events.py.
@ Crystal scene script not ported (story state): GoldenrodMagnetTrainStationNoopScene, SCENE_GOLDENRODMAGNETTRAINSTATION_ARRIVE_FROM_SAFFRON
@ Crystal trigger not placed: (11, 6) SCENE_GOLDENRODMAGNETTRAINSTATION_ARRIVE_FROM_SAFFRON -> Script_ArriveFromSaffron

@ Project Ditto placeholder: needs hand script (Crystal special: special MagnetTrain; Crystal GoldenrodMagnetTrainStationOfficerScript)
GoldenrodMagnetTrainStation_OfficerScript::
	msgbox GoldenrodMagnetTrainStation_OfficerTheTrainHasntComeInText_Placeholder, MSGBOX_NPC
	end

GoldenrodMagnetTrainStation_GentlemanScript::
	msgbox GoldenrodMagnetTrainStation_GentlemanText, MSGBOX_NPC
	end

GoldenrodMagnetTrainStation_OfficerTheTrainHasntComeInText_Placeholder:
	.string "The train hasn't come in…$"

GoldenrodMagnetTrainStation_GentlemanText:
	.string "I'm the PRESIDENT.\p"
	.string "My dream was to build a train that\p"
	.string "is faster than any POKéMON.\p"
	.string "It really brings JOHTO much closer to\n"
	.string "KANTO.$"
@ END ditto:import_crystal_events
