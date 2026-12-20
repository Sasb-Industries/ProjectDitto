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

@ Project Ditto placeholder: needs hand script (trainer (phase 2); Crystal TrainerCooltrainermDarin)
DragonsDenB1F_TrainerCooltrainermDarin::
	msgbox DragonsDenB1F_CooltrainermDarinSeenText_Placeholder, MSGBOX_NPC
	end

@ Project Ditto placeholder: needs hand script (trainer (phase 2); Crystal TrainerCooltrainerfCara)
DragonsDenB1F_TrainerCooltrainerfCara::
	msgbox DragonsDenB1F_CooltrainerfCaraSeenText_Placeholder, MSGBOX_NPC
	end

@ Project Ditto placeholder: needs hand script (trainer (phase 2); Crystal TrainerTwinsLeaandpia1)
DragonsDenB1F_TrainerTwinsLeaandpia1::
	msgbox DragonsDenB1F_TwinsLeaandpia1SeenText_Placeholder, MSGBOX_NPC
	end

@ Project Ditto placeholder: needs hand script (trainer (phase 2); Crystal TrainerTwinsLeaandpia2)
DragonsDenB1F_TrainerTwinsLeaandpia2::
	msgbox DragonsDenB1F_TwinsLeaandpia2SeenText_Placeholder, MSGBOX_NPC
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

DragonsDenB1F_CooltrainermDarinSeenText_Placeholder:
	.string "You! How dare you enter uninvited!$"

DragonsDenB1F_CooltrainerfCaraSeenText_Placeholder:
	.string "You shouldn't be in here!$"

DragonsDenB1F_TwinsLeaandpia1SeenText_Placeholder:
	.string "It's a stranger we don't know.$"

DragonsDenB1F_TwinsLeaandpia2SeenText_Placeholder:
	.string "Who are you?$"

DragonsDenB1F_DragonShrineSignpostText:
	.string "DRAGON SHRINE\p"
	.string "A shrine honoring the dragon POKéMON\p"
	.string "said to have lived in DRAGON'S DEN.$"
@ END ditto:import_crystal_events
