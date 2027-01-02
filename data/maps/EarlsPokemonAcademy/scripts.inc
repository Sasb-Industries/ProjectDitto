@ Project Ditto: Earl's Pokemon Academy (johto_scripting.md, area 1). Crystal's blackboard menu
@ (PSN/PAR/SLP/BRN/FRZ) is a plain run through the five status entries, as this engine has no
@ matching two-column menu; Earl's spin and the Game Boy kids' turn-back are kept.
EarlsPokemonAcademy_AcademyEarl::
	lock
	faceplayer
	msgbox EarlsPokemonAcademy_EarlIntro, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, EarlsPokemonAcademy_EventScript_EarlPart1
	msgbox EarlsPokemonAcademy_EarlWin, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, EarlsPokemonAcademy_EventScript_EarlDone
EarlsPokemonAcademy_EventScript_EarlPart1::
	msgbox EarlsPokemonAcademy_EarlMore, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, EarlsPokemonAcademy_EventScript_EarlDone
	msgbox EarlsPokemonAcademy_EarlRaise, MSGBOX_DEFAULT
	release
	end

EarlsPokemonAcademy_EventScript_EarlDone::
	msgbox EarlsPokemonAcademy_EarlNoMore, MSGBOX_DEFAULT
	release
	end

EarlsPokemonAcademy_GameboyKid1Script::
	lock
	faceplayer
	msgbox EarlsPokemonAcademy_Kid1, MSGBOX_DEFAULT
	applymovement LOCALID_EARLS_POKEMON_ACADEMY_GAMEBOY_KID1, Common_Movement_FaceDown
	waitmovement 0
	release
	end

EarlsPokemonAcademy_GameboyKid2Script::
	lock
	faceplayer
	msgbox EarlsPokemonAcademy_Kid2, MSGBOX_DEFAULT
	applymovement LOCALID_EARLS_POKEMON_ACADEMY_GAMEBOY_KID2, Common_Movement_FaceDown
	waitmovement 0
	release
	end

EarlsPokemonAcademy_AcademyBlackboard::
	lockall
	msgbox EarlsPokemonAcademy_Blackboard, MSGBOX_DEFAULT
	msgbox EarlsPokemonAcademy_Poison, MSGBOX_DEFAULT
	msgbox EarlsPokemonAcademy_Paralysis, MSGBOX_DEFAULT
	msgbox EarlsPokemonAcademy_Sleep, MSGBOX_DEFAULT
	msgbox EarlsPokemonAcademy_Burn, MSGBOX_DEFAULT
	msgbox EarlsPokemonAcademy_Freeze, MSGBOX_DEFAULT
	releaseall
	end

EarlsPokemonAcademy_AcademyNotebook::
	lockall
	msgbox EarlsPokemonAcademy_Notebook0, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, EarlsPokemonAcademy_EventScript_NotebookDone
	msgbox EarlsPokemonAcademy_Notebook1, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, EarlsPokemonAcademy_EventScript_NotebookDone
	msgbox EarlsPokemonAcademy_Notebook2, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, EarlsPokemonAcademy_EventScript_NotebookDone
	msgbox EarlsPokemonAcademy_Notebook3, MSGBOX_DEFAULT
EarlsPokemonAcademy_EventScript_NotebookDone::
	releaseall
	end

@ Project Ditto: NEW LINE for Sasha's review (EARL teaches his class; the player only listens in)
EarlsPokemonAcademy_EarlIntro:
	.string "EARL, I am!\p"
	.string "Wonderful are POKéMON, yes!\p"
	.string "A visitor with many BADGES! Honored my\n"
	.string "academy is!\p"
	.string "Of winning, my lesson today is. Hear\n"
	.string "it, would you?$"

EarlsPokemonAcademy_EarlWin:
	.string "Good! My students, this I tell:\p"
	.string "In battle, POKéMON top on list jump\n"
	.string "out first!\p"
	.string "Know it already you do, I see!\p"
	.string "More, you want to hear?$"

EarlsPokemonAcademy_EarlMore:
	.string "So, my lesson on raising POKéMON, hear\n"
	.string "it would you?$"

EarlsPokemonAcademy_EarlRaise:
	.string "Fine! My students, this I tell:\p"
	.string "If POKéMON come out in battle even\n"
	.string "briefly, some EXP. Points it gets.\p"
	.string "At top of list put weak POKéMON.\p"
	.string "Switch in battle quick!\p"
	.string "This way, weak POKéMON strong become!$"

