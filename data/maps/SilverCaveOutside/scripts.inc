@ BEGIN ditto:import_crystal_events (generated, do not edit by hand)
@ Crystal's events for SilverCaveOutside, translated by tools/ditto/import_crystal_events.py.
@ Crystal map callback not ported: MAPCALLBACK_NEWMAP, SilverCaveOutsideFlypointCallback

SilverCaveOutside_MapScripts::
	.byte 0

SilverCaveOutside_MtSilverPokecenterSign::
	goto DittoJohto_EventScript_PokecenterSign

SilverCaveOutside_MtSilverSign::
	msgbox SilverCaveOutside_MtSilverSignText, MSGBOX_SIGN
	end

SilverCaveOutside_MtSilverSignText:
	.string "MT.SILVER$"
@ END ditto:import_crystal_events
