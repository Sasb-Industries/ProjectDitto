@ BEGIN ditto:import_crystal_events (generated, do not edit by hand)
@ Crystal's events for DanceTheater, translated by tools/ditto/import_crystal_events.py.

DanceTheater_MapScripts::
	.byte 0

@ Project Ditto placeholder: needs hand script (trainer (phase 2); Crystal TrainerKimonoGirlNaoko)
DanceTheater_TrainerKimonoGirlNaoko::
	msgbox DanceTheater_KimonoGirlNaokoSeenText_Placeholder, MSGBOX_NPC
	end

@ Project Ditto placeholder: needs hand script (trainer (phase 2); Crystal TrainerKimonoGirlSayo)
DanceTheater_TrainerKimonoGirlSayo::
	msgbox DanceTheater_KimonoGirlSayoSeenText_Placeholder, MSGBOX_NPC
	end

@ Project Ditto placeholder: needs hand script (trainer (phase 2); Crystal TrainerKimonoGirlZuki)
DanceTheater_TrainerKimonoGirlZuki::
	msgbox DanceTheater_KimonoGirlZukiSeenText_Placeholder, MSGBOX_NPC
	end

@ Project Ditto placeholder: needs hand script (trainer (phase 2); Crystal TrainerKimonoGirlKuni)
DanceTheater_TrainerKimonoGirlKuni::
	msgbox DanceTheater_KimonoGirlKuniSeenText_Placeholder, MSGBOX_NPC
	end

@ Project Ditto placeholder: needs hand script (trainer (phase 2); Crystal TrainerKimonoGirlMiki)
DanceTheater_TrainerKimonoGirlMiki::
	msgbox DanceTheater_KimonoGirlMikiSeenText_Placeholder, MSGBOX_NPC
	end

@ Project Ditto placeholder: needs hand script (gives or checks items: verbosegiveitem; Crystal DanceTheaterSurfGuy)
DanceTheater_SurfGuy::
	msgbox DanceTheater_SurfGuyNeverLeftAScratchText_Placeholder, MSGBOX_NPC
	end

DanceTheater_Rhydon::
	lock
	playmoncry SPECIES_RHYDON, CRY_MODE_NORMAL
	msgbox DanceTheater_RhydonText, MSGBOX_DEFAULT
	waitmoncry
	release
	end

DanceTheater_CooltrainerMScript::
	msgbox DanceTheater_CooltrainerMText, MSGBOX_NPC
	end

DanceTheater_GrannyScript::
	msgbox DanceTheater_GrannyText, MSGBOX_NPC
	end

DanceTheater_FancyPanel::
	msgbox DanceTheater_FancyPanelText, MSGBOX_SIGN
	end

DanceTheater_KimonoGirlNaokoSeenText_Placeholder:
	.string "You have lovely POKéMON. May I see them\n"
	.string "in battle?$"

DanceTheater_KimonoGirlSayoSeenText_Placeholder:
	.string "I always dance with my POKéMON.$"

DanceTheater_KimonoGirlZukiSeenText_Placeholder:
	.string "Isn't my barrette pretty?$"

DanceTheater_KimonoGirlKuniSeenText_Placeholder:
	.string "Oh, you're a cute trainer. Would you like\n"
	.string "to battle?$"

DanceTheater_KimonoGirlMikiSeenText_Placeholder:
	.string "Do you like my dancing? I'm good at\n"
	.string "POKéMON too.$"

DanceTheater_SurfGuyNeverLeftAScratchText_Placeholder:
	.string "Not only are the KIMONO GIRLS great\n"
	.string "dancers, they're also skilled at\l"
	.string "POKéMON.$"

DanceTheater_RhydonText:
	.string "RHYDON: Gugooh gugogooh!$"

DanceTheater_CooltrainerMText:
	.string "That man's always with his RHYDON.\p"
	.string "Says he wants a POKéMON that can SURF\n"
	.string "and dance.\p"
	.string "Is he trying to make a synchronized\n"
	.string "swimming POKéMON?$"

DanceTheater_GrannyText:
	.string "The KIMONO GIRLS are so beautiful…\p"
	.string "But they have to go through rigorous\n"
	.string "training.\p"
	.string "And they have to learn to follow\n"
	.string "customs before appearing in public.\p"
	.string "But if you love something, anything is\n"
	.string "possible.$"

DanceTheater_FancyPanelText:
	.string "It's a fancy panel that's decorated\n"
	.string "with flowers.$"
@ END ditto:import_crystal_events
