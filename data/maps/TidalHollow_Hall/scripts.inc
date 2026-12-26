TidalHollow_Hall_MapScripts::
	.byte 0

TidalHollow_Hall_EventScript_Bowen::
	trainerbattle_single TRAINER_DITTO_TIDAL_SAILOR, TidalHollow_Hall_Text_BowenIntro, TidalHollow_Hall_Text_BowenDefeated
	msgbox TidalHollow_Hall_Text_BowenPostBattle, MSGBOX_AUTOCLOSE
	end

TidalHollow_Hall_Text_BowenIntro:
	.string "Ahoy! My ship sails from JOHTO.\n"
	.string "I bet you've never seen POKéMON\l"
	.string "like mine!$"

TidalHollow_Hall_Text_BowenDefeated:
	.string "Man overboard!$"

TidalHollow_Hall_Text_BowenPostBattle:
	.string "I caught these in the seas and\n"
	.string "ponds of JOHTO.\p"
	.string "Past KANTO, there's a whole region\n"
	.string "of them waiting for you.$"
