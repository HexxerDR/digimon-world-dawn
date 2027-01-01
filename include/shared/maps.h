/* The maps: scrolling, collision, areas, small sprites, the choice of a destination. */
#ifndef SHARED_MAPS_H
#define SHARED_MAPS_H
#include "types.h"

/* ---- constants ---- */

/* Areas of a map (Areas_SetMain, Areas_GetMain and their Sub partners) */
enum {
    MAX_AREAS = 32,
    NO_AREA = 0xffff,                   /* gLastAreaMain, gLastAreaSub; as number for Areas_SetMain: the first free one */
    AREA_NEEDS_A = 0x10                 /* MapArea.sides, with SIDE_: works only when A is pressed */
};

/* Speed of Map_ScrollToMain, Map_ScrollByMain and their Sub partners */
enum {
    SCROLL_AT_ONCE = -1
};

/* ---- types ---- */

/* Scroll settings of a map (a file): three layers, how two of them blend, eight palette animations */
typedef struct MapLayer {
    u16 unused0;
    s16 speedX;         /* 0x02: percent */
    s16 speedY;         /* 0x04 */
    u16 autoScroll;     /* 0x06: moves by itself, not with the view */
    s16 charCount;      /* 0x08 */
    s16 blend;          /* 0x0a */
} MapLayer;

typedef struct MapPalAnim {
    u16 palette;        /* 0xffff = none */
    s16 firstColor;     /* in the palette */
    s16 lastColor;      /* below firstColor: the effect runs the other way round */
    s16 places;         /* how far the colours move each time */
    u16 type;           /* 0 = PaletteCycle_, 1 = PaletteSwing_ */
    s16 interval;       /* frames between two moves */
} MapPalAnim;

typedef struct MapConfig {
    MapLayer layers[3];
    s16 evb;                    /* 0x24 */
    s16 eva;                    /* 0x26 */
    u16 characterPriority;      /* 0x28: of the map characters' sprites */
    MapPalAnim colorEffects[8]; /* 0x2a */
} MapConfig;

/* An area of a map that leads somewhere or starts something, in units of 8 pixels */
typedef struct MapArea {
    s16 x0;
    s16 y0;
    s16 x1;
    s16 y1;
    u16 sides;          /* SIDE_...: which way the player has to walk (turned round for the player who comes out here); AREA_NEEDS_A */
} MapArea;

/* ---- variables ---- */

extern u8 gAreasOnSub;              /* 0 = the areas of the sub screen do nothing */
extern u16 gLastAreaSub;            /* number of the area that the player is in, or NO_AREA */
extern u16 gLastAreaMain;
extern MapArea gMapAreasSub[32];    /* MAX_AREAS */
extern MapArea gMapAreasMain[32];

/* ---- functions, by the file that defines them ---- */

/* field/destination_map.c */
void DestMap_Start(s32 goal);
s32 DestMap_GetChoice(void);
void Destination_GetMaps(s32 place, s16 *map, s16 *area, s16 *otherMap, s16 *otherArea);
s16 Destination_GetPicture(s32 place);

/* field/map_drag.c */
void MapDrag_Init(void);
void MapDrag_Start(void);
void MapDrag_Task(void);
void MapDrag_End(void);

/* field/map_sprites.c */
void MapSprite_Init(void);
void MapSprite_StartMain(void);
void MapSprite_StartSub(void);
void MapSprite_EndMain(void);
void MapSprite_EndSub(void);
/* kind: as that of a character. slot: place of the map sprite on its screen, which the Create functions return */
void MapSprite_PreloadSub(u16 kind, s32 palette);
void MapSprite_UnloadMain(u16 kind);
void MapSprite_UnloadSub(u16 kind);
s32 MapSprite_CreateMain(u16 kind, s32 x, s32 y, s32 palette);
s32 MapSprite_CreateSub(u16 kind, s32 x, s32 y, s32 palette);
void MapSprite_DeleteAllMain(void);
void MapSprite_DeleteAllSub(void);
void *MapSprite_GetMain(u32 slot); /* record of 0x58 bytes or 0 */
void *MapSprite_GetSub(u32 slot);
void MapSprite_TaskMain(void);
void MapSprite_TaskSub(void);

