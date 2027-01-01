/* Two screens of overlay 7 (0x02288AF4-0x02292078): the digivolution route of a Digimon, and the question which trait a new
 * one replaces.
 * No extra compiler flag: the unused table at 0x022A440E stays (with -ipa file it is dropped).
 *
 * DigivolutionScreen_: the screen "Digivolution Route" of one Digimon ("Check Digimon that can Digivolve or Degenerate").
 * Opened by the status screen (digimon_status.c), by the status menu (digimon_menu.c) and by the scene of scene_switch.c.
 *   Main screen: the tree. In a row stand the forms of the Digimon's own line, one for each stage; below and beside a form
 *   hang up to three next forms, when the player unfolds them with A. X opens a menu: View Stats, Digivolve, Degenerate, Quit.
 *   Sub screen: left the Digimon now, right the selected form with the conditions that lead to it (white = met, grey = not).
 * FormPanel_: the name, level, HP and MP in these two windows. FormStats_: the five stats that take the place of the
 * conditions while the question "Digivolve <0> into <1>?" is open.
 *
 * What a Digimon needs (DigivolutionScreen_IsNextForm, _CanDegenerate, _MeetsDigivolveConditions, _MeetsDegenerateConditions):
 *   both ways: it is not away for Wireless Training, no DigiEgg out of Matching and not the client of the quest.
 *   Digivolve: the new form is exactly one stage higher, its record names the Digimon's species as from, and it hangs at the
 *   Digimon's own icon; all three toCond of the Digimon's species for this form are met.
 *   Degenerate: the new form is exactly one stage lower and stands in the Digimon's own line; all three fromCond of the
 *   Digimon's species are met (and that species' from is the new form: Digimon_MeetsDegenerateCondition).
 * Kinds and values of the conditions: EVO_... in digimon_tables.h; tests: save_data.c, 0x020324DC and 0x02032A5C.
 *
 * TraitReplace_: a screen behind it that asks which trait a new one replaces. This game never opens it: only
 * DigivolutionScreen_Task could, in a state that nothing sets, and its four questions are empty texts.
 *
 * A name that is not proven has "guess" in its comment. */
#include "types.h"
#include "nitro_hwreg.h"
#include "shared/characters.h"
#include "shared/common.h"
#include "shared/digimon.h"
#include "shared/digimon_tables.h"
#include "shared/engine.h"
#include "shared/graphics.h"
#include "shared/heap.h"
#include "shared/loading.h"
#include "shared/menu.h"
#include "shared/nitro_sdk.h"
#include "shared/nitro_system.h"
#include "shared/runtime.h"
#include "shared/save.h"
#include "shared/save_data.h"
#include "shared/sound.h"
#include "shared/sprites.h"
#include "shared/text.h"
#include "shared/video.h"
#include "shared/windows.h"

/* ---- constants ---- */

/* DigivolutionTask.state. The last digits count the steps of one action; MenuButtons_Start sets ROUTE_LEAVE and MENU_BACK. */
enum {
    ROUTE_SET_UP = 0,
    ROUTE_FADE_IN_WAIT = 1,
    ROUTE_UNUSED_2 = 2,             /* nobody sets it */
    ROUTE_TREE = 10,                /* DigivolutionScreen_OnTreeCursor waits for a choice */
    ROUTE_MENU = 100,               /* DigivolutionScreen_OnMenuCursor does */

    STATS_FADE_OUT = 120,           /* View Stats: the screen with the species' values, 0x0229AE90 */
    STATS_FREE = 121,
    STATS_OPEN = 122,
    STATS_WAIT = 123,
    STATS_REOPEN = 124,

    DIGIVOLVE_SLIDE = 150,          /* Digivolve: the windows of the sub screen make room, then the question */
    DIGIVOLVE_SLIDE_WAIT = 151,
    DIGIVOLVE_ASK = 152,
    DIGIVOLVE_ASK_WAIT = 155,
    DEGENERATE_SLIDE = 200,         /* Degenerate: the same */
    DEGENERATE_SLIDE_WAIT = 201,
    DEGENERATE_ASK = 202,
    DEGENERATE_ASK_WAIT = 205,

    TRAIT_OPEN = 300,               /* TraitReplace_; nobody sets this one */
    TRAIT_WAIT = 301,
    TRAIT_DONE = 302,
    RENAME_START = 400,             /* after every change: does the Digimon get a new name? */
    RENAME_WAIT = 401,
    RENAME_REOPEN = 402,

    NEXT_FORMS_SHOW = 1010,
    NEXT_FORMS_DONE = 1011,
    MENU_CHOSEN = 1100,             /* the menu closes, then the chosen row begins */
    MENU_CHOSEN_WAIT = 1101,
    MENU_CHOSEN_CLOSE = 1102,
    MENU_CHOSEN_GO = 1103,
    DIGIVOLVE_YES = 1150,           /* the scene of the digivolution */
    DIGIVOLVE_YES_WAIT = 1151,
    DIGIVOLVE_FREE_MAIN = 1152,
    DIGIVOLVE_SCENE = 1153,
    DIGIVOLVE_SCENE_WAIT = 1154,
    DEGENERATE_YES = 1200,
    DEGENERATE_YES_WAIT = 1201,
    DEGENERATE_FREE_MAIN = 1202,
    DEGENERATE_SCENE = 1203,
    DEGENERATE_SCENE_WAIT = 1204,

    MENU_OPEN = 2010,
    MENU_SLIDE = 2011,
    MENU_SLIDE_WAIT = 2012,
    MENU_START_CURSOR = 2013,
    DIGIVOLVE_FADE_OUT = 2150,
    DIGIVOLVE_CHANGE = 2151,        /* the Digimon itself changes here */
    DIGIVOLVE_REOPEN = 2152,        /* nobody sets it, RENAME_REOPEN has its place */
    DEGENERATE_FADE_OUT = 2200,
    DEGENERATE_CHANGE = 2201,
    DEGENERATE_REOPEN = 2202,       /* nobody sets it */

    ROUTE_LEAVE = 9010,
    ROUTE_LEAVE_WAIT = 9011,
    ROUTE_LEAVE_CURSOR = 9012,
    ROUTE_END = 9013,
    MENU_BACK = 9100,
    MENU_BACK_WAIT = 9101,
    MENU_BACK_CLOSE = 9102,
    MENU_BACK_DONE = 9103,
    DIGIVOLVE_NO = 9150,            /* the windows go back, the menu opens again */
    DIGIVOLVE_NO_SLIDE = 9151,
    DIGIVOLVE_NO_WAIT = 9152,
    DIGIVOLVE_NO_DONE = 9153,
    DEGENERATE_NO = 9200,
    DEGENERATE_NO_SLIDE = 9201,
    DEGENERATE_NO_WAIT = 9202,
    DEGENERATE_NO_DONE = 9203
};

/* ReplaceTask.state. The texts of the four questions are empty; what they ask follows from the inserted names and from the
 * states after yes and no. */
enum {
    REPLACE_SET_UP = 0,
    REPLACE_SLIDE_IN = 1,
    REPLACE_SLIDE_IN_WAIT = 2,
    REPLACE_START_CURSOR = 3,
    REPLACE_ASK = 10,               /* shall an old trait go? yes: REPLACE_CHOOSE, no: GIVE_UP_ASK */
    REPLACE_ASK_WAIT = 11,
    GIVE_UP_ASK = 20,               /* do without the new trait? yes: the end, no: the first question again */
    GIVE_UP_ASK_WAIT = 21,
    CONFIRM_ASK = 30,               /* this one? yes: REPLACE_WRITE, no: choose again */
    CONFIRM_ASK_WAIT = 31,
    CANCEL_ASK = 40,                /* B was pressed; the same question as GIVE_UP_ASK, no: choose again */
    CANCEL_ASK_WAIT = 41,
    REPLACE_CHOOSE = 100,           /* TraitReplace_OnCursor waits for a choice */
    REPLACE_WRITE = 200,
    REPLACE_FADE_OUT = 900,
    REPLACE_FREE = 901,
    REPLACE_END = 902,
    REPLACE_ASK_YES = 1010,
    GIVE_UP_ASK_YES = 1020,
    CONFIRM_ASK_YES = 1030,
    CANCEL_ASK_YES = 1040,
    REPLACE_ROW_CHOSEN = 1100,
    REPLACE_ASK_NO = 2010,
    GIVE_UP_ASK_NO = 2020,
    CONFIRM_ASK_NO = 2030,
    CANCEL_ASK_NO = 2040,
    REPLACE_LEAVE = 9010,
    REPLACE_BACK = 9100
};

/* rows of the menu, and animations of its pictures */
enum {
    MENU_VIEW_STATS = 0,
    MENU_DIGIVOLVE = 1,
    MENU_DEGENERATE = 2,
    MENU_QUIT = 3,
    MENU_ROWS = 4,
    ANIM_ROW = 0,
    ANIM_ROW_CHOSEN = 1,
    ANIM_ROW_GREY = 2,
    ANIM_ROW_GREY_CHOSEN = 3
};

/* sizes of the tree: one form for each STAGE_, with three next forms hanging at it. The next forms stand at the place of
 * their own stage, one behind that of the form they belong to. */
enum {
    STAGES = 5,
    NEXT_FORMS = 3,
    CONDITIONS = 3,
    NO_ICON = 0xffff,               /* instead of the number of a character */
    KIND_LINE = 0,                  /* DigivolutionScreen_GetSelectedKind: a form of the own line */
    KIND_NEXT = 1                   /* a next form */
};

/* places of the two panels of each kind, and of the two characters of the sub screen */
enum {
    PANEL_CURRENT = 0,              /* the Digimon as it is */
    PANEL_SELECTED = 1,             /* the selected form */
    PANELS = 2
};

/* flags of a panel, as in menu_panels.c */
enum {
    PANEL_IN_USE = 1,
    PANEL_REDRAW = 2
};

/* FormStats.change */
enum {
    CHANGE_NONE = 0,
    CHANGE_HIGHER = 1,              /* red */
    CHANGE_LOWER = 2,               /* cyan */
    STAT_APTITUDE = 4,              /* place behind STAT_ATTACK to STAT_SPEED */
    STATS_SHOWN = 5
};

/* rows of sWindowAreas */
enum {
    AREA_TITLE = 0,
    AREA_MENU = 1,
    AREA_FORM = 2
};

/* pictures of sprites */
enum {
    IMAGE_MENU_BUTTON = 0x171,      /* "Digivolution Menu" with the X button */
    IMAGE_TITLE_ROUTE = 0x17e,      /* "Digivolution Route" */
    IMAGE_MARK_NEXT = 0x225,        /* rings on the ground under the forms: green, */
    IMAGE_MARK_CURRENT = 0x226,     /* yellow and moving under the form that the Digimon has, */
    IMAGE_MARK_FORM = 0x227,        /* yellow under the others of its line */
    IMAGE_SIGN_OK = 0x228,          /* "OK!" */
    IMAGE_NG = 0x229,               /* "NG..." */
    IMAGE_LINE_FORM = 0x22a,
    IMAGE_LINE_NEXT = 0x22b,        /* to the first next form, straight */
    IMAGE_LINE_NEXT_DOWN = 0x22c,   /* to the other two */
    IMAGE_BALLOON = 0x22d,
    IMAGE_STAGE_IN_TRAINING = 0x22e,
    IMAGE_STAGE_ROOKIE = 0x22f,
    IMAGE_STAGE_CHAMPION = 0x230,
    IMAGE_STAGE_ULTIMATE = 0x232,
    IMAGE_STAGE_MEGA = 0x233,
    IMAGE_CURRENT_DIGIMON = 0x235,  /* "Current Digimon" */
    IMAGE_SELECTED_DIGIMON = 0x236, /* "Selected Digimon", twice */
    IMAGE_SELECTED_DIGIMON_2 = 0x238,
    IMAGE_VIEW_STATS = 0x23b,
    IMAGE_DIGIVOLVE = 0x23d,
    IMAGE_QUIT = 0x23e,
    IMAGE_DEGENERATE = 0x23f
};

/* pictures of Background_GetFiles */
enum {
    BACKGROUND_ROUTE = 0x82,
    BACKGROUND_WINDOWS = 0x84       /* the frames of the windows, see sWindowAreas */
};

/* texts of gSystemTexts and of Help_GetText */
enum {
    TEXT_ASK_DIGIVOLVE = 0x5e,      /* Digivolve <0> into <1>? */
    TEXT_ASK_DEGENERATE = 0x5f,     /* Degenerate <0> into <1>? */
    TEXT_ASK_REPLACE = 0x60,        /* empty, as the next three */
    TEXT_ASK_GIVE_UP = 0x61,
    TEXT_ASK_CONFIRM = 0x62,
    TEXT_ASK_CANCEL = 0x63,
    HELP_TEXT_ROUTE = 0x10          /* Check Digimon that can Digivolve or Degenerate */
};

enum {
    TRAIT_ROWS = 5,
    ROW_NEW_TRAIT = 4,
    TRAIT_ROW_COLORS = 0x37,        /* one colour for each row, so that the chosen one can shine */
    FADED_EXT_COLORS = 0x7fd        /* so many of the 0x800 extended colours fade */
};

/* ---- types ---- */

/* sixteen of the 18 bytes of DigimonData.name; the ROM copies them byte by byte */
typedef struct {
    u8 bytes[16];
} Name;

/* the choice of a menu */
typedef struct {
    u8 pad0[8];
    s16 row;
    u8 pada[4];
} Choice;

/* the files of one background, as in digimon_status.c */
typedef struct BgGraphics {
    void *paletteFile;
    void *charFile;
    void *screenFile;
    void *palette;
    void *chars;
    void *screen;
} BgGraphics;

/* a written text, as in menu_panels.c (0x02051330, 0x02052a0c, 0x020525b0, 0x02051bc4) */
typedef struct Text {
    s32 flags;                  /* 0x00: DRAW_ */
    u16 bg;
    u16 palette;
    u16 color;
    u16 tile;                   /* 0x0a */
    u16 font;                   /* 0x0c: FONT_ */
    u16 spacing;
    u16 fixedWidth;
    s16 width;                  /* 0x12: 0 = not in use */
    s16 height;
    s16 x;
    s16 y;
    u8 pad1a[2];
    void *buffer;               /* 0x1c: width * height * 0x20 bytes */
    void *map;                  /* 0x20: width * height * 2 bytes */
    s32 priorities;
} Text;                         /* 0x28 */

/* a bar for HP or MP, as in menu_panels.c (0x02052ec8, 0x02052f98, 0x020533b4) */
typedef struct Gauge {
    u8 kind;                    /* 0 HP, 1 MP */
    u8 bg;
    s16 tile;
    u8 palette;
    u8 backColor;
    u8 width;
    u8 pad7;
    s32 value;
    s32 value2;
    s32 max;
} Gauge;                        /* 0x14 */

/* name, level, HP and MP of one form */
typedef struct FormPanel {
    u8 window;                  /* 0x000: NO_WINDOW = none */
    u8 flags;                   /* 0x001: PANEL_ */
    s16 x;                      /* 0x002: tiles, in the window */
    s16 y;
    u8 pad6[2];
    DigimonData *digimon;       /* 0x008 */
    s32 hpLabelSprite;          /* 0x00c: IMAGE_HP_LABELS */
    u16 hpLabelPalette;         /* 0x010 */
    u8 pad12[2];
    s32 familyIcon;             /* 0x014: sprite */
    u16 iconPalette;            /* 0x018 */
    u16 gaugePalette;
    u16 priority;
    s16 bg;
    s16 tile;                   /* 0x020: first tile of its texts */
    u16 drawFlags;              /* 0x022: DRAW_SUB, also for the sprites */
    u16 tileCount;              /* 0x024: guess: never read, but the second panel begins that many tiles behind the first */
    u8 pad26[2];
    Text text[4];               /* 0x028: 0 is not used, 1 level and then name, 2 HP, 3 MP */
    Gauge hpGauge;              /* 0x0c8 */
    u8 paddc[0x90];
    Gauge mpGauge;              /* 0x16c */
    u8 pad180[0x90];
} FormPanel;                    /* 0x210 */

/* parameters of FormPanel_Open */
typedef struct FormPanelSetup {
    u8 window;
    u8 pad1;
    s16 x;
    s16 y;
    u8 pad6[2];
    DigimonData *digimon;       /* 0x08 */
    u16 hpLabelPalette;         /* 0x0c: as in FormPanel */
    u16 iconPalette;
    u16 gaugePalette;
    u16 priority;
    s16 bg;                     /* 0x14 */
    s16 tile;
    u16 flags;
} FormPanelSetup;

/* the five stats of one form */
typedef struct FormStats {
    u8 window;                  /* 0x00: NO_WINDOW = none */
    u8 flags;                   /* 0x01: PANEL_ */
    s16 x;                      /* 0x02: tiles, in the window */
    s16 y;
    u8 pad6[2];
    DigimonData *digimon;       /* 0x08 */
    u16 change[5];              /* 0x0c: CHANGE_, for the colours */
    u8 pad16[2];
    s32 labelSprite;            /* 0x18 */
    u16 labelPalette;
    u16 priority;
    s16 bg;                     /* 0x20 */
    s16 tile;
    u16 drawFlags;              /* 0x24: DRAW_SUB, also for the sprite */
    u16 tileCount;              /* 0x26: guess: never read; the same number as in FormPanel, which does not fit here */
    Text text[5];               /* 0x28 */
} FormStats;                    /* 0xf0 */

/* parameters of FormStats_Open */
typedef struct FormStatsSetup {
    u8 window;
    u8 pad1;
    s16 x;
    s16 y;
    u8 pad6[2];
    DigimonData *digimon;       /* 0x08 */
    u16 change[5];
    u16 labelPalette;           /* 0x16 */
    u16 priority;
    s16 bg;
    s16 tile;
    u16 flags;                  /* 0x1e */
} FormStatsSetup;

/* the pictures of the screen. Sprites and characters: numbers; a "next" array has NEXT_FORMS places for each stage */
typedef struct Tree {
    BgGraphics backgrounds[3];  /* 0x000: main, sub, BACKGROUND_LOWER_FRAME */
    u8 pad48[0x18];
    s32 formLine[5];            /* 0x060: line to the form from the one before; 0 is not used */
    s32 nextLine[15];           /* 0x074 */
    s32 formMark[5];            /* 0x0b0: ring on the ground under the form */
    s32 nextMark[15];           /* 0x0c4 */
    u8 pad100[8];
    s32 stagePicture[5];        /* 0x108: names of the stages at the upper edge */
    s16 stagesX;                /* 0x11c: they follow the tree to the side only */
    s16 stagesY;
    s32 balloon;                /* 0x120: over the selected form, with its name */
    s32 nameText;               /* 0x124: the name, from SpriteText_CreateMain; -1 = none */
    u16 nameState;              /* 0x128: see DigivolutionScreen_UpdateName */
    u8 pad12a[2];
    s32 buttonHints;            /* 0x12c */
    s32 menuButton;             /* 0x130: opens the menu, as X does */
    s32 subTitle;               /* 0x134: "Digimon", sub screen */
    s32 routeTitle;             /* 0x138: "Digivolution Route" */
    s32 currentTitle;           /* 0x13c: "Current Digimon" */
    s32 selectedTitle;          /* 0x140: "Selected Digimon", with the conditions */
    s32 selectedStatsTitle;     /* 0x144: the same words, with the stats before a digivolution */
    u8 pad148[8];
    s32 currentPicture;         /* 0x150: characters on the sub screen */
    s32 selectedPicture;        /* 0x154 */
    s32 okPicture;              /* 0x158: all conditions are met */
    s32 ngPicture;              /* 0x15c: they are not */
    s32 menu[4];                /* 0x160 */
    u8 pad170[0xc];
    s32 formIcon[5];            /* 0x17c: characters, NO_ICON = none */
    s32 nextIcon[15];           /* 0x190 */
    s32 nextOwner[5];           /* 0x1cc: the icon at which the next forms of this stage hang */
    s16 x;                      /* 0x1e0: how far the tree is scrolled, 0 or below */
    s16 y;
    s16 formX[5];               /* 0x1e4: places in the tree */
    s16 formY[5];
    s16 nextX[15];              /* 0x1f8 */
    s16 nextY[15];
    s32 form[5];                /* 0x234: species of the own line, SPECIES_NONE = none */
    s32 next[15];               /* 0x248: species of the next forms */
    FormPanel formPanels[2];    /* 0x284: PANEL_CURRENT, PANEL_SELECTED */
    FormStats statPanels[2];    /* 0x6a4 */
    Text conditionTexts[3];     /* 0x884 */
    DigimonData preview;        /* 0x8fc: the Digimon as it would be after the change */
} Tree;                         /* 0xa60 */

/* the tree's movement to the selected icon */
typedef struct Scroll {
    u16 state;                  /* 0 still, 1 start, 10 moving */
    u8 pad2[2];
    s32 icon;                   /* the one it moves to or has reached, -1 = none */
    s16 speedX;
    s16 speedY;
    s16 goalX;
    s16 goalY;
} Scroll;

typedef struct DigivolutionTask {
    u8 pad0[0x10];
    void (*onEnd)(void);        /* 0x10 */
    u8 pad14[8];
    Tree *tree;                 /* 0x1c */
    Scroll *scroll;             /* 0x20 */
    Choice *treeChoice;         /* 0x24 */
    Choice *menuChoice;         /* 0x28: MENU_ */
    DigimonData *digimon;       /* 0x2c */
    u16 newTrait;               /* 0x30: from Digimon_Digivolve and Digimon_Degenerate, for TraitReplace_Open */
    u8 pad32[2];
    s32 currentIcon;            /* 0x34: the Digimon's form in the tree */
    s32 selectedSpecies;        /* 0x38: of the selected icon */
    s32 selectedIcon;           /* 0x3c */
    s32 openedIcon;             /* 0x40: the icon whose next forms were unfolded last; nobody reads it */
    u16 state;                  /* 0x44 */
    u8 pad46[6];
    s32 treeCursor;             /* 0x4c: task ids or NO_TASK */
    s32 menuCursor;             /* 0x50 */
    u8 currentWindow;           /* 0x54: windows, NO_WINDOW = none; sub screen, left */
    u8 selectedWindow;          /* 0x55: sub screen, right */
    u8 titleWindow;             /* 0x56: sub screen, upper edge */
    u8 menuWindow;              /* 0x57: main screen */
    u8 unusedWindow;            /* 0x58: closed like the others, but never opened */
    u8 forward;                 /* 0x59: the conditions shown are those of a digivolution; nobody reads it */
    u8 pad5a[2];
    s32 subPaletteCycle;        /* 0x5c: -1 = none */
    s32 mainPaletteCycle;       /* 0x60 */
} DigivolutionTask;

/* the pictures of the trait screen */
typedef struct ReplaceGraphics {
    BgGraphics backgrounds[2];  /* 0x00: BACKGROUND_PATTERN for both screens, BACKGROUND_LOWER_FRAME */
    s32 buttonHints;            /* 0x30 */
    s32 subTitle;               /* 0x34: "Digimon", sub screen */
    s32 traitsTitle;            /* 0x38: "Traits" */
    Text newTraitText;          /* 0x3c: handed over for the name of the new trait, but nothing fills it */
} ReplaceGraphics;              /* 0x64 */

typedef struct ReplaceTask {
    u8 pad0[0x10];
    void (*onEnd)(void);        /* 0x10 */
    u8 pad14[8];
    ReplaceGraphics *graphics;  /* 0x1c */
    Choice *choice;             /* 0x20: row 0 to 3 the Digimon's traits, ROW_NEW_TRAIT */
    DigimonData *digimon;       /* 0x24 */
    u16 newTrait;               /* 0x28 */
    u16 state;                  /* 0x2a */
    u8 titleWindow;             /* 0x2c: windows, NO_WINDOW = none; sub screen */
    u8 statusWindow;            /* 0x2d: sub screen: the Digimon */
    u8 unusedWindow;            /* 0x2e: never opened */
    u8 traitWindow;             /* 0x2f: main screen: the chosen trait */
    u8 traitListWindow;         /* 0x30 */
    u8 newTraitWindow;          /* 0x31 */
    u8 pad32[2];
    s32 cursor;                 /* 0x34: task id or NO_TASK */
    s32 subPaletteCycle;        /* 0x38 */
    s32 mainPaletteCycle;       /* 0x3c */
    u8 unusedByte;              /* 0x40: set to 0 once, nobody reads it */
} ReplaceTask;

/* the task of a cursor, as in cursor_dialogs.c; from 0x50 on it is free for the menu */
typedef struct {
    u8 pad0[0x50];
    u8 step;                    /* 0x50: 0 until the first call, then 1 */
} CursorTask;

/* a place of the cursor */
typedef struct CursorSpot {
    u8 pad0[2];
    u16 id;                     /* number of the character */
} CursorSpot;

/* One view for two records: a sprite (Sprite_GetMain, Sprite_GetSub; 0x58 bytes, sprites.c) and a map character
 * (Character_GetMain, Character_GetSub; characters.c) */
typedef struct Sprite {
    u8 pad0[2];
    s16 x;                      /* 0x02 */
    u8 pad4[2];
    s16 y;                      /* 0x06 */
    u8 pad8[0x14];
    u8 priority;                /* 0x1c: sprite */
    u8 order;                   /* 0x1d: sprite */
    u16 kind;                   /* 0x1e: character: number of its graphics */
    u8 pad20[0x64];
    s16 characterPriority;      /* 0x84: character */
    s16 characterOrder;         /* 0x86 */
} Sprite;

typedef struct {
    u8 pad0[0xe];
    s16 x;                      /* tiles */
    s16 y;
    s16 width;
    s16 height;
} Window;

/* ---- variables ---- */

/* 0x022A4784 the state of both screens */
struct DigivolutionState {
    s8 windowGraphics[2];       /* 0x00: slots of BACKGROUND_WINDOWS, sub and main screen; -1 = none */
    DigivolutionTask *task;     /* 0x04: 0 = closed */
    ReplaceTask *replaceTask;   /* 0x08: 0 = closed */
} gDigivolution;

/* ---- the functions of this file ---- */

