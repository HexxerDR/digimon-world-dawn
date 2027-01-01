/* DigimonMenu_: the menu "Check Digimon progress" of the main menu (overlay 7, 0x022935E4-0x0229AD08, with its own data).
 * First the party: eight places to choose a Digimon from, the X button lets two of them change places. Then the overview
 * of the chosen Digimon with five round buttons: attacks, traits, experience by species, Digivolutions (these two are
 * screens of their own) and equipment, which can be changed here from the bag.
 * "Moves" in the names are what the game calls attacks. The overview, the moves and the traits are nearly the same code as
 * DigimonStatus_ in digimon_status.c.
 * One task (MenuTask) with one block of data (MenuData) and nine records with the place in a list (ListPos).
 * No extra compiler flag. (With -ipa file the tables of one size need another order of definition; nothing in this
 * file proves the flag.) */
#include "types.h"
#include "nitro_hwreg.h"
#include "shared/background_files.h"
#include "shared/battle.h"
#include "shared/common.h"
#include "shared/digimon.h"
#include "shared/engine.h"
#include "shared/graphics.h"
#include "shared/heap.h"
#include "shared/loading.h"
#include "shared/menu.h"
#include "shared/nitro_sdk.h"
#include "shared/nitro_system.h"
#include "shared/runtime.h"
#include "shared/save.h"
#include "shared/save_block.h"
#include "shared/save_data.h"
#include "shared/sound.h"
#include "shared/sprites.h"
#include "shared/text.h"
#include "shared/video.h"
#include "shared/windows.h"

/* ---- constants ---- */

/* MenuTask.state */
enum {
    PARTY_SET_UP = 0,
    PARTY_SLIDE_IN = 1,
    PARTY_SLIDE_IN_WAIT = 2,
    PARTY_SHOW_BOARD = 3,
    PARTY_START_CURSOR = 4,
    PARTY_SHOWN = 10,                   /* DigimonMenu_OnPartyCursor waits for a choice */

    OVERVIEW_SET_UP = 100,
    OVERVIEW_SLIDE_IN = 101,
    OVERVIEW_SLIDE_IN_WAIT = 102,
    OVERVIEW_SHOW_HELP = 103,
    OVERVIEW_SHOWN = 110,               /* DigimonMenu_OnButtonCursor */

    MOVES_SET_UP = 200,
    MOVES_SLIDE_IN = 201,
    MOVES_SLIDE_IN_WAIT = 202,
    MOVES_START_CURSOR = 203,
    MOVES_SHOWN = 205,

    TRAITS_SET_UP = 210,
    TRAITS_SLIDE_IN = 211,
    TRAITS_SLIDE_IN_WAIT = 212,
    TRAITS_START_CURSOR = 213,
    TRAITS_SHOWN = 215,

    EXP_FADE_OUT = 220,                 /* the screen with the experience by species */
    EXP_FREE = 221,
    EXP_OPEN = 222,
    EXP_WAIT = 223,
    EXP_REOPEN = 224,
    EXP_DONE = 225,

    DIGIVOLUTIONS_FADE_OUT = 230,       /* the screen with the Digivolutions */
    DIGIVOLUTIONS_FREE = 231,
    DIGIVOLUTIONS_OPEN = 232,
    DIGIVOLUTIONS_WAIT = 233,
    DIGIVOLUTIONS_REOPEN = 234,
    DIGIVOLUTIONS_DONE = 235,

    EQUIP_SET_UP = 240,                 /* the three pieces the Digimon wears */
    EQUIP_SLIDE_IN = 241,
    EQUIP_SLIDE_IN_WAIT = 242,
    EQUIP_START_CURSOR = 243,
    EQUIP_SHOWN = 245,                  /* DigimonMenu_OnWornCursor */

    TO_BAG = 300,                       /* the window with the worn pieces makes room for the pieces in the bag */
    TO_BAG_WAIT = 301,
    BAG_OPEN_WINDOW = 302,
    BAG_SLIDE_IN = 303,
    BAG_SLIDE_IN_WAIT = 304,
    BAG_START_TABS = 305,
    BAG_TABS_SHOWN = 310,               /* guess: the player would choose a tab here; nothing goes to this state */
    BAG_SKIP_TABS = 311,

    PIECE_MENU_OPEN = 320,
    PIECE_MENU_SHOWN = 321,             /* DigimonMenu_OnPieceMenuCursor */

    MENU_FREE = 900,
    MENU_END = 901,

    TO_OVERVIEW = 1010,                 /* closes the party */
    TO_OVERVIEW_WAIT = 1011,
    TO_OVERVIEW_CLOSE = 1012,
    TO_OVERVIEW_DONE = 1013,
    TO_PAGE = 1110,                     /* closes the overview for the page of the chosen button */
    TO_PAGE_WAIT = 1111,
    TO_PAGE_CLOSE = 1112,
    TO_PAGE_DONE = 1113,

    WORN_MENU_OPEN = 1245,
    WORN_MENU_SHOWN = 1246,             /* DigimonMenu_OnWornMenuCursor */
    WORN_MENU_TO_BAG = 2245,
    WORN_MENU_UNUSED_CLOSE = 3245,      /* the same as WORN_MENU_CLOSE; nothing goes to this state */
    WORN_MENU_CLOSE = 4245,

    PLACE_0_CHOSEN = 1310,              /* answers of DigimonMenu_OnPlaceCursor; the task knows only the third */
    PLACE_1_CHOSEN = 2310,
    BAG_OPEN_LIST = 3310,
    BAG_LIST_SHOWN = 3311,              /* DigimonMenu_OnEquipListCursor */
    BAG_EQUIPPED = 3318,
    BAG_CANCELLED = 3319,

    PIECE_EQUIPPED = 1320,
    DISCARD_ASK = 2320,
    DISCARD_ASKED = 2321,               /* DigimonMenu_OnDiscardCursor: the next state is no, the one after it yes */
    DISCARD_NO = 2322,
    DISCARD_YES = 2323,
    DISCARD_DONE = 2324,
    PIECE_MENU_QUIT = 3320,

    MENU_LEAVE = 9010,
    BACK_TO_PARTY = 9110,               /* closes the overview */
    BACK_TO_PARTY_WAIT = 9111,
    BACK_TO_PARTY_CLOSE = 9112,
    BACK_TO_PARTY_DONE = 9113,
    LEAVE_MOVES = 9200,                 /* back to the overview */
    LEAVE_MOVES_WAIT = 9201,
    LEAVE_MOVES_DONE = 9202,
    LEAVE_TRAITS = 9210,
    LEAVE_TRAITS_WAIT = 9211,
    LEAVE_TRAITS_DONE = 9212,
    LEAVE_EQUIP = 9240,
    LEAVE_EQUIP_WAIT = 9241,
    LEAVE_EQUIP_DONE = 9242,
    LEAVE_BAG = 9310,                   /* the worn pieces come back */
    LEAVE_BAG_WAIT = 9311,
    LEAVE_BAG_OPEN_WORN = 9312,
    LEAVE_BAG_SLIDE_IN = 9313,
    LEAVE_BAG_SLIDE_IN_WAIT = 9314,
    LEAVE_BAG_DONE = 9315,
    PIECE_MENU_CLOSE = 9320
};

/* MenuTask.lists */
enum {
    LIST_PARTY = 0,                     /* row = place of the party */
    LIST_BUTTONS = 1,                   /* BUTTON_ */
    LIST_MOVES = 2,
    LIST_TRAITS = 3,
    LIST_WORN = 4,                      /* the three worn pieces */
    LIST_SMALL_MENU = 5,                /* WORN_MENU_ROW_, PIECE_MENU_ROW_ */
    LIST_PLACES = 6,                    /* the tabs over the bag: place where the piece is put on */
    LIST_BAG = 7,
    LIST_DISCARD = 8                    /* DISCARD_ROW_ */
};

/* MenuTask.handles, NO_TASK = not there */
enum {
    HANDLE_SCROLL_BAR = 0,
    HANDLE_PARTY_CURSOR = 1,
    HANDLE_BUTTON_CURSOR = 2,
    HANDLE_ROW_CURSOR = 3,              /* moves or traits */
    HANDLE_WORN_CURSOR = 4,
    HANDLE_SMALL_MENU_CURSOR = 5
};

/* MenuTask.bagCursors; nothing uses 1 and 2 */
enum {
    BAG_CURSOR_PLACES = 0,
    BAG_CURSOR_LIST = 3
};

/* the round buttons: LIST_BUTTONS, MenuData.buttonSprites, RoundMenu.order */
enum {
    BUTTON_MOVES = 0,
    BUTTON_TRAITS = 1,
    BUTTON_EXP = 2,
    BUTTON_DIGIVOLUTIONS = 3,
    BUTTON_EQUIPMENT = 4,
    BUTTONS = 5
};

/* RoundMenu.state */
enum {
    BUTTONS_START = 0,
    BUTTONS_TURN_IN = 1,
    BUTTONS_SHOW_CHOICE = 2,
    BUTTONS_READY = 10,
    BUTTONS_START_LEAVE = 20,
    BUTTONS_TURN_OUT = 21,
    BUTTONS_DELETE = 22
};

/* the circle of the buttons: 256 steps are a whole turn, lengths in pixels */
enum {
    CIRCLE_X = 196,
    CIRCLE_Y = 60,
    RADIUS_READY = 34,
    RADIUS_FAR = 255,
    ANGLE_FAR = 34,
    ANGLE_READY = 255,
    QUARTER_TURN = 64,
    BUTTON_DISTANCE = 51,               /* a fifth of the circle */
    BUTTON_ORDER = 0x40                 /* place of the button in front in the order of the sprites */
};

/* the rows of the two small menus and of the question */
enum {
    WORN_MENU_ROW_CHANGE = 0,           /* opens the bag */
    WORN_MENU_ROW_TAKE_OFF = 1,
    WORN_MENU_ROW_QUIT = 2,

    PIECE_MENU_ROW_EQUIP = 0,
    PIECE_MENU_ROW_DISCARD = 1,
    PIECE_MENU_ROW_QUIT = 2,

    DISCARD_ROW_NO = 0,
    DISCARD_ROW_YES = 1,

    SMALL_MENU_ROWS = 3,
    DISCARD_ROWS = 2,
    PIECE_MENU_UPWARD = 3               /* the same three animations again for a menu that opens upward */
};

/* PartyCursor.mode */
enum {
    PARTY_CHOOSE = 0,
    PARTY_SWAP = 10                     /* one place blinks and waits for the second */
};

/* PartyCursor.marks: one bit for each of the five active places, the first one is the highest; the reserve uses the middle three */
enum {
    MARK_ACTIVE_FIRST = 0x10,
    MARK_ACTIVE_LAST = 1,
    MARK_RESERVE_FIRST = 8,
    MARK_MIDDLE = 4,
    MARK_RESERVE_LAST = 2
};

/* pictures of sprites, and their animations */
enum {
    IMAGE_CARRY_MARKER = 0xea,          /* beside the move that is carried */
    IMAGE_SORT_BUTTON = 0x179,          /* it does the same as X on the party page */
    IMAGE_TITLE_DIGIMON_MENU = 0x17d,   /* "Digimon Menu"; this one and the next: title of the page in the lower right corner */
    IMAGE_TITLE_EQUIP = 0x185,
    IMAGE_PLACE_TABS = 0x1ff,           /* animation = LIST_PLACES row */
    IMAGE_WORN_MENU = 0x205,            /* animation = row, also the next two */
    IMAGE_PIECE_MENU = 0x206,
    IMAGE_DISCARD_QUESTION = 0x207,

    ANIM_HINTS_BOTH = 1,
    ANIM_HINTS_BACK = 2,
    ANIM_LIST_TITLE_SUPPORT_ABILITY = 2, /* "Support Ability", stands over the own trait of the species */
    ANIM_EQUIP_WORN = 3,                /* some Digimon wears the piece */
    ANIM_EQUIP_NONE = 6,

    ANIM_MOVES = 0,
    ANIM_MOVES_CHOSEN = 1,
    ANIM_EQUIPMENT = 3,
    ANIM_EQUIPMENT_CHOSEN = 4,
    ANIM_TRAITS = 6,
    ANIM_TRAITS_CHOSEN = 7,
    ANIM_DIGIVOLUTIONS = 9,
    ANIM_DIGIVOLUTIONS_CHOSEN = 10,
    ANIM_EXP = 12,
    ANIM_EXP_CHOSEN = 13
};

/* texts of Help_Show */
enum {
    HELP_TEXT_BUTTONS = 6,              /* + BUTTON_ */
    HELP_TEXT_MOVES = 13,               /* "Sort attacks using the X Button and Up or Down ..." */
    HELP_TEXT_TRAITS = 14,              /* "Check Digimon characteristics" */
    HELP_TEXT_EQUIP = 15,               /* "Check equipment or change Digimon" */
    HELP_TEXT_PARTY = 21,               /* "Select a Digimon. Press X Button to sort" */
    HELP_TEXT_OVERVIEW = 22             /* "Check Digimon stats" */
};

/* the lists; their rows have a colour of their own each, so that the chosen one can shine */
enum {
    MOVE_ROWS = 6,
    MOVABLE_MOVES = 4,                  /* only the first four can change places */
    ROW_OWN_MOVE = 5,                   /* the move of the species */
    MOVE_ROW_COLORS = 0x31,             /* also of the list of the bag */
    TRAIT_ROWS = 5,
    ROW_OWN_TRAIT = 4,                  /* the trait of the species */
    TRAIT_ROW_COLORS = 0x37,            /* also of the worn pieces */
    WORN_PLACES = 3,                    /* weapon, armor, accessory */
    WORN_ROW_COLORS = 4,                /* one more than there are places */
    BAG_ROWS = 6,
    BAG_LAST_ROW = 5,
    BAG_PAGE_STEP = 5,                  /* rows that left and right go */
    EQUIP_KINDS = 146,                  /* FIRST_EQUIP_ID to 0x120 */
    SWAP_BRIGHTNESS = 16
};

enum {
    FADED_EXT_COLORS = 0x7fd,           /* the fades leave out the last three of the 0x800 extended colours */

    BACKGROUND_MARKS = 2,               /* number of Background_GetFiles: the frame around a chosen place of the party */

    BACK_SUB = 0,                       /* MenuData.backgrounds */
    BACK_MAIN = 1,
    BACK_HELP = 2,
    BACK_MARKS = 3
};

/* ---- types ---- */

/* place in a list */
typedef struct ListPos {
    s16 count;                  /* 0x00: of all rows */
    s16 top;                    /* 0x02: number of the first visible row */
    s16 prevTop;                /* 0x04: top when the rows were drawn */
    s16 topMax;                 /* 0x06 */
    s16 row;                    /* 0x08: chosen one of the visible rows */
    s16 prevRow;                /* 0x0a: nobody needs its value */
    s16 visible;                /* 0x0c: number of rows on the screen */
} ListPos;

/* a written text and the space it takes */
typedef struct Text {
    u8 pad0[0x12];
    s16 width;                  /* 0x12: 0 = not in use */
    s16 height;
    u8 pad16[0x28 - 0x16];
} Text;

typedef struct MenuData {
    BgGraphics backgrounds[4];  /* 0x000: BACK_ */
    u8 pad60[0x1c4 - 0x60];
    DigimonData *digimon;       /* 0x1c4: the one that is shown; 0 = empty place */
    Text helpText;              /* 0x1c8: the long one */
    Text buttonText;            /* 0x1f0: about the round button */
    Text listRows[BAG_ROWS];    /* 0x218: memory for the list of the bag */
    s32 buttonHintsSprite;      /* 0x308 */
    s32 upperTitleSprite;       /* 0x30c: IMAGE_TITLE_DIGIMON on the sub screen */
    s32 titleSprite;            /* 0x310 */
    s32 knobSprite;             /* 0x314: of the scroll bar */
    u8 pad318[0x320 - 0x318];
    s32 unmadeSprite;           /* 0x320: nobody makes it, it stays 0; DigimonMenu_OnPartyCursor sets its animation all the same */
    s32 buttonSprites[BUTTONS]; /* 0x324 */
    u8 pad338[0x33c - 0x338];
    s32 smallMenuSprite;        /* 0x33c: IMAGE_WORN_MENU or IMAGE_PIECE_MENU */
    s32 placeTabsSprite;        /* 0x340 */
    s32 questionSprite;         /* 0x344 */
    s32 sortButtonSprite;       /* 0x348 */
    s32 ownTraitTitleSprite;    /* 0x34c */
    s16 unreadPlace;            /* 0x350: only written, the place that LIST_PLACES has too */
    u8 pad352[2];
    ItemSlot *wornPiece;        /* 0x354: what the Digimon wears at that place; the list of the bag starts there */
    s16 entries[0x84];          /* 0x358: number in equipNames for each row, -1 = none */
    u16 *equipNames[0x100];     /* 0x460: names of all pieces, from FIRST_EQUIP_ID on */
    ItemSlot *pieces[0x83];     /* 0x860: the piece in each row */
    s32 iconSprites[BAG_ROWS];  /* 0xa6c: -1 = none */
} MenuData;

/* the task. Windows: NO_WINDOW = not open; the pages share them */
typedef struct MenuTask {
    u8 pad0[0x10];
    void (*onEnd)(void);        /* 0x10 */
    u8 pad14[8];
    u16 state;                  /* 0x1c */
    u8 pad1e[2];
    SaveData *save;             /* 0x20 */
    MenuData *data;             /* 0x24 */
    ListPos *lists[9];          /* 0x28: LIST_ */
    s32 handles[6];             /* 0x4c: HANDLE_ */
    s32 discardCursor;          /* 0x64 */
    s32 textList;               /* 0x68: the list of the bag */
    s32 bagCursors[4];          /* 0x6c: BAG_CURSOR_ */
    s16 frames;                 /* 0x7c: waited so far */
    u8 upperWindow;             /* 0x7e: frame at the upper edge of the sub screen, always there */
    u8 statsWindow;             /* 0x7f: sub screen: profile in the overview, status on the pages */
    u8 partyOrMoveWindow;       /* 0x80: sub screen: status beside the party, or the chosen move */
    u8 detailWindow;            /* 0x81: main screen: list of moves, or the chosen trait or piece */
    u8 listWindow;              /* 0x82: main screen: status in the overview, list of traits, worn pieces or bag */
    u8 ownTraitWindow;          /* 0x83: main screen */
    u8 helpWindow;              /* 0x84: main screen: text about the round button */
    u8 pictureRequested;        /* 0x85: 1 = make the picture of the Digimon again */
    u8 pictureHidden;           /* 0x86 */
    u8 pad87;
    s32 subPaletteCycle;        /* 0x88 */
    s32 mainPaletteCycle;       /* 0x8c */
    s16 buttonsStarted;         /* 0x90: 0 = the text about the button is written again */
    u8 pad92[2];
    s32 unusedNumber;           /* 0x94: only set to -1 */
    s32 carriedMove;            /* 0x98: row of the move that goes along with the cursor while X is held, -1 = none */
    s32 carryMarkerSprite;      /* 0x9c */
} MenuTask;

typedef struct MenuTaskRef {
    s32 id;
    MenuTask *task;             /* 0 = the menu is closed */
} MenuTaskRef;

/* the cursor's task with what the party page keeps in its free part */
typedef struct PartyCursor {
    u8 pad0[0x50];
    s32 unused50;               /* only set to 0 */
    u8 marks;                   /* 0x54: MARK_ */
    u8 unused55;                /* only set to 0 */
    u8 changed;                 /* 0x56: 1 = show the Digimon of the chosen place */
    u8 mode;                    /* 0x57: PARTY_CHOOSE or PARTY_SWAP */
    u8 swapPlace;               /* 0x58: the first of the two places */
    s8 brightness;              /* 0x59: of the Digimon there, it goes up and down */
    s8 brightnessStep;          /* 0x5a: 1 or -1 */
} PartyCursor;

/* the cursor's task with the round buttons in its free part */
typedef struct RoundMenu {
    u8 pad0[0x50];
    u8 state;                   /* 0x50: BUTTONS_ */
    u8 order[BUTTONS];          /* 0x51: drawing order of the five buttons, 0 = in front */
    u8 angle;                   /* 0x56 */
    u8 radius;                  /* 0x57 */
    s16 unused58;               /* only set to 0, also the next one */
    s16 unused5a;
    u8 changed;                 /* 0x5c: 1 = another button is chosen */
} RoundMenu;

/* the parts of the cursor's task (cursor_dialogs.c) that DigimonMenu_OnMoveCursor sets */
typedef struct CursorTask {
    u8 pad0[0x26];
    s16 result;                 /* 0x26: place under the pen or just reached by key */
    s16 cursor;                 /* 0x28: place the cursor stands on */
} CursorTask;

