
@ ---- Area 2 hand script. Crystal's FishingGuru gives the OLD ROD; the player already has one from Hoenn, so a
@ player who owns any rod gets a MYSTIC WATER instead (the brief's substitute rule, review wanted).
Route32Pokecenter1F_FishingGuruScript::
	lock
	faceplayer
	goto_if_set FLAG_JOHTO_A2_GOT_OLD_ROD_GIFT, Route32Pokecenter1F_FishingGuruScript_After
	msgbox Route32Pokecenter1F_Text_Route32Pokecenter1FFishingGuruText_Question, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, Route32Pokecenter1F_FishingGuruScript_No
	msgbox Route32Pokecenter1F_Text_Route32Pokecenter1FFishingGuruText_Yes, MSGBOX_DEFAULT
	checkitem ITEM_OLD_ROD
	goto_if_eq VAR_RESULT, TRUE, Route32Pokecenter1F_FishingGuruScript_Substitute
	checkitem ITEM_GOOD_ROD
	goto_if_eq VAR_RESULT, TRUE, Route32Pokecenter1F_FishingGuruScript_Substitute
	checkitem ITEM_SUPER_ROD
	goto_if_eq VAR_RESULT, TRUE, Route32Pokecenter1F_FishingGuruScript_Substitute
	checkitemspace ITEM_OLD_ROD
	goto_if_eq VAR_RESULT, FALSE, Route32Pokecenter1F_FishingGuruScript_NoRoom
	giveitem ITEM_OLD_ROD
	goto Route32Pokecenter1F_FishingGuruScript_Given

Route32Pokecenter1F_FishingGuruScript_Substitute::
	msgbox Route32Pokecenter1F_Text_AlreadyHaveRod, MSGBOX_DEFAULT
	checkitemspace ITEM_MYSTIC_WATER
	goto_if_eq VAR_RESULT, FALSE, Route32Pokecenter1F_FishingGuruScript_NoRoom
	giveitem ITEM_MYSTIC_WATER
Route32Pokecenter1F_FishingGuruScript_Given::
	setflag FLAG_JOHTO_A2_GOT_OLD_ROD_GIFT
	msgbox Route32Pokecenter1F_Text_Route32Pokecenter1FFishingGuruText_GiveOldRod, MSGBOX_DEFAULT
	release
	end

Route32Pokecenter1F_FishingGuruScript_NoRoom::
	msgbox Route32Pokecenter1F_Text_NoRoom, MSGBOX_DEFAULT
	release
	end

Route32Pokecenter1F_FishingGuruScript_No::
	msgbox Route32Pokecenter1F_Text_Route32Pokecenter1FFishingGuruText_No, MSGBOX_DEFAULT
	release
	end

Route32Pokecenter1F_FishingGuruScript_After::
	msgbox Route32Pokecenter1F_Text_Route32Pokecenter1FFishingGuruText_After, MSGBOX_DEFAULT
	release
	end

@ Project Ditto: NEW LINE for Sasha's review (the OLD ROD substitute)
Route32Pokecenter1F_Text_AlreadyHaveRod:
	.string "Oh, but you've fished plenty already,\n"
	.string "haven't you? I can tell.\p"
	.string "Then take this instead. It makes\n"
	.string "WATER-type moves stronger.$"

@ Project Ditto: NEW LINE for Sasha's review
Route32Pokecenter1F_Text_NoRoom:
	.string "Your BAG is full.\n"
	.string "Make some room and come back.$"

Route32Pokecenter1F_Text_Route32Pokecenter1FFishingGuruText_Question:
	.string "This is a great fishing spot.\p"
	.string "You saw people fishing? How about you?\p"
	.string "Would you like one of my RODS?$"

@ Project Ditto: NEW LINE for Sasha's review
Route32Pokecenter1F_Text_Route32Pokecenter1FFishingGuruText_Yes:
	.string "Heh, that's good to hear.$"

Route32Pokecenter1F_Text_Route32Pokecenter1FFishingGuruText_GiveOldRod:
	.string "Fishing is great!\p"
	.string "If there's water, be it the sea or a\n"
	.string "stream, try out your ROD.$"

Route32Pokecenter1F_Text_Route32Pokecenter1FFishingGuruText_No:
	.string "Oh. That's rather disappointing…$"

Route32Pokecenter1F_Text_Route32Pokecenter1FFishingGuruText_After:
	.string "Yo, kid. How are they biting?$"

@ BEGIN ditto:import_crystal_events (generated, do not edit by hand)
@ Crystal's events for Route32Pokecenter1F, translated by tools/ditto/import_crystal_events.py.

Route32Pokecenter1F_MapScripts::
	map_script MAP_SCRIPT_ON_TRANSITION, Route32Pokecenter1F_OnTransition_Respawn
	.byte 0

Route32Pokecenter1F_OnTransition_Respawn:
	setrespawn HEAL_LOCATION_JOHTO_ROUTE_32
	end

Route32Pokecenter1F_NurseScript::
	setvar VAR_0x800B, LOCALID_ROUTE_32_POKECENTER_1F_NURSE
	call Common_EventScript_PkmnCenterNurse
	waitmessage
	waitbuttonpress
	release
	end

Route32Pokecenter1F_CooltrainerFScript::
	msgbox Route32Pokecenter1F_CooltrainerFText, MSGBOX_NPC
	end

Route32Pokecenter1F_CooltrainerFText:
	.string "What should I make my POKéMON hold?\p"
	.string "Maybe an item that increases ATTACK\n"
	.string "power…$"
@ END ditto:import_crystal_events
