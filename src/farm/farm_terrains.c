/* arm9 0x020CCEE8-0x020CD0F8, 11 functions: name of a Digimon, comparing two texts, and the terrains and BGM boards of the farms.
 *   .rodata 0x0211C03C-0x0211C044, .data 0x0212CEA0-0x0212D504
 * Where the file ends: 0x020CD0E8 is the last function that uses these tables. The compiler sorts the variables of a file by size
 * (here 0x48 and 0x61c bytes); the 4 bytes at 0x0212D504 behind them start anew, so they belong to the next file. */
#include "types.h"
#include "shared/farm.h"
#include "shared/save.h"
#include "shared/text.h"

/* ---- constants ---- */

/* Text_Compare: place in the alphabet for a text that has ended, behind all letters */
enum {
    ORDER_END = 0xffff
};

/* ---- types ---- */

/* A terrain of the farms, 0x5c bytes. Places are in pixels on the map. */
typedef struct Terrain {
    s16 picture;            /* 0x00: sprite of the terrain board */
    s16 map;                /* 0x02: number of the map */
    s16 maxMembers;         /* 0x04: how many Digimon a farm with it can hold */
    s16 memberPos[8][2];    /* 0x06: x, y */
    s16 maxGoods;           /* 0x26 */
    s16 goodsPos[8][2];     /* 0x28: x, y */
    s16 eventPos[2];        /* 0x48: x, y; where an event without goods is played */
    s16 exp[8];             /* 0x4c: by FAMILY_... */
} Terrain;

/* ---- tables ---- */

/* 0x0211C03C name of a Digimon that does not exist */
static const u16 sNoDigimonName[4] = { 0x6c, LETTER_STAR, 0x1a, LETTER_END };

/* 0x0212CEA0 per BGM board: what it adds to the growth rates by FAMILY_..., in percent. 0 = no board */
static s8 sBgmBoardBonuses[BGM_BOARD_COUNT][8] = {
    { 0, 0, 0, 0, 0, 0, 0, 0 },
    { 30, -30, 0, 0, 0, -10, 10, 0 },
    { -30, 30, 0, 0, 0, 10, -10, 0 },
    { 10, -10, 30, -30, 0, 0, 0, 0 },
    { -10, 10, -30, 30, 0, 0, 0, 0 },
    { 0, 0, 10, -10, 30, 0, 0, -30 },
    { 0, 0, 0, 0, -10, 30, -30, 10 },
    { 0, 0, 0, 0, 10, -30, 30, -10 },
    { 0, 0, -10, 10, -30, 0, 0, 30 },
};

/* 0x0212CEE8 the terrains: 0 of a new farm, 1 to 16 of the terrain boards. The first line of each has the numbers up to memberPos,
 * the second one the rest */
