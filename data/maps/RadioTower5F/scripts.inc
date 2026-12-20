@ BEGIN ditto:import_crystal_events (generated, do not edit by hand)
@ Crystal's events for RadioTower5F, translated by tools/ditto/import_crystal_events.py.
@ Crystal scene script not ported (story state): RadioTower5FNoop1Scene, SCENE_RADIOTOWER5F_FAKE_DIRECTOR
@ Crystal scene script not ported (story state): RadioTower5FNoop2Scene, SCENE_RADIOTOWER5F_ROCKET_BOSS
@ Crystal scene script not ported (story state): RadioTower5FNoop3Scene, SCENE_RADIOTOWER5F_NOOP
@ Crystal trigger not placed: (0, 3) SCENE_RADIOTOWER5F_FAKE_DIRECTOR -> FakeDirectorScript
@ Crystal trigger not placed: (16, 5) SCENE_RADIOTOWER5F_ROCKET_BOSS -> RadioTower5FRocketBossScript

RadioTower5F_MapScripts::
	.byte 0

@ Project Ditto placeholder: needs hand script (depends on story state: checkevent; Crystal Director)
RadioTower5F_Director::
	msgbox RadioTower5F_FakeDirectorTextAfter_Placeholder, MSGBOX_NPC
	end

@ Project Ditto placeholder: needs hand script (script assigned at run time (Crystal's ObjectEvent); Crystal ObjectEvent)
RadioTower5F_ObjectEvent::
	end

@ Project Ditto placeholder: needs hand script (trainer (phase 2); Crystal TrainerExecutivef1)
RadioTower5F_TrainerExecutivef1::
	msgbox RadioTower5F_Executivef1SeenText_Placeholder, MSGBOX_NPC
	end

RadioTower5F_Ben::
	msgbox RadioTower5F_BenText, MSGBOX_NPC
	end

RadioTower5F_UltraBall::
	finditem ITEM_ULTRA_BALL
	end

RadioTower5F_DirectorsOfficeSign::
	msgbox RadioTower5F_DirectorsOfficeSignText, MSGBOX_SIGN
	end

RadioTower5F_Studio1Sign::
	msgbox RadioTower5F_Studio1SignText, MSGBOX_SIGN
	end

RadioTower5F_Bookshelf::
	goto DittoJohto_EventScript_MagazineBookshelf

RadioTower5F_FakeDirectorTextAfter_Placeholder:
	.string "We stashed the real DIRECTOR in the\n"
	.string "UNDERGROUND WAREHOUSE.$"

RadioTower5F_Executivef1SeenText_Placeholder:
	.string "Remember me from the HIDEOUT in\n"
	.string "MAHOGANY TOWN?$"

RadioTower5F_BenText:
	.string "BEN: Do you listen to our music?$"

RadioTower5F_DirectorsOfficeSignText:
	.string "5F DIRECTOR'S OFFICE$"

RadioTower5F_Studio1SignText:
	.string "5F STUDIO 1$"
@ END ditto:import_crystal_events
