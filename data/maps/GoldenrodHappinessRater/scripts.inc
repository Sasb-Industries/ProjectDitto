@ BEGIN ditto:import_crystal_events (generated, do not edit by hand)
@ Crystal's events for GoldenrodHappinessRater, translated by tools/ditto/import_crystal_events.py.

GoldenrodHappinessRater_MapScripts::
	.byte 0

@ Project Ditto placeholder: needs hand script (Crystal special: special GetFirstPokemonHappiness; Crystal GoldenrodHappinessRaterTeacherScript)
GoldenrodHappinessRater_TeacherScript::
	msgbox GoldenrodHappinessRater_TeacherText_Placeholder, MSGBOX_NPC
	end

GoldenrodHappinessRater_PokefanMScript::
	msgbox GoldenrodHappinessRater_PokefanMText, MSGBOX_NPC
	end

GoldenrodHappinessRater_TwinScript::
	msgbox GoldenrodHappinessRater_TwinText, MSGBOX_NPC
	end

GoldenrodHappinessRater_HappinessRatersHouseBookshelf::
	goto DittoJohto_EventScript_DifficultBookshelf

@ Project Ditto placeholder: needs hand script (standard script Radio2Script; Crystal HappinessRatersHouseRadio)
GoldenrodHappinessRater_HappinessRatersHouseRadio::
	end

GoldenrodHappinessRater_TeacherText_Placeholder:
	.string "If you treat your POKéMON nicely, they\n"
	.string "will love you in return.$"

GoldenrodHappinessRater_PokefanMText:
	.string "I keep losing in battles, and my POKéMON\n"
	.string "end up fainting…\p"
	.string "Maybe that's why my POKéMON don't like\n"
	.string "me much…$"

GoldenrodHappinessRater_TwinText:
	.string "When I use an item on my POKéMON, it\n"
	.string "acts really glad!$"
@ END ditto:import_crystal_events
