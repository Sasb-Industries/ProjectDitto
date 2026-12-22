PacifidlogTown_House5_MapScripts::
	.byte 0

PacifidlogTown_House5_EventScript_MirageIslandWatcher::
	lock
	faceplayer
	specialvar VAR_RESULT, IsMirageIslandPresent
	goto_if_eq VAR_RESULT, TRUE, PacifidlogTown_House5_EventScript_MirageIslandPresent
	msgbox PacifidlogTown_House5_Text_CantSeeMirageIslandToday, MSGBOX_DEFAULT
	@ Project Ditto: where the sightings that are still to be seen happen.
	call_if_unset FLAG_DITTO_MEW_SEEN_KANTO, PacifidlogTown_House5_EventScript_RumorKanto
	call_if_unset FLAG_DITTO_MEW_SEEN_JOHTO, PacifidlogTown_House5_EventScript_RumorJohto
	call_if_unset FLAG_DITTO_MEW_SEEN_HOENN, PacifidlogTown_House5_EventScript_RumorHoenn
	goto_if_unset FLAG_DITTO_MEW_SEEN_KANTO, PacifidlogTown_House5_EventScript_WatcherEnd
	goto_if_unset FLAG_DITTO_MEW_SEEN_JOHTO, PacifidlogTown_House5_EventScript_WatcherEnd
	goto_if_unset FLAG_DITTO_MEW_SEEN_HOENN, PacifidlogTown_House5_EventScript_WatcherEnd
	msgbox PacifidlogTown_House5_Text_ShowItTheMoon, MSGBOX_DEFAULT
PacifidlogTown_House5_EventScript_WatcherEnd::
	release
	end

PacifidlogTown_House5_EventScript_RumorKanto::
	msgbox PacifidlogTown_House5_Text_RumorKanto, MSGBOX_DEFAULT
	return

PacifidlogTown_House5_EventScript_RumorJohto::
	msgbox PacifidlogTown_House5_Text_RumorJohto, MSGBOX_DEFAULT
	return

PacifidlogTown_House5_EventScript_RumorHoenn::
	msgbox PacifidlogTown_House5_Text_RumorHoenn, MSGBOX_DEFAULT
	return

PacifidlogTown_House5_EventScript_MirageIslandPresent::
	msgbox PacifidlogTown_House5_Text_CanSeeMirageIslandToday, MSGBOX_DEFAULT
	release
	end

PacifidlogTown_House5_EventScript_Gentleman::
	msgbox PacifidlogTown_House5_Text_MirageIslandAppearDependingOnWeather, MSGBOX_NPC
	end

PacifidlogTown_House5_Text_CantSeeMirageIslandToday:
	.string "I can't see MIRAGE ISLAND today…$"

PacifidlogTown_House5_Text_CanSeeMirageIslandToday:
	.string "Oh! Oh my!\n"
	.string "I can see MIRAGE ISLAND today!$"

PacifidlogTown_House5_Text_MirageIslandAppearDependingOnWeather:
	.string "MIRAGE ISLAND…\p"
	.string "It must become visible and invisible\n"
	.string "depending on the weather conditions\l"
	.string "that make mirages appear.\p"
	.string "Or is it really appearing and\n"
	.string "disappearing?$"


@ Project Ditto: NEW LINE for Sasha's review (the four texts below)
PacifidlogTown_House5_Text_RumorKanto:
	.string "They say something small and pink\n"
	.string "was seen by an old truck in the\l"
	.string "harbor at VERMILION.$"

PacifidlogTown_House5_Text_RumorJohto:
	.string "I heard tell of a strange shape\n"
	.string "flitting about the LAKE OF RAGE.$"

PacifidlogTown_House5_Text_RumorHoenn:
	.string "Folks on MT. PYRE speak of an odd\n"
	.string "little visitor near the summit.$"

PacifidlogTown_House5_Text_ShowItTheMoon:
	.string "You've seen it in all three lands?\p"
	.string "Then try this. At night, let\n"
	.string "MOONLIGHT fall on the pale stone\l"
	.string "out on ROUTE 130's waters.$"
