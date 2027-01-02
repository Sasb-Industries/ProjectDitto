@ Project Ditto: Sprout Tower 3F (johto_scripting.md, area 1). SILVER's scene at (11,9) keeps
@ Crystal's beats without his battle; the quake is the engine's camera shake. SAGE LI is a real
@ battle (TRAINER_JOHTO_SAGE_LI) and
@ his reward is a substitute: the player owns FLASH, so he gives a SPELL TAG (HM-giver rule).
SproutTower3F_RivalScene::
	lockall
	goto_if_set FLAG_JOHTO_A1_SEEN_SPROUT_RIVAL, SproutTower3F_EventScript_RivalSceneDone
	applymovement LOCALID_PLAYER, Common_Movement_FaceUp
	waitmovement 0
	playse SE_PIN
	applymovement LOCALID_PLAYER, Common_Movement_ExclamationMark
	waitmovement 0
	fadeoutbgm 1
	playse SE_M_STRENGTH
	setvar VAR_0x8004, 1
	setvar VAR_0x8005, 1
	setvar VAR_0x8006, 8
	setvar VAR_0x8007, 5
	special ShakeCamera
	waitstate
	delay 15
	applymovement LOCALID_PLAYER, SproutTower3F_Movement_PlayerApproaches
	waitmovement 0
	applymovement LOCALID_SPROUT_TOWER_3F_RIVAL, Common_Movement_WalkUp
	waitmovement 0
	msgbox SproutTower3F_ElderLectures, MSGBOX_DEFAULT
	closemessage
	applymovement LOCALID_SPROUT_TOWER_3F_RIVAL, Common_Movement_ExclamationMark
	waitmovement 0
	applymovement LOCALID_SPROUT_TOWER_3F_RIVAL, Common_Movement_FaceDown
	waitmovement 0
	delay 15
	applymovement LOCALID_SPROUT_TOWER_3F_RIVAL, SproutTower3F_Movement_RivalLeaves
	waitmovement 0
	playbgm MUS_GSC_RIVAL_ENCOUNTER, FALSE
	msgbox SproutTower3F_RivalOnlyStrong, MSGBOX_DEFAULT
	closemessage
	applymovement LOCALID_SPROUT_TOWER_3F_RIVAL, Common_Movement_FaceUp
	waitmovement 0
	msgbox SproutTower3F_RivalEscapeRope, MSGBOX_DEFAULT
	closemessage
	@ behind a fade, as in Crystal, instead of popping out of view
	playse SE_WARP_OUT
	fadescreen FADE_TO_BLACK
	removeobject LOCALID_SPROUT_TOWER_3F_RIVAL
	waitse
	fadescreen FADE_FROM_BLACK
	setflag FLAG_JOHTO_HIDE_RIVAL_SPROUT_TOWER
	setflag FLAG_JOHTO_A1_SEEN_SPROUT_RIVAL
	fadedefaultbgm
	releaseall
	end

SproutTower3F_EventScript_RivalSceneDone::
	releaseall
	end

SproutTower3F_Movement_PlayerApproaches:
	walk_up
	walk_up
	walk_up
	walk_up
	step_end

SproutTower3F_Movement_RivalLeaves:
	walk_right
	walk_down
	step_end

SproutTower3F_ObjectEvent::
	end

SproutTower3F_SageLiScript::
	trainerbattle_single TRAINER_JOHTO_SAGE_LI, SproutTower3F_SageLiSeen, SproutTower3F_SageLiBeaten, SproutTower3F_EventScript_SageLiDefeated, NO_MUSIC
	goto_if_unset FLAG_JOHTO_A1_GOT_FLASH_GIFT, SproutTower3F_EventScript_GiveFlashGift
	msgbox SproutTower3F_SageLiAfter, MSGBOX_DEFAULT
	release
	end

SproutTower3F_EventScript_SageLiDefeated::
	goto SproutTower3F_EventScript_GiveFlashGift
	end

