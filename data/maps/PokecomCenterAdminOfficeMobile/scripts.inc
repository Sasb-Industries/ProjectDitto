@ BEGIN ditto:import_crystal_events (generated, do not edit by hand)
@ Crystal's events for PokecomCenterAdminOfficeMobile, translated by tools/ditto/import_crystal_events.py.

PokecomCenterAdminOfficeMobile_MapScripts::
	.byte 0

PokecomCenterAdminOfficeMobile_Scientist1Script::
	msgbox PokecomCenterAdminOfficeMobile_Scientist1Text, MSGBOX_NPC
	end

PokecomCenterAdminOfficeMobile_Scientist2Script::
	msgbox PokecomCenterAdminOfficeMobile_Scientist2Text, MSGBOX_NPC
	end

PokecomCenterAdminOfficeMobile_Scientist3Script::
	msgbox PokecomCenterAdminOfficeMobile_Scientist3Text, MSGBOX_NPC
	end

@ Project Ditto placeholder: needs hand script (depends on story state: ifequal; Crystal PokecomCenterAdminOfficeMobileComputer1)
PokecomCenterAdminOfficeMobile_Computer1::
	msgbox PokecomCenterAdminOfficeMobile_Computer1Text_Placeholder, MSGBOX_SIGN
	end

@ Project Ditto placeholder: needs hand script (depends on story state: ifequal; Crystal PokecomCenterAdminOfficeMobileComputer2)
PokecomCenterAdminOfficeMobile_Computer2::
	msgbox PokecomCenterAdminOfficeMobile_Computer2Text_Placeholder, MSGBOX_SIGN
	end

PokecomCenterAdminOfficeMobile_Computer3::
	msgbox PokecomCenterAdminOfficeMobile_Computer3Text, MSGBOX_SIGN
	end

PokecomCenterAdminOfficeMobile_Scientist1Text:
	.string "POKéCOM CENTER and MOBILE CENTER were\n"
	.string "built to satisfy demands for trades and\l"
	.string "battles with trainers far away and with\l"
	.string "total strangers.$"

PokecomCenterAdminOfficeMobile_Scientist2Text:
	.string "When you linked with someone by mobile\n"
	.string "phone for the first time, weren't you\l"
	.string "impressed?\p"
	.string "When my first try worked, I was so\n"
	.string "impressed that I got the shakes!$"

PokecomCenterAdminOfficeMobile_Scientist3Text:
	.string "They were able to build this huge\n"
	.string "facility thanks to advances in wireless\l"
	.string "technology.$"

PokecomCenterAdminOfficeMobile_Computer1Text_Placeholder:
	.string "It's a notice about where MOBILE\n"
	.string "ADAPTERS are to be used…$"

PokecomCenterAdminOfficeMobile_Computer2Text_Placeholder:
	.string "It's a notice about using the phone…$"

PokecomCenterAdminOfficeMobile_Computer3Text:
	.string "The ADMINISTRATION OFFICE received an\n"
	.string "e-mail. It says…\p"
	.string "…… …… ……\p"
	.string "To the POKéCOM CENTER staff…\p"
	.string "Wireless communication has enabled\n"
	.string "POKéMON trainers to interact across\l"
	.string "the nation. Let's keep working for the\l"
	.string "day when all the trainers in the world\l"
	.string "can link without barriers!\p"
	.string "…… …… ……$"
@ END ditto:import_crystal_events
