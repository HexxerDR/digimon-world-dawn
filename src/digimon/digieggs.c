/* arm9 0x02034438-0x02039204, 56 functions
 *   FarmActions   goods that Digimon on the farms have used (SaveData.farmActions)
 *   NewMoves      moves that a Digimon could learn at its new level
 *   Egg, EggKind  the DigiEggs out of Matching: which kind, how large, when and what hatches
 *   EggSize       shows the size of a new egg after Matching
 *   EggBook       screen of the DigiEggs, from the tamer's page. It opens EggList, and that EggInfo and EggRanking
 *   FamilyTree    a Digimon with its parents and grandparents
 * The text table gMixedTexts is aligned(4): the bytes alone do not prove it, but 0x02037658 has the ROM's order only so, and the
 * text tables of overlays 8, 9 and 13 have the same setting. */
#include "types.h"
#include "nitro_hwreg.h"
#include "shared/battle.h"
#include "shared/characters.h"
#include "shared/common.h"
#include "shared/digimon.h"
#include "shared/digimon_tables.h"
#include "shared/engine.h"
#include "shared/graphics.h"
#include "shared/loading.h"
#include "shared/nitro_sdk.h"
#include "shared/runtime.h"
#include "shared/save.h"
#include "shared/save_block.h"
#include "shared/save_data.h"
#include "shared/script.h"
#include "shared/sound.h"
#include "shared/sprites.h"
#include "shared/text.h"
#include "shared/windows.h"

/* ---- constants ---- */

/* a value at a byte offset; the offsets are the AT_ constants below */
#define S32_AT(p, o) (*(s32 *)((p) + (o)))
#define S16_AT(p, o) (*(s16 *)((p) + (o)))
#define U16_AT(p, o) (*(u16 *)((p) + (o)))
#define U8_AT(p, o)  (*(u8 *)((p) + (o)))

/* DigimonData, where this file goes by offsets */
enum {
    AT_SPECIES = 4,
    AT_NAME = 8,
    AT_FAMILY = 0x1a,
    AT_PERSONALITY = 0x1d,
    AT_STAGE = 0x1e,
    AT_EGG_KIND = 0x1f,
    AT_EGG_SIZE = 0x20,
    AT_HP_MAX = 0x40,
    AT_MP_MAX = 0x46,
    AT_ATTACK = 0x48,
    AT_DEFENSE = 0x4a,
    AT_SPIRIT = 0x4c,
    AT_SPEED = 0x4e,
    AT_APTITUDE = 0x52,
    AT_FRIENDSHIP = 0x70,
    AT_LEVEL = 0x76,
    AT_EXP = 0x78,              /* plus 4 * FAMILY_... */
    AT_PARENT_A = 0x12c,        /* its lineage: species of parents and grandparents, with the names of their owners */
    AT_PARENT_B = 0x134,
    AT_GRANDPARENT_A = 0x13c,   /* parents of parent A */
    AT_GRANDPARENT_B = 0x144,
    AT_GRANDPARENT_C = 0x14c,   /* parents of parent B */
    AT_GRANDPARENT_D = 0x154,
    AT_OWNER = 0x15c            /* name of its own owner */
};

/* Window (windows.c) and MapCharacter (characters.c), the same */
enum {
    AT_WINDOW_X = 0xe,          /* tiles */
    AT_WINDOW_Y = 0x10,
    AT_WINDOW_SPRITES = 0x2e,   /* a byte for each sprite that belongs to the window, plus one of the ..._SPRITE_... below */

    AT_CHARACTER_X = 2,         /* the whole pixels */
    AT_CHARACTER_Y = 6,
    AT_CHARACTER_PRIORITY = 0x84,
    AT_CHARACTER_ORDER = 0x86
};

/* places in gEggMenuTasks. EggSize uses the one of EggInfo, FamilyTree the one of EggList; 3 is not used. */
enum {
    TASK_EGG_BOOK = 0,
    TASK_EGG_INFO = 1,
    TASK_EGG_SIZE = 1,
    TASK_EGG_RANKING = 2,
    TASK_EGG_LIST = 4,
    TASK_FAMILY_TREE = 4,

    TASK_PRIORITY = 0x114
};

/* steps that several tasks share, then those of the single ones */
enum {
    STEP_OPEN = 0,
    STEP_RUN = 500,             /* the player chooses */
    STEP_CLOSE = 10000,
    STEP_FADE_OUT = 10001,

    SIZE_STEP_START = 1,
    SIZE_STEP_NAME = 500,       /* waits for the script, then shows the name */
    SIZE_STEP_WAIT = 501,

    BOOK_STEP_BACKGROUND = 1,
    BOOK_STEP_LIST = 2,
    BOOK_STEP_FADE_IN = 3,

    TREE_STEP_WINDOWS = 1,
    TREE_STEP_DARKEN = 2,
    TREE_STEP_SLIDE = 3,
    TREE_STEP_SHOW = 4,

    RANKING_STEP_CURSOR = 1,

    INFO_STEP_CHANGE = 600,

    LIST_STEP_WINDOW = 200,
    LIST_STEP_EGGS = 201,
    LIST_STEP_INFO = 202,
    LIST_STEP_CURSOR = 203,
    LIST_STEP_PREVIOUS_OUT = 600,       /* the page before: the window goes out to the right and comes in from the left */
    LIST_STEP_PREVIOUS_IN = 601,
    LIST_STEP_PREVIOUS_WAIT = 602,
    LIST_STEP_NEXT_OUT = 700,           /* the next page: the other way round */
    LIST_STEP_NEXT_IN = 701,
    LIST_STEP_NEXT_WAIT = 702,
    LIST_STEP_LEAVE = 800,              /* to the ranking and back */
    LIST_STEP_OPEN_RANKING = 801,
    LIST_STEP_RANKING = 802,
    LIST_STEP_REOPEN = 899
};

/* EggListTask.chosen, if it is no place of an egg; EggRankingTask.result knows only the last one */
enum {
    LIST_PREVIOUS_PAGE = -1,
    LIST_NEXT_PAGE = -2,
    LIST_RANKING = -3,
    LIST_BACK = -4
};

/* sizes of the lists */
enum {
    HATCH_TESTS = 3,
    SPECIES_PER_KIND = 4,
    NOTHING_FITS = 60000,       /* Egg_ChooseKind: larger than any EggKind.order */
    ORDER_COMMON = 9999,        /* EggKind.order of the eight kinds that need only one family */
    RARE_EGG = 0x2c,            /* comes in 0.4 % of the cases instead of a common one */

    EGGS_PER_PAGE = 16,
    LAST_PAGE = 3,
    RANKING_COUNT = 10,
    RANKING_ROWS = 3,           /* visible */
    RANKING_LAST_FIRST = 7,     /* the first row when the end is visible */
    RANKING_STEP = 2,           /* left and right */

    MEMBER_COUNT = 7,           /* FamilyTree: 0 the Digimon, 1 and 2 its parents, 3 to 6 its grandparents */
    NO_MEMBER = -1,
    NO_CHARACTER = 0xffff,
    OFFSCREEN = 999
};

/* numbers of graphics (Background_GetFiles) */
enum {
    GRAPHIC_BOOK_BACKGROUND = 0x5c,
    GRAPHIC_EGG_INFO = 0xcc,    /* mdtm_bg: the ranking has its parts there too */
    GRAPHIC_EGG_LIST = 0xce,    /* mdtm_bg01 */
    GRAPHIC_FAMILY_TREE = 0xcf  /* mkakei_bg */
};

/* images of the sprites, all looked at */
enum {
    IMAGE_POINTER = 0xea,       /* beside the chosen egg or Digimon */
    IMAGE_UP_DOWN = 0x15d,      /* arrows, animation 0 and 1 */
    IMAGE_LEFT_RIGHT = 0x164,   /* arrows, animation 0 and 1 */
    IMAGE_EGG_LIST_TITLE = 0x1ea,
    IMAGE_MENU_NEXT = 0x21f,    /* "X Menu", "A Next", in the lower right corner */
    IMAGE_EGG_BORN = 0x220,     /* "Digiegg Born!!" */
    IMAGE_SIZE_DIGITS = 0x222,  /* the digits, 10 = point, 11 = cm; the script takes the number */
    IMAGE_TREE_LINES = 0x223,   /* between children and parents */
    IMAGE_TREE_TITLE = 0x224,
    IMAGE_PLACE = 0x253,        /* place in the ranking, animation 1 to 10 */
    IMAGE_RANKING = 0x254       /* button, a tap opens the ranking */
};

/* kinds of characters: gEggKinds has its pictures behind the Digimon. The empty rows of the ranking make three characters
 * outside the screen, which ones does not matter */
enum {
    CHARACTER_FIRST_EGG = 0x256,
    CHARACTER_UNSEEN_A = 0x257,
    CHARACTER_UNSEEN_B = 0x73,
    CHARACTER_UNSEEN_C = 0x93
};

/* sounds */
enum {
    SOUND_EGG_NAME = 9,         /* guess: the name of the new egg appears */
    SOUND_OPEN_RANKING = 0xe
};

/* text files */
enum {
    TEXT_FILE_EGG_HINTS = 0xe,  /* what must be matched, with question marks */
    TEXT_FILE_EGG_RECIPES = 0xf /* the same in full, for kinds that the player has had */
};

/* Egg_Test: the tests of gEggKinds. "Value" is the number beside the test in the table. */
enum {
    EGG_TEST_NONE = 0,          /* always passed */
    EGG_TEST_LEVEL = 1,         /* 1 to 20: at least the value */
    EGG_TEST_EXP_DRAGON = 2,
    EGG_TEST_EXP_BEAST = 3,
    EGG_TEST_EXP_AQUAN = 4,
    EGG_TEST_EXP_BIRD = 5,
    EGG_TEST_EXP_INSECT_PLANT = 6,
    EGG_TEST_EXP_MACHINE = 7,
    EGG_TEST_EXP_DARK = 8,
    EGG_TEST_EXP_HOLY = 9,
    EGG_TEST_EXP_ALL = 10,      /* sum of the eight */
    EGG_TEST_HP = 11,
    EGG_TEST_MP = 12,
    EGG_TEST_ATTACK = 13,
    EGG_TEST_DEFENSE = 14,
    EGG_TEST_SPIRIT = 15,
    EGG_TEST_SPEED = 16,
    EGG_TEST_APTITUDE = 17,
    EGG_TEST_FRIENDSHIP = 20,
    EGG_TEST_FRIENDSHIP_MAX = 21,       /* at most the value */
    EGG_TEST_DRAGON = 22,       /* 22 to 29: its family */
    EGG_TEST_BEAST = 23,
    EGG_TEST_AQUAN = 24,
    EGG_TEST_BIRD = 25,
    EGG_TEST_INSECT_PLANT = 26,
    EGG_TEST_MACHINE = 27,
    EGG_TEST_DARK = 28,
    EGG_TEST_HOLY = 29,
    EGG_TEST_LAZY = 30,         /* 30 to 37: its personality */
    EGG_TEST_ENERGETIC = 31,
    EGG_TEST_SCARED = 32,
    EGG_TEST_WILD = 33,
    EGG_TEST_COOL = 34,
    EGG_TEST_PRISSY = 35,
    EGG_TEST_OBEDIENT = 36,
    EGG_TEST_GRACEFUL = 37,
    EGG_TEST_SAME_NAME = 38,    /* both have the same nickname */
    EGG_TEST_SAME_PARENT = 39,  /* both have a parent of the same species */
    EGG_TEST_SAME_GRANDPARENT = 40,
    EGG_TEST_SAME_ANCESTORS = 41,       /* the two before together */
    EGG_TEST_SPECIES = 42       /* 42 to 71: it is species 0 to 29 of gEggTestSpecies */
};

/* ---- types ---- */

/* DigimonData, what NewMoves needs of it */
typedef struct {
    u8 pad0[4];
    s32 species;
    u8 pad8[0x54 - 8];
    u16 moves[4];       /* the first four of seven */
} DigimonMoves;

/* Species, the same */
typedef struct {
    u8 pad0[0x30];
    u16 moves[4];       /* NO_MOVE = none */
} SpeciesMoves;

/* LinkName of save_data.h: one parent or grandparent in the lineage */
typedef struct {
    u16 species;
    u8 name[6];
} Ancestor;

/* A kind of DigiEgg, 0x2c bytes: two tests for each parent, then the four species that can hatch, then three tests that the egg
 * must pass before it does */
typedef struct EggKind {
    u16 order;          /* if several kinds fit, the smallest counts */
    s8 testA;           /* EGG_TEST_..., always with the value 0 */
    s8 testA2;
    s32 valueA2;
    s8 testB;
    s8 testB2;
    u8 pada[2];
    s32 valueB2;
    s16 species[4];     /* 0x10: -1 = none */
    s8 chances[4];      /* 0x18: percent, each with those before it */
    s8 hatchTests[4];   /* 0x1c: three are used */
    s32 hatchValues[3]; /* 0x20 */
} EggKind;

typedef struct {
    u8 pad0[0x1c];
    s16 step;
    s16 wait;           /* frames until the task goes on */
    s16 size;           /* millimetres */
    u8 pad22[2];
    u16 *eggName;
    s32 nameText;       /* SpriteText */
    u16 nameSprite;
    u16 nextSprite;
} EggSizeTask;

/* DigimonData, 0x164 bytes: here the egg and what hatches */
typedef struct EggDigimon {
    s32 id;
    u8 pad4[0x1f - 4];
    s8 eggKind;
    s16 eggSize;
    u8 pad22[0x3c - 0x22];
    s32 hp;
    s32 hpMax;
    s16 mp;
    s16 mpMax;
    s16 attack;
    s16 defense;
    s16 spirit;
    s16 speed;
    s16 evasion;
    s16 aptitude;
    u8 pad54[2];
    u16 move2;          /* DigimonData.moves[1] to [3] */
    u16 move3;
    u16 move4;
    u8 pad5c[0x76 - 0x5c];
    s16 level;
    u8 pad78[0x9c - 0x78];
    s32 expToNextLevel;
    u8 pada0[0x164 - 0xa0];
} EggDigimon;

typedef struct {
    s32 species[30];
} EggTestSpecies;

typedef struct {
    u8 pad0[0x1c];
    s16 step;
    s16 wait;
    u8 cycleMain;       /* colours of the background that rotate, PaletteCycle_StartMain */
    u8 cycleSub;
    u16 tilesMain;      /* first tile of the background */
    u16 tilesSub;
} EggBookTask;

/* FamilyTreeTask as FamilyTree_Open fills it */
typedef struct {
    u8 pad0[0x1c];
    u16 step;
    u16 wait;           /* never used */
    u8 pad20[4];
    u8 *digimon;
    u16 flags;
    u8 mainPalette;
    u8 subPalette;
    u8 iconPaletteMain;
    u8 iconPaletteSub;
} FamilyTreeStart;

/* WindowDesc with a signed graphic, the same for the next ones */
typedef struct {
    u16 flags;
    u16 pad2;
    s32 x;
    s32 y;
    s8 graphic;
    u8 padD[3];
    s32 graphicX;
    s32 graphicY;
    s32 width;
    s32 height;
    u16 textFill;
    u16 frameFill;
    u16 textTiles;
    u16 frameTiles;
    u16 objTiles;
    u16 pad2A;
    s32 callback;
} TreeWindowDesc;

typedef struct {
    u8 pad0[0x1c];
    s16 step;
    u8 pad1e[2];
    s16 done;           /* the player goes back */
    u8 pad22[2];
    u8 *digimon;
    u16 flags;          /* FAMILY_TREE_OVER_MENU */
    u8 mainPalette;
    u8 subPalette;
    u8 iconPaletteMain; /* colours of the sprites; sub: the first of five */
    s8 iconPaletteSub;
    s8 graphicMain;
    s8 graphicSub;
    u8 windowMain;      /* name and species of the chosen member */
    u8 windowSub;       /* the tree */
    u16 unusedA;        /* only set to 0xffff */
    s32 cursor;
    u16 characters[7];  /* by member, NO_CHARACTER = none */
    u16 unusedB[7];     /* only set to 0xffff */
    u8 memberOfSpot[8]; /* the members that exist, in the order of the cursor's places */
    s16 chosen;         /* place of the cursor, -1 at the start */
} FamilyTreeTask;

/* Window (windows.c), the same for the next ones */
typedef struct {
    u8 pad0[0xe];
    s16 x;
    s16 y;
    u8 pad12[0x1c];
    u8 familyIcon;      /* its first sprite */
} TreeWindow;

typedef struct {
    u8 pad0[0xe];
    s16 x;
    s16 y;
    u8 pad12[0x1c];
    u8 familyIcon;
} MemberWindow;

/* EggRankingTask as EggRanking_Open fills it */
typedef struct {
    u8 pad0[0x1c];
    u16 step;
    u16 wait;
    u8 pad20[7];
    u8 palette;
    u8 spritePalette;
    u8 pad29;
    u16 flags;          /* always 0, nobody reads it */
} EggRankingStart;

