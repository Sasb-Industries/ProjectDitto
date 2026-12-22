@ Hand-written (Project Ditto, Johto area 3): Goldenrod Dept. Store 5F.
@ - Clerk: Crystal sold TM Thunderpunch/Fire Punch/Ice Punch (no TMs in Gen 3: dropped) and, once the player
@   had them, TM Headbutt and TM Rock Smash (Rock Smash is HM06 here, so not sold). The shop is open
@   only for TM56 (Headbutt), and only after the player has it.
@ - Sunday lady: Crystal's weekly Return/Frustration TM from the lead Pokémon's friendship, off Sundays she is gone.
@ - Carrie's Mystery Gift is cut from this game (a new line stands in).
@ - Mike trades his Machop for an Abra, through Emerald's in-game trade.
GoldenrodDeptStore5F_MapScripts::
	map_script MAP_SCRIPT_ON_TRANSITION, GoldenrodDeptStore5F_OnTransition
	.byte 0

GoldenrodDeptStore5F_OnTransition:
	getweekday
	goto_if_eq VAR_RESULT, WEEKDAY_SUNDAY, GoldenrodDeptStore5F_OnTransition_Sunday
	setflag FLAG_JOHTO_HIDE_GOLDENROD_DEPT_STORE_5F_HAPPINESS_EVENT_LADY
	clearflag FLAG_JOHTO_STORY_GOT_TM27_RETURN
	end

GoldenrodDeptStore5F_OnTransition_Sunday:
	clearflag FLAG_JOHTO_HIDE_GOLDENROD_DEPT_STORE_5F_HAPPINESS_EVENT_LADY
	end

GoldenrodDeptStore5F_ClerkScript::
	lock
	faceplayer
	checkitem ITEM_TM56
	goto_if_eq VAR_RESULT, FALSE, GoldenrodDeptStore5F_Clerk_NothingToSell
	message gText_HowMayIServeYou
	waitmessage
	pokemart GoldenrodDeptStore5F_Items
	msgbox gText_PleaseComeAgain, MSGBOX_DEFAULT
	release
	end

GoldenrodDeptStore5F_Clerk_NothingToSell::
	@ Project Ditto: NEW LINE for Sasha's review (stands in for Crystal's TMs this game has no item for)
	msgbox GoldenrodDeptStore5F_Text_NothingToSell, MSGBOX_DEFAULT
	release
	end

	.align 2
GoldenrodDeptStore5F_Items:
	.2byte ITEM_TM56
	pokemartlistend

GoldenrodDeptStore5F_Text_NothingToSell:
	.string "Sorry, the TMs we had in stock are all\n"
	.string "gone.$"

GoldenrodDeptStore5F_Mike::
	lock
	faceplayer
	goto_if_set FLAG_JOHTO_STORY_TRADED_WITH_MIKE, GoldenrodDeptStore5F_Mike_Done
	setvar VAR_0x8008, INGAME_TRADE_MIKE
	copyvar VAR_0x8004, VAR_0x8008
	specialvar VAR_RESULT, GetInGameTradeSpeciesInfo
	copyvar VAR_0x8009, VAR_RESULT
	msgbox GoldenrodDeptStore5F_Text_MikeIntro, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, GoldenrodDeptStore5F_Mike_Declined
	special ChoosePartyMon
	copyvar VAR_0x800A, VAR_0x8004
	goto_if_eq VAR_0x8004, PARTY_NOTHING_CHOSEN, GoldenrodDeptStore5F_Mike_Declined
	copyvar VAR_0x8005, VAR_0x800A
	specialvar VAR_RESULT, GetTradeSpecies
	copyvar VAR_0x800B, VAR_RESULT
	goto_if_ne VAR_RESULT, VAR_0x8009, GoldenrodDeptStore5F_Mike_Wrong
	copyvar VAR_0x8004, VAR_0x8008
	copyvar VAR_0x8005, VAR_0x800A
	special CreateInGameTradePokemon
	special DoInGameTradeScene
	msgbox GoldenrodDeptStore5F_Text_MikeComplete, MSGBOX_DEFAULT
	setflag FLAG_JOHTO_STORY_TRADED_WITH_MIKE
	release
	end

GoldenrodDeptStore5F_Mike_Declined::
	msgbox GoldenrodDeptStore5F_Text_MikeDeclined, MSGBOX_DEFAULT
	release
	end

GoldenrodDeptStore5F_Mike_Wrong::
	bufferspeciesname STR_VAR_1, VAR_0x8009
	msgbox GoldenrodDeptStore5F_Text_MikeWrong, MSGBOX_DEFAULT
	release
	end

GoldenrodDeptStore5F_Mike_Done::
	msgbox GoldenrodDeptStore5F_Text_MikeAfter, MSGBOX_DEFAULT
	release
	end

@ Carrie: Crystal's MYSTERY GIFT explanation; that feature is not in this game.
GoldenrodDeptStore5F_Carrie::
	@ Project Ditto: NEW LINE for Sasha's review (MYSTERY GIFT is cut from this game; Crystal's two lines dropped)
	msgbox GoldenrodDeptStore5F_Text_CarrieNoGift, MSGBOX_NPC
	end