/* field/maps.c */
void Camera_ResetLeadMain(void);
void Camera_ResetLeadSub(void);
void Map_StartMain(void);
void Map_StartSub(void);
void Map_LoadMain(u16 map, s16 x, s16 y);
void Map_LoadSub(u16 map, s16 x, s16 y);
void Map_EndTaskMain(void);
void Map_EndTaskSub(void);
void Map_TaskMain(void);
void Map_TaskSub(void);
void Map_StartColorsMain(void);
void Map_StartColorsSub(void);
void Map_StopColorsMain(void);
void Map_StopColorsSub(void);
void Map_EndMain(void);
void Map_EndSub(void);
void Map_SaveScript(s32 place); /* place: where a script stands */
void Map_Save(void);
void Map_Restore(void);
void Map_RestoreScript(void *place);
void Map_EndRestore(void);
void Map_SetEncounterTableMain(u16 table);
void Map_SetEncounterTableSub(u16 table);
void Map_SetBattleMusic(s32 music);
s16 Map_GetBattleMusic(void);
void Map_SetBattleBackground(s32 background);
u16 Map_GetBattleBackground(void);
/* speed: pixels for each frame, or SCROLL_AT_ONCE */
void Map_ScrollToMain(s16 x, s16 y, s32 speed);
void Map_ScrollToSub(s16 x, s16 y, s32 speed);
void Map_ScrollByMain(s16 x, s16 y, s32 speed);
void Map_ScrollBySub(s16 x, s16 y, s32 speed);
void Map_StopScrollMain(void);
void Map_StopScrollSub(void);
s32 Map_IsScrollDoneMain(void);
s32 Map_IsScrollDoneSub(void);

/* field/map_areas.c */
void Map_SetStepEffectSub(u16 ground, u16 kind);
void Areas_LoadMain(s32 map);
void Areas_LoadSub(s32 map);
void Areas_FreeMain(void);
void Areas_FreeSub(void);
/* character: MapCharacter */
void Character_UpdateAreasMain(void *character);
void Character_UpdateAreasSub(void *character);
void Areas_SetMain(u16 number, s16 x0, s16 y0, s16 x1, s16 y1, u16 sides);
void Areas_SetSub(u16 number, s16 x0, s16 y0, s16 x1, s16 y1, u16 sides);
void Areas_GetMain(u16 number, s16 *x0, s16 *y0, s16 *x1, s16 *y1, u16 *sides);
void Areas_GetSub(s32 number, s16 *x0, s16 *y0, s16 *x1, s16 *y1, u16 *sides);
void Areas_OnMain(void);
void Areas_OnSub(void);
void Areas_OffMain(void);
void Areas_OffSub(void);
s32 Map_GetEncounterTableSub(void);
void Areas_Save(void);
void Areas_Restore(void);
void Areas_ForgetMain(void);
void Areas_ForgetSub(void);

/* field/collision.c */
/* box: middle x, middle y, half width, half height; lastPlace: the middle before the step */
void Collision_LoadMain(s32 map);
void Collision_LoadSub(s32 map);
void Collision_StopMain(s32 *box, s32 *lastPlace, void *character);
void Collision_StopSub(s32 *box, s32 *lastPlace, void *character);
void Collision_FreeMain(void);
void Collision_FreeSub(void);
void Collision_MarkMain(s32 *box);
void Collision_MarkSub(s32 *box);
void Collision_UnmarkMain(s32 *box);
void Collision_UnmarkSub(s32 *box);
void Collision_MarkCharacterMain(s32 slot);
void Collision_MarkCharacterSub(s32 slot);
void Collision_UnmarkCharacterMain(s32 slot);
void Collision_UnmarkCharacterSub(s32 slot);

#endif