typedef struct RankingWindowDesc {
    u16 flags;
    u16 pad2;
    s32 x;
    s32 y;
    s8 graphic;
    u8 padD[3];
    s32 graphicX;
    s32 graphicY;
    s32 width;
    s32 height;
    u16 textFill;
    u16 frameFill;
    u16 textTiles;
    u16 frameTiles;
    u16 objTiles;
    u16 pad2A;
    s32 callback;
} RankingWindowDesc;

typedef struct EggRankingTask {
    u8 pad00[0x1c];
    s16 step;
    s16 wait;
    s8 graphic;
    u8 buttonWindow;    /* title, arrows, back */
    u8 rowWindows[3];
    s8 firstRow;        /* place of the ranking in the first visible row, from 0 */
    s8 row;             /* chosen one of the three */
    u8 palette;
    u8 spritePalette;   /* the first of four */
    u8 pad29[3];
    s8 kinds[10];       /* the ranking, -1 = none */
    u8 pad36[2];
    long characters[3][3];      /* for each row the egg and both parents, -1 = none */
    s32 cursor;
    s16 result;         /* LIST_BACK or 0 */
    u8 paletteCycle;
} EggRankingTask;

typedef struct {
    s16 kind;
    s16 size;
} KindSize;

typedef struct {
    u8 pad0[0xe];
    s16 x;
    s16 y;
    u8 pad1[0x1c];
    u8 sprite0;         /* the rows: place; the buttons: up */
    u8 sprite1;         /* family of parent A; down */
    u8 sprite2;         /* family of parent B; back */
} RankingWindow;

/* MapCharacter (characters.c) */
typedef struct {
    u8 pad0[0x84];
    u16 priority;
    u16 order;
} RankingCharacter;

typedef struct {
    u16 flags;
    u16 pad2;
    s32 x;
    s32 y;
    s8 graphic;
    u8 padD[3];
    s32 graphicX;
    s32 graphicY;
    s32 width;
    s32 height;
    u16 textFill;
    u16 frameFill;
    u16 textTiles;
    u16 frameTiles;
    u16 objTiles;
    u16 pad2A;
    s32 callback;
} InfoWindowDesc;

typedef struct {
    u8 pad0[0x1c];
    s16 step;
    s16 wait;
    u8 palette;
    u8 spritePalette;
    s8 kind;
    s8 nextKind;        /* EggInfo_SetKind: the task changes to it */
    u16 flags;          /* always 0, nobody reads it */
    u8 window;
    s8 graphic;
    s32 picture;        /* character of the egg, -1 = none */
} EggInfoTask;

typedef struct InfoWindow {
    u8 pad0[0x2e];
    u8 icons[4];            /* families of the species that hatch */
} InfoWindow;

/* MapCharacter */
typedef struct InfoCharacter {
    u8 pad0[0x84];
    s16 priority;
    s16 order;
} InfoCharacter;

typedef struct EggListTask {
    u8 pad0[0x1c];
    s16 step;               /* 0x1c */
    s16 wait;               /* 0x1e */
    s8 infoPalette;         /* 0x20: for EggInfo */
    u8 palette;             /* 0x21: of the first page, one more for each page */
    s8 infoSpritePalette;   /* 0x22: for EggInfo */
    u8 spritePalette;       /* 0x23: the first of four */
    u16 flags;              /* 0x24: EGG_LIST_... */
    s8 graphic;             /* 0x26 */
    s8 page;                /* 0x27 */
    u8 window;              /* 0x28 */
    u8 pad29[3];
    s32 cursor;             /* 0x2c */
    s16 characters[16];     /* 0x30: -1 = none */
    s16 chosen;             /* 0x50: place on the page or LIST_... */
} EggListTask;

typedef struct ListWindow {
    u8 pad0[0xe];
    s16 x;          /* 0xe */
    s16 y;          /* 0x10 */
    u8 pad12[0x1c];
    u8 leftSprite;
    u8 rightSprite;
    u8 titleSprite;
    u8 rankingSprite;
    u8 backSprite;
    u8 pointerSprite;
} ListWindow;

typedef struct ListWindowDesc {
    s16 flags;
    s32 x;
    s32 y;
    s8 graphic;
    s32 graphicX;
    s32 graphicY;
    s32 width;
    s32 height;
    s16 textFill;
    s16 frameFill;
    s16 textTiles;
    u16 frameTiles;
    u16 objTiles;
    s32 callback;
} ListWindowDesc;

typedef struct EggPlace {
    s16 x;
    s16 y;
} EggPlace;

/* EggListTask as EggList_OnCursor sees it */
typedef struct {
    u8 pad0[0x27];
    s8 page;
    u8 window;
    u8 pad29[7];
    s16 characters[16];
    s16 chosen;
} EggListChoice;

typedef struct {
    u8 pad0[0xe];
    s16 x;
    s16 y;
    u8 pad12[0x1c];
    u8 leftSprite;
    u8 rightSprite;
    u8 pad30;
    u8 rankingSprite;
    u8 backSprite;
    u8 pointerSprite;
} ListButtons;

/* ---- the functions of this file ---- */

const EggKind *EggKind_Get(s32 kind);
void EggSize_Task(void);
void Egg_AddValues(EggDigimon *digimon, s32 size, EggDigimon egg);
s16 Egg_DrawSpecies(s16 kind);
s32 Egg_Test(s32 test, s32 value, u8 *digimon, u8 *other);
s32 Digimon_HasParent(s32 species, u8 *digimon);
s32 Digimon_HasGrandparent(s32 species, u8 *digimon);
s32 Egg_RateParent(u8 *digimon);
void EggBook_Task(void);
void EggBook_Close(void);
void FamilyTree_Task(void);
void FamilyTree_OnCursor(s32 unused, s32 spot);
void FamilyTree_ShowMember(u8 windowId, u8 *digimon, s32 member);
void FamilyTree_CreateSprites(u8 windowId, u8 *digimon, u16 *characters, s32 spritePalette);
void FamilyTree_Close(void);
void EggBook_LoadFonts(void);
void EggBook_ReleaseFonts(void);
void EggRanking_Open(s8 palette, s8 spritePalette, u16 flags);
void EggRanking_Task(void);
void EggRanking_OnCursor(s32 spot);
void EggRanking_Sort(s8 *kinds);
void EggRanking_ShowRows(long firstRow, u8 buttonWindow, u8 *rowWindows, s8 *kinds, long *characters);
void EggRanking_ShowCursor(s32 chosen, u8 *rowWindows, s8 graphic);
s32 EggRanking_IsOpen(void);
void EggRanking_Close(void);
void EggInfo_Open(s8 kind, s8 palette, s8 spritePalette, u16 flags);
void EggInfo_Task(void);
void EggInfo_Show(u8 windowId, s32 kind, s32 *picture);
void EggInfo_SetKind(s8 kind);
void EggInfo_Close(void);
void EggList_Task(void);
void EggList_ShowPage(u8 windowId, s32 page, s16 *characters);
void EggList_OnCursor(s32 unused, s32 place);
void EggList_Close(void);
void EggList_RemoveEggs(u8 windowId, s16 *characters);

/* ---- tables and variables (they stand at the end of the file) ---- */

extern const EggPlace gEggListPlaces[16];
extern const EggTestSpecies gEggTestSpecies;
/* s32 offsets, then the texts. The ROM shows the unoptimised code that aligned gives in 0x02037658: loops entered at their
 * test, i * 3 multiplied each time */
extern const u32 gMixedTexts[0x234 / 4] __attribute__((aligned(4)));
extern const EggKind gEggKinds[64];
extern s16 gEggSizePlaces[];
extern s32 gEggMenuTasks[];
extern u8 gNewMoves[40] __attribute__((aligned(32)));

/* ---- functions ---- */

/* 0x02034438 empties the list of used goods */
void FarmActions_Clear(void)
{
    FarmAction *actions = gSaveData.farmActions;
    s32 i;

    for (i = 0; i < FARM_ACTION_COUNT; i++) {
        actions[i].farm = -1;
        actions[i].digimonId = 0;
        actions[i].goodsKind = 0;
        actions[i].result = -1;
    }
}

/* 0x02034470 notes in the first free entry what a Digimon has done with goods; if all eight are taken, it is lost */
void FarmActions_Add(s32 farm, s32 digimonId, s16 goodsKind, s8 result)
{
    FarmAction *actions = gSaveData.farmActions;
    s32 i;

    for (i = 0; i < FARM_ACTION_COUNT; i++) {
        if (actions[i].digimonId == 0) {
            actions[i].farm = farm;
            actions[i].digimonId = digimonId;
            actions[i].goodsKind = goodsKind;
            actions[i].result = result;
            return;
        }
    }
}

/* 0x020344B0 an entry (FarmAction), 0 if it is free or does not exist */
void *FarmActions_Get(s32 index)
{
    FarmAction *action;

    if (index < 0 || index >= FARM_ACTION_COUNT) {
        return NULL;
    }
    action = &gSaveData.farmActions[index];
    if (action->digimonId == 0) {
        action = NULL;
    }
    return action;
}

/* 0x020344E4 forgets all new moves */
void NewMoves_Clear(void)
{
    s32 i;

    for (i = 0; i < MAX_DIGIMON; i++) {
        gNewMoves[i] = 0;
    }
}

/* 0x0203450C notes the moves that the species gets at this level and the Digimon does not have yet. 1 if there is one */
s32 NewMoves_AddForLevel(s32 digimonId, s16 level)
{
    s32 index;
    DigimonMoves *digimon;
    SpeciesMoves *species;
    s32 i;
    s32 j;
    u8 *move;
    s32 found;

    found = 0;
    digimon = Digimon_Find(digimonId);
    if (digimon == 0) {
        return found;
    }
    index = Digimon_FindIndex(digimonId);
    if (index < 0 || index >= MAX_DIGIMON) {
        return 0;
    }
    species = Species_GetRecord(digimon->species);
    if (species == 0) {
        return found;
    }
    for (i = 0; i < 4; i++) {
        if (species->moves[i] == NO_MOVE) {
            continue;
        }
        move = Move_GetRecord(species->moves[i]);
        if (move == 0) {
            return 0;
        }
        if (move[0x18] != level) {      /* the level at which it is learned */
            continue;
        }
        for (j = 0; j < 4; j++) {
            if (digimon->moves[j] == species->moves[i]) {
                break;
            }
        }
        if (j < 4) {
            continue;
        }
        gNewMoves[index] |= 1 << i;
        found = 1;
    }
    return found;
}

/* 0x02034604 has this Digimon a new move */
s32 NewMoves_HasDigimon(s32 digimonId)
{
    s32 i;

    if (digimonId == 0) {
        return 0;
    }
    for (i = 0; i < MAX_DIGIMON; i++) {
        if (digimonId == gSaveData.digimon[i].id) {
            return gNewMoves[i] != 0;
        }
    }
    return 0;
}

/* 0x02034664 has any Digimon a new move */
s32 NewMoves_HasAny(void)
{
    s32 i;

    for (i = 0; i < MAX_DIGIMON; i++) {
        if (gNewMoves[i] != 0) {
            return 1;
        }
    }
    return 0;
}

/* 0x02034698 number of new moves of a Digimon, given by its place in SaveData.digimon */
u32 NewMoves_Count(s32 index)
{
    if (index < 0 || index >= MAX_DIGIMON) {
        return 0;
    }
    return MATH_CountPopulation(gNewMoves[index]);
}

/* 0x020346C8 the new move in one of the four places of the species, NO_MOVE if there is none, MOVE_COUNT if there is no
 * Digimon */
s32 NewMoves_Get(s32 index, s32 slot)
{
    DigimonMoves *digimon;
    SpeciesMoves *species;
    u16 move;
    s32 result;

    if (index < 0 || index >= MAX_DIGIMON) {
        return NO_MOVE;
    }
    if (slot < 0 || slot >= 4) {
        return 0;
    }
    if ((gNewMoves[index] & (1 << slot)) == 0) {
        return NO_MOVE;
    }
    digimon = Digimon_GetByIndex(index);
    if (digimon == NULL) {
        return MOVE_COUNT;
    }
    species = Species_GetRecord(digimon->species);
    if (species == NULL) {
        return MOVE_COUNT;
    }
    move = species->moves[slot];
    result = NO_MOVE;
    if (move != NO_MOVE) {
        result = move;
    }
    return result;
}

/* 0x02034760 row of gEggKinds. kind is an s32, because EggInfo_Show hands over its s32 as it is; only the low half is used */
const EggKind *EggKind_Get(s32 kind)
{
    return &gEggKinds[(s16)kind];
}

/* 0x02034774 starts the task that shows the size (millimetres) and the name of the new egg after Matching */
void EggSize_Start(s16 size, u16 *eggName)
{
    EggSizeTask *task = Task_Create(EggSize_Task, TASK_PRIORITY);

    gEggMenuTasks[TASK_EGG_SIZE] = Task_GetId(task);
    task->step = STEP_OPEN;
    task->wait = 0;
    task->size = size;
    task->eggName = eggName;
}

/* 0x020347BC task: one script for each digit, the point and "cm"; the scripts say with two flags when the name comes and when
 * all is over */
void EggSize_Task(void)
{
    EggSizeTask *task;
    s16 pictures[16];
    s32 step;
    s32 i;
    s32 script;
    s16 rest;

    task = Task_GetCurrent();
    if (task->wait != 0) {
        task->wait--;
        return;
    }
    step = task->step;
    switch (step) {
    case STEP_OPEN:
        Font_LoadSub(FONT_DG, -1, 30);
        task->wait = 346;
        task->step++;
        return;
    case SIZE_STEP_START:
        Flag_Clear(FLAG_EGG_SIZE_DONE);
        Flag_Clear(FLAG_EGG_SIZE_SHOW_NAME);
        Script_Start(235);
        rest = task->size;
        pictures[0] = 11; /* cm */
        pictures[1] = rest % 10;
        pictures[2] = 10; /* the point */
        rest /= 10;
        pictures[3] = rest % 10;
        rest /= 10;
        pictures[4] = rest % 10;
        rest /= 10;
        rest %= 10;
        pictures[5] = rest;
        for (i = 0; i < 6; i++) {
            script = Script_Start(234);
            /* variables of the script: x, y, picture, delay, image */
            Script_SetReg(script, 0, gEggSizePlaces[i]);
            Script_SetReg(script, 1, 144);
            Script_SetReg(script, 2, pictures[i]);
            Script_SetReg(script, 3, i * 10);
            Script_SetReg(script, 5, IMAGE_SIZE_DIGITS);
        }
        task->step = SIZE_STEP_NAME;
        return;
    case SIZE_STEP_NAME:
        if (Flag_Test(FLAG_EGG_SIZE_SHOW_NAME) != 0) {
            task->nameText = SpriteText_CreateSub(task->eggName, 88, 128, 6, 0, 0, FONT_DG, 0);
            task->nameSprite = Sprite_CreateWithAnimSub(IMAGE_EGG_BORN, 72, 128, 7, 0, 1, 0, 1);
            task->nextSprite = Sprite_CreateWithAnimSub(IMAGE_MENU_NEXT, 256, 192, 8, 0, 1, 0, 1);
            Sound_PlayEffect(SOUND_EGG_NAME);
            task->step++;
        }
        return;
    case SIZE_STEP_WAIT:
        if (Flag_Test(FLAG_EGG_SIZE_DONE) != 0) {
            task->step = STEP_CLOSE;
        }
        return;
    case STEP_CLOSE:
        Font_ReleaseSub(FONT_DG);
        Sprite_DeleteSub(task->nameSprite);
        Sprite_DeleteSub(task->nextSprite);
        SpriteText_DeleteSub(task->nameText);
        Task_End(task);
        return;
    }
}

/* 0x02034AF8 the kind of egg that two Digimon give. Of the kinds whose tests are passed, one way round or the other, the
 * smallest order counts, chance decides between equals. With a common result the rare egg comes in 40 of 10000 cases */
s32 Egg_ChooseKind(void *parentA, void *parentB)
{
    u16 orders[64];
    s16 candidates[64];
    u32 i;
    s32 count;
    u32 best;
    const EggKind *kind;
    s32 result;

    for (i = 0; i < EGG_KINDS; i++) {
        orders[i] = NOTHING_FITS;
        kind = EggKind_Get((s16)i);
        if (Egg_Test(kind->testA, 0, parentA, parentB) == 1
            && Egg_Test(kind->testA2, kind->valueA2, parentA, parentB) == 1
            && Egg_Test(kind->testB, 0, parentB, parentA) == 1
            && Egg_Test(kind->testB2, kind->valueB2, parentB, parentA) == 1) {
            orders[i] = kind->order;
        }
        if (Egg_Test(kind->testA, 0, parentB, parentA) == 1
            && Egg_Test(kind->testA2, kind->valueA2, parentB, parentA) == 1
            && Egg_Test(kind->testB, 0, parentA, parentB) == 1
            && Egg_Test(kind->testB2, kind->valueB2, parentA, parentB) == 1) {
            orders[i] = kind->order;
        }
    }
    best = NOTHING_FITS;
    for (i = 0; i < EGG_KINDS; i++) {
        if (orders[i] < best) {
            best = orders[i];
        }
    }
    count = 0;
    for (i = 0; i < EGG_KINDS; i++) {
        if (best == orders[i]) {
            candidates[count] = i;
            count++;
        }
    }
    if (best == ORDER_COMMON && Random_Below(10000) < 40) {
        result = RARE_EGG;
    } else {
        result = Random_Below(count * 100);
        result = candidates[result / 100];
    }
    if (result >= 0 && result < EGG_KINDS) {
        return result;
    }
    return 0;
}

