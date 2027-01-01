/* ov00 0x02204B48-0x022066DC: the collision bit maps of the two screens. .data 0x022141C0, .bss 0x02217614.
 * Compiler flag: -ipa file. One bit a pixel, 1 = nobody can walk there. Each screen has the map's own bits, from files, and the
 * marks: a map of the same size with the boxes of the characters that stand on it. Only fixed characters are drawn into the map itself
 * (Collision_MarkCharacterMain). A box is four numbers: middle x, middle y, half width, half height. */
#include "types.h"
#include "shared/characters.h"
#include "shared/heap.h"
#include "shared/loading.h"
#include "shared/maps.h"
#include "shared/runtime.h"

/* ---- constants ---- */

enum {
    MAX_COLLISION_MAPS = 8,             /* a map; the ROM's maps have the first only */
    MAX_PUSHES = 8,                     /* tries to move a box out of the way, one pixel each */
    NO_MASK = 0xffff                    /* gCharacterMaskIds */
};

/* What stops a character, from its flags CHARACTER_IGNORES_MAP and CHARACTER_IGNORES_OTHERS */
enum {
    STOPPED_BY_MARKS = 0,
    STOPPED_BY_MAP = 1,
    STOPPED_BY_BOTH = 2
};

/* The corners of the box that touch something */
enum {
    HIT_UPPER_LEFT = 1,
    HIT_LOWER_LEFT = 2,
    HIT_UPPER_RIGHT = 4,
    HIT_LOWER_RIGHT = 8
};

/* Which way Collision_PushOut gives way: even numbers sideways, odd ones up and down, and from PUSH_BOTH on the even ones both ways */
enum {
    PUSH_SIDEWAYS = 0,
    PUSH_UP_DOWN = 1,
    PUSH_BOTH = 8
};

/* ---- types ---- */

/* A bit map: a collision file in memory, or the marks. w, h in pixels */
typedef struct {
    u32 w;
    u32 h;
    u8 bits[1];
} CollisionMap;

typedef struct CollisionMarks {
    s32 subSize;            /* bytes */
    s32 mainSize;
    CollisionMap *main;
    CollisionMap *sub;
} CollisionMarks;

/* A map character, only the fields used here; see characters.c */
typedef struct {
    u8 pad0[2];
    s16 x;                  /* 0x02: whole pixels */
    u8 pad4[2];
    s16 y;                  /* 0x06 */
    u8 pad8[8];
    s32 velX;               /* 0x10 */
    s32 velY;               /* 0x14 */
    u8 pad18[6];
    u16 kind;               /* 0x1e */
    u8 pad20[4];
    u32 flags;              /* 0x24: CHARACTER_... */
    u8 pad28;
    u8 layer;               /* 0x29 */
    s16 halfWidth;          /* 0x2a */
    s16 halfHeight;         /* 0x2c */
    u8 pad2e[0x66];
    u16 *anim;              /* 0x94: begins with the shape of the pictures */
    s16 *animFrame;         /* 0x98: begins with the place of the character in the picture (x, y) */
} MapCharacter;

/* ---- the functions of this file ---- */

s32 Collision_PushOut(s32 *box, s32 *lastPlace, MapCharacter *character, s32 dir, u8 isSub, s32 tries);

/* ---- tables and variables ---- */

/* the collision files of each map (up to eight a map; the ROM uses the first only); defined in map_files.c */
extern char *const gMapCollisionFiles[265][8];
/* 0x022141C0 */
char sCollisionPathMain[12] = "/dat/map/";
/* 0x022141CC */
char sCollisionPathSub[20] = "/dat/map/";
/* 0x02217614 */
CollisionMarks sCollisionMarks;
/* 0x02217624 the maps' own bits, by MapCharacter.layer */
CollisionMap *sCollisionMapsSub[8];
/* 0x02217644 the code uses eight here too */
CollisionMap *sCollisionMapsMain[15];

/* ---- functions ---- */

