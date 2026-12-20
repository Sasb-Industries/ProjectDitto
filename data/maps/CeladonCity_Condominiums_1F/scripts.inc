@ BEGIN ditto:import_frlg_events (generated, do not edit by hand)
@ FireRed's events for CeladonCity_Condominiums_1F, translated by tools/ditto/import_frlg_events.py.

CeladonCity_Condominiums_1F_MapScripts::
	.byte 0

CeladonCity_Condominiums_1F_EventScript_Meowth::
	lock
	faceplayer
	waitse
	playmoncry SPECIES_MEOWTH, CRY_MODE_NORMAL
	msgbox CeladonCity_Condominiums_1F_Text_Meowth
	waitmoncry
	release
	end

CeladonCity_Condominiums_1F_EventScript_Clefairy::
	lock
	faceplayer
	waitse
	playmoncry SPECIES_CLEFAIRY, CRY_MODE_NORMAL
	msgbox CeladonCity_Condominiums_1F_Text_Clefairy
	waitmoncry
	release
	end

CeladonCity_Condominiums_1F_EventScript_Nidoran::
	lock
	faceplayer
	waitse
	playmoncry SPECIES_NIDORAN_F, CRY_MODE_NORMAL
	msgbox CeladonCity_Condominiums_1F_Text_Nidoran
	waitmoncry
	release
	end

@ Project Ditto placeholder: needs hand script (gives or checks items: giveitem; FireRed CeladonCity_Condominiums_1F_EventScript_TeaWoman)
CeladonCity_Condominiums_1F_EventScript_TeaWoman::
	msgbox CeladonCity_Condominiums_1F_Text_TryThisDrinkInstead_Placeholder, MSGBOX_NPC
	end

CeladonCity_Condominiums_1F_EventScript_SuiteSign::
	msgbox CeladonCity_Condominiums_1F_Text_ManagersSuite, MSGBOX_SIGN
	end

CeladonCity_Condominiums_1F_Text_Meowth:
	.string "MEOWTH: Meow!$"

CeladonCity_Condominiums_1F_Text_Clefairy:
	.string "CLEFAIRY: Pi pippippi!$"

CeladonCity_Condominiums_1F_Text_Nidoran:
	.string "NIDORAN♀: Kya kyaoo!$"

CeladonCity_Condominiums_1F_Text_TryThisDrinkInstead_Placeholder:
	.string "You shouldn't spend all your money\n"
	.string "on drinks.$"

CeladonCity_Condominiums_1F_Text_ManagersSuite:
	.string "CELADON MANSION\n"
	.string "Manager's Suite$"
@ END ditto:import_frlg_events
