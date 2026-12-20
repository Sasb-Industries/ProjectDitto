GoldenrodGameCorner_MapScripts::
	.byte 0

@ BEGIN ditto:import_crystal_events (generated, do not edit by hand)
@ Crystal's events for GoldenrodGameCorner, translated by tools/ditto/import_crystal_events.py.
@ Crystal map callback not ported: MAPCALLBACK_OBJECTS, GoldenrodGameCornerMoveTutorCallback

@ Project Ditto placeholder: needs hand script (standard script GameCornerCoinVendorScript; Crystal GoldenrodGameCornerCoinVendorScript)
GoldenrodGameCorner_CoinVendorScript::
	end

@ Project Ditto placeholder: needs hand script (gift Pokemon: givepoke; Crystal GoldenrodGameCornerTMVendorScript)
GoldenrodGameCorner_TMVendorScript::
	msgbox GoldenrodGameCorner_PrizeVendorIntroText_Placeholder, MSGBOX_NPC
	end

@ Project Ditto placeholder: needs hand script (gift Pokemon: givepoke; Crystal GoldenrodGameCornerPrizeMonVendorScript)
GoldenrodGameCorner_PrizeMonVendorScript::
	msgbox GoldenrodGameCorner_PrizeVendorIntroText_Placeholder, MSGBOX_NPC
	end

@ Project Ditto placeholder: needs hand script (time of day (DAY); Crystal GoldenrodGameCornerPharmacistScript)
GoldenrodGameCorner_PharmacistScript::
	end

@ Project Ditto placeholder: needs hand script (cutscene: turnobject; Crystal GoldenrodGameCornerPokefanM1Script)
GoldenrodGameCorner_PokefanM1Script::
	end

@ Project Ditto placeholder: needs hand script (cutscene: turnobject; Crystal GoldenrodGameCornerCooltrainerMScript)
GoldenrodGameCorner_CooltrainerMScript::
	end

@ Project Ditto placeholder: needs hand script (cutscene: turnobject; Crystal GoldenrodGameCornerPokefanFScript)
GoldenrodGameCorner_PokefanFScript::
	msgbox GoldenrodGameCorner_PokefanFText_Placeholder, MSGBOX_NPC
	end

GoldenrodGameCorner_CooltrainerFScript::
	msgbox GoldenrodGameCorner_CooltrainerFText, MSGBOX_NPC
	end

@ Project Ditto placeholder: needs hand script (cutscene: turnobject; Crystal GoldenrodGameCornerGentlemanScript)
GoldenrodGameCorner_GentlemanScript::
	msgbox GoldenrodGameCorner_GentlemanText_Placeholder, MSGBOX_NPC
	end

@ Project Ditto placeholder: needs hand script (text with buffered strings; Crystal GoldenrodGameCornerPokefanM2Script)
GoldenrodGameCorner_PokefanM2Script::
	end

@ Project Ditto placeholder: needs hand script (cutscene: turnobject; Crystal MoveTutorInsideScript)
GoldenrodGameCorner_MoveTutorInsideScript::
	msgbox GoldenrodGameCorner_MoveTutorInsideText_Placeholder, MSGBOX_NPC
	end

@ Project Ditto placeholder: needs hand script (Crystal special: special SlotMachine; Crystal GoldenrodGameCornerSlotsMachineScript)
GoldenrodGameCorner_SlotsMachineScript::
	end

@ Project Ditto placeholder: needs hand script (Crystal special: special SlotMachine; Crystal GoldenrodGameCornerLuckySlotsMachineScript)
GoldenrodGameCorner_LuckySlotsMachineScript::
	end

@ Project Ditto placeholder: needs hand script (Crystal special: special CardFlip; Crystal GoldenrodGameCornerCardFlipMachineScript)
GoldenrodGameCorner_CardFlipMachineScript::
	end

GoldenrodGameCorner_LeftTheirDrinkScript::
	msgbox GoldenrodGameCorner_LeftTheirDrinkText, MSGBOX_SIGN
	end

GoldenrodGameCorner_PrizeVendorIntroText_Placeholder:
	.string "Welcome!$"

GoldenrodGameCorner_PokefanFText_Placeholder:
	.string "Card flip…$"

GoldenrodGameCorner_CooltrainerFText:
	.string "I won't quit until I win!$"

GoldenrodGameCorner_GentlemanText_Placeholder:
	.string "I taught BLIZZARD to my POKéMON.$"

GoldenrodGameCorner_MoveTutorInsideText_Placeholder:
	.string "Wahahah! The coins keep rolling in!$"

GoldenrodGameCorner_LeftTheirDrinkText:
	.string "Someone left their drink.\p"
	.string "It smells sweet.$"
@ END ditto:import_crystal_events