/* 0x02204B48 loads the map's own bits and makes empty marks of the same size */
void Collision_LoadMain(s32 map)
{
    char path[64];
    s32 i;
    char *const *names = gMapCollisionFiles[map];

    for (i = 0; i < MAX_COLLISION_MAPS; i++) {
        const char *name = names[i];
        sCollisionMapsMain[i] = 0;
        if (name != 0) {
            s32 size;
            String_Join(path, sCollisionPathMain, name);
            size = File_LoadCompressed(&sCollisionMapsMain[i], path);
            sCollisionMarks.mainSize = size;
            if (i == 0 && size != 0) {
                CollisionMap *marks = HeapAlloc(size, 16);
                sCollisionMarks.main = marks;
                memset(marks, 0, sCollisionMarks.mainSize);
            }
        }
    }
}

/* 0x02204C34 */
void Collision_LoadSub(s32 map)
{
    char path[64];
    s32 i;
    char *const *names = gMapCollisionFiles[map];

    for (i = 0; i < MAX_COLLISION_MAPS; i++) {
        const char *name = names[i];
        sCollisionMapsSub[i] = 0;
        if (name != 0) {
            s32 size;
            String_Join(path, sCollisionPathSub, name);
            size = File_LoadCompressed(&sCollisionMapsSub[i], path);
            sCollisionMarks.subSize = size;
            if (i == 0 && size != 0) {
                CollisionMap *marks = HeapAlloc(size, 16);
                sCollisionMarks.sub = marks;
                memset(marks, 0, sCollisionMarks.subSize);
            }
        }
    }
}

/* 0x02204D20 moves the box of a walking character out of whatever stands in its way, one pixel a try, or back to lastPlace. A character
 * that moves up or down gives way sideways first and the other way round. dir has no value if the character does not move */
void Collision_StopMain(s32 *box, s32 *lastPlace, void *character)
{
    MapCharacter *walker = character;
    s32 dir;
    s32 tries;

    if (sCollisionMapsMain[walker->layer] == 0) {
        return;
    }
    if (walker->velY != 0) {
        dir = PUSH_SIDEWAYS;
        if (walker->velX != 0) {
            dir = PUSH_BOTH;
        }
    } else if (walker->velX != 0) {
        dir = PUSH_UP_DOWN;
    }
    for (tries = 0; tries < MAX_PUSHES; tries++) {
        if (Collision_PushOut(box, lastPlace, walker, dir, 0, tries) == 0) {
            return;
        }
        dir++;
    }
}

/* 0x02204DBC */
void Collision_StopSub(s32 *box, s32 *lastPlace, void *character)
{
    MapCharacter *walker = character;
    s32 dir;
    s32 tries;

    if (sCollisionMapsSub[walker->layer] == 0) {
        return;
    }
    if (walker->velY != 0) {
        dir = PUSH_SIDEWAYS;
        if (walker->velX != 0) {
            dir = PUSH_BOTH;
        }
    } else if (walker->velX != 0) {
        dir = PUSH_UP_DOWN;
    }
    for (tries = 0; tries < MAX_PUSHES; tries++) {
        if (Collision_PushOut(box, lastPlace, walker, dir, 1, tries) == 0) {
            return;
        }
        dir++;
    }
}

/* 0x02204E58 looks which corners of the box touch something and moves the box one pixel away from it; 0 = nothing more to do. If
 * opposite corners touch, or in the last try, the box goes back to lastPlace */