typedef struct Sprite {
    u16 pad0;
    s16 x;                      /* 0x02 */
    u16 pad4;
    s16 y;                      /* 0x06 */
} Sprite;

/* in tiles */
typedef struct Window {
    u8 pad0[0xE];
    s16 x;                      /* 0x0e */
    s16 y;
    s16 width;                  /* 0x12 */
    s16 height;
} Window;

/* ---- tables and variables ---- */

/* The fields the stylus can touch: x, y, width, height each. Their order here gives the order in the ROM. */
/* 0x022A44A8 the three tabs over the bag */
const s16 gDigimonMenuPlaceAreas[] = { 136, 8, 32, 16, 168, 8, 32, 16, 200, 8, 32, 16 };
/* 0x022A4490 no touch areas: x and y in tiles of the six rows of the bag, TextListDesc.positions */
const s16 gDigimonMenuListRowPositions[] = { 3, 1, 3, 3, 3, 5, 3, 7, 3, 9, 3, 11 };
/* 0x022A44C0 weapon, armor and accessory that the Digimon wears */
const s16 gDigimonMenuWornAreas[] = { 136, 40, 120, 16, 136, 56, 120, 16, 136, 72, 120, 16 };
/* 0x022A44D8 no touch areas: x and y in tiles of the frame at the eight places of the party */
const s16 gDigimonMenuMarkPositions[] = { 1, 6, 7, 6, 13, 6, 19, 6, 25, 6, 13, 12, 19, 12, 25, 12 };
/* 0x022A44F8 the last one is the own trait of the species */
const s16 gDigimonMenuTraitAreas[] = {
    144, 40, 120, 16, 144, 56, 120, 16, 144, 72, 120, 16, 144, 88, 120, 16, 144, 120, 120, 16
};
/* 0x022A4520 BUTTON_ */
const s16 gDigimonMenuButtonAreas[] = {
    176, 8, 40, 40, 208, 30, 40, 40, 196, 64, 40, 40, 156, 64, 40, 40, 144, 30, 40, 40
};
/* 0x022A4578 the last one is the own move of the species; -983 is so in the ROM: out of reach, the row that is always
 * empty */
const s16 gDigimonMenuMoveAreas[] = {
    16, 32, 224, 16, 16, 48, 224, 16, 16, 64, 224, 16, 16, 80, 224, 16, -983, 96, 224, 16, 16, 112, 224, 16
};
/* 0x022A4548 the visible rows of the bag */
const s16 gDigimonMenuEquipListAreas[] = {
    136, 32, 96, 16, 136, 48, 96, 16, 136, 64, 96, 16, 136, 80, 96, 16, 136, 96, 96, 16, 136, 112, 96, 16
};
/* 0x022A45A8 five active places, three of the reserve */
const s16 gDigimonMenuPartyAreas[] = {
    8, 64, 48, 48, 56, 64, 48, 48, 104, 64, 48, 48, 152, 64, 48, 48, 200, 64, 48, 48,
    104, 112, 48, 48, 152, 112, 48, 48, 200, 112, 48, 48
};
/* 0x022A4760 no and yes of the question before a piece is thrown away; nothing uses the zeros */
s16 gDigimonMenuDiscardAreas[] = { 128, 80, 64, 32, 64, 80, 64, 32, 0, 0, 0, 0, 0, 0, 0, 0 };
/* 0x022A4828 */
MenuTaskRef gDigimonMenu;

/* ---- the functions of this file ---- */

s32 DigimonMenu_IsTapInside(s32 x, s32 y, s32 width, s32 height);
void DigimonMenu_Free(MenuTask *task);
void DigimonMenu_Reopen(void);
void DigimonMenu_Task(void);
void DigimonMenu_LoadBackgrounds(MenuTask *task);
void DigimonMenu_FreeBackgrounds(MenuTask *task);
void DigimonMenu_ShowBackgrounds(MenuTask *task);
void DigimonMenu_ClearVideo(void);
void DigimonMenu_LoadFonts(void);
void DigimonMenu_ReleaseFonts(void);
void DigimonMenu_OpenProfile(MenuTask *task);
void DigimonMenu_CloseProfile(void);
void DigimonMenu_OpenPartyStats(MenuTask *task);
void DigimonMenu_UpdatePartyStats(void);
void DigimonMenu_ClosePartyStats(void);
void DigimonMenu_OpenOverviewStats(MenuTask *task);
void DigimonMenu_CloseOverviewStats(void);
void DigimonMenu_OpenMovePanels(MenuTask *task);
void DigimonMenu_CloseMovePanels(void);
void DigimonMenu_DrawTraitName(s16 traitId, u8 window, s32 x, s16 y, u16 tile, s32 unused, u16 flags);
void DigimonMenu_OpenTraitPanels(MenuTask *task);
void DigimonMenu_CloseTraitPanels(void);
void DigimonMenu_OpenWornEquip(MenuTask *task);
void DigimonMenu_UpdateWornEquip(MenuTask *task);
void DigimonMenu_UpdateStats(MenuTask *task);
void DigimonMenu_OpenEquipPanels(MenuTask *task);
void DigimonMenu_CloseEquipPanels(void);
void DigimonMenu_StartPartyCursor(MenuTask *task);
void DigimonMenu_EndPartyCursor(MenuTask *task);
void DigimonMenu_OnPartyCursor(s32 place, s32 unused, PartyCursor *cursor);
void DigimonMenu_CreateButtons(MenuTask *task);
void DigimonMenu_HideButtons(MenuTask *task);
void DigimonMenu_DeleteButtons(MenuTask *task);
u8 DigimonMenu_AreButtonsGone(MenuTask *task);
void DigimonMenu_OnButtonCursor(s32 place, s32 unused, RoundMenu *menu);
void DigimonMenu_StartMoveCursor(MenuTask *task);
void DigimonMenu_EndMoveCursor(MenuTask *task);
void DigimonMenu_OnMoveCursor(s32 place, s32 cursorPlace, CursorTask *cursor);
void DigimonMenu_StartTraitCursor(MenuTask *task);
void DigimonMenu_EndTraitCursor(MenuTask *task);
void DigimonMenu_OnTraitCursor(s32 place, s32 unused, void *cursor);
void DigimonMenu_StartWornCursor(MenuTask *task);
void DigimonMenu_EndWornCursor(MenuTask *task);
void DigimonMenu_PauseWornCursor(MenuTask *task);
void DigimonMenu_ResumeWornCursor(MenuTask *task);
void DigimonMenu_OnWornCursor(s32 place, s32 unused, void *cursor);
void DigimonMenu_OpenWornMenu(MenuTask *task);
void DigimonMenu_CloseWornMenu(MenuTask *task);
void DigimonMenu_OnWornMenuCursor(s32 place, s32 unused, void *cursor);
void DigimonMenu_StartPlaceCursor(MenuTask *task);
void DigimonMenu_EndPlaceCursor(MenuTask *task);
void DigimonMenu_PausePlaceCursor(MenuTask *task);
void DigimonMenu_OnPlaceCursor(s32 place, s32 unused, void *cursor);
void DigimonMenu_OpenEquipList(MenuTask *task);
void DigimonMenu_CloseEquipList(MenuTask *task);
void DigimonMenu_PauseEquipList(MenuTask *task);
void DigimonMenu_ResumeEquipList(MenuTask *task);
void DigimonMenu_OnEquipListCursor(s32 place, s32 unused, void *cursor);
void DigimonMenu_OpenPieceMenu(MenuTask *task);
void DigimonMenu_ClosePieceMenu(MenuTask *task);
void DigimonMenu_OnPieceMenuCursor(s32 place, s32 unused, void *cursor);
void DigimonMenu_AskDiscard(MenuTask *task);
void DigimonMenu_CloseDiscardQuestion(MenuTask *task);
void DigimonMenu_OnDiscardCursor(s32 place, s32 unused, void *cursor);
void DigimonMenu_LoadMarkGraphic(void);
void DigimonMenu_ShowMarks(u8 mark0, u8 mark1, u8 mark2, u8 mark3, u8 mark4, u8 isReserve);
void DigimonMenu_UpdatePicture(MenuTask *task);
void DigimonMenu_RequestPicture(void);
void DigimonMenu_HidePicture(void);
void DigimonMenu_ShowPicture(void);

/* ---- functions ---- */

/* memory from the heap, counted for the statistics of the heap */
static inline void *Alloc(u32 size)
{
    void *memory = NNS_FndAllocFromExpHeapEx(gHeap, size, 4);

    if (memory) {
        Heap_CountAlloc();
    }
    if (Overlay_IsMapLoaded()) {
        u32 used = Heap_GetUsedSize();

        gHeapPeak = (used > gHeapPeak) ? used : gHeapPeak;
    }
    return memory;
}

/* closes a window at once if it is there */
#define CLOSE_WINDOW(window) \
    if ((window) != NO_WINDOW) { \
        Window_Close(window); \
        (window) = NO_WINDOW; \
    }

/* let a window slide to its place, or shrink; both use the local setup of the case */
#define SLIDE_WINDOW(windowId, x, y, slideSpeed) \
    setup.window = (windowId); \
    setup.goalX = (x); \
    setup.goalY = (y); \
    setup.speed = (slideSpeed); \
    WindowSlide_Start(&setup)

#define SHRINK_WINDOW(windowId) \
    setup.window = (windowId); \
    setup.flags = SHRINK_CLEAR_TEXT; \
    WindowShrink_Start(&setup)

/* the two pictures in the lower left corner, IMAGE_BUTTON_HINTS */
#define IS_CONFIRM_TAPPED() (Touch_IsTapInside(56, 168, 56, 16) != 0)
#define IS_BACK_TAPPED() (Touch_IsTapInside(0, 168, 56, 16) != 0)

/* 0x022935E4 was the screen tapped inside this field? */
s32 DigimonMenu_IsTapInside(s32 x, s32 y, s32 width, s32 height)
{
    s16 touchX;
    s16 touchY;

    if (Touch_IsTapped() == 0) {
        return 0;
    }
    touchX = Touch_GetX();
    touchY = Touch_GetY();
    if (x <= touchX && x + width >= touchX && y <= touchY && y + height >= touchY) {
        return 1;
    }
    return 0;
}

/* 0x0229364C takes everything of the menu down, but not the task */
void DigimonMenu_Free(MenuTask *task)
{
    s32 i;

    DigimonMenu_CloseProfile();
    DigimonMenu_ClosePartyStats();
    DigimonMenu_CloseOverviewStats();
    DigimonMenu_EndPartyCursor(task);
    DigimonMenu_DeleteButtons(task);
    Battle_FreePanelTexts();
    BattleSprite_DeleteAll(BATTLE_SPRITE_MAIN);
    BattleSprite_DeleteAll(BATTLE_SPRITE_SUB);
    BattleSprite_End();
    if (task->data->helpText.width != 0 && task->data->helpText.height != 0) {
        Text_Free(&task->data->helpText);
        memset(&task->data->helpText, 0, sizeof(Text));
    }
    if (task->data->buttonText.width != 0 && task->data->buttonText.height != 0) {
        Text_Free(&task->data->buttonText);
        memset(&task->data->buttonText, 0, sizeof(Text));
    }
    for (i = 0; i < BAG_ROWS; i++) {
        if (task->data->listRows[i].width != 0 && task->data->listRows[i].height != 0) {
            Text_Free(&task->data->listRows[i]);
            memset(&task->data->listRows[i], 0, sizeof(Text));
        }
    }
    Sprite_DeleteAllMain();
    Sprite_DeleteAllSub();
    DigimonMenu_FreeBackgrounds(task);
    DigimonMenu_ClearVideo();
    DigimonMenu_ReleaseFonts();
    CLOSE_WINDOW(task->upperWindow);
    CLOSE_WINDOW(task->statsWindow);
    CLOSE_WINDOW(task->partyOrMoveWindow);
    CLOSE_WINDOW(task->detailWindow);
    CLOSE_WINDOW(task->listWindow);
    CLOSE_WINDOW(task->ownTraitWindow);
    CLOSE_WINDOW(task->helpWindow);
    PanelGraphic_ReleaseMain();
    PanelGraphic_ReleaseSub();
}

/* 0x02293828 */
u8 DigimonMenu_IsClosed(void)
{
    return gDigimonMenu.task == 0;
}

/* 0x02293848 opens the menu with the party */
void DigimonMenu_Open(void)
{
    MenuTask *task;
    MenuData *data;
    ListPos *list;
    s32 i;

    EquipCache_Clear();
    Overlay_Load(OVERLAY_BATTLE);
    Overlay_Load(OVERLAY_OV01);
    Screen_SetMode(9);
    task = Task_Create(DigimonMenu_Task, 0x11d);
    gDigimonMenu.id = Task_GetId(task);
    gDigimonMenu.task = task;
    task->onEnd = DigimonMenu_OnEnd;
    task->save = &gSaveData;

    data = Alloc(sizeof(MenuData));
    task->data = data;
    memset(data, 0, sizeof(MenuData));
    for (i = 0; i < BAG_ROWS; i++) {
        task->data->iconSprites[i] = -1;
    }

    list = Alloc(sizeof(ListPos));
    task->lists[LIST_PARTY] = list;
    __builtin__clear(list, sizeof(ListPos));
    list = Alloc(sizeof(ListPos));
    task->lists[LIST_BUTTONS] = list;
    __builtin__clear(list, sizeof(ListPos));
    list = Alloc(sizeof(ListPos));
    task->lists[LIST_MOVES] = list;
    __builtin__clear(list, sizeof(ListPos));
    list = Alloc(sizeof(ListPos));
    task->lists[LIST_TRAITS] = list;
    __builtin__clear(list, sizeof(ListPos));
    list = Alloc(sizeof(ListPos));
    task->lists[LIST_WORN] = list;
    __builtin__clear(list, sizeof(ListPos));
    list = Alloc(sizeof(ListPos));
    task->lists[LIST_SMALL_MENU] = list;
    __builtin__clear(list, sizeof(ListPos));
    list = Alloc(sizeof(ListPos));
    task->lists[LIST_PLACES] = list;
    __builtin__clear(list, sizeof(ListPos));
    list = Alloc(sizeof(ListPos));
    task->lists[LIST_BAG] = list;
    __builtin__clear(list, sizeof(ListPos));
    list = Alloc(sizeof(ListPos));
    task->lists[LIST_DISCARD] = list;
    __builtin__clear(list, sizeof(ListPos));

    BattleSprite_Start(256, -1);
    BattleSprite_Start(-1, 256);
    task->state = PARTY_SET_UP;
    task->handles[HANDLE_SCROLL_BAR] = NO_TASK;
    task->handles[HANDLE_PARTY_CURSOR] = NO_TASK;
    task->handles[HANDLE_BUTTON_CURSOR] = NO_TASK;
    task->handles[HANDLE_ROW_CURSOR] = NO_TASK;
    task->handles[HANDLE_WORN_CURSOR] = NO_TASK;
    task->handles[HANDLE_SMALL_MENU_CURSOR] = NO_TASK;
    task->bagCursors[BAG_CURSOR_PLACES] = NO_TASK;
    task->bagCursors[1] = NO_TASK;
    task->bagCursors[2] = NO_TASK;
    task->bagCursors[BAG_CURSOR_LIST] = NO_TASK;
    task->upperWindow = NO_WINDOW;
    task->statsWindow = NO_WINDOW;
    task->partyOrMoveWindow = NO_WINDOW;
    task->detailWindow = NO_WINDOW;
    task->listWindow = NO_WINDOW;
    task->ownTraitWindow = NO_WINDOW;
    task->helpWindow = NO_WINDOW;
    task->pictureHidden = task->pictureRequested = 0;
    task->unusedNumber = -1;
    task->carriedMove = -1;
    task->carryMarkerSprite = -1;
    DigimonMenu_LoadBackgrounds(task);
    DigimonMenu_ShowBackgrounds(task);
    Window_SetLayersMain(2, 1);
    Window_SetLayersSub(2, 1);
    DigimonMenu_LoadFonts();
    PanelGraphic_LoadMain(1, 2);
    PanelGraphic_LoadSub(0, 2);
    task->upperWindow = PanelWindow_Open(10, WINDOW_SUB, 0, 0);
    task->data->upperTitleSprite = Sprite_CreateSub(IMAGE_TITLE_DIGIMON, 0, 0, 15, 0);
    task->data->buttonHintsSprite = Sprite_CreateMain(IMAGE_BUTTON_HINTS, 16, 168, 15, 0);
    Sprite_SetAnimMain(task->data->buttonHintsSprite, ANIM_HINTS_BOTH, ANIM_FOREVER);
    task->data->titleSprite = Sprite_CreateMain(IMAGE_TITLE_DIGIMON_MENU, 164, 176, 14, 0);
    Battle_InitPanels();
    BattleSprites_InitAll();
}

/* 0x02293F68 loads the pictures and fonts again after one of the two other screens; the task and its lists are still there */
void DigimonMenu_Reopen(void)
{
    MenuTask *task;

    Overlay_Load(OVERLAY_OV01);
    Screen_SetMode(9);
    BattleSprite_Start(256, -1);
    BattleSprite_Start(-1, 256);
    task = Task_GetById(gDigimonMenu.id);
    DigimonMenu_LoadBackgrounds(task);
    DigimonMenu_ShowBackgrounds(task);
    Window_SetLayersMain(2, 1);
    Window_SetLayersSub(2, 1);
    DigimonMenu_LoadFonts();
    PanelGraphic_LoadMain(1, 2);
    PanelGraphic_LoadSub(0, 2);
    task->upperWindow = PanelWindow_Open(10, WINDOW_SUB, 0, 0);
    task->data->upperTitleSprite = Sprite_CreateSub(IMAGE_TITLE_DIGIMON, 0, 0, 15, 0);
    task->data->buttonHintsSprite = Sprite_CreateMain(IMAGE_BUTTON_HINTS, 16, 168, 15, 0);
    Sprite_SetAnimMain(task->data->buttonHintsSprite, ANIM_HINTS_BOTH, ANIM_FOREVER);
    task->data->titleSprite = Sprite_CreateMain(IMAGE_TITLE_DIGIMON_MENU, 164, 176, 14, 0);
    Battle_InitPanels();
    BattleSprites_InitAll();
}

/* frees memory from Alloc, with the local memory */
#define FREE_MEMORY(address) \
    memory = (address); \
    if (memory != 0) { \
        Heap_CountFree(); \
    } \
    NNS_FndFreeToExpHeap(gHeap, memory)

/* 0x0229409C called when the task ends */
void DigimonMenu_OnEnd(void)
{
    MenuTask *task;
    void *memory;

    task = Task_GetCurrent();
    FREE_MEMORY(task->data);
    FREE_MEMORY(task->lists[LIST_PARTY]);
    FREE_MEMORY(task->lists[LIST_BUTTONS]);
    FREE_MEMORY(task->lists[LIST_MOVES]);
    FREE_MEMORY(task->lists[LIST_TRAITS]);
    FREE_MEMORY(task->lists[LIST_WORN]);
    FREE_MEMORY(task->lists[LIST_SMALL_MENU]);
    FREE_MEMORY(task->lists[LIST_PLACES]);
    FREE_MEMORY(task->lists[LIST_BAG]);
    FREE_MEMORY(task->lists[LIST_DISCARD]);
    gDigimonMenu.id = NO_TASK;
    gDigimonMenu.task = 0;
    TextFile_Close();
}

/* 0x0229420C the task: the party, the overview, the pages behind the round buttons. The functions of the cursors set the states that
 * lead from one to the other. */
