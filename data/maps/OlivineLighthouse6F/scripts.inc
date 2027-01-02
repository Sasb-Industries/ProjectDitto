@ Project Ditto: Olivine Lighthouse 6F, hand-scripted from Crystal (johto_scripting.md, area 5).
@ Jasmine explains that AMPHY is sick and asks for medicine from the Cianwood Pharmacy; with the
@ SECRETPOTION (taken back when handed in) AMPHY is cured and Jasmine goes back to her gym.

OlivineLighthouse6F_OlivineLighthouseJasmine::
	lock
	faceplayer
	checkitem ITEM_SECRET_POTION
	goto_if_eq VAR_RESULT, TRUE, OlivineLighthouse6F_BroughtSecretPotion
	goto_if_set FLAG_JOHTO_STORY_JASMINE_EXPLAINED_AMPHY, OlivineLighthouse6F_ExplainedSickness
	msgbox OlivineLighthouse6F_Text_JasmineExplain, MSGBOX_DEFAULT
	setflag FLAG_JOHTO_STORY_JASMINE_EXPLAINED_AMPHY
OlivineLighthouse6F_ExplainedSickness::
	msgbox OlivineLighthouse6F_Text_GetSomeMedicine, MSGBOX_DEFAULT
	release
	end

OlivineLighthouse6F_BroughtSecretPotion::
	msgbox OlivineLighthouse6F_Text_CureAmphy, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, OlivineLighthouse6F_PotionRefused
	msgbox OlivineLighthouse6F_Text_HandedPotion, MSGBOX_DEFAULT
	removeitem ITEM_SECRET_POTION
	msgbox OlivineLighthouse6F_Text_DontBeOffended, MSGBOX_DEFAULT
	closemessage
	applymovement LOCALID_OLIVINE_LIGHTHOUSE_JASMINE, OlivineLighthouse6F_Movement_FaceRight
	waitmovement 0
	delay 15
	applymovement LOCALID_OLIVINE_LIGHTHOUSE_AMPHY, OlivineLighthouse6F_Movement_FaceLeft
	waitmovement 0
	playbgm MUS_GSC_HEAL, FALSE
	msgbox OlivineLighthouse6F_Text_HowAreYouFeeling, MSGBOX_DEFAULT
	delay 60
	closemessage
	fadedefaultbgm
	playmoncry SPECIES_AMPHAROS, CRY_MODE_NORMAL
	waitmoncry
	fadescreen FADE_TO_WHITE
	delay 10
	fadescreen FADE_FROM_WHITE
	msgbox OlivineLighthouse6F_Text_AmphyPalulu, MSGBOX_DEFAULT
	closemessage
	applymovement LOCALID_OLIVINE_LIGHTHOUSE_AMPHY, OlivineLighthouse6F_Movement_AmphyHappy
	waitmovement 0
	applymovement LOCALID_OLIVINE_LIGHTHOUSE_JASMINE, OlivineLighthouse6F_Movement_FacePlayer
	waitmovement 0
	msgbox OlivineLighthouse6F_Text_ThankYou, MSGBOX_DEFAULT
	closemessage
	setflag FLAG_JOHTO_STORY_AMPHY_CURED
	clearflag FLAG_JOHTO_HIDE_OLIVINE_GYM_JASMINE
	getplayerxy VAR_0x8004, VAR_0x8005
	goto_if_eq VAR_0x8005, 7, OlivineLighthouse6F_JasmineLeavesFacingDown
	goto_if_eq VAR_0x8004, 7, OlivineLighthouse6F_JasmineLeavesFacingRight
	applymovement LOCALID_OLIVINE_LIGHTHOUSE_JASMINE, OlivineLighthouse6F_Movement_JasmineLeavesUp
	goto OlivineLighthouse6F_JasmineGone
	end

OlivineLighthouse6F_JasmineLeavesFacingDown::
	applymovement LOCALID_OLIVINE_LIGHTHOUSE_JASMINE, OlivineLighthouse6F_Movement_JasmineLeavesDown
	goto OlivineLighthouse6F_JasmineGone
	end

OlivineLighthouse6F_JasmineLeavesFacingRight::
	applymovement LOCALID_OLIVINE_LIGHTHOUSE_JASMINE, OlivineLighthouse6F_Movement_JasmineLeavesRight
	goto OlivineLighthouse6F_JasmineGone
	end

OlivineLighthouse6F_JasmineGone::
	waitmovement 0
	setflag FLAG_JOHTO_HIDE_OLIVINE_LIGHTHOUSE_JASMINE
	removeobject LOCALID_OLIVINE_LIGHTHOUSE_JASMINE
	release
	end

OlivineLighthouse6F_PotionRefused::
	msgbox OlivineLighthouse6F_Text_ISee, MSGBOX_DEFAULT
	closemessage
	applymovement LOCALID_OLIVINE_LIGHTHOUSE_JASMINE, OlivineLighthouse6F_Movement_FaceRight
	waitmovement 0
	delay 15
	applymovement LOCALID_OLIVINE_LIGHTHOUSE_AMPHY, OlivineLighthouse6F_Movement_FaceLeft
	waitmovement 0
	msgbox OlivineLighthouse6F_Text_HangOn, MSGBOX_DEFAULT
	release
	end