s32 Collision_PushOut(s32 *box, s32 *lastPlace, MapCharacter *character, s32 dir, u8 isSub, s32 tries)
{
    u32 flags;
    u16 j;
    u8 *mapBits;
    u8 *markBits;
    s32 stoppedBy;
    CollisionMap *map;
    CollisionMap *marks;
    s32 cell;
    u16 w;
    u8 hit;
    s16 left;
    s16 top;
    s16 x0; /* the middle */
    s16 y0;
    s16 right;
    s16 bottom;
    u16 i;
    s32 found;
    s32 isUpDown;
    s32 bit;
    s32 isMoved;

    stoppedBy = STOPPED_BY_BOTH;
    hit = 0;
    map = isSub ? sCollisionMapsSub[character->layer] : sCollisionMapsMain[character->layer];
    flags = character->flags;
    marks = isSub ? sCollisionMarks.sub : sCollisionMarks.main;
    w = map->w;
    markBits = marks->bits;
    left = box[0] - box[2];
    isUpDown = dir & 1;
    mapBits = map->bits;
    top = box[1] - box[3];
    x0 = box[0];
    y0 = box[1];
    if (flags & CHARACTER_IGNORES_MAP) {
        stoppedBy = STOPPED_BY_MARKS;
    } else if (flags & CHARACTER_IGNORES_OTHERS) {
        stoppedBy = STOPPED_BY_MAP;
    }

    if (left < 0 || top < 0 || x0 > w || y0 > map->h) {
        box[0] = lastPlace[0];
        box[1] = lastPlace[1];
        return 0;
    }

    /* left edge, top to bottom */
    cell = top * w + left;
    for (i = left; i < x0; i++) {
        bit = 1 << (i & 7);
        found = 0;
        for (j = top; j < y0; j++) {
            if (stoppedBy == STOPPED_BY_BOTH) {
                if ((mapBits[cell >> 3] & bit) || (markBits[cell >> 3] & bit)) {
                    hit |= HIT_UPPER_LEFT;
                    found = 1;
                    break;
                }
            } else if (stoppedBy == STOPPED_BY_MAP) {
                if (mapBits[cell >> 3] & bit) {
                    hit |= HIT_UPPER_LEFT;
                    found = 1;
                    break;
                }
            } else {
                if (markBits[cell >> 3] & bit) {
                    hit |= HIT_UPPER_LEFT;
                    found = 1;
                    break;
                }
            }
            cell += w;
        }
        if (found) {
            break;
        }
        cell = cell - (y0 - top) * w + 1;
    }

    /* left edge, bottom to top */
    y0 = box[1];
    bottom = box[1] + box[3] - 1;
    cell = bottom * w + left;
    for (i = left; i < x0; i++) {
        bit = 1 << (i & 7);
        found = 0;
        for (j = bottom; j >= y0; j--) {
            if (stoppedBy == STOPPED_BY_BOTH) {
                if ((mapBits[cell >> 3] & bit) || (markBits[cell >> 3] & bit)) {
                    hit |= HIT_LOWER_LEFT;
                    found = 1;
                    break;
                }
            } else if (stoppedBy == STOPPED_BY_MAP) {
                if (mapBits[cell >> 3] & bit) {
                    hit |= HIT_LOWER_LEFT;
                    found = 1;
                    break;
                }
            } else {
                if (markBits[cell >> 3] & bit) {
                    hit |= HIT_LOWER_LEFT;
                    found = 1;
                    break;
                }
            }
            cell -= w;
        }
        if (found) {
            break;
        }
        cell = cell + (bottom + 1 - y0) * w + 1;
    }

    /* right edge, top to bottom */
    top = box[1] - box[3];
    x0 = box[0];
    right = box[0] + box[2] - 1;
    y0 = box[1];
    cell = top * w + right;
    for (i = right; i >= x0; i--) {
        bit = 1 << (i & 7);
        found = 0;
        for (j = top; j < y0; j++) {
            if (stoppedBy == STOPPED_BY_BOTH) {
                if ((mapBits[cell >> 3] & bit) || (markBits[cell >> 3] & bit)) {
                    hit |= HIT_UPPER_RIGHT;
                    found = 1;
                    break;
                }
            } else if (stoppedBy == STOPPED_BY_MAP) {
                if (mapBits[cell >> 3] & bit) {
                    hit |= HIT_UPPER_RIGHT;
                    found = 1;
                    break;
                }
            } else {
                if (markBits[cell >> 3] & bit) {
                    hit |= HIT_UPPER_RIGHT;
                    found = 1;
                    break;
                }
            }
            cell += w;
        }
        if (found) {
            break;
        }
        cell = cell - (y0 - top) * w - 1;
    }

    /* right edge, bottom to top */
    y0 = box[1];
    bottom = box[1] + box[3] - 1;
    cell = bottom * w + right;
    for (i = right; i >= x0; i--) {
        bit = 1 << (i & 7);
        found = 0;
        for (j = bottom; j >= y0; j--) {
            if (stoppedBy == STOPPED_BY_BOTH) {
                if ((mapBits[cell >> 3] & bit) || (markBits[cell >> 3] & bit)) {
                    hit |= HIT_LOWER_RIGHT;
                    found = 1;
                    break;
                }
            } else if (stoppedBy == STOPPED_BY_MAP) {
                if (mapBits[cell >> 3] & bit) {
                    hit |= HIT_LOWER_RIGHT;
                    found = 1;
                    break;
                }
            } else {
                if (markBits[cell >> 3] & bit) {
                    hit |= HIT_LOWER_RIGHT;
                    found = 1;
                    break;
                }
            }
            cell -= w;
        }
        if (found) {
            break;
        }
        cell = cell + (bottom + 1 - y0) * w - 1;
    }

    if (tries == MAX_PUSHES - 1 && hit != 0) {
        box[0] = lastPlace[0];
        box[1] = lastPlace[1];
        return 0;
    }

    switch (hit) {
    case 0:
        return 0;
    case HIT_UPPER_LEFT | HIT_LOWER_LEFT:
        box[0]++;
        return 1;
    case HIT_UPPER_LEFT | HIT_UPPER_RIGHT:
        box[1]++;
        return 1;
    case HIT_UPPER_RIGHT | HIT_LOWER_RIGHT:
        box[0]--;
        return 1;
    case HIT_LOWER_LEFT | HIT_LOWER_RIGHT:
        box[1]--;
        return 1;
    case HIT_LOWER_LEFT | HIT_UPPER_RIGHT:
    case HIT_UPPER_LEFT | HIT_LOWER_RIGHT:
    case HIT_UPPER_LEFT | HIT_LOWER_LEFT | HIT_UPPER_RIGHT | HIT_LOWER_RIGHT:
        box[0] = lastPlace[0];
        box[1] = lastPlace[1];
        return 0;
    }

    isMoved = 0;
    if (hit & HIT_UPPER_LEFT) {
        if (dir >= PUSH_BOTH) {
            if (!isUpDown) {
                box[0]++;
            }
            box[1]++;
        } else if (!isUpDown) {
            box[0]++;
        } else {
            box[1]++;
        }
        isMoved = 1;
    }
    if (hit & HIT_LOWER_LEFT) {
        if (dir >= PUSH_BOTH) {
            if (!isUpDown) {
                box[0]++;
            }
            box[1]--;
        } else if (!isUpDown) {
            box[0]++;
        } else {
            box[1]--;
        }
        isMoved = 1;
    }
    if (hit & HIT_UPPER_RIGHT) {
        if (dir >= PUSH_BOTH) {
            if (!isUpDown) {
                box[0]--;
            }
            box[1]++;
        } else if (!isUpDown) {
            box[0]--;
        } else {
            box[1]++;
        }
        isMoved = 1;
    }
    if (hit & HIT_LOWER_RIGHT) {
        if (dir >= PUSH_BOTH) {
            if (!isUpDown) {
                box[0]--;
            }
            box[1]--;
        } else if (!isUpDown) {
            box[0]--;
        } else {
            box[1]--;
        }
        isMoved = 1;
    }
    return isMoved;
}