void DigimonMenu_Task(void)
{
    MenuTask *task;
    s32 firstDone;
    s32 secondDone;
    s32 thirdDone;
    s32 fourthDone;

    task = Task_GetCurrent();
    Heap_GetUsedSize();
    Heap_GetBlockCount();
    switch (task->state) {
    case PARTY_SET_UP:
        task->partyOrMoveWindow = PanelWindow_Open(0, WINDOW_SUB, -16, 8);
        DigimonMenu_OpenPartyStats(task);
        Sprite_CreateAtMain(IMAGE_TITLE_DIGIMON_MENU, 164, 176, 14, 0, task->data->titleSprite);
        task->state++;
        break;
    case PARTY_SLIDE_IN: {
        WindowSlideSetup setup;

        SLIDE_WINDOW(task->partyOrMoveWindow, 1, 8, 1);
        task->state++;
        break;
    }
    case PARTY_SLIDE_IN_WAIT:
        if (WindowSlide_IsDone(task->partyOrMoveWindow) == 0) {
            break;
        }
        task->state++;
        break;
    case PARTY_SHOW_BOARD:
        PartyBoard_Open(256, 0, 11);
        Help_Show(HELP_TEXT_PARTY, &task->data->helpText, 2, 0, FONT_00, DRAW_SUB);
        task->state++;
        task->frames = 0;
        break;
    case PARTY_START_CURSOR:
        Battle_UpdatePanels();
        BattleSprites_UpdateAll();
        if (task->frames++ < 8) {
            break;
        }
        PartyBoard_SetPos(0, 0);
        DigimonMenu_StartPartyCursor(task);
        Sprite_SetAnimMain(task->data->buttonHintsSprite, ANIM_HINTS_BOTH, ANIM_FOREVER);
        task->state = PARTY_SHOWN;
        task->frames = 0;
        break;
    case PARTY_SHOWN:
        Battle_UpdatePanels();
        BattleSprites_UpdateAll();
        break;
    case TO_OVERVIEW: {
        WindowShrinkSetup setup;

        PartyBoard_Close();
        DigimonMenu_ClosePartyStats();
        MenuButtons_End();
        DigimonMenu_EndPartyCursor(task);
        SHRINK_WINDOW(task->partyOrMoveWindow);
        task->state++;
        break;
    }
    case TO_OVERVIEW_WAIT:
        if (WindowShrink_IsDone(task->partyOrMoveWindow) == 0) {
            break;
        }
        task->state++;
        break;
    case TO_OVERVIEW_CLOSE:
        CLOSE_WINDOW(task->partyOrMoveWindow);
        BattleSprite_DeleteAll(BATTLE_SPRITE_MAIN);
        BattleSprite_DeleteAll(BATTLE_SPRITE_SUB);
        task->state++;
        break;
    case TO_OVERVIEW_DONE:
        task->state = OVERVIEW_SET_UP;
        break;
    case MENU_LEAVE:
        PartyBoard_Close();
        DigimonMenu_EndPartyCursor(task);
        DigimonMenu_ClosePartyStats();
        BattleSprite_DeleteAll(BATTLE_SPRITE_MAIN);
        BattleSprite_DeleteAll(BATTLE_SPRITE_SUB);
        task->state = MENU_FREE;
        break;
    case OVERVIEW_SET_UP:
        DigimonMenu_CreateButtons(task);
        task->statsWindow = PanelWindow_Open(2, WINDOW_SUB, -16, 8);
        task->listWindow = PanelWindow_Open(0, 0, -31, 4);
        task->helpWindow = PanelWindow_Open(11, 0, 32, 14);
        Sprite_CreateAtMain(IMAGE_TITLE_DIGIMON_MENU, 164, 176, 14, 0, task->data->titleSprite);
        DigimonMenu_OpenProfile(task);
        DigimonMenu_OpenOverviewStats(task);
        DigimonMenu_RequestPicture();
        task->state++;
        break;
    case OVERVIEW_SLIDE_IN: {
        WindowSlideSetup setup;

        SLIDE_WINDOW(task->statsWindow, 1, 8, 1);
        SLIDE_WINDOW(task->listWindow, 1, 4, 1);
        SLIDE_WINDOW(task->helpWindow, 17, 14, 1);
        task->state++;
        break;
    }
    case OVERVIEW_SLIDE_IN_WAIT:
        firstDone = WindowSlide_IsDone(task->statsWindow);
        secondDone = WindowSlide_IsDone(task->listWindow);
        thirdDone = WindowSlide_IsDone(task->helpWindow);
        if (firstDone == 0 || secondDone == 0 || thirdDone == 0) {
            break;
        }
        task->state++;
        task->frames = 0;
        break;
    case OVERVIEW_SHOW_HELP:
        if (task->frames++ < 8) {
            break;
        }
        Help_Show(HELP_TEXT_OVERVIEW, &task->data->helpText, 2, 0, FONT_00, DRAW_SUB);
        Sprite_SetAnimMain(task->data->buttonHintsSprite, ANIM_HINTS_BOTH, ANIM_FOREVER);
        task->state = OVERVIEW_SHOWN;
        task->frames = 0;
        break;
    case TO_PAGE: {
        WindowShrinkSetup setup;

        MenuButtons_End();
        DigimonMenu_CloseProfile();
        DigimonMenu_CloseOverviewStats();
        SHRINK_WINDOW(task->statsWindow);
        SHRINK_WINDOW(task->listWindow);
        SHRINK_WINDOW(task->helpWindow);
        DigimonMenu_HideButtons(task);
        task->state++;
        break;
    }
    case TO_PAGE_WAIT:
        firstDone = WindowShrink_IsDone(task->statsWindow);
        secondDone = WindowShrink_IsDone(task->listWindow);
        thirdDone = WindowShrink_IsDone(task->helpWindow);
        fourthDone = DigimonMenu_AreButtonsGone(task);
        if (firstDone == 0 || secondDone == 0 || thirdDone == 0 || fourthDone == 0) {
            break;
        }
        task->state++;
        break;
    case TO_PAGE_CLOSE:
        CLOSE_WINDOW(task->statsWindow);
        CLOSE_WINDOW(task->listWindow);
        CLOSE_WINDOW(task->helpWindow);
        task->state++;
        break;
    case TO_PAGE_DONE:
        TextFile_Close();
        switch (task->lists[LIST_BUTTONS]->row) {
        case BUTTON_MOVES:
            Sprite_SetAnimMain(task->data->buttonHintsSprite, ANIM_HINTS_BACK, ANIM_FOREVER);
            task->state = MOVES_SET_UP;
            break;
        case BUTTON_TRAITS:
            Sprite_SetAnimMain(task->data->buttonHintsSprite, ANIM_HINTS_BACK, ANIM_FOREVER);
            task->state = TRAITS_SET_UP;
            break;
        case BUTTON_EXP:
            task->state = EXP_FADE_OUT;
            break;
        case BUTTON_DIGIVOLUTIONS:
            task->state = DIGIVOLUTIONS_FADE_OUT;
            break;
        case BUTTON_EQUIPMENT:
            task->state = EQUIP_SET_UP;
            break;
        }
        break;
    case BACK_TO_PARTY: {
        WindowShrinkSetup setup;

        DigimonMenu_CloseProfile();
        DigimonMenu_CloseOverviewStats();
        SHRINK_WINDOW(task->statsWindow);
        SHRINK_WINDOW(task->listWindow);
        SHRINK_WINDOW(task->helpWindow);
        DigimonMenu_HideButtons(task);
        task->lists[LIST_BUTTONS]->row = BUTTON_MOVES;
        TextFile_Close();
        task->state++;
        break;
    }
    case BACK_TO_PARTY_WAIT:
        firstDone = WindowShrink_IsDone(task->statsWindow);
        secondDone = WindowShrink_IsDone(task->listWindow);
        thirdDone = WindowShrink_IsDone(task->helpWindow);
        fourthDone = DigimonMenu_AreButtonsGone(task);
        if (firstDone == 0 || secondDone == 0 || thirdDone == 0 || fourthDone == 0) {
            break;
        }
        task->state++;
        break;
    case BACK_TO_PARTY_CLOSE:
        CLOSE_WINDOW(task->statsWindow);
        CLOSE_WINDOW(task->listWindow);
        CLOSE_WINDOW(task->helpWindow);
        BattleSprite_DeleteAll(BATTLE_SPRITE_MAIN);
        BattleSprite_DeleteAll(BATTLE_SPRITE_SUB);
        task->state++;
        break;
    case MOVES_SET_UP:
        task->statsWindow = PanelWindow_Open(0, WINDOW_SUB, -17, 7);
        task->detailWindow = PanelWindow_Open(4, 0, -32, 3);
        task->partyOrMoveWindow = PanelWindow_Open(1, WINDOW_SUB, 32, 7);
        Help_Show(HELP_TEXT_MOVES, &task->data->helpText, 2, 0, FONT_00, DRAW_SUB);
        DigimonMenu_OpenMovePanels(task);
        Sprite_CreateAtMain(IMAGE_TITLE_MOVES, 164, 176, 14, 0, task->data->titleSprite);
        DigimonMenu_HidePicture();
        task->state++;
        break;
    case MOVES_SLIDE_IN: {
        WindowSlideSetup setup;

        SLIDE_WINDOW(task->statsWindow, 1, 7, 1);
        SLIDE_WINDOW(task->detailWindow, 2, 3, 2);
        SLIDE_WINDOW(task->partyOrMoveWindow, 16, 7, 1);
        task->state++;
    }
    /* goes on in the same frame, unlike the other pages */
    case MOVES_SLIDE_IN_WAIT:
        firstDone = WindowSlide_IsDone(task->statsWindow);
        secondDone = WindowSlide_IsDone(task->detailWindow);
        thirdDone = WindowSlide_IsDone(task->partyOrMoveWindow);
        if (firstDone == 0 || secondDone == 0 || thirdDone == 0) {
            break;
        }
        task->state++;
        break;
    case MOVES_START_CURSOR:
        DigimonMenu_StartMoveCursor(task);
        task->state = MOVES_SHOWN;
        break;
    case LEAVE_MOVES: {
        WindowShrinkSetup setup;

        DigimonMenu_EndMoveCursor(task);
        SHRINK_WINDOW(task->statsWindow);
        SHRINK_WINDOW(task->detailWindow);
        SHRINK_WINDOW(task->partyOrMoveWindow);
        DigimonMenu_CloseMovePanels();
        task->state++;
        break;
    }
    case LEAVE_MOVES_WAIT:
        firstDone = WindowShrink_IsDone(task->statsWindow);
        secondDone = WindowShrink_IsDone(task->detailWindow);
        thirdDone = WindowShrink_IsDone(task->partyOrMoveWindow);
        if (firstDone == 0 || secondDone == 0 || thirdDone == 0) {
            break;
        }
        task->state++;
        break;
    case LEAVE_MOVES_DONE:
        CLOSE_WINDOW(task->statsWindow);
        CLOSE_WINDOW(task->detailWindow);
        CLOSE_WINDOW(task->partyOrMoveWindow);
        DigimonMenu_ShowPicture();
        task->state = OVERVIEW_SET_UP;
        TextFile_Close();
        break;
    case TRAITS_SET_UP:
        task->statsWindow = PanelWindow_Open(0, WINDOW_SUB, -17, 7);
        task->detailWindow = PanelWindow_Open(16, 0, -17, 2);
        task->listWindow = PanelWindow_Open(8, 0, 32, 4);
        task->ownTraitWindow = PanelWindow_Open(14, 0, 32, 15);
        Help_Show(HELP_TEXT_TRAITS, &task->data->helpText, 2, 0, FONT_00, DRAW_SUB);
        DigimonMenu_OpenTraitPanels(task);
        Sprite_CreateAtMain(IMAGE_TITLE_TRAITS, 164, 176, 14, 0, task->data->titleSprite);
        task->state++;
        break;
    case TRAITS_SLIDE_IN: {
        WindowSlideSetup setup;

        SLIDE_WINDOW(task->statsWindow, 1, 7, 1);
        SLIDE_WINDOW(task->detailWindow, 1, 2, 1);
        SLIDE_WINDOW(task->listWindow, 16, 4, 1);
        SLIDE_WINDOW(task->ownTraitWindow, 16, 15, 1);
        task->state++;
        break;
    }
    case TRAITS_SLIDE_IN_WAIT:
        firstDone = WindowSlide_IsDone(task->statsWindow);
        secondDone = WindowSlide_IsDone(task->detailWindow);
        thirdDone = WindowSlide_IsDone(task->listWindow);
        fourthDone = WindowSlide_IsDone(task->ownTraitWindow);
        if (firstDone == 0 || secondDone == 0 || thirdDone == 0 || fourthDone == 0) {
            break;
        }
        task->state++;
        break;
    case TRAITS_START_CURSOR:
        DigimonMenu_StartTraitCursor(task);
        task->state = TRAITS_SHOWN;
        break;
    case LEAVE_TRAITS: {
        WindowShrinkSetup setup;

        DigimonMenu_EndTraitCursor(task);
        SHRINK_WINDOW(task->statsWindow);
        SHRINK_WINDOW(task->detailWindow);
        SHRINK_WINDOW(task->listWindow);
        SHRINK_WINDOW(task->ownTraitWindow);
        DigimonMenu_CloseTraitPanels();
        task->state++;
        break;
    }
    case LEAVE_TRAITS_WAIT:
        firstDone = WindowShrink_IsDone(task->statsWindow);
        secondDone = WindowShrink_IsDone(task->detailWindow);
        thirdDone = WindowShrink_IsDone(task->listWindow);
        fourthDone = WindowShrink_IsDone(task->ownTraitWindow);
        if (firstDone == 0 || secondDone == 0 || thirdDone == 0 || fourthDone == 0) {
            break;
        }
        task->state++;
        break;
    case LEAVE_TRAITS_DONE:
        CLOSE_WINDOW(task->statsWindow);
        CLOSE_WINDOW(task->detailWindow);
        CLOSE_WINDOW(task->listWindow);
        CLOSE_WINDOW(task->ownTraitWindow);
        task->state = OVERVIEW_SET_UP;
        TextFile_Close();
        break;
    case EXP_FADE_OUT:
        Palette_FadeOutMain(COLORS_BG, PALETTE_COLORS, 0, 0, 4);
        Palette_FadeOutMain(COLORS_OBJ, PALETTE_COLORS, 0, 0, 4);
        Palette_FadeOutMain(COLORS_OBJ_EXT, FADED_EXT_COLORS, 0, 0, 4);
        Palette_FadeOutSub(COLORS_BG, PALETTE_COLORS, 0, 0, 4);
        Palette_FadeOutSub(COLORS_OBJ, PALETTE_COLORS, 0, 0, 4);
        Palette_FadeOutSub(COLORS_OBJ_EXT, FADED_EXT_COLORS, 0, 0, 4);
        task->state++;
        return;
    case EXP_FREE:
        if (Palette_IsFadingMain(PALETTE_EFFECT_ALL) == 1) {
            return;
        }
        DigimonMenu_Free(task);
        task->state++;
        return;
    case EXP_OPEN:
        SpeciesExp_Open(task->data->digimon);
        task->state++;
        return;
    case EXP_WAIT:
        if (SpeciesExp_IsOpen() == 0) {
            task->state++;
        }
        return;
    case EXP_REOPEN:
        DigimonMenu_Reopen();
        task->state++;
        return;
    case EXP_DONE:
        DigimonMenu_RequestPicture();
        task->state = OVERVIEW_SET_UP;
        TextFile_Close();
        break;
    case DIGIVOLUTIONS_FADE_OUT:
        Palette_FadeOutMain(COLORS_BG, PALETTE_COLORS, 0, 0, 4);
        Palette_FadeOutMain(COLORS_OBJ, PALETTE_COLORS, 0, 0, 4);
        Palette_FadeOutMain(COLORS_OBJ_EXT, FADED_EXT_COLORS, 0, 0, 4);
        Palette_FadeOutSub(COLORS_BG, PALETTE_COLORS, 0, 0, 4);
        Palette_FadeOutSub(COLORS_OBJ, PALETTE_COLORS, 0, 0, 4);
        Palette_FadeOutSub(COLORS_OBJ_EXT, FADED_EXT_COLORS, 0, 0, 4);
        task->state++;
        return;
    case DIGIVOLUTIONS_FREE:
        if (Palette_IsFadingMain(PALETTE_EFFECT_ALL) == 1) {
            return;
        }
        DigimonMenu_Free(task);
        task->state++;
        return;
    case DIGIVOLUTIONS_OPEN:
        DigivolutionScreen_Open(task->data->digimon);
        task->state++;
        return;
    case DIGIVOLUTIONS_WAIT:
        if (DigivolutionScreen_IsClosed() == 1) {
            task->state++;
        }
        return;
    case DIGIVOLUTIONS_REOPEN:
        DigimonMenu_Reopen();
        task->state++;
        return;
    case DIGIVOLUTIONS_DONE:
        DigimonMenu_RequestPicture();
        task->state = OVERVIEW_SET_UP;
        TextFile_Close();
        break;
    case EQUIP_SET_UP:
        task->statsWindow = PanelWindow_Open(0, WINDOW_SUB, -17, 7);
        task->detailWindow = PanelWindow_Open(3, 0, -17, 2);
        task->listWindow = PanelWindow_Open(9, 0, 32, 4);
        Help_Show(HELP_TEXT_EQUIP, &task->data->helpText, 2, 0, FONT_00, DRAW_SUB);
        DigimonMenu_OpenEquipPanels(task);
        Sprite_CreateAtMain(IMAGE_TITLE_EQUIP, 164, 176, 14, 0, task->data->titleSprite);
        task->state++;
        break;
    case EQUIP_SLIDE_IN: {
        WindowSlideSetup setup;

        SLIDE_WINDOW(task->statsWindow, 1, 7, 1);
        SLIDE_WINDOW(task->detailWindow, 1, 2, 1);
        SLIDE_WINDOW(task->listWindow, 16, 4, 1);
        task->state++;
        break;
    }
    case EQUIP_SLIDE_IN_WAIT:
        firstDone = WindowSlide_IsDone(task->statsWindow);
        secondDone = WindowSlide_IsDone(task->detailWindow);
        thirdDone = WindowSlide_IsDone(task->listWindow);
        if (firstDone == 0 || secondDone == 0 || thirdDone == 0) {
            break;
        }
        task->state++;
        break;
    case EQUIP_START_CURSOR:
        DigimonMenu_StartWornCursor(task);
        task->state = EQUIP_SHOWN;
        break;
    case WORN_MENU_OPEN:
        DigimonMenu_OpenWornMenu(task);
        task->state++;
        break;
    case WORN_MENU_TO_BAG:
        DigimonMenu_CloseWornMenu(task);
        DigimonMenu_ResumeWornCursor(task);
        task->state = TO_BAG;
        TextFile_Close();
        break;
    case WORN_MENU_UNUSED_CLOSE:
        DigimonMenu_CloseWornMenu(task);
        DigimonMenu_ResumeWornCursor(task);
        task->state = EQUIP_SHOWN;
        TextFile_Close();
        break;
    case WORN_MENU_CLOSE:
        DigimonMenu_CloseWornMenu(task);
        DigimonMenu_ResumeWornCursor(task);
        task->state = EQUIP_SHOWN;
        TextFile_Close();
        break;
    case LEAVE_EQUIP: {
        WindowShrinkSetup setup;

        DigimonMenu_EndWornCursor(task);
        SHRINK_WINDOW(task->statsWindow);
        SHRINK_WINDOW(task->detailWindow);
        SHRINK_WINDOW(task->listWindow);
        DigimonMenu_CloseEquipPanels();
        task->state++;
        break;
    }
    case LEAVE_EQUIP_WAIT:
        firstDone = WindowShrink_IsDone(task->statsWindow);
        secondDone = WindowShrink_IsDone(task->detailWindow);
        thirdDone = WindowShrink_IsDone(task->listWindow);
        if (firstDone == 0 || secondDone == 0 || thirdDone == 0) {
            break;
        }
        task->state++;
        break;
    case LEAVE_EQUIP_DONE:
        CLOSE_WINDOW(task->statsWindow);
        CLOSE_WINDOW(task->detailWindow);
        CLOSE_WINDOW(task->listWindow);
        task->state = OVERVIEW_SET_UP;
        TextFile_Close();
        break;
    case TO_BAG: {
        WindowShrinkSetup setup;

        DigimonMenu_EndWornCursor(task);
        SHRINK_WINDOW(task->listWindow);
        WornEquipPanel_DeleteSprites(0);
        WornEquipPanel_Close(0);
        task->state++;
        break;
    }
    case TO_BAG_WAIT:
        if (WindowShrink_IsDone(task->listWindow) == 0) {
            break;
        }
        CLOSE_WINDOW(task->listWindow);
        task->state++;
        break;
    case BAG_OPEN_WINDOW:
        task->listWindow = PanelWindow_Open(7, 0, 32, 4);
        task->state++;
        break;
    case BAG_SLIDE_IN: {
        WindowSlideSetup setup;

        SLIDE_WINDOW(task->listWindow, 16, 4, 1);
        task->state++;
        break;
    }
    case BAG_SLIDE_IN_WAIT:
        if (WindowSlide_IsDone(task->listWindow) == 0) {
            break;
        }
        task->state++;
        break;
    case BAG_START_TABS:
        DigimonMenu_StartPlaceCursor(task);
        task->state = BAG_SKIP_TABS;
        break;
    case BAG_SKIP_TABS:
        DigimonMenu_PausePlaceCursor(task);
        MenuButtons_End();
        task->state = BAG_OPEN_LIST;
        break;
    case BAG_OPEN_LIST:
        DigimonMenu_OpenEquipList(task);
        task->state++;
        break;
    case BAG_EQUIPPED:
        MenuButtons_End();
        DigimonMenu_CloseEquipList(task);
        task->state = LEAVE_BAG;
        break;
    case BAG_CANCELLED:
        DigimonMenu_CloseEquipList(task);
        MenuButtons_End();
        task->state = LEAVE_BAG;
        break;
    case LEAVE_BAG: {
        WindowShrinkSetup setup;

        DigimonMenu_EndPlaceCursor(task);
        SHRINK_WINDOW(task->listWindow);
        task->state++;
        break;
    }
    case LEAVE_BAG_WAIT:
        if (WindowShrink_IsDone(task->listWindow) == 0) {
            break;
        }
        CLOSE_WINDOW(task->listWindow);
        task->state++;
        break;
    case LEAVE_BAG_OPEN_WORN:
        TextFile_Close();
        task->listWindow = PanelWindow_Open(9, 0, 32, 4);
        DigimonMenu_OpenWornEquip(task);
        task->state++;
        break;
    case LEAVE_BAG_SLIDE_IN: {
        WindowSlideSetup setup;

        SLIDE_WINDOW(task->listWindow, 16, 4, 1);
        task->state++;
        break;
    }
    case LEAVE_BAG_SLIDE_IN_WAIT:
        if (WindowSlide_IsDone(task->listWindow) == 0) {
            break;
        }
        task->state++;
        break;
    case LEAVE_BAG_DONE:
        DigimonMenu_StartWornCursor(task);
        task->state = EQUIP_SHOWN;
        break;
    case PIECE_MENU_OPEN:
        DigimonMenu_OpenPieceMenu(task);
        task->state++;
        break;
    case PIECE_EQUIPPED:
        DigimonMenu_ClosePieceMenu(task);
        task->state = BAG_EQUIPPED;
        break;
    case DISCARD_ASK:
        DigimonMenu_ClosePieceMenu(task);
        DigimonMenu_AskDiscard(task);
        task->state++;
        break;
    case DISCARD_NO:
        DigimonMenu_ResumeEquipList(task);
        task->state = BAG_LIST_SHOWN;
        break;
    case DISCARD_YES: {
        ItemSlot *piece = task->data->pieces[task->lists[LIST_BAG]->row + task->lists[LIST_BAG]->top];

        if (piece != 0) {
            Bag_RemoveEquip(piece->id);
            DigimonMenu_CloseEquipList(task);
        }
        task->state++;
        break;
    }
    case DISCARD_DONE:
        task->state = BAG_OPEN_LIST;
        break;
    case PIECE_MENU_QUIT:
        task->state = PIECE_MENU_CLOSE;
        break;
    case PIECE_MENU_CLOSE:
        DigimonMenu_ClosePieceMenu(task);
        DigimonMenu_ResumeEquipList(task);
        task->state = BAG_LIST_SHOWN;
        break;
    case MENU_FREE:
        DigimonMenu_Free(task);
        task->state++;
        return;
    case MENU_END:
        Task_End(task);
        return;
    case BACK_TO_PARTY_DONE:
        task->state = PARTY_SET_UP;
        break;
    case OVERVIEW_SHOWN:
    case MOVES_SHOWN:
    case BAG_LIST_SHOWN:
    case EQUIP_SHOWN:
    case BAG_TABS_SHOWN:
    case PIECE_MENU_SHOWN:
    case WORN_MENU_SHOWN:
    case DISCARD_ASKED:
        break;
    }
    DigimonMenu_UpdatePicture(task);
}

