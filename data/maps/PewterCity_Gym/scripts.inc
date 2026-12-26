@ Project Ditto: Brock, hand-scripted from FireRed (kanto_scripting.md, area 1). Beating him gives
@ the BOULDERBADGE and TM39 Rock Tomb, marks the gym's trainers beaten, sends the gym guide
@ outside home and brings out Oak's aide by Pewter's east exit (VAR_KANTO_PEWTER_SCENE 1).
PewterCity_Gym_EventScript_Brock::
	trainerbattle_single TRAINER_KANTO_LEADER_BROCK, PewterCity_Gym_Text_BrockIntro, PewterCity_Gym_Text_BrockDefeat, PewterCity_Gym_EventScript_DefeatedBrock, NO_MUSIC
	goto_if_unset FLAG_KANTO_STORY_GOT_TM39_FROM_BROCK, PewterCity_Gym_EventScript_GiveTM39
	msgbox PewterCity_Gym_Text_BrockPostBattle, MSGBOX_DEFAULT
	release
	end

PewterCity_Gym_EventScript_DefeatedBrock::
	message PewterCity_Gym_Text_ReceivedBoulderBadge
	waitmessage
	call Common_EventScript_PlayGymBadgeFanfare
	msgbox PewterCity_Gym_Text_ExplainBoulderBadge, MSGBOX_DEFAULT
	setflag FLAG_BADGE_KANTO_1_GET
	setvar VAR_KANTO_PEWTER_SCENE, 1
	setflag FLAG_KANTO_HIDE_PEWTER_CITY_GYM_GUIDE
	clearflag FLAG_KANTO_HIDE_PEWTER_CITY_RUNNING_SHOES_GUY
	settrainerflag TRAINER_KANTO_CAMPER_LIAM
	settrainerflag TRAINER_DITTO_PEWTER_PICNICKER
	settrainerflag TRAINER_DITTO_PEWTER_HIKER
	goto PewterCity_Gym_EventScript_GiveTM39
	end

PewterCity_Gym_EventScript_GiveTM39::
	msgbox PewterCity_Gym_Text_TakeThisWithYou, MSGBOX_DEFAULT
	checkitemspace ITEM_TM39
	goto_if_eq VAR_RESULT, FALSE, PewterCity_Gym_EventScript_NoRoomForTM39
	giveitem ITEM_TM39
	setflag FLAG_KANTO_STORY_GOT_TM39_FROM_BROCK
	msgbox PewterCity_Gym_Text_ExplainTM39, MSGBOX_DEFAULT
	release
	end

PewterCity_Gym_EventScript_NoRoomForTM39::
	msgbox PewterCity_Gym_Text_DontHaveRoomForThis, MSGBOX_DEFAULT
	release
	end

PewterCity_Gym_EventScript_GymGuy::
	lock
	faceplayer
	goto_if_set FLAG_BADGE_KANTO_1_GET, PewterCity_Gym_EventScript_GymGuyPostVictory
	msgbox PewterCity_Gym_Text_LetMeTakeYouToTheTop, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, YES, PewterCity_Gym_EventScript_GymGuyTakeMeToTop
	msgbox PewterCity_Gym_Text_ItsFreeLetsGetHappening
	goto PewterCity_Gym_EventScript_GymGuyAdvice
	end

PewterCity_Gym_EventScript_GymGuyPostVictory::
	msgbox PewterCity_Gym_Text_YoureChampMaterial
	release
	end

PewterCity_Gym_EventScript_GymGuyTakeMeToTop::
	msgbox PewterCity_Gym_Text_LetsGetHappening
	goto PewterCity_Gym_EventScript_GymGuyAdvice
	end

PewterCity_Gym_EventScript_GymGuyAdvice::
	msgbox PewterCity_Gym_Text_TryDifferentPartyOrders
	release
	end

@ Project Ditto: two trainers FireRed's gym does not have.
PewterCity_Gym_EventScript_Tess::
	trainerbattle_single TRAINER_DITTO_PEWTER_PICNICKER, PewterCity_Gym_Text_TessIntro, PewterCity_Gym_Text_TessDefeat
	msgbox PewterCity_Gym_Text_TessPostBattle, MSGBOX_AUTOCLOSE
	end

PewterCity_Gym_EventScript_Grant::
	trainerbattle_single TRAINER_DITTO_PEWTER_HIKER, PewterCity_Gym_Text_GrantIntro, PewterCity_Gym_Text_GrantDefeat
	msgbox PewterCity_Gym_Text_GrantPostBattle, MSGBOX_AUTOCLOSE
	end

@ Project Ditto: NEW LINES for Sasha's review
PewterCity_Gym_Text_TessIntro:
	.string "I found my OMANYTE's fossil on a\n"
	.string "picnic. Want to see it battle?$"

PewterCity_Gym_Text_TessDefeat:
	.string "Washed away!$"

PewterCity_Gym_Text_TessPostBattle:
	.string "Not every ROCK type minds water.\n"
	.string "Remember that when you face BROCK.$"

PewterCity_Gym_Text_GrantIntro:
	.string "I hauled these POKéMON down from\n"
	.string "MT. MOON with my own two hands!$"

PewterCity_Gym_Text_GrantDefeat:
	.string "Whoa! A rockslide!$"

PewterCity_Gym_Text_GrantPostBattle:
	.string "BROCK is tougher than any mountain\n"
	.string "I ever climbed. Good luck!$"

