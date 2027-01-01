/* Screens about the Digimon: list, status, digivolution, DigiEggs, gallery. */
#ifndef SHARED_DIGIMON_H
#define SHARED_DIGIMON_H
#include "types.h"
#include "shared/save_data.h"

/* ---- constants ---- */

/* Last parameter of FamilyTree_Open */
enum {
    FAMILY_TREE_OVER_MENU = 1       /* darkens what is behind it and leaves the fonts to the caller */
};

/* Last parameter of EggList_Open */
enum {
    EGG_LIST_WITH_INFO = 1,         /* opens the page of the chosen egg on the main screen */
    EGG_LIST_NO_DARKENING = 2       /* leaves the map behind it as it is */
};

/* Texts of gMixedTexts that are not empty */
enum {
    MIXED_TEXT_NOT_READY = 2,       /* the egg cannot hatch yet */
    MIXED_TEXT_READY = 3,
    MIXED_TEXT_EGG_NUMBER = 4,
    MIXED_TEXT_EGG_COUNT = 5,
    MIXED_TEXT_EGG_SIZE = 6,        /* n.n cm */
    MIXED_TEXT_NO_SIZE = 7,         /* dashes */
    MIXED_TEXT_UNKNOWN_QUEST = 8,
    MIXED_TEXT_DASHES = 0xf,
    MIXED_TEXT_QUESTION_MARKS = 0x10,
    MIXED_TEXT_NO_SAVE_DATA = 0x16,
    MIXED_TEXT_NEW_SAVE_WARNING = 0x17
};

/* DigimonListState.page, TargetPanel_ShowTarget. As a set of pages (DigimonListState.pages) one bit for each */
enum {
    DIGIMON_LIST_ALL = 0,               /* "All Digimon" */
    DIGIMON_LIST_PARTY = 1,
    DIGIMON_LIST_FARM = 2,              /* 2 to 5: plus the number of the farm */
    DIGIMON_LIST_BANK = 6,              /* "DigiBank" */
    DIGIMON_LIST_PAGES = 7,

    DIGIMON_LIST_EVERY_PAGE = 0x7f,
    DIGIMON_LIST_EVERY_PLACE = 0x7e     /* all but "All Digimon" */
};

/* DigimonListState.sort; the ties are decided by the others */
enum {
    DIGIMON_LIST_BY_PLACE = 0,
    DIGIMON_LIST_BY_LEVEL = 1,
    DIGIMON_LIST_BY_FAMILY = 2,
    DIGIMON_LIST_BY_NAME = 3,
    DIGIMON_LIST_ORDERS = 4
};

/* Last parameter of DigimonList_Open and DigimonList_OpenFor */
enum {
    DIGIMON_LIST_LOOK_ONLY = 1,         /* nothing can be chosen */
    DIGIMON_LIST_NO_BACK = 2,
    DIGIMON_LIST_ONE_PAGE = 4,          /* no way to other pages; the list sets it itself if there is only one */
    DIGIMON_LIST_NO_SORT = 8,
    DIGIMON_LIST_FREE_PLACES = 0x10,    /* shows a row for every free place too */
    DIGIMON_LIST_OK_BUTTON = 0x20       /* has an OK button in place of the back button: DIGIMON_LIST_CHOSEN even from an empty list */
};

/* DigimonList_SetMode */
enum {
    DIGIMON_LIST_PAUSED = 1,
    DIGIMON_LIST_ACTIVE = 2
};

/* DigimonList_GetAnswer */
enum {
    DIGIMON_LIST_NOTHING = 0,
    DIGIMON_LIST_CHOSEN = 1,            /* DigimonList_GetDigimon says which; 0 for a free place */
    DIGIMON_LIST_BACK = 2
};

/* Last parameter of MoveDigimon_Open: what the first row of the menu does */
enum {
    MOVE_DIGIMON_MOVE = 0,
    MOVE_DIGIMON_FAMILY_TREE = 1
};

/* ---- types ---- */

/* What the list of Digimon starts with and gives back: page, order and place */
typedef struct DigimonListState {
    s32 pages;      /* 0x00: bit n = page n can be chosen */
    s32 page;       /* 0x04: DIGIMON_LIST_ALL ... */
    s16 sort;       /* 0x08: DIGIMON_LIST_BY_... */
    s16 cursor;     /* 0x0a: number of the entry */
    s16 top;        /* 0x0c: first entry shown */
    s16 row;        /* 0x0e: cursor - top */
    void *marked;   /* 0x10: DigimonData whose name is drawn in another colour, or 0; DigimonList_GetState leaves it alone */
} DigimonListState; /* 0x14 */

/* ---- variables ---- */

extern u8 gEncounterDropFile[0x284];    /* the loaded file dat/ec/iNN.bin: 20 records of 0x20 bytes */
extern s32 gSpeciesExpTaskId;           /* 0 = none */

