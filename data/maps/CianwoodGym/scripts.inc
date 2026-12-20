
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

CianwoodGym_TrainerBlackbeltYoshi::
	trainerbattle_single TRAINER_JOHTO_BLACKBELT_T_YOSHI, CianwoodGym_BlackbeltYoshiSeenText, CianwoodGym_BlackbeltYoshiBeatenText
	msgbox CianwoodGym_BlackbeltYoshiAfterText, MSGBOX_AUTOCLOSE
	end

CianwoodGym_TrainerBlackbeltLao::
	trainerbattle_single TRAINER_JOHTO_BLACKBELT_T_LAO, CianwoodGym_BlackbeltLaoSeenText, CianwoodGym_BlackbeltLaoBeatenText
	msgbox CianwoodGym_BlackbeltLaoAfterText, MSGBOX_AUTOCLOSE
	end

CianwoodGym_TrainerBlackbeltNob::
	trainerbattle_single TRAINER_JOHTO_BLACKBELT_T_NOB, CianwoodGym_BlackbeltNobSeenText, CianwoodGym_BlackbeltNobBeatenText
	msgbox CianwoodGym_BlackbeltNobAfterText, MSGBOX_AUTOCLOSE
	end

CianwoodGym_TrainerBlackbeltLung::
	trainerbattle_single TRAINER_JOHTO_BLACKBELT_T_LUNG, CianwoodGym_BlackbeltLungSeenText, CianwoodGym_BlackbeltLungBeatenText
	msgbox CianwoodGym_BlackbeltLungAfterText, MSGBOX_AUTOCLOSE
	end

@ Project Ditto placeholder: needs hand script (depends on story state: checkflag; Crystal CianwoodGymStatue)
CianwoodGym_Statue::
	end

CianwoodGym_BlackbeltYoshiSeenText:
	.string "My POKéMON and I are bound together by\n"
	.string "friendship.\p"
	.string "Our bond will never be broken!$"

CianwoodGym_BlackbeltYoshiBeatenText:
	.string "This isn't real!$"

CianwoodGym_BlackbeltYoshiAfterText:
	.string "You seem to have a strong bond with\n"
	.string "your POKéMON too!$"

CianwoodGym_BlackbeltLaoSeenText:
	.string "We martial artists fear nothing!$"

CianwoodGym_BlackbeltLaoBeatenText:
	.string "That's shocking!$"

CianwoodGym_BlackbeltLaoAfterText:
	.string "Fighting POKéMON are afraid of\n"
	.string "psychics…$"

CianwoodGym_BlackbeltNobSeenText:
	.string "Words are useless. Let your fists do\n"
	.string "the talking!$"

CianwoodGym_BlackbeltNobBeatenText:
	.string "…$"

CianwoodGym_BlackbeltNobAfterText:
	.string "I lost! I'm speechless!$"

CianwoodGym_BlackbeltLungSeenText:
	.string "My raging fists will shatter your\n"
	.string "POKéMON!$"

CianwoodGym_BlackbeltLungBeatenText:
	.string "I got shattered!$"

CianwoodGym_BlackbeltLungAfterText:
	.string "My POKéMON lost… My… my pride is\n"
	.string "shattered…$"
@ END ditto:import_crystal_events
