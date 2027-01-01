/* DigiLab_: the DigiLab PC, a task that DigiLab_Task (scene_switch.c) runs (overlay 8, 0x022857B4-0x0228BDA8, .rodata
 * 0x0228BE30-0x0228BF28, .data 0x02296BBC-0x02296D58, .bss 0x02296D70-0x02296F7C). The main menu has three lines:
 *   "Convert Digimon using scan data"     the species list of overlay 11; the scene only ends and says so in next
 *   "Digivolve or degenerate Digimon"     choose a Digimon, then the Digivolution screen of overlay 7 in the same way
 *   "DNA Digivolve or Armor Digivolve"    all in this file: choose the main Digimon and what to do; for DNA the partner,
 *                                         for an armor digivolution the DigiEgg; look at the result and say yes or no;
 *                                         the animation; and a new name if the species has changed
 * What fits whom and what comes out stands in dna_armor_rules.c, the texts in digilab_texts.c.
 *
 * What it costs: the partner of a DNA digivolution is deleted for good, also after an aptitude DNA digivolving. The main
 * Digimon and the partner lose their equipment to the bag. The DigiEgg stays in the bag. The name stays unless the player
 * types another one.
 * Peculiar: Digimon_ChangeUp and Digimon_ChangeDown already take the equipment off and draw a personality when the result
 * of an armor change is worked out for the question, so the equipment is off even if the player says no; the result is
 * worked out again at the end, so the personality can be another one than shown. The result of a DNA digivolution is
 * worked out once, before the question; who says no and chooses the same partner again gets new random gains.
 *
 * Needs -ipa file: the .bss is sorted by size over all functions, and it holds variables declared inside functions.
 * Variables inside functions: `ready` (0x02288E80), `chosen` (0x02288448) and `result` (0x0228A078) are proven by the
 * order of the stores in the ROM; the others are inferred from having one user. The definition order is one that gives the
 * ROM's layout; others would do so too.
 * Three variables without any user (0x02296D70, 0x02296D84, 0x02296D94) are there in the ROM; the compiler keeps such a
 * variable only when it is declared inside a function. In which function they stood is not known.
 * Edges: behind = end of the overlay (certain); in front = where the variables change (certain for the data; the 7
 * functions before 0x02285AB4 use no data and are here because they work on the scene object, a guess). */
#include "types.h"
#include "nitro_hwreg.h"
#include "shared/battle.h"
#include "shared/characters.h"
#include "shared/common.h"
#include "shared/digilab.h"
#include "shared/digimon.h"
#include "shared/engine.h"
#include "shared/graphics.h"
#include "shared/loading.h"
#include "shared/menu.h"
#include "shared/nitro_sdk.h"
#include "shared/runtime.h"
#include "shared/save.h"
#include "shared/save_block.h"
#include "shared/save_data.h"
#include "shared/sound.h"
#include "shared/sprites.h"
#include "shared/text.h"
#include "shared/windows.h"

/* ---- constants ---- */

/* The screen parameter of DigiLab_OpenWindow, DigiLab_FadeIn and DigiLab_FadeOut; DigiLab_SetSpriteScreen takes SCREEN_ */
enum {
    ON_MAIN = 0,
    ON_SUB = 1
};

/* DigiLabTask.status: which part DigiLab_Task calls */
enum {
    STATUS_START = 0,
    STATUS_RUN = 1,
    STATUS_END = 2,
    STATUS_OVER = 3,
    STATUS_SPECIES_LIST = 4,        /* overlay 11 */
    STATUS_DIGIVOLUTION = 5         /* overlay 7 */
};

/* DigiLabTask.next: what follows after DigiLab_End */
enum {
    NEXT_LEAVE = 0,
    NEXT_SPECIES_LIST = 1,
    NEXT_DIGIVOLUTION = 2
};

/* DigiLabTask.step in DigiLab_Run: the screen */
enum {
    STEP_START = 0,
    STEP_MENU = 1,
    STEP_CHOOSE_DIGIMON = 10,
    STEP_CHOOSE_PARTNER = 30,
    STEP_ASK_DNA = 31,
    STEP_START_DNA = 32,
    STEP_PLAY_DNA = 33,
    STEP_CHOOSE_DIGIEGG = 40,
    STEP_ASK_ARMOR = 41,            /* armor digivolution and armor degeneration */
    STEP_PLAY_ARMOR = 42,
    STEP_CHOOSE_FOR_DIGIVOLUTION = 50,
    STEP_START_NAME = 60,
    STEP_NAME = 61
};

/* What the screens answer: 0 while they run, 0xff to go back. The other numbers differ from screen to screen. */
enum {
    SCREEN_RUNS = 0,
    SCREEN_NEXT = 1,
    MENU_CONVERT = 1,               /* DigiLab_RunMenu */
    MENU_DIGIVOLVE = 2,
    MENU_DNA_OR_ARMOR = 3,
    CHOSE_DNA = 1,                  /* DigiLab_ChooseDigimon */
    CHOSE_ARMOR = 2,
    CHOSE_DEGENERATE = 3,
    SCREEN_BACK = 0xff
};

/* DigiLabTask.options: what the chosen Digimon can do */
enum {
    OPTION_DNA = 1,
    OPTION_ARMOR = 2,
    OPTION_DEGENERATE = 4,
    OPTION_ANY_ARMOR = 6
};

/* DigiLabTask.action: lines of the small menu */
enum {
    ACTION_DNA = 0,
    ACTION_ARMOR = 1,
    ACTION_BACK = 2,
    ACTIONS = 3
};

/* DigiLabTask.state in DigiLab_RunMenu */
enum {
    MENU_STATE_OPEN = 0,
    MENU_STATE_WAIT = 1,
    MENU_STATE_CHOOSE = 2,
    MENU_STATE_CHOSEN = 3,
    MENU_STATE_LINES_OUT = 4,
    MENU_STATE_FADE_OUT = 5,
    MENU_STATE_WAIT_FADE = 6,
    MENU_STATE_CLOSE = 7,
    MENU_STATE_ASK_LEAVE = 10,
    MENU_STATE_WAIT_ANSWER = 11
};

/* the same in DigiLab_ChooseDigimon */
enum {
    CHOOSE_STATE_OPEN = 0,
    CHOOSE_STATE_OPEN_LIST = 1,
    CHOOSE_STATE_LIST = 2,
    CHOOSE_STATE_BACK = 3,
    CHOOSE_STATE_WAIT_BACK = 4,
    CHOOSE_STATE_OPEN_ACTIONS = 5,
    CHOOSE_STATE_ACTIONS = 6,
    CHOOSE_STATE_CLOSE_ACTIONS = 7,
    CHOOSE_STATE_CHOSEN = 8,
    CHOOSE_STATE_CLOSE = 9
};

/* the same in DigiLab_ChoosePartner and DigiLab_ChooseForDigivolution */
enum {
    LIST_STATE_OPEN = 0,
    LIST_STATE_OPEN_LIST = 1,
    LIST_STATE_LIST = 2,
    LIST_STATE_BACK = 3,
    LIST_STATE_WAIT_BACK = 4,
    LIST_STATE_CHOSEN = 5,
    LIST_STATE_WAIT_CHOSEN = 6
};

/* the same in DigiLab_AskResult */
enum {
    ASK_STATE_OPEN = 0,
    ASK_STATE_SHOW_DIGIMON = 1,
    ASK_STATE_ASK = 2,
    ASK_STATE_WAIT_ANSWER = 3,
    ASK_STATE_NO = 4,
    ASK_STATE_CLOSE_NO = 5,
    ASK_STATE_YES = 6,
    ASK_STATE_CLOSE_YES = 7
};

/* the same in DigiLab_PlayDnaDigivolve */
enum {
    DNA_STATE_OPEN = 0,
    DNA_STATE_START_MOVIE = 1,
    DNA_STATE_SWING = 2,
    DNA_STATE_TO_WHITE = 3,
    DNA_STATE_SHOW_RESULT = 4,
    DNA_STATE_WAIT_TEXTS = 5,
    DNA_STATE_CHANGE_DIGIMON = 6,
    DNA_STATE_CLOSE = 7,
    DNA_STATE_DONE = 8
};

/* the same in DigiLab_ChooseDigiEgg */
enum {
    EGG_STATE_OPEN = 0,
    EGG_STATE_CHOOSE = 1,
    EGG_STATE_FADE_OUT = 2,
    EGG_STATE_CLOSE = 3
};

/* the same in DigiLab_PlayArmorChange */
enum {
    ARMOR_STATE_OPEN = 0,
    ARMOR_STATE_START_MOVIE = 1,
    ARMOR_STATE_SHOW_OLD = 2,
    ARMOR_STATE_WAIT_TEXT = 3,
    ARMOR_STATE_SHOW_RESULT = 4,
    ARMOR_STATE_WAIT_TEXTS = 5,
    ARMOR_STATE_CLOSE_PANELS = 6,
    ARMOR_STATE_CLOSE = 7,
    ARMOR_STATE_CHANGE_DIGIMON = 8
};

/* DigiLabTask.nameState */
enum {
    NAME_STATE_OPEN = 0,
    NAME_STATE_WAIT = 1
};

/* What keys and pen mean for the menus; below 3 a line of the menu */
enum {
    INPUT_BACK = 3,
    INPUT_OK = 4,
    INPUT_PEN_DOWN = 0xfe,
    INPUT_NONE = 0xff,
    EGG_INPUT_SCROLL_BAR = 6,       /* in the list of DigiEggs, below 6 a row */
    EGG_INPUT_OK = 7,
    EGG_INPUT_BACK = 8
};

/* sizes and other numbers */
enum {
    NO_DIGIMON = -1,                /* DigiLabTask.slot and partnerSlot; species parameters of the sprites */
    MENU_LEAVE = 0xff,              /* DigiLabTask.menuLine */
    MENU_LINES = 3,
    WINDOWS = 4,                    /* of the scene */
    DIGIEGGS = 8,
    EGG_ROWS = 6,                   /* that the list shows at a time */
    NO_EGG = 0xffff,
    FADE_FRAMES = 32,
    FADED_EXT_COLORS = 0x7fd,       /* of an extended palette; 3 less than EXT_PALETTE_COLORS, why is not known */
    COLOR_BLACK = 0,
    COLOR_WHITE = 0xffff,
    BATTLE_SPRITE_TILES = 480,      /* room for the big Digimon */
    SWING_SPRITE_TILES = 512
};

/* sShownFlags */
enum {
    SPRITES_STARTED = 1,
    SPRITES_FIRST_SHOWN = 2,
    SPRITES_SECOND_SHOWN = 4,
    SPRITES_ANY_SHOWN = 6
};

/* sSwingState */
enum {
    SWING_START = 0,
    SWING_CREATE_FIRST = 1,
    SWING_MOVE_FIRST = 2,
    SWING_CREATE_SECOND = 3,
    SWING_MOVE_SECOND = 4,
    SWING_ENDED = 6
};

/* pictures: backgrounds of Background_LoadMain, graphics of the windows, images of the sprites */
enum {
    BACKGROUND_DIGILAB = 0x7f,      /* moves by a palette cycle */
    BACKGROUND_MENU = 0x6a,         /* in front of it in the main menu */
    GRAPHIC_PANEL = 0x62,           /* 15 x 16 tiles: status and profile */
    GRAPHIC_LINE = 0x64,            /* a line of text over the whole width */
    GRAPHIC_UPPER_EDGE = 0x6d,
    GRAPHIC_MENU = 0x9f,            /* the small menu */
    GRAPHIC_EGG_LIST = 0xb8,
    IMAGE_MENU_LINE = 0x255         /* two animations for each of the three lines: not chosen, chosen */
};

/* places in sMenuSprites and sEggSprites */
enum {
    MENU_SPRITE_LINE_1 = 1,
    MENU_SPRITE_LINE_2 = 2,
    MENU_SPRITE_LINE_3 = 3,
    MENU_SPRITE_BACK = 4,
    MENU_SPRITE_OK = 5,
    MENU_SPRITES = 6,
    EGG_SPRITE_ICONS = 2,           /* 2 to 7: plus the row */
    EGG_SPRITE_KNOB = 8,
    EGG_SPRITE_MARK_LEFT = 9,       /* the small menu uses the two marks too */
    EGG_SPRITE_MARK_RIGHT = 10,
    EGG_SPRITES = 11
};

/* gDigiLabTexts */
enum {
    TEXT_SELECT_MENU = 0,
    TEXT_MENU_LINES = 1,            /* 1 to 3 */
    TEXT_SELECT_DIGIMON = 4,        /* "Select Digimon you want to digivolve" */
    TEXT_SELECT_PARTNER = 5,        /* "Select Digimon to DNA digivolve with" */
    TEXT_AFTER_DNA = 6,             /* "Digimon after being DNA digivolved" */
    TEXT_AFTER_ARMOR = 7,
    TEXT_AFTER_DEGENERATE = 8,
    TEXT_SELECT_DIGIEGG = 10,
    TEXT_ASK_CLOSE = 31             /* "Do you want to close DigiLab PC?" */
};

/* system texts */
enum {
    SYSTEM_TEXT_ASK_DNA = 0xcc,         /* "DNA digivolve ... and ... to create a new Digimon, ...?" */
    SYSTEM_TEXT_ASK_ARMOR = 0xcd,
    SYSTEM_TEXT_ASK_APTITUDE_DNA = 0xce, /* "... to create a status changed ...?" */
    SYSTEM_TEXT_ASK_DEGENERATE = 0xcf
};

/* DigiLab_GetMessage: places in sMessageTexts. The rows 0 and 10 are for the scenes of digivolve_scenes.c. */
enum {
    MESSAGE_STAGE = 21,                 /* "... Digimon", with the stage of the new one */
    MESSAGE_BORN = 22,                  /* "... is born!!!" */
    MESSAGE_DNA = 30,                   /* "DNA Digivolve!!!" */
    MESSAGE_DNA_STAGE = 31,
    MESSAGE_DNA_NAME = 32,
    MESSAGE_ARMOR = 40,                 /* "Armor Digivolve!!!" */
    MESSAGE_ARMOR_STAGE = 41,
    MESSAGE_ARMOR_NAME = 42,
    MESSAGE_DEGENERATE = 50,            /* "Armor Degenerate!!!" */
    MESSAGE_DEGENERATE_STAGE = 51,
    MESSAGE_DEGENERATE_NAME = 52,
    MESSAGE_COUNT = 60
};

/* ---- types ---- */

/* files of a background, BgGraphics of background_loading.c */
typedef struct BgFiles {
    u8 files[0x18];
} BgFiles;

/* work area of the scene; DigiLabTask of scene_switch.c is the same */
typedef struct DigiLabTask {
    u8 pad00[0x1c];
    BgFiles mainBackground; /* 0x1c: layer 3 */
    BgFiles subBackground;  /* 0x34: layer 3 */
    BgFiles menuBackground; /* 0x4c: layer 2 of the main screen */
    u8 pad64[0x18];
    s32 slot;               /* 0x7c: place of the main Digimon in SaveData.digimon */
    s32 partnerSlot;        /* 0x80: the same for the partner */
    s32 subPaletteCycle;    /* 0x84 */
    u8 pad88[4];
    s32 mainPaletteCycle;   /* 0x8c */
    u8 pad90[4];
    s8 subFonts[5];         /* 0x94 */
    s8 mainFonts[5];        /* 0x99 */
    u8 pad9e[0x20];
    s16 lineX0;             /* 0xbe: how far the three menu lines are from their place, below 0 = to the left */
    s16 lineX1;
    s16 lineX2;
    u16 timer;              /* 0xc4: frames */
    u16 digiEgg;            /* 0xc6: the chosen one, id of the item */
    u8 padc8[2];
    u8 windows[WINDOWS];    /* 0xca */
    s8 graphics[WINDOWS];   /* 0xce: their graphics */
    u8 windowOpen[WINDOWS]; /* 0xd2 */
    u8 step;                /* 0xd6: STEP_; while it starts and ends a number of its own */
    u8 state;               /* 0xd7: within the step */
    u8 status;              /* 0xd8: STATUS_ */
    u8 unreadD9;            /* only set to 0 */
    u8 padda[5];
    u8 menuLine;            /* 0xdf: line of the main menu, or MENU_LEAVE */
    u8 action;              /* 0xe0: ACTION_ */
    u8 eggCursor;           /* 0xe1: row in the list of DigiEggs */
    u8 eggTop;              /* 0xe2: first DigiEgg shown */
    u8 next;                /* 0xe3: NEXT_ */
    u8 options;             /* 0xe4: OPTION_ */
    u8 usableEggs;          /* 0xe5: bit per sDigiEggs */
    u8 speciesChanged;      /* 0xe6: 1 = DNA digivolution, 0 = aptitude DNA digivolving */
    u8 nameState;           /* 0xe7: NAME_STATE_ */
} DigiLabTask;

typedef struct MessageTexts {
    u16 texts[MESSAGE_COUNT];
} MessageTexts;

/* the first members of what BattleSprite_Get returns */
typedef struct BattleSprite {
    s16 fractionX;
    s16 x;                  /* integer half of a 16.16 position */
    s16 fractionY;
    s16 y;
} BattleSprite;

/* what Window_Get returns, only the members used here */
typedef struct WindowInfo {
    u8 pad0[2];
    s8 bg;
    u8 pad3[5];
    u16 tile;               /* first tile of its texts */
} WindowInfo;

/* ---- functions of other files that this one calls with other types than they are defined with: so no shared header has them ---- */

extern double sin(double);
extern void Digimon_ChangeUp(DigimonData *digimon, s32 species, void *result);
extern void Digimon_ChangeDown(DigimonData *digimon, s32 species, void *result);
extern s32 SlidingText_Start(u16 *letters, s32 startX, s32 y, s32 goalX, s32 endX, s32 waitKey);
extern s32 SlidingText_IsDone(s32 id);
extern void Drifters_Start(s32 flags);
extern void Drifters_Stop(s32 unused);

/* NitroSDK gx.h */
static inline void GX_SetDispSelect(s32 sel)
{
    reg_GX_POWCNT = (reg_GX_POWCNT & ~POWCNT_MAIN_ON_TOP) | (sel << 15);
}

