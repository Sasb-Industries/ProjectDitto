@ BEGIN ditto:import_frlg_events (generated, do not edit by hand)
@ FireRed's events for CeladonCity_DepartmentStore_Roof, translated by tools/ditto/import_frlg_events.py.

CeladonCity_DepartmentStore_Roof_MapScripts::
	.byte 0

CeladonCity_DepartmentStore_Roof_EventScript_CooltrainerM::
	msgbox CeladonCity_DepartmentStore_Roof_Text_MySisterIsImmature, MSGBOX_NPC
	end

@ Project Ditto placeholder: needs hand script (gives or checks items: checkitemspace; FireRed CeladonCity_DepartmentStore_Roof_EventScript_ThirstyGirl)
CeladonCity_DepartmentStore_Roof_EventScript_ThirstyGirl::
	msgbox CeladonCity_DepartmentStore_Roof_Text_ImThirstyIWantDrink_Placeholder, MSGBOX_NPC
	end

CeladonCity_DepartmentStore_Roof_EventScript_FloorSign::
	msgbox CeladonCity_DepartmentStore_Roof_Text_FloorSign, MSGBOX_SIGN
	end

@ Project Ditto placeholder: needs hand script (gives or checks items: checkitemspace; FireRed CeladonCity_DepartmentStore_Roof_EventScript_VendingMachine)
CeladonCity_DepartmentStore_Roof_EventScript_VendingMachine::
	msgbox CeladonCity_DepartmentStore_Roof_Text_VendingMachineWhatDoesItHave_Placeholder, MSGBOX_SIGN
	end

CeladonCity_DepartmentStore_Roof_Text_MySisterIsImmature:
	.string "My sister is a TRAINER, believe it\n"
	.string "or not.\p"
	.string "But, she's so immature, she drives\n"
	.string "me nuts!$"

CeladonCity_DepartmentStore_Roof_Text_ImThirstyIWantDrink_Placeholder:
	.string "I'm thirsty!\n"
	.string "I want something to drink!$"

CeladonCity_DepartmentStore_Roof_Text_FloorSign:
	.string "ROOFTOP SQUARE:\n"
	.string "VENDING MACHINES$"

CeladonCity_DepartmentStore_Roof_Text_VendingMachineWhatDoesItHave_Placeholder:
	.string "A vending machine!\n"
	.string "What does it have?$"
@ END ditto:import_frlg_events