static Terrain sTerrains[TERRAIN_COUNT] = {
    { 423, 53, 4, 152, 140, 56, 72, 152, 40, 200, 84, 0, 0, 0, 0, 0, 0, 0, 0,
      2, 144, 120, 104, 84, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 120, 148, 10, 10, 10, 10, 10, 10, 10, 10 },
    { 424, 54, 8, 224, 224, 240, 296, 340, 216, 136, 272, 304, 328, 160, 128, 224, 156, 336, 136,
      8, 160, 256, 288, 288, 400, 248, 176, 328, 368, 328, 160, 112, 272, 152, 384, 96, 264, 308, 100, 0, 40, 0, 60, 0, 20, 0 },
    { 425, 55, 8, 224, 224, 240, 296, 340, 216, 136, 272, 304, 328, 160, 128, 224, 156, 336, 136,
      8, 160, 256, 288, 288, 400, 248, 176, 328, 368, 328, 160, 112, 272, 152, 384, 96, 264, 308, 60, 0, 100, 0, 20, 0, 40, 0 },
    { 426, 56, 8, 224, 224, 240, 296, 340, 216, 136, 272, 304, 328, 160, 128, 224, 156, 336, 136,
      8, 160, 256, 288, 288, 400, 248, 176, 328, 368, 328, 160, 112, 272, 152, 384, 96, 264, 308, 20, 0, 60, 0, 40, 0, 100, 0 },
    { 427, 57, 8, 224, 224, 240, 296, 340, 216, 136, 272, 304, 328, 160, 128, 224, 156, 336, 136,
      8, 160, 256, 288, 288, 400, 248, 176, 328, 368, 328, 160, 112, 272, 152, 384, 96, 264, 308, 40, 0, 20, 0, 100, 0, 60, 0 },
    { 428, 58, 8, 224, 224, 240, 296, 340, 216, 136, 272, 304, 328, 160, 128, 224, 156, 336, 136,
      8, 160, 256, 288, 288, 400, 248, 176, 328, 368, 328, 160, 112, 272, 152, 384, 96, 264, 308, 0, 40, 0, 20, 0, 60, 0, 100 },
    { 429, 59, 8, 224, 224, 240, 296, 340, 216, 136, 272, 304, 328, 160, 128, 224, 156, 336, 136,
      8, 160, 256, 288, 288, 400, 248, 176, 328, 368, 328, 160, 112, 272, 152, 384, 96, 264, 308, 0, 20, 0, 60, 0, 100, 0, 40 },
    { 430, 60, 8, 224, 224, 240, 296, 340, 216, 136, 272, 304, 328, 160, 128, 224, 156, 336, 136,
      8, 160, 256, 288, 288, 400, 248, 176, 328, 368, 328, 160, 112, 272, 152, 384, 96, 264, 308, 0, 60, 0, 100, 0, 40, 0, 20 },
    { 431, 61, 8, 224, 224, 240, 296, 340, 216, 136, 272, 304, 328, 160, 128, 224, 156, 336, 136,
      8, 160, 256, 288, 288, 400, 248, 176, 328, 368, 328, 160, 112, 272, 152, 384, 96, 264, 308, 0, 100, 0, 40, 0, 20, 0, 60 },
    { 432, 62, 8, 224, 224, 240, 296, 340, 216, 136, 272, 304, 328, 160, 128, 224, 156, 336, 136,
      8, 160, 256, 288, 288, 400, 248, 176, 328, 368, 328, 160, 112, 272, 152, 384, 96, 264, 308, 160, 0, 40, 0, 160, 0, 40, 0 },
    { 433, 63, 8, 224, 224, 240, 296, 340, 216, 136, 272, 304, 328, 160, 128, 224, 156, 336, 136,
      8, 160, 256, 288, 288, 400, 248, 176, 328, 368, 328, 160, 112, 272, 152, 384, 96, 264, 308, 40, 0, 40, 0, 160, 0, 160, 0 },
    { 434, 64, 8, 224, 224, 240, 296, 340, 216, 136, 272, 304, 328, 160, 128, 224, 156, 336, 136,
      8, 160, 256, 288, 288, 400, 248, 176, 328, 368, 328, 160, 112, 272, 152, 384, 96, 264, 308, 40, 0, 160, 0, 40, 0, 160, 0 },
    { 435, 65, 8, 224, 224, 240, 296, 340, 216, 136, 272, 304, 328, 160, 128, 224, 156, 336, 136,
      8, 160, 256, 288, 288, 400, 248, 176, 328, 368, 328, 160, 112, 272, 152, 384, 96, 264, 308, 160, 0, 160, 0, 40, 0, 40, 0 },
    { 436, 66, 8, 224, 224, 240, 296, 340, 216, 136, 272, 304, 328, 160, 128, 224, 156, 336, 136,
      8, 160, 256, 288, 288, 400, 248, 176, 328, 368, 328, 160, 112, 272, 152, 384, 96, 264, 308, 0, 160, 0, 40, 0, 40, 0, 160 },
    { 437, 67, 8, 224, 224, 240, 296, 340, 216, 136, 272, 304, 328, 160, 128, 224, 156, 336, 136,
      8, 160, 256, 288, 288, 400, 248, 176, 328, 368, 328, 160, 112, 272, 152, 384, 96, 264, 308, 0, 40, 0, 40, 0, 160, 0, 160 },
    { 438, 68, 8, 224, 224, 240, 296, 340, 216, 136, 272, 304, 328, 160, 128, 224, 156, 336, 136,
      8, 160, 256, 288, 288, 400, 248, 176, 328, 368, 328, 160, 112, 272, 152, 384, 96, 264, 308, 0, 40, 0, 160, 0, 160, 0, 40 },
    { 439, 69, 8, 224, 224, 240, 296, 340, 216, 136, 272, 304, 328, 160, 128, 224, 156, 336, 136,
      8, 160, 256, 288, 288, 400, 248, 176, 328, 368, 328, 160, 112, 272, 152, 384, 96, 264, 308, 0, 160, 0, 160, 0, 40, 0, 40 },
};

