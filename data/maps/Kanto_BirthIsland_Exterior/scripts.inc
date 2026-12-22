@ BEGIN ditto:import_frlg_events (generated, do not edit by hand)
@ FireRed's events for BirthIsland_Exterior, translated by tools/ditto/import_frlg_events.py.
@ FireRed map scripts not ported (story state): MAP_SCRIPT_ON_TRANSITION BirthIsland_Exterior_OnTransition; MAP_SCRIPT_ON_RESUME BirthIsland_Exterior_OnResume; MAP_SCRIPT_ON_RETURN_TO_FIELD BirthIsland_Exterior_OnReturnToField

Kanto_BirthIsland_Exterior_MapScripts::
	.byte 0

@ Project Ditto placeholder: needs hand script (FireRed special: special DoDeoxysTriangleInteraction; FireRed BirthIsland_Exterior_EventScript_Triangle)
Kanto_BirthIsland_Exterior_EventScript_Triangle::
	msgbox Kanto_BirthIsland_Exterior_Text_MonFlewAway_Placeholder, MSGBOX_NPC
	end

Kanto_BirthIsland_Exterior_Text_MonFlewAway_Placeholder:
	.string "The … flew away!$"
@ END ditto:import_frlg_events
