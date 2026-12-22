#ifndef GUARD_POKEDEX_AREA_REGION_MAP_H
#define GUARD_POKEDEX_AREA_REGION_MAP_H

struct PokedexAreaMapTemplate
{
    u32 bg:2;
    u32 offset:8;
    u32 mode:2;
    u32 unk:20; // never read
};

void LoadPokedexAreaMapGfx(const struct PokedexAreaMapTemplate *template);
bool32 TryShowPokedexAreaMap(void);
// Project Ditto: replaces Hoenn's picture with another region's; `tilemap` is a 32x32 buffer kept by the caller.
void DittoLoadPokedexAreaRegion(const u32 *gfx, const u32 *tilemap, const u16 *pal, u16 *buffer);
void PokedexAreaMapChangeBgY(u32 move);
void FreePokedexAreaMapBgNum(void);

#endif // GUARD_POKEDEX_AREA_REGION_MAP_H
