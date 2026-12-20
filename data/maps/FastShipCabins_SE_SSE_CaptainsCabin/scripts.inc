@ BEGIN ditto:import_crystal_events (generated, do not edit by hand)
@ Crystal's events for FastShipCabins_SE_SSE_CaptainsCabin, translated by tools/ditto/import_crystal_events.py.

FastShipCabins_SE_SSE_CaptainsCabin_MapScripts::
	.byte 0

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

FastShipCabins_SE_SSE_CaptainsCabin_TrainerPokefanmColin::
	trainerbattle_single TRAINER_JOHTO_POKEFANM_COLIN, FastShipCabins_SE_SSE_CaptainsCabin_PokefanmColinSeenText, FastShipCabins_SE_SSE_CaptainsCabin_PokefanmColinBeatenText
	msgbox FastShipCabins_SE_SSE_CaptainsCabin_PokefanmColinAfterBattleText, MSGBOX_AUTOCLOSE
	end

FastShipCabins_SE_SSE_CaptainsCabin_TrainerTwinsMegandpeg1::
	trainerbattle_single TRAINER_JOHTO_TWINS_MEGANDPEG1, FastShipCabins_SE_SSE_CaptainsCabin_TwinsMegandpeg1SeenText, FastShipCabins_SE_SSE_CaptainsCabin_TwinsMegandpeg1BeatenText
	msgbox FastShipCabins_SE_SSE_CaptainsCabin_TwinsMegandpeg1AfterBattleText, MSGBOX_AUTOCLOSE
	end

FastShipCabins_SE_SSE_CaptainsCabin_TrainerTwinsMegandpeg2::
	trainerbattle_single TRAINER_JOHTO_TWINS_MEGANDPEG2, FastShipCabins_SE_SSE_CaptainsCabin_TwinsMegandpeg2SeenText, FastShipCabins_SE_SSE_CaptainsCabin_TwinsMegandpeg2BeatenText
	msgbox FastShipCabins_SE_SSE_CaptainsCabin_TwinsMegandpeg2AfterBattleText, MSGBOX_AUTOCLOSE
	end

FastShipCabins_SE_SSE_CaptainsCabin_TrainerPsychicRodney::
	trainerbattle_single TRAINER_JOHTO_PSYCHIC_T_RODNEY, FastShipCabins_SE_SSE_CaptainsCabin_PsychicRodneySeenText, FastShipCabins_SE_SSE_CaptainsCabin_PsychicRodneyBeatenText
	msgbox FastShipCabins_SE_SSE_CaptainsCabin_PsychicRodneyAfterBattleText, MSGBOX_AUTOCLOSE
	end

FastShipCabins_SE_SSE_CaptainsCabin_TrainerPokefanmJeremy::
	trainerbattle_single TRAINER_JOHTO_POKEFANM_JEREMY, FastShipCabins_SE_SSE_CaptainsCabin_PokefanmJeremySeenText, FastShipCabins_SE_SSE_CaptainsCabin_PokefanmJeremyBeatenText
	msgbox FastShipCabins_SE_SSE_CaptainsCabin_PokefanmJeremyAfterBattleText, MSGBOX_AUTOCLOSE
	end

FastShipCabins_SE_SSE_CaptainsCabin_TrainerPokefanfGeorgia::
	trainerbattle_single TRAINER_JOHTO_POKEFANF_GEORGIA, FastShipCabins_SE_SSE_CaptainsCabin_PokefanfGeorgiaSeenText, FastShipCabins_SE_SSE_CaptainsCabin_PokefanfGeorgiaBeatenText
	msgbox FastShipCabins_SE_SSE_CaptainsCabin_PokefanfGeorgiaAfterBattleText, MSGBOX_AUTOCLOSE
	end