/* 0x0220572C */
void Collision_FreeMain(void)
{
    s32 i;

    for (i = 0; i < MAX_COLLISION_MAPS; i++) {
        if (sCollisionMapsMain[i] != 0) {
            HeapFree(sCollisionMapsMain[i]);
            sCollisionMapsMain[i] = 0;
        }
    }
    if (sCollisionMarks.main != 0) {
        HeapFree(sCollisionMarks.main);
        sCollisionMarks.main = 0;
    }
}

/* 0x022057B4 */
void Collision_FreeSub(void)
{
    s32 i;

    for (i = 0; i < MAX_COLLISION_MAPS; i++) {
        if (sCollisionMapsSub[i] != 0) {
            HeapFree(sCollisionMapsSub[i]);
            sCollisionMapsSub[i] = 0;
        }
    }
    if (sCollisionMarks.sub != 0) {
        HeapFree(sCollisionMarks.sub);
        sCollisionMarks.sub = 0;
    }
}

/* 0x0220583C somebody stands there: sets the marks under a box */
void Collision_MarkMain(s32 *box)
{
    s32 y;
    CollisionMap *map;
    s32 x0;
    s32 x1;
    s32 y1;
    s32 y0;
    s32 w;
    u32 h;

    if (sCollisionMarks.main == 0) {
        return;
    }
    map = sCollisionMapsMain[0];
    w = map->w & 0xffff;
    x0 = box[0] - box[2];
    x1 = box[0] + box[2];
    y0 = box[1] - box[3];
    y1 = box[1] + box[3];
    if (x0 < 0) {
        x0 = 0;
    }
    h = map->h;
    if (y0 < 0) {
        y0 = 0;
    }
    if (x1 >= w) {
        x1 = w - 1;
    }
    if (y1 >= h) {
        y1 = (s16)(h - 1);
    }
    for (; x0 < x1; x0++) {
        s32 bit = 1 << (x0 & 7);
        for (y = y0; y < y1; y++) {
            sCollisionMarks.main->bits[(x0 + y * w) >> 3] |= bit;
        }
    }
}