void DigivolutionScreen_Reopen(void);
void DigivolutionScreen_Free(DigivolutionTask *task);
void DigivolutionScreen_FreeMain(DigivolutionTask *task);
void DigivolutionScreen_OnEnd(void);
void DigivolutionScreen_LoadBackgrounds(DigivolutionTask *task);
void DigivolutionScreen_FreeBackgrounds(DigivolutionTask *task);
void DigivolutionScreen_FreeMainBackgrounds(DigivolutionTask *task);
void DigivolutionScreen_LoadFonts(void);
void DigivolutionScreen_ReleaseFonts(void);
void DigivolutionScreen_ClearVideo(void);
void DigivolutionScreen_ClearVideoMain(void);
void DigivolutionScreen_ShowBackgrounds(DigivolutionTask *task);
void DigivolutionScreen_Task(void);
void DigivolutionScreen_RequestName(DigivolutionTask *task);
void DigivolutionScreen_DeleteName(DigivolutionTask *task);
void DigivolutionScreen_UpdateName(DigivolutionTask *task);
s32 DigivolutionScreen_GetSelectedKind(DigivolutionTask *task);
void DigivolutionScreen_ScrollTree(DigivolutionTask *task);
u8 DigivolutionScreen_IsNextForm(DigivolutionTask *task);
u8 DigivolutionScreen_IsPreviousForm(DigivolutionTask *task);
s32 DigivolutionScreen_MeetsDigivolveConditions(DigivolutionTask *task);
s32 DigivolutionScreen_MeetsDigivolveCondition(DigivolutionTask *task, s16 number);
s32 DigivolutionScreen_MeetsDegenerateConditions(DigivolutionTask *task);
s32 DigivolutionScreen_MeetsDegenerateCondition(DigivolutionTask *task, s16 number);
u8 DigivolutionScreen_CanDegenerate(DigivolutionTask *task);
void DigivolutionScreen_OpenFormPanels(DigivolutionTask *task);
void DigivolutionScreen_ShowSelectedForm(DigivolutionTask *task);
void DigivolutionScreen_PlaceSubSprites(DigivolutionTask *task);
void DigivolutionScreen_OpenStatPanels(DigivolutionTask *task, s32 back);
void DigivolutionScreen_DrawConditions(DigivolutionTask *task);
u16 *DigivolutionScreen_GetConditionText(DigivolutionTask *task, s32 n);
void DigivolutionScreen_ClearConditions(DigivolutionTask *task);
void DigivolutionScreen_ShowHelp(void);
void FormPanel_Open(s32 index, FormPanelSetup *setup);
void FormPanel_SetDigimon(s16 index, DigimonData *digimon);
void FormPanel_UpdateAll(void);
void FormStats_Open(s32 index, FormStatsSetup *setup);
void FormStats_Close(s16 index);
void FormStats_DeleteSprites(s16 index);
void FormStats_UpdateAll(void);
void DigivolutionScreen_ResetWindowGraphics(void);
void DigivolutionScreen_LoadWindowGraphicMain(s8 slot, s8 palette);
void DigivolutionScreen_LoadWindowGraphicSub(s8 slot, s8 palette);
void DigivolutionScreen_ReleaseWindowGraphicMain(void);
void DigivolutionScreen_ReleaseWindowGraphicSub(void);
s32 DigivolutionScreen_OpenWindow(s32 area, u32 flags, s32 x, s32 y);
void FormStats_StartColor(s32 change);
void FormStats_EndColor(s32 change);
void TraitReplace_Open(DigimonData *digimon, u16 newTrait);
void TraitReplace_OnEnd(void);
void TraitReplace_Free(ReplaceTask *task);
u8 TraitReplace_IsClosed(void);
void TraitReplace_Task(void);
void TraitReplace_LoadBackgrounds(ReplaceTask *task);
void TraitReplace_FreeBackgrounds(ReplaceTask *task);
void TraitReplace_LoadFonts(void);
void TraitReplace_ReleaseFonts(void);
void TraitReplace_ShowBackgrounds(ReplaceTask *task);
void TraitReplace_ClearVideo(void);
void TraitReplace_OpenPanels(ReplaceTask *task);
void TraitReplace_ClosePanels(ReplaceTask *task);
void TraitReplace_StartCursor(ReplaceTask *task);
void TraitReplace_EndCursor(ReplaceTask *task);
void TraitReplace_ClearPanels(ReplaceTask *task);
void TraitReplace_RefillPanels(ReplaceTask *task);
void TraitReplace_OnCursor(s32 result, s32 place, CursorTask *cursor);
void TraitReplace_AskReplace(void);
void TraitReplace_AskGiveUp(ReplaceTask *task);
void TraitReplace_AskConfirm(ReplaceTask *task);
void TraitReplace_AskCancel(ReplaceTask *task);
void TraitReplace_WaitAnswer(ReplaceTask *task, u16 yes, u16 no);
void TraitReplace_DrawTraitName(Text *text, s16 trait, u8 window, s32 x, s16 y, u16 tile, s32 font, u16 flags);

void DigivolutionScreen_StartTreeCursor(DigivolutionTask *task);
void DigivolutionScreen_EndTreeCursor(DigivolutionTask *task);
void DigivolutionScreen_PauseTreeCursor(DigivolutionTask *task);
void DigivolutionScreen_ResumeTreeCursor(DigivolutionTask *task);
u8 DigivolutionScreen_CanShowNextForms(DigivolutionTask *task);
void DigivolutionScreen_OnTreeCursor(s32 result, s32 place, CursorTask *cursor);
void DigivolutionScreen_CreateMenu(DigivolutionTask *task);
void DigivolutionScreen_DeleteMenu(DigivolutionTask *task);
void DigivolutionScreen_PlaceMenu(DigivolutionTask *task);
void DigivolutionScreen_StartMenuCursor(DigivolutionTask *task);
void DigivolutionScreen_EndMenuCursor(DigivolutionTask *task);
void DigivolutionScreen_OnMenuCursor(s32 result, s32 place, CursorTask *cursor);
void DigivolutionScreen_AskDigivolve(DigivolutionTask *task);
void DigivolutionScreen_WaitDigivolveAnswer(DigivolutionTask *task);
void DigivolutionScreen_AskDegenerate(DigivolutionTask *task);
void DigivolutionScreen_WaitDegenerateAnswer(DigivolutionTask *task);
void DigivolutionScreen_GetNextForms(s32 *dst, s32 species);
void DigivolutionScreen_LoadLine(DigivolutionTask *task);
void DigivolutionScreen_LoadNextForms(DigivolutionTask *task);
void DigivolutionScreen_UpdateNextForms(DigivolutionTask *task);
EvoLine *DigivolutionScreen_GetLine(DigivolutionTask *task);
void DigivolutionScreen_CreateFormLines(DigivolutionTask *task);
void DigivolutionScreen_CreateNextLines(DigivolutionTask *task);
void DigivolutionScreen_CreateFormMarks(DigivolutionTask *task);
void DigivolutionScreen_CreateNextMarks(DigivolutionTask *task);
void DigivolutionScreen_CreateForms(DigivolutionTask *task, s32 keep);
void DigivolutionScreen_CreateNextFormIcons(DigivolutionTask *task);
void DigivolutionScreen_RemoveNextForms(DigivolutionTask *task);
void DigivolutionScreen_RemoveNextFormsAfter(DigivolutionTask *task, s32 species);
void DigivolutionScreen_PlaceTree(DigivolutionTask *task);

/* ---- tables ---- */

/* The compiler sorts the tables by size, and the order of definition below gives the ROM's order for those of 20 bytes */
typedef struct {
    u16 row[4];
} MenuPictures;

typedef struct {
    s16 pos[6];             /* x, y (pixels) of each of the three next forms, seen from the form they hang at */
} NextFormOffsets;

typedef struct {
    s16 pos[10];            /* x, y (pixels) of the name of each stage */
} StagePictureOffsets;

typedef struct {
    s16 pos[10];            /* x, y (pixels) of the form of each stage, in the tree */
} FormOffsets;

/* 0x022A43DC the pictures of the menu's rows: MENU_ */
static const MenuPictures sMenuPictures = {{IMAGE_VIEW_STATS, IMAGE_DIGIVOLVE, IMAGE_DEGENERATE, IMAGE_QUIT}};

/* 0x022A43E4 the names of the stages, for STAGE_ */
static const u16 sStagePictures[5] = {
    IMAGE_STAGE_IN_TRAINING, IMAGE_STAGE_ROOKIE, IMAGE_STAGE_CHAMPION, IMAGE_STAGE_ULTIMATE, IMAGE_STAGE_MEGA
};

/* 0x022A43EE */
static const NextFormOffsets sNextFormOffsets = {{80, 0, 104, 48, 128, 96}};

/* 0x022A440E a second copy of sStagePictureOffsets; nothing in the ROM uses it */
static const StagePictureOffsets sStagePictureOffsetsCopy = {{16, 4, 96, 4, 176, 4, 256, 4, 336, 4}};

/* 0x022A4422 */
static const FormOffsets sFormOffsets = {{48, 48, 128, 48, 208, 48, 288, 48, 368, 48}};

/* 0x022A43FA */
static const StagePictureOffsets sStagePictureOffsets = {{16, 4, 96, 4, 176, 4, 256, 4, 336, 4}};

/* 0x022A4436 x, y, width, height (tiles) of the three AREA_ in the picture BACKGROUND_WINDOWS, for
 * DigivolutionScreen_OpenWindow */
static const s16 sWindowAreas[12] = {
    0, 24, 32, 7,
    0, 8, 10, 14,
    32, 0, 15, 21,
};

/* 0x022A444E x, y, width, height (pixels) of the TRAIT_ROWS of TraitReplace_, for the cursor */
static const s16 sReplaceRowAreas[20] = {
    144, 40, 120, 16,
    144, 56, 120, 16,
    144, 72, 120, 16,
    144, 88, 120, 16,
    144, 120, 120, 16,
};

/* ---- functions ---- */

/* 0x02288AF4 Opens the screen for a Digimon; the caller waits for DigivolutionScreen_IsClosed */
void DigivolutionScreen_Open(DigimonData *digimon)
{
    DigivolutionTask *task;
    u8 *block;
    u32 peak;
    s32 i;

    Overlay_Load(OVERLAY_OV01);
    DebugText_StopAndClear();
    DebugText_Stop();
    DigivolutionScreen_ResetWindowGraphics();
    Screen_SetMode(7);
    Character_StartSizedMain(384);
    Character_StartSizedSub(384);
    task = Task_Create(DigivolutionScreen_Task, 0x11e);
    gDigivolution.task = task;
    task->onEnd = DigivolutionScreen_OnEnd;
    task->digimon = digimon;
    task->state = ROUTE_SET_UP;
    task->selectedSpecies = digimon->species;
    task->selectedIcon = NO_ICON;
    task->openedIcon = NO_ICON;
    task->forward = 0;
    task->subPaletteCycle = -1;
    task->mainPaletteCycle = -1;
    block = NNS_FndAllocFromExpHeapEx(gHeap, sizeof(Tree), 4);
    if (block != 0) {
        Heap_CountAlloc();
    }
    if (Overlay_IsMapLoaded() != 0) {
        peak = Heap_GetUsedSize();
        if (peak <= gHeapPeak) {
            peak = gHeapPeak;
        }
        gHeapPeak = peak;
    }
    task->tree = (Tree *)block;
    memset(block, 0, sizeof(Tree));
    for (i = 0; i < STAGES; i++) {
        task->tree->formIcon[i] = NO_ICON;
    }
    for (i = 0; i < STAGES * NEXT_FORMS; i++) {
        task->tree->nextIcon[i] = NO_ICON;
    }
    for (i = 0; i < STAGES; i++) {
        task->tree->nextOwner[i] = NO_ICON;
    }
    task->tree->nameText = -1;
    task->tree->nameState = 0;
    block = NNS_FndAllocFromExpHeapEx(gHeap, sizeof(Scroll), 4);
    if (block != 0) {
        Heap_CountAlloc();
    }
    if (Overlay_IsMapLoaded() != 0) {
        peak = Heap_GetUsedSize();
        if (peak <= gHeapPeak) {
            peak = gHeapPeak;
        }
        gHeapPeak = peak;
    }
    task->scroll = (Scroll *)block;
    __builtin__clear(block, sizeof(Scroll));
    task->scroll->icon = -1;
    block = NNS_FndAllocFromExpHeapEx(gHeap, sizeof(Choice), 4);
    if (block != 0) {
        Heap_CountAlloc();
    }
    if (Overlay_IsMapLoaded() != 0) {
        peak = Heap_GetUsedSize();
        if (peak <= gHeapPeak) {
            peak = gHeapPeak;
        }
        gHeapPeak = peak;
    }
    task->treeChoice = (Choice *)block;
    __builtin__clear(block, sizeof(Choice));

    block = NNS_FndAllocFromExpHeapEx(gHeap, sizeof(Choice), 4);
    if (block != 0) {
        Heap_CountAlloc();
    }
    if (Overlay_IsMapLoaded() != 0) {
        peak = Heap_GetUsedSize();
        if (peak <= gHeapPeak) {
            peak = gHeapPeak;
        }
        gHeapPeak = peak;
    }
    task->menuChoice = (Choice *)block;
    __builtin__clear(block, sizeof(Choice));

    task->treeCursor = NO_TASK;
    task->menuCursor = NO_TASK;
    task->currentWindow = NO_WINDOW;
    task->selectedWindow = NO_WINDOW;
    task->titleWindow = NO_WINDOW;
    task->menuWindow = NO_WINDOW;
    task->unusedWindow = NO_WINDOW;
    DigivolutionScreen_LoadBackgrounds(task);
    DigivolutionScreen_LoadFonts();
}

/* 0x02288E2C Opens it again for the same task and Digimon, after View Stats, a digivolution or the new name */
void DigivolutionScreen_Reopen(void)
{
    DigivolutionTask *task;
    u8 *block;
    u32 peak;
    s32 i;

    DigivolutionScreen_ResetWindowGraphics();
    DebugText_StopAndClear();
    DebugText_Stop();
    Screen_SetMode(7);
    Character_StartSizedMain(384);
    Character_StartSizedSub(384);
    task = gDigivolution.task;
    task->onEnd = DigivolutionScreen_OnEnd;
    task->state = ROUTE_SET_UP;
    task->selectedSpecies = task->digimon->species;
    task->selectedIcon = NO_ICON;
    task->openedIcon = NO_ICON;
    block = NNS_FndAllocFromExpHeapEx(gHeap, sizeof(Tree), 4);
    if (block != 0) {
        Heap_CountAlloc();
    }
    if (Overlay_IsMapLoaded() != 0) {
        peak = Heap_GetUsedSize();
        if (peak <= gHeapPeak) {
            peak = gHeapPeak;
        }
        gHeapPeak = peak;
    }
    task->tree = (Tree *)block;
    memset(block, 0, sizeof(Tree));
    for (i = 0; i < STAGES; i++) {
        task->tree->formIcon[i] = NO_ICON;
    }
    for (i = 0; i < STAGES * NEXT_FORMS; i++) {
        task->tree->nextIcon[i] = NO_ICON;
    }
    for (i = 0; i < STAGES; i++) {
        task->tree->nextOwner[i] = NO_ICON;
    }
    task->tree->nameText = -1;
    task->tree->nameState = 0;
    block = NNS_FndAllocFromExpHeapEx(gHeap, sizeof(Scroll), 4);
    if (block != 0) {
        Heap_CountAlloc();
    }
    if (Overlay_IsMapLoaded() != 0) {
        peak = Heap_GetUsedSize();
        if (peak <= gHeapPeak) {
            peak = gHeapPeak;
        }
        gHeapPeak = peak;
    }
    task->scroll = (Scroll *)block;
    __builtin__clear(block, sizeof(Scroll));
    task->scroll->icon = -1;
    block = NNS_FndAllocFromExpHeapEx(gHeap, sizeof(Choice), 4);
    if (block != 0) {
        Heap_CountAlloc();
    }
    if (Overlay_IsMapLoaded() != 0) {
        peak = Heap_GetUsedSize();
        if (peak <= gHeapPeak) {
            peak = gHeapPeak;
        }
        gHeapPeak = peak;
    }
    task->treeChoice = (Choice *)block;
    __builtin__clear(block, sizeof(Choice));

    block = NNS_FndAllocFromExpHeapEx(gHeap, sizeof(Choice), 4);
    if (block != 0) {
        Heap_CountAlloc();
    }
    if (Overlay_IsMapLoaded() != 0) {
        peak = Heap_GetUsedSize();
        if (peak <= gHeapPeak) {
            peak = gHeapPeak;
        }
        gHeapPeak = peak;
    }
    task->menuChoice = (Choice *)block;
    __builtin__clear(block, sizeof(Choice));

    task->treeCursor = NO_TASK;
    task->menuCursor = NO_TASK;
    task->currentWindow = NO_WINDOW;
    task->selectedWindow = NO_WINDOW;
    task->titleWindow = NO_WINDOW;
    task->menuWindow = NO_WINDOW;
    task->unusedWindow = NO_WINDOW;
    DigivolutionScreen_LoadBackgrounds(task);
    DigivolutionScreen_LoadFonts();
}

/* frees the memory of a field of the task */
#define FREE_FIELD(field) do { \
    memory = task->field; \
    if (memory != 0) { \
        Heap_CountFree(); \
    } \
    NNS_FndFreeToExpHeap(gHeap, memory); \
} while (0)

/* 0x02289130 Closes everything that the screen has open; the task itself stays */
void DigivolutionScreen_Free(DigivolutionTask *task)
{
    void *memory;

    MenuButtons_End();
    DigivolutionScreen_ClearConditions(task);
    DigivolutionScreen_DeleteName(task);
    Sprite_DeleteAllMain();
    Sprite_DeleteAllSub();
    Character_RemoveAllMain();
    Character_RemoveAllSub();
    Character_StopMain();
    Character_StopSub();
    DigivolutionScreen_FreeBackgrounds(task);
    DigivolutionScreen_ReleaseFonts();
    if (task->treeCursor != NO_TASK) {
        Cursor_End(task->treeCursor);
        task->treeCursor = NO_TASK;
    }
    if (task->menuCursor != NO_TASK) {
        Cursor_End(task->menuCursor);
        task->menuCursor = NO_TASK;
    }
    if (task->currentWindow != NO_WINDOW) {
        Window_Close(task->currentWindow);
        task->currentWindow = NO_WINDOW;
    }
    if (task->selectedWindow != NO_WINDOW) {
        Window_Close(task->selectedWindow);
        task->selectedWindow = NO_WINDOW;
    }
    if (task->titleWindow != NO_WINDOW) {
        Window_Close(task->titleWindow);
        task->titleWindow = NO_WINDOW;
    }
    if (task->menuWindow != NO_WINDOW) {
        Window_Close(task->menuWindow);
        task->menuWindow = NO_WINDOW;
    }
    if (task->unusedWindow != NO_WINDOW) {
        Window_Close(task->unusedWindow);
        task->unusedWindow = NO_WINDOW;
    }
    FREE_FIELD(tree);
    FREE_FIELD(scroll);
    FREE_FIELD(treeChoice);
    FREE_FIELD(menuChoice);
    DigivolutionScreen_ClearVideo();
    TextFile_Close();
}

/* 0x022892B0 Frees the main screen for the scene of the digivolution; the sub screen stays */
void DigivolutionScreen_FreeMain(DigivolutionTask *task)
{
    MenuButtons_End();
    Sprite_DeleteAllMain();
    Character_RemoveAllMain();
    DigivolutionScreen_FreeMainBackgrounds(task);
    if (task->treeCursor != NO_TASK) {
        Cursor_End(task->treeCursor);
        task->treeCursor = NO_TASK;
    }
    if (task->menuCursor != NO_TASK) {
        Cursor_End(task->menuCursor);
        task->menuCursor = NO_TASK;
    }
    if (task->menuWindow != NO_WINDOW) {
        Window_Close(task->menuWindow);
        task->menuWindow = NO_WINDOW;
    }
    if (task->unusedWindow != NO_WINDOW) {
        Window_Close(task->unusedWindow);
        task->unusedWindow = NO_WINDOW;
    }
    DigivolutionScreen_ClearVideoMain();
    TextFile_Close();
}

/* 0x02289340 1 when the screen is closed */
u8 DigivolutionScreen_IsClosed(void)
{
    return gDigivolution.task == 0;
}

/* 0x02289360 onEnd of the task; does nothing */
void DigivolutionScreen_OnEnd(void)
{
}

/* 0x02289364 Loads the pictures of the backgrounds and the frames of the windows for both screens */
void DigivolutionScreen_LoadBackgrounds(DigivolutionTask *task)
{
    char *const *names;

    names = Background_GetFiles(BACKGROUND_ROUTE);
    task->tree->backgrounds[0].paletteFile = File_LoadPalette(&task->tree->backgrounds[0].palette, names[0]);
    task->tree->backgrounds[0].charFile = File_LoadChars(&task->tree->backgrounds[0].chars, names[1]);
    task->tree->backgrounds[0].screenFile = File_LoadScreen(&task->tree->backgrounds[0].screen, names[2]);
    task->tree->backgrounds[1].paletteFile = File_LoadPalette(&task->tree->backgrounds[1].palette, names[0]);
    task->tree->backgrounds[1].charFile = File_LoadChars(&task->tree->backgrounds[1].chars, names[1]);
    task->tree->backgrounds[1].screenFile = File_LoadScreen(&task->tree->backgrounds[1].screen, names[2]);
    names = Background_GetFiles(BACKGROUND_LOWER_FRAME);
    task->tree->backgrounds[2].paletteFile = File_LoadPalette(&task->tree->backgrounds[2].palette, names[0]);
    task->tree->backgrounds[2].charFile = File_LoadChars(&task->tree->backgrounds[2].chars, names[1]);
    task->tree->backgrounds[2].screenFile = File_LoadScreen(&task->tree->backgrounds[2].screen, names[2]);
    Window_SetLayersSub(0, 1);
    Window_SetLayersMain(0, 1);
    DigivolutionScreen_LoadWindowGraphicSub(1, 2);
    DigivolutionScreen_LoadWindowGraphicMain(0, 2);
}

/* frees a loaded file; the second test is needed for the same bytes */
#define FREE(field) do { \
    void *file = (field); \
    if (file != 0) { \
        if (file != 0) { \
            Heap_CountFree(); \
        } \
        NNS_FndFreeToExpHeap(gHeap, file); \
        (field) = 0; \
    } \
} while (0)

/* 0x02289490 Frees what DigivolutionScreen_LoadBackgrounds loaded and shows the screens the usual way round again */
void DigivolutionScreen_FreeBackgrounds(DigivolutionTask *task)
{
    if (task->subPaletteCycle != -1) {
        PaletteCycle_StopSub(task->subPaletteCycle);
    }
    if (task->mainPaletteCycle != -1) {
        PaletteCycle_StopMain(task->mainPaletteCycle);
    }
    task->subPaletteCycle = -1;
    task->mainPaletteCycle = -1;
    FREE(task->tree->backgrounds[0].paletteFile);
    FREE(task->tree->backgrounds[0].charFile);
    FREE(task->tree->backgrounds[0].screenFile);
    FREE(task->tree->backgrounds[1].paletteFile);
    FREE(task->tree->backgrounds[1].charFile);
    FREE(task->tree->backgrounds[1].screenFile);
    FREE(task->tree->backgrounds[2].paletteFile);
    FREE(task->tree->backgrounds[2].charFile);
    FREE(task->tree->backgrounds[2].screenFile);
    DigivolutionScreen_ReleaseWindowGraphicSub();
    DigivolutionScreen_ReleaseWindowGraphicMain();
    reg_GX_POWCNT |= POWCNT_MAIN_ON_TOP;
}

/* 0x022896C4 The same for the main screen only */
void DigivolutionScreen_FreeMainBackgrounds(DigivolutionTask *task)
{
    if (task->mainPaletteCycle != -1) {
        PaletteCycle_StopMain(task->mainPaletteCycle);
    }
    task->mainPaletteCycle = -1;
    FREE(task->tree->backgrounds[0].paletteFile);
    FREE(task->tree->backgrounds[0].charFile);
    FREE(task->tree->backgrounds[0].screenFile);
    FREE(task->tree->backgrounds[2].paletteFile);
    FREE(task->tree->backgrounds[2].charFile);
    FREE(task->tree->backgrounds[2].screenFile);
    DigivolutionScreen_ReleaseWindowGraphicMain();
}

/* 0x0228982C */
void DigivolutionScreen_LoadFonts(void)
{
    Font_LoadMain(FONT_DG, 2, 15);
    Font_LoadMain(FONT_00, 3, 15);
    Font_LoadMain(FONT_DG, 9, 24);
    Font_LoadMain(FONT_B01, 10, 25);
    Font_LoadSub(FONT_DG, 4, 15);
    Font_LoadSub(FONT_00, 5, 15);
    Font_LoadSub(FONT_S2, 6, 15);
    Font_LoadSub(FONT_N, 7, 15);
    Font_LoadSub(FONT_S, 8, 15);
}

/* 0x022898C4 */
void DigivolutionScreen_ReleaseFonts(void)
{
    Font_ReleaseMain(FONT_00);
    Font_ReleaseMain(FONT_DG);
    Font_ReleaseMain(FONT_B01);
    Font_ReleaseSub(FONT_DG);
    Font_ReleaseSub(FONT_S2);
    Font_ReleaseSub(FONT_00);
    Font_ReleaseSub(FONT_N);
    Font_ReleaseSub(FONT_S);
}

/* 0x0228990C Clears the video memory of both screens, gives its banks back and switches the blending off */
void DigivolutionScreen_ClearVideo(void)
{
    MIi_CpuClearFast(0, (void *)HW_BG_VRAM, HW_BG_VRAM_SIZE);
    MIi_CpuClearFast(0, (void *)HW_OBJ_VRAM, HW_OBJ_VRAM_SIZE);
    MIi_CpuClearFast(0, (void *)HW_OAM, HW_OAM_SIZE);
    GX_ResetBankForBG();
    GX_ResetBankForOBJ();
    GX_ResetBankForBGExtPltt();
    GX_ResetBankForOBJExtPltt();
    MIi_CpuClearFast(0, (void *)HW_DB_BG_VRAM, HW_DB_BG_VRAM_SIZE);
    MIi_CpuClearFast(0, (void *)HW_DB_OBJ_VRAM, HW_DB_OBJ_VRAM_SIZE);
    MIi_CpuClearFast(0, (void *)HW_DB_OAM, HW_OAM_SIZE);
    GX_ResetBankForSubBG();
    GX_ResetBankForSubOBJ();
    GX_ResetBankForSubBGExtPltt();
    GX_ResetBankForSubOBJExtPltt();
    reg_G2_BLDCNT = 0;
    reg_G2S_DB_BLDCNT = 0;
}

