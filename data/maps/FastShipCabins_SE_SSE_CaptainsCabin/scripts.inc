FastShipCabins_SE_SSE_CaptainsCabin_MapScripts::
	.byte 0

@ BEGIN ditto:import_crystal_events (generated, do not edit by hand)
@ Crystal's events for FastShipCabins_SE_SSE_CaptainsCabin, translated by tools/ditto/import_crystal_events.py.

@ Project Ditto placeholder: needs hand script (depends on story state: checkevent; Crystal SSAquaCaptain)
FastShipCabins_SE_SSE_CaptainsCabin_SSAquaCaptain::
	msgbox FastShipCabins_SE_SSE_CaptainsCabin_SSAquaCaptainExhaustingText_Placeholder, MSGBOX_NPC
	end

@ Project Ditto placeholder: needs hand script (gives or checks items: verbosegiveitem; Crystal SSAquaGrandpa)
FastShipCabins_SE_SSE_CaptainsCabin_SSAquaGrandpa::
	msgbox FastShipCabins_SE_SSE_CaptainsCabin_SSAquaCantFindGranddaughterText_Placeholder, MSGBOX_NPC
	end

FastShipCabins_SE_SSE_CaptainsCabin_SSAquaGranddaughterAfter::
	lock
	faceplayer
	msgbox FastShipCabins_SE_SSE_CaptainsCabin_SSAquaGranddaughterHadFunText, MSGBOX_DEFAULT
	release
	end

@ Project Ditto placeholder: needs hand script (Crystal special: special FadeOutToBlack; Crystal SSAquaGranddaughterBefore)
FastShipCabins_SE_SSE_CaptainsCabin_SSAquaGranddaughterBefore::
	msgbox FastShipCabins_SE_SSE_CaptainsCabin_SSAquaGranddaughterCaptainPlayWithMeText_Placeholder, MSGBOX_NPC
	end

@ Project Ditto placeholder: needs hand script (trainer (phase 2); Crystal TrainerPokefanmColin)
FastShipCabins_SE_SSE_CaptainsCabin_TrainerPokefanmColin::
	msgbox FastShipCabins_SE_SSE_CaptainsCabin_PokefanmColinSeenText_Placeholder, MSGBOX_NPC
	end

@ Project Ditto placeholder: needs hand script (trainer (phase 2); Crystal TrainerTwinsMegandpeg1)
FastShipCabins_SE_SSE_CaptainsCabin_TrainerTwinsMegandpeg1::
	msgbox FastShipCabins_SE_SSE_CaptainsCabin_TwinsMegandpeg1SeenText_Placeholder, MSGBOX_NPC
	end

@ Project Ditto placeholder: needs hand script (trainer (phase 2); Crystal TrainerTwinsMegandpeg2)
FastShipCabins_SE_SSE_CaptainsCabin_TrainerTwinsMegandpeg2::
	msgbox FastShipCabins_SE_SSE_CaptainsCabin_TwinsMegandpeg2SeenText_Placeholder, MSGBOX_NPC
	end

@ Project Ditto placeholder: needs hand script (trainer (phase 2); Crystal TrainerPsychicRodney)
FastShipCabins_SE_SSE_CaptainsCabin_TrainerPsychicRodney::
	msgbox FastShipCabins_SE_SSE_CaptainsCabin_PsychicRodneySeenText_Placeholder, MSGBOX_NPC
	end

@ Project Ditto placeholder: needs hand script (trainer (phase 2); Crystal TrainerPokefanmJeremy)
FastShipCabins_SE_SSE_CaptainsCabin_TrainerPokefanmJeremy::
	msgbox FastShipCabins_SE_SSE_CaptainsCabin_PokefanmJeremySeenText_Placeholder, MSGBOX_NPC
	end

@ Project Ditto placeholder: needs hand script (trainer (phase 2); Crystal TrainerPokefanfGeorgia)
FastShipCabins_SE_SSE_CaptainsCabin_TrainerPokefanfGeorgia::
	msgbox FastShipCabins_SE_SSE_CaptainsCabin_PokefanfGeorgiaSeenText_Placeholder, MSGBOX_NPC
	end

@ Project Ditto placeholder: needs hand script (trainer (phase 2); Crystal TrainerSupernerdShawn)
FastShipCabins_SE_SSE_CaptainsCabin_TrainerSupernerdShawn::
	msgbox FastShipCabins_SE_SSE_CaptainsCabin_SupernerdShawnSeenText_Placeholder, MSGBOX_NPC
	end

FastShipCabins_SE_SSE_CaptainsCabin_FastShipCaptainsCabinTrashcan::
	goto DittoJohto_EventScript_TrashCan

FastShipCabins_SE_SSE_CaptainsCabin_SSAquaCaptainExhaustingText_Placeholder:
	.string "Whew! Thanks for coming along.$"

FastShipCabins_SE_SSE_CaptainsCabin_SSAquaCantFindGranddaughterText_Placeholder:
	.string "Oh, hello…$"

FastShipCabins_SE_SSE_CaptainsCabin_SSAquaGranddaughterHadFunText:
	.string "I had lots of fun playing!$"

FastShipCabins_SE_SSE_CaptainsCabin_SSAquaGranddaughterCaptainPlayWithMeText_Placeholder:
	.string "CAPTAIN, play with me, please?$"

FastShipCabins_SE_SSE_CaptainsCabin_PokefanmColinSeenText_Placeholder:
	.string "Hey, kid! Want to battle with me?$"

FastShipCabins_SE_SSE_CaptainsCabin_TwinsMegandpeg1SeenText_Placeholder:
	.string "You think I'm a baby? That's not fair!$"

FastShipCabins_SE_SSE_CaptainsCabin_TwinsMegandpeg2SeenText_Placeholder:
	.string "I'm not a baby!$"

FastShipCabins_SE_SSE_CaptainsCabin_PsychicRodneySeenText_Placeholder:
	.string "Ssh! My brain is picking up radio\n"
	.string "signals!$"

FastShipCabins_SE_SSE_CaptainsCabin_PokefanmJeremySeenText_Placeholder:
	.string "What do you think? My POKéMON are\n"
	.string "beautiful, yes?$"

FastShipCabins_SE_SSE_CaptainsCabin_PokefanfGeorgiaSeenText_Placeholder:
	.string "I'm going to shop at the DEPT.STORE and\n"
	.string "then…$"

FastShipCabins_SE_SSE_CaptainsCabin_SupernerdShawnSeenText_Placeholder:
	.string "What kinds of POKé BALLS do you have\n"
	.string "with you?$"
@ END ditto:import_crystal_events
