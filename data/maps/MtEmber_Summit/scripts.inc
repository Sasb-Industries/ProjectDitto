@ BEGIN ditto:import_frlg_events (generated, do not edit by hand)
@ FireRed's events for MtEmber_Summit, translated by tools/ditto/import_frlg_events.py.
@ FireRed map scripts not ported (story state): MAP_SCRIPT_ON_TRANSITION MtEmber_Summit_OnTransition; MAP_SCRIPT_ON_RESUME MtEmber_Summit_OnResume

MtEmber_Summit_MapScripts::
	.byte 0

@ Project Ditto placeholder: needs hand script (static encounter: setwildbattle; FireRed MtEmber_Summit_EventScript_Moltres)
MtEmber_Summit_EventScript_Moltres::
	msgbox MtEmber_Summit_Text_Gyaoo_Placeholder, MSGBOX_NPC
	end

MtEmber_Summit_Text_Gyaoo_Placeholder:
	.string "Gyaoo!$"
@ END ditto:import_frlg_events