static inline void GX_SetOBJVRamModeChar(s32 mode)
{
    reg_GX_DISPCNT = (reg_GX_DISPCNT & ~0x00300010) | mode;
}

static inline void GXS_SetOBJVRamModeChar(s32 mode)
{
    reg_GXS_DB_DISPCNT = (reg_GXS_DB_DISPCNT & ~0x00300010) | mode;
}

static inline void GX_SetBGScrOffset(s32 offset)
{
    reg_GX_DISPCNT = (reg_GX_DISPCNT & ~0x38000000) | (offset << 27);
}

static inline void GX_SetBGCharOffset(s32 offset)
{
    reg_GX_DISPCNT = (reg_GX_DISPCNT & ~0x07000000) | (offset << 24);
}

/* ---- tables and variables ---- */

/* The +.. are the places in the .bss, from 0x02296D70 on.
 * 0x02296BE8 the three lines of the main menu, the back button, the OK button */
static TouchArea sMenuAreas[5] = {
    { 40, 64, 216, 80 }, { 40, 96, 216, 112 }, { 40, 128, 216, 144 }, { 16, 160, 48, 192 }, { 56, 160, 88, 192 },
};
/* 0x02296BD0 the lines of the small menu */
static TouchArea sActionAreas[ACTIONS] = {
    { 160, 80, 216, 95 }, { 160, 96, 216, 111 }, { 160, 112, 216, 127 },
};
/* 0x02296C48 sprites of the main menu. Nobody shows the first one */
static MenuSprite sMenuSprites[MENU_SPRITES] = {
    { 234, 128, 32, 0, 0, 0, 1, 1 },
    { IMAGE_MENU_LINE, -256, 56, 1, 0, 0, 1, 1 },
    { IMAGE_MENU_LINE, -256, 88, 1, 0, 2, 1, 1 },
    { IMAGE_MENU_LINE, -256, 120, 1, 0, 4, 1, 1 },
    { IMAGE_BACK, 16, 192, 3, 0, 0, 1, 1 },
    { IMAGE_CONFIRM, 56, 192, 4, 0, 0, 1, 1 },
};
/* 0x02296D98 */
static s32 sSwingAngle = 0;                 /* +28: degrees, -90..90 */
/* 0x02296D80 */
static s32 sUnusedSwingA = 0;               /* +10: stored, never read */
/* 0x02296E18 */
static DigimonData sResult = { 0 };         /* +A8: what the Digimon becomes */
/* 0x02296DA0 */
static float sUnusedSwingC = 0;             /* +30: stored, never read */
/* 0x02296D72 */
static u8 sSpriteScreen = 0;                /* +02: SCREEN_MAIN or SCREEN_SUB */
/* 0x02296BC0 the DigiEggs of an armor digivolution. Their order is that of the bits in usableEggs */
static u16 sDigiEggs[DIGIEGGS] = { 289, 290, 291, 292, 293, 294, 295, 296 };
/* 0x02296D73 */
static u8 sRedraw = 0;                      /* +03: 1 = the next DigiLab_ShowDigimon makes the sprites */
/* 0x02296DE4 */
static DigimonListState sListParams = { 0 }; /* +74 */
/* 0x02296DD0 */
static s32 sLowerMessage = 0;               /* +60: the sliding texts */
/* 0x02296DCC */
static s32 sUpperMessage = 0;               /* +5C */
/* 0x02296CA8 sprites of the list of DigiEggs: two that nobody shows, six icons, the knob, the two marks */
static MenuSprite sEggSprites[EGG_SPRITES] = {
    { 26, 16, 48, 0, 0, 0, 0, 1 },
    { 576, -256, 0, 1, 0, 0, 0, 1 },
    { IMAGE_BAG_ITEM, -256, 0, 2, 0, 0, 0, 1 },
    { IMAGE_BAG_ITEM, -256, 0, 2, 0, 0, 0, 1 },
    { IMAGE_BAG_ITEM, -256, 0, 2, 0, 0, 0, 1 },
    { IMAGE_BAG_ITEM, -256, 0, 2, 0, 0, 0, 1 },
    { IMAGE_BAG_ITEM, -256, 0, 2, 0, 0, 0, 1 },
    { IMAGE_BAG_ITEM, -256, 0, 2, 0, 0, 0, 1 },
    { IMAGE_SCROLL_KNOB, -256, 0, 3, 0, 0, 0, 1 },
    { IMAGE_MARK, -256, 0, 4, 0, 0, 0, 1 },
    { IMAGE_MARK, -256, 0, 4, 0, 0, 0, 1 },
};
/* 0x02296D90 */
static s32 sUnusedSwingB = 0;               /* +20: stored, never read */
/* 0x02296C10 six rows and the scroll bar */
static TouchArea sEggAreas[7] = {
    { 48, 64, 188, 79 }, { 48, 80, 188, 95 }, { 48, 96, 188, 111 }, { 48, 112, 188, 127 }, { 48, 128, 188, 143 },
    { 48, 144, 188, 159 }, { 192, 64, 208, 144 },
};
/* 0x02296DD4 */
static u16 sEggList[DIGIEGGS] = { 0 };      /* +64: the DigiEggs in the bag, NO_EGG behind the last */
/* 0x0228BE30 numbers for Help_GetText by MESSAGE_, ten per kind of message */
static const MessageTexts sMessageTexts = { {
    27, 28, 29, 30, 0, 0, 0, 0, 0, 0,
    31, 32, 33, 34, 0, 0, 0, 0, 0, 0,
    35, 36, 37, 0, 0, 0, 0, 0, 0, 0,
    77, 78, 79, 0, 0, 0, 0, 0, 0, 0,
    80, 81, 82, 0, 0, 0, 0, 0, 0, 0,
    83, 84, 85, 0, 0, 0, 0, 0, 0, 0,
} };
/* 0x02296D7C */
static s32 sSwingState = 0;                 /* +0C: SWING_ */
/* 0x02296D71 */
static u8 sShownFlags = 0;                  /* +01: SPRITES_ */
/* 0x02296DAC */
static s32 sSwingSpeed = 0;                 /* +3C: tenths of a degree */

/* ---- the functions of this file ---- */

void DigiLab_ClearDigimon(void);
void DigiLab_StartSprites(void);
void DigiLab_EndSprites(void);
void DigiLab_FadeOut(s32 screen, s16 step, u16 color);
s32 DigiLab_RunMenu(DigiLabTask *task);
s32 DigiLab_ChooseDigimon(DigiLabTask *task);
s32 DigiLab_ChoosePartner(DigiLabTask *task);
s32 DigiLab_AskResult(DigiLabTask *task);
s32 DigiLab_PlayDnaDigivolve(DigiLabTask *task);
s32 DigiLab_ChooseDigiEgg(DigiLabTask *task);
s32 DigiLab_ChooseForDigivolution(DigiLabTask *task);
s32 DigiLab_PlayArmorChange(DigiLabTask *task);
void DigiLab_FindOptions(DigiLabTask *task);
void DigiLab_MarkUnfitPartners(DigiLabTask *task);
void DigiLab_ClearMarks(void);
void DigiLab_MarkUnusable(void);
void DigiLab_MakeArmorResult(DigiLabTask *task);
void DigiLab_MakeDegenerateResult(DigiLabTask *task);
u16 DigiLab_GetDigimonIndex(DigimonData *digimon);
s32 DigiLab_RunNameEntry(DigiLabTask *task);

/* ---- functions ---- */

/* 0x022857B4 loads a graphic and opens a window with it as frame. Places and sizes in tiles; letters = room for the texts
 * (two tiles each), 0 = none */
void DigiLab_OpenWindow(DigiLabTask *task, s32 screen, s32 index, s32 graphic, s16 x, s16 y, s16 graphicX, s16 graphicY, s16 width,
                        s16 height, u16 letters, s8 palette)
{
    WindowDesc desc;

    if (screen == ON_MAIN) {
        desc.flags = 0;
        task->graphics[index] = WindowGraphic_LoadMain(graphic, -1, palette);
    } else {
        desc.flags = WINDOW_SUB;
        task->graphics[index] = WindowGraphic_LoadSub(graphic, -1, palette);
    }
    desc.x = x;
    desc.y = y;
    desc.graphic = task->graphics[index];
    desc.graphicX = graphicX;
    desc.graphicY = graphicY;
    desc.width = width;
    desc.height = height;
    desc.frameFill = 0;
    desc.textFill = 0;
    desc.textTiles = letters * 2;
    desc.frameTiles = 0;
    desc.objTiles = NO_TILES;
    desc.callback = 0;
    task->windows[index] = Window_Open(&desc);
    task->windowOpen[index] = 1;
}

/* 0x02285898 the same for a window without a frame, with the graphic in the layer of the texts */
void DigiLab_OpenPictureWindow(DigiLabTask *task, s32 screen, s32 index, s32 graphic, s16 x, s16 y, s16 graphicX,
                               s16 graphicY, s16 width, s16 height, u16 letters, s8 palette)
{
    WindowDesc desc;

    if (screen == ON_MAIN) {
        desc.flags = WINDOW_NO_FRAME | WINDOW_GRAPHIC_AS_TEXT;
        task->graphics[index] = WindowGraphic_LoadTextLayerMain(graphic, -1, palette);
    } else {
        desc.flags = WINDOW_NO_FRAME | WINDOW_GRAPHIC_AS_TEXT | WINDOW_SUB;
        task->graphics[index] = WindowGraphic_LoadTextLayerSub(graphic, -1, palette);
    }
    desc.x = x;
    desc.y = y;
    desc.graphic = task->graphics[index];
    desc.graphicX = graphicX;
    desc.graphicY = graphicY;
    desc.width = width;
    desc.height = height;
    desc.frameFill = 0;
    desc.textFill = 0;
    desc.frameTiles = NO_TILES;
    desc.textTiles = letters * 2;
    desc.objTiles = NO_TILES;
    desc.callback = 0;
    task->windows[index] = Window_Open(&desc);
    task->windowOpen[index] = 1;
}

/* 0x0228597C */
void DigiLab_CloseWindow(DigiLabTask *task, s32 index)
{
    Graphic_Release(task->graphics[index]);
    Window_Close(task->windows[index]);
    task->windowOpen[index] = 0;
}

/* 0x022859B0 at the end of the scene; windowOpen stays as it is */
void DigiLab_CloseAllWindows(DigiLabTask *task)
{
    u16 i;

    for (i = 0; i < WINDOWS; i++) {
        if (task->windowOpen[i] != 0) {
            Graphic_Release(task->graphics[i]);
            Window_Close(task->windows[i]);
        }
    }
}

/* 0x022859F4 writes a text into a window. x, y and width in tiles, firstLetter = where in the window's tiles it goes,
 * flags = DRAW_ */
void DigiLab_DrawText(DigiLabTask *task, s32 index, s32 x, s32 y, s16 width, u16 firstLetter, s32 flags, void *text)
{
    Window_DrawText(task->windows[index], x, y, width, 2, text, firstLetter * 2, FONT_00, flags);
}

/* 0x02285A4C the same with palette 8 and color 3, for a window of DigiLab_OpenPictureWindow */
void DigiLab_DrawTextColored(DigiLabTask *task, s32 index, s32 x, s32 y, s16 width, u16 firstLetter, s32 flags,
                             void *text)
{
    Window_DrawTextColored(task->windows[index], x, y, width, 2, text, firstLetter * 2, 8, 3, 2, flags);
}

/* 0x02285AB4 shows one or two Digimon (NO_DIGIMON = none) on the screen of DigiLab_SetSpriteScreen. The sprites are made only if
 * sRedraw is set */
void DigiLab_ShowDigimon(DigiLabTask *task, s32 species0, s32 species1, s32 x0, s16 y0, s16 x1, s16 y1)
{
    static BattleSprite *firstSprite = 0;   /* +08: stored, never read */
    static BattleSprite *secondSprite = 0;  /* +1C: the same */
    s32 picture;
    PictureOffset *offset;

    if (sRedraw != 0) {
        if (species0 != NO_DIGIMON) {
            picture = Species_GetBattleSprite(species0);
            offset = BattlePicture_GetOffset((u16)picture);
            if (sSpriteScreen == SCREEN_SUB) {
                BattleSprite_Create((u16)picture, x0 + offset->x, y0 + offset->y, 0, 0, 0, 0, 0, BATTLE_SPRITE_SUB);
            } else {
                BattleSprite_Create((u16)picture, x0 + offset->x, y0 + offset->y, 0, 0, 0, 0, 0, BATTLE_SPRITE_MAIN);
            }
            firstSprite = BattleSprite_Get(0, BATTLE_SPRITE_MAIN);
            sShownFlags |= SPRITES_FIRST_SHOWN;
        }
        if (species1 != NO_DIGIMON) {
            picture = Species_GetBattleSprite(species1);
            offset = BattlePicture_GetOffset((u16)picture);
            if (sSpriteScreen == SCREEN_SUB) {
                BattleSprite_Create((u16)picture, x1 + offset->x, y1 + offset->y, 1, 1, 0, 0, 0, BATTLE_SPRITE_SUB);
            } else {
                BattleSprite_Create((u16)picture, x1 + offset->x, y1 + offset->y, 1, 1, 0, 0, 0, BATTLE_SPRITE_MAIN);
            }
            secondSprite = BattleSprite_Get(1, BATTLE_SPRITE_MAIN);
            sShownFlags |= SPRITES_SECOND_SHOWN;
        }
        sRedraw = 0;
    }

    if (species0 != NO_DIGIMON) {
        if (sSpriteScreen == SCREEN_SUB) {
            BattleSprite_ClearFlags(0, SPRITE_HIDDEN, BATTLE_SPRITE_SUB);
            BattleSprite_SetPriority(0, 0, BATTLE_SPRITE_SUB);
        } else {
            BattleSprite_ClearFlags(0, SPRITE_HIDDEN, BATTLE_SPRITE_MAIN);
            BattleSprite_SetPriority(0, 0, BATTLE_SPRITE_MAIN);
        }
    } else {
        if (sSpriteScreen == SCREEN_SUB) {
            BattleSprite_AddFlags(0, SPRITE_HIDDEN, BATTLE_SPRITE_SUB);
        } else {
            BattleSprite_AddFlags(0, SPRITE_HIDDEN, BATTLE_SPRITE_MAIN);
        }
    }

    if (species1 != NO_DIGIMON) {
        if (sSpriteScreen == SCREEN_SUB) {
            BattleSprite_ClearFlags(1, SPRITE_HIDDEN, BATTLE_SPRITE_SUB);
            BattleSprite_SetPriority(1, 0, BATTLE_SPRITE_SUB);
        } else {
            BattleSprite_ClearFlags(1, SPRITE_HIDDEN, BATTLE_SPRITE_MAIN);
            BattleSprite_SetPriority(1, 0, BATTLE_SPRITE_MAIN);
        }
    } else {
        if (sSpriteScreen == SCREEN_SUB) {
            BattleSprite_AddFlags(1, SPRITE_HIDDEN, BATTLE_SPRITE_SUB);
        } else {
            BattleSprite_AddFlags(1, SPRITE_HIDDEN, BATTLE_SPRITE_MAIN);
        }
    }
}

/* 0x02285D98 called wherever the Digimon should go. But it deletes the sprites only when neither of the two is marked as shown, so
 * after DigiLab_ShowDigimon it does nothing; DigiLab_EndSprites, which mostly follows, deletes them */
void DigiLab_ClearDigimon(void)
{
    u8 flags = sShownFlags;

    if (!(flags & SPRITES_STARTED)) {
        return;
    }
    if (flags & SPRITES_FIRST_SHOWN) {
        return;
    }
    if (flags & SPRITES_SECOND_SHOWN) {
        return;
    }
    sShownFlags = flags & ~SPRITES_ANY_SHOWN;
    BattleSprite_DeleteAll(BATTLE_SPRITE_SUB);
    BattleSprite_DeleteAll(BATTLE_SPRITE_MAIN);
}

/* 0x02285DDC moves the Digimon shown; the species are needed for the offsets of their pictures */
void DigiLab_MoveDigimon(s32 species0, s32 species1, s16 x0, s16 y0, s16 x1, s16 y1)
{
    PictureOffset *offset;
    BattleSprite *sprite;

    if (species0 != NO_DIGIMON) {
        offset = BattlePicture_GetOffset(Species_GetBattleSprite(species0));
        if (sSpriteScreen == SCREEN_SUB) {
            sprite = BattleSprite_Get(0, BATTLE_SPRITE_SUB);
            if (sprite != 0) {
                sprite->x = x0 + offset->x;
                sprite->y = y0 + offset->y;
            }
        } else {
            sprite = BattleSprite_Get(0, BATTLE_SPRITE_MAIN);
            if (sprite != 0) {
                sprite->x = x0 + offset->x;
                sprite->y = y0 + offset->y;
            }
        }
    }
    if (species1 == NO_DIGIMON) {
        return;
    }
    offset = BattlePicture_GetOffset(Species_GetBattleSprite(species1));
    if (sSpriteScreen == SCREEN_SUB) {
        sprite = BattleSprite_Get(1, BATTLE_SPRITE_SUB);
        if (sprite == 0) {
            return;
        }
        sprite->x = x1 + offset->x;
        sprite->y = y1 + offset->y;
        return;
    }
    sprite = BattleSprite_Get(1, BATTLE_SPRITE_MAIN);
    if (sprite == 0) {
        return;
    }
    sprite->x = x1 + offset->x;
    sprite->y = y1 + offset->y;
}

/* 0x02285F18 gets room for the battle sprites on the chosen screen, once */
void DigiLab_StartSprites(void)
{
    u8 flags = sShownFlags;

    if (flags & SPRITES_STARTED) {
        return;
    }
    sShownFlags = flags | SPRITES_STARTED;
    if (sSpriteScreen == SCREEN_SUB) {
        BattleSprite_Start(-1, BATTLE_SPRITE_TILES);
    } else {
        BattleSprite_Start(BATTLE_SPRITE_TILES, -1);
    }
}

