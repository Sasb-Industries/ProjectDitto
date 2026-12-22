@ Crystal's Red (maps/SilverCaveRoom3.asm). He says nothing. trainerbattle_no_intro does not
@ look at the trainer's beaten flag: whether he is here is FLAG_JOHTO_HIDE_RED_IN_MT_SILVER,
@ set when he leaves and cleared by each Hall of Fame (EverGrandeCity_HallOfFame). Losing is a
@ normal whiteout, and he waits.
SilverCaveRoom3_Red::
	lock
	faceplayer
	fadeoutbgm 0
	msgbox SilverCaveRoom3_Text_RedSeen, MSGBOX_DEFAULT
	closemessage
	trainerbattle_no_intro TRAINER_JOHTO_RED1, SilverCaveRoom3_Text_RedWinLoss
	fadeoutbgm 0
	msgbox SilverCaveRoom3_Text_RedSeen, MSGBOX_DEFAULT
	closemessage
	fadescreen FADE_TO_BLACK
	removeobject VAR_LAST_TALKED
	delay 15
	fadescreen FADE_FROM_BLACK
	delay 30
	fadescreen FADE_TO_BLACK
	setrespawn HEAL_LOCATION_JOHTO_SILVER_CAVE_OUTSIDE
	special DittoRedCredits
	waitstate
	releaseall
	end

SilverCaveRoom3_Text_RedSeen:
	.string "…… ……$"

SilverCaveRoom3_Text_RedWinLoss:
	.string "…$"

@ BEGIN ditto:import_crystal_events (generated, do not edit by hand)
@ Crystal's events for SilverCaveRoom3, translated by tools/ditto/import_crystal_events.py.

SilverCaveRoom3_MapScripts::
	.byte 0
@ END ditto:import_crystal_events