/* 0x02295CBC loads the four backgrounds; palette, characters and screen of each from its list of files */
void DigimonMenu_LoadBackgrounds(MenuTask *task)
{
    char *const *files;

    files = Background_GetFiles(BACKGROUND_PATTERN);
    task->data->backgrounds[BACK_SUB].paletteFile = File_LoadPalette(&task->data->backgrounds[BACK_SUB].palette, files[0]);
    task->data->backgrounds[BACK_SUB].charFile = File_LoadChars(&task->data->backgrounds[BACK_SUB].chars, files[1]);
    task->data->backgrounds[BACK_SUB].screenFile = File_LoadScreen(&task->data->backgrounds[BACK_SUB].screen, files[2]);
    files = Background_GetFiles(BACKGROUND_PATTERN);
    task->data->backgrounds[BACK_MAIN].paletteFile = File_LoadPalette(&task->data->backgrounds[BACK_MAIN].palette, files[0]);
    task->data->backgrounds[BACK_MAIN].charFile = File_LoadChars(&task->data->backgrounds[BACK_MAIN].chars, files[1]);
    task->data->backgrounds[BACK_MAIN].screenFile = File_LoadScreen(&task->data->backgrounds[BACK_MAIN].screen, files[2]);
    files = Background_GetFiles(BACKGROUND_LOWER_FRAME);
    task->data->backgrounds[BACK_HELP].paletteFile = File_LoadPalette(&task->data->backgrounds[BACK_HELP].palette, files[0]);
    task->data->backgrounds[BACK_HELP].charFile = File_LoadChars(&task->data->backgrounds[BACK_HELP].chars, files[1]);
    task->data->backgrounds[BACK_HELP].screenFile = File_LoadScreen(&task->data->backgrounds[BACK_HELP].screen, files[2]);
    files = Background_GetFiles(BACKGROUND_MARKS);
    task->data->backgrounds[BACK_MARKS].paletteFile = File_LoadPalette(&task->data->backgrounds[BACK_MARKS].palette, files[0]);
    task->data->backgrounds[BACK_MARKS].charFile = File_LoadChars(&task->data->backgrounds[BACK_MARKS].chars, files[1]);
    task->data->backgrounds[BACK_MARKS].screenFile = File_LoadScreen(&task->data->backgrounds[BACK_MARKS].screen, files[2]);
}

/* frees a loaded file, with the local file; the second test is needed for the same bytes */
#define FREE_FILE(field) \
    file = (field); \
    if (file != 0) { \
        if (file != 0) { \
            Heap_CountFree(); \
        } \
        NNS_FndFreeToExpHeap(gHeap, file); \
        (field) = 0; \
    }

/* 0x02295E18 stops their moving colours and frees them */
void DigimonMenu_FreeBackgrounds(MenuTask *task)
{
    void *file;

    PaletteCycle_StopSub(task->subPaletteCycle);
    PaletteCycle_StopMain(task->mainPaletteCycle);
    FREE_FILE(task->data->backgrounds[BACK_SUB].paletteFile);
    FREE_FILE(task->data->backgrounds[BACK_SUB].charFile);
    FREE_FILE(task->data->backgrounds[BACK_SUB].screenFile);
    FREE_FILE(task->data->backgrounds[BACK_MAIN].paletteFile);
    FREE_FILE(task->data->backgrounds[BACK_MAIN].charFile);
    FREE_FILE(task->data->backgrounds[BACK_MAIN].screenFile);
    FREE_FILE(task->data->backgrounds[BACK_HELP].paletteFile);
    FREE_FILE(task->data->backgrounds[BACK_HELP].charFile);
    FREE_FILE(task->data->backgrounds[BACK_HELP].screenFile);
    FREE_FILE(task->data->backgrounds[BACK_MARKS].paletteFile);
    FREE_FILE(task->data->backgrounds[BACK_MARKS].charFile);
    FREE_FILE(task->data->backgrounds[BACK_MARKS].screenFile);
}

/* 0x022960A8 puts the first three into video memory and starts their moving colours; DigimonMenu_LoadMarkGraphic does the fourth */
void DigimonMenu_ShowBackgrounds(MenuTask *task)
{
    VramRequest request = {0};
    ScreenCopy copy = {0};
    CharacterData *chars;
    PaletteData *palette;
    ScreenData *screen;
    u32 colorCount;

    chars = task->data->backgrounds[BACK_SUB].chars;
    request.src = chars->data;
    request.dst = G2S_GetBG0CharPtr();
    request.size = chars->size;
    Video_QueueCopy(&request);
    palette = task->data->backgrounds[BACK_SUB].palette;
    colorCount = Palette_GetSize(task->data->backgrounds[BACK_SUB].paletteFile, palette) / 2;
    Palette_LoadSub(COLORS_BG, (u16)colorCount, palette->data);
    task->subPaletteCycle = PaletteCycle_StartSub(2, 14, 6, 1, PALETTE_ENDLESS);
    screen = task->data->backgrounds[BACK_SUB].screen;
    copy.bg = 0;
    copy.firstTile = 0;
    copy.palette = 0;
    copy.x = 0;
    copy.y = 0;
    copy.srcX = 0;
    copy.srcY = 0;
    copy.width = SCREEN_TILES_X;
    copy.height = 32;
    copy.src = screen->data;
    copy.srcWidth = SCREEN_TILES_X;
    copy.srcHeight = 32;
    Background_CopyScreenSub(&copy);

    chars = task->data->backgrounds[BACK_MAIN].chars;
    request.src = chars->data;
    request.dst = G2_GetBG0CharPtr();
    request.size = chars->size;
    Video_QueueCopy(&request);
    palette = task->data->backgrounds[BACK_MAIN].palette;
    colorCount = Palette_GetSize(task->data->backgrounds[BACK_MAIN].paletteFile, palette) / 2;
    Palette_LoadMain(COLORS_BG, (u16)colorCount, palette->data);
    task->mainPaletteCycle = PaletteCycle_StartMain(2, 14, 6, 1, PALETTE_ENDLESS);
    screen = task->data->backgrounds[BACK_MAIN].screen;
    copy.bg = 0;
    copy.firstTile = 0;
    copy.palette = 0;
    copy.x = 0;
    copy.y = 0;
    copy.srcX = 0;
    copy.srcY = 0;
    copy.width = SCREEN_TILES_X;
    copy.height = 32;
    copy.src = screen->data;
    copy.srcWidth = SCREEN_TILES_X;
    copy.srcHeight = 32;
    Background_CopyScreenMain(&copy);

    chars = task->data->backgrounds[BACK_HELP].chars;
    request.src = chars->data;
    request.dst = (u8 *)G2_GetBG2CharPtr() + 0x7000;    /* tile 0x380 */
    request.size = chars->size;
    Video_QueueCopy(&request);
    palette = task->data->backgrounds[BACK_HELP].palette;
    colorCount = Palette_GetSize(task->data->backgrounds[BACK_HELP].paletteFile, palette) / 2;
    Palette_LoadMain(COLORS_BG + 5 * 16, (u16)colorCount, palette->data);
    screen = task->data->backgrounds[BACK_HELP].screen;
    copy.bg = 2;
    copy.firstTile = 0x380;
    copy.palette = 5;
    copy.x = 0;
    copy.y = 0;
    copy.srcX = 0;
    copy.srcY = 0;
    copy.width = SCREEN_TILES_X;
    copy.height = 32;
    copy.src = screen->data;
    copy.srcWidth = SCREEN_TILES_X;
    copy.srcHeight = 32;
    Background_CopyScreenMain(&copy);
    Background_SetScrollMain(0, 0, 0);
    Background_SetScrollMain(1, 0, 0);
    Background_SetScrollMain(2, 0, 0);
    Background_SetScrollMain(3, 0, 0);
    Background_SetScrollSub(0, 0, 0);
    Background_SetScrollSub(1, 0, 0);
    Background_SetScrollSub(2, 0, 0);
    Background_SetScrollSub(3, 0, 0);
}

/* 0x022963A4 clears the video memory of both engines and gives its banks back */
void DigimonMenu_ClearVideo(void)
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

/* 0x0229644C */
void DigimonMenu_LoadFonts(void)
{
    Font_LoadMain(FONT_DG, 3, 15);
    Font_LoadMain(FONT_00, 5, 15);
    Font_LoadMain(FONT_S, 7, 15);
    Font_LoadMain(FONT_S2, 9, 15);
    Font_LoadMain(FONT_N, 10, 15);
    Font_LoadMain(FONT_S, 11, 16);
    Font_LoadMain(FONT_S2, 12, 16);
    Font_LoadSub(FONT_DG, 2, 15);
    Font_LoadSub(FONT_00, 4, 15);
    Font_LoadSub(FONT_S, 6, 15);
    Font_LoadSub(FONT_S2, 8, 15);
}

/* 0x02296504 */
void DigimonMenu_ReleaseFonts(void)
{
    Font_ReleaseMain(FONT_DG);
    Font_ReleaseMain(FONT_00);
    Font_ReleaseMain(FONT_S);
    Font_ReleaseMain(FONT_N);
    Font_ReleaseMain(FONT_S2);
    Font_ReleaseMain(FONT_S);
    Font_ReleaseMain(FONT_S2);
    Font_ReleaseSub(FONT_DG);
    Font_ReleaseSub(FONT_00);
    Font_ReleaseSub(FONT_S);
    Font_ReleaseSub(FONT_S2);
}

/* 0x02296564 the overview's panel on the sub screen */
void DigimonMenu_OpenProfile(MenuTask *task)
{
    ProfilePanelSetup setup;

    setup.digimon = task->data->digimon;
    setup.window = task->statsWindow;
    setup.x = 1;
    setup.y = 1;
    setup.labelPalette = 0;
    setup.elementPalette = 1;
    setup.friendshipPalette = 2;
    setup.unreadPalette = 14;
    setup.textColors[0] = 0;
    setup.textColors[1] = 0;
    setup.textColors[2] = 0;
    setup.textColors[3] = 0;
    setup.textColors[4] = 0;
    setup.priority = 2;
    setup.bg = 2;
    setup.tile = 0x50;
    setup.font = FONT_00;
    setup.flags = DRAW_SUB | DRAW_RIGHT;
    ProfilePanel_Open(0, &setup);
}

/* 0x022965E8 */
void DigimonMenu_CloseProfile(void)
{
    ProfilePanel_DeleteSprites(0);
    ProfilePanel_Close(0);
}

/* 0x02296600 the status of the Digimon under the party cursor, on the sub screen */
void DigimonMenu_OpenPartyStats(MenuTask *task)
{
    StatusPanelSetup setup;

    MI_CpuFill8(&setup, 0, sizeof(setup));
    setup.digimon = task->data->digimon;
    setup.window = task->partyOrMoveWindow;
    setup.x = 1;
    setup.y = 5;
    setup.nameX = 1;
    setup.nameY = 1;
    setup.labelPalette = 0;
    setup.hpLabelPalette = 1;
    setup.iconPalette = 2;
    setup.gaugePalette = 14;
    setup.bg = 2;
    setup.tile = 0x50;
    setup.font = FONT_00;
    setup.flags = DRAW_SUB;
    setup.priority = 2;
    setup.showBonuses = 1;
    StatusPanel_Open(0, &setup);
}

/* 0x02296690 */
void DigimonMenu_UpdatePartyStats(void)
{
    MenuTask *task;

    if (gDigimonMenu.task == 0) {
        return;
    }
    task = Task_GetById(gDigimonMenu.id);
    StatusPanel_SetDigimon(0, task->data->digimon);
}

/* 0x022966C4 */
void DigimonMenu_ClosePartyStats(void)
{
    StatusPanel_DeleteSprites(0);
    StatusPanel_Close(0);
}

/* 0x022966DC the overview's panel on the main screen */
void DigimonMenu_OpenOverviewStats(MenuTask *task)
{
    StatusPanelSetup setup;

    MI_CpuFill8(&setup, 0, sizeof(setup));
    setup.digimon = task->data->digimon;
    setup.window = task->listWindow;
    setup.x = 1;
    setup.y = 5;
    setup.nameX = 1;
    setup.nameY = 1;
    setup.labelPalette = 2;
    setup.hpLabelPalette = 3;
    setup.iconPalette = 4;
    setup.gaugePalette = 14;
    setup.bg = 2;
    setup.tile = 0x30;
    setup.font = FONT_00;
    setup.flags = DRAW_NORMAL;
    setup.priority = 1;
    setup.showBonuses = 1;
    StatusPanel_Open(0, &setup);
}

/* 0x02296774 */
void DigimonMenu_CloseOverviewStats(void)
{
    StatusPanel_DeleteSprites(0);
    StatusPanel_Close(0);
}

/* 0x0229678C the list of moves on the main screen, the first move and the status on the sub screen */
void DigimonMenu_OpenMovePanels(MenuTask *task)
{
    StatusPanelSetup status;
    MovePanelSetup move;
    MoveListPanelSetup list;
    Species *species;
    DigimonData *digimon;

    species = Species_GetRecord(task->data->digimon->species);
    list.digimon = task->data->digimon;
    list.window = task->detailWindow;
    list.x = 1;
    list.y = 0;
    list.unreadPalette = 2;
    list.arrowPalette = 3;
    list.headerPalette = 4;
    list.elementPalette = 5;
    list.rangePalettes[0] = 6;
    list.rangePalettes[1] = 7;
    list.rangePalettes[2] = 8;
    list.rangePalettes[3] = 9;
    list.rangePalettes[4] = 10;
    list.rangePalettes[5] = 11;
    list.bg = 2;
    list.tile = 1;
    list.font = FONT_00;
    list.flags = DRAW_NORMAL;
    MoveListPanel_Open(0, &list);
    digimon = task->data->digimon;
    if (digimon->level >= species->learnLevels[0]) {
        move.moveId = digimon->moves[0];
    } else {
        move.moveId = NO_MOVE;
    }
    move.window = task->partyOrMoveWindow;
    move.x = 0;
    move.y = 4;
    move.nameX = 1;
    move.nameY = 1;
    move.labelPalette = 0;
    move.elementPalette = 1;
    move.rangePalette = 2;
    move.bg = 2;
    move.tile = 0x50;
    move.font = FONT_00;
    move.flags = DRAW_SUB;
    MovePanel_Open(0, &move);
    MI_CpuFill8(&status, 0, sizeof(status));
    status.digimon = task->data->digimon;
    status.window = task->statsWindow;
    status.x = 1;
    status.y = 5;
    status.nameX = 1;
    status.nameY = 1;
    status.labelPalette = 3;
    status.hpLabelPalette = 4;
    status.iconPalette = 5;
    status.gaugePalette = 14;
    status.bg = 2;
    status.tile = 0xda;
    status.font = FONT_00;
    status.flags = DRAW_SUB;
    status.priority = 2;
    status.showBonuses = 1;
    StatusPanel_Open(0, &status);
}

/* 0x0229693C */
void DigimonMenu_CloseMovePanels(void)
{
    StatusPanel_DeleteSprites(0);
    StatusPanel_Close(0);
    MovePanel_DeleteSprites(0);
    MovePanel_Close(0);
    MoveListPanel_DeleteSprites(0);
    MoveListPanel_Close(0);
}

/* 0x02296974 writes the name of a trait into a window; NO_SPECIES_TRAIT = only clears the line */
void DigimonMenu_DrawTraitName(s16 traitId, u8 window, s32 x, s16 y, u16 tile, s32 unused, u16 flags)
{
    Window_FillText(window, x, y, 8, 2, 0);
    if (traitId == NO_SPECIES_TRAIT) {
        Window_Redraw(window);
        return;
    }
    Window_DrawText(window, x, y, 8, 2, Trait_GetName(traitId), tile + (ABSOLUTE_TILE + 1), FONT_00, flags | DRAW_WHITE);
}

/* 0x02296A20 the list of traits, the first one and the own trait on the main screen, the status on the sub screen */
void DigimonMenu_OpenTraitPanels(MenuTask *task)
{
    Species *species;
    TraitPanelSetup trait;
    TraitListPanelSetup list;
    StatusPanelSetup status;

    species = Species_GetRecord(task->data->digimon->species);
    list.digimon = task->data->digimon;
    list.window = task->listWindow;
    list.x = 0;
    list.y = 0;
    list.titlePalette = 2;
    list.bg = 2;
    list.tile = 1;
    list.font = FONT_00;
    list.flags = DRAW_NORMAL;
    TraitListPanel_Open(0, &list);
    trait.traitId = task->data->digimon->traits[0];
    trait.traitSpecies = task->data->digimon->traitSpecies[0];
    trait.window = task->detailWindow;
    trait.x = 1;
    trait.y = 4;
    trait.nameX = 1;
    trait.nameY = 1;
    trait.spritePalette = 3;
    trait.priority = 1;
    trait.bg = 2;
    trait.tile = 0xc1;
    trait.font = FONT_00;
    trait.flags = DRAW_NORMAL;
    TraitPanel_Open(0, &trait);
    DigimonMenu_DrawTraitName(species->ownTrait, task->ownTraitWindow, 2, 1, 0x177, 2, DRAW_NORMAL);
    MI_CpuFill8(&status, 0, sizeof(status));
    status.digimon = task->data->digimon;
    status.window = task->statsWindow;
    status.x = 1;
    status.y = 5;
    status.nameX = 1;
    status.nameY = 1;
    status.labelPalette = 0;
    status.hpLabelPalette = 1;
    status.iconPalette = 2;
    status.gaugePalette = 14;
    status.bg = 2;
    status.tile = 0x50;
    status.font = FONT_00;
    status.flags = DRAW_SUB;
    status.priority = 2;
    status.showBonuses = 1;
    StatusPanel_Open(0, &status);
}