/* 0x02285F64 deletes the sprites and gives the room back. When no Digimon was shown, SPRITES_STARTED stays set */
void DigiLab_EndSprites(void)
{
    u8 flags = sShownFlags;

    if (!(flags & SPRITES_STARTED)) {
        return;
    }
    if ((flags & SPRITES_FIRST_SHOWN) || (flags & SPRITES_SECOND_SHOWN)) {
        BattleSprite_DeleteAll(BATTLE_SPRITE_SUB);
        BattleSprite_DeleteAll(BATTLE_SPRITE_MAIN);
        sShownFlags &= ~SPRITES_STARTED;
    }
    sShownFlags &= ~SPRITES_ANY_SHOWN;
    BattleSprite_End();
}

/* 0x02285FC4 SCREEN_MAIN or SCREEN_SUB; everybody asks for the main screen */
void DigiLab_SetSpriteScreen(u8 screen)
{
    sSpriteScreen = screen;
}

/* 0x02285FD4 the swing of the DNA digivolution begins at the left */
void DigiLab_StartSwing(void)
{
    sSwingAngle = -90;
    sSwingSpeed = 1;
    sSwingState = SWING_START;
}

/* 0x02285FF8 clears angle and speed; the state stays */
void DigiLab_ResetSwing(void)
{
    sSwingAngle = 0;
    sSwingSpeed = 0;
}

/* 0x02286010 */
void DigiLab_EndSwing(void)
{
    BattleSprite_DeleteAll(BATTLE_SPRITE_MAIN);
    BattleSprite_End();
    sSwingState = SWING_ENDED;
}

#define PI 3.14159265f
#define SIN_DEG(deg) ((float)sin(PI * (deg) / 180.0f))

/* 0x02286034 one frame of the swing on the main screen: the two Digimon cross the screen from left to right in turn,
 * faster and faster. With species1 = NO_DIGIMON the first one comes in from the left and stays in the middle. Always
 * answers 0 */
s32 DigiLab_UpdateSwing(s32 species0, s32 species1)
{
    s32 angle = sSwingAngle;
    s32 x0 = 128.0f + 256.0f * SIN_DEG(angle);
    s32 x1 = 128.0f + 256.0f * SIN_DEG(angle);
    PictureOffset *offset;
    BattleSprite *sprite;
    s32 picture;
    s32 speed = sSwingSpeed;

    sSwingAngle += speed / 10;
    if (speed < 100) {
        sSwingSpeed = speed + 1;
    }

    if (species1 != NO_DIGIMON) {
        if (sSwingState == SWING_START) {
            BattleSprite_Start(SWING_SPRITE_TILES, -1);
            sSwingState++;
        } else if (sSwingState == SWING_CREATE_FIRST) {
            picture = Species_GetBattleSprite(species0);
            offset = BattlePicture_GetOffset(picture);
            if (offset != 0) {
                BattleSprite_Create(picture, x0 + offset->x, offset->y + 56, 0, 0, 0, 0, 0, BATTLE_SPRITE_MAIN);
                BattleSprite_ClearFlags(0, SPRITE_HIDDEN, BATTLE_SPRITE_MAIN);
                BattleSprite_SetPriority(0, 0, BATTLE_SPRITE_MAIN);
            }
            sSwingState++;
        } else if (sSwingState == SWING_MOVE_FIRST) {
            offset = BattlePicture_GetOffset(Species_GetBattleSprite(species0));
            if (offset != 0) {
                sprite = BattleSprite_Get(0, BATTLE_SPRITE_MAIN);
                if (sprite != 0) {
                    sprite->x = x0 + offset->x;
                    sprite->y = offset->y + 56;
                }
                if (sSwingAngle > 90) {
                    Character_RemoveAllMain();
                    BattleSprite_DeleteAll(BATTLE_SPRITE_MAIN);
                    sSwingState++;
                    sSwingAngle = -90;
                }
            }
        } else if (sSwingState == SWING_CREATE_SECOND) {
            picture = Species_GetBattleSprite(species1);
            offset = BattlePicture_GetOffset(picture);
            if (offset != 0) {
                BattleSprite_Create(picture, x1 + offset->x, offset->y + 56, 0, 0, 0, 0, 0, BATTLE_SPRITE_MAIN);
                BattleSprite_ClearFlags(0, SPRITE_HIDDEN, BATTLE_SPRITE_MAIN);
                BattleSprite_SetPriority(0, 0, BATTLE_SPRITE_MAIN);
            }
            sSwingState++;
        } else if (sSwingState == SWING_MOVE_SECOND) {
            offset = BattlePicture_GetOffset(Species_GetBattleSprite(species1));
            if (offset != 0) {
                sprite = BattleSprite_Get(0, BATTLE_SPRITE_MAIN);
                if (sprite != 0) {
                    sprite->x = x1 + offset->x;
                    sprite->y = offset->y + 56;
                }
                if (sSwingAngle > 90) {
                    Character_RemoveAllMain();
                    BattleSprite_DeleteAll(BATTLE_SPRITE_MAIN);
                    sSwingState = SWING_CREATE_FIRST;
                    sSwingAngle = -90;
                }
            }
        }
    } else {
        if (sSwingState == SWING_START) {
            BattleSprite_Start(SWING_SPRITE_TILES, -1);
            sSwingAngle = -90;
            sSwingSpeed = 100;
            sSwingState++;
        } else if (sSwingState == SWING_CREATE_FIRST) {
            picture = Species_GetBattleSprite(species0);
            offset = BattlePicture_GetOffset(picture);
            if (offset != 0) {
                s32 x = 128.0f * SIN_DEG(sSwingAngle);

                BattleSprite_Create(picture, x + offset->x, offset->y + 144, 0, 0, 0, 0, 0, BATTLE_SPRITE_MAIN);
                BattleSprite_ClearFlags(0, SPRITE_HIDDEN, BATTLE_SPRITE_MAIN);
                BattleSprite_SetPriority(0, 2, BATTLE_SPRITE_MAIN);
            }
            sSwingState++;
        } else if (sSwingState == SWING_MOVE_FIRST) {
            s32 x;

            if (sSwingAngle < 90) {
                sSwingAngle++;
            } else {
                sSwingAngle = 90;
            }
            offset = BattlePicture_GetOffset(Species_GetBattleSprite(species0));
            x = 128.0f * SIN_DEG(sSwingAngle);
            sprite = BattleSprite_Get(0, BATTLE_SPRITE_MAIN);
            if (sprite != 0) {
                sprite->x = x + offset->x;
                sprite->y = offset->y + 56;
            }
        }
    }
    return 0;
}

/* 0x0228653C before DigiLab_OpenStatus */
void DigiLab_StartStatus(void)
{
    MenuPanels_Start();
}

/* 0x02286548 */
void DigiLab_CloseStatus(void)
{
    StatusPanel_DeleteSprites(0);
    StatusPanel_Close(0);
    MenuPanels_Stop();
}

/* 0x02286564 opens the status panel beside a list, in window 1 on the main screen. digimon = 0 closes it */
void DigiLab_OpenStatus(DigiLabTask *task, DigimonData *digimon)
{
    StatusPanelSetup setup;
    WindowInfo *window = Window_Get(task->windows[1]);

    if (digimon == 0) {
        StatusPanel_DeleteSprites(0);
        StatusPanel_Close(0);
        return;
    }
    setup.y = 5;
    setup.nameY = 1;
    setup.window = task->windows[1];
    setup.x = 1;
    setup.nameX = 1;
    setup.digimon = digimon;
    setup.labelPalette = 9;
    setup.textColors[0] = 0;
    setup.textColors[1] = 0;
    setup.textColors[2] = 0;
    setup.textColors[3] = 0;
    setup.textColors[4] = 0;
    setup.priority = 0;
    setup.hpLabelPalette = 8;
    setup.iconPalette = 7;
    setup.gaugePalette = 6;
    setup.bg = window->bg;
    setup.tile = window->tile;
    setup.font = FONT_00;
    setup.showBonuses = 0;
    setup.flags = DRAW_NORMAL;
    StatusPanel_Open(0, &setup);
}

/* 0x02286630 */
void DigiLab_SetStatusDigimon(DigimonData *digimon)
{
    StatusPanel_SetDigimon(0, digimon);
}

/* 0x02286644 before DigiLab_OpenResultPanels */
void DigiLab_StartResultPanels(void)
{
    MenuPanels_Start();
}

/* 0x02286650 */
void DigiLab_CloseResultPanels(void)
{
    ProfilePanel_DeleteSprites(1);
    ProfilePanel_Close(1);
    StatusPanel_DeleteSprites(0);
    StatusPanel_Close(0);
    MenuPanels_Stop();
}

/* 0x0228667C shows the new Digimon after the animation on the sub screen: status in window 0, profile in window 1.
 * digimon = 0 closes both */
void DigiLab_OpenResultPanels(DigiLabTask *task, DigimonData *digimon)
{
    ProfilePanelSetup profile;
    StatusPanelSetup status;
    WindowInfo *window = Window_Get(task->windows[0]);

    if (digimon == 0) {
        StatusPanel_DeleteSprites(0);
        StatusPanel_Close(0);
    } else {
        status.y = 5;
        status.nameY = 1;
        status.window = task->windows[0];
        status.x = 1;
        status.nameX = 1;
        status.digimon = digimon;
        status.labelPalette = 9;
        status.textColors[0] = 0;
        status.textColors[1] = 0;
        status.textColors[2] = 0;
        status.textColors[3] = 0;
        status.textColors[4] = 0;
        status.priority = 1;
        status.hpLabelPalette = 8;
        status.iconPalette = 7;
        status.gaugePalette = 6;
        status.bg = window->bg;
        status.tile = window->tile;
        status.font = FONT_00;
        status.showBonuses = 0;
        status.flags = DRAW_SUB;
        StatusPanel_Open(0, &status);
    }
    window = Window_Get(task->windows[1]);
    if (digimon == 0) {
        ProfilePanel_DeleteSprites(1);
        ProfilePanel_Close(1);
        return;
    }
    profile.window = task->windows[1];
    profile.x = 1;
    profile.y = 1;
    profile.digimon = digimon;
    profile.labelPalette = 5;
    profile.elementPalette = 4;
    profile.friendshipPalette = 2;
    profile.unreadPalette = 3;
    profile.textColors[0] = 0;
    profile.textColors[1] = 0;
    profile.textColors[2] = 0;
    profile.textColors[3] = 0;
    profile.textColors[4] = 0;
    profile.priority = 1;
    profile.bg = window->bg;
    profile.tile = window->tile;
    profile.font = FONT_00;
    profile.flags = DRAW_SUB;
    ProfilePanel_Open(1, &profile);
}

/* 0x022867E4 loads the backgrounds of the main menu (on = 1) or frees them */
void DigiLab_ShowMenuBackgrounds(DigiLabTask *task, s32 on)
{
    if (on == 0) {
        Video_SetLayersMain(0);
        Video_SetLayersSub(0);
        Background_Free(&task->subBackground);
        Background_Free(&task->menuBackground);
        Background_Free(&task->mainBackground);
        PaletteCycle_StopMain(task->mainPaletteCycle);
        PaletteCycle_StopSub(task->subPaletteCycle);
        Background_FillMain(2, 0, 0, SCREEN_TILES_X, SCREEN_TILES_Y, 0);
        Background_FillMain(3, 0, 0, SCREEN_TILES_X, SCREEN_TILES_Y, 0);
        Background_FillSub(2, 0, 0, SCREEN_TILES_X, SCREEN_TILES_Y, 0);
        Background_FillSub(3, 0, 0, SCREEN_TILES_X, SCREEN_TILES_Y, 0);
        return;
    }
    Video_SetLayersMain(0x1F);
    Video_SetLayersSub(0x1B);
    Background_FillMain(2, 0, 0, SCREEN_TILES_X, SCREEN_TILES_Y, 0);
    Background_FillMain(3, 0, 0, SCREEN_TILES_X, SCREEN_TILES_Y, 0);
    Background_FillSub(2, 0, 0, SCREEN_TILES_X, SCREEN_TILES_Y, 0);
    Background_FillSub(3, 0, 0, SCREEN_TILES_X, SCREEN_TILES_Y, 0);
    Background_LoadMain(&task->mainBackground, BACKGROUND_DIGILAB, 3, 3);
    Background_LoadMain(&task->menuBackground, BACKGROUND_MENU, 2, 4);
    Background_LoadSub(&task->subBackground, BACKGROUND_DIGILAB, 3, 3);
    task->subPaletteCycle = PaletteCycle_StartSub(50, 14, 3, 1, PALETTE_ENDLESS);
    task->mainPaletteCycle = PaletteCycle_StartMain(50, 14, 3, 1, PALETTE_ENDLESS);
}

/* 0x022869D0 the same for the two animations. The movie runs on the main screen, so only the sub screen gets a background.
 * Off sets both screens up again: video banks, modes, order and places of the backgrounds */
void DigiLab_ShowAnimationBackgrounds(DigiLabTask *task, s32 on)
{
    if (on == 0) {
        Video_SetLayersMain(0);
        Video_SetLayersSub(0);
        Background_Free(&task->subBackground);
        PaletteCycle_StopSub(task->subPaletteCycle);
        Background_FillMain(2, 0, 0, SCREEN_TILES_X, SCREEN_TILES_Y, 0);
        Background_FillMain(3, 0, 0, SCREEN_TILES_X, SCREEN_TILES_Y, 0);
        Background_FillSub(2, 0, 0, SCREEN_TILES_X, SCREEN_TILES_Y, 0);
        Background_FillSub(3, 0, 0, SCREEN_TILES_X, SCREEN_TILES_Y, 0);
        Video_ResetTilesMain(1, 1, 1, 1, 1);
        Video_ResetTilesSub(1, 1, 1, 1, 1);
        GX_SetDispSelect(1);
        GX_SetBankForBG(1);
        GX_SetBankForSubBG(4);
        GX_SetBankForOBJ(2);
        GX_SetBankForSubOBJ(8);
        GX_SetGraphicsMode(1, 0, 0);
        GXS_SetGraphicsMode(0);
        GX_SetOBJVRamModeChar(0x200010);
        GXS_SetOBJVRamModeChar(0x200010);
        Video_SetLayersMain(0x1F);
        Video_SetLayersSub(0x1F);
        Background_SetPrioritiesMain(0, 1, 2, 3);
        Background_SetPrioritiesSub(0, 1, 2, 3);
        GX_SetBGScrOffset(0);
        GX_SetBGCharOffset(0);
        GX_SetBankForBGExtPltt(0x10);
        GX_SetBankForOBJExtPltt(0x20);
        GX_SetBankForSubBGExtPltt(0x80);
        GX_SetBankForSubOBJExtPltt(0x100);
        reg_G2S_DB_BG0CNT = (reg_G2S_DB_BG0CNT & 0x43) | 0x4004;
        reg_G2S_DB_BG1CNT = (reg_G2S_DB_BG1CNT & 0x43) | 0x420C;
        reg_G2S_DB_BG2CNT = (reg_G2S_DB_BG2CNT & 0x43) | 0x4414;
        reg_G2S_DB_BG3CNT = (reg_G2S_DB_BG3CNT & 0x43) | 0x4618;
        reg_G2_BG0CNT = (reg_G2_BG0CNT & 0x43) | 0x4004;
        reg_G2_BG1CNT = (reg_G2_BG1CNT & 0x43) | 0x420C;
        reg_G2_BG2CNT = (reg_G2_BG2CNT & 0x43) | 0x4414;
        reg_G2_BG3CNT = (reg_G2_BG3CNT & 0x43) | 0x4618;
    } else {
        Video_SetLayersMain(0x1F);
        Video_SetLayersSub(0x1F);
        Background_FillMain(2, 0, 0, SCREEN_TILES_X, SCREEN_TILES_Y, 0);
        Background_FillMain(3, 0, 0, SCREEN_TILES_X, SCREEN_TILES_Y, 0);
        Background_FillSub(2, 0, 0, SCREEN_TILES_X, SCREEN_TILES_Y, 0);
        Background_FillSub(3, 0, 0, SCREEN_TILES_X, SCREEN_TILES_Y, 0);
        Background_LoadSub(&task->subBackground, BACKGROUND_DIGILAB, 3, 3);
        task->subPaletteCycle = PaletteCycle_StartSub(50, 14, 3, 1, PALETTE_ENDLESS);
    }
}

/* 0x02286D40 the same for the lists and the question */
void DigiLab_ShowListBackgrounds(DigiLabTask *task, s32 on)
{
    if (on == 0) {
        Video_SetLayersMain(0);
        Video_SetLayersSub(0);
        Background_Free(&task->mainBackground);
        Background_Free(&task->subBackground);
        PaletteCycle_StopMain(task->mainPaletteCycle);
        PaletteCycle_StopSub(task->subPaletteCycle);
        Background_FillMain(2, 0, 0, SCREEN_TILES_X, SCREEN_TILES_Y, 0);
        Background_FillMain(3, 0, 0, SCREEN_TILES_X, SCREEN_TILES_Y, 0);
        Background_FillSub(2, 0, 0, SCREEN_TILES_X, SCREEN_TILES_Y, 0);
        Background_FillSub(3, 0, 0, SCREEN_TILES_X, SCREEN_TILES_Y, 0);
        return;
    }
    Video_SetLayersMain(0x1B);
    Video_SetLayersSub(0x1B);
    Background_FillMain(2, 0, 0, SCREEN_TILES_X, SCREEN_TILES_Y, 0);
    Background_FillMain(3, 0, 0, SCREEN_TILES_X, SCREEN_TILES_Y, 0);
    Background_FillSub(2, 0, 0, SCREEN_TILES_X, SCREEN_TILES_Y, 0);
    Background_FillSub(3, 0, 0, SCREEN_TILES_X, SCREEN_TILES_Y, 0);
    Background_LoadMain(&task->mainBackground, BACKGROUND_DIGILAB, 3, 3);
    Background_LoadSub(&task->subBackground, BACKGROUND_DIGILAB, 3, 3);
    task->subPaletteCycle = PaletteCycle_StartSub(50, 14, 3, 1, PALETTE_ENDLESS);
    task->mainPaletteCycle = PaletteCycle_StartMain(50, 14, 3, 1, PALETTE_ENDLESS);
}