/* ---- functions, by the file that defines them ---- */

/* digimon/digieggs.c */
void FarmActions_Clear(void);
void FarmActions_Add(s32 farm, s32 digimonId, s16 goodsKind, s8 result);
void *FarmActions_Get(s32 index); /* FarmAction or 0 */
void NewMoves_Clear(void);
s32 NewMoves_AddForLevel(s32 digimonId, s16 level);
s32 NewMoves_HasDigimon(s32 digimonId);
s32 NewMoves_HasAny(void);
u32 NewMoves_Count(s32 index); /* index: place in SaveData.digimon */
s32 NewMoves_Get(s32 index, s32 slot); /* slot: 0 to 3, place in Species.moves; NO_MOVE = nothing new there */
void EggSize_Start(s16 size, u16 *eggName);
/* parentA, parentB, egg, digimon: DigimonData */
s32 Egg_ChooseKind(void *parentA, void *parentB);
void Egg_Hatch(void *egg);
s32 Egg_CanHatch(void *egg);
s16 Egg_DrawSize(void *parentA, void *parentB);
s32 Egg_Create(s32 kind, s32 size, DigimonData *parentA, u16 *nameA, DigimonData *parentB, u16 *nameB); /* the names are those of the parents' owners */
void EggBook_Open(void);
s32 EggBook_IsOpen(void);
void FamilyTree_Open(void *digimon, u8 mainPalette, u8 subPalette, u8 iconPaletteMain, u8 iconPaletteSub, u16 flags);
s32 FamilyTree_IsOpen(void);
void EggList_Open(u8 infoPalette, u8 palette, u8 infoIconPalette, u8 spritePalette, u16 flags);
s32 EggList_IsOpen(void);

/* digimon/species_exp.c */
void SpeciesExp_Open(void *digimon);
s32 SpeciesExp_IsOpen(void);

/* digimon/digimon_status.c */
void DigimonStatus_Open(DigimonData *digimon);
u8 DigimonStatus_IsClosed(void);
void FriendMenu_InitNothing(void);
void FriendMenu_StartRemove(void);
u8 FriendMenu_IsRemoveDone(void);
void FriendMenu_StartShowCode(void);
u8 FriendMenu_IsShowCodeDone(void);
void FriendMenu_StartAdd(void);
u8 FriendMenu_IsAddDone(void);

/* digimon/digivolve_scenes.c */
void DigivolveScene_StartDigivolve(s32 oldSpecies, s32 newSpecies);
void DigivolveScene_StartDegenerate(s32 oldSpecies, s32 newSpecies);
u8 DigivolveScene_IsOver(void);
void Digiconvert_Start(s32 species);
u32 Digiconvert_GetNewDigimonId(void);
void SlidingText_Init(void);
void SlidingText_LoadFont(s32 slot, s32 palette);
void SlidingText_ReleaseFont(void);
void SlidingText_Delete(s32 id);

/* digimon/digimon_list.c */
/* spritePalette, palette: numbers of hardware palettes; flags: DIGIMON_LIST_LOOK_ONLY, ... */
void DigimonList_Open(DigimonListState state, s32 palette, s32 spritePalette, s32 flags);
void DigimonList_OpenFor(void *digimon, void *farmList, void *goods, DigimonListState state, s32 palette, s32 spritePalette, u32 flags);
void DigimonList_Close(void);
s32 DigimonList_IsClosed(void);
u32 DigimonList_GetAnswer(void);
void DigimonList_SetMode(s32 mode);
void *DigimonList_GetDigimon(void);
void DigimonList_GetState(void *state); /* DigimonListState */

/* digimon/move_digimon.c */
void MoveDigimon_Open(void *digimon, void *farms, void *goods, s32 mode);
s32 MoveDigimon_IsClosed(void);

/* digimon/target_panel.c */
void TargetPanel_Open(void *digimon);
void TargetPanel_Close(void);
s32 TargetPanel_IsClosed(void);
s32 TargetPanel_IsOpen(void);
void TargetPanel_ShowTarget(s32 page);
void Lid_Pause(void);
void Game_VBlankInterrupt(void);

/* digimon/digivolution_screen.c */
void DigivolutionScreen_Open(DigimonData *digimon);
u8 DigivolutionScreen_IsClosed(void);

/* digimon/digimon_menu.c */
u8 DigimonMenu_IsClosed(void);
void DigimonMenu_Open(void);
void DigimonMenu_OnEnd(void);

/* digimon/species_stats.c */
void SpeciesStats_Open(s32 species);
u8 SpeciesStats_IsClosed(void);

/* digimon/gallery.c */
u8 Gallery_IsClosed(void);
void Gallery_Open(void);

#endif