/* 0x0220590C */
void Collision_MarkSub(s32 *box)
{
    s32 y;
    CollisionMap *map;
    s32 x0;
    s32 x1;
    s32 y1;
    s32 y0;
    s32 w;
    u32 h;

    if (sCollisionMarks.sub == 0) {
        return;
    }
    map = sCollisionMapsSub[0];
    w = map->w & 0xffff;
    x0 = box[0] - box[2];
    x1 = box[0] + box[2];
    y0 = box[1] - box[3];
    y1 = box[1] + box[3];
    if (x0 < 0) {
        x0 = 0;
    }
    h = map->h;
    if (y0 < 0) {
        y0 = 0;
    }
    if (x1 >= w) {
        x1 = w - 1;
    }
    if (y1 >= h) {
        y1 = h - 1;
    }
    for (; x0 < x1; x0++) {
        s32 bit = 1 << (x0 & 7);
        for (y = y0; y < y1; y++) {
            sCollisionMarks.sub->bits[(x0 + y * w) >> 3] |= bit;
        }
    }
}

/* 0x022059D4 clears them */
void Collision_UnmarkMain(s32 *box)
{
    s32 y;
    CollisionMap *map;
    s32 x0;
    s32 x1;
    s32 y1;
    s32 y0;
    s32 w;
    u32 h;

    if (sCollisionMarks.main == 0) {
        return;
    }
    map = sCollisionMapsMain[0];
    x0 = box[0] - box[2];
    y0 = box[1] - box[3];
    x1 = box[0] + box[2];
    y1 = box[1] + box[3];
    w = map->w & 0xffff;
    if (x0 < 0) {
        x0 = 0;
    }
    h = map->h;
    if (y0 < 0) {
        y0 = 0;
    }
    if (x1 >= w) {
        x1 = w - 1;
    }
    if (y1 >= h) {
        y1 = h - 1;
    }
    for (; x0 < x1; x0++) {
        s32 bit = 1 << (x0 & 7);
        for (y = y0; y < y1; y++) {
            sCollisionMarks.main->bits[(x0 + y * w) >> 3] &= ~bit;
        }
    }
}

/* 0x02205AA0 */
void Collision_UnmarkSub(s32 *box)
{
    s32 y;
    CollisionMap *map;
    s32 x0;
    s32 x1;
    s32 y1;
    s32 y0;
    s32 w;
    u32 h;

    if (sCollisionMarks.sub == 0) {
        return;
    }
    map = sCollisionMapsSub[0];
    x0 = box[0] - box[2];
    y0 = box[1] - box[3];
    x1 = box[0] + box[2];
    y1 = box[1] + box[3];
    w = map->w & 0xffff;
    if (x0 < 0) {
        x0 = 0;
    }
    h = map->h;
    if (y0 < 0) {
        y0 = 0;
    }
    if (x1 >= w) {
        x1 = w - 1;
    }
    if (y1 >= h) {
        y1 = h - 1;
    }
    for (; x0 < x1; x0++) {
        s32 bit = 1 << (x0 & 7);
        for (y = y0; y < y1; y++) {
            sCollisionMarks.sub->bits[(x0 + y * w) >> 3] &= ~bit;
        }
    }
}