/* 0x02286F10 the same for the name entry */
void DigiLab_ShowNameBackgrounds(DigiLabTask *task, s32 on)
{
    if (on == 0) {
        Video_SetLayersMain(0);
        Video_SetLayersSub(0);
        Background_Free(&task->subBackground);
        Background_Free(&task->mainBackground);
        PaletteCycle_StopMain(task->mainPaletteCycle);
        PaletteCycle_StopSub(task->subPaletteCycle);
        Background_FillMain(2, 0, 0, SCREEN_TILES_X, SCREEN_TILES_Y, 0);
        Background_FillMain(3, 0, 0, SCREEN_TILES_X, SCREEN_TILES_Y, 0);
        Background_FillSub(2, 0, 0, SCREEN_TILES_X, SCREEN_TILES_Y, 0);
        Background_FillSub(3, 0, 0, SCREEN_TILES_X, SCREEN_TILES_Y, 0);
        return;
    }
    Video_SetLayersMain(0x1F);
    Video_SetLayersSub(0x1F);
    Background_FillMain(2, 0, 0, SCREEN_TILES_X, SCREEN_TILES_Y, 0);
    Background_FillMain(3, 0, 0, SCREEN_TILES_X, SCREEN_TILES_Y, 0);
    Background_FillSub(2, 0, 0, SCREEN_TILES_X, SCREEN_TILES_Y, 0);
    Background_FillSub(3, 0, 0, SCREEN_TILES_X, SCREEN_TILES_Y, 0);
    Background_LoadMain(&task->mainBackground, BACKGROUND_DIGILAB, 3, 3);
    Background_LoadSub(&task->subBackground, BACKGROUND_DIGILAB, 3, 3);
    task->subPaletteCycle = PaletteCycle_StartSub(50, 14, 3, 1, PALETTE_ENDLESS);
    task->mainPaletteCycle = PaletteCycle_StartMain(50, 14, 3, 1, PALETTE_ENDLESS);
    Background_SetPrioritiesMain(0, 1, 2, 3);
    Background_SetPrioritiesSub(0, 1, 2, 3);
}

/* 0x02287108 STATUS_START: sets both screens up and loads the fonts, then DigiLab_Run follows. Also after the screens of
 * the overlays 7 and 11 */
void DigiLab_Start(DigiLabTask *task)
{
    switch (task->step) {
    case 0:
        Screen_SetMode(13);
        Background_SetPrioritiesMain(0, 1, 2, 3);
        Background_SetPrioritiesSub(0, 1, 2, 3);
        sShownFlags = 0;
        Background_SetScrollMain(0, 0, 0);
        Background_SetScrollMain(1, 0, 0);
        Background_SetScrollMain(2, 0, 0);
        Background_SetScrollMain(3, 0, 0);
        Background_SetScrollSub(0, 0, 0);
        Background_SetScrollSub(1, 0, 0);
        Background_SetScrollSub(2, 0, 0);
        Background_SetScrollSub(3, 0, 0);
        task->subFonts[0] = Font_LoadSub(FONT_00, -1, 0);
        task->subFonts[3] = Font_LoadSub(FONT_S2, -1, 0);
        task->subFonts[4] = Font_LoadSub(FONT_DG, -1, 0);
        task->subFonts[1] = Font_LoadSub(FONT_B00, -1, 1);
        task->subFonts[2] = Font_LoadSub(FONT_S, -1, 2);
        task->mainFonts[0] = Font_LoadMain(FONT_00, -1, 0);
        task->mainFonts[3] = Font_LoadMain(FONT_S2, -1, 0);
        task->mainFonts[4] = Font_LoadMain(FONT_DG, -1, 0);
        task->mainFonts[1] = Font_LoadMain(FONT_B00, -1, 1);
        task->mainFonts[2] = Font_LoadMain(FONT_S, -1, 2);
        Window_SetLayersSub(0, 1);
        Window_SetLayersMain(0, 1);
        task->windowOpen[3] = 0;
        task->windowOpen[2] = 0;
        task->windowOpen[1] = 0;
        task->windowOpen[0] = 0;
        task->unreadD9 = 0;
        task->status = STATUS_START;
        task->state = 0;
        task->step = 1;
        task->next = NEXT_LEAVE;
        break;
    case 1:
        task->status = STATUS_RUN;
        task->step = STEP_START;
        break;
    }
}

/* 0x02287308 STATUS_END: fades out, frees everything and does what next says */
void DigiLab_End(DigiLabTask *task)
{
    switch (task->step) {
    case 0:
        DigiLab_FadeOut(ON_MAIN, 2, COLOR_BLACK);
        DigiLab_FadeOut(ON_SUB, 2, COLOR_BLACK);
        task->timer = FADE_FRAMES;
        task->step++;
        break;
    case 1:
        if (task->timer != 0) {
            task->timer--;
            return;
        }
        MenuSprites_Delete();
        DigiLab_CloseAllWindows(task);
        Sprite_DeleteAllMain();
        Sprite_DeleteAllSub();
        Character_RemoveAllMain();
        Character_RemoveAllSub();
        Font_ReleaseSlotMain(task->mainFonts[2]);
        Font_ReleaseSlotMain(task->mainFonts[1]);
        Font_ReleaseSlotMain(task->mainFonts[4]);
        Font_ReleaseSlotMain(task->mainFonts[3]);
        Font_ReleaseSlotMain(task->mainFonts[0]);
        Font_ReleaseSlotSub(task->subFonts[2]);
        Font_ReleaseSlotSub(task->subFonts[1]);
        Font_ReleaseSlotSub(task->subFonts[4]);
        Font_ReleaseSlotSub(task->subFonts[3]);
        Font_ReleaseSlotSub(task->subFonts[0]);
        if (task->next == NEXT_LEAVE) {
            Sound_StopMusic();
            task->status = STATUS_OVER;
            gSceneState = SCENE_SCREEN_DONE;
            Task_End(Task_GetCurrent());
            Video_SetLayersMain(0x1F);
            Video_SetLayersSub(0x1F);
            return;
        }
        if (task->next == NEXT_SPECIES_LIST) {
            task->status = STATUS_SPECIES_LIST;
            task->step = 0;
            return;
        }
        if (task->next == NEXT_DIGIVOLUTION) {
            task->status = STATUS_DIGIVOLUTION;
            task->step = 0;
        }
        break;
    }
}

/* 0x0228745C fades one screen in from a color, by step of the 31 grades every frame */
void DigiLab_FadeIn(s32 screen, s16 step, u16 color)
{
    if (screen == ON_MAIN) {
        Palette_FadeInMain(COLORS_BG, PALETTE_COLORS, color, 0, step);
        Palette_FadeInMain(COLORS_OBJ, PALETTE_COLORS, color, 0, step);
        Palette_FadeInMain(COLORS_BG_EXT, FADED_EXT_COLORS, color, 0, step);
        Palette_FadeInMain(COLORS_OBJ_EXT, FADED_EXT_COLORS, color, 0, step);
        return;
    }
    Palette_FadeInSub(COLORS_BG, PALETTE_COLORS, color, 0, step);
    Palette_FadeInSub(COLORS_OBJ, PALETTE_COLORS, color, 0, step);
    Palette_FadeInSub(COLORS_BG_EXT, FADED_EXT_COLORS, color, 0, step);
    Palette_FadeInSub(COLORS_OBJ_EXT, FADED_EXT_COLORS, color, 0, step);
}

/* 0x02287528 the same out to a color */
void DigiLab_FadeOut(s32 screen, s16 step, u16 color)
{
    if (screen == ON_MAIN) {
        Palette_FadeOutMain(COLORS_BG, PALETTE_COLORS, color, 0, step);
        Palette_FadeOutMain(COLORS_OBJ, PALETTE_COLORS, color, 0, step);
        Palette_FadeOutMain(COLORS_BG_EXT, FADED_EXT_COLORS, color, 0, step);
        Palette_FadeOutMain(COLORS_OBJ_EXT, FADED_EXT_COLORS, color, 0, step);
        return;
    }
    Palette_FadeOutSub(COLORS_BG, PALETTE_COLORS, color, 0, step);
    Palette_FadeOutSub(COLORS_OBJ, PALETTE_COLORS, color, 0, step);
    Palette_FadeOutSub(COLORS_BG_EXT, FADED_EXT_COLORS, color, 0, step);
    Palette_FadeOutSub(COLORS_OBJ_EXT, FADED_EXT_COLORS, color, 0, step);
}

/* 0x022875F4 text of a MESSAGE_, with the names of the species and of its stage put in (SPECIES_NONE = without), like
 * DigivolveScene_GetMessage. The table is copied to the stack first, as in the ROM */
u16 *DigiLab_GetMessage(s32 message, s32 species)
{
    MessageTexts table = sMessageTexts;
    u16 *text = Help_GetText(table.texts[message]);

    if (species != SPECIES_NONE) {
        TextInsert_SetText(0, Species_GetName(species));
        TextInsert_SetText(1, Stage_GetName(Species_GetStage(species)));
    }
    return Text_Expand(text);
}

/* 0x02287698 STATUS_RUN: calls the screen of the step and goes on by its answer. Between the screens it makes sResult,
 * what the main Digimon would become:
 *   armor degeneration    when it is chosen from the small menu
 *   armor digivolution    when a DigiEgg is chosen
 *   DNA                   when a partner is chosen: DnaDigivolve_Apply if the two have a result, else AptitudeDna_Apply
 * A name can be typed after every armor change and after a DNA digivolution, but not after an aptitude DNA digivolving. */
void DigiLab_Run(DigiLabTask *task)
{
    s32 changeResult;
    s32 answer;
    u8 step;

    MenuSprites_Update();
    step = task->step;
    if (step == STEP_START) {
        task->state = 0;
        task->step = STEP_MENU;
        Sound_PlayMusic(MUSIC_CHANGE);
        return;
    }
    if (step == STEP_MENU) {
        answer = DigiLab_RunMenu(task);
        if (answer == SCREEN_BACK) {
            task->status = STATUS_END;
            task->step = 0;
            task->state = 0;
            DigiLab_ClearMarks();
            return;
        }
        if (answer == MENU_CONVERT) {
            task->status = STATUS_END;
            task->step = 0;
            task->state = 0;
            task->next = NEXT_SPECIES_LIST;
            return;
        }
        if (answer == MENU_DIGIVOLVE) {
            task->step = STEP_CHOOSE_FOR_DIGIVOLUTION;
            task->state = 0;
            return;
        }
        if (answer != MENU_DNA_OR_ARMOR) {
            return;
        }
        task->slot = NO_DIGIMON;
        task->partnerSlot = NO_DIGIMON;
        task->step = STEP_CHOOSE_DIGIMON;
        task->state = 0;
        task->options = 0;
        return;
    }
    if (step == STEP_CHOOSE_DIGIMON) {
        answer = DigiLab_ChooseDigimon(task);
        if (answer == SCREEN_BACK) {
            task->step = STEP_MENU;
            task->state = 0;
            return;
        }
        if (answer == CHOSE_DNA) {
            task->step = STEP_CHOOSE_PARTNER;
            task->state = 0;
            return;
        }
        if (answer == CHOSE_ARMOR) {
            task->step = STEP_CHOOSE_DIGIEGG;
            task->state = 0;
            return;
        }
        if (answer != CHOSE_DEGENERATE) {
            return;
        }
        task->step = STEP_ASK_ARMOR;
        task->state = 0;
        memcpy(&sResult, &gSaveData.digimon[task->slot], sizeof(DigimonData));
        answer = ArmorDigivolve_FindDegenerateResult(&gSaveData.digimon[task->slot]);
        Digimon_ChangeDown(&sResult, answer, &changeResult);
        return;
    }
    if (step == STEP_CHOOSE_PARTNER) {
        answer = DigiLab_ChoosePartner(task);
        if (answer == SCREEN_BACK) {
            task->step = STEP_CHOOSE_DIGIMON;
            task->state = 0;
            return;
        }
        if (answer != SCREEN_NEXT) {
            return;
        }
        task->step = STEP_ASK_DNA;
        task->state = 0;
        task->speciesChanged = 0;
        memcpy(&sResult, &gSaveData.digimon[task->slot], sizeof(DigimonData));
        answer = DnaDigivolve_FindResult(&sResult, &gSaveData.digimon[task->partnerSlot]);
        if (answer != SPECIES_NONE) {
            DnaDigivolve_Apply(&sResult, &gSaveData.digimon[task->partnerSlot], (u16)answer);
            task->speciesChanged = 1;
            return;
        }
        AptitudeDna_Apply(&sResult, &gSaveData.digimon[task->partnerSlot]);
        task->speciesChanged = 0;
        return;
    }
    if (step == STEP_ASK_DNA) {
        answer = DigiLab_AskResult(task);
        if (answer == SCREEN_BACK) {
            task->step = STEP_CHOOSE_PARTNER;
            task->state = 0;
            return;
        }
        if (answer != SCREEN_NEXT) {
            return;
        }
        task->step = STEP_START_DNA;
        task->state = 0;
        return;
    }
    if (step == STEP_START_DNA) {
        task->step = STEP_PLAY_DNA;
        return;
    }
    if (step == STEP_PLAY_DNA) {
        answer = DigiLab_PlayDnaDigivolve(task);
        if (answer == SCREEN_RUNS) {
            return;
        }
        if (task->speciesChanged == 0) {
            task->step = STEP_MENU;
            task->state = 0;
            return;
        }
        task->step = STEP_START_NAME;
        task->state = 0;
        return;
    }
    if (step == STEP_CHOOSE_DIGIEGG) {
        answer = DigiLab_ChooseDigiEgg(task);
        if (answer == SCREEN_BACK) {
            task->step = STEP_CHOOSE_DIGIMON;
            task->state = 0;
            return;
        }
        if (answer != SCREEN_NEXT) {
            return;
        }
        task->step = STEP_ASK_ARMOR;
        task->state = 0;
        DigiLab_MakeArmorResult(task);
        return;
    }
    if (step == STEP_ASK_ARMOR) {
        answer = DigiLab_AskResult(task);
        if (answer == SCREEN_BACK) {
            if (task->options & OPTION_ARMOR) {
                task->step = STEP_CHOOSE_DIGIEGG;
            } else {
                task->step = STEP_CHOOSE_DIGIMON;
            }
            task->state = 0;
            return;
        }
        if (answer != SCREEN_NEXT) {
            return;
        }
        task->step = STEP_PLAY_ARMOR;
        task->state = 0;
        return;
    }
    if (step == STEP_PLAY_ARMOR) {
        if (DigiLab_PlayArmorChange(task) == SCREEN_RUNS) {
            return;
        }
        task->step = STEP_START_NAME;
        task->state = 0;
        return;
    }
    if (step == STEP_CHOOSE_FOR_DIGIVOLUTION) {
        answer = DigiLab_ChooseForDigivolution(task);
        if (answer == SCREEN_BACK) {
            task->step = STEP_MENU;
            task->state = 0;
            return;
        }
        if (answer != SCREEN_NEXT) {
            return;
        }
        task->status = STATUS_END;
        task->step = 0;
        task->state = 0;
        task->next = NEXT_DIGIVOLUTION;
        return;
    }
    if (step == STEP_START_NAME) {
        task->nameState = NAME_STATE_OPEN;
        task->step = STEP_NAME;
        return;
    }
    if (step == STEP_NAME) {
        if (DigiLab_RunNameEntry(task) != 1) {
            return;
        }
        task->step = STEP_MENU;
        task->state = 0;
        return;
    }
}

/* 0x02296BBC the two animations store 6 and 7 here, nobody reads it */
static float sUnusedFloat = 1.0f;

/* 0x02287BA8 the main menu. Its three lines slide in from the left, one after the other, and out to the right. B or the
 * back button asks whether to close the DigiLab PC. Answers MENU_ or SCREEN_BACK */