/* 0x02296BA0 */
void DigimonMenu_CloseTraitPanels(void)
{
    StatusPanel_DeleteSprites(0);
    StatusPanel_Close(0);
    TraitListPanel_DeleteSprites(0);
    TraitListPanel_Close(0);
    TraitPanel_DeleteSprites(0);
    TraitPanel_Close(0);
}

/* 0x02296BD8 the three pieces the Digimon wears, when the bag is closed again */
void DigimonMenu_OpenWornEquip(MenuTask *task)
{
    WornEquipPanelSetup setup;

    setup.window = task->listWindow;
    setup.x = 0;
    setup.y = 0;
    setup.digimon = task->data->digimon;
    setup.palette = 5;
    setup.unreadPalette = 6;
    setup.bg = 2;
    setup.tile = 0xb1;
    setup.font = FONT_00;
    setup.flags = DRAW_NORMAL;
    WornEquipPanel_Open(0, &setup);
}

/* 0x02296C3C */
void DigimonMenu_UpdateWornEquip(MenuTask *task)
{
    WornEquipPanel_SetDigimon(0, task->data->digimon);
}

/* 0x02296C54 */
void DigimonMenu_UpdateStats(MenuTask *task)
{
    StatusPanel_SetDigimon(0, task->data->digimon);
}

/* 0x02296C6C the three worn pieces and one of them in detail on the main screen, the status on the sub screen */
void DigimonMenu_OpenEquipPanels(MenuTask *task)
{
    EquipPanelSetup equip;
    WornEquipPanelSetup worn;
    StatusPanelSetup status;

    worn.window = task->listWindow;
    worn.x = 0;
    worn.y = 0;
    worn.digimon = task->data->digimon;
    worn.palette = 5;
    worn.unreadPalette = 6;
    worn.bg = 2;
    worn.tile = 0xb1;
    worn.font = FONT_00;
    worn.flags = DRAW_NORMAL;
    WornEquipPanel_Open(0, &worn);
    equip.equipId = Bag_GetEquipKindOf(task->data->digimon->id, task->lists[LIST_WORN]->row);
    equip.window = task->detailWindow;
    equip.x = 0;
    equip.y = 0;
    equip.kindPalette = 3;
    equip.familyPalette = 4;
    equip.bg = 2;
    equip.tile = 1;
    equip.font = FONT_00;
    equip.flags = DRAW_NORMAL;
    EquipPanel_Open(0, &equip);
    MI_CpuFill8(&status, 0, sizeof(status));
    status.digimon = task->data->digimon;
    status.window = task->statsWindow;
    status.x = 1;
    status.y = 5;
    status.nameX = 1;
    status.nameY = 1;
    status.labelPalette = 0;
    status.hpLabelPalette = 1;
    status.iconPalette = 2;
    status.gaugePalette = 14;
    status.bg = 2;
    status.tile = 0x50;
    status.font = FONT_00;
    status.flags = DRAW_SUB;
    status.priority = 2;
    status.showBonuses = 1;
    StatusPanel_Open(0, &status);
}

/* 0x02296DB0 */
void DigimonMenu_CloseEquipPanels(void)
{
    StatusPanel_DeleteSprites(0);
    StatusPanel_Close(0);
    WornEquipPanel_DeleteSprites(0);
    WornEquipPanel_Close(0);
    EquipPanel_DeleteSprites(0);
    EquipPanel_Close(0);
}

/* 0x02296DE8 the cursor over the eight places of the party, with the half transparent mark and the X button */
void DigimonMenu_StartPartyCursor(MenuTask *task)
{
    s32 i;
    PartyCursor *cursor;

    DigimonMenu_LoadMarkGraphic();
    task->handles[HANDLE_PARTY_CURSOR] =
        Cursor_Create(CURSOR_NO_WRAP_X | CURSOR_NO_WRAP_Y, task->lists[LIST_PARTY]->row, DigimonMenu_OnPartyCursor);
    for (i = 0; i < PARTY_RESERVE_END; i++) {
        Cursor_AddRect(gDigimonMenuPartyAreas[i * 4], gDigimonMenuPartyAreas[i * 4 + 1], gDigimonMenuPartyAreas[i * 4 + 2],
                       gDigimonMenuPartyAreas[i * 4 + 3], 0, task->handles[HANDLE_PARTY_CURSOR]);
    }
    cursor = Task_GetById(task->handles[HANDLE_PARTY_CURSOR]);
    cursor->unused50 = 0;
    cursor->marks = MARK_ACTIVE_FIRST;
    cursor->unused55 = 0;
    cursor->changed = 1;
    cursor->mode = PARTY_CHOOSE;
    cursor->swapPlace = 0;
    cursor->brightness = 0;
    cursor->brightnessStep = 1;
    G2x_SetBlendAlpha_(REG_BLDCNT_ADDR, 8, 0x17, 10, 12);
    task->data->sortButtonSprite = Sprite_CreateMain(IMAGE_SORT_BUTTON, 184, 152, 12, 0);
}

/* 0x02296EE4 */
void DigimonMenu_EndPartyCursor(MenuTask *task)
{
    Sprite_DeleteMain(task->data->sortButtonSprite);
    task->data->sortButtonSprite = -1;
    DigimonMenu_ShowMarks(0, 0, 0, 0, 0, 0);
    DigimonMenu_ShowMarks(0, 0, 0, 0, 0, 1);
    if (task->handles[HANDLE_PARTY_CURSOR] == NO_TASK) {
        return;
    }
    Cursor_End(task->handles[HANDLE_PARTY_CURSOR]);
    task->handles[HANDLE_PARTY_CURSOR] = NO_TASK;
}

#define SET_PARTY_ROW(newRow) \
    task->lists[LIST_PARTY]->prevRow = task->lists[LIST_PARTY]->row; \
    task->lists[LIST_PARTY]->row = (newRow)

/* the 16 colours of the battle panel of the member at a place, for Palette_SetBrightnessMain */
#define MEMBER_COLORS(place) ((PartyBoard_GetMember(place) + 5) * 16 + COLORS_OBJ)

/* the two places change, and the page is again as before the X button */
#define SWAP_PLACES() \
    Sound_PlayEffect(SOUND_CONFIRM); \
    Palette_SetBrightnessMain(MEMBER_COLORS(cursor->swapPlace), 16, 0); \
    PartyBoard_SwapSlots(cursor->swapPlace, task->lists[LIST_PARTY]->row); \
    Party_Swap(cursor->swapPlace, task->lists[LIST_PARTY]->row); \
    cursor->mode = PARTY_CHOOSE; \
    cursor->changed = 1; \
    cursor->brightness = 0; \
    cursor->brightnessStep = 1

/* 0x02296F6C function of the cursor over the party, every frame. Chooses a Digimon; after X two places change. The marks come from a
 * choice that can cover several places (like that for an item, PartyBoard_GetTargets): the middle mark is moved until it reaches the
 * place or the edge, and at the edge the cursor would go to a place nearer to the middle. With one mark this never happens. */
void DigimonMenu_OnPartyCursor(s32 place, s32 unused, PartyCursor *cursor)
{
    s32 cursorId;
    MenuTask *task;
    s32 steps;
    s32 i;
    DigimonData *digimon;
    s32 targets[3];

    task = Task_GetById(gDigimonMenu.id);
    cursorId = Task_GetId(cursor);
    if (cursor->changed == 1) {
        place = task->lists[LIST_PARTY]->row;
        task->lists[LIST_PARTY]->row = -1;
    }
    PartyBoard_SetPriority(0, 1);
    PartyBoard_SetPriority(1, 1);
    PartyBoard_SetPriority(2, 1);
    PartyBoard_SetPriority(3, 1);
    PartyBoard_SetPriority(4, 1);
    PartyBoard_SetPriority(5, 1);
    Touch_GetX();
    Touch_GetY();

    switch (place) {
    case 0:
        if (task->lists[LIST_PARTY]->row == place) {
            break;
        }
        cursor->marks = MARK_MIDDLE;
        for (steps = 0; steps < 2; steps++) {
            if (cursor->marks & MARK_ACTIVE_FIRST) {
                break;
            }
            cursor->marks <<= 1;
        }
        if (steps == 2) {
            SET_PARTY_ROW(place);
        } else if (steps == 1) {
            Cursor_Select(1, cursorId);
            SET_PARTY_ROW(1);
        } else {
            Cursor_Select(2, cursorId);
            SET_PARTY_ROW(2);
        }
        cursor->changed = 1;
        break;
    case 1:
        if (task->lists[LIST_PARTY]->row == place) {
            break;
        }
        cursor->marks = MARK_MIDDLE;
        for (steps = 0; steps < 1; steps++) {
            if (cursor->marks & MARK_ACTIVE_FIRST) {
                break;
            }
            cursor->marks <<= 1;
        }
        if (steps == 1) {
            SET_PARTY_ROW(place);
        } else {
            Cursor_Select(2, cursorId);
            SET_PARTY_ROW(2);
        }
        cursor->changed = 1;
        break;
    case 2:
        if (task->lists[LIST_PARTY]->row == place) {
            break;
        }
        cursor->marks = MARK_MIDDLE;
        SET_PARTY_ROW(place);
        cursor->changed = 1;
        break;
    case 3:
        if (task->lists[LIST_PARTY]->row == place) {
            break;
        }
        cursor->marks = MARK_MIDDLE;
        for (steps = 0; steps < 1; steps++) {
            if (cursor->marks & MARK_ACTIVE_LAST) {
                break;
            }
            cursor->marks >>= 1;
        }
        if (steps == 1) {
            SET_PARTY_ROW(place);
        } else {
            Cursor_Select(2, cursorId);
            SET_PARTY_ROW(2);
        }
        cursor->changed = 1;
        break;
    case 4:
        if (task->lists[LIST_PARTY]->row == place) {
            break;
        }
        cursor->marks = MARK_MIDDLE;
        for (steps = 0; steps < 2; steps++) {
            if (cursor->marks & MARK_ACTIVE_LAST) {
                break;
            }
            cursor->marks >>= 1;
        }
        if (steps == 2) {
            SET_PARTY_ROW(place);
        } else if (steps == 1) {
            Cursor_Select(3, cursorId);
            SET_PARTY_ROW(3);
        } else {
            Cursor_Select(2, cursorId);
            SET_PARTY_ROW(2);
        }
        cursor->changed = 1;
        break;
    case 5:
        if (task->lists[LIST_PARTY]->row == place) {
            break;
        }
        cursor->marks = MARK_MIDDLE;
        for (steps = 0; steps < 1; steps++) {
            if (cursor->marks & MARK_RESERVE_FIRST) {
                break;
            }
            cursor->marks <<= 1;
        }
        if (steps == 1) {
            SET_PARTY_ROW(place);
        } else {
            Cursor_Select(6, cursorId);
            SET_PARTY_ROW(6);
        }
        cursor->changed = 1;
        break;
    case 6:
        if (task->lists[LIST_PARTY]->row == place) {
            break;
        }
        cursor->marks = MARK_MIDDLE;
        SET_PARTY_ROW(place);
        cursor->changed = 1;
        break;
    case 7:
        if (task->lists[LIST_PARTY]->row == place) {
            break;
        }
        cursor->marks = MARK_MIDDLE;
        for (steps = 0; steps < 1; steps++) {
            if (cursor->marks & MARK_RESERVE_LAST) {
                break;
            }
            cursor->marks >>= 1;
        }
        if (steps == 1) {
            SET_PARTY_ROW(place);
        } else {
            Cursor_Select(6, cursorId);
            SET_PARTY_ROW(6);
        }
        cursor->changed = 1;
        break;
    }

    if (cursor->changed == 1) {
        cursor->changed = 0;
        G2x_SetBlendAlpha_(REG_BLDCNT_ADDR, 8, 0x17, 10, 12);
        if (task->lists[LIST_PARTY]->row < PARTY_ACTIVE) {
            DigimonMenu_ShowMarks(0, 0, 0, 0, 0, 1);
            DigimonMenu_ShowMarks(cursor->marks & MARK_ACTIVE_FIRST, cursor->marks & MARK_RESERVE_FIRST, cursor->marks & MARK_MIDDLE,
                                  cursor->marks & MARK_RESERVE_LAST, cursor->marks & MARK_ACTIVE_LAST, 0);
            PartyBoard_GetTargets(targets, cursor->marks, 0);
            for (i = 0; i < 3; i++) {
                digimon = Digimon_Find(targets[i]);
                task->data->digimon = digimon;
                if (digimon != 0) {
                    break;
                }
            }
            DigimonMenu_UpdatePartyStats();
            DigimonMenu_RequestPicture();
        } else {
            DigimonMenu_ShowMarks(0, 0, 0, 0, 0, 0);
            DigimonMenu_ShowMarks(cursor->marks & MARK_ACTIVE_FIRST, cursor->marks & MARK_RESERVE_FIRST, cursor->marks & MARK_MIDDLE,
                                  cursor->marks & MARK_RESERVE_LAST, cursor->marks & MARK_ACTIVE_LAST, 1);
            PartyBoard_GetTargets(targets, cursor->marks, 1);
            for (i = 0; i < 3; i++) {
                digimon = Digimon_Find(targets[i]);
                task->data->digimon = digimon;
                if (digimon != 0) {
                    break;
                }
            }
            DigimonMenu_UpdatePartyStats();
            DigimonMenu_RequestPicture();
        }
        Sprite_SetAnimMain(task->data->unmadeSprite, task->lists[LIST_PARTY]->row, ANIM_FOREVER);
    }

    switch (cursor->mode) {
    case PARTY_CHOOSE:
        if ((Keys_Pressed() & KEY_A) || IS_CONFIRM_TAPPED()) {
            if (task->data->digimon != 0) {
                Sound_PlayEffect(SOUND_CONFIRM);
                task->state = TO_OVERVIEW;
            }
        } else if ((Keys_Pressed() & KEY_X) || Sprite_IsTapped(task->data->sortButtonSprite) != 0) {
            if (task->data->digimon != 0) {
                Sound_PlayEffect(SOUND_CONFIRM);
                cursor->swapPlace = task->lists[LIST_PARTY]->row;
                cursor->mode = PARTY_SWAP;
            }
        } else if ((Keys_Pressed() & KEY_B) || IS_BACK_TAPPED()) {
            Sound_PlayEffect(SOUND_CANCEL);
            task->state = MENU_LEAVE;
        }
        break;

    case PARTY_SWAP:
        cursor->brightness += cursor->brightnessStep;
        Palette_SetBrightnessMain(MEMBER_COLORS(cursor->swapPlace), 16, cursor->brightness);
        if (cursor->brightness >= SWAP_BRIGHTNESS || cursor->brightness <= 0) {
            cursor->brightnessStep *= -1;
        }
        if ((Keys_Pressed() & KEY_X) || Cursor_TakeTap(cursorId) != 0) {
            /* between the active places and the reserve only if the second place has a Digimon; two of the reserve do not change */
            if (cursor->swapPlace < PARTY_ACTIVE) {
                if (task->lists[LIST_PARTY]->row < PARTY_ACTIVE) {
                    SWAP_PLACES();
                } else if (task->data->digimon != 0) {
                    SWAP_PLACES();
                }
            } else if (task->lists[LIST_PARTY]->row < PARTY_ACTIVE) {
                if (task->data->digimon != 0) {
                    SWAP_PLACES();
                }
            }
        } else if ((Keys_Pressed() & KEY_B) || IS_BACK_TAPPED()) {
            Sound_PlayEffect(SOUND_CANCEL);
            Palette_SetBrightnessMain(MEMBER_COLORS(cursor->swapPlace), 16, 0);
            cursor->mode = PARTY_CHOOSE;
            cursor->changed = 1;
            cursor->brightness = 0;
            cursor->brightnessStep = 1;
        }
        break;
    }
}

/* 0x022978F0 the five round buttons, hidden at first, and their cursor */
void DigimonMenu_CreateButtons(MenuTask *task)
{
    s32 i;
    s32 button;
    RoundMenu *menu;
    u8 *bytes;                  /* RoundMenu from its state on: 1 to 5 order, 6 angle, 7 radius, 12 changed. The fields by
                                   their names give other bytes. */

    task->data->buttonSprites[BUTTON_MOVES] = Sprite_CreateMain(IMAGE_ROUND_BUTTON, 196, 28, 5, 0);
    task->data->buttonSprites[BUTTON_TRAITS] = Sprite_CreateMain(IMAGE_ROUND_BUTTON, 228, 50, 5, 0);
    task->data->buttonSprites[BUTTON_EXP] = Sprite_CreateMain(IMAGE_ROUND_BUTTON, 216, 84, 5, 0);
    task->data->buttonSprites[BUTTON_DIGIVOLUTIONS] = Sprite_CreateMain(IMAGE_ROUND_BUTTON, 176, 84, 5, 0);
    task->data->buttonSprites[BUTTON_EQUIPMENT] = Sprite_CreateMain(IMAGE_ROUND_BUTTON, 164, 50, 5, 0);
    for (i = 0; i < BUTTONS; i++) {
        Sprite_AddFlagsMain(task->data->buttonSprites[i], SPRITE_HIDDEN);
        Sprite_SetPriorityMain(task->data->buttonSprites[i], 0);
    }
    Sprite_SetAnimMain(task->data->buttonSprites[BUTTON_MOVES], ANIM_MOVES, ANIM_FOREVER);
    Sprite_SetAnimMain(task->data->buttonSprites[BUTTON_TRAITS], ANIM_TRAITS, ANIM_FOREVER);
    Sprite_SetAnimMain(task->data->buttonSprites[BUTTON_EXP], ANIM_EXP, ANIM_FOREVER);
    Sprite_SetAnimMain(task->data->buttonSprites[BUTTON_DIGIVOLUTIONS], ANIM_DIGIVOLUTIONS, ANIM_FOREVER);
    Sprite_SetAnimMain(task->data->buttonSprites[BUTTON_EQUIPMENT], ANIM_EQUIPMENT, ANIM_FOREVER);
    task->handles[HANDLE_BUTTON_CURSOR] =
        Cursor_Create(CURSOR_SILENT | CURSOR_NO_WRAP_X | CURSOR_NO_WRAP_Y, task->lists[LIST_BUTTONS]->row,
                      DigimonMenu_OnButtonCursor);
    for (i = 0; i < BUTTONS; i++) {
        Cursor_AddRect(gDigimonMenuButtonAreas[i * 4], gDigimonMenuButtonAreas[i * 4 + 1], gDigimonMenuButtonAreas[i * 4 + 2],
                       gDigimonMenuButtonAreas[i * 4 + 3], 0, task->handles[HANDLE_BUTTON_CURSOR]);
    }

    menu = Task_GetById(task->handles[HANDLE_BUTTON_CURSOR]);
    menu->state = BUTTONS_START;
    bytes = &menu->state;
    for (button = 0; button < BUTTONS; button++) {
        bytes[button + 1] = button;
    }
    Sprite_SetOrderMain(task->data->buttonSprites[BUTTON_MOVES], bytes[1] + BUTTON_ORDER);
    Sprite_SetOrderMain(task->data->buttonSprites[BUTTON_TRAITS], bytes[2] + BUTTON_ORDER);
    Sprite_SetOrderMain(task->data->buttonSprites[BUTTON_EXP], bytes[3] + BUTTON_ORDER);
    Sprite_SetOrderMain(task->data->buttonSprites[BUTTON_DIGIVOLUTIONS], bytes[4] + BUTTON_ORDER);
    Sprite_SetOrderMain(task->data->buttonSprites[BUTTON_EQUIPMENT], bytes[5] + BUTTON_ORDER);
    bytes[6] = 0;
    bytes[7] = 0;
    *(s16 *)(bytes + 8) = 0;
    *(s16 *)(bytes + 10) = 0;
    bytes[12] = 1;
}

/* 0x02297B98 lets the buttons turn out; DigimonMenu_AreButtonsGone tells when they are deleted */
void DigimonMenu_HideButtons(MenuTask *task)
{
    RoundMenu *menu;

    Help_ClearSmall(2, 0);
    menu = Task_GetById(task->handles[HANDLE_BUTTON_CURSOR]);
    menu->state = BUTTONS_START_LEAVE;
}

