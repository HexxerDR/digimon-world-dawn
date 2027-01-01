/* ov00 0x02203EE8-0x02204B48: what happens where a character walks: the areas of the map, which start scripts, the kinds of ground with
 * the effects of its steps, and the random battles. .data 0x022141A8, .bss 0x02217344.
 * Compiler flag: -str noreuse */
#include "types.h"
#include "shared/battle.h"
#include "shared/characters.h"
#include "shared/common.h"
#include "shared/engine.h"
#include "shared/farm.h"
#include "shared/heap.h"
#include "shared/loading.h"
#include "shared/maps.h"
#include "shared/quest.h"
#include "shared/runtime.h"
#include "shared/save.h"
#include "shared/save_block.h"
#include "shared/save_data.h"
#include "shared/script.h"

/* ---- constants ---- */

enum {
    GROUND_KINDS = 16,
    NO_STEP_EFFECT = 0xffff,            /* sStepEffectKindsMain, sStepEffectKindsSub */
    NO_ENCOUNTER_TABLE = 0xffff,
    AREA_NOT_USED = -1,                 /* MapArea.x0 */
    ALL_SIDES = 0xf,                    /* MapArea.sides */
    STEP_EFFECT_ORDER = 96,             /* MapSprite.order */
    STEP_EFFECT_TIME = 8,               /* frames of walking between two effects */
    ENCOUNTER_STEPS = 100,              /* so many steps have the same gain */
    ENCOUNTER_SUM_FOR_BATTLE = 50000
};

/* MapAnimFile.stepEffect */
enum {
    STEP_EFFECT_FIRST = 0,
    STEP_EFFECT_SECOND = 1,
    STEP_EFFECT_NONE = 2
};

/* Halfwords of an encounter table in front of its enemies */
enum {
    ENCOUNTER_MIN_GAIN = 1,
    ENCOUNTER_MAX_GAIN = 2
};

/* ---- types ---- */

/* The ground of a map: its kind for each place of 8 x 8 pixels */
typedef struct MapGround {
    u32 w;
    u32 h;
    u8 kinds[1];
} MapGround;

/* The task of the scripts; script_commands.c has the halfword as text[16] */
typedef struct ScriptTask {
    u8 pad0[0x5a];
    u16 enemyCount;
} ScriptTask;

/* The part of a map character that is used here; characters.c has the whole record */
typedef struct MapCharacter {
    Split32 x;              /* 0x00 */
    Split32 y;              /* 0x04 */
    Split32 lastX;          /* 0x08 */
    Split32 lastY;          /* 0x0c */
    u8 pad10[0x14];
    u32 flags;              /* 0x24: CHARACTER_... */
    u8 pad28[0x52];
    s16 pose;               /* 0x7a: POSE_... */
    u8 pad7C[0x12];
    s16 stepTime;           /* 0x8e: frames of walking since the last effect */
    u8 pad90[4];
    MapAnimFile *anim;      /* 0x94 */
    u8 pad98[8];
    u8 sides;               /* 0xa0: SIDE_..., where it looks */
} MapCharacter;

/* The same of a map sprite, map_sprites.c */
typedef struct MapSprite {
    u8 pad0[0x32];
    s16 pose;               /* 0x32 */
    u8 pad34[6];
    s16 order;              /* 0x3a */
} MapSprite;

/* ---- the functions of this file ---- */

void Encounter_CountStep(u32 ground);

/* ---- tables and variables ---- */

/* One file name a map; defined in map_files.c */
extern char *gMapGroundFiles[265];

/* .data 0x022141A8 and 0x022141B4: the string literals of Areas_LoadMain and Areas_LoadSub */

/* .bss 0x02217344. Character_UpdateAreasMain is called by the task that draws the characters into the OBJ memory of the main screen
 * (0x02062C6C), Character_UpdateAreasSub by the one of the sub screen. The six small ones have a start value: the ROM reaches them
 * through one literal, the start of the section, and they stand first, sorted by size (their order inside one size fits the ROM, it is
 * not proven to be the original's). The arrays have none: a literal each, last defined = first in memory */
