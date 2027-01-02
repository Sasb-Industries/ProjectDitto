

@ Hand scripts (Project Ditto, Johto area 6). Crystal's MahoganyTown.asm.
@ The Rage Candy Bar merchant. Crystal's RAGECANDYBAR has no Gen 3 form: SODA POP (same price,
@ ¥300) stands in, and the merchant's lines say so.
MahoganyTown_TryARageCandyBarScript::
	lockall
	applymovement 1, Common_Movement_ExclamationMark
	waitmovement 1
	applymovement 1, MahoganyTown_Movement_MerchantBlocksYou
	waitmovement 0
	@ Crystal's follow: the merchant steps after the player, who backs off one tile
	applymovement OBJ_EVENT_ID_PLAYER, MahoganyTown_Movement_PlayerStepsLeft
	applymovement 1, MahoganyTown_Movement_MerchantFollows
	waitmovement 0
	applymovement OBJ_EVENT_ID_PLAYER, Common_Movement_FaceRight
	waitmovement 0
	call MahoganyTown_RageCandyBarMerchantScript
	closemessage
	applymovement 1, MahoganyTown_Movement_MerchantReturns
	waitmovement 1
	releaseall
	end

MahoganyTown_PokefanMScript::
	lock
	faceplayer
	call MahoganyTown_RageCandyBarMerchantScript
	release
	end

MahoganyTown_RageCandyBarMerchantScript::
	goto_if_set FLAG_JOHTO_STORY_ROCKET_BASE_CLEARED, MahoganyTown_RageCandyBarSoldOut
	msgbox MahoganyTown_Text_RageCandyBarMerchantTryOneText, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, MahoganyTown_RageCandyBarRefused
	checkmoney 300
	goto_if_eq VAR_RESULT, FALSE, MahoganyTown_RageCandyBarNotEnoughMoney
	checkitemspace ITEM_SODA_POP
	goto_if_eq VAR_RESULT, FALSE, MahoganyTown_RageCandyBarNoRoom
	giveitem ITEM_SODA_POP
	removemoney 300
	playse SE_SHOP
	msgbox MahoganyTown_Text_RageCandyBarMerchantSavorItText, MSGBOX_DEFAULT
	return

MahoganyTown_RageCandyBarSoldOut::
	msgbox MahoganyTown_Text_RageCandyBarMerchantSoldOutText, MSGBOX_DEFAULT
	return

MahoganyTown_RageCandyBarRefused::
	msgbox MahoganyTown_Text_RageCandyBarMerchantRefusedText, MSGBOX_DEFAULT
	return

MahoganyTown_RageCandyBarNotEnoughMoney::
	msgbox MahoganyTown_Text_RageCandyBarMerchantNotEnoughMoneyText, MSGBOX_DEFAULT
	return

MahoganyTown_RageCandyBarNoRoom::
	msgbox MahoganyTown_Text_RageCandyBarMerchantNoRoomText, MSGBOX_DEFAULT
	return

MahoganyTown_GrampsScript::
	lock
	faceplayer
	goto_if_set FLAG_JOHTO_STORY_ROCKET_BASE_CLEARED, MahoganyTown_GrampsCleared
	msgbox MahoganyTown_Text_GrampsText, MSGBOX_DEFAULT
	release
	end

MahoganyTown_GrampsCleared::
	msgbox MahoganyTown_Text_GrampsTextClearedRocketHideout, MSGBOX_DEFAULT
	release
	end

MahoganyTown_Movement_MerchantBlocksYou:
	walk_right
	walk_down
	face_left
	step_end

MahoganyTown_Movement_PlayerStepsLeft:
	walk_left
	step_end

MahoganyTown_Movement_MerchantFollows:
	delay_1
	walk_left
	step_end

MahoganyTown_Movement_MerchantReturns:
	walk_up
	face_down
	step_end

