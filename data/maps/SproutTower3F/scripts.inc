@ BEGIN ditto:import_crystal_events (generated, do not edit by hand)
@ Crystal's events for SproutTower3F, translated by tools/ditto/import_crystal_events.py.
@ Crystal scene script not ported (story state): SproutTower3FNoop1Scene, SCENE_SPROUTTOWER3F_RIVAL_ENCOUNTER
@ Crystal scene script not ported (story state): SproutTower3FNoop2Scene, SCENE_SPROUTTOWER3F_NOOP
@ Crystal trigger not placed: (11, 9) SCENE_SPROUTTOWER3F_RIVAL_ENCOUNTER -> SproutTower3FRivalScene

SproutTower3F_MapScripts::
	.byte 0

@ Project Ditto placeholder: needs hand script (trainer (phase 2); Crystal TrainerSageJin)
SproutTower3F_TrainerSageJin::
	msgbox SproutTower3F_SageJinSeenText_Placeholder, MSGBOX_NPC
	end

@ Project Ditto placeholder: needs hand script (trainer (phase 2); Crystal TrainerSageTroy)
SproutTower3F_TrainerSageTroy::
	msgbox SproutTower3F_SageTroySeenText_Placeholder, MSGBOX_NPC
	end

@ Project Ditto placeholder: needs hand script (static encounter: startbattle; Crystal SageLiScript)
SproutTower3F_SageLiScript::
	msgbox SproutTower3F_SageLiSeenText_Placeholder, MSGBOX_NPC
	end

@ Project Ditto placeholder: needs hand script (trainer (phase 2); Crystal TrainerSageNeal)
SproutTower3F_TrainerSageNeal::
	msgbox SproutTower3F_SageNealSeenText_Placeholder, MSGBOX_NPC
	end

SproutTower3F_Potion::
	finditem ITEM_POTION
	end

SproutTower3F_EscapeRope::
	finditem ITEM_ESCAPE_ROPE
	end

@ Project Ditto placeholder: needs hand script (script assigned at run time (Crystal's ObjectEvent); Crystal ObjectEvent)
SproutTower3F_ObjectEvent::
	end

SproutTower3F_Statue::
	msgbox SproutTower3F_StatueText, MSGBOX_SIGN
	end

SproutTower3F_Painting::
	msgbox SproutTower3F_PaintingText, MSGBOX_SIGN
	end

SproutTower3F_SageJinSeenText_Placeholder:
	.string "I train to find enlightenment in\n"
	.string "POKéMON!$"

SproutTower3F_SageTroySeenText_Placeholder:
	.string "Let me see how much you trust your\n"
	.string "POKéMON.$"

SproutTower3F_SageLiSeenText_Placeholder:
	.string "So good of you to come here!$"

SproutTower3F_SageNealSeenText_Placeholder:
	.string "The ELDER's HM lights even pitch-black\n"
	.string "darkness.$"

SproutTower3F_StatueText:
	.string "A POKéMON statue…\p"
	.string "It looks very distinguished.$"

SproutTower3F_PaintingText:
	.string "It's a powerful painting of a\n"
	.string "BELLSPROUT.$"
@ END ditto:import_crystal_events
