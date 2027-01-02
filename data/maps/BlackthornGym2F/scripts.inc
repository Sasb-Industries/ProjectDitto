@ Project Ditto: the gym's boulders (the three with a hole fill the floor below).
BlackthornGym2F_BlackthornGymBoulder::
	goto EventScript_StrengthBoulder

@ BEGIN ditto:import_crystal_events (generated, do not edit by hand)
@ Crystal's events for BlackthornGym2F, translated by tools/ditto/import_crystal_events.py.
@ Crystal map callback not ported: MAPCALLBACK_CMDQUEUE, BlackthornGym2FSetUpStoneTableCallback

BlackthornGym2F_MapScripts::
	.byte 0

BlackthornGym2F_TrainerCooltrainermCody::
	trainerbattle_single TRAINER_JOHTO_COOLTRAINERM_CODY, BlackthornGym2F_CooltrainermCodySeenText, BlackthornGym2F_CooltrainermCodyBeatenText
	msgbox BlackthornGym2F_CooltrainermCodyAfterBattleText, MSGBOX_AUTOCLOSE
	end

BlackthornGym2F_TrainerCooltrainerfFran::
	trainerbattle_single TRAINER_JOHTO_COOLTRAINERF_FRAN, BlackthornGym2F_CooltrainerfFranSeenText, BlackthornGym2F_CooltrainerfFranBeatenText
	msgbox BlackthornGym2F_CooltrainerfFranAfterBattleText, MSGBOX_AUTOCLOSE
	end

BlackthornGym2F_CooltrainermCodySeenText:
	.string "It's not as if we all use dragon-type\n"
	.string "POKéMON.$"

BlackthornGym2F_CooltrainermCodyBeatenText:
	.string "Rats! If only I had a dragon!$"

BlackthornGym2F_CooltrainermCodyAfterBattleText:
	.string "Members of our dragon-user clan can\n"
	.string "use dragon POKéMON only after our\l"
	.string "MASTER allows it.$"

BlackthornGym2F_CooltrainerfFranSeenText:
	.string "I can't allow a nameless trainer past\n"
	.string "me!\p"
	.string "CLAIR would be livid if I did!$"

BlackthornGym2F_CooltrainerfFranBeatenText:
	.string "Awww… I lost…$"

BlackthornGym2F_CooltrainerfFranAfterBattleText:
	.string "Uh-oh… CLAIR is going to be mad…$"
@ END ditto:import_crystal_events