/* 0x022899B0 The same for the main screen */
void DigivolutionScreen_ClearVideoMain(void)
{
    MIi_CpuClearFast(0, (void *)HW_BG_VRAM, HW_BG_VRAM_SIZE);
    MIi_CpuClearFast(0, (void *)HW_OBJ_VRAM, HW_OBJ_VRAM_SIZE);
    MIi_CpuClearFast(0, (void *)HW_OAM, HW_OAM_SIZE);
    GX_ResetBankForBG();
    GX_ResetBankForOBJ();
    GX_ResetBankForBGExtPltt();
    GX_ResetBankForOBJExtPltt();
    reg_G2_BLDCNT = 0;
}

/* 0x02289A08 Puts the backgrounds on the screens and lets their colours move */
void DigivolutionScreen_ShowBackgrounds(DigivolutionTask *task)
{
    Background_ShowPartMain(task->tree, 3, 0, 0, 0, 0, 0, 32, 32, 32, 32);
    task->mainPaletteCycle = PaletteCycle_StartMain(6, 10, 4, 1, PALETTE_ENDLESS);
    Background_ShowPartSub(task->tree, 3, 0, 0, 0, 0, 0, 32, 32, 32, 32);
    task->subPaletteCycle = PaletteCycle_StartSub(6, 10, 4, 1, PALETTE_ENDLESS);
    Background_ShowPartAtTileMain(&task->tree->backgrounds[2], 0, 5, 0, 0, 0, 0, 32, 32, 32, 32, 0x380);
    Background_SetScrollMain(0, 0, 0);
    Background_SetScrollMain(1, 0, 0);
    Background_SetScrollMain(2, 0, 0);
    Background_SetScrollMain(3, 0, 0);
    Background_SetScrollSub(0, 0, 0);
    Background_SetScrollSub(1, 0, 0);
    Background_SetScrollSub(2, 0, 0);
    Background_SetScrollSub(3, 0, 0);
}

/* 0x02289B88 The task: one step of its state in each frame, see ROUTE_SET_UP and following. After a digivolution or
 * degeneration the Digimon's equipment goes back into the bag, the new species counts as owned, and the player may give a new
 * name. The states that end with return are those without pictures of this screen */
void DigivolutionScreen_Task(void)
{
    DigivolutionTask *task;
    WindowSlideSetup move;
    WindowShrinkSetup close;
    s32 i;
    s32 currentDone;
    s32 selectedDone;
    s32 titleDone;
    Window *title;
    Sprite *word;

    task = Task_GetCurrent();
    switch (task->state) {
    case ROUTE_SET_UP:
        DigivolutionScreen_ShowBackgrounds(task);
        task->titleWindow = DigivolutionScreen_OpenWindow(AREA_TITLE, WINDOW_SUB, 0, 0);
        task->currentWindow = DigivolutionScreen_OpenWindow(AREA_FORM, WINDOW_SUB, 1, 8);
        task->selectedWindow = DigivolutionScreen_OpenWindow(AREA_FORM, WINDOW_SUB, 16, 8);
        task->tree->subTitle = Sprite_CreateSub(IMAGE_TITLE_DIGIMON, 0, 0, 15, 0);
        task->tree->balloon = Sprite_CreateMain(IMAGE_BALLOON, 0, 0, 13, 0);
        Sprite_AddFlagsMain(task->tree->balloon, SPRITE_HIDDEN);
        Sprite_SetPriorityMain(task->tree->balloon, 1);
        task->tree->buttonHints = Sprite_CreateMain(IMAGE_BUTTON_HINTS, 16, 168, 15, 0);
        Sprite_SetAnimMain(task->tree->buttonHints, 1, ANIM_FOREVER);
        task->tree->menuButton = Sprite_CreateMain(IMAGE_MENU_BUTTON, 20, 136, 15, 0);
        Sprite_SetPriorityMain(task->tree->menuButton, 1);
        task->tree->routeTitle = Sprite_CreateMain(IMAGE_TITLE_ROUTE, 164, 176, 14, 0);
        for (i = 0; i < STAGES; i++) {
            task->tree->stagePicture[i] = Sprite_CreateMain(sStagePictures[i], 0, 0, 12, 0);
            Sprite_AddFlagsMain(task->tree->stagePicture[i], SPRITE_HIDDEN);
            Sprite_SetPriorityMain(task->tree->stagePicture[i], 3);
        }
        DigivolutionScreen_LoadLine(task);
        DigivolutionScreen_LoadNextForms(task);
        DigivolutionScreen_CreateFormLines(task);
        DigivolutionScreen_CreateNextLines(task);
        DigivolutionScreen_CreateFormMarks(task);
        DigivolutionScreen_CreateNextMarks(task);
        DigivolutionScreen_CreateForms(task, 0);
        DigivolutionScreen_CreateNextFormIcons(task);
        DigivolutionScreen_OpenFormPanels(task);
        DigivolutionScreen_DrawConditions(task);
        DigivolutionScreen_RequestName(task);
        Palette_FadeInMain(COLORS_BG, PALETTE_COLORS, 0, 0, 4);
        Palette_FadeInMain(COLORS_OBJ, PALETTE_COLORS, 0, 0, 4);
        Palette_FadeInSub(COLORS_BG, PALETTE_COLORS, 0, 0, 4);
        Palette_FadeInSub(COLORS_OBJ, PALETTE_COLORS, 0, 0, 4);
        task->state++;
        break;
    case ROUTE_FADE_IN_WAIT:
        if (Palette_IsFadingMain(PALETTE_EFFECT_ALL) == 1) {
            break;
        }
        DigivolutionScreen_StartTreeCursor(task);
        DigivolutionScreen_ShowHelp();
        MenuButtons_Start(&task->state, ROUTE_LEAVE, KEY_B, 0, 0);
        task->state = ROUTE_TREE;
        break;
    case ROUTE_UNUSED_2:
    case ROUTE_TREE:
    case ROUTE_MENU:
        break;
    case NEXT_FORMS_SHOW:
        DigivolutionScreen_UpdateNextForms(task);
        DigivolutionScreen_EndTreeCursor(task);
        DigivolutionScreen_CreateNextFormIcons(task);
        task->state++;
        break;
    case NEXT_FORMS_DONE:
        DigivolutionScreen_StartTreeCursor(task);
        task->state = ROUTE_TREE;
        break;
    case MENU_OPEN:
        Sound_PlayEffect(SOUND_CONFIRM);
        DigivolutionScreen_ShowHelp();
        DigivolutionScreen_PauseTreeCursor(task);
        task->menuWindow = DigivolutionScreen_OpenWindow(AREA_MENU, 0, -7, 3);
        DigivolutionScreen_CreateMenu(task);
        task->state++;
        break;
    case MENU_SLIDE:
        move.window = task->menuWindow;
        move.goalX = 1;
        move.goalY = 3;
        move.speed = 1;
        WindowSlide_Start(&move);
        task->state++;
        break;
    case MENU_SLIDE_WAIT:
        if (WindowSlide_IsDone(task->menuWindow) == 0) {
            break;
        }
        task->state++;
        break;
    case MENU_START_CURSOR:
        DigivolutionScreen_StartMenuCursor(task);
        MenuButtons_Start(&task->state, MENU_BACK, KEY_B, 0, 0);
        task->state = ROUTE_MENU;
        break;
    case ROUTE_LEAVE:
        Sound_PlayEffect(SOUND_CANCEL);
        Palette_FadeOutMain(COLORS_BG, PALETTE_COLORS, 0, 0, 4);
        Palette_FadeOutMain(COLORS_OBJ, PALETTE_COLORS, 0, 0, 4);
        Palette_FadeOutMain(COLORS_OBJ_EXT, FADED_EXT_COLORS, 0, 0, 4);
        Palette_FadeOutSub(COLORS_BG, PALETTE_COLORS, 0, 0, 4);
        Palette_FadeOutSub(COLORS_OBJ, PALETTE_COLORS, 0, 0, 4);
        Palette_FadeOutSub(COLORS_OBJ_EXT, FADED_EXT_COLORS, 0, 0, 4);
        task->state++;
        break;
    case ROUTE_LEAVE_WAIT:
        if (Palette_IsFadingMain(PALETTE_EFFECT_ALL) == 1) {
            break;
        }
        task->state++;
        break;
    case ROUTE_LEAVE_CURSOR:
        DigivolutionScreen_EndTreeCursor(task);
        MenuButtons_End();
        task->state++;
        break;
    case ROUTE_END:
        DigivolutionScreen_Free(task);
        Task_End(Task_GetCurrent());
        gDigivolution.task = NULL;
        return;
    case MENU_CHOSEN:
        MenuButtons_End();
        DigivolutionScreen_DeleteMenu(task);
        DigivolutionScreen_EndMenuCursor(task);
        close.window = task->menuWindow;
        close.flags = SHRINK_CLEAR_TEXT;
        WindowShrink_Start(&close);
        task->state++;
        break;
    case MENU_CHOSEN_WAIT:
        if (WindowShrink_IsDone(task->menuWindow) == 0) {
            break;
        }
        task->state++;
        break;
    case MENU_CHOSEN_CLOSE:
        if (task->menuWindow != NO_WINDOW) {
            Window_Close(task->menuWindow);
            task->menuWindow = NO_WINDOW;
        }
        task->state++;
        break;
    case MENU_CHOSEN_GO:
        switch (task->menuChoice->row) {
        case MENU_VIEW_STATS:
            task->state = STATS_FADE_OUT;
            break;
        case MENU_DIGIVOLVE:
            task->state = DIGIVOLVE_SLIDE;
            break;
        case MENU_DEGENERATE:
            task->state = DEGENERATE_SLIDE;
            break;
        case MENU_QUIT:
            task->state = MENU_BACK;
            break;
        }
        break;
    case MENU_BACK:
        Sound_PlayEffect(SOUND_CANCEL);
        MenuButtons_End();
        DigivolutionScreen_DeleteMenu(task);
        DigivolutionScreen_EndMenuCursor(task);
        close.window = task->menuWindow;
        close.flags = SHRINK_CLEAR_TEXT;
        WindowShrink_Start(&close);
        task->state++;
        break;
    case MENU_BACK_WAIT:
        if (WindowShrink_IsDone(task->menuWindow) == 0) {
            break;
        }
        task->state++;
        break;
    case MENU_BACK_CLOSE:
        if (task->menuWindow != NO_WINDOW) {
            Window_Close(task->menuWindow);
            task->menuWindow = NO_WINDOW;
        }
        task->state++;
        break;
    case MENU_BACK_DONE:
        DigivolutionScreen_ResumeTreeCursor(task);
        MenuButtons_Start(&task->state, ROUTE_LEAVE, KEY_B, 0, 0);
        task->state = ROUTE_TREE;
        break;

    /* View Stats */
    case STATS_FADE_OUT:
        Palette_FadeOutMain(COLORS_BG, PALETTE_COLORS, 0, 0, 4);
        Palette_FadeOutMain(COLORS_OBJ, PALETTE_COLORS, 0, 0, 4);
        Palette_FadeOutMain(COLORS_OBJ_EXT, FADED_EXT_COLORS, 0, 0, 4);
        Palette_FadeOutSub(COLORS_BG, PALETTE_COLORS, 0, 0, 4);
        Palette_FadeOutSub(COLORS_OBJ, PALETTE_COLORS, 0, 0, 4);
        Palette_FadeOutSub(COLORS_OBJ_EXT, FADED_EXT_COLORS, 0, 0, 4);
        task->state++;
        break;
    case STATS_FREE:
        if (Palette_IsFadingMain(PALETTE_EFFECT_ALL) == 1) {
            break;
        }
        DigivolutionScreen_Free(task);
        task->state++;
        return;
    case STATS_OPEN:
        SpeciesStats_Open(task->selectedSpecies);
        task->state++;
        return;
    case STATS_WAIT:
        if (SpeciesStats_IsClosed() != 0) {
            task->state++;
        }
        return;
    case STATS_REOPEN:
        DigivolutionScreen_Reopen();
        return;

    /* Digivolve */
    case DIGIVOLVE_SLIDE: {
        ScreenCopy copy;

        move.window = task->currentWindow;
        move.goalX = 1;
        move.goalY = 3;
        move.speed = 1;
        WindowSlide_Start(&move);
        move.window = task->selectedWindow;
        move.goalX = 16;
        move.goalY = 3;
        move.speed = 1;
        WindowSlide_Start(&move);
        move.window = task->titleWindow;
        move.goalX = 0;
        move.goalY = -8;
        move.speed = 1;
        WindowSlide_Start(&move);
        Sprite_AddFlagsMain(task->tree->buttonHints, SPRITE_HIDDEN);
        Sprite_AddFlagsMain(task->tree->menuButton, SPRITE_HIDDEN);
        Sprite_AddFlagsMain(task->tree->routeTitle, SPRITE_HIDDEN);
        copy.bg = 0;
        copy.firstTile = 0;
        copy.palette = 5;
        copy.x = 0;
        copy.y = 20;
        copy.srcX = 0;
        copy.srcY = 20;
        copy.width = SCREEN_TILES_X;
        copy.height = 4;
        copy.src = NULL;
        copy.srcWidth = SCREEN_TILES_X;
        copy.srcHeight = 4;
        Background_CopyScreenMain(&copy);       /* no picture: the frame at the lower edge goes */
        task->state++;
        break;
    }
    case DIGIVOLVE_SLIDE_WAIT:
        currentDone = WindowSlide_IsDone(task->currentWindow);
        selectedDone = WindowSlide_IsDone(task->selectedWindow);
        titleDone = WindowSlide_IsDone(task->titleWindow);
        title = Window_Get(task->titleWindow);
        word = Sprite_GetSub(task->tree->subTitle);
        word->x = title->x * 8;
        word->y = title->y * 8;
        if (currentDone == 0 || selectedDone == 0 || titleDone == 0) {
            break;
        }
        task->state++;
        break;
    case DIGIVOLVE_ASK:
        DigivolutionScreen_AskDigivolve(task);
        DigivolutionScreen_ClearConditions(task);
        DigivolutionScreen_OpenStatPanels(task, 0);
        task->state = DIGIVOLVE_ASK_WAIT;
        break;
    case DIGIVOLVE_ASK_WAIT:
        DigivolutionScreen_WaitDigivolveAnswer(task);
        break;
    case DIGIVOLVE_YES:
        Palette_FadeOutMain(COLORS_BG, PALETTE_COLORS, 0, 0, 4);
        Palette_FadeOutMain(COLORS_OBJ, PALETTE_COLORS, 0, 0, 4);
        Palette_FadeOutMain(COLORS_OBJ_EXT, FADED_EXT_COLORS, 0, 0, 4);
        task->state++;
        break;
    case DIGIVOLVE_YES_WAIT:
        if (Palette_IsFadingMain(PALETTE_EFFECT_ALL) == 1) {
            break;
        }
        DigivolutionScreen_EndTreeCursor(task);
        task->state++;
        break;
    case DIGIVOLVE_FREE_MAIN:
        DigivolutionScreen_FreeMain(task);
        task->state++;
        return;
    case DIGIVOLVE_SCENE:
        DigivolveScene_StartDigivolve(task->digimon->species, task->selectedSpecies);
        task->state++;
        return;
    case DIGIVOLVE_SCENE_WAIT:
        if (DigivolveScene_IsOver() != 0) {
            task->state = DIGIVOLVE_FADE_OUT;
        }
        return;
    case DIGIVOLVE_FADE_OUT:
        Palette_FadeOutSub(COLORS_BG, PALETTE_COLORS, 0, 0, 4);
        Palette_FadeOutSub(COLORS_OBJ, PALETTE_COLORS, 0, 0, 4);
        Palette_FadeOutSub(COLORS_OBJ_EXT, FADED_EXT_COLORS, 0, 0, 4);
        task->state++;
        return;
    case DIGIVOLVE_CHANGE:
        if (Palette_IsFadingSub(PALETTE_EFFECT_ALL) == 1) {
            break;
        }
        Digimon_Digivolve(task->digimon, task->selectedSpecies, &task->newTrait);
        Bag_TakeOffEquip(task->digimon->id, 2);
        Bag_TakeOffEquip(task->digimon->id, 1);
        Bag_TakeOffEquip(task->digimon->id, 0);
        Species_SetOwned(task->selectedSpecies);
        DigivolutionScreen_Free(task);
        task->state = RENAME_START;
        return;
    case DIGIVOLVE_REOPEN:
        DigivolutionScreen_Reopen();
        return;
    case DIGIVOLVE_NO:
        FormStats_DeleteSprites(PANEL_CURRENT);
        FormStats_DeleteSprites(PANEL_SELECTED);
        FormStats_Close(PANEL_CURRENT);
        FormStats_Close(PANEL_SELECTED);
        task->state++;
        break;
    case DIGIVOLVE_NO_SLIDE:
        move.window = task->currentWindow;
        move.goalX = 1;
        move.goalY = 8;
        move.speed = 1;
        WindowSlide_Start(&move);
        move.window = task->selectedWindow;
        move.goalX = 16;
        move.goalY = 8;
        move.speed = 1;
        WindowSlide_Start(&move);
        move.window = task->titleWindow;
        move.goalX = 0;
        move.goalY = 0;
        move.speed = 1;
        WindowSlide_Start(&move);
        Sprite_ClearFlagsMain(task->tree->buttonHints, SPRITE_HIDDEN);
        Sprite_ClearFlagsMain(task->tree->menuButton, SPRITE_HIDDEN);
        Sprite_ClearFlagsMain(task->tree->routeTitle, SPRITE_HIDDEN);
        Background_ShowPartAtTileMain(&task->tree->backgrounds[2], 0, 5, 0, 0, 0, 0, 32, 32, 32, 32, 0x380);
        task->state++;
        break;
    case DIGIVOLVE_NO_WAIT:
        currentDone = WindowSlide_IsDone(task->currentWindow);
        selectedDone = WindowSlide_IsDone(task->selectedWindow);
        titleDone = WindowSlide_IsDone(task->titleWindow);
        title = Window_Get(task->titleWindow);
        word = Sprite_GetSub(task->tree->subTitle);
        word->x = title->x * 8;
        word->y = title->y * 8;
        if (currentDone == 0 || selectedDone == 0 || titleDone == 0) {
            break;
        }
        task->state++;
        break;
    case DIGIVOLVE_NO_DONE:
        DigivolutionScreen_DrawConditions(task);
        task->state = MENU_OPEN;
        break;

    /* Degenerate */
    case DEGENERATE_SLIDE: {
        ScreenCopy copy;

        move.window = task->currentWindow;
        move.goalX = 1;
        move.goalY = 3;
        move.speed = 1;
        WindowSlide_Start(&move);
        move.window = task->selectedWindow;
        move.goalX = 16;
        move.goalY = 3;
        move.speed = 1;
        WindowSlide_Start(&move);
        move.window = task->titleWindow;
        move.goalX = 0;
        move.goalY = -8;
        move.speed = 1;
        WindowSlide_Start(&move);
        Sprite_AddFlagsMain(task->tree->buttonHints, SPRITE_HIDDEN);
        Sprite_AddFlagsMain(task->tree->menuButton, SPRITE_HIDDEN);
        Sprite_AddFlagsMain(task->tree->routeTitle, SPRITE_HIDDEN);
        copy.bg = 0;
        copy.firstTile = 0;
        copy.palette = 5;
        copy.x = 0;
        copy.y = 20;
        copy.srcX = 0;
        copy.srcY = 20;
        copy.width = SCREEN_TILES_X;
        copy.height = 4;
        copy.src = NULL;
        copy.srcWidth = SCREEN_TILES_X;
        copy.srcHeight = 4;
        Background_CopyScreenMain(&copy);       /* no picture: the frame at the lower edge goes */
        task->state++;
        break;
    }
    case DEGENERATE_SLIDE_WAIT:
        currentDone = WindowSlide_IsDone(task->currentWindow);
        selectedDone = WindowSlide_IsDone(task->selectedWindow);
        titleDone = WindowSlide_IsDone(task->titleWindow);
        title = Window_Get(task->titleWindow);
        word = Sprite_GetSub(task->tree->subTitle);
        word->x = title->x * 8;
        word->y = title->y * 8;
        if (currentDone == 0 || selectedDone == 0 || titleDone == 0) {
            break;
        }
        task->state++;
        break;
    case DEGENERATE_ASK:
        DigivolutionScreen_AskDegenerate(task);
        DigivolutionScreen_ClearConditions(task);
        DigivolutionScreen_OpenStatPanels(task, 1);
        task->state = DEGENERATE_ASK_WAIT;
        break;
    case DEGENERATE_ASK_WAIT:
        DigivolutionScreen_WaitDegenerateAnswer(task);
        break;
    case DEGENERATE_YES:
        Palette_FadeOutMain(COLORS_BG, PALETTE_COLORS, 0, 0, 4);
        Palette_FadeOutMain(COLORS_OBJ, PALETTE_COLORS, 0, 0, 4);
        Palette_FadeOutMain(COLORS_OBJ_EXT, FADED_EXT_COLORS, 0, 0, 4);
        task->state++;
        break;
    case DEGENERATE_YES_WAIT:
        if (Palette_IsFadingMain(PALETTE_EFFECT_ALL) == 1) {
            break;
        }
        DigivolutionScreen_EndTreeCursor(task);
        task->state++;
        break;
    case DEGENERATE_FREE_MAIN:
        DigivolutionScreen_FreeMain(task);
        task->state++;
        return;
    case DEGENERATE_SCENE:
        DigivolveScene_StartDegenerate(task->digimon->species, task->selectedSpecies);
        task->state++;
        return;
    case DEGENERATE_SCENE_WAIT:
        if (DigivolveScene_IsOver() != 0) {
            task->state = DEGENERATE_FADE_OUT;
        }
        return;
    case DEGENERATE_FADE_OUT:
        Palette_FadeOutSub(COLORS_BG, PALETTE_COLORS, 0, 0, 4);
        Palette_FadeOutSub(COLORS_OBJ, PALETTE_COLORS, 0, 0, 4);
        Palette_FadeOutSub(COLORS_OBJ_EXT, FADED_EXT_COLORS, 0, 0, 4);
        task->state++;
        return;
    case DEGENERATE_CHANGE:
        if (Palette_IsFadingSub(PALETTE_EFFECT_ALL) == 1) {
            break;
        }
        Digimon_Degenerate(task->digimon, task->selectedSpecies, &task->newTrait);
        Bag_TakeOffEquip(task->digimon->id, 2);
        Bag_TakeOffEquip(task->digimon->id, 1);
        Bag_TakeOffEquip(task->digimon->id, 0);
        Species_SetOwned(task->selectedSpecies);
        DigivolutionScreen_Free(task);
        task->state = RENAME_START;
        return;
    case DEGENERATE_REOPEN:
        DigivolutionScreen_Reopen();
        return;
    case DEGENERATE_NO:
        FormStats_DeleteSprites(PANEL_CURRENT);
        FormStats_DeleteSprites(PANEL_SELECTED);
        FormStats_Close(PANEL_CURRENT);
        FormStats_Close(PANEL_SELECTED);
        task->state++;
        break;
    case DEGENERATE_NO_SLIDE:
        move.window = task->currentWindow;
        move.goalX = 1;
        move.goalY = 8;
        move.speed = 1;
        WindowSlide_Start(&move);
        move.window = task->selectedWindow;
        move.goalX = 16;
        move.goalY = 8;
        move.speed = 1;
        WindowSlide_Start(&move);
        move.window = task->titleWindow;
        move.goalX = 0;
        move.goalY = 0;
        move.speed = 1;
        WindowSlide_Start(&move);
        Sprite_ClearFlagsMain(task->tree->buttonHints, SPRITE_HIDDEN);
        Sprite_ClearFlagsMain(task->tree->menuButton, SPRITE_HIDDEN);
        Sprite_ClearFlagsMain(task->tree->routeTitle, SPRITE_HIDDEN);
        Background_ShowPartAtTileMain(&task->tree->backgrounds[2], 0, 5, 0, 0, 0, 0, 32, 32, 32, 32, 0x380);
        task->state++;
        break;
    case DEGENERATE_NO_WAIT:
        currentDone = WindowSlide_IsDone(task->currentWindow);
        selectedDone = WindowSlide_IsDone(task->selectedWindow);
        titleDone = WindowSlide_IsDone(task->titleWindow);
        title = Window_Get(task->titleWindow);
        word = Sprite_GetSub(task->tree->subTitle);
        word->x = title->x * 8;
        word->y = title->y * 8;
        if (currentDone == 0 || selectedDone == 0 || titleDone == 0) {
            break;
        }
        task->state++;
        break;
    case DEGENERATE_NO_DONE:
        DigivolutionScreen_DrawConditions(task);
        task->state = MENU_OPEN;
        break;

    case TRAIT_OPEN:
        TraitReplace_Open(task->digimon, task->newTrait);
        task->state++;
        return;
    case TRAIT_WAIT:
        if (TraitReplace_IsClosed() != 0) {
            task->state++;
        }
        return;
    case TRAIT_DONE:
        task->state = RENAME_START;
        return;
    case RENAME_START:
        DigimonRename_Start(task->digimon);
        task->state++;
        return;
    case RENAME_WAIT:
        if (DigimonRename_IsClosed() != 0) {
            task->state++;
        }
        return;
    case RENAME_REOPEN:
        DigivolutionScreen_Reopen();
        return;
    }
    DigivolutionScreen_PlaceMenu(task);
    DigivolutionScreen_ScrollTree(task);
    DigivolutionScreen_PlaceTree(task);
    FormPanel_UpdateAll();
    FormStats_UpdateAll();
    DigivolutionScreen_PlaceSubSprites(task);
}