/* 0x02034D00 the egg (DigimonData) hatches: draws its species, makes the record a new Digimon of it and adds a part of the egg's
 * values */
void Egg_Hatch(void *egg)
{
    EggDigimon *digimon = egg;
    s32 species; /* first the kind of the egg */
    const EggKind *kind;
    u8 *hatched;
    s32 drawn;
    EggDigimon copy;
    EggDigimon oldEgg;

    kind = EggKind_Get(digimon->eggKind);
    species = digimon->eggKind;
    hatched = &gSaveData.eggRecords[species].hatched;
    drawn = Egg_DrawSpecies(species);
    if (kind->species[0] == drawn) {
        *hatched |= 1;
    } else if (kind->species[1] == drawn) {
        *hatched |= 2;
    } else if (kind->species[2] == drawn) {
        *hatched |= 4;
    } else if (kind->species[3] == drawn) {
        *hatched |= 8;
    }
    MI_CpuCopy8(digimon, &copy, sizeof(EggDigimon));
    Digimon_Init(drawn, digimon);
    digimon->move2 = NO_MOVE;
    digimon->move3 = NO_MOVE;
    digimon->move4 = NO_MOVE;
    oldEgg = copy;
    Egg_AddValues(digimon, digimon->eggSize, oldEgg);
    digimon->expToNextLevel = Digimon_GetLevelExpById(digimon->id, digimon->level);
    Digimon_ClearFlags(digimon, DIGIMON_MATCHING_EGG);
    Species_SetOwned(drawn);
}

/* 0x02034E2C adds to the values of the hatched Digimon a part of those of the egg: a fifth, and more the larger the egg is. The
 * game has a slip here: a spirit above 999 sets the speed to 999 and stays as it is */
void Egg_AddValues(EggDigimon *digimon, s32 size, EggDigimon egg)
{
    size = (s16)(size / 2 + 2500);
    digimon->hpMax += egg.hpMax / 5 + (size * egg.hpMax * 4) / 100000;
    if (digimon->hpMax > MAX_HP_MP) {
        digimon->hpMax = MAX_HP_MP;
    }
    digimon->hp = digimon->hpMax;
    digimon->mpMax += egg.mpMax / 5 + (size * egg.mpMax * 4) / 100000;
    if (digimon->mpMax > MAX_HP_MP) {
        digimon->mpMax = MAX_HP_MP;
    }
    digimon->mp = digimon->mpMax;
    digimon->attack += egg.attack / 5 + (size * egg.attack * 4) / 100000;
    if (digimon->attack > MAX_STAT) {
        digimon->attack = MAX_STAT;
    }
    digimon->defense += egg.defense / 5 + (size * egg.defense * 4) / 100000;
    if (digimon->defense > MAX_STAT) {
        digimon->defense = MAX_STAT;
    }
    digimon->spirit += egg.spirit / 5 + (size * egg.spirit * 4) / 100000;
    if (digimon->spirit > MAX_STAT) {
        digimon->speed = MAX_STAT;
    }
    digimon->speed += egg.speed / 5 + (size * egg.speed * 4) / 100000;
    if (digimon->speed > MAX_STAT) {
        digimon->speed = MAX_STAT;
    }
    digimon->aptitude += egg.aptitude / 5 + (size * egg.aptitude * 4) / 100000;
    if (digimon->aptitude > MAX_LEVEL) {
        digimon->aptitude = MAX_LEVEL;
    }
}

/* 0x02035088 has the egg (DigimonData) reached all that its kind needs to hatch */
s32 Egg_CanHatch(void *egg)
{
    u8 *digimon = egg;
    s32 result;
    s32 i;
    const EggKind *kind;

    kind = EggKind_Get((s8)digimon[AT_EGG_KIND]);
    result = 1;
    for (i = 0; i < HATCH_TESTS; i++) {
        if (Egg_Test(kind->hatchTests[i], kind->hatchValues[i], digimon, 0) == 0) {
            result = 0;
            break;
        }
    }
    return result;
}

/* 0x020350E4 draws the species that comes out of a kind of egg */
s16 Egg_DrawSpecies(s16 kindNumber)
{
    s32 percent;
    s32 species;
    const EggKind *kind;
    s32 i;

    species = -1;
    percent = Random_Below(10000) / 100;
    kind = EggKind_Get(kindNumber);
    for (i = 0; i < SPECIES_PER_KIND; i++) {
        if (percent < kind->chances[i]) {
            species = kind->species[i];
            break;
        }
    }
    return species;
}

/* 0x0203514C does a Digimon pass a test of gEggKinds; other: its partner, 0 when an egg is asked. Without a partner the tests
 * from 38 on are never passed */
s32 Egg_Test(s32 test, s32 value, u8 *digimon, u8 *other)
{
    s32 passed = 0;
    EggTestSpecies testSpecies = gEggTestSpecies;
    s32 i;
    s32 sum;
    u16 *name;
    u16 *otherName;

    if (digimon == NULL) {
        return 0;
    }

    switch (test) {
    case EGG_TEST_NONE:
        passed = 1;
        break;
    case EGG_TEST_LEVEL:
        if (S16_AT(digimon, AT_LEVEL) >= value) {
            passed = 1;
        }
        break;
    case EGG_TEST_EXP_DRAGON:
        if (S32_AT(digimon, AT_EXP + 4 * FAMILY_DRAGON) >= value) {
            passed = 1;
        }
        break;
    case EGG_TEST_EXP_BEAST:
        if (S32_AT(digimon, AT_EXP + 4 * FAMILY_BEAST) >= value) {
            passed = 1;
        }
        break;
    case EGG_TEST_EXP_AQUAN:
        if (S32_AT(digimon, AT_EXP + 4 * FAMILY_AQUAN) >= value) {
            passed = 1;
        }
        break;
    case EGG_TEST_EXP_BIRD:
        if (S32_AT(digimon, AT_EXP + 4 * FAMILY_BIRD) >= value) {
            passed = 1;
        }
        break;
    case EGG_TEST_EXP_INSECT_PLANT:
        if (S32_AT(digimon, AT_EXP + 4 * FAMILY_INSECT_PLANT) >= value) {
            passed = 1;
        }
        break;
    case EGG_TEST_EXP_MACHINE:
        if (S32_AT(digimon, AT_EXP + 4 * FAMILY_MACHINE) >= value) {
            passed = 1;
        }
        break;
    case EGG_TEST_EXP_DARK:
        if (S32_AT(digimon, AT_EXP + 4 * FAMILY_DARK) >= value) {
            passed = 1;
        }
        break;
    case EGG_TEST_EXP_HOLY:
        if (S32_AT(digimon, AT_EXP + 4 * FAMILY_HOLY) >= value) {
            passed = 1;
        }
        break;
    case EGG_TEST_EXP_ALL:
        sum = S32_AT(digimon, AT_EXP + 4 * FAMILY_DRAGON) + S32_AT(digimon, AT_EXP + 4 * FAMILY_BEAST);
        sum += S32_AT(digimon, AT_EXP + 4 * FAMILY_AQUAN);
        sum += S32_AT(digimon, AT_EXP + 4 * FAMILY_BIRD);
        sum += S32_AT(digimon, AT_EXP + 4 * FAMILY_INSECT_PLANT);
        sum += S32_AT(digimon, AT_EXP + 4 * FAMILY_MACHINE);
        sum += S32_AT(digimon, AT_EXP + 4 * FAMILY_DARK);
        sum += S32_AT(digimon, AT_EXP + 4 * FAMILY_HOLY);
        if (sum >= value) {
            passed = 1;
        }
        break;
    case EGG_TEST_HP:
        if (S32_AT(digimon, AT_HP_MAX) >= value) {
            passed = 1;
        }
        break;
    case EGG_TEST_MP:
        if (S16_AT(digimon, AT_MP_MAX) >= value) {
            passed = 1;
        }
        break;
    case EGG_TEST_ATTACK:
        if (S16_AT(digimon, AT_ATTACK) >= value) {
            passed = 1;
        }
        break;
    case EGG_TEST_DEFENSE:
        if (S16_AT(digimon, AT_DEFENSE) >= value) {
            passed = 1;
        }
        break;
    case EGG_TEST_SPIRIT:
        if (S16_AT(digimon, AT_SPIRIT) >= value) {
            passed = 1;
        }
        break;
    case EGG_TEST_SPEED:
        if (S16_AT(digimon, AT_SPEED) >= value) {
            passed = 1;
        }
        break;
    case EGG_TEST_APTITUDE:
        if (S16_AT(digimon, AT_APTITUDE) >= value) {
            passed = 1;
        }
        break;
    case EGG_TEST_FRIENDSHIP:
        if (S16_AT(digimon, AT_FRIENDSHIP) >= value) {
            passed = 1;
        }
        break;
    case EGG_TEST_FRIENDSHIP_MAX:
        if (S16_AT(digimon, AT_FRIENDSHIP) <= value) {
            passed = 1;
        }
        break;
    case EGG_TEST_DRAGON:
        if (U8_AT(digimon, AT_FAMILY) == FAMILY_DRAGON) {
            passed = 1;
        }
        break;
    case EGG_TEST_BEAST:
        if (U8_AT(digimon, AT_FAMILY) == FAMILY_BEAST) {
            passed = 1;
        }
        break;
    case EGG_TEST_AQUAN:
        if (U8_AT(digimon, AT_FAMILY) == FAMILY_AQUAN) {
            passed = 1;
        }
        break;
    case EGG_TEST_BIRD:
        if (U8_AT(digimon, AT_FAMILY) == FAMILY_BIRD) {
            passed = 1;
        }
        break;
    case EGG_TEST_INSECT_PLANT:
        if (U8_AT(digimon, AT_FAMILY) == FAMILY_INSECT_PLANT) {
            passed = 1;
        }
        break;
    case EGG_TEST_MACHINE:
        if (U8_AT(digimon, AT_FAMILY) == FAMILY_MACHINE) {
            passed = 1;
        }
        break;
    case EGG_TEST_DARK:
        if (U8_AT(digimon, AT_FAMILY) == FAMILY_DARK) {
            passed = 1;
        }
        break;
    case EGG_TEST_HOLY:
        if (U8_AT(digimon, AT_FAMILY) == FAMILY_HOLY) {
            passed = 1;
        }
        break;
    case EGG_TEST_LAZY:
        if (U8_AT(digimon, AT_PERSONALITY) == PERSONALITY_LAZY) {
            passed = 1;
        }
        break;
    case EGG_TEST_ENERGETIC:
        if (U8_AT(digimon, AT_PERSONALITY) == PERSONALITY_ENERGETIC) {
            passed = 1;
        }
        break;
    case EGG_TEST_SCARED:
        if (U8_AT(digimon, AT_PERSONALITY) == PERSONALITY_SCARED) {
            passed = 1;
        }
        break;
    case EGG_TEST_WILD:
        if (U8_AT(digimon, AT_PERSONALITY) == PERSONALITY_WILD) {
            passed = 1;
        }
        break;
    case EGG_TEST_COOL:
        if (U8_AT(digimon, AT_PERSONALITY) == PERSONALITY_COOL) {
            passed = 1;
        }
        break;
    case EGG_TEST_PRISSY:
        if (U8_AT(digimon, AT_PERSONALITY) == PERSONALITY_PRISSY) {
            passed = 1;
        }
        break;
    case EGG_TEST_OBEDIENT:
        if (U8_AT(digimon, AT_PERSONALITY) == PERSONALITY_OBEDIENT) {
            passed = 1;
        }
        break;
    case EGG_TEST_GRACEFUL:
        if (U8_AT(digimon, AT_PERSONALITY) == PERSONALITY_GRACEFUL) {
            passed = 1;
        }
        break;
    case EGG_TEST_SAME_NAME:
        if (other != NULL) {
            name = (u16 *)(digimon + AT_NAME);
            otherName = (u16 *)(other + AT_NAME);
            for (i = 0; name[i] != LETTER_END; i++) {
                if (name[i] != otherName[i]) {
                    break;
                }
            }
            if (name[i] == LETTER_END && otherName[i] == LETTER_END) {
                passed = 1;
            }
        }
        break;
    case EGG_TEST_SAME_PARENT:
        if (other != NULL) {
            if (!Digimon_HasParent(-1, digimon) && !Digimon_HasParent(-1, other)) {
                if (Digimon_HasParent(S16_AT(digimon, AT_PARENT_A), other)
                    || Digimon_HasParent(S16_AT(digimon, AT_PARENT_B), other)) {
                    passed = 1;
                }
            }
        }
        break;
    case EGG_TEST_SAME_GRANDPARENT:
        if (other != NULL) {
            if (!Digimon_HasGrandparent(-1, digimon) && !Digimon_HasGrandparent(-1, other)) {
                if (Digimon_HasGrandparent(S16_AT(digimon, AT_GRANDPARENT_A), other)
                    || Digimon_HasGrandparent(S16_AT(digimon, AT_GRANDPARENT_B), other)
                    || Digimon_HasGrandparent(S16_AT(digimon, AT_GRANDPARENT_C), other)
                    || Digimon_HasGrandparent(S16_AT(digimon, AT_GRANDPARENT_D), other)) {
                    passed = 1;
                }
            }
        }
        break;
    case EGG_TEST_SAME_ANCESTORS:
        if (other != NULL) {
            if (!Digimon_HasParent(-1, digimon) && !Digimon_HasGrandparent(-1, digimon) && !Digimon_HasParent(-1, other)
                && !Digimon_HasGrandparent(-1, other)) {
                if (Digimon_HasParent(S16_AT(digimon, AT_PARENT_A), other)
                    || Digimon_HasParent(S16_AT(digimon, AT_PARENT_B), other)) {
                    if (Digimon_HasGrandparent(S16_AT(digimon, AT_GRANDPARENT_A), other)
                        || Digimon_HasGrandparent(S16_AT(digimon, AT_GRANDPARENT_B), other)
                        || Digimon_HasGrandparent(S16_AT(digimon, AT_GRANDPARENT_C), other)
                        || Digimon_HasGrandparent(S16_AT(digimon, AT_GRANDPARENT_D), other)) {
                        passed = 1;
                    }
                }
            }
        }
        break;
    case EGG_TEST_SPECIES: case 43: case 44: case 45: case 46: case 47: case 48: case 49:
    case 50: case 51: case 52: case 53: case 54: case 55: case 56: case 57:
    case 58: case 59: case 60: case 61: case 62: case 63: case 64: case 65:
    case 66: case 67: case 68: case 69: case 70: case 71:
        if (other != NULL) {
            if (S32_AT(digimon, AT_SPECIES) == testSpecies.species[test - EGG_TEST_SPECIES]) {
                passed = 1;
            }
        }
        break;
    default:
        break;
    }

    return passed;
}

/* 0x020357C8 is the species a parent of the Digimon; -1: is one of its parents unknown */
s32 Digimon_HasParent(s32 species, u8 *digimon)
{
    if (species == S16_AT(digimon, AT_PARENT_A) || species == S16_AT(digimon, AT_PARENT_B)) {
        return 1;
    }
    return 0;
}

/* 0x020357E8 the same for its four grandparents */
s32 Digimon_HasGrandparent(s32 species, u8 *digimon)
{
    if (species == S16_AT(digimon, AT_GRANDPARENT_A) || species == S16_AT(digimon, AT_GRANDPARENT_B)
        || species == S16_AT(digimon, AT_GRANDPARENT_C) || species == S16_AT(digimon, AT_GRANDPARENT_D)) {
        return 1;
    }
    return 0;
}

/* 0x02035818 size of a new egg in millimetres: points for both parents and for the number of matchings so far, then 90 to 110
 * percent of it by chance */
s16 Egg_DrawSize(void *parentA, void *parentB)
{
    s32 matchings = gSaveData.wirelessRecord[4];
    s32 points;

    if (matchings > 999) {
        matchings = 999;
    }
    points = Egg_RateParent(parentA) + Egg_RateParent(parentB) + matchings / 10;
    return (points * 178 * (Random_Below(21) + 90)) / 100;
}

