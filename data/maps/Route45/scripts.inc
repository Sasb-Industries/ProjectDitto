@ Project Ditto: Crystal's Camper Quentin is a talk-to trainer with no sight line.
Route45_TrainerCamperQuentin::
	trainerbattle_single TRAINER_JOHTO_CAMPER_QUENTIN, Route45_Text_QuentinSeen, Route45_Text_QuentinBeaten
	msgbox Route45_Text_QuentinAfter, MSGBOX_AUTOCLOSE
	end

Route45_Text_QuentinSeen:
	.string "I'm really, really tough!$"

Route45_Text_QuentinBeaten:
	.string "I was tough at the BATTLE TOWER…$"

Route45_Text_QuentinAfter:
	.string "Have you been to the BATTLE TOWER?\p"
	.string "I never, ever lose there, but…$"

@ Project Ditto: Jirachi's wishes (data/scripts/ditto_wishes.inc).
Route45_DittoWishSpot::
	goto DittoWish_EventScript_JohtoSpot

@ BEGIN ditto:import_crystal_events (generated, do not edit by hand)
@ Crystal's events for Route45, translated by tools/ditto/import_crystal_events.py.

Route45_MapScripts::
	.byte 0

Route45_TrainerHikerErik::
	trainerbattle_single TRAINER_JOHTO_HIKER_ERIK, Route45_HikerErikSeenText, Route45_HikerErikBeatenText
	msgbox Route45_HikerErikAfterBattleText, MSGBOX_AUTOCLOSE
	end

Route45_TrainerHikerMichael::
	trainerbattle_single TRAINER_JOHTO_HIKER_MICHAEL, Route45_HikerMichaelSeenText, Route45_HikerMichaelBeatenText
	msgbox Route45_HikerMichaelAfterBattleText, MSGBOX_AUTOCLOSE
	end

Route45_TrainerHikerParry::
	trainerbattle_single TRAINER_JOHTO_HIKER_PARRY3, Route45_HikerParry3SeenText, Route45_HikerParry3BeatenText
	msgbox Route45_HikerParryAfterBattleText, MSGBOX_AUTOCLOSE
	end

Route45_TrainerHikerTimothy::
	trainerbattle_single TRAINER_JOHTO_HIKER_TIMOTHY, Route45_HikerTimothySeenText, Route45_HikerTimothyBeatenText
	msgbox Route45_HikerTimothyAfterBattleText, MSGBOX_AUTOCLOSE
	end

Route45_TrainerBlackbeltKenji::
	trainerbattle_single TRAINER_JOHTO_BLACKBELT_T_KENJI3, Route45_BlackbeltKenji3SeenText, Route45_BlackbeltKenji3BeatenText
	msgbox Route45_BlackbeltKenjiAfterBattleText, MSGBOX_AUTOCLOSE
	end

Route45_TrainerCooltrainermRyan::
	trainerbattle_single TRAINER_JOHTO_COOLTRAINERM_RYAN, Route45_CooltrainermRyanSeenText, Route45_CooltrainermRyanBeatenText
	msgbox Route45_CooltrainermRyanAfterBattleText, MSGBOX_AUTOCLOSE
	end

Route45_TrainerCooltrainerfKelly::
	trainerbattle_single TRAINER_JOHTO_COOLTRAINERF_KELLY, Route45_CooltrainerfKellySeenText, Route45_CooltrainerfKellyBeatenText
	msgbox Route45_CooltrainerfKellyAfterBattleText, MSGBOX_AUTOCLOSE
	end

Route45_FruitTree::
	setvar VAR_0x8008, ITEM_LEPPA_BERRY
	setvar VAR_0x8009, FALSE
	call_if_set FLAG_DAILY_JOHTO_FRUIT_ROUTE_45, Route45_FruitTree_PickedToday
	goto Route45_FruitTree_Bears

