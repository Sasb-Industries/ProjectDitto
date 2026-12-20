@ BEGIN ditto:import_crystal_events (generated, do not edit by hand)
@ Crystal's events for Route27, translated by tools/ditto/import_crystal_events.py.
@ Crystal scene script not ported (story state): Route27Noop1Scene, SCENE_ROUTE27_FIRST_STEP_INTO_KANTO
@ Crystal scene script not ported (story state): Route27Noop2Scene, SCENE_ROUTE27_NOOP
@ Crystal trigger not placed: (18, 10) SCENE_ROUTE27_FIRST_STEP_INTO_KANTO -> FirstStepIntoKantoLeftScene
@ Crystal trigger not placed: (19, 10) SCENE_ROUTE27_FIRST_STEP_INTO_KANTO -> FirstStepIntoKantoRightScene

Route27_MapScripts::
	.byte 0

@ Project Ditto placeholder: needs hand script (trainer (phase 2); Crystal TrainerCooltrainermBlake)
Route27_TrainerCooltrainermBlake::
	msgbox Route27_CooltrainermBlakeSeenText_Placeholder, MSGBOX_NPC
	end

@ Project Ditto placeholder: needs hand script (trainer (phase 2); Crystal TrainerCooltrainermBrian)
Route27_TrainerCooltrainermBrian::
	msgbox Route27_CooltrainermBrianSeenText_Placeholder, MSGBOX_NPC
	end

@ Project Ditto placeholder: needs hand script (trainer (phase 2); Crystal TrainerCooltrainerfReena)
Route27_TrainerCooltrainerfReena::
	msgbox Route27_CooltrainerfReenaSeenText_Placeholder, MSGBOX_NPC
	end

@ Project Ditto placeholder: needs hand script (trainer (phase 2); Crystal TrainerCooltrainerfMegan)
Route27_TrainerCooltrainerfMegan::
	msgbox Route27_CooltrainerfMeganSeenText_Placeholder, MSGBOX_NPC
	end

@ Project Ditto placeholder: needs hand script (trainer (phase 2); Crystal TrainerPsychicGilbert)
Route27_TrainerPsychicGilbert::
	msgbox Route27_PsychicGilbertSeenText_Placeholder, MSGBOX_NPC
	end

@ Project Ditto placeholder: needs hand script (trainer (phase 2); Crystal TrainerBirdKeeperJose2)
Route27_TrainerBirdKeeperJose2::
	msgbox Route27_BirdKeeperJose2SeenText_Placeholder, MSGBOX_NPC
	end

Route27_RareCandy::
	finditem ITEM_RARE_CANDY
	end

Route27_FisherScript::
	msgbox Route27_FisherText, MSGBOX_NPC
	end

Route27_TohjoFallsSign::
	msgbox Route27_TohjoFallsSignText, MSGBOX_SIGN
	end

Route27_CooltrainermBlakeSeenText_Placeholder:
	.string "You look pretty strong. Let me battle\n"
	.string "you!$"

Route27_CooltrainermBrianSeenText_Placeholder:
	.string "Hm? You're good, aren't you?$"

Route27_CooltrainerfReenaSeenText_Placeholder:
	.string "You shouldn't underestimate the wild\n"
	.string "POKéMON in these parts.$"

Route27_CooltrainerfMeganSeenText_Placeholder:
	.string "It's rare to see anyone come here.$"

Route27_PsychicGilbertSeenText_Placeholder:
	.string "Don't say a thing!$"

Route27_BirdKeeperJose2SeenText_Placeholder:
	.string "Tweet! Tweet! Tetweet!$"

Route27_FisherText:
	.string "Do you know what you just did?\p"
	.string "You've taken your first step into\n"
	.string "KANTO.\p"
	.string "Check your POKé GEAR MAP and see.$"

Route27_TohjoFallsSignText:
	.string "TOHJO FALLS THE LINK BETWEEN KANTO\n"
	.string "AND JOHTO$"
@ END ditto:import_crystal_events
