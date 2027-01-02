@ Project Ditto: area 4. BILL is here once he has been met in Ecruteak's Pokemon Center (the scene there
@ clears FLAG_JOHTO_HIDE_MET_BILL). His EEVEE is given at Lv 60 (gift levels are multiples of 5; the stage's wild band) (Crystal: Lv 20).
@ The phone number and the radio are gone (no Pokegear).
BillsFamilysHouse_BillScript::
	lock
	faceplayer
	goto_if_set FLAG_JOHTO_STORY_GOT_EEVEE, BillsFamilysHouse_BillAfter
	msgbox BillsFamilysHouse_Text_TakeEevee, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, BillsFamilysHouse_Refused
	msgbox BillsFamilysHouse_Text_CountingOnYou, MSGBOX_DEFAULT
	getpartysize
	goto_if_eq VAR_RESULT, PARTY_SIZE, BillsFamilysHouse_PartyFull
	message BillsFamilysHouse_Text_ReceivedEevee
	waitmessage
	playfanfare MUS_OBTAIN_ITEM
	waitfanfare
	givemon SPECIES_EEVEE, 60
	setflag FLAG_JOHTO_STORY_GOT_EEVEE
	msgbox BillsFamilysHouse_Text_MayEvolve, MSGBOX_DEFAULT
	release
	end

BillsFamilysHouse_PartyFull:
	msgbox BillsFamilysHouse_Text_PartyFull, MSGBOX_DEFAULT
	release
	end

BillsFamilysHouse_Refused:
	msgbox BillsFamilysHouse_Text_NoEevee, MSGBOX_DEFAULT
	release
	end

BillsFamilysHouse_BillAfter:
	msgbox BillsFamilysHouse_Text_PopWontWork, MSGBOX_DEFAULT
	release
	end

BillsFamilysHouse_BillsMomScript::
	lock
	faceplayer
	goto_if_set FLAG_JOHTO_HIDE_MET_BILL, BillsFamilysHouse_MomBefore
	msgbox BillsFamilysHouse_Text_MomAfter, MSGBOX_DEFAULT
	release
	end

BillsFamilysHouse_MomBefore:
	msgbox BillsFamilysHouse_Text_MomBefore, MSGBOX_DEFAULT
	release
	end

BillsFamilysHouse_BillsYoungerSisterScript::
	msgbox BillsFamilysHouse_Text_Sister, MSGBOX_NPC
	end

BillsFamilysHouse_BillsHouseRadio::
	msgbox BillsFamilysHouse_Text_Radio, MSGBOX_SIGN
	end

@ Project Ditto: NEW LINE for Sasha's review (no radio shows in this game)
BillsFamilysHouse_Text_Radio:
	.string "It's a radio. It's only playing static.$"

@ Project Ditto: NEW LINE for Sasha's review
BillsFamilysHouse_Text_TakeEevee:
	.string "BILL: Hi, {PLAYER}!\n"
	.string "Do us a favor and take this EEVEE.\p"
	.string "It came through while I was testing\n"
	.string "a link counter.\p"
	.string "Someone has to take care of it, but I\n"
	.string "don't like being outside.\p"
	.string "Can I count on you to play with it,\n"
	.string "{PLAYER}?$"

BillsFamilysHouse_Text_CountingOnYou:
	.string "BILL: I knew you'd come through!\p"
	.string "Way to go! You're the real deal!\p"
	.string "OK, I'm counting on you.\p"
	.string "Take good care of it!$"

BillsFamilysHouse_Text_ReceivedEevee:
	.string "{PLAYER} received EEVEE!$"

@ Project Ditto: NEW LINE for Sasha's review (day: ESPEON, night: UMBREON from Lv 30)
BillsFamilysHouse_Text_MayEvolve:
	.string "BILL: That EEVEE is ready to change.\p"
	.string "One more level, by day or by night,\n"
	.string "and you'll see which way it goes.\p"
	.string "Unless you hand it a stone first, of\n"
	.string "course.$"

BillsFamilysHouse_Text_PartyFull:
	.string "Whoa, wait. You can't carry any more\n"
	.string "POKéMON.$"

BillsFamilysHouse_Text_NoEevee:
	.string "Oh… Now what to do?$"

BillsFamilysHouse_Text_PopWontWork:
	.string "BILL: My pop, he won't work. All he\n"
	.string "does is goof off all day long.\p"
	.string "He's getting to be a real headache…$"

@ Project Ditto: NEW LINE for Sasha's review
BillsFamilysHouse_Text_MomBefore:
	.string "Oh! You must be {PLAYER}. BILL says\n"
	.string "you got him out of a real fix once.\p"
	.string "He just got called to the POKéMON\n"
	.string "CENTER in ECRUTEAK CITY.\p"
	.string "My husband went off to the GAME CORNER\n"
	.string "without being called…$"

BillsFamilysHouse_Text_MomAfter:
	.string "My husband was once known as a\n"
	.string "POKéMANIAC.\p"
	.string "BILL must have taken after his father.$"

@ Project Ditto: NEW LINE for Sasha's review
BillsFamilysHouse_Text_Sister:
	.string "My brother says EEVEE can become five\n"
	.string "different kinds of POKéMON.\p"
	.string "I want an UMBREON, but I always get\n"
	.string "sleepy before dark.$"

@ BEGIN ditto:import_crystal_events (generated, do not edit by hand)
@ Crystal's events for BillsFamilysHouse, translated by tools/ditto/import_crystal_events.py.

BillsFamilysHouse_MapScripts::
	.byte 0

BillsFamilysHouse_BillsHouseBookshelf2::
	goto DittoJohto_EventScript_MagazineBookshelf

BillsFamilysHouse_BillsHouseBookshelf1::
	goto DittoJohto_EventScript_PictureBookshelf
@ END ditto:import_crystal_events