Route45_FruitTree_Bears::
	call DittoJohto_EventScript_FruitTree
	goto_if_eq VAR_RESULT, TRUE, Route45_FruitTree_Picked
	end

Route45_FruitTree_Picked::
	setflag FLAG_DAILY_JOHTO_FRUIT_ROUTE_45
	end

Route45_FruitTree_PickedToday::
	setvar VAR_0x8009, TRUE
	return

Route45_Nugget::
	finditem ITEM_NUGGET
	end

Route45_Revive::
	finditem ITEM_MAX_REVIVE
	end

Route45_Elixer::
	finditem ITEM_MAX_ELIXIR
	end

Route45_MaxPotion::
	finditem ITEM_MAX_POTION
	end

Route45_Sign::
	msgbox Route45_SignText, MSGBOX_SIGN
	end

Route45_HikerErikSeenText:
	.string "Be prepared for anything!\p"
	.string "Let me see if your POKéMON have been\n"
	.string "raised properly!$"

Route45_HikerErikBeatenText:
	.string "Oh, I lost that!$"

Route45_HikerErikAfterBattleText:
	.string "I'll head back to BLACKTHORN's ICE PATH\n"
	.string "and train some more.$"

Route45_HikerMichaelSeenText:
	.string "Yo! You're spunky! But you know what?\p"
	.string "When it comes to sheer spunkiness, I'm\n"
	.string "the man!$"

Route45_HikerMichaelBeatenText:
	.string "My POKéMON weren't spunky enough!$"

Route45_HikerMichaelAfterBattleText:
	.string "Boy, do I love HP UP! Mmmm, yum!\p"
	.string "I keep drinking my POKéMON's!\p"
	.string "I can't help it!$"

Route45_HikerParry3SeenText:
	.string "My POKéMON are power packed!$"

Route45_HikerParry3BeatenText:
	.string "Wahahah! I'm the big loser!$"

Route45_HikerParryAfterBattleText:
	.string "I'm not much good at thinking, see?\p"
	.string "So, I just plow ahead with power!$"

Route45_HikerTimothySeenText:
	.string "Why do I climb mountains?\p"
	.string "Because they're there.\p"
	.string "Why do I train POKéMON?\p"
	.string "Because they're there!$"

Route45_HikerTimothyBeatenText:
	.string "Losses… They're there too!$"

Route45_HikerTimothyAfterBattleText:
	.string "The best thing to ever happen to me was\n"
	.string "discovering POKéMON.$"

Route45_BlackbeltKenji3SeenText:
	.string "I was training here alone.\p"
	.string "Behold the fruits of my labor!$"

Route45_BlackbeltKenji3BeatenText:
	.string "Waaaargh!$"

Route45_BlackbeltKenjiAfterBattleText:
	.string "This calls for extreme measures.\p"
	.string "I must take to the hills and train in\n"
	.string "solitude.$"

Route45_CooltrainermRyanSeenText:
	.string "What are your thoughts on raising\n"
	.string "POKéMON?$"

Route45_CooltrainermRyanBeatenText:
	.string "You've won my respect.$"

Route45_CooltrainermRyanAfterBattleText:
	.string "I see you're raising your POKéMON with\n"
	.string "care.\p"
	.string "The bond you build will save you in\n"
	.string "tough situations.$"

Route45_CooltrainerfKellySeenText:
	.string "What is your battle strategy?\p"
	.string "It is foolish to use strong moves\n"
	.string "indiscriminately.$"

Route45_CooltrainerfKellyBeatenText:
	.string "Fine. I lost.$"

Route45_CooltrainerfKellyAfterBattleText:
	.string "I'm not in favor of overly powerful\n"
	.string "moves.\p"
	.string "I want to win, but I also don't want to\n"
	.string "harm POKéMON.$"

Route45_SignText:
	.string "ROUTE 45\n"
	.string "MOUNTAIN RD. AHEAD$"
@ END ditto:import_crystal_events
