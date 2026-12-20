@ BEGIN ditto:import_crystal_events (generated, do not edit by hand)
@ Crystal's events for NationalPark, translated by tools/ditto/import_crystal_events.py.

NationalPark_MapScripts::
	.byte 0

NationalPark_LassScript::
	msgbox NationalPark_LassText, MSGBOX_NPC
	end

NationalPark_PokefanFScript::
	msgbox NationalPark_PokefanFText, MSGBOX_NPC
	end

@ Project Ditto placeholder: needs hand script (gives or checks items: verbosegiveitem; Crystal NationalParkTeacher1Script)
NationalPark_Teacher1Script::
	msgbox NationalPark_Teacher1Text_Placeholder, MSGBOX_NPC
	end

NationalPark_Youngster1Script::
	msgbox NationalPark_Youngster1Text, MSGBOX_NPC
	end

NationalPark_Youngster2Script::
	msgbox NationalPark_Youngster2Text, MSGBOX_NPC
	end

NationalPark_Teacher2Script::
	msgbox NationalPark_Teacher2Text, MSGBOX_NPC
	end

NationalPark_Persian::
	lock
	faceplayer
	playmoncry SPECIES_PERSIAN, CRY_MODE_NORMAL
	msgbox NationalPark_PersianText, MSGBOX_DEFAULT
	waitmoncry
	release
	end

NationalPark_TrainerSchoolboyJack1::
	trainerbattle_single TRAINER_JOHTO_SCHOOLBOY_JACK1, NationalPark_SchoolboyJack1SeenText, NationalPark_SchoolboyJack1BeatenText
	msgbox NationalPark_SchoolboyJackTradeMonText, MSGBOX_AUTOCLOSE
	end

NationalPark_TrainerPokefanfBeverly1::
	trainerbattle_single TRAINER_JOHTO_POKEFANF_BEVERLY1, NationalPark_PokefanfBeverly1SeenText, NationalPark_PokefanfBeverly1BeatenText
	msgbox NationalPark_PokefanBeverlyCuteMonText, MSGBOX_AUTOCLOSE
	end

NationalPark_TrainerPokefanmWilliam::
	trainerbattle_single TRAINER_JOHTO_POKEFANM_WILLIAM, NationalPark_PokefanmWilliamSeenText, NationalPark_PokefanmWilliamBeatenText
	msgbox NationalPark_PokefanmWilliamAfterBattleText, MSGBOX_AUTOCLOSE
	end

NationalPark_TrainerLassKrise::
	trainerbattle_single TRAINER_JOHTO_LASS_KRISE, NationalPark_LassKriseSeenText, NationalPark_LassKriseBeatenText
	msgbox NationalPark_LassKriseAfterBattleText, MSGBOX_AUTOCLOSE
	end

NationalPark_ParlyzHeal::
	finditem ITEM_PARALYZE_HEAL
	end

@ Project Ditto placeholder: needs hand script (cutscene: turnobject; Crystal NationalParkGameboyKidScript)
NationalPark_GameboyKidScript::
	msgbox NationalPark_GameboyKidText_Placeholder, MSGBOX_NPC
	end

NationalPark_RelaxationSquareSign::
	msgbox NationalPark_RelaxationSquareText, MSGBOX_SIGN
	end

NationalPark_BattleNoticeSign::
	msgbox NationalPark_BattleNoticeText, MSGBOX_SIGN
	end

NationalPark_TrainerTipsSign::
	msgbox NationalPark_TrainerTipsText, MSGBOX_SIGN
	end

NationalPark_LassText:
	.string "Look! Check out my bag!\p"
	.string "I printed out my favorites from my\n"
	.string "POKéDEX and stuck them on my bag.$"

NationalPark_PokefanFText:
	.string "This is MAIL I got from my daughter. It\n"
	.string "cheers me up.$"

NationalPark_Teacher1Text_Placeholder:
	.string "Pay attention, please!$"

NationalPark_Youngster1Text:
	.string "I'm playing with stickers I printed from\n"
	.string "my POKéDEX.$"

NationalPark_Youngster2Text:
	.string "I get the other guy's POKéDEX sticker\n"
	.string "if I win.$"

NationalPark_Teacher2Text:
	.string "I take walks in the PARK, but I never go\n"
	.string "into the grass.\p"
	.string "Trainers always want to battle…$"

NationalPark_PersianText:
	.string "PERSIAN: Fufushaa!$"

NationalPark_SchoolboyJack1SeenText:
	.string "The world of POKéMON is deep.\p"
	.string "There are still lots of things we don't\n"
	.string "know.\p"
	.string "But I know more than you do!$"

NationalPark_SchoolboyJack1BeatenText:
	.string "Wha-wha-what?$"

NationalPark_SchoolboyJackTradeMonText:
	.string "There is a lot to learn.\p"
	.string "For example…\p"
	.string "There are {d:NUM_TMS} kinds of TMs.\p"
	.string "Traded POKéMON level up faster.$"

NationalPark_PokefanfBeverly1SeenText:
	.string "My POKéMON are simply darling.\p"
	.string "Let me tell you how proud my darlings\n"
	.string "make me.$"

NationalPark_PokefanfBeverly1BeatenText:
	.string "I can beat you in pride, but…$"

NationalPark_PokefanBeverlyCuteMonText:
	.string "I must say, your POKéMON are quite\n"
	.string "cute, too.$"

NationalPark_PokefanmWilliamSeenText:
	.string "We adore our POKé MON, even if they\n"
	.string "dislike us.\p"
	.string "That's what being a FAN is about.$"

NationalPark_PokefanmWilliamBeatenText:
	.string "M-my POKéMON!$"

NationalPark_PokefanmWilliamAfterBattleText:
	.string "I lost the battle, but my POKéMON win\n"
	.string "the prize for being most lovely.$"

NationalPark_LassKriseSeenText:
	.string "Hello? Why are you staring at me?\p"
	.string "Oh, a battle?$"

NationalPark_LassKriseBeatenText:
	.string "…Hmmm…$"

NationalPark_LassKriseAfterBattleText:
	.string "I thought you were staring at me\n"
	.string "because I'm cute!$"

NationalPark_GameboyKidText_Placeholder:
	.string "I'm printing out my POKéDEX.$"

NationalPark_RelaxationSquareText:
	.string "RELAXATION SQUARE NATIONAL PARK$"

NationalPark_BattleNoticeText:
	.string "What is this notice?\p"
	.string "Please battle only in the grass.\p"
	.string "NATIONAL PARK WARDEN'S OFFICE$"

NationalPark_TrainerTipsText:
	.string "TRAINER TIPS Print out MAIL by opening\n"
	.string "it then pressing START.$"
@ END ditto:import_crystal_events
