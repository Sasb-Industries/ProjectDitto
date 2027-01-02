@ Project Ditto: Blackthorn Gym, hand-scripted from Crystal (johto_scripting.md, area 8). Clair is
@ fought here (TRAINER_JOHTO_CLAIR1); her badge comes in the Dragon Shrine after the elder's quiz.
@ Crystal's boulder callback: each 2F boulder that has fallen fills the floor below it.
BlackthornGym1F_MapScripts::
	map_script MAP_SCRIPT_ON_LOAD, BlackthornGym1F_OnLoad
	.byte 0

BlackthornGym1F_OnLoad:
	call_if_set FLAG_JOHTO_HIDE_BOULDER_IN_BLACKTHORN_GYM_1, BlackthornGym1F_Fill1
	call_if_set FLAG_JOHTO_HIDE_BOULDER_IN_BLACKTHORN_GYM_2, BlackthornGym1F_Fill2
	call_if_set FLAG_JOHTO_HIDE_BOULDER_IN_BLACKTHORN_GYM_3, BlackthornGym1F_Fill3
	end

BlackthornGym1F_Fill1::
	setmetatile 8, 2, METATILE_Johto_GymDragon_LAVA, TRUE
	setmetatile 9, 2, METATILE_Johto_GymDragon_FLOOR, FALSE
	setmetatile 8, 3, METATILE_Johto_GymDragon_BOULDER, FALSE
	setmetatile 9, 3, METATILE_Johto_GymDragon_FLOOR, FALSE
	return

BlackthornGym1F_Fill2::
	setmetatile 2, 4, METATILE_Johto_GymDragon_LAVA, TRUE
	setmetatile 3, 4, METATILE_Johto_GymDragon_FLOOR, FALSE
	setmetatile 2, 5, METATILE_Johto_GymDragon_BOULDER, FALSE
	setmetatile 3, 5, METATILE_Johto_GymDragon_LAVA_EDGE, TRUE
	return

BlackthornGym1F_Fill3::
	setmetatile 8, 6, METATILE_Johto_GymDragon_LAVA, TRUE
	setmetatile 9, 6, METATILE_Johto_GymDragon_FLOOR, FALSE
	setmetatile 8, 7, METATILE_Johto_GymDragon_BOULDER, FALSE
	setmetatile 9, 7, METATILE_Johto_GymDragon_FLOOR, FALSE
	return

BlackthornGym1F_EventScript_Clair::
	lock
	faceplayer
	goto_if_set FLAG_BADGE_JOHTO_8_GET, BlackthornGym1F_ClairBadge
	goto_if_set FLAG_JOHTO_A8_BEAT_CLAIR, BlackthornGym1F_ClairFought
	msgbox BlackthornGym1F_Text_ClairIntro, MSGBOX_DEFAULT
	trainerbattle_no_intro TRAINER_JOHTO_CLAIR1, BlackthornGym1F_Text_ClairWin
	setflag FLAG_JOHTO_A8_BEAT_CLAIR
	msgbox BlackthornGym1F_Text_GoToDragonsDen, MSGBOX_DEFAULT
	settrainerflag TRAINER_JOHTO_COOLTRAINERM_PAUL
	settrainerflag TRAINER_JOHTO_COOLTRAINERM_CODY
	settrainerflag TRAINER_JOHTO_COOLTRAINERM_MIKE
	settrainerflag TRAINER_JOHTO_COOLTRAINERF_FRAN
	settrainerflag TRAINER_JOHTO_COOLTRAINERF_LOLA
	clearflag FLAG_JOHTO_HIDE_MAHOGANY_MART_OWNERS
	release
	end

BlackthornGym1F_ClairFought::
	msgbox BlackthornGym1F_Text_TooMuchToExpect, MSGBOX_DEFAULT
	release
	end

BlackthornGym1F_ClairBadge::
	goto_if_set FLAG_JOHTO_A8_GOT_TM55, BlackthornGym1F_ClairLeague
	msgbox BlackthornGym1F_Text_KeptMeWaiting, MSGBOX_DEFAULT
	checkitemspace ITEM_TM55
	goto_if_eq VAR_RESULT, FALSE, BlackthornGym1F_ClairNoRoom
	giveitem ITEM_TM55
	setflag FLAG_JOHTO_A8_GOT_TM55
	msgbox BlackthornGym1F_Text_DescribeTM, MSGBOX_DEFAULT
BlackthornGym1F_ClairLeague::
	goto_if_set FLAG_BADGE_KANTO_8_GET, BlackthornGym1F_ClairLeagueAfterViridian
	msgbox BlackthornGym1F_Text_League, MSGBOX_DEFAULT
	release
	end