FastShipCabins_SE_SSE_CaptainsCabin_TrainerSupernerdShawn::
	trainerbattle_single TRAINER_JOHTO_SUPER_NERD_SHAWN, FastShipCabins_SE_SSE_CaptainsCabin_SupernerdShawnSeenText, FastShipCabins_SE_SSE_CaptainsCabin_SupernerdShawnBeatenText
	msgbox FastShipCabins_SE_SSE_CaptainsCabin_SupernerdShawnAfterBattleText, MSGBOX_AUTOCLOSE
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

FastShipCabins_SE_SSE_CaptainsCabin_PokefanmColinSeenText:
	.string "Hey, kid! Want to battle with me?$"

FastShipCabins_SE_SSE_CaptainsCabin_PokefanmColinBeatenText:
	.string "You're strong!$"

FastShipCabins_SE_SSE_CaptainsCabin_PokefanmColinAfterBattleText:
	.string "You're traveling all alone?\p"
	.string "Isn't your mom worried?$"

FastShipCabins_SE_SSE_CaptainsCabin_TwinsMegandpeg1SeenText:
	.string "You think I'm a baby? That's not fair!$"

FastShipCabins_SE_SSE_CaptainsCabin_TwinsMegandpeg1BeatenText:
	.string "Oh! We lost!$"

FastShipCabins_SE_SSE_CaptainsCabin_TwinsMegandpeg1AfterBattleText:
	.string "Baby is a rude name to call us girls!$"

FastShipCabins_SE_SSE_CaptainsCabin_TwinsMegandpeg2SeenText:
	.string "I'm not a baby!\p"
	.string "That's not nice to say to a lady!$"

FastShipCabins_SE_SSE_CaptainsCabin_TwinsMegandpeg2BeatenText:
	.string "Oh! We lost!$"

FastShipCabins_SE_SSE_CaptainsCabin_TwinsMegandpeg2AfterBattleText:
	.string "Sometimes, kids are smarter than\n"
	.string "grown-ups!$"

FastShipCabins_SE_SSE_CaptainsCabin_PsychicRodneySeenText:
	.string "Ssh! My brain is picking up radio\n"
	.string "signals!$"

FastShipCabins_SE_SSE_CaptainsCabin_PsychicRodneyBeatenText:
	.string "…I hear something!$"

FastShipCabins_SE_SSE_CaptainsCabin_PsychicRodneyAfterBattleText:
	.string "I get it. You can hear JOHTO's radio on\n"
	.string "the FAST SHIP.$"

FastShipCabins_SE_SSE_CaptainsCabin_PokefanmJeremySeenText:
	.string "What do you think? My POKéMON are\n"
	.string "beautiful, yes?$"

FastShipCabins_SE_SSE_CaptainsCabin_PokefanmJeremyBeatenText:
	.string "Oh, no! My beautiful POKéMON!$"

FastShipCabins_SE_SSE_CaptainsCabin_PokefanmJeremyAfterBattleText:
	.string "I must go to the POKéMON SALON and fix\n"
	.string "them up nice!$"

FastShipCabins_SE_SSE_CaptainsCabin_PokefanfGeorgiaSeenText:
	.string "I'm going to shop at the DEPT.STORE and\n"
	.string "then…$"

FastShipCabins_SE_SSE_CaptainsCabin_PokefanfGeorgiaBeatenText:
	.string "What was I going to do?$"

FastShipCabins_SE_SSE_CaptainsCabin_PokefanfGeorgiaAfterBattleText:
	.string "Oh, yes! I have to get my POKéMON out of\n"
	.string "DAY-CARE!$"

FastShipCabins_SE_SSE_CaptainsCabin_SupernerdShawnSeenText:
	.string "What kinds of POKé BALLS do you have\n"
	.string "with you?$"

FastShipCabins_SE_SSE_CaptainsCabin_SupernerdShawnBeatenText:
	.string "Wait! Stop! Don't! Please!$"

FastShipCabins_SE_SSE_CaptainsCabin_SupernerdShawnAfterBattleText:
	.string "You should use the right BALLS to fit\n"
	.string "the situation.$"
@ END ditto:import_crystal_events