/* 0x020358A0 points of a parent for the size of the egg: 1 to 3 each for HP, MP, attack, defense, spirit, speed and friendship */
s32 Egg_RateParent(u8 *digimon)
{
    s32 points = 0;
    s32 value;

    value = S32_AT(digimon, AT_HP_MAX);
    if (value >= 1200) {
        points += 3;
    } else if (value >= 300) {
        points += 2;
    } else {
        points++;
    }
    value = S16_AT(digimon, AT_MP_MAX);
    if (value >= 1200) {
        points += 3;
    } else if (value >= 300) {
        points += 2;
    } else {
        points++;
    }
    value = S16_AT(digimon, AT_ATTACK);
    if (value >= 300) {
        points += 3;
    } else if (value >= 90) {
        points += 2;
    } else {
        points++;
    }
    value = S16_AT(digimon, AT_DEFENSE);
    if (value >= 300) {
        points += 3;
    } else if (value >= 90) {
        points += 2;
    } else {
        points++;
    }
    value = S16_AT(digimon, AT_SPIRIT);
    if (value >= 300) {
        points += 3;
    } else if (value >= 90) {
        points += 2;
    } else {
        points++;
    }
    value = S16_AT(digimon, AT_SPEED);
    if (value >= 300) {
        points += 3;
    } else if (value >= 90) {
        points += 2;
    } else {
        points++;
    }
    value = S16_AT(digimon, AT_FRIENDSHIP);
    if (value >= 90) {
        points += 3;
    } else if (value >= 60) {
        points += 2;
    } else {
        points++;
    }
    return points;
}

/* 0x02035970 makes the DigiEgg of two Digimon (DigimonData; the names are those of their owners) and enters it in the egg records.
 * Answer: its id, 0 if there is no room */
s32 Egg_Create(s32 kind, s32 size, DigimonData *parentA, u16 *nameA, DigimonData *parentB, u16 *nameB)
{
    u8 *digimon = Digimon_GetByIndex(Digimon_Create(kind));
    EggRecord *record;

    if (digimon == NULL) {
        return 0;
    }
    digimon[AT_EGG_KIND] = kind;
    digimon[AT_STAGE] = STAGE_IN_TRAINING;
    S16_AT(digimon, AT_EGG_SIZE) = size;
    Digimon_AddFlags(digimon, DIGIMON_MATCHING_EGG);
    Lineage_SetParents(digimon, parentA, nameA, parentB, nameB);
    record = &gSaveData.eggRecords[kind];
    record->count++;
    if (record->count > 99) {
        record->count = 99;
    }
    if (record->bestSize < size) {
        record->bestSize = size;
        record->parentSpeciesA = parentA->species;
        record->parentSpeciesB = parentB->species;
    }
    return *(s32 *)digimon;
}

/* 0x02035A2C opens the screen of the DigiEggs */
void EggBook_Open(void)
{
    EggBookTask *task = Task_Create(EggBook_Task, TASK_PRIORITY);

    task->step = STEP_OPEN;
    task->wait = 0;
    gEggMenuTasks[TASK_EGG_BOOK] = Task_GetId(task);
    Menu_SetOpen(MENU_EGG_BOOK);
}

/* 0x02035A68 task: sets up both screens, opens the list of the eggs and closes the screen when the list is closed */
void EggBook_Task(void)
{
    EggBookTask *task;
    u8 graphics[0x18];

    task = Task_GetCurrent();
    if (task->wait != 0) {
        task->wait--;
        return;
    }
    switch (task->step) {
    case STEP_OPEN:
        Palette_LockMain();
        Palette_LockSub();
        Screen_ClearMain();
        Screen_ClearSub();
        reg_GX_POWCNT |= POWCNT_MAIN_ON_TOP;        /* main screen on top */
        Screen_SetMode(4);
        Screen_SetMode(2);
        EggBook_LoadFonts();
        Character_StartMain();
        Character_StartSub();
        Window_SetLayersMain(1, 2);
        Window_SetLayersSub(0, 1);
        task->step++;
        return;
    case BOOK_STEP_BACKGROUND:
        Background_LoadForFrame(GRAPHIC_BOOK_BACKGROUND, graphics);
        task->tilesMain = Background_ShowMain(graphics, 3, NO_TILES, 2, 0, 0, SCREEN_TILES_X, SCREEN_TILES_Y, 0, 0);
        task->tilesSub = Background_ShowSub(graphics, 3, NO_TILES, 0, 0, 0, SCREEN_TILES_X, SCREEN_TILES_Y, 0, 0);
        task->cycleMain = PaletteCycle_StartMain(34, 14, 6, 1, PALETTE_ENDLESS);
        task->cycleSub = PaletteCycle_StartSub(2, 14, 6, 1, PALETTE_ENDLESS);
        task->step++;
        return;
    case BOOK_STEP_LIST:
        EggList_Open(5, 9, 0, 0, EGG_LIST_WITH_INFO | EGG_LIST_NO_DARKENING);
        Palette_FadeInMain(COLORS_BG, 0x100, 0, 0, 4);
        Palette_FadeInMain(COLORS_OBJ, 0x100, 0, 0, 4);
        Palette_FadeInMain(COLORS_OBJ_EXT, 0x300, 0, 0, 4);
        Palette_FadeInSub(COLORS_BG, 0x100, 0, 0, 4);
        Palette_FadeInSub(COLORS_OBJ, 0x100, 0, 0, 4);
        Palette_FadeInSub(COLORS_OBJ_EXT, 0x300, 0, 0, 4);
        Palette_UnlockMain();
        Palette_UnlockSub();
        task->step++;
        return;
    case BOOK_STEP_FADE_IN:
        if (Palette_IsFadingMain(PALETTE_EFFECT_ALL) == 1) {
            return;
        }
        if (Palette_IsFadingSub(PALETTE_EFFECT_ALL) != 1) {
            task->step = STEP_RUN;
        }
        return;
    case STEP_RUN:
        if (EggList_IsOpen() == 0) {
            task->step = STEP_CLOSE;
        }
        return;
    case STEP_CLOSE:
        Palette_FadeOutMain(COLORS_BG, 0x100, 0, 0, 4);
        Palette_FadeOutMain(COLORS_OBJ, 0x100, 0, 0, 4);
        Palette_FadeOutMain(COLORS_OBJ_EXT, 0x300, 0, 0, 4);
        Palette_FadeOutSub(COLORS_BG, 0x100, 0, 0, 4);
        Palette_FadeOutSub(COLORS_OBJ, 0x100, 0, 0, 4);
        Palette_FadeOutSub(COLORS_OBJ_EXT, 0x300, 0, 0, 4);
        task->step++;
        return;
    case STEP_FADE_OUT:
        if (Palette_IsFadingMain(PALETTE_EFFECT_ALL) == 1) {
            return;
        }
        if (Palette_IsFadingSub(PALETTE_EFFECT_ALL) == 1) {
            return;
        }
        EggBook_Close();
        return;
    }
}

/* 0x02035E48 is the screen of the DigiEggs open */
s32 EggBook_IsOpen(void)
{
    s32 open = Menu_IsOpen(MENU_EGG_BOOK);
    return open != 0;
}

/* 0x02035E64 frees all of the screen and ends its task */
void EggBook_Close(void)
{
    EggBookTask *task = Task_GetById(gEggMenuTasks[TASK_EGG_BOOK]);

    EggBook_ReleaseFonts();
    Video_FreeTilesMain(3, task->tilesMain);
    Video_FreeTilesSub(3, task->tilesSub);
    PaletteEffect_EndMain((s8)task->cycleMain);
    PaletteEffect_EndSub((s8)task->cycleSub);
    Character_RemoveAllMain();
    Character_RemoveAllSub();
    Character_StopMain();
    Character_StopSub();
    Task_End(task);
    gEggMenuTasks[TASK_EGG_BOOK] = 0;
    Menu_SetClosed(MENU_EGG_BOOK);
}

/* 0x02035ED8 opens the family tree of a Digimon (DigimonData) */
void FamilyTree_Open(void *digimon, u8 mainPalette, u8 subPalette, u8 iconPaletteMain, u8 iconPaletteSub, u16 flags)
{
    FamilyTreeStart *task = Task_Create(FamilyTree_Task, TASK_PRIORITY);

    task->step = STEP_OPEN;
    task->wait = 0;
    task->digimon = digimon;
    task->mainPalette = mainPalette;
    task->subPalette = subPalette;
    task->iconPaletteMain = iconPaletteMain;
    task->iconPaletteSub = iconPaletteSub;
    task->flags = flags;
    gEggMenuTasks[TASK_FAMILY_TREE] = Task_GetId(task);
}

/* 0x02035F3C task: opens the window of the chosen member (main screen) and the one with the tree (sub screen), waits for the player,
 * closes */
void FamilyTree_Task(void)
{
    FamilyTreeTask *task;
    TreeWindowDesc desc;
    TreeWindow *window;
    s32 i;
    s32 spot;
    u16 character;

    Task_GetById(gEggMenuTasks[TASK_EGG_BOOK]);
    task = Task_GetCurrent();
    Keys_Pressed();
    switch (task->step) {
    case STEP_OPEN:
        Window_SetLayersSub(0, 1);
        if ((task->flags & FAMILY_TREE_OVER_MENU) == 0) {
            EggBook_LoadFonts();
        }
        task->graphicMain = WindowGraphic_LoadMain(GRAPHIC_FAMILY_TREE, NEW_TILES, task->mainPalette);
        task->graphicSub = WindowGraphic_LoadSub(GRAPHIC_FAMILY_TREE, NEW_TILES, task->subPalette);
        task->done = 0;
        task->chosen = NO_MEMBER;
        task->unusedA = 0xffff;
        for (i = 0; i < MEMBER_COUNT; i++) {
            task->characters[i] = NO_CHARACTER;
            task->unusedB[i] = 0xffff;
        }
        task->step++;
        return;
    case TREE_STEP_WINDOWS:
        desc.flags = 0;
        desc.x = 38;
        desc.y = 5;
        desc.graphic = task->graphicMain;
        desc.graphicX = 32;
        desc.graphicY = 0;
        desc.width = 20;
        desc.height = 9;
        desc.textFill = 0;
        desc.frameFill = 0;
        desc.textTiles = 66;
        desc.frameTiles = NO_TILES;
        desc.objTiles = NO_TILES;
        desc.callback = 0;
        task->windowMain = Window_Open(&desc);
        window = Window_Get(task->windowMain);
        window->familyIcon = Sprite_CreateWithAnimMain(IMAGE_FAMILY_ICON, (s16)(window->x * 8 + 32), (s16)(window->y * 8 + 1039),
                                                       task->iconPaletteMain, 0, 0x40, 1, 0);
        desc.flags = WINDOW_SUB;
        desc.x = -32;
        desc.y = 0;
        desc.graphic = task->graphicSub;
        desc.graphicX = 0;
        desc.graphicY = 0;
        desc.width = 31;
        desc.height = 21;
        desc.textFill = 0;
        desc.frameFill = 0;
        desc.textTiles = NO_TILES;
        desc.frameTiles = NO_TILES;
        desc.objTiles = NO_TILES;
        desc.callback = 0;
        task->windowSub = Window_Open(&desc);
        task->step++;
        return;
    case TREE_STEP_DARKEN:
        if ((task->flags & FAMILY_TREE_OVER_MENU) != 0) {
            Script_DarkenSub();     /* the map */
        }
        task->step++;
        return;
    case TREE_STEP_SLIDE:
        if ((task->flags & FAMILY_TREE_OVER_MENU) != 0 && Script_IsFadingMain() == 1) { /* still becoming darker */
            return;
        }
        Window_SlideTo(task->windowMain, 6, 5, 2, 0);
        Window_SlideTo(task->windowSub, 0, 0, 2, 0);
        task->step++;
        return;
    case TREE_STEP_SHOW:
        if (Window_IsMoving(task->windowMain) != 0 || Window_IsMoving(task->windowSub) != 0) {
            return;
        }
        FamilyTree_ShowMember(task->windowMain, task->digimon, 0);
        FamilyTree_CreateSprites(task->windowSub, task->digimon, task->characters, task->iconPaletteSub);
        task->cursor = Cursor_Create(CURSOR_NO_WRAP_X | CURSOR_NO_WRAP_Y, 0, FamilyTree_OnCursor);
        for (i = 0; i < MEMBER_COUNT; i++) {
            character = task->characters[i];
            if (character != NO_CHARACTER) {
                spot = Cursor_AddCharacter(character, 0, task->cursor);
                task->memberOfSpot[spot] = i;
            }
        }
        task->step = STEP_RUN;
        return;
    case STEP_RUN:
        if (task->done != 0) {
            task->step = STEP_CLOSE;
        }
        return;
    case STEP_CLOSE:
        if ((task->flags & FAMILY_TREE_OVER_MENU) != 0) {
            Script_BrightenSub();
        }
        task->step++;
        return;
    case STEP_FADE_OUT:
        if ((task->flags & FAMILY_TREE_OVER_MENU) != 0 && Script_IsFadingMain() == 1) {
            return;
        }
        FamilyTree_Close();
        return;
    }
}

/* 0x02036330 called by the cursor: lets the chosen member blink and shows it; B or the back button ends the screen */
void FamilyTree_OnCursor(s32 unused, s32 spot)
{
    Rect16 box;
    FamilyTreeTask *task;
    u32 keys;
    u8 *window;
    s32 oldSpot;

    task = Task_GetById(gEggMenuTasks[TASK_FAMILY_TREE]);
    keys = Keys_Pressed();
    Keys_Repeated();
    window = Window_Get(task->windowSub);
    oldSpot = task->chosen;
    if (oldSpot != spot) {
        if (oldSpot != -1) {
            Character_StopBlinkSub(task->characters[(s8)task->memberOfSpot[oldSpot]]);
        }
        Character_BlinkSub(task->characters[(s8)task->memberOfSpot[spot]], BLINK_LIGHT);
        FamilyTree_ShowMember(task->windowMain, task->digimon, (s8)task->memberOfSpot[spot]);
        box = Character_GetBoxSub(task->characters[(s8)task->memberOfSpot[spot]]);
        Sprite_SetPosSub(window[AT_WINDOW_SPRITES + 12], box.x + box.w / 2 + 8, box.y); /* the pointer */
        task->chosen = spot;
    }
    if ((keys & KEY_B) != 0 || Sprite_IsTapped(window[AT_WINDOW_SPRITES + 11]) != 0) { /* the back button */
        Sound_PlayEffect(SOUND_CANCEL);
        task->done = 1;
    }
}

/* 0x0203642C shows owner's name, species and family of a member of the tree (0 to 6). Parents and grandparents have another frame */
void FamilyTree_ShowMember(u8 windowId, u8 *digimon, s32 member)
{
    MemberWindow *window;
    u16 nameBuffer[16];
    Rect16 frame;
    u16 *name;
    s32 family;
    u16 *speciesName;
    u16 species;
    Ancestor *ancestor;

    ancestor = 0;
    window = Window_Get(windowId);
    switch (member) {
    case 0:
        Name_FromBytes(nameBuffer, digimon + AT_OWNER);
        species = *(u32 *)(digimon + AT_SPECIES);
        break;
    case 1:
        ancestor = (Ancestor *)(digimon + AT_PARENT_A);
        break;
    case 2:
        ancestor = (Ancestor *)(digimon + AT_PARENT_B);
        break;
    case 3:
        ancestor = (Ancestor *)(digimon + AT_GRANDPARENT_A);
        break;
    case 4:
        ancestor = (Ancestor *)(digimon + AT_GRANDPARENT_B);
        break;
    case 5:
        ancestor = (Ancestor *)(digimon + AT_GRANDPARENT_C);
        break;
    case 6:
        ancestor = (Ancestor *)(digimon + AT_GRANDPARENT_D);
        break;
    }
    if (member != 0) {
        Name_FromBytes(nameBuffer, ancestor->name);
        species = ancestor->species;
    }
    name = nameBuffer;
    speciesName = Species_GetName(species);
    frame.x = 32;
    if (member < 1) {
        frame.y = 0;
    } else if (member < 3) {
        frame.y = 9;
    } else {
        frame.y = 12;
    }
    frame.w = 20;
    frame.h = 2;
    Window_DrawFrameGraphic(windowId, WINDOW_OWN_GRAPHIC, frame, 0, 0);
    Window_DrawText(windowId, 10, 3, 5, 2, name, 0, FONT_00, DRAW_WHITE);
    Window_DrawText(windowId, 7, 5, 8, 2, speciesName, 10, FONT_DG, DRAW_NORMAL);
    Sprite_SetPosMain(window->familyIcon, window->x * 8 + 32, window->y * 8 + 56);
    family = Species_GetFamily(species);
    Sprite_SetAnimMain(window->familyIcon, family, ANIM_FOREVER);
}

/* 0x02036608 makes the characters of the members that exist, their family icons and what else stands in the tree. The sprites of
 * the window: 0 to 6 the family icons, 7 to 9 the lines, 10 title, 11 back button, 12 pointer */
