@ Project Ditto: Crystal's friendship check (GetFirstPokemonHappiness >= 150) is the lead's friendship
@ score FRIENDSHIP_150_TO_199 or more. The reward is Emerald's TM37 Sandstorm, as Crystal has it.
Route27SandstormHouse_SandstormHouseWoman::
	lock
	faceplayer
	goto_if_set FLAG_JOHTO_A1_GOT_SANDSTORM_TM, Route27SandstormHouse_EventScript_AlreadyGot
	msgbox Route27SandstormHouse_Text1, MSGBOX_DEFAULT
	specialvar VAR_RESULT, GetLeadMonFriendshipScore
	goto_if_lt VAR_RESULT, FRIENDSHIP_150_TO_199, Route27SandstormHouse_EventScript_Disloyal
	msgbox Route27SandstormHouse_Loyal, MSGBOX_DEFAULT
	checkitemspace ITEM_TM37
	goto_if_eq VAR_RESULT, FALSE, Route27SandstormHouse_EventScript_NoRoom
	giveitem ITEM_TM37
	setflag FLAG_JOHTO_A1_GOT_SANDSTORM_TM
Route27SandstormHouse_EventScript_AlreadyGot::
	msgbox Route27SandstormHouse_Desc, MSGBOX_DEFAULT
	release
	end

Route27SandstormHouse_EventScript_Disloyal::
	msgbox Route27SandstormHouse_Disloyal, MSGBOX_DEFAULT
	release
	end

Route27SandstormHouse_EventScript_NoRoom::
	msgbox gText_TooBadBagIsFull, MSGBOX_DEFAULT
	release
	end

Route27SandstormHouse_Text1:
	.string "Where are you off to with POKéMON?\p"
	.string "POKéMON LEAGUE?\p"
	.string "Are your POKéMON loyal enough for you\n"
	.string "to win?\p"
	.string "Let me see…$"

Route27SandstormHouse_Loyal:
	.string "Ah! Your POKéMON trusts you very much.\p"
	.string "It's nice to see a good trainer.\p"
	.string "Here. A gift for your journey.$"

Route27SandstormHouse_Disloyal:
	.string "If it doesn't come to trust you some\n"
	.string "more, it could be tough going.\p"
	.string "Trust is the tie that binds POKéMON and\n"
	.string "trainers.$"

Route27SandstormHouse_Desc:
	.string "TM37 happens to be SANDSTORM.\p"
	.string "It's a move that inflicts damage on\n"
	.string "both battlers.\p"
	.string "It's for advanced trainers only.\p"
	.string "Use it if you dare. Good luck!$"

@ BEGIN ditto:import_crystal_events (generated, do not edit by hand)
@ Crystal's events for Route27SandstormHouse, translated by tools/ditto/import_crystal_events.py.

Route27SandstormHouse_MapScripts::
	.byte 0

Route27SandstormHouse_SandstormHouseBookshelf::
	goto DittoJohto_EventScript_MagazineBookshelf
@ END ditto:import_crystal_events