/* 0x02297BC0 */
void DigimonMenu_DeleteButtons(MenuTask *task)
{
    s32 i;

    for (i = 0; i < BUTTONS; i++) {
        Sprite_DeleteMain(task->data->buttonSprites[i]);
    }
    if (task->handles[HANDLE_BUTTON_CURSOR] == NO_TASK) {
        return;
    }
    Cursor_End(task->handles[HANDLE_BUTTON_CURSOR]);
    task->handles[HANDLE_BUTTON_CURSOR] = NO_TASK;
}

/* 0x02297C08 */
u8 DigimonMenu_AreButtonsGone(MenuTask *task)
{
    return task->handles[HANDLE_BUTTON_CURSOR] == NO_TASK;
}

/* puts one button on the circle, at the local angle */
#define PLACE_BUTTON(button) do { \
    if (angle < 0) { \
        angle += 0xff; \
    } \
    angle %= 0x100; \
    sprite = Sprite_GetMain(task->data->buttonSprites[button]); \
    sprite->x = menu->radius * gCosineTable[angle] / 0x100 + CIRCLE_X; \
    sprite->y = menu->radius * gSineTable[angle] / 0x100 + CIRCLE_Y; \
} while (0)

/* puts the five buttons a fifth of the circle apart */
#define PLACE_BUTTONS(first) do { \
    angle = (first); \
    PLACE_BUTTON(BUTTON_MOVES); \
    angle += BUTTON_DISTANCE; \
    PLACE_BUTTON(BUTTON_TRAITS); \
    angle += BUTTON_DISTANCE; \
    PLACE_BUTTON(BUTTON_EXP); \
    angle += BUTTON_DISTANCE; \
    PLACE_BUTTON(BUTTON_DIGIVOLUTIONS); \
    angle += BUTTON_DISTANCE; \
    PLACE_BUTTON(BUTTON_EQUIPMENT); \
} while (0)

/* moves a button's drawing order one back if it was in front of the chosen one */
#define MOVE_BACK(button) \
    if (menu->order[button] < oldOrder) { \
        menu->order[button]++; \
    }

/* 0x02297C24 function of the cursor over the round buttons, every frame; twin of DigimonStatus_OnButtonCursor. The buttons
 * turn in on a circle that grows smaller, wait for a choice and turn out again. */
void DigimonMenu_OnButtonCursor(s32 place, s32 unused, RoundMenu *menu)
{
    s32 cursorId;
    MenuTask *task;
    Sprite *sprite;
    s32 i;
    s16 angle;
    s32 value;                  /* the next angle or radius */
    s32 oldOrder;

    task = Task_GetById(gDigimonMenu.id);
    cursorId = Task_GetId(menu);
    Touch_GetX();
    Touch_GetY();

    switch (menu->state) {
    case BUTTONS_START:
        menu->angle = ANGLE_FAR;
        menu->radius = RADIUS_FAR;
        menu->state++;
        return;
    case BUTTONS_TURN_IN:
        for (i = 0; i < BUTTONS; i++) {
            Sprite_ClearFlagsMain(task->data->buttonSprites[i], SPRITE_HIDDEN);
        }
        value = menu->angle + 4;
        if ((s16)value < ANGLE_READY) {
            menu->angle = (u8)value;
        } else {
            menu->angle = ANGLE_READY;
            menu->state++;
        }
        menu->radius -= 4;
        if (menu->radius <= RADIUS_READY) {
            menu->radius = RADIUS_READY;
        }
        PLACE_BUTTONS((s16)(menu->angle - QUARTER_TURN));
        return;
    case BUTTONS_SHOW_CHOICE:
        switch (task->lists[LIST_BUTTONS]->row) {
        case BUTTON_MOVES:
            Sprite_SetAnimMain(task->data->buttonSprites[BUTTON_MOVES], ANIM_MOVES_CHOSEN, ANIM_FOREVER);
            break;
        case BUTTON_TRAITS:
            Sprite_SetAnimMain(task->data->buttonSprites[BUTTON_TRAITS], ANIM_TRAITS_CHOSEN, ANIM_FOREVER);
            break;
        case BUTTON_EXP:
            Sprite_SetAnimMain(task->data->buttonSprites[BUTTON_EXP], ANIM_EXP_CHOSEN, ANIM_FOREVER);
            break;
        case BUTTON_DIGIVOLUTIONS:
            Sprite_SetAnimMain(task->data->buttonSprites[BUTTON_DIGIVOLUTIONS], ANIM_DIGIVOLUTIONS_CHOSEN, ANIM_FOREVER);
            break;
        case BUTTON_EQUIPMENT:
            Sprite_SetAnimMain(task->data->buttonSprites[BUTTON_EQUIPMENT], ANIM_EQUIPMENT_CHOSEN, ANIM_FOREVER);
            break;
        }
        Help_ShowSmall((u16)(task->lists[LIST_BUTTONS]->row + HELP_TEXT_BUTTONS), &task->data->buttonText, 2, 0, FONT_00,
                       DRAW_NORMAL);
        Cursor_Select(task->lists[LIST_BUTTONS]->row, task->handles[HANDLE_BUTTON_CURSOR]);
        task->buttonsStarted = 0;
        menu->state = BUTTONS_READY;
        return;
    case BUTTONS_START_LEAVE:
        menu->angle = ANGLE_READY;
        menu->radius = RADIUS_READY;
        menu->state++;
        return;
    case BUTTONS_TURN_OUT:
        menu->angle -= 8;
        if (menu->angle <= ANGLE_FAR) {
            menu->angle = ANGLE_FAR;
            menu->state++;
        }
        value = menu->radius + 8;
        if ((s16)value >= RADIUS_FAR) {
            menu->radius = RADIUS_FAR;
        } else {
            menu->radius = (u8)value;
        }
        PLACE_BUTTONS((s16)(menu->angle - QUARTER_TURN));
        return;
    case BUTTONS_DELETE:
        DigimonMenu_DeleteButtons(task);
        return;
    case BUTTONS_READY:
        if (task->buttonsStarted == 0) {
            task->buttonsStarted = 1;
            menu->changed = 1;
        }
        switch (place) {
        case BUTTON_MOVES:
            if (task->lists[LIST_BUTTONS]->row == place) {
                break;
            }
            Sound_PlayEffect(SOUND_CURSOR);
            task->lists[LIST_BUTTONS]->row = place;
            menu->changed = 1;
            break;
        case BUTTON_TRAITS:
            if (task->lists[LIST_BUTTONS]->row == place) {
                break;
            }
            Sound_PlayEffect(SOUND_CURSOR);
            task->lists[LIST_BUTTONS]->row = place;
            menu->changed = 1;
            break;
        case BUTTON_EXP:
            if (task->lists[LIST_BUTTONS]->row == place) {
                break;
            }
            Sound_PlayEffect(SOUND_CURSOR);
            task->lists[LIST_BUTTONS]->row = place;
            menu->changed = 1;
            break;
        case BUTTON_DIGIVOLUTIONS:
            if (task->lists[LIST_BUTTONS]->row == place) {
                break;
            }
            Sound_PlayEffect(SOUND_CURSOR);
            task->lists[LIST_BUTTONS]->row = place;
            menu->changed = 1;
            break;
        case BUTTON_EQUIPMENT:
            if (task->lists[LIST_BUTTONS]->row == place) {
                break;
            }
            Sound_PlayEffect(SOUND_CURSOR);
            task->lists[LIST_BUTTONS]->row = place;
            menu->changed = 1;
            break;
        }
        if (menu->changed == 1) {
            menu->changed = 0;
            Help_ShowSmall((u16)(task->lists[LIST_BUTTONS]->row + HELP_TEXT_BUTTONS), &task->data->buttonText, 2, 0, FONT_00,
                           DRAW_NORMAL);
            Sprite_SetAnimMain(task->data->buttonSprites[BUTTON_MOVES], ANIM_MOVES, ANIM_FOREVER);
            Sprite_SetAnimMain(task->data->buttonSprites[BUTTON_TRAITS], ANIM_TRAITS, ANIM_FOREVER);
            Sprite_SetAnimMain(task->data->buttonSprites[BUTTON_EXP], ANIM_EXP, ANIM_FOREVER);
            Sprite_SetAnimMain(task->data->buttonSprites[BUTTON_DIGIVOLUTIONS], ANIM_DIGIVOLUTIONS, ANIM_FOREVER);
            Sprite_SetAnimMain(task->data->buttonSprites[BUTTON_EQUIPMENT], ANIM_EQUIPMENT, ANIM_FOREVER);
            switch (task->lists[LIST_BUTTONS]->row) {
            case BUTTON_MOVES:
                Sprite_SetAnimMain(task->data->buttonSprites[BUTTON_MOVES], ANIM_MOVES_CHOSEN, ANIM_FOREVER);
                oldOrder = menu->order[BUTTON_MOVES];
                MOVE_BACK(BUTTON_TRAITS)
                MOVE_BACK(BUTTON_EXP)
                MOVE_BACK(BUTTON_DIGIVOLUTIONS)
                MOVE_BACK(BUTTON_EQUIPMENT)
                menu->order[BUTTON_MOVES] = 0;
                break;
            case BUTTON_TRAITS:
                Sprite_SetAnimMain(task->data->buttonSprites[BUTTON_TRAITS], ANIM_TRAITS_CHOSEN, ANIM_FOREVER);
                oldOrder = menu->order[BUTTON_TRAITS];
                MOVE_BACK(BUTTON_MOVES)
                MOVE_BACK(BUTTON_EXP)
                MOVE_BACK(BUTTON_DIGIVOLUTIONS)
                MOVE_BACK(BUTTON_EQUIPMENT)
                menu->order[BUTTON_TRAITS] = 0;
                break;
            case BUTTON_EXP:
                Sprite_SetAnimMain(task->data->buttonSprites[BUTTON_EXP], ANIM_EXP_CHOSEN, ANIM_FOREVER);
                oldOrder = menu->order[BUTTON_EXP];
                MOVE_BACK(BUTTON_MOVES)
                MOVE_BACK(BUTTON_TRAITS)
                MOVE_BACK(BUTTON_DIGIVOLUTIONS)
                MOVE_BACK(BUTTON_EQUIPMENT)
                menu->order[BUTTON_EXP] = 0;
                break;
            case BUTTON_DIGIVOLUTIONS:
                Sprite_SetAnimMain(task->data->buttonSprites[BUTTON_DIGIVOLUTIONS], ANIM_DIGIVOLUTIONS_CHOSEN, ANIM_FOREVER);
                oldOrder = menu->order[BUTTON_DIGIVOLUTIONS];
                MOVE_BACK(BUTTON_MOVES)
                MOVE_BACK(BUTTON_TRAITS)
                MOVE_BACK(BUTTON_EXP)
                MOVE_BACK(BUTTON_EQUIPMENT)
                menu->order[BUTTON_DIGIVOLUTIONS] = 0;
                break;
            case BUTTON_EQUIPMENT:
                Sprite_SetAnimMain(task->data->buttonSprites[BUTTON_EQUIPMENT], ANIM_EQUIPMENT_CHOSEN, ANIM_FOREVER);
                oldOrder = menu->order[BUTTON_EQUIPMENT];
                MOVE_BACK(BUTTON_MOVES)
                MOVE_BACK(BUTTON_TRAITS)
                MOVE_BACK(BUTTON_EXP)
                MOVE_BACK(BUTTON_DIGIVOLUTIONS)
                menu->order[BUTTON_EQUIPMENT] = 0;
                break;
            }
            Sprite_SetOrderMain(task->data->buttonSprites[BUTTON_MOVES], (u16)(menu->order[BUTTON_MOVES] + BUTTON_ORDER));
            Sprite_SetOrderMain(task->data->buttonSprites[BUTTON_TRAITS], (u16)(menu->order[BUTTON_TRAITS] + BUTTON_ORDER));
            Sprite_SetOrderMain(task->data->buttonSprites[BUTTON_EXP], (u16)(menu->order[BUTTON_EXP] + BUTTON_ORDER));
            Sprite_SetOrderMain(task->data->buttonSprites[BUTTON_DIGIVOLUTIONS],
                                (u16)(menu->order[BUTTON_DIGIVOLUTIONS] + BUTTON_ORDER));
            Sprite_SetOrderMain(task->data->buttonSprites[BUTTON_EQUIPMENT], (u16)(menu->order[BUTTON_EQUIPMENT] + BUTTON_ORDER));
        }
        if (((Keys_Pressed() & KEY_A) && Touch_IsHeld() == 0) || Cursor_TakeTap(cursorId) != 0 || IS_CONFIRM_TAPPED()) {
            Sound_PlayEffect(SOUND_CONFIRM);
            task->state = TO_PAGE;
        } else if ((Keys_Pressed() & KEY_B) || IS_BACK_TAPPED()) {
            Sound_PlayEffect(SOUND_CANCEL);
            task->state = BACK_TO_PARTY;
        }
        return;
    }
}

/* 0x02298914 */
void DigimonMenu_StartMoveCursor(MenuTask *task)
{
    s32 i;

    task->lists[LIST_MOVES]->row = 0;
    task->handles[HANDLE_ROW_CURSOR] = Cursor_Create(CURSOR_SAME_ROW | CURSOR_SILENT | CURSOR_NO_WRAP_X | CURSOR_NO_WRAP_Y,
                                                     task->lists[LIST_MOVES]->row, DigimonMenu_OnMoveCursor);
    for (i = 0; i < MOVE_ROWS; i++) {
        Cursor_AddRect(gDigimonMenuMoveAreas[i * 4], gDigimonMenuMoveAreas[i * 4 + 1], gDigimonMenuMoveAreas[i * 4 + 2],
                       gDigimonMenuMoveAreas[i * 4 + 3], 0, task->handles[HANDLE_ROW_CURSOR]);
    }
    Task_GetById(task->handles[HANDLE_ROW_CURSOR]);
    Palette_SetBrightnessMain(task->lists[LIST_MOVES]->row + MOVE_ROW_COLORS, 1, CHOSEN_BRIGHTNESS);
    task->carryMarkerSprite = Sprite_CreateMain(IMAGE_CARRY_MARKER, OFF_SCREEN, OFF_SCREEN, 12, 0);
    Sprite_SetAnimMain(task->carryMarkerSprite, 1, ANIM_FOREVER);
    Sprite_SetOrderMain(task->carryMarkerSprite, 0);
}

/* 0x022989F8 */
void DigimonMenu_EndMoveCursor(MenuTask *task)
{
    Palette_SetBrightnessMain(MOVE_ROW_COLORS, MOVE_ROWS, 0);
    if (task->handles[HANDLE_ROW_CURSOR] != NO_TASK) {
        Cursor_End(task->handles[HANDLE_ROW_CURSOR]);
        task->handles[HANDLE_ROW_CURSOR] = NO_TASK;
    }
    Sprite_DeleteMain(task->carryMarkerSprite);
}

/* 0x02298A38 function of the cursor over the moves, every frame. While X is held, the move under the cursor goes along with it, but only
 * among the first four rows and not to an empty one. Y shows the other columns of the list. */
void DigimonMenu_OnMoveCursor(s32 place, s32 cursorPlace, CursorTask *cursor)
{
    s32 changed;
    u32 heldKeys;
    MenuTask *task;
    u32 pressedKeys;

    task = Task_GetById(gDigimonMenu.id);
    Task_GetId(cursor);
    changed = 0;
    Touch_GetX();
    Touch_GetY();
    pressedKeys = Keys_Pressed();
    heldKeys = Keys_Held();
    if ((pressedKeys & KEY_X) != 0 && task->carriedMove == -1 && cursorPlace < MOVABLE_MOVES
        && task->data->digimon->moves[cursorPlace] != NO_MOVE) {
        Sound_PlayEffect(5);
        task->carriedMove = cursorPlace;
        Sprite_SetPosMain(task->carryMarkerSprite, 32, cursorPlace * 16 + 40);
    }
    if (task->carriedMove != -1 && (cursorPlace >= MOVABLE_MOVES || task->data->digimon->moves[cursorPlace] == NO_MOVE)) {
        cursor->result = task->carriedMove;
        cursor->cursor = task->carriedMove;
        return;
    }
    if (task->carriedMove != -1 && (heldKeys & KEY_X) == 0) {
        Sound_PlayEffect(5);
        task->carriedMove = -1;
        Sprite_SetPosMain(task->carryMarkerSprite, OFF_SCREEN, OFF_SCREEN);
    }
    switch (place) {
    case 0:
    case 1:
    case 2:
    case 3:
    case 4:
    case 5:
        if (task->lists[LIST_MOVES]->row != place) {
            task->lists[LIST_MOVES]->row = place;
            changed = 1;
            if (task->carriedMove != -1) {
                u16 moveId = task->data->digimon->moves[task->carriedMove];

                task->data->digimon->moves[task->carriedMove] = task->data->digimon->moves[place];
                task->data->digimon->moves[place] = moveId;
                task->carriedMove = place;
                MoveListPanel_SetDigimon(0, task->data->digimon);
                MoveListPanel_RemakeIcons(0);
                Sprite_SetPosMain(task->carryMarkerSprite, 32, place * 16 + 40);
            }
        }
        break;
    }
    if (changed == 1) {
        Sound_PlayEffect(SOUND_CURSOR);
        Palette_SetBrightnessMain(MOVE_ROW_COLORS, MOVE_ROWS, 0);
        Palette_SetBrightnessMain(task->lists[LIST_MOVES]->row + MOVE_ROW_COLORS, 1, CHOSEN_BRIGHTNESS);
        if (task->lists[LIST_MOVES]->row == ROW_OWN_MOVE) {
            Species *species = Species_GetRecord(task->data->digimon->species);

            MovePanel_SetMove(0, species->ownMove);
        } else {
            MovePanel_SetMove(0, task->data->digimon->moves[task->lists[LIST_MOVES]->row]);
        }
    } else if ((Keys_Pressed() & KEY_Y) != 0 || DigimonMenu_IsTapInside(160, 132, 76, 16) != 0) {
        Sound_PlayEffect(SOUND_TURN_PAGE);
        MoveListPanel_ToggleView(0, task->data->digimon);
    } else if ((Keys_Pressed() & KEY_B) != 0 || IS_BACK_TAPPED()) {
        Sound_PlayEffect(SOUND_CANCEL);
        task->carriedMove = -1;
        task->state = LEAVE_MOVES;
    }
}

/* 0x02298D0C */
void DigimonMenu_StartTraitCursor(MenuTask *task)
{
    s32 i;

    task->lists[LIST_TRAITS]->row = 0;
    task->handles[HANDLE_ROW_CURSOR] =
        Cursor_Create(CURSOR_NO_WRAP_X | CURSOR_NO_WRAP_Y, task->lists[LIST_TRAITS]->row, DigimonMenu_OnTraitCursor);
    for (i = 0; i < TRAIT_ROWS; i++) {
        Cursor_AddRect(gDigimonMenuTraitAreas[i * 4], gDigimonMenuTraitAreas[i * 4 + 1], gDigimonMenuTraitAreas[i * 4 + 2],
                       gDigimonMenuTraitAreas[i * 4 + 3], 0, task->handles[HANDLE_ROW_CURSOR]);
    }
    Task_GetById(task->handles[HANDLE_ROW_CURSOR]);
    Palette_SetBrightnessMain(task->lists[LIST_TRAITS]->row + TRAIT_ROW_COLORS, 1, CHOSEN_BRIGHTNESS);
    task->data->ownTraitTitleSprite = Sprite_CreateMain(IMAGE_LIST_TITLE, 200, 112, 4, 0);
    Sprite_SetAnimMain(task->data->ownTraitTitleSprite, ANIM_LIST_TITLE_SUPPORT_ABILITY, ANIM_FOREVER);
}

/* 0x02298DF0 */
void DigimonMenu_EndTraitCursor(MenuTask *task)
{
    Palette_SetBrightnessMain(TRAIT_ROW_COLORS, TRAIT_ROWS, 0);
    if (task->handles[HANDLE_ROW_CURSOR] != NO_TASK) {
        Cursor_End(task->handles[HANDLE_ROW_CURSOR]);
        task->handles[HANDLE_ROW_CURSOR] = NO_TASK;
    }
    Sprite_DeleteMain(task->data->ownTraitTitleSprite);
}

