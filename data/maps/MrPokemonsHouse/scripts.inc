@ Project Ditto: Mr. Pokemon's house (johto_scripting.md, area 1). The MYSTERY EGG, Oak's visit and the
@ news of the theft, as in Crystal, with two changes: the player already owns a POKeDEX (Oak's gift is
@ 2 RARE CANDIES instead; substitute reward, Sasha reviews) and the news from the lab comes by
@ mail to MR.POKEMON (Crystal's phone call; there is no POKeGEAR).
MrPokemonsHouse_MapScripts::
	map_script MAP_SCRIPT_ON_FRAME_TABLE, MrPokemonsHouse_OnFrame
	.byte 0

MrPokemonsHouse_OnFrame:
	map_script_2 VAR_JOHTO_A1_PROGRESS, 2, MrPokemonsHouse_EventScript_MeetMrPokemon
	map_script_2 VAR_JOHTO_A1_PROGRESS, 3, MrPokemonsHouse_EventScript_MeetMrPokemon
	.2byte 0

MrPokemonsHouse_EventScript_MeetMrPokemon::
	lockall
	playse SE_PIN
	applymovement LOCALID_MR_POKEMONS_HOUSE_MR_POKEMON, Common_Movement_ExclamationMark
	waitmovement 0
	applymovement LOCALID_MR_POKEMONS_HOUSE_MR_POKEMON, Common_Movement_FaceDown
	waitmovement 0
	msgbox MrPokemonsHouse_Intro1, MSGBOX_DEFAULT
	closemessage
	@ from the door (2, 7) to stand below MR.POKEMON, as in Crystal
	applymovement LOCALID_PLAYER, MrPokemonsHouse_Movement_ToMrPokemon
	waitmovement 0
	msgbox MrPokemonsHouse_Intro2, MSGBOX_DEFAULT
	giveitem ITEM_MYSTERY_EGG
	setflag FLAG_JOHTO_A1_GOT_MYSTERY_EGG
	msgbox MrPokemonsHouse_Intro3, MSGBOX_DEFAULT
	applymovement LOCALID_MR_POKEMONS_HOUSE_MR_POKEMON, Common_Movement_FaceRight
	waitmovement 0
	msgbox MrPokemonsHouse_Intro4, MSGBOX_DEFAULT
	applymovement LOCALID_MR_POKEMONS_HOUSE_MR_POKEMON, Common_Movement_FaceDown
	applymovement LOCALID_MR_POKEMONS_HOUSE_OAK, Common_Movement_FaceLeft
	waitmovement 0
	msgbox MrPokemonsHouse_Intro5, MSGBOX_DEFAULT
	closemessage
	playbgm MUS_GSC_PROF_OAK, FALSE
	applymovement LOCALID_MR_POKEMONS_HOUSE_OAK, MrPokemonsHouse_Movement_OakToPlayer
	waitmovement 0
	applymovement LOCALID_PLAYER, Common_Movement_FaceRight
	waitmovement 0
@ Project Ditto: NEW LINE for Sasha's review (Crystal's Oak gives a POKeDEX; the player owns one, so he gives RARE CANDIES)
	msgbox MrPokemonsHouse_Text_OakSpeech, MSGBOX_DEFAULT
	giveitem ITEM_RARE_CANDY, 2
	setflag FLAG_JOHTO_A1_GOT_RED_SCALE_GIFT
	msgbox MrPokemonsHouse_Oak2, MSGBOX_DEFAULT
	closemessage
	applymovement LOCALID_PLAYER, Common_Movement_FaceDown
	applymovement LOCALID_MR_POKEMONS_HOUSE_OAK, MrPokemonsHouse_Movement_OakExits
	waitmovement 0
	playse SE_EXIT
	removeobject LOCALID_MR_POKEMONS_HOUSE_OAK
	setflag FLAG_JOHTO_HIDE_MR_POKEMONS_HOUSE_OAK
	waitse
	fadedefaultbgm
	delay 15
	applymovement LOCALID_PLAYER, Common_Movement_FaceUp
	waitmovement 0
	msgbox MrPokemonsHouse_Heal, MSGBOX_DEFAULT
	closemessage
	call Common_EventScript_OutOfCenterPartyHeal
	msgbox MrPokemonsHouse_DependingOnYou, MSGBOX_DEFAULT