BlackthornGym1F_ClairLeagueAfterViridian::
	msgbox BlackthornGym1F_Text_LeagueAfterViridian, MSGBOX_DEFAULT
	release
	end

BlackthornGym1F_ClairNoRoom::
	msgbox BlackthornGym1F_Text_BagFull, MSGBOX_DEFAULT
	release
	end

BlackthornGym1F_BlackthornGymGuideScript::
	lock
	faceplayer
	goto_if_set FLAG_JOHTO_A8_BEAT_CLAIR, BlackthornGym1F_GuideWon
	msgbox BlackthornGym1F_Text_Guide, MSGBOX_DEFAULT
	release
	end

BlackthornGym1F_GuideWon::
	msgbox BlackthornGym1F_Text_GuideWin, MSGBOX_DEFAULT
	release
	end

BlackthornGym1F_BlackthornGymStatue::
	lockall
	goto_if_set FLAG_BADGE_JOHTO_8_GET, BlackthornGym1F_StatueWon
	msgbox BlackthornGym1F_Text_Statue, MSGBOX_DEFAULT
	releaseall
	end

BlackthornGym1F_StatueWon::
	msgbox BlackthornGym1F_Text_StatueWon, MSGBOX_DEFAULT
	releaseall
	end

@ Project Ditto: NEW LINE for Sasha's review (her third page)
BlackthornGym1F_Text_ClairIntro:
	.string "I am CLAIR.\p"
	.string "The world's best dragon master.\p"
	.string "So you're the one who routed TEAM\n"
	.string "ROCKET. Do you think that impresses me?\p"
	.string "I can hold my own against even the\n"
	.string "POKéMON LEAGUE's ELITE FOUR.\p"
	.string "Do you still want to take me on?\p"
	.string "…Fine. Let's do it!\p"
	.string "As a GYM LEADER, I will use my full power\n"
	.string "against any opponent!$"

BlackthornGym1F_Text_ClairWin:
	.string "I lost?\p"
	.string "I don't believe it. There must be some\n"
	.string "mistake…$"

BlackthornGym1F_Text_GoToDragonsDen:
	.string "I won't admit this.\p"
	.string "I may have lost, but you're still not\n"
	.string "ready for the POKéMON LEAGUE.\p"
	.string "I know. You should take the dragon user\n"
	.string "challenge.\p"
	.string "Behind this GYM is a place called\n"
	.string "DRAGON'S DEN.\p"
	.string "There is a small shrine at its center. Go\n"
	.string "there.\p"
	.string "If you can prove that you've lost your\n"
	.string "lazy ideals, I will recognize you as a\l"
	.string "trainer worthy of a GYM BADGE!$"

BlackthornGym1F_Text_TooMuchToExpect:
	.string "What's the matter?\p"
	.string "Is it too much to expect of you?$"

BlackthornGym1F_Text_KeptMeWaiting:
	.string "You've kept me waiting!\p"
	.string "Here! Take this!$"

BlackthornGym1F_Text_DescribeTM:
	.string "That contains DRAGONBREATH.\p"
	.string "No, it doesn't have anything to do with\n"
	.string "my breath.\p"
	.string "If you don't want it, you don't have to\n"
	.string "take it.$"

BlackthornGym1F_Text_BagFull:
	.string "What is this? You don't have room?$"

@ Project Ditto: story thread
BlackthornGym1F_Text_League:
	.string "What's the matter?\p"
	.string "Aren't you headed to the POKéMON\n"
	.string "LEAGUE?\p"
	.string "You came from KANTO, so you know the\n"
	.string "road: over TOHJO FALLS, and on east.\p"
	.string "The route there is very tough.\p"
	.string "The LEAGUE wants all eight of KANTO's\n"
	.string "BADGES, too.\p"
	.string "I hear VIRIDIAN's LEADER is back at\n"
	.string "last.\p"
	.string "Don't you dare lose at the POKéMON\n"
	.string "LEAGUE!\p"
	.string "If you do, I'll feel even worse about\n"
	.string "having lost to you!\p"
	.string "Give it everything you've got.$"

@ Project Ditto: NEW LINE for Sasha's review (from "You've beaten")
BlackthornGym1F_Text_Guide:
	.string "Yo! CHAMP in making!\p"
	.string "It's been a long journey, but we are\n"
	.string "almost done! Count on me!\p"
	.string "You've beaten DRAGON trainers before,\n"
	.string "I bet.\p"
	.string "But CLAIR raised hers in the DRAGON'S\n"
	.string "DEN itself. They fight like it!$"