/* 0x02205B6C makes a character part of the map: draws its mask into the bits of its layer, or the box of its picture if it has none */
void Collision_MarkCharacterMain(s32 slot)
{
    MapMask *mask;
    s32 width;
    s32 x;
    s32 column;
    s32 x1;
    CollisionMap *map;
    u8 *bits;
    u32 file;
    s32 y0;
    s32 y;
    s32 y1;
    s32 x0;
    s32 w;
    s32 base;               /* number of the first bit of the row y */
    s32 row;
    MapCharacter *character;
    s32 box[4];

    character = Character_GetMain(slot);
    map = sCollisionMapsMain[character->layer];
    if (map == 0) {
        return;
    }
    file = gCharacterMaskIds[character->kind].file;
    switch (*character->anim) { /* shape: the width of the picture */
    case 0:
        width = 8;
        break;
    case 1:
        width = 16;
        break;
    case 2:
        width = 32;
        break;
    case 3:
        width = 64;
        break;
    case 4:
        width = 16;
        break;
    case 5:
        width = 32;
        break;
    case 6:
        width = 32;
        break;
    case 7:
        width = 64;
        break;
    case 8:
        width = 8;
        break;
    case 9:
        width = 8;
        break;
    case 10:
        width = 16;
        break;
    case 11:
        width = 32;
        break;
    default:
        width = 8;
        break;
    }
    if (file != NO_MASK && (mask = gCharacterMasks[file]) != 0) {
        x0 = character->x - character->animFrame[0];
        y0 = character->y - character->animFrame[1];
        bits = mask->bits;
        x1 = x0 + width;
        y1 = y0 + mask->height;
        w = (u16)map->w;
        if (x0 < 0) {
            x0 = 0;
        }
        if (y0 < 0) {
            y0 = 0;
        }
        if (x1 >= w) {
            x1 = w - 1;
        }
        if ((u32)y1 >= map->h) {
            y1 = map->h - 1;
        }
        row = 0;
        if (y0 < y1) {
            y = y0;
            if (y < y1) { /* tested twice in the ROM */
                base = y * w;
                do {
                    column = 0;
                    for (x = x0; x < x1; x++, column++) {
                        map->bits[(x + base) >> 3] |=
                            (bits[(u32)(row * gCharacterMasks[file]->width + column) >> 3] >> (column & 7)) << (x & 7);
                    }
                    row++;
                    y++;
                    base += w;
                } while (y < y1);
            }
        }
        return;
    }
    character->halfWidth = gCharacterAnims[gCharacterAnimIds[character->kind].file]->frames[0].width >> 1;
    character->halfHeight = gCharacterAnims[gCharacterAnimIds[character->kind].file]->frames[0].height >> 1;
    box[0] = character->x;
    box[1] = character->y - character->halfHeight;
    box[2] = character->halfWidth;
    box[3] = character->halfHeight;
    x0 = box[0] - box[2];
    y0 = box[1] - box[3];
    x1 = box[0] + box[2];
    y1 = box[1] + box[3];
    w = (u16)map->w;
    if (x0 < 0) {
        x0 = 0;
    }
    if (y0 < 0) {
        y0 = 0;
    }
    if (x1 >= w) {
        x1 = w - 1;
    }
    if ((u32)y1 >= map->h) {
        y1 = map->h - 1;
    }
    for (x = x0; x < x1; x++) {
        s32 bit = 1 << (x & 7);
        for (y = y0; y < y1; y++) {
            map->bits[(x + y * w) >> 3] |= bit;
        }
    }
}

/* 0x02205E94 the same, but the ROM takes the number of the mask from gCharacterImageIds here, not from gCharacterMaskIds as the three
 * others do */
