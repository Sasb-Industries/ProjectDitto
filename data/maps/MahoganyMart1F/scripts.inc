MahoganyMart1F_MapScripts::
	.byte 0

@ BEGIN ditto:import_crystal_events (generated, do not edit by hand)
@ Crystal's events for MahoganyMart1F, translated by tools/ditto/import_crystal_events.py.
@ Crystal scene script not ported (story state): MahoganyMart1FNoopScene, SCENE_MAHOGANYMART1F_NOOP
@ Crystal scene script not ported (story state): MahoganyMart1FLanceUncoversStairsScene, SCENE_MAHOGANYMART1F_LANCE_UNCOVERS_STAIRS
@ Crystal map callback not ported: MAPCALLBACK_TILES, MahoganyMart1FStaircaseCallback

@ Project Ditto placeholder: needs hand script (shop: pokemart MARTTYPE_STANDARD; Crystal MahoganyMart1FPharmacistScript)
MahoganyMart1F_PharmacistScript::
	msgbox MahoganyMart1F_PharmacistText_LanceEntered_Placeholder, MSGBOX_NPC
	end

@ Project Ditto placeholder: needs hand script (depends on story state: checkevent; Crystal MahoganyMart1FBlackBeltScript)
MahoganyMart1F_BlackBeltScript::
	msgbox MahoganyMart1F_BlackBeltText_Placeholder, MSGBOX_NPC
	end

@ Project Ditto placeholder: needs hand script (script assigned at run time (Crystal's ObjectEvent); Crystal ObjectEvent)
MahoganyMart1F_ObjectEvent::
	end

@ Crystal's stock also had RAGECANDYBAR, FLOWER_MAIL, which this game does not have.
MahoganyMart1F_GrannyScript::
	lock
	faceplayer
	message gText_HowMayIServeYou
	waitmessage
	pokemart MahoganyMart1F_Items_Mahogany2
	msgbox gText_PleaseComeAgain, MSGBOX_DEFAULT
	release
	end

MahoganyMart1F_Items_Mahogany2:
	.align 2
	.2byte ITEM_GREAT_BALL
	.2byte ITEM_SUPER_POTION
	.2byte ITEM_HYPER_POTION
	.2byte ITEM_ANTIDOTE
	.2byte ITEM_PARALYZE_HEAL
	.2byte ITEM_SUPER_REPEL
	.2byte ITEM_REVIVE
	pokemartlistend

MahoganyMart1F_PharmacistText_LanceEntered_Placeholder:
	.string "Arrgh… You found the secret stair-way…$"

MahoganyMart1F_BlackBeltText_Placeholder:
	.string "Heheh! The experi-ment worked like a\n"
	.string "charm.$"
@ END ditto:import_crystal_events
