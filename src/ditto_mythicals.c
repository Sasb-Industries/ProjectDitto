#include "global.h"
#include "event_data.h"
#include "pokemon.h"
#include "string_util.h"

// Project Ditto: the two ticket-free legendary routes (docs/ditto/route.md "Legendaries and mythicals").

// TRUE while the Lati named on the TV is still roaming. Buffers its colour in STR_VAR_1.
u16 DittoBufferRoamingLatiColor(void)
{
    static const u8 sRed[] = _("red");
    static const u8 sBlue[] = _("blue");

    if (!FlagGet(FLAG_LATIOS_OR_LATIAS_ROAMING) || !gSaveBlock1Ptr->roamer.active)
        return FALSE;
    StringCopy(gStringVar1, gSaveBlock1Ptr->roamer.species == SPECIES_LATIOS ? sBlue : sRed);
    return TRUE;
}

// The second Lati. TRUE when the roaming one has been caught and is in the party. The roamer stays
// active until it is caught (src/battle_main.c), so an inactive roamer that was released is a caught one.
// Buffers its species name in STR_VAR_1.
u16 DittoCaughtRoamerLatiInParty(void)
{
    u32 i;
    u16 species = gSaveBlock1Ptr->roamer.species;

    if (!FlagGet(FLAG_LATIOS_OR_LATIAS_ROAMING) || gSaveBlock1Ptr->roamer.active)
        return FALSE;
    for (i = 0; i < PARTY_SIZE; i++)
    {
        if (GetMonData(&gPlayerParty[i], MON_DATA_SPECIES_OR_EGG) == species)
        {
            GetSpeciesName(gStringVar1, species);
            return TRUE;
        }
    }
    return FALSE;
}