void Collision_MarkCharacterSub(s32 slot)
{
    MapMask *mask;
    s32 width;
    s32 x;
    s32 column;
    s32 x1;
    CollisionMap *map;
    u8 *bits;
    u32 file;
    s32 y0;
    s32 y;
    s32 y1;
    s32 x0;
    s32 w;
    s32 base;               /* number of the first bit of the row y */
    s32 row;
    MapCharacter *character;
    s32 box[4];

    character = Character_GetSub(slot);
    map = sCollisionMapsSub[character->layer];
    if (map == 0) {
        return;
    }
    switch (*character->anim) { /* shape: the width of the picture */
    case 0:
        width = 8;
        break;
    case 1:
        width = 16;
        break;
    case 2:
        width = 32;
        break;
    case 3:
        width = 64;
        break;
    case 4:
        width = 16;
        break;
    case 5:
        width = 32;
        break;
    case 6:
        width = 32;
        break;
    case 7:
        width = 64;
        break;
    case 8:
        width = 8;
        break;
    case 9:
        width = 8;
        break;
    case 10:
        width = 16;
        break;
    case 11:
        width = 32;
        break;
    default:
        width = 8;
        break;
    }
    file = gCharacterImageIds[character->kind].file;
    if (file != NO_MASK && (mask = gCharacterMasks[file]) != 0) {
        x0 = character->x - character->animFrame[0];
        y0 = character->y - character->animFrame[1];
        bits = mask->bits;
        x1 = x0 + width;
        y1 = y0 + mask->height;
        w = (u16)map->w;
        if (x0 < 0) {
            x0 = 0;
        }
        if (y0 < 0) {
            y0 = 0;
        }
        if (x1 >= w) {
            x1 = w - 1;
        }
        if ((u32)y1 >= map->h) {
            y1 = map->h - 1;
        }
        row = 0;
        if (y0 < y1) {
            y = y0;
            if (y < y1) { /* tested twice in the ROM */
                base = y * w;
                do {
                    column = 0;
                    for (x = x0; x < x1; x++, column++) {
                        map->bits[(x + base) >> 3] |=
                            (bits[(u32)(row * gCharacterMasks[file]->width + column) >> 3] >> (column & 7)) << (x & 7);
                    }
                    row++;
                    y++;
                    base += w;
                } while (y < y1);
            }
        }
        return;
    }
    character->halfWidth = gCharacterAnims[gCharacterAnimIds[character->kind].file]->frames[0].width >> 1;
    character->halfHeight = gCharacterAnims[gCharacterAnimIds[character->kind].file]->frames[0].height >> 1;
    box[0] = character->x;
    box[1] = character->y - character->halfHeight;
    box[2] = character->halfWidth;
    box[3] = character->halfHeight;
    x0 = box[0] - box[2];
    y0 = box[1] - box[3];
    x1 = box[0] + box[2];
    y1 = box[1] + box[3];
    w = (u16)map->w;
    if (x0 < 0) {
        x0 = 0;
    }
    if (y0 < 0) {
        y0 = 0;
    }
    if (x1 >= w) {
        x1 = w - 1;
    }
    if ((u32)y1 >= map->h) {
        y1 = map->h - 1;
    }
    for (x = x0; x < x1; x++) {
        s32 bit = 1 << (x & 7);
        for (y = y0; y < y1; y++) {
            map->bits[(x + y * w) >> 3] |= bit;
        }
    }
}

/* 0x022061BC takes a character out of the map again */
void Collision_UnmarkCharacterMain(s32 slot)
{
    MapMask *mask;
    s32 x;
    s32 column;
    s32 x1;
    CollisionMap *map;
    u8 *bits;
    u32 file;
    s32 y0;
    s32 y;
    s32 y1;
    s32 x0;
    s32 w;
    s32 base;               /* number of the first bit of the row y */
    s32 row;
    MapCharacter *character;
    s32 box[4];

    character = Character_GetMain(slot);
    map = sCollisionMapsMain[character->layer];
    if (map == 0) {
        return;
    }
    file = gCharacterMaskIds[character->kind].file;
    if (file != NO_MASK && (mask = gCharacterMasks[file]) != 0) {
        x0 = character->x - character->animFrame[0];
        y0 = character->y - character->animFrame[1];
        bits = mask->bits;
        x1 = x0 + mask->width;
        y1 = y0 + mask->height;
        w = (u16)map->w;
        if (x0 < 0) {
            x0 = 0;
        }
        if (y0 < 0) {
            y0 = 0;
        }
        if (x1 >= w) {
            x1 = w - 1;
        }
        if ((u32)y1 >= map->h) {
            y1 = map->h - 1;
        }
        row = 0;
        if (y0 < y1) {
            y = y0;
            if (y < y1) { /* tested twice in the ROM */
                base = y * w;
                do {
                    column = 0;
                    for (x = x0; x < x1; x++, column++) {
                        map->bits[(x + base) >> 3] &=
                            ~((bits[(u32)(row * gCharacterMasks[file]->width + column) >> 3] >> (column & 7)) << (x & 7));
                    }
                    row++;
                    y++;
                    base += w;
                } while (y < y1);
            }
        }
        return;
    }
    character->halfWidth = gCharacterAnims[gCharacterAnimIds[character->kind].file]->frames[0].width >> 1;
    character->halfHeight = gCharacterAnims[gCharacterAnimIds[character->kind].file]->frames[0].height >> 1;
    box[0] = character->x;
    box[1] = character->y - character->halfHeight;
    box[2] = character->halfWidth;
    box[3] = character->halfHeight;
    x0 = box[0] - box[2];
    y0 = box[1] - box[3];
    x1 = box[0] + box[2];
    y1 = box[1] + box[3];
    w = (u16)map->w;
    if (x0 < 0) {
        x0 = 0;
    }
    if (y0 < 0) {
        y0 = 0;
    }
    if (x1 >= w) {
        x1 = w - 1;
    }
    if ((u32)y1 >= map->h) {
        y1 = map->h - 1;
    }
    for (x = x0; x < x1; x++) {
        s32 bit = 1 << (x & 7);
        for (y = y0; y < y1; y++) {
            map->bits[(x + y * w) >> 3] &= ~bit;
        }
    }
}