s32 DigiLab_RunMenu(DigiLabTask *task)
{
    s32 answer = SCREEN_RUNS;
    u8 input;
    s32 result;
    u8 held;

    if (task->state == MENU_STATE_OPEN) {
        DigiLab_ShowMenuBackgrounds(task, 1);
        MenuSprites_Delete();
        MenuSprites_Create(sMenuSprites, MENU_SPRITES);
        task->timer = FADE_FRAMES;
        DigiLab_OpenWindow(task, ON_MAIN, 2, GRAPHIC_UPPER_EDGE, 0, 0, 0, 0, 32, 6, 0, 5);
        DigiLab_OpenWindow(task, ON_SUB, 1, GRAPHIC_LINE, 0, 0, 0, 0, 32, 6, 52, 5);
        DigiLab_DrawText(task, 1, 2, 1, 26, 0, DRAW_WHITE, Text_Get(&gDigiLabTexts, TEXT_MENU_LINES));
        DigiLab_OpenWindow(task, ON_MAIN, 0, GRAPHIC_LINE, 0, 17, 0, 0, 32, 6, 52, 7);
        DigiLab_DrawText(task, 0, 2, 1, 26, 0, DRAW_WHITE, Text_Get(&gDigiLabTexts, TEXT_SELECT_MENU));
        task->slot = NO_DIGIMON;
        task->partnerSlot = NO_DIGIMON;
        DigiLab_FadeIn(ON_MAIN, 2, COLOR_BLACK);
        DigiLab_FadeIn(ON_SUB, 2, COLOR_BLACK);
        task->lineX0 = -256;
        task->lineX1 = -272;
        task->lineX2 = -288;
        MenuSprites_Show(MENU_SPRITE_LINE_1, 1);
        MenuSprites_Show(MENU_SPRITE_LINE_2, 1);
        MenuSprites_Show(MENU_SPRITE_LINE_3, 1);
        MenuSprites_SetAnim(MENU_SPRITE_LINE_1, 1);
        MenuSprites_Show(MENU_SPRITE_BACK, 1);
        MenuSprites_Show(MENU_SPRITE_OK, 1);
        task->state = MENU_STATE_WAIT;
    } else if (task->state == MENU_STATE_WAIT) {
        if (task->timer == FADE_FRAMES - 1) {
            Character_StartMain();
            Drifters_Start(DRIFTERS_PRIORITY_2);
        }
        if (task->timer != 0) {
            task->timer--;
            return SCREEN_RUNS;
        }
        task->menuLine = 0;
        task->state = MENU_STATE_CHOOSE;
    } else if (task->state == MENU_STATE_CHOOSE) {
        result = TouchArea_Check(sMenuAreas, 5);
        input = INPUT_NONE;
        if ((result >> 8) != TOUCH_NONE) {
            input = result >> 8;
            if (input <= 2) {
                task->menuLine = input;
                input = INPUT_OK;
            }
        } else {
            held = result & 0xFF;
            if (held != TOUCH_NONE) {
                input = held;
                if (held <= 2) {
                    if (task->menuLine != held) {
                        Sound_PlayEffect(SOUND_CURSOR);
                    }
                    task->menuLine = input;
                }
                input = INPUT_PEN_DOWN;
            } else if (Keys_Pressed() & KEY_A) {
                input = INPUT_OK;
            } else if (Keys_Pressed() & KEY_B) {
                input = INPUT_BACK;
            }
        }
        if (task->lineX0 < 0) {
            task->lineX0 += 8;
        }
        if (task->lineX1 < 0) {
            task->lineX1 += 8;
        }
        if (task->lineX2 < 0) {
            task->lineX2 += 8;
        }
        MenuSprites_SetPos(MENU_SPRITE_LINE_1, (s16)(task->lineX0 + 128), 56);
        MenuSprites_SetPos(MENU_SPRITE_LINE_2, (s16)(task->lineX1 + 128), 88);
        MenuSprites_SetPos(MENU_SPRITE_LINE_3, (s16)(task->lineX2 + 128), 120);

        if (task->lineX0 + task->lineX1 + task->lineX2 == 0) {
            if (input == INPUT_OK) {
                Sound_PlayEffect(SOUND_CONFIRM);
                task->state = MENU_STATE_CHOSEN;
            } else if (input == INPUT_BACK) {
                task->state = MENU_STATE_ASK_LEAVE;
                task->timer = 0;
                Sound_PlayEffect(SOUND_CANCEL);
            } else {
                if (Keys_Repeated() & KEY_UP) {
                    if (task->menuLine == 0) {
                        task->menuLine = MENU_LINES;
                    }
                    task->menuLine--;
                    DigiLab_DrawText(task, 1, 2, 1, 26, 0, DRAW_WHITE,
                                     Text_Get(&gDigiLabTexts, task->menuLine + TEXT_MENU_LINES));
                    Sound_PlayEffect(SOUND_CURSOR);
                } else if (Keys_Repeated() & KEY_DOWN) {
                    task->menuLine++;
                    if (task->menuLine == MENU_LINES) {
                        task->menuLine = 0;
                    }
                    DigiLab_DrawText(task, 1, 2, 1, 26, 0, DRAW_WHITE,
                                     Text_Get(&gDigiLabTexts, task->menuLine + TEXT_MENU_LINES));
                    Sound_PlayEffect(SOUND_CURSOR);
                }
            }
        }

        if ((Keys_Repeated() & KEY_UP) || (Keys_Repeated() & KEY_DOWN) || input == INPUT_PEN_DOWN) {
            if (task->menuLine == 0) {
                MenuSprites_SetAnim(MENU_SPRITE_LINE_1, 1);
                MenuSprites_SetAnim(MENU_SPRITE_LINE_2, 2);
                MenuSprites_SetAnim(MENU_SPRITE_LINE_3, 4);
            } else if (task->menuLine == 1) {
                MenuSprites_SetAnim(MENU_SPRITE_LINE_1, 0);
                MenuSprites_SetAnim(MENU_SPRITE_LINE_2, 3);
                MenuSprites_SetAnim(MENU_SPRITE_LINE_3, 4);
            } else if (task->menuLine == 2) {
                MenuSprites_SetAnim(MENU_SPRITE_LINE_1, 0);
                MenuSprites_SetAnim(MENU_SPRITE_LINE_2, 2);
                MenuSprites_SetAnim(MENU_SPRITE_LINE_3, 5);
            }
        }
        if (input == INPUT_PEN_DOWN && task->menuLine != MENU_LEAVE) {
            DigiLab_DrawText(task, 1, 2, 1, 26, 0, DRAW_WHITE,
                             Text_Get(&gDigiLabTexts, task->menuLine + TEXT_MENU_LINES));
        }
    } else if (task->state == MENU_STATE_CHOSEN) {
        MenuSprites_Show(MENU_SPRITE_BACK, 0);
        MenuSprites_Show(MENU_SPRITE_OK, 0);
        task->timer = 0;
        task->state = MENU_STATE_LINES_OUT;
    } else if (task->state == MENU_STATE_LINES_OUT) {
        task->timer++;
        if (task->timer > 1) {
            task->lineX0 += 8;
        }
        if (task->timer > 3) {
            task->lineX1 += 8;
        }
        if (task->timer > 5) {
            task->lineX2 += 8;
        }
        MenuSprites_SetPos(MENU_SPRITE_LINE_1, (s16)(task->lineX0 + 128), 56);
        MenuSprites_SetPos(MENU_SPRITE_LINE_2, (s16)(task->lineX1 + 128), 88);
        MenuSprites_SetPos(MENU_SPRITE_LINE_3, (s16)(task->lineX2 + 128), 120);
        if (task->lineX2 > SCREEN_WIDTH) {
            DigiLab_FadeOut(ON_MAIN, 2, COLOR_BLACK);
            DigiLab_FadeOut(ON_SUB, 2, COLOR_BLACK);
            task->state = MENU_STATE_FADE_OUT;
            task->timer = FADE_FRAMES;
        }
    } else if (task->state == MENU_STATE_FADE_OUT) {
        task->state = MENU_STATE_WAIT_FADE;
    } else if (task->state == MENU_STATE_WAIT_FADE) {
        if (task->timer != 0) {
            task->timer--;
            return answer;
        }
        Drifters_Stop(task->timer);
        DigiLab_CloseWindow(task, 0);
        DigiLab_CloseWindow(task, 1);
        DigiLab_CloseWindow(task, 2);
        MenuSprites_Show(MENU_SPRITE_LINE_1, 0);
        MenuSprites_Show(MENU_SPRITE_LINE_2, 0);
        MenuSprites_Show(MENU_SPRITE_LINE_3, 0);
        task->state = MENU_STATE_CLOSE;
    } else if (task->state == MENU_STATE_CLOSE) {
        Character_StopMain();
        MenuSprites_Delete();
        DigiLab_ShowMenuBackgrounds(task, 0);
        if (task->menuLine == MENU_LEAVE) {
            answer = SCREEN_BACK;
        } else if (task->menuLine == 0) {
            answer = MENU_CONVERT;
        } else if (task->menuLine == 1) {
            answer = MENU_DIGIVOLVE;
        } else if (task->menuLine == 2) {
            MenuSprites_Delete();
            MenuSprites_Create(sEggSprites, EGG_SPRITES);
            answer = MENU_DNA_OR_ARMOR;
        }
    } else if (task->state == MENU_STATE_ASK_LEAVE) {
        MenuSprites_Show(MENU_SPRITE_BACK, 0);
        MenuSprites_Show(MENU_SPRITE_OK, 0);
        Dialog_Open(Text_Get(&gDigiLabTexts, TEXT_ASK_CLOSE), 1, 14, 5, 0);
        task->state = MENU_STATE_WAIT_ANSWER;
    } else if (task->state == MENU_STATE_WAIT_ANSWER) {
        result = Dialog_GetAnswer();
        if (result != ANSWER_WAITING) {
            if (result == ANSWER_CANCELLED || result == ANSWER_NO) {
                task->state = MENU_STATE_CHOOSE;
                task->timer = 0;
                MenuSprites_Show(MENU_SPRITE_BACK, 1);
                MenuSprites_Show(MENU_SPRITE_OK, 1);
            } else {
                task->state = MENU_STATE_CHOSEN;
                task->timer = 0;
                task->menuLine = MENU_LEAVE;
            }
            Dialog_Close();
        }
    }

    return answer;
}

/* 0x02288448 choose the main Digimon and, in a small menu, what to do with it: DNA Digivolve, Armor, Back. What it cannot
 * do is grey (DigiLab_FindOptions). The second line is the way to an armor form or, for a Digimon that is one, the way
 * back. Answers CHOSE_ or SCREEN_BACK; in all other frames the variable is not set (a mistake of the original), the caller
 * gets what is left in the register */
s32 DigiLab_ChooseDigimon(DigiLabTask *task)
{
    static s32 active = 0;                  /* +2C: set, never read */
    static s32 chosen = 0;                  /* +54: 1 = a line of the small menu is confirmed */
    static DigimonData *shown = 0;          /* +44 */
    /* "DNA Digivolve", "Armor", "Back", "Armor" */
    u16 lineTexts[4][16] = {
        { 0x23, 0x2d, 0x20, 0, 0x23, 0x42, 0x40, 0x42, 0x4f, 0x48, 0x45, 0x4f, 0x3e, 0xffff, 0, 0 },
        { 0x20, 0x4b, 0x46, 0x48, 0x4b, 0xffff, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0 },
        { 0x21, 0x3a, 0x3c, 0x44, 0xffff, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0 },
        { 0x20, 0x4b, 0x46, 0x48, 0x4b, 0xffff, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0 }
    };
    static s32 answer = 0;                  /* +58: of the list */
    s32 result;
    DigimonData *digimon;
    u8 input;
    s32 value;
    u8 held;

    if (task->timer != 0) {
        task->timer--;
        return SCREEN_RUNS;
    }
    if (task->state == CHOOSE_STATE_OPEN) {
        Overlay_Load(OVERLAY_OV01);
        DigiLab_ShowListBackgrounds(task, 1);
        DigiLab_MarkUnusable();
        DigiLab_OpenWindow(task, ON_MAIN, 0, GRAPHIC_LINE, 0, 0, 0, 0, 32, 6, 40, 5);
        DigiLab_DrawText(task, 0, 2, 1, 20, 0, DRAW_WHITE, Text_Get(&gDigiLabTexts, TEXT_SELECT_DIGIMON));
        DigiLab_FadeIn(ON_MAIN, 2, COLOR_BLACK);
        DigiLab_FadeIn(ON_SUB, 2, COLOR_BLACK);
        task->state++;
        task->timer = FADE_FRAMES;
        shown = 0;
        answer = DIGIMON_LIST_NOTHING;
    } else if (task->state == CHOOSE_STATE_OPEN_LIST) {
        if (task->timer != 0) {
            task->timer--;
            return SCREEN_RUNS;
        }
        DigiLab_SetSpriteScreen(SCREEN_MAIN);
        DigiLab_StartSprites();
        sListParams.pages = 1 << DIGIMON_LIST_ALL;
        sListParams.page = DIGIMON_LIST_ALL;
        sListParams.sort = DIGIMON_LIST_BY_PLACE;
        sListParams.cursor = 0;
        sListParams.top = 0;
        sListParams.row = 0;
        sListParams.marked = 0;
        DigimonList_Open(sListParams, 4, 5, 0);
        digimon = DigimonList_GetDigimon();
        DigiLab_OpenWindow(task, ON_MAIN, 1, GRAPHIC_PANEL, 0, 6, 0, 0, 15, 16, 0, 6);
        DigiLab_StartStatus();
        if (digimon != 0 && digimon->species != SPECIES_NONE) {
            DigiLab_OpenStatus(task, digimon);
        }
        active = 1;
        sRedraw = 1;
        task->state = CHOOSE_STATE_LIST;
    } else if (task->state == CHOOSE_STATE_LIST) {
        if (task->timer == 0) {
            digimon = DigimonList_GetDigimon();
            if (shown != digimon && digimon->species != SPECIES_NONE) {
                DigiLab_SetStatusDigimon(digimon);
                DigiLab_ClearDigimon();
                sRedraw = 1;
                DigiLab_ShowDigimon(task, digimon->species, NO_DIGIMON, 192, 168, 0, 0);
                shown = digimon;
            }
            value = DigimonList_GetAnswer();
            answer = value;
            if (value == DIGIMON_LIST_CHOSEN) {
                task->slot = DigiLab_GetDigimonIndex(digimon);
                DigimonList_SetMode(DIGIMON_LIST_PAUSED);
                task->state = CHOOSE_STATE_OPEN_ACTIONS;
            } else if (value == DIGIMON_LIST_BACK) {
                task->slot = NO_DIGIMON;
                task->state = CHOOSE_STATE_BACK;
            }
        }
    } else if (task->state == CHOOSE_STATE_BACK) {
        DigimonList_Close();
        DigiLab_CloseStatus();
        DigiLab_ClearDigimon();
        DigiLab_EndSprites();
        DigiLab_CloseWindow(task, 1);
        DigiLab_CloseWindow(task, 0);
        Overlay_Load(OVERLAY_MAP);
        DigiLab_FadeOut(ON_MAIN, 2, COLOR_BLACK);
        DigiLab_FadeOut(ON_SUB, 2, COLOR_BLACK);
        task->timer = FADE_FRAMES;
        task->state = CHOOSE_STATE_WAIT_BACK;
    } else if (task->state == CHOOSE_STATE_WAIT_BACK) {
        if (DigimonList_IsClosed() != 0) {
            DigiLab_ShowListBackgrounds(task, 0);
            MenuSprites_Delete();
            MenuSprites_Create(sMenuSprites, MENU_SPRITES);
            result = SCREEN_BACK;
            DigiLab_ClearMarks();
        }
    } else if (task->state == CHOOSE_STATE_OPEN_ACTIONS) {
        DigiLab_OpenPictureWindow(task, ON_SUB, 3, GRAPHIC_MENU, 19, 9, 0, 21, 10, 8, 72, 8);
        DigiLab_FindOptions(task);
        if (task->options & OPTION_DNA) {
            DigiLab_DrawTextColored(task, 3, 2, 1, 7, 10, DRAW_WHITE, lineTexts[0]);
        } else {
            DigiLab_DrawTextColored(task, 3, 2, 1, 7, 10, DRAW_GREY, lineTexts[0]);
        }
        if ((task->options & OPTION_ANY_ARMOR) == 0) {
            DigiLab_DrawTextColored(task, 3, 2, 3, 7, 28, DRAW_GREY, lineTexts[1]);
        }
        if (task->options & OPTION_DEGENERATE) {
            DigiLab_DrawTextColored(task, 3, 2, 3, 7, 28, DRAW_WHITE, lineTexts[3]);
        }
        if (task->options & OPTION_ARMOR) {
            DigiLab_DrawTextColored(task, 3, 2, 3, 7, 28, DRAW_WHITE, lineTexts[1]);
        }
        DigiLab_DrawTextColored(task, 3, 2, 5, 7, 46, DRAW_WHITE, lineTexts[2]);
        task->action = ACTION_DNA;
        MenuSprites_Show(EGG_SPRITE_MARK_LEFT, 1);
        MenuSprites_Show(EGG_SPRITE_MARK_RIGHT, 1);
        MenuSprites_SetAnim(EGG_SPRITE_MARK_LEFT, 0);
        MenuSprites_SetAnim(EGG_SPRITE_MARK_RIGHT, 2);
        MenuSprites_SetPos(EGG_SPRITE_MARK_LEFT, 160, task->action * 16 + 80);
        MenuSprites_SetPos(EGG_SPRITE_MARK_RIGHT, 224, task->action * 16 + 80);
        chosen = 0;
        task->state = CHOOSE_STATE_ACTIONS;
    } else if (task->state == CHOOSE_STATE_ACTIONS) {
        value = TouchArea_Check(sActionAreas, ACTIONS);
        input = INPUT_NONE;
        if ((value >> 8) != TOUCH_NONE) {
            task->action = value >> 8;
            input = INPUT_OK;
        } else {
            held = value & 0xff;
            if (held != TOUCH_NONE) {
                input = held;
                if (held < ACTIONS) {
                    if (task->action != held) {
                        Sound_PlayEffect(SOUND_CURSOR);
                    }
                    task->action = input;
                }
                input = INPUT_PEN_DOWN;
            } else if (Keys_Pressed() & KEY_A) {
                input = INPUT_OK;
            } else if (Keys_Pressed() & KEY_B) {
                input = INPUT_BACK;
            }
        }
        if (input == INPUT_OK) {
            if (task->action == ACTION_DNA && (task->options & OPTION_DNA)) {
                DigiLab_CloseWindow(task, 3);
                MenuSprites_Delete();
                MenuSprites_Create(sEggSprites, EGG_SPRITES);
                task->state = CHOOSE_STATE_CHOSEN;
                MenuSprites_Show(EGG_SPRITE_MARK_LEFT, 0);
                MenuSprites_Show(EGG_SPRITE_MARK_RIGHT, 0);
                Sound_PlayEffect(SOUND_CONFIRM);
                chosen = 1;
            } else if (task->action == ACTION_ARMOR && (task->options & OPTION_ARMOR)) {
                DigiLab_CloseWindow(task, 3);
                MenuSprites_Delete();
                MenuSprites_Create(sEggSprites, EGG_SPRITES);
                MenuSprites_Show(EGG_SPRITE_MARK_LEFT, 0);
                MenuSprites_Show(EGG_SPRITE_MARK_RIGHT, 0);
                task->state = CHOOSE_STATE_CHOSEN;
                Sound_PlayEffect(SOUND_CONFIRM);
                chosen = 1;
            } else if (task->action == ACTION_ARMOR && (task->options & OPTION_DEGENERATE)) {
                DigiLab_CloseWindow(task, 3);
                MenuSprites_Delete();
                MenuSprites_Create(sEggSprites, EGG_SPRITES);
                MenuSprites_Show(EGG_SPRITE_MARK_LEFT, 0);
                MenuSprites_Show(EGG_SPRITE_MARK_RIGHT, 0);
                task->state = CHOOSE_STATE_CHOSEN;
                Sound_PlayEffect(SOUND_CONFIRM);
                chosen = 1;
            } else if (task->action == ACTION_BACK) {
                DigiLab_CloseWindow(task, 3);
                MenuSprites_Show(EGG_SPRITE_MARK_LEFT, 0);
                MenuSprites_Show(EGG_SPRITE_MARK_RIGHT, 0);
                task->state = CHOOSE_STATE_CLOSE_ACTIONS;
                Sound_PlayEffect(SOUND_CONFIRM);
                chosen = 1;
            } else {
                Sound_PlayEffect(SOUND_ERROR);
            }
        } else if (input == INPUT_BACK) {
            DigiLab_CloseWindow(task, 3);
            MenuSprites_Show(EGG_SPRITE_MARK_LEFT, 0);
            MenuSprites_Show(EGG_SPRITE_MARK_RIGHT, 0);
            task->state = CHOOSE_STATE_CLOSE_ACTIONS;
            Sound_PlayEffect(SOUND_CANCEL);
        } else if ((Keys_Repeated() & KEY_UP) && chosen == 0) {
            if (task->action == ACTION_DNA) {
                task->action = ACTION_BACK;
            } else {
                task->action--;
            }
            Sound_PlayEffect(SOUND_CURSOR);
        } else if ((Keys_Repeated() & KEY_DOWN) && chosen == 0) {
            if (task->action >= ACTION_BACK) {
                task->action = ACTION_DNA;
            } else {
                task->action++;
            }
            Sound_PlayEffect(SOUND_CURSOR);
        }
        if (((Keys_Repeated() & KEYS_UP_DOWN) && chosen == 0) || input == INPUT_PEN_DOWN) {
            MenuSprites_SetPos(EGG_SPRITE_MARK_LEFT, 160, task->action * 16 + 80);
            MenuSprites_SetPos(EGG_SPRITE_MARK_RIGHT, 224, task->action * 16 + 80);
        }
    } else if (task->state == CHOOSE_STATE_CLOSE_ACTIONS) {
        DigimonList_SetMode(DIGIMON_LIST_ACTIVE);
        task->state = CHOOSE_STATE_LIST;
    } else if (task->state == CHOOSE_STATE_CHOSEN) {
        DigiLab_FadeOut(ON_MAIN, 2, COLOR_BLACK);
        DigiLab_FadeOut(ON_SUB, 2, COLOR_BLACK);
        task->timer = FADE_FRAMES;
        task->state = CHOOSE_STATE_CLOSE;
    } else if (task->state == CHOOSE_STATE_CLOSE) {
        DigimonList_Close();
        DigiLab_CloseStatus();
        DigiLab_ClearDigimon();
        DigiLab_EndSprites();
        DigiLab_CloseWindow(task, 1);
        DigiLab_CloseWindow(task, 0);
        DigiLab_ShowListBackgrounds(task, 0);
        task->state = CHOOSE_STATE_OPEN;
        if (task->action == ACTION_DNA) {
            result = CHOSE_DNA;
        } else if (task->options & OPTION_ARMOR) {
            result = CHOSE_ARMOR;
        } else {
            result = CHOSE_DEGENERATE;
        }
    }
    return result;
}

