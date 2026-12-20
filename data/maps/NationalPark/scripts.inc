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

@ Project Ditto placeholder: needs hand script (trainer (phase 2); Crystal TrainerSchoolboyJack1)
NationalPark_TrainerSchoolboyJack1::
	msgbox NationalPark_SchoolboyJack1SeenText_Placeholder, MSGBOX_NPC
	end

@ Project Ditto placeholder: needs hand script (trainer (phase 2); Crystal TrainerPokefanfBeverly1)
NationalPark_TrainerPokefanfBeverly1::
	msgbox NationalPark_PokefanfBeverly1SeenText_Placeholder, MSGBOX_NPC
	end

@ Project Ditto placeholder: needs hand script (trainer (phase 2); Crystal TrainerPokefanmWilliam)
NationalPark_TrainerPokefanmWilliam::
	msgbox NationalPark_PokefanmWilliamSeenText_Placeholder, MSGBOX_NPC
	end

@ Project Ditto placeholder: needs hand script (trainer (phase 2); Crystal TrainerLassKrise)
NationalPark_TrainerLassKrise::
	msgbox NationalPark_LassKriseSeenText_Placeholder, MSGBOX_NPC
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
	.string "I printed out my favorites from my\p"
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
	.string "I take walks in the PARK, but I\p"
	.string "never go into the grass.\p"
	.string "Trainers always want to battle…$"

NationalPark_PersianText:
	.string "PERSIAN: Fufushaa!$"

NationalPark_SchoolboyJack1SeenText_Placeholder:
	.string "The world of POKéMON is deep.$"

NationalPark_PokefanfBeverly1SeenText_Placeholder:
	.string "My POKéMON are simply darling.$"

NationalPark_PokefanmWilliamSeenText_Placeholder:
	.string "We adore our POKé MON, even if they\n"
	.string "dislike us.$"

NationalPark_LassKriseSeenText_Placeholder:
	.string "Hello? Why are you staring at me?$"

NationalPark_GameboyKidText_Placeholder:
	.string "I'm printing out my POKéDEX.$"

NationalPark_RelaxationSquareText:
	.string "RELAXATION SQUARE NATIONAL PARK$"

NationalPark_BattleNoticeText:
	.string "What is this notice?\p"
	.string "Please battle only in the grass.\p"
	.string "NATIONAL PARK WARDEN'S OFFICE$"

NationalPark_TrainerTipsText:
	.string "TRAINER TIPS\p"
	.string "Print out MAIL by opening it then\n"
	.string "pressing START.$"
@ END ditto:import_crystal_events
