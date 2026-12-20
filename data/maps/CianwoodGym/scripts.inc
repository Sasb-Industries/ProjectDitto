
@ Project Ditto placeholder: CHUCK hands over the STORMBADGE with no battle.
@ Replace with the real gym battle (trainerbattle_single + defeated script).
CianwoodGym_EventScript_Chuck::
	lock
	faceplayer
	goto_if_set FLAG_BADGE_JOHTO_5_GET, CianwoodGym_EventScript_Chuck_HaveBadge
	msgbox CianwoodGym_Text_Chuck_Placeholder, MSGBOX_DEFAULT
	message CianwoodGym_Text_Chuck_ReceivedBadge
	waitmessage
	call Common_EventScript_PlayGymBadgeFanfare
	setflag FLAG_BADGE_JOHTO_5_GET
	waitbuttonpress
	release
	end

CianwoodGym_EventScript_Chuck_HaveBadge::
	msgbox CianwoodGym_Text_Chuck_HaveBadge, MSGBOX_DEFAULT
	release
	end

CianwoodGym_Text_Chuck_Placeholder:
	.string "CHUCK: There's no battle here\n"
	.string "yet. This GYM is a placeholder.\p"
	.string "Here, take the STORMBADGE.$"

CianwoodGym_Text_Chuck_ReceivedBadge:
	.string "{PLAYER} received the STORMBADGE\n"
	.string "from CHUCK.$"

CianwoodGym_Text_Chuck_HaveBadge:
	.string "CHUCK: You already have the\n"
	.string "STORMBADGE.$"

@ BEGIN ditto:import_crystal_events (generated, do not edit by hand)
@ Crystal's events for CianwoodGym, translated by tools/ditto/import_crystal_events.py.

CianwoodGym_MapScripts::
	.byte 0

@ Project Ditto placeholder: needs hand script (trainer (phase 2); Crystal TrainerBlackbeltYoshi)
CianwoodGym_TrainerBlackbeltYoshi::
	msgbox CianwoodGym_BlackbeltYoshiSeenText_Placeholder, MSGBOX_NPC
	end

@ Project Ditto placeholder: needs hand script (trainer (phase 2); Crystal TrainerBlackbeltLao)
CianwoodGym_TrainerBlackbeltLao::
	msgbox CianwoodGym_BlackbeltLaoSeenText_Placeholder, MSGBOX_NPC
	end

@ Project Ditto placeholder: needs hand script (trainer (phase 2); Crystal TrainerBlackbeltNob)
CianwoodGym_TrainerBlackbeltNob::
	msgbox CianwoodGym_BlackbeltNobSeenText_Placeholder, MSGBOX_NPC
	end

@ Project Ditto placeholder: needs hand script (trainer (phase 2); Crystal TrainerBlackbeltLung)
CianwoodGym_TrainerBlackbeltLung::
	msgbox CianwoodGym_BlackbeltLungSeenText_Placeholder, MSGBOX_NPC
	end

@ Project Ditto placeholder: needs hand script (depends on story state: checkflag; Crystal CianwoodGymStatue)
CianwoodGym_Statue::
	end

CianwoodGym_BlackbeltYoshiSeenText_Placeholder:
	.string "My POKéMON and I are bound togeth-er\n"
	.string "by friendship.$"

CianwoodGym_BlackbeltLaoSeenText_Placeholder:
	.string "We martial artists fear nothing!$"

CianwoodGym_BlackbeltNobSeenText_Placeholder:
	.string "Words are useless. Let your fists do\n"
	.string "the talking!$"

CianwoodGym_BlackbeltLungSeenText_Placeholder:
	.string "My raging fists will shatter your\n"
	.string "POKéMON!$"
@ END ditto:import_crystal_events