/* 0x02217345 sub screen: 1 = the areas work */
u8 gAreasOnSub = 0;
/* 0x02217344 main screen */
u8 sAreasOnMain = 0;
/* 0x02217348 main screen: the area where the player was last, NO_AREA; an area works only when it is entered */
u16 gLastAreaMain = 0;
/* 0x02217346 sub screen */
u16 gLastAreaSub = 0;
/* 0x0221734C sub screen */
MapGround *sMapGroundSub = 0;
/* 0x02217350 main screen */
MapGround *sMapGroundMain = 0;
/* 0x022174D4 main screen */
MapArea gMapAreasMain[MAX_AREAS];
/* 0x02217394 sub screen */
MapArea gMapAreasSub[MAX_AREAS];
/* 0x02217374 sub screen: for each kind of ground the kind of the sprite that a step makes; the next number is the second sort */
u16 sStepEffectKindsSub[GROUND_KINDS];
/* 0x02217354 main screen; nobody fills it, so no step has an effect there */
u16 sStepEffectKindsMain[GROUND_KINDS];

/* ---- functions ---- */

/* 0x02203EE8 sets the sprites for the steps on a kind of ground and loads them */
void Map_SetStepEffectSub(u16 ground, u16 kind)
{
    sStepEffectKindsSub[ground] = kind;
    MapSprite_PreloadSub(kind, ground);
    MapSprite_PreloadSub(kind + 1, ground);
}

/* 0x02203F28 loads the ground of a map; it has no areas and no step effects yet */
void Areas_LoadMain(s32 map)
{
    char path[64];
    const char *name;

    sMapGroundMain = 0;
    name = gMapGroundFiles[map];
    if (name != 0) {
        String_Join(path, "/dat/map/", name);
        File_LoadCompressed(&sMapGroundMain, path);
    }
    memset(sStepEffectKindsMain, -1, sizeof(sStepEffectKindsMain));
    memset(gMapAreasMain, -1, sizeof(gMapAreasMain));
    sAreasOnMain = 0;
}

/* 0x02203FB0 */
void Areas_LoadSub(s32 map)
{
    char path[64];
    const char *name;

    sMapGroundSub = 0;
    name = gMapGroundFiles[map];
    if (name != 0) {
        String_Join(path, "/dat/map/", name);
        File_LoadCompressed(&sMapGroundSub, path);
    }
    memset(sStepEffectKindsSub, 0xff, sizeof(sStepEffectKindsSub));
    memset(gMapAreasSub, 0xff, sizeof(gMapAreasSub));
    gAreasOnSub = 0;
}

/* 0x02204038 frees the ground and the files of the step effects */
void Areas_FreeMain(void)
{
    s32 i;

    if (sMapGroundMain != 0) {
        HeapFree(sMapGroundMain);
        sMapGroundMain = 0;
    }
    for (i = 0; i < GROUND_KINDS; i++) {
        if (sStepEffectKindsMain[i] != NO_STEP_EFFECT) {
            MapSprite_UnloadMain(sStepEffectKindsMain[i]);
            MapSprite_UnloadMain(sStepEffectKindsMain[i] + 1);
            sStepEffectKindsMain[i] = NO_STEP_EFFECT;
        }
    }
    memset(gMapAreasMain, 0xff, sizeof(gMapAreasMain));
    sAreasOnMain = 0;
}

/* 0x022040F0 */
void Areas_FreeSub(void)
{
    s32 i;

    if (sMapGroundSub != 0) {
        HeapFree(sMapGroundSub);
        sMapGroundSub = 0;
    }
    for (i = 0; i < GROUND_KINDS; i++) {
        if (sStepEffectKindsSub[i] != NO_STEP_EFFECT) {
            MapSprite_UnloadSub(sStepEffectKindsSub[i]);
            MapSprite_UnloadSub(sStepEffectKindsSub[i] + 1);
            sStepEffectKindsSub[i] = NO_STEP_EFFECT;
        }
    }
    memset(gMapAreasSub, 0xff, sizeof(gMapAreasSub));
    gAreasOnSub = 0;
}

/* 0x022041A8 for the player, and characters with CHARACTER_STEP_EFFECTS, in every frame: tells the scripts which area the player has
 * entered, and makes the effect of every eighth frame of walking */
