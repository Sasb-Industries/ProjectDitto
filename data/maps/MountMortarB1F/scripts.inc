MountMortarB1F_MapScripts::
	.byte 0

@ BEGIN ditto:import_crystal_events (generated, do not edit by hand)
@ Crystal's events for MountMortarB1F, translated by tools/ditto/import_crystal_events.py.

MountMortarB1F_HyperPotion::
	finditem ITEM_HYPER_POTION
	end

MountMortarB1F_Carbos::
	finditem ITEM_CARBOS
	end

@ Project Ditto placeholder: needs hand script (gift Pokemon: givepoke; Crystal MountMortarB1FKiyoScript)
MountMortarB1F_KiyoScript::
	msgbox MountMortarB1F_KiyoIntroText_Placeholder, MSGBOX_NPC
	end

MountMortarB1F_FullRestore::
	finditem ITEM_FULL_RESTORE
	end

MountMortarB1F_MaxEther::
	finditem ITEM_MAX_ETHER
	end

MountMortarB1F_PPUp::
	finditem ITEM_PP_UP
	end

MountMortarB1F_KiyoIntroText_Placeholder:
	.string "Hey!$"
@ END ditto:import_crystal_events
