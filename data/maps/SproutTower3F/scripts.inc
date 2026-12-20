@ BEGIN ditto:import_crystal_events (generated, do not edit by hand)
@ Crystal's events for SproutTower3F, translated by tools/ditto/import_crystal_events.py.
@ Crystal scene script not ported (story state): SproutTower3FNoop1Scene, SCENE_SPROUTTOWER3F_RIVAL_ENCOUNTER
@ Crystal scene script not ported (story state): SproutTower3FNoop2Scene, SCENE_SPROUTTOWER3F_NOOP
@ Crystal trigger not placed: (11, 9) SCENE_SPROUTTOWER3F_RIVAL_ENCOUNTER -> SproutTower3FRivalScene

SproutTower3F_MapScripts::
	.byte 0

SproutTower3F_TrainerSageJin::
	trainerbattle_single TRAINER_JOHTO_SAGE_JIN, SproutTower3F_SageJinSeenText, SproutTower3F_SageJinBeatenText
	msgbox SproutTower3F_SageJinAfterBattleText, MSGBOX_AUTOCLOSE
	end

SproutTower3F_TrainerSageTroy::
	trainerbattle_single TRAINER_JOHTO_SAGE_TROY, SproutTower3F_SageTroySeenText, SproutTower3F_SageTroyBeatenText
	msgbox SproutTower3F_SageTroyAfterBattleText, MSGBOX_AUTOCLOSE
	end

@ Project Ditto placeholder: needs hand script (static encounter: startbattle; Crystal SageLiScript)
SproutTower3F_SageLiScript::
	msgbox SproutTower3F_SageLiSeenText_Placeholder, MSGBOX_NPC
	end

SproutTower3F_TrainerSageNeal::
	trainerbattle_single TRAINER_JOHTO_SAGE_NEAL, SproutTower3F_SageNealSeenText, SproutTower3F_SageNealBeatenText
	msgbox SproutTower3F_SageNealAfterBattleText, MSGBOX_AUTOCLOSE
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

SproutTower3F_SageJinSeenText:
	.string "I train to find enlightenment in\n"
	.string "POKéMON!$"

SproutTower3F_SageJinBeatenText:
	.string "My training is incomplete…$"

SproutTower3F_SageJinAfterBattleText:
	.string "As POKéMON grow stronger, so does the\n"
	.string "trainer.\p"
	.string "No, wait. As the trainer grows stronger,\n"
	.string "so do the POKéMON.$"

SproutTower3F_SageTroySeenText:
	.string "Let me see how much you trust your\n"
	.string "POKéMON.$"

SproutTower3F_SageTroyBeatenText:
	.string "Yes, your trust is real!$"

SproutTower3F_SageTroyAfterBattleText:
	.string "It is not far to the ELDER.$"

SproutTower3F_SageLiSeenText_Placeholder:
	.string "So good of you to come here!$"

SproutTower3F_SageNealSeenText:
	.string "The ELDER's HM lights even pitchblack\n"
	.string "darkness.$"

SproutTower3F_SageNealBeatenText:
	.string "It is my head that is bright!$"

SproutTower3F_SageNealAfterBattleText:
	.string "Let there be light on your journey.$"

SproutTower3F_StatueText:
	.string "A POKéMON statue…\p"
	.string "It looks very distinguished.$"

SproutTower3F_PaintingText:
	.string "It's a powerful painting of a\n"
	.string "BELLSPROUT.$"
@ END ditto:import_crystal_events
