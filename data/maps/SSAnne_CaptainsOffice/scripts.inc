@ Project Ditto: the seasick CAPTAIN. FireRed gives HM01 (CUT); the player arrives with CUT, so he
@ gives a SEA INCENSE (HM01 only if it is in neither the bag nor the PC). Either gift sets
@ FLAG_KANTO_GOT_HM01 and tells the S.S. ANNE to sail when the player steps off it
@ (VAR_KANTO_STORY_VERMILION_SCENE 1, handled in SSAnne_Exterior).
SSAnne_CaptainsOffice_EventScript_Captain::
	lock
	goto_if_set FLAG_KANTO_GOT_HM01, SSAnne_CaptainsOffice_EventScript_AlreadyGotCut
	msgbox SSAnne_CaptainsOffice_Text_CaptainIFeelSeasick
	message SSAnne_CaptainsOffice_Text_RubbedCaptainsBack
	waitmessage
	playfanfare MUS_HEAL
	waitfanfare
	delay 50
	applymovement LOCALID_SS_ANNE_CAPTAIN, Common_Movement_FacePlayer
	waitmovement 0
	checkitem ITEM_HM01
	goto_if_eq VAR_RESULT, TRUE, SSAnne_CaptainsOffice_EventScript_GiveSeaIncense
	checkpcitem ITEM_HM01
	goto_if_eq VAR_RESULT, TRUE, SSAnne_CaptainsOffice_EventScript_GiveSeaIncense
	msgbox SSAnne_CaptainsOffice_Text_ThankYouHaveHMForCut
	giveitem ITEM_HM01
	goto_if_eq VAR_RESULT, FALSE, SSAnne_CaptainsOffice_EventScript_NoRoomForGift
	msgbox SSAnne_CaptainsOffice_Text_ExplainCut
	goto SSAnne_CaptainsOffice_EventScript_GiftGiven
	end

SSAnne_CaptainsOffice_EventScript_GiveSeaIncense::
	msgbox SSAnne_CaptainsOffice_Text_ThankYouHaveSeaIncense
	giveitem ITEM_SEA_INCENSE
	goto_if_eq VAR_RESULT, FALSE, SSAnne_CaptainsOffice_EventScript_NoRoomForGift
	msgbox SSAnne_CaptainsOffice_Text_ExplainSeaIncense
	goto SSAnne_CaptainsOffice_EventScript_GiftGiven
	end

SSAnne_CaptainsOffice_EventScript_GiftGiven::
	setflag FLAG_KANTO_GOT_HM01
	setvar VAR_KANTO_STORY_VERMILION_SCENE, 1
	release
	end

SSAnne_CaptainsOffice_EventScript_NoRoomForGift::
	msgbox SSAnne_CaptainsOffice_Text_YouHaveNoRoomForThis
	closemessage
	applymovement LOCALID_SS_ANNE_CAPTAIN, Common_Movement_FaceOriginalDirection
	waitmovement 0
	release
	end

SSAnne_CaptainsOffice_EventScript_AlreadyGotCut::
	applymovement LOCALID_SS_ANNE_CAPTAIN, Common_Movement_FacePlayer
	waitmovement 0
	msgbox SSAnne_CaptainsOffice_Text_SSAnneWillSetSailSoon
	release
	end

SSAnne_CaptainsOffice_Text_CaptainIFeelSeasick:
	.string "CAPTAIN: Ooargh…\n"
	.string "I feel hideous…\l"
	.string "Urrp! Seasick…$"

SSAnne_CaptainsOffice_Text_RubbedCaptainsBack:
	.string "{PLAYER} rubbed the CAPTAIN's\n"
	.string "back!\p"
	.string "Rub-rub…\n"
	.string "Rub-rub…$"

SSAnne_CaptainsOffice_Text_ThankYouHaveHMForCut:
	.string "CAPTAIN: Whew! Thank you!\n"
	.string "I'm feeling much better now.\p"
	.string "You want to see my hidden CUT\n"
	.string "technique?\p"
	.string "I could show you my prized CUT\n"
	.string "technique if I weren't so ill…\p"
	.string "I know! You can have this!\n"
	.string "This HIDDEN MACHINE!\p"
	.string "Teach CUT to your POKéMON, and\n"
	.string "you can see it CUT anytime!$"

SSAnne_CaptainsOffice_Text_ExplainCut:
	.string "Using CUT, you can chop down\n"
	.string "small trees.\p"
	.string "Why not try it with the trees\n"
	.string "around VERMILION CITY?$"

SSAnne_CaptainsOffice_Text_SSAnneWillSetSailSoon:
	.string "CAPTAIN: …Whew!\p"
	.string "Now that I'm not sick anymore,\n"
	.string "I guess it's time.\p"
	.string "The S.S. ANNE will set sail soon!\p"
	.string "Farewell, until our return to\n"
	.string "VERMILION CITY!$"

SSAnne_CaptainsOffice_Text_YouHaveNoRoomForThis:
	.string "Oh, no!\n"
	.string "You have no room for this!$"

SSAnne_CaptainsOffice_Text_ThankYouHaveSeaIncense:
	.string "CAPTAIN: Whew! Thank you!\n"
	.string "I'm feeling much better now.\p"
	.string "You want to see my hidden CUT\n"
	.string "technique?\p"
	.string "I could show you my prized CUT\n"
	.string "technique if I weren't so ill…\p"
	.string "But you must know it already!\n"
	.string "Then take this as thanks!$"

SSAnne_CaptainsOffice_Text_ExplainSeaIncense:
	.string "That's SEA INCENSE.\p"
	.string "A POKéMON that holds it will put\n"
	.string "more power into WATER-type moves.\p"
	.string "A fine thing to carry at sea!$"

@ BEGIN ditto:import_frlg_events (generated, do not edit by hand)
@ FireRed's events for SSAnne_CaptainsOffice, translated by tools/ditto/import_frlg_events.py.

SSAnne_CaptainsOffice_MapScripts::
	.byte 0

SSAnne_CaptainsOffice_EventScript_Book::
	msgbox SSAnne_CaptainsOffice_Text_HowToConquerSeasickness, MSGBOX_SIGN
	end

SSAnne_CaptainsOffice_EventScript_TrashCan::
	msgbox SSAnne_CaptainsOffice_Text_YuckShouldntHaveLooked, MSGBOX_SIGN
	end

SSAnne_CaptainsOffice_Text_HowToConquerSeasickness:
	.string "How to Conquer Seasickness…\n"
	.string "The CAPTAIN's reading this!$"

SSAnne_CaptainsOffice_Text_YuckShouldntHaveLooked:
	.string "Yuck!\n"
	.string "Shouldn't have looked!$"
@ END ditto:import_frlg_events
