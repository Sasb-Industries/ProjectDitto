@ BEGIN ditto:import_frlg_events (generated, do not edit by hand)
@ FireRed's events for FiveIsland_MemorialPillar, translated by tools/ditto/import_frlg_events.py.

FiveIsland_MemorialPillar_MapScripts::
	.byte 0

@ Project Ditto placeholder: needs hand script (gives or checks items: giveitem; FireRed FiveIsland_MemorialPillar_EventScript_MemorialMan)
FiveIsland_MemorialPillar_EventScript_MemorialMan::
	msgbox FiveIsland_MemorialPillar_Text_ScrubScrub_Placeholder, MSGBOX_NPC
	end

FiveIsland_MemorialPillar_EventScript_Milo::
	trainerbattle_single TRAINER_KANTO_BIRD_KEEPER_MILO, FiveIsland_MemorialPillar_Text_MiloIntro, FiveIsland_MemorialPillar_Text_MiloDefeat
	msgbox FiveIsland_MemorialPillar_Text_MiloPostBattle, MSGBOX_AUTOCLOSE
	end

FiveIsland_MemorialPillar_EventScript_Chaz::
	trainerbattle_single TRAINER_KANTO_BIRD_KEEPER_CHAZ, FiveIsland_MemorialPillar_Text_ChazIntro, FiveIsland_MemorialPillar_Text_ChazDefeat
	msgbox FiveIsland_MemorialPillar_Text_ChazPostBattle, MSGBOX_AUTOCLOSE
	end

FiveIsland_MemorialPillar_EventScript_Harold::
	trainerbattle_single TRAINER_KANTO_BIRD_KEEPER_HAROLD, FiveIsland_MemorialPillar_Text_HaroldIntro, FiveIsland_MemorialPillar_Text_HaroldDefeat
	msgbox FiveIsland_MemorialPillar_Text_HaroldPostBattle, MSGBOX_AUTOCLOSE
	end

FiveIsland_MemorialPillar_EventScript_ItemMetalCoat::
	finditem ITEM_METAL_COAT
	end

@ Project Ditto placeholder: needs hand script (gives or checks items: giveitem; FireRed FiveIsland_MemorialPillar_EventScript_Memorial)
FiveIsland_MemorialPillar_EventScript_Memorial::
	msgbox FiveIsland_MemorialPillar_Text_HereLiesTectonixLemonadeOffering_Placeholder, MSGBOX_SIGN
	end

FiveIsland_MemorialPillar_Text_ScrubScrub_Placeholder:
	.string "Scrub, scrub…$"

FiveIsland_MemorialPillar_Text_MiloIntro:
	.string "I'm the eldest of the BIRD\n"
	.string "BROTHERS.\p"
	.string "The best thing about birds…\n"
	.string "It has to be the beak.$"

FiveIsland_MemorialPillar_Text_MiloDefeat:
	.string "Oh, so sharp!$"

FiveIsland_MemorialPillar_Text_MiloPostBattle:
	.string "You can fly to FOUR ISLAND from\n"
	.string "here.$"

FiveIsland_MemorialPillar_Text_ChazIntro:
	.string "I'm the middle kid of the BIRD\n"
	.string "BROTHERS.\p"
	.string "The best thing about birds…\n"
	.string "It has to be the wings.$"

FiveIsland_MemorialPillar_Text_ChazDefeat:
	.string "Flap, flap!$"

FiveIsland_MemorialPillar_Text_ChazPostBattle:
	.string "There was a really somber guy\n"
	.string "over that way.$"

FiveIsland_MemorialPillar_Text_HaroldIntro:
	.string "I'm the youngest of the BIRD\n"
	.string "BROTHERS.\p"
	.string "The best thing about birds…\n"
	.string "It has to be the down.$"

FiveIsland_MemorialPillar_Text_HaroldDefeat:
	.string "Down is so comfy…\n"
	.string "It makes me drowsy…$"

FiveIsland_MemorialPillar_Text_HaroldPostBattle:
	.string "It fills me with happiness when\n"
	.string "bird POKéMON beg playfully…$"

FiveIsland_MemorialPillar_Text_HereLiesTectonixLemonadeOffering_Placeholder:
	.string "“Here lies TECTONIX” is engraved\n"
	.string "on a boulder.$"
@ END ditto:import_frlg_events
