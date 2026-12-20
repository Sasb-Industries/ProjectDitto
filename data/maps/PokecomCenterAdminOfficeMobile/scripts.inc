PokecomCenterAdminOfficeMobile_MapScripts::
	.byte 0

@ BEGIN ditto:import_crystal_events (generated, do not edit by hand)
@ Crystal's events for PokecomCenterAdminOfficeMobile, translated by tools/ditto/import_crystal_events.py.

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
	.string "POKéCOM CENTER and MOBILE CENTER were\p"
	.string "built to satisfy demands for trades\p"
	.string "and battles with trainers far away\p"
	.string "and with total strangers.$"

PokecomCenterAdminOfficeMobile_Scientist2Text:
	.string "When you linked with someone by\p"
	.string "mobile phone for the first time,\p"
	.string "weren't you impressed?\p"
	.string "When my first try worked, I was so\p"
	.string "impressed that I got the shakes!$"

PokecomCenterAdminOfficeMobile_Scientist3Text:
	.string "They were able to build this huge\p"
	.string "facility thanks to advances in\n"
	.string "wire-less technology.$"

PokecomCenterAdminOfficeMobile_Computer1Text_Placeholder:
	.string "It's a notice about where MOBILE$"

PokecomCenterAdminOfficeMobile_Computer2Text_Placeholder:
	.string "It's a notice about using the phone…$"

PokecomCenterAdminOfficeMobile_Computer3Text:
	.string "The ADMINISTRATION OFFICE received an\n"
	.string "e-mail. It says…\p"
	.string "…… …… ……\p"
	.string "To the POKéCOM CENTER staff…\p"
	.string "Wireless communi-cation has enabled\p"
	.string "POKéMON trainers to interact across\p"
	.string "the nation. Let's keep working for\p"
	.string "the day when all the trainers in\p"
	.string "the world can link without barriers!\p"
	.string "…… …… ……$"
@ END ditto:import_crystal_events