/* 0x02298E34 function of the cursor over the traits, every frame: shows the chosen one */
void DigimonMenu_OnTraitCursor(s32 place, s32 unused, void *cursor)
{
    MenuTask *task;
    s32 changed;
    ListPos *list;

    task = Task_GetById(gDigimonMenu.id);
    Task_GetId(cursor);
    changed = 0;
    Touch_GetX();
    Touch_GetY();
    if (place != -1) {
        list = task->lists[LIST_TRAITS];
        if (list->row != place) {
            changed = 1;
            list->row = place;
        }
    }
    if (changed == 1) {
        Palette_SetBrightnessMain(TRAIT_ROW_COLORS, TRAIT_ROWS, 0);
        Palette_SetBrightnessMain(task->lists[LIST_TRAITS]->row + TRAIT_ROW_COLORS, 1, CHOSEN_BRIGHTNESS);
        switch (task->lists[LIST_TRAITS]->row) {
        case 0:
            TraitPanel_SetTrait(0, task->data->digimon->traits[0], task->data->digimon->traitSpecies[0]);
            break;
        case 1:
            TraitPanel_SetTrait(0, task->data->digimon->traits[1], task->data->digimon->traitSpecies[1]);
            break;
        case 2:
            TraitPanel_SetTrait(0, task->data->digimon->traits[2], task->data->digimon->traitSpecies[2]);
            break;
        case 3:
            TraitPanel_SetTrait(0, task->data->digimon->traits[3], task->data->digimon->traitSpecies[3]);
            break;
        case ROW_OWN_TRAIT: {
            Species *species = Species_GetRecord(task->data->digimon->species);

            TraitPanel_SetTrait(0, species->ownTrait, -1);
            break;
        }
        }
    }
    if ((Keys_Pressed() & KEY_B) || IS_BACK_TAPPED()) {
        Sound_PlayEffect(SOUND_CANCEL);
        task->state = LEAVE_TRAITS;
    }
}

/* shows a piece of equipment in detail; piece may be 0 */
#define SHOW_PIECE(piece) \
    if ((piece) != 0) { \
        EquipPanel_SetEquip(0, (piece)->kind); \
    } else { \
        EquipPanel_SetEquip(0, NO_ITEM); \
    }

/* 0x02298FB0 the cursor over the three worn pieces, at the first one */
void DigimonMenu_StartWornCursor(MenuTask *task)
{
    s32 i;
    ItemSlot *piece;

    task->lists[LIST_WORN]->prevRow = 0;
    task->lists[LIST_WORN]->row = task->lists[LIST_WORN]->prevRow;
    task->handles[HANDLE_WORN_CURSOR] =
        Cursor_Create(CURSOR_NO_WRAP_X | CURSOR_NO_WRAP_Y, task->lists[LIST_WORN]->row, DigimonMenu_OnWornCursor);
    for (i = 0; i < WORN_PLACES; i++) {
        Cursor_AddRect(gDigimonMenuWornAreas[i * 4], gDigimonMenuWornAreas[i * 4 + 1], gDigimonMenuWornAreas[i * 4 + 2],
                       gDigimonMenuWornAreas[i * 4 + 3], 0, task->handles[HANDLE_WORN_CURSOR]);
    }
    Palette_SetBrightnessMain(task->lists[LIST_WORN]->row + TRAIT_ROW_COLORS, 1, CHOSEN_BRIGHTNESS);
    switch (task->lists[LIST_WORN]->row) {
    case 0:
        piece = Bag_GetEquipOf(task->data->digimon->id, 0);
        SHOW_PIECE(piece);
        break;
    case 1:
        piece = Bag_GetEquipOf(task->data->digimon->id, 1);
        SHOW_PIECE(piece);
        break;
    case 2:
        piece = Bag_GetEquipOf(task->data->digimon->id, 2);
        SHOW_PIECE(piece);
        break;
    }
    DigimonMenu_UpdateStats(task);
}

/* 0x0229913C */
void DigimonMenu_EndWornCursor(MenuTask *task)
{
    Palette_SetBrightnessMain(TRAIT_ROW_COLORS, WORN_ROW_COLORS, 0);
    if (task->handles[HANDLE_WORN_CURSOR] == NO_TASK) {
        return;
    }
    Cursor_End(task->handles[HANDLE_WORN_CURSOR]);
    task->handles[HANDLE_WORN_CURSOR] = NO_TASK;
}

/* 0x02299174 */
void DigimonMenu_PauseWornCursor(MenuTask *task)
{
    Cursor_Pause(task->handles[HANDLE_WORN_CURSOR]);
}

/* 0x02299184 */
void DigimonMenu_ResumeWornCursor(MenuTask *task)
{
    Cursor_Resume(task->handles[HANDLE_WORN_CURSOR]);
}

/* 0x02299194 function of the cursor over the worn pieces, every frame: shows the chosen one, confirming opens the small menu */
void DigimonMenu_OnWornCursor(s32 place, s32 unused, void *cursor)
{
    s32 changed;
    MenuTask *task;
    ItemSlot *piece;

    task = Task_GetById(gDigimonMenu.id);
    changed = 0;
    Task_GetId(cursor);
    Touch_GetX();
    Touch_GetY();
    switch (place) {
    case 0:
        if (task->lists[LIST_WORN]->row != place) {
            task->lists[LIST_WORN]->row = place;
            changed = 1;
        }
        break;
    case 1:
        if (task->lists[LIST_WORN]->row != place) {
            task->lists[LIST_WORN]->row = place;
            changed = 1;
        }
        break;
    case 2:
        if (task->lists[LIST_WORN]->row != place) {
            task->lists[LIST_WORN]->row = place;
            changed = 1;
        }
        break;
    }
    if (changed == 1) {
        Palette_SetBrightnessMain(TRAIT_ROW_COLORS, WORN_ROW_COLORS, 0);
        Palette_SetBrightnessMain(task->lists[LIST_WORN]->row + TRAIT_ROW_COLORS, 1, CHOSEN_BRIGHTNESS);
        switch (task->lists[LIST_WORN]->row) {
        case 0:
            piece = Bag_GetEquipOf(task->data->digimon->id, 0);
            SHOW_PIECE(piece);
            break;
        case 1:
            piece = Bag_GetEquipOf(task->data->digimon->id, 1);
            SHOW_PIECE(piece);
            break;
        case 2:
            piece = Bag_GetEquipOf(task->data->digimon->id, 2);
            SHOW_PIECE(piece);
            break;
        }
    }
    if ((Keys_Pressed() & KEY_A) || IS_CONFIRM_TAPPED()) {
        Sound_PlayEffect(SOUND_CONFIRM);
        task->state = WORN_MENU_OPEN;
        MenuButtons_End();
        DigimonMenu_PauseWornCursor(task);
        return;
    }
    if ((Keys_Pressed() & KEY_B) || IS_BACK_TAPPED()) {
        Sound_PlayEffect(SOUND_CANCEL);
        task->state = LEAVE_EQUIP;
    }
}

/* 0x022993BC the small menu at the chosen worn piece: WORN_MENU_ROW_ */
void DigimonMenu_OpenWornMenu(MenuTask *task)
{
    s32 i;
    Sprite *sprite;
    s32 row;

    row = task->lists[LIST_WORN]->row;
    task->data->smallMenuSprite =
        Sprite_CreateMain(IMAGE_WORN_MENU, gDigimonMenuWornAreas[row * 4], gDigimonMenuWornAreas[row * 4 + 1], 7, 0);
    sprite = Sprite_GetMain(task->data->smallMenuSprite);
    task->lists[LIST_SMALL_MENU]->prevRow = 0;
    task->lists[LIST_SMALL_MENU]->row = task->lists[LIST_SMALL_MENU]->prevRow;
    task->handles[HANDLE_SMALL_MENU_CURSOR] =
        Cursor_Create(CURSOR_NO_WRAP_X | CURSOR_NO_WRAP_Y, task->lists[LIST_SMALL_MENU]->row, DigimonMenu_OnWornMenuCursor);
    for (i = 0; i < SMALL_MENU_ROWS; i++) {
        Cursor_AddRect(sprite->x, sprite->y + i * 16 + 24, 80, 16, 0, task->handles[HANDLE_SMALL_MENU_CURSOR]);
    }
}

/* 0x022994A4 */
void DigimonMenu_CloseWornMenu(MenuTask *task)
{
    Sprite_DeleteMain(task->data->smallMenuSprite);
    if (task->handles[HANDLE_SMALL_MENU_CURSOR] == NO_TASK) {
        return;
    }
    Cursor_End(task->handles[HANDLE_SMALL_MENU_CURSOR]);
    task->handles[HANDLE_SMALL_MENU_CURSOR] = NO_TASK;
}

/* 0x022994D8 function of the cursor in that menu, every frame: opens the bag for this place, takes the piece off, or goes back */
void DigimonMenu_OnWornMenuCursor(s32 place, s32 unused, void *cursor)
{
    s32 cursorId;
    s32 changed;
    ItemSlot *piece;
    MenuTask *task;

    task = Task_GetById(gDigimonMenu.id);
    changed = 0;
    cursorId = Task_GetId(cursor);
    Touch_GetX();
    Touch_GetY();
    if (place != -1) {
        ListPos *list = task->lists[LIST_SMALL_MENU];

        if (list->row != place) {
            changed = 1;
            list->row = place;
        }
    }
    if (changed == 1) {
        Sprite_SetAnimMain(task->data->smallMenuSprite, task->lists[LIST_SMALL_MENU]->row, ANIM_FOREVER);
    }
    if ((Keys_Pressed() & KEY_A) != 0 || Cursor_TakeTap(cursorId) != 0) {
        switch (task->lists[LIST_SMALL_MENU]->row) {
        case WORN_MENU_ROW_CHANGE:
            Sound_PlayEffect(SOUND_CONFIRM);
            MenuButtons_End();
            task->data->unreadPlace = task->lists[LIST_WORN]->row;
            task->lists[LIST_PLACES]->row = task->lists[LIST_WORN]->row;
            switch (task->lists[LIST_WORN]->row) {
            case 0:
                task->data->wornPiece = Bag_GetEquipOf(task->data->digimon->id, 0);
                break;
            case 1:
                task->data->wornPiece = Bag_GetEquipOf(task->data->digimon->id, 1);
                break;
            case 2:
                task->data->wornPiece = Bag_GetEquipOf(task->data->digimon->id, 2);
                break;
            }
            task->state = WORN_MENU_TO_BAG;
            break;
        case WORN_MENU_ROW_TAKE_OFF:
            Sound_PlayEffect(SOUND_CONFIRM);
            MenuButtons_End();
            switch (task->lists[LIST_WORN]->row) {
            case 0:
                Bag_TakeOffEquip(task->data->digimon->id, 0);
                break;
            case 1:
                Bag_TakeOffEquip(task->data->digimon->id, 1);
                break;
            case 2:
                Bag_TakeOffEquip(task->data->digimon->id, 2);
                break;
            }
            DigimonMenu_UpdateWornEquip(task);
            DigimonMenu_UpdateStats(task);
            piece = Bag_GetEquipOf(task->data->digimon->id, task->lists[LIST_WORN]->row);
            SHOW_PIECE(piece);
            task->state = WORN_MENU_CLOSE;
            break;
        case WORN_MENU_ROW_QUIT:
            Sound_PlayEffect(SOUND_CANCEL);
            MenuButtons_End();
            task->state = WORN_MENU_CLOSE;
            break;
        }
    } else if ((Keys_Pressed() & KEY_B) != 0 || IS_BACK_TAPPED()) {
        Sound_PlayEffect(SOUND_CANCEL);
        task->state = WORN_MENU_CLOSE;
    }
}

/* 0x02299774 the three tabs over the bag, with the place that was chosen before */
void DigimonMenu_StartPlaceCursor(MenuTask *task)
{
    s32 i;

    task->data->placeTabsSprite = Sprite_CreateMain(IMAGE_PLACE_TABS, OFF_SCREEN, OFF_SCREEN, 8, 0);
    task->bagCursors[BAG_CURSOR_PLACES] =
        Cursor_Create(CURSOR_NO_WRAP_X | CURSOR_NO_WRAP_Y, task->lists[LIST_PLACES]->row, DigimonMenu_OnPlaceCursor);
    for (i = 0; i < WORN_PLACES; i++) {
        Cursor_AddRect(gDigimonMenuPlaceAreas[i * 4], gDigimonMenuPlaceAreas[i * 4 + 1], gDigimonMenuPlaceAreas[i * 4 + 2],
                       gDigimonMenuPlaceAreas[i * 4 + 3], 0, task->bagCursors[BAG_CURSOR_PLACES]);
    }
    Sprite_SetAnimMain(task->data->placeTabsSprite, task->lists[LIST_PLACES]->row, ANIM_FOREVER);
}

/* 0x02299830 */
void DigimonMenu_EndPlaceCursor(MenuTask *task)
{
    Sprite_DeleteMain(task->data->placeTabsSprite);
    if (task->bagCursors[BAG_CURSOR_PLACES] == NO_TASK) {
        return;
    }
    Cursor_End(task->bagCursors[BAG_CURSOR_PLACES]);
    task->bagCursors[BAG_CURSOR_PLACES] = NO_TASK;
}

/* 0x02299864 */
void DigimonMenu_PausePlaceCursor(MenuTask *task)
{
    Cursor_Pause(task->bagCursors[BAG_CURSOR_PLACES]);
}

/* 0x02299874 function of the cursor over the tabs. The task pauses it one state after it is made and never lets it go on, and the
 * first two of its states have no case there: it looks as if the tabs were given up. */
void DigimonMenu_OnPlaceCursor(s32 place, s32 unused, void *cursor)
{
    s32 cursorId;
    MenuTask *task;
    s32 changed;

    task = Task_GetById(gDigimonMenu.id);
    changed = 0;
    cursorId = Task_GetId(cursor);
    Touch_GetX();
    Touch_GetY();
    if (place != -1 && task->lists[LIST_PLACES]->row != place) {
        task->lists[LIST_PLACES]->row = place;
        changed = 1;
    }
    if (changed == 1) {
        Sprite_SetAnimMain(task->data->placeTabsSprite, task->lists[LIST_PLACES]->row, ANIM_FOREVER);
    }
    if ((Keys_Pressed() & KEY_A) == 0 && Cursor_TakeTap(cursorId) == 0) {
        return;
    }
    Sound_PlayEffect(SOUND_CONFIRM);
    switch (task->lists[LIST_PLACES]->row) {
    case 0:
        DigimonMenu_PausePlaceCursor(task);
        MenuButtons_End();
        task->state = PLACE_0_CHOSEN;
        break;
    case 1:
        DigimonMenu_PausePlaceCursor(task);
        MenuButtons_End();
        task->state = PLACE_1_CHOSEN;
        break;
    case 2:
        DigimonMenu_PausePlaceCursor(task);
        MenuButtons_End();
        task->state = BAG_OPEN_LIST;
        break;
    }
}

/* 0x02299984 the list of all pieces in the bag: collects them, goes to the one that the Digimon wears, and makes the scroll bar, the
 * texts, one icon for each visible row and the cursor. Pieces that the Digimon cannot wear are grey. */
void DigimonMenu_OpenEquipList(MenuTask *task)
{
    ListPos *list = task->lists[LIST_BAG];
    Window *window;
    u16 **names;
    TextListSetup texts;
    ScrollBarSetup bar;
    s32 i;

    Bag_ListEquipKinds(task->data->entries, gSaveData.equipment);
    for (i = 0; i < EQUIP_KINDS; i++) {
        task->data->equipNames[i] = Item_GetName(i + FIRST_EQUIP_ID);
    }
    names = task->data->equipNames;
    Bag_ListEquip(task->data->pieces, gSaveData.equipment);
    list->row = 0;
    list->top = 0;
    if (task->data->wornPiece) {
        for (i = 0; i < BAG_EQUIPS; i++) {
            if (task->data->pieces[i] == task->data->wornPiece) {
                if (i >= BAG_ROWS) {
                    list->row = BAG_LAST_ROW;
                    list->top = i - BAG_LAST_ROW;
                } else {
                    list->row = i;
                    list->top = 0;
                }
            }
        }
    }
    list->count = Bag_CountEquip();
    list->visible = list->count;
    list->topMax = 0;
    if (list->count > BAG_ROWS) {
        task->data->knobSprite = Sprite_CreateMain(IMAGE_SCROLL_KNOB, 0, 0, 9, 0);
        list->visible = BAG_ROWS;
        list->topMax = list->count - BAG_ROWS;
        bar.value = list->top;
        bar.visible = BAG_ROWS;
        bar.count = list->count;
        bar.x = 240;
        bar.y = 40;
        bar.width = 16;
        bar.height = 96;
        bar.knobSprite = task->data->knobSprite;
        bar.knobOffsetX = 0;
        bar.knobOffsetY = -8;
        task->handles[HANDLE_SCROLL_BAR] = ScrollBar_Create(0, &bar);
    }
    if (list->row >= list->count) {
        list->row = list->count - 1;
    }
    if (list->top > list->topMax) {
        list->top = list->topMax;
    }
    texts.texts = names;
    texts.order = task->data->entries;
    texts.bg = 2;
    texts.width = 10;
    texts.tile = 0xb1;
    texts.font = FONT_00;
    texts.unreadE = -1;
    texts.visible = list->visible;
    texts.total = list->count;
    texts.places = gDigimonMenuListRowPositions;
    texts.flags = DRAW_NORMAL;
    texts.isWhite = 1;
    texts.first = list->top;
    texts.lines = task->data->listRows;
    texts.window = task->listWindow;
    for (i = 0; i < 8; i++) {
        texts.rowColors[i] = TEXT_LIST_ROW_NORMAL;
    }
    for (i = 0; i < BAG_ROWS; i++) {
        ItemSlot *piece = task->data->pieces[i + task->lists[LIST_BAG]->top];

        if (piece) {
            if (Bag_CanEquip(task->data->digimon->id, piece->id)) {
                texts.rowColors[i] = TEXT_LIST_ROW_NORMAL;
            } else {
                texts.rowColors[i] = TEXT_LIST_ROW_GREY;
            }
        }
    }
    task->textList = TextList_Create(&texts);
    task->bagCursors[BAG_CURSOR_LIST] =
        Cursor_Create(CURSOR_NO_WRAP_X | CURSOR_NO_WRAP_Y, list->row, DigimonMenu_OnEquipListCursor);
    window = Window_Get(task->listWindow);
    for (i = 0; i < BAG_ROWS; i++) {
        ItemSlot *piece = task->data->pieces[i + task->lists[LIST_BAG]->top];
        s32 anim;

        if (task->data->iconSprites[i] == -1) {
            task->data->iconSprites[i] =
                Sprite_CreateMain(IMAGE_EQUIP_KIND, window->x * 8 + 6, i * 16 + window->y * 8 + 8, 11, 0);
        }
        if (piece) {
            if (piece->owner != 0 && piece->owner != -1) {
                anim = ANIM_EQUIP_WORN;
            } else {
                anim = Equip_GetIconAnim(piece->kind);
            }
        } else {
            anim = ANIM_EQUIP_NONE;
        }
        Sprite_SetAnimMain(task->data->iconSprites[i], anim, ANIM_FOREVER);
        if (task->data->entries[list->top + i] == TEXT_LIST_EMPTY) {
            Sprite_AddFlagsMain(task->data->iconSprites[i], SPRITE_HIDDEN);
        }
    }
    for (i = 0; i < list->visible; i++) {
        Cursor_AddRect(gDigimonMenuEquipListAreas[i * 4], gDigimonMenuEquipListAreas[i * 4 + 1],
                       gDigimonMenuEquipListAreas[i * 4 + 2], gDigimonMenuEquipListAreas[i * 4 + 3], 0,
                       task->bagCursors[BAG_CURSOR_LIST]);
    }
    Palette_SetBrightnessMain(task->lists[LIST_BAG]->row + MOVE_ROW_COLORS, 1, CHOSEN_BRIGHTNESS);
    if (task->data->pieces[task->lists[LIST_BAG]->row + task->lists[LIST_BAG]->top]) {
        EquipPanel_SetEquip(0, task->data->pieces[task->lists[LIST_BAG]->row + task->lists[LIST_BAG]->top]->kind);
    } else {
        EquipPanel_SetEquip(0, NO_ITEM);
    }
}