void Character_UpdateAreasMain(void *character)
{
    MapCharacter *walker = character;
    MapGround *map;
    s32 x;
    s32 y;
    u32 w;
    u32 h;
    u32 tileX;
    u32 tileY;
    s16 i;
    s32 works;
    u16 sides;
    u32 ground;
    MapSprite *sprite;

    map = sMapGroundMain;
    if (map == 0) {
        return;
    }
    x = walker->x.h.hi;
    y = walker->y.h.hi;
    if (x < 0 || y < 0) {
        return;
    }
    tileX = x >> 3;
    tileY = y >> 3;
    w = map->w;
    h = map->h;
    if (tileX >= w || tileY >= h) {
        return;
    }
    tileX = x >> 3; /* a second time: the ROM's registers need it */
    if (sAreasOnMain != 0 && (walker->flags & CHARACTER_ROLE) == CHARACTER_PLAYER) {
        for (i = 0; i < MAX_AREAS; i++) {
            MapArea *area = &gMapAreasMain[i];
            if ((s32)tileX >= area->x0 && (s32)tileX <= area->x1 && (s32)tileY >= area->y0 && (s32)tileY <= area->y1) {
                sides = gMapAreasMain[i].sides;
                works = 0;
                if ((sides & ALL_SIDES) != 0 && (walker->sides & sides) != 0) {
                    if ((sides & AREA_NEEDS_A) != 0) {
                        if ((Keys_Pressed() & KEY_A) != 0) {
                            works = 1;
                        }
                    } else {
                        works = 1;
                    }
                } else {
                    if (sides == 0) {
                        works = 1;
                    } else if (sides == AREA_NEEDS_A && (Keys_Pressed() & KEY_A) != 0) {
                        works = 1;
                    }
                }
                if (works != 0 && gLastAreaMain != i) {
                    Script_SetVar(SCRIPT_VAR_AREA_MAIN, i);
                    gLastAreaMain = i;
                }
                break;
            }
        }
        if (i == MAX_AREAS) {
            gLastAreaMain = NO_AREA;
        }
    }
    if (walker->pose < POSE_WALK) {
        walker->stepTime = 0;
        return;
    }
    walker->stepTime++;
    if (walker->stepTime % STEP_EFFECT_TIME != 0) {
        return;
    }
    if (walker->stepTime >= STEP_EFFECT_TIME) {
        walker->stepTime = 0;
    }
    ground = *(sMapGroundMain->kinds + tileX + tileY * w);
    if (sStepEffectKindsMain[ground] == NO_STEP_EFFECT) {
        return;
    }
    switch (walker->anim->stepEffect) {
    case STEP_EFFECT_FIRST:
        sprite = MapSprite_GetMain(MapSprite_CreateMain(sStepEffectKindsMain[ground], x, y, ground));
        sprite->order = STEP_EFFECT_ORDER;
        sprite->pose = walker->pose;
        break;
    case STEP_EFFECT_SECOND:
        sprite = MapSprite_GetMain(MapSprite_CreateMain(sStepEffectKindsMain[ground] + 1, x, y, ground));
        sprite->order = STEP_EFFECT_ORDER;
        sprite->pose = walker->pose;
        break;
    case STEP_EFFECT_NONE:
        break;
    }
}