/* ---- functions ---- */

/* 0x020CCEE8 name of a Digimon, for NULL the text for "no Digimon" */
u16 *Digimon_GetNameOrNone(void *digimon)
{
    if (digimon == NULL) {
        return (u16 *)sNoDigimonName;
    }
    return Digimon_GetName(digimon);
}

/* 0x020CCF04 order of two texts by the place of their letters in the alphabet: -1, 0, 1 */
s32 Text_Compare(void *first, void *second)
{
    u16 *a = first;
    u16 *b = second;
    s32 i;

    for (i = 0; a[i] != LETTER_END; i++) {
        u16 orderA;
        u16 orderB;

        if (a[i] == LETTER_END) {
            orderA = ORDER_END;
        } else {
            orderA = gLetterOrder[a[i]];
        }
        if (b[i] == LETTER_END) {
            orderB = ORDER_END;
        } else {
            orderB = gLetterOrder[b[i]];
        }
        if (orderA == ORDER_END && orderB == ORDER_END) {
            return 0;
        }
        if (orderA > orderB || orderB == ORDER_END) {
            return 1;
        }
        if (orderA < orderB) {
            break;
        }
    }
    return -(b[i] != LETTER_END);
}

/* 0x020CCFBC sprite of a terrain board */
s16 Terrain_GetPicture(s32 terrain)
{
    return sTerrains[terrain].picture;
}

/* 0x020CCFD4 number of the map that shows a farm with this terrain */
s16 Terrain_GetMap(s32 terrain)
{
    return sTerrains[terrain].map;
}

/* 0x020CCFEC how many Digimon a farm with this terrain can hold */
s16 Terrain_GetMaxMembers(s32 terrain)
{
    return sTerrains[terrain].maxMembers;
}

/* 0x020CD004 where a Digimon of the farm stands: writes x and y */
s32 Terrain_GetMemberPos(s32 terrain, s32 place, s16 *pos)
{
    pos[0] = sTerrains[terrain].memberPos[place][0];
    pos[1] = sTerrains[terrain].memberPos[place][1];
    return 1;
}

/* 0x020CD044 how many places for goods the terrain has */
s16 Terrain_GetMaxGoods(s32 terrain)
{
    return sTerrains[terrain].maxGoods;
}

/* 0x020CD05C where a piece of goods stands: writes x and y */
s32 Terrain_GetGoodsPos(s32 terrain, s32 place, s16 *pos)
{
    pos[0] = sTerrains[terrain].goodsPos[place][0];
    pos[1] = sTerrains[terrain].goodsPos[place][1];
    return 1;
}

/* 0x020CD09C where an event of the farm is played that has no goods: writes x and y */
s32 Terrain_GetEventPos(s32 terrain, void *pos)
{
    s16 *out = pos;

    out[0] = sTerrains[terrain].eventPos[0];
    out[1] = sTerrains[terrain].eventPos[1];
    return 1;
}

/* 0x020CD0CC experience of one FAMILY_... that the terrain gives */
s32 Terrain_GetExp(s32 terrain, s32 family)
{
    return sTerrains[terrain].exp[family];
}

/* 0x020CD0E8 what a BGM board adds to the growth rates: eight numbers in percent by FAMILY_... */
void *BgmBoard_GetBonuses(s32 board)
{
    return sBgmBoardBonuses[board];
}
