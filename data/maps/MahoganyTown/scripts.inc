MahoganyTown_MapScripts::
	.byte 0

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