@ Project Ditto: NEW LINE for Sasha's review (VIRIDIAN's badge is still to come)
BlackthornGym1F_Text_GuideWin:
	.string "You were great to beat CLAIR!\p"
	.string "The POKéMON LEAGUE can't be far off\n"
	.string "for you now.\p"
	.string "You're on the way to becoming the\n"
	.string "POKéMON CHAMPION!$"

BlackthornGym1F_Text_Statue:
	.string "BLACKTHORN CITY POKéMON GYM$"

BlackthornGym1F_Text_StatueWon:
	.string "BLACKTHORN CITY POKéMON GYM\p"
	.string "LEADER: CLAIR\p"
	.string "WINNING TRAINERS:\n"
	.string "{PLAYER}$"


@ Project Ditto: story thread
@ After GIOVANNI is beaten in VIRIDIAN, the news is old.
BlackthornGym1F_Text_LeagueAfterViridian:
	.string "What's the matter?\p"
	.string "Aren't you headed to the POKéMON\n"
	.string "LEAGUE?\p"
	.string "You came from KANTO, so you know the\n"
	.string "road: over TOHJO FALLS, and on east.\p"
	.string "The route there is very tough.\p"
	.string "The LEAGUE wants all eight of KANTO's\n"
	.string "BADGES, too.\p"
	.string "Don't you dare lose at the POKéMON\n"
	.string "LEAGUE!\p"
	.string "If you do, I'll feel even worse about\n"
	.string "having lost to you!\p"
	.string "Give it everything you've got.$"

BlackthornGym1F_TrainerCooltrainermPaul::
	trainerbattle_single TRAINER_JOHTO_COOLTRAINERM_PAUL, BlackthornGym1F_CooltrainermPaulSeenText, BlackthornGym1F_CooltrainermPaulBeatenText
	msgbox BlackthornGym1F_CooltrainermPaulAfterBattleText, MSGBOX_AUTOCLOSE
	end

@ Project Ditto: NEW LINE for Sasha's review
BlackthornGym1F_CooltrainermPaulSeenText:
	.string "You've seen dragons before?\p"
	.string "Not dragons raised like ours!$"

BlackthornGym1F_CooltrainermPaulBeatenText:
	.string "My dragon POKéMON lost?$"

BlackthornGym1F_CooltrainermPaulAfterBattleText:
	.string "LANCE told you that he'd like to see you\n"
	.string "again? Not a chance!$"

BlackthornGym1F_TrainerCooltrainerfLola::
	trainerbattle_single TRAINER_JOHTO_COOLTRAINERF_LOLA, BlackthornGym1F_CooltrainerfLolaSeenText, BlackthornGym1F_CooltrainerfLolaBeatenText
	msgbox BlackthornGym1F_CooltrainerfLolaAfterBattleText, MSGBOX_AUTOCLOSE
	end

BlackthornGym1F_CooltrainerfLolaSeenText:
	.string "Dragons are sacred POKéMON.\p"
	.string "They are full of life energy.\p"
	.string "If you're not serious, you won't be able\n"
	.string "to beat them.$"

BlackthornGym1F_CooltrainerfLolaBeatenText:
	.string "Way to go!$"

@ Project Ditto: NEW LINE for Sasha's review
BlackthornGym1F_CooltrainerfLolaAfterBattleText:
	.string "I train my DRATINI against my sister's\n"
	.string "DRAGONAIR.\p"
	.string "Only a dragon can teach a dragon.$"

@ BEGIN ditto:import_crystal_events (generated, do not edit by hand)
@ Crystal's events for BlackthornGym1F, translated by tools/ditto/import_crystal_events.py.
@ Crystal map callback not ported: MAPCALLBACK_TILES, BlackthornGym1FBouldersCallback

BlackthornGym1F_TrainerCooltrainermMike::
	trainerbattle_single TRAINER_JOHTO_COOLTRAINERM_MIKE, BlackthornGym1F_CooltrainermMikeSeenText, BlackthornGym1F_CooltrainermMikeBeatenText
	msgbox BlackthornGym1F_CooltrainermMikeAfterBattleText, MSGBOX_AUTOCLOSE
	end

BlackthornGym1F_CooltrainermMikeSeenText:
	.string "My chance of losing? Not even one\n"
	.string "percent!$"

BlackthornGym1F_CooltrainermMikeBeatenText:
	.string "That's odd.$"

BlackthornGym1F_CooltrainermMikeAfterBattleText:
	.string "I know my shortcomings now.\p"
	.string "Thanks for showing me!$"
@ END ditto:import_crystal_events