/* 0x0228B208 The cursor over all forms of the tree, first the own line, then the next forms; the one that it stands on is
 * selected */
void DigivolutionScreen_StartTreeCursor(DigivolutionTask *task)
{
    s32 i;
    s32 j;
    CursorSpot *spot;
    Sprite *selected;

    if (task->treeCursor != NO_TASK) {
        Cursor_End(task->treeCursor);
        task->treeCursor = NO_TASK;
    }
    task->treeCursor = Cursor_Create(CURSOR_NO_WRAP_X | CURSOR_NO_WRAP_Y | CURSOR_SAME_ROW, task->treeChoice->row,
                                     DigivolutionScreen_OnTreeCursor);
    for (i = 0; i < STAGES; i++) {
        if (task->tree->formIcon[i] != NO_ICON) {
            Cursor_AddCharacter(task->tree->formIcon[i], SPOT_AT_FEET, task->treeCursor);
        }
    }
    for (i = 0; i < STAGES; i++) {
        for (j = 0; j < NEXT_FORMS; j++) {
            if (task->tree->nextIcon[i * 3 + j] != NO_ICON) {
                Cursor_AddCharacter(task->tree->nextIcon[i * 3 + j], SPOT_AT_FEET, task->treeCursor);
            }
        }
    }
    ((CursorTask *)Task_GetById(task->treeCursor))->step = 0;
    spot = Cursor_GetSpot(task->treeChoice->row, task->treeCursor);
    selected = Character_GetMain(spot->id);
    task->selectedSpecies = Species_FindByCharacter(selected->kind);
    task->selectedIcon = spot->id;
    task->openedIcon = spot->id;
    Character_TurnOffMain(spot->id);
    Character_SetPose(selected, POSE_CHEER);
}

/* 0x0228B350 */
void DigivolutionScreen_EndTreeCursor(DigivolutionTask *task)
{
    if (task->treeCursor == NO_TASK) {
        return;
    }
    Cursor_End(task->treeCursor);
    task->treeCursor = NO_TASK;
}

/* 0x0228B378 */
void DigivolutionScreen_PauseTreeCursor(DigivolutionTask *task)
{
    Cursor_Pause(task->treeCursor);
}

/* 0x0228B388 */
void DigivolutionScreen_ResumeTreeCursor(DigivolutionTask *task)
{
    Cursor_Resume(task->treeCursor);
}

/* 0x0228B398 May the next forms of the selected one be unfolded? Not if the next stage is one that the Digimon has never
 * reached (its bit is still set in EvoLine.stages); from STAGE_ULTIMATE on only if no stage is left */
u8 DigivolutionScreen_CanShowNextForms(DigivolutionTask *task)
{
    s32 rank;
    EvoLine *line;

    rank = Stage_GetRank(Species_GetStage(task->selectedSpecies));
    line = DigivolutionScreen_GetLine(task);
    if (rank >= 3) {
        return line->stages == 0;
    }
    return (line->stages & (1 << (rank + 1))) == 0;
}

/* 0x0228B3F4 onStep of the tree's cursor: a new place selects that form; A or a tap unfolds its next forms, X opens the menu */
void DigivolutionScreen_OnTreeCursor(s32 result, s32 place, CursorTask *cursor)
{
    DigivolutionTask *task;
    s32 id;
    CursorSpot *spot;
    s32 moved;
    Sprite *selected;
    Sprite *before;

    task = gDigivolution.task;
    id = Task_GetId(cursor);
    moved = 0;
    switch (cursor->step) {
    case 0:
        cursor->step++;
        return;
    case 1:
        if (task->state != ROUTE_TREE) {
            return;
        }
        if (result != -1 && result != task->treeChoice->row) {
            task->treeChoice->row = result;
            moved = 1;
        }
        if (moved == 1) {
            spot = Cursor_GetSpot(task->treeChoice->row, id);
            if (spot != 0) {
                selected = Character_GetMain(spot->id);
                before = Character_GetMain(task->selectedIcon);
                task->selectedSpecies = Species_FindByCharacter(selected->kind);
                task->selectedIcon = spot->id;
                Character_TurnOffMain(task->selectedIcon);
                Character_SetPose(before, POSE_DOWN);
                Character_TurnOffMain(spot->id);
                Character_SetPose(selected, POSE_CHEER);
                DigivolutionScreen_ShowSelectedForm(task);
                DigivolutionScreen_RequestName(task);
            }
        }
        /* the rectangle is the word Confirm at the lower edge */
        if ((Keys_Pressed() & KEY_A) != 0 || Cursor_TakeTap(id) != 0 || Touch_IsTapInside(56, 168, 56, 16) != 0) {
            if (DigivolutionScreen_CanShowNextForms(task) != 0) {
                task->openedIcon = task->selectedIcon;
                task->state = NEXT_FORMS_SHOW;
                Sound_PlayEffect(SOUND_CONFIRM);
                return;
            }
            Sound_PlayEffect(SOUND_CANCEL);
            return;
        }
        if ((Keys_Pressed() & KEY_X) == 0 && Sprite_IsTapped(task->tree->menuButton) == 0) {
            return;
        }
        task->menuChoice->row = MENU_VIEW_STATS;
        task->state = MENU_OPEN;
        return;
    }
}

/* 0x0228B5A0 The four rows of the menu. Grey are: View Stats for the form that the Digimon has, Digivolve and Degenerate when
 * the Digimon cannot change into the selected form */
void DigivolutionScreen_CreateMenu(DigivolutionTask *task)
{
    MenuPictures pictures = sMenuPictures;
    s32 i;

    for (i = 0; i < MENU_ROWS; i++) {
        task->tree->menu[i] = Sprite_CreateMain(pictures.row[i], 0, 0, 7, 0);
        if (i == MENU_VIEW_STATS) {
            if (task->currentIcon != task->selectedIcon) {
                Sprite_SetAnimMain(task->tree->menu[i], ANIM_ROW, ANIM_FOREVER);
            } else {
                Sprite_SetAnimMain(task->tree->menu[i], ANIM_ROW_GREY, ANIM_FOREVER);
            }
        }
        if (i == MENU_DIGIVOLVE) {
            if (DigivolutionScreen_IsNextForm(task) != 0 && DigivolutionScreen_MeetsDigivolveConditions(task) != 0) {
                Sprite_SetAnimMain(task->tree->menu[i], ANIM_ROW, ANIM_FOREVER);
            } else {
                Sprite_SetAnimMain(task->tree->menu[i], ANIM_ROW_GREY, ANIM_FOREVER);
            }
        }
        if (i == MENU_DEGENERATE) {
            if (DigivolutionScreen_CanDegenerate(task) != 0) {
                Sprite_SetAnimMain(task->tree->menu[i], ANIM_ROW, ANIM_FOREVER);
            } else {
                Sprite_SetAnimMain(task->tree->menu[i], ANIM_ROW_GREY, ANIM_FOREVER);
            }
        }
    }
}

/* 0x0228B718 */
void DigivolutionScreen_DeleteMenu(DigivolutionTask *task)
{
    s32 i;

    for (i = 0; i < MENU_ROWS; i++) {
        Sprite_DeleteMain(task->tree->menu[i]);
    }
}

/* 0x0228B744 The rows of the menu follow their window */
void DigivolutionScreen_PlaceMenu(DigivolutionTask *task)
{
    Window *window;
    Sprite *row;
    s32 i;

    if (task->menuWindow == NO_WINDOW) {
        return;
    }
    window = Window_Get(task->menuWindow);
    for (i = 0; i < MENU_ROWS; i++) {
        row = Sprite_GetMain(task->tree->menu[i]);
        if (row != 0) {
            row->x = (window->x + 2) * 8;
            row->y = i * 16 + (window->y + 1) * 8;
        }
    }
}

/* 0x0228B7B4 The cursor of the menu; paints the rows as in DigivolutionScreen_CreateMenu, and the chosen one bright */
void DigivolutionScreen_StartMenuCursor(DigivolutionTask *task)
{
    s32 i;

    task->menuCursor = Cursor_Create(CURSOR_NO_WRAP_X | CURSOR_NO_WRAP_Y | CURSOR_SAME_COLUMN, task->menuChoice->row,
                                     DigivolutionScreen_OnMenuCursor);
    for (i = 0; i < MENU_ROWS; i++) {
        Cursor_AddSprite(task->tree->menu[i], 0, task->menuCursor);
    }
    for (i = 0; i < MENU_ROWS; i++) {
        Sprite_SetAnimMain(task->tree->menu[i], ANIM_ROW, ANIM_FOREVER);
        if (i == MENU_VIEW_STATS && task->currentIcon == task->selectedIcon) {
            Sprite_SetAnimMain(task->tree->menu[i], ANIM_ROW_GREY, ANIM_FOREVER);
        }
        if (i == MENU_DIGIVOLVE
            && (DigivolutionScreen_IsNextForm(task) == 0 || DigivolutionScreen_MeetsDigivolveConditions(task) == 0)) {
            Sprite_SetAnimMain(task->tree->menu[i], ANIM_ROW_GREY, ANIM_FOREVER);
        }
        if (i == MENU_DEGENERATE && DigivolutionScreen_CanDegenerate(task) == 0) {
            Sprite_SetAnimMain(task->tree->menu[i], ANIM_ROW_GREY, ANIM_FOREVER);
        }
    }
    Sprite_SetAnimMain(task->tree->menu[task->menuChoice->row], ANIM_ROW_CHOSEN, ANIM_FOREVER);
    if (task->menuChoice->row == MENU_VIEW_STATS && task->currentIcon == task->selectedIcon) {
        Sprite_SetAnimMain(task->tree->menu[task->menuChoice->row], ANIM_ROW_GREY_CHOSEN, ANIM_FOREVER);
    }
    if (task->menuChoice->row == MENU_DIGIVOLVE
        && (DigivolutionScreen_IsNextForm(task) == 0 || DigivolutionScreen_MeetsDigivolveConditions(task) == 0)) {
        Sprite_SetAnimMain(task->tree->menu[task->menuChoice->row], ANIM_ROW_GREY_CHOSEN, ANIM_FOREVER);
    }
    if (task->menuChoice->row == MENU_DEGENERATE && DigivolutionScreen_CanDegenerate(task) == 0) {
        Sprite_SetAnimMain(task->tree->menu[task->menuChoice->row], ANIM_ROW_GREY_CHOSEN, ANIM_FOREVER);
    }
}

/* 0x0228B9CC */
void DigivolutionScreen_EndMenuCursor(DigivolutionTask *task)
{
    if (task->menuCursor == NO_TASK) {
        return;
    }
    Cursor_End(task->menuCursor);
    task->menuCursor = NO_TASK;
}

/* 0x0228B9F4 onStep of the menu's cursor. A or a tap takes the row, if it is not grey. With FLAG_SKIP_DIGIVOLVE_CHECKS the
 * rows Digivolve and Degenerate go on without any test, grey or not: every selected form can be reached */
void DigivolutionScreen_OnMenuCursor(s32 result, s32 place, CursorTask *cursor)
{
    DigivolutionTask *task;
    s32 id;
    s32 action;                 /* 1 = another row, 0xff = the row is taken */
    s32 i;

    task = gDigivolution.task;
    id = Task_GetId(cursor);
    action = 0;
    if (result != -1) {
        Choice *choice = task->menuChoice;

        if (result != choice->row) {
            action = 1;
            choice->row = result;
        }
    }
    if (action == 1) {
        for (i = 0; i < MENU_ROWS; i++) {
            Sprite_SetAnimMain(task->tree->menu[i], ANIM_ROW, ANIM_FOREVER);
            if (i == MENU_VIEW_STATS && task->currentIcon == task->selectedIcon) {
                Sprite_SetAnimMain(task->tree->menu[i], ANIM_ROW_GREY, ANIM_FOREVER);
            }
            if (i == MENU_DIGIVOLVE
                && (DigivolutionScreen_IsNextForm(task) == 0 || DigivolutionScreen_MeetsDigivolveConditions(task) == 0)) {
                Sprite_SetAnimMain(task->tree->menu[i], ANIM_ROW_GREY, ANIM_FOREVER);
            }
            if (i == MENU_DEGENERATE && DigivolutionScreen_CanDegenerate(task) == 0) {
                Sprite_SetAnimMain(task->tree->menu[i], ANIM_ROW_GREY, ANIM_FOREVER);
            }
        }
        Sprite_SetAnimMain(task->tree->menu[task->menuChoice->row], ANIM_ROW_CHOSEN, ANIM_FOREVER);
        if (task->menuChoice->row == MENU_VIEW_STATS && task->currentIcon == task->selectedIcon) {
            Sprite_SetAnimMain(task->tree->menu[task->menuChoice->row], ANIM_ROW_GREY_CHOSEN, ANIM_FOREVER);
        }
        if (task->menuChoice->row == MENU_DIGIVOLVE
            && (DigivolutionScreen_IsNextForm(task) == 0 || DigivolutionScreen_MeetsDigivolveConditions(task) == 0)) {
            Sprite_SetAnimMain(task->tree->menu[task->menuChoice->row], ANIM_ROW_GREY_CHOSEN, ANIM_FOREVER);
        }
        if (task->menuChoice->row == MENU_DEGENERATE && DigivolutionScreen_CanDegenerate(task) == 0) {
            Sprite_SetAnimMain(task->tree->menu[task->menuChoice->row], ANIM_ROW_GREY_CHOSEN, ANIM_FOREVER);
        }
    }
    if ((Keys_Pressed() & KEY_A) != 0 || Cursor_TakeTap(id) != 0) {
        switch (task->menuChoice->row) {
        case MENU_VIEW_STATS:
            if (task->currentIcon != task->selectedIcon) {
                Sound_PlayEffect(SOUND_CONFIRM);
                action = 0xff;
            }
            break;
        case MENU_DIGIVOLVE:
            if (Flag_Test(FLAG_SKIP_DIGIVOLVE_CHECKS) == 0) {
                if (DigivolutionScreen_IsNextForm(task) != 0 && DigivolutionScreen_MeetsDigivolveConditions(task) != 0) {
                    Sound_PlayEffect(SOUND_CONFIRM);
                    action = 0xff;
                }
            } else {
                action = 0xff;
            }
            break;
        case MENU_DEGENERATE:
            if (Flag_Test(FLAG_SKIP_DIGIVOLVE_CHECKS) == 0) {
                if (DigivolutionScreen_CanDegenerate(task) != 0) {
                    Sound_PlayEffect(SOUND_CONFIRM);
                    action = 0xff;
                }
            } else {
                action = 0xff;
            }
            break;
        case MENU_QUIT:
            task->state = MENU_BACK;
            action = 0;
            MenuButtons_End();
            break;
        }
        if (action == 0xff) {
            task->state = MENU_CHOSEN;
        }
    }
}

/* 0x0228BD04 Digivolve <0> into <1>? */
void DigivolutionScreen_AskDigivolve(DigivolutionTask *task)
{
    u16 *name;

    name = Species_GetName(task->digimon->species);
    TextInsert_SetText(0, name);
    name = Species_GetName(task->selectedSpecies);
    TextInsert_SetText(1, name);
    Dialog_OpenSystemText(TEXT_ASK_DIGIVOLVE, 1, 11, 12, 6, DIALOG_MAIN);
}

/* 0x0228BD78 */
void DigivolutionScreen_WaitDigivolveAnswer(DigivolutionTask *task)
{
    switch (Dialog_GetAnswer()) {
    case ANSWER_YES:
        Dialog_Close();
        task->state = DIGIVOLVE_YES;
        break;
    case ANSWER_NO:
        Dialog_Close();
        task->state = DIGIVOLVE_NO;
        break;
    }
}

/* 0x0228BDC0 Degenerate <0> into <1>? */
void DigivolutionScreen_AskDegenerate(DigivolutionTask *task)
{
    u16 *name;

    name = Species_GetName(task->digimon->species);
    TextInsert_SetText(0, name);
    name = Species_GetName(task->selectedSpecies);
    TextInsert_SetText(1, name);
    Dialog_OpenSystemText(TEXT_ASK_DEGENERATE, 1, 11, 12, 6, DIALOG_MAIN);
}

/* 0x0228BE34 */
void DigivolutionScreen_WaitDegenerateAnswer(DigivolutionTask *task)
{
    switch (Dialog_GetAnswer()) {
    case ANSWER_YES:
        Dialog_Close();
        task->state = DEGENERATE_YES;
        break;
    case ANSWER_NO:
        Dialog_Close();
        task->state = DEGENERATE_NO;
        break;
    }
}

/* 0x0228BE78 The three species that a species can digivolve into, SPECIES_NONE = none: EvoData.to */
void DigivolutionScreen_GetNextForms(s32 *to, s32 species)
{
    s32 *record;
    s32 i;

    record = Evolution_GetRecord(species);
    for (i = 0; i < NEXT_FORMS; i++) {
        to[i] = record[i + 1];
    }
}

/* 0x0228BEA8 The forms that the Digimon has been in, one for each stage */
void DigivolutionScreen_LoadLine(DigivolutionTask *task)
{
    EvoLine *line;
    s32 i;

    line = DigivolutionScreen_GetLine(task);
    for (i = 0; i < STAGES; i++) {
        task->tree->form[i] = line->species[i];
    }
}

/* 0x0228BEDC At the start only the next forms of the Digimon's own species are unfolded */
void DigivolutionScreen_LoadNextForms(DigivolutionTask *task)
{
    s32 rank;

    rank = Stage_GetRank(Species_GetStage(task->selectedSpecies));
    memset(task->tree->next, SPECIES_NONE, sizeof(task->tree->next));
    rank++;
    if (rank >= STAGES) {
        return;
    }
    DigivolutionScreen_GetNextForms(&task->tree->next[rank * 3], task->selectedSpecies);
}

/* does this next form stand in the own line already? */
static inline s32 IsInLine(Tree *tree, const s32 stage, s32 place)
{
    return tree->form[stage] == tree->next[stage * 3 + place];
}

/* 0x0228BF30 The next forms in tree->next after a choice: those behind the selected form are forgotten, its own are read. A
 * next form that the Digimon has been in is not shown a second time: it stands in the line, so its place is taken by the first
 * one, and the first place, which lies on the line, stays empty */
void DigivolutionScreen_UpdateNextForms(DigivolutionTask *task)
{
    s32 found;
    s32 kind;
    s32 ownRank;
    s32 nextRank;
    s32 row;
    s32 i;
    s32 j;
    s32 rank;
    Tree *tree;

    kind = DigivolutionScreen_GetSelectedKind(task);
    rank = Stage_GetRank(Species_GetStage(task->selectedSpecies));
    ownRank = Stage_GetRank(Species_GetStage(task->digimon->species));
    if (kind == KIND_LINE) {
        memset(&task->tree->next[0], SPECIES_NONE, sizeof(task->tree->next));
    } else if (kind == KIND_NEXT) {
        for (i = rank + 1; i < STAGES; i++) {
            for (j = 0; j < NEXT_FORMS; j++) {
                /* always true: the empty value is SPECIES_NONE */
                if (task->tree->next[i * 3 + j] != 0xffff) {
                    task->tree->next[i * 3 + j] = SPECIES_NONE;
                }
            }
        }
    }
    nextRank = rank + 1;
    if (nextRank >= STAGES) {
        return;
    }
    row = nextRank * 3;
    DigivolutionScreen_GetNextForms(&task->tree->next[row], task->selectedSpecies);
    if (kind != KIND_LINE || nextRank > ownRank) {
        return;
    }
    tree = task->tree;
    found = 0;
    for (j = 0; j < NEXT_FORMS; j++) {
        if (IsInLine(tree, rank + 1, j)) {
            found = 1;
            break;
        }
    }
    if (found && j == 0) {
        tree->next[j + row] = SPECIES_NONE;
        return;
    }
    if (found) {
        tree->next[j + (rank + 1) * 3] = tree->next[(rank + 1) * 3];
        task->tree->next[(rank + 1) * 3] = SPECIES_NONE;
    }
}

/* 0x0228C0B0 the forms that the Digimon has been in */
EvoLine *DigivolutionScreen_GetLine(DigivolutionTask *task)
{
    return &task->digimon->line;
}

/* 0x0228C0BC */
void DigivolutionScreen_CreateFormLines(DigivolutionTask *task)
{
    s32 i;

    for (i = 1; i < STAGES; i++) {
        task->tree->formLine[i] = Sprite_CreateMain(IMAGE_LINE_FORM, 0, 0, 10, 0);
        Sprite_AddFlagsMain(task->tree->formLine[i], SPRITE_HIDDEN);
    }
}

/* 0x0228C124 */
void DigivolutionScreen_CreateNextLines(DigivolutionTask *task)
{
    s32 i;

    for (i = 1; i < STAGES; i++) {
        task->tree->nextLine[i * 3] = Sprite_CreateMain(IMAGE_LINE_NEXT, 0, 0, 10, 0);
        Sprite_AddFlagsMain(task->tree->nextLine[i * 3], SPRITE_HIDDEN);
        task->tree->nextLine[i * 3 + 1] = Sprite_CreateMain(IMAGE_LINE_NEXT_DOWN, 0, 0, 10, 0);
        Sprite_AddFlagsMain(task->tree->nextLine[i * 3 + 1], SPRITE_HIDDEN);
        task->tree->nextLine[i * 3 + 2] = Sprite_CreateMain(IMAGE_LINE_NEXT_DOWN, 0, 0, 10, 0);
        Sprite_AddFlagsMain(task->tree->nextLine[i * 3 + 2], SPRITE_HIDDEN);
    }
}

/* 0x0228C214 */
void DigivolutionScreen_CreateFormMarks(DigivolutionTask *task)
{
    s32 i;
    s32 rank;

    rank = Stage_GetRank(Species_GetStage(task->digimon->species));
    for (i = 0; i < STAGES; i++) {
        if (rank == i) {
            task->tree->formMark[i] = Sprite_CreateMain(IMAGE_MARK_CURRENT, 0, 0, 11, 0);
            Sprite_AddFlagsMain(task->tree->formMark[i], SPRITE_HIDDEN);
        } else {
            task->tree->formMark[i] = Sprite_CreateMain(IMAGE_MARK_FORM, 0, 0, 11, 0);
            Sprite_AddFlagsMain(task->tree->formMark[i], SPRITE_HIDDEN);
        }
    }
}

/* 0x0228C2DC */
void DigivolutionScreen_CreateNextMarks(DigivolutionTask *task)
{
    s32 i;

    for (i = 1; i < STAGES; i++) {
        task->tree->nextMark[i * 3] = Sprite_CreateMain(IMAGE_MARK_NEXT, 0, 0, 11, 0);
        Sprite_AddFlagsMain(task->tree->nextMark[i * 3], SPRITE_HIDDEN);
        task->tree->nextMark[i * 3 + 1] = Sprite_CreateMain(IMAGE_MARK_NEXT, 0, 0, 11, 0);
        Sprite_AddFlagsMain(task->tree->nextMark[i * 3 + 1], SPRITE_HIDDEN);
        task->tree->nextMark[i * 3 + 2] = Sprite_CreateMain(IMAGE_MARK_NEXT, 0, 0, 11, 0);
        Sprite_AddFlagsMain(task->tree->nextMark[i * 3 + 2], SPRITE_HIDDEN);
    }
}

/* 0x0228C3C8 One character for each stage in the own line. Without keep the last of them becomes the form that the Digimon
 * has and the selected one */
void DigivolutionScreen_CreateForms(DigivolutionTask *task, s32 keep)
{
    FormOffsets offset = sFormOffsets;
    s16 place;
    s32 i;
    s32 character;

    place = 0;
    for (i = 0; i < STAGES; i++) {
        task->tree->formX[i] = offset.pos[i * 2];
        task->tree->formY[i] = offset.pos[i * 2 + 1];
        if (task->tree->form[i] != SPECIES_NONE) {
            character = Species_GetCharacter(task->tree->form[i]);
            task->tree->formIcon[i] = Character_CreateMain(character, task->tree->x + task->tree->formX[i],
                                                           task->tree->y + task->tree->formY[i], i);
            if (i > 0) {
                Sprite_ClearFlagsMain(task->tree->formLine[i], SPRITE_HIDDEN);
            }
            Sprite_ClearFlagsMain(task->tree->formMark[i], SPRITE_HIDDEN);
            if (keep == 0) {
                task->currentIcon = task->tree->formIcon[i];
                task->selectedIcon = task->tree->formIcon[i];
                task->selectedSpecies = task->tree->form[i];
                task->treeChoice->row = place;
                place++;
            }
        } else {
            task->tree->formIcon[i] = NO_ICON;
        }
    }
}

/* 0x0228C560 The characters of the next forms at the selected form. If that one stands in the own line, all others that are
 * unfolded go away before, else only those behind it.
 * The y position passed to Character_CreateMain is made from the x offset: an original-game bug (DigivolutionScreen_PlaceTree
 * sets the right one afterwards) */
void DigivolutionScreen_CreateNextFormIcons(DigivolutionTask *task)
{
    NextFormOffsets offset = sNextFormOffsets;
    s32 i;
    Sprite *owner;
    s32 k;                      /* place in the offsets, and the sprite's id: counters of their own in the ROM */
    s32 id;
    s32 row;                    /* first the kind of the selected icon, then its next forms' first place */
    s32 rank;
    s32 character;              /* first the stage of the selected species, then the character of the next form */
    s32 species;

    species = task->selectedSpecies;
    row = DigivolutionScreen_GetSelectedKind(task);
    character = Species_GetStage(species);
    rank = Stage_GetRank(character) + 1;
    if (rank >= STAGES) {
        return;
    }
    if (row == KIND_LINE) {
        DigivolutionScreen_RemoveNextForms(task);
    } else if (row == KIND_NEXT) {
        DigivolutionScreen_RemoveNextFormsAfter(task, character);
    }
    owner = Character_GetMain(task->selectedIcon);
    row = rank * 3;
    for (i = 0, k = 0, id = row; i < NEXT_FORMS; i++, k += 2, id++) {
        if (task->tree->next[row + i] != SPECIES_NONE) {
            character = Species_GetCharacter(task->tree->next[row + i]);
            task->tree->nextX[row + i] = owner->x - task->tree->x + offset.pos[k];
            task->tree->nextY[row + i] = owner->y - task->tree->y + offset.pos[k + 1];
            task->tree->nextIcon[row + i] = Character_CreateMain(character, task->tree->x + task->tree->nextX[row + i],
                                                                 task->tree->y + task->tree->nextX[row + i],
                                                                 id + STAGES);
            task->tree->nextOwner[rank] = task->selectedIcon;
            if (rank > 0) {
                Sprite_ClearFlagsMain(task->tree->nextLine[row + i], SPRITE_HIDDEN);
                Sprite_ClearFlagsMain(task->tree->nextMark[row + i], SPRITE_HIDDEN);
            }
        } else {
            task->tree->nextIcon[row + i] = NO_ICON;
        }
    }
    if (task->tree->nextIcon[row] == NO_ICON && task->tree->nextIcon[row + 1] == NO_ICON
        && task->tree->nextIcon[row + 2] == NO_ICON) {
        task->tree->nextOwner[rank] = NO_ICON;
    }
}