OlivineLighthouse6F_OlivineLighthouseAmphy::
	lock
	faceplayer
	goto_if_set FLAG_JOHTO_STORY_AMPHY_CURED, OlivineLighthouse6F_AmphyHealthy
	msgbox OlivineLighthouse6F_Text_AmphyPaloo, MSGBOX_DEFAULT
	playmoncry SPECIES_AMPHAROS, CRY_MODE_WEAK
	waitmoncry
	msgbox OlivineLighthouse6F_Text_AmphyBreathing, MSGBOX_DEFAULT
	release
	end

OlivineLighthouse6F_AmphyHealthy::
	playmoncry SPECIES_AMPHAROS, CRY_MODE_NORMAL
	msgbox OlivineLighthouse6F_Text_AmphyPalulu, MSGBOX_DEFAULT
	waitmoncry
	closemessage
	fadescreen FADE_TO_WHITE
	fadescreen FADE_FROM_WHITE
	fadescreen FADE_TO_WHITE
	fadescreen FADE_FROM_WHITE
	release
	end

OlivineLighthouse6F_Movement_FaceRight:
	face_right
	step_end

OlivineLighthouse6F_Movement_FaceLeft:
	face_left
	step_end

OlivineLighthouse6F_Movement_FacePlayer:
	face_player
	step_end

@ AMPHY is drawn with its party picture, which does not turn: it hops instead
OlivineLighthouse6F_Movement_AmphyHappy:
	jump_in_place_down
	delay_8
	jump_in_place_down
	delay_8
	jump_in_place_down
	step_end

OlivineLighthouse6F_Movement_JasmineLeavesUp:
	walk_slow_up
	walk_slow_up
	walk_slow_right
	walk_slow_up
	walk_slow_up
	step_end

OlivineLighthouse6F_Movement_JasmineLeavesDown:
	walk_slow_down
	walk_slow_right
	walk_slow_right
	walk_slow_right
	walk_slow_up
	walk_slow_right
	walk_slow_right
	walk_slow_right
	step_end

OlivineLighthouse6F_Movement_JasmineLeavesRight:
	walk_slow_up
	walk_slow_up
	walk_slow_right
	walk_slow_up
	walk_slow_up
	walk_slow_up
	step_end

OlivineLighthouse6F_Text_JasmineExplain:
	.string "JASMINE: … This POKéMON always kept\n"
	.string "the sea lit at night.\p"
	.string "…But it suddenly got sick… It's gasping\n"
	.string "for air…\p"
	.string "…I understand that there is a\n"
	.string "wonderful PHARMACY in CIANWOOD…\p"
	.string "But that's across the sea…\p"
	.string "And I can't leave AMPHY unattended…$"

OlivineLighthouse6F_Text_GetSomeMedicine:
	.string "…May I ask you to get some medicine for\n"
	.string "me? Please?$"

OlivineLighthouse6F_Text_CureAmphy:
	.string "JASMINE: …Will that medicine cure\n"
	.string "AMPHY?$"

OlivineLighthouse6F_Text_HandedPotion:
	.string "{PLAYER} handed the SECRETPOTION to\n"
	.string "JASMINE.$"

OlivineLighthouse6F_Text_DontBeOffended:
	.string "JASMINE: …Um, please don't be offended…\p"
	.string "…AMPHY will not take anything from\n"
	.string "anyone but me…$"

OlivineLighthouse6F_Text_HowAreYouFeeling:
	.string "JASMINE: …\p"
	.string "AMPHY, how are you feeling?$"

OlivineLighthouse6F_Text_ThankYou:
	.string "JASMINE: …Oh, I'm so relieved…\p"
	.string "This is just so wonderful…\p"
	.string "Thank you so very, very much.\p"
	.string "…I will return to the GYM…$"

OlivineLighthouse6F_Text_ISee:
	.string "JASMINE: …I see…$"

OlivineLighthouse6F_Text_HangOn:
	.string "…AMPHY, hang on!$"

OlivineLighthouse6F_Text_AmphyPaloo:
	.string "AMPHY: … …Pa… paloo…$"

OlivineLighthouse6F_Text_AmphyBreathing:
	.string "Its breathing is terribly labored…$"

OlivineLighthouse6F_Text_AmphyPalulu:
	.string "AMPHY: Palu! Palulu!$"

@ BEGIN ditto:import_crystal_events (generated, do not edit by hand)
@ Crystal's events for OlivineLighthouse6F, translated by tools/ditto/import_crystal_events.py.

OlivineLighthouse6F_MapScripts::
	.byte 0

OlivineLighthouse6F_SuperPotion::
	finditem ITEM_FULL_RESTORE
	end
@ END ditto:import_crystal_events