EarlsPokemonAcademy_EarlNoMore:
	.string "Oh! Much more than my students you\n"
	.string "know! Nothing is there to teach.\p"
	.string "Good to POKéMON you must be!$"

EarlsPokemonAcademy_Kid1:
	.string "I traded my best POKéMON to the guy\n"
	.string "beside me.$"

EarlsPokemonAcademy_Kid2:
	.string "Huh? The POKéMON I just got is holding\n"
	.string "something!$"

EarlsPokemonAcademy_Blackboard:
	.string "The blackboard describes POKéMON\n"
	.string "status changes in battle.$"

EarlsPokemonAcademy_Poison:
	.string "If poisoned, a POKéMON steadily loses\n"
	.string "HP.\p"
	.string "Poison lingers after the battle, and HP\n"
	.string "is lost as you walk.\p"
	.string "To cure it, use an ANTIDOTE.$"

EarlsPokemonAcademy_Paralysis:
	.string "Paralysis reduces speed and may\n"
	.string "prevent movement.\p"
	.string "It remains after battle, so use a\n"
	.string "PARLYZ HEAL.$"

EarlsPokemonAcademy_Sleep:
	.string "If asleep, your POKéMON can't make a\n"
	.string "move.\p"
	.string "A sleeping POKéMON doesn't wake up\n"
	.string "after battle.\p"
	.string "Wake it up with an AWAKENING.$"

EarlsPokemonAcademy_Burn:
	.string "A burn steadily consumes HP.\p"
	.string "It also reduces attack power.\p"
	.string "A burn lingers after battle.\p"
	.string "Use a BURN HEAL as the cure.$"

EarlsPokemonAcademy_Freeze:
	.string "If your POKéMON is frozen, it can't do a\n"
	.string "thing.\p"
	.string "It remains frozen after battle.\p"
	.string "Thaw it out with an ICE HEAL.$"

EarlsPokemonAcademy_Notebook0:
	.string "It's this kid's notebook…\p"
	.string "Catch POKéMON using POKé BALLS.\p"
	.string "Up to six can be in your party.\p"
	.string "Keep reading?$"

EarlsPokemonAcademy_Notebook1:
	.string "Before throwing a POKé BALL, weaken\n"
	.string "the target first.\p"
	.string "A poisoned or burned POKéMON is easier\n"
	.string "to catch.\p"
	.string "Keep reading?$"

EarlsPokemonAcademy_Notebook2:
	.string "Some moves may cause confusion.\p"
	.string "Confusion may make a POKéMON attack\n"
	.string "itself.\p"
	.string "Leaving battle clears up any confusion.\p"
	.string "Keep reading?$"

EarlsPokemonAcademy_Notebook3:
	.string "People who catch and use POKéMON in\n"
	.string "battle are POKéMON trainers.\p"
	.string "They are expected to visit POKéMON\n"
	.string "GYMS and defeat other trainers.\p"
	.string "The next page is… Blank!\p"
	.string "Boy: E-he-he…\p"
	.string "I haven't written anymore…$"

@ BEGIN ditto:import_crystal_events (generated, do not edit by hand)
@ Crystal's events for EarlsPokemonAcademy, translated by tools/ditto/import_crystal_events.py.

EarlsPokemonAcademy_MapScripts::
	.byte 0

EarlsPokemonAcademy_Youngster1Script::
	msgbox EarlsPokemonAcademy_Youngster1Text, MSGBOX_NPC
	end

EarlsPokemonAcademy_Youngster2Script::
	msgbox EarlsPokemonAcademy_Youngster2Text, MSGBOX_NPC
	end

EarlsPokemonAcademy_AcademyBookshelf::
	goto DittoJohto_EventScript_DifficultBookshelf

EarlsPokemonAcademy_Youngster1Text:
	.string "I'm taking notes of the teacher's\n"
	.string "lecture.\p"
	.string "I'd better copy the stuff on the\n"
	.string "blackboard too.$"

EarlsPokemonAcademy_Youngster2Text:
	.string "A POKéMON holding a BERRY will heal\n"
	.string "itself in battle.\p"
	.string "Many other items can be held by\n"
	.string "POKéMON…\p"
	.string "It sure is tough taking notes…$"
@ END ditto:import_crystal_events