/* 0x0228C7BC Takes all next forms out of the picture */
void DigivolutionScreen_RemoveNextForms(DigivolutionTask *task)
{
    s32 i;
    s32 j;

    for (i = 0; i < STAGES; i++) {
        for (j = 0; j < NEXT_FORMS; j++) {
            if (task->tree->nextIcon[i * 3 + j] != NO_ICON) {
                Character_RemoveMain(task->tree->nextIcon[i * 3 + j]);
                task->tree->nextIcon[i * 3 + j] = NO_ICON;
                Sprite_AddFlagsMain(task->tree->nextLine[i * 3 + j], SPRITE_HIDDEN);
                Sprite_AddFlagsMain(task->tree->nextMark[i * 3 + j], SPRITE_HIDDEN);
            }
        }
        task->tree->nextOwner[i] = NO_ICON;
    }
}

/* 0x0228C86C The same for the next forms above the given stage */
void DigivolutionScreen_RemoveNextFormsAfter(DigivolutionTask *task, s32 stage)
{
    s32 i;
    s32 j;

    for (i = (s16)(Stage_GetRank(stage) + 1); i < STAGES; i++) {
        for (j = 0; j < NEXT_FORMS; j++) {
            if (task->tree->nextIcon[i * 3 + j] != NO_ICON) {
                Character_RemoveMain(task->tree->nextIcon[i * 3 + j]);
                task->tree->nextIcon[i * 3 + j] = NO_ICON;
                Sprite_AddFlagsMain(task->tree->nextLine[i * 3 + j], SPRITE_HIDDEN);
                Sprite_AddFlagsMain(task->tree->nextMark[i * 3 + j], SPRITE_HIDDEN);
            }
        }
        task->tree->nextOwner[i] = NO_ICON;
    }
}

/* 0x0228C934 Puts all pictures of the tree where its scroll position wants them, and the balloon at the selected form */
void DigivolutionScreen_PlaceTree(DigivolutionTask *task)
{
    StagePictureOffsets offset = sStagePictureOffsets;
    Split32 x;
    Split32 y;
    Sprite *icon;
    Sprite *spr;
    Sprite *target;
    s32 i;
    s32 j;

    x.w = 0;
    y.w = 0;
    for (i = 0; i < STAGES; i++) {
        /* always true, here and below: the empty value is NO_ICON */
        if (task->tree->formIcon[i] != -1) {
            icon = Character_GetMain(task->tree->formIcon[i]);
            if (icon != 0) {
                spr = Sprite_GetMain(task->tree->formLine[i]);
                if (spr != 0) {
                    spr->x = task->tree->x + task->tree->formX[i] - 56;
                    spr->y = task->tree->y + task->tree->formY[i];
                    Sprite_SetPriorityMain(task->tree->formLine[i], 2);
                    Sprite_SetOrderMain(task->tree->formLine[i], 67);
                }
                spr = Sprite_GetMain(task->tree->formMark[i]);
                if (spr != 0) {
                    spr->x = task->tree->x + task->tree->formX[i] - 16;
                    spr->y = task->tree->y + task->tree->formY[i] - 8;
                    Sprite_SetPriorityMain(task->tree->formMark[i], 2);
                    Sprite_SetOrderMain(task->tree->formMark[i], 67);
                }
                icon->x = task->tree->x + task->tree->formX[i];
                icon->y = task->tree->y + task->tree->formY[i];
                icon->characterPriority = 2;
                icon->characterOrder = 64;
            }
        }
        for (j = 0; j < NEXT_FORMS; j++) {
            if (task->tree->nextIcon[i * 3 + j] != -1) {
                icon = Character_GetMain(task->tree->nextIcon[i * 3 + j]);
                if (icon != 0) {
                    spr = Sprite_GetMain(task->tree->nextLine[i * 3 + j]);
                    if (spr != 0) {
                        spr->x = task->tree->x + task->tree->nextX[i * 3 + j] - 16;
                        spr->y = task->tree->y + task->tree->nextY[i * 3 + j] + 8;
                        Sprite_SetPriorityMain(task->tree->nextLine[i * 3 + j], 2);
                        Sprite_SetOrderMain(task->tree->nextLine[i * 3 + j], 67);
                    }
                    spr = Sprite_GetMain(task->tree->nextMark[i * 3 + j]);
                    if (spr != 0) {
                        spr->x = task->tree->x + task->tree->nextX[i * 3 + j] - 16;
                        spr->y = task->tree->y + task->tree->nextY[i * 3 + j] - 8;
                        Sprite_SetPriorityMain(task->tree->nextMark[i * 3 + j], 2);
                        Sprite_SetOrderMain(task->tree->nextMark[i * 3 + j], 67);
                    }
                    icon->x = task->tree->x + task->tree->nextX[i * 3 + j];
                    icon->y = task->tree->y + task->tree->nextY[i * 3 + j];
                    icon->characterPriority = 2;
                    icon->characterOrder = 64;
                }
            }
        }
    }
    spr = Sprite_GetMain(task->tree->balloon);
    if (spr != 0) {
        target = Character_GetMain(task->selectedIcon);
        if (target != 0) {
            spr->x = target->x + 16;
            spr->y = target->y - 32;
            Sprite_ClearFlagsMain(task->tree->balloon, SPRITE_HIDDEN);
            DigivolutionScreen_UpdateName(task);
            if (task->tree->nameText != -1) {
                x.h.hi = spr->x + 8;
                y.h.hi = spr->y;
                SpriteText_SetPosition(task->tree->nameText, x, y);
            }
        }
    }
    for (i = 0; i < STAGES; i++) {
        spr = Sprite_GetMain(task->tree->stagePicture[i]);
        if (spr != 0) {
            spr->x = task->tree->stagesX + offset.pos[i * 2];
            spr->y = task->tree->stagesY + offset.pos[i * 2 + 1];
            Sprite_ClearFlagsMain(task->tree->stagePicture[i], SPRITE_HIDDEN);
        }
    }
}

/* 0x0228CDF4 The balloon gets the name of the selected form with the next calls of DigivolutionScreen_UpdateName */
void DigivolutionScreen_RequestName(DigivolutionTask *task)
{
    Tree *tree = task->tree;

    if (tree->nameState == 0) {
        tree->nameState = 10;
    }
}

/* 0x0228CE10 */
void DigivolutionScreen_DeleteName(DigivolutionTask *task)
{
    Tree *tree;

    tree = task->tree;
    if (tree->nameText == -1) {
        return;
    }
    SpriteText_DeleteMain(tree->nameText);
    tree = task->tree;
    tree->nameText = -1;
}

/* 0x0228CE40 Steps after a request: 10 deletes the old name, 11 writes the new one, 0 = nothing to do */
void DigivolutionScreen_UpdateName(DigivolutionTask *task)
{
    u16 *name;
    Sprite *balloon;

    switch (task->tree->nameState) {
    case 0:
        return;
    case 10:
        DigivolutionScreen_DeleteName(task);
        task->tree->nameState++;
        return;
    case 11:
        name = Species_GetName(task->selectedSpecies);
        balloon = Sprite_GetMain(task->tree->balloon);
        if (balloon == 0) {
            task->tree->nameState = 0;
            return;
        }
        task->tree->nameText = SpriteText_CreateMain(name, balloon->x + 8, balloon->y, 8, balloon->order - 1,
                                                     balloon->priority, FONT_DG, 0);
        task->tree->nameState = 0;
        return;
    }
}

/* 0x0228CF3C What the selected icon is: KIND_LINE, KIND_NEXT, -1 = nothing is selected */
s32 DigivolutionScreen_GetSelectedKind(DigivolutionTask *task)
{
    s32 i;
    s32 j;
    s32 icon;

    icon = task->selectedIcon;
    if (icon == NO_ICON) {
        return -1;
    }
    for (i = 0; i < STAGES; i++) {
        if (icon == task->tree->formIcon[i]) {
            return KIND_LINE;
        }
        for (j = 0; j < NEXT_FORMS; j++) {
            if (icon == task->tree->nextIcon[i * 3 + j]) {
                return KIND_NEXT;
            }
        }
    }
    return -1;
}

/* 0x0228CFBC Moves the tree, 6 pixels to the side and 4 up or down in a frame, until the selected form stands in the middle of
 * the screen or the tree is at its end: x goes from -256 to 0, y has only the upper end 0 */
void DigivolutionScreen_ScrollTree(DigivolutionTask *task)
{
    s32 doneX = 0;
    s32 doneY = 0;

    switch (task->scroll->state) {
    case 0:
        if (task->scroll->icon != task->selectedIcon) {
            task->scroll->icon = task->selectedIcon;
            task->scroll->state++;
        }
        break;
    case 1: {
        Sprite *character = Character_GetMain(task->scroll->icon);

        task->scroll->goalX = task->tree->x - (character->x - SCREEN_WIDTH / 2);
        task->scroll->goalY = task->tree->y - (character->y - SCREEN_HEIGHT / 2);
        task->scroll->speedX = (task->tree->x >= task->scroll->goalX) ? -6 : 6;
        task->scroll->speedY = (task->tree->y >= task->scroll->goalY) ? -4 : 4;
        task->scroll->state = 10;
        break;
    }
    case 10:
        task->tree->x += task->scroll->speedX;
        task->tree->y += task->scroll->speedY;
        if (task->scroll->speedX < 0 && (task->tree->x <= task->scroll->goalX || task->tree->x <= -256)) {
            if (task->tree->x <= -256) {
                task->tree->x = -256;
            } else {
                task->tree->x = task->scroll->goalX;
            }
            doneX = 1;
        } else if (task->scroll->speedX > 0) {
            if (!(task->tree->x < task->scroll->goalX && task->tree->x < 0)) {
                if (task->tree->x >= 0) {
                    task->tree->x = 0;
                } else {
                    task->tree->x = task->scroll->goalX;
                }
                doneX = 1;
            }
        }
        if (task->scroll->speedY < 0 && task->tree->y <= task->scroll->goalY) {
            task->tree->y = task->scroll->goalY;
            doneY = 1;
        } else if (task->scroll->speedY > 0) {
            if (!(task->tree->y < task->scroll->goalY && task->tree->y < 0)) {
                if (task->tree->y >= 0) {
                    task->tree->y = 0;
                } else {
                    task->tree->y = task->scroll->goalY;
                }
                doneY = 1;
            }
        }
        if (doneX && doneY) {
            task->scroll->state = 0;
        }
        break;
    }
    task->tree->stagesX = task->tree->x;
    task->tree->stagesY = 0;
}

/* 0x0228D218 Is the selected form one that the Digimon can digivolve into, if it meets the conditions? It must stand exactly
 * one stage higher, its record must name the Digimon's species as from, and it must hang at the icon of the Digimon's own
 * form */
u8 DigivolutionScreen_IsNextForm(DigivolutionTask *task)
{
    s32 ownRank;
    s32 rank;
    EvoData *record;

    ownRank = Stage_GetRank(Species_GetStage(task->digimon->species));
    rank = Stage_GetRank(Species_GetStage(task->selectedSpecies));
    Video_AllocForFrame(12);        /* nobody uses this memory */
    if (ownRank != rank - 1) {
        return 0;
    }
    record = Evolution_GetRecord(task->selectedSpecies);
    if (task->digimon->species != record->from) {
        return 0;
    }
    return task->currentIcon == task->tree->nextOwner[rank];
}

/* 0x0228D2A0 Is the selected species the one that the Digimon's species comes from? */
u8 DigivolutionScreen_IsPreviousForm(DigivolutionTask *task)
{
    s32 ownRank;
    s32 rank;
    EvoData *record;

    ownRank = Stage_GetRank(Species_GetStage(task->digimon->species));
    rank = Stage_GetRank(Species_GetStage(task->selectedSpecies));
    Video_AllocForFrame(12);        /* nobody uses this memory */
    if (ownRank != rank + 1) {
        return 0;
    }
    record = Evolution_GetRecord(task->digimon->species);
    return task->selectedSpecies == record->from;
}

/* 0x0228D30C May the Digimon digivolve into the selected species? Never while it is away for Wireless Training, as a DigiEgg
 * out of Matching or as the client of a quest. All three conditions must be met: EvoData.toCond of its own species, at the
 * place that the new species has in EvoData.to. A place without a condition holds a kind that is always met */
s32 DigivolutionScreen_MeetsDigivolveConditions(DigivolutionTask *task)
{
    u8 met[3];
    s32 i;

    if ((Digimon_GetFlags(task->digimon) & (DIGIMON_AWAY | DIGIMON_MATCHING_EGG)) != 0
        || task->digimon->id == QuestClient_Get()) {
        return 0;
    }
    for (i = 0; i < CONDITIONS; i++) {
        met[i] = DigivolutionScreen_MeetsDigivolveCondition(task, i);
    }
    if (met[0] != 0 && met[1] != 0 && met[2] != 0) {
        return 1;
    }
    return 0;
}

/* 0x0228D398 One of the three; number 0 to 2 */
s32 DigivolutionScreen_MeetsDigivolveCondition(DigivolutionTask *task, s16 number)
{
    return Digimon_MeetsDigivolveCondition(task->digimon, task->selectedSpecies, number);
}

/* 0x0228D3B4 May the Digimon degenerate into the selected species? Never in the three cases of the function above. The new
 * species must be EvoData.from of its own one, and all three EvoData.fromCond of its own species must be met */
s32 DigivolutionScreen_MeetsDegenerateConditions(DigivolutionTask *task)
{
    u8 met[3];
    s32 i;

    if ((Digimon_GetFlags(task->digimon) & (DIGIMON_AWAY | DIGIMON_MATCHING_EGG)) != 0
        || task->digimon->id == QuestClient_Get()) {
        return 0;
    }
    for (i = 0; i < CONDITIONS; i++) {
        met[i] = DigivolutionScreen_MeetsDegenerateCondition(task, i);
    }
    if (met[0] != 0 && met[1] != 0 && met[2] != 0) {
        return 1;
    }
    return 0;
}

/* 0x0228D440 One of the three; number 0 to 2 */
s32 DigivolutionScreen_MeetsDegenerateCondition(DigivolutionTask *task, s16 number)
{
    return Digimon_MeetsDegenerateCondition(task->digimon, task->selectedSpecies, number);
}

/* 0x0228D45C Can the Digimon degenerate into the selected form? Besides the conditions of
 * DigivolutionScreen_MeetsDegenerateConditions the form must stand exactly one stage lower and in the own line, not among the
 * next forms */
u8 DigivolutionScreen_CanDegenerate(DigivolutionTask *task)
{
    DigimonData *digimon;
    s32 ownRank;
    s32 rank;
    s32 i;

    if ((Digimon_GetFlags(task->digimon) & (DIGIMON_AWAY | DIGIMON_MATCHING_EGG)) != 0
        || task->digimon->id == QuestClient_Get()) {
        return 0;
    }
    digimon = task->digimon;
    ownRank = Stage_GetRank(Species_GetStage(digimon->species));
    rank = Stage_GetRank(Species_GetStage(task->selectedSpecies));
    if (ownRank <= rank) {
        return 0;
    }
    if (ownRank != rank + 1) {
        return 0;
    }
    for (i = 0; i < STAGES; i++) {
        if (task->selectedIcon == task->tree->formIcon[i]) {
            return DigivolutionScreen_MeetsDegenerateConditions(task) != 0;
        }
    }
    return 0;
}

/* 0x0228D514 Fills the two windows of the sub screen: left the Digimon now, right as the selected form. If it can change into
 * that one directly, a copy of the Digimon makes the change (without the conditions in the case of a digivolution); for any
 * other form a new Digimon of that species is shown */
void DigivolutionScreen_OpenFormPanels(DigivolutionTask *task)
{
    u8 newTrait[4];             /* not used */
    FormPanelSetup setup;

    setup.window = task->currentWindow;
    setup.x = 1;
    setup.y = 3;
    setup.digimon = task->digimon;
    setup.hpLabelPalette = 13;
    setup.iconPalette = 14;
    setup.gaugePalette = 5;
    setup.priority = 1;
    setup.bg = 0;
    setup.tile = 0;
    setup.flags = DRAW_SUB;
    FormPanel_Open(PANEL_CURRENT, &setup);
    setup.window = task->selectedWindow;
    setup.x = 1;
    setup.y = 3;
    if (task->currentIcon == task->selectedIcon) {
        setup.digimon = task->digimon;
    } else if (DigivolutionScreen_IsNextForm(task) != 0) {
        memcpy(&task->tree->preview, task->digimon, sizeof(DigimonData));
        Digimon_Digivolve(&task->tree->preview, task->selectedSpecies, newTrait);
        setup.digimon = &task->tree->preview;
        *(Name *)setup.digimon->name = *(Name *)Species_GetName(task->selectedSpecies);
    } else if (DigivolutionScreen_CanDegenerate(task) != 0) {
        memcpy(&task->tree->preview, task->digimon, sizeof(DigimonData));
        Digimon_Degenerate(&task->tree->preview, task->selectedSpecies, newTrait);
        setup.digimon = &task->tree->preview;
        *(Name *)setup.digimon->name = *(Name *)Species_GetName(task->selectedSpecies);
    } else {
        Digimon_Init(task->selectedSpecies, &task->tree->preview);
        task->tree->preview.expCurve = 0xff;
        task->tree->preview.personality = 0xff;
        setup.digimon = &task->tree->preview;
    }
    setup.hpLabelPalette = 13;
    setup.iconPalette = 14;
    setup.gaugePalette = 5;
    setup.priority = 1;
    setup.bg = 0;
    setup.tile = 41;
    setup.flags = DRAW_SUB;
    FormPanel_Open(PANEL_SELECTED, &setup);
    task->tree->currentTitle = Sprite_CreateSub(IMAGE_CURRENT_DIGIMON, 0, 0, 12, 0);
    task->tree->selectedTitle = Sprite_CreateSub(IMAGE_SELECTED_DIGIMON, 0, 0, 12, 0);
    task->tree->selectedStatsTitle = Sprite_CreateSub(IMAGE_SELECTED_DIGIMON_2, 0, 0, 12, 0);
    Sprite_AddFlagsSub(task->tree->selectedStatsTitle, SPRITE_HIDDEN);
    task->tree->currentPicture = Character_CreateSub(Species_GetCharacter(task->digimon->species), 0, 0, PANEL_CURRENT);
    task->tree->selectedPicture = Character_CreateSub(Species_GetCharacter(task->selectedSpecies), 0, 0, PANEL_SELECTED);
    task->tree->okPicture = Sprite_CreateSub(IMAGE_SIGN_OK, 0, 0, 10, 0);
    Sprite_AddFlagsSub(task->tree->okPicture, SPRITE_HIDDEN);
    task->tree->ngPicture = Sprite_CreateSub(IMAGE_NG, 0, 0, 10, 0);
    Sprite_AddFlagsSub(task->tree->ngPicture, SPRITE_HIDDEN);
}

/* 0x0228D870 Another form was selected: fills the right window again as DigivolutionScreen_OpenFormPanels does. "OK!" or
 * "NG..." appears only for a form that the Digimon could change into directly */
void DigivolutionScreen_ShowSelectedForm(DigivolutionTask *task)
{
    u8 newTrait[4];             /* not used */
    DigimonData *digimon;

    if (task->currentIcon == task->selectedIcon) {
        digimon = task->digimon;
    } else if (DigivolutionScreen_IsNextForm(task) != 0) {
        memcpy(&task->tree->preview, task->digimon, sizeof(DigimonData));
        Digimon_Digivolve(&task->tree->preview, task->selectedSpecies, newTrait);
        digimon = &task->tree->preview;
        *(Name *)digimon->name = *(Name *)Species_GetName(task->selectedSpecies);
    } else if (DigivolutionScreen_CanDegenerate(task) != 0) {
        memcpy(&task->tree->preview, task->digimon, sizeof(DigimonData));
        Digimon_Degenerate(&task->tree->preview, task->selectedSpecies, newTrait);
        digimon = &task->tree->preview;
        *(Name *)digimon->name = *(Name *)Species_GetName(task->selectedSpecies);
    } else {
        Digimon_Init(task->selectedSpecies, &task->tree->preview);
        task->tree->preview.expCurve = 0xff;
        task->tree->preview.personality = 0xff;
        digimon = &task->tree->preview;
    }
    FormPanel_SetDigimon(PANEL_SELECTED, digimon);
    Character_CreateAtSub(Species_GetCharacter(task->selectedSpecies), 0, 0, 1, task->tree->selectedPicture);
    DigivolutionScreen_DrawConditions(task);
    if (DigivolutionScreen_IsNextForm(task) != 0) {
        if (DigivolutionScreen_MeetsDigivolveConditions(task) != 0) {
            Sprite_ClearFlagsSub(task->tree->okPicture, SPRITE_HIDDEN);
            Sprite_AddFlagsSub(task->tree->ngPicture, SPRITE_HIDDEN);
        } else {
            Sprite_AddFlagsSub(task->tree->okPicture, SPRITE_HIDDEN);
            Sprite_ClearFlagsSub(task->tree->ngPicture, SPRITE_HIDDEN);
        }
    } else if (DigivolutionScreen_IsPreviousForm(task) != 0) {
        if (DigivolutionScreen_MeetsDegenerateConditions(task) != 0) {
            Sprite_ClearFlagsSub(task->tree->okPicture, SPRITE_HIDDEN);
            Sprite_AddFlagsSub(task->tree->ngPicture, SPRITE_HIDDEN);
        } else {
            Sprite_AddFlagsSub(task->tree->okPicture, SPRITE_HIDDEN);
            Sprite_ClearFlagsSub(task->tree->ngPicture, SPRITE_HIDDEN);
        }
    } else {
        Sprite_AddFlagsSub(task->tree->okPicture, SPRITE_HIDDEN);
        Sprite_AddFlagsSub(task->tree->ngPicture, SPRITE_HIDDEN);
    }
}

/* 0x0228DAFC The sprites and characters of the two windows follow them */
void DigivolutionScreen_PlaceSubSprites(DigivolutionTask *task)
{
    Window *current;
    Window *selected;
    Sprite *s;

    if (task->currentWindow == NO_WINDOW || task->selectedWindow == NO_WINDOW) {
        return;
    }
    current = Window_Get(task->currentWindow);
    selected = Window_Get(task->selectedWindow);
    s = Sprite_GetSub(task->tree->currentTitle);
    if (s != 0) {
        s->x = (current->x + 5) * 8;
        s->y = (current->y + 1) * 8;
    }
    s = Character_GetSub(task->tree->currentPicture);
    if (s != 0) {
        s->x = (current->x + 3) * 8;
        s->y = (current->y + 3) * 8;
        s->characterPriority = 1;
    }
    s = Sprite_GetSub(task->tree->selectedTitle);
    if (s != 0) {
        s->x = (selected->x + 1) * 8;
        s->y = (selected->y + 1) * 8;
    }
    s = Sprite_GetSub(task->tree->selectedStatsTitle);
    if (s != 0) {
        s->x = (selected->x + 1) * 8;
        s->y = (selected->y + 1) * 8;
    }
    s = Character_GetSub(task->tree->selectedPicture);
    if (s != 0) {
        s->x = (selected->x + 12) * 8;
        s->y = (selected->y + 3) * 8;
        s->characterPriority = 1;
    }
    s = Sprite_GetSub(task->tree->okPicture);
    if (s != 0) {
        s->x = (selected->x + 10) * 8;
        s->y = (selected->y + 1) * 8;
    }
    s = Sprite_GetSub(task->tree->ngPicture);
    if (s != 0) {
        s->x = (selected->x + 10) * 8;
        s->y = (selected->y + 1) * 8;
    }
}

/* 0x0228DCAC The five stats in both windows, before and after the change that the question asks about; higher ones red, lower ones
 * cyan. back: 1 = degeneration */