void FamilyTree_CreateSprites(u8 windowId, u8 *digimon, u16 *characters, s32 spritePalette)
{
    s16 scrollX[2];
    s16 scrollY[2];
    u8 *window;
    s32 top;
    s32 left;
    u16 iconPalette;
    s32 i;
    u8 *character;

    Map_GetScrollSub(scrollX, scrollY, 0, 0);
    window = Window_Get(windowId);
    left = (s16)(scrollX[1] + S16_AT(window, AT_WINDOW_X) * 8);
    top = (s16)(scrollY[1] + S16_AT(window, AT_WINDOW_Y) * 8);
    characters[0] = Character_CreateSub(Species_GetCharacter(S32_AT(digimon, AT_SPECIES)), left + 231, top + 104, 32);

    iconPalette = spritePalette;
    window[AT_WINDOW_SPRITES] =
        Sprite_CreateWithAnimSub(IMAGE_FAMILY_ICON, (s16)(S16_AT(window, AT_WINDOW_X) * 8 + 207),
                                 (s16)(S16_AT(window, AT_WINDOW_Y) * 8 + 108), iconPalette, 0, 0x40, 1,
                                 U8_AT(digimon, AT_FAMILY));

    if (S16_AT(digimon, AT_PARENT_A) != -1) {
        characters[1] = Character_CreateSub(Species_GetCharacter(S16_AT(digimon, AT_PARENT_A)), left + 168, top + 64, 33);
        window[AT_WINDOW_SPRITES + 1] =
            Sprite_CreateWithAnimSub(IMAGE_FAMILY_ICON, (s16)(S16_AT(window, AT_WINDOW_X) * 8 + 143),
                                     (s16)(S16_AT(window, AT_WINDOW_Y) * 8 + 68), iconPalette, 0, 0x40, 1,
                                     Species_GetFamily(S16_AT(digimon, AT_PARENT_A)));

        characters[2] = Character_CreateSub(Species_GetCharacter(S16_AT(digimon, AT_PARENT_B)), left + 136, top + 144, 34);
        window[AT_WINDOW_SPRITES + 2] =
            Sprite_CreateWithAnimSub(IMAGE_FAMILY_ICON, (s16)(S16_AT(window, AT_WINDOW_X) * 8 + 111),
                                     (s16)(S16_AT(window, AT_WINDOW_Y) * 8 + 148), iconPalette, 0, 0x40, 1,
                                     Species_GetFamily(S16_AT(digimon, AT_PARENT_B)));

        window[AT_WINDOW_SPRITES + 7] =
            Sprite_CreateWithAnimSub(IMAGE_TREE_LINES, 216, 96, (u16)(spritePalette + 1), 0, 0x42, 1, 1);
    }

    if (S16_AT(digimon, AT_GRANDPARENT_A) != -1) {
        characters[3] = Character_CreateSub(Species_GetCharacter(S16_AT(digimon, AT_GRANDPARENT_A)), left + 96, top + 48, 35);
        window[AT_WINDOW_SPRITES + 3] =
            Sprite_CreateWithAnimSub(IMAGE_FAMILY_ICON, (s16)(S16_AT(window, AT_WINDOW_X) * 8 + 71),
                                     (s16)(S16_AT(window, AT_WINDOW_Y) * 8 + 52), iconPalette, 0, 0x40, 1,
                                     Species_GetFamily(S16_AT(digimon, AT_GRANDPARENT_A)));

        characters[4] = Character_CreateSub(Species_GetCharacter(S16_AT(digimon, AT_GRANDPARENT_B)), left + 64, top + 80, 36);
        window[AT_WINDOW_SPRITES + 4] =
            Sprite_CreateWithAnimSub(IMAGE_FAMILY_ICON, (s16)(S16_AT(window, AT_WINDOW_X) * 8 + 39),
                                     (s16)(S16_AT(window, AT_WINDOW_Y) * 8 + 84), iconPalette, 0, 0x40, 1,
                                     Species_GetFamily(S16_AT(digimon, AT_GRANDPARENT_B)));

        window[AT_WINDOW_SPRITES + 8] =
            Sprite_CreateWithAnimSub(IMAGE_TREE_LINES, 152, 56, (u16)(spritePalette + 1), 0, 0x42, 1, 0);
    }

    if (S16_AT(digimon, AT_GRANDPARENT_C) != -1) {
        characters[5] = Character_CreateSub(Species_GetCharacter(S16_AT(digimon, AT_GRANDPARENT_C)), left + 64, top + 128, 37);
        window[AT_WINDOW_SPRITES + 5] =
            Sprite_CreateWithAnimSub(IMAGE_FAMILY_ICON, (s16)(S16_AT(window, AT_WINDOW_X) * 8 + 39),
                                     (s16)(S16_AT(window, AT_WINDOW_Y) * 8 + 132), iconPalette, 0, 0x40, 1,
                                     Species_GetFamily(S16_AT(digimon, AT_GRANDPARENT_C)));

        characters[6] = Character_CreateSub(Species_GetCharacter(S16_AT(digimon, AT_GRANDPARENT_D)), left + 32, top + 160, 38);
        window[AT_WINDOW_SPRITES + 6] =
            Sprite_CreateWithAnimSub(IMAGE_FAMILY_ICON, (s16)(S16_AT(window, AT_WINDOW_X) * 8 + 7),
                                     (s16)(S16_AT(window, AT_WINDOW_Y) * 8 + 164), iconPalette, 0, 0x40, 1,
                                     Species_GetFamily(S16_AT(digimon, AT_GRANDPARENT_D)));

        window[AT_WINDOW_SPRITES + 9] =
            Sprite_CreateWithAnimSub(IMAGE_TREE_LINES, 120, 136, (u16)(spritePalette + 1), 0, 0x42, 1, 0);
    }

    for (i = 0; i < MEMBER_COUNT; i++) {
        if (characters[i] != NO_CHARACTER) {
            character = Character_GetSub(characters[i]);
            U16_AT(character, AT_CHARACTER_PRIORITY) = 1;
            U16_AT(character, AT_CHARACTER_ORDER) = 65;
        }
    }

    window[AT_WINDOW_SPRITES + 10] =
        Sprite_CreateWithAnimSub(IMAGE_TREE_TITLE, 160, 8, (u16)(spritePalette + 2), 0, 0x42, 1, 0);
    window[AT_WINDOW_SPRITES + 11] = Sprite_CreateWithAnimSub(IMAGE_BACK, 208, 192, (u16)(spritePalette + 3), 0, 0, 0, 0);
    window[AT_WINDOW_SPRITES + 12] =
        Sprite_CreateWithAnimSub(IMAGE_POINTER, OFFSCREEN, OFFSCREEN, (u16)(spritePalette + 4), 0, 0, 0, 0);
}

/* 0x02036C80 is the family tree open. The list of the eggs keeps its task in the same variable */
s32 FamilyTree_IsOpen(void)
{
    return gEggMenuTasks[TASK_FAMILY_TREE] != 0;
}

/* 0x02036C9C frees all of the family tree and ends its task */
void FamilyTree_Close(void)
{
    FamilyTreeTask *task = Task_GetById(gEggMenuTasks[TASK_FAMILY_TREE]);
    s32 i;

    Cursor_End(task->cursor);
    for (i = 0; i < MEMBER_COUNT; i++) {
        u16 character = task->characters[i];

        if (character != NO_CHARACTER) {
            Character_RemoveSub(character);
        }
    }
    Character_StopBlinkSub(task->characters[task->chosen]);
    Window_Close(task->windowMain);
    Window_Close(task->windowSub);
    Graphic_Release(task->graphicMain);
    Graphic_Release(task->graphicSub);
    if ((task->flags & FAMILY_TREE_OVER_MENU) == 0) {
        EggBook_ReleaseFonts();
    }
    Task_End(task);
    gEggMenuTasks[TASK_FAMILY_TREE] = 0;
}

/* 0x02036D40 loads the fonts of these screens; the family tree uses it too */
void EggBook_LoadFonts(void)
{
    Font_LoadMain(FONT_S, -1, 31);
    Font_LoadMain(FONT_S2, -1, 15);
    Font_LoadMain(FONT_B00, -1, 15);
    Font_LoadMain(FONT_DG, -1, 15);
    Font_LoadMain(FONT_00, -1, 15);
    Font_LoadSub(FONT_S, -1, 31);
    Font_LoadSub(FONT_S2, -1, 15);
    Font_LoadSub(FONT_B00, -1, 15);
    Font_LoadSub(FONT_DG, -1, 15);
    Font_LoadSub(FONT_00, -1, 15);
}

/* 0x02036DE8 releases them */
void EggBook_ReleaseFonts(void)
{
    Font_ReleaseMain(FONT_S);
    Font_ReleaseMain(FONT_S2);
    Font_ReleaseMain(FONT_B00);
    Font_ReleaseMain(FONT_DG);
    Font_ReleaseMain(FONT_00);
    Font_ReleaseSub(FONT_S);
    Font_ReleaseSub(FONT_S2);
    Font_ReleaseSub(FONT_B00);
    Font_ReleaseSub(FONT_DG);
    Font_ReleaseSub(FONT_00);
}

/* 0x02036E40 opens the ranking of the largest eggs on the sub screen, if it is not open */
void EggRanking_Open(s8 palette, s8 spritePalette, u16 flags)
{
    EggRankingStart *task;

    if (Menu_IsOpen(MENU_EGG_RANKING) == 1) {
        return;
    }
    task = Task_Create(EggRanking_Task, TASK_PRIORITY);
    task->step = STEP_OPEN;
    task->wait = 0;
    task->palette = palette;
    task->spritePalette = spritePalette;
    task->flags = flags;
    gEggMenuTasks[TASK_EGG_RANKING] = Task_GetId(task);
    Menu_SetOpen(MENU_EGG_RANKING);
}

/* 0x02036EA4 task: a window for title and buttons and one for each of the three visible rows; opens EggInfo for the chosen egg */
void EggRanking_Task(void)
{
    EggRankingTask *task;
    RankingWindowDesc desc;
    s32 i;
    s32 j;
    u8 *window;

    task = Task_GetCurrent();
    if (task->wait != 0) {
        task->wait--;
        return;
    }
    switch (task->step) {
    case STEP_OPEN:
        task->firstRow = 0;
        task->row = 0;
        task->result = 0;
        task->graphic = WindowGraphic_LoadSub(GRAPHIC_EGG_INFO, NEW_TILES, task->palette);
        Font_LoadSub(FONT_B01, -1, 14);
        for (i = 0; i < RANKING_ROWS; i++) {
            for (j = 0; j < 3; j++) {
                task->characters[i][j] = -1;
            }
        }

        desc.flags = WINDOW_SUB;
        desc.x = 4;
        desc.y = 0;
        desc.graphic = task->graphic;
        desc.graphicX = 4;
        desc.graphicY = 24;
        desc.width = 25;
        desc.height = 3;
        desc.textFill = 0;
        desc.frameFill = 0;
        desc.textTiles = NO_TILES;
        desc.frameTiles = NO_TILES;
        desc.objTiles = NO_TILES;
        desc.callback = 0;
        task->buttonWindow = Window_Open(&desc);
        window = Window_Get(task->buttonWindow);

        window[AT_WINDOW_SPRITES] =
            Sprite_CreateWithAnimSub(IMAGE_UP_DOWN, 120, 1023, (u16)(task->spritePalette + 2), 0, 0, 0, 0);
        window[AT_WINDOW_SPRITES + 1] =
            Sprite_CreateWithAnimSub(IMAGE_UP_DOWN, 120, 1143, (u16)(task->spritePalette + 2), 0, 0, 0, 1);
        window[AT_WINDOW_SPRITES + 2] =
            Sprite_CreateWithAnimSub(IMAGE_BACK, 0, 192, (u16)(task->spritePalette + 3), 0, 0, 0, 0);

        for (i = 0; i < RANKING_ROWS; i++) {
            desc.flags = WINDOW_SUB;
            desc.x = 0;
            desc.y = (i * 40 + 32) / 8;
            desc.graphic = task->graphic;
            desc.graphicX = 0;
            desc.graphicY = 33;
            desc.width = 32;
            desc.height = 5;
            desc.textFill = 0;
            desc.frameFill = 0;
            desc.textTiles = 16;
            desc.frameTiles = NO_TILES;
            desc.objTiles = NO_TILES;
            desc.callback = 0;
            task->rowWindows[i] = Window_Open(&desc);
            window = Window_Get(task->rowWindows[i]);
            window[AT_WINDOW_SPRITES] =
                Sprite_CreateWithAnimSub(IMAGE_PLACE, OFFSCREEN, OFFSCREEN, task->spritePalette, 0, 0, 0, 0);
            window[AT_WINDOW_SPRITES + 1] =
                Sprite_CreateWithAnimSub(IMAGE_FAMILY_ICON, OFFSCREEN, OFFSCREEN, (u16)(task->spritePalette + 1), 0, 0, 0, 0);
            window[AT_WINDOW_SPRITES + 2] =
                Sprite_CreateWithAnimSub(IMAGE_FAMILY_ICON, OFFSCREEN, OFFSCREEN, (u16)(task->spritePalette + 1), 0, 0, 0, 0);
        }

        EggRanking_Sort(task->kinds);
        EggRanking_ShowRows(task->firstRow, task->buttonWindow, task->rowWindows, task->kinds, task->characters[0]);
        EggRanking_ShowCursor(task->row, task->rowWindows, task->graphic);
        task->paletteCycle = PaletteCycle_StartSub((s16)(task->palette * 16 + 9), 4, 8, 1, PALETTE_ENDLESS);
        task->step++;
        break;
    case RANKING_STEP_CURSOR:
        task->cursor = Cursor_Create(CURSOR_SILENT | CURSOR_NO_WRAP_X | CURSOR_NO_WRAP_Y, 0, EggRanking_OnCursor);
        Cursor_AddRect(0, 32, SCREEN_WIDTH, 40, 0, task->cursor);
        Cursor_AddRect(0, 72, SCREEN_WIDTH, 40, 0, task->cursor);
        Cursor_AddRect(0, 112, SCREEN_WIDTH, 40, 0, task->cursor);
        EggInfo_Open(task->kinds[0], 5, 0, 0);
        task->step = STEP_RUN;
        break;
    case STEP_RUN:
        if (task->result == LIST_BACK) {
            task->step = STEP_CLOSE;
        }
        break;
    case STEP_CLOSE:
        EggInfo_Close();
        EggRanking_Close();
        break;
    }
}

/* 0x02037334 called by the cursor: up and down go one place, left and right two; draws what changed and tells EggInfo */
void EggRanking_OnCursor(s32 spot)
{
    u32 keys;
    u32 repeated;
    EggRankingTask *task;
    u8 *window;
    s32 oldFirstRow;
    s32 oldRow;

    keys = Keys_Pressed();
    repeated = Keys_Repeated();
    Keys_Held();
    task = Task_GetById(gEggMenuTasks[TASK_EGG_RANKING]);
    window = Window_Get(task->buttonWindow);
    oldFirstRow = task->firstRow;
    oldRow = task->row;
    if ((keys & KEY_B) != 0 || Sprite_IsTapped(window[AT_WINDOW_SPRITES + 2]) != 0) {
        Sound_PlayEffect(SOUND_CANCEL);
        task->result = LIST_BACK;
        return;
    }
    if (repeated & KEY_UP) {
        task->row--;
        if (task->row < 0) {
            task->row = 0;
            task->firstRow--;
            if (task->firstRow < 0) {
                task->firstRow = 0;
            }
        }
    } else if (repeated & KEY_LEFT) {
        task->firstRow -= RANKING_STEP;
        if (task->firstRow < 0) {
            task->firstRow = 0;
        }
    } else if (repeated & KEY_DOWN) {
        task->row++;
        if (task->row > RANKING_ROWS - 1) {
            task->row = RANKING_ROWS - 1;
            task->firstRow++;
            if (task->firstRow > RANKING_LAST_FIRST) {
                task->firstRow = RANKING_LAST_FIRST;
            }
        }
    } else if (repeated & KEY_RIGHT) {
        task->firstRow += RANKING_STEP;
        if (task->firstRow > RANKING_LAST_FIRST) {
            task->firstRow = RANKING_LAST_FIRST;
        }
    } else if (Sprite_IsTapped(window[AT_WINDOW_SPRITES]) != 0) {
        task->firstRow--;
        if (task->firstRow < 0) {
            task->firstRow = 0;
        }
    } else if (Sprite_IsTapped(window[AT_WINDOW_SPRITES + 1]) != 0) {
        task->firstRow++;
        if (task->firstRow > RANKING_LAST_FIRST) {
            task->firstRow = RANKING_LAST_FIRST;
        }
    } else if (spot != -1) {
        task->row = spot;
    }
    if (task->firstRow != oldFirstRow) {
        EggRanking_ShowRows(task->firstRow, task->buttonWindow, task->rowWindows, task->kinds, task->characters[0]);
    }
    if (task->row != oldRow) {
        EggRanking_ShowCursor(task->row, task->rowWindows, task->graphic);
    }
    if (task->firstRow == oldFirstRow && task->row == oldRow) {
        return;
    }
    Sound_PlayEffect(SOUND_CURSOR);
    EggInfo_SetKind(task->kinds[task->firstRow + task->row]);
}