PewterCity_Gym_Text_BrockIntro:
	.string "So, you're here. I'm BROCK.\n"
	.string "I'm PEWTER's GYM LEADER.\p"
	.string "My rock-hard willpower is evident\n"
	.string "even in my POKéMON.\p"
	.string "My POKéMON are all rock hard, and\n"
	.string "have true-grit determination.\p"
	.string "That's right - my POKéMON are all\n"
	.string "the ROCK type!\p"
	.string "Fuhaha! You're going to challenge\n"
	.string "me knowing that you'll lose?\p"
	.string "That's the TRAINER's honor that\n"
	.string "compels you to challenge me.\p"
	.string "Fine, then!\n"
	.string "Show me your best!$"

PewterCity_Gym_Text_BrockDefeat:
	.string "I took you for granted, and so\n"
	.string "I lost.\p"
	.string "As proof of your victory, I confer\n"
	.string "on you this…the official POKéMON\l"
	.string "LEAGUE BOULDERBADGE.$"

PewterCity_Gym_Text_ReceivedBoulderBadge:
	.string "{PLAYER} received the BOULDERBADGE\n"
	.string "from BROCK!$"

@ Project Ditto: NEW LINE for Sasha's review
PewterCity_Gym_Text_ExplainBoulderBadge:
	.string "With the BOULDERBADGE, you can use\n"
	.string "the move FLASH outside of battle.\p"
	.string "Of course, a POKéMON must know the\n"
	.string "move FLASH to use it.$"

PewterCity_Gym_Text_TakeThisWithYou:
	.string "Wait!\n"
	.string "Take this with you.$"

PewterCity_Gym_Text_ExplainTM39:
	.string "TM39 contains ROCK TOMB.\p"
	.string "It hurls boulders at the foe and\n"
	.string "lowers its SPEED.$"

PewterCity_Gym_Text_DontHaveRoomForThis:
	.string "You don't have room for this.$"

PewterCity_Gym_Text_BrockPostBattle:
	.string "There are all kinds of TRAINERS in\n"
	.string "this huge world of ours.\p"
	.string "You appear to be very gifted as a\n"
	.string "POKéMON TRAINER.\p"
	.string "So let me make a suggestion.\p"
	.string "Go to the GYM in CERULEAN and test\n"
	.string "your abilities.$"

PewterCity_Gym_Text_LetMeTakeYouToTheTop:
	.string "Hiya!\n"
	.string "Do you want to dream big?\p"
	.string "Do you dare to dream of becoming\n"
	.string "the POKéMON champ?\p"
	.string "I'm no TRAINER, but I can advise\n"
	.string "you on how to win.\p"
	.string "Let me take you to the top!$"

PewterCity_Gym_Text_YoureChampMaterial:
	.string "Just as I thought!\n"
	.string "You're POKéMON champ material!$"

PewterCity_Gym_Text_LetsGetHappening:
	.string "All right!\n"
	.string "Let's get happening!$"

PewterCity_Gym_Text_ItsFreeLetsGetHappening:
	.string "It's a free service!\n"
	.string "Let's get happening!$"

PewterCity_Gym_Text_TryDifferentPartyOrders:
	.string "The first POKéMON out in a match is\n"
	.string "at the left of the POKéMON LIST.\p"
	.string "By changing the order of POKéMON,\n"
	.string "you may gain an advantage.\p"
	.string "Try different orders to suit your\n"
	.string "opponent's party.$"

@ BEGIN ditto:import_frlg_events (generated, do not edit by hand)
@ FireRed's events for PewterCity_Gym, translated by tools/ditto/import_frlg_events.py.

PewterCity_Gym_MapScripts::
	.byte 0

PewterCity_Gym_EventScript_Liam::
	trainerbattle_single TRAINER_KANTO_CAMPER_LIAM, PewterCity_Gym_Text_LiamIntro, PewterCity_Gym_Text_LiamDefeat
	msgbox PewterCity_Gym_Text_LiamPostBattle, MSGBOX_AUTOCLOSE
	end

PewterCity_Gym_EventScript_GymStatue::
	lockall
	goto_if_set FLAG_BADGE_KANTO_1_GET, PewterCity_Gym_EventScript_GymStatuePostVictory
	msgbox PewterCity_Gym_Text_GymStatue
	releaseall
	end

PewterCity_Gym_EventScript_GymStatuePostVictory::
	msgbox PewterCity_Gym_Text_GymStatuePlayerWon
	releaseall
	end

PewterCity_Gym_Text_LiamIntro:
	.string "Stop right there, kid!\p"
	.string "You're ten thousand light-years \n"
	.string "from facing BROCK!$"

PewterCity_Gym_Text_LiamDefeat:
	.string "Darn!\p"
	.string "Light-years isn't time…\n"
	.string "It measures distance!$"

PewterCity_Gym_Text_LiamPostBattle:
	.string "You're pretty hot.\n"
	.string "…But not as hot as BROCK!$"

PewterCity_Gym_Text_GymStatue:
	.string "PEWTER POKéMON GYM\n"
	.string "LEADER: BROCK\p"
	.string "WINNING TRAINERS:\n"
	.string "{KANTO_RIVAL}$"

PewterCity_Gym_Text_GymStatuePlayerWon:
	.string "PEWTER POKéMON GYM\n"
	.string "LEADER: BROCK\p"
	.string "WINNING TRAINERS:\n"
	.string "{KANTO_RIVAL}, {PLAYER}$"
@ END ditto:import_frlg_events
