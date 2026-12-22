#include "global.h"
#include "safari_zone.h"
#include "constants/maps.h"
#include "constants/species.h"
#include "ditto_safari.h"

// Project Ditto: Kanto's Safari Zone (Fuchsia), with FireRed's rules on Emerald's Safari engine:
// 30 SAFARI BALLS, 600 steps, and BAIT and ROCK in place of the POKeBLOCK case and GO NEAR.
// Hoenn's Safari Zone is untouched; every branch asks IsDittoKantoSafari first.

#define KANTO_SAFARI_STEPS 600

// Emerald's species data zeroes safariZoneFleeRate (its Safari Zone does not use it), so
// FireRed's values for every species in Kanto's Safari Zone tables are here.
static const struct { u16 species; u8 fleeRate; } sFleeRates[] =
{
    {SPECIES_NIDORAN_M, 50}, {SPECIES_NIDORAN_F, 50}, {SPECIES_NIDORINA, 75}, {SPECIES_NIDORINO, 75},
    {SPECIES_DRAGONAIR, 125}, {SPECIES_DRATINI, 100}, {SPECIES_EXEGGCUTE, 75}, {SPECIES_PARAS, 50},
    {SPECIES_PARASECT, 75}, {SPECIES_RHYHORN, 75}, {SPECIES_CHANSEY, 125}, {SPECIES_SCYTHER, 125},
    {SPECIES_PINSIR, 125}, {SPECIES_KANGASKHAN, 125}, {SPECIES_TAUROS, 125}, {SPECIES_VENONAT, 50},
    {SPECIES_VENOMOTH, 75}, {SPECIES_DODUO, 50}, {SPECIES_GOLDEEN, 50}, {SPECIES_SEAKING, 75},
    {SPECIES_MAGIKARP, 25}, {SPECIES_PSYDUCK, 50}, {SPECIES_SLOWPOKE, 50}, {SPECIES_POLIWAG, 50},
};

bool32 IsDittoKantoSafari(void)
{
    return gSaveBlock1Ptr->location.mapGroup == MAP_GROUP(MAP_SAFARI_ZONE_CENTER)
        && gSaveBlock1Ptr->location.mapNum >= MAP_NUM(MAP_SAFARI_ZONE_CENTER)
        && gSaveBlock1Ptr->location.mapNum <= MAP_NUM(MAP_SAFARI_ZONE_SECRET_HOUSE);
}

// special
u16 IsKantoSafariSpecial(void)
{
    return IsDittoKantoSafari();
}

// special
void EnterKantoSafariMode(void)
{
    EnterSafariMode();
    SetSafariZoneSteps(KANTO_SAFARI_STEPS);
}

u8 DittoSafariFleeRate(u16 species)
{
    u32 i;

    for (i = 0; i < ARRAY_COUNT(sFleeRates); i++)
    {
        if (sFleeRates[i].species == species)
            return sFleeRates[i].fleeRate;
    }
    return 0;
}