/* 0x02037560 the ten kinds with the largest eggs, -1 where there are not that many */
void EggRanking_Sort(s8 *kinds)
{
    KindSize sorted[64];
    KindSize *unused;
    s32 i;
    EggRecord *records;
    s32 start;
    s32 j;
    s32 place;

    records = gSaveData.eggRecords;
    unused = sorted;
    for (i = 0; i < EGG_KINDS; i++) {
        sorted[i].kind = i;
        if (records[i].count != 0) {
            sorted[i].size = records[i].bestSize;
        } else {
            sorted[i].size = 0;
        }
    }
    for (start = 0; start < EGG_KINDS - 2; start++) {
        for (j = EGG_KINDS - 1; j > start; j--) {
            if (sorted[j].size > sorted[j - 1].size) {
                s16 swap = sorted[j - 1].kind;

                sorted[j - 1].kind = sorted[j].kind;
                sorted[j].kind = swap;
                swap = sorted[j - 1].size;
                sorted[j - 1].size = sorted[j].size;
                sorted[j].size = swap;
            }
        }
    }
    for (place = 0; place < RANKING_COUNT; place++) {
        if (sorted[place].size != 0) {
            kinds[place] = sorted[place].kind;
        } else {
            kinds[place] = -1;
        }
    }
}

/* 0x02037658 draws the three visible rows: place, egg, both parents of the largest egg with their families, its size. An arrow
 * that has nothing to do goes outside the screen */
void EggRanking_ShowRows(long firstRow, u8 buttonWindow, u8 *rowWindows, s8 *kinds, long *characters)
{
    long i;
    long k;
    RankingWindow *window;
    EggRecord *record;
    RankingCharacter *character;
    s16 scrollX[2];
    s16 scrollY[2];
    u16 number[16];

    Window_FillText(rowWindows[0], WINDOW_ALL, WINDOW_ALL, WINDOW_ALL, WINDOW_ALL, WINDOW_FILL);
    Window_FillText(rowWindows[1], WINDOW_ALL, WINDOW_ALL, WINDOW_ALL, WINDOW_ALL, WINDOW_FILL);
    Window_FillText(rowWindows[2], WINDOW_ALL, WINDOW_ALL, WINDOW_ALL, WINDOW_ALL, WINDOW_FILL);
    window = Window_Get(buttonWindow);
    Map_GetScrollSub(scrollX, scrollY, 0, 0);
    if (firstRow < 1) {
        Sprite_SetPosSub(window->sprite0, 120, 1023);
    } else {
        Sprite_SetPosSub(window->sprite0, 120, 24);
    }
    if (firstRow > RANKING_LAST_FIRST - 1) {
        Sprite_SetPosSub(window->sprite1, 120, 1143);
    } else {
        Sprite_SetPosSub(window->sprite1, 120, 144);
    }

    for (i = 0; i < 3; i++) {
        for (k = 0; k < 3; k++) {
            if (characters[i * 3 + k] != -1) {
                Character_RemoveSub(characters[i * 3 + k]);
                characters[i * 3 + k] = -1;
            }
        }
    }

    for (i = 0; i < 3; i++) {
        window = Window_Get(rowWindows[i]);
        record = &gSaveData.eggRecords[kinds[firstRow + i]];
        Sprite_SetPosSub(window->sprite0, window->x * 8 + 8, window->y * 8);
        Sprite_SetAnimSub(window->sprite0, firstRow + i + 1, ANIM_FOREVER);
        if (record->count != 0) {
            characters[i * 3] =
                Character_CreateSub(kinds[firstRow + i] + CHARACTER_FIRST_EGG, scrollX[1] + (window->x * 8 + 48),
                                    scrollY[1] + (window->y * 8 + 32), i * 3 + 16);
            character = Character_GetSub(characters[i * 3]);
            character->order = 65;
            character->priority = 1;

            characters[i * 3 + 1] =
                Character_CreateSub(Species_GetCharacter(record->parentSpeciesA), scrollX[1] + (window->x * 8 + 184),
                                    scrollY[1] + (window->y * 8 + 36), i * 3 + 17);
            character = Character_GetSub(characters[i * 3 + 1]);
            character->order = 65;
            character->priority = 1;
            Sprite_SetPosSub(window->sprite1, window->x * 8 + 160, window->y * 8 + 36);
            Sprite_SetAnimSub(window->sprite1, Species_GetFamily(record->parentSpeciesA), ANIM_FOREVER);

            characters[i * 3 + 2] =
                Character_CreateSub(Species_GetCharacter(record->parentSpeciesB), scrollX[1] + (window->x * 8 + 232),
                                    scrollY[1] + (window->y * 8 + 36), i * 3 + 18);
            character = Character_GetSub(characters[i * 3 + 2]);
            character->order = 65;
            character->priority = 1;
            Sprite_SetPosSub(window->sprite2, window->x * 8 + 208, window->y * 8 + 36);
            Sprite_SetAnimSub(window->sprite2, Species_GetFamily(record->parentSpeciesB), ANIM_FOREVER);

            Text_FromNumber(record->bestSize, 4, number, 0);
            Window_DrawText(rowWindows[i], 8, 1, 8, 2, number, 0, FONT_B01, DRAW_FIXED_WIDTH);
        } else {
            characters[i * 3] = Character_CreateSub(CHARACTER_UNSEEN_A, OFFSCREEN, OFFSCREEN, i * 3 + 16);
            characters[i * 3 + 1] = Character_CreateSub(CHARACTER_UNSEEN_B, OFFSCREEN, OFFSCREEN, i * 3 + 17);
            characters[i * 3 + 2] = Character_CreateSub(CHARACTER_UNSEEN_C, OFFSCREEN, OFFSCREEN, i * 3 + 18);
            Window_DrawText(rowWindows[i], 8, 1, 8, 2, Text_Get(gMixedTexts, MIXED_TEXT_NO_SIZE), 0, FONT_B01, DRAW_NORMAL);
            Sprite_SetPosSub(window->sprite1, OFFSCREEN, OFFSCREEN);
            Sprite_SetPosSub(window->sprite2, OFFSCREEN, OFFSCREEN);
        }
    }
}

/* 0x02037B28 gives the chosen row its own frame and the two others the normal one */
void EggRanking_ShowCursor(s32 chosen, u8 *rowWindows, s8 graphic)
{
    s32 i;

    for (i = 0; i < RANKING_ROWS; i++) {
        Rect16 frame;

        Window_Get(rowWindows[i]);
        if (chosen == i) {
            frame.y = 28;
        } else {
            frame.y = 33;
        }
        frame.x = 0;
        frame.w = 32;
        frame.h = 5;
        Window_DrawFrameGraphic(rowWindows[i], graphic, frame, 0, 0);
        Window_Redraw(rowWindows[i]);
    }
}

/* 0x02037BCC is the ranking open */
s32 EggRanking_IsOpen(void)
{
    s32 open = Menu_IsOpen(MENU_EGG_RANKING);
    return open != 0;
}

/* 0x02037BE8 frees all of the ranking and ends its task */
void EggRanking_Close(void)
{
    EggRankingTask *task;
    s32 i;
    s32 j;

    if (Menu_IsOpen(MENU_EGG_RANKING) == 0) {
        return;
    }
    task = Task_GetById(gEggMenuTasks[TASK_EGG_RANKING]);
    Cursor_End(task->cursor);
    for (i = 0; i < 3; i++) {
        for (j = 0; j < 3; j++) {
            if (task->characters[i][j] != -1) {
                Character_RemoveSub(task->characters[i][j]);
            }
        }
    }
    Window_Close(task->buttonWindow);
    Window_Close(task->rowWindows[0]);
    Window_Close(task->rowWindows[1]);
    Window_Close(task->rowWindows[2]);
    Graphic_Release(task->graphic);
    Font_ReleaseSub(FONT_B01);
    PaletteEffect_EndSub((s8)task->paletteCycle);
    Task_End(task);
    gEggMenuTasks[TASK_EGG_RANKING] = 0;
    Menu_SetClosed(MENU_EGG_RANKING);
}

/* 0x02037CB4 opens the page of a kind of egg on the main screen; if it is open, it changes to that kind. flags: always 0, nobody
 * reads them */
void EggInfo_Open(s8 kind, s8 palette, s8 spritePalette, u16 flags)
{
    EggInfoTask *task;

    if (Menu_IsOpen(MENU_EGG_INFO) != 0) {
        EggInfo_SetKind(kind);
        return;
    }
    task = Task_Create(EggInfo_Task, TASK_PRIORITY);
    task->step = STEP_OPEN;
    task->wait = 0;
    task->palette = palette;
    task->spritePalette = spritePalette;
    task->kind = kind;
    task->flags = flags;
    gEggMenuTasks[TASK_EGG_INFO] = Task_GetId(task);
    Menu_SetOpen(MENU_EGG_INFO);
}

/* 0x02037D2C task: opens the window, then draws it again whenever EggInfo_SetKind asks for it */
void EggInfo_Task(void)
{
    EggInfoTask *task;
    InfoWindowDesc desc;
    u8 *window;
    s32 unused;
    s32 step;

    task = Task_GetCurrent();
    if (task->wait != 0) {
        task->wait--;
        return;
    }
    step = task->step;
    switch (step) {
    case STEP_OPEN:
        task->graphic = WindowGraphic_LoadMain(GRAPHIC_EGG_INFO, NEW_TILES, task->palette);
        desc.flags = 0;
        desc.x = 0;
        desc.y = 0;
        desc.graphic = task->graphic;
        desc.graphicX = 0;
        desc.graphicY = 0;
        desc.width = SCREEN_TILES_X;
        desc.height = SCREEN_TILES_Y;
        desc.textFill = 0;
        desc.frameFill = 0;
        desc.textTiles = 288;
        desc.frameTiles = NO_TILES;
        desc.objTiles = NO_TILES;
        desc.callback = 0;
        task->window = Window_Open(&desc);
        window = Window_Get(task->window);
        window[AT_WINDOW_SPRITES] =
            Sprite_CreateWithAnimMain(IMAGE_FAMILY_ICON, OFFSCREEN, OFFSCREEN, task->spritePalette, 0, 0, 0, 0);
        window[AT_WINDOW_SPRITES + 1] =
            Sprite_CreateWithAnimMain(IMAGE_FAMILY_ICON, OFFSCREEN, OFFSCREEN, task->spritePalette, 0, 0, 0, 0);
        window[AT_WINDOW_SPRITES + 2] =
            Sprite_CreateWithAnimMain(IMAGE_FAMILY_ICON, OFFSCREEN, OFFSCREEN, task->spritePalette, 0, 0, 0, 0);
        window[AT_WINDOW_SPRITES + 3] =
            Sprite_CreateWithAnimMain(IMAGE_FAMILY_ICON, OFFSCREEN, OFFSCREEN, task->spritePalette, 0, 0, 0, 0);
        window[AT_WINDOW_SPRITES + 4] =
            Sprite_CreateWithAnimMain(IMAGE_FAMILY_ICON, OFFSCREEN, OFFSCREEN, task->spritePalette, 0, 0, 0, 0);
        task->picture = -1;
        EggInfo_Show(task->window, task->kind, &task->picture);
        task->step = STEP_RUN;
        return;
    case STEP_RUN:
        return;
    case INFO_STEP_CHANGE:
        EggInfo_Show(task->window, task->nextKind, &task->picture);
        task->kind = task->nextKind;
        task->step = STEP_RUN;
        return;
    case STEP_CLOSE:
        EggInfo_Close();
        return;
    }
}

/* 0x02037F5C draws the page of a kind of egg: number, how many the player has had, the largest one, the species that have hatched
 * from it, and what must be matched. Name and picture only for a kind that the player has had. kind -1 moves the window out of
 * the screen */
void EggInfo_Show(u8 windowId, s32 kind, s32 *picture)
{
    InfoWindow *window;
    EggRecord *record;
    const EggKind *kindData;
    u16 *text;

    Window_FillText(windowId, WINDOW_ALL, WINDOW_ALL, WINDOW_ALL, WINDOW_ALL, WINDOW_FILL);
    if (*picture != -1) {
        Character_RemoveMain(*picture);
        *picture = -1;
    }
    window = Window_Get(windowId);
    if (kind > -1) {
        Window_MoveTo(windowId, 0, 0);
        record = &gSaveData.eggRecords[kind];
        kindData = EggKind_Get(kind);
        TextInsert_SetNumberWithFlags(0, kind + 1, 2, NUMBER_ZEROS);
        Window_DrawText(windowId, 0, 1, 5, 2, Text_Get(gMixedTexts, MIXED_TEXT_EGG_NUMBER), 0, FONT_00,
                        DRAW_WHITE | DRAW_RIGHT);
        TextInsert_SetNumber(0, record->count, 3);
        Window_DrawText(windowId, 4, 15, 4, 2, Text_Get(gMixedTexts, MIXED_TEXT_EGG_COUNT), 26, FONT_00, DRAW_RIGHT);
        TextInsert_SetNumber(0, record->bestSize / 10, 3);
        TextInsert_SetNumber(1, record->bestSize % 10, 1);
        Window_DrawText(windowId, 2, 19, 7, 2, Text_Get(gMixedTexts, MIXED_TEXT_EGG_SIZE), 34, FONT_00, DRAW_RIGHT);
        if ((record->hatched & 1) && kindData->species[0] != -1) {
            Window_DrawText(windowId, 18, 15, 8, 2, Species_GetName(kindData->species[0]), 208, FONT_00, DRAW_WHITE);
            Sprite_SetPosMain(window->icons[0], 120, 136);
            Sprite_SetAnimMain(window->icons[0], Species_GetFamily(kindData->species[0]), ANIM_FOREVER);
        } else {
            Sprite_SetPosMain(window->icons[0], OFFSCREEN, OFFSCREEN);
        }
        if ((record->hatched & 2) && kindData->species[1] != -1) {
            Window_DrawText(windowId, 18, 17, 8, 2, Species_GetName(kindData->species[1]), 224, FONT_00, DRAW_WHITE);
            Sprite_SetPosMain(window->icons[1], 120, 152);
            Sprite_SetAnimMain(window->icons[1], Species_GetFamily(kindData->species[1]), ANIM_FOREVER);
        } else {
            Sprite_SetPosMain(window->icons[1], OFFSCREEN, OFFSCREEN);
        }
        if ((record->hatched & 4) && kindData->species[2] != -1) {
            Window_DrawText(windowId, 18, 19, 8, 2, Species_GetName(kindData->species[2]), 240, FONT_00, DRAW_WHITE);
            Sprite_SetPosMain(window->icons[2], 120, 168);
            Sprite_SetAnimMain(window->icons[2], Species_GetFamily(kindData->species[2]), ANIM_FOREVER);
        } else {
            Sprite_SetPosMain(window->icons[2], OFFSCREEN, OFFSCREEN);
        }
        if ((record->hatched & 8) && kindData->species[3] != -1) {
            Window_DrawText(windowId, 18, 21, 8, 2, Species_GetName(kindData->species[3]), 256, FONT_00, DRAW_WHITE);
            Sprite_SetPosMain(window->icons[3], 120, 184);
            Sprite_SetAnimMain(window->icons[3], Species_GetFamily(kindData->species[3]), ANIM_FOREVER);
        } else {
            Sprite_SetPosMain(window->icons[3], OFFSCREEN, OFFSCREEN);
        }
        if (record->count != 0) {
            InfoCharacter *character;

            /* the first 64 names are those of the eggs */
            Window_DrawText(windowId, 2, 3, 8, 2, Species_GetName(kind), 10, FONT_00, DRAW_WHITE);
            *picture = Character_CreateMain(kind + CHARACTER_FIRST_EGG, 48, 88, 1);
            character = Character_GetMain(*picture);
            character->order = 1;
            character->priority = 0;
            TextFile_OpenAndLoad(TEXT_FILE_EGG_RECIPES);
            text = TextFile_GetText(kind);
        } else {
            TextFile_OpenAndLoad(TEXT_FILE_EGG_HINTS);
            text = TextFile_GetText(kind);
        }
        Window_DrawText(windowId, 13, 3, 16, 10, text, 48, FONT_00, DRAW_WHITE | DRAW_CENTERED);
        TextFile_Close();
    } else {
        Window_MoveTo(windowId, 0, SCREEN_TILES_Y);
    }
}

