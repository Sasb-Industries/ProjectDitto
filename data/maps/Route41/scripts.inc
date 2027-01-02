@ Project Ditto: NEW LINE for Sasha's review (there is no STARYU on Route 41)
Route41_SwimmerfWendySeenText:
	.string "CHINCHOU blink just under the\n"
	.string "water's surface.$"

@ Project Ditto: NEW LINE for Sasha's review (there is no STARYU on Route 41)
Route41_SwimmerfWendyAfterBattleText:
	.string "Their lights all flash at the same\n"
	.string "time.\p"
	.string "It's so beautiful, it's scary.$"

@ BEGIN ditto:import_crystal_events (generated, do not edit by hand)
@ Crystal's events for Route41, translated by tools/ditto/import_crystal_events.py.

Route41_MapScripts::
	.byte 0

Route41_TrainerSwimmermCharlie::
	trainerbattle_single TRAINER_JOHTO_SWIMMERM_CHARLIE, Route41_SwimmermCharlieSeenText, Route41_SwimmermCharlieBeatenText
	msgbox Route41_SwimmermCharlieAfterBattleText, MSGBOX_AUTOCLOSE
	end

Route41_TrainerSwimmermGeorge::
	trainerbattle_single TRAINER_JOHTO_SWIMMERM_GEORGE, Route41_SwimmermGeorgeSeenText, Route41_SwimmermGeorgeBeatenText
	msgbox Route41_SwimmermGeorgeAfterBattleText, MSGBOX_AUTOCLOSE
	end

Route41_TrainerSwimmermBerke::
	trainerbattle_single TRAINER_JOHTO_SWIMMERM_BERKE, Route41_SwimmermBerkeSeenText, Route41_SwimmermBerkeBeatenText
	msgbox Route41_SwimmermBerkeAfterBattleText, MSGBOX_AUTOCLOSE
	end

Route41_TrainerSwimmermKirk::
	trainerbattle_single TRAINER_JOHTO_SWIMMERM_KIRK, Route41_SwimmermKirkSeenText, Route41_SwimmermKirkBeatenText
	msgbox Route41_SwimmermKirkAfterBattleText, MSGBOX_AUTOCLOSE
	end

Route41_TrainerSwimmermMathew::
	trainerbattle_single TRAINER_JOHTO_SWIMMERM_MATHEW, Route41_SwimmermMathewSeenText, Route41_SwimmermMathewBeatenText
	msgbox Route41_SwimmermMathewAfterBattleText, MSGBOX_AUTOCLOSE
	end

Route41_TrainerSwimmerfKaylee::
	trainerbattle_single TRAINER_JOHTO_SWIMMERF_KAYLEE, Route41_SwimmerfKayleeSeenText, Route41_SwimmerfKayleeBeatenText
	msgbox Route41_SwimmerfKayleeAfterBattleText, MSGBOX_AUTOCLOSE
	end

Route41_TrainerSwimmerfSusie::
	trainerbattle_single TRAINER_JOHTO_SWIMMERF_SUSIE, Route41_SwimmerfSusieSeenText, Route41_SwimmerfSusieBeatenText
	msgbox Route41_SwimmerfSusieAfterBattleText, MSGBOX_AUTOCLOSE
	end

Route41_TrainerSwimmerfDenise::
	trainerbattle_single TRAINER_JOHTO_SWIMMERF_DENISE, Route41_SwimmerfDeniseSeenText, Route41_SwimmerfDeniseBeatenText
	msgbox Route41_SwimmerfDeniseAfterBattleText, MSGBOX_AUTOCLOSE
	end

Route41_TrainerSwimmerfKara::
	trainerbattle_single TRAINER_JOHTO_SWIMMERF_KARA, Route41_SwimmerfKaraSeenText, Route41_SwimmerfKaraBeatenText
	msgbox Route41_SwimmerfKaraAfterBattleText, MSGBOX_AUTOCLOSE
	end

Route41_TrainerSwimmerfWendy::
	trainerbattle_single TRAINER_JOHTO_SWIMMERF_WENDY, Route41_SwimmerfWendySeenText, Route41_SwimmerfWendyBeatenText
	msgbox Route41_SwimmerfWendyAfterBattleText, MSGBOX_AUTOCLOSE
	end

