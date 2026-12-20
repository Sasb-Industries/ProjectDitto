@ BEGIN ditto:import_frlg_events (generated, do not edit by hand)
@ FireRed's events for SaffronCity_CopycatsHouse_2F, translated by tools/ditto/import_frlg_events.py.

SaffronCity_CopycatsHouse_2F_MapScripts::
	.byte 0

SaffronCity_CopycatsHouse_2F_EventScript_Doduo::
	lock
	faceplayer
	waitse
	playmoncry SPECIES_DODUO, CRY_MODE_NORMAL
	msgbox SaffronCity_CopycatsHouse_2F_Text_Doduo
	waitmoncry
	release
	end

SaffronCity_CopycatsHouse_2F_EventScript_Doll::
	lock
	msgbox SaffronCity_CopycatsHouse_2F_Text_RareMonOnlyDoll
	release
	end

@ Project Ditto placeholder: needs hand script (move tutor: special ChooseMonForMoveTutor; FireRed SaffronCity_CopycatsHouse_2F_EventScript_Copycat)
SaffronCity_CopycatsHouse_2F_EventScript_Copycat::
	msgbox SaffronCity_CopycatsHouse_2F_Text_MimicTeach_Placeholder, MSGBOX_NPC
	end

SaffronCity_CopycatsHouse_2F_EventScript_Computer::
	msgbox SaffronCity_CopycatsHouse_2F_Text_MySecrets, MSGBOX_SIGN
	end

SaffronCity_CopycatsHouse_2F_EventScript_Game::
	msgbox SaffronCity_CopycatsHouse_2F_Text_MarioWearingABucket, MSGBOX_SIGN
	end

SaffronCity_CopycatsHouse_2F_Text_Doduo:
	.string "DODUO: Giiih!\p"
	.string "PRETTY MIRROR LOOK AT ME,\n"
	.string "SEE HOW PRETTY I CAN BE?$"

SaffronCity_CopycatsHouse_2F_Text_RareMonOnlyDoll:
	.string "This is a rare POKéMON!\n"
	.string "Huh? It's only a doll!$"

SaffronCity_CopycatsHouse_2F_Text_MimicTeach_Placeholder:
	.string "Oh wow!\n"
	.string "A POKé DOLL!$"

SaffronCity_CopycatsHouse_2F_Text_MySecrets:
	.string "…\p"
	.string "My Secrets!\p"
	.string "Skill: Mimicry!\n"
	.string "Hobby: Collecting dolls!\l"
	.string "Favorite POKéMON: CLEFAIRY!$"

SaffronCity_CopycatsHouse_2F_Text_MarioWearingABucket:
	.string "A game with MARIO wearing a bucket\n"
	.string "on his head!$"
@ END ditto:import_frlg_events
