ViridianCity_MapScripts::
	.byte 0

@ Project Ditto placeholder: blocks the gym door until the eighth Johto badge.
@ The object's hide flag is FLAG_BADGE_JOHTO_8_GET, so it disappears once that badge is set.
@ He stands on (36, 11), the only tile from which the door at (36, 10) can be entered.
ViridianCity_EventScript_GymDoorGuard::
	msgbox ViridianCity_Text_GymClosed, MSGBOX_NPC
	end

ViridianCity_Text_GymClosed:
	.string "The VIRIDIAN GYM is closed.\p"
	.string "Its LEADER has been away for a\n"
	.string "long time. Nobody knows where he\l"
	.string "went or when he'll be back.$"

@ Project Ditto placeholder: a gallery of ported FireRed sprites (tools/ditto/test/tests/kanto_sprites.lua).
@ The FireRed object importer replaces these with FireRed's own objects.
@ Project Ditto placeholder: gallery sprite.
ViridianCity_EventScript_GalleryFatMan::
	msgbox ViridianCity_Text_GalleryFatMan, MSGBOX_NPC
	end

ViridianCity_Text_GalleryFatMan:
	.string "Those POKé BALLS at your waist!\n"
	.string "You have POKéMON!$"

@ Project Ditto placeholder: gallery sprite.
ViridianCity_EventScript_GalleryTutorialMan::
	msgbox ViridianCity_Text_GalleryTutorialMan, MSGBOX_NPC
	end

ViridianCity_Text_GalleryTutorialMan:
	.string "Ahh, I've had my coffee now and\n"
	.string "I feel great!$"

@ Project Ditto placeholder: gallery sprite.
ViridianCity_EventScript_GalleryWoman::
	msgbox ViridianCity_Text_GalleryWoman, MSGBOX_NPC
	end

ViridianCity_Text_GalleryWoman:
	.string "Oh, Grandpa! Don't be so mean!$"

@ Project Ditto placeholder: gallery sprite.
ViridianCity_EventScript_GalleryYoungster::
	msgbox ViridianCity_Text_GalleryYoungster, MSGBOX_NPC
	end

ViridianCity_Text_GalleryYoungster:
	.string "Those POKé BALLS at your waist!$"

@ Project Ditto placeholder: gallery sprite.
ViridianCity_EventScript_GalleryBoy::
	msgbox ViridianCity_Text_GalleryBoy, MSGBOX_NPC
	end

ViridianCity_Text_GalleryBoy:
	.string "You want to know about the two\n"
	.string "kinds of caterpillar POKéMON?$"

@ Project Ditto placeholder: gallery sprite.
ViridianCity_EventScript_GalleryItemBall::
	msgbox ViridianCity_Text_GalleryItemBall, MSGBOX_NPC
	end

ViridianCity_Text_GalleryItemBall:
	.string "An EMERALD item ball.$"

@ Project Ditto placeholder: gallery sprite.
ViridianCity_EventScript_GalleryRocket::
	msgbox ViridianCity_Text_GalleryRocket, MSGBOX_NPC
	end

ViridianCity_Text_GalleryRocket:
	.string "TEAM ROCKET is watching you.$"

@ Project Ditto placeholder: gallery sprite.
ViridianCity_EventScript_GalleryGiovanni::
	msgbox ViridianCity_Text_GalleryGiovanni, MSGBOX_NPC
	end

ViridianCity_Text_GalleryGiovanni:
	.string "GIOVANNI: ...$"

@ Project Ditto placeholder: gallery sprite.
ViridianCity_EventScript_GalleryBlue::
	msgbox ViridianCity_Text_GalleryBlue, MSGBOX_NPC
	end

ViridianCity_Text_GalleryBlue:
	.string "BLUE: Smell you later!$"