void DigivolutionScreen_OpenStatPanels(DigivolutionTask *task, s32 back)
{
    u8 newTrait[4];             /* not used */
    FormStatsSetup setup;

    setup.window = task->currentWindow;
    setup.x = 1;
    setup.y = 8;
    setup.digimon = task->digimon;
    setup.labelPalette = 11;
    setup.change[STAT_ATTACK] = CHANGE_NONE;
    setup.change[STAT_DEFENSE] = CHANGE_NONE;
    setup.change[STAT_SPIRIT] = CHANGE_NONE;
    setup.change[STAT_SPEED] = CHANGE_NONE;
    setup.change[STAT_APTITUDE] = CHANGE_NONE;
    setup.priority = 1;
    setup.bg = 0;
    setup.tile = 82;
    setup.flags = DRAW_SUB | DRAW_RIGHT;
    FormStats_Open(PANEL_CURRENT, &setup);
    setup.window = task->selectedWindow;
    setup.x = 1;
    setup.y = 8;
    if (task->currentIcon == task->selectedIcon) {
        setup.digimon = task->digimon;
    } else {
        memcpy(&task->tree->preview, task->digimon, sizeof(DigimonData));
        if (back != 0) {
            Digimon_Degenerate(&task->tree->preview, task->selectedSpecies, newTrait);
            *(Name *)task->tree->preview.name = *(Name *)Species_GetName(task->selectedSpecies);
        } else {
            Digimon_Digivolve(&task->tree->preview, task->selectedSpecies, newTrait);
            *(Name *)task->tree->preview.name = *(Name *)Species_GetName(task->selectedSpecies);
        }
        setup.digimon = &task->tree->preview;
    }
    setup.labelPalette = 11;
    if (setup.digimon->stat[STAT_ATTACK] > task->digimon->stat[STAT_ATTACK]) {
        setup.change[STAT_ATTACK] = CHANGE_HIGHER;
    } else if (setup.digimon->stat[STAT_ATTACK] < task->digimon->stat[STAT_ATTACK]) {
        setup.change[STAT_ATTACK] = CHANGE_LOWER;
    } else {
        setup.change[STAT_ATTACK] = CHANGE_NONE;
    }
    if (setup.digimon->stat[STAT_DEFENSE] > task->digimon->stat[STAT_DEFENSE]) {
        setup.change[STAT_DEFENSE] = CHANGE_HIGHER;
    } else if (setup.digimon->stat[STAT_DEFENSE] < task->digimon->stat[STAT_DEFENSE]) {
        setup.change[STAT_DEFENSE] = CHANGE_LOWER;
    } else {
        setup.change[STAT_DEFENSE] = CHANGE_NONE;
    }
    if (setup.digimon->stat[STAT_SPIRIT] > task->digimon->stat[STAT_SPIRIT]) {
        setup.change[STAT_SPIRIT] = CHANGE_HIGHER;
    } else if (setup.digimon->stat[STAT_SPIRIT] < task->digimon->stat[STAT_SPIRIT]) {
        setup.change[STAT_SPIRIT] = CHANGE_LOWER;
    } else {
        setup.change[STAT_SPIRIT] = CHANGE_NONE;
    }
    if (setup.digimon->stat[STAT_SPEED] > task->digimon->stat[STAT_SPEED]) {
        setup.change[STAT_SPEED] = CHANGE_HIGHER;
    } else if (setup.digimon->stat[STAT_SPEED] < task->digimon->stat[STAT_SPEED]) {
        setup.change[STAT_SPEED] = CHANGE_LOWER;
    } else {
        setup.change[STAT_SPEED] = CHANGE_NONE;
    }
    if (setup.digimon->aptitude > task->digimon->aptitude) {
        setup.change[STAT_APTITUDE] = CHANGE_HIGHER;
    } else if (setup.digimon->aptitude < task->digimon->aptitude) {
        setup.change[STAT_APTITUDE] = CHANGE_LOWER;
    } else {
        setup.change[STAT_APTITUDE] = CHANGE_NONE;
    }
    setup.priority = 1;
    setup.bg = 0;
    setup.tile = 112;
    setup.flags = DRAW_SUB | DRAW_RIGHT;
    FormStats_Open(PANEL_SELECTED, &setup);
    Sprite_ClearFlagsSub(task->tree->currentTitle, SPRITE_HIDDEN);
    if (back == 0) {
        Sprite_AddFlagsSub(task->tree->selectedTitle, SPRITE_HIDDEN);
        Sprite_ClearFlagsSub(task->tree->selectedStatsTitle, SPRITE_HIDDEN);
    }
}

/* 0x0228DF88 Writes the conditions of the way to the selected form into the right window: white if the Digimon meets the
 * condition, else grey; for a form that it cannot change into directly all are grey. The third one takes its height from the
 * second one's line count: an original-game bug (when the second condition is empty, lines1 was never set) */
void DigivolutionScreen_DrawConditions(DigivolutionTask *task)
{
    Tree *tree;
    Text *text;
    Text *text1;
    u16 *letters;
    s32 y;                      /* in lines of the texts */
    s32 lines;
    s32 lines1;

    Window_FillText(task->selectedWindow, 1, 7, 13, 8, 0);
    Window_Redraw(task->selectedWindow);

    tree = task->tree;
    if (tree->conditionTexts[0].width != 0 && tree->conditionTexts[0].height != 0) {
        Text_Free(&tree->conditionTexts[0]);
        memset(&task->tree->conditionTexts[0], 0, sizeof(Text));
    }
    tree = task->tree;
    if (tree->conditionTexts[1].width != 0 && tree->conditionTexts[1].height != 0) {
        Text_Free(&tree->conditionTexts[1]);
        memset(&task->tree->conditionTexts[1], 0, sizeof(Text));
    }
    tree = task->tree;
    if (tree->conditionTexts[2].width != 0 && tree->conditionTexts[2].height != 0) {
        Text_Free(&tree->conditionTexts[2]);
        memset(&task->tree->conditionTexts[2], 0, sizeof(Text));
    }

    /* the first condition */
    y = 0;
    text = &task->tree->conditionTexts[0];
    if (DigivolutionScreen_MeetsDigivolveCondition(task, 0) || DigivolutionScreen_MeetsDegenerateCondition(task, 0)) {
        Text_StartWhite();
    } else {
        Text_StartGrey();
    }
    letters = DigivolutionScreen_GetConditionText(task, 0);
    if (letters != 0 && *letters != LETTER_END) {
        lines = Text_CountLines(letters);
        text->bg = 0;
        text->tile = 83;
        text->font = FONT_00;
        text->width = 13;
        text->height = lines * 2;
        text->buffer = Video_AllocForFrame(lines * (13 * 2 * 32));
        text->map = Video_AllocForFrame(lines * (13 * 2 * 2));
        text->flags = DRAW_SUB;
        Text_Init(text);
        Text_Draw(text, letters, 0, TEXT_NO_LIMIT);
        Text_ShowInWindow(text, 1, 7, task->selectedWindow);
        y += lines;
    }
    if (DigivolutionScreen_MeetsDigivolveCondition(task, 0) || DigivolutionScreen_MeetsDegenerateCondition(task, 0)) {
        Text_EndWhite();
    } else {
        Text_EndGrey();
    }

    /* the second */
    tree = task->tree;
    text1 = &tree->conditionTexts[1];
    if (DigivolutionScreen_MeetsDigivolveCondition(task, 1) || DigivolutionScreen_MeetsDegenerateCondition(task, 1)) {
        Text_StartWhite();
    } else {
        Text_StartGrey();
    }
    letters = DigivolutionScreen_GetConditionText(task, 1);
    if (letters != 0 && *letters != LETTER_END) {
        lines1 = Text_CountLines(letters);
        text1->bg = 0;
        text1->tile = y * 13 * 2 + 83;
        text1->font = FONT_00;
        text1->width = 13;
        text1->height = lines1 * 2;
        text1->buffer = Video_AllocForFrame(lines1 * (13 * 2 * 32));
        text1->map = Video_AllocForFrame(lines1 * (13 * 2 * 2));
        text1->flags = DRAW_SUB;
        Text_Init(text1);
        Text_Draw(text1, letters, 0, TEXT_NO_LIMIT);
        Text_ShowInWindow(text1, 1, y * 2 + 7, task->selectedWindow);
        y += lines1;
    }
    if (DigivolutionScreen_MeetsDigivolveCondition(task, 1) || DigivolutionScreen_MeetsDegenerateCondition(task, 1)) {
        Text_EndWhite();
    } else {
        Text_EndGrey();
    }

    /* the third */
    tree = task->tree;
    text = &tree->conditionTexts[2];
    if (DigivolutionScreen_MeetsDigivolveCondition(task, 2) || DigivolutionScreen_MeetsDegenerateCondition(task, 2)) {
        Text_StartWhite();
    } else {
        Text_StartGrey();
    }
    letters = DigivolutionScreen_GetConditionText(task, 2);
    if (letters != 0 && *letters != LETTER_END) {
        lines = Text_CountLines(letters);
        text->bg = 0;
        text->tile = y * 13 * 2 + 83;
        text->font = FONT_00;
        text->width = 13;
        text->height = lines1 * 2;             /* original bug: must be lines */
        text->buffer = Video_AllocForFrame(lines * (13 * 2 * 32));
        text->map = Video_AllocForFrame(lines * (13 * 2 * 2));
        text->flags = DRAW_SUB;
        Text_Init(text);
        Text_Draw(text, letters, 0, TEXT_NO_LIMIT);
        Text_ShowInWindow(text, 1, y * 2 + 7, task->selectedWindow);
    }
    if (DigivolutionScreen_MeetsDigivolveCondition(task, 2) || DigivolutionScreen_MeetsDegenerateCondition(task, 2)) {
        Text_EndWhite();
    } else {
        Text_EndGrey();
    }

    Sprite_ClearFlagsSub(task->tree->currentTitle, SPRITE_HIDDEN);
    Sprite_ClearFlagsSub(task->tree->selectedTitle, SPRITE_HIDDEN);
    Sprite_AddFlagsSub(task->tree->selectedStatsTitle, SPRITE_HIDDEN);
}

/* is this the species that is selected in the tree? */
static inline BOOL IsSelected(const DigivolutionTask *task, const s32 species)
{
    return species == task->selectedSpecies;
}

/* 0x0228E438 The text of condition number (0 to 2) of the way to the selected species, 0 = none. Which way: a form of the same
 * or a higher stage is reached by digivolution from the form in front of it (toCond of that record, at the place where the
 * species stands in to). For a form of a lower stage the line is followed down from the Digimon's own species to the form that
 * comes from the selected one, and its fromCond count; when the selected form does not stand in this line, the toCond of its
 * own form in front are shown. The texts of the kinds, notice texts 1 to 24: LV; experience DRG, BST, AQN, BRD, INS, MAC, DRK,
 * HOL, EX (all); ATK, DEF, SPD, SPT; MinAPT; STRESS (two kinds); friendship (two kinds); an item; a species owned now or owned
 * once; hours of play time. EVO_NOTHING has an empty text and EVO_ALWAYS none. */
u16 *DigivolutionScreen_GetConditionText(DigivolutionTask *task, s32 number)
{
    s32 i;
    s32 species;
    s32 rank = Stage_GetRank(Species_GetStage(task->selectedSpecies));
    EvoData *record;
    EvoCond *cond;
    u16 *text;

    if (rank >= Stage_GetRank(Species_GetStage(task->digimon->species))) {
        species = ((EvoData *)Evolution_GetRecord(task->selectedSpecies))->from;
    } else {
        species = task->digimon->species;
        for (i = 0; i < STAGES; i++) {
            record = Evolution_GetRecord(species);
            if (IsSelected(task, record->from)) {
                break;
            }
            species = record->from;
        }
        if (i == STAGES) {
            species = ((EvoData *)Evolution_GetRecord(task->selectedSpecies))->from;
        }
    }

    record = Evolution_GetRecord(species);
    cond = 0;
    for (i = 0; i < NEXT_FORMS; i++) {
        if (task->selectedSpecies == record->to[i]) {
            cond = &record->toCond[i][number];
            task->forward = 1;
            break;
        }
    }
    if (record->from == task->selectedSpecies) {
        cond = &record->fromCond[number];
        task->forward = 0;
    }
    if (cond == 0) {
        return 0;
    }

    switch (cond->kind) {
    case EVO_NOTHING:
        return Text_GetNotice(cond->kind, 0, 0, 0);
    case EVO_LEVEL:
        text = Video_AllocForFrame(6);
        Text_FromNumber(cond->value, 2, text, 0);
        return Text_GetNotice(cond->kind, text, 0, 0);
    case EVO_EXP_DRAGON:
        text = Video_AllocForFrame(14);
        Text_FromNumber(cond->value, 6, text, 0);
        return Text_GetNotice(cond->kind, text, 0, 0);
    case EVO_EXP_BEAST:
        text = Video_AllocForFrame(14);
        Text_FromNumber(cond->value, 6, text, 0);
        return Text_GetNotice(cond->kind, text, 0, 0);
    case EVO_EXP_AQUAN:
        text = Video_AllocForFrame(14);
        Text_FromNumber(cond->value, 6, text, 0);
        return Text_GetNotice(cond->kind, text, 0, 0);
    case EVO_EXP_BIRD:
        text = Video_AllocForFrame(14);
        Text_FromNumber(cond->value, 6, text, 0);
        return Text_GetNotice(cond->kind, text, 0, 0);
    case EVO_EXP_INSECT_PLANT:
        text = Video_AllocForFrame(14);
        Text_FromNumber(cond->value, 6, text, 0);
        return Text_GetNotice(cond->kind, text, 0, 0);
    case EVO_EXP_MACHINE:
        text = Video_AllocForFrame(14);
        Text_FromNumber(cond->value, 6, text, 0);
        return Text_GetNotice(cond->kind, text, 0, 0);
    case EVO_EXP_DARK:
        text = Video_AllocForFrame(14);
        Text_FromNumber(cond->value, 6, text, 0);
        return Text_GetNotice(cond->kind, text, 0, 0);
    case EVO_EXP_HOLY:
        text = Video_AllocForFrame(14);
        Text_FromNumber(cond->value, 6, text, 0);
        return Text_GetNotice(cond->kind, text, 0, 0);
    case EVO_EXP_ALL:
        text = Video_AllocForFrame(14);
        Text_FromNumber(cond->value, 6, text, 0);
        return Text_GetNotice(cond->kind, text, 0, 0);
    case EVO_ATTACK:
        text = Video_AllocForFrame(8);
        Text_FromNumber(cond->value, 3, text, 0);
        return Text_GetNotice(cond->kind, text, 0, 0);
    case EVO_DEFENSE:
        text = Video_AllocForFrame(8);
        Text_FromNumber(cond->value, 3, text, 0);
        return Text_GetNotice(cond->kind, text, 0, 0);
    case EVO_SPIRIT:
        text = Video_AllocForFrame(8);
        Text_FromNumber(cond->value, 3, text, 0);
        return Text_GetNotice(cond->kind, text, 0, 0);
    case EVO_APTITUDE:
        text = Video_AllocForFrame(8);
        Text_FromNumber(cond->value, 3, text, 0);
        return Text_GetNotice(cond->kind, text, 0, 0);
    case EVO_STRESS_A:
    case EVO_STRESS_B:
        text = Video_AllocForFrame(8);
        Text_FromNumber(cond->value, 3, text, 0);
        return Text_GetNotice(cond->kind, text, 0, 0);
    case EVO_FRIENDSHIP:
    case EVO_FRIENDSHIP_MAX:
        text = Video_AllocForFrame(8);
        Text_FromNumber(cond->value, 3, text, 0);
        return Text_GetNotice(cond->kind, text, 0, 0);
    case EVO_ITEM:
        return Text_GetNotice(cond->kind, Item_GetName(cond->value), 0, 0);
    case EVO_OWNS_SPECIES:
        return Text_GetNotice(cond->kind, Species_GetName(cond->value), 0, 0);
    case EVO_OWNED_SPECIES:
        return Text_GetNotice(cond->kind, Species_GetName(cond->value), 0, 0);
    case EVO_ALWAYS:
        return 0;
    case EVO_PLAY_TIME:
        text = Video_AllocForFrame(6);
        Text_FromNumber(cond->value, 2, text, 0);
        return Text_GetNotice(cond->kind, text, 0, 0);
    case EVO_SPEED:
        text = Video_AllocForFrame(8);
        Text_FromNumber(cond->value, 3, text, 0);
        return Text_GetNotice(cond->kind, text, 0, 0);
    }
    return 0;
}

/* 0x0228EAEC Takes the texts of the three conditions out of the right window */
void DigivolutionScreen_ClearConditions(DigivolutionTask *task)
{
    if (task->tree->conditionTexts[0].width != 0 && task->tree->conditionTexts[0].height != 0) {
        Text_Free(&task->tree->conditionTexts[0]);
        memset(&task->tree->conditionTexts[0], 0, sizeof(Text));
    }
    if (task->tree->conditionTexts[1].width != 0 && task->tree->conditionTexts[1].height != 0) {
        Text_Free(&task->tree->conditionTexts[1]);
        memset(&task->tree->conditionTexts[1], 0, sizeof(Text));
    }
    if (task->tree->conditionTexts[2].width != 0 && task->tree->conditionTexts[2].height != 0) {
        Text_Free(&task->tree->conditionTexts[2]);
        memset(&task->tree->conditionTexts[2], 0, sizeof(Text));
    }
    Window_FillText(task->selectedWindow, 1, 7, 13, 8, 0);
    Window_Redraw(task->selectedWindow);
}

/* 0x0228EBEC "Check Digimon that can Digivolve or Degenerate" in the title window of the sub screen */
void DigivolutionScreen_ShowHelp(void)
{
    Text text;
    u16 *letters;

    letters = Help_GetText(HELP_TEXT_ROUTE);
    Text_StartWhite();
    text.bg = 0;
    text.tile = 0x380;
    text.font = FONT_00;
    text.width = 20;
    text.height = 4;
    text.buffer = Video_AllocForFrame(text.width * text.height * 32);
    text.map = Video_AllocForFrame(text.width * text.height * 2);
    text.flags = DRAW_SUB;
    Text_Init(&text);
    Text_Draw(&text, letters, 0, TEXT_NO_LIMIT);
    Text_ShowOnBackground(9, 2, &text);
    if (text.width != 0 && text.height != 0) {
        Text_Free(&text);
        __builtin__clear(&text, sizeof(text));
    }
    Text_EndWhite();
}

/* 0x0228ECD4 Opens the panel with name, level, HP and MP in a window; nothing happens if that place is in use */
void FormPanel_Open(s32 index, FormPanelSetup *setup)
{
    FormPanel *panel;
    Window *pos;
    Gauge *gauge;
    s32 hp;
    s32 hpMax;
    s32 mp;
    s32 mpMax;

    if (gDigivolution.task == 0) {
        return;
    }
    panel = &gDigivolution.task->tree->formPanels[index];
    if (panel->flags & PANEL_IN_USE) {
        return;
    }
    panel->window = setup->window;
    panel->flags = PANEL_IN_USE | PANEL_REDRAW;
    panel->x = setup->x;
    panel->y = setup->y;
    panel->digimon = setup->digimon;
    panel->hpLabelPalette = setup->hpLabelPalette;
    panel->iconPalette = setup->iconPalette;
    panel->gaugePalette = setup->gaugePalette;
    panel->priority = setup->priority;
    panel->bg = setup->bg;
    panel->tile = setup->tile;
    panel->drawFlags = setup->flags;
    panel->tileCount = 41;
    memset(&panel->text[0], 0, sizeof(Text));
    memset(&panel->text[1], 0, sizeof(Text));
    memset(&panel->text[2], 0, sizeof(Text));
    memset(&panel->text[3], 0, sizeof(Text));
    pos = Window_Get(panel->window);
    if (panel->drawFlags & DRAW_SUB) {
        panel->hpLabelSprite = Sprite_CreateSub(IMAGE_HP_LABELS, (pos->x + panel->x) * 8, (pos->y + (panel->y + 1)) * 8,
                                                panel->hpLabelPalette, 0);
        Sprite_SetPrioritySub(panel->hpLabelSprite, panel->priority);
        Sprite_AddFlagsSub(panel->hpLabelSprite, SPRITE_HIDDEN);
        panel->familyIcon = Family_CreateIconSub(0, (pos->x + panel->x) * 8, (pos->y + (panel->y + 6)) * 8,
                                                 panel->iconPalette, NEW_SPRITE);
        Sprite_SetPrioritySub(panel->familyIcon, panel->priority);
        Sprite_AddFlagsSub(panel->familyIcon, SPRITE_HIDDEN);
    } else {
        panel->hpLabelSprite = Sprite_CreateMain(IMAGE_HP_LABELS, (pos->x + panel->x) * 8, (pos->y + (panel->y + 1)) * 8,
                                                 panel->hpLabelPalette, 0);
        Sprite_SetPriorityMain(panel->hpLabelSprite, panel->priority);
        Sprite_AddFlagsMain(panel->hpLabelSprite, SPRITE_HIDDEN);
        panel->familyIcon = Family_CreateIconMain(0, (pos->x + panel->x) * 8, (pos->y + (panel->y + 6)) * 8,
                                                  panel->iconPalette, NEW_SPRITE);
        Sprite_SetPriorityMain(panel->familyIcon, panel->priority);
        Sprite_AddFlagsMain(panel->familyIcon, SPRITE_HIDDEN);
    }
    panel->hpGauge.kind = 0;
    panel->hpGauge.bg = panel->bg;
    panel->hpGauge.tile = panel->tile + 27;
    panel->hpGauge.palette = panel->gaugePalette;
    panel->hpGauge.backColor = 0;
    panel->hpGauge.width = 4;
    hp = 0;
    if (panel->digimon != 0) {
        hp = panel->digimon->hp;
    }
    panel->hpGauge.value = hp;
    panel->hpGauge.value2 = 0;
    hpMax = 0;
    if (panel->digimon != 0) {
        hpMax = panel->digimon->hpMax;
    }
    panel->hpGauge.max = hpMax;
    if (panel->drawFlags & DRAW_SUB) {
        Gauge_InitSub(&panel->hpGauge);
    } else {
        Gauge_InitMain(&panel->hpGauge);
    }
    panel->mpGauge.kind = 1;
    gauge = &panel->mpGauge;
    gauge->bg = panel->bg;
    gauge->tile = panel->tile + 38;
    gauge->palette = panel->gaugePalette;
    gauge->backColor = 0;
    gauge->width = 4;
    mp = 0;
    if (panel->digimon != 0) {
        mp = panel->digimon->mp;
    }
    gauge->value = mp;
    gauge->value2 = 0;
    mpMax = 0;
    if (panel->digimon != 0) {
        mpMax = panel->digimon->mpMax;
    }
    gauge->max = mpMax;
    if (panel->drawFlags & DRAW_SUB) {
        Gauge_InitSub(gauge);
    } else {
        Gauge_InitMain(gauge);
    }
}

/* 0x0228EFFC Shows another Digimon in an open panel */
void FormPanel_SetDigimon(s16 index, DigimonData *digimon)
{
    FormPanel *panel;
    s32 hp;
    s32 hpMax;
    s32 mpMax;
    Gauge *gauge;
    s32 mp;

    if (gDigivolution.task == 0) {
        return;
    }
    panel = &gDigivolution.task->tree->formPanels[index];
    if ((panel->flags & PANEL_IN_USE) == 0) {
        return;
    }
    panel->flags |= PANEL_REDRAW;
    panel->digimon = digimon;
    panel->hpGauge.kind = 0;
    panel->hpGauge.bg = panel->bg;
    panel->hpGauge.tile = panel->tile + 27;
    panel->hpGauge.palette = panel->gaugePalette;
    panel->hpGauge.backColor = 0;
    panel->hpGauge.width = 4;
    hp = 0;
    if (panel->digimon != 0) {
        hp = panel->digimon->hp;
    }
    panel->hpGauge.value = hp;
    panel->hpGauge.value2 = 0;
    hpMax = 0;
    if (panel->digimon != 0) {
        hpMax = panel->digimon->hpMax;
    }
    panel->hpGauge.max = hpMax;
    panel->mpGauge.kind = 1;
    gauge = &panel->mpGauge;
    gauge->bg = panel->bg;
    gauge->tile = panel->tile + 38;
    gauge->palette = panel->gaugePalette;
    gauge->backColor = 0;
    gauge->width = 4;
    mp = 0;
    if (panel->digimon != 0) {
        mp = panel->digimon->mp;
    }
    gauge->value = mp;
    gauge->value2 = 0;
    mpMax = 0;
    if (panel->digimon != 0) {
        mpMax = panel->digimon->mpMax;
    }
    gauge->max = mpMax;
}

