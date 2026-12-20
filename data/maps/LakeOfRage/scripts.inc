@ BEGIN ditto:import_crystal_events (generated, do not edit by hand)
@ Crystal's events for LakeOfRage, translated by tools/ditto/import_crystal_events.py.
@ Crystal scene script not ported (story state): LakeOfRageNoop1Scene
@ Crystal scene script not ported (story state): LakeOfRageNoop2Scene
@ Crystal map callback not ported: MAPCALLBACK_NEWMAP, LakeOfRageFlypointCallback
@ Crystal map callback not ported: MAPCALLBACK_OBJECTS, LakeOfRageWesleyCallback

LakeOfRage_MapScripts::
	.byte 0

@ Project Ditto placeholder: needs hand script (cutscene: applymovement; Crystal LakeOfRageLanceScript)
LakeOfRage_LanceScript::
	msgbox LakeOfRage_LanceForcedToEvolveText_Placeholder, MSGBOX_NPC
	end

@ Project Ditto placeholder: needs hand script (depends on story state: checkevent; Crystal LakeOfRageGrampsScript)
LakeOfRage_GrampsScript::
	msgbox LakeOfRage_GrampsText_Placeholder, MSGBOX_NPC
	end

LakeOfRage_SuperNerdScript::
	msgbox LakeOfRage_SuperNerdText, MSGBOX_NPC
	end

LakeOfRage_CooltrainerFScript::
	msgbox LakeOfRage_CooltrainerFText, MSGBOX_NPC
	end

@ Project Ditto placeholder: needs hand script (trainer (phase 2); Crystal TrainerFisherAndre)
LakeOfRage_TrainerFisherAndre::
	msgbox LakeOfRage_FisherAndreSeenText_Placeholder, MSGBOX_NPC
	end

@ Project Ditto placeholder: needs hand script (trainer (phase 2); Crystal TrainerFisherRaymond)
LakeOfRage_TrainerFisherRaymond::
	msgbox LakeOfRage_FisherRaymondSeenText_Placeholder, MSGBOX_NPC
	end

@ Project Ditto placeholder: needs hand script (trainer (phase 2); Crystal TrainerCooltrainermAaron)
LakeOfRage_TrainerCooltrainermAaron::
	msgbox LakeOfRage_CooltrainermAaronSeenText_Placeholder, MSGBOX_NPC
	end

@ Project Ditto placeholder: needs hand script (trainer (phase 2); Crystal TrainerCooltrainerfLois)
LakeOfRage_TrainerCooltrainerfLois::
	msgbox LakeOfRage_CooltrainerfLoisSeenText_Placeholder, MSGBOX_NPC
	end

@ Project Ditto placeholder: needs hand script (static encounter: loadwildmon; Crystal RedGyarados)
LakeOfRage_RedGyarados::
	msgbox LakeOfRage_GyaradosCryText_Placeholder, MSGBOX_NPC
	end

@ Project Ditto placeholder: needs hand script (time, day or game state: readvar; Crystal WesleyScript)
LakeOfRage_WesleyScript::
	msgbox LakeOfRage_MeetWesleyText_Placeholder, MSGBOX_NPC
	end

LakeOfRage_Elixer::
	finditem ITEM_ELIXIR
	end

LakeOfRage_Sign::
	msgbox LakeOfRage_SignText, MSGBOX_SIGN
	end

@ Project Ditto placeholder: needs hand script (Crystal special: special MagikarpHouseSign; Crystal MagikarpHouseSignScript)
LakeOfRage_MagikarpHouseSignScript::
	msgbox LakeOfRage_FishingGurusHouseSignText_Placeholder, MSGBOX_SIGN
	end

LakeOfRage_LanceForcedToEvolveText_Placeholder:
	.string "This lake is full of GYARADOS but\n"
	.string "nothing else…$"

LakeOfRage_GrampsText_Placeholder:
	.string "The GYARADOS are angry!$"

LakeOfRage_SuperNerdText:
	.string "I heard this lake was made by rampaging\n"
	.string "GYARADOS.\p"
	.string "I wonder if there is any connection to\n"
	.string "their mass outbreak now?$"

LakeOfRage_CooltrainerFText:
	.string "Did my eyes deceive me? I saw a red\n"
	.string "GYARADOS in the LAKE…\p"
	.string "But I thought GYARADOS were usually\n"
	.string "blue?$"

LakeOfRage_FisherAndreSeenText_Placeholder:
	.string "Let me battle with the POKéMON I just\n"
	.string "caught!$"

LakeOfRage_FisherRaymondSeenText_Placeholder:
	.string "No matter what I do, all I catch are the\n"
	.string "same POKé MON…$"

LakeOfRage_CooltrainermAaronSeenText_Placeholder:
	.string "If a trainer spots another trainer, he\n"
	.string "has to make a challenge.$"

LakeOfRage_CooltrainerfLoisSeenText_Placeholder:
	.string "What happened to the red GYARADOS?$"

LakeOfRage_GyaradosCryText_Placeholder:
	.string "GYARADOS: Gyashaa!$"

LakeOfRage_MeetWesleyText_Placeholder:
	.string "WESLEY: Well, how do you do?$"

LakeOfRage_SignText:
	.string "LAKE OF RAGE, also known as GYARADOS\n"
	.string "LAKE.$"

LakeOfRage_FishingGurusHouseSignText_Placeholder:
	.string "FISHING GURU'S HOUSE$"
@ END ditto:import_crystal_events