Route41_SwimmermCharlieSeenText:
	.string "The water's warm here. I'm loose and\n"
	.string "limber.\p"
	.string "Sure, I'll take you on!$"

Route41_SwimmermCharlieBeatenText:
	.string "Yikes! I've got prune skin!$"

Route41_SwimmermCharlieAfterBattleText:
	.string "Isn't it relaxing just floating like\n"
	.string "this?$"

Route41_SwimmermGeorgeSeenText:
	.string "I'm a bit tired. If I win, lend me your\n"
	.string "POKéMON.$"

Route41_SwimmermGeorgeBeatenText:
	.string "Pant, pant…$"

Route41_SwimmermGeorgeAfterBattleText:
	.string "It's so far to CIANWOOD.\p"
	.string "But it's no easy return trip to OLIVINE\n"
	.string "either.\p"
	.string "What should I do?$"

Route41_SwimmermBerkeSeenText:
	.string "See those islands that are blocked by\n"
	.string "whirlpools?\p"
	.string "There just has to be a secret!$"

Route41_SwimmermBerkeBeatenText:
	.string "What's the secret to your strength?$"

Route41_SwimmermBerkeAfterBattleText:
	.string "It was a dark and stormy night…\p"
	.string "I saw this giant POKéMON flying from\n"
	.string "the islands.\p"
	.string "It was scattering feathers from its\n"
	.string "silver wings.$"

Route41_SwimmermKirkSeenText:
	.string "The waves are wild here.\p"
	.string "They tire you out while you swim.$"

Route41_SwimmermKirkBeatenText:
	.string "I'm beat!$"

Route41_SwimmermKirkAfterBattleText:
	.string "The currents keep me from reaching\n"
	.string "that island.$"

Route41_SwimmermMathewSeenText:
	.string "Are you seeking the secrets of WHIRL\n"
	.string "ISLANDS?$"

Route41_SwimmermMathewBeatenText:
	.string "Ooh, you've got great endurance!$"

Route41_SwimmermMathewAfterBattleText:
	.string "A secret about WHIRL ISLANDS…\p"
	.string "It's pitch-black inside!$"

Route41_SwimmerfKayleeSeenText:
	.string "I'm on my way to WHIRL ISLANDS.\p"
	.string "I'm going exploring with friends.$"

Route41_SwimmerfKayleeBeatenText:
	.string "Is that how you do it?$"

Route41_SwimmerfKayleeAfterBattleText:
	.string "There's supposed to be a big POKéMON\n"
	.string "deep beneath WHIRL ISLANDS.\p"
	.string "I wonder what it could be?$"

Route41_SwimmerfSusieSeenText:
	.string "You look so elegant, riding your\n"
	.string "POKéMON.$"

Route41_SwimmerfSusieBeatenText:
	.string "I'm crushed…$"

Route41_SwimmerfSusieAfterBattleText:
	.string "Wasn't there a hit song about a boy\n"
	.string "riding a LAPRAS?$"

Route41_SwimmerfDeniseSeenText:
	.string "The weather is so beautiful, I'm in a\n"
	.string "daze!$"

Route41_SwimmerfDeniseBeatenText:
	.string "Ohhh!$"

Route41_SwimmerfDeniseAfterBattleText:
	.string "A sunburn is the worst for skin.\p"
	.string "But I don't use a sunblock.\p"
	.string "I won't pollute the water.$"

Route41_SwimmerfKaraSeenText:
	.string "If you need to rest, just tread water.\p"
	.string "You'll get your wind back, so you can\n"
	.string "keep on going strong.$"

Route41_SwimmerfKaraBeatenText:
	.string "Oh! You have more energy than I do.$"

Route41_SwimmerfKaraAfterBattleText:
	.string "I heard roars from deep inside the\n"
	.string "ISLANDS.$"

Route41_SwimmerfWendyBeatenText:
	.string "Oh, dear…$"
@ END ditto:import_crystal_events