/* 0x02288E80 choose the partner for a DNA digivolution. The list has only those that fit (DigiLab_MarkUnfitPartners). Answers
 * SCREEN_NEXT with partnerSlot, or SCREEN_BACK */
s32 DigiLab_ChoosePartner(DigiLabTask *task)
{
    static s32 active = 0;                  /* +50: set, never read */
    static s32 ready = 0;                   /* +18: the status panel has its first Digimon */
    static s32 unusedA = 0;                 /* +14: the ROM shows only its space, no use; this function is a guess */
    static DigimonData *shown = 0;          /* +4C */
    static u8 unusedB = 0;                  /* +00: the ROM shows only its space, no use; this function is a guess */
    static s32 answer = 0;                  /* +48: of the list */
    DigimonData *digimon;

    if (task->state == LIST_STATE_OPEN) {
        DigiLab_ShowListBackgrounds(task, 1);
        DigiLab_MarkUnfitPartners(task);
        DigiLab_MarkUnusable();
        DigiLab_OpenWindow(task, ON_MAIN, 0, GRAPHIC_LINE, 0, 0, 0, 0, 32, 6, 56, 5);
        DigiLab_DrawText(task, 0, 2, 1, 28, 0, DRAW_WHITE, Text_Get(&gDigiLabTexts, TEXT_SELECT_PARTNER));
        ready = 0;
        DigiLab_OpenWindow(task, ON_MAIN, 1, GRAPHIC_PANEL, 0, 6, 0, 0, 15, 16, 112, 6);
        DigiLab_StartStatus();
        DigiLab_FadeIn(ON_MAIN, 2, COLOR_BLACK);
        DigiLab_FadeIn(ON_SUB, 2, COLOR_BLACK);
        task->timer = FADE_FRAMES;
        task->state++;
        shown = 0;
    } else if (task->state == LIST_STATE_OPEN_LIST) {
        if (task->timer != 0) {
            task->timer--;
            return SCREEN_RUNS;
        }
        DigiLab_SetSpriteScreen(SCREEN_MAIN);
        DigiLab_StartSprites();
        sListParams.pages = 1 << DIGIMON_LIST_ALL;
        sListParams.page = DIGIMON_LIST_ALL;
        sListParams.sort = DIGIMON_LIST_BY_PLACE;
        sListParams.cursor = 0;
        sListParams.top = 0;
        sListParams.row = 0;
        sListParams.marked = 0;
        DigimonList_Open(sListParams, 4, 5, 0);
        digimon = DigimonList_GetDigimon();
        if (digimon && digimon->species != SPECIES_NONE) {
            DigiLab_OpenStatus(task, digimon);
        }
        active = 1;
        sRedraw = 1;
        task->state++;
    } else if (task->state == LIST_STATE_LIST) {
        if (ready == 0) {
            digimon = DigimonList_GetDigimon();
            if (digimon) {
                DigiLab_SetStatusDigimon(digimon);
                ready++;
            }
        }
        if (task->timer == 0) {
            digimon = DigimonList_GetDigimon();
            if (digimon) {
                if (shown != digimon && digimon->species != SPECIES_NONE) {
                    DigiLab_SetStatusDigimon(digimon);
                    DigiLab_ClearDigimon();
                    sRedraw = 1;
                    DigiLab_ShowDigimon(task, digimon->species, NO_DIGIMON, 192, 168, 0, 0);
                    shown = digimon;
                }
                answer = DigimonList_GetAnswer();
                if (answer == DIGIMON_LIST_CHOSEN) {
                    task->partnerSlot = DigiLab_GetDigimonIndex(digimon);
                    task->state = LIST_STATE_CHOSEN;
                } else if (answer == DIGIMON_LIST_BACK) {
                    task->partnerSlot = NO_DIGIMON;
                    task->state = LIST_STATE_BACK;
                }
            } else {
                task->partnerSlot = NO_DIGIMON;
                task->state = LIST_STATE_BACK;
            }
        }
    } else if (task->state == LIST_STATE_BACK) {
        DigimonList_Close();
        DigiLab_CloseStatus();
        DigiLab_ClearDigimon();
        DigiLab_EndSprites();
        DigiLab_CloseWindow(task, 1);
        DigiLab_CloseWindow(task, 0);
        DigiLab_FadeOut(ON_MAIN, 2, COLOR_BLACK);
        DigiLab_FadeOut(ON_SUB, 2, COLOR_BLACK);
        task->timer = FADE_FRAMES;
        task->state = LIST_STATE_WAIT_BACK;
    } else if (task->state == LIST_STATE_WAIT_BACK) {
        if (task->timer != 0) {
            task->timer--;
            return SCREEN_RUNS;
        }
        if (DigimonList_IsClosed()) {
            DigiLab_ShowListBackgrounds(task, 0);
            DigiLab_ClearMarks();
            return SCREEN_BACK;
        }
    } else if (task->state == LIST_STATE_CHOSEN) {
        DigimonList_Close();
        DigiLab_CloseStatus();
        DigiLab_ClearDigimon();
        DigiLab_EndSprites();
        DigiLab_CloseWindow(task, 1);
        DigiLab_CloseWindow(task, 0);
        DigiLab_FadeOut(ON_MAIN, 2, COLOR_BLACK);
        DigiLab_FadeOut(ON_SUB, 2, COLOR_BLACK);
        task->timer = FADE_FRAMES;
        task->state = LIST_STATE_WAIT_CHOSEN;
    } else if (task->state == LIST_STATE_WAIT_CHOSEN) {
        if (task->timer != 0) {
            task->timer--;
            return SCREEN_RUNS;
        }
        if (DigimonList_IsClosed()) {
            DigiLab_ShowListBackgrounds(task, 0);
            DigiLab_ClearMarks();
            return SCREEN_NEXT;
        }
    }
    return SCREEN_RUNS;
}

/* 0x02289318 shows sResult under the name of its species and asks whether to do it. Answers SCREEN_NEXT or SCREEN_BACK */
s32 DigiLab_AskResult(DigiLabTask *task)
{
    s32 answer;
    s32 species;
    u8 state;
    void *text;

    state = task->state;
    if (state == ASK_STATE_OPEN) {
        DigiLab_ShowListBackgrounds(task, 1);
        DigiLab_OpenWindow(task, ON_MAIN, 0, GRAPHIC_LINE, 0, 0, 0, 0, 32, 6, 40, 5);
        if (task->action == ACTION_DNA) {
            text = Text_Get(&gDigiLabTexts, TEXT_AFTER_DNA);
        } else if (task->options & OPTION_ARMOR) {
            text = Text_Get(&gDigiLabTexts, TEXT_AFTER_ARMOR);
        } else {
            text = Text_Get(&gDigiLabTexts, TEXT_AFTER_DEGENERATE);
        }
        DigiLab_DrawText(task, 0, 2, 1, 20, 0, DRAW_WHITE, text);
        DigiLab_OpenWindow(task, ON_MAIN, 1, GRAPHIC_PANEL, 0, 6, 0, 0, 15, 16, 112, 6);
        DigiLab_StartStatus();
        __memcpy(sResult.name, Species_GetName((s16)sResult.species), 8 * sizeof(s16));
        sResult.name[8] = -1;
        DigiLab_OpenStatus(task, &sResult);
        DigiLab_SetSpriteScreen(SCREEN_MAIN);
        DigiLab_StartSprites();
        sRedraw = 1;
        DigiLab_FadeIn(ON_MAIN, 2, COLOR_BLACK);
        DigiLab_FadeIn(ON_SUB, 2, COLOR_BLACK);
        task->state = ASK_STATE_SHOW_DIGIMON;
    } else if (state == ASK_STATE_SHOW_DIGIMON) {
        DigiLab_ShowDigimon(task, sResult.species, NO_DIGIMON, 192, 168, 0, 0);
        task->state = ASK_STATE_ASK;
        task->timer = FADE_FRAMES;
    } else if (state == ASK_STATE_ASK) {
        if (task->timer != 0) {
            task->timer--;
            return SCREEN_RUNS;
        }
        if (task->action == ACTION_DNA) {
            if (sResult.species != gSaveData.digimon[task->slot].species) {
                TextInsert_SetText(0, (u16 *)gSaveData.digimon[task->slot].name);
                TextInsert_SetText(1, (u16 *)gSaveData.digimon[task->partnerSlot].name);
                TextInsert_SetText(2, (u16 *)sResult.name);
                Dialog_OpenSystemText(SYSTEM_TEXT_ASK_DNA, 1, -1, 8, 11, DIALOG_WIDE_TEXT);
            } else {
                TextInsert_SetText(0, (u16 *)gSaveData.digimon[task->slot].name);
                TextInsert_SetText(1, (u16 *)gSaveData.digimon[task->partnerSlot].name);
                TextInsert_SetText(2, (u16 *)sResult.name);
                Dialog_OpenSystemText(SYSTEM_TEXT_ASK_APTITUDE_DNA, 1, -1, 8, 11, DIALOG_WIDE_TEXT);
            }
        } else if (task->options & OPTION_ARMOR) {
            species = ArmorDigivolve_FindResult(&gSaveData.digimon[task->slot], task->digiEgg);
            TextInsert_SetText(0, (u16 *)gSaveData.digimon[task->slot].name);
            TextInsert_SetText(1, Species_GetName((s16)species));
            Dialog_OpenSystemText(SYSTEM_TEXT_ASK_ARMOR, 1, -1, 8, 11, DIALOG_WIDE_TEXT);
        } else {
            species = ArmorDigivolve_FindDegenerateResult(&gSaveData.digimon[task->slot]);
            TextInsert_SetText(0, (u16 *)gSaveData.digimon[task->slot].name);
            TextInsert_SetText(1, Species_GetName((s16)species));
            Dialog_OpenSystemText(SYSTEM_TEXT_ASK_DEGENERATE, 1, -1, 8, 11, DIALOG_WIDE_TEXT);
        }
        task->state = ASK_STATE_WAIT_ANSWER;
    } else if (state == ASK_STATE_WAIT_ANSWER) {
        answer = Dialog_GetAnswer();
        switch (answer) {
        case ANSWER_YES:
            Dialog_Close();
            task->state = ASK_STATE_YES;
            break;
        case ANSWER_NO:
        case ANSWER_CANCELLED:
            Dialog_Close();
            task->state = ASK_STATE_NO;
            break;
        }
    } else if (state == ASK_STATE_NO) {
        DigiLab_FadeOut(ON_MAIN, 2, COLOR_BLACK);
        DigiLab_FadeOut(ON_SUB, 2, COLOR_BLACK);
        task->timer = FADE_FRAMES;
        task->state = ASK_STATE_CLOSE_NO;
    } else if (state == ASK_STATE_CLOSE_NO) {
        if (task->timer != 0) {
            task->timer--;
            return SCREEN_RUNS;
        }
        DigiLab_CloseWindow(task, 1);
        DigiLab_CloseWindow(task, 0);
        DigiLab_CloseStatus();
        DigiLab_ClearDigimon();
        DigiLab_EndSprites();
        DigiLab_ShowListBackgrounds(task, 0);
        return SCREEN_BACK;
    } else if (state == ASK_STATE_YES) {
        DigiLab_FadeOut(ON_MAIN, 2, COLOR_BLACK);
        DigiLab_FadeOut(ON_SUB, 2, COLOR_BLACK);
        task->timer = FADE_FRAMES;
        task->state = ASK_STATE_CLOSE_YES;
    } else if (state == ASK_STATE_CLOSE_YES) {
        if (task->timer != 0) {
            task->timer--;
            return SCREEN_RUNS;
        }
        DigiLab_CloseWindow(task, 1);
        DigiLab_CloseWindow(task, 0);
        DigiLab_CloseStatus();
        DigiLab_ClearDigimon();
        DigiLab_EndSprites();
        DigiLab_ShowListBackgrounds(task, 0);
        return SCREEN_NEXT;
    }
    return SCREEN_RUNS;
}

/* 0x022898B4 the animation of both kinds of DNA digivolution, and the change itself. The two Digimon swing over the main
 * screen in front of the movie of the new stage, the screen goes white, the new Digimon comes in with its stage and name,
 * its values stand on the other screen. Then
 *   the equipment of both goes back to the bag,
 *   sResult takes the place of the main Digimon, which keeps its name (and its id, a part of the copy),
 *   the partner is deleted,
 *   the species counts as owned.
 * The screens have changed places meanwhile (bit 15 of POWCNT). Answers 1 at the end */
