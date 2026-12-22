
@ ---- Area 2 hand scripts (Project Ditto).
@ Crystal's SlowpokeWellB2FGymGuideScript: a KING'S ROCK, once.
SlowpokeWellB2F_GymGuideScript::
	lock
	faceplayer
	goto_if_set FLAG_JOHTO_A2_GOT_KINGS_ROCK, SlowpokeWellB2F_GymGuideScript_Got
	msgbox SlowpokeWellB2F_Text_SlowpokeWellB2FGymGuideText, MSGBOX_DEFAULT
	checkitemspace ITEM_KINGS_ROCK
	goto_if_eq VAR_RESULT, FALSE, SlowpokeWellB2F_GymGuideScript_NoRoom
	giveitem ITEM_KINGS_ROCK
	setflag FLAG_JOHTO_A2_GOT_KINGS_ROCK
	release
	end

SlowpokeWellB2F_GymGuideScript_NoRoom::
	msgbox SlowpokeWellB2F_Text_NoRoom, MSGBOX_DEFAULT
	release
	end

SlowpokeWellB2F_GymGuideScript_Got::
	msgbox SlowpokeWellB2F_Text_SlowpokeWellB2FGymGuideText_GotKingsRock, MSGBOX_DEFAULT
	release
	end

@ Project Ditto: NEW LINE for Sasha's review
SlowpokeWellB2F_Text_NoRoom:
	.string "Your BAG is full. Make some room and\n"
	.string "come back.$"

SlowpokeWellB2F_Text_SlowpokeWellB2FGymGuideText:
	.string "I'm waiting to see SLOWPOKE's moment of\n"
	.string "evolution.\p"
	.string "Through observation, I made a new\n"
	.string "discovery.\p"
	.string "A SLOWPOKE with a KING'S ROCK often\n"
	.string "gets bitten by a SHELLDER.\p"
	.string "Here, I'll share a KING'S ROCK with you.$"

SlowpokeWellB2F_Text_SlowpokeWellB2FGymGuideText_GotKingsRock:
	.string "I'm going to be like SLOWPOKE.\p"
	.string "I'll wait patiently, so I can see one\n"
	.string "evolve.$"

@ BEGIN ditto:import_crystal_events (generated, do not edit by hand)
@ Crystal's events for SlowpokeWellB2F, translated by tools/ditto/import_crystal_events.py.

SlowpokeWellB2F_MapScripts::
	.byte 0
@ END ditto:import_crystal_events
