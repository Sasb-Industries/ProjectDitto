TidalHollow_West_MapScripts::
	.byte 0

TidalHollow_West_EventScript_Leif::
	trainerbattle_single TRAINER_DITTO_TIDAL_POKEMANIAC, TidalHollow_West_Text_LeifIntro, TidalHollow_West_Text_LeifDefeated
	msgbox TidalHollow_West_Text_LeifPostBattle, MSGBOX_AUTOCLOSE
	end

TidalHollow_West_Text_LeifIntro:
	.string "You came through from HOENN?\n"
	.string "Then feast your eyes on these!$"

TidalHollow_West_Text_LeifDefeated:
	.string "My precious collection!$"

TidalHollow_West_Text_LeifPostBattle:
	.string "Every one of them is from KANTO.\n"
	.string "That's KANTO, right outside.\p"
	.string "You'll find things there that HOENN\n"
	.string "has never seen.$"
