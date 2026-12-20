@ Project Ditto: hand-scripted from FireRed (kanto_scripting.md, area 4).
@ Oak's aide gives the EVERSTONE for twenty species caught. This game has one National
@ POKeDEX, so the count is the national one (ScriptGetPokedexInfo with VAR_0x8004 = 1).
Route10_PokemonCenter_1F_EventScript_Aide::
	lock
	faceplayer
	call Route10_PokemonCenter_1F_EventScript_GetAideRequestInfo
	goto_if_set FLAG_KANTO_GOT_EVERSTONE_FROM_OAKS_AIDE, Route10_PokemonCenter_1F_EventScript_AlreadyGotEverstone
	msgbox Route10_PokemonCenter_1F_Text_GiveEverstoneIfCaught20Mons, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, Route10_PokemonCenter_1F_EventScript_AideDeclineCheckMons
	setvar VAR_0x8004, 1
	special ScriptGetPokedexInfo
	buffernumberstring STR_VAR_3, VAR_0x8006
	call Route10_PokemonCenter_1F_EventScript_GetAideRequestInfo
	goto_if_lt VAR_0x8006, 20, Route10_PokemonCenter_1F_EventScript_AideHaventCaughtEnough
	msgbox Route10_PokemonCenter_1F_Text_GreatHereYouGo, MSGBOX_DEFAULT
	checkitemspace ITEM_EVERSTONE
	goto_if_eq VAR_RESULT, FALSE, Route10_PokemonCenter_1F_EventScript_AideNoRoomForItem
	giveitem ITEM_EVERSTONE
	setflag FLAG_KANTO_GOT_EVERSTONE_FROM_OAKS_AIDE
	msgbox Route10_PokemonCenter_1F_Text_ExplainEverstone, MSGBOX_DEFAULT
	release
	end

Route10_PokemonCenter_1F_EventScript_AlreadyGotEverstone::
	msgbox Route10_PokemonCenter_1F_Text_ExplainEverstone, MSGBOX_DEFAULT
	release
	end

Route10_PokemonCenter_1F_EventScript_GetAideRequestInfo::
	buffernumberstring STR_VAR_1, 20
	bufferitemname STR_VAR_2, ITEM_EVERSTONE
	return

Route10_PokemonCenter_1F_EventScript_AideHaventCaughtEnough::
	msgbox Route10_PokemonCenter_1F_Text_AideHaventCaughtEnough, MSGBOX_DEFAULT
	release
	end

Route10_PokemonCenter_1F_EventScript_AideNoRoomForItem::
	msgbox Route10_PokemonCenter_1F_Text_AideNoRoomForItem, MSGBOX_DEFAULT
	release
	end

Route10_PokemonCenter_1F_EventScript_AideDeclineCheckMons::
	msgbox Route10_PokemonCenter_1F_Text_AideComeBackForItem, MSGBOX_DEFAULT
	release
	end

Route10_PokemonCenter_1F_Text_GiveEverstoneIfCaught20Mons:
	.string "Oh… {PLAYER}!\n"
	.string "I've been looking for you!\p"
	.string "It's me, one of the ever-present\n"
	.string "AIDES to PROF. OAK.\p"
	.string "If your POKéDEX has complete data\n"
	.string "on twenty species, I'm supposed to\l"
	.string "give you a reward from PROF. OAK.\p"
	.string "He entrusted me with this\n"
	.string "EVERSTONE.\p"
	.string "So, {PLAYER}, let me ask you.\p"
	.string "Have you gathered data on at least\n"
	.string "twenty kinds of POKéMON?$"

Route10_PokemonCenter_1F_Text_GreatHereYouGo:
	.string "Great! You have caught or owned\n"
	.string "{STR_VAR_3} kinds of POKéMON!\p"
	.string "Congratulations!\n"
	.string "Here you go!$"

Route10_PokemonCenter_1F_Text_ExplainEverstone:
	.string "Making POKéMON evolve certainly\n"
	.string "can add to the POKéDEX.\p"
	.string "However, at times, you may not\n"
	.string "want a certain POKéMON to evolve.\p"
	.string "In that case, give the EVERSTONE\n"
	.string "to that POKéMON.\p"
	.string "It will prevent evolution according\n"
	.string "to the PROFESSOR.$"

@ FireRed's shared aide lines (data/text/aide.inc there).
Route10_PokemonCenter_1F_Text_AideHaventCaughtEnough:
	.string "Let's see…\n"
	.string "Uh-oh! You have caught only\l"
	.string "{STR_VAR_3} kinds of POKéMON!\p"
	.string "You need {STR_VAR_1} kinds\n"
	.string "if you want the {STR_VAR_2}.$"

Route10_PokemonCenter_1F_Text_AideComeBackForItem:
	.string "…Oh. I see.\p"
	.string "When you get {STR_VAR_1} kinds of POKéMON,\n"
	.string "come back for the {STR_VAR_2}.$"

Route10_PokemonCenter_1F_Text_AideNoRoomForItem:
	.string "Oh! I see you don't have any\n"
	.string "room for the {STR_VAR_2}.$"

@ BEGIN ditto:import_frlg_events (generated, do not edit by hand)
@ FireRed's events for Route10_PokemonCenter_1F, translated by tools/ditto/import_frlg_events.py.
@ FireRed map scripts not ported (story state): MAP_SCRIPT_ON_TRANSITION Route10_PokemonCenter_1F_OnTransition

Route10_PokemonCenter_1F_MapScripts::
	map_script MAP_SCRIPT_ON_TRANSITION, Route10_PokemonCenter_1F_OnTransition_Respawn
	.byte 0

Route10_PokemonCenter_1F_OnTransition_Respawn:
	setrespawn HEAL_LOCATION_KANTO_ROUTE10
	end

Route10_PokemonCenter_1F_EventScript_Nurse::
	setvar VAR_0x800B, LOCALID_ROUTE10_NURSE
	call Common_EventScript_PkmnCenterNurse
	waitmessage
	waitbuttonpress
	release
	end

Route10_PokemonCenter_1F_EventScript_Gentleman::
	msgbox Route10_PokemonCenter_1F_Text_EveryTypeStrongerThanOthers, MSGBOX_NPC
	end

Route10_PokemonCenter_1F_EventScript_FatMan::
	msgbox Route10_PokemonCenter_1F_Text_NuggetUselessSoldFor5000, MSGBOX_NPC
	end

Route10_PokemonCenter_1F_EventScript_Youngster::
	msgbox Route10_PokemonCenter_1F_Text_HeardGhostsHauntLavender, MSGBOX_NPC
	end

Route10_PokemonCenter_1F_Text_EveryTypeStrongerThanOthers:
	.string "The types of POKéMON match up\n"
	.string "differently with each other.\p"
	.string "Every type is stronger than some\n"
	.string "types and weaker than others.$"

Route10_PokemonCenter_1F_Text_NuggetUselessSoldFor5000:
	.string "A NUGGET is totally useless.\n"
	.string "So I sold it for ¥5000.$"

Route10_PokemonCenter_1F_Text_HeardGhostsHauntLavender:
	.string "I heard that ghosts haunt\n"
	.string "LAVENDER TOWN.$"
@ END ditto:import_frlg_events
