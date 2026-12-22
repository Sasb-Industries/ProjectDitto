@ BEGIN ditto:import_frlg_events (generated, do not edit by hand)
@ FireRed's events for NavelRock_Base, translated by tools/ditto/import_frlg_events.py.
@ FireRed map scripts not ported (story state): MAP_SCRIPT_ON_TRANSITION NavelRock_Base_OnTransition; MAP_SCRIPT_ON_RESUME NavelRock_Base_OnResume

NavelRock_Base_MapScripts::
	.byte 0

@ Project Ditto placeholder: needs hand script (FireRed special: special ShakeScreen; FireRed NavelRock_Base_EventScript_Lugia)
NavelRock_Base_EventScript_Lugia::
	msgbox NavelRock_Base_Text_MonFlewAway_Placeholder, MSGBOX_NPC
	end

NavelRock_Base_Text_MonFlewAway_Placeholder:
	.string "The … flew away!$"
@ END ditto:import_frlg_events
