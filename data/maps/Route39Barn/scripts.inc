@ Project Ditto: Moomoo Farm. MILTANK is fed ORAN BERRIES (Crystal's BERRY) once the farmer has told the
@ player about her; seven heal her (VAR_JOHTO_MOOMOO_BERRIES counts them, FLAG_JOHTO_STORY_HEALED_MOOMOO).

Route39Barn_Twin1Script::
	lock
	faceplayer
	goto_if_set FLAG_JOHTO_STORY_HEALED_MOOMOO, Route39Barn_Twin1Feeding
	msgbox Route39Barn_Text_Sick, MSGBOX_DEFAULT
	goto Route39Barn_Twin1Done

Route39Barn_Twin1Feeding:
	msgbox Route39Barn_Text_Feeding, MSGBOX_DEFAULT
Route39Barn_Twin1Done:
	applymovement LOCALID_ROUTE39_BARN_TWIN1, Common_Movement_FaceRight
	waitmovement 0
	release
	end

Route39Barn_Twin2Script::
	lock
	faceplayer
	goto_if_set FLAG_JOHTO_STORY_HEALED_MOOMOO, Route39Barn_Twin2Feeding
	msgbox Route39Barn_Text_Sick, MSGBOX_DEFAULT
	goto Route39Barn_Twin2Done

Route39Barn_Twin2Feeding:
	msgbox Route39Barn_Text_Feeding, MSGBOX_DEFAULT
Route39Barn_Twin2Done:
	applymovement LOCALID_ROUTE39_BARN_TWIN2, Common_Movement_FaceLeft
	waitmovement 0
	release
	end

Route39Barn_MoomooScript::
	lock
	goto_if_set FLAG_JOHTO_STORY_HEALED_MOOMOO, Route39Barn_HappyCow
	message Route39Barn_Text_WeakMoo
	waitmessage
	playmoncry SPECIES_MILTANK, CRY_MODE_WEAK
	waitmoncry
	waitbuttonpress
	message Route39Barn_Text_CryWeak
	waitmessage
	goto_if_set FLAG_JOHTO_STORY_TALKED_TO_FARMER, Route39Barn_GiveBerry
	waitbuttonpress
	closemessage
	release
	end

Route39Barn_GiveBerry:
	waitbuttonpress
	msgbox Route39Barn_Text_AskBerry, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, Route39Barn_RefusedBerry
	checkitem ITEM_ORAN_BERRY
	goto_if_eq VAR_RESULT, FALSE, Route39Barn_NoBerries
	removeitem ITEM_ORAN_BERRY
	addvar VAR_JOHTO_MOOMOO_BERRIES, 1
	goto_if_eq VAR_JOHTO_MOOMOO_BERRIES, 3, Route39Barn_ThreeBerries
	goto_if_eq VAR_JOHTO_MOOMOO_BERRIES, 5, Route39Barn_FiveBerries
	goto_if_eq VAR_JOHTO_MOOMOO_BERRIES, 7, Route39Barn_SevenBerries
	msgbox Route39Barn_Text_GaveBerry, MSGBOX_DEFAULT
	release
	end

Route39Barn_ThreeBerries:
	msgbox Route39Barn_Text_GaveBerry, MSGBOX_DEFAULT
	msgbox Route39Barn_Text_LittleHealthier, MSGBOX_DEFAULT
	release
	end

Route39Barn_FiveBerries:
	msgbox Route39Barn_Text_GaveBerry, MSGBOX_DEFAULT
	msgbox Route39Barn_Text_QuiteHealthy, MSGBOX_DEFAULT
	release
	end

Route39Barn_SevenBerries:
	playfanfare MUS_HEAL
	message Route39Barn_Text_GaveBerry
	waitmessage
	waitfanfare
	waitbuttonpress
	msgbox Route39Barn_Text_TotallyHealthy, MSGBOX_DEFAULT
	setflag FLAG_JOHTO_STORY_HEALED_MOOMOO
	release
	end

Route39Barn_NoBerries:
	msgbox Route39Barn_Text_NoBerries, MSGBOX_DEFAULT
	release
	end

Route39Barn_RefusedBerry:
	msgbox Route39Barn_Text_Refused, MSGBOX_DEFAULT
	release
	end

Route39Barn_HappyCow:
	message Route39Barn_Text_HappyMoo
	waitmessage
	playmoncry SPECIES_MILTANK, CRY_MODE_NORMAL
	waitmoncry
	waitbuttonpress
	closemessage
	release
	end

Route39Barn_Text_Sick:
	.string "MOOMOO is sick…\p"
	.string "She needs lots of BERRIES.$"

Route39Barn_Text_Feeding:
	.string "We're feeding MOOMOO!$"

Route39Barn_Text_WeakMoo:
	.string "MILTANK: …Moo…$"

Route39Barn_Text_CryWeak:
	.string "Its cry is weak…$"

Route39Barn_Text_AskBerry:
	.string "Give a BERRY to MILTANK?$"

Route39Barn_Text_GaveBerry:
	.string "{PLAYER} gave an ORAN BERRY to MILTANK.$"

Route39Barn_Text_LittleHealthier:
	.string "MILTANK became a little healthier!$"

Route39Barn_Text_QuiteHealthy:
	.string "MILTANK became quite healthy!$"

Route39Barn_Text_TotallyHealthy:
	.string "MILTANK became totally healthy!$"

Route39Barn_Text_NoBerries:
	.string "{PLAYER} has no ORAN BERRIES…$"

Route39Barn_Text_Refused:
	.string "{PLAYER} wouldn't give an ORAN BERRY.\p"
	.string "MILTANK looks sad.$"

Route39Barn_Text_HappyMoo:
	.string "MILTANK: Mooo!$"

@ BEGIN ditto:import_crystal_events (generated, do not edit by hand)
@ Crystal's events for Route39Barn, translated by tools/ditto/import_crystal_events.py.

Route39Barn_MapScripts::
	.byte 0
@ END ditto:import_crystal_events
