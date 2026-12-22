#include "global.h"
#include "event_data.h"
#include "new_game.h"
#include "pokemon.h"
#include "money.h"
#include "random.h"
#include "script_pokemon_util.h"
#include "string_util.h"
#include "constants/characters.h"
#include "constants/flags.h"
#include "constants/vars.h"
#include "constants/moves.h"
#include "constants/species.h"
#include "constants/ditto_johto_story.h"

// Project Ditto, Johto area 6 (Mahogany, Rocket base, Lake of Rage): small engine helpers.

// Crystal's Red Gyarados is always shiny (BATTLETYPE_FORCESHINY). Replaces the enemy lead made by
// setwildbattle with the same species and level, with a personality that makes it shiny. Gender
// and nature come from the personality, so they are re-rolled; nothing else about it changes.
void DittoMakeScriptedWildMonShiny(void)
{
    u16 species = GetMonData(&gEnemyParty[0], MON_DATA_SPECIES);
    u8 level = GetMonData(&gEnemyParty[0], MON_DATA_LEVEL);
    u32 otId = GetTrainerId(gSaveBlock2Ptr->playerTrainerId);
    u16 low = Random();
    u16 high = (otId >> 16) ^ (otId & 0xFFFF) ^ low; // shiny value 0: GET_SHINY_VALUE < SHINY_ODDS
    u32 personality = ((u32)high << 16) | low;

    ZeroEnemyPartyMons();
    CreateMon(&gEnemyParty[0], species, level, USE_RANDOM_IVS, TRUE, personality, OT_ID_PLAYER_ID, 0);
}

// Crystal's Magikarp length (engine/events/magikarp.asm): a number from 190 to 1786 made from the
// Magikarp's IVs and the trainer id by a lookup of ever-coarser steps, so long ones are rare. Here
// it is read as feet*100 + hundredths of a foot, shown as feet and inches.
static u16 CalcMagikarpLength(struct Pokemon *mon)
{
    // Crystal's DVs are 4 bits each; the 5-bit IVs here are folded to 4 bits.
    u8 atk = GetMonData(mon, MON_DATA_ATK_IV) >> 1, def = GetMonData(mon, MON_DATA_DEF_IV) >> 1;
    u8 spd = GetMonData(mon, MON_DATA_SPEED_IV) >> 1, spc = GetMonData(mon, MON_DATA_SPATK_IV) >> 1;
    u32 id = GetMonData(mon, MON_DATA_OT_ID) & 0xFFFF;
    u8 b = ((atk << 4 | def) >> 2 | ((atk << 4 | def) << 6)) & 0xFF;
    u8 c = ((spd << 4 | spc) >> 2 | ((spd << 4 | spc) << 6)) & 0xFF;
    u8 ib = ((id >> 8) >> 1 | (id >> 8) << 7) & 0xFF, ic = ((id & 0xFF) >> 1 | (id & 0xFF) << 7) & 0xFF;
    u16 bc, x, y, z;

    b ^= ib;
    c ^= ic;
    bc = (b << 8) | c;
    if (bc < 10)
        return bc + 190;
    if (b >= 0xFF)
        return c + 1370;
    if (b == 0)        { x = 310;   y = 2;   z = 3;  }
    else if (b == 1)   { x = 710;   y = 4;   z = 4;  }
    else if (b < 10)   { x = 2710;  y = 20;  z = 5;  }
    else if (b < 30)   { x = 7710;  y = 50;  z = 6;  }
    else if (b < 69)   { x = 17710; y = 100; z = 7;  }
    else if (b < 127)  { x = 32710; y = 150; z = 8;  }
    else if (b < 186)  { x = 47710; y = 150; z = 9;  }
    else if (b < 225)  { x = 57710; y = 100; z = 10; }
    else if (b < 244)  { x = 62710; y = 50;  z = 11; }
    else if (b < 252)  { x = 64710; y = 20;  z = 12; }
    else if (b < 254)  { x = 65210; y = 5;   z = 13; }
    else               { x = 65410; y = 2;   z = 14; }
    return z * 100 + (bc > x ? (bc - x) / y : 0);
}

static void BufferMagikarpLength(u8 *dst, u16 length)
{
    u8 *s = dst;
    u32 feet = length / 100;
    u32 inches = (length % 100) * 12 / 100;

    s = ConvertIntToDecimalStringN(s, feet, STR_CONV_MODE_LEFT_ALIGN, 2);
    *s++ = CHAR_SGL_QUOTE_RIGHT;
    s = ConvertIntToDecimalStringN(s, inches, STR_CONV_MODE_LEADING_ZEROS, 2);
    *s++ = CHAR_DBL_QUOTE_RIGHT;
    *s = EOS;
}

// VAR_0x8004: the party slot chosen with ChoosePartyMon (PARTY_NOTHING_CHOSEN if B was pressed).
// Result in VAR_RESULT, as Crystal: 0 not a Magikarp, 1 refused, 2 too short, 3 a new record.
// The record is kept in VAR_JOHTO_MAGIKARP_RECORD (a story var: no save space).
void DittoCheckMagikarpLength(void)
{
    u8 slot = gSpecialVar_0x8004;
    u16 length, *record = GetVarPointer(VAR_JOHTO_MAGIKARP_RECORD);

    if (slot >= PARTY_SIZE)
    {
        gSpecialVar_Result = 1;
        return;
    }
    if (GetMonData(&gPlayerParty[slot], MON_DATA_SPECIES_OR_EGG) != SPECIES_MAGIKARP)
    {
        gSpecialVar_Result = 0;
        return;
    }
    length = CalcMagikarpLength(&gPlayerParty[slot]);
    BufferMagikarpLength(gStringVar1, length);
    if (length > *record)
    {
        *record = length;
        gSpecialVar_Result = 3;
    }
    else
    {
        gSpecialVar_Result = 2;
    }
}

// Buffers the record into gStringVar1 for the sign outside the house.
void DittoBufferMagikarpRecord(void)
{
    BufferMagikarpLength(gStringVar1, VarGet(VAR_JOHTO_MAGIKARP_RECORD));
}

// Crystal's FindPartyMonThatSpecies with MAGIKARP: VAR_RESULT is TRUE if the party holds one.
void DittoPartyHasMagikarp(void)
{
    u8 i;

    gSpecialVar_Result = FALSE;
    for (i = 0; i < gPlayerPartyCount; i++)
    {
        if (GetMonData(&gPlayerParty[i], MON_DATA_SPECIES_OR_EGG) == SPECIES_MAGIKARP)
        {
            gSpecialVar_Result = TRUE;
            return;
        }
    }
}

// Route 43's toll: a player who cannot pay in full loses everything they have (Crystal).
void DittoTakeAllMoney(void)
{
    SetMoney(&gSaveBlock1Ptr->money, 0);
}

// Crystal's BATTLETYPE_TRAP (the Rocket base's floor traps): the wild Pokemon knows only Self-Destruct.
void DittoMakeScriptedWildMonSelfDestruct(void)
{
    u16 move = MOVE_SELF_DESTRUCT;
    u8 pp = 5, zero = 0;
    u8 i;

    SetMonData(&gEnemyParty[0], MON_DATA_MOVE1, &move);
    SetMonData(&gEnemyParty[0], MON_DATA_PP1, &pp);
    for (i = 1; i < MAX_MON_MOVES; i++)
    {
        u16 none = MOVE_NONE;
        SetMonData(&gEnemyParty[0], MON_DATA_MOVE1 + i, &none);
        SetMonData(&gEnemyParty[0], MON_DATA_PP1 + i, &zero);
    }
}