/* 0x022043FC the same on the sub screen; there a moving player also comes nearer to the next random battle */
void Character_UpdateAreasSub(void *character)
{
    MapCharacter *walker = character;
    MapGround *map;
    s32 x;
    s32 y;
    u32 w;
    u32 h;
    u32 tileX;
    u32 tileY;
    s16 i;
    s32 works;
    u16 sides;
    u32 ground;
    MapSprite *sprite;

    map = sMapGroundSub;
    if (map == 0) {
        return;
    }
    x = walker->x.h.hi;
    y = walker->y.h.hi;
    if (x < 0 || y < 0) {
        return;
    }
    tileX = x >> 3;
    tileY = y >> 3;
    w = map->w;
    h = map->h;
    if (tileX >= w || tileY >= h) {
        return;
    }
    tileX = x >> 3; /* a second time: the ROM's registers need it */
    if (gAreasOnSub != 0 && (walker->flags & CHARACTER_ROLE) == CHARACTER_PLAYER) {
        for (i = 0; i < MAX_AREAS; i++) {
            MapArea *area = &gMapAreasSub[i];
            if ((s32)tileX >= area->x0 && (s32)tileX <= area->x1 && (s32)tileY >= area->y0 && (s32)tileY <= area->y1) {
                sides = gMapAreasSub[i].sides;
                works = 0;
                if ((sides & ALL_SIDES) != 0 && (walker->sides & sides) != 0) {
                    if ((sides & AREA_NEEDS_A) != 0) {
                        if ((Keys_Pressed() & KEY_A) != 0) {
                            if (Flag_Test(FLAG_PLAYER_STOPPED) == 0) {
                                works = 1;
                            }
                        }
                    } else {
                        works = 1;
                    }
                } else {
                    if (sides == 0) {
                        works = 1;
                    } else if (sides == AREA_NEEDS_A && (Keys_Pressed() & KEY_A) != 0 && Flag_Test(FLAG_PLAYER_STOPPED) == 0) {
                        works = 1;
                    }
                }
                if (works != 0 && gLastAreaSub != i) {
                    Script_SetVar(SCRIPT_VAR_TOUCHED, i);
                    gLastAreaSub = i;
                }
                break;
            }
        }
        if (i == MAX_AREAS) {
            gLastAreaSub = NO_AREA;
        }
    }
    ground = *(sMapGroundSub->kinds + tileX + tileY * w);
    if (gAreasOnSub == 1 && (walker->flags & CHARACTER_ROLE) == CHARACTER_PLAYER && Flag_Test(FLAG_NO_ENCOUNTERS) == 0) {
        if (walker->x.w != walker->lastX.w || walker->y.w != walker->lastY.w) {
            Encounter_CountStep(ground);
        }
    }
    if (walker->pose < POSE_WALK) {
        walker->stepTime = 0;
        return;
    }
    walker->stepTime++;
    if (walker->stepTime % STEP_EFFECT_TIME != 0) {
        return;
    }
    if (walker->stepTime >= STEP_EFFECT_TIME) {
        walker->stepTime = 0;
    }
    if (sStepEffectKindsSub[ground] == NO_STEP_EFFECT) {
        return;
    }
    switch (walker->anim->stepEffect) {
    case STEP_EFFECT_FIRST:
        sprite = MapSprite_GetSub(MapSprite_CreateSub(sStepEffectKindsSub[ground], x, y, ground));
        sprite->order = STEP_EFFECT_ORDER;
        sprite->pose = walker->pose;
        break;
    case STEP_EFFECT_SECOND:
        sprite = MapSprite_GetSub(MapSprite_CreateSub(sStepEffectKindsSub[ground] + 1, x, y, ground));
        sprite->order = STEP_EFFECT_ORDER;
        sprite->pose = walker->pose;
        break;
    case STEP_EFFECT_NONE:
        break;
    }
}

/* 0x022046CC sets an area; number: 0 to MAX_AREAS - 1, NO_AREA = the first free one */
void Areas_SetMain(u16 number, s16 x0, s16 y0, s16 x1, s16 y1, u16 sides)
{
    if (number == NO_AREA) {
        s32 i;
        for (i = 0; i < MAX_AREAS; i++) {
            if (gMapAreasMain[i].x0 == AREA_NOT_USED) {
                number = i;
                break;
            }
        }
    }
    gMapAreasMain[number].x0 = x0;
    gMapAreasMain[number].y0 = y0;
    gMapAreasMain[number].x1 = x1;
    gMapAreasMain[number].y1 = y1;
    gMapAreasMain[number].sides = sides;
}

/* 0x02204760 */
void Areas_SetSub(u16 number, s16 x0, s16 y0, s16 x1, s16 y1, u16 sides)
{
    if (number == NO_AREA) {
        s32 i;
        for (i = 0; i < MAX_AREAS; i++) {
            if (gMapAreasSub[i].x0 == AREA_NOT_USED) {
                number = i;
                break;
            }
        }
    }
    gMapAreasSub[number].x0 = x0;
    gMapAreasSub[number].y0 = y0;
    gMapAreasSub[number].x1 = x1;
    gMapAreasSub[number].y1 = y1;
    gMapAreasSub[number].sides = sides;
}

