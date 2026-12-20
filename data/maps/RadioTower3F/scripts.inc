@ BEGIN ditto:import_crystal_events (generated, do not edit by hand)
@ Crystal's events for RadioTower3F, translated by tools/ditto/import_crystal_events.py.
@ Crystal map callback not ported: MAPCALLBACK_TILES, RadioTower3FCardKeyShutterCallback

RadioTower3F_MapScripts::
	.byte 0

RadioTower3F_SuperNerdScript::
	msgbox RadioTower3F_SuperNerdText, MSGBOX_NPC
	end

@ Project Ditto placeholder: needs hand script (depends on story state: checkevent; Crystal RadioTower3FGymGuideScript)
RadioTower3F_GymGuideScript::
	msgbox RadioTower3F_GymGuideText_Rockets_Placeholder, MSGBOX_NPC
	end

@ Project Ditto placeholder: needs hand script (gives or checks items: verbosegiveitem; Crystal RadioTower3FCooltrainerFScript)
RadioTower3F_CooltrainerFScript::
	msgbox RadioTower3F_CooltrainerFPleaseSaveDirectorText_Placeholder, MSGBOX_NPC
	end

@ Project Ditto placeholder: needs hand script (trainer (phase 2); Crystal TrainerGruntM7)
RadioTower3F_TrainerGruntM7::
	msgbox RadioTower3F_GruntM7SeenText_Placeholder, MSGBOX_NPC
	end

@ Project Ditto placeholder: needs hand script (trainer (phase 2); Crystal TrainerGruntM8)
RadioTower3F_TrainerGruntM8::
	msgbox RadioTower3F_GruntM8SeenText_Placeholder, MSGBOX_NPC
	end

@ Project Ditto placeholder: needs hand script (trainer (phase 2); Crystal TrainerGruntM9)
RadioTower3F_TrainerGruntM9::
	msgbox RadioTower3F_GruntM9SeenText_Placeholder, MSGBOX_NPC
	end

@ Project Ditto placeholder: needs hand script (trainer (phase 2); Crystal TrainerScientistMarc)
RadioTower3F_TrainerScientistMarc::
	msgbox RadioTower3F_ScientistMarcSeenText_Placeholder, MSGBOX_NPC
	end

RadioTower3F_PersonnelSign::
	msgbox RadioTower3F_PersonnelSignText, MSGBOX_SIGN
	end

RadioTower3F_PokemonMusicSign::
	msgbox RadioTower3F_PokemonMusicSignText, MSGBOX_SIGN
	end

@ Project Ditto placeholder: needs hand script (gives or checks items: checkitem; Crystal CardKeySlotScript)
RadioTower3F_CardKeySlotScript::
	msgbox RadioTower3F_CardKeySlotText_Placeholder, MSGBOX_SIGN
	end

RadioTower3F_SuperNerdText:
	.string "We have recordings of the cries of all\n"
	.string "POKéMON that have been found.\p"
	.string "We must have about 200 kinds.$"

RadioTower3F_GymGuideText_Rockets_Placeholder:
	.string "To trainers, POKé MON are their beloved\n"
	.string "partners.$"

RadioTower3F_CooltrainerFPleaseSaveDirectorText_Placeholder:
	.string "The TEAM ROCKET boss has locked\n"
	.string "himself in.$"

RadioTower3F_GruntM7SeenText_Placeholder:
	.string "I've been given strict orders.$"

RadioTower3F_GruntM8SeenText_Placeholder:
	.string "It feels great ordering POKéMON to\n"
	.string "commit crimes.$"

RadioTower3F_GruntM9SeenText_Placeholder:
	.string "Why did the shutter open? Did you have\n"
	.string "something to do with this?$"

RadioTower3F_ScientistMarcSeenText_Placeholder:
	.string "An unknown child wandering here?$"

RadioTower3F_PersonnelSignText:
	.string "3F PERSONNEL$"

RadioTower3F_PokemonMusicSignText:
	.string "POKéMON MUSIC with Host DJ BEN$"

RadioTower3F_CardKeySlotText_Placeholder:
	.string "It's the CARD KEY slot.$"
@ END ditto:import_crystal_events