/* 0x02206448 */
void Collision_UnmarkCharacterSub(s32 slot)
{
    MapMask *mask;
    s32 x;
    s32 column;
    s32 x1;
    CollisionMap *map;
    u8 *bits;
    u32 file;
    s32 y0;
    s32 y;
    s32 y1;
    s32 x0;
    s32 w;
    s32 base;               /* number of the first bit of the row y */
    s32 row;
    MapCharacter *character;
    s32 box[4];

    character = Character_GetSub(slot);
    map = sCollisionMapsSub[character->layer];
    if (map == 0) {
        return;
    }
    file = gCharacterMaskIds[character->kind].file;
    if (file != NO_MASK && (mask = gCharacterMasks[file]) != 0) {
        x0 = character->x - character->animFrame[0];
        y0 = character->y - character->animFrame[1];
        bits = mask->bits;
        x1 = x0 + mask->width;
        y1 = y0 + mask->height;
        w = (u16)map->w;
        if (x0 < 0) {
            x0 = 0;
        }
        if (y0 < 0) {
            y0 = 0;
        }
        if (x1 >= w) {
            x1 = w - 1;
        }
        if ((u32)y1 >= map->h) {
            y1 = map->h - 1;
        }
        row = 0;
        if (y0 < y1) {
            y = y0;
            if (y < y1) { /* tested twice in the ROM */
                base = y * w;
                do {
                    column = 0;
                    for (x = x0; x < x1; x++, column++) {
                        map->bits[(x + base) >> 3] &=
                            ~((bits[(u32)(row * gCharacterMasks[file]->width + column) >> 3] >> (column & 7)) << (x & 7));
                    }
                    row++;
                    y++;
                    base += w;
                } while (y < y1);
            }
        }
        return;
    }
    character->halfWidth = gCharacterAnims[gCharacterAnimIds[character->kind].file]->frames[0].width >> 1;
    character->halfHeight = gCharacterAnims[gCharacterAnimIds[character->kind].file]->frames[0].height >> 1;
    box[0] = character->x;
    box[1] = character->y - character->halfHeight;
    box[2] = character->halfWidth;
    box[3] = character->halfHeight;
    x0 = box[0] - box[2];
    y0 = box[1] - box[3];
    x1 = box[0] + box[2];
    y1 = box[1] + box[3];
    w = (u16)map->w;
    if (x0 < 0) {
        x0 = 0;
    }
    if (y0 < 0) {
        y0 = 0;
    }
    if (x1 >= w) {
        x1 = w - 1;
    }
    if ((u32)y1 >= map->h) {
        y1 = map->h - 1;
    }
    for (x = x0; x < x1; x++) {
        u16 bit = 1 << (x & 7);
        for (y = y0; y < y1; y++) {
            map->bits[(x + y * w) >> 3] &= ~bit;
        }
    }
}
