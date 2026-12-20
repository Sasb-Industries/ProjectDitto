@ BEGIN ditto:import_frlg_events (generated, do not edit by hand)
@ FireRed's events for SaffronCity_PokemonTrainerFanClub, translated by tools/ditto/import_frlg_events.py.
@ FireRed map scripts not ported (story state): MAP_SCRIPT_ON_FRAME_TABLE SaffronCity_PokemonTrainerFanClub_OnFrame; MAP_SCRIPT_ON_TRANSITION SaffronCity_PokemonTrainerFanClub_OnTransition

SaffronCity_PokemonTrainerFanClub_MapScripts::
	.byte 0

@ Project Ditto placeholder: needs hand script (Fan Club: special Script_BufferFanClubTrainerName; FireRed SaffronCity_PokemonTrainerFanClub_EventScript_CrushGirl)
SaffronCity_PokemonTrainerFanClub_EventScript_CrushGirl::
	msgbox SaffronCity_PokemonTrainerFanClub_Text_WasYourFanNotAnymore_Placeholder, MSGBOX_NPC
	end

@ Project Ditto placeholder: needs hand script (Fan Club: special Script_BufferFanClubTrainerName; FireRed SaffronCity_PokemonTrainerFanClub_EventScript_LittleGirl)
SaffronCity_PokemonTrainerFanClub_EventScript_LittleGirl::
	msgbox SaffronCity_PokemonTrainerFanClub_Text_WantToBeLikeSabrina_Placeholder, MSGBOX_NPC
	end

@ Project Ditto placeholder: needs hand script (Fan Club: special Script_BufferFanClubTrainerName; FireRed SaffronCity_PokemonTrainerFanClub_EventScript_Youngster)
SaffronCity_PokemonTrainerFanClub_EventScript_Youngster::
	msgbox SaffronCity_PokemonTrainerFanClub_Text_BrocksMyHero_Placeholder, MSGBOX_NPC
	end

@ Project Ditto placeholder: needs hand script (Fan Club: special Script_BufferFanClubTrainerName; FireRed SaffronCity_PokemonTrainerFanClub_EventScript_Gentleman)
SaffronCity_PokemonTrainerFanClub_EventScript_Gentleman::
	msgbox SaffronCity_PokemonTrainerFanClub_Text_HmmAndYouAre_Placeholder, MSGBOX_NPC
	end

@ Project Ditto placeholder: needs hand script (Fan Club: special Script_BufferFanClubTrainerName; FireRed SaffronCity_PokemonTrainerFanClub_EventScript_Woman)
SaffronCity_PokemonTrainerFanClub_EventScript_Woman::
	msgbox SaffronCity_PokemonTrainerFanClub_Text_TrainerHasBeenOnFire_Placeholder, MSGBOX_NPC
	end

@ Project Ditto placeholder: needs hand script (Fan Club: special Script_BufferFanClubTrainerName; FireRed SaffronCity_PokemonTrainerFanClub_EventScript_Rocker)
SaffronCity_PokemonTrainerFanClub_EventScript_Rocker::
	msgbox SaffronCity_PokemonTrainerFanClub_Text_LoveWayTrainerTalks_Placeholder, MSGBOX_NPC
	end

@ Project Ditto placeholder: needs hand script (Fan Club: special Script_BufferFanClubTrainerName; FireRed SaffronCity_PokemonTrainerFanClub_EventScript_Beauty)
SaffronCity_PokemonTrainerFanClub_EventScript_Beauty::
	msgbox SaffronCity_PokemonTrainerFanClub_Text_WhyCantOthersSeeMastersDignity_Placeholder, MSGBOX_NPC
	end

@ Project Ditto placeholder: needs hand script (Fan Club: special Script_BufferFanClubTrainerName; FireRed SaffronCity_PokemonTrainerFanClub_EventScript_BlackBelt)
SaffronCity_PokemonTrainerFanClub_EventScript_BlackBelt::
	msgbox SaffronCity_PokemonTrainerFanClub_Text_OnlyMasterHasMyRespect_Placeholder, MSGBOX_NPC
	end

SaffronCity_PokemonTrainerFanClub_EventScript_PokemonJournalBruno::
	lock
	faceplayer
	msgbox SaffronCity_PokemonTrainerFanClub_PokemonJournal_Text_SpecialFeatureBruno
	release
	end

SaffronCity_PokemonTrainerFanClub_Text_WasYourFanNotAnymore_Placeholder:
	.string "I'm sorry.\n"
	.string "I was your fan before.$"

SaffronCity_PokemonTrainerFanClub_Text_WantToBeLikeSabrina_Placeholder:
	.string "Do you know what?\n"
	.string "I want to be like SABRINA!$"

SaffronCity_PokemonTrainerFanClub_Text_BrocksMyHero_Placeholder:
	.string "BROCK's my hero!\n"
	.string "He's a man among men!$"

SaffronCity_PokemonTrainerFanClub_Text_HmmAndYouAre_Placeholder:
	.string "Hmm…\n"
	.string "And you are?$"

SaffronCity_PokemonTrainerFanClub_Text_TrainerHasBeenOnFire_Placeholder:
	.string "Recently, … has been on\n"
	.string "fire.$"

SaffronCity_PokemonTrainerFanClub_Text_LoveWayTrainerTalks_Placeholder:
	.string "…'s cool, huh?\n"
	.string "I love the way he talks.$"

SaffronCity_PokemonTrainerFanClub_Text_WhyCantOthersSeeMastersDignity_Placeholder:
	.string "Master … is so dignified…\n"
	.string "He is so my type.$"

SaffronCity_PokemonTrainerFanClub_Text_OnlyMasterHasMyRespect_Placeholder:
	.string "Hiyah! There is but one TRAINER\n"
	.string "who has my respect.$"

SaffronCity_PokemonTrainerFanClub_PokemonJournal_Text_SpecialFeatureBruno:
	.string "POKéMON JOURNAL\p"
	.string "Special Feature:\n"
	.string "ELITE FOUR's BRUNO!\p"
	.string "BRUNO apparently joined the ELITE\n"
	.string "FOUR out of his burning ambition to\l"
	.string "battle the best TRAINERS.$"
@ END ditto:import_frlg_events