@ Project Ditto: NEW LINE for Sasha's review (Crystal's phone call "someone stole a POKeMON from the LAB")
	msgbox MrPokemonsHouse_Text_MailFromElm, MSGBOX_DEFAULT
	@ Crystal: EVENT_RIVAL_NEW_BARK_TOWN set (the rival leaves New Bark), the neighbour goes home, the officer
	@ arrives at the lab, and the rival's starter ball is gone from it.
	setflag FLAG_JOHTO_HIDE_RIVAL_NEW_BARK_TOWN
	setflag FLAG_JOHTO_HIDE_PLAYERS_HOUSE_1F_NEIGHBOR
	clearflag FLAG_JOHTO_HIDE_PLAYERS_NEIGHBORS_HOUSE_NEIGHBOR
	clearflag FLAG_JOHTO_HIDE_COP_IN_ELMS_LAB
	call_if_eq VAR_JOHTO_STARTER, SPECIES_TOTODILE, MrPokemonsHouse_EventScript_RivalTookChikorita
	call_if_eq VAR_JOHTO_STARTER, SPECIES_CHIKORITA, MrPokemonsHouse_EventScript_RivalTookCyndaquil
	call_if_eq VAR_JOHTO_STARTER, SPECIES_CYNDAQUIL, MrPokemonsHouse_EventScript_RivalTookTotodile
	setvar VAR_JOHTO_A1_PROGRESS, 4
	releaseall
	end

MrPokemonsHouse_Movement_ToMrPokemon:
	walk_right
	walk_up
	step_end

MrPokemonsHouse_Movement_OakToPlayer:
	walk_down
	walk_left
	walk_left
	step_end

MrPokemonsHouse_Movement_OakExits:
	walk_down
	walk_left
	face_down
	step_end

MrPokemonsHouse_EventScript_RivalTookChikorita::
	setflag FLAG_JOHTO_HIDE_CHIKORITA_POKEBALL_IN_ELMS_LAB
	return

MrPokemonsHouse_EventScript_RivalTookCyndaquil::
	setflag FLAG_JOHTO_HIDE_CYNDAQUIL_POKEBALL_IN_ELMS_LAB
	return

MrPokemonsHouse_EventScript_RivalTookTotodile::
	setflag FLAG_JOHTO_HIDE_TOTODILE_POKEBALL_IN_ELMS_LAB
	return

MrPokemonsHouse_MrPokemonScript::
	lock
	faceplayer
	checkitem ITEM_RED_SCALE
	goto_if_eq VAR_RESULT, TRUE, MrPokemonsHouse_EventScript_RedScale
	goto_if_set FLAG_JOHTO_A1_GAVE_EGG_TO_ELM, MrPokemonsHouse_EventScript_AlwaysNew
	msgbox MrPokemonsHouse_DependingOnYou, MSGBOX_DEFAULT
	release
	end

MrPokemonsHouse_EventScript_AlwaysNew::
	msgbox MrPokemonsHouse_AlwaysNew, MSGBOX_DEFAULT
	release
	end

MrPokemonsHouse_EventScript_RedScale::
	msgbox MrPokemonsHouse_GimmeScale, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, MrPokemonsHouse_EventScript_RefusedScale
	checkitemspace ITEM_EXP_SHARE
	goto_if_eq VAR_RESULT, FALSE, MrPokemonsHouse_EventScript_NoRoom
	giveitem ITEM_EXP_SHARE
	removeitem ITEM_RED_SCALE
	goto MrPokemonsHouse_EventScript_AlwaysNew
	end

MrPokemonsHouse_EventScript_RefusedScale::
	msgbox MrPokemonsHouse_Disappointed, MSGBOX_DEFAULT
	release
	end

MrPokemonsHouse_EventScript_NoRoom::
	msgbox gText_TooBadBagIsFull, MSGBOX_DEFAULT
	release
	end

@ Oak waits here before the visit; he leaves in the scene above.
MrPokemonsHouse_ObjectEvent::
@ Project Ditto: NEW LINE for Sasha's review
	msgbox MrPokemonsHouse_Text_OakWaiting, MSGBOX_NPC
	end

