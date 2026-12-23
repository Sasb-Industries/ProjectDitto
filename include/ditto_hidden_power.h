#ifndef GUARD_DITTO_HIDDEN_POWER_H
#define GUARD_DITTO_HIDDEN_POWER_H

// Project Ditto: HIDDEN POWER's type from a Pokémon's IVs, shared by the damage calculation,
// the summary screen and the battle move box.
static inline u8 DittoHiddenPowerType(u32 hp, u32 atk, u32 def, u32 speed, u32 spAtk, u32 spDef)
{
    u32 typeBits = (hp & 1) | ((atk & 1) << 1) | ((def & 1) << 2)
                 | ((speed & 1) << 3) | ((spAtk & 1) << 4) | ((spDef & 1) << 5);
    // Subtracting 4 excludes Normal, ??? and Fairy (as in Gen 6); + 1 skips past Normal
    u32 type = ((NUMBER_OF_MON_TYPES - 4) * typeBits) / 63 + 1;

    if (type >= TYPE_MYSTERY)
        type++;
    return type;
}

static inline u8 DittoMonHiddenPowerType(struct Pokemon *mon)
{
    return DittoHiddenPowerType(GetMonData(mon, MON_DATA_HP_IV), GetMonData(mon, MON_DATA_ATK_IV),
                                GetMonData(mon, MON_DATA_DEF_IV), GetMonData(mon, MON_DATA_SPEED_IV),
                                GetMonData(mon, MON_DATA_SPATK_IV), GetMonData(mon, MON_DATA_SPDEF_IV));
}

#endif // GUARD_DITTO_HIDDEN_POWER_H
