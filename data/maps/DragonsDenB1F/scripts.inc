@ BEGIN ditto:import_crystal_events (generated, do not edit by hand)
@ Crystal's events for DragonsDenB1F, translated by tools/ditto/import_crystal_events.py.
@ Crystal scene script not ported (story state): DragonsDenB1FNoop1Scene, SCENE_DRAGONSDENB1F_NOOP
@ Crystal scene script not ported (story state): DragonsDenB1FNoop2Scene, SCENE_DRAGONSDENB1F_CLAIR_GIVES_TM
@ Crystal map callback not ported: MAPCALLBACK_NEWMAP, DragonsDenB1FCheckRivalCallback
@ Crystal trigger not placed: (19, 30) SCENE_DRAGONSDENB1F_CLAIR_GIVES_TM -> DragonsDenB1F_ClairScene

DragonsDenB1F_MapScripts::
	.byte 0

@ Project Ditto placeholder: needs hand script (gives or checks items: giveitem; Crystal DragonsDenB1FDragonFangScript)
DragonsDenB1F_DragonFangScript::
	msgbox DragonsDenB1F_Text_FoundDragonFang_Placeholder, MSGBOX_NPC
	end

@ Project Ditto placeholder: needs hand script (script assigned at run time (Crystal's ObjectEvent); Crystal ObjectEvent)
DragonsDenB1F_ObjectEvent::
	end

@ Project Ditto placeholder: needs hand script (Crystal special: special RestartMapMusic; Crystal DragonsDenB1FRivalScript)
DragonsDenB1F_RivalScript::
	msgbox DragonsDenB1F_RivalText_Training1_Placeholder, MSGBOX_NPC
	end

DragonsDenB1F_TrainerCooltrainermDarin::
	trainerbattle_single TRAINER_JOHTO_COOLTRAINERM_DARIN, DragonsDenB1F_CooltrainermDarinSeenText, DragonsDenB1F_CooltrainermDarinBeatenText
	msgbox DragonsDenB1F_CooltrainermDarinAfterBattleText, MSGBOX_AUTOCLOSE
	end

DragonsDenB1F_TrainerCooltrainerfCara::
	trainerbattle_single TRAINER_JOHTO_COOLTRAINERF_CARA, DragonsDenB1F_CooltrainerfCaraSeenText, DragonsDenB1F_CooltrainerfCaraBeatenText
	msgbox DragonsDenB1F_CooltrainerfCaraAfterBattleText, MSGBOX_AUTOCLOSE
	end

DragonsDenB1F_TrainerTwinsLeaandpia1::
	trainerbattle_single TRAINER_JOHTO_TWINS_LEAANDPIA1, DragonsDenB1F_TwinsLeaandpia1SeenText, DragonsDenB1F_TwinsLeaandpia1BeatenText
	msgbox DragonsDenB1F_TwinsLeaandpia1AfterBattleText, MSGBOX_AUTOCLOSE
	end

DragonsDenB1F_TrainerTwinsLeaandpia2::
	trainerbattle_single TRAINER_JOHTO_TWINS_LEAANDPIA1, DragonsDenB1F_TwinsLeaandpia2SeenText, DragonsDenB1F_TwinsLeaandpia2BeatenText
	msgbox DragonsDenB1F_TwinsLeaandpia2AfterBattleText, MSGBOX_AUTOCLOSE
	end

DragonsDenB1F_Calcium::
	finditem ITEM_CALCIUM
	end

DragonsDenB1F_MaxElixer::
	finditem ITEM_MAX_ELIXIR
	end

DragonsDenB1F_DragonShrineSignpost::
	msgbox DragonsDenB1F_DragonShrineSignpostText, MSGBOX_SIGN
	end

DragonsDenB1F_Text_FoundDragonFang_Placeholder:
	.string "{PLAYER} found … !$"

DragonsDenB1F_RivalText_Training1_Placeholder:
	.string "… What? {PLAYER}?$"

DragonsDenB1F_CooltrainermDarinSeenText:
	.string "You! How dare you enter uninvited!$"

DragonsDenB1F_CooltrainermDarinBeatenText:
	.string "S-strong!$"

DragonsDenB1F_CooltrainermDarinAfterBattleText:
	.string "The SHRINE ahead is home to the MASTER\n"
	.string "of our dragon-user clan.\p"
	.string "You're not allowed to just go in!$"

DragonsDenB1F_CooltrainerfCaraSeenText:
	.string "You shouldn't be in here!$"

DragonsDenB1F_CooltrainerfCaraBeatenText:
	.string "Oh yikes, I lost!$"

DragonsDenB1F_CooltrainerfCaraAfterBattleText:
	.string "Soon I'm going to get permission from\n"
	.string "our MASTER to use dragons.\p"
	.string "When I do, I'm going to become an\n"
	.string "admirable dragon trainer and gain our\l"
	.string "MASTER's approval.$"

DragonsDenB1F_TwinsLeaandpia1SeenText:
	.string "It's a stranger we don't know.$"

DragonsDenB1F_TwinsLeaandpia1BeatenText:
	.string "Ouchies.$"

DragonsDenB1F_TwinsLeaandpia1AfterBattleText:
	.string "It was like having to battle LANCE.$"

DragonsDenB1F_TwinsLeaandpia2SeenText:
	.string "Who are you?$"

DragonsDenB1F_TwinsLeaandpia2BeatenText:
	.string "Meanie.$"

DragonsDenB1F_TwinsLeaandpia2AfterBattleText:
	.string "We'll tell on you.\p"
	.string "MASTER will be angry with you.$"

DragonsDenB1F_DragonShrineSignpostText:
	.string "DRAGON SHRINE A shrine honoring the\n"
	.string "dragon POKéMON said to have lived in\l"
	.string "DRAGON'S DEN.$"
@ END ditto:import_crystal_events