@ Project Ditto: NEW LINE for Sasha's review
MrPokemonsHouse_Text_OakSpeech:
	.string "OAK: Aha! {PLAYER}! It's me, OAK!\p"
	.string "Fancy meeting you all the way out\n"
	.string "here!\p"
	.string "I was just visiting my old friend\n"
	.string "MR.POKéMON.\p"
	.string "I heard you were running an errand for\n"
	.string "PROF.ELM, so I waited here.\p"
	.string "Oh! What's this? A rare POKéMON!\p"
	.string "Hm, I see! I understand why PROF.ELM\n"
	.string "gave you a POKéMON for this errand.\p"
	.string "He saw that you would treat your\n"
	.string "POKéMON with love and care.\p"
	.string "Your POKéDEX has surely grown since\n"
	.string "I last saw it. Here, take these.$"

MrPokemonsHouse_Text_MailFromElm:
	.string "MR.POKéMON: Oh, wait! A mail from\n"
	.string "PROF.ELM just arrived.\p"
	.string "…Someone broke into his LAB and stole\n"
	.string "a POKéMON!\p"
	.string "He wants you to come back at once!\n"
	.string "Take the EGG to him.$"

MrPokemonsHouse_Text_OakWaiting:
	.string "OAK: I'm waiting for someone to\n"
	.string "arrive.$"

MrPokemonsHouse_Intro1:
	.string "Hello, hello! You must be {PLAYER}.\p"
	.string "PROF.ELM said that you would visit.$"

MrPokemonsHouse_Intro2:
	.string "This is what I want PROF.ELM to examine.$"

MrPokemonsHouse_Intro3:
	.string "I know a couple who run a POKéMON\n"
	.string "DAY-CARE service.\p"
	.string "They gave me that EGG.\p"
	.string "I was intrigued, so I sent mail to\n"
	.string "PROF.ELM.\p"
	.string "For POKéMON evolution, PROF.ELM is the\n"
	.string "authority.$"

MrPokemonsHouse_Intro4:
	.string "Even PROF.OAK here recognizes that.$"

MrPokemonsHouse_Intro5:
	.string "If my assumption is correct, PROF. ELM\n"
	.string "will know it.$"

MrPokemonsHouse_Oak2:
	.string "Go meet many kinds of POKéMON and\n"
	.string "complete that POKéDEX!\p"
	.string "But I've stayed too long.\p"
	.string "I have to get to GOLDENROD for my usual\n"
	.string "radio show.\p"
	.string "{PLAYER}, I'm counting on you!$"

MrPokemonsHouse_Heal:
	.string "You are returning to PROF.ELM?\p"
	.string "Here. Your POKéMON should have some\n"
	.string "rest.$"

MrPokemonsHouse_DependingOnYou:
	.string "I'm depending on you!$"

MrPokemonsHouse_AlwaysNew:
	.string "Life is delightful! Always, new\n"
	.string "discoveries to be made!$"

MrPokemonsHouse_GimmeScale:
	.string "Hm? That SCALE! What's that? A red\n"
	.string "GYARADOS?\p"
	.string "That's rare! I, I want it…\p"
	.string "{PLAYER}, would you care to trade it?\p"
	.string "I can offer this EXP.SHARE I got from\n"
	.string "PROF.OAK.$"

MrPokemonsHouse_Disappointed:
	.string "That's disappointing. That happens to\n"
	.string "be very rare.$"

@ BEGIN ditto:import_crystal_events (generated, do not edit by hand)
@ Crystal's events for MrPokemonsHouse, translated by tools/ditto/import_crystal_events.py.
@ Crystal scene script not ported (story state): MrPokemonsHouseMeetMrPokemonScene, SCENE_MRPOKEMONSHOUSE_MEET_MR_POKEMON
@ Crystal scene script not ported (story state): MrPokemonsHouseNoopScene, SCENE_MRPOKEMONSHOUSE_NOOP

MrPokemonsHouse_ForeignMagazines::
	msgbox MrPokemonsHouse_ForeignMagazinesText, MSGBOX_SIGN
	end

MrPokemonsHouse_BrokenComputer::
	msgbox MrPokemonsHouse_BrokenComputerText, MSGBOX_SIGN
	end

MrPokemonsHouse_StrangeCoins::
	msgbox MrPokemonsHouse_StrangeCoinsText, MSGBOX_SIGN
	end

MrPokemonsHouse_ForeignMagazinesText:
	.string "It's packed with foreign magazines.\p"
	.string "Can't even read their titles…$"

MrPokemonsHouse_BrokenComputerText:
	.string "It's a big computer. Hmm. It's broken.$"

MrPokemonsHouse_StrangeCoinsText:
	.string "A whole pile of strange coins!\p"
	.string "Maybe they're from another country…$"
@ END ditto:import_crystal_events
