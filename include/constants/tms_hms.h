#ifndef GUARD_CONSTANTS_TMS_HMS_H
#define GUARD_CONSTANTS_TMS_HMS_H

#define FOREACH_TM(F) \
    F(FOCUS_PUNCH) \
    F(DRAGON_CLAW) \
    F(WATER_PULSE) \
    F(CALM_MIND) \
    F(ROAR) \
    F(TOXIC) \
    F(HAIL) \
    F(BULK_UP) \
    F(BULLET_SEED) \
    F(HIDDEN_POWER) \
    F(SUNNY_DAY) \
    F(TAUNT) \
    F(ICE_BEAM) \
    F(BLIZZARD) \
    F(HYPER_BEAM) \
    F(LIGHT_SCREEN) \
    F(PROTECT) \
    F(RAIN_DANCE) \
    F(GIGA_DRAIN) \
    F(SAFEGUARD) \
    F(FRUSTRATION) \
    F(SOLAR_BEAM) \
    F(IRON_TAIL) \
    F(THUNDERBOLT) \
    F(THUNDER) \
    F(EARTHQUAKE) \
    F(RETURN) \
    F(ROCK_SLIDE) /* Project Ditto: TM28 was Dig, which is now HM11 */ \
    F(PSYCHIC) \
    F(SHADOW_BALL) \
    F(BRICK_BREAK) \
    F(DOUBLE_TEAM) \
    F(REFLECT) \
    F(SHOCK_WAVE) \
    F(FLAMETHROWER) \
    F(SLUDGE_BOMB) \
    F(SANDSTORM) \
    F(FIRE_BLAST) \
    F(ROCK_TOMB) \
    F(AERIAL_ACE) \
    F(TORMENT) \
    F(FACADE) \
    F(SECRET_POWER) \
    F(REST) \
    F(ATTRACT) \
    F(THIEF) \
    F(STEEL_WING) \
    F(SKILL_SWAP) \
    F(SNATCH) \
    F(OVERHEAT)

// Project Ditto: Johto's gym TMs and Headbutt, TM51-TM56. Their items are not contiguous with TM01-TM50 (see items.h).
#define FOREACH_TM_JOHTO(F) \
    F(MUD_SLAP) \
    F(FURY_CUTTER) \
    F(DYNAMIC_PUNCH) \
    F(ICY_WIND) \
    F(DRAGON_BREATH) \
    F(HEADBUTT)

// Project Ditto: TMs added after TM56, one block of item ids from ITEM_TM57.
#define FOREACH_TM_LATE(F) \
    F(NIGHTMARE) \
    F(CURSE) \
    F(ZAP_CANNON) \
    F(SWEET_SCENT) \
    F(DETECT) \
    F(DAZZLING_GLEAM) \
    F(PLAY_ROUGH)

#define FOREACH_HM(F) \
    F(CUT) \
    F(FLY) \
    F(SURF) \
    F(STRENGTH) \
    F(FLASH) \
    F(ROCK_SMASH) \
    F(WATERFALL) \
    F(DIVE) \
    F(WHIRLPOOL) /* Project Ditto: HM09 */ \
    F(ROCK_CLIMB) /* Project Ditto: HM10 */ \
    F(DIG) /* Project Ditto: HM11 */

#define FOREACH_TMHM(F) \
    FOREACH_TM(F) \
    FOREACH_TM_JOHTO(F) \
    FOREACH_TM_LATE(F) \
    FOREACH_HM(F)

#endif