/* 0x02038444 lets the open page change to another kind */
void EggInfo_SetKind(s8 kind)
{
    EggInfoTask *task;

    if (Menu_IsOpen(MENU_EGG_INFO) == 0) {
        return;
    }
    task = Task_GetById(gEggMenuTasks[TASK_EGG_INFO]);
    if (task->kind != kind) {
        task->step = INFO_STEP_CHANGE;
        task->nextKind = kind;
    }
}

/* 0x02038484 frees all of the page and ends its task */
void EggInfo_Close(void)
{
    EggInfoTask *task;

    if (Menu_IsOpen(MENU_EGG_INFO) == 0) {
        return;
    }
    task = Task_GetById(gEggMenuTasks[TASK_EGG_INFO]);
    if (task->picture != -1) {
        Character_RemoveMain(task->picture);
    }
    Window_Close(task->window);
    Graphic_Release(task->graphic);
    Task_End(task);
    gEggMenuTasks[TASK_EGG_INFO] = 0;
    Menu_SetClosed(MENU_EGG_INFO);
}

/* 0x020384F0 opens the list of all kinds of eggs on the sub screen, if it is not open. The first and the third palette are for
 * EggInfo */
void EggList_Open(u8 infoPalette, u8 palette, u8 infoSpritePalette, u8 spritePalette, u16 flags)
{
    EggListTask *task;

    if (Menu_IsOpen(MENU_EGG_LIST) != 0) {
        return;
    }
    task = Task_Create(EggList_Task, TASK_PRIORITY);
    task->step = STEP_OPEN;
    task->wait = 0;
    task->infoPalette = infoPalette;
    task->palette = palette;
    task->infoSpritePalette = infoSpritePalette;
    task->spritePalette = spritePalette;
    task->flags = flags;
    gEggMenuTasks[TASK_EGG_LIST] = Task_GetId(task);
    Menu_SetOpen(MENU_EGG_LIST);
}

/* 0x02038564 task: shows sixteen eggs on a page, turns the four pages, goes to the ranking and back */
void EggList_Task(void)
{
    EggListTask *task;
    ListWindow *window;
    ListWindowDesc desc;
    s32 i;
    u16 *colors;

    task = Task_GetCurrent();
    if (task->wait != 0) {
        task->wait--;
        return;
    }

    switch (task->step) {
    case STEP_OPEN:
        task->page = 0;
        task->chosen = 0;
        if (!(task->flags & EGG_LIST_NO_DARKENING)) {
            Script_DarkenSub();     /* the map */
            task->wait = 32;
        }
        task->step = LIST_STEP_WINDOW;
        break;
    case LIST_STEP_WINDOW:
        Window_SetLayersSub(0, 1);
        task->graphic = WindowGraphic_LoadSub(GRAPHIC_EGG_LIST, NEW_TILES, task->palette);
        desc.flags = WINDOW_SUB;
        desc.x = 2;
        desc.y = 4;
        desc.graphic = task->graphic;
        desc.graphicX = 0;
        desc.graphicY = 0;
        desc.width = 28;
        desc.height = 17;
        desc.textFill = 0;
        desc.frameFill = 0;
        desc.textTiles = 32;
        desc.frameTiles = NO_TILES;
        desc.objTiles = NO_TILES;
        desc.callback = 0;
        task->window = Window_Open(&desc);
        window = Window_Get(task->window);
        window->leftSprite = Sprite_CreateWithAnimSub(IMAGE_LEFT_RIGHT, (s16)(window->x * 8 - 4), (s16)(window->y * 8 + 52),
                                                      task->spritePalette, 0, 0, 0, 0);
        window->rightSprite = Sprite_CreateWithAnimSub(IMAGE_LEFT_RIGHT, (s16)(window->x * 8 + 212), (s16)(window->y * 8 + 52),
                                                       task->spritePalette, 0, 0, 0, 1);
        window->titleSprite = Sprite_CreateWithAnimSub(IMAGE_EGG_LIST_TITLE, 0, 0, task->spritePalette + 1, 0, 0x40, 1, 0);
        window->rankingSprite = Sprite_CreateWithAnimSub(IMAGE_RANKING, 184, 16, task->spritePalette + 2, 0, 0x40, 1, 0);
        window->backSprite = Sprite_CreateWithAnimSub(IMAGE_BACK, 0, 192, task->spritePalette + 2, 0, 0x40, 1, 0);
        window->pointerSprite =
            Sprite_CreateWithAnimSub(IMAGE_POINTER, OFFSCREEN, OFFSCREEN, task->spritePalette + 3, 0, 0x40, 1, 0);
        task->step++;
        break;
    case LIST_STEP_EGGS:
        EggList_ShowPage(task->window, task->page, task->characters);
        task->step++;
        break;
    case LIST_STEP_INFO:
        if (task->flags & EGG_LIST_WITH_INFO) {
            EggInfo_Open(0, task->infoPalette, task->infoSpritePalette, 0);
        }
        task->step++;
        break;
    case LIST_STEP_CURSOR:
        window = Window_Get(task->window);
        task->cursor = Cursor_Create(CURSOR_SAME_ROW, 0, EggList_OnCursor);
        for (i = 0; i < EGGS_PER_PAGE; i++) {
            Cursor_AddRect(gEggListPlaces[i].x + (window->x << 3), gEggListPlaces[i].y + (window->y << 3), 32, 40, 0,
                           task->cursor);
        }
        Cursor_AddSprite(window->leftSprite, SPOT_PEN_ONLY, task->cursor);
        Cursor_AddSprite(window->rightSprite, SPOT_PEN_ONLY, task->cursor);
        Cursor_AddSprite(window->rankingSprite, SPOT_PEN_ONLY, task->cursor);
        Cursor_AddSprite(window->backSprite, SPOT_PEN_ONLY, task->cursor);
        task->step = STEP_RUN;
        break;
    case STEP_RUN:
        switch (task->chosen) {
        case LIST_PREVIOUS_PAGE:
            Window_SlideTo(task->window, 32, 4, 3, 0);
            task->page--;
            if (task->page < 0) {
                task->page = LAST_PAGE;
            }
            Sound_PlayEffect(SOUND_TURN_PAGE);
            task->step = LIST_STEP_PREVIOUS_OUT;
            break;
        case LIST_NEXT_PAGE:
            Window_SlideTo(task->window, -32, 4, 3, 0);
            task->page++;
            if (task->page > LAST_PAGE) {
                task->page = 0;
            }
            Sound_PlayEffect(SOUND_TURN_PAGE);
            task->step = LIST_STEP_NEXT_OUT;
            break;
        case LIST_RANKING:
            Sound_PlayEffect(SOUND_OPEN_RANKING);
            task->step = LIST_STEP_LEAVE;
            break;
        case LIST_BACK:
            Sound_PlayEffect(SOUND_CANCEL);
            task->step = STEP_CLOSE;
            break;
        }
        break;
    case LIST_STEP_PREVIOUS_OUT:
        if (Window_IsMoving(task->window) != 0) {
            return;
        }
        EggList_RemoveEggs(task->window, task->characters);
        Window_MoveTo(task->window, -32, 0);
        task->step++;
        break;
    case LIST_STEP_PREVIOUS_IN:
        EggList_ShowPage(task->window, task->page, task->characters);
        colors = Palette_GetShownSub(task->palette * 16); /* every page has its own colours */
        memcpy(colors, Palette_GetLoadedSub((task->palette + task->page) * 16), 16 * sizeof(u16));
        Palette_MarkStandardChangedSub();
        Window_SlideTo(task->window, 2, 4, 3, 0);
        task->step++;
        break;
    case LIST_STEP_PREVIOUS_WAIT:
        if (Window_IsMoving(task->window) != 0) {
            return;
        }
        task->chosen = 0;
        task->step = STEP_RUN;
        break;
    case LIST_STEP_NEXT_OUT:
        if (Window_IsMoving(task->window) != 0) {
            return;
        }
        EggList_RemoveEggs(task->window, task->characters);
        Window_MoveTo(task->window, 32, 0);
        task->step++;
        break;
    case LIST_STEP_NEXT_IN:
        EggList_ShowPage(task->window, task->page, task->characters);
        colors = Palette_GetShownSub(task->palette * 16);
        memcpy(colors, Palette_GetLoadedSub((task->palette + task->page) * 16), 16 * sizeof(u16));
        Palette_MarkStandardChangedSub();
        Window_SlideTo(task->window, 2, 4, 3, 0);
        task->step++;
        break;
    case LIST_STEP_NEXT_WAIT:
        if (Window_IsMoving(task->window) != 0) {
            return;
        }
        task->chosen = 0;
        task->step = STEP_RUN;
        break;
    case LIST_STEP_LEAVE:
        EggList_RemoveEggs(task->window, task->characters);
        Cursor_End(task->cursor);
        Window_Close(task->window);
        Graphic_Release(task->graphic);
        EggInfo_Close();
        task->step++;
        break;
    case LIST_STEP_OPEN_RANKING:
        EggRanking_Open((s8)task->palette, (s8)task->spritePalette, 0);
        task->step++;
        break;
    case LIST_STEP_RANKING:
        if (EggRanking_IsOpen() == 0) {
            task->step = LIST_STEP_REOPEN;
        }
        break;
    case LIST_STEP_REOPEN:
        task->chosen = 0;
        task->step = LIST_STEP_WINDOW;
        break;
    case STEP_CLOSE:
        EggInfo_Close();
        EggList_Close();
        if (task->flags & EGG_LIST_NO_DARKENING) {
            return;
        }
        Script_BrightenSub();
        break;
    }
}

/* 0x02038DB4 shows a page: the number of every kind, and the picture of those that the player has had */
void EggList_ShowPage(u8 windowId, s32 page, s16 *characters)
{
    s16 scrollX[2];
    s16 scrollY[2];
    s16 *window;
    s32 i;
    u8 *character;
    EggRecord *records = gSaveData.eggRecords;
    s32 kind;
    s32 tile;           /* where the number goes in the tiles of the window */
    s32 first;          /* first kind of the page */
    u16 number[16];

    window = Window_Get(windowId);
    Window_FillText(windowId, WINDOW_ALL, WINDOW_ALL, WINDOW_ALL, WINDOW_ALL, WINDOW_FILL);
    Map_GetScrollSub(scrollX, scrollY, 0, 0);
    kind = page * EGGS_PER_PAGE;
    for (i = 0, tile = 0, first = kind; i < EGGS_PER_PAGE; kind++, tile += 2, i++) {
        if (records[first + i].count == 0) {
            characters[i] = -1;
        } else {
            characters[i] = Character_CreateSub(i + CHARACTER_FIRST_EGG + first,
                                                scrollX[1] + window[AT_WINDOW_X / 2] * 8 + gEggListPlaces[i].x + 16,
                                                scrollY[1] + window[AT_WINDOW_Y / 2] * 8 + gEggListPlaces[i].y + 32,
                                                i + 16);
            character = Character_GetSub(characters[i]);
            U16_AT(character, AT_CHARACTER_ORDER) = 65;
            U16_AT(character, AT_CHARACTER_PRIORITY) = 1;
        }
        Text_FromNumber(kind + 1, 2, number, NUMBER_ZEROS);
        Window_DrawText(windowId, gEggListPlaces[i].x / 8, gEggListPlaces[i].y / 8 + 4, 2, 1, number, tile, FONT_S2,
                        DRAW_FIXED_WIDTH);
    }
}

/* 0x02038F5C called by the cursor: tells EggInfo the chosen kind, notes what the task shall do (L, R or the arrows: other page, X:
 * ranking, B: back), and keeps the eggs in place while the window moves */
void EggList_OnCursor(s32 unused, s32 place)
{
    s16 scrollX[2];
    s16 scrollY[2];
    u32 keys;
    EggListChoice *task;
    s32 i;
    ListButtons *window;
    u8 *character;
    s32 unusedToo;

    keys = Keys_Pressed();
    task = Task_GetById(gEggMenuTasks[TASK_EGG_LIST]);
    window = Window_Get(task->window);
    Map_GetScrollSub(scrollX, scrollY, 0, 0);
    if (task->chosen >= 0) {
        if (task->chosen != place) {
            EggInfo_SetKind(place + task->page * EGGS_PER_PAGE);
            task->chosen = place;
        } else if ((keys & KEY_L) != 0 || Sprite_IsTapped(window->leftSprite) != 0) {
            task->chosen = LIST_PREVIOUS_PAGE;
        } else if ((keys & KEY_R) != 0 || Sprite_IsTapped(window->rightSprite) != 0) {
            task->chosen = LIST_NEXT_PAGE;
        } else if ((keys & KEY_X) != 0 || Sprite_IsTapped(window->rankingSprite) != 0) {
            task->chosen = LIST_RANKING;
        } else if ((keys & KEY_B) != 0 || Sprite_IsTapped(window->backSprite) != 0) {
            task->chosen = LIST_BACK;
        }
        EggInfo_SetKind(place + task->page * EGGS_PER_PAGE);
        Sprite_SetPosSub(window->pointerSprite, window->x * 8 + gEggListPlaces[place].x + 16,
                         window->y * 8 + gEggListPlaces[place].y + 16);
    } else {
        Sprite_SetPosSub(window->pointerSprite, OFFSCREEN, OFFSCREEN);
    }
    for (i = 0; i < EGGS_PER_PAGE; i++) {
        if (task->characters[i] != -1) {
            character = Character_GetSub(task->characters[i]);
            S16_AT(character, AT_CHARACTER_X) = scrollX[1] + window->x * 8 + gEggListPlaces[i].x + 16;
            S16_AT(character, AT_CHARACTER_Y) = scrollY[1] + window->y * 8 + gEggListPlaces[i].y + 32;
        }
    }
}

/* 0x0203913C is the list of the eggs open */
s32 EggList_IsOpen(void)
{
    s32 open = Menu_IsOpen(MENU_EGG_LIST);
    return open != 0;
}

/* 0x02039158 frees all of the list and ends its task */
void EggList_Close(void)
{
    EggListTask *task;

    if (Menu_IsOpen(MENU_EGG_LIST) == 0) {
        return;
    }
    task = Task_GetById(gEggMenuTasks[TASK_EGG_LIST]);
    EggList_RemoveEggs(task->window, task->characters);
    Cursor_End(task->cursor);
    Window_Close(task->window);
    Graphic_Release(task->graphic);
    Task_End(task);
    gEggMenuTasks[TASK_EGG_LIST] = 0;
    Menu_SetClosed(MENU_EGG_LIST);
}

/* 0x020391C4 removes the characters of the eggs of a page */
void EggList_RemoveEggs(u8 windowId, s16 *characters)
{
    s32 i;

    Window_Get(windowId);
    for (i = 0; i < EGGS_PER_PAGE; i++) {
        if (characters[i] != -1) {
            Character_RemoveSub(characters[i]);
            characters[i] = -1;
        }
    }
}

/* ---- tables and variables ---- */