/* 0x02299DF4 */
void DigimonMenu_CloseEquipList(MenuTask *task)
{
    s32 i;
    Window *window;

    for (i = 0; i < BAG_ROWS; i++) {
        if (task->data->iconSprites[i] != -1) {
            Sprite_DeleteMain(task->data->iconSprites[i]);
            task->data->iconSprites[i] = -1;
        }
    }
    if (task->handles[HANDLE_SCROLL_BAR] != NO_TASK) {
        ScrollBar_Delete(task->handles[HANDLE_SCROLL_BAR]);
        task->handles[HANDLE_SCROLL_BAR] = NO_TASK;
        Sprite_DeleteMain(task->data->knobSprite);
        task->data->knobSprite = -1;
    }
    TextList_Delete(task->textList);
    task->textList = NO_TASK;
    if (task->bagCursors[BAG_CURSOR_LIST] != NO_TASK) {
        Cursor_End(task->bagCursors[BAG_CURSOR_LIST]);
        task->bagCursors[BAG_CURSOR_LIST] = NO_TASK;
    }
    Palette_SetBrightnessMain(MOVE_ROW_COLORS, BAG_ROWS, 0);
    window = Window_Get(task->listWindow);
    Window_FillText(task->listWindow, 0, 0, window->width, window->height, 0);
    Window_Redraw(task->listWindow);
}

/* 0x02299EDC */
void DigimonMenu_PauseEquipList(MenuTask *task)
{
    Cursor_Pause(task->bagCursors[BAG_CURSOR_LIST]);
}

/* 0x02299EEC */
void DigimonMenu_ResumeEquipList(MenuTask *task)
{
    Cursor_Resume(task->bagCursors[BAG_CURSOR_LIST]);
}

/* 0x02299EFC function of the cursor over the bag, every frame: scrolls by the bar, by up and down at the edges and by left and right in
 * larger steps, shows the chosen piece and renews the icons. Confirming opens the small menu. */
void DigimonMenu_OnEquipListCursor(s32 place, s32 unused, void *cursor)
{
    MenuTask *task = Task_GetById(gDigimonMenu.id);
    s32 changed = 0;
    s32 cursorId = Task_GetId(cursor);
    Window *window;
    s32 i;

    Touch_GetX();
    Touch_GetY();
    if (task->handles[HANDLE_SCROLL_BAR] != NO_TASK) {
        task->lists[LIST_BAG]->top = ScrollBar_GetValue(task->handles[HANDLE_SCROLL_BAR]);
        switch (task->lists[LIST_BAG]->row) {
        case 0:
            if (task->lists[LIST_BAG]->top > 0 && (Keys_Repeated() & KEY_UP)
                && Touch_IsInRects(gDigimonMenuEquipListAreas, task->lists[LIST_BAG]->visible) != 1) {
                task->lists[LIST_BAG]->top--;
                Sound_PlayEffect(changed);          /* 0 = SOUND_CURSOR */
                ScrollBar_SetValue(task->handles[HANDLE_SCROLL_BAR], task->lists[LIST_BAG]->top);
                changed = 1;
            }
            break;
        case BAG_LAST_ROW:
            if (task->lists[LIST_BAG]->top < task->lists[LIST_BAG]->topMax && (Keys_Repeated() & KEY_DOWN)
                && Touch_IsInRects(gDigimonMenuEquipListAreas, task->lists[LIST_BAG]->visible) != 1) {
                task->lists[LIST_BAG]->top++;
                Sound_PlayEffect(changed);          /* 0 = SOUND_CURSOR */
                ScrollBar_SetValue(task->handles[HANDLE_SCROLL_BAR], task->lists[LIST_BAG]->top);
                changed = 1;
            }
            break;
        }
        if (Keys_Repeated() & KEY_LEFT) {
            if (task->lists[LIST_BAG]->top > 0) {
                task->lists[LIST_BAG]->top -= BAG_PAGE_STEP;
                if (task->lists[LIST_BAG]->top <= 0) {
                    task->lists[LIST_BAG]->top = 0;
                }
                Sound_PlayEffect(SOUND_CURSOR);
                ScrollBar_SetValue(task->handles[HANDLE_SCROLL_BAR], task->lists[LIST_BAG]->top);
                changed = 1;
            }
        } else if (Keys_Repeated() & KEY_RIGHT) {
            if (task->lists[LIST_BAG]->top < task->lists[LIST_BAG]->topMax) {
                task->lists[LIST_BAG]->top += BAG_PAGE_STEP;
                if (task->lists[LIST_BAG]->top >= task->lists[LIST_BAG]->topMax) {
                    task->lists[LIST_BAG]->top = task->lists[LIST_BAG]->topMax;
                }
                Sound_PlayEffect(SOUND_CURSOR);
                ScrollBar_SetValue(task->handles[HANDLE_SCROLL_BAR], task->lists[LIST_BAG]->top);
                changed = 1;
            }
        }
    }
    if (place != -1 && task->lists[LIST_BAG]->row != place) {
        task->lists[LIST_BAG]->row = place;
        changed = 1;
    }
    if (task->lists[LIST_BAG]->prevTop != task->lists[LIST_BAG]->top) {
        for (i = 0; i < BAG_ROWS; i++) {
            ItemSlot *piece = task->data->pieces[i + task->lists[LIST_BAG]->top];

            if (piece) {
                if (Bag_CanEquip(task->data->digimon->id, piece->id)) {
                    TextList_SetRowColor(task->textList, i, TEXT_LIST_ROW_NORMAL);
                } else {
                    TextList_SetRowColor(task->textList, i, TEXT_LIST_ROW_GREY);
                }
            }
        }
        TextList_SetTop(task->textList, task->lists[LIST_BAG]->top);
        TextList_Redraw(task->textList);
        task->lists[LIST_BAG]->prevTop = task->lists[LIST_BAG]->top;
        changed = 1;
    }
    if (changed == 1) {
        ItemSlot *piece = task->data->pieces[task->lists[LIST_BAG]->row + task->lists[LIST_BAG]->top];

        if (piece) {
            EquipPanel_SetEquip(0, piece->kind);
        } else {
            EquipPanel_SetEquip(0, NO_ITEM);
        }
        Palette_SetBrightnessMain(MOVE_ROW_COLORS, BAG_ROWS, 0);
        Palette_SetBrightnessMain(task->lists[LIST_BAG]->row + MOVE_ROW_COLORS, 1, CHOSEN_BRIGHTNESS);
    }
    window = Window_Get(task->listWindow);
    for (i = 0; i < BAG_ROWS; i++) {
        if (task->data->iconSprites[i] != -1) {
            Sprite *sprite = Sprite_GetMain(task->data->iconSprites[i]);
            ItemSlot *piece = task->data->pieces[i + task->lists[LIST_BAG]->top];

            sprite->x = window->x * 8 + 6;
            sprite->y = i * 16 + window->y * 8 + 8;
            if (piece) {
                if (piece->owner != 0 && piece->owner != -1) {
                    Sprite_SetAnimMain(task->data->iconSprites[i], ANIM_EQUIP_WORN, ANIM_FOREVER);
                } else {
                    Sprite_SetAnimMain(task->data->iconSprites[i], Equip_GetIconAnim(piece->kind), ANIM_FOREVER);
                }
            } else {
                Sprite_SetAnimMain(task->data->iconSprites[i], ANIM_EQUIP_NONE, ANIM_FOREVER);
            }
        }
    }
    if (task->lists[LIST_BAG]->count != 0 && ((Keys_Pressed() & KEY_A) || Cursor_TakeTap(cursorId))) {
        Sound_PlayEffect(SOUND_CONFIRM);
        DigimonMenu_PauseEquipList(task);
        MenuButtons_End();
        task->state = PIECE_MENU_OPEN;
    } else if ((Keys_Pressed() & KEY_B) || IS_BACK_TAPPED()) {
        Sound_PlayEffect(SOUND_CANCEL);
        task->state = BAG_CANCELLED;
    }
}

/* 0x0229A39C the small menu at the chosen piece of the bag: PIECE_MENU_ROW_. In the last row it opens upward. */
void DigimonMenu_OpenPieceMenu(MenuTask *task)
{
    ListPos *bagList;
    s32 i;
    Sprite *sprite;
    s32 row;

    bagList = task->lists[LIST_BAG];
    row = bagList->row;
    if (row == BAG_LAST_ROW) {
        task->data->smallMenuSprite = Sprite_CreateMain(IMAGE_PIECE_MENU, gDigimonMenuEquipListAreas[row * 4],
                                                        gDigimonMenuEquipListAreas[row * 4 + 1] + 16, 7, 0);
        sprite = Sprite_GetMain(task->data->smallMenuSprite);
        Sprite_SetAnimMain(task->data->smallMenuSprite, PIECE_MENU_UPWARD, ANIM_FOREVER);
    } else {
        task->data->smallMenuSprite = Sprite_CreateMain(IMAGE_PIECE_MENU, gDigimonMenuEquipListAreas[row * 4],
                                                        gDigimonMenuEquipListAreas[row * 4 + 1], 7, 0);
        sprite = Sprite_GetMain(task->data->smallMenuSprite);
    }
    task->lists[LIST_SMALL_MENU]->prevRow = 0;
    task->lists[LIST_SMALL_MENU]->row = task->lists[LIST_SMALL_MENU]->prevRow;
    task->handles[HANDLE_SMALL_MENU_CURSOR] =
        Cursor_Create(CURSOR_NO_WRAP_X | CURSOR_NO_WRAP_Y, task->lists[LIST_SMALL_MENU]->row, DigimonMenu_OnPieceMenuCursor);
    if (bagList->row == BAG_LAST_ROW) {
        for (i = 0; i < SMALL_MENU_ROWS; i++) {
            Cursor_AddRect(sprite->x, sprite->y + i * 16 - 56, 80, 16, 0, task->handles[HANDLE_SMALL_MENU_CURSOR]);
        }
    } else {
        for (i = 0; i < SMALL_MENU_ROWS; i++) {
            Cursor_AddRect(sprite->x, sprite->y + i * 16 + 24, 80, 16, 0, task->handles[HANDLE_SMALL_MENU_CURSOR]);
        }
    }
}

/* 0x0229A54C */
void DigimonMenu_ClosePieceMenu(MenuTask *task)
{
    Sprite_DeleteMain(task->data->smallMenuSprite);
    if (task->handles[HANDLE_SMALL_MENU_CURSOR] == NO_TASK) {
        return;
    }
    Cursor_End(task->handles[HANDLE_SMALL_MENU_CURSOR]);
    task->handles[HANDLE_SMALL_MENU_CURSOR] = NO_TASK;
}

/* 0x0229A580 function of the cursor in that menu, every frame: puts the piece on, asks before it is thrown away, or goes back. A piece
 * that a Digimon wears cannot be thrown away. */
void DigimonMenu_OnPieceMenuCursor(s32 place, s32 unused, void *cursor)
{
    s32 changed;
    s32 cursorId;
    ListPos *bagList;
    MenuTask *task;
    ListPos *list;
    ItemSlot *piece;

    task = Task_GetById(gDigimonMenu.id);
    bagList = task->lists[LIST_BAG];
    changed = 0;
    cursorId = Task_GetId(cursor);
    Touch_GetX();
    Touch_GetY();
    if (place != -1) {
        list = task->lists[LIST_SMALL_MENU];
        if (list->row != place) {
            changed = 1;
            list->row = place;
        }
    }
    if (changed == 1) {
        if (bagList->row == BAG_LAST_ROW) {
            Sprite_SetAnimMain(task->data->smallMenuSprite, task->lists[LIST_SMALL_MENU]->row + PIECE_MENU_UPWARD, ANIM_FOREVER);
        } else {
            Sprite_SetAnimMain(task->data->smallMenuSprite, task->lists[LIST_SMALL_MENU]->row, ANIM_FOREVER);
        }
    }
    if ((Keys_Pressed() & KEY_A) || Cursor_TakeTap(cursorId) != 0) {
        switch (task->lists[LIST_SMALL_MENU]->row) {
        case PIECE_MENU_ROW_EQUIP:
            piece = task->data->pieces[task->lists[LIST_BAG]->row + task->lists[LIST_BAG]->top];
            if (piece == 0) {
                return;
            }
            if (Bag_Equip(task->data->digimon->id, piece->id, task->lists[LIST_PLACES]->row) != 0) {
                Sound_PlayEffect(SOUND_CONFIRM);
                MenuButtons_End();
                task->state = PIECE_EQUIPPED;
            } else {
                Sound_PlayEffect(SOUND_ERROR);
            }
            return;
        case PIECE_MENU_ROW_DISCARD:
            piece = task->data->pieces[task->lists[LIST_BAG]->row + task->lists[LIST_BAG]->top];
            if (piece == 0) {
                return;
            }
            /* asked the other way round (owner is 0 or -1), it gives other bytes */
            if (!(piece->owner != 0 && piece->owner != -1)) {
                Sound_PlayEffect(SOUND_CONFIRM);
                MenuButtons_End();
                task->state = DISCARD_ASK;
            } else {
                Sound_PlayEffect(SOUND_ERROR);
            }
            return;
        case PIECE_MENU_ROW_QUIT:
            Sound_PlayEffect(SOUND_CANCEL);
            MenuButtons_End();
            task->state = PIECE_MENU_QUIT;
            return;
        }
    } else if ((Keys_Pressed() & KEY_B) || IS_BACK_TAPPED()) {
        Sound_PlayEffect(SOUND_CANCEL);
        task->state = PIECE_MENU_CLOSE;
    }
}

/* 0x0229A780 the question before a piece is thrown away */
void DigimonMenu_AskDiscard(MenuTask *task)
{
    s32 i;

    task->data->questionSprite = Sprite_CreateMain(IMAGE_DISCARD_QUESTION, 0, 0, 10, 0);
    Sprite_SetOrderMain(task->data->questionSprite, 0x3f);
    task->lists[LIST_DISCARD]->row = DISCARD_ROW_NO;
    task->discardCursor =
        Cursor_Create(CURSOR_NO_WRAP_X | CURSOR_NO_WRAP_Y, task->lists[LIST_DISCARD]->row, DigimonMenu_OnDiscardCursor);
    for (i = 0; i < DISCARD_ROWS; i++) {
        Cursor_AddRect(gDigimonMenuDiscardAreas[i * 4], gDigimonMenuDiscardAreas[i * 4 + 1], gDigimonMenuDiscardAreas[i * 4 + 2],
                       gDigimonMenuDiscardAreas[i * 4 + 3], 0, task->discardCursor);
    }
}

/* 0x0229A83C */
void DigimonMenu_CloseDiscardQuestion(MenuTask *task)
{
    Sprite_DeleteMain(task->data->questionSprite);
    if (task->discardCursor == NO_TASK) {
        return;
    }
    Cursor_End(task->discardCursor);
    task->discardCursor = NO_TASK;
}

/* 0x0229A870 function of the cursor in the question; the B button does nothing here */
void DigimonMenu_OnDiscardCursor(s32 place, s32 unused, void *cursor)
{
    s32 cursorId;
    MenuTask *task;
    s32 changed;

    task = Task_GetById(gDigimonMenu.id);
    changed = 0;
    cursorId = Task_GetId(cursor);
    if (place != -1 && task->lists[LIST_DISCARD]->row != place) {
        changed = 1;
        task->lists[LIST_DISCARD]->row = place;
    }
    if (changed == 1) {
        Sprite_SetAnimMain(task->data->questionSprite, task->lists[LIST_DISCARD]->row, ANIM_FOREVER);
    }
    if ((Keys_Pressed() & KEY_A) == 0 && Cursor_TakeTap(cursorId) == 0) {
        return;
    }
    Sound_PlayEffect(SOUND_CONFIRM);
    switch (task->lists[LIST_DISCARD]->row) {
    case DISCARD_ROW_NO:
        DigimonMenu_CloseDiscardQuestion(task);
        task->state++;              /* DISCARD_NO */
        break;
    case DISCARD_ROW_YES:
        DigimonMenu_CloseDiscardQuestion(task);
        task->state += 2;           /* DISCARD_YES */
        break;
    }
}

/* 0x0229A94C the picture of the frame around a place of the party, for DigimonMenu_ShowMarks */
void DigimonMenu_LoadMarkGraphic(void)
{
    MenuTask *task = Task_GetById(gDigimonMenu.id);
    VramRequest request = {0};
    CharacterData *chars;
    PaletteData *palette;
    u32 paletteSize;            /* in bytes, a colour has two */

    chars = task->data->backgrounds[BACK_MARKS].chars;
    request.src = chars->data;
    request.dst = (u8 *)G2_GetBG3CharPtr() + 0x3000;    /* tile 0x180 */
    request.size = chars->size;
    if (request.size >= 0x1000) {
        request.size = 0x1000;
    }
    Video_QueueCopy(&request);
    palette = task->data->backgrounds[BACK_MARKS].palette;
    paletteSize = Palette_GetSize(task->data->backgrounds[BACK_MARKS].paletteFile, palette);
    Palette_LoadMain(COLORS_BG + 6 * 16, (u16)(paletteSize / 2), palette->data);
}

/* 0x0229A9F4 draws the frame at the places of one row of the party whose mark is not 0 and clears the others. The five marks are the
 * bits of PartyCursor.marks from the highest on; the reserve uses the middle three. */
void DigimonMenu_ShowMarks(u8 mark0, u8 mark1, u8 mark2, u8 mark3, u8 mark4, u8 isReserve)
{
    ScreenCopy copy;
    u8 marks[5];
    s32 i;
    ScreenData *screen;
    MenuTask *task;

    task = Task_GetById(gDigimonMenu.id);
    marks[3] = mark3;
    marks[4] = mark4;
    marks[0] = mark0;
    marks[1] = mark1;
    marks[2] = mark2;
    __builtin__clear(&copy, sizeof(copy));
    screen = task->data->backgrounds[BACK_MARKS].screen;
    copy.bg = 3;
    copy.firstTile = 0x180;
    copy.palette = 6;
    copy.srcWidth = SCREEN_TILES_X;
    copy.srcHeight = 32;
    if (isReserve == 0) {
        for (i = 0; i < PARTY_ACTIVE; i++) {
            copy.x = gDigimonMenuMarkPositions[i * 2];
            copy.y = gDigimonMenuMarkPositions[i * 2 + 1];
            copy.srcX = 0;
            copy.srcY = 0;
            copy.width = 6;
            copy.height = 8;
            if (marks[i] != 0) {
                copy.src = screen->data;
            } else {
                copy.src = 0;
            }
            Background_CopyScreenMain(&copy);
        }
    } else {
        for (i = 1; i < 4; i++) {
            copy.x = gDigimonMenuMarkPositions[(i - 1) * 2 + PARTY_ACTIVE * 2];
            copy.y = gDigimonMenuMarkPositions[(i - 1) * 2 + PARTY_ACTIVE * 2 + 1];
            copy.srcX = 0;
            copy.srcY = 0;
            copy.width = 6;
            copy.height = 8;
            if (marks[i] != 0) {
                copy.src = screen->data;
            } else {
                copy.src = 0;
            }
            Background_CopyScreenMain(&copy);
        }
    }
}

/* 0x0229AB80 the big picture of the Digimon on the sub screen, every frame: makes it again when it is asked for, hides it while
 * the moves are shown and at an empty place */
void DigimonMenu_UpdatePicture(MenuTask *task)
{
    s32 picture;
    PictureOffset *offset;

    if (task->pictureHidden != 0) {
        BattleSprite_AddFlags(0, SPRITE_HIDDEN, BATTLE_SPRITE_SUB);
        return;
    }
    if (task->pictureRequested == 1) {
        task->pictureRequested = 0;
        if (task->data->digimon != 0) {
            picture = Species_GetBattleSprite(task->data->digimon->species);
            offset = BattlePicture_GetOffset(picture);
            BattleSprite_Create(picture, offset->x + 184, offset->y + offset->y / 2 + 168, 0, 0, 0, 0, 0, BATTLE_SPRITE_SUB);
            BattleSprite_ClearFlags(0, SPRITE_HIDDEN, BATTLE_SPRITE_SUB);
            BattleSprite_SetPriority(0, 3, BATTLE_SPRITE_SUB);
        }
    }
    if (task->data->digimon != 0) {
        BattleSprite_ClearFlags(0, SPRITE_HIDDEN, BATTLE_SPRITE_SUB);
        return;
    }
    BattleSprite_AddFlags(0, SPRITE_HIDDEN, BATTLE_SPRITE_SUB);
}

/* 0x0229AC84 */
void DigimonMenu_RequestPicture(void)
{
    MenuTask *task;

    if (gDigimonMenu.task == 0) {
        return;
    }
    task = Task_GetById(gDigimonMenu.id);
    task->pictureRequested = 1;
}

/* 0x0229ACB0 */
void DigimonMenu_HidePicture(void)
{
    MenuTask *task;

    if (gDigimonMenu.task == 0) {
        return;
    }
    task = Task_GetById(gDigimonMenu.id);
    task->pictureHidden = 1;
}

/* 0x0229ACDC */
void DigimonMenu_ShowPicture(void)
{
    MenuTask *task;

    if (gDigimonMenu.task == 0) {
        return;
    }
    task = Task_GetById(gDigimonMenu.id);
    task->pictureHidden = 0;
}
