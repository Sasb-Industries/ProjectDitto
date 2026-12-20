@ BEGIN ditto:import_frlg_events (generated, do not edit by hand)
@ FireRed's events for VermilionCity_PokemonFanClub, translated by tools/ditto/import_frlg_events.py.

VermilionCity_PokemonFanClub_MapScripts::
	.byte 0

@ Project Ditto placeholder: needs hand script (gives or checks items: giveitem_msg; FireRed VermilionCity_PokemonFanClub_EventScript_Chairman)
VermilionCity_PokemonFanClub_EventScript_Chairman::
	msgbox VermilionCity_PokemonFanClub_Text_DidYouComeToHearAboutMyMons_Placeholder, MSGBOX_NPC
	end

VermilionCity_PokemonFanClub_EventScript_WorkerF::
	lock
	faceplayer
	goto_if_set FLAG_DITTO_INDIGO_CLEARED, VermilionCity_PokemonFanClub_EventScript_WorkerFGameClear
	msgbox VermilionCity_PokemonFanClub_Text_ChairmanVeryVocalAboutPokemon
	release
	end

VermilionCity_PokemonFanClub_EventScript_WorkerFGameClear::
	msgbox VermilionCity_PokemonFanClub_Text_ChairmanReallyAdoresHisMons
	release
	end

VermilionCity_PokemonFanClub_EventScript_Pikachu::
	lock
	faceplayer
	waitse
	playmoncry SPECIES_PIKACHU, CRY_MODE_NORMAL
	msgbox VermilionCity_PokemonFanClub_Text_Pikachu
	waitmoncry
	release
	end

VermilionCity_PokemonFanClub_EventScript_Seel::
	lock
	faceplayer
	waitse
	playmoncry SPECIES_SEEL, CRY_MODE_NORMAL
	msgbox VermilionCity_PokemonFanClub_Text_Seel
	waitmoncry
	release
	end

@ Project Ditto placeholder: needs hand script (depends on SPOKE_TO_FAT_MAN_LAST; FireRed VermilionCity_PokemonFanClub_EventScript_Woman)
VermilionCity_PokemonFanClub_EventScript_Woman::
	msgbox VermilionCity_PokemonFanClub_Text_AdoreMySeel_Placeholder, MSGBOX_NPC
	end

@ Project Ditto placeholder: needs hand script (depends on SPOKE_TO_WOMAN_LAST; FireRed VermilionCity_PokemonFanClub_EventScript_FatMan)
VermilionCity_PokemonFanClub_EventScript_FatMan::
	msgbox VermilionCity_PokemonFanClub_Text_AdmirePikachusTail_Placeholder, MSGBOX_NPC
	end

VermilionCity_PokemonFanClub_EventScript_RulesSign1::
	msgbox VermilionCity_PokemonFanClub_Text_ListenPolitelyToOtherTrainers, MSGBOX_SIGN
	end

VermilionCity_PokemonFanClub_EventScript_RulesSign2::
	msgbox VermilionCity_PokemonFanClub_Text_SomeoneBragsBragBack, MSGBOX_SIGN
	end

VermilionCity_PokemonFanClub_Text_DidYouComeToHearAboutMyMons_Placeholder:
	.string "I chair the POKéMON Fan Club!$"

VermilionCity_PokemonFanClub_Text_ChairmanVeryVocalAboutPokemon:
	.string "Our CHAIRMAN is very vocal about\n"
	.string "POKéMON.$"

VermilionCity_PokemonFanClub_Text_ChairmanReallyAdoresHisMons:
	.string "Our CHAIRMAN really does adore his\n"
	.string "POKéMON.\p"
	.string "But the person who is most liked by\n"
	.string "POKéMON is DAISY, I think.$"

VermilionCity_PokemonFanClub_Text_Pikachu:
	.string "PIKACHU: Chu! Pikachu!$"

VermilionCity_PokemonFanClub_Text_Seel:
	.string "SEEL: Kyuoo!$"

VermilionCity_PokemonFanClub_Text_AdoreMySeel_Placeholder:
	.string "I just adore my SEEL!\n"
	.string "It's so lovable!$"

VermilionCity_PokemonFanClub_Text_AdmirePikachusTail_Placeholder:
	.string "Won't you admire my PIKACHU's\n"
	.string "adorable tail?$"

VermilionCity_PokemonFanClub_Text_ListenPolitelyToOtherTrainers:
	.string "Let's all listen politely to other\n"
	.string "TRAINERS!$"

VermilionCity_PokemonFanClub_Text_SomeoneBragsBragBack:
	.string "If someone brags, brag right back!$"
@ END ditto:import_frlg_events