/* 0x02101058 places of the sixteen eggs in the window of the list, pixels */
const EggPlace gEggListPlaces[16] = {
    { 32, 8 }, { 64, 8 }, { 96, 8 }, { 128, 8 }, { 160, 8 }, { 16, 48 }, { 48, 48 }, { 80, 48 },
    { 112, 48 }, { 144, 48 }, { 176, 48 }, { 32, 88 }, { 64, 88 }, { 96, 88 }, { 128, 88 }, { 160, 88 },
};
/* 0x02101098 the species that the tests from EGG_TEST_SPECIES on ask for */
const EggTestSpecies gEggTestSpecies = { {
    169, 179, 218, 202, 227, 191, 201, 177, 314, 300,
    483, 420, 459, 192, 193, 486, 487, 317, 302, 327,
    414, 337, 249, 469, 453, 452, 320, 488, 490, 268,
} };
/* 0x02101110 24 texts, MIXED_TEXT_...; the others are empty */
const u32 gMixedTexts[0x234 / 4] __attribute__((aligned(4))) = {
    96, 98, 100, 148, 190, 200, 204, 216,
    226, 270, 272, 274, 276, 278, 280, 282,
    312, 322, 324, 326, 328, 330, 332, 438,
    0xffffffff, 0x004d0028, 0x004c000e, 0x00470000, 0x004d0048, 0x004b0000, 0x003a003e, 0x0052003d,
    0x004d0000, 72, 0x003a0041, 0x003c004d, 0xfffe0041, 0x004d0028, 0x004c000e, 0x004b0000,
    0x003a003e, 0x0052003d, 0x004d0000, 72, 0x003a0041, 0x003c004d, 0x00130041, 65534,
    0, 0xfffffff0, 0xfffffff0, 0x0012fff0, 0x003cfff1, 0xffff0046, 0x00180018, 0x00180018,
    0x0034ffff, 0x00440047, 0x00480047, 0x00470050, 0x004a0000, 0x003e004e, 0x004d004c, 0x003d0000,
    0x004d003e, 0x0042003a, 0x004c0045, 0xffffffff, 0xffffffff, 0xffffffff, 0x0018ffff, 0x00180018,
    0x00180018, 0x00180018, 0x00180018, 0x00180018, 0x00180018, 0xffff0018, 0x00140014, 0x00140014,
    0xffffffff, 0xffffffff, 0xffffffff, 0x00410033, 0x004b003e, 62, 0x004c0042, 0x00470000,
    72, 0x003a004c, 0x003e004f, 0x003d0000, 0x004d003a, 0x0012003a, 0x002ffffd, 0x003e0045,
    0x004c003a, 62, 0x004d004c, 0x004b003a, 0xfffd004d, 58, 0x003e0047, 80,
    0x003d003a, 0x003e004f, 0x004d0047, 0x004b004e, 0x0012003e, 0x0018ffff, 0x00220019, 0x00340020,
    0x00280033, 0x002d002e, 0x00180019, 0x0022fffd, 0x003e004b, 0x004d003a, 0x00470042, 64,
    0x003e0047, 80, 0x003a004c, 0x003e004f, 0x003d0000, 0x004d003a, 58, 0x00420050,
    0x00450045, 0x003afffd, 0x004c0045, 72, 0x004b003e, 0x004c003a, 62, 0x00420036,
    0x00250018, 66, 0x003a003d, 0x003a004d, 0xffff0012,
};
/* 0x02101344 the kinds of DigiEggs out of Matching; the fields are those of EggKind, the tests EGG_TEST_... */
const EggKind gEggKinds[64] = {
    { 9999, 0, 0, 0, 22, 0, { 0, 0 }, 0, { 66, 78, 75, 98 }, { 20, 60, 90, 100 }, { 2, 0, 0, 0 }, { 100, 0, 0 } },
    { 9999, 0, 0, 0, 23, 0, { 0, 0 }, 0, { 67, 76, 83, 143 }, { 30, 60, 90, 100 }, { 3, 0, 0, 0 }, { 100, 0, 0 } },
    { 9999, 0, 0, 0, 24, 0, { 0, 0 }, 0, { 68, 109, 131, 146 }, { 60, 75, 90, 100 }, { 4, 0, 0, 0 }, { 100, 0, 0 } },
    { 9999, 0, 0, 0, 25, 0, { 0, 0 }, 0, { 69, 105, 125, 124 }, { 60, 75, 90, 100 }, { 5, 0, 0, 0 }, { 100, 0, 0 } },
    { 9999, 0, 0, 0, 26, 0, { 0, 0 }, 0, { 70, 84, 82, 138 }, { 30, 60, 90, 100 }, { 6, 0, 0, 0 }, { 100, 0, 0 } },
    { 9999, 0, 0, 0, 27, 0, { 0, 0 }, 0, { 72, 142, 148, 108 }, { 60, 75, 90, 100 }, { 7, 0, 0, 0 }, { 100, 0, 0 } },
    { 9999, 0, 0, 0, 28, 0, { 0, 0 }, 0, { 71, 85, 80, 141 }, { 30, 70, 90, 100 }, { 8, 0, 0, 0 }, { 100, 0, 0 } },
    { 9999, 0, 0, 0, 29, 0, { 0, 0 }, 0, { 79, 74, 145, 115 }, { 30, 80, 90, 100 }, { 9, 0, 0, 0 }, { 100, 0, 0 } },
    { 8888, 0, 1, 15, 22, 1, { 0, 0 }, 15, { 98, 100, 99, 101 }, { 20, 70, 90, 100 }, { 2, 0, 0, 0 }, { 200, 0, 0 } },
    { 8888, 0, 1, 15, 23, 1, { 0, 0 }, 15, { 103, 143, 119, 97 }, { 30, 60, 90, 100 }, { 3, 0, 0, 0 }, { 200, 0, 0 } },
    { 8888, 0, 1, 15, 24, 1, { 0, 0 }, 15, { 132, 102, 130, 128 }, { 30, 60, 90, 100 }, { 4, 0, 0, 0 }, { 200, 0, 0 } },
    { 8888, 0, 1, 15, 25, 1, { 0, 0 }, 15, { 117, 105, 134, 107 }, { 30, 60, 90, 100 }, { 5, 0, 0, 0 }, { 200, 0, 0 } },
    { 8888, 0, 1, 15, 26, 1, { 0, 0 }, 15, { 116, 151, 139, 125 }, { 30, 60, 90, 100 }, { 6, 0, 0, 0 }, { 200, 0, 0 } },
    { 8888, 0, 1, 15, 27, 1, { 0, 0 }, 15, { 108, 113, 140, 146 }, { 30, 60, 90, 100 }, { 7, 0, 0, 0 }, { 200, 0, 0 } },
    { 8888, 0, 1, 15, 28, 1, { 0, 0 }, 15, { 122, 112, 123, 121 }, { 20, 40, 90, 100 }, { 8, 0, 0, 0 }, { 200, 0, 0 } },
    { 8888, 0, 1, 15, 29, 1, { 0, 0 }, 15, { 145, 115, 111, 120 }, { 30, 60, 90, 100 }, { 9, 0, 0, 0 }, { 200, 0, 0 } },
    { 7777, 22, 1, 25, 22, 1, { 0, 0 }, 25, { 265, 197, 172, 207 }, { 20, 50, 90, 100 }, { 2, 13, 0, 0 }, { 400, 145, 0 } },
    { 7777, 23, 1, 25, 23, 1, { 0, 0 }, 25, { 209, 234, 236, 204 }, { 30, 50, 90, 100 }, { 3, 16, 0, 0 }, { 400, 115, 0 } },
    { 7777, 24, 1, 25, 24, 1, { 0, 0 }, 25, { 248, 247, 241, 205 }, { 30, 60, 90, 100 }, { 4, 15, 0, 0 }, { 400, 120, 0 } },
    { 7777, 25, 1, 25, 25, 1, { 0, 0 }, 25, { 212, 230, 249, 227 }, { 30, 60, 90, 100 }, { 5, 16, 0, 0 }, { 400, 120, 0 } },
    { 7777, 26, 1, 25, 26, 1, { 0, 0 }, 25, { 190, 184, 175, 212 }, { 30, 60, 90, 100 }, { 6, 14, 0, 0 }, { 400, 125, 0 } },
    { 7777, 27, 1, 25, 27, 1, { 0, 0 }, 25, { 260, 261, 268, 228 }, { 40, 60, 90, 100 }, { 7, 14, 0, 0 }, { 400, 145, 0 } },
    { 7777, 28, 1, 25, 28, 1, { 0, 0 }, 25, { 171, 199, 221, 214 }, { 20, 60, 90, 100 }, { 8, 13, 0, 0 }, { 400, 145, 0 } },
    { 7777, 29, 1, 25, 29, 1, { 0, 0 }, 25, { 177, 188, 210, 189 }, { 20, 60, 90, 100 }, { 9, 15, 0, 0 }, { 400, 125, 0 } },
    { 6666, 42, 0, 0, 22, 1, { 0, 0 }, 25, { 335, 338, 368, -1 }, { 40, 70, 100, 100 }, { 2, 1, 0, 0 }, { 500, 15, 0 } },
    { 6666, 43, 0, 0, 23, 17, { 0, 0 }, 30, { 307, 332, 329, -1 }, { 20, 50, 100, 100 }, { 3, 1, 0, 0 }, { 800, 12, 0 } },
    { 6666, 44, 0, 0, 24, 11, { 0, 0 }, 450, { 377, 336, 374, -1 }, { 30, 60, 100, 100 }, { 4, 11, 0, 0 }, { 800, 300, 0 } },
    { 6666, 45, 0, 0, 25, 16, { 0, 0 }, 140, { 311, 333, 340, -1 }, { 40, 70, 100, 100 }, { 5, 16, 0, 0 }, { 800, 170, 0 } },
    { 6666, 46, 0, 0, 26, 12, { 0, 0 }, 400, { 314, 321, 358, -1 }, { 40, 70, 100, 100 }, { 6, 12, 0, 0 }, { 800, 300, 0 } },
    { 6666, 47, 0, 0, 27, 14, { 0, 0 }, 130, { 379, 380, 348, -1 }, { 30, 60, 100, 100 }, { 7, 14, 0, 0 }, { 800, 180, 0 } },
    { 6666, 48, 0, 0, 28, 15, { 0, 0 }, 150, { 309, 310, 291, -1 }, { 30, 60, 100, 100 }, { 8, 15, 0, 0 }, { 800, 160, 0 } },
    { 6666, 49, 0, 0, 29, 13, { 0, 0 }, 150, { 325, 353, 317, -1 }, { 40, 80, 100, 100 }, { 9, 13, 0, 0 }, { 800, 190, 0 } },
    { 5555, 22, 1, 45, 25, 1, { 0, 0 }, 45, { 437, 463, 417, -1 }, { 30, 70, 100, 100 }, { 2, 5, 0, 0 }, { 1500, 1500, 0 } },
    { 5555, 23, 1, 45, 26, 1, { 0, 0 }, 45, { 413, 468, 404, -1 }, { 30, 70, 100, 100 }, { 3, 6, 0, 0 }, { 1500, 1500, 0 } },
    { 5555, 29, 1, 45, 24, 1, { 0, 0 }, 45, { 434, 445, 465, -1 }, { 40, 70, 100, 100 }, { 4, 9, 0, 0 }, { 1500, 1500, 0 } },
    { 5555, 28, 1, 45, 27, 1, { 0, 0 }, 45, { 420, 422, 436, -1 }, { 30, 70, 100, 100 }, { 8, 7, 0, 0 }, { 1500, 1500, 0 } },
    { 1000, 22, 1, 60, 22, 1, { 0, 0 }, 60, { 412, 418, 419, 466 }, { 20, 60, 80, 100 }, { 11, 2, 0, 0 }, { 600, 5000, 0 } },
    { 1500, 29, 1, 60, 29, 1, { 0, 0 }, 60, { 426, 427, 448, 373 }, { 40, 60, 80, 100 }, { 16, 9, 0, 0 }, { 220, 5000, 0 } },
    { 100, 50, 0, 0, 51, 0, { 0, 0 }, 0, { 402, 468, 386, 107 }, { 60, 75, 90, 100 }, { 14, 6, 0, 0 }, { 230, 3000, 0 } },
    { 1000, 25, 1, 50, 25, 1, { 0, 0 }, 50, { 409, 449, 485, 433 }, { 30, 50, 90, 100 }, { 5, 0, 0, 0 }, { 6000, 0, 0 } },
    { 500, 25, 1, 50, 52, 0, { 0, 0 }, 0, { 483, 65, 297, -1 }, { 50, 70, 100, 100 }, { 9, 5, 0, 0 }, { 2500, 2500, 0 } },
    { 100, 53, 0, 0, 54, 0, { 0, 0 }, 0, { 461, 423, 407, 500 }, { 30, 60, 90, 100 }, { 14, 8, 0, 0 }, { 230, 5000, 0 } },
    { 100, 55, 0, 0, 56, 0, { 0, 0 }, 0, { 318, 319, 192, 193 }, { 50, 80, 90, 100 }, { 2, 6, 0, 0 }, { 300, 300, 0 } },
    { 1000, 29, 1, 90, 29, 1, { 0, 0 }, 90, { 416, 471, 476, 499 }, { 30, 60, 90, 100 }, { 13, 9, 0, 0 }, { 300, 10000, 0 } },
    { 100, 57, 0, 0, 58, 0, { 0, 0 }, 0, { 86, 87, -1, -1 }, { 50, 100, 100, 100 }, { 9, 8, 0, 0 }, { 100, 100, 0 } },
    { 2000, 34, 11, 1200, 27, 1, { 0, 0 }, 40, { 464, 341, 372, -1 }, { 35, 70, 100, 100 }, { 11, 0, 0, 0 }, { 450, 0, 0 } },
    { 100, 59, 1, 50, 60, 1, { 0, 0 }, 50, { 421, 440, 424, -1 }, { 30, 70, 100, 100 }, { 15, 9, 0, 0 }, { 220, 8000, 0 } },
    { 2000, 0, 1, 60, 0, 1, { 0, 0 }, 60, { 477, 478, 411, 480 }, { 25, 50, 75, 100 }, { 1, 0, 0, 0 }, { 30, 0, 0 } },
    { 1000, 24, 1, 50, 24, 1, { 0, 0 }, 50, { 431, 462, 405, 479 }, { 30, 50, 80, 100 }, { 4, 0, 0, 0 }, { 6000, 0, 0 } },
    { 1000, 23, 1, 60, 23, 1, { 0, 0 }, 60, { 452, 403, 467, 413 }, { 30, 60, 80, 100 }, { 3, 0, 0, 0 }, { 6000, 0, 0 } },
    { 1000, 27, 1, 60, 27, 1, { 0, 0 }, 60, { 410, 414, 455, 438 }, { 25, 50, 80, 100 }, { 7, 0, 0, 0 }, { 6000, 0, 0 } },
    { 1000, 28, 1, 75, 28, 1, { 0, 0 }, 75, { 408, 451, 484, 360 }, { 20, 50, 80, 100 }, { 13, 8, 0, 0 }, { 290, 10000, 0 } },
    { 500, 28, 17, 40, 61, 0, { 0, 0 }, 0, { 73, 81, 435, -1 }, { 55, 95, 100, 100 }, { 8, 0, 0, 0 }, { 300, 0, 0 } },
    { 1500, 25, 15, 300, 29, 1, { 0, 0 }, 50, { 470, 392, 331, 357 }, { 25, 50, 75, 100 }, { 15, 10, 0, 0 }, { 270, 8000, 0 } },
    { 1500, 22, 1, 40, 28, 1, { 0, 0 }, 40, { 337, 291, 172, -1 }, { 35, 70, 100, 100 }, { 1, 8, 0, 0 }, { 15, 1200, 0 } },
    { 100, 62, 1, 60, 63, 1, { 0, 0 }, 60, { 473, 474, 458, -1 }, { 60, 85, 100, 100 }, { 15, 8, 0, 0 }, { 250, 8000, 0 } },
    { 2000, 37, 12, 1200, 26, 1, { 0, 0 }, 40, { 492, 429, 498, 313 }, { 30, 50, 70, 100 }, { 12, 0, 0, 0 }, { 500, 0, 0 } },
    { 500, 64, 0, 0, 28, 1, { 0, 0 }, 30, { 460, 249, 258, 211 }, { 10, 40, 70, 100 }, { 1, 0, 0, 0 }, { 15, 0, 0 } },
    { 500, 65, 0, 0, 27, 1, { 0, 0 }, 40, { 384, 439, 469, -1 }, { 40, 70, 100, 100 }, { 1, 9, 0, 0 }, { 25, 7000, 0 } },
    { 100, 66, 0, 0, 67, 0, { 0, 0 }, 0, { 500, 452, 453, 485 }, { 70, 80, 90, 100 }, { 10, 0, 0, 0 }, { 9000, 0, 0 } },
    { 500, 71, 1, 40, 28, 1, { 0, 0 }, 50, { 447, 495, 322, 268 }, { 40, 60, 80, 100 }, { 13, 0, 0, 0 }, { 200, 0, 0 } },
    { 500, 68, 1, 45, 23, 1, { 0, 0 }, 45, { 320, 370, 333, -1 }, { 40, 70, 100, 100 }, { 3, 8, 0, 0 }, { 1500, 1500, 0 } },
    { 1500, 22, 1, 65, 29, 1, { 0, 0 }, 65, { 457, 472, 475, 453 }, { 30, 60, 80, 100 }, { 2, 0, 0, 0 }, { 8000, 0, 0 } },
    { 100, 69, 1, 70, 70, 1, { 0, 0 }, 70, { 488, 490, 496, 491 }, { 25, 50, 75, 100 }, { 1, 0, 0, 0 }, { 40, 0, 0 } },
};
/* 0x0211DA50 where the picture of each place stands: x of cm, last digit, point and the other three digits */
s16 gEggSizePlaces[6] = { 144, 128, 120, 104, 88, 72 };
/* .bss, from the highest address down. The two file buffers are used by other files only (0x020CE81C, 0x020CE888, 0x02054304),
 * but they stand between two variables of this file. */
/* 0x0213D900 ids of the tasks of these screens (TASK_...), 0 = closed */
s32 gEggMenuTasks[5];
/* 0x0213D5AC the wild Digimon of the map */
EncounterTable gEncounterTable;           /* /dat/ec/e*.bin */
/* 0x0213D328 what they leave behind */
u8 gEncounterDropFile[0x284];               /* /dat/ec/i*.bin: 20 records of 32 bytes, then 4 bytes up to the next variable */
/* 0x0213D300 for each Digimon of SaveData.digimon: bit n = move n of its species was reached and is not learned yet.
 * That it is aligned is shown by the loops of 0x020344E4 and 0x02034604 (entered at the test). The 32 cannot be proven: it
 * explains the 12 unused bytes in front of it (the save data ends at 0x0213D2F4), but 16 to 256 would do the same. */
u8 gNewMoves[40] __attribute__((aligned(32)));
