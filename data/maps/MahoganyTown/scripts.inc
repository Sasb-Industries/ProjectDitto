
@ Project Ditto placeholder: gives HM09 WHIRLPOOL once.
@ STAND-IN. In Crystal, LANCE hands over Whirlpool after the Team Rocket base under
@ this town; move this there once the base is scripted. Stands beside the souvenir shop.
@ Gated on the bag and PC, like the Kanto HM givers; FLAG_DITTO_RECEIVED_HM09 is set too.
MahoganyTown_EventScript_WhirlpoolGiver::
	lock
	faceplayer
	checkitem ITEM_HM09
	goto_if_eq VAR_RESULT, TRUE, MahoganyTown_EventScript_WhirlpoolGiver_HaveHM
	checkpcitem ITEM_HM09
	goto_if_eq VAR_RESULT, TRUE, MahoganyTown_EventScript_WhirlpoolGiver_HaveHM
	msgbox MahoganyTown_Text_WhirlpoolGiver_Intro, MSGBOX_DEFAULT
	giveitem ITEM_HM09
	goto_if_eq VAR_RESULT, FALSE, Common_EventScript_ShowBagIsFull
	setflag FLAG_DITTO_RECEIVED_HM09
	msgbox MahoganyTown_Text_WhirlpoolGiver_Explain, MSGBOX_DEFAULT
	release
	end

MahoganyTown_EventScript_WhirlpoolGiver_HaveHM::
	msgbox MahoganyTown_Text_WhirlpoolGiver_Explain, MSGBOX_DEFAULT
	release
	end

MahoganyTown_Text_WhirlpoolGiver_Intro:
	.string "This should go to you once TEAM\n"
	.string "ROCKET's hideout here is cleared.\p"
	.string "The hideout isn't ready yet,\n"
	.string "so take it now.$"

MahoganyTown_Text_WhirlpoolGiver_Explain:
	.string "HM09 is WHIRLPOOL. It clears\n"
	.string "whirlpools out of your way at sea.\p"
	.string "You'll need the GLACIERBADGE from\n"
	.string "this town's GYM to use it.$"

@ BEGIN ditto:import_crystal_events (generated, do not edit by hand)
@ Crystal's events for MahoganyTown, translated by tools/ditto/import_crystal_events.py.
@ Crystal scene script not ported (story state): MahoganyTownNoop1Scene, SCENE_MAHOGANYTOWN_TRY_RAGECANDYBAR
@ Crystal scene script not ported (story state): MahoganyTownNoop2Scene, SCENE_MAHOGANYTOWN_NOOP
@ Crystal map callback not ported: MAPCALLBACK_NEWMAP, MahoganyTownFlypointCallback
@ Crystal trigger not placed: (19, 8) SCENE_MAHOGANYTOWN_TRY_RAGECANDYBAR -> MahoganyTownTryARageCandyBarScript
@ Crystal trigger not placed: (19, 9) SCENE_MAHOGANYTOWN_TRY_RAGECANDYBAR -> MahoganyTownTryARageCandyBarScript

MahoganyTown_MapScripts::
	.byte 0

@ Project Ditto placeholder: needs hand script (Crystal special: special PlaceMoneyTopRight; Crystal MahoganyTownPokefanMScript)
MahoganyTown_PokefanMScript::
	msgbox MahoganyTown_RageCandyBarMerchantSoldOutText_Placeholder, MSGBOX_NPC
	end

@ Project Ditto placeholder: needs hand script (depends on story state: checkevent; Crystal MahoganyTownGrampsScript)
MahoganyTown_GrampsScript::
	msgbox MahoganyTown_GrampsText_Placeholder, MSGBOX_NPC
	end

MahoganyTown_FisherScript::
	msgbox MahoganyTown_FisherText, MSGBOX_NPC
	end

MahoganyTown_LassScript::
	msgbox MahoganyTown_LassText, MSGBOX_NPC
	end

MahoganyTown_Sign::
	msgbox MahoganyTown_SignText, MSGBOX_SIGN
	end

MahoganyTown_RagecandybarSign::
	msgbox MahoganyTown_RagecandybarSignText, MSGBOX_SIGN
	end

MahoganyTown_MahoganyGymSign::
	msgbox MahoganyTown_MahoganyGymSignText, MSGBOX_SIGN
	end

MahoganyTown_PokecenterSign::
	goto DittoJohto_EventScript_PokecenterSign

MahoganyTown_RageCandyBarMerchantSoldOutText_Placeholder:
	.string "RAGECANDYBAR's sold out.$"

MahoganyTown_GrampsText_Placeholder:
	.string "Are you off to see the GYARADOS\n"
	.string "ram-page at the LAKE?$"

MahoganyTown_FisherText:
	.string "Since you came this far, take the\p"
	.string "time to do some sightseeing.\p"
	.string "You should head north and check\p"
	.string "out LAKE OF RAGE right now.$"

MahoganyTown_LassText:
	.string "Visit Grandma's shop. She sells\p"
	.string "stuff that nobody else has.$"

MahoganyTown_SignText:
	.string "MAHOGANY TOWN\p"
	.string "Welcome to the Home of the Ninja$"

MahoganyTown_RagecandybarSignText:
	.string "While visiting MAHOGANY TOWN, try a\n"
	.string "RAGECANDYBAR!$"

MahoganyTown_MahoganyGymSignText:
	.string "MAHOGANY TOWN POKéMON GYM LEADER:\n"
	.string "PRYCE\p"
	.string "The Teacher of Winter's Harshness$"
@ END ditto:import_crystal_events
