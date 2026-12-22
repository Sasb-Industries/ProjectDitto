@ Project Ditto: the Cafe's Strength sailor, hand-scripted from Crystal (johto_scripting.md, area 5).
@ Crystal gives HM04 Strength; the player already has Strength by now, so he hands over a BLACK BELT
@ (substitution, listed for review). The once-only flag is FLAG_JOHTO_STORY_GOT_STRENGTH_SUBSTITUTE.
OlivineCafe_StrengthSailorScript::
	lock
	faceplayer
	goto_if_set FLAG_JOHTO_STORY_GOT_STRENGTH_SUBSTITUTE, OlivineCafe_SailorGotGift
	msgbox OlivineCafe_Text_StrengthSailor, MSGBOX_DEFAULT
	checkitemspace ITEM_BLACK_BELT
	goto_if_eq VAR_RESULT, FALSE, OlivineCafe_SailorNoRoom
	giveitem ITEM_BLACK_BELT
	setflag FLAG_JOHTO_STORY_GOT_STRENGTH_SUBSTITUTE
OlivineCafe_SailorGotGift::
	msgbox OlivineCafe_Text_SailorGotStrength, MSGBOX_DEFAULT
	release
	end

OlivineCafe_SailorNoRoom::
	msgbox gText_TooBadBagIsFull, MSGBOX_DEFAULT
	release
	end

@ Project Ditto: NEW LINE for Sasha's review (Crystal's line offers HM Strength)
OlivineCafe_Text_StrengthSailor:
	.string "Hah! Your POKéMON sure look like\n"
	.string "lightweights!\p"
	.string "They don't have the power to move\n"
	.string "boulders aside.\p"
	.string "Here, take this. It's no STRENGTH, but\n"
	.string "it'll toughen you up!$"

OlivineCafe_Text_SailorGotStrength:
	.string "On the sea, the only thing you can\n"
	.string "count on is your own good self!\p"
	.string "I'm so proud of my buff bod!$"

@ BEGIN ditto:import_crystal_events (generated, do not edit by hand)
@ Crystal's events for OlivineCafe, translated by tools/ditto/import_crystal_events.py.

OlivineCafe_MapScripts::
	.byte 0

OlivineCafe_FishingGuruScript::
	msgbox OlivineCafe_FishingGuruText, MSGBOX_NPC
	end

OlivineCafe_SailorScript::
	msgbox OlivineCafe_SailorText, MSGBOX_NPC
	end

OlivineCafe_FishingGuruText:
	.string "OLIVINE CAFE's menu is chock full of\n"
	.string "hearty fare for beefy SAILORS!$"

OlivineCafe_SailorText:
	.string "Whenever I roll into this town, I always\n"
	.string "visit the OLIVINE CAFE.\p"
	.string "Everything on the menu makes me feel\n"
	.string "stronger. I can't stop eating!$"
@ END ditto:import_crystal_events