s32 DigiLab_PlayDnaDigivolve(DigiLabTask *task)
{
    if (task->state == DNA_STATE_OPEN) {
        task->state = DNA_STATE_START_MOVIE;
        reg_GX_POWCNT &= ~POWCNT_MAIN_ON_TOP;
        DigiLab_ShowAnimationBackgrounds(task, 1);
        DigiLab_ClearMarks();
        SlidingText_Init();
        SlidingText_LoadFont(-1, 0);
        sUnusedFloat = 6.0f;
        sUnusedSwingC = -90.0f;
        sUnusedSwingB = 0;
        DigiLab_StartSwing();
        DigiLab_FadeIn(ON_MAIN, 2, COLOR_BLACK);
        DigiLab_FadeIn(ON_SUB, 2, COLOR_BLACK);
        DigiLab_OpenWindow(task, ON_SUB, 2, GRAPHIC_UPPER_EDGE, 0, 0, 0, 0, 32, 6, 0, 5);
    } else if (task->state == DNA_STATE_START_MOVIE) {
        s32 movie;

        Sound_PlayMusic(MUSIC_CHANGE);
        switch (Species_GetStage(sResult.species)) {
        case STAGE_IN_TRAINING:
            movie = 4;
            break;
        case STAGE_ROOKIE:
            movie = 0;
            break;
        case STAGE_CHAMPION:
            movie = 1;
            break;
        case STAGE_ULTIMATE:
        case 5:
            movie = 2;
            break;
        case STAGE_MEGA:
            movie = 3;
            break;
        }
        Movie_Play(movie, 0, 29, ANIM_FOREVER);
        sUpperMessage = SlidingText_Start(DigiLab_GetMessage(MESSAGE_DNA, SPECIES_NONE), 256, 0, 8, -256, 0);
        Sound_PlayEffect(SOUND_SLIDING_TEXT);
        task->state = DNA_STATE_SWING;
        task->timer = 150;
        sUnusedSwingA = 0;
    } else if (task->state == DNA_STATE_SWING) {
        DigiLab_UpdateSwing(gSaveData.digimon[task->slot].species, gSaveData.digimon[task->partnerSlot].species);
        if (task->timer != 0) {
            task->timer--;
        } else if (SlidingText_IsDone(sUpperMessage) != 0) {
            task->state = DNA_STATE_TO_WHITE;
            DigiLab_FadeOut(ON_MAIN, 2, COLOR_WHITE);
            task->timer = 30;
        }
    } else if (task->state == DNA_STATE_TO_WHITE) {
        DigiLab_UpdateSwing(gSaveData.digimon[task->slot].species, gSaveData.digimon[task->partnerSlot].species);
        if (task->timer != 0) {
            task->timer--;
            if (task->timer == 15) {
                DigiLab_EndSwing();
            }
        } else {
            task->state = DNA_STATE_SHOW_RESULT;
        }
    } else if (task->state == DNA_STATE_SHOW_RESULT) {
        if (task->timer != 0) {
            task->timer--;
            return SCREEN_RUNS;
        }
        Sound_PlayEffect(SOUND_SLIDING_TEXT);
        if (sResult.species == gSaveData.digimon[task->slot].species) {
            sUpperMessage = SlidingText_Start(DigiLab_GetMessage(MESSAGE_DNA_STAGE, sResult.species), 256, 0, 8, -256, 1);
            sLowerMessage = SlidingText_Start(DigiLab_GetMessage(MESSAGE_DNA_NAME, sResult.species), 0, 172, 248, 512, 1);
            task->speciesChanged = 0;
        } else {
            sUpperMessage = SlidingText_Start(DigiLab_GetMessage(MESSAGE_STAGE, sResult.species), 256, 0, 8, -256, 1);
            sLowerMessage = SlidingText_Start(DigiLab_GetMessage(MESSAGE_BORN, sResult.species), 0, 172, 248, 512, 1);
            task->speciesChanged = 1;
        }
        Bag_TakeOffEquip(gSaveData.digimon[task->slot].id, 2);
        Bag_TakeOffEquip(gSaveData.digimon[task->slot].id, 1);
        Bag_TakeOffEquip(gSaveData.digimon[task->slot].id, 0);
        Bag_TakeOffEquip(gSaveData.digimon[task->partnerSlot].id, 2);
        Bag_TakeOffEquip(gSaveData.digimon[task->partnerSlot].id, 1);
        Bag_TakeOffEquip(gSaveData.digimon[task->partnerSlot].id, 0);
        DigiLab_CloseWindow(task, 2);
        DigiLab_OpenWindow(task, ON_SUB, 0, GRAPHIC_PANEL, 0, 6, 0, 0, 15, 16, 112, 6);
        DigiLab_OpenWindow(task, ON_SUB, 1, GRAPHIC_PANEL, 16, 6, 16, 0, 15, 16, 112, 7);
        DigiLab_StartResultPanels();
        DigiLab_OpenResultPanels(task, &sResult);
        Background_SetPrioritiesSub(0, 1, 2, 3);
        DigiLab_FadeIn(ON_MAIN, 2, COLOR_WHITE);
        task->timer = 60;
        task->state = DNA_STATE_WAIT_TEXTS;
        sUnusedSwingA = -0x100;
        DigiLab_StartSwing();
        DigiLab_ResetSwing();
    } else if (task->state == DNA_STATE_WAIT_TEXTS) {
        DigiLab_UpdateSwing(sResult.species, NO_DIGIMON);
        if (SlidingText_IsDone(sUpperMessage) != 0 && SlidingText_IsDone(sLowerMessage) != 0) {
            DigiLab_FadeOut(ON_MAIN, 2, COLOR_BLACK);
            DigiLab_FadeOut(ON_SUB, 2, COLOR_BLACK);
            task->state = DNA_STATE_CHANGE_DIGIMON;
            task->timer = FADE_FRAMES;
        }
    } else if (task->state == DNA_STATE_CHANGE_DIGIMON) {
        s16 name[9];

        if (task->timer != 0) {
            task->timer--;
            return SCREEN_RUNS;
        }
        DigiLab_CloseResultPanels();
        DigiLab_CloseWindow(task, 1);
        DigiLab_CloseWindow(task, 0);
        DigiLab_EndSwing();
        Movie_Stop();
        __memcpy(name, gSaveData.digimon[task->slot].name, 8 * sizeof(s16));
        name[8] = -1;
        memcpy(&gSaveData.digimon[task->slot], &sResult, sizeof(DigimonData));
        Digimon_Delete(gSaveData.digimon[task->partnerSlot].id);
        __memcpy(gSaveData.digimon[task->slot].name, name, 8 * sizeof(s16));
        gSaveData.digimon[task->slot].name[8] = -1;
        gSaveData.digimon[task->slot].expToNextLevel =
            Digimon_GetLevelExp(&gSaveData.digimon[task->slot], gSaveData.digimon[task->slot].level);
        Species_SetOwned(gSaveData.digimon[task->slot].species);
        task->state = DNA_STATE_CLOSE;
        task->timer = 4;
    } else if (task->state == DNA_STATE_CLOSE) {
        if (task->timer != 0) {
            task->timer--;
            return SCREEN_RUNS;
        }
        SlidingText_ReleaseFont();
        DigiLab_ShowAnimationBackgrounds(task, 0);
        task->state = DNA_STATE_DONE;
    } else if (task->state == DNA_STATE_DONE) {
        reg_GX_POWCNT |= POWCNT_MAIN_ON_TOP;
        Sound_PlayMusic(MUSIC_CHANGE);
        return 1;
    }
    return SCREEN_RUNS;
}

/* 0x0228A078 choose the DigiEgg for an armor digivolution. The list has all DigiEggs of sDigiEggs that are in the bag;
 * those that do not work with the chosen Digimon are grey and give the error sound. Answers SCREEN_NEXT with digiEgg, or
 * SCREEN_BACK */
s32 DigiLab_ChooseDigiEgg(DigiLabTask *task)
{
    static u16 count = 0;                   /* +06: DigiEggs in the list */
    static u16 result = 0;                  /* +04 */
    u32 i;
    u32 j;                      /* the kinds of DigiEggs; later: the list has moved */
    u16 egg;
    void *name;
    s32 touch;
    s32 tapped;
    s32 held;
    s32 input;
    u32 y;

    if (task->state == EGG_STATE_OPEN) {
        MenuSprites_Delete();
        MenuSprites_Create(sEggSprites, EGG_SPRITES);
        memset(sEggList, 0xFF, sizeof(sEggList));
        count = 0;
        for (i = 0; i < BAG_KEY_ITEMS; i++) {
            for (j = 0; j < DIGIEGGS; j++) {
                if (gSaveData.keyItems[i] == sDigiEggs[j]) {
                    sEggList[count++] = sDigiEggs[j];
                    break;
                }
            }
        }
        task->eggCursor = 0;
        task->eggTop = 0;
        DigiLab_ShowListBackgrounds(task, 1);
        DigiLab_OpenWindow(task, ON_MAIN, 1, GRAPHIC_PANEL, 0, 6, 0, 0, 15, 16, 70, 5);
        DigiLab_StartStatus();
        DigiLab_OpenStatus(task, &gSaveData.digimon[task->slot]);
        DigiLab_SetSpriteScreen(SCREEN_MAIN);
        DigiLab_StartSprites();
        sRedraw = 1;
        DigiLab_OpenWindow(task, ON_SUB, 2, GRAPHIC_EGG_LIST, 4, 7, 0, 0, 23, 14, 96, 8);
        for (i = 0; i < EGG_ROWS; i++) {
            egg = sEggList[task->eggTop + i];
            if (egg != NO_EGG) {
                name = Item_GetName((s16)egg);
                if (task->usableEggs & (1 << (sEggList[task->eggTop + i] - FIRST_KEY_ITEM_ID))) {
                    DigiLab_DrawText(task, 2, 5, (s16)(i * 2 + 1), 9, (u16)(i * 12), DRAW_WHITE, name);
                } else {
                    DigiLab_DrawText(task, 2, 5, (s16)(i * 2 + 1), 9, (u16)(i * 12), DRAW_GREY, name);
                }
                MenuSprites_Show((u16)(i + EGG_SPRITE_ICONS), 1);
                MenuSprites_SetPos((u16)(i + EGG_SPRITE_ICONS), 48, (s16)(i * 16 + 64));
            } else {
                MenuSprites_Show((u16)(i + EGG_SPRITE_ICONS), 0);
            }
        }
        DigiLab_FadeIn(ON_MAIN, 2, COLOR_BLACK);
        DigiLab_FadeIn(ON_SUB, 2, COLOR_BLACK);
        DigiLab_OpenWindow(task, ON_SUB, 0, GRAPHIC_LINE, 0, 0, 0, 0, 32, 6, 40, 9);
        name = Text_Get(&gDigiLabTexts, TEXT_SELECT_DIGIEGG);
        DigiLab_DrawText(task, 0, 2, 1, 20, 0, DRAW_WHITE, name);
        result = SCREEN_RUNS;
        task->state = EGG_STATE_CHOOSE;
        task->timer = FADE_FRAMES;
        MenuSprites_Show(EGG_SPRITE_MARK_LEFT, 1);
        MenuSprites_Show(EGG_SPRITE_MARK_RIGHT, 1);
        MenuSprites_SetAnim(EGG_SPRITE_MARK_LEFT, 0);
        MenuSprites_SetAnim(EGG_SPRITE_MARK_RIGHT, 2);
        DigiLab_ShowDigimon(task, gSaveData.digimon[task->slot].species, NO_DIGIMON, 192, 168, 0, 0);
    } else if (task->state == EGG_STATE_CHOOSE) {
        MenuSprites_SetPos(EGG_SPRITE_MARK_LEFT, 48, (s16)(task->eggCursor * 16 + 64));
        MenuSprites_SetPos(EGG_SPRITE_MARK_RIGHT, 180, (s16)(task->eggCursor * 16 + 64));
        if (count > EGG_ROWS) {
            MenuSprites_Show(EGG_SPRITE_KNOB, 1);
            MenuSprites_SetPos(EGG_SPRITE_KNOB, 200, (s16)(task->eggTop * 100 / (count - EGG_ROWS) + 54));
        }
        if (task->timer != 0) {
            task->timer--;
            return SCREEN_RUNS;
        }

        j = 0;
        touch = TouchArea_Check(sEggAreas, 7);
        tapped = touch >> 8;
        input = INPUT_NONE;
        if (tapped != TOUCH_NONE) {
            input = tapped & 0xFF;
            if (input != EGG_INPUT_SCROLL_BAR && input < count) {
                if (task->eggCursor == input) {
                    input = EGG_INPUT_OK;
                } else {
                    task->eggCursor = input;
                }
            }
        } else {
            held = touch & 0xFF;
            if (held != TOUCH_NONE) {
                input = held;
                if (held == EGG_INPUT_SCROLL_BAR) {
                    if (count == 7) {
                        j++;
                        if (Touch_GetY() < 112) {
                            task->eggTop = 0;
                        } else {
                            task->eggTop = 1;
                        }
                    } else if (count == 8) {
                        j++;
                        y = Touch_GetY();
                        if (y < 96) {
                            task->eggTop = 0;
                        } else if (y < 128) {
                            task->eggTop = 1;
                        } else if (y >= 128) {
                            task->eggTop = 2;
                        }
                    }
                } else {
                    if (held < count) {
                        if (task->eggCursor != held) {
                            Sound_PlayEffect(SOUND_CURSOR);
                        }
                        task->eggCursor = input;
                    }
                    input = INPUT_PEN_DOWN;
                }
            } else if (Keys_Pressed() & KEY_A) {
                input = EGG_INPUT_OK;
            } else if (Keys_Pressed() & KEY_B) {
                input = EGG_INPUT_BACK;
            }
        }

        if (input == EGG_INPUT_OK) {
            if (task->usableEggs & (1 << (sEggList[task->eggTop + task->eggCursor] - FIRST_KEY_ITEM_ID))) {
                task->digiEgg = sEggList[task->eggTop + task->eggCursor];
                result = SCREEN_NEXT;
                task->state = EGG_STATE_FADE_OUT;
                Sound_PlayEffect(SOUND_CONFIRM);
            } else {
                Sound_PlayEffect(SOUND_ERROR);
            }
        } else if (input == EGG_INPUT_BACK) {
            result = SCREEN_BACK;
            task->state = EGG_STATE_FADE_OUT;
            Sound_PlayEffect(SOUND_CANCEL);
        } else if (Keys_Repeated() & KEY_UP) {
            if (task->eggCursor != 0) {
                task->eggCursor--;
            } else if (count > EGG_ROWS) {
                if (task->eggTop != 0) {
                    task->eggTop--;
                } else {
                    task->eggTop = count - EGG_ROWS;
                    task->eggCursor = 5;
                }
            } else {
                task->eggCursor = count - 1;
            }
            j++;
            Sound_PlayEffect(SOUND_CURSOR);
        } else if (Keys_Repeated() & KEY_DOWN) {
            if (count > EGG_ROWS) {
                if (task->eggCursor < 5) {
                    task->eggCursor++;
                } else if (task->eggTop < count - EGG_ROWS) {
                    task->eggTop++;
                } else {
                    task->eggTop = 0;
                    task->eggCursor = 0;
                }
            } else if (task->eggCursor < count - 1) {
                task->eggCursor++;
            } else {
                task->eggCursor = 0;
            }
            j++;
            Sound_PlayEffect(SOUND_CURSOR);
        }

        if (j != 0) {
            for (i = 0; i < EGG_ROWS; i++) {
                egg = sEggList[task->eggTop + i];
                if (egg != NO_EGG) {
                    name = Item_GetName((s16)egg);
                    if (task->usableEggs & (1 << (sEggList[task->eggTop + i] - FIRST_KEY_ITEM_ID))) {
                        DigiLab_DrawText(task, 2, 5, (s16)(i * 2 + 1), 9, (u16)(i * 12), DRAW_WHITE, name);
                    } else {
                        DigiLab_DrawText(task, 2, 5, (s16)(i * 2 + 1), 9, (u16)(i * 12), DRAW_GREY, name);
                    }
                    MenuSprites_Show((u16)(i + EGG_SPRITE_ICONS), 1);
                    MenuSprites_SetPos((u16)(i + EGG_SPRITE_ICONS), 48, (s16)(i * 16 + 64));
                } else {
                    MenuSprites_Show((u16)(i + EGG_SPRITE_ICONS), 0);
                }
            }
        }
    } else if (task->state == EGG_STATE_FADE_OUT) {
        DigiLab_FadeOut(ON_MAIN, 2, COLOR_BLACK);
        DigiLab_FadeOut(ON_SUB, 2, COLOR_BLACK);
        task->timer = FADE_FRAMES;
        task->state = EGG_STATE_CLOSE;
    } else if (task->state == EGG_STATE_CLOSE) {
        if (task->timer != 0) {
            task->timer--;
            return SCREEN_RUNS;
        }
        DigiLab_ClearDigimon();
        DigiLab_EndSprites();
        DigiLab_CloseStatus();
        MenuSprites_Show(EGG_SPRITE_MARK_LEFT, 0);
        MenuSprites_Show(EGG_SPRITE_MARK_RIGHT, 0);
        MenuSprites_Show(EGG_SPRITE_KNOB, 0);
        for (i = 0; i < EGG_ROWS; i++) {
            MenuSprites_Show((u16)(i + EGG_SPRITE_ICONS), 0);
        }
        DigiLab_CloseWindow(task, 1);
        DigiLab_CloseWindow(task, 0);
        DigiLab_CloseWindow(task, 2);
        DigiLab_ShowListBackgrounds(task, 0);
        MenuSprites_Delete();
        MenuSprites_Create(sEggSprites, EGG_SPRITES);
        return (u8)result;
    }
    return SCREEN_RUNS;
}

/* 0x0228AA34 choose the Digimon for the second line of the main menu, "Digivolve or degenerate Digimon": the Digivolution
 * screen of overlay 7 opens for it. Answers SCREEN_NEXT with slot, or SCREEN_BACK. After SCREEN_NEXT the marks of the list
 * stay set */
s32 DigiLab_ChooseForDigivolution(DigiLabTask *task)
{
    static s32 active = 0;                  /* +38: set, never read */
    static DigimonData *shown = 0;          /* +34 */
    static s32 unusedC = 0;                 /* +24: the ROM shows only its space, no use; this function is a guess */
    static s32 answer = 0;                  /* +40: of the list */
    DigimonData *digimon;

    if (task->state == LIST_STATE_OPEN) {
        Overlay_Load(OVERLAY_OV01);
        DigiLab_ShowListBackgrounds(task, 1);
        DigiLab_MarkUnusable();
        DigiLab_OpenWindow(task, ON_MAIN, 0, GRAPHIC_LINE, 0, 0, 0, 0, 32, 6, 40, 5);
        DigiLab_DrawText(task, 0, 2, 1, 20, 0, DRAW_WHITE, Text_Get(&gDigiLabTexts, TEXT_SELECT_DIGIMON));
        DigiLab_OpenWindow(task, ON_MAIN, 1, GRAPHIC_PANEL, 0, 6, 0, 0, 15, 16, 112, 6);
        DigiLab_StartStatus();
        DigiLab_OpenStatus(task, gSaveData.digimon);
        DigiLab_FadeIn(ON_MAIN, 2, COLOR_BLACK);
        DigiLab_FadeIn(ON_SUB, 2, COLOR_BLACK);
        task->timer = FADE_FRAMES;
        task->state++;
        shown = 0;
    } else if (task->state == LIST_STATE_OPEN_LIST) {
        if (task->timer != 0) {
            task->timer--;
            return SCREEN_RUNS;
        }
        DigiLab_SetSpriteScreen(SCREEN_MAIN);
        DigiLab_StartSprites();
        sListParams.pages = 1 << DIGIMON_LIST_ALL;
        sListParams.page = DIGIMON_LIST_ALL;
        sListParams.sort = DIGIMON_LIST_BY_PLACE;
        sListParams.cursor = 0;
        sListParams.top = 0;
        sListParams.row = 0;
        sListParams.marked = 0;
        DigimonList_Open(sListParams, 4, 5, 0);
        active = 1;
        sRedraw = 1;
        task->state++;
    } else if (task->state == LIST_STATE_LIST) {
        if (task->timer == 0) {
            digimon = DigimonList_GetDigimon();
            if (shown != digimon && digimon->species != SPECIES_NONE) {
                DigiLab_SetStatusDigimon(digimon);
                DigiLab_ClearDigimon();
                sRedraw = 1;
                DigiLab_ShowDigimon(task, digimon->species, NO_DIGIMON, 192, 168, 0, 0);
                shown = digimon;
            }
            answer = DigimonList_GetAnswer();
            if (answer == DIGIMON_LIST_CHOSEN) {
                task->slot = DigiLab_GetDigimonIndex(digimon);
                task->state = LIST_STATE_CHOSEN;
            } else if (answer == DIGIMON_LIST_BACK) {
                task->partnerSlot = NO_DIGIMON;
                task->state = LIST_STATE_BACK;
            }
        }
    } else if (task->state == LIST_STATE_BACK) {
        DigimonList_Close();
        DigiLab_CloseStatus();
        DigiLab_ClearDigimon();
        DigiLab_EndSprites();
        DigiLab_CloseWindow(task, 1);
        DigiLab_CloseWindow(task, 0);
        DigiLab_FadeOut(ON_MAIN, 2, COLOR_BLACK);
        DigiLab_FadeOut(ON_SUB, 2, COLOR_BLACK);
        task->timer = FADE_FRAMES;
        task->state = LIST_STATE_WAIT_BACK;
    } else if (task->state == LIST_STATE_WAIT_BACK) {
        if (task->timer != 0) {
            task->timer--;
            return SCREEN_RUNS;
        }
        if (DigimonList_IsClosed()) {
            DigiLab_ClearMarks();
            DigiLab_ShowListBackgrounds(task, 0);
            Overlay_Load(OVERLAY_MAP);
            return SCREEN_BACK;
        }
    } else if (task->state == LIST_STATE_CHOSEN) {
        DigimonList_Close();
        DigiLab_CloseStatus();
        DigiLab_ClearDigimon();
        DigiLab_EndSprites();
        DigiLab_CloseWindow(task, 1);
        DigiLab_CloseWindow(task, 0);
        DigiLab_FadeOut(ON_MAIN, 2, COLOR_BLACK);
        DigiLab_FadeOut(ON_SUB, 2, COLOR_BLACK);
        task->timer = FADE_FRAMES;
        task->state = LIST_STATE_WAIT_CHOSEN;
    } else if (task->state == LIST_STATE_WAIT_CHOSEN) {
        if (task->timer != 0) {
            task->timer--;
            return SCREEN_RUNS;
        }
        if (DigimonList_IsClosed()) {
            DigiLab_ShowListBackgrounds(task, 0);
            Overlay_Load(OVERLAY_MAP);
            return SCREEN_NEXT;
        }
    }
    return SCREEN_RUNS;
}

