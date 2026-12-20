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

LakeOfRage_TrainerFisherAndre::
	trainerbattle_single TRAINER_JOHTO_FISHER_ANDRE, LakeOfRage_FisherAndreSeenText, LakeOfRage_FisherAndreBeatenText
	msgbox LakeOfRage_FisherAndreAfterBattleText, MSGBOX_AUTOCLOSE
	end

LakeOfRage_TrainerFisherRaymond::
	trainerbattle_single TRAINER_JOHTO_FISHER_RAYMOND, LakeOfRage_FisherRaymondSeenText, LakeOfRage_FisherRaymondBeatenText
	msgbox LakeOfRage_FisherRaymondAfterBattleText, MSGBOX_AUTOCLOSE
	end

LakeOfRage_TrainerCooltrainermAaron::
	trainerbattle_single TRAINER_JOHTO_COOLTRAINERM_AARON, LakeOfRage_CooltrainermAaronSeenText, LakeOfRage_CooltrainermAaronBeatenText
	msgbox LakeOfRage_CooltrainermAaronAfterBattleText, MSGBOX_AUTOCLOSE
	end

LakeOfRage_TrainerCooltrainerfLois::
	trainerbattle_single TRAINER_JOHTO_COOLTRAINERF_LOIS, LakeOfRage_CooltrainerfLoisSeenText, LakeOfRage_CooltrainerfLoisBeatenText
	msgbox LakeOfRage_CooltrainerfLoisAfterBattleText, MSGBOX_AUTOCLOSE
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

LakeOfRage_FisherAndreSeenText:
	.string "Let me battle with the POKéMON I just\n"
	.string "caught!$"

LakeOfRage_FisherAndreBeatenText:
	.string "I might be an expert angler, but I stink\n"
	.string "as a POKé MON trainer…$"

LakeOfRage_FisherAndreAfterBattleText:
	.string "I won't lose as an angler! I catch\n"
	.string "POKéMON all day.$"

LakeOfRage_FisherRaymondSeenText:
	.string "No matter what I do, all I catch are the\n"
	.string "same POKé MON…$"

LakeOfRage_FisherRaymondBeatenText:
	.string "My line's all tangled up…$"

LakeOfRage_FisherRaymondAfterBattleText:
	.string "Why can't I catch any good POKéMON?$"

LakeOfRage_CooltrainermAaronSeenText:
	.string "If a trainer spots another trainer, he\n"
	.string "has to make a challenge.\p"
	.string "That is our destiny.$"

LakeOfRage_CooltrainermAaronBeatenText:
	.string "Whew… Good battle.$"

LakeOfRage_CooltrainermAaronAfterBattleText:
	.string "POKéMON and their trainer become\n"
	.string "powerful through constant battling.$"

LakeOfRage_CooltrainerfLoisSeenText:
	.string "What happened to the red GYARADOS?\p"
	.string "It's gone?\p"
	.string "Oh, darn. I came here for nothing?\p"
	.string "I know--let's battle!$"

LakeOfRage_CooltrainerfLoisBeatenText:
	.string "Good going!$"

LakeOfRage_CooltrainerfLoisAfterBattleText:
	.string "Come to think of it, I've seen a pink\n"
	.string "BUTTERFREE.$"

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