/* 0x0228F0F4 In every frame: the sprites of the panels follow their windows, and a panel with PANEL_REDRAW is written again */
void FormPanel_UpdateAll(void)
{
    FormPanel *panel;
    Sprite *p;
    Window *w;
    u16 *letters;
    DigimonData *digimon;
    s32 i;

    if (gDigivolution.task == NULL) {
        return;
    }
    for (i = 0; i < PANELS; i++) {
        panel = &gDigivolution.task->tree->formPanels[i];
        if (panel->flags & PANEL_IN_USE) {
            if (panel->digimon == 0) {
                if (panel->drawFlags & DRAW_SUB) {
                    Sprite_AddFlagsSub(panel->hpLabelSprite, SPRITE_HIDDEN);
                    Sprite_AddFlagsSub(panel->familyIcon, SPRITE_HIDDEN);
                } else {
                    Sprite_AddFlagsMain(panel->hpLabelSprite, SPRITE_HIDDEN);
                    Sprite_AddFlagsMain(panel->familyIcon, SPRITE_HIDDEN);
                }
            } else {
                if (panel->drawFlags & DRAW_SUB) {
                    Sprite_ClearFlagsSub(panel->hpLabelSprite, SPRITE_HIDDEN);
                    Sprite_ClearFlagsSub(panel->familyIcon, SPRITE_HIDDEN);
                } else {
                    Sprite_ClearFlagsMain(panel->hpLabelSprite, SPRITE_HIDDEN);
                    Sprite_ClearFlagsMain(panel->familyIcon, SPRITE_HIDDEN);
                }
            }

            if (panel->window == NO_WINDOW) {
                if (panel->drawFlags & DRAW_SUB) {
                    p = Sprite_GetSub(panel->hpLabelSprite);
                } else {
                    p = Sprite_GetMain(panel->hpLabelSprite);
                }
                if (p != NULL) {
                    p->x = panel->x * 8;
                    p->y = (panel->y - 1) * 8;
                }
                if (panel->drawFlags & DRAW_SUB) {
                    p = Sprite_GetSub(panel->familyIcon);
                } else {
                    p = Sprite_GetMain(panel->familyIcon);
                }
                if (p != NULL) {
                    p->x = (panel->x + 9) * 8;
                    p->y = (panel->y + 2) * 8;
                }
            } else {
                w = Window_Get(panel->window);
                if (panel->drawFlags & DRAW_SUB) {
                    p = Sprite_GetSub(panel->hpLabelSprite);
                } else {
                    p = Sprite_GetMain(panel->hpLabelSprite);
                }
                if (p != NULL) {
                    p->x = (w->x + panel->x) * 8;
                    p->y = (w->y + (panel->y - 1)) * 8;
                }
                if (panel->drawFlags & DRAW_SUB) {
                    p = Sprite_GetSub(panel->familyIcon);
                } else {
                    p = Sprite_GetMain(panel->familyIcon);
                }
                if (p != NULL) {
                    p->x = (w->x + (panel->x + 9)) * 8;
                    p->y = (w->y + (panel->y + 2)) * 8;
                }
            }

            if (panel->flags & PANEL_REDRAW) {
                panel->flags &= ~PANEL_REDRAW;
                Window_FillText(panel->window, panel->x, panel->y, 13, 4, 0);
                digimon = panel->digimon;
                if (digimon == NULL) {
                    Window_Redraw(panel->window);
                    return;
                }
                if (panel->drawFlags & DRAW_SUB) {
                    Family_SetIconSub(digimon->family, panel->familyIcon);
                } else {
                    Family_SetIconMain(digimon->family, panel->familyIcon);
                }
                Gauge_ShowInWindow(&panel->hpGauge, panel->x + 2, panel->y + 2, panel->window);
                Gauge_ShowInWindow(&panel->mpGauge, panel->x + 9, panel->y + 2, panel->window);

                if (panel->text[1].width != 0 && panel->text[1].height != 0) {
                    Text_Free(&panel->text[1]);
                    memset(&panel->text[1], 0, sizeof(Text));
                }
                letters = Video_AllocForFrame(6);
                Text_FromNumber(panel->digimon->level, 2, letters, 0);
                panel->text[1].bg = panel->bg;
                panel->text[1].tile = panel->tile + 1;
                panel->text[1].font = FONT_S2;
                panel->text[1].width = 3;
                panel->text[1].height = 1;
                panel->text[1].buffer = Video_AllocForFrame(3 * 32);
                panel->text[1].map = Video_AllocForFrame(3 * 2);
                panel->text[1].flags = panel->drawFlags;
                Text_Init(&panel->text[1]);
                Text_Draw(&panel->text[1], letters, 0, TEXT_NO_LIMIT);
                Text_ShowInWindow(&panel->text[1], panel->x + 12, panel->y + 1, panel->window);

                if (panel->text[1].width != 0 && panel->text[1].height != 0) {
                    Text_Free(&panel->text[1]);
                    memset(&panel->text[1], 0, sizeof(Text));
                }
                digimon = panel->digimon;
                panel->text[1].bg = panel->bg;
                panel->text[1].tile = panel->tile + 4;
                panel->text[1].font = FONT_DG;
                panel->text[1].width = 8;
                panel->text[1].height = 2;
                panel->text[1].buffer = Video_AllocForFrame(8 * 2 * 32);
                panel->text[1].map = Video_AllocForFrame(8 * 2 * 2);
                panel->text[1].flags = panel->drawFlags;
                Text_Init(&panel->text[1]);
                Text_Draw(&panel->text[1], (u16 *)digimon->name, 0, TEXT_NO_LIMIT);
                Text_ShowInWindow(&panel->text[1], panel->x, panel->y, panel->window);

                if (panel->text[2].width != 0 && panel->text[2].height != 0) {
                    Text_Free(&panel->text[2]);
                    memset(&panel->text[2], 0, sizeof(Text));
                }
                letters = Video_AllocForFrame(14);
                Text_FromNumber(panel->digimon->hp, 4, letters, 0);
                letters[4] = LETTER_SLASH;
                Text_FromNumber(panel->digimon->hpMax, 4, letters + 5, 0);
                panel->text[2].bg = panel->bg;
                panel->text[2].tile = panel->tile + 20;
                panel->text[2].font = FONT_S;
                panel->text[2].width = 7;
                panel->text[2].height = 1;
                panel->text[2].buffer = Video_AllocForFrame(7 * 32);
                panel->text[2].map = Video_AllocForFrame(7 * 2);
                panel->text[2].flags = panel->drawFlags;
                Text_Init(&panel->text[2]);
                Text_Draw(&panel->text[2], letters, 0, TEXT_NO_LIMIT);
                Text_ShowInWindow(&panel->text[2], panel->x, panel->y + 3, panel->window);

                if (panel->text[3].width != 0 && panel->text[3].height != 0) {
                    Text_Free(&panel->text[3]);
                    memset(&panel->text[3], 0, sizeof(Text));
                }
                letters = Video_AllocForFrame(14);
                Text_FromNumber(panel->digimon->mp, 4, letters, 0);
                letters[4] = LETTER_SLASH;
                Text_FromNumber(panel->digimon->mpMax, 4, letters + 5, 0);
                panel->text[3].bg = panel->bg;
                panel->text[3].tile = panel->tile + 31;
                panel->text[3].font = FONT_S;
                panel->text[3].width = 7;
                panel->text[3].height = 1;
                panel->text[3].buffer = Video_AllocForFrame(7 * 32);
                panel->text[3].map = Video_AllocForFrame(7 * 2);
                panel->text[3].flags = panel->drawFlags;
                Text_Init(&panel->text[3]);
                Text_Draw(&panel->text[3], letters, 0, TEXT_NO_LIMIT);
                Text_ShowInWindow(&panel->text[3], panel->x + 7, panel->y + 3, panel->window);
            }
        }
    }
}

/* 0x0228F734 Opens the panel with the five stats in a window; nothing happens if that place is in use */
void FormStats_Open(s32 index, FormStatsSetup *setup)
{
    FormStats *panel;
    Window *pos;

    if (gDigivolution.task == 0) {
        return;
    }
    panel = &gDigivolution.task->tree->statPanels[index];
    if (panel->flags & PANEL_IN_USE) {
        return;
    }
    panel->window = setup->window;
    panel->flags = PANEL_IN_USE | PANEL_REDRAW;
    panel->x = setup->x;
    panel->y = setup->y;
    panel->digimon = setup->digimon;
    panel->change[STAT_ATTACK] = setup->change[STAT_ATTACK];
    panel->change[STAT_DEFENSE] = setup->change[STAT_DEFENSE];
    panel->change[STAT_SPIRIT] = setup->change[STAT_SPIRIT];
    panel->change[STAT_SPEED] = setup->change[STAT_SPEED];
    panel->change[STAT_APTITUDE] = setup->change[STAT_APTITUDE];
    panel->labelPalette = setup->labelPalette;
    panel->priority = setup->priority;
    panel->bg = setup->bg;
    panel->tile = setup->tile;
    panel->drawFlags = setup->flags;
    panel->tileCount = 41;
    memset(&panel->text[0], 0, sizeof(Text));
    memset(&panel->text[1], 0, sizeof(Text));
    memset(&panel->text[2], 0, sizeof(Text));
    memset(&panel->text[3], 0, sizeof(Text));
    memset(&panel->text[4], 0, sizeof(Text));
    pos = Window_Get(panel->window);
    if (panel->drawFlags & DRAW_SUB) {
        panel->labelSprite = Sprite_CreateSub(IMAGE_VALUE_LABELS, (pos->x + panel->x) * 8, (pos->y + panel->y) * 8,
                                              panel->labelPalette, 0);
        Sprite_SetPrioritySub(panel->labelSprite, panel->priority);
        Sprite_AddFlagsSub(panel->labelSprite, SPRITE_HIDDEN);
    } else {
        panel->labelSprite = Sprite_CreateMain(IMAGE_VALUE_LABELS, (pos->x + panel->x) * 8, (pos->y + panel->y) * 8,
                                               panel->labelPalette, 0);
        Sprite_SetPriorityMain(panel->labelSprite, panel->priority);
        Sprite_AddFlagsMain(panel->labelSprite, SPRITE_HIDDEN);
    }
}

/* frees one of the panel's texts if it is in use */
#define CLEAR_TEXT(number) do { \
    if (panel->text[number].width != 0 && panel->text[number].height != 0) { \
        Text_Free(&panel->text[number]); \
        memset(&panel->text[number], 0, sizeof(Text)); \
    } \
} while (0)

/* 0x0228F900 Takes the stats out of the window and frees the place; the sprite must be deleted before */
void FormStats_Close(s16 index)
{
    FormStats *panel;

    if (gDigivolution.task == 0) {
        return;
    }
    panel = &gDigivolution.task->tree->statPanels[index];
    if ((panel->flags & PANEL_IN_USE) == 0) {
        return;
    }
    Window_FillText(panel->window, panel->x, panel->y, 9, 10, 0);
    Window_Redraw(panel->window);
    CLEAR_TEXT(STAT_ATTACK);
    CLEAR_TEXT(STAT_DEFENSE);
    CLEAR_TEXT(STAT_SPIRIT);
    CLEAR_TEXT(STAT_SPEED);
    CLEAR_TEXT(STAT_APTITUDE);
    memset(panel, 0, sizeof(FormStats));
}

/* 0x0228FA64 */
void FormStats_DeleteSprites(s16 index)
{
    FormStats *panel;

    if (gDigivolution.task == NULL) {
        return;
    }
    panel = &gDigivolution.task->tree->statPanels[index];
    if ((panel->flags & PANEL_IN_USE) == 0) {
        return;
    }
    if (panel->drawFlags & DRAW_SUB) {
        Sprite_DeleteSub(panel->labelSprite);
        return;
    }
    Sprite_DeleteMain(panel->labelSprite);
}

/* 0x0228FABC In every frame, as FormPanel_UpdateAll */
void FormStats_UpdateAll(void)
{
    FormStats *panel;
    Sprite *s;
    Window *w;
    u16 *letters;
    s32 i;

    if (gDigivolution.task == 0) {
        return;
    }
    for (i = 0; i < PANELS; i++) {
        panel = &gDigivolution.task->tree->statPanels[i];
        if (panel->flags & PANEL_IN_USE) {
            if (panel->digimon == 0) {
                if (panel->drawFlags & DRAW_SUB) {
                    Sprite_AddFlagsSub(panel->labelSprite, SPRITE_HIDDEN);
                } else {
                    Sprite_AddFlagsMain(panel->labelSprite, SPRITE_HIDDEN);
                }
            } else {
                if (panel->drawFlags & DRAW_SUB) {
                    Sprite_ClearFlagsSub(panel->labelSprite, SPRITE_HIDDEN);
                } else {
                    Sprite_ClearFlagsMain(panel->labelSprite, SPRITE_HIDDEN);
                }
            }

            if (panel->window == NO_WINDOW) {
                if (panel->drawFlags & DRAW_SUB) {
                    s = Sprite_GetSub(panel->labelSprite);
                } else {
                    s = Sprite_GetMain(panel->labelSprite);
                }
                if (s != 0) {
                    s->x = panel->x * 8;
                    s->y = panel->y * 8;
                }
            } else {
                w = Window_Get(panel->window);
                if (panel->drawFlags & DRAW_SUB) {
                    s = Sprite_GetSub(panel->labelSprite);
                } else {
                    s = Sprite_GetMain(panel->labelSprite);
                }
                if (s != 0) {
                    s->x = (w->x + panel->x) * 8;
                    s->y = (w->y + panel->y) * 8;
                }
            }

            if (panel->flags & PANEL_REDRAW) {
                panel->flags &= ~PANEL_REDRAW;
                Window_FillText(panel->window, panel->x, panel->y, 9, 10, 0);
                if (panel->digimon == 0) {
                    Window_Redraw(panel->window);
                    return;
                }

                /* attack */
                FormStats_StartColor(panel->change[0]);
                if (panel->text[0].width != 0 && panel->text[0].height != 0) {
                    Text_Free(&panel->text[0]);
                    memset(&panel->text[0], 0, sizeof(Text));
                }
                letters = Video_AllocForFrame(8);
                Text_FromNumber(panel->digimon->stat[STAT_ATTACK], 3, letters, 0);
                panel->text[0].bg = panel->bg;
                panel->text[0].tile = panel->tile + 1;
                panel->text[0].font = FONT_00;
                panel->text[0].width = 3;
                panel->text[0].height = 2;
                panel->text[0].buffer = Video_AllocForFrame(3 * 2 * 32);
                panel->text[0].map = Video_AllocForFrame(3 * 2 * 2);
                panel->text[0].flags = panel->drawFlags;
                Text_Init(&panel->text[0]);
                Text_Draw(&panel->text[0], letters, 0, TEXT_NO_LIMIT);
                Text_ShowInWindow(&panel->text[0], panel->x + 5, panel->y, panel->window);
                FormStats_EndColor(panel->change[0]);
                FormStats_StartColor(panel->change[1]);

                /* defense */
                if (panel->text[1].width != 0 && panel->text[1].height != 0) {
                    Text_Free(&panel->text[1]);
                    memset(&panel->text[1], 0, sizeof(Text));
                }
                letters = Video_AllocForFrame(8);
                Text_FromNumber(panel->digimon->stat[STAT_DEFENSE], 3, letters, 0);
                panel->text[1].bg = panel->bg;
                panel->text[1].tile = panel->tile + 7;
                panel->text[1].font = FONT_00;
                panel->text[1].width = 3;
                panel->text[1].height = 2;
                panel->text[1].buffer = Video_AllocForFrame(3 * 2 * 32);
                panel->text[1].map = Video_AllocForFrame(3 * 2 * 2);
                panel->text[1].flags = panel->drawFlags;
                Text_Init(&panel->text[1]);
                Text_Draw(&panel->text[1], letters, 0, TEXT_NO_LIMIT);
                Text_ShowInWindow(&panel->text[1], panel->x + 5, panel->y + 2, panel->window);
                FormStats_EndColor(panel->change[1]);
                FormStats_StartColor(panel->change[2]);

                /* spirit */
                if (panel->text[2].width != 0 && panel->text[2].height != 0) {
                    Text_Free(&panel->text[2]);
                    memset(&panel->text[2], 0, sizeof(Text));
                }
                letters = Video_AllocForFrame(8);
                Text_FromNumber(panel->digimon->stat[STAT_SPIRIT], 3, letters, 0);
                panel->text[2].bg = panel->bg;
                panel->text[2].tile = panel->tile + 13;
                panel->text[2].font = FONT_00;
                panel->text[2].width = 3;
                panel->text[2].height = 2;
                panel->text[2].buffer = Video_AllocForFrame(3 * 2 * 32);
                panel->text[2].map = Video_AllocForFrame(3 * 2 * 2);
                panel->text[2].flags = panel->drawFlags;
                Text_Init(&panel->text[2]);
                Text_Draw(&panel->text[2], letters, 0, TEXT_NO_LIMIT);
                Text_ShowInWindow(&panel->text[2], panel->x + 5, panel->y + 4, panel->window);
                FormStats_EndColor(panel->change[2]);
                FormStats_StartColor(panel->change[3]);

                /* speed */
                if (panel->text[3].width != 0 && panel->text[3].height != 0) {
                    Text_Free(&panel->text[3]);
                    memset(&panel->text[3], 0, sizeof(Text));
                }
                letters = Video_AllocForFrame(8);
                Text_FromNumber(panel->digimon->stat[STAT_SPEED], 3, letters, 0);
                panel->text[3].bg = panel->bg;
                panel->text[3].tile = panel->tile + 19;
                panel->text[3].font = FONT_00;
                panel->text[3].width = 3;
                panel->text[3].height = 2;
                panel->text[3].buffer = Video_AllocForFrame(3 * 2 * 32);
                panel->text[3].map = Video_AllocForFrame(3 * 2 * 2);
                panel->text[3].flags = panel->drawFlags;
                Text_Init(&panel->text[3]);
                Text_Draw(&panel->text[3], letters, 0, TEXT_NO_LIMIT);
                Text_ShowInWindow(&panel->text[3], panel->x + 5, panel->y + 6, panel->window);
                FormStats_EndColor(panel->change[3]);
                FormStats_StartColor(panel->change[4]);

                /* aptitude */
                if (panel->text[4].width != 0 && panel->text[4].height != 0) {
                    Text_Free(&panel->text[4]);
                    memset(&panel->text[4], 0, sizeof(Text));
                }
                letters = Video_AllocForFrame(8);
                Text_FromNumber(panel->digimon->aptitude, 3, letters, 0);
                panel->text[4].bg = panel->bg;
                panel->text[4].tile = panel->tile + 25;
                panel->text[4].font = FONT_00;
                panel->text[4].width = 3;
                panel->text[4].height = 2;
                panel->text[4].buffer = Video_AllocForFrame(3 * 2 * 32);
                panel->text[4].map = Video_AllocForFrame(3 * 2 * 2);
                panel->text[4].flags = panel->drawFlags;
                Text_Init(&panel->text[4]);
                Text_Draw(&panel->text[4], letters, 0, TEXT_NO_LIMIT);
                Text_ShowInWindow(&panel->text[4], panel->x + 5, panel->y + 8, panel->window);
                FormStats_EndColor(panel->change[4]);
            }
        }
    }
}

/* 0x022900CC */
void DigivolutionScreen_ResetWindowGraphics(void)
{
    gDigivolution.windowGraphics[1] = -1;
    gDigivolution.windowGraphics[0] = -1;
}

/* 0x022900E4 Loads the frames of the windows for the main screen into a slot of WindowGraphic_ */
void DigivolutionScreen_LoadWindowGraphicMain(s8 slot, s8 palette)
{
    char *const *names = Background_GetFiles(BACKGROUND_WINDOWS);

    if (gDigivolution.windowGraphics[1] != -1) {
        DigivolutionScreen_ReleaseWindowGraphicMain();
    }
    gDigivolution.windowGraphics[1] = slot;
    WindowGraphic_LoadFilesMain(names, slot, NEW_TILES, palette);
}

/* 0x02290138 The same for the sub screen */
void DigivolutionScreen_LoadWindowGraphicSub(s8 slot, s8 palette)
{
    char *const *names = Background_GetFiles(BACKGROUND_WINDOWS);

    if (gDigivolution.windowGraphics[0] != -1) {
        DigivolutionScreen_ReleaseWindowGraphicSub();
    }
    gDigivolution.windowGraphics[0] = slot;
    WindowGraphic_LoadFilesSub(names, slot, NEW_TILES, palette);
}

/* 0x0229018C */
void DigivolutionScreen_ReleaseWindowGraphicMain(void)
{
    if (gDigivolution.windowGraphics[1] == -1) {
        return;
    }
    WindowGraphic_Release(gDigivolution.windowGraphics[1]);
    gDigivolution.windowGraphics[1] = -1;
}

/* 0x022901BC */
void DigivolutionScreen_ReleaseWindowGraphicSub(void)
{
    if (gDigivolution.windowGraphics[0] == -1) {
        return;
    }
    WindowGraphic_Release(gDigivolution.windowGraphics[0]);
    gDigivolution.windowGraphics[0] = -1;
}

/* 0x022901EC Opens a window with one of the frames AREA_ at x, y (tiles); flags: WINDOW_. Returns its number, NO_WINDOW without
 * a loaded graphic */
s32 DigivolutionScreen_OpenWindow(s32 area, u32 flags, s32 x, s32 y)
{
    WindowDesc desc;
    u32 sub = flags & WINDOW_SUB;

    if (sub != 0) {
        if (gDigivolution.windowGraphics[0] == -1) {
            return NO_WINDOW;
        }
    } else {
        if (gDigivolution.windowGraphics[1] == -1) {
            return NO_WINDOW;
        }
    }
    desc.flags = flags;
    desc.x = x;
    desc.y = y;
    desc.graphic = sub != 0 ? gDigivolution.windowGraphics[0] : gDigivolution.windowGraphics[1];
    desc.graphicX = sWindowAreas[area * 4];
    desc.graphicY = sWindowAreas[area * 4 + 1];
    desc.width = sWindowAreas[area * 4 + 2];
    desc.height = sWindowAreas[area * 4 + 3];
    desc.textFill = 0;
    desc.frameFill = 0;
    desc.textTiles = NO_TILES;
    desc.frameTiles = NO_TILES;
    desc.objTiles = NO_TILES;
    desc.callback = 0;
    return Window_Open(&desc);
}

/* 0x022902DC The colour of a stat: CHANGE_ */
void FormStats_StartColor(s32 change)
{
    switch (change) {
    case CHANGE_NONE:
        Text_StartWhite();
        return;
    case CHANGE_HIGHER:
        Text_StartRed();
        return;
    case CHANGE_LOWER:
        Text_StartCyan();
        return;
    default:
        Text_StartWhite();
        return;
    }
}

/* 0x0229031C Switches that colour off again */
void FormStats_EndColor(s32 change)
{
    switch (change) {
    case CHANGE_NONE:
        Text_EndWhite();
        return;
    case CHANGE_HIGHER:
        Text_EndRed();
        return;
    case CHANGE_LOWER:
        Text_EndCyan();
        return;
    default:
        Text_EndWhite();
        return;
    }
}

/* 0x0229035C Opens the screen that asks which trait of a Digimon a new one shall replace. In this game nobody gets here: see
 * TRAIT_OPEN */
void TraitReplace_Open(DigimonData *digimon, u16 newTrait)
{
    ReplaceTask *task;
    u8 *block;
    u32 peak;

    Screen_SetMode(9);
    BattleSprite_Start(-1, 512);
    task = Task_Create(TraitReplace_Task, 0x11d);
    gDigivolution.replaceTask = task;
    task->onEnd = TraitReplace_OnEnd;
    task->digimon = digimon;
    task->newTrait = newTrait;
    task->state = REPLACE_SET_UP;
    block = NNS_FndAllocFromExpHeapEx(gHeap, sizeof(ReplaceGraphics), 4);
    if (block != 0) {
        Heap_CountAlloc();
    }
    if (Overlay_IsMapLoaded() != 0) {
        peak = Heap_GetUsedSize();
        if (peak <= gHeapPeak) {
            peak = gHeapPeak;
        }
        gHeapPeak = peak;
    }
    task->graphics = (ReplaceGraphics *)block;
    memset(block, 0, sizeof(ReplaceGraphics));
    block = NNS_FndAllocFromExpHeapEx(gHeap, sizeof(Choice), 4);
    if (block != 0) {
        Heap_CountAlloc();
    }
    if (Overlay_IsMapLoaded() != 0) {
        peak = Heap_GetUsedSize();
        if (peak <= gHeapPeak) {
            peak = gHeapPeak;
        }
        gHeapPeak = peak;
    }
    task->choice = (Choice *)block;
    __builtin__clear(block, sizeof(Choice));
    task->titleWindow = NO_WINDOW;
    task->statusWindow = NO_WINDOW;
    task->unusedWindow = NO_WINDOW;
    task->traitWindow = NO_WINDOW;
    task->traitListWindow = NO_WINDOW;
    task->newTraitWindow = NO_WINDOW;
    task->unusedByte = 0;
    TraitReplace_LoadBackgrounds(task);
    TraitReplace_LoadFonts();
}

/* 0x022904D8 */
void TraitReplace_OnEnd(void)
{
}

/* 0x022904DC Closes everything that the screen has open; the task itself stays */
void TraitReplace_Free(ReplaceTask *task)
{
    void *block;

    MenuButtons_End();
    TraitReplace_ClosePanels(task);
    TraitReplace_EndCursor(task);
    BattleSprite_DeleteAll(BATTLE_SPRITE_SUB);
    BattleSprite_End();
    Sprite_DeleteAllMain();
    Sprite_DeleteAllSub();
    if (task->titleWindow != NO_WINDOW) {
        Window_Close(task->titleWindow);
        task->titleWindow = NO_WINDOW;
    }
    if (task->statusWindow != NO_WINDOW) {
        Window_Close(task->statusWindow);
        task->statusWindow = NO_WINDOW;
    }
    if (task->traitWindow != NO_WINDOW) {
        Window_Close(task->traitWindow);
        task->traitWindow = NO_WINDOW;
    }
    if (task->traitListWindow != NO_WINDOW) {
        Window_Close(task->traitListWindow);
        task->traitListWindow = NO_WINDOW;
    }
    if (task->newTraitWindow != NO_WINDOW) {
        Window_Close(task->newTraitWindow);
        task->newTraitWindow = NO_WINDOW;
    }
    TraitReplace_FreeBackgrounds(task);
    TraitReplace_ReleaseFonts();
    block = task->graphics;
    if (block != 0) {
        Heap_CountFree();
    }
    NNS_FndFreeToExpHeap(gHeap, block);
    block = task->choice;
    if (block != 0) {
        Heap_CountFree();
    }
    NNS_FndFreeToExpHeap(gHeap, block);
    TraitReplace_ClearVideo();
    TextFile_Close();
}

/* 0x022905E0 */
u8 TraitReplace_IsClosed(void)
{
    return gDigivolution.replaceTask == 0;
}

/* takes the frame at the lower edge of the main screen away (rows 20 to 23, no picture), to make room for the question */
static inline void TraitReplace_HideLowerFrame(ScreenCopy *copy)
{
    __builtin__clear(copy, sizeof(*copy));
    copy->bg = 2;
    copy->firstTile = 0;
    copy->palette = 14;
    copy->x = 0;
    copy->y = 20;
    copy->srcX = 0;
    copy->srcY = 20;
    copy->width = SCREEN_TILES_X;
    copy->height = 4;
    copy->src = 0;
    copy->srcWidth = SCREEN_TILES_X;
    copy->srcHeight = 4;
    Background_CopyScreenMain(copy);
}

/* 0x02290600 The screen, by task->state: REPLACE_ and the four questions. The new trait is written in REPLACE_WRITE, together
 * with the species that the Digimon has now */