/* 0x0228AE7C the animation of an armor digivolution or armor degeneration, and the change itself: the old Digimon as a
 * white shape in front of the movie of the new stage, white, the new one with its stage and name, its values on the other
 * screen. At the end the result is worked out again and takes the place of the Digimon, which keeps its name; the species
 * counts as owned. The equipment goes back to the bag. The DigiEgg is not used up. Answers 1 at the end */
s32 DigiLab_PlayArmorChange(DigiLabTask *task)
{
    if (task->state == ARMOR_STATE_OPEN) {
        task->state = ARMOR_STATE_START_MOVIE;
        reg_GX_POWCNT &= ~POWCNT_MAIN_ON_TOP;
        DigiLab_ShowAnimationBackgrounds(task, 1);
        DigiLab_ClearMarks();
        SlidingText_Init();
        SlidingText_LoadFont(-1, 0);
        sUnusedFloat = 7.0f;
        sUnusedSwingC = -90.0f;
        sUnusedSwingB = 0;
        DigiLab_SetSpriteScreen(SCREEN_MAIN);
        DigiLab_StartSprites();
        sRedraw = 1;
        DigiLab_ShowDigimon(task, gSaveData.digimon[task->slot].species, NO_DIGIMON, 0, 0, -100, -100);
        DigiLab_FadeIn(ON_MAIN, 2, COLOR_BLACK);
        DigiLab_FadeIn(ON_SUB, 2, COLOR_BLACK);
        DigiLab_OpenWindow(task, ON_SUB, 2, GRAPHIC_UPPER_EDGE, 0, 0, 0, 0, 32, 6, 0, 8);
    } else if (task->state == ARMOR_STATE_START_MOVIE) {
        s32 movie;

        Sound_PlayMusic(MUSIC_CHANGE);
        switch (Species_GetStage(sResult.species)) {
        case STAGE_IN_TRAINING:
            movie = 4;
            break;
        case STAGE_ROOKIE:
            movie = 0;
            break;
        case STAGE_CHAMPION:
            movie = 1;
            break;
        case STAGE_ULTIMATE:
        case 5:
            movie = 2;
            break;
        case STAGE_MEGA:
            movie = 3;
            break;
        }
        Movie_Play(movie, 0, 29, ANIM_FOREVER);
        Sound_PlayEffect(SOUND_SLIDING_TEXT);
        if (task->options & OPTION_ARMOR) {
            sUpperMessage = SlidingText_Start(DigiLab_GetMessage(MESSAGE_ARMOR, SPECIES_NONE), 256, 0, 8, -256, 0);
        } else {
            sUpperMessage = SlidingText_Start(DigiLab_GetMessage(MESSAGE_DEGENERATE, SPECIES_NONE), 256, 0, 8, -256, 0);
        }
        task->state = ARMOR_STATE_SHOW_OLD;
        task->timer = 150;
        DigiLab_MoveDigimon(gSaveData.digimon[task->slot].species, NO_DIGIMON, 128, 64, 0, 0);
        Palette_SetBrightnessMain(COLORS_OBJ_EXT, 0x100, 31);
        Palette_MarkChangedMain();
    } else if (task->state == ARMOR_STATE_SHOW_OLD) {
        DigiLab_MoveDigimon(gSaveData.digimon[task->slot].species, NO_DIGIMON, 128, 64, 0, 0);
        if (task->timer != 0) {
            task->timer--;
            return SCREEN_RUNS;
        }
        task->state = ARMOR_STATE_WAIT_TEXT;
    } else if (task->state == ARMOR_STATE_WAIT_TEXT) {
        DigiLab_MoveDigimon(gSaveData.digimon[task->slot].species, NO_DIGIMON, 128, 64, 0, 0);
        if (task->timer != 0) {
            task->timer--;
            return SCREEN_RUNS;
        }
        if (SlidingText_IsDone(sUpperMessage) != 0) {
            SlidingText_Delete(sUpperMessage);
            DigiLab_FadeOut(ON_MAIN, 2, COLOR_WHITE);
            task->timer = 30;
            task->state = ARMOR_STATE_SHOW_RESULT;
        }
    } else if (task->state == ARMOR_STATE_SHOW_RESULT) {
        DigiLab_MoveDigimon(gSaveData.digimon[task->slot].species, NO_DIGIMON, 128, 64, 0, 0);
        if (task->timer != 0) {
            task->timer--;
            return SCREEN_RUNS;
        }
        Sound_PlayEffect(SOUND_SLIDING_TEXT);
        if (task->options & OPTION_ARMOR) {
            sUpperMessage = SlidingText_Start(DigiLab_GetMessage(MESSAGE_ARMOR_STAGE, sResult.species), 256, 0, 8, -256, 1);
            sLowerMessage = SlidingText_Start(DigiLab_GetMessage(MESSAGE_ARMOR_NAME, sResult.species), 0, 172, 248, 512, 1);
        } else {
            sUpperMessage = SlidingText_Start(DigiLab_GetMessage(MESSAGE_DEGENERATE_STAGE, sResult.species), 256, 0, 8, -256, 1);
            sLowerMessage = SlidingText_Start(DigiLab_GetMessage(MESSAGE_DEGENERATE_NAME, sResult.species), 0, 172, 248, 512, 1);
        }
        DigiLab_ClearDigimon();
        DigiLab_EndSprites();
        Bag_TakeOffEquip(gSaveData.digimon[task->slot].id, 2);
        Bag_TakeOffEquip(gSaveData.digimon[task->slot].id, 1);
        Bag_TakeOffEquip(gSaveData.digimon[task->slot].id, 0);
        DigiLab_CloseWindow(task, 2);
        DigiLab_OpenWindow(task, ON_SUB, 0, GRAPHIC_PANEL, 0, 6, 0, 0, 15, 16, 112, 6);
        DigiLab_OpenWindow(task, ON_SUB, 1, GRAPHIC_PANEL, 16, 6, 16, 0, 15, 16, 112, 7);
        DigiLab_StartResultPanels();
        DigiLab_OpenResultPanels(task, &sResult);
        DigiLab_FadeIn(ON_MAIN, 2, COLOR_WHITE);
        task->timer = 60;
        task->state = ARMOR_STATE_WAIT_TEXTS;
    } else if (task->state == ARMOR_STATE_WAIT_TEXTS) {
        if (task->timer == 59) {
            DigiLab_SetSpriteScreen(SCREEN_MAIN);
            DigiLab_StartSprites();
            sRedraw = 1;
            DigiLab_ShowDigimon(task, sResult.species, NO_DIGIMON, 128, 152, 0, 0);
        }
        if (task->timer != 0) {
            task->timer--;
            return SCREEN_RUNS;
        }
        if (SlidingText_IsDone(sUpperMessage) != 0 && SlidingText_IsDone(sLowerMessage) != 0) {
            SlidingText_Delete(sLowerMessage);
            SlidingText_Delete(sUpperMessage);
            DigiLab_FadeOut(ON_MAIN, 2, COLOR_BLACK);
            DigiLab_FadeOut(ON_SUB, 2, COLOR_BLACK);
            task->state = ARMOR_STATE_CLOSE_PANELS;
            task->timer = FADE_FRAMES;
        }
    } else if (task->state == ARMOR_STATE_CLOSE_PANELS) {
        if (task->timer != 0) {
            task->timer--;
            return SCREEN_RUNS;
        }
        DigiLab_CloseResultPanels();
        DigiLab_CloseWindow(task, 1);
        DigiLab_CloseWindow(task, 0);
        DigiLab_ClearDigimon();
        DigiLab_EndSprites();
        Movie_Stop();
        task->state = ARMOR_STATE_CLOSE;
        task->timer = 4;
    } else if (task->state == ARMOR_STATE_CLOSE) {
        if (task->timer != 0) {
            task->timer--;
            return SCREEN_RUNS;
        }
        SlidingText_ReleaseFont();
        DigiLab_ShowAnimationBackgrounds(task, 0);
        task->state = ARMOR_STATE_CHANGE_DIGIMON;
    } else if (task->state == ARMOR_STATE_CHANGE_DIGIMON) {
        s16 name[9];

        if (task->options & OPTION_ARMOR) {
            __memcpy(name, gSaveData.digimon[task->slot].name, 8 * sizeof(s16));
            name[8] = -1;
            DigiLab_MakeArmorResult(task);
            memcpy(&gSaveData.digimon[task->slot], &sResult, sizeof(DigimonData));
            __memcpy(gSaveData.digimon[task->slot].name, name, 8 * sizeof(s16));
            gSaveData.digimon[task->slot].name[8] = -1;
            gSaveData.digimon[task->slot].expToNextLevel =
                Digimon_GetLevelExp(&gSaveData.digimon[task->slot], gSaveData.digimon[task->slot].level);
        } else {
            __memcpy(name, gSaveData.digimon[task->slot].name, 8 * sizeof(s16));
            name[8] = -1;
            DigiLab_MakeDegenerateResult(task);
            memcpy(&gSaveData.digimon[task->slot], &sResult, sizeof(DigimonData));
            __memcpy(gSaveData.digimon[task->slot].name, name, 8 * sizeof(s16));
            gSaveData.digimon[task->slot].name[8] = -1;
            gSaveData.digimon[task->slot].expToNextLevel =
                Digimon_GetLevelExp(&gSaveData.digimon[task->slot], gSaveData.digimon[task->slot].level);
        }
        Species_SetOwned(gSaveData.digimon[task->slot].species);
        reg_GX_POWCNT |= POWCNT_MAIN_ON_TOP;
        MenuSprites_Delete();
        Sound_PlayMusic(MUSIC_CHANGE);
        return 1;
    }
    return SCREEN_RUNS;
}

/* 0x0228B81C finds out what the chosen Digimon can do: DNA if any other Digimon fits as partner (a result or an aptitude
 * DNA digivolving), armor if a DigiEgg in the bag works with it, armor degenerate if it is an armor form and its
 * friendship is high enough */
void DigiLab_FindOptions(DigiLabTask *task)
{
    u16 i;
    u16 j;
    u16 egg;

    task->options = 0;
    for (i = 0; i < MAX_DIGIMON; i++) {
        if (task->slot != i && gSaveData.digimon[i].id != 0) {
            if (AptitudeDna_IsPossible(&gSaveData.digimon[task->slot], &gSaveData.digimon[i]) != 0) {
                task->options |= OPTION_DNA;
            }
            if (DnaDigivolve_FindResult(&gSaveData.digimon[task->slot], &gSaveData.digimon[i]) != SPECIES_NONE) {
                task->options |= OPTION_DNA;
            }
        }
    }
    task->usableEggs = 0;
    for (i = 0; i < BAG_KEY_ITEMS; i++) {
        egg = NO_EGG;
        for (j = 0; j < DIGIEGGS; j++) {
            if (gSaveData.keyItems[i] == sDigiEggs[j]) {
                egg = j;
            }
        }
        if (egg != NO_EGG && ArmorDigivolve_FindResult(&gSaveData.digimon[task->slot], sDigiEggs[egg]) != SPECIES_NONE) {
            task->options |= OPTION_ARMOR;
            task->usableEggs |= 1 << egg;
        }
    }
    if (ArmorDigivolve_FindDegenerateResult(&gSaveData.digimon[task->slot]) != SPECIES_NONE) {
        task->options |= OPTION_DEGENERATE;
    }
}

/* 0x0228B9A0 keeps all Digimon out of the list that do not fit as partner of the chosen one, and that one itself. The test
 * against SPECIES_FIRST looks at the chosen one instead of the partner (a mistake of the original) */
void DigiLab_MarkUnfitPartners(DigiLabTask *task)
{
    u16 i;

    for (i = 0; i < MAX_DIGIMON; i++) {
        u16 fits = 0;

        if (AptitudeDna_IsPossible(&gSaveData.digimon[task->slot], &gSaveData.digimon[i]) != 0) {
            fits++;
        }
        if (DnaDigivolve_FindResult(&gSaveData.digimon[task->slot], &gSaveData.digimon[i]) != SPECIES_NONE) {
            fits++;
        }
        if (task->slot == i) {
            fits = 0;
        }
        if ((u16)gSaveData.digimon[task->slot].species < SPECIES_FIRST) {
            fits = 0;
        }
        if (fits == 0) {
            Digimon_AddFlags(&gSaveData.digimon[i], DIGIMON_NOT_IN_LIST);
        }
    }
}

/* 0x0228BA68 lets all Digimon into the lists again */
void DigiLab_ClearMarks(void)
{
    u16 i;

    for (i = 0; i < MAX_DIGIMON; i++) {
        Digimon_ClearFlags(&gSaveData.digimon[i], DIGIMON_NOT_IN_LIST);
    }
}

/* 0x0228BAA4 keeps the Digimon out of the lists that are not free (DIGIMON_NOT_FREE), and records that hold no Digimon */
void DigiLab_MarkUnusable(void)
{
    u16 i;

    for (i = 0; i < MAX_DIGIMON; i++) {
        if (gSaveData.digimon[i].species != SPECIES_NONE) {
            if (Digimon_GetFlags(&gSaveData.digimon[i]) & DIGIMON_NOT_FREE) {
                Digimon_AddFlags(&gSaveData.digimon[i], DIGIMON_NOT_IN_LIST);
            }
            if ((u16)gSaveData.digimon[i].species < SPECIES_FIRST) {
                Digimon_AddFlags(&gSaveData.digimon[i], DIGIMON_NOT_IN_LIST);
            }
        }
    }
}

/* 0x0228BB30 makes sResult: the chosen Digimon after the armor digivolution with the chosen DigiEgg */
void DigiLab_MakeArmorResult(DigiLabTask *task)
{
    s32 species;
    u8 changeResult[8];

    species = ArmorDigivolve_FindResult(&gSaveData.digimon[task->slot], task->digiEgg);
    memcpy(&sResult, &gSaveData.digimon[task->slot], sizeof(DigimonData));
    if (species != SPECIES_NONE) {
        Digimon_ChangeUp(&sResult, species, changeResult);
    }
}

/* 0x0228BBA0 the same after the armor degeneration */
void DigiLab_MakeDegenerateResult(DigiLabTask *task)
{
    s32 species;
    u8 changeResult[8];

    species = ArmorDigivolve_FindDegenerateResult(&gSaveData.digimon[task->slot]);
    memcpy(&sResult, &gSaveData.digimon[task->slot], sizeof(DigimonData));
    if (species != SPECIES_NONE) {
        Digimon_ChangeDown(&sResult, species, changeResult);
    }
}

/* 0x0228BC0C place of a record in SaveData.digimon. For any other pointer nothing is returned */
u16 DigiLab_GetDigimonIndex(DigimonData *digimon)
{
    u16 i;

    for (i = 0; i < MAX_DIGIMON; i++) {
        if (digimon == &gSaveData.digimon[i]) {
            return i;
        }
    }
}

/* 0x0228BC44 lets the player type a name for the new Digimon; the old name stands there at the start. The test for its end
 * never holds (an s16 against 0xffff), so always 8 letters are copied. Answers 1 at the end */
s32 DigiLab_RunNameEntry(DigiLabTask *task)
{
    static u16 text[16] = { 0 };            /* +88 */
    u16 i;
    s16 letter;

    if (task->nameState == NAME_STATE_OPEN) {
        reg_GX_POWCNT &= ~POWCNT_MAIN_ON_TOP;
        DigiLab_ShowNameBackgrounds(task, 1);
        memset(text, 0xFF, sizeof(text));

        for (i = 0; i < 8; i++) {
            letter = gSaveData.digimon[task->slot].name[i];
            if (letter == LETTER_END) {
                break;
            }
            text[i] = letter;
        }

        NameEntry_SetUp(NAME_ENTRY_DIGIMON, NAME_ENTRY_FROM_MENU, 8, text);
        NameEntry_SetDigimonId(gSaveData.digimon[task->slot].id);
        NameEntry_UseMainScreen();
        NameEntry_SetPalettes(10, 10);
        NameEntry_Start();
        task->nameState = NAME_STATE_WAIT;
    } else if (task->nameState == NAME_STATE_WAIT && NameEntry_IsDone() == 1) {
        DigiLab_ShowNameBackgrounds(task, 0);
        reg_GX_POWCNT |= POWCNT_MAIN_ON_TOP;
        __memcpy(gSaveData.digimon[task->slot].name, text, sizeof(gSaveData.digimon[task->slot].name));
        return 1;
    }
    return 0;
}
