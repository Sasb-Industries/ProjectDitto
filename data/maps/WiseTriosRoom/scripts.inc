WiseTriosRoom_MapScripts::
	.byte 0

@ BEGIN ditto:import_crystal_events (generated, do not edit by hand)
@ Crystal's events for WiseTriosRoom, translated by tools/ditto/import_crystal_events.py.
@ Crystal scene script not ported (story state): WiseTriosRoomNoop1Scene, SCENE_WISETRIOSROOM_SAGE_BLOCKS
@ Crystal scene script not ported (story state): WiseTriosRoomNoop2Scene, SCENE_WISETRIOSROOM_NOOP
@ Crystal map callback not ported: MAPCALLBACK_OBJECTS, WiseTriosRoomWiseTrioCallback
@ Crystal trigger not placed: (7, 4) SCENE_WISETRIOSROOM_SAGE_BLOCKS -> WiseTriosRoom_CannotEnterTinTowerScript

WiseTriosRoom_Sage1Script::
	msgbox WiseTriosRoom_Sage1Text, MSGBOX_NPC
	end

WiseTriosRoom_Sage2Script::
	msgbox WiseTriosRoom_Sage2Text, MSGBOX_NPC
	end

WiseTriosRoom_Sage3Script::
	msgbox WiseTriosRoom_Sage3Text, MSGBOX_NPC
	end

@ Project Ditto placeholder: needs hand script (trainer (phase 2); Crystal TrainerSageGaku)
WiseTriosRoom_TrainerSageGaku::
	msgbox WiseTriosRoom_SageGakuSeenText_Placeholder, MSGBOX_NPC
	end

@ Project Ditto placeholder: needs hand script (trainer (phase 2); Crystal TrainerSageMasa)
WiseTriosRoom_TrainerSageMasa::
	msgbox WiseTriosRoom_SageMasaSeenText_Placeholder, MSGBOX_NPC
	end

@ Project Ditto placeholder: needs hand script (trainer (phase 2); Crystal TrainerSageKoji)
WiseTriosRoom_TrainerSageKoji::
	msgbox WiseTriosRoom_SageKojiSeenText_Placeholder, MSGBOX_NPC
	end

WiseTriosRoom_Sage1Text:
	.string "Astounding…\p"
	.string "SUICUNE, ENTEI and RAIKOU have arisen\n"
	.string "from their sleep…\p"
	.string "Is the legend coming true?$"

WiseTriosRoom_Sage2Text:
	.string "We train at the BURNED TOWER, but\p"
	.string "we've never heard of a hole opening\p"
	.string "up there before. It must have been\p"
	.string "deliberately made by someone.$"

WiseTriosRoom_Sage3Text:
	.string "We, the WISE TRIO, are the protectors\p"
	.string "of the legendary POKéMON.$"

WiseTriosRoom_SageGakuSeenText_Placeholder:
	.string "Legend has it that upon the emergence$"

WiseTriosRoom_SageMasaSeenText_Placeholder:
	.string "Can you be trusted with the truth?$"

WiseTriosRoom_SageKojiSeenText_Placeholder:
	.string "Let me see your power!$"
@ END ditto:import_crystal_events