/* 0x022047F4 reads an area; each of the pointers may be 0 */
void Areas_GetMain(u16 number, s16 *x0, s16 *y0, s16 *x1, s16 *y1, u16 *sides)
{
    if (x0 != 0) {
        *x0 = gMapAreasMain[number].x0;
    }
    if (y0 != 0) {
        *y0 = gMapAreasMain[number].y0;
    }
    if (x1 != 0) {
        *x1 = gMapAreasMain[number].x1;
    }
    if (y1 != 0) {
        *y1 = gMapAreasMain[number].y1;
    }
    if (sides != 0) {
        *sides = gMapAreasMain[number].sides;
    }
}

/* 0x022048A4 */
void Areas_GetSub(s32 number, s16 *x0, s16 *y0, s16 *x1, s16 *y1, u16 *sides)
{
    if (x0 != 0) {
        *x0 = gMapAreasSub[number].x0;
    }
    if (y0 != 0) {
        *y0 = gMapAreasSub[number].y0;
    }
    if (x1 != 0) {
        *x1 = gMapAreasSub[number].x1;
    }
    if (y1 != 0) {
        *y1 = gMapAreasSub[number].y1;
    }
    if (sides != 0) {
        *sides = gMapAreasSub[number].sides;
    }
}

/* 0x02204954 from now on the areas work */
void Areas_OnMain(void)
{
    sAreasOnMain = 1;
}

/* 0x02204968 */
void Areas_OnSub(void)
{
    gAreasOnSub = 1;
    Flag_Clear(FLAG_AREAS_OFF);
}

/* 0x0220498C */
void Areas_OffMain(void)
{
    sAreasOnMain = 0;
}

/* 0x022049A0 */
void Areas_OffSub(void)
{
    gAreasOnSub = 0;
    Flag_Set(FLAG_AREAS_OFF);
}

/* 0x022049C4 one step more of the player on the sub screen. The gain of the next ENCOUNTER_STEPS steps is drawn between the two numbers
 * of the encounter table; when the sum is reached, a battle begins. ground is not used */
void Encounter_CountStep(u32 ground)
{
    u16 table;
    MapScroll *scroll = &gMapScrollSub;
    s16 *gains;
    ScriptTask *script;

    table = scroll->encounterTable;
    if (table == NO_ENCOUNTER_TABLE) {
        return;
    }
    gains = Encounter_GetTable(table);
    if (scroll->encounterSteps == 0) {
        scroll->encounterGain =
            gains[ENCOUNTER_MIN_GAIN] + Random_Below(gains[ENCOUNTER_MAX_GAIN] - gains[ENCOUNTER_MIN_GAIN]);
    }
    scroll->encounterSteps++;
    if (scroll->encounterSteps >= ENCOUNTER_STEPS) {
        scroll->encounterSteps = 0;
    }
    if (scroll->encounterSum >= ENCOUNTER_SUM_FOR_BATTLE) {
        scroll->encounterSum = 0;
        scroll->encounterGain = 0;
        if (Flag_Test(FLAG_NO_ENCOUNTERS) == 0) {
            script = Script_GetTask();
            script->enemyCount = Quest_ChooseEnemyCount();
            Encounter_ChooseEnemies(table, 0);
            Script_SetVar(SCRIPT_VAR_MODE, SCRIPT_MODE_MENU);
            Script_SetVar(SCRIPT_VAR_MENU, SCRIPT_MENU_BATTLE);
        }
    }
    scroll->encounterSum += scroll->encounterGain;
}

/* 0x02204AB8 number of the encounter table, NO_ENCOUNTER_TABLE */
s32 Map_GetEncounterTableSub(void)
{
    return gMapScrollSub.encounterTable;
}

/* 0x02204AC8 the areas of the sub screen go into the save data */
void Areas_Save(void)
{
    /* the field .areas; written as an offset because the ROM loads the start of gSaveData.map and adds 0x2594 */
    memcpy((void *)((u32)&gSaveData.map + 0x2594), gMapAreasSub, sizeof(gMapAreasSub));
}

/* 0x02204AF0 */
void Areas_Restore(void)
{
    memcpy(gMapAreasSub, (void *)((u32)&gSaveData.map + 0x2594), sizeof(gMapAreasSub));
}

/* 0x02204B18 the area where the player stands works once more */
void Areas_ForgetMain(void)
{
    gLastAreaMain = NO_AREA;
}

/* 0x02204B30 */
void Areas_ForgetSub(void)
{
    gLastAreaSub = NO_AREA;
}
