@ BEGIN ditto:import_crystal_events (generated, do not edit by hand)
@ Crystal's events for BlackthornGym2F, translated by tools/ditto/import_crystal_events.py.
@ Crystal map callback not ported: MAPCALLBACK_CMDQUEUE, BlackthornGym2FSetUpStoneTableCallback

BlackthornGym2F_MapScripts::
	.byte 0

@ Project Ditto placeholder: needs hand script (trainer (phase 2); Crystal TrainerCooltrainermCody)
BlackthornGym2F_TrainerCooltrainermCody::
	msgbox BlackthornGym2F_CooltrainermCodySeenText_Placeholder, MSGBOX_NPC
	end

@ Project Ditto placeholder: needs hand script (trainer (phase 2); Crystal TrainerCooltrainerfFran)
BlackthornGym2F_TrainerCooltrainerfFran::
	msgbox BlackthornGym2F_CooltrainerfFranSeenText_Placeholder, MSGBOX_NPC
	end

BlackthornGym2F_CooltrainermCodySeenText_Placeholder:
	.string "It's not as if we all use dragon-type\n"
	.string "POKéMON.$"

BlackthornGym2F_CooltrainerfFranSeenText_Placeholder:
	.string "I can't allow a nameless trainer past\n"
	.string "me!$"
@ END ditto:import_crystal_events