SproutTower3F_EventScript_GiveFlashGift::
@ Project Ditto: NEW LINE for Sasha's review (Crystal hands over HM05 FLASH here; the player has it already)
	msgbox SproutTower3F_Text_SageLiTakeThis, MSGBOX_DEFAULT
	checkitemspace ITEM_SPELL_TAG
	goto_if_eq VAR_RESULT, FALSE, SproutTower3F_EventScript_NoRoom
	giveitem ITEM_SPELL_TAG
	setflag FLAG_JOHTO_A1_GOT_FLASH_GIFT
@ Project Ditto: NEW LINE for Sasha's review (replaces Crystal's FLASH explanation)
	msgbox SproutTower3F_Text_SageLiExplain, MSGBOX_DEFAULT
	release
	end

SproutTower3F_EventScript_NoRoom::
	msgbox gText_TooBadBagIsFull, MSGBOX_DEFAULT
	release
	end

SproutTower3F_Text_SageLiTakeThis:
	.string "You and your POKéMON have a bond that\n"
	.string "ought to be rewarded.\p"
	.string "Take this SPELL TAG.$"

SproutTower3F_Text_SageLiExplain:
	.string "A SPELL TAG is said to carry the\n"
	.string "strength of spirits.\p"
	.string "It powers up GHOST-type moves when a\n"
	.string "POKéMON holds it.$"

SproutTower3F_ElderLectures:
	.string "ELDER: You are indeed skilled as a\n"
	.string "trainer.\p"
	.string "As promised, here is your HM.\p"
	.string "But let me say this: You should treat\n"
	.string "your POKéMON better.\p"
	.string "The way you battle is far too harsh.\p"
	.string "POKéMON are not tools of war…$"

SproutTower3F_RivalOnlyStrong:
	.string "… …Humph!\p"
	.string "He claims to be the ELDER but he's weak.\p"
	.string "It stands to reason.\p"
	.string "I'd never lose to fools who babble\n"
	.string "about being nice to POKéMON.\p"
	.string "I only care about strong POKéMON that\n"
	.string "can win.\p"
	.string "I really couldn't care less about weak\n"
	.string "POKéMON.$"

SproutTower3F_RivalEscapeRope:
	.string "SILVER used an ESCAPE ROPE!$"

SproutTower3F_SageLiSeen:
	.string "So good of you to come here!\p"
	.string "SPROUT TOWER is a place of training.\p"
	.string "People and POKéMON test their bonds to\n"
	.string "build a bright future together.\p"
	.string "I am the final test.\p"
	.string "Allow me to check the ties between your\n"
	.string "POKéMON and you!$"

SproutTower3F_SageLiBeaten:
	.string "Ah, excellent!$"

SproutTower3F_SageLiAfter:
	.string "I hope you learn and grow from your\n"
	.string "journey.$"

@ Project Ditto: NEW LINE for Sasha's review (there is no HM to win here)
SproutTower3F_TrainerSageNeal::
	trainerbattle_single TRAINER_JOHTO_SAGE_NEAL, SproutTower3F_Text_NealSeen, SproutTower3F_SageNealBeatenText
	msgbox SproutTower3F_SageNealAfterBattleText, MSGBOX_AUTOCLOSE
	end

SproutTower3F_Text_NealSeen:
	.string "The ELDER's light reaches even pitch\n"
	.string "black darkness.$"

SproutTower3F_SageNealBeatenText:
	.string "It is my head that is bright!$"

SproutTower3F_SageNealAfterBattleText:
	.string "Let there be light on your journey.$"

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

SproutTower3F_Potion::
	finditem ITEM_STAR_PIECE
	end

SproutTower3F_EscapeRope::
	finditem ITEM_ESCAPE_ROPE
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

SproutTower3F_StatueText:
	.string "A POKéMON statue…\p"
	.string "It looks very distinguished.$"

SproutTower3F_PaintingText:
	.string "It's a powerful painting of a\n"
	.string "BELLSPROUT.$"
@ END ditto:import_crystal_events
