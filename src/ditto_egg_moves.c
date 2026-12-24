// Project Ditto: the egg-move teacher in Fallarbor Town (Emerald Legacy has one in Artisan Cave).
// She uses the Move Relearner's menu: while gDittoEggMoveTeacher is set, the relearner lists a
// Pokemon's egg moves instead of its level-up moves. Script: data/scripts/ditto_legacy_extras.inc.
#include "global.h"
#include "ditto_egg_moves.h"
#include "pokedex_data.h"
#include "pokemon.h"
#include "constants/daycare.h"
#include "constants/moves.h"

extern const struct Evolution gEvolutionTable[][EVOS_PER_MON];

EWRAM_DATA bool8 gDittoEggMoveTeacher = FALSE;

void DittoEggMoveTeacherOn(void)
{
    gDittoEggMoveTeacher = TRUE;
}

void DittoEggMoveTeacherOff(void)
{
    gDittoEggMoveTeacher = FALSE;
}

static u16 GetPreEvolution(u16 species)
{
    u32 i, j;

    for (i = 1; i < NUM_SPECIES; i++)
    {
        for (j = 0; j < EVOS_PER_MON; j++)
        {
            if (gEvolutionTable[i][j].method && gEvolutionTable[i][j].targetSpecies == species)
                return i;
        }
    }
    return SPECIES_NONE;
}

// The egg moves of the whole line below it that `mon` does not know. `moves` has room for a
// level-up list, which is longer than any egg-move row. Returns how many.
u8 DittoGetTeachableEggMoves(struct Pokemon *mon, u16 *moves)
{
    u16 row[EGG_MOVES_ARRAY_COUNT];
    u16 species = GetMonData(mon, MON_DATA_SPECIES_OR_EGG, 0);
    u32 i, j, step, count, num = 0;

    if (species == SPECIES_NONE || species == SPECIES_EGG)
        return 0;

    for (step = 0; step < 3 && species != SPECIES_NONE; step++, species = GetPreEvolution(species))
    {
        count = DittoGetEggMoves(species, row, ARRAY_COUNT(row));
        for (i = 0; i < count && num < MAX_LEVEL_UP_MOVES; i++)
        {
            for (j = 0; j < MAX_MON_MOVES && GetMonData(mon, MON_DATA_MOVE1 + j, 0) != row[i]; j++)
                ;
            if (j != MAX_MON_MOVES)
                continue;
            for (j = 0; j < num && moves[j] != row[i]; j++)
                ;
            if (j == num)
                moves[num++] = row[i];
        }
    }
    return num;
}
