@ Project Ditto: area 4. POKEFAN JAIME battles only at night (as Crystal).
Route39_TrainerPokefanfJaime::
	lock
	faceplayer
	goto_if_defeated TRAINER_JOHTO_POKEFANF_JAIME, Route39_JaimeAfter
	gettimeofday
	goto_if_ne VAR_RESULT, TIME_NIGHT, Route39_JaimeNotNight
	msgbox Route39_Text_JaimeSeen, MSGBOX_DEFAULT
	trainerbattle_no_intro TRAINER_JOHTO_POKEFANF_JAIME, Route39_Text_JaimeBeaten
	release
	end

Route39_JaimeAfter:
	msgbox Route39_Text_JaimeAfter, MSGBOX_DEFAULT
	release
	end

Route39_JaimeNotNight:
	msgbox Route39_Text_JaimeHope, MSGBOX_DEFAULT
	release
	end

Route39_Text_JaimeSeen:
	.string "You came at just the right time.\p"
	.string "Let's battle.$"

Route39_Text_JaimeBeaten:
	.string "Oh, how disappointing…$"

Route39_Text_JaimeAfter:
	.string "I met my MEOWTH at night, right here\n"
	.string "on ROUTE 39.\p"
	.string "I'm not sure why, but it seems to like\n"
	.string "it when I train here.\p"
	.string "It seems to become friendlier by\n"
	.string "training here than anywhere else.$"

Route39_Text_JaimeHope:
	.string "Ufufufu… I hope it gets dark soon.$"

@ BEGIN ditto:import_crystal_events (generated, do not edit by hand)
@ Crystal's events for Route39, translated by tools/ditto/import_crystal_events.py.

Route39_MapScripts::
	.byte 0

Route39_TrainerSailorEugene::
	trainerbattle_single TRAINER_JOHTO_SAILOR_EUGENE, Route39_SailorEugeneSeenText, Route39_SailorEugeneBeatenText
	msgbox Route39_SailorEugeneAfterBattleText, MSGBOX_AUTOCLOSE
	end

Route39_TrainerPokefanmDerek::
	trainerbattle_single TRAINER_JOHTO_POKEFANM_DEREK1, Route39_PokefanmDerekSeenText, Route39_PokefanmDerekBeatenText
	msgbox Route39_PokefanMDerekText_NotBragging, MSGBOX_AUTOCLOSE
	end

Route39_TrainerPokefanfRuth::
	trainerbattle_single TRAINER_JOHTO_POKEFANF_RUTH, Route39_PokefanfRuthSeenText, Route39_PokefanfRuthBeatenText
	msgbox Route39_PokefanfRuthAfterBattleText, MSGBOX_AUTOCLOSE
	end

Route39_Miltank::
	lock
	playmoncry SPECIES_MILTANK, CRY_MODE_NORMAL
	msgbox Route39_MiltankText, MSGBOX_DEFAULT
	waitmoncry
	release
	end

Route39_TrainerPsychicNorman::
	trainerbattle_single TRAINER_JOHTO_PSYCHIC_T_NORMAN, Route39_PsychicNormanSeenText, Route39_PsychicNormanBeatenText
	msgbox Route39_PsychicNormanAfterBattleText, MSGBOX_AUTOCLOSE
	end

Route39_FruitTree::
	setvar VAR_0x8008, ITEM_CHESTO_BERRY
	setvar VAR_0x8009, FALSE
	call_if_set FLAG_DAILY_JOHTO_FRUIT_ROUTE_39, Route39_FruitTree_PickedToday
	goto Route39_FruitTree_Bears

Route39_FruitTree_Bears::
	call DittoJohto_EventScript_FruitTree
	goto_if_eq VAR_RESULT, TRUE, Route39_FruitTree_Picked
	end

Route39_FruitTree_Picked::
	setflag FLAG_DAILY_JOHTO_FRUIT_ROUTE_39
	end

Route39_FruitTree_PickedToday::
	setvar VAR_0x8009, TRUE
	return

Route39_TrainerTips::
	msgbox Route39_TrainerTipsText, MSGBOX_SIGN
	end

Route39_MoomooFarmSign::
	msgbox Route39_MoomooFarmSignText, MSGBOX_SIGN
	end

Route39_Sign::
	msgbox Route39_SignText, MSGBOX_SIGN
	end

Route39_SailorEugeneSeenText:
	.string "I just got back to OLIVINE.\p"
	.string "So how about a POKéMON battle?$"

Route39_SailorEugeneBeatenText:
	.string "Awaaargh!$"

Route39_SailorEugeneAfterBattleText:
	.string "My POKéMON were caught and raised\n"
	.string "overseas.\p"
	.string "They're my companions on those long\n"
	.string "voyages.$"

Route39_PokefanmDerekSeenText:
	.string "This is a good time to brag about my\n"
	.string "PIKACHU!$"

Route39_PokefanmDerekBeatenText:
	.string "I had no time to show off PIKACHU…$"

Route39_PokefanMDerekText_NotBragging:
	.string "I'm not listening to your bragging!\p"
	.string "We POKé FANS have a policy of not\n"
	.string "listening to other people brag!$"

Route39_PokefanfRuthSeenText:
	.string "Such darling POKéMON.\p"
	.string "Let's show our POKéMON together at the\n"
	.string "same time.$"

Route39_PokefanfRuthBeatenText:
	.string "I don't mind losing.$"

Route39_PokefanfRuthAfterBattleText:
	.string "Do you know about baby POKéMON?\p"
	.string "I bet they're just adorable!$"

Route39_MiltankText:
	.string "MILTANK: Mooo!$"

Route39_PsychicNormanSeenText:
	.string "Let me see what your POKéMON are\n"
	.string "capable of.$"

Route39_PsychicNormanBeatenText:
	.string "Ooh, your POKéMON have potential.$"

Route39_PsychicNormanAfterBattleText:
	.string "You know how POKéMON have different\n"
	.string "abilities?\p"
	.string "People are like that too. Everyone has\n"
	.string "different potential.$"

Route39_TrainerTipsText:
	.string "TRAINER TIPS\p"
	.string "Use HEADBUTT on trees to shake\n"
	.string "POKéMON out.\p"
	.string "Different kinds of POKéMON drop out of\n"
	.string "trees.\p"
	.string "Use HEADBUTT on any tree you see!$"

Route39_MoomooFarmSignText:
	.string "MOOMOO FARM\p"
	.string "Enjoy Our Fresh and Tasty Milk$"

Route39_SignText:
	.string "ROUTE 39\p"
	.string "OLIVINE CITY - ECRUTEAK CITY$"
@ END ditto:import_crystal_events
