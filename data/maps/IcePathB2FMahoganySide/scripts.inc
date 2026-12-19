IcePathB2FMahoganySide_MapScripts::
	.byte 0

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