void TraitReplace_Task(void)
{
    ReplaceTask *task = Task_GetCurrent();
    ScreenCopy copy;

    switch (task->state) {
    case REPLACE_SET_UP: {
        s32 picture;
        PictureOffset *offset;

        TraitReplace_ShowBackgrounds(task);
        task->statusWindow = PanelWindow_Open(0, 1, -17, 7);
        task->traitWindow = PanelWindow_Open(3, 0, -17, 2);
        task->traitListWindow = PanelWindow_Open(8, 0, 32, 4);
        task->newTraitWindow = PanelWindow_Open(14, 0, 32, 15);
        task->titleWindow = PanelWindow_Open(10, 1, 0, 0);
        TraitReplace_OpenPanels(task);
        task->graphics->subTitle = Sprite_CreateSub(IMAGE_TITLE_DIGIMON, 0, 0, 5, 0);
        task->graphics->buttonHints = Sprite_CreateMain(IMAGE_BUTTON_HINTS, 16, 168, 14, 0);
        Sprite_SetAnimMain(task->graphics->buttonHints, 1, ANIM_FOREVER);
        task->graphics->traitsTitle = Sprite_CreateMain(IMAGE_TITLE_TRAITS, 164, 176, 15, 0);
        picture = Species_GetBattleSprite(task->digimon->species);
        offset = BattlePicture_GetOffset(picture);
        BattleSprite_Create(picture, offset->x + 184, offset->y + offset->y / 2 + 168, 0, 0, 0, 0, 0, BATTLE_SPRITE_SUB);
        BattleSprite_ClearFlags(0, SPRITE_HIDDEN, BATTLE_SPRITE_SUB);
        BattleSprite_SetPriority(0, 3, BATTLE_SPRITE_SUB);
        Palette_FadeInMain(COLORS_BG, PALETTE_COLORS, 0, 0, 4);
        Palette_FadeInMain(COLORS_OBJ, PALETTE_COLORS, 0, 0, 4);
        Palette_FadeInMain(COLORS_OBJ_EXT, FADED_EXT_COLORS, 0, 0, 4);
        Palette_FadeInSub(COLORS_BG, PALETTE_COLORS, 0, 0, 4);
        Palette_FadeInSub(COLORS_OBJ, PALETTE_COLORS, 0, 0, 4);
        Palette_FadeInSub(COLORS_OBJ_EXT, FADED_EXT_COLORS, 0, 0, 4);
        task->state++;
        return;
    }
    case REPLACE_SLIDE_IN: {
        WindowSlideSetup slide;

        if (Palette_IsFadingMain(PALETTE_EFFECT_ALL) == 1) {
            return;
        }
        slide.window = task->statusWindow;
        slide.goalX = 1;
        slide.goalY = 7;
        slide.speed = 1;
        WindowSlide_Start(&slide);
        slide.window = task->traitWindow;
        slide.goalX = 1;
        slide.goalY = 2;
        slide.speed = 1;
        WindowSlide_Start(&slide);
        slide.window = task->traitListWindow;
        slide.goalX = 16;
        slide.goalY = 4;
        slide.speed = 1;
        WindowSlide_Start(&slide);
        slide.window = task->newTraitWindow;
        slide.goalX = 16;
        slide.goalY = 15;
        slide.speed = 1;
        WindowSlide_Start(&slide);
        task->state++;
        return;
    }
    case REPLACE_SLIDE_IN_WAIT: {
        s32 statusDone = WindowSlide_IsDone(task->statusWindow);
        s32 traitDone = WindowSlide_IsDone(task->traitWindow);
        s32 listDone = WindowSlide_IsDone(task->traitListWindow);
        s32 newTraitDone = WindowSlide_IsDone(task->newTraitWindow);

        if (statusDone == 0 || traitDone == 0 || listDone == 0 || newTraitDone == 0) {
            return;
        }
        task->state++;
        return;
    }
    case REPLACE_START_CURSOR:
        TraitReplace_StartCursor(task);
        TraitReplace_ClearPanels(task);
        task->state = REPLACE_ASK;
        return;
    case REPLACE_ASK:
        Sprite_AddFlagsMain(task->graphics->buttonHints, SPRITE_HIDDEN);
        Sprite_AddFlagsMain(task->graphics->traitsTitle, SPRITE_HIDDEN);
        TraitReplace_HideLowerFrame(&copy);
        TraitReplace_AskReplace();
        task->state++;
        return;
    case REPLACE_ASK_WAIT:
        TraitReplace_WaitAnswer(task, REPLACE_ASK_YES, REPLACE_ASK_NO);
        return;
    case REPLACE_ASK_YES:
        TraitReplace_RefillPanels(task);
        MenuButtons_Start(&task->state, REPLACE_BACK, KEY_B, 0, 0);
        task->state = REPLACE_CHOOSE;
        return;
    case REPLACE_ASK_NO:
        Sprite_ClearFlagsMain(task->graphics->buttonHints, SPRITE_HIDDEN);
        Sprite_ClearFlagsMain(task->graphics->traitsTitle, SPRITE_HIDDEN);
        Background_ShowPartAtTileMain(&task->graphics->backgrounds[1], 2, 14, 0, 0, 0, 0, 32, 32, 32, 32, 0x380);
        task->state = GIVE_UP_ASK;
        return;
    case GIVE_UP_ASK:
        Sprite_AddFlagsMain(task->graphics->buttonHints, SPRITE_HIDDEN);
        Sprite_AddFlagsMain(task->graphics->traitsTitle, SPRITE_HIDDEN);
        TraitReplace_HideLowerFrame(&copy);
        TraitReplace_AskGiveUp(task);
        task->state++;
        return;
    case GIVE_UP_ASK_WAIT:
        TraitReplace_WaitAnswer(task, GIVE_UP_ASK_YES, GIVE_UP_ASK_NO);
        return;
    case GIVE_UP_ASK_YES:
        task->state = REPLACE_LEAVE;
        return;
    case GIVE_UP_ASK_NO:
        Sprite_ClearFlagsMain(task->graphics->buttonHints, SPRITE_HIDDEN);
        Sprite_ClearFlagsMain(task->graphics->traitsTitle, SPRITE_HIDDEN);
        Background_ShowPartAtTileMain(&task->graphics->backgrounds[1], 2, 14, 0, 0, 0, 0, 32, 32, 32, 32, 0x380);
        task->state = REPLACE_ASK;
        return;
    case CONFIRM_ASK:
        Sprite_AddFlagsMain(task->graphics->buttonHints, SPRITE_HIDDEN);
        Sprite_AddFlagsMain(task->graphics->traitsTitle, SPRITE_HIDDEN);
        TraitReplace_HideLowerFrame(&copy);
        TraitReplace_AskConfirm(task);
        task->state++;
        return;
    case CONFIRM_ASK_WAIT:
        TraitReplace_WaitAnswer(task, CONFIRM_ASK_YES, CONFIRM_ASK_NO);
        return;
    case CONFIRM_ASK_YES:
        task->state = REPLACE_WRITE;
        MenuButtons_Start(&task->state, REPLACE_BACK, KEY_B, 0, 0);
        Sprite_ClearFlagsMain(task->graphics->buttonHints, SPRITE_HIDDEN);
        Sprite_ClearFlagsMain(task->graphics->traitsTitle, SPRITE_HIDDEN);
        Background_ShowPartAtTileMain(&task->graphics->backgrounds[1], 2, 14, 0, 0, 0, 0, 32, 32, 32, 32, 0x380);
        return;
    case CONFIRM_ASK_NO:
        TraitReplace_RefillPanels(task);
        MenuButtons_Start(&task->state, REPLACE_BACK, KEY_B, 0, 0);
        Sprite_ClearFlagsMain(task->graphics->buttonHints, SPRITE_HIDDEN);
        Sprite_ClearFlagsMain(task->graphics->traitsTitle, SPRITE_HIDDEN);
        Background_ShowPartAtTileMain(&task->graphics->backgrounds[1], 2, 14, 0, 0, 0, 0, 32, 32, 32, 32, 0x380);
        task->state = REPLACE_CHOOSE;
        return;
    case CANCEL_ASK:
        Sprite_AddFlagsMain(task->graphics->buttonHints, SPRITE_HIDDEN);
        Sprite_AddFlagsMain(task->graphics->traitsTitle, SPRITE_HIDDEN);
        TraitReplace_HideLowerFrame(&copy);
        TraitReplace_AskCancel(task);
        task->state++;
        return;
    case CANCEL_ASK_WAIT:
        TraitReplace_WaitAnswer(task, CANCEL_ASK_YES, CANCEL_ASK_NO);
        return;
    case CANCEL_ASK_YES:
        task->state = REPLACE_LEAVE;
        return;
    case CANCEL_ASK_NO:
        TraitReplace_RefillPanels(task);
        MenuButtons_Start(&task->state, REPLACE_BACK, KEY_B, 0, 0);
        Sprite_ClearFlagsMain(task->graphics->buttonHints, SPRITE_HIDDEN);
        Sprite_ClearFlagsMain(task->graphics->traitsTitle, SPRITE_HIDDEN);
        Background_ShowPartAtTileMain(&task->graphics->backgrounds[1], 2, 14, 0, 0, 0, 0, 32, 32, 32, 32, 0x380);
        task->state = REPLACE_CHOOSE;
        return;
    case REPLACE_CHOOSE:
        return;
    case REPLACE_ROW_CHOSEN:
        MenuButtons_End();
        task->state = CONFIRM_ASK;
        return;
    case REPLACE_BACK:
        TraitReplace_ClearPanels(task);
        MenuButtons_End();
        task->state = CANCEL_ASK;
        return;
    case REPLACE_WRITE:
        task->digimon->traits[task->choice->row] = task->newTrait;
        task->digimon->traitSpecies[task->choice->row] = task->digimon->species;
        MenuButtons_End();
        task->state = REPLACE_FADE_OUT;
        return;
    case REPLACE_LEAVE:
        MenuButtons_End();
        task->state = REPLACE_FADE_OUT;
        return;
    case REPLACE_FADE_OUT:
        Palette_FadeOutMain(COLORS_BG, PALETTE_COLORS, 0, 0, 4);
        Palette_FadeOutMain(COLORS_OBJ, PALETTE_COLORS, 0, 0, 4);
        Palette_FadeOutMain(COLORS_OBJ_EXT, FADED_EXT_COLORS, 0, 0, 4);
        Palette_FadeOutSub(COLORS_BG, PALETTE_COLORS, 0, 0, 4);
        Palette_FadeOutSub(COLORS_OBJ, PALETTE_COLORS, 0, 0, 4);
        Palette_FadeOutSub(COLORS_OBJ_EXT, FADED_EXT_COLORS, 0, 0, 4);
        task->state++;
        return;
    case REPLACE_FREE:
        if (Palette_IsFadingMain(PALETTE_EFFECT_ALL) == 1) {
            return;
        }
        TraitReplace_Free(task);
        task->state++;
        return;
    case REPLACE_END:
        Task_End(Task_GetCurrent());
        gDigivolution.replaceTask = 0;
        return;
    }
}

/* 0x022912A8 Loads the backgrounds and the frames of the windows */
void TraitReplace_LoadBackgrounds(ReplaceTask *task)
{
    char *const *names;

    names = Background_GetFiles(BACKGROUND_PATTERN);
    task->graphics->backgrounds[0].paletteFile = File_LoadPalette(&task->graphics->backgrounds[0].palette, names[0]);
    task->graphics->backgrounds[0].charFile = File_LoadChars(&task->graphics->backgrounds[0].chars, names[1]);
    task->graphics->backgrounds[0].screenFile = File_LoadScreen(&task->graphics->backgrounds[0].screen, names[2]);
    names = Background_GetFiles(BACKGROUND_LOWER_FRAME);
    task->graphics->backgrounds[1].paletteFile = File_LoadPalette(&task->graphics->backgrounds[1].palette, names[0]);
    task->graphics->backgrounds[1].charFile = File_LoadChars(&task->graphics->backgrounds[1].chars, names[1]);
    task->graphics->backgrounds[1].screenFile = File_LoadScreen(&task->graphics->backgrounds[1].screen, names[2]);
    Window_SetLayersMain(2, 1);
    Window_SetLayersSub(2, 1);
    PanelGraphic_LoadMain(0, 2);
    PanelGraphic_LoadSub(1, 2);
}

/* 0x0229138C */
void TraitReplace_FreeBackgrounds(ReplaceTask *task)
{
    PaletteCycle_StopSub(task->subPaletteCycle);
    PaletteCycle_StopMain(task->mainPaletteCycle);
    FREE(task->graphics->backgrounds[0].paletteFile);
    FREE(task->graphics->backgrounds[0].charFile);
    FREE(task->graphics->backgrounds[0].screenFile);
    FREE(task->graphics->backgrounds[1].paletteFile);
    FREE(task->graphics->backgrounds[1].charFile);
    FREE(task->graphics->backgrounds[1].screenFile);
    PanelGraphic_ReleaseMain();
    PanelGraphic_ReleaseSub();
}

/* 0x022914EC */
void TraitReplace_LoadFonts(void)
{
    Font_LoadMain(FONT_DG, 2, 15);
    Font_LoadMain(FONT_00, 3, 15);
    Font_LoadSub(FONT_DG, 4, 15);
    Font_LoadSub(FONT_00, 5, 15);
    Font_LoadSub(FONT_S, 6, 15);
    Font_LoadSub(FONT_S2, 7, 15);
}

/* 0x02291554 */
void TraitReplace_ReleaseFonts(void)
{
    Font_ReleaseMain(FONT_DG);
    Font_ReleaseMain(FONT_00);
    Font_ReleaseSub(FONT_DG);
    Font_ReleaseSub(FONT_00);
    Font_ReleaseSub(FONT_S);
    Font_ReleaseSub(FONT_S2);
}

/* 0x0229158C Puts the backgrounds on both screens and starts their moving colours. The ROM clears both unused tables */
void TraitReplace_ShowBackgrounds(ReplaceTask *task)
{
    s32 unusedA[6] = {0};
    s32 unusedB[7] = {0};

    Background_ShowPartSub(task->graphics, 0, 0, 0, 0, 0, 0, 32, 32, 32, 32);
    task->subPaletteCycle = PaletteCycle_StartSub(2, 14, 6, 1, PALETTE_ENDLESS);
    Background_ShowPartMain(task->graphics, 0, 0, 0, 0, 0, 0, 32, 32, 32, 32);
    task->mainPaletteCycle = PaletteCycle_StartMain(2, 14, 6, 1, PALETTE_ENDLESS);
    Background_ShowPartAtTileMain(&task->graphics->backgrounds[1], 2, 14, 0, 0, 0, 0, 32, 32, 32, 32, 0x380);
    Background_SetScrollMain(0, 0, 0);
    Background_SetScrollMain(1, 0, 0);
    Background_SetScrollMain(2, 0, 0);
    Background_SetScrollMain(3, 0, 0);
    Background_SetScrollSub(0, 0, 0);
    Background_SetScrollSub(1, 0, 0);
    Background_SetScrollSub(2, 0, 0);
    Background_SetScrollSub(3, 0, 0);
}

/* 0x02291748 Clears the video memory of both screens and takes its banks back */
void TraitReplace_ClearVideo(void)
{
    MIi_CpuClearFast(0, (void *)HW_BG_VRAM, HW_BG_VRAM_SIZE);
    MIi_CpuClearFast(0, (void *)HW_OBJ_VRAM, HW_OBJ_VRAM_SIZE);
    MIi_CpuClearFast(0, (void *)HW_OAM, HW_OAM_SIZE);
    GX_ResetBankForBG();
    GX_ResetBankForOBJ();
    GX_ResetBankForBGExtPltt();
    GX_ResetBankForOBJExtPltt();
    reg_G2_BLDCNT = 0;
    MIi_CpuClearFast(0, (void *)HW_DB_BG_VRAM, HW_DB_BG_VRAM_SIZE);
    MIi_CpuClearFast(0, (void *)HW_DB_OBJ_VRAM, HW_DB_OBJ_VRAM_SIZE);
    MIi_CpuClearFast(0, (void *)HW_DB_OAM, HW_OAM_SIZE);
    GX_ResetBankForSubBG();
    GX_ResetBankForSubOBJ();
    GX_ResetBankForSubBGExtPltt();
    GX_ResetBankForSubOBJExtPltt();
    reg_G2S_DB_BLDCNT = 0;
}

/* 0x022917F0 Fills the windows: the four traits, the first of them with its text, the Digimon's status, the new trait's name */
void TraitReplace_OpenPanels(ReplaceTask *task)
{
    TraitPanelSetup trait;
    TraitListPanelSetup list;
    StatusPanelSetup status;

    list.digimon = task->digimon;
    list.window = task->traitListWindow;
    list.x = 0;
    list.y = 0;
    list.titlePalette = 0;
    list.bg = 2;
    list.tile = 0x338;
    list.font = FONT_00;
    list.flags = 0;
    TraitListPanel_Open(0, &list);
    trait.traitId = task->digimon->traits[0];
    trait.traitSpecies = task->digimon->traitSpecies[0];
    trait.window = task->traitWindow;
    trait.x = 1;
    trait.y = 4;
    trait.nameX = 1;
    trait.nameY = 1;
    trait.spritePalette = 1;
    trait.priority = 2;
    trait.bg = 2;
    trait.tile = 0x26c;
    trait.font = FONT_00;
    trait.flags = 0;
    TraitPanel_Open(0, &trait);
    MI_CpuFill8(&status, 0, sizeof(status));
    status.digimon = task->digimon;
    status.window = task->statusWindow;
    status.y = 5;
    status.hpLabelPalette = 3;
    status.iconPalette = 4;
    status.gaugePalette = 13;
    status.x = 1;
    status.nameX = 1;
    status.nameY = 1;
    status.labelPalette = 2;
    status.bg = 2;
    status.tile = 1;
    status.flags = DRAW_SUB;
    status.font = FONT_00;
    status.priority = 2;
    status.showBonuses = 0;
    StatusPanel_Open(0, &status);
    TraitReplace_DrawTraitName(&task->graphics->newTraitText, task->newTrait, task->newTraitWindow, 2, 1, 0x25c, FONT_00, 0);
}

/* 0x02291958 */
void TraitReplace_ClosePanels(ReplaceTask *task)
{
    StatusPanel_DeleteSprites(0);
    StatusPanel_Close(0);
    TraitListPanel_DeleteSprites(0);
    TraitListPanel_Close(0);
    TraitPanel_DeleteSprites(0);
    TraitPanel_Close(0);
    if (task->graphics->newTraitText.width != 0 && task->graphics->newTraitText.height != 0) {
        Text_Free(&task->graphics->newTraitText);
        memset(&task->graphics->newTraitText, 0, sizeof(Text));
    }
    Window_FillText(task->newTraitWindow, 1, 1, 8, 2, 0);
    Window_Redraw(task->newTraitWindow);
}

/* 0x022919FC The cursor over the five rows: the Digimon's traits and the new one */
void TraitReplace_StartCursor(ReplaceTask *task)
{
    s32 i;

    task->choice->row = 0;
    task->cursor = Cursor_Create(CURSOR_NO_WRAP_X | CURSOR_NO_WRAP_Y, task->choice->row, TraitReplace_OnCursor);
    for (i = 0; i < TRAIT_ROWS; i++) {
        Cursor_AddRect(sReplaceRowAreas[i * 4], sReplaceRowAreas[i * 4 + 1], sReplaceRowAreas[i * 4 + 2],
                       sReplaceRowAreas[i * 4 + 3], 0, task->cursor);
    }
    Task_GetById(task->cursor);
    Palette_SetBrightnessMain(task->choice->row + TRAIT_ROW_COLORS, 1, CHOSEN_BRIGHTNESS);
}

/* 0x02291AA4 */
void TraitReplace_EndCursor(ReplaceTask *task)
{
    Palette_SetBrightnessMain(TRAIT_ROW_COLORS, TRAIT_ROWS, 0);
    if (task->cursor == NO_TASK) {
        return;
    }
    Cursor_End(task->cursor);
    task->cursor = NO_TASK;
}

/* 0x02291ADC Empties the windows of the main screen and stops the cursor while a question is shown */
void TraitReplace_ClearPanels(ReplaceTask *task)
{
    Window *window;

    window = Window_Get(task->traitWindow);
    Window_FillText(task->traitWindow, 0, 4, window->width, window->height - 4, 0);
    Window_Redraw(task->traitWindow);
    window = Window_Get(task->traitListWindow);
    Window_FillText(task->traitListWindow, 0, 0, window->width, window->height, 0);
    Window_Redraw(task->traitListWindow);
    window = Window_Get(task->newTraitWindow);
    Window_FillText(task->newTraitWindow, 0, 0, window->width, window->height, 0);
    Window_Redraw(task->newTraitWindow);
    Palette_SetBrightnessMain(TRAIT_ROW_COLORS, TRAIT_ROWS, 0);
    Cursor_Pause(task->cursor);
}

/* 0x02291BA4 Fills them again and lets the cursor go on */
void TraitReplace_RefillPanels(ReplaceTask *task)
{
    s16 row = task->choice->row;

    if (row < ROW_NEW_TRAIT) {
        TraitPanel_SetTrait(0, task->digimon->traits[row], task->digimon->traitSpecies[row]);
    } else {
        TraitPanel_SetTrait(0, task->newTrait, SPECIES_NONE);
    }
    TraitListPanel_SetDigimon(0, task->digimon);
    TraitReplace_DrawTraitName(&task->graphics->newTraitText, task->newTrait, task->newTraitWindow, 2, 1, 0x25c, FONT_00, 0);
    Palette_SetBrightnessMain(task->choice->row + TRAIT_ROW_COLORS, 1, CHOSEN_BRIGHTNESS);
    Cursor_Resume(task->cursor);
}

/* 0x02291C54 The cursor calls it in every frame. The chosen row's trait is shown with its text; A or a tap takes the row, if
 * there is a trait in it. The new trait's own row cannot be taken */
void TraitReplace_OnCursor(s32 result, s32 place, CursorTask *cursor)
{
    s32 cursorId;
    s32 changed;
    ReplaceTask *task;

    task = gDigivolution.replaceTask;
    cursorId = Task_GetId(cursor);
    changed = 0;
    Touch_GetX();
    Touch_GetY();
    if (result != -1 && task->choice->row != result) {
        changed = 1;
        task->choice->row = result;
    }
    if (changed == 1) {
        Palette_SetBrightnessMain(TRAIT_ROW_COLORS, TRAIT_ROWS, 0);
        Palette_SetBrightnessMain(task->choice->row + TRAIT_ROW_COLORS, 1, CHOSEN_BRIGHTNESS);
        switch (task->choice->row) {
        case 0:
            TraitPanel_SetTrait(0, task->digimon->traits[0], task->digimon->traitSpecies[0]);
            break;
        case 1:
            TraitPanel_SetTrait(0, task->digimon->traits[1], task->digimon->traitSpecies[1]);
            break;
        case 2:
            TraitPanel_SetTrait(0, task->digimon->traits[2], task->digimon->traitSpecies[2]);
            break;
        case 3:
            TraitPanel_SetTrait(0, task->digimon->traits[3], task->digimon->traitSpecies[3]);
            break;
        case ROW_NEW_TRAIT:
            TraitPanel_SetTrait(0, task->newTrait, SPECIES_NONE);
            break;
        }
    }
    if ((Keys_Pressed() & KEY_A) || Cursor_TakeTap(cursorId) != 0) {
        switch (task->choice->row) {
        case 0:
            if (task->digimon->traits[0] == NO_TRAIT) {
                return;
            }
            TraitReplace_ClearPanels(task);
            task->state = REPLACE_ROW_CHOSEN;
            MenuButtons_End();
            break;
        case 1:
            if (task->digimon->traits[1] == NO_TRAIT) {
                return;
            }
            TraitReplace_ClearPanels(task);
            task->state = REPLACE_ROW_CHOSEN;
            MenuButtons_End();
            break;
        case 2:
            if (task->digimon->traits[2] == NO_TRAIT) {
                return;
            }
            TraitReplace_ClearPanels(task);
            task->state = REPLACE_ROW_CHOSEN;
            MenuButtons_End();
            break;
        case 3:
            if (task->digimon->traits[3] == NO_TRAIT) {
                return;
            }
            TraitReplace_ClearPanels(task);
            task->state = REPLACE_ROW_CHOSEN;
            MenuButtons_End();
            break;
        case ROW_NEW_TRAIT:
            return;
        }
    }
}

/* 0x02291E5C The first question: shall an old trait go? The texts of all four are empty, but the inserted names and what
 * follows on each answer show what they ask. Yes: the player chooses a row, no: TraitReplace_AskGiveUp */
void TraitReplace_AskReplace(void)
{
    Dialog_OpenSystemText(TEXT_ASK_REPLACE, 1, 8, 11, 13, DIALOG_MAIN);
}

/* 0x02291E90 Do without the new trait? <0> is its name. Yes: the screen closes, no: the first question again */
void TraitReplace_AskGiveUp(ReplaceTask *task)
{
    u16 *name = Trait_GetName(task->newTrait);

    TextInsert_SetText(0, name);
    Dialog_OpenSystemText(TEXT_ASK_GIVE_UP, 1, 8, 11, 13, DIALOG_MAIN);
}

/* 0x02291ED8 Put <0> in the place of <1>? Yes: the trait is written, no: the player chooses again */
void TraitReplace_AskConfirm(ReplaceTask *task)
{
    u16 *name;

    name = Trait_GetName(task->newTrait);
    TextInsert_SetText(0, name);
    name = Trait_GetName(task->digimon->traits[task->choice->row]);
    TextInsert_SetText(1, name);
    Dialog_OpenSystemText(TEXT_ASK_CONFIRM, 1, 8, 11, 13, DIALOG_MAIN);
}

/* 0x02291F48 Do without <0>? Asked when B was pressed. Yes: the screen closes, no: the player chooses again */
void TraitReplace_AskCancel(ReplaceTask *task)
{
    u16 *name = Trait_GetName(task->newTrait);

    TextInsert_SetText(0, name);
    Dialog_OpenSystemText(TEXT_ASK_CANCEL, 1, 8, 11, 13, DIALOG_MAIN);
}

/* 0x02291F90 Goes on with state yes or no when the question is answered */
void TraitReplace_WaitAnswer(ReplaceTask *task, u16 yes, u16 no)
{
    s32 answer;

    answer = Dialog_GetAnswer();
    switch (answer) {
    case ANSWER_YES:
        Dialog_Close();
        task->state = yes;
        return;
    case ANSWER_NO:
        Dialog_Close();
        task->state = no;
        return;
    default:
        return;
    }
}

/* 0x02291FD0 Writes a trait's name into a window, in white; flags: DRAW_. text and font are handed over but not used */
void TraitReplace_DrawTraitName(Text *text, s16 trait, u8 window, s32 x, s16 y, u16 tile, s32 font, u16 flags)
{
    Window_FillText(window, x, y, 8, 2, 0);
    if (trait == NO_SPECIES_TRAIT) {
        Window_Redraw(window);
        return;
    }
    Window_DrawText(window, x, y, 8, 2, Trait_GetName(trait), tile + (ABSOLUTE_TILE + 1), FONT_00, flags | DRAW_WHITE);
}
