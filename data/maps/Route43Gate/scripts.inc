@ BEGIN ditto:import_crystal_events (generated, do not edit by hand)
@ Crystal's events for Route43Gate, translated by tools/ditto/import_crystal_events.py.
@ Crystal scene script not ported (story state): Route43GateRocketShakedownScene, SCENE_ROUTE43GATE_ROCKET_SHAKEDOWN
@ Crystal scene script not ported (story state): Route43GateNoopScene, SCENE_ROUTE43GATE_NOOP
@ Crystal map callback not ported: MAPCALLBACK_NEWMAP, Route43GateCheckIfRocketsCallback

Route43Gate_MapScripts::
	.byte 0

@ Project Ditto placeholder: needs hand script (gives or checks items: verbosegiveitem; Crystal OfficerScript_GuardWithSludgeBomb)
Route43Gate_OfficerScript_GuardWithSludgeBomb::
	msgbox Route43Gate_OfficerText_FoundTM_Placeholder, MSGBOX_NPC
	end

Route43Gate_RocketScript_MakingABundle::
	msgbox Route43Gate_RocketText_MakingABundle, MSGBOX_NPC
	end

Route43Gate_OfficerText_FoundTM_Placeholder:
	.string "I got chased from my post by these\n"
	.string "thugs in black.$"

Route43Gate_RocketText_MakingABundle:
	.string "He-he-he. We're making a bundle.\p"
	.string "Everyone wants to see what's going on\n"
	.string "up at LAKE OF RAGE.$"
@ END ditto:import_crystal_events
