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

RadioTower3F_TrainerGruntM7::
	trainerbattle_single TRAINER_JOHTO_GRUNTM_7, RadioTower3F_GruntM7SeenText, RadioTower3F_GruntM7BeatenText
	msgbox RadioTower3F_GruntM7AfterBattleText, MSGBOX_AUTOCLOSE
	end

RadioTower3F_TrainerGruntM8::
	trainerbattle_single TRAINER_JOHTO_GRUNTM_8, RadioTower3F_GruntM8SeenText, RadioTower3F_GruntM8BeatenText
	msgbox RadioTower3F_GruntM8AfterBattleText, MSGBOX_AUTOCLOSE
	end

RadioTower3F_TrainerGruntM9::
	trainerbattle_single TRAINER_JOHTO_GRUNTM_9, RadioTower3F_GruntM9SeenText, RadioTower3F_GruntM9BeatenText
	msgbox RadioTower3F_GruntM9AfterBattleText, MSGBOX_AUTOCLOSE
	end

RadioTower3F_TrainerScientistMarc::
	trainerbattle_single TRAINER_JOHTO_SCIENTIST_MARC, RadioTower3F_ScientistMarcSeenText, RadioTower3F_ScientistMarcBeatenText
	msgbox RadioTower3F_ScientistMarcAfterBattleText, MSGBOX_AUTOCLOSE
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

RadioTower3F_GruntM7SeenText:
	.string "I've been given strict orders.\p"
	.string "I'm to crush anyone who challenges TEAM\n"
	.string "ROCKET!$"

RadioTower3F_GruntM7BeatenText:
	.string "What?!$"

RadioTower3F_GruntM7AfterBattleText:
	.string "I failed in my duties…\p"
	.string "I'll be docked pay for this…$"

RadioTower3F_GruntM8SeenText:
	.string "It feels great ordering POKéMON to\n"
	.string "commit crimes.$"

RadioTower3F_GruntM8BeatenText:
	.string "You're kidding!$"

RadioTower3F_GruntM8AfterBattleText:
	.string "I feel lousy over losing!\p"
	.string "Darn it! I hate useless POKéMON!$"

RadioTower3F_GruntM9SeenText:
	.string "Why did the shutter open? Did you have\n"
	.string "something to do with this?$"

RadioTower3F_GruntM9BeatenText:
	.string "I'm done for!$"

RadioTower3F_GruntM9AfterBattleText:
	.string "What?! You made it past our men in the\n"
	.string "UNDERGROUND?\p"
	.string "How could you?$"

RadioTower3F_ScientistMarcSeenText:
	.string "An unknown child wandering here?\p"
	.string "Who are you?$"

RadioTower3F_ScientistMarcBeatenText:
	.string "Tch! I took you too lightly!$"

RadioTower3F_ScientistMarcAfterBattleText:
	.string "Bwahahaha…\p"
	.string "I can transmit as strong a signal as I\n"
	.string "need from here.$"

RadioTower3F_PersonnelSignText:
	.string "3F PERSONNEL$"

RadioTower3F_PokemonMusicSignText:
	.string "POKéMON MUSIC with Host DJ BEN$"

RadioTower3F_CardKeySlotText_Placeholder:
	.string "It's the CARD KEY slot.$"
@ END ditto:import_crystal_events