GoldenrodDeptStore5F_Text_CarrieNoGift:
	.string "I used to tell people about a gift you\n"
	.string "get with just a little beep.\p"
	.string "But we don't do that here any more.$"

GoldenrodDeptStore5F_ReceptionistScript::
	lock
	faceplayer
	getweekday
	goto_if_ne VAR_RESULT, WEEKDAY_SUNDAY, GoldenrodDeptStore5F_Receptionist_EventOver
	goto_if_set FLAG_JOHTO_STORY_GOT_TM27_RETURN, GoldenrodDeptStore5F_Receptionist_EventOver
	msgbox GoldenrodDeptStore5F_Text_RecOh, MSGBOX_DEFAULT
	specialvar VAR_RESULT, GetLeadMonFriendshipScore
	goto_if_ge VAR_RESULT, FRIENDSHIP_150_TO_199, GoldenrodDeptStore5F_Receptionist_VeryHappy
	goto_if_ge VAR_RESULT, FRIENDSHIP_50_TO_99, GoldenrodDeptStore5F_Receptionist_SomewhatHappy
	msgbox GoldenrodDeptStore5F_Text_RecEvil, MSGBOX_DEFAULT
	checkitemspace ITEM_TM21
	goto_if_eq VAR_RESULT, FALSE, GoldenrodDeptStore5F_Receptionist_NoRoom
	giveitem ITEM_TM21
	setflag FLAG_JOHTO_STORY_GOT_TM27_RETURN
	release
	end

GoldenrodDeptStore5F_Receptionist_VeryHappy::
	msgbox GoldenrodDeptStore5F_Text_RecPerfect, MSGBOX_DEFAULT
	checkitemspace ITEM_TM27
	goto_if_eq VAR_RESULT, FALSE, GoldenrodDeptStore5F_Receptionist_NoRoom
	giveitem ITEM_TM27
	setflag FLAG_JOHTO_STORY_GOT_TM27_RETURN
	release
	end

GoldenrodDeptStore5F_Receptionist_SomewhatHappy::
	msgbox GoldenrodDeptStore5F_Text_RecAdorable, MSGBOX_DEFAULT
	release
	end

GoldenrodDeptStore5F_Receptionist_NoRoom::
	release
	end

GoldenrodDeptStore5F_Receptionist_EventOver::
	msgbox GoldenrodDeptStore5F_Text_RecEventOver, MSGBOX_DEFAULT
	release
	end

GoldenrodDeptStore5F_Text_MikeIntro:
	.string "I collect POKéMON.\n"
	.string "Do you have {STR_VAR_1}?\p"
	.string "Want to trade it for my {STR_VAR_2}?$"

GoldenrodDeptStore5F_Text_MikeDeclined:
	.string "You don't want to trade? Aww…$"

GoldenrodDeptStore5F_Text_MikeWrong:
	.string "Huh? That's not {STR_VAR_1}.\n"
	.string "What a letdown…$"

GoldenrodDeptStore5F_Text_MikeComplete:
	.string "Yay! I got myself ABRA!\n"
	.string "Thanks!$"

GoldenrodDeptStore5F_Text_MikeAfter:
	.string "Hi, how's my old MACHOP doing?$"

GoldenrodDeptStore5F_Text_RecOh:
	.string "Hello. Oh, your POKéMON…$"

GoldenrodDeptStore5F_Text_RecPerfect:
	.string "It's very attached to you.\p"
	.string "This move should be perfect for a pair\n"
	.string "like you.$"

GoldenrodDeptStore5F_Text_RecAdorable:
	.string "It's adorable!\p"
	.string "You should teach it good TM moves.$"

GoldenrodDeptStore5F_Text_RecEvil:
	.string "It looks evil. How about this TM for it?$"

GoldenrodDeptStore5F_Text_RecEventOver:
	.string "There are sure to be TMs that are just\n"
	.string "perfect for your POKéMON.$"



GoldenrodDeptStore5F_ElevatorButton::
	goto GoldenrodDeptStoreElevator_ButtonScript
	end

@ BEGIN ditto:import_crystal_events (generated, do not edit by hand)
@ Crystal's events for GoldenrodDeptStore5F, translated by tools/ditto/import_crystal_events.py.
@ Crystal map callback not ported: MAPCALLBACK_OBJECTS, GoldenrodDeptStore5FCheckIfSundayCallback

GoldenrodDeptStore5F_LassScript::
	msgbox GoldenrodDeptStore5F_LassText, MSGBOX_NPC
	end

GoldenrodDeptStore5F_PokefanMScript::
	msgbox GoldenrodDeptStore5F_PokefanMText, MSGBOX_NPC
	end

GoldenrodDeptStore5F_Directory::
	msgbox GoldenrodDeptStore5F_DirectoryText, MSGBOX_SIGN
	end

GoldenrodDeptStore5F_LassText:
	.string "On Sundays, a lady comes to check out\n"
	.string "POKéMON.\p"
	.string "She even gives away TMs!$"

GoldenrodDeptStore5F_PokefanMText:
	.string "You can't rename a POKéMON you get in a\n"
	.string "trade.\p"
	.string "The name is a reflection of the original\n"
	.string "trainer's feelings for it.$"

GoldenrodDeptStore5F_DirectoryText:
	.string "Customize Your POKéMON 5F TM CORNER$"
@ END ditto:import_crystal_events
