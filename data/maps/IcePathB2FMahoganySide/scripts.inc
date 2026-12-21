
@ Project Ditto placeholder: four fixed rocks stand where Crystal's Strength boulders
@ land after being pushed down the holes on B1F, at (11, 3), (4, 7), (3, 12) and (12, 13).
@ They stop the slide across the ice so the ladder to B3F can be reached. The real
@ boulder puzzle comes with Johto's content; until then they cannot be moved or broken.
@ They use the fossil graphic on purpose: the engine lets Strength push anything drawn as
@ OBJ_EVENT_GFX_PUSHABLE_BOULDER and Rock Smash break anything drawn as
@ OBJ_EVENT_GFX_BREAKABLE_ROCK, whatever its script.
IcePathB2FMahoganySide_EventScript_FrozenBoulder::
	msgbox IcePathB2FMahoganySide_Text_FrozenBoulder, MSGBOX_SIGN
	end

IcePathB2FMahoganySide_Text_FrozenBoulder:
	.string "A boulder has frozen fast to the ice.$"

@ BEGIN ditto:import_crystal_events (generated, do not edit by hand)
@ Crystal's events for IcePathB2FMahoganySide, translated by tools/ditto/import_crystal_events.py.

IcePathB2FMahoganySide_MapScripts::
	.byte 0

IcePathB2FMahoganySide_Boulder::
	lock
	msgbox IcePathB2FMahoganySide_BoulderText, MSGBOX_DEFAULT
	release
	end

IcePathB2FMahoganySide_FullHeal::
	finditem ITEM_FULL_HEAL
	end

IcePathB2FMahoganySide_MaxPotion::
	finditem ITEM_MAX_POTION
	end

IcePathB2FMahoganySide_BoulderText:
	.string "It's immovably imbedded in ice.$"
@ END ditto:import_crystal_events