MahoganyTown_Text_RageCandyBarMerchantTryOneText:
	.string "Hiya, kid!\p"
	.string "I see you're new in MAHOGANY TOWN.\p"
	.string "Since you're new, you should try a yummy\n"
	.string "SODA POP!\p"
	.string "Right now, it can be yours for just\n"
	.string "¥300! Want one?$"

MahoganyTown_Text_RageCandyBarMerchantSavorItText:
	.string "Good! Savor it!$"

MahoganyTown_Text_RageCandyBarMerchantNotEnoughMoneyText:
	.string "You don't have enough money.$"

MahoganyTown_Text_RageCandyBarMerchantRefusedText:
	.string "Oh, fine then…$"

MahoganyTown_Text_RageCandyBarMerchantNoRoomText:
	.string "You don't have room for this.$"

MahoganyTown_Text_RageCandyBarMerchantSoldOutText:
	.string "SODA POP's sold out.\p"
	.string "I'm packing up. Don't bother me, kiddo.$"

MahoganyTown_Text_GrampsText:
	.string "Are you off to see the GYARADOS\n"
	.string "rampage at the LAKE?$"

MahoganyTown_Text_GrampsTextClearedRocketHideout:
	.string "MAGIKARP have returned to LAKE OF\n"
	.string "RAGE.\p"
	.string "That should be good news for the\n"
	.string "anglers there.$"

MahoganyTown_RagecandybarSign::
	msgbox MahoganyTown_RagecandybarSignText, MSGBOX_SIGN
	end

@ Project Ditto: NEW LINE for Sasha's review (the merchant sells SODA POP here)
MahoganyTown_RagecandybarSignText:
	.string "While visiting MAHOGANY TOWN, try a\n"
	.string "cold SODA POP!$"

@ BEGIN ditto:import_crystal_events (generated, do not edit by hand)
@ Crystal's events for MahoganyTown, translated by tools/ditto/import_crystal_events.py.
@ Crystal scene script not ported (story state): MahoganyTownNoop1Scene, SCENE_MAHOGANYTOWN_TRY_RAGECANDYBAR
@ Crystal scene script not ported (story state): MahoganyTownNoop2Scene, SCENE_MAHOGANYTOWN_NOOP
@ Crystal map callback not ported: MAPCALLBACK_NEWMAP, MahoganyTownFlypointCallback
@ Crystal trigger not placed: (19, 8) SCENE_MAHOGANYTOWN_TRY_RAGECANDYBAR -> MahoganyTownTryARageCandyBarScript
@ Crystal trigger not placed: (19, 9) SCENE_MAHOGANYTOWN_TRY_RAGECANDYBAR -> MahoganyTownTryARageCandyBarScript

MahoganyTown_MapScripts::
	.byte 0

MahoganyTown_FisherScript::
	msgbox MahoganyTown_FisherText, MSGBOX_NPC
	end

MahoganyTown_LassScript::
	msgbox MahoganyTown_LassText, MSGBOX_NPC
	end

MahoganyTown_Sign::
	msgbox MahoganyTown_SignText, MSGBOX_SIGN
	end

MahoganyTown_MahoganyGymSign::
	msgbox MahoganyTown_MahoganyGymSignText, MSGBOX_SIGN
	end

MahoganyTown_PokecenterSign::
	goto DittoJohto_EventScript_PokecenterSign

MahoganyTown_FisherText:
	.string "Since you came this far, take the time\n"
	.string "to do some sightseeing.\p"
	.string "You should head north and check out\n"
	.string "LAKE OF RAGE right now.$"

MahoganyTown_LassText:
	.string "Visit Grandma's shop. She sells stuff\n"
	.string "that nobody else has.$"

MahoganyTown_SignText:
	.string "MAHOGANY TOWN\p"
	.string "Welcome to the Home of the Ninja$"

MahoganyTown_MahoganyGymSignText:
	.string "MAHOGANY TOWN POKéMON GYM LEADER:\n"
	.string "PRYCE\p"
	.string "The Teacher of Winter's Harshness$"
@ END ditto:import_crystal_events
