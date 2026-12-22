Route135_MapScripts::
	map_script MAP_SCRIPT_ON_TRANSITION, Route135_OnTransition
	.byte 0

@ Project Ditto placeholder: walking back into Hoenn through the sea cave after
@ winning all eight Johto badges and beating the Indigo league starts the last leg
@ and opens the railway (Sasha, 2026-12-19: the railway waits for Indigo).
@ On leg 1 the player crosses westward with no Johto badge, so nothing happens.
Route135_OnTransition:
	goto_if_unset FLAG_BADGE_JOHTO_8_GET, Route135_OnTransition_End
	goto_if_unset FLAG_DITTO_INDIGO_CLEARED, Route135_OnTransition_End
	setflag FLAG_DITTO_RETURNED_TO_HOENN
	setflag FLAG_DITTO_RAILWAY_OPEN
Route135_OnTransition_End:
	end
