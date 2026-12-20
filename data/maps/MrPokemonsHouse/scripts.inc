MrPokemonsHouse_MapScripts::
	.byte 0

@ BEGIN ditto:import_crystal_events (generated, do not edit by hand)
@ Crystal's events for MrPokemonsHouse, translated by tools/ditto/import_crystal_events.py.
@ Crystal scene script not ported (story state): MrPokemonsHouseMeetMrPokemonScene, SCENE_MRPOKEMONSHOUSE_MEET_MR_POKEMON
@ Crystal scene script not ported (story state): MrPokemonsHouseNoopScene, SCENE_MRPOKEMONSHOUSE_NOOP

@ Project Ditto placeholder: needs hand script (gives or checks items: verbosegiveitem; Crystal MrPokemonsHouse_MrPokemonScript)
MrPokemonsHouse_MrPokemonScript::
	msgbox MrPokemonsHouse_MrPokemonText_ImDependingOnYou_Placeholder, MSGBOX_NPC
	end

@ Project Ditto placeholder: needs hand script (script assigned at run time (Crystal's ObjectEvent); Crystal ObjectEvent)
MrPokemonsHouse_ObjectEvent::
	end

MrPokemonsHouse_ForeignMagazines::
	msgbox MrPokemonsHouse_ForeignMagazinesText, MSGBOX_SIGN
	end

MrPokemonsHouse_BrokenComputer::
	msgbox MrPokemonsHouse_BrokenComputerText, MSGBOX_SIGN
	end

MrPokemonsHouse_StrangeCoins::
	msgbox MrPokemonsHouse_StrangeCoinsText, MSGBOX_SIGN
	end

MrPokemonsHouse_MrPokemonText_ImDependingOnYou_Placeholder:
	.string "I'm depending on you!$"

MrPokemonsHouse_ForeignMagazinesText:
	.string "It's packed with foreign magazines.\p"
	.string "Can't even read their titles…$"

MrPokemonsHouse_BrokenComputerText:
	.string "It's a big com-puter. Hmm. It's broken.$"

MrPokemonsHouse_StrangeCoinsText:
	.string "A whole pile of strange coins!\p"
	.string "Maybe they're from another country…$"
@ END ditto:import_crystal_events
