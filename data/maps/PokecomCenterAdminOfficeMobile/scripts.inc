@ Hand-written (Project Ditto, Johto area 3): the Pokécom Center's office. Crystal's computers offered menus
@ about the Mobile Adapter and phone, which this game does not have; they are single notices now.
PokecomCenterAdminOfficeMobile_Computer1::
	@ Project Ditto: NEW LINE for Sasha's review (replaces Crystal's MOBILE ADAPTER notice and its menu)
	msgbox PokecomCenterAdminOfficeMobile_Text_Computer1, MSGBOX_SIGN
	end

PokecomCenterAdminOfficeMobile_Computer2::
	@ Project Ditto: NEW LINE for Sasha's review (replaces Crystal's phone-use notice and its menu)
	msgbox PokecomCenterAdminOfficeMobile_Text_Computer2, MSGBOX_SIGN
	end

PokecomCenterAdminOfficeMobile_Text_Computer1:
	.string "It's a notice about where the Game\n"
	.string "Link cable is to be connected…$"

PokecomCenterAdminOfficeMobile_Text_Computer2:
	.string "It's a notice about keeping the\n"
	.string "Game Link cable in while trading…$"

@ Crystal's staff and e-mail talk about mobile phones and wireless links, which this game does not
@ have. Trades and battles here go by Game Link cable.
PokecomCenterAdminOfficeMobile_Scientist1Script::
	msgbox PokecomCenterAdminOfficeMobile_Text_Scientist1, MSGBOX_NPC
	end

PokecomCenterAdminOfficeMobile_Scientist2Script::
	msgbox PokecomCenterAdminOfficeMobile_Text_Scientist2, MSGBOX_NPC
	end

PokecomCenterAdminOfficeMobile_Scientist3Script::
	msgbox PokecomCenterAdminOfficeMobile_Text_Scientist3, MSGBOX_NPC
	end

PokecomCenterAdminOfficeMobile_Computer3::
	msgbox PokecomCenterAdminOfficeMobile_Text_Computer3, MSGBOX_SIGN
	end

@ Project Ditto: NEW LINE for Sasha's review
PokecomCenterAdminOfficeMobile_Text_Scientist1:
	.string "The POKéCOM CENTER was built to satisfy\n"
	.string "demands for more trades and battles\l"
	.string "between TRAINERS.$"

@ Project Ditto: NEW LINE for Sasha's review
PokecomCenterAdminOfficeMobile_Text_Scientist2:
	.string "When you linked with someone by Game\n"
	.string "Link cable for the first time, weren't\l"
	.string "you impressed?\p"
	.string "When my first try worked, I was so\n"
	.string "impressed that I got the shakes!$"

@ Project Ditto: NEW LINE for Sasha's review
PokecomCenterAdminOfficeMobile_Text_Scientist3:
	.string "They were able to build this huge\n"
	.string "facility thanks to advances in link\l"
	.string "technology.$"

@ Project Ditto: NEW LINE for Sasha's review
PokecomCenterAdminOfficeMobile_Text_Computer3:
	.string "The ADMINISTRATION OFFICE received an\n"
	.string "e-mail. It says…\p"
	.string "…… …… ……\p"
	.string "To the POKéCOM CENTER staff…\p"
	.string "The Game Link cable lets POKéMON\n"
	.string "TRAINERS trade and battle side by side.\l"
	.string "Let's keep working for the day when all\l"
	.string "the trainers in the world can link\l"
	.string "without barriers!\p"
	.string "…… …… ……$"

@ BEGIN ditto:import_crystal_events (generated, do not edit by hand)
@ Crystal's events for PokecomCenterAdminOfficeMobile, translated by tools/ditto/import_crystal_events.py.

PokecomCenterAdminOfficeMobile_MapScripts::
	.byte 0
@ END ditto:import_crystal_events
