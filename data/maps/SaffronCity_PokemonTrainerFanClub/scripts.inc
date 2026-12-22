
@ The Trainer Fan Club: FireRed's lines from before the player has fans (the fan counting itself
@ is not ported; FireRed buffers a famous TRAINER's name, written out here).
SaffronCity_PokemonTrainerFanClub_EventScript_CrushGirl::
	msgbox SaffronCity_PokemonTrainerFanClub_Text_CrushGirl, MSGBOX_NPC
	end

SaffronCity_PokemonTrainerFanClub_EventScript_LittleGirl::
	msgbox SaffronCity_PokemonTrainerFanClub_Text_LittleGirl, MSGBOX_NPC
	end

SaffronCity_PokemonTrainerFanClub_EventScript_Youngster::
	msgbox SaffronCity_PokemonTrainerFanClub_Text_Youngster, MSGBOX_NPC
	end

SaffronCity_PokemonTrainerFanClub_EventScript_Gentleman::
	msgbox SaffronCity_PokemonTrainerFanClub_Text_Gentleman, MSGBOX_NPC
	end

SaffronCity_PokemonTrainerFanClub_EventScript_Woman::
	msgbox SaffronCity_PokemonTrainerFanClub_Text_Woman, MSGBOX_NPC
	end

SaffronCity_PokemonTrainerFanClub_EventScript_Rocker::
	msgbox SaffronCity_PokemonTrainerFanClub_Text_Rocker, MSGBOX_NPC
	end

SaffronCity_PokemonTrainerFanClub_EventScript_Beauty::
	msgbox SaffronCity_PokemonTrainerFanClub_Text_Beauty, MSGBOX_NPC
	end

SaffronCity_PokemonTrainerFanClub_EventScript_BlackBelt::
	msgbox SaffronCity_PokemonTrainerFanClub_Text_BlackBelt, MSGBOX_NPC
	end


SaffronCity_PokemonTrainerFanClub_Text_CrushGirl:
	.string "I think TRAINERS are so cool when\n"
	.string "they're battling.\p"
	.string "Don't you think so, too?$"

SaffronCity_PokemonTrainerFanClub_Text_LittleGirl:
	.string "I wonder if I can become a cool\n"
	.string "TRAINER one day?$"

SaffronCity_PokemonTrainerFanClub_Text_Youngster:
	.string "BROCK's the last word on cool,\n"
	.string "end of story!\p"
	.string "Now there's a guy who I want to\n"
	.string "be like!$"

SaffronCity_PokemonTrainerFanClub_Text_Gentleman:
	.string "All of us gathered here are fans\n"
	.string "of POKéMON TRAINERS.\p"
	.string "The way they look in battle…\n"
	.string "They are the picture of coolness.\p"
	.string "Perhaps you will be talked about\n"
	.string "here, too, if you keep winning.$"

SaffronCity_PokemonTrainerFanClub_Text_Woman:
	.string "Recently, {KANTO_RIVAL} has been on\n"
	.string "fire.\p"
	.string "The way he battles… It's just \n"
	.string "the way that I like it!$"

SaffronCity_PokemonTrainerFanClub_Text_Rocker:
	.string "LT. SURGE's cool, huh?\n"
	.string "I love the way he talks.\p"
	.string "I'd really relish a chance to meet\n"
	.string "him in person once.$"

SaffronCity_PokemonTrainerFanClub_Text_Beauty:
	.string "Master KOGA is so dignified…\n"
	.string "He is so my type.\p"
	.string "Why can't the others see the\n"
	.string "dignity he simply oozes?$"

SaffronCity_PokemonTrainerFanClub_Text_BlackBelt:
	.string "Hiyah! There is but one TRAINER\n"
	.string "who has my respect.\p"
	.string "And that is none other than my\n"
	.string "MASTER at the FIGHTING DOJO.\p"
	.string "You should become a fan of my\n"
	.string "MASTER like me! Hiyah!$"

@ BEGIN ditto:import_frlg_events (generated, do not edit by hand)
@ FireRed's events for SaffronCity_PokemonTrainerFanClub, translated by tools/ditto/import_frlg_events.py.
@ FireRed map scripts not ported (story state): MAP_SCRIPT_ON_FRAME_TABLE SaffronCity_PokemonTrainerFanClub_OnFrame; MAP_SCRIPT_ON_TRANSITION SaffronCity_PokemonTrainerFanClub_OnTransition

SaffronCity_PokemonTrainerFanClub_MapScripts::
	.byte 0

SaffronCity_PokemonTrainerFanClub_EventScript_PokemonJournalBruno::
	lock
	faceplayer
	msgbox SaffronCity_PokemonTrainerFanClub_PokemonJournal_Text_SpecialFeatureBruno
	release
	end

SaffronCity_PokemonTrainerFanClub_PokemonJournal_Text_SpecialFeatureBruno:
	.string "POKéMON JOURNAL\p"
	.string "Special Feature:\n"
	.string "ELITE FOUR's BRUNO!\p"
	.string "BRUNO apparently joined the ELITE\n"
	.string "FOUR out of his burning ambition to\l"
	.string "battle the best TRAINERS.$"
@ END ditto:import_frlg_events
