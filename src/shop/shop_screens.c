/* The four shop screens. Overlay 9, 62 functions, 0x02283DE0-0x0228F064.
 *
 *   FarmShop_    farm islands, their boards and their size
 *   GoodsShop_   farm goods
 *   ItemShop_    items, by the piece
 *   EquipShop_   equipment
 *   Shop_        what more than one of them uses
 * Each shop has _Init, _Main (one frame, returns 1 when the player has left) and _Exit; the tasks around them are in arm9.
 *
 *   .rodata 0x0228F064-0x0228F19C   the price and number tables, the start values of local arrays
 *   .data   0x02290800-0x02291368   the shops' goods, touch areas, sprite tables
 *   .bss    0x02291380-0x02291508
 * The texts are in shop_texts.c.
 * Built with -ipa file: without it the start values of the local arrays come after all tables of the file, in the ROM
 * they do not.
 *
 * Not decided by the ROM: sGoodsInfoSprites as s32[12], and whether the id that FarmShop_ShowTerrainInfo gets is s32
 * (as here) or u8.
 * A name that is not proven has "guess" in its comment. */

#include "types.h"
#include "nitro_hwreg.h"
#include "shared/battle.h"
#include "shared/characters.h"
#include "shared/common.h"
#include "shared/engine.h"
#include "shared/farm.h"
#include "shared/graphics.h"
#include "shared/loading.h"
#include "shared/menu.h"
#include "shared/nitro_sdk.h"
#include "shared/runtime.h"
#include "shared/save.h"
#include "shared/save_block.h"
#include "shared/save_data.h"
#include "shared/shop.h"
#include "shared/sound.h"
#include "shared/sprites.h"
#include "shared/text.h"
#include "shared/windows.h"

/* ---- constants ---- */

/* for Shop_ShowMoney and Shop_CloseMoney: which title stands beside the money */
enum {
    SHOP_KIND_FARM,
    SHOP_KIND_GOODS,
    SHOP_KIND_ITEMS,
    SHOP_KIND_EQUIP
};

/* states that all four main functions share */
enum {
    STATE_OPEN = 0,
    STATE_FADE_IN = 1,
    STATE_MENU = 2,
    STATE_FADE_OUT = 3,
    STATE_CLOSE = 4
};

/* FarmShop_Main. ..._WAIT = the message stays until the player confirms it. */
enum {
    FARM_STATE_OPEN_FARM_LIST = 10,
    FARM_STATE_FARM_LIST = 11,
    FARM_STATE_CLOSE_FARM_LIST = 12,
    FARM_STATE_BACK_TO_MENU = 13,
    FARM_STATE_OPEN_FARM_MENU = 14,
    FARM_STATE_FARM_MENU = 15,

    FARM_STATE_ASK_BUY_FARM = 20,
    FARM_STATE_ANSWER_BUY_FARM = 21,
    FARM_STATE_FARM_BOUGHT = 22,
    FARM_STATE_FARM_BOUGHT_WAIT = 23,
    FARM_STATE_ALL_FARMS_OWNED = 30,
    FARM_STATE_ALL_FARMS_OWNED_WAIT = 31,
    FARM_STATE_FARM_TOO_DEAR = 32,
    FARM_STATE_FARM_TOO_DEAR_WAIT = 33,
    FARM_STATE_NO_FARM = 34,
    FARM_STATE_NO_FARM_WAIT = 35,

    FARM_STATE_ASK_DPU = 40,
    FARM_STATE_ANSWER_DPU = 41,
    FARM_STATE_DPU_EXPANDED = 42,
    FARM_STATE_DPU_EXPANDED_WAIT = 43,
    FARM_STATE_DPU_TOO_DEAR = 44,
    FARM_STATE_DPU_TOO_DEAR_WAIT = 45,
    FARM_STATE_DPU_IMPOSSIBLE = 46,
    FARM_STATE_DPU_IMPOSSIBLE_WAIT = 47,

    FARM_STATE_ASK_MEMORY = 50,
    FARM_STATE_ANSWER_MEMORY = 51,
    FARM_STATE_MEMORY_EXPANDED = 52,
    FARM_STATE_MEMORY_EXPANDED_WAIT = 53,
    FARM_STATE_MEMORY_TOO_DEAR = 54,
    FARM_STATE_MEMORY_TOO_DEAR_WAIT = 55,
    FARM_STATE_MEMORY_IMPOSSIBLE = 56,
    FARM_STATE_MEMORY_IMPOSSIBLE_WAIT = 57,

    FARM_STATE_OPEN_BGM_LIST = 60,
    FARM_STATE_BGM_LIST = 61,
    FARM_STATE_ASK_BGM = 62,
    FARM_STATE_ANSWER_BGM = 63,
    FARM_STATE_BGM_BOUGHT = 64,
    FARM_STATE_BGM_BOUGHT_WAIT = 65,
    FARM_STATE_BGM_TOO_DEAR = 66,
    FARM_STATE_BGM_TOO_DEAR_WAIT = 67,

    FARM_STATE_OPEN_TERRAIN_LIST = 70,
    FARM_STATE_TERRAIN_LIST = 71,
    FARM_STATE_ASK_TERRAIN = 72,
    FARM_STATE_ANSWER_TERRAIN = 73,
    FARM_STATE_TERRAIN_BOUGHT = 74,
    FARM_STATE_TERRAIN_BOUGHT_WAIT = 75,
    FARM_STATE_TERRAIN_TOO_DEAR = 76,
    FARM_STATE_TERRAIN_TOO_DEAR_WAIT = 77,

    FARM_STATE_OPEN_NAME_ENTRY = 80,
    FARM_STATE_NAME_ENTRY = 81,
    FARM_STATE_SET_NAME = 82
};

/* GoodsShop_Main and EquipShop_Main: the same numbers in both */
enum {
    TRADE_STATE_OPEN_BUY_LIST = 10,
    TRADE_STATE_BUY_LIST = 11,
    TRADE_STATE_ASK_BUY = 12,
    TRADE_STATE_ANSWER_BUY = 13,
    TRADE_STATE_BOUGHT = 14,
    TRADE_STATE_BOUGHT_WAIT = 15,
    TRADE_STATE_TOO_DEAR = 16,
    TRADE_STATE_TOO_DEAR_WAIT = 17,
    TRADE_STATE_OPEN_SELL_LIST = 20,
    TRADE_STATE_SELL_LIST = 21,
    TRADE_STATE_ASK_SELL = 22,
    TRADE_STATE_ANSWER_SELL = 23,
    TRADE_STATE_SOLD = 24,
    TRADE_STATE_SOLD_WAIT = 25,
    TRADE_STATE_NOTHING_TO_SELL = 26,
    TRADE_STATE_NOTHING_TO_SELL_WAIT = 27,
    TRADE_STATE_NO_ROOM = 28,
    TRADE_STATE_NO_ROOM_WAIT = 29
};

/* ItemShop_Main: like the two others, but the player also chooses how many */
enum {
    ITEM_STATE_OPEN_BUY_LIST = 10,
    ITEM_STATE_BUY_LIST = 11,
    ITEM_STATE_OPEN_BUY_AMOUNT = 12,
    ITEM_STATE_BUY_AMOUNT_OPENING = 13,
    ITEM_STATE_BUY_AMOUNT = 14,
    ITEM_STATE_BOUGHT = 15,
    ITEM_STATE_BOUGHT_WAIT = 16,
    ITEM_STATE_TOO_DEAR = 17,
    ITEM_STATE_TOO_DEAR_WAIT = 18,
    ITEM_STATE_OPEN_SELL_LIST = 20,
    ITEM_STATE_SELL_LIST = 21,
    ITEM_STATE_OPEN_SELL_AMOUNT = 22,
    ITEM_STATE_SELL_AMOUNT_OPENING = 23,
    ITEM_STATE_SELL_AMOUNT = 24,
    ITEM_STATE_SOLD = 25,
    ITEM_STATE_SOLD_WAIT = 26,
    ITEM_STATE_NOTHING_TO_SELL = 27,
    ITEM_STATE_NOTHING_TO_SELL_WAIT = 28,
    ITEM_STATE_STACK_FULL = 30,
    ITEM_STATE_STACK_FULL_WAIT = 31
};

/* Shop.windows, Shop.windowGraphics and the bits of Shop.openWindows */
enum {
    WINDOW_MESSAGE = 0,         /* upper screen */
    WINDOW_FARM_INFO = 1,       /* upper */
    WINDOW_BGM_INFO = 2,        /* upper */
    WINDOW_TERRAIN_INFO = 3,    /* upper */
    WINDOW_GOODS_INFO = 4,      /* upper */
    WINDOW_ITEM_INFO = 5,       /* upper: an item or a piece of equipment */
    WINDOW_PARTY = 6,           /* upper */
    WINDOW_MENU = 7,            /* lower screen, as all that follow */
    WINDOW_MONEY = 8,
    WINDOW_FARM_LIST = 9,
    WINDOW_FARM_MENU = 10,
    WINDOW_BGM_LIST = 11,
    WINDOW_TERRAIN_LIST = 12,
    WINDOW_ITEM_LIST = 13,      /* farm goods, items or equipment */
    WINDOW_OWNED_COUNT = 14
};

/* the first menu: Shop_ShowMenu's modes, the rows, the touch areas, the answer of Shop_UpdateMenu */
enum {
    MENU_BUY_MODIFY = 0,        /* Buy, Modify, Quit */
    MENU_BUY_SELL = 1,          /* Buy, Sell, Quit */

    MENU_ROW_BUY = 0,
    MENU_ROW_MODIFY = 1,
    MENU_ROW_SELL = 1,
    MENU_ROW_QUIT = 2,
    MENU_ROWS = 3,
    MENU_NOTHING = 0xff,

    MENU_AREA_OK = 3,
    MENU_AREA_BACK = 4
};

/* the farm list and the menu of one farm */
enum {
    FARM_MENU_BGM = 0,
    FARM_MENU_TERRAIN = 1,
    FARM_MENU_DPU = 2,
    FARM_MENU_MEMORY = 3,
    FARM_MENU_ROWS = 4,

    FARM_AREA_OK = 4,
    FARM_AREA_BACK = 5
};

/* the long lists: six rows are visible */
enum {
    LIST_ROWS = 6,
    LIST_AREA_OK = 6,
    LIST_AREA_BACK = 7,

    LIST_MOVED = 0xfd,          /* answers of the ..._Update...List functions: another row is chosen, draw again */
    LIST_BACK = 0xfe,           /* the player goes back */
    LIST_NOTHING = 0xff         /* nothing happened; a smaller number is the chosen row */
};

/* modes of the lists */
enum {
    GOODS_LIST_BUY = 0,
    GOODS_LIST_SELL = 1
};
enum {
    ITEM_LIST_BUY = 0,
    ITEM_LIST_SELL = 1,
    EQUIP_LIST_BUY = 2,
    EQUIP_LIST_SELL = 3
};

/* what the player can own */
enum {
    MAX_FARMS = 4,
    NO_FREE_FARM = 0xff,
    MAX_GOODS = 50,
    MAX_STACKS = 57,            /* different items */
    MAX_PER_STACK = 99,
    MAX_EQUIPMENT = 99,
    MAX_PARTY = 10,             /* numbers in the save data that this file goes through; sPartyCharacters has six places */
    FAMILIES = 8                /* Holy to InsectPlant */
};

/* The shops' lists. An id says what kind of thing it is; the borders are those of the names in arm9 (Novice Blade, Bronze Plate,
 * Speed Ring). */
enum {
    STOCK_SIZE = 48,
    STOCK_END = 0xffff,
    GOODS_ID_LIMIT = 0x56,      /* the last good is 0x55; the code asks for <= 0x56 */
    FIRST_WEAPON_ID = 0x8f,     /* smaller: items */
    EQUIP_ID_END = 0x121,
    EQUIP_ID_LIMIT = 800        /* a number above all ids, to skip the empty rows (STOCK_END) */
};

/* the two values that a farm can be expanded in (Farm_CanExpand, Farm_Expand) */
enum {
    EXPAND_DPU = 0,             /* number of members: 4 to 8 */
    EXPAND_MEMORY = 1,          /* space for goods: 8, 16, 24, 32 */

    MIN_DPU = 4,
    MAX_DPU = 8,
    MAX_MEMORY = 32
};

/* numbers of gShopTexts */
enum {
    TEXT_WHAT_TO_DO = 0,
    TEXT_SELECT_ITEM_TO_BUY = 1,
    TEXT_SELECT_ITEM_TO_SELL = 3,
    TEXT_HOW_MANY_TO_SELL = 4,
    TEXT_SELECT_EQUIP_TO_BUY = 5,
    TEXT_SELECT_EQUIP_TO_SELL = 6,
    TEXT_SELECT_GOODS_TO_BUY = 7,
    TEXT_SELECT_GOODS_TO_SELL = 8,
    TEXT_ASK_BUY_FOR = 0xb,
    TEXT_BUY_YES = 0xc,
    TEXT_BUY_NO = 0xd,
    TEXT_ASK_SELL_FOR = 0xe,
    TEXT_SELL_YES = 0xf,
    TEXT_SELL_NO = 0x10,
    TEXT_ALL_FARMS_OWNED = 0x11,
    TEXT_ASK_BUY_FARM = 0x12,
    TEXT_NOT_ENOUGH_MONEY = 0x13,
    TEXT_FARM_BOUGHT = 0x14,
    TEXT_NO_FARM = 0x15,
    TEXT_FARM_TOO_DEAR = 0x16,
    TEXT_MENU_BUY_FARM = 0x17,
    TEXT_MENU_MODIFY = 0x18,
    TEXT_MENU_QUIT = 0x19,
    TEXT_MENU_BUY = 0x1a,
    TEXT_MENU_SELL = 0x1b,
    TEXT_LABEL_DIGIMON = 0x1c,
    TEXT_LABEL_GOODS = 0x1d,
    TEXT_LABEL_TERRAIN = 0x1e,
    TEXT_LABEL_BGM = 0x1f,
    TEXT_LABEL_FOOD = 0x20,
    TEXT_LABEL_GROWTH_RATE = 0x21,
    TEXT_LABEL_EXP = 0x22,
    TEXT_OWNED = 0x23,
    TEXT_DIGIMON_COUNT = 0x25,
    TEXT_GOODS_COUNT = 0x26,
    TEXT_BOARD_IN = 0x27,
    TEXT_BOARD_OUT = 0x28,
    TEXT_PERCENT = 0x29,
    TEXT_EXP = 0x2a,
    TEXT_MONEY = 0x2b,
    TEXT_BUY_BGM_BOARD = 0x2c,
    TEXT_BUY_TERRAIN_BOARD = 0x2d,
    TEXT_DPU_EXPANSION = 0x2e,
    TEXT_ASK_EXPAND_DPU = 0x2f,
    TEXT_EXPAND_YES = 0x30,
    TEXT_EXPAND_NO = 0x31,
    TEXT_ASK_EXPAND_MEMORY = 0x32,
    TEXT_DPU_UNEXPANDABLE = 0x34,
    TEXT_MEMORY_UNEXPANDABLE = 0x35,
    TEXT_DPU_EXPANDED = 0x36,
    TEXT_MEMORY_EXPANDED = 0x37,
    TEXT_MEMORY_EXPANSION = 0x38,
    TEXT_ASK_BUY_BGM = 0x39,
    TEXT_ASK_BUY_TERRAIN = 0x3a,
    TEXT_BOUGHT = 0x3b,
    TEXT_SOLD = 0x3c,
    TEXT_NOTHING_TO_SELL = 0x3d,
    TEXT_TOO_MANY_GOODS = 0x3e,
    TEXT_TOO_MUCH_EQUIPMENT = 0x3f,
    TEXT_TOO_MANY_ITEMS = 0x40,
    TEXT_FIRST_FAMILY = 0x41,   /* Holy; seven more follow */
    TEXT_ALL_SPECIES = 0x49,
    TEXT_BGM_CAPACITY = 0x4a,
    TEXT_TERRAIN_CAPACITY = 0x4b,
    TEXT_GOODS_RANK = 0x4c,
    TEXT_DATA_SIZE = 0x4d,
    TEXT_EFFECT = 0x4e,
    TEXT_MAX_POINTS = 0x4f,
    TEXT_FIRST_EFFECT = 0x53    /* N/A; HP, MP, Attack ... follow */
};

/* texts of arm9 (Dialog_GetSystemText) for the box in which the player chooses the amount */
enum {
    SYSTEM_TEXT_BUY_AMOUNT = 0xa5,
    SYSTEM_TEXT_AMOUNT_BOUGHT = 0xa6,
    SYSTEM_TEXT_SELL_AMOUNT = 0xa7
};

/* the names of the boards stand in one table of arm9 (Farm_GetBoardName): first the terrains, then the music */
enum {
    BOARD_NAME_BGM = TERRAIN_COUNT
};

/* more letters of the game's font, beside those of text.h */
enum {
    LETTER_OR_MORE = LETTER_TILDE, /* stands behind the level that a piece of equipment asks for */
    LETTER_B = 0x21,
    LETTER_C = 0x22,
    LETTER_D = 0x23,
    LETTER_M = 0x2c,
    LETTER_S = 0x32
};

/* the last two parameters of Window_DrawText and Window_DrawFrameTextColored */
enum {
    SHOP_FONT = FONT_00,

    DRAW_DIMMED = DRAW_GREY,    /* too dear, or owned already */
    DRAW_UPPER = DRAW_WHITE     /* all texts of the upper screen */
};

/* ChoiceBox_Open: its first parameter */
enum {
    DIALOG_NOTICE = 0,
    DIALOG_QUESTION = CHOICE_NO_CANCEL | CHOICE_START_SECOND
};

/* graphics files */
enum {
    GRAPHIC_INFO_FRAME = 0x66,
    GRAPHIC_BACKGROUND = 0x77,
    GRAPHIC_UPPER_PANEL = 0x97,
    GRAPHIC_SHOP_PARTS = 0xb2,

    PICTURE_FIRST_TERRAIN = 0x1a7,  /* + number of the terrain */
    PICTURE_TRAINING_PEN = 0x25b    /* the sign "Training Pen" beside the shown farm good */
};

/* rows of the four sprite tables. The first nine have the same meaning in all shops but the farm shop, which has five of them. */
enum {
    SPRITE_OK_BUTTON = 0,
    SPRITE_BACK_BUTTON = 1,
    SPRITE_TITLE = 2,
    SPRITE_CURSOR_LEFT = 3,
    SPRITE_CURSOR_RIGHT = 4,
    SPRITE_UPPER_TITLE = 7,     /* same picture as the title, on the upper screen; is only ever hidden */
    SPRITE_SCROLL_BAR = 8,
    SPRITE_LIST_ICONS = 9,      /* six */

    ITEM_SPRITE_RANGE_LABEL = 15,   /* the word "Range" beside the five range dots */
    ITEM_SPRITE_RANGE_DOTS = 16,
    ITEM_SPRITE_LESS = 17,      /* the two arrows of the box for the amount */
    ITEM_SPRITE_MORE = 18,

    EQUIP_SPRITE_ICON = 15,
    EQUIP_SPRITE_FAMILY = 16,

    FARM_SPRITE_FAMILIES = 7,   /* eight */
    FARM_SPRITE_BGM_ICONS = 15, /* six */
    FARM_SPRITE_LIST_TITLE = 21,
    FARM_SPRITE_SCROLL_BAR = 22,
    FARM_SPRITE_TERRAIN_ICONS = 23  /* six */
};

/* animations of these sprites */
enum {
    CURSOR_LEFT = 0,
    CURSOR_LEFT_CHOSEN = 1,
    CURSOR_RIGHT = 2,
    CURSOR_RIGHT_CHOSEN = 3,

    TITLE_ITEMS = 0,
    TITLE_EQUIP = 1,
    TITLE_TERRAIN_LIST = 2,
    TITLE_BGM_LIST = 3,
    TITLE_FARM = 6,
    TITLE_GOODS = 7,

    BOARD_ICON_NEW = 0,
    BOARD_ICON_OWNED = 1,

    GOODS_ICON_FREE = 0,
    GOODS_ICON_ON_FARM = 1,

    ARROW_LESS = 0,
    ARROW_MORE = 1
};

/* pose of the party's characters beside POSE_UP, the first one, and POSE_CHEER, when it can wear the piece */
enum {
    POSE_CANNOT_WEAR = POSE_DOWN
};

/* The two colours of a range dot (ItemShop_LightRangeDots), in the DS's 15 bits (blue, green, red) */
enum {
    COLOR_FREE_A = 0x031f,      /* orange */
    COLOR_FREE_B = 0x115f,
    COLOR_FIXED_A = 0x7f46,     /* blue */
    COLOR_FIXED_B = 0x7d00,
    COLOR_GREY_A = 0x1ce7,
    COLOR_GREY_B = 0x4e73
};

/* ---- types ---- */

/* The work area of the four shop screens: the front part of the task's memory (ShopTask in shop_scene.c).
 * "Main" and "sub" are the two graphics engines: here main draws the lower screen (touch), sub the upper one. */
typedef struct Shop {
    u8 task[0x1c];              /* 0x00: head of the task, used by arm9 only */
    u8 mainBackground[0x18];    /* 0x1c: loaded background picture, lower screen */
    u8 subBackground[0x18];     /* 0x34: the same, upper screen */
    s32 subPaletteCycle;        /* 0x4c: running colour rotation of the background */
    s32 mainPaletteCycle;       /* 0x50 */
    u16 openWindows;            /* 0x54: bit n = window n is open (WINDOW_...) */
    s8 windowGraphics[16];      /* 0x56: per window: its loaded frame graphic */
    u8 windows[16];             /* 0x66: per window: its number in arm9 */
    s8 mainFont;                /* 0x76 */
    s8 subFont;                 /* 0x77 */
    u16 state;                  /* 0x78: STATE_..., FARM_STATE_..., TRADE_STATE_..., ITEM_STATE_... */
    u8 taskStep[2];             /* 0x7a: step of the task, used by arm9 only */
    u16 listStarted;            /* 0x7c: 0 = the open list or menu has not shown its cursor yet */
    u16 menuRow;                /* 0x7e: row of the first menu */
    u16 farm;                   /* 0x80: chosen farm */
    u16 cursorRow;              /* 0x82: cursor in the list, counted from the first visible row */
    u16 farmMenuRow;            /* 0x84: row of the menu of one farm */
    u8 pad86[2];
    u16 scrollRow;              /* 0x88: first visible row of the list */
    u16 closeTimer;             /* 0x8a: frames until the closed screen is left */
    u16 soldId;                 /* 0x8c: what was sold, for the message after it */
    u16 amount;                 /* 0x8e: chosen number of pieces */
    u16 maxAmount;              /* 0x90 */
    u16 partyShown;             /* 0x92: 1 = the party stands on the upper screen */
    u16 shopNumber;             /* 0x94: GOODS_SHOP_FIRST ... */
    u16 openTimer;              /* 0x96: frames until the first menu takes keys */
} Shop;

/* for Window_Open. Places and sizes in tiles. */
typedef struct {
    u16 flags;                  /* 0x00: WINDOW_SUB = upper screen */
    s32 x;                      /* 0x04 */
    s32 y;                      /* 0x08 */
    s8 graphic;                 /* 0x0c: loaded frame graphic (Shop.windowGraphics) */
    s32 graphicX;               /* 0x10: the part of the graphic that is the frame */
    s32 graphicY;               /* 0x14 */
    s32 width;                  /* 0x18 */
    s32 height;                 /* 0x1c */
    u16 textFill;               /* 0x20: colour the text layer is filled with */
    u16 frameFill;              /* 0x22: the same for the frame layer */
    u16 textTiles;              /* 0x24: number of tiles for text, NO_TILES = no text layer */
    u16 frameTiles;             /* 0x26: number of tiles for text on the frame */
    u16 objTiles;               /* 0x28: number of tiles for sprites, NO_TILES = none */
    s32 callback;               /* 0x2c: always 0 here */
} WindowSetup;

/* record of an item (Item_GetRecord) */
typedef struct {
    u8 pad0[4];
    s16 price;                  /* 0x04: half of it when sold */
    u8 pad6[10];
    u32 otherBits : 24;         /* 0x10: not used here */
    u32 range5 : 1;             /* bits 24-28: which of the five places in a row the item reaches */
    u32 range4 : 1;
    u32 range3 : 1;
    u32 range2 : 1;
    u32 range1 : 1;
    u32 target : 2;             /* own side or enemy; not used here */
    u32 fixedRange : 1;         /* chooses the second pair of colours for the range dots */
} ItemRecord;

/* record of a piece of equipment (Equip_GetRecord) */
typedef struct {
    u8 pad0[2];
    u8 level;                   /* 0x02: level that a Digimon needs */
    u8 family;                  /* 0x03: species family that can wear it, 8 or more = all */
    u32 price;                  /* 0x04: half of it when sold */
} EquipRecord;

/* Prices of a farm good (Goods_GetPrice): +0 buying price, +4 selling price. Bytes, because the ROM copies the record
 * byte by byte; with two fields for the prices it would copy words. */
typedef struct {
    u8 bytes[12];
} GoodsPrice;

#define GOODS_BUYING_PRICE(price) (*(u32 *)&(price).bytes[0])
#define GOODS_SELLING_PRICE(price) (*(s32 *)&(price).bytes[4])

/* a character on a map (Character_GetSub) */
typedef struct {
    u8 pad0[0x84];
    u16 priority;               /* 0x84: against the backgrounds */
} MapCharacter;

/* two character pictures of a farm good (Goods_GetPictures), s16 each; the second is -1 when there is none */
typedef struct {
    u8 bytes[4];
} GoodsPictureIds;

/* What a farm good does (Goods_GetEffect), copied as bytes like the price. +0 kind (u16, low byte = number of its name), +10 most
 * points (s16, -1 = none of its own) */
typedef struct {
    u8 bytes[12];
} GoodsEffect;

/* place and pictures of the shown farm good */
typedef struct {
    s16 x;
    s16 y;
    GoodsPictureIds ids;
} GoodsPicture;

/* the ranks S, A, B, C, D, each with its end mark */
typedef struct {
    u16 letters[10];
} RankLetters;

/* text for "12/34" */
typedef struct {
    u16 letters[6];
} CountText;

/* row of the sprite tables for MenuSprites_Create */
typedef struct {
    u16 image;
    s16 x;
    s16 y;
    u16 palette;
    u16 paletteOffset;          /* is added to the palette; 0 everywhere */
    u16 animation;
    u16 priority;
    u16 upperScreen;            /* 1 = upper screen */
} ShopSprite;

/* ---- variables and tables ---- */

/* The order is one that gives the ROM's layout (the compiler sorts by size, and its sort leaves equal sizes in another
 * order); other orders would do so too. Each group of shop lists stands in shop order before its pointer table. */

/* 0x02291386 the shown farm good's second picture, if it has one (a character of the upper screen) */
static u16 sGoodsCharacter2 = 0;
/* The touch areas of a list or menu: its rows, then the OK button, then the back button. */
/* 0x02290C88 */
static TouchArea sItemListAreas[8] = {
    {72, 48, 216, 64}, {72, 64, 216, 80}, {72, 80, 216, 96}, {72, 96, 216, 112},
    {72, 112, 216, 128}, {72, 128, 216, 144}, {56, 160, 96, 192}, {16, 160, 56, 192},
};
/* 0x02290BC8 */
static TouchArea sBgmListAreas[8] = {
    {72, 48, 216, 64}, {72, 64, 216, 80}, {72, 80, 216, 96}, {72, 96, 216, 112},
    {72, 112, 216, 128}, {72, 128, 216, 144}, {56, 160, 96, 192}, {16, 160, 56, 192},
};

/* the item shops' goods (item ids) */
/* 0x02290916 */
static u16 sItemStock0[] = {
    0x56, 0x57, 0x58, 0x59, 0x5a, 0x5b, 0x62, 0x63, 0x64, 0x65, 0x66, 0x67, 0x6e, 0x71, 0x74, 0x77, 0x7a, 0x84, STOCK_END,
};
/* 0x022908F0 */
static u16 sItemStock1[] = {
    0x56, 0x57, 0x58, 0x59, 0x5a, 0x5b, 0x62, 0x63, 0x64, 0x65, 0x66, 0x67, 0x6e, 0x71, 0x74, 0x77, 0x7a, 0x84, STOCK_END,
};
/* 0x02290A08 */
static u16 sItemStock2[] = {
    0x59, 0x5a, 0x5b, 0x5c, 0x5d, 0x5e, 0x65, 0x66, 0x67, 0x68, 0x69, 0x6a, 0x6e, 0x71, 0x74, 0x77, 0x7a, 0x7d, 0x80, 0x84,
    STOCK_END,
};
/* 0x02290AB0 */
static u16 sItemStock3[] = {
    0x59, 0x5a, 0x5b, 0x5c, 0x5d, 0x5e, 0x65, 0x66, 0x67, 0x68, 0x69, 0x6a, 0x6e, 0x71, 0x74, 0x77, 0x7a, 0x7d, 0x80, 0x84,
    STOCK_END,
};
/* 0x02290A5C */
static u16 sItemStock4[] = {
    0x59, 0x5a, 0x5b, 0x5c, 0x5d, 0x5e, 0x65, 0x66, 0x67, 0x68, 0x69, 0x6a, 0x6f, 0x72, 0x75, 0x78, 0x7b, 0x7e, 0x81, 0x84,
    STOCK_END,
};
/* 0x022909B4 */
static u16 sItemStock5[] = {
    0x59, 0x5a, 0x5b, 0x5c, 0x5d, 0x5e, 0x65, 0x66, 0x67, 0x68, 0x69, 0x6a, 0x6f, 0x72, 0x75, 0x78, 0x7b, 0x7e, 0x81, 0x84,
    STOCK_END,
};
/* 0x02290A86 */
static u16 sItemStock6[] = {
    0x5c, 0x5d, 0x5e, 0x5f, 0x60, 0x61, 0x68, 0x69, 0x6a, 0x6b, 0x6c, 0x6d, 0x70, 0x73, 0x76, 0x79, 0x7c, 0x7f, 0x82, 0x84,
    STOCK_END,
};
/* 0x022909DE */
static u16 sItemStock7[] = {
    0x5c, 0x5d, 0x5e, 0x5f, 0x60, 0x61, 0x68, 0x69, 0x6a, 0x6b, 0x6c, 0x6d, 0x70, 0x73, 0x76, 0x79, 0x7c, 0x7f, 0x82, 0x84,
    STOCK_END,
};
/* 0x02290890 */
static u16 *sItemStocks[8] = {
    sItemStock0, sItemStock1, sItemStock2, sItemStock3, sItemStock4, sItemStock5, sItemStock6, sItemStock7,
};

/* the equipment shops' goods (equipment ids) */
/* 0x0229093C */
static u16 sEquipStock0[] = {
    0x8f, 0x90, 0x91, 0x95, 0x97, 0x99, 0x9a, 0xb1, 0xb2, 0xb4, 0xb5, 0xd1, 0xd5, 0xd9, 0xdb, 0xeb, 0xf1, 0xf3, 0xf9, STOCK_END,
};
/* 0x02290964 */
static u16 sEquipStock1[] = {
    0x8f, 0x90, 0x91, 0x96, 0x98, 0x9b, 0x9c, 0xb1, 0xb2, 0xb4, 0xb5, 0xd3, 0xd7, 0xdd, 0xdf, 0xeb, 0xf1, 0xf3, 0xf9, STOCK_END,
};
/* 0x02290CC8 */
static u16 sEquipStock2[] = {
    0x90, 0x91, 0x9d, 0xa1, 0xa3, 0xa7, 0x96, 0x98, 0x9b, 0x9c, 0xb1, 0xb2, 0xb4, 0xb5, 0xb6, 0xd3, 0xd7, 0xdd, 0xdf, 0xeb, 0xec,
    0xf1, 0xf3, 0xf5, 0xf7, 0xf9, 0xfb, 0xfd, 0xff, 0x101, 0x103, 0x105, STOCK_END,
};
/* 0x02290D0A */
static u16 sEquipStock3[] = {
    0x90, 0x91, 0x9f, 0xa5, 0xa9, 0xab, 0x95, 0x97, 0x99, 0x9a, 0xb1, 0xb2, 0xb4, 0xb5, 0xb6, 0xd1, 0xd5, 0xd9, 0xdb, 0xeb, 0xec,
    0xf1, 0xf3, 0xf5, 0xf7, 0xf9, 0xfb, 0xfd, 0xff, 0x101, 0x103, 0x105, STOCK_END,
};
/* 0x02290D4C */
static u16 sEquipStock4[] = {
    0x92, 0x9d, 0xa1, 0xa3, 0xa7, 0x95, 0x97, 0x99, 0x9a, 0xb7, 0xd2, 0xd6, 0xda, 0xdc, 0xb9, 0xbc, 0xbf, 0xc2, 0xec, 0xef, 0xf2,
    0xf4, 0xf6, 0xf8, 0xfa, 0xfb, 0xfd, 0xff, 0x101, 0x103, 0x105, 0x110, 0x113, STOCK_END,
};
/* 0x02290D90 */
static u16 sEquipStock5[] = {
    0x92, 0x9f, 0xa5, 0xa9, 0xab, 0x96, 0x98, 0x9b, 0x9c, 0xb7, 0xd4, 0xd8, 0xde, 0xe0, 0xc5, 0xc8, 0xcb, 0xce, 0xec, 0xef, 0xf2,
    0xf4, 0xf6, 0xf8, 0xfa, 0xfb, 0xfd, 0xff, 0x101, 0x103, 0x105, 0x110, 0x113, STOCK_END,
};
/* 0x02290DD4 */
static u16 sEquipStock6[] = {
    0x9e, 0xa2, 0xa4, 0xa8, 0x9f, 0xa5, 0xa9, 0xab, 0xb3, 0xe1, 0xe3, 0xe4, 0xe6, 0xb9, 0xba, 0xbc, 0xbd, 0xbf, 0xc0, 0xc2, 0xc3,
    0xec, 0xef, 0xf2, 0xf4, 0xf6, 0xf8, 0xfa, 0xfc, 0xfe, 0x100, 0x102, 0x104, 0x106, 0x111, 0x114, STOCK_END,
};
/* 0x02290E1E */
static u16 sEquipStock7[] = {
    0xa0, 0xa6, 0xaa, 0xac, 0x9d, 0xa1, 0xa3, 0xa7, 0xb3, 0xe2, 0xe5, 0xe7, 0xe8, 0xc5, 0xc6, 0xc8, 0xc9, 0xcb, 0xcc, 0xce, 0xcf,
    0xec, 0xef, 0xf2, 0xf4, 0xf6, 0xf8, 0xfa, 0xfc, 0xfe, 0x100, 0x102, 0x104, 0x106, 0x111, 0x114, STOCK_END,
};
/* 0x022908B0 */
static u16 *sEquipStocks[8] = {
    sEquipStock0, sEquipStock1, sEquipStock2, sEquipStock3, sEquipStock4, sEquipStock5, sEquipStock6, sEquipStock7,
};

/* 0x022913B8 */
static s32 sGoodsInfoSprites[12] = {0};        /* only [0] and [3] are used */
/* 0x022913E8 */
static u16 sOpenEquipStock[STOCK_SIZE] = {0};       /* the open equipment shop's list */
/* 0x02291398 */
static u16 sNewFarmName[16] = {0};          /* the name entry writes it */
/* 0x0228F158 index = number of the terrain board */
static const s32 sTerrainPrices[TERRAIN_COUNT] = {
    0, 4000, 4000, 3200, 4000, 3200, 4000, 4000, 4000, 7000, 6300, 6300, 7000, 6300, 6300, 7000, 7000,
};
/* 0x02291384 the shown farm good's first picture */
static u16 sGoodsCharacter = 0;
/* 0x0229138C */
static u16 sPartyCharacters[6] = {0};         /* the party on the upper screen */
/* 0x02291068 the rows' names: SPRITE_..., ITEM_SPRITE_... */
static ShopSprite sItemShopSprites[19] = {
    {0x16f, 56, 192, 0, 0, 0, 1, 0},
    {0x16e, 16, 192, 1, 0, 0, 1, 0},
    {0x261, 128, 96, 2, 0, 0, 1, 0},
    {0x15f, 16, 56, 3, 0, 0, 1, 0},
    {0x15f, 16, 56, 3, 0, 0, 1, 0},
    {0x15f, 16, 56, 3, 0, 0, 1, 0},
    {0x15f, 16, 56, 3, 0, 0, 1, 0},
    {0xf0, 128, 96, 2, 0, 0, 1, 1},
    {0x15c, 240, 96, 5, 0, 0, 1, 0},
    {0x201, 72, 48, 4, 0, 0, 1, 0},
    {0x201, 72, 64, 4, 0, 0, 1, 0},
    {0x201, 72, 80, 4, 0, 0, 1, 0},
    {0x201, 72, 96, 4, 0, 0, 1, 0},
    {0x201, 72, 112, 4, 0, 0, 1, 0},
    {0x201, 72, 128, 4, 0, 0, 1, 0},
    {0x18b, 136, 72, 3, 0, 0, 0, 1},
    {0x1f2, 176, 56, 4, 0, 0, 0, 1},
    {0x15e, 104, 82, 6, 0, 0, 0, 0},
    {0x15e, 144, 82, 6, 0, 0, 0, 0},
};
/* 0x0228F064 */
static const u32 sMemoryPrices[3] = {4000, 6000, 9000};     /* for a farm with space 8, 16, 24 */
/* 0x0228F0D4 numbers of the boards on sale */
static const s32 sBgmBoards[8] = {1, 2, 3, 4, 5, 6, 7, 8};
/* 0x02290800 */
static TouchArea sAmountArrowAreas[2] = {{104, 80, 120, 96}, {144, 80, 160, 96}};    /* less, more */
/* 0x0228F0B0 */
static const s32 sDpuPrices[4] = {2400, 3600, 5400, 8100};      /* for a farm with 4, 5, 6, 7 members */
/* 0x02291381 frames since the box for the amount opened, up to 60 */
static u8 sAmountTime = 0;
/* 0x02290C08 */
static TouchArea sTerrainListAreas[8] = {
    {72, 48, 216, 64}, {72, 64, 216, 80}, {72, 80, 216, 96}, {72, 96, 216, 112},
    {72, 112, 216, 128}, {72, 128, 216, 144}, {56, 160, 96, 192}, {16, 160, 56, 192},
};
/* 0x02291383 1 = an arrow beside the amount is being held */
static u8 sArrowHeld = 0;
/* 0x02290B04 */
static TouchArea sFarmListAreas[6] = {
    {80, 64, 176, 80}, {80, 80, 176, 96}, {80, 96, 176, 112}, {80, 112, 176, 128},
    {56, 160, 96, 192}, {16, 160, 56, 192},
};
/* 0x02291388 sprite with the picture of the farm's terrain, 0 = none */
static s32 sFarmPicture = 0;

/* the goods shops' goods (numbers of farm goods) */
/* 0x02290870 */
static u16 sGoodsStock0[] = {
    0x00, 0x21, 0x24, 0x27, 0x2a, 0x2d, 0x30, 0x33, 0x36, 0x39, 0x3c, 0x3f, 0x42, 0x45, 0x4b, STOCK_END,
};
/* 0x02290850 */
static u16 sGoodsStock1[] = {
    0x00, 0x21, 0x24, 0x27, 0x2a, 0x2d, 0x30, 0x33, 0x36, 0x39, 0x3c, 0x3f, 0x42, 0x45, 0x4b, STOCK_END,
};
/* 0x02290810 */
static u16 sGoodsStock2[] = {
    0x03, 0x06, 0x09, 0x0c, 0x0f, 0x12, 0x15, 0x18, 0x1b, 0x22, 0x25, 0x28, 0x2b, 0x2e, 0x4c, STOCK_END,
};
/* 0x02290830 */
static u16 sGoodsStock3[] = {
    0x03, 0x06, 0x09, 0x0c, 0x0f, 0x12, 0x15, 0x18, 0x1b, 0x22, 0x25, 0x28, 0x2b, 0x2e, 0x4c, STOCK_END,
};
/* 0x02290ADA */
static u16 sGoodsStock4[] = {
    0x07, 0x0a, 0x0d, 0x10, 0x13, 0x16, 0x19, 0x1c, 0x1e, 0x2f, 0x31, 0x34, 0x37, 0x3a, 0x3d, 0x40, 0x43, 0x46, 0x48, 0x4d,
    STOCK_END,
};
/* 0x02290A32 */
static u16 sGoodsStock5[] = {
    0x07, 0x0a, 0x0d, 0x10, 0x13, 0x16, 0x19, 0x1c, 0x1e, 0x2f, 0x31, 0x34, 0x37, 0x3a, 0x3d, 0x40, 0x43, 0x46, 0x48, 0x4d,
    STOCK_END,
};
/* 0x02290B64 */
static u16 sGoodsStock6[] = {
    0x01, 0x04, 0x08, 0x0b, 0x0e, 0x11, 0x14, 0x17, 0x1a, 0x1d, 0x1f, 0x23, 0x26, 0x29, 0x2c, 0x32, 0x35, 0x38, 0x3b, 0x3e,
    0x41, 0x44, 0x47, 0x49, STOCK_END,
};
/* 0x02290B96 */
static u16 sGoodsStock7[] = {
    0x01, 0x04, 0x08, 0x0b, 0x0e, 0x11, 0x14, 0x17, 0x1a, 0x1d, 0x1f, 0x23, 0x26, 0x29, 0x2c, 0x32, 0x35, 0x38, 0x3b, 0x3e,
    0x41, 0x44, 0x47, 0x49, STOCK_END,
};
/* 0x022908D0 */
static u16 *sGoodsStocks[8] = {
    sGoodsStock0, sGoodsStock1, sGoodsStock2, sGoodsStock3, sGoodsStock4, sGoodsStock5, sGoodsStock6, sGoodsStock7,
};

/* 0x0228F0A0 */
static const s32 sFarmPrices[4] = {24000, 24000, 24000, 24000};     /* price of the first to fourth farm */
/* 0x02291382 sArrowHeld one frame earlier */
static u8 sArrowHeldBefore = 0;
/* 0x022914A8 */
static u16 sOpenGoodsStock[STOCK_SIZE] = {0};       /* the open goods shop's list */
/* 0x0228F118 numbers of the boards on sale */
static const s32 sTerrainBoards[16] = {1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12, 13, 14, 15, 16};
/* 0x02290B34 */
static TouchArea sFarmMenuAreas[6] = {
    {56, 64, 200, 80}, {56, 80, 200, 96}, {56, 96, 200, 112}, {56, 112, 200, 128},
    {56, 160, 96, 192}, {16, 160, 56, 192},
};
/* 0x02290C48 */
static TouchArea sGoodsListAreas[8] = {
    {72, 48, 216, 64}, {72, 64, 216, 80}, {72, 80, 216, 96}, {72, 96, 216, 112},
    {72, 112, 216, 128}, {72, 128, 216, 144}, {56, 160, 96, 192}, {16, 160, 56, 192},
};
/* 0x0229098C */
static TouchArea sShopMenuAreas[5] = {
    {16, 40, 112, 56}, {16, 56, 112, 72}, {16, 72, 112, 88},
    {56, 160, 96, 192}, {16, 160, 56, 192},
};
/* 0x0228F0F4 index = number of the BGM board */
static const s32 sBgmPrices[BGM_BOARD_COUNT] = {0, 3000, 3000, 3000, 3000, 3000, 3000, 2400, 2400};
/* 0x02291448 */
static u16 sOpenItemStock[STOCK_SIZE] = {0};        /* the open item shop's list */
/* 0x02290E68 */
static ShopSprite sGoodsShopSprites[15] = {
    {0x16f, 56, 192, 0, 0, 0, 1, 0},
    {0x16e, 16, 192, 1, 0, 0, 1, 0},
    {0xf0, 128, 96, 2, 0, 0, 1, 0},
    {0x15f, 16, 56, 3, 0, 0, 1, 0},
    {0x15f, 16, 56, 3, 0, 0, 1, 0},
    {0x15f, 16, 56, 3, 0, 0, 1, 0},
    {0x15f, 16, 56, 3, 0, 0, 1, 0},
    {0xf0, 128, 96, 2, 0, 0, 1, 1},
    {0x15c, 240, 96, 5, 0, 0, 1, 0},
    {0xf9, 72, 48, 4, 0, 0, 1, 0},
    {0xf9, 72, 64, 4, 0, 0, 1, 0},
    {0xf9, 72, 80, 4, 0, 0, 1, 0},
    {0xf9, 72, 96, 4, 0, 0, 1, 0},
    {0xf9, 72, 112, 4, 0, 0, 1, 0},
    {0xf9, 72, 128, 4, 0, 0, 1, 0},
};
/* 0x02291380 */
static u8 sNewFarm = 0;               /* number of the farm just bought; nothing reads it */
/* 0x02290F58 */
static ShopSprite sEquipShopSprites[17] = {
    {0x16f, 56, 192, 0, 0, 0, 1, 0},
    {0x16e, 16, 192, 1, 0, 0, 1, 0},
    {0x261, 128, 96, 2, 0, 0, 1, 0},
    {0x15f, 16, 56, 3, 0, 0, 1, 0},
    {0x15f, 16, 56, 3, 0, 0, 1, 0},
    {0x15f, 16, 56, 3, 0, 0, 1, 0},
    {0x15f, 16, 56, 3, 0, 0, 1, 0},
    {0xf0, 128, 96, 2, 0, 0, 1, 1},
    {0x15c, 240, 96, 5, 0, 0, 1, 0},
    {0x200, 72, 48, 4, 0, 0, 1, 0},
    {0x200, 72, 64, 4, 0, 0, 1, 0},
    {0x200, 72, 80, 4, 0, 0, 1, 0},
    {0x200, 72, 96, 4, 0, 0, 1, 0},
    {0x200, 72, 112, 4, 0, 0, 1, 0},
    {0x200, 72, 128, 4, 0, 0, 1, 0},
    {0x200, 136, 40, 4, 0, 0, 1, 1},
    {0x94, 128, 160, 5, 0, 0, 1, 1},
};
/* 0x02291198 */
static ShopSprite sFarmShopSprites[29] = {
    {0x16f, 56, 192, 0, 0, 0, 1, 0},
    {0x16e, 16, 192, 1, 0, 0, 1, 0},
    {0xf0, 128, 96, 2, 0, 0, 1, 0},
    {0x15f, 16, 56, 3, 0, 0, 1, 0},
    {0x15f, 16, 56, 3, 0, 0, 1, 0},
    {0x15f, 16, 56, 3, 0, 0, 1, 0},
    {0x15f, 16, 56, 3, 0, 0, 1, 0},
    {0x93, 128, 40, 3, 0, 0, 1, 1},
    {0x93, 128, 56, 3, 0, 0, 1, 1},
    {0x93, 128, 72, 3, 0, 0, 1, 1},
    {0x93, 128, 88, 3, 0, 0, 1, 1},
    {0x93, 128, 104, 3, 0, 0, 1, 1},
    {0x93, 128, 120, 3, 0, 0, 1, 1},
    {0x93, 128, 136, 3, 0, 0, 1, 1},
    {0x93, 128, 152, 3, 0, 0, 1, 1},
    {0xfb, 72, 48, 4, 0, 0, 1, 0},
    {0xfb, 72, 64, 4, 0, 0, 1, 0},
    {0xfb, 72, 80, 4, 0, 0, 1, 0},
    {0xfb, 72, 96, 4, 0, 0, 1, 0},
    {0xfb, 72, 112, 4, 0, 0, 1, 0},
    {0xfb, 72, 128, 4, 0, 0, 1, 0},
    {0xf0, 128, 96, 2, 0, 0, 1, 1},
    {0x15c, 240, 96, 5, 0, 0, 1, 0},
    {0xfa, 72, 48, 4, 0, 0, 1, 0},
    {0xfa, 72, 64, 4, 0, 0, 1, 0},
    {0xfa, 72, 80, 4, 0, 0, 1, 0},
    {0xfa, 72, 96, 4, 0, 0, 1, 0},
    {0xfa, 72, 112, 4, 0, 0, 1, 0},
    {0xfa, 72, 128, 4, 0, 0, 1, 0},
};

/* ---- functions ---- */

/* the functions of this file that are used before they are defined */
u32 FarmShop_CountFarms(void);
u32 FarmShop_FindFreeFarm(void);
u8 FarmShop_UpdateFarmList(Shop *shop);
u8 FarmShop_UpdateFarmMenu(Shop *shop);
u8 FarmShop_UpdateBgmList(Shop *shop);
u8 FarmShop_UpdateTerrainList(Shop *shop);
u8 GoodsShop_UpdateList(Shop *shop, s32 mode);
void FarmShop_ShowFarmList(Shop *shop);
void FarmShop_CloseFarmList(Shop *shop);
void FarmShop_ShowFarmInfo(Shop *shop, u8 farmIndex);
void FarmShop_CloseFarmInfo(Shop *shop);
void FarmShop_ShowFarmMenu(Shop *shop);
void FarmShop_CloseFarmMenu(Shop *shop);
void FarmShop_ShowBgmInfo(Shop *shop, u8 farmIndex, u8 board);
void FarmShop_CloseBgmInfo(Shop *shop);
void FarmShop_ShowBgmList(Shop *shop, u8 farmIndex);
void FarmShop_CloseBgmList(Shop *shop);
void FarmShop_ShowTerrainInfo(Shop *shop, u8 farmIndex, s32 terrain);
void FarmShop_CloseTerrainInfo(Shop *shop);
void FarmShop_ShowTerrainList(Shop *shop, u8 farmIndex);
void FarmShop_CloseTerrainList(Shop *shop);
void GoodsShop_ShowGoodsInfo(Shop *shop, u8 goodsId);
void GoodsShop_CloseGoodsInfo(Shop *shop);
void GoodsShop_ShowBuyList(Shop *shop);
void GoodsShop_CloseBuyList(Shop *shop);
void GoodsShop_ShowSellList(Shop *shop);
void GoodsShop_CloseSellList(Shop *shop);
void EquipShop_ShowEquipInfo(Shop *shop, u32 equipId);
void EquipShop_CloseEquipInfo(Shop *shop);
void EquipShop_ShowParty(Shop *shop, u16 equipId);
void EquipShop_RemoveParty(Shop *shop);
void EquipShop_OpenPartyWindow(Shop *shop);
void EquipShop_ClosePartyWindow(Shop *shop);

u8 Shop_UpdateMenu(Shop *shop);
u8 Shop_UpdateItemList(Shop *shop, s32 mode);
s32 ItemShop_RemoveItems(u16 itemId, s32 amount);
u8 ItemShop_CountItems(u16 itemId);
void Shop_ShowMessage(Shop *shop, s32 text);
void Shop_CloseMessage(Shop *shop);
void Shop_ShowMenu(Shop *shop, s32 mode);
void Shop_CloseMenu(Shop *shop);
void Shop_ShowMoney(Shop *shop, s32 kind);
void Shop_CloseMoney(Shop *shop, s32 kind);
void Shop_ShowItemList(Shop *shop, s32 mode);
void Shop_CloseItemList(Shop *shop);
void ItemShop_ShowItemInfo(Shop *shop, u16 itemId);
void ItemShop_CloseItemInfo(Shop *shop);
void ItemShop_LightRangeDots(u8 fixedRange, u8 *inRange, u16 paletteRow);
void ItemShop_ShowOwnedCount(Shop *shop, u32 itemId);
void ItemShop_CloseOwnedCount(Shop *shop);

/* 0x02283DE0 sets up the graphics of the farm shop: backgrounds, fonts, sprites. */
void FarmShop_Init(Shop *shop)
{
    Screen_SetMode(13);
    reg_GX_POWCNT = reg_GX_POWCNT & ~POWCNT_MAIN_ON_TOP;
    Background_SetPrioritiesMain(0, 1, 2, 3);
    Background_SetPrioritiesSub(0, 1, 2, 3);
    Background_SetScrollMain(0, 0, 0);
    Background_SetScrollMain(1, 0, 0);
    Background_SetScrollMain(2, 0, 0);
    Background_SetScrollMain(3, 0, 0);
    Background_SetScrollSub(0, 0, 0);
    Background_SetScrollSub(1, 0, 0);
    Background_SetScrollSub(2, 0, 0);
    Background_SetScrollSub(3, 0, 0);
    Background_LoadMain(shop->mainBackground, GRAPHIC_BACKGROUND, 3, 13);
    Background_LoadSub(shop->subBackground, GRAPHIC_BACKGROUND, 3, 14);
    shop->subPaletteCycle = PaletteCycle_StartSub(234, 6, 6, 1, PALETTE_ENDLESS);
    shop->mainPaletteCycle = PaletteCycle_StartMain(218, 6, 6, 1, PALETTE_ENDLESS);
    shop->subFont = Font_LoadSub(SHOP_FONT, -1, 15);
    shop->mainFont = Font_LoadMain(SHOP_FONT, -1, 15);
    Window_SetLayersSub(0, 1);
    Window_SetLayersMain(0, 1);
    MenuSprites_Create(sFarmShopSprites, 29);
    shop->state = STATE_OPEN;
    shop->openWindows = 0;
    shop->menuRow = 0;
}

/* 0x02283F84 frees everything that FarmShop_Init loaded and ends the task. */
void FarmShop_Exit(Shop *shop)
{
    MenuSprites_Delete();
    Sprite_DeleteAllMain();
    Sprite_DeleteAllSub();
    Font_ReleaseSlotMain(shop->mainFont);
    Font_ReleaseSlotSub(shop->subFont);
    PaletteCycle_StopMain(shop->mainPaletteCycle);
    PaletteCycle_StopSub(shop->subPaletteCycle);
    Background_Free(shop->subBackground);
    Background_Free(shop->mainBackground);
    Task_End(Task_GetCurrent());
}

/* 0x02283FD4 one frame of the farm shop: buy a farm island, or give one of them a BGM board, a terrain board, more members or
 * more memory. Returns 1 when the player has left. */
s32 FarmShop_Main(Shop *shop)
{
    u16 unusedNumbers[6] = {0x6b, 0x1a, 0x69, 0x68, 0x6a, 0xffff};     /* read by nothing; what they are is not known */
    s32 state;
    u32 result;
    s32 size;
    u16 newFarm;
    u32 price;
    u32 freeFarm;
    u16 *question;
    u16 *yes;
    u16 *no;
    u16 i;

    state = shop->state;

    if (state == STATE_OPEN) {
        MenuSprites_Show(SPRITE_OK_BUTTON, 1);
        MenuSprites_Show(SPRITE_BACK_BUTTON, 1);
        Shop_ShowMessage(shop, TEXT_WHAT_TO_DO);
        Shop_ShowMoney(shop, SHOP_KIND_FARM);
        Shop_ShowMenu(shop, MENU_BUY_MODIFY);
        shop->listStarted = 0;
        shop->state = STATE_FADE_IN;
        shop->openTimer = 30;
    } else if (state == STATE_FADE_IN) {
        Screen_FadeInMain(0, 0, 2);
        Screen_FadeInSub(0, 0, 2);
        shop->state = STATE_MENU;
    } else if (state == STATE_MENU) {
        if (shop->openTimer != 0) {
            shop->openTimer--;
        }
        if (shop->openTimer == 0) {
            result = Shop_UpdateMenu(shop);
            if (result == MENU_ROW_BUY) {
                Shop_CloseMessage(shop);
                Shop_CloseMenu(shop);
                MenuSprites_Show(SPRITE_CURSOR_LEFT, 0);
                MenuSprites_Show(SPRITE_CURSOR_RIGHT, 0);
                shop->listStarted = 0;
                shop->state = FARM_STATE_ASK_BUY_FARM;
                freeFarm = FarmShop_FindFreeFarm();
                if (FarmShop_CountFarms() >= MAX_FARMS) {
                    shop->state = FARM_STATE_ALL_FARMS_OWNED;
                } else if (gSaveData.money < sFarmPrices[freeFarm]) {
                    shop->state = FARM_STATE_FARM_TOO_DEAR;
                }
            } else if (result == MENU_ROW_MODIFY) {
                if (FarmShop_CountFarms() == 0) {
                    shop->state = FARM_STATE_NO_FARM;
                } else {
                    Shop_CloseMenu(shop);
                    MenuSprites_Show(SPRITE_CURSOR_LEFT, 0);
                    MenuSprites_Show(SPRITE_CURSOR_RIGHT, 0);
                    shop->listStarted = 0;
                    shop->farm = 0;
                    shop->state = FARM_STATE_OPEN_FARM_LIST;
                }
            } else if (result == MENU_ROW_QUIT) {
                shop->listStarted = 0;
                shop->state = STATE_FADE_OUT;
            }
        }
    } else if (state == STATE_FADE_OUT) {
        Screen_FadeOutMain(0, 0, 4);
        Screen_FadeOutSub(0, 0, 4);
        shop->closeTimer = 32;
        shop->state = STATE_CLOSE;
    } else if (state == STATE_CLOSE) {
        if (--shop->closeTimer == 0) {
            Shop_CloseMoney(shop, SHOP_KIND_FARM);
            Shop_CloseMenu(shop);
            Shop_CloseMessage(shop);
            return 1;
        }
    } else if (state == FARM_STATE_OPEN_FARM_LIST) {
        FarmShop_ShowFarmList(shop);
        FarmShop_ShowFarmInfo(shop, shop->farm);
        shop->state = FARM_STATE_FARM_LIST;
    } else if (state == FARM_STATE_FARM_LIST) {
        result = FarmShop_UpdateFarmList(shop);
        if (result < MAX_FARMS) {
            FarmShop_CloseFarmList(shop);
            shop->state = FARM_STATE_OPEN_FARM_MENU;
        } else if (result == LIST_BACK) {
            FarmShop_CloseFarmInfo(shop);
            shop->state = FARM_STATE_CLOSE_FARM_LIST;
        }
    } else if (state == FARM_STATE_CLOSE_FARM_LIST) {
        FarmShop_CloseFarmList(shop);
        shop->state = FARM_STATE_BACK_TO_MENU;
    } else if (state == FARM_STATE_BACK_TO_MENU) {
        Shop_ShowMenu(shop, MENU_BUY_MODIFY);
        Shop_ShowMessage(shop, TEXT_WHAT_TO_DO);
        shop->state = STATE_MENU;
    } else if (state == FARM_STATE_OPEN_FARM_MENU) {
        FarmShop_ShowFarmMenu(shop);
        FarmShop_ShowFarmInfo(shop, shop->farm);
        shop->state = FARM_STATE_FARM_MENU;
    } else if (state == FARM_STATE_FARM_MENU) {
        result = FarmShop_UpdateFarmMenu(shop);
        if (result == FARM_MENU_BGM) {
            FarmShop_CloseFarmInfo(shop);
            FarmShop_CloseFarmMenu(shop);
            shop->scrollRow = 0;
            shop->cursorRow = 0;
            shop->state = FARM_STATE_OPEN_BGM_LIST;
        } else if (result == FARM_MENU_TERRAIN) {
            FarmShop_CloseFarmInfo(shop);
            FarmShop_CloseFarmMenu(shop);
            shop->scrollRow = 0;
            shop->cursorRow = 0;
            shop->state = FARM_STATE_OPEN_TERRAIN_LIST;
        } else if (result == FARM_MENU_DPU) {
            SaveFarm *farm = &gSaveData.farms[shop->farm];

            if (Farm_GetMaxMembers(farm) < MAX_DPU && Farm_CanExpand(farm, EXPAND_DPU) != 0) {
                shop->state = FARM_STATE_ASK_DPU;
            } else {
                shop->state = FARM_STATE_DPU_IMPOSSIBLE;
            }
        } else if (result == FARM_MENU_MEMORY) {
            SaveFarm *farm = &gSaveData.farms[shop->farm];

            if (Farm_GetMaxSpace(farm) < MAX_MEMORY && Farm_CanExpand(farm, EXPAND_MEMORY) != 0) {
                shop->state = FARM_STATE_ASK_MEMORY;
            } else {
                shop->state = FARM_STATE_MEMORY_IMPOSSIBLE;
            }
        } else if (result == LIST_BACK) {
            FarmShop_CloseFarmMenu(shop);
            shop->state = FARM_STATE_OPEN_FARM_LIST;
        }
    } else if (state == FARM_STATE_ASK_BUY_FARM) {
        shop->state = FARM_STATE_ANSWER_BUY_FARM;
        freeFarm = FarmShop_FindFreeFarm();
        if (freeFarm != NO_FREE_FARM) {
            TextInsert_SetNumberWithFlags(0, sFarmPrices[freeFarm], 6, NUMBER_MONEY);
            question = Text_Get(&gShopTexts, TEXT_ASK_BUY_FARM);
            yes = Text_Get(&gShopTexts, TEXT_BUY_YES);
            no = Text_Get(&gShopTexts, TEXT_BUY_NO);
            ChoiceBox_Open(DIALOG_QUESTION, question, yes, no, 11, 12, 15);
        } else {
            shop->state = FARM_STATE_ALL_FARMS_OWNED;
        }
    } else if (state == FARM_STATE_ANSWER_BUY_FARM) {
        result = ChoiceBox_GetAnswer();
        if (result != ANSWER_WAITING) {
            Dialog_Close();
            if (result == ANSWER_YES) {
                shop->state = FARM_STATE_FARM_BOUGHT;
                freeFarm = FarmShop_FindFreeFarm();
                Farm_Create();
                sNewFarm = freeFarm;
                gSaveData.money -= sFarmPrices[freeFarm];
                Shop_ShowMoney(shop, SHOP_KIND_FARM);
            } else {
                Shop_ShowMessage(shop, TEXT_WHAT_TO_DO);
                Shop_ShowMenu(shop, MENU_BUY_MODIFY);
                shop->state = STATE_MENU;
                Shop_ShowMoney(shop, SHOP_KIND_FARM);
            }
        }
    } else if (state == FARM_STATE_FARM_BOUGHT) {
        question = Text_Get(&gShopTexts, TEXT_FARM_BOUGHT);
        ChoiceBox_Open(DIALOG_NOTICE, question, 0, 0, 11, 12, 15);
        shop->state = FARM_STATE_FARM_BOUGHT_WAIT;
    } else if (state == FARM_STATE_FARM_BOUGHT_WAIT) {
        if (ChoiceBox_GetAnswer() != ANSWER_WAITING) {
            Dialog_Close();
            shop->state = FARM_STATE_OPEN_NAME_ENTRY;
        }
    } else if (state == FARM_STATE_ALL_FARMS_OWNED) {
        question = Text_Get(&gShopTexts, TEXT_ALL_FARMS_OWNED);
        ChoiceBox_Open(DIALOG_NOTICE, question, 0, 0, 11, 12, 15);
        shop->state = FARM_STATE_ALL_FARMS_OWNED_WAIT;
        Sound_PlayEffect(SOUND_ERROR);
    } else if (state == FARM_STATE_ALL_FARMS_OWNED_WAIT) {
        if (ChoiceBox_GetAnswer() != ANSWER_WAITING) {
            Dialog_Close();
            MenuSprites_Show(SPRITE_CURSOR_LEFT, 1);
            MenuSprites_Show(SPRITE_CURSOR_RIGHT, 1);
            Shop_ShowMenu(shop, MENU_BUY_MODIFY);
            shop->state = STATE_MENU;
        }
    } else if (state == FARM_STATE_FARM_TOO_DEAR) {
        freeFarm = FarmShop_FindFreeFarm();
        if (freeFarm != NO_FREE_FARM) {
            TextInsert_SetNumberWithFlags(0, sFarmPrices[freeFarm], 6, NUMBER_MONEY);
        }
        question = Text_Get(&gShopTexts, TEXT_FARM_TOO_DEAR);
        ChoiceBox_Open(DIALOG_NOTICE, question, 0, 0, 11, 12, 15);
        shop->state = FARM_STATE_FARM_TOO_DEAR_WAIT;
        Sound_PlayEffect(SOUND_ERROR);
    } else if (state == FARM_STATE_FARM_TOO_DEAR_WAIT) {
        if (ChoiceBox_GetAnswer() != ANSWER_WAITING) {
            Dialog_Close();
            Shop_ShowMenu(shop, MENU_BUY_MODIFY);
            shop->state = STATE_MENU;
        }
    } else if (state == FARM_STATE_NO_FARM) {
        question = Text_Get(&gShopTexts, TEXT_NO_FARM);
        ChoiceBox_Open(DIALOG_NOTICE, question, 0, 0, 11, 12, 15);
        shop->state = FARM_STATE_NO_FARM_WAIT;
        Sound_PlayEffect(SOUND_ERROR);
    } else if (state == FARM_STATE_NO_FARM_WAIT) {
        if (ChoiceBox_GetAnswer() != ANSWER_WAITING) {
            Dialog_Close();
            MenuSprites_Show(SPRITE_CURSOR_LEFT, 1);
            MenuSprites_Show(SPRITE_CURSOR_RIGHT, 1);
            Shop_ShowMenu(shop, MENU_BUY_MODIFY);
            shop->state = STATE_MENU;
        }
    } else if (state == FARM_STATE_ASK_DPU) {
        size = Farm_GetMaxMembers(&gSaveData.farms[shop->farm]);
        if (size < MIN_DPU || size > MAX_DPU) {
            size = MIN_DPU;
        }
        if (gSaveData.money > sDpuPrices[size - MIN_DPU]) {
            /* mistake of the original: freeFarm is not set here; the question shows no number */
            TextInsert_SetNumberWithFlags(0, sFarmPrices[freeFarm], 6, NUMBER_MONEY);
            question = Text_Get(&gShopTexts, TEXT_ASK_EXPAND_DPU);
            yes = Text_Get(&gShopTexts, TEXT_EXPAND_YES);
            no = Text_Get(&gShopTexts, TEXT_EXPAND_NO);
            ChoiceBox_Open(DIALOG_QUESTION, question, yes, no, 11, 12, 15);
            shop->state = FARM_STATE_ANSWER_DPU;
        } else {
            shop->state = FARM_STATE_DPU_TOO_DEAR;
        }
    } else if (state == FARM_STATE_ANSWER_DPU) {
        result = ChoiceBox_GetAnswer();
        if (result != ANSWER_WAITING) {
            Dialog_Close();
            if (result == ANSWER_YES) {
                SaveFarm *farm;

                shop->state = FARM_STATE_DPU_EXPANDED;
                farm = &gSaveData.farms[shop->farm];
                size = Farm_GetMaxMembers(farm);
                if (size < MIN_DPU || size > MAX_DPU) {
                    size = MIN_DPU;
                }
                Money_Add(-sDpuPrices[size - MIN_DPU]);
                Farm_Expand(farm, EXPAND_DPU);
                Shop_ShowMoney(shop, SHOP_KIND_FARM);
            } else {
                shop->state = FARM_STATE_OPEN_FARM_MENU;
            }
        }
    } else if (state == FARM_STATE_DPU_EXPANDED) {
        question = Text_Get(&gShopTexts, TEXT_DPU_EXPANDED);
        ChoiceBox_Open(DIALOG_NOTICE, question, 0, 0, 11, 12, 15);
        shop->state = FARM_STATE_DPU_EXPANDED_WAIT;
    } else if (state == FARM_STATE_DPU_EXPANDED_WAIT) {
        if (ChoiceBox_GetAnswer() != ANSWER_WAITING) {
            Dialog_Close();
            shop->state = FARM_STATE_OPEN_FARM_MENU;
        }
    } else if (state == FARM_STATE_DPU_TOO_DEAR) {
        question = Text_Get(&gShopTexts, TEXT_NOT_ENOUGH_MONEY);
        ChoiceBox_Open(DIALOG_NOTICE, question, 0, 0, 11, 12, 15);
        Sound_PlayEffect(SOUND_ERROR);
        shop->state = FARM_STATE_DPU_TOO_DEAR_WAIT;
    } else if (state == FARM_STATE_DPU_TOO_DEAR_WAIT) {
        if (ChoiceBox_GetAnswer() != ANSWER_WAITING) {
            Dialog_Close();
            shop->state = FARM_STATE_OPEN_FARM_MENU;
        }
    } else if (state == FARM_STATE_DPU_IMPOSSIBLE) {
        question = Text_Get(&gShopTexts, TEXT_DPU_UNEXPANDABLE);
        ChoiceBox_Open(DIALOG_NOTICE, question, 0, 0, 11, 12, 15);
        shop->state = FARM_STATE_DPU_IMPOSSIBLE_WAIT;
        Sound_PlayEffect(SOUND_ERROR);
    } else if (state == FARM_STATE_DPU_IMPOSSIBLE_WAIT) {
        if (ChoiceBox_GetAnswer() != ANSWER_WAITING) {
            Dialog_Close();
            shop->state = FARM_STATE_OPEN_FARM_MENU;
        }
    } else if (state == FARM_STATE_ASK_MEMORY) {
        SaveFarm *farm = &gSaveData.farms[shop->farm];

        if (Farm_CanExpand(farm, EXPAND_MEMORY) == 1) {
            price = 0;
            size = Farm_GetMaxSpace(farm);
            if (size == 8) {
                price = sMemoryPrices[0];
            } else if (size == 16) {
                price = sMemoryPrices[1];
            } else if (size == 24) {
                price = sMemoryPrices[2];
            }
            if (gSaveData.money > price) {
                /* the same mistake as in FARM_STATE_ASK_DPU */
                TextInsert_SetNumberWithFlags(0, sFarmPrices[freeFarm], 6, NUMBER_MONEY);
                question = Text_Get(&gShopTexts, TEXT_ASK_EXPAND_MEMORY);
                yes = Text_Get(&gShopTexts, TEXT_EXPAND_YES);
                no = Text_Get(&gShopTexts, TEXT_EXPAND_NO);
                ChoiceBox_Open(DIALOG_QUESTION, question, yes, no, 11, 12, 15);
                shop->state = FARM_STATE_ANSWER_MEMORY;
            } else {
                shop->state = FARM_STATE_MEMORY_TOO_DEAR;
            }
        }
    } else if (state == FARM_STATE_ANSWER_MEMORY) {
        result = ChoiceBox_GetAnswer();
        if (result != ANSWER_WAITING) {
            Dialog_Close();
            if (result == ANSWER_YES) {
                SaveFarm *farm;

                farm = &gSaveData.farms[shop->farm];
                size = Farm_GetMaxSpace(farm);
                if (size == 8) {
                    Money_Add(-sMemoryPrices[0]);
                } else if (size == 16) {
                    Money_Add(-sMemoryPrices[1]);
                } else if (size == 24) {
                    Money_Add(-sMemoryPrices[2]);
                }
                shop->state = FARM_STATE_MEMORY_EXPANDED;
                Farm_Expand(farm, EXPAND_MEMORY);
                Shop_ShowMoney(shop, SHOP_KIND_FARM);
            } else {
                shop->state = FARM_STATE_OPEN_FARM_MENU;
            }
        }
    } else if (state == FARM_STATE_MEMORY_EXPANDED) {
        question = Text_Get(&gShopTexts, TEXT_MEMORY_EXPANDED);
        ChoiceBox_Open(DIALOG_NOTICE, question, 0, 0, 11, 12, 15);
        shop->state = FARM_STATE_MEMORY_EXPANDED_WAIT;
    } else if (state == FARM_STATE_MEMORY_EXPANDED_WAIT) {
        if (ChoiceBox_GetAnswer() != ANSWER_WAITING) {
            Dialog_Close();
            shop->state = FARM_STATE_OPEN_FARM_MENU;
        }
    } else if (state == FARM_STATE_MEMORY_TOO_DEAR) {
        question = Text_Get(&gShopTexts, TEXT_NOT_ENOUGH_MONEY);
        ChoiceBox_Open(DIALOG_NOTICE, question, 0, 0, 11, 12, 15);
        shop->state = FARM_STATE_MEMORY_TOO_DEAR_WAIT;
        Sound_PlayEffect(SOUND_ERROR);
    } else if (state == FARM_STATE_MEMORY_TOO_DEAR_WAIT) {
        if (ChoiceBox_GetAnswer() != ANSWER_WAITING) {
            Dialog_Close();
            shop->state = FARM_STATE_OPEN_FARM_MENU;
        }
    } else if (state == FARM_STATE_MEMORY_IMPOSSIBLE) {
        question = Text_Get(&gShopTexts, TEXT_MEMORY_UNEXPANDABLE);
        ChoiceBox_Open(DIALOG_NOTICE, question, 0, 0, 11, 12, 15);
        Sound_PlayEffect(SOUND_ERROR);
        shop->state = FARM_STATE_MEMORY_IMPOSSIBLE_WAIT;
    } else if (state == FARM_STATE_MEMORY_IMPOSSIBLE_WAIT) {
        if (ChoiceBox_GetAnswer() != ANSWER_WAITING) {
            Dialog_Close();
            shop->state = FARM_STATE_OPEN_FARM_MENU;
        }
    } else if (state == FARM_STATE_OPEN_BGM_LIST) {
        FarmShop_ShowBgmList(shop, shop->farm);
        FarmShop_ShowBgmInfo(shop, shop->farm, sBgmBoards[shop->cursorRow + shop->scrollRow]);
        shop->state = FARM_STATE_BGM_LIST;
    } else if (state == FARM_STATE_BGM_LIST) {
        result = FarmShop_UpdateBgmList(shop);
        if (result < BGM_BOARD_COUNT) {
            if (gSaveData.money >= sBgmPrices[sBgmBoards[result]]) {
                shop->state = FARM_STATE_ASK_BGM;
            } else {
                shop->state = FARM_STATE_BGM_TOO_DEAR;
            }
        } else if (result == LIST_MOVED) {
            FarmShop_ShowBgmList(shop, shop->farm);
            FarmShop_ShowBgmInfo(shop, shop->farm, sBgmBoards[shop->cursorRow + shop->scrollRow]);
        } else if (result == LIST_BACK) {
            FarmShop_CloseBgmList(shop);
            FarmShop_CloseBgmInfo(shop);
            shop->state = FARM_STATE_OPEN_FARM_MENU;
        }
    } else if (state == FARM_STATE_ASK_BGM) {
        TextInsert_SetText(0, Farm_GetBoardName(BOARD_NAME_BGM + sBgmBoards[shop->cursorRow + shop->scrollRow]));
        question = Text_Get(&gShopTexts, TEXT_ASK_BUY_BGM);
        yes = Text_Get(&gShopTexts, TEXT_BUY_YES);
        no = Text_Get(&gShopTexts, TEXT_BUY_NO);
        ChoiceBox_Open(DIALOG_QUESTION, question, yes, no, 11, 12, 15);
        shop->state = FARM_STATE_ANSWER_BGM;
    } else if (state == FARM_STATE_ANSWER_BGM) {
        result = ChoiceBox_GetAnswer();
        if (result != ANSWER_WAITING) {
            Dialog_Close();
            if (result != ANSWER_YES) {
                shop->state = FARM_STATE_OPEN_BGM_LIST;
            } else {
                shop->state = FARM_STATE_BGM_BOUGHT;
                gSaveData.money -= sBgmPrices[sBgmBoards[shop->cursorRow + shop->scrollRow]];
                Farm_AddBgmBoard(&gSaveData.farms[shop->farm], sBgmBoards[shop->cursorRow + shop->scrollRow]);
                Shop_ShowMoney(shop, SHOP_KIND_FARM);
            }
        }
    } else if (state == FARM_STATE_BGM_BOUGHT) {
        TextInsert_SetText(0, Farm_GetBoardName(shop->cursorRow + (BOARD_NAME_BGM + 1) + shop->scrollRow));
        question = Text_Get(&gShopTexts, TEXT_BOUGHT);
        ChoiceBox_Open(DIALOG_NOTICE, question, 0, 0, 11, 12, 15);
        shop->state = FARM_STATE_BGM_BOUGHT_WAIT;
    } else if (state == FARM_STATE_BGM_BOUGHT_WAIT) {
        if (ChoiceBox_GetAnswer() != ANSWER_WAITING) {
            Dialog_Close();
            shop->state = FARM_STATE_OPEN_BGM_LIST;
        }
    } else if (state == FARM_STATE_BGM_TOO_DEAR) {
        question = Text_Get(&gShopTexts, TEXT_NOT_ENOUGH_MONEY);
        ChoiceBox_Open(DIALOG_NOTICE, question, 0, 0, 11, 12, 15);
        Sound_PlayEffect(SOUND_ERROR);
        shop->state = FARM_STATE_BGM_TOO_DEAR_WAIT;
    } else if (state == FARM_STATE_BGM_TOO_DEAR_WAIT) {
        if (ChoiceBox_GetAnswer() != ANSWER_WAITING) {
            Dialog_Close();
            shop->state = FARM_STATE_OPEN_BGM_LIST;
        }
    } else if (state == FARM_STATE_OPEN_TERRAIN_LIST) {
        FarmShop_ShowTerrainList(shop, shop->farm);
        FarmShop_ShowTerrainInfo(shop, shop->farm, (u8)sTerrainBoards[shop->cursorRow + shop->scrollRow]);
        shop->state = FARM_STATE_TERRAIN_LIST;
    } else if (state == FARM_STATE_TERRAIN_LIST) {
        result = FarmShop_UpdateTerrainList(shop);
        if (result < TERRAIN_COUNT) {
            if (gSaveData.money >= sTerrainPrices[sTerrainBoards[result]]) {
                shop->state = FARM_STATE_ASK_TERRAIN;
            } else {
                shop->state = FARM_STATE_TERRAIN_TOO_DEAR;
            }
        } else if (result == LIST_MOVED) {
            FarmShop_ShowTerrainList(shop, shop->farm);
            FarmShop_ShowTerrainInfo(shop, shop->farm, (u8)sTerrainBoards[shop->cursorRow + shop->scrollRow]);
        } else if (result == LIST_BACK) {
            FarmShop_CloseTerrainList(shop);
            FarmShop_CloseTerrainInfo(shop);
            shop->state = FARM_STATE_OPEN_FARM_MENU;
        }
    } else if (state == FARM_STATE_ASK_TERRAIN) {
        TextInsert_SetText(0, Farm_GetBoardName(sTerrainBoards[shop->cursorRow + shop->scrollRow]));
        question = Text_Get(&gShopTexts, TEXT_ASK_BUY_TERRAIN);
        yes = Text_Get(&gShopTexts, TEXT_BUY_YES);
        no = Text_Get(&gShopTexts, TEXT_BUY_NO);
        ChoiceBox_Open(DIALOG_QUESTION, question, yes, no, 11, 12, 15);
        shop->state = FARM_STATE_ANSWER_TERRAIN;
    } else if (state == FARM_STATE_ANSWER_TERRAIN) {
        result = ChoiceBox_GetAnswer();
        if (result != ANSWER_WAITING) {
            Dialog_Close();
            if (result != ANSWER_YES) {
                shop->state = FARM_STATE_OPEN_TERRAIN_LIST;
            } else {
                shop->state = FARM_STATE_TERRAIN_BOUGHT;
                gSaveData.money -= sTerrainPrices[sTerrainBoards[shop->cursorRow + shop->scrollRow]];
                Farm_AddTerrainBoard(&gSaveData.farms[shop->farm], sTerrainBoards[shop->cursorRow + shop->scrollRow]);
                Shop_ShowMoney(shop, SHOP_KIND_FARM);
            }
        }
    } else if (state == FARM_STATE_TERRAIN_BOUGHT) {
        TextInsert_SetText(0, Farm_GetBoardName(sTerrainBoards[shop->cursorRow + shop->scrollRow]));
        question = Text_Get(&gShopTexts, TEXT_BOUGHT);
        ChoiceBox_Open(DIALOG_NOTICE, question, 0, 0, 11, 12, 15);
        shop->state = FARM_STATE_TERRAIN_BOUGHT_WAIT;
    } else if (state == FARM_STATE_TERRAIN_BOUGHT_WAIT) {
        if (ChoiceBox_GetAnswer() != ANSWER_WAITING) {
            Dialog_Close();
            shop->state = FARM_STATE_OPEN_TERRAIN_LIST;
        }
    } else if (state == FARM_STATE_TERRAIN_TOO_DEAR) {
        question = Text_Get(&gShopTexts, TEXT_NOT_ENOUGH_MONEY);
        ChoiceBox_Open(DIALOG_NOTICE, question, 0, 0, 11, 12, 15);
        shop->state = FARM_STATE_TERRAIN_TOO_DEAR_WAIT;
        Sound_PlayEffect(SOUND_ERROR);
    } else if (state == FARM_STATE_TERRAIN_TOO_DEAR_WAIT) {
        if (ChoiceBox_GetAnswer() != ANSWER_WAITING) {
            Dialog_Close();
            shop->state = FARM_STATE_OPEN_TERRAIN_LIST;
        }
    } else if (state == FARM_STATE_OPEN_NAME_ENTRY) {
        MenuSprites_Show(SPRITE_OK_BUTTON, 0);
        MenuSprites_Show(SPRITE_BACK_BUTTON, 0);
        Shop_CloseMoney(shop, SHOP_KIND_FARM);
        Shop_CloseMessage(shop);
        for (i = 0; i < 16; i++) {
            sNewFarmName[i] = LETTER_END;
        }
        NameEntry_SetUp(3, 1, 8, sNewFarmName);
        NameEntry_UseMainScreen();
        NameEntry_SetPalettes(10, 10);
        NameEntry_Start();
        shop->state = FARM_STATE_NAME_ENTRY;
    } else if (state == FARM_STATE_NAME_ENTRY) {
        if (NameEntry_IsDone() == 1) {
            shop->state = FARM_STATE_SET_NAME;
        }
    } else if (state == FARM_STATE_SET_NAME) {
        newFarm = (u8)(FarmShop_CountFarms() - 1);
        Farm_SetName(&gSaveData.farms[newFarm], sNewFarmName);
        Shop_ShowMessage(shop, TEXT_WHAT_TO_DO);
        Shop_ShowMoney(shop, SHOP_KIND_FARM);
        MenuSprites_Show(SPRITE_CURSOR_LEFT, 1);
        MenuSprites_Show(SPRITE_CURSOR_RIGHT, 1);
        Shop_ShowMenu(shop, MENU_BUY_MODIFY);
        shop->state = STATE_MENU;
    }

    MenuSprites_Update();
    return 0;
}

/* 0x022855B4 number of farm islands the player has. */
u32 FarmShop_CountFarms(void)
{
    u8 count = 0;
    u8 i;

    for (i = 0; i < MAX_FARMS; i++) {
        if (gSaveData.farms[i].id != 0) {
            count++;
        }
    }
    return count;
}

/* 0x022855F4 the first place without a farm, NO_FREE_FARM when all are taken. */
u32 FarmShop_FindFreeFarm(void)
{
    u8 i;

    for (i = 0; i < MAX_FARMS; i++) {
        if (gSaveData.farms[i].id == 0) {
            return i;
        }
    }
    return NO_FREE_FARM;
}

/* 0x02285630 takes over the open shop's list of farm goods and sets up the graphics. */
void GoodsShop_Init(Shop *shop)
{
    u8 i;
    u16 *stock;

    if (shop->shopNumber < GOODS_SHOP_FIRST || shop->shopNumber >= EQUIP_SHOP_FIRST) {
        OS_Terminate();
    }
    stock = sGoodsStocks[shop->shopNumber - GOODS_SHOP_FIRST];
    memset(sOpenGoodsStock, 0xff, sizeof(sOpenGoodsStock));     /* STOCK_END everywhere */
    for (i = 0;; i++) {
        u16 goodsId = stock[i];

        if (goodsId == STOCK_END) {
            break;
        }
        sOpenGoodsStock[i] = goodsId;
    }
    Screen_SetMode(13);
    reg_GX_POWCNT = reg_GX_POWCNT & ~POWCNT_MAIN_ON_TOP;
    Background_SetPrioritiesMain(0, 1, 2, 3);
    Background_SetPrioritiesSub(0, 1, 2, 3);
    Background_SetScrollMain(0, 0, 0);
    Background_SetScrollMain(1, 0, 0);
    Background_SetScrollMain(2, 0, 0);
    Background_SetScrollMain(3, 0, 0);
    Background_SetScrollSub(0, 0, 0);
    Background_SetScrollSub(1, 0, 0);
    Background_SetScrollSub(2, 0, 0);
    Background_SetScrollSub(3, 0, 0);
    Background_LoadMain(shop->mainBackground, GRAPHIC_BACKGROUND, 3, 13);
    Background_LoadSub(shop->subBackground, GRAPHIC_BACKGROUND, 3, 14);
    shop->subPaletteCycle = PaletteCycle_StartSub(234, 6, 6, 1, PALETTE_ENDLESS);
    shop->mainPaletteCycle = PaletteCycle_StartMain(218, 6, 6, 1, PALETTE_ENDLESS);
    shop->subFont = Font_LoadSub(SHOP_FONT, -1, 15);
    shop->mainFont = Font_LoadMain(SHOP_FONT, -1, 15);
    Window_SetLayersSub(0, 1);
    Window_SetLayersMain(0, 1);
    MenuSprites_Create(sGoodsShopSprites, 15);
    shop->state = STATE_OPEN;
    shop->openWindows = 0;
    shop->menuRow = 0;
}

/* 0x02285838 frees everything that GoodsShop_Init loaded and ends the task. */
void GoodsShop_Exit(Shop *shop)
{
    MenuSprites_Delete();
    Sprite_DeleteAllMain();
    Sprite_DeleteAllSub();
    Font_ReleaseSlotMain(shop->mainFont);
    Font_ReleaseSlotSub(shop->subFont);
    PaletteCycle_StopMain(shop->mainPaletteCycle);
    PaletteCycle_StopSub(shop->subPaletteCycle);
    Background_Free(shop->subBackground);
    Background_Free(shop->mainBackground);
    Task_End(Task_GetCurrent());
}

/* 0x02285888 one frame of the goods shop: buy and sell farm goods. Returns 1 when the player has left. */
s32 GoodsShop_Main(Shop *shop)
{
    s32 state;
    s32 result;
    s32 answer;
    s32 count;
    s32 i;
    u16 *question;
    u16 *yes;
    u16 *no;
    GoodsPrice listPrice;
    GoodsPrice askBuyPrice;
    GoodsPrice buyPrice;
    GoodsPrice askSellPrice;
    GoodsPrice sellPrice;

    state = shop->state;

    if (state == STATE_OPEN) {
        MenuSprites_Show(SPRITE_OK_BUTTON, 1);
        MenuSprites_Show(SPRITE_BACK_BUTTON, 1);
        Shop_ShowMessage(shop, TEXT_WHAT_TO_DO);
        Shop_ShowMoney(shop, SHOP_KIND_GOODS);
        Shop_ShowMenu(shop, MENU_BUY_SELL);
        shop->listStarted = 0;
        shop->state = STATE_FADE_IN;
        shop->openTimer = 30;
    } else if (state == STATE_FADE_IN) {
        Screen_FadeInMain(0, 0, 2);
        Screen_FadeInSub(0, 0, 2);
        shop->state = STATE_MENU;
    } else if (state == STATE_MENU) {
        if (shop->openTimer != 0) {
            shop->openTimer--;
        }
        if (shop->openTimer == 0) {
            result = Shop_UpdateMenu(shop);
            if (result == MENU_ROW_BUY) {
                count = 0;
                for (i = 0; i < MAX_GOODS; i++) {
                    if (gSaveData.farmGoods[i].id != 0) {
                        count++;
                    }
                }
                if (count == MAX_GOODS) {
                    shop->state = TRADE_STATE_NO_ROOM;
                } else {
                    Shop_CloseMenu(shop);
                    MenuSprites_Show(SPRITE_CURSOR_LEFT, 0);
                    MenuSprites_Show(SPRITE_CURSOR_RIGHT, 0);
                    shop->listStarted = 0;
                    shop->state = TRADE_STATE_OPEN_BUY_LIST;
                    shop->scrollRow = 0;
                }
            } else if (result == MENU_ROW_SELL) {
                count = 0;
                for (i = 0; i < MAX_GOODS; i++) {
                    if (gSaveData.farmGoods[i].id != 0) {
                        count++;
                    }
                }
                if (count == 0) {
                    shop->state = TRADE_STATE_NOTHING_TO_SELL;
                } else {
                    Shop_CloseMenu(shop);
                    MenuSprites_Show(SPRITE_CURSOR_LEFT, 0);
                    MenuSprites_Show(SPRITE_CURSOR_RIGHT, 0);
                    shop->listStarted = 0;
                    shop->state = TRADE_STATE_OPEN_SELL_LIST;
                    shop->scrollRow = 0;
                }
            } else if (result == MENU_ROW_QUIT) {
                shop->listStarted = 0;
                shop->state = STATE_FADE_OUT;
            }
        }
    } else if (state == STATE_FADE_OUT) {
        Screen_FadeOutMain(0, 0, 4);
        Screen_FadeOutSub(0, 0, 4);
        shop->closeTimer = 32;
        shop->state = STATE_CLOSE;
    } else if (state == STATE_CLOSE) {
        if (--shop->closeTimer == 0) {
            Shop_CloseMoney(shop, SHOP_KIND_GOODS);
            Shop_CloseMenu(shop);
            Shop_CloseMessage(shop);
            return 1;
        }
    } else if (state == TRADE_STATE_OPEN_BUY_LIST) {
        shop->scrollRow = 0;
        shop->cursorRow = 0;
        Shop_ShowMessage(shop, TEXT_SELECT_GOODS_TO_BUY);
        GoodsShop_ShowGoodsInfo(shop, sOpenGoodsStock[shop->cursorRow + shop->scrollRow]);
        GoodsShop_ShowBuyList(shop);
        shop->state = TRADE_STATE_BUY_LIST;
    } else if (state == TRADE_STATE_BUY_LIST) {
        result = GoodsShop_UpdateList(shop, GOODS_LIST_BUY);
        if ((u32)result < 64) {
            listPrice = *(GoodsPrice *)Goods_GetPrice(sOpenGoodsStock[shop->cursorRow + shop->scrollRow]);
            if (gSaveData.money >= GOODS_BUYING_PRICE(listPrice)) {
                shop->state = TRADE_STATE_ASK_BUY;
            } else {
                shop->state = TRADE_STATE_TOO_DEAR;
            }
        } else if (result == LIST_MOVED) {
            GoodsShop_ShowGoodsInfo(shop, sOpenGoodsStock[shop->cursorRow + shop->scrollRow]);
            GoodsShop_ShowBuyList(shop);
        } else if (result == LIST_BACK) {
            GoodsShop_CloseGoodsInfo(shop);
            GoodsShop_CloseBuyList(shop);
            Shop_ShowMenu(shop, MENU_BUY_SELL);
            Shop_ShowMessage(shop, TEXT_WHAT_TO_DO);
            shop->listStarted = 0;
            shop->state = STATE_MENU;
        }
    } else if (state == TRADE_STATE_ASK_BUY) {
        TextInsert_SetText(0,
            Text_Get(&gGoodsNames, Goods_GetNameNumber(sOpenGoodsStock[shop->cursorRow + shop->scrollRow])));
        askBuyPrice = *(GoodsPrice *)Goods_GetPrice(sOpenGoodsStock[shop->cursorRow + shop->scrollRow]);
        TextInsert_SetNumberWithFlags(1, GOODS_BUYING_PRICE(askBuyPrice), 6, NUMBER_MONEY);
        question = Text_Get(&gShopTexts, TEXT_ASK_BUY_FOR);
        yes = Text_Get(&gShopTexts, TEXT_BUY_YES);
        no = Text_Get(&gShopTexts, TEXT_BUY_NO);
        ChoiceBox_Open(DIALOG_QUESTION, question, yes, no, 11, 12, 15);
        shop->state = TRADE_STATE_ANSWER_BUY;
    } else if (state == TRADE_STATE_ANSWER_BUY) {
        answer = ChoiceBox_GetAnswer();
        if (answer != ANSWER_WAITING) {
            Dialog_Close();
            if (answer == ANSWER_YES) {
                buyPrice = *(GoodsPrice *)Goods_GetPrice(sOpenGoodsStock[shop->cursorRow + shop->scrollRow]);
                shop->state = TRADE_STATE_BOUGHT;
                gSaveData.money -= GOODS_BUYING_PRICE(buyPrice);
                Goods_Add(sOpenGoodsStock[shop->cursorRow + shop->scrollRow]);
                Shop_ShowMoney(shop, SHOP_KIND_GOODS);
            } else {
                shop->state = TRADE_STATE_BUY_LIST;
            }
        }
    } else if (state == TRADE_STATE_BOUGHT) {
        TextInsert_SetText(0,
            Text_Get(&gGoodsNames, Goods_GetNameNumber(sOpenGoodsStock[shop->cursorRow + shop->scrollRow])));
        question = Text_Get(&gShopTexts, TEXT_BOUGHT);
        ChoiceBox_Open(DIALOG_NOTICE, question, 0, 0, 11, 12, 15);
        shop->state = TRADE_STATE_BOUGHT_WAIT;
    } else if (state == TRADE_STATE_BOUGHT_WAIT) {
        if (ChoiceBox_GetAnswer() != ANSWER_WAITING) {
            Dialog_Close();
            GoodsShop_CloseGoodsInfo(shop);
            GoodsShop_CloseSellList(shop);
            Shop_ShowMenu(shop, MENU_BUY_SELL);
            Shop_ShowMessage(shop, TEXT_WHAT_TO_DO);
            shop->listStarted = 0;
            shop->state = STATE_MENU;
        }
    } else if (state == TRADE_STATE_TOO_DEAR) {
        question = Text_Get(&gShopTexts, TEXT_NOT_ENOUGH_MONEY);
        ChoiceBox_Open(DIALOG_NOTICE, question, 0, 0, 11, 12, 15);
        shop->state = TRADE_STATE_TOO_DEAR_WAIT;
        Sound_PlayEffect(SOUND_ERROR);
    } else if (state == TRADE_STATE_TOO_DEAR_WAIT) {
        if (ChoiceBox_GetAnswer() != ANSWER_WAITING) {
            Dialog_Close();
            shop->state = TRADE_STATE_BUY_LIST;
        }
    } else if (state == TRADE_STATE_OPEN_SELL_LIST) {
        shop->scrollRow = 0;
        shop->cursorRow = 0;
        Shop_ShowMessage(shop, TEXT_SELECT_GOODS_TO_SELL);
        GoodsShop_ShowGoodsInfo(shop, gSaveData.farmGoods[shop->cursorRow + shop->scrollRow].kind);
        GoodsShop_ShowSellList(shop);
        shop->state = TRADE_STATE_SELL_LIST;
    } else if (state == TRADE_STATE_SELL_LIST) {
        result = GoodsShop_UpdateList(shop, GOODS_LIST_SELL);
        if ((u32)result < 64) {
            shop->state = TRADE_STATE_ASK_SELL;
        } else if (result == LIST_MOVED) {
            GoodsShop_ShowGoodsInfo(shop, gSaveData.farmGoods[shop->cursorRow + shop->scrollRow].kind);
            GoodsShop_ShowSellList(shop);
        } else if (result == LIST_BACK) {
            GoodsShop_CloseGoodsInfo(shop);
            GoodsShop_CloseSellList(shop);
            Shop_ShowMenu(shop, MENU_BUY_SELL);
            Shop_ShowMessage(shop, TEXT_WHAT_TO_DO);
            shop->listStarted = 0;
            shop->state = STATE_MENU;
        }
    } else if (state == TRADE_STATE_ASK_SELL) {
        TextInsert_SetText(0,
            Text_Get(&gGoodsNames, Goods_GetNameNumber(gSaveData.farmGoods[shop->cursorRow + shop->scrollRow].kind)));
        askSellPrice = *(GoodsPrice *)Goods_GetPrice(gSaveData.farmGoods[shop->cursorRow + shop->scrollRow].kind);
        TextInsert_SetNumberWithFlags(1, GOODS_SELLING_PRICE(askSellPrice), 6, NUMBER_MONEY);
        question = Text_Get(&gShopTexts, TEXT_ASK_SELL_FOR);
        yes = Text_Get(&gShopTexts, TEXT_SELL_YES);
        no = Text_Get(&gShopTexts, TEXT_SELL_NO);
        ChoiceBox_Open(DIALOG_QUESTION, question, yes, no, 11, 12, 15);
        shop->state = TRADE_STATE_ANSWER_SELL;
    } else if (state == TRADE_STATE_ANSWER_SELL) {
        answer = ChoiceBox_GetAnswer();
        if (answer != ANSWER_WAITING) {
            Dialog_Close();
            if (answer == ANSWER_YES) {
                sellPrice = *(GoodsPrice *)Goods_GetPrice(gSaveData.farmGoods[shop->cursorRow + shop->scrollRow].kind);
                shop->soldId = gSaveData.farmGoods[shop->cursorRow + shop->scrollRow].kind;
                shop->state = TRADE_STATE_SOLD;
                Money_Add(GOODS_SELLING_PRICE(sellPrice));
                Goods_Remove(gSaveData.farmGoods[shop->cursorRow + shop->scrollRow].id);
                Shop_ShowMoney(shop, SHOP_KIND_GOODS);
            } else {
                shop->state = TRADE_STATE_SELL_LIST;
            }
        }
    } else if (state == TRADE_STATE_SOLD) {
        TextInsert_SetText(0, Text_Get(&gGoodsNames, Goods_GetNameNumber(shop->soldId)));
        question = Text_Get(&gShopTexts, TEXT_SOLD);
        ChoiceBox_Open(DIALOG_NOTICE, question, 0, 0, 11, 12, 15);
        shop->state = TRADE_STATE_SOLD_WAIT;
    } else if (state == TRADE_STATE_SOLD_WAIT) {
        if (ChoiceBox_GetAnswer() != ANSWER_WAITING) {
            Dialog_Close();
            GoodsShop_CloseGoodsInfo(shop);
            GoodsShop_CloseSellList(shop);
            Shop_ShowMenu(shop, MENU_BUY_SELL);
            Shop_ShowMessage(shop, TEXT_WHAT_TO_DO);
            shop->listStarted = 0;
            shop->state = STATE_MENU;
        }
    } else if (state == TRADE_STATE_NOTHING_TO_SELL) {
        TextInsert_SetText(0, Text_Get(&gGoodsNames, Goods_GetNameNumber(shop->soldId)));
        question = Text_Get(&gShopTexts, TEXT_NOTHING_TO_SELL);
        ChoiceBox_Open(DIALOG_NOTICE, question, 0, 0, 11, 12, 15);
        Sound_PlayEffect(SOUND_ERROR);
        shop->state = TRADE_STATE_NOTHING_TO_SELL_WAIT;
    } else if (state == TRADE_STATE_NOTHING_TO_SELL_WAIT) {
        if (ChoiceBox_GetAnswer() != ANSWER_WAITING) {
            Dialog_Close();
            GoodsShop_CloseGoodsInfo(shop);
            GoodsShop_CloseSellList(shop);
            Shop_ShowMenu(shop, MENU_BUY_SELL);
            Shop_ShowMessage(shop, TEXT_WHAT_TO_DO);
            shop->listStarted = 0;
            shop->state = STATE_MENU;
        }
    } else if (state == TRADE_STATE_NO_ROOM) {
        TextInsert_SetText(0, Text_Get(&gGoodsNames, Goods_GetNameNumber(shop->soldId)));
        question = Text_Get(&gShopTexts, TEXT_TOO_MANY_GOODS);
        ChoiceBox_Open(DIALOG_NOTICE, question, 0, 0, 11, 12, 15);
        Sound_PlayEffect(SOUND_ERROR);
        shop->state = TRADE_STATE_NO_ROOM_WAIT;
    } else if (state == TRADE_STATE_NO_ROOM_WAIT) {
        if (ChoiceBox_GetAnswer() != ANSWER_WAITING) {
            Dialog_Close();
            GoodsShop_CloseGoodsInfo(shop);
            GoodsShop_CloseSellList(shop);
            Shop_ShowMenu(shop, MENU_BUY_SELL);
            Shop_ShowMessage(shop, TEXT_WHAT_TO_DO);
            shop->listStarted = 0;
            shop->state = STATE_MENU;
        }
    }

    MenuSprites_Update();
    return 0;
}

/* 0x022864A4 takes over the open shop's list of items and sets up the graphics. */
void ItemShop_Init(Shop *shop)
{
    u8 i;
    u16 *stock;

    if (shop->shopNumber < ITEM_SHOP_FIRST || shop->shopNumber >= ITEM_SHOP_END) {
        OS_Terminate();
    }
    stock = sItemStocks[shop->shopNumber - ITEM_SHOP_FIRST];
    memset(sOpenItemStock, 0xff, sizeof(sOpenItemStock));       /* STOCK_END everywhere */
    for (i = 0;; i++) {
        u16 itemId = stock[i];

        if (itemId == STOCK_END) {
            break;
        }
        sOpenItemStock[i] = itemId;
    }
    Screen_SetMode(13);
    reg_GX_POWCNT = reg_GX_POWCNT & ~POWCNT_MAIN_ON_TOP;
    Background_SetPrioritiesMain(0, 1, 2, 3);
    Background_SetPrioritiesSub(0, 1, 2, 3);
    Background_SetScrollMain(0, 0, 0);
    Background_SetScrollMain(1, 0, 0);
    Background_SetScrollMain(2, 0, 0);
    Background_SetScrollMain(3, 0, 0);
    Background_SetScrollSub(0, 0, 0);
    Background_SetScrollSub(1, 0, 0);
    Background_SetScrollSub(2, 0, 0);
    Background_SetScrollSub(3, 0, 0);
    Background_LoadMain(shop->mainBackground, GRAPHIC_BACKGROUND, 3, 13);
    Background_LoadSub(shop->subBackground, GRAPHIC_BACKGROUND, 3, 14);
    shop->subPaletteCycle = PaletteCycle_StartSub(234, 6, 6, 1, PALETTE_ENDLESS);
    shop->mainPaletteCycle = PaletteCycle_StartMain(218, 6, 6, 1, PALETTE_ENDLESS);
    shop->subFont = Font_LoadSub(SHOP_FONT, -1, 15);
    shop->mainFont = Font_LoadMain(SHOP_FONT, -1, 15);
    Window_SetLayersSub(0, 1);
    Window_SetLayersMain(0, 1);
    MenuSprites_Create(sItemShopSprites, 19);
    shop->state = STATE_OPEN;
    shop->openWindows = 0;
    shop->menuRow = 0;
}

/* 0x022866AC frees everything that ItemShop_Init loaded and ends the task. */
void ItemShop_Exit(Shop *shop)
{
    MenuSprites_Delete();
    Sprite_DeleteAllMain();
    Sprite_DeleteAllSub();
    Font_ReleaseSlotMain(shop->mainFont);
    Font_ReleaseSlotSub(shop->subFont);
    PaletteCycle_StopMain(shop->mainPaletteCycle);
    PaletteCycle_StopSub(shop->subPaletteCycle);
    Background_Free(shop->subBackground);
    Background_Free(shop->mainBackground);
    Task_End(Task_GetCurrent());
}

/* 0x022866FC one frame of the item shop: buy and sell items, up to 99 at a time. Returns 1 when the player has left.
 * The `default: ((void)0);` arms in ITEM_STATE_BUY_AMOUNT and ITEM_STATE_SELL_AMOUNT are a stand-in, accepted for this function
 * only. The ROM's order shows that a statement without code of its own stood in or next to the "yes" arms, not what it was or
 * exactly where; a debug print that is empty in the release build would look like this.
 * Thanks to brorge for help with this function. */
s32 ItemShop_Main(Shop *shop)
{
    s32 state;
    s32 result;
    u32 listResult;
    s32 i;
    s32 count;
    u16 *message;
    s32 touched;
    ItemRecord *item;

    state = shop->state;

    if (state == STATE_OPEN) {
        MenuSprites_Show(SPRITE_OK_BUTTON, 1);
        MenuSprites_Show(SPRITE_BACK_BUTTON, 1);
        Shop_ShowMessage(shop, TEXT_WHAT_TO_DO);
        Shop_ShowMoney(shop, SHOP_KIND_ITEMS);
        Shop_ShowMenu(shop, MENU_BUY_SELL);
        shop->listStarted = 0;
        shop->state = STATE_FADE_IN;
        shop->openTimer = 30;
    } else if (state == STATE_FADE_IN) {
        Screen_FadeInMain(0, 0, 2);
        Screen_FadeInSub(0, 0, 2);
        shop->state = STATE_MENU;
    } else if (state == STATE_MENU) {
        if (shop->openTimer != 0) {
            shop->openTimer--;
        }
        if (shop->openTimer == 0) {
            result = Shop_UpdateMenu(shop);
            if (result == MENU_ROW_BUY) {
                Shop_CloseMenu(shop);
                MenuSprites_Show(SPRITE_CURSOR_LEFT, 0);
                MenuSprites_Show(SPRITE_CURSOR_RIGHT, 0);
                shop->listStarted = 0;
                shop->state = ITEM_STATE_OPEN_BUY_LIST;
                shop->scrollRow = 0;
            } else if (result == MENU_ROW_SELL) {
                count = 0;
                for (i = 0; i < MAX_STACKS; i++) {
                    if (gSaveData.itemStacks[i].instanceId != 0) {
                        count++;
                    }
                }
                if (count == 0) {
                    shop->state = ITEM_STATE_NOTHING_TO_SELL;
                } else {
                    Shop_CloseMenu(shop);
                    MenuSprites_Show(SPRITE_CURSOR_LEFT, 0);
                    MenuSprites_Show(SPRITE_CURSOR_RIGHT, 0);
                    shop->listStarted = 0;
                    shop->state = ITEM_STATE_OPEN_SELL_LIST;
                    shop->scrollRow = 0;
                }
            } else if (result == MENU_ROW_QUIT) {
                shop->listStarted = 0;
                shop->state = STATE_FADE_OUT;
            }
        }
    } else if (state == STATE_FADE_OUT) {
        Screen_FadeOutMain(0, 0, 4);
        Screen_FadeOutSub(0, 0, 4);
        shop->closeTimer = 32;
        shop->state = STATE_CLOSE;
    } else if (state == STATE_CLOSE) {
        if (--shop->closeTimer == 0) {
            Shop_CloseMoney(shop, SHOP_KIND_ITEMS);
            Shop_CloseMenu(shop);
            Shop_CloseMessage(shop);
            return 1;
        }
    } else if (state == ITEM_STATE_OPEN_BUY_LIST) {
        shop->scrollRow = 0;
        shop->cursorRow = 0;
        Shop_ShowMessage(shop, TEXT_SELECT_ITEM_TO_BUY);
        Shop_ShowItemList(shop, ITEM_LIST_BUY);
        ItemShop_ShowItemInfo(shop, sOpenItemStock[shop->cursorRow + shop->scrollRow]);
        ItemShop_ShowOwnedCount(shop, sOpenItemStock[shop->cursorRow + shop->scrollRow]);
        shop->state = ITEM_STATE_BUY_LIST;
    } else if (state == ITEM_STATE_BUY_LIST) {
        MenuSprites_Show(ITEM_SPRITE_LESS, 0);
        MenuSprites_Show(ITEM_SPRITE_MORE, 0);
        listResult = Shop_UpdateItemList(shop, ITEM_LIST_BUY);
        if (listResult < 64) {
            shop->state = ITEM_STATE_OPEN_BUY_AMOUNT;
            for (i = 0; i < MAX_STACKS; i++) {
                if (gSaveData.itemStacks[i].id == sOpenItemStock[shop->cursorRow + shop->scrollRow]) {
                    if (gSaveData.itemStacks[i].count >= MAX_PER_STACK) {
                        shop->state = ITEM_STATE_STACK_FULL;
                    }
                }
            }
            item = Item_GetRecord(sOpenItemStock[shop->cursorRow + shop->scrollRow]);
            if (item->price > gSaveData.money) {
                shop->state = ITEM_STATE_TOO_DEAR;
            }
        } else if (listResult == LIST_MOVED) {
            ItemShop_ShowOwnedCount(shop, sOpenItemStock[shop->cursorRow + shop->scrollRow]);
            ItemShop_ShowItemInfo(shop, sOpenItemStock[shop->cursorRow + shop->scrollRow]);
            Shop_ShowItemList(shop, ITEM_LIST_BUY);
        } else if (listResult == LIST_BACK) {
            ItemShop_CloseOwnedCount(shop);
            ItemShop_CloseItemInfo(shop);
            Shop_CloseItemList(shop);
            Shop_ShowMenu(shop, MENU_BUY_SELL);
            Shop_ShowMessage(shop, TEXT_WHAT_TO_DO);
            shop->state = STATE_MENU;
        }
    } else if (state == ITEM_STATE_OPEN_BUY_AMOUNT) {
        u16 amountText[4];
        u16 priceText[8];

        shop->maxAmount = MAX_PER_STACK - ItemShop_CountItems(sOpenItemStock[shop->cursorRow + shop->scrollRow]);
        item = Item_GetRecord(sOpenItemStock[shop->cursorRow + shop->scrollRow]);
        if (shop->maxAmount * item->price > gSaveData.money) {
            shop->maxAmount = gSaveData.money / item->price;
        }
        TextInsert_ClearAll();
        TextInsert_SetText(0, Item_GetName(sOpenItemStock[shop->cursorRow + shop->scrollRow]));
        Text_FromNumber(shop->amount, 2, amountText, 0);
        amountText[2] = LETTER_END;
        TextInsert_SetText(1, amountText);
        priceText[0] = LETTER_END;
        Dialog_OpenSystemQuestion(SYSTEM_TEXT_BUY_AMOUNT, 7, 8, 4);
        shop->amount = 1;
        shop->state = ITEM_STATE_BUY_AMOUNT_OPENING;
    } else if (state == ITEM_STATE_BUY_AMOUNT_OPENING) {
        u16 amountText[4];
        u16 priceText[8];

        if (Dialog_IsWindowMoving() == 0) {
            MenuSprites_Show(ITEM_SPRITE_LESS, 0);
            MenuSprites_Show(ITEM_SPRITE_MORE, 0);
            MenuSprites_SetAnim(ITEM_SPRITE_LESS, ARROW_LESS);
            MenuSprites_SetAnim(ITEM_SPRITE_MORE, ARROW_MORE);
            Item_GetRecord(sOpenItemStock[shop->cursorRow + shop->scrollRow]);
            TextInsert_ClearAll();
            TextInsert_SetText(0, Item_GetName(sOpenItemStock[shop->cursorRow + shop->scrollRow]));
            Text_FromNumber(shop->amount, 2, amountText, 0);
            amountText[2] = LETTER_END;
            TextInsert_SetText(1, amountText);
            priceText[0] = LETTER_END;
            Dialog_Redraw(Dialog_GetSystemText(SYSTEM_TEXT_BUY_AMOUNT), priceText);
            shop->state = ITEM_STATE_BUY_AMOUNT;
            sAmountTime = 0;
        }
    } else if (state == ITEM_STATE_BUY_AMOUNT) {
        u16 amountText[4];
        u16 priceText[8];
        u16 oldAmount;
        u8 arrow;

        result = Dialog_GetAnswer();
        switch (result) {
        case ANSWER_YES:
            Dialog_Close();
            item = Item_GetRecord(sOpenItemStock[shop->cursorRow + shop->scrollRow]);
            Bag_AddItems(sOpenItemStock[shop->cursorRow + shop->scrollRow], shop->amount);
            Money_Add(-shop->amount * item->price);
            Dialog_SetSystemText(SYSTEM_TEXT_AMOUNT_BOUGHT, -1, 2);
            shop->state = ITEM_STATE_BOUGHT;
            MenuSprites_Show(ITEM_SPRITE_LESS, 0);
            MenuSprites_Show(ITEM_SPRITE_MORE, 0);
            Shop_ShowMoney(shop, SHOP_KIND_ITEMS);
            Sound_PlayEffect(SOUND_CONFIRM);
            break;
        default:
            ((void)0);
            break;
        case ANSWER_NO:
        case ANSWER_CANCELLED:
            Dialog_Close();
            Sound_PlayEffect(SOUND_CANCEL);
            shop->state = ITEM_STATE_BUY_LIST;
            MenuSprites_Show(ITEM_SPRITE_LESS, 0);
            MenuSprites_Show(ITEM_SPRITE_MORE, 0);
            break;
        }
        if (Keys_Pressed() & KEY_B) {
            Dialog_Close();
            MenuSprites_Show(ITEM_SPRITE_LESS, 0);
            MenuSprites_Show(ITEM_SPRITE_MORE, 0);
            shop->state = ITEM_STATE_BUY_LIST;
            Sound_PlayEffect(SOUND_CANCEL);
        }
        touched = TouchArea_Check(sAmountArrowAreas, 2);
        arrow = TOUCH_NONE;
        if ((touched >> 8) != TOUCH_NONE) {
            arrow = touched >> 8;
            if (arrow < 2) {
                shop->menuRow = arrow;
            }
            sArrowHeld = 0;
        } else if ((u8)touched != TOUCH_NONE) {
            arrow = touched;
            if (arrow > 2) {
                arrow = TOUCH_NONE;
            }
            sArrowHeld = 1;
        }
        oldAmount = shop->amount;
        if ((Keys_Repeated() & KEY_RIGHT) || (arrow == ARROW_MORE && sArrowHeldBefore != sArrowHeld)) {
            shop->amount++;
            if (shop->maxAmount < shop->amount) {
                shop->amount = shop->maxAmount;
            } else {
                Sound_PlayEffect(SOUND_CURSOR);
            }
        }
        if ((Keys_Repeated() & KEY_LEFT) || (arrow == ARROW_LESS && sArrowHeldBefore != sArrowHeld)) {
            if (shop->amount > 1) {
                shop->amount--;
                Sound_PlayEffect(SOUND_CURSOR);
            }
        }
        if (Keys_Repeated() & KEY_UP) {
            if (shop->amount != shop->maxAmount) {
                Sound_PlayEffect(SOUND_CURSOR);
            }
            shop->amount += 10;
            if (shop->maxAmount <= shop->amount) {
                shop->amount = shop->maxAmount;
            }
        }
        if (Keys_Repeated() & KEY_DOWN) {
            if (shop->amount != 1) {
                Sound_PlayEffect(SOUND_CURSOR);
            }
            if (shop->amount >= 10) {
                shop->amount -= 10;
            } else {
                shop->amount = 1;
            }
        }
        if (sAmountTime < 60) {
            sAmountTime++;
        }
        if (shop->amount != oldAmount || sAmountTime == 5) {
            if (shop->amount > 1) {
                MenuSprites_Show(ITEM_SPRITE_LESS, 1);
            } else {
                MenuSprites_Show(ITEM_SPRITE_LESS, 0);
            }
            if (shop->amount < shop->maxAmount) {
                MenuSprites_Show(ITEM_SPRITE_MORE, 1);
            } else {
                MenuSprites_Show(ITEM_SPRITE_MORE, 0);
            }
            TextInsert_ClearAll();
            TextInsert_SetText(0, Item_GetName(sOpenItemStock[shop->cursorRow + shop->scrollRow]));
            Text_FromNumber(shop->amount, 2, amountText, 0);
            amountText[2] = LETTER_END;
            TextInsert_SetText(1, amountText);
            item = Item_GetRecord(sOpenItemStock[shop->cursorRow + shop->scrollRow]);
            Text_FromNumber(shop->amount * item->price, 6, priceText, 0);
            priceText[6] = LETTER_MONEY;
            priceText[7] = LETTER_END;
            Dialog_Redraw(Dialog_GetSystemText(SYSTEM_TEXT_BUY_AMOUNT), priceText);
        }
        sArrowHeldBefore = sArrowHeld;
    } else if (state == ITEM_STATE_BOUGHT) {
        MenuSprites_Show(ITEM_SPRITE_LESS, 0);
        MenuSprites_Show(ITEM_SPRITE_MORE, 0);
        TextInsert_SetText(0, Item_GetName(sOpenItemStock[shop->cursorRow + shop->scrollRow]));
        message = Text_Get(&gShopTexts, TEXT_BOUGHT);
        ChoiceBox_Open(DIALOG_NOTICE, message, 0, 0, 11, 12, 15);
        shop->state = ITEM_STATE_BOUGHT_WAIT;
    } else if (state == ITEM_STATE_BOUGHT_WAIT) {
        if (ChoiceBox_GetAnswer() != ANSWER_WAITING) {
            Dialog_Close();
            ItemShop_CloseOwnedCount(shop);
            ItemShop_CloseItemInfo(shop);
            Shop_CloseItemList(shop);
            Shop_ShowMenu(shop, MENU_BUY_SELL);
            Shop_ShowMessage(shop, TEXT_WHAT_TO_DO);
            shop->menuRow = MENU_ROW_BUY;
            shop->state = STATE_MENU;
        }
    } else if (state == ITEM_STATE_TOO_DEAR) {
        message = Text_Get(&gShopTexts, TEXT_NOT_ENOUGH_MONEY);
        ChoiceBox_Open(DIALOG_NOTICE, message, 0, 0, 11, 12, 15);
        Sound_PlayEffect(SOUND_ERROR);
        shop->state = ITEM_STATE_TOO_DEAR_WAIT;
    } else if (state == ITEM_STATE_TOO_DEAR_WAIT) {
        if (ChoiceBox_GetAnswer() != ANSWER_WAITING) {
            Dialog_Close();
            shop->state = ITEM_STATE_BUY_LIST;
        }
    } else if (state == ITEM_STATE_OPEN_SELL_LIST) {
        shop->scrollRow = 0;
        shop->cursorRow = 0;
        Shop_ShowMessage(shop, TEXT_SELECT_ITEM_TO_SELL);
        Shop_ShowItemList(shop, ITEM_LIST_SELL);
        ItemShop_ShowItemInfo(shop, gSaveData.itemStacks[shop->cursorRow + shop->scrollRow].id);
        ItemShop_ShowOwnedCount(shop, gSaveData.itemStacks[shop->cursorRow + shop->scrollRow].id);
        shop->state = ITEM_STATE_SELL_LIST;
    } else if (state == ITEM_STATE_SELL_LIST) {
        listResult = Shop_UpdateItemList(shop, ITEM_LIST_SELL);
        if (listResult < 128) {
            shop->state = ITEM_STATE_OPEN_SELL_AMOUNT;
        } else if (listResult == LIST_MOVED) {
            ItemShop_ShowOwnedCount(shop, gSaveData.itemStacks[shop->cursorRow + shop->scrollRow].id);
            ItemShop_ShowItemInfo(shop, gSaveData.itemStacks[shop->cursorRow + shop->scrollRow].id);
            Shop_ShowItemList(shop, ITEM_LIST_SELL);
        } else if (listResult == LIST_BACK) {
            ItemShop_CloseOwnedCount(shop);
            ItemShop_CloseItemInfo(shop);
            Shop_CloseItemList(shop);
            Shop_ShowMenu(shop, MENU_BUY_SELL);
            Shop_ShowMessage(shop, TEXT_WHAT_TO_DO);
            shop->listStarted = 0;
            shop->state = STATE_MENU;
        }
    } else if (state == ITEM_STATE_OPEN_SELL_AMOUNT) {
        u16 amountText[4];
        u16 priceText[8];

        Shop_ShowMessage(shop, TEXT_HOW_MANY_TO_SELL);
        shop->maxAmount = ItemShop_CountItems(gSaveData.itemStacks[shop->cursorRow + shop->scrollRow].id);
        Item_GetRecord(gSaveData.itemStacks[shop->cursorRow + shop->scrollRow].id);
        TextInsert_ClearAll();
        TextInsert_SetText(0, Item_GetName(gSaveData.itemStacks[shop->cursorRow + shop->scrollRow].id));
        Text_FromNumber(shop->amount, 2, amountText, 0);
        amountText[2] = LETTER_END;
        TextInsert_SetText(1, amountText);
        priceText[0] = LETTER_END;
        Dialog_OpenSystemQuestion(SYSTEM_TEXT_SELL_AMOUNT, 7, 8, 4);
        shop->amount = 1;
        shop->state = ITEM_STATE_SELL_AMOUNT_OPENING;
    } else if (state == ITEM_STATE_SELL_AMOUNT_OPENING) {
        u16 amountText[4];
        u16 priceText[8];

        if (Dialog_IsWindowMoving() == 0) {
            MenuSprites_Show(ITEM_SPRITE_LESS, 0);
            MenuSprites_Show(ITEM_SPRITE_MORE, 0);
            MenuSprites_SetAnim(ITEM_SPRITE_LESS, ARROW_LESS);
            MenuSprites_SetAnim(ITEM_SPRITE_MORE, ARROW_MORE);
            Item_GetRecord(gSaveData.itemStacks[shop->cursorRow + shop->scrollRow].id);
            TextInsert_ClearAll();
            TextInsert_SetText(0, Item_GetName(gSaveData.itemStacks[shop->cursorRow + shop->scrollRow].id));
            Text_FromNumber(shop->amount, 2, amountText, 0);
            amountText[2] = LETTER_END;
            TextInsert_SetText(1, amountText);
            priceText[0] = LETTER_END;
            Dialog_Redraw(Dialog_GetSystemText(SYSTEM_TEXT_SELL_AMOUNT), priceText);
            shop->state = ITEM_STATE_SELL_AMOUNT;
            sArrowHeldBefore = 0;
            sArrowHeld = 0;
            sAmountTime = 0;
        }
    } else if (state == ITEM_STATE_SELL_AMOUNT) {
        u16 amountText[4];
        u16 priceText[8];
        u16 oldAmount;
        u8 arrow;

        result = Dialog_GetAnswer();
        switch (result) {
        case ANSWER_YES:
            Dialog_Close();
            shop->soldId = gSaveData.itemStacks[shop->cursorRow + shop->scrollRow].id;
            item = Item_GetRecord(gSaveData.itemStacks[shop->cursorRow + shop->scrollRow].id);
            ItemShop_RemoveItems(gSaveData.itemStacks[shop->cursorRow + shop->scrollRow].id, shop->amount);
            Money_Add(shop->amount * item->price / 2);
            Dialog_SetSystemText(SYSTEM_TEXT_AMOUNT_BOUGHT, -1, 2);
            shop->state = ITEM_STATE_SOLD;
            MenuSprites_Show(ITEM_SPRITE_LESS, 0);
            MenuSprites_Show(ITEM_SPRITE_MORE, 0);
            Shop_ShowMoney(shop, SHOP_KIND_ITEMS);
            Sound_PlayEffect(SOUND_CONFIRM);
            break;
        default:
            ((void)0);
            break;
        case ANSWER_NO:
        case ANSWER_CANCELLED:
            Dialog_Close();
            Sound_PlayEffect(SOUND_CANCEL);
            shop->state = ITEM_STATE_SELL_LIST;
            MenuSprites_Show(ITEM_SPRITE_LESS, 0);
            MenuSprites_Show(ITEM_SPRITE_MORE, 0);
            break;
        }
        if (Keys_Pressed() & KEY_B) {
            Dialog_Close();
            MenuSprites_Show(ITEM_SPRITE_LESS, 0);
            MenuSprites_Show(ITEM_SPRITE_MORE, 0);
            shop->state = ITEM_STATE_SELL_LIST;
            Sound_PlayEffect(SOUND_CANCEL);
        }
        touched = TouchArea_Check(sAmountArrowAreas, 2);
        arrow = TOUCH_NONE;
        if ((touched >> 8) != TOUCH_NONE) {
            arrow = touched >> 8;
            if (arrow < 2) {
                shop->menuRow = arrow;
            }
            sArrowHeld = 0;
        } else if ((u8)touched != TOUCH_NONE) {
            arrow = touched;
            if (arrow < 2) {        /* buying asks for "> 2": here a held arrow never counts */
                arrow = TOUCH_NONE;
            }
            sArrowHeld = 1;
        }
        oldAmount = shop->amount;
        if ((Keys_Repeated() & KEY_RIGHT) || (arrow == ARROW_MORE && sArrowHeldBefore != sArrowHeld)) {
            shop->amount++;
            if (shop->maxAmount < shop->amount) {
                shop->amount = shop->maxAmount;
            } else {
                Sound_PlayEffect(SOUND_CURSOR);
            }
        }
        if ((Keys_Repeated() & KEY_LEFT) || (arrow == ARROW_LESS && sArrowHeldBefore != sArrowHeld)) {
            if (shop->amount > 1) {
                shop->amount--;
                Sound_PlayEffect(SOUND_CURSOR);
            }
        }
        if (Keys_Repeated() & KEY_UP) {
            if (shop->amount != shop->maxAmount) {
                Sound_PlayEffect(SOUND_CURSOR);
            }
            shop->amount += 10;
            if (shop->maxAmount <= shop->amount) {
                shop->amount = shop->maxAmount;
            }
        }
        if (Keys_Repeated() & KEY_DOWN) {
            if (shop->amount != 1) {
                Sound_PlayEffect(SOUND_CURSOR);
            }
            if (shop->amount >= 10) {
                shop->amount -= 10;
            } else {
                shop->amount = 1;
            }
        }
        if (sAmountTime < 60) {
            sAmountTime++;
        }
        if (shop->amount != oldAmount || sAmountTime == 5) {
            if (shop->amount > 1) {
                MenuSprites_Show(ITEM_SPRITE_LESS, 1);
            } else {
                MenuSprites_Show(ITEM_SPRITE_LESS, 0);
            }
            if (shop->amount < shop->maxAmount) {
                MenuSprites_Show(ITEM_SPRITE_MORE, 1);
            } else {
                MenuSprites_Show(ITEM_SPRITE_MORE, 0);
            }
            TextInsert_ClearAll();
            TextInsert_SetText(0, Item_GetName(gSaveData.itemStacks[shop->cursorRow + shop->scrollRow].id));
            Text_FromNumber(shop->amount, 2, amountText, 0);
            amountText[2] = LETTER_END;
            TextInsert_SetText(1, amountText);
            item = Item_GetRecord(gSaveData.itemStacks[shop->cursorRow + shop->scrollRow].id);
            Text_FromNumber(shop->amount * item->price / 2, 6, priceText, 0);
            priceText[6] = LETTER_MONEY;
            priceText[7] = LETTER_END;
            Dialog_Redraw(Dialog_GetSystemText(SYSTEM_TEXT_SELL_AMOUNT), priceText);
        }
        sArrowHeldBefore = sArrowHeld;
    } else if (state == ITEM_STATE_SOLD) {
        MenuSprites_Show(ITEM_SPRITE_LESS, 0);
        MenuSprites_Show(ITEM_SPRITE_MORE, 0);
        TextInsert_SetText(0, Item_GetName(shop->soldId));
        message = Text_Get(&gShopTexts, TEXT_SOLD);
        ChoiceBox_Open(DIALOG_NOTICE, message, 0, 0, 11, 12, 15);
        shop->state = ITEM_STATE_SOLD_WAIT;
    } else if (state == ITEM_STATE_SOLD_WAIT) {
        if (ChoiceBox_GetAnswer() != ANSWER_WAITING) {
            Dialog_Close();
            ItemShop_CloseOwnedCount(shop);
            ItemShop_CloseItemInfo(shop);
            Shop_CloseItemList(shop);
            Shop_ShowMenu(shop, MENU_BUY_SELL);
            Shop_ShowMessage(shop, TEXT_WHAT_TO_DO);
            shop->listStarted = 0;
            shop->menuRow = MENU_ROW_SELL;
            shop->state = STATE_MENU;
        }
    } else if (state == ITEM_STATE_NOTHING_TO_SELL) {
        message = Text_Get(&gShopTexts, TEXT_NOTHING_TO_SELL);
        ChoiceBox_Open(DIALOG_NOTICE, message, 0, 0, 11, 12, 15);
        Sound_PlayEffect(SOUND_ERROR);
        shop->state = ITEM_STATE_NOTHING_TO_SELL_WAIT;
    } else if (state == ITEM_STATE_NOTHING_TO_SELL_WAIT) {
        if (ChoiceBox_GetAnswer() != ANSWER_WAITING) {
            Dialog_Close();
            shop->listStarted = 0;
            shop->state = STATE_MENU;
        }
    } else if (state == ITEM_STATE_STACK_FULL) {
        message = Text_Get(&gShopTexts, TEXT_TOO_MANY_ITEMS);
        ChoiceBox_Open(DIALOG_NOTICE, message, 0, 0, 11, 12, 15);
        Sound_PlayEffect(SOUND_ERROR);
        shop->state = ITEM_STATE_STACK_FULL_WAIT;
    } else if (state == ITEM_STATE_STACK_FULL_WAIT) {
        if (ChoiceBox_GetAnswer() != ANSWER_WAITING) {
            Dialog_Close();
            shop->state = ITEM_STATE_BUY_LIST;
        }
    }

    MenuSprites_Update();
    return 0;
}

/* 0x02287B08 takes over the open shop's list of equipment and sets up the graphics. */
void EquipShop_Init(Shop *shop)
{
    u8 i;
    u16 *stock;

    if (shop->shopNumber < EQUIP_SHOP_FIRST || shop->shopNumber >= ITEM_SHOP_FIRST) {
        OS_Terminate();
    }
    stock = sEquipStocks[shop->shopNumber - EQUIP_SHOP_FIRST];
    memset(sOpenEquipStock, 0xff, sizeof(sOpenEquipStock));     /* STOCK_END everywhere */
    for (i = 0;; i++) {
        u16 equipId = stock[i];

        if (equipId == STOCK_END) {
            break;
        }
        sOpenEquipStock[i] = equipId;
    }
    Screen_SetMode(13);
    reg_GX_POWCNT = reg_GX_POWCNT & ~POWCNT_MAIN_ON_TOP;
    Background_SetPrioritiesMain(0, 1, 2, 3);
    Background_SetPrioritiesSub(0, 1, 2, 3);
    Background_SetScrollMain(0, 0, 0);
    Background_SetScrollMain(1, 0, 0);
    Background_SetScrollMain(2, 0, 0);
    Background_SetScrollMain(3, 0, 0);
    Background_SetScrollSub(0, 0, 0);
    Background_SetScrollSub(1, 0, 0);
    Background_SetScrollSub(2, 0, 0);
    Background_SetScrollSub(3, 0, 0);
    Background_LoadMain(shop->mainBackground, GRAPHIC_BACKGROUND, 3, 13);
    Background_LoadSub(shop->subBackground, GRAPHIC_BACKGROUND, 3, 14);
    shop->subPaletteCycle = PaletteCycle_StartSub(234, 6, 6, 1, PALETTE_ENDLESS);
    shop->mainPaletteCycle = PaletteCycle_StartMain(218, 6, 6, 1, PALETTE_ENDLESS);
    shop->subFont = Font_LoadSub(SHOP_FONT, -1, 15);
    shop->mainFont = Font_LoadMain(SHOP_FONT, -1, 15);
    Window_SetLayersSub(0, 1);
    Window_SetLayersMain(0, 1);
    MenuSprites_Create(sEquipShopSprites, 17);
    shop->state = STATE_OPEN;
    shop->openWindows = 0;
    shop->menuRow = 0;
    shop->partyShown = 0;
    Character_StartSub();
}

/* 0x02287D18 frees everything that EquipShop_Init loaded and ends the task. */
void EquipShop_Exit(Shop *shop)
{
    Character_StopSub();
    MenuSprites_Delete();
    Sprite_DeleteAllMain();
    Sprite_DeleteAllSub();
    Font_ReleaseSlotMain(shop->mainFont);
    Font_ReleaseSlotSub(shop->subFont);
    PaletteCycle_StopMain(shop->mainPaletteCycle);
    PaletteCycle_StopSub(shop->subPaletteCycle);
    Background_Free(shop->subBackground);
    Background_Free(shop->mainBackground);
    Task_End(Task_GetCurrent());
}

/* 0x02287D6C one frame of the equipment shop: buy and sell equipment, while the party shows who could wear it.
 * Returns 1 when the player has left. */
s32 EquipShop_Main(Shop *shop)
{
    s32 state;
    s32 result;
    s32 answer;
    u16 *name;
    s32 count;
    s32 i;
    u16 *question;
    u16 *yes;
    u16 *no;
    s32 soldPiece;
    u16 equipId;
    EquipRecord *equip;

    state = shop->state;

    if (state == STATE_OPEN) {
        MenuSprites_Show(SPRITE_OK_BUTTON, 1);
        MenuSprites_Show(SPRITE_BACK_BUTTON, 1);
        Shop_ShowMessage(shop, TEXT_WHAT_TO_DO);
        Shop_ShowMoney(shop, SHOP_KIND_EQUIP);
        Shop_ShowMenu(shop, MENU_BUY_SELL);
        shop->listStarted = 0;
        shop->state = STATE_FADE_IN;
        shop->openTimer = 30;
    } else if (state == STATE_FADE_IN) {
        Screen_FadeInMain(0, 0, 2);
        Screen_FadeInSub(0, 0, 2);
        shop->state = STATE_MENU;
    } else if (state == STATE_MENU) {
        if (shop->openTimer != 0) {
            shop->openTimer--;
        }
        if (shop->openTimer == 0) {
            result = Shop_UpdateMenu(shop);
            if (result == MENU_ROW_BUY) {
                count = 0;
                for (i = 0; i < MAX_EQUIPMENT; i++) {
                    if (gSaveData.equipment[i].id != 0) {
                        count++;
                    }
                }
                if (count == MAX_EQUIPMENT) {
                    shop->state = TRADE_STATE_NO_ROOM;
                } else {
                    Shop_CloseMenu(shop);
                    MenuSprites_Show(SPRITE_CURSOR_LEFT, 0);
                    MenuSprites_Show(SPRITE_CURSOR_RIGHT, 0);
                    shop->listStarted = 0;
                    shop->state = TRADE_STATE_OPEN_BUY_LIST;
                    shop->scrollRow = 0;
                }
            } else if (result == MENU_ROW_SELL) {
                count = 0;
                for (i = 0; i < MAX_EQUIPMENT; i++) {
                    if (gSaveData.equipment[i].id != 0) {
                        count++;
                    }
                }
                if (count == 0) {
                    shop->state = TRADE_STATE_NOTHING_TO_SELL;
                } else {
                    Shop_CloseMenu(shop);
                    MenuSprites_Show(SPRITE_CURSOR_LEFT, 0);
                    MenuSprites_Show(SPRITE_CURSOR_RIGHT, 0);
                    shop->listStarted = 0;
                    shop->state = TRADE_STATE_OPEN_SELL_LIST;
                    shop->scrollRow = 0;
                }
            } else if (result == MENU_ROW_QUIT) {
                shop->listStarted = 0;
                shop->state = STATE_FADE_OUT;
            }
        }
    } else if (state == STATE_FADE_OUT) {
        Screen_FadeOutMain(0, 0, 4);
        Screen_FadeOutSub(0, 0, 4);
        shop->closeTimer = 32;
        shop->state = STATE_CLOSE;
    } else if (state == STATE_CLOSE) {
        if (--shop->closeTimer == 0) {
            Shop_CloseMoney(shop, SHOP_KIND_EQUIP);
            Shop_CloseMenu(shop);
            Shop_CloseMessage(shop);
            return 1;
        }
    } else if (state == TRADE_STATE_OPEN_BUY_LIST) {
        shop->scrollRow = 0;
        shop->cursorRow = 0;
        Shop_ShowMessage(shop, TEXT_SELECT_EQUIP_TO_BUY);
        EquipShop_ShowEquipInfo(shop, sOpenEquipStock[shop->cursorRow + shop->scrollRow]);
        EquipShop_ShowParty(shop, sOpenEquipStock[shop->cursorRow + shop->scrollRow]);
        Shop_ShowItemList(shop, EQUIP_LIST_BUY);
        EquipShop_OpenPartyWindow(shop);
        shop->state = TRADE_STATE_BUY_LIST;
    } else if (state == TRADE_STATE_BUY_LIST) {
        result = Shop_UpdateItemList(shop, EQUIP_LIST_BUY);
        if ((u32)result < 64) {
            equipId = sOpenEquipStock[shop->cursorRow + shop->scrollRow];
            equip = Equip_GetRecord(equipId);
            if (gSaveData.money >= equip->price) {
                shop->state = TRADE_STATE_ASK_BUY;
            } else {
                shop->state = TRADE_STATE_TOO_DEAR;
            }
        } else if (result == LIST_MOVED) {
            EquipShop_ShowEquipInfo(shop, sOpenEquipStock[shop->cursorRow + shop->scrollRow]);
            EquipShop_ShowParty(shop, sOpenEquipStock[shop->cursorRow + shop->scrollRow]);
            Shop_ShowItemList(shop, EQUIP_LIST_BUY);
        } else if (result == LIST_BACK) {
            EquipShop_ClosePartyWindow(shop);
            EquipShop_CloseEquipInfo(shop);
            Shop_CloseItemList(shop);
            EquipShop_RemoveParty(shop);
            Shop_ShowMenu(shop, MENU_BUY_SELL);
            Shop_ShowMessage(shop, TEXT_WHAT_TO_DO);
            shop->state = STATE_MENU;
        }
    } else if (state == TRADE_STATE_ASK_BUY) {
        equipId = sOpenEquipStock[shop->cursorRow + shop->scrollRow];
        name = Item_GetName((s16)equipId);
        TextInsert_SetText(0, name);
        equipId = sOpenEquipStock[shop->cursorRow + shop->scrollRow];
        equip = Equip_GetRecord(equipId);
        TextInsert_SetNumberWithFlags(1, equip->price, 6, NUMBER_MONEY);
        question = Text_Get(&gShopTexts, TEXT_ASK_BUY_FOR);
        yes = Text_Get(&gShopTexts, TEXT_BUY_YES);
        no = Text_Get(&gShopTexts, TEXT_BUY_NO);
        ChoiceBox_Open(DIALOG_QUESTION, question, yes, no, 11, 12, 15);
        shop->state = TRADE_STATE_ANSWER_BUY;
    } else if (state == TRADE_STATE_ANSWER_BUY) {
        answer = ChoiceBox_GetAnswer();
        if (answer != ANSWER_WAITING) {
            Dialog_Close();
            if (answer != ANSWER_YES) {
                shop->state = TRADE_STATE_BUY_LIST;
            } else {
                equipId = sOpenEquipStock[shop->cursorRow + shop->scrollRow];
                equip = Equip_GetRecord(equipId);
                shop->state = TRADE_STATE_BOUGHT;
                Money_Add(-(s32)equip->price);
                equipId = sOpenEquipStock[shop->cursorRow + shop->scrollRow];
                Bag_AddEquip(equipId);
                Shop_ShowMoney(shop, SHOP_KIND_EQUIP);
            }
        }
    } else if (state == TRADE_STATE_BOUGHT) {
        equipId = sOpenEquipStock[shop->cursorRow + shop->scrollRow];
        name = Item_GetName((s16)equipId);
        TextInsert_SetText(0, name);
        question = Text_Get(&gShopTexts, TEXT_BOUGHT);
        ChoiceBox_Open(DIALOG_NOTICE, question, 0, 0, 11, 12, 15);
        shop->state = TRADE_STATE_BOUGHT_WAIT;
    } else if (state == TRADE_STATE_BOUGHT_WAIT) {
        if (ChoiceBox_GetAnswer() != ANSWER_WAITING) {
            Dialog_Close();
            EquipShop_ClosePartyWindow(shop);
            EquipShop_CloseEquipInfo(shop);
            Shop_CloseItemList(shop);
            EquipShop_RemoveParty(shop);
            Shop_ShowMenu(shop, MENU_BUY_SELL);
            Shop_ShowMessage(shop, TEXT_WHAT_TO_DO);
            shop->state = STATE_MENU;
        }
    } else if (state == TRADE_STATE_TOO_DEAR) {
        question = Text_Get(&gShopTexts, TEXT_NOT_ENOUGH_MONEY);
        ChoiceBox_Open(DIALOG_NOTICE, question, 0, 0, 11, 12, 15);
        Sound_PlayEffect(SOUND_ERROR);
        shop->state = TRADE_STATE_TOO_DEAR_WAIT;
    } else if (state == TRADE_STATE_TOO_DEAR_WAIT) {
        if (ChoiceBox_GetAnswer() != ANSWER_WAITING) {
            Dialog_Close();
            shop->state = TRADE_STATE_BUY_LIST;
        }
    } else if (state == TRADE_STATE_OPEN_SELL_LIST) {
        shop->scrollRow = 0;
        shop->cursorRow = 0;
        Shop_ShowMessage(shop, TEXT_SELECT_EQUIP_TO_SELL);
        EquipShop_ShowEquipInfo(shop, gSaveData.equipment[shop->cursorRow + shop->scrollRow].kind);
        Shop_ShowItemList(shop, EQUIP_LIST_SELL);
        shop->state = TRADE_STATE_SELL_LIST;
    } else if (state == TRADE_STATE_SELL_LIST) {
        result = Shop_UpdateItemList(shop, EQUIP_LIST_SELL);
        if ((u32)result < MAX_EQUIPMENT) {
            shop->state = TRADE_STATE_ASK_SELL;
        } else if (result == LIST_MOVED) {
            EquipShop_ShowEquipInfo(shop, gSaveData.equipment[shop->cursorRow + shop->scrollRow].kind);
            Shop_ShowItemList(shop, EQUIP_LIST_SELL);
        } else if (result == LIST_BACK) {
            EquipShop_CloseEquipInfo(shop);
            Shop_CloseItemList(shop);
            Shop_ShowMenu(shop, MENU_BUY_SELL);
            Shop_ShowMessage(shop, TEXT_WHAT_TO_DO);
            shop->state = STATE_MENU;
        }
    } else if (state == TRADE_STATE_ASK_SELL) {
        name = Item_GetName((s16)gSaveData.equipment[shop->cursorRow + shop->scrollRow].kind);
        TextInsert_SetText(0, name);
        equip = Equip_GetRecord(gSaveData.equipment[shop->cursorRow + shop->scrollRow].kind);
        TextInsert_SetNumberWithFlags(1, equip->price / 2, 6, NUMBER_MONEY);
        question = Text_Get(&gShopTexts, TEXT_ASK_SELL_FOR);
        yes = Text_Get(&gShopTexts, TEXT_SELL_YES);
        no = Text_Get(&gShopTexts, TEXT_SELL_NO);
        ChoiceBox_Open(DIALOG_QUESTION, question, yes, no, 11, 12, 15);
        shop->state = TRADE_STATE_ANSWER_SELL;
    } else if (state == TRADE_STATE_ANSWER_SELL) {
        answer = ChoiceBox_GetAnswer();
        if (answer != ANSWER_WAITING) {
            Dialog_Close();
            if (answer != ANSWER_YES) {
                shop->state = TRADE_STATE_SELL_LIST;
            } else {
                equip = Equip_GetRecord(gSaveData.equipment[shop->cursorRow + shop->scrollRow].kind);
                soldPiece = gSaveData.equipment[shop->cursorRow + shop->scrollRow].id;
                shop->soldId = gSaveData.equipment[shop->cursorRow + shop->scrollRow].kind;
                shop->state = TRADE_STATE_SOLD;
                Money_Add(equip->price / 2);
                Bag_RemoveEquip(soldPiece);
                Shop_ShowMoney(shop, SHOP_KIND_EQUIP);
            }
        }
    } else if (state == TRADE_STATE_SOLD) {
        name = Item_GetName((s16)shop->soldId);
        TextInsert_SetText(0, name);
        question = Text_Get(&gShopTexts, TEXT_SOLD);
        ChoiceBox_Open(DIALOG_NOTICE, question, 0, 0, 11, 12, 15);
        shop->state = TRADE_STATE_SOLD_WAIT;
    } else if (state == TRADE_STATE_SOLD_WAIT) {
        if (ChoiceBox_GetAnswer() != ANSWER_WAITING) {
            Dialog_Close();
            EquipShop_CloseEquipInfo(shop);
            Shop_CloseItemList(shop);
            Shop_ShowMenu(shop, MENU_BUY_SELL);
            Shop_ShowMessage(shop, TEXT_WHAT_TO_DO);
            shop->state = STATE_MENU;
        }
    } else if (state == TRADE_STATE_NOTHING_TO_SELL) {
        question = Text_Get(&gShopTexts, TEXT_NOTHING_TO_SELL);
        ChoiceBox_Open(DIALOG_NOTICE, question, 0, 0, 11, 12, 15);
        Sound_PlayEffect(SOUND_ERROR);
        shop->state = TRADE_STATE_NOTHING_TO_SELL_WAIT;
    } else if (state == TRADE_STATE_NOTHING_TO_SELL_WAIT) {
        if (ChoiceBox_GetAnswer() != ANSWER_WAITING) {
            Dialog_Close();
            GoodsShop_CloseGoodsInfo(shop);
            GoodsShop_CloseSellList(shop);
            Shop_ShowMenu(shop, MENU_BUY_SELL);
            Shop_ShowMessage(shop, TEXT_WHAT_TO_DO);
            shop->state = STATE_MENU;
            shop->listStarted = 0;
        }
    } else if (state == TRADE_STATE_NO_ROOM) {
        question = Text_Get(&gShopTexts, TEXT_TOO_MUCH_EQUIPMENT);
        ChoiceBox_Open(DIALOG_NOTICE, question, 0, 0, 11, 12, 15);
        Sound_PlayEffect(SOUND_ERROR);
        shop->state = TRADE_STATE_NO_ROOM_WAIT;
    } else if (state == TRADE_STATE_NO_ROOM_WAIT) {
        if (ChoiceBox_GetAnswer() != ANSWER_WAITING) {
            Dialog_Close();
            GoodsShop_CloseGoodsInfo(shop);
            GoodsShop_CloseSellList(shop);
            Shop_ShowMenu(shop, MENU_BUY_SELL);
            Shop_ShowMessage(shop, TEXT_WHAT_TO_DO);
            shop->state = STATE_MENU;
            MenuSprites_Show(SPRITE_CURSOR_LEFT, 1);
            MenuSprites_Show(SPRITE_CURSOR_RIGHT, 1);
            MenuSprites_SetAnim(SPRITE_CURSOR_LEFT, CURSOR_LEFT);
            MenuSprites_SetAnim(SPRITE_CURSOR_RIGHT, CURSOR_RIGHT);
        }
    }

    MenuSprites_Update();
    return 0;
}

/* 0x022888A4 cursor, keys and touch of the first menu. Returns the chosen row, MENU_NOTHING while nothing is chosen.
 * The first call only shows the cursor. */
u8 Shop_UpdateMenu(Shop *shop)
{
    s32 touched;
    u8 action;
    u32 heldArea;

    if (shop->listStarted == 0) {
        MenuSprites_Show(SPRITE_CURSOR_LEFT, 1);
        MenuSprites_Show(SPRITE_CURSOR_RIGHT, 1);
        MenuSprites_SetAnim(SPRITE_CURSOR_LEFT, CURSOR_LEFT);
        MenuSprites_SetAnim(SPRITE_CURSOR_RIGHT, CURSOR_RIGHT);
        shop->listStarted = 1;
    } else if (shop->listStarted == 1) {
        MenuSprites_SetPos(SPRITE_CURSOR_LEFT, 16, shop->menuRow * 16 + 48);
        MenuSprites_SetPos(SPRITE_CURSOR_RIGHT, 48, shop->menuRow * 16 + 48);
        touched = TouchArea_Check(sShopMenuAreas, 5);
        action = TOUCH_NONE;
        if ((touched >> 8) != TOUCH_NONE) {
            action = (u8)(touched >> 8);
            if (action <= MENU_ROW_QUIT) {
                shop->menuRow = action;
                action = MENU_AREA_OK;
            }
        } else {
            heldArea = (u8)touched;
            if (heldArea != TOUCH_NONE) {
                action = heldArea;
                if (action <= MENU_ROW_QUIT) {
                    if (shop->menuRow != action) {
                        Sound_PlayEffect(SOUND_CURSOR);
                    }
                    shop->menuRow = action;
                }
                if (action == MENU_AREA_BACK) {
                    action = TOUCH_NONE;
                }
            } else if (Keys_Pressed() & KEY_A) {
                action = MENU_AREA_OK;
            } else if (Keys_Pressed() & KEY_B) {
                action = MENU_AREA_BACK;
            }
        }
        if (action == MENU_AREA_OK) {
            MenuSprites_SetAnim(SPRITE_CURSOR_LEFT, CURSOR_LEFT_CHOSEN);
            MenuSprites_SetAnim(SPRITE_CURSOR_RIGHT, CURSOR_RIGHT_CHOSEN);
            MenuSprites_SetPos(SPRITE_CURSOR_LEFT, 16, 255);        /* below the screen */
            MenuSprites_SetPos(SPRITE_CURSOR_RIGHT, 48, 255);
            MenuSprites_Show(SPRITE_CURSOR_LEFT, 0);
            MenuSprites_Show(SPRITE_CURSOR_RIGHT, 0);
            Sound_PlayEffect(SOUND_CONFIRM);
            return (u8)shop->menuRow;
        }
        if (action == MENU_AREA_BACK) {
            Sound_PlayEffect(SOUND_CANCEL);
            return MENU_ROW_QUIT;
        }
        if (Keys_Repeated() & KEY_UP) {
            if (shop->menuRow == 0) {
                shop->menuRow = MENU_ROWS;
            }
            shop->menuRow--;
            Sound_PlayEffect(SOUND_CURSOR);
        } else if (Keys_Repeated() & KEY_DOWN) {
            shop->menuRow++;
            if (shop->menuRow == MENU_ROWS) {
                shop->menuRow = 0;
            }
            Sound_PlayEffect(SOUND_CURSOR);
        }
    }
    return MENU_NOTHING;
}

/* 0x02288AB8 cursor, keys and touch of the farm list. Returns the chosen farm, LIST_BACK or LIST_NOTHING; shows the values of a
 * farm as soon as the cursor stands on it. */
u8 FarmShop_UpdateFarmList(Shop *shop)
{
    s32 farmCount;
    u8 oldFarm;
    s32 rowCount;
    u8 action;
    s32 area;
    s32 touched;

    farmCount = FarmShop_CountFarms();
    oldFarm = (u8)shop->farm;
    if (shop->listStarted == 0) {
        MenuSprites_Show(SPRITE_CURSOR_LEFT, 1);
        MenuSprites_Show(SPRITE_CURSOR_RIGHT, 1);
        MenuSprites_SetAnim(SPRITE_CURSOR_LEFT, CURSOR_LEFT);
        MenuSprites_SetAnim(SPRITE_CURSOR_RIGHT, CURSOR_RIGHT);
        shop->listStarted = 1;
    } else if (shop->listStarted == 1) {
        MenuSprites_SetPos(SPRITE_CURSOR_LEFT, 80, shop->farm * 16 + 64);
        MenuSprites_SetPos(SPRITE_CURSOR_RIGHT, 176, shop->farm * 16 + 64);
        rowCount = FarmShop_CountFarms();
        touched = TouchArea_Check(sFarmListAreas, 6);
        area = touched >> 8;
        action = TOUCH_NONE;
        if (area != TOUCH_NONE) {
            if (!(Keys_Held() & KEYS_UP_DOWN)) {
                action = (u8)area;
                if ((s32)action < rowCount) {
                    shop->farm = action;
                    action = FARM_AREA_OK;
                }
            }
        } else {
            area = (u8)touched;
            if (area != TOUCH_NONE) {
                if (!(Keys_Held() & KEYS_UP_DOWN)) {
                    action = (u8)area;
                    if ((s32)action > rowCount - 1) {
                        action = (u8)rowCount - 1;
                    }
                    if (action < MAX_FARMS) {
                        if (shop->farm != action) {
                            Sound_PlayEffect(SOUND_CURSOR);
                        }
                        shop->farm = action;
                    }
                    if (action == FARM_AREA_BACK) {
                        action = TOUCH_NONE;
                    }
                }
            } else if (Keys_Pressed() & KEY_A) {
                action = FARM_AREA_OK;
            } else if (Keys_Pressed() & KEY_B) {
                action = FARM_AREA_BACK;
            }
        }

        if (action == FARM_AREA_OK) {
            if (oldFarm == shop->farm) {
                Sound_PlayEffect(SOUND_CONFIRM);
                return (u8)shop->farm;
            }
        } else if (action == FARM_AREA_BACK) {
            Sound_PlayEffect(SOUND_CANCEL);
            return LIST_BACK;
        } else if (Keys_Repeated() & KEY_UP) {
            if (shop->farm == 0) {
                shop->farm = farmCount;
            }
            shop->farm--;
            Sound_PlayEffect(SOUND_CURSOR);
        } else if (Keys_Repeated() & KEY_DOWN) {
            shop->farm++;
            if (shop->farm == farmCount) {
                shop->farm = 0;
            }
            Sound_PlayEffect(SOUND_CURSOR);
        }

        if (oldFarm != shop->farm) {
            FarmShop_ShowFarmInfo(shop, (u8)shop->farm);
        }
    }
    return LIST_NOTHING;
}

/* 0x02288CDC cursor, keys and touch of the menu of one farm. Returns FARM_MENU_..., LIST_BACK or LIST_NOTHING. */
u8 FarmShop_UpdateFarmMenu(Shop *shop)
{
    s32 touched;
    u32 action;
    s32 tappedArea;
    u32 heldArea;

    if (shop->listStarted == 0) {
        MenuSprites_Show(SPRITE_CURSOR_LEFT, 1);
        MenuSprites_Show(SPRITE_CURSOR_RIGHT, 1);
        MenuSprites_SetAnim(SPRITE_CURSOR_LEFT, CURSOR_LEFT);
        MenuSprites_SetAnim(SPRITE_CURSOR_RIGHT, CURSOR_RIGHT);
        shop->listStarted = 1;
    } else if (shop->listStarted == 1) {
        MenuSprites_SetPos(SPRITE_CURSOR_LEFT, 56, shop->farmMenuRow * 16 + 64);
        MenuSprites_SetPos(SPRITE_CURSOR_RIGHT, 200, shop->farmMenuRow * 16 + 64);
        touched = TouchArea_Check(sFarmMenuAreas, 6);
        tappedArea = touched >> 8;
        action = TOUCH_NONE;
        if (tappedArea != TOUCH_NONE) {
            if (!(Keys_Held() & KEYS_UP_DOWN)) {
                action = (u8)tappedArea;
                if (action <= FARM_MENU_MEMORY) {
                    shop->farmMenuRow = action;
                    action = FARM_AREA_OK;
                }
            }
        } else {
            heldArea = (u8)touched;
            if (heldArea != TOUCH_NONE) {
                if (!(Keys_Held() & KEYS_UP_DOWN)) {
                    action = (u8)heldArea;
                    if (action < FARM_MENU_ROWS) {
                        if (shop->farmMenuRow != action) {
                            Sound_PlayEffect(SOUND_CURSOR);
                        }
                        shop->farmMenuRow = action;
                    }
                    if (action == FARM_AREA_BACK) {
                        action = TOUCH_NONE;
                    }
                }
            } else if (Keys_Pressed() & KEY_A) {
                action = FARM_AREA_OK;
            } else if (Keys_Pressed() & KEY_B) {
                action = FARM_AREA_BACK;
            }
        }
        if (action == FARM_AREA_OK) {
            Sound_PlayEffect(SOUND_CONFIRM);
            return (u8)shop->farmMenuRow;
        }
        if (action == FARM_AREA_BACK) {
            Sound_PlayEffect(SOUND_CANCEL);
            return LIST_BACK;
        }
        if (Keys_Repeated() & KEY_UP) {
            if (shop->farmMenuRow == 0) {
                shop->farmMenuRow = FARM_MENU_ROWS;
            }
            shop->farmMenuRow--;
            Sound_PlayEffect(SOUND_CURSOR);
        } else if (Keys_Repeated() & KEY_DOWN) {
            shop->farmMenuRow++;
            if (shop->farmMenuRow == FARM_MENU_ROWS) {
                shop->farmMenuRow = 0;
            }
            Sound_PlayEffect(SOUND_CURSOR);
        }
    }
    return LIST_NOTHING;
}

/* 0x02288EB8 cursor, scroll bar, keys and touch of the list of BGM boards. Returns the chosen row of sBgmBoards, LIST_MOVED,
 * LIST_BACK or LIST_NOTHING. A board that the farm has already cannot be chosen. */
u8 FarmShop_UpdateBgmList(Shop *shop)
{
    u8 count;
    u8 i;
    u8 maxScroll;
    u8 oldRow;
    s32 touched;
    u32 touchX;
    u32 touchY;
    u8 action;
    s32 areaOrStep;             /* a touch area; before that the height of one step of the scroll bar */

    count = 0;
    for (i = 0; i < 8; i++) {
        if (sBgmBoards[i] != 0) {
            count++;
        }
    }
    if (count > LIST_ROWS) {
        maxScroll = count - LIST_ROWS;
    } else {
        maxScroll = 0;
    }
    oldRow = shop->cursorRow + shop->scrollRow;
    if (shop->listStarted == 0) {
        MenuSprites_Show(SPRITE_CURSOR_LEFT, 1);
        MenuSprites_Show(SPRITE_CURSOR_RIGHT, 1);
        MenuSprites_SetAnim(SPRITE_CURSOR_LEFT, CURSOR_LEFT);
        MenuSprites_SetAnim(SPRITE_CURSOR_RIGHT, CURSOR_RIGHT);
        shop->listStarted = 1;
    } else if (shop->listStarted == 1) {
        MenuSprites_SetPos(SPRITE_CURSOR_LEFT, 72, shop->cursorRow * 16 + 48);
        MenuSprites_SetPos(SPRITE_CURSOR_RIGHT, 216, shop->cursorRow * 16 + 48);
        if (Touch_IsHeld() != 0) {
            touchX = Touch_GetX();
            touchY = Touch_GetY();
            if (touchX > 232 && touchX <= 248 && touchY > 40 && touchY <= 156 && maxScroll != 0) {
                areaOrStep = 100 / (maxScroll + 1);
                shop->scrollRow = (u16)(touchY - 40) / areaOrStep;
                if (shop->scrollRow > maxScroll) {
                    shop->scrollRow = maxScroll;
                }
            }
        }
        touched = TouchArea_Check(sBgmListAreas, 8);
        areaOrStep = touched >> 8;
        action = TOUCH_NONE;
        if (areaOrStep != TOUCH_NONE) {
            if (!(Keys_Held() & KEYS_ALL_DIRECTIONS)) {
                action = (u8)areaOrStep;
                if (action <= LIST_ROWS - 1) {
                    shop->cursorRow = action;
                    action = LIST_AREA_OK;
                }
            }
        } else {
            areaOrStep = (u8)touched;
            if (areaOrStep != TOUCH_NONE) {
                if (!(Keys_Held() & KEYS_ALL_DIRECTIONS)) {
                    action = areaOrStep;
                    if (action < LIST_ROWS) {
                        if (shop->cursorRow != action) {
                            Sound_PlayEffect(SOUND_CURSOR);
                        }
                        shop->cursorRow = action;
                    }
                    if (action == LIST_AREA_BACK) {
                        action = TOUCH_NONE;
                    }
                }
            } else if (Keys_Pressed() & KEY_A) {
                action = LIST_AREA_OK;
            } else if (Keys_Pressed() & KEY_B) {
                action = LIST_AREA_BACK;
            }
        }
        if (action == LIST_AREA_OK) {
            if (oldRow == shop->cursorRow + shop->scrollRow) {
                SaveFarm *farm = &gSaveData.farms[shop->farm];

                if (farm->bgmBoards & (1 << sBgmBoards[shop->cursorRow + shop->scrollRow])) {
                    Sound_PlayEffect(SOUND_ERROR);
                    return LIST_NOTHING;
                }
                Sound_PlayEffect(SOUND_CONFIRM);
                return (u8)(shop->cursorRow + shop->scrollRow);
            }
        } else if (action == LIST_AREA_BACK) {
            Sound_PlayEffect(SOUND_CANCEL);
            return LIST_BACK;
        } else if (Keys_Repeated() & KEY_UP) {
            if (shop->cursorRow == 0) {
                if (shop->scrollRow == 0) {
                    shop->cursorRow = LIST_ROWS;
                    shop->scrollRow = maxScroll;
                } else {
                    shop->scrollRow--;
                    shop->cursorRow = 1;
                }
            }
            shop->cursorRow--;
            Sound_PlayEffect(SOUND_CURSOR);
        } else if (Keys_Repeated() & KEY_DOWN) {
            shop->cursorRow++;
            if (shop->cursorRow == LIST_ROWS) {
                if (shop->scrollRow >= maxScroll) {
                    shop->cursorRow = 0;
                    shop->scrollRow = 0;
                } else {
                    shop->scrollRow++;
                    shop->cursorRow = LIST_ROWS - 1;
                }
            }
            Sound_PlayEffect(SOUND_CURSOR);
        } else if (Keys_Repeated() & KEY_LEFT) {
            if (shop->scrollRow < LIST_ROWS) {
                if (shop->scrollRow != 0) {
                    shop->scrollRow = 0;
                    Sound_PlayEffect(SOUND_CURSOR);
                }
            } else {
                shop->scrollRow -= LIST_ROWS;
                Sound_PlayEffect(SOUND_CURSOR);
            }
        } else if (Keys_Repeated() & KEY_RIGHT) {
            if (shop->scrollRow < maxScroll - LIST_ROWS) {
                shop->scrollRow += LIST_ROWS;
                Sound_PlayEffect(SOUND_CURSOR);
            } else if (shop->scrollRow != maxScroll) {
                shop->scrollRow = maxScroll;
                Sound_PlayEffect(SOUND_CURSOR);
            }
        }
        if (oldRow != shop->cursorRow + shop->scrollRow) {
            return LIST_MOVED;
        }
    }
    return LIST_NOTHING;
}

/* 0x0228929C the same for the list of terrain boards (sTerrainBoards). */
u8 FarmShop_UpdateTerrainList(Shop *shop)
{
    u8 count;
    u8 i;
    u8 maxScroll;
    u8 oldRow;
    s32 touched;
    u32 touchX;
    u32 touchY;
    u8 action;
    s32 areaOrStep;             /* as in FarmShop_UpdateBgmList */

    count = 0;
    for (i = 0; i < 16; i++) {
        if (sTerrainBoards[i] != 0) {
            count++;
        }
    }
    if (count > LIST_ROWS) {
        maxScroll = count - LIST_ROWS;
    } else {
        maxScroll = 0;
    }
    oldRow = shop->cursorRow + shop->scrollRow;
    if (shop->listStarted == 0) {
        MenuSprites_Show(SPRITE_CURSOR_LEFT, 1);
        MenuSprites_Show(SPRITE_CURSOR_RIGHT, 1);
        MenuSprites_SetAnim(SPRITE_CURSOR_LEFT, CURSOR_LEFT);
        MenuSprites_SetAnim(SPRITE_CURSOR_RIGHT, CURSOR_RIGHT);
        shop->listStarted = 1;
    } else if (shop->listStarted == 1) {
        MenuSprites_SetPos(SPRITE_CURSOR_LEFT, 72, shop->cursorRow * 16 + 48);
        MenuSprites_SetPos(SPRITE_CURSOR_RIGHT, 216, shop->cursorRow * 16 + 48);
        if (Touch_IsHeld() != 0) {
            touchX = Touch_GetX();
            touchY = Touch_GetY();
            if (touchX > 232 && touchX <= 248 && touchY > 40 && touchY <= 156 && maxScroll != 0) {
                areaOrStep = 100 / (maxScroll + 1);
                shop->scrollRow = (u16)(touchY - 40) / areaOrStep;
                if (shop->scrollRow > maxScroll) {
                    shop->scrollRow = maxScroll;
                }
            }
        }
        touched = TouchArea_Check(sTerrainListAreas, 8);
        areaOrStep = touched >> 8;
        action = TOUCH_NONE;
        if (areaOrStep != TOUCH_NONE) {
            if (!(Keys_Held() & KEYS_ALL_DIRECTIONS)) {
                action = (u8)areaOrStep;
                if (action <= LIST_ROWS - 1) {
                    shop->cursorRow = action;
                    action = LIST_AREA_OK;
                }
            }
        } else {
            areaOrStep = (u8)touched;
            if (areaOrStep != TOUCH_NONE) {
                if (!(Keys_Held() & KEYS_ALL_DIRECTIONS)) {
                    action = areaOrStep;
                    if (action < LIST_ROWS) {
                        if (shop->cursorRow != action) {
                            Sound_PlayEffect(SOUND_CURSOR);
                        }
                        shop->cursorRow = action;
                    }
                    if (action == LIST_AREA_BACK) {
                        action = TOUCH_NONE;
                    }
                }
            } else if (Keys_Pressed() & KEY_A) {
                action = LIST_AREA_OK;
            } else if (Keys_Pressed() & KEY_B) {
                action = LIST_AREA_BACK;
            }
        }
        if (action == LIST_AREA_OK) {
            if (oldRow == shop->cursorRow + shop->scrollRow) {
                SaveFarm *farm = &gSaveData.farms[shop->farm];

                if (farm->terrainBoards & (1 << sTerrainBoards[shop->cursorRow + shop->scrollRow])) {
                    Sound_PlayEffect(SOUND_ERROR);
                    return LIST_NOTHING;
                }
                Sound_PlayEffect(SOUND_CONFIRM);
                return (u8)(shop->cursorRow + shop->scrollRow);
            }
        } else if (action == LIST_AREA_BACK) {
            Sound_PlayEffect(SOUND_CANCEL);
            return LIST_BACK;
        } else if (Keys_Repeated() & KEY_UP) {
            if (shop->cursorRow == 0) {
                if (shop->scrollRow == 0) {
                    shop->cursorRow = LIST_ROWS;
                    shop->scrollRow = maxScroll;
                } else {
                    shop->scrollRow--;
                    shop->cursorRow = 1;
                }
            }
            shop->cursorRow--;
            Sound_PlayEffect(SOUND_CURSOR);
        } else if (Keys_Repeated() & KEY_DOWN) {
            shop->cursorRow++;
            if (shop->cursorRow == LIST_ROWS) {
                if (shop->scrollRow >= maxScroll) {
                    shop->cursorRow = 0;
                    shop->scrollRow = 0;
                } else {
                    shop->scrollRow++;
                    shop->cursorRow = LIST_ROWS - 1;
                }
            }
            Sound_PlayEffect(SOUND_CURSOR);
        } else if (Keys_Repeated() & KEY_LEFT) {
            if (shop->scrollRow < LIST_ROWS) {
                if (shop->scrollRow != 0) {
                    shop->scrollRow = 0;
                    Sound_PlayEffect(SOUND_CURSOR);
                }
            } else {
                shop->scrollRow -= LIST_ROWS;
                Sound_PlayEffect(SOUND_CURSOR);
            }
        } else if (Keys_Repeated() & KEY_RIGHT) {
            if (shop->scrollRow < maxScroll - LIST_ROWS) {
                shop->scrollRow += LIST_ROWS;
                Sound_PlayEffect(SOUND_CURSOR);
            } else if (shop->scrollRow != maxScroll) {
                shop->scrollRow = maxScroll;
                Sound_PlayEffect(SOUND_CURSOR);
            }
        }
        if (oldRow != shop->cursorRow + shop->scrollRow) {
            return LIST_MOVED;
        }
    }
    return LIST_NOTHING;
}

/* 0x02289680 the same for a list of farm goods: the shop's (GOODS_LIST_BUY) or the player's (GOODS_LIST_SELL). */
u8 GoodsShop_UpdateList(Shop *shop, s32 mode)
{
    u8 count;
    u8 visibleRows;
    u8 i;
    u8 maxScroll;
    u8 oldRow;
    s32 touched;
    u32 touchX;
    u32 touchY;
    u8 action;
    s32 areaOrStep;             /* as in FarmShop_UpdateBgmList */

    count = 0;
    if (mode == GOODS_LIST_BUY) {
        for (i = 0; i < STOCK_SIZE; i++) {
            if (sOpenGoodsStock[i] != STOCK_END) {
                count++;
            }
        }
    } else {
        for (i = 0; i < MAX_GOODS; i++) {
            if (gSaveData.farmGoods[i].id != 0) {
                count++;
            }
        }
    }
    if (count > LIST_ROWS) {
        maxScroll = count - LIST_ROWS;
    } else {
        maxScroll = 0;
    }
    visibleRows = count;
    if (count > LIST_ROWS) {
        visibleRows = LIST_ROWS;
    }
    oldRow = shop->cursorRow + shop->scrollRow;
    if (shop->listStarted == 0) {
        MenuSprites_Show(SPRITE_CURSOR_LEFT, 1);
        MenuSprites_Show(SPRITE_CURSOR_RIGHT, 1);
        MenuSprites_SetAnim(SPRITE_CURSOR_LEFT, CURSOR_LEFT);
        MenuSprites_SetAnim(SPRITE_CURSOR_RIGHT, CURSOR_RIGHT);
        shop->listStarted = 1;
    } else if (shop->listStarted == 1) {
        MenuSprites_SetPos(SPRITE_CURSOR_LEFT, 72, shop->cursorRow * 16 + 48);
        MenuSprites_SetPos(SPRITE_CURSOR_RIGHT, 216, shop->cursorRow * 16 + 48);
        if (Touch_IsHeld() != 0) {
            touchX = Touch_GetX();
            touchY = Touch_GetY();
            if (touchX > 232 && touchX <= 248 && touchY > 40 && touchY <= 156 && maxScroll != 0) {
                areaOrStep = 100 / (maxScroll + 1);
                shop->scrollRow = (u16)(touchY - 40) / areaOrStep;
                if (shop->scrollRow > maxScroll) {
                    shop->scrollRow = maxScroll;
                }
            }
        }
        touched = TouchArea_Check(sGoodsListAreas, 8);
        areaOrStep = touched >> 8;
        action = TOUCH_NONE;
        if (areaOrStep != TOUCH_NONE) {
            if (!(Keys_Held() & KEYS_ALL_DIRECTIONS)) {
                action = (u8)areaOrStep;
                if (action < visibleRows) {
                    shop->cursorRow = action;
                    action = LIST_AREA_OK;
                }
            }
        } else {
            areaOrStep = (u8)touched;
            if (areaOrStep != TOUCH_NONE) {
                if (!(Keys_Held() & KEYS_ALL_DIRECTIONS)) {
                    action = areaOrStep;
                    if (action < visibleRows) {
                        if (shop->cursorRow != action) {
                            Sound_PlayEffect(SOUND_CURSOR);
                        }
                        shop->cursorRow = action;
                    }
                    if (action == LIST_AREA_BACK) {
                        action = TOUCH_NONE;
                    }
                }
            } else if (Keys_Pressed() & KEY_A) {
                action = LIST_AREA_OK;
            } else if (Keys_Pressed() & KEY_B) {
                action = LIST_AREA_BACK;
            }
        }
        if (action == LIST_AREA_OK) {
            if (oldRow == shop->cursorRow + shop->scrollRow) {
                Sound_PlayEffect(SOUND_CONFIRM);
                return (u8)(shop->cursorRow + shop->scrollRow);
            }
        } else if (action == LIST_AREA_BACK) {
            Sound_PlayEffect(SOUND_CANCEL);
            return LIST_BACK;
        } else if (Keys_Repeated() & KEY_UP) {
            if (shop->cursorRow == 0) {
                if (shop->scrollRow == 0) {
                    shop->cursorRow = visibleRows;
                    shop->scrollRow = maxScroll;
                } else {
                    shop->scrollRow--;
                    shop->cursorRow = 1;
                }
            }
            shop->cursorRow--;
            Sound_PlayEffect(SOUND_CURSOR);
        } else if (Keys_Repeated() & KEY_DOWN) {
            shop->cursorRow++;
            if (shop->cursorRow == visibleRows) {
                if (shop->scrollRow >= maxScroll) {
                    shop->cursorRow = 0;
                    shop->scrollRow = 0;
                } else {
                    shop->scrollRow++;
                    shop->cursorRow = visibleRows - 1;
                }
            }
            Sound_PlayEffect(SOUND_CURSOR);
        } else if (Keys_Repeated() & KEY_LEFT) {
            if (shop->scrollRow < LIST_ROWS) {
                if (shop->scrollRow != 0) {
                    shop->scrollRow = 0;
                    Sound_PlayEffect(SOUND_CURSOR);
                }
            } else {
                shop->scrollRow -= LIST_ROWS;
                Sound_PlayEffect(SOUND_CURSOR);
            }
        } else if (Keys_Repeated() & KEY_RIGHT) {
            if (shop->scrollRow < maxScroll - LIST_ROWS) {
                shop->scrollRow += LIST_ROWS;
                Sound_PlayEffect(SOUND_CURSOR);
            } else if (shop->scrollRow != maxScroll) {
                shop->scrollRow = maxScroll;
                Sound_PlayEffect(SOUND_CURSOR);
            }
        }
        if (oldRow != shop->cursorRow + shop->scrollRow) {
            return LIST_MOVED;
        }
    }
    return LIST_NOTHING;
}

/* 0x02289A78 the same for the lists of items and of equipment (ITEM_LIST_..., EQUIP_LIST_...). */
u8 Shop_UpdateItemList(Shop *shop, s32 mode)
{
    u8 count;
    u8 visibleRows;
    u8 i;
    u8 maxScroll;
    u8 oldRow;
    s32 touched;
    u32 touchX;
    u32 touchY;
    u8 action;
    s32 areaOrStep;             /* as in FarmShop_UpdateBgmList */

    count = 0;
    if (mode == ITEM_LIST_BUY) {
        for (i = 0; i < STOCK_SIZE; i++) {
            if (sOpenItemStock[i] != STOCK_END) {
                count++;
            }
        }
    } else if (mode == ITEM_LIST_SELL) {
        for (i = 0; i < MAX_STACKS; i++) {
            if (gSaveData.itemStacks[i].instanceId != 0) {
                count++;
            }
        }
    } else if (mode == EQUIP_LIST_BUY) {
        for (i = 0; i < STOCK_SIZE; i++) {
            if (sOpenEquipStock[i] != STOCK_END) {
                count++;
            }
        }
    } else if (mode == EQUIP_LIST_SELL) {
        for (i = 0; i < MAX_EQUIPMENT; i++) {
            if (gSaveData.equipment[i].id != 0) {
                count++;
            }
        }
    }
    if (count > LIST_ROWS) {
        maxScroll = count - LIST_ROWS;
    } else {
        maxScroll = 0;
    }
    visibleRows = count;
    if (count > LIST_ROWS) {
        visibleRows = LIST_ROWS;
    }
    oldRow = shop->cursorRow + shop->scrollRow;
    if (shop->listStarted == 0) {
        MenuSprites_Show(SPRITE_CURSOR_LEFT, 1);
        MenuSprites_Show(SPRITE_CURSOR_RIGHT, 1);
        MenuSprites_SetAnim(SPRITE_CURSOR_LEFT, CURSOR_LEFT);
        MenuSprites_SetAnim(SPRITE_CURSOR_RIGHT, CURSOR_RIGHT);
        shop->listStarted = 1;
    } else if (shop->listStarted == 1) {
        MenuSprites_SetPos(SPRITE_CURSOR_LEFT, 72, shop->cursorRow * 16 + 48);
        MenuSprites_SetPos(SPRITE_CURSOR_RIGHT, 216, shop->cursorRow * 16 + 48);
        if (Touch_IsHeld() != 0) {
            touchX = Touch_GetX();
            touchY = Touch_GetY();
            if (touchX > 232 && touchX <= 248 && touchY > 40 && touchY <= 156 && maxScroll != 0) {
                areaOrStep = 100 / (maxScroll + 1);
                shop->scrollRow = (u16)(touchY - 40) / areaOrStep;
                if (shop->scrollRow > maxScroll) {
                    shop->scrollRow = maxScroll;
                }
            }
        }
        touched = TouchArea_Check(sItemListAreas, 8);
        areaOrStep = touched >> 8;
        action = TOUCH_NONE;
        if (areaOrStep != TOUCH_NONE) {
            if (!(Keys_Held() & KEYS_ALL_DIRECTIONS)) {
                action = (u8)areaOrStep;
                if (action < visibleRows) {
                    shop->cursorRow = action;
                    action = LIST_AREA_OK;
                }
            }
        } else {
            areaOrStep = (u8)touched;
            if (areaOrStep != TOUCH_NONE) {
                if (!(Keys_Held() & KEYS_ALL_DIRECTIONS)) {
                    action = areaOrStep;
                    if (action < visibleRows) {
                        if (shop->cursorRow != action) {
                            Sound_PlayEffect(SOUND_CURSOR);
                        }
                        shop->cursorRow = action;
                    }
                    if (action == LIST_AREA_BACK) {
                        action = TOUCH_NONE;
                    }
                }
            } else if (Keys_Pressed() & KEY_A) {
                action = LIST_AREA_OK;
            } else if (Keys_Pressed() & KEY_B) {
                action = LIST_AREA_BACK;
            }
        }
        if (action == LIST_AREA_OK) {
            if (oldRow == shop->cursorRow + shop->scrollRow) {
                Sound_PlayEffect(SOUND_CONFIRM);
                return (u8)(shop->cursorRow + shop->scrollRow);
            }
        } else if (action == LIST_AREA_BACK) {
            Sound_PlayEffect(SOUND_CANCEL);
            return LIST_BACK;
        } else if (Keys_Repeated() & KEY_UP) {
            if (shop->cursorRow == 0) {
                if (shop->scrollRow == 0) {
                    shop->cursorRow = visibleRows;
                    shop->scrollRow = maxScroll;
                } else {
                    shop->scrollRow--;
                    shop->cursorRow = 1;
                }
            }
            shop->cursorRow--;
            Sound_PlayEffect(SOUND_CURSOR);
        } else if (Keys_Repeated() & KEY_DOWN) {
            shop->cursorRow++;
            if (shop->cursorRow == visibleRows) {
                if (shop->scrollRow >= maxScroll) {
                    shop->cursorRow = 0;
                    shop->scrollRow = 0;
                } else {
                    shop->scrollRow++;
                    shop->cursorRow = visibleRows - 1;
                }
            }
            Sound_PlayEffect(SOUND_CURSOR);
        } else if (Keys_Repeated() & KEY_LEFT) {
            if (shop->scrollRow < LIST_ROWS) {
                if (shop->scrollRow != 0) {
                    shop->scrollRow = 0;
                    Sound_PlayEffect(SOUND_CURSOR);
                }
            } else {
                shop->scrollRow -= LIST_ROWS;
                Sound_PlayEffect(SOUND_CURSOR);
            }
        } else if (Keys_Repeated() & KEY_RIGHT) {
            if (shop->scrollRow < maxScroll - LIST_ROWS) {
                shop->scrollRow += LIST_ROWS;
                Sound_PlayEffect(SOUND_CURSOR);
            } else if (shop->scrollRow != maxScroll) {
                shop->scrollRow = maxScroll;
                Sound_PlayEffect(SOUND_CURSOR);
            }
        }
        if (oldRow != shop->cursorRow + shop->scrollRow) {
            return LIST_MOVED;
        }
    }
    return LIST_NOTHING;
}

/* 0x02289EF8 takes sold items off their stack; an empty stack leaves the bag and the ones behind it move up.
 * Returns 0, -1 when the stack is too small, -2 when there is none. */
s32 ItemShop_RemoveItems(u16 itemId, s32 amount)
{
    BagStack *stacks = gSaveData.itemStacks;
    u16 i;
    BagStack *stack;

    for (i = 0; i < MAX_STACKS; i++) {
        if (stacks[i].instanceId != 0) {
            stack = &stacks[i];
            if (itemId == stack->id) {
                if (stack->count < amount) {
                    return -1;
                }
                stacks[i].count -= amount;
                /* goto: in the ROM the end of the search falls into the -2 without a test */
                goto stackFound;
            }
        }
    }
    return -2;

stackFound:
    if (stack->count == 0) {
        for (; i < MAX_STACKS - 1; i++) {
            __memcpy(&stacks[i], &stacks[i + 1], sizeof(BagStack));
        }
        __builtin__clear(&stacks[MAX_STACKS - 1].id, sizeof(stacks[MAX_STACKS - 1].id));
        __builtin__clear(&stacks[MAX_STACKS - 1].instanceId, sizeof(stacks[MAX_STACKS - 1].instanceId));
        __builtin__clear(&stacks[MAX_STACKS - 1].count, sizeof(stacks[MAX_STACKS - 1].count));
        stacks[MAX_STACKS - 1].id = NO_ITEM;
    }
    return 0;
}

/* 0x02289FFC how many of an item the player has. */
u8 ItemShop_CountItems(u16 itemId)
{
    u16 i;

    for (i = 0; i < MAX_STACKS; i++) {
        if (itemId == gSaveData.itemStacks[i].id) {
            return gSaveData.itemStacks[i].count;
        }
    }
    return 0;
}

/* 0x0228A050 writes one of the shop's texts into the window on the upper left. */
void Shop_ShowMessage(Shop *shop, s32 text)
{
    WindowSetup setup;
    u32 window = WINDOW_MESSAGE;
    s32 palette = 0;

    if ((shop->openWindows & (1 << WINDOW_MESSAGE)) == 0) {
        shop->openWindows |= 1 << WINDOW_MESSAGE;
        shop->windowGraphics[window] = WindowGraphic_LoadSub(GRAPHIC_UPPER_PANEL, -1, (s8)palette);
        setup.flags = WINDOW_SUB;
        setup.x = 1;
        setup.y = 2;
        setup.graphic = shop->windowGraphics[window];
        setup.graphicX = 50;
        setup.graphicY = 48;
        setup.width = 10;
        setup.height = 8;
        setup.frameFill = 0;
        setup.textFill = 0;
        setup.textTiles = 48;
        setup.frameTiles = 0;
        setup.objTiles = NO_TILES;
        setup.callback = 0;
        shop->windows[window] = Window_Open(&setup);
    }
    Window_FillText(shop->windows[window], WINDOW_ALL, WINDOW_ALL, WINDOW_ALL, WINDOW_ALL, WINDOW_FILL);
    Window_DrawText(shop->windows[window], 1, 1, 8, 6, Text_Get(&gShopTexts, text), 0, SHOP_FONT, DRAW_UPPER);
}

/* 0x0228A178 closes the window of Shop_ShowMessage. */
void Shop_CloseMessage(Shop *shop)
{
    if ((shop->openWindows & (1 << WINDOW_MESSAGE)) == 0) {
        return;
    }
    shop->openWindows &= ~(1 << WINDOW_MESSAGE);
    Window_FillText(shop->windows[WINDOW_MESSAGE], WINDOW_ALL, WINDOW_ALL, WINDOW_ALL, WINDOW_ALL, WINDOW_FILL);
    Graphic_Release(shop->windowGraphics[WINDOW_MESSAGE]);
    Window_Close(shop->windows[WINDOW_MESSAGE]);
}

/* 0x0228A1D4 draws the first menu: Buy, Modify, Quit (MENU_BUY_MODIFY) or Buy, Sell, Quit (MENU_BUY_SELL). */
void Shop_ShowMenu(Shop *shop, s32 mode)
{
    WindowSetup setup;
    u32 window = WINDOW_MENU;
    s32 palette = 0;

    if ((shop->openWindows & (1 << WINDOW_MENU)) == 0) {
        shop->openWindows |= 1 << WINDOW_MENU;
        shop->windowGraphics[window] = WindowGraphic_LoadMain(GRAPHIC_SHOP_PARTS, -1, (s8)palette);
        setup.flags = 0;
        setup.x = 0;
        setup.y = 5;
        setup.graphic = shop->windowGraphics[window];
        setup.graphicX = 0;
        setup.graphicY = 5;
        setup.width = 8;
        setup.height = 10;
        setup.frameFill = 0;
        setup.textFill = 0;
        setup.textTiles = NO_TILES;
        setup.frameTiles = 160;
        setup.objTiles = NO_TILES;
        setup.callback = 0;
        shop->windows[window] = Window_Open(&setup);
    }
    Window_FillText(shop->windows[window], WINDOW_ALL, WINDOW_ALL, WINDOW_ALL, WINDOW_ALL, WINDOW_FILL);

    if (mode == MENU_BUY_MODIFY) {
        Window_DrawFrameTextColored(shop->windows[window], 2, 1, 5, 2, Text_Get(&gShopTexts, TEXT_MENU_BUY_FARM), 10, 2, 3,
            SHOP_FONT, DRAW_NORMAL);
        Window_DrawFrameTextColored(shop->windows[window], 2, 3, 5, 2, Text_Get(&gShopTexts, TEXT_MENU_MODIFY), 26, 2, 3,
            SHOP_FONT, DRAW_NORMAL);
        Window_DrawFrameTextColored(shop->windows[window], 2, 5, 5, 2, Text_Get(&gShopTexts, TEXT_MENU_QUIT), 42, 2, 3,
            SHOP_FONT, DRAW_NORMAL);
    } else if (mode == MENU_BUY_SELL) {
        Window_DrawFrameTextColored(shop->windows[window], 2, 1, 5, 2, Text_Get(&gShopTexts, TEXT_MENU_BUY), 10, 2, 3,
            SHOP_FONT, DRAW_NORMAL);
        Window_DrawFrameTextColored(shop->windows[window], 2, 3, 5, 2, Text_Get(&gShopTexts, TEXT_MENU_SELL), 26, 2, 3,
            SHOP_FONT, DRAW_NORMAL);
        Window_DrawFrameTextColored(shop->windows[window], 2, 5, 5, 2, Text_Get(&gShopTexts, TEXT_MENU_QUIT), 42, 2, 3,
            SHOP_FONT, DRAW_NORMAL);
    }
}

/* 0x0228A490 closes the window of Shop_ShowMenu. */
void Shop_CloseMenu(Shop *shop)
{
    if ((shop->openWindows & (1 << WINDOW_MENU)) == 0) {
        return;
    }
    shop->openWindows &= ~(1 << WINDOW_MENU);
    Window_FillText(shop->windows[WINDOW_MENU], WINDOW_ALL, WINDOW_ALL, WINDOW_ALL, WINDOW_ALL, WINDOW_FILL);
    Graphic_Release(shop->windowGraphics[WINDOW_MENU]);
    Window_Close(shop->windows[WINDOW_MENU]);
}

/* 0x0228A4EC draws the bar at the top of the lower screen: the title of the kind of shop and the player's money. */
void Shop_ShowMoney(Shop *shop, s32 kind)
{
    WindowSetup setup;
    u16 moneyText[10];
    u32 window = WINDOW_MONEY;
    s32 palette = 0;

    if ((shop->openWindows & (1 << WINDOW_MONEY)) == 0) {
        shop->openWindows |= 1 << WINDOW_MONEY;
        shop->windowGraphics[window] = WindowGraphic_LoadMain(GRAPHIC_SHOP_PARTS, -1, (s8)palette);
        setup.flags = 0;
        setup.x = 0;
        setup.y = 0;
        setup.graphic = shop->windowGraphics[window];
        setup.graphicX = 0;
        setup.graphicY = 0;
        setup.width = SCREEN_TILES_X;
        setup.height = 5;
        setup.frameFill = 0;
        setup.textFill = 0;
        setup.textTiles = NO_TILES;
        setup.frameTiles = 320;
        setup.objTiles = NO_TILES;
        setup.callback = 0;
        shop->windows[window] = Window_Open(&setup);
    }
    Window_FillText(shop->windows[window], WINDOW_ALL, WINDOW_ALL, WINDOW_ALL, WINDOW_ALL, WINDOW_FILL);

    if (kind == SHOP_KIND_FARM) {
        MenuSprites_Show(SPRITE_TITLE, 1);
        MenuSprites_SetAnim(SPRITE_TITLE, TITLE_FARM);
    } else if (kind == SHOP_KIND_GOODS) {
        MenuSprites_Show(SPRITE_TITLE, 1);
        MenuSprites_SetAnim(SPRITE_TITLE, TITLE_GOODS);
    } else if (kind == SHOP_KIND_ITEMS) {
        MenuSprites_Show(SPRITE_TITLE, 1);
        MenuSprites_SetAnim(SPRITE_TITLE, TITLE_ITEMS);
    } else if (kind == SHOP_KIND_EQUIP) {
        MenuSprites_Show(SPRITE_TITLE, 1);
        MenuSprites_SetAnim(SPRITE_TITLE, TITLE_EQUIP);
    }

    Window_DrawFrameTextColored(shop->windows[window], 18, 2, 6, 2, Text_Get(&gShopTexts, TEXT_MONEY), 0, palette + 1, 12,
        SHOP_FONT, DRAW_NORMAL);
    Text_FromNumber(gSaveData.money, 7, moneyText, 0);
    moneyText[7] = LETTER_MONEY;
    moneyText[8] = LETTER_END;
    Window_DrawFrameTextColored(shop->windows[window], 23, 2, 8, 2, moneyText, 87, palette + 1, 12, SHOP_FONT, DRAW_NORMAL);
}

/* 0x0228A714 closes the bar of Shop_ShowMoney and hides the title. */
void Shop_CloseMoney(Shop *shop, s32 kind)
{
    if ((shop->openWindows & (1 << WINDOW_MONEY)) == 0) {
        return;
    }
    if (kind == SHOP_KIND_FARM) {
        MenuSprites_Show(SPRITE_TITLE, 0);
    } else if (kind == SHOP_KIND_GOODS) {
        MenuSprites_Show(SPRITE_TITLE, 0);
    } else if (kind == SHOP_KIND_ITEMS) {
        MenuSprites_Show(SPRITE_TITLE, 0);
    } else if (kind == SHOP_KIND_EQUIP) {
        MenuSprites_Show(SPRITE_TITLE, 0);
    }
    shop->openWindows &= ~(1 << WINDOW_MONEY);
    Window_FillText(shop->windows[WINDOW_MONEY], WINDOW_ALL, WINDOW_ALL, WINDOW_ALL, WINDOW_ALL, WINDOW_FILL);
    Graphic_Release(shop->windowGraphics[WINDOW_MONEY]);
    Window_Close(shop->windows[WINDOW_MONEY]);
}

/* 0x0228A7D0 draws the names of the player's farms. */
void FarmShop_ShowFarmList(Shop *shop)
{
    WindowSetup setup;
    u32 i;
    u32 y;

    if ((shop->openWindows & (1 << WINDOW_FARM_LIST)) == 0) {
        shop->openWindows |= 1 << WINDOW_FARM_LIST;
        shop->windowGraphics[WINDOW_FARM_LIST] = WindowGraphic_LoadMain(GRAPHIC_SHOP_PARTS, -1, 0);
        setup.flags = 0;
        setup.x = 5;
        setup.y = 7;
        setup.graphic = shop->windowGraphics[WINDOW_FARM_LIST];
        setup.graphicX = 5;
        setup.graphicY = 29;
        setup.width = 22;
        setup.height = 10;
        setup.frameFill = 0;
        setup.textFill = 0;
        setup.textTiles = NO_TILES;
        setup.frameTiles = 440;
        setup.objTiles = NO_TILES;
        setup.callback = 0;
        shop->windows[WINDOW_FARM_LIST] = Window_Open(&setup);
    }
    Window_FillText(shop->windows[WINDOW_FARM_LIST], WINDOW_ALL, WINDOW_ALL, WINDOW_ALL, WINDOW_ALL, WINDOW_FILL);
    for (i = 0; i < MAX_FARMS; i++) {
        if (gSaveData.farms[i].id != 0) {
            y = i * 2 + 1;
            Window_DrawFrameTextColored(shop->windows[WINDOW_FARM_LIST], 6, y, 10, 2, Farm_GetNameById(gSaveData.farms[i].id),
                (u16)y * 22 + 6, 0, 3, SHOP_FONT, DRAW_NORMAL);
        }
    }
}

/* 0x0228A920 closes the window of FarmShop_ShowFarmList. */
void FarmShop_CloseFarmList(Shop *shop)
{
    if ((shop->openWindows & (1 << WINDOW_FARM_LIST)) == 0) {
        return;
    }
    shop->openWindows &= ~(1 << WINDOW_FARM_LIST);
    Window_FillText(shop->windows[WINDOW_FARM_LIST], WINDOW_ALL, WINDOW_ALL, WINDOW_ALL, WINDOW_ALL, WINDOW_FILL);
    Graphic_Release(shop->windowGraphics[WINDOW_FARM_LIST]);
    Window_Close(shop->windows[WINDOW_FARM_LIST]);
}

/* one text of FarmShop_ShowFarmInfo */
#define DRAW_FARM_TEXT(x, y, width, text, tile, flags) \
    Window_DrawText(shop->windows[window], (x), (y), (width), 2, (text), (tile), SHOP_FONT, (flags))

/* 0x0228A97C draws the values of the chosen farm on the upper screen: picture of the terrain, members, space, and to the right
 * Digimon, goods, boards, DigiFood, growth rate and EXP. The number that the caller hands over is not used. */
void FarmShop_ShowFarmInfo(Shop *shop, u8 farmIndex)
{
    WindowSetup setup;
    u8 valuesPerFamily[40];
    CountText emptyCount = {{LETTER_SPACE, LETTER_SPACE, LETTER_SLASH, LETTER_SPACE, LETTER_SPACE, LETTER_END}};
    CountText memberText;
    CountText spaceText;
    u16 numberText[8];
    SaveFarm *farm;
    long window = WINDOW_FARM_INFO;
    long palette = 0;
    u16 tile;
    u16 *text;
    long space;
    long usedSpace;

    if (shop->openWindows & (1 << WINDOW_FARM_INFO)) {
        Sprite_DeleteSub(sFarmPicture);
    } else {
        shop->openWindows |= 1 << WINDOW_FARM_INFO;
        shop->windowGraphics[window] = WindowGraphic_LoadSub(GRAPHIC_UPPER_PANEL, -1, (s8)palette);
        setup.flags = WINDOW_SUB;
        setup.x = 0;
        setup.y = 0;
        setup.graphic = shop->windowGraphics[window];
        setup.graphicX = 0;
        setup.graphicY = 0;
        setup.width = SCREEN_TILES_X;
        setup.height = SCREEN_TILES_Y;
        setup.frameFill = 0;
        setup.textFill = 0;
        setup.textTiles = 280;
        setup.frameTiles = 0;
        setup.objTiles = NO_TILES;
        setup.callback = 0;
        shop->windows[window] = Window_Open(&setup);
    }
    farm = &gSaveData.farms[shop->farm];
    if (farm->id != 0) {
        sFarmPicture = Sprite_CreateSub(Farm_GetTerrain(farm) + PICTURE_FIRST_TERRAIN, 12, 28, 4, 0);
        Sprite_SetPrioritySub(sFarmPicture, 0);
        Sprite_ClearFlagsSub(sFarmPicture, SPRITE_HIDDEN);
    } else {
        sFarmPicture = 0;
    }
    Window_FillText(shop->windows[window], WINDOW_ALL, WINDOW_ALL, WINDOW_ALL, WINDOW_ALL, WINDOW_FILL);

    __memcpy(&memberText, &emptyCount, sizeof(memberText));
    memberText.letters[3] = farm->maxMembers + LETTER_ZERO;
    tile = 0;
    memberText.letters[1] = Farm_CountMembers(farm) + LETTER_ZERO;
    DRAW_FARM_TEXT(3, 13, 6, memberText.letters, tile, DRAW_UPPER);
    tile += 12;

    __memcpy(&spaceText, &emptyCount, sizeof(spaceText));
    space = Farm_GetMaxSpace(farm);
    if (space / 10 != 0) {
        spaceText.letters[3] = space / 10 + LETTER_ZERO;
    }
    spaceText.letters[4] = space % 10 + LETTER_ZERO;
    usedSpace = Farm_GetUsedSpace(farm, gSaveData.farmGoods);
    if (usedSpace / 10 != 0) {
        spaceText.letters[0] = usedSpace / 10 + LETTER_ZERO;
    }
    spaceText.letters[1] = usedSpace % 10 + LETTER_ZERO;
    DRAW_FARM_TEXT(3, 17, 6, spaceText.letters, tile, DRAW_UPPER);
    tile += 12;

    text = Text_Get(&gShopTexts, TEXT_LABEL_DIGIMON);
    DRAW_FARM_TEXT(15, 5, 5, text, tile, DRAW_UPPER);
    tile += 10;

    text = Text_Get(&gShopTexts, TEXT_LABEL_GOODS);
    DRAW_FARM_TEXT(15, 7, 4, text, tile, DRAW_UPPER);
    tile += 8;

    text = Text_Get(&gShopTexts, TEXT_LABEL_TERRAIN);
    DRAW_FARM_TEXT(15, 9, 7, text, tile, DRAW_UPPER);
    tile += 14;

    text = Text_Get(&gShopTexts, TEXT_LABEL_BGM);
    DRAW_FARM_TEXT(15, 11, 7, text, tile, DRAW_UPPER);
    tile += 14;

    text = Text_Get(&gShopTexts, TEXT_LABEL_FOOD);
    DRAW_FARM_TEXT(15, 13, 5, text, tile, DRAW_UPPER);
    tile += 10;

    text = Text_Get(&gShopTexts, TEXT_LABEL_GROWTH_RATE);
    DRAW_FARM_TEXT(15, 15, 8, text, tile, DRAW_UPPER);
    tile += 16;

    text = Text_Get(&gShopTexts, TEXT_LABEL_EXP);
    DRAW_FARM_TEXT(15, 17, 8, text, tile, DRAW_UPPER);
    tile += 16;

    TextInsert_SetNumberWithFlags(0, Farm_CountMembers(farm), 2, 0);
    text = Text_Get(&gShopTexts, TEXT_DIGIMON_COUNT);
    DRAW_FARM_TEXT(26, 5, 3, text, tile, DRAW_UPPER | DRAW_RIGHT);
    tile += 6;

    TextInsert_SetNumberWithFlags(0, Farm_CountGoods(farm), 2, 0);
    text = Text_Get(&gShopTexts, TEXT_GOODS_COUNT);
    DRAW_FARM_TEXT(26, 7, 3, text, tile, DRAW_UPPER | DRAW_RIGHT);
    tile += 6;

    if (Farm_CountTerrainBoards(farm) == 0) {
        text = Text_Get(&gShopTexts, TEXT_BOARD_OUT);
    } else {
        text = Text_Get(&gShopTexts, TEXT_BOARD_IN);
    }
    DRAW_FARM_TEXT(26, 9, 3, text, tile, DRAW_UPPER | DRAW_RIGHT);
    tile += 6;

    if (Farm_GetBgmBoards(farm) == 0) {
        text = Text_Get(&gShopTexts, TEXT_BOARD_OUT);
    } else {
        text = Text_Get(&gShopTexts, TEXT_BOARD_IN);
    }
    DRAW_FARM_TEXT(26, 11, 3, text, tile, DRAW_UPPER | DRAW_RIGHT);
    tile += 6;

    Text_FromNumber(Farm_GetFood(farm, gSaveData.farmGoods), 6, numberText, 0);
    numberText[6] = LETTER_FOOD;
    numberText[7] = LETTER_END;
    DRAW_FARM_TEXT(20, 13, 9, numberText, tile, DRAW_UPPER | DRAW_RIGHT);
    tile += 18;

    TextInsert_SetNumberWithFlags(0,
        Farm_GetGrowthRates(farm, gSaveData.digimon, gSaveData.farmGoods, valuesPerFamily), 3, 0);
    text = Text_Get(&gShopTexts, TEXT_PERCENT);
    DRAW_FARM_TEXT(25, 15, 4, text, tile, DRAW_UPPER | DRAW_RIGHT);
    tile += 8;

    Text_FromNumber(Farm_GetExp(farm, gSaveData.farmGoods, valuesPerFamily), 7, numberText, 0);
    DRAW_FARM_TEXT(21, 17, 8, numberText, tile, DRAW_UPPER | DRAW_RIGHT);
    tile += 16;

    text = Farm_GetName(farm);
    DRAW_FARM_TEXT(1, 1, 9, text, tile, DRAW_UPPER);
}

/* 0x0228B1D0 closes the window of FarmShop_ShowFarmInfo and removes the picture. */
void FarmShop_CloseFarmInfo(Shop *shop)
{
    if ((shop->openWindows & (1 << WINDOW_FARM_INFO)) == 0) {
        return;
    }
    shop->openWindows &= ~(1 << WINDOW_FARM_INFO);
    if (gSaveData.farms[shop->farm].id != 0 && sFarmPicture != 0) {
        Sprite_DeleteSub(sFarmPicture);
    }
    Window_FillText(shop->windows[WINDOW_FARM_INFO], WINDOW_ALL, WINDOW_ALL, WINDOW_ALL, WINDOW_ALL, WINDOW_FILL);
    Graphic_Release(shop->windowGraphics[WINDOW_FARM_INFO]);
    Window_Close(shop->windows[WINDOW_FARM_INFO]);
}

/* 0x0228B260 draws the menu of one farm: BGM board, terrain board, DPU, memory. Beside the last two stands the price, "MAX" when
 * the farm is at its largest, or "----" when it cannot be expanded now. */
void FarmShop_ShowFarmMenu(Shop *shop)
{
    WindowSetup setup;
    u16 priceText[10];
    s32 farmOffset;
    u8 *farms;
    u32 window = WINDOW_FARM_MENU;
    s32 palette = 0;
    s32 space;

    if ((shop->openWindows & (1 << WINDOW_FARM_MENU)) == 0) {
        shop->openWindows |= 1 << WINDOW_FARM_MENU;
        shop->windowGraphics[window] = WindowGraphic_LoadMain(GRAPHIC_SHOP_PARTS, -1, (s8)palette);
        setup.flags = 0;
        setup.x = 5;
        setup.y = 7;
        setup.graphic = shop->windowGraphics[window];
        setup.graphicX = 5;
        setup.graphicY = 29;
        setup.width = 22;
        setup.height = 10;
        setup.frameFill = 0;
        setup.textFill = 0;
        setup.textTiles = NO_TILES;
        setup.frameTiles = 440;
        setup.objTiles = NO_TILES;
        setup.callback = 0;
        shop->windows[window] = Window_Open(&setup);
    }
    Window_FillText(shop->windows[window], WINDOW_ALL, WINDOW_ALL, WINDOW_ALL, WINDOW_ALL, WINDOW_FILL);

    Window_DrawFrameTextColored(shop->windows[window], 2, 1, 10, 2, Text_Get(&gShopTexts, TEXT_BUY_BGM_BOARD), 26, 0, 3,
        SHOP_FONT, DRAW_NORMAL);
    Window_DrawFrameTextColored(shop->windows[window], 2, 3, 10, 2, Text_Get(&gShopTexts, TEXT_BUY_TERRAIN_BOARD), 70, 0, 3,
        SHOP_FONT, DRAW_NORMAL);
    Window_DrawFrameTextColored(shop->windows[window], 2, 5, 8, 2, Text_Get(&gShopTexts, TEXT_DPU_EXPANSION), 114, 0, 3,
        SHOP_FONT, DRAW_NORMAL);
    Window_DrawFrameTextColored(shop->windows[window], 2, 7, 9, 2, Text_Get(&gShopTexts, TEXT_MEMORY_EXPANSION), 158, 0, 3,
        SHOP_FONT, DRAW_NORMAL);

    /* The ROM adds the offset of the farm anew for every call; an index into the table gives other instructions. */
    farms = (u8 *)gSaveData.farms;
    farmOffset = shop->farm * sizeof(SaveFarm);
    if (Farm_GetMaxMembers((SaveFarm *)(farms + farmOffset)) < MAX_DPU
        && Farm_CanExpand((SaveFarm *)(farms + farmOffset), EXPAND_DPU) != 0) {
        Text_FromNumber(sDpuPrices[Farm_GetMaxMembers((SaveFarm *)(farms + farmOffset)) - MIN_DPU], 7, priceText, 0);
        priceText[7] = LETTER_MONEY;
        priceText[8] = LETTER_END;
        Window_DrawFrameTextColored(shop->windows[window], 12, 5, 8, 2, priceText, 130, 0, 3, SHOP_FONT, DRAW_RIGHT);
    } else if (Farm_GetMaxMembers((SaveFarm *)(farms + farmOffset)) == MAX_DPU) {
        priceText[0] = LETTER_SPACE;
        priceText[1] = LETTER_SPACE;
        priceText[2] = LETTER_SPACE;
        priceText[3] = LETTER_SPACE;
        priceText[4] = LETTER_SPACE;
        priceText[5] = LETTER_M;
        priceText[6] = LETTER_A;
        priceText[7] = LETTER_X;
        priceText[8] = LETTER_END;
        Window_DrawFrameTextColored(shop->windows[window], 12, 5, 8, 2, priceText, 130, 0, 3, SHOP_FONT, DRAW_RIGHT);
    } else {
        priceText[0] = LETTER_SPACE;
        priceText[1] = LETTER_SPACE;
        priceText[2] = LETTER_SPACE;
        priceText[3] = LETTER_SPACE;
        priceText[4] = LETTER_MINUS;
        priceText[5] = LETTER_MINUS;
        priceText[6] = LETTER_MINUS;
        priceText[7] = LETTER_MINUS;
        priceText[8] = LETTER_END;
        Window_DrawFrameTextColored(shop->windows[window], 12, 5, 8, 2, priceText, 130, 0, 3, SHOP_FONT, DRAW_RIGHT);
    }

    space = Farm_GetMaxSpace((SaveFarm *)(farms + farmOffset));
    if (space == MAX_MEMORY) {
        priceText[0] = LETTER_SPACE;
        priceText[1] = LETTER_SPACE;
        priceText[2] = LETTER_SPACE;
        priceText[3] = LETTER_SPACE;
        priceText[4] = LETTER_SPACE;
        priceText[5] = LETTER_M;
        priceText[6] = LETTER_A;
        priceText[7] = LETTER_X;
        priceText[8] = LETTER_END;
    } else if (Farm_CanExpand((SaveFarm *)(farms + farmOffset), EXPAND_MEMORY) == 0) {
        priceText[0] = LETTER_SPACE;
        priceText[1] = LETTER_SPACE;
        priceText[2] = LETTER_SPACE;
        priceText[3] = LETTER_SPACE;
        priceText[4] = LETTER_MINUS;
        priceText[5] = LETTER_MINUS;
        priceText[6] = LETTER_MINUS;
        priceText[7] = LETTER_MINUS;
        priceText[8] = LETTER_END;
    } else if (space == 8) {
        Text_FromNumber(sMemoryPrices[0], 7, priceText, 0);
        priceText[7] = LETTER_MONEY;
        priceText[8] = LETTER_END;
    } else if (space == 16) {
        Text_FromNumber(sMemoryPrices[1], 7, priceText, 0);
        priceText[7] = LETTER_MONEY;
        priceText[8] = LETTER_END;
    } else if (space == 24) {
        Text_FromNumber(sMemoryPrices[2], 7, priceText, 0);
        priceText[7] = LETTER_MONEY;
        priceText[8] = LETTER_END;
    } else {
        priceText[0] = LETTER_SPACE;
        priceText[1] = LETTER_SPACE;
        priceText[2] = LETTER_SPACE;
        priceText[3] = LETTER_SPACE;
        priceText[4] = LETTER_MINUS;
        priceText[5] = LETTER_MINUS;
        priceText[6] = LETTER_MINUS;
        priceText[7] = LETTER_MINUS;
        priceText[8] = LETTER_END;
    }
    Window_DrawFrameTextColored(shop->windows[window], 12, 7, 8, 2, priceText, 178, 0, 3, SHOP_FONT, DRAW_RIGHT);
}

/* 0x0228B7DC closes the window of FarmShop_ShowFarmMenu. */
void FarmShop_CloseFarmMenu(Shop *shop)
{
    if ((shop->openWindows & (1 << WINDOW_FARM_MENU)) == 0) {
        return;
    }
    shop->openWindows &= ~(1 << WINDOW_FARM_MENU);
    Window_FillText(shop->windows[WINDOW_FARM_MENU], WINDOW_ALL, WINDOW_ALL, WINDOW_ALL, WINDOW_ALL, WINDOW_FILL);
    Graphic_Release(shop->windowGraphics[WINDOW_FARM_MENU]);
    Window_Close(shop->windows[WINDOW_FARM_MENU]);
}

/* 0x0228B838 draws what a BGM board does on the upper screen: per species family how many percent the growth rate changes.
 * The farm is not used. */
void FarmShop_ShowBgmInfo(Shop *shop, u8 farmIndex, u8 board)
{
    WindowSetup setup;
    u16 signs[3][2] = {{LETTER_PLUS, LETTER_END}, {LETTER_MINUS, LETTER_END}, {LETTER_PLUS_MINUS, LETTER_END}};
    u32 window = WINDOW_BGM_INFO;
    u32 i;
    u16 tile;
    s16 percent;
    s8 *bonuses;
    s32 palette = 0;

    if ((shop->openWindows & (1 << WINDOW_BGM_INFO)) == 0) {
        shop->openWindows |= 1 << WINDOW_BGM_INFO;
        shop->windowGraphics[window] = WindowGraphic_LoadSub(GRAPHIC_UPPER_PANEL, -1, (s8)palette);
        setup.flags = WINDOW_SUB;
        setup.x = 0;
        setup.y = 0;
        setup.graphic = shop->windowGraphics[window];
        setup.graphicX = 0;
        setup.graphicY = 24;
        setup.width = SCREEN_TILES_X;
        setup.height = 21;
        setup.frameFill = 0;
        setup.textFill = 0;
        setup.textTiles = 280;
        setup.frameTiles = 0;
        setup.objTiles = NO_TILES;
        setup.callback = 0;
        shop->windows[window] = Window_Open(&setup);
    }
    Window_FillText(shop->windows[window], WINDOW_ALL, WINDOW_ALL, WINDOW_ALL, WINDOW_ALL, WINDOW_FILL);

    tile = 0;
    TextInsert_SetText(0, Farm_GetBoardName(shop->scrollRow + (BOARD_NAME_BGM + 1) + shop->cursorRow));
    Window_DrawText(shop->windows[window], 2, 3, 11, 6, Text_Get(&gShopTexts, TEXT_BGM_CAPACITY), tile,
        SHOP_FONT, DRAW_UPPER);
    tile += 132;
    bonuses = BgmBoard_GetBonuses(board);
    for (i = 0; i < FAMILIES; i++) {
        MenuSprites_Show(i + FARM_SPRITE_FAMILIES, 1);
        MenuSprites_SetAnim(i + FARM_SPRITE_FAMILIES, i);
        Window_DrawText(shop->windows[window], 18, i * 2 + 3, 6, 2, Text_Get(&gShopTexts, i + TEXT_FIRST_FAMILY), tile,
            SHOP_FONT, DRAW_UPPER);
        tile += 12;
        percent = bonuses[i];
        if (percent > 0) {
            Window_DrawText(shop->windows[window], 25, i * 2 + 3, 1, 2, signs[0], tile, SHOP_FONT, DRAW_UPPER);
        } else if (percent == 0) {
            Window_DrawText(shop->windows[window], 25, i * 2 + 3, 1, 2, signs[2], tile, SHOP_FONT, DRAW_UPPER);
        } else {
            Window_DrawText(shop->windows[window], 25, i * 2 + 3, 1, 2, signs[1], tile, SHOP_FONT, DRAW_UPPER);
        }
        tile += 2;
        if (percent < 0) {
            percent *= -1;
        }
        TextInsert_SetNumberWithFlags(0, percent, 3, 0);
        Window_DrawText(shop->windows[window], 26, i * 2 + 3, 4, 2, Text_Get(&gShopTexts, TEXT_PERCENT), tile,
            SHOP_FONT, DRAW_UPPER | DRAW_RIGHT);
        tile += 8;
    }
}

/* 0x0228BB80 closes the window of FarmShop_ShowBgmInfo and hides the eight family icons. */
void FarmShop_CloseBgmInfo(Shop *shop)
{
    u32 i;

    if ((shop->openWindows & (1 << WINDOW_BGM_INFO)) == 0) {
        return;
    }
    shop->openWindows &= ~(1 << WINDOW_BGM_INFO);
    for (i = 0; i < FAMILIES; i++) {
        MenuSprites_Show(i + FARM_SPRITE_FAMILIES, 0);
    }
    Window_FillText(shop->windows[WINDOW_BGM_INFO], WINDOW_ALL, WINDOW_ALL, WINDOW_ALL, WINDOW_ALL, WINDOW_FILL);
    Graphic_Release(shop->windowGraphics[WINDOW_BGM_INFO]);
    Window_Close(shop->windows[WINDOW_BGM_INFO]);
}

/* 0x0228BC04 draws six rows of BGM boards with their prices. Dimmed: the farm has the board, or the player has too little
 * money. */
void FarmShop_ShowBgmList(Shop *shop, u8 farmIndex)
{
    SaveFarm *farm;
    u32 i;
    u32 price;
    WindowSetup setup;
    s32 board;
    u16 tile;
    u32 count;
    s32 y;
    u16 *name;
    u16 priceText[10];

    if (!(shop->openWindows & (1 << WINDOW_BGM_LIST))) {
        MenuSprites_Show(FARM_SPRITE_LIST_TITLE, 1);
        MenuSprites_SetAnim(FARM_SPRITE_LIST_TITLE, TITLE_BGM_LIST);
        shop->openWindows |= 1 << WINDOW_BGM_LIST;
        shop->windowGraphics[WINDOW_BGM_LIST] = WindowGraphic_LoadMain(GRAPHIC_SHOP_PARTS, -1, 0);
        setup.flags = 0;
        setup.x = 7;
        setup.y = 5;
        setup.graphic = shop->windowGraphics[WINDOW_BGM_LIST];
        setup.graphicX = 7;
        setup.graphicY = 15;
        setup.width = 24;
        setup.height = 14;
        setup.textFill = setup.frameFill = 0;
        setup.textTiles = NO_TILES;
        setup.frameTiles = 336;
        setup.objTiles = NO_TILES;
        setup.callback = 0;
        shop->windows[WINDOW_BGM_LIST] = Window_Open(&setup);
    }
    Window_FillText(shop->windows[WINDOW_BGM_LIST], WINDOW_ALL, WINDOW_ALL, WINDOW_ALL, WINDOW_ALL, WINDOW_FILL);
    farm = &gSaveData.farms[farmIndex];
    tile = 0;
    y = 1;
    for (i = 0; i < LIST_ROWS; y += 2, i++) {
        board = sBgmBoards[i + shop->scrollRow];
        if (board != 0) {
            price = sBgmPrices[board];
            MenuSprites_Show(i + FARM_SPRITE_BGM_ICONS, 1);
            if (farm->bgmBoards & (1 << sBgmBoards[i + shop->scrollRow])) {
                MenuSprites_SetAnim(i + FARM_SPRITE_BGM_ICONS, BOARD_ICON_OWNED);
            } else {
                MenuSprites_SetAnim(i + FARM_SPRITE_BGM_ICONS, BOARD_ICON_NEW);
            }
            name = Farm_GetBoardName(sBgmBoards[i + shop->scrollRow] + BOARD_NAME_BGM);
            if ((farm->bgmBoards & (1 << sBgmBoards[i + shop->scrollRow])) || price > gSaveData.money) {
                Window_DrawFrameTextColored(shop->windows[WINDOW_BGM_LIST], 4, y, 8, 2, name, tile, 0, 3,
                    SHOP_FONT, DRAW_DIMMED);
            } else {
                Window_DrawFrameTextColored(shop->windows[WINDOW_BGM_LIST], 4, y, 8, 2, name, tile, 0, 3,
                    SHOP_FONT, DRAW_NORMAL);
            }
            tile += 16;
            Text_FromNumber(price, 7, priceText, 0);
            priceText[7] = LETTER_MONEY;
            priceText[8] = LETTER_END;
            if ((farm->bgmBoards & (1 << sBgmBoards[i + shop->scrollRow])) || price > gSaveData.money) {
                Window_DrawFrameTextColored(shop->windows[WINDOW_BGM_LIST], 12, y, 8, 2, priceText, tile, 0, 3,
                    SHOP_FONT, DRAW_DIMMED | DRAW_RIGHT);
            } else {
                Window_DrawFrameTextColored(shop->windows[WINDOW_BGM_LIST], 12, y, 8, 2, priceText, tile, 0, 3,
                    SHOP_FONT, DRAW_RIGHT);
            }
            tile += 16;
        }
    }
    count = 0;
    for (i = 0; i < 8; i++) {
        if (sBgmBoards[i] != 0) {
            count++;
        }
    }
    if (count > LIST_ROWS) {
        MenuSprites_Show(FARM_SPRITE_SCROLL_BAR, 1);
        MenuSprites_SetPos(FARM_SPRITE_SCROLL_BAR, 232, shop->scrollRow * (96 / (count - LIST_ROWS)) + 40);
    }
}

/* 0x0228BFC0 closes the window of FarmShop_ShowBgmList and hides its sprites. */
void FarmShop_CloseBgmList(Shop *shop)
{
    u32 i;

    if ((shop->openWindows & (1 << WINDOW_BGM_LIST)) == 0) {
        return;
    }
    MenuSprites_Show(FARM_SPRITE_SCROLL_BAR, 0);
    MenuSprites_Show(FARM_SPRITE_LIST_TITLE, 0);
    for (i = 0; i < LIST_ROWS; i++) {
        MenuSprites_Show(i + FARM_SPRITE_BGM_ICONS, 0);
    }
    shop->openWindows &= ~(1 << WINDOW_BGM_LIST);
    Window_FillText(shop->windows[WINDOW_BGM_LIST], WINDOW_ALL, WINDOW_ALL, WINDOW_ALL, WINDOW_ALL, WINDOW_FILL);
    Graphic_Release(shop->windowGraphics[WINDOW_BGM_LIST]);
    Window_Close(shop->windows[WINDOW_BGM_LIST]);
}

/* 0x0228C060 draws what a terrain board does on the upper screen: the EXP for each species family, and the sum.
 * The farm is not used. */
void FarmShop_ShowTerrainInfo(Shop *shop, u8 farmIndex, s32 terrain)
{
    WindowSetup setup;
    u16 signs[3][2] = {{LETTER_PLUS, LETTER_END}, {LETTER_MINUS, LETTER_END}, {LETTER_PLUS_MINUS, LETTER_END}};
    u32 i;
    u16 tile;
    s32 exp;
    s32 total;
    u32 window = WINDOW_TERRAIN_INFO;
    s32 palette = 0;

    if ((shop->openWindows & (1 << WINDOW_TERRAIN_INFO)) == 0) {
        shop->openWindows |= 1 << WINDOW_TERRAIN_INFO;
        shop->windowGraphics[window] = WindowGraphic_LoadSub(GRAPHIC_UPPER_PANEL, -1, (s8)palette);
        setup.flags = WINDOW_SUB;
        setup.x = 0;
        setup.y = 0;
        setup.graphic = shop->windowGraphics[window];
        setup.graphicX = 0;
        setup.graphicY = 24;
        setup.width = SCREEN_TILES_X;
        setup.height = SCREEN_TILES_Y;
        setup.frameFill = 0;
        setup.textFill = 0;
        setup.textTiles = 280;
        setup.frameTiles = 0;
        setup.objTiles = NO_TILES;
        setup.callback = 0;
        shop->windows[window] = Window_Open(&setup);
    }
    Window_FillText(shop->windows[window], WINDOW_ALL, WINDOW_ALL, WINDOW_ALL, WINDOW_ALL, WINDOW_FILL);

    tile = 0;
    TextInsert_SetText(0, Farm_GetBoardName(terrain));
    Window_DrawText(shop->windows[window], 2, 3, 11, 6, Text_Get(&gShopTexts, TEXT_TERRAIN_CAPACITY), tile,
        SHOP_FONT, DRAW_UPPER);
    tile += 132;
    total = 0;
    for (i = 0; i < FAMILIES; i++) {
        MenuSprites_Show(i + FARM_SPRITE_FAMILIES, 1);
        MenuSprites_SetAnim(i + FARM_SPRITE_FAMILIES, i);
        Window_DrawText(shop->windows[window], 18, i * 2 + 3, 6, 2, Text_Get(&gShopTexts, i + TEXT_FIRST_FAMILY), tile,
            SHOP_FONT, DRAW_UPPER);
        tile += 12;
        exp = Terrain_GetExp(terrain, i);
        total += exp;
        if (exp > 0) {
            Window_DrawText(shop->windows[window], 24, i * 2 + 3, 1, 2, signs[0], tile, SHOP_FONT, DRAW_UPPER);
        } else if (exp == 0) {
            Window_DrawText(shop->windows[window], 24, i * 2 + 3, 1, 2, signs[2], tile, SHOP_FONT, DRAW_UPPER);
        } else {
            Window_DrawText(shop->windows[window], 24, i * 2 + 3, 1, 2, signs[1], tile, SHOP_FONT, DRAW_UPPER);
        }
        tile += 2;
        if (exp < 0) {
            exp *= -1;
        }
        TextInsert_SetNumberWithFlags(0, exp, 3, 0);
        Window_DrawText(shop->windows[window], 25, i * 2 + 3, 6, 2, Text_Get(&gShopTexts, TEXT_EXP), tile,
            SHOP_FONT, DRAW_UPPER | DRAW_RIGHT);
        tile += 12;
    }

    if (total > 0) {
        Window_DrawText(shop->windows[window], 24, 21, 1, 2, signs[0], tile, SHOP_FONT, DRAW_UPPER);
    } else if (total == 0) {
        Window_DrawText(shop->windows[window], 24, 21, 1, 2, signs[2], tile, SHOP_FONT, DRAW_UPPER);
    } else {
        Window_DrawText(shop->windows[window], 24, 21, 1, 2, signs[1], tile, SHOP_FONT, DRAW_UPPER);
    }
    tile += 2;
    if (total < 0) {
        total *= -1;
    }
    TextInsert_SetNumberWithFlags(0, total, 3, 0);
    Window_DrawText(shop->windows[window], 25, 21, 6, 2, Text_Get(&gShopTexts, TEXT_EXP), tile,
        SHOP_FONT, DRAW_UPPER | DRAW_RIGHT);
}

/* 0x0228C4C8 closes the window of FarmShop_ShowTerrainInfo and hides the eight family icons. */
void FarmShop_CloseTerrainInfo(Shop *shop)
{
    u32 i;

    if ((shop->openWindows & (1 << WINDOW_TERRAIN_INFO)) == 0) {
        return;
    }
    shop->openWindows &= ~(1 << WINDOW_TERRAIN_INFO);
    for (i = 0; i < FAMILIES; i++) {
        MenuSprites_Show(i + FARM_SPRITE_FAMILIES, 0);
    }
    Window_FillText(shop->windows[WINDOW_TERRAIN_INFO], WINDOW_ALL, WINDOW_ALL, WINDOW_ALL, WINDOW_ALL, WINDOW_FILL);
    Graphic_Release(shop->windowGraphics[WINDOW_TERRAIN_INFO]);
    Window_Close(shop->windows[WINDOW_TERRAIN_INFO]);
}

/* 0x0228C54C draws six rows of terrain boards with their prices. Dimmed as in FarmShop_ShowBgmList. */
void FarmShop_ShowTerrainList(Shop *shop, u8 farmIndex)
{
    SaveFarm *farm;
    WindowSetup setup;
    u16 *name;
    u16 priceText[10];
    u32 i;
    u32 price;
    u16 tile;
    u32 count;
    s32 y;

    if (!(shop->openWindows & (1 << WINDOW_TERRAIN_LIST))) {
        MenuSprites_Show(FARM_SPRITE_LIST_TITLE, 1);
        MenuSprites_SetAnim(FARM_SPRITE_LIST_TITLE, TITLE_TERRAIN_LIST);
        shop->openWindows |= 1 << WINDOW_TERRAIN_LIST;
        shop->windowGraphics[WINDOW_TERRAIN_LIST] = WindowGraphic_LoadMain(GRAPHIC_SHOP_PARTS, -1, 0);
        setup.flags = 0;
        setup.x = 7;
        setup.y = 5;
        setup.graphic = shop->windowGraphics[WINDOW_TERRAIN_LIST];
        setup.graphicX = 7;
        setup.graphicY = 15;
        setup.width = 24;
        setup.height = 14;
        setup.textFill = setup.frameFill = 0;
        setup.textTiles = NO_TILES;
        setup.frameTiles = 336;
        setup.objTiles = NO_TILES;
        setup.callback = 0;
        shop->windows[WINDOW_TERRAIN_LIST] = Window_Open(&setup);
    }
    Window_FillText(shop->windows[WINDOW_TERRAIN_LIST], WINDOW_ALL, WINDOW_ALL, WINDOW_ALL, WINDOW_ALL, WINDOW_FILL);
    farm = &gSaveData.farms[farmIndex];
    tile = 0;
    y = 1;
    for (i = 0; i < LIST_ROWS; y += 2, i++) {
        if (sTerrainBoards[i + shop->scrollRow] != 0) {
            MenuSprites_Show(i + FARM_SPRITE_TERRAIN_ICONS, 1);
            if (farm->terrainBoards & (1 << sTerrainBoards[i + shop->scrollRow])) {
                MenuSprites_SetAnim(i + FARM_SPRITE_TERRAIN_ICONS, BOARD_ICON_OWNED);
            } else {
                MenuSprites_SetAnim(i + FARM_SPRITE_TERRAIN_ICONS, BOARD_ICON_NEW);
            }
            price = sTerrainPrices[sTerrainBoards[i + shop->scrollRow]];
            name = Farm_GetBoardName(sTerrainBoards[i + shop->scrollRow]);
            if ((farm->terrainBoards & (1 << sTerrainBoards[i + shop->scrollRow])) || price > gSaveData.money) {
                Window_DrawFrameTextColored(shop->windows[WINDOW_TERRAIN_LIST], 4, y, 8, 2, name, tile, 0, 3,
                    SHOP_FONT, DRAW_DIMMED);
            } else {
                Window_DrawFrameTextColored(shop->windows[WINDOW_TERRAIN_LIST], 4, y, 8, 2, name, tile, 0, 3,
                    SHOP_FONT, DRAW_NORMAL);
            }
            tile += 16;
            Text_FromNumber(price, 7, priceText, 0);
            priceText[7] = LETTER_MONEY;
            priceText[8] = LETTER_END;
            if ((farm->terrainBoards & (1 << sTerrainBoards[i + shop->scrollRow])) || price > gSaveData.money) {
                Window_DrawFrameTextColored(shop->windows[WINDOW_TERRAIN_LIST], 12, y, 8, 2, priceText, tile, 0, 3,
                    SHOP_FONT, DRAW_DIMMED | DRAW_RIGHT);
            } else {
                Window_DrawFrameTextColored(shop->windows[WINDOW_TERRAIN_LIST], 12, y, 8, 2, priceText, tile, 0, 3,
                    SHOP_FONT, DRAW_RIGHT);
            }
            tile += 16;
        }
    }
    count = 0;
    for (i = 0; i < 16; i++) {
        if (sTerrainBoards[i] != 0) {
            count++;
        }
    }
    if (count > LIST_ROWS) {
        MenuSprites_Show(FARM_SPRITE_SCROLL_BAR, 1);
        MenuSprites_SetPos(FARM_SPRITE_SCROLL_BAR, 232, shop->scrollRow * 96 / (count - LIST_ROWS) + 40);
    }
}

/* 0x0228C900 closes the window of FarmShop_ShowTerrainList and hides its sprites. */
void FarmShop_CloseTerrainList(Shop *shop)
{
    u32 i;

    if ((shop->openWindows & (1 << WINDOW_TERRAIN_LIST)) == 0) {
        return;
    }
    MenuSprites_Show(FARM_SPRITE_SCROLL_BAR, 0);
    MenuSprites_Show(FARM_SPRITE_LIST_TITLE, 0);
    for (i = 0; i < LIST_ROWS; i++) {
        MenuSprites_Show(i + FARM_SPRITE_TERRAIN_ICONS, 0);
    }
    shop->openWindows &= ~(1 << WINDOW_TERRAIN_LIST);
    Window_FillText(shop->windows[WINDOW_TERRAIN_LIST], WINDOW_ALL, WINDOW_ALL, WINDOW_ALL, WINDOW_ALL, WINDOW_FILL);
    Graphic_Release(shop->windowGraphics[WINDOW_TERRAIN_LIST]);
    Window_Close(shop->windows[WINDOW_TERRAIN_LIST]);
}

/* 0x0228C9A0 shows one farm good on the upper screen: its picture (one or two map characters), the sprite of the DigiFood it
 * goes with, and name, rank, data size, effect and most points. */
void GoodsShop_ShowGoodsInfo(Shop *shop, u8 goodsId)
{
    WindowSetup setup;
    GoodsEffect effect;
    RankLetters ranks = {{
        LETTER_S, LETTER_END, LETTER_A, LETTER_END, LETTER_B, LETTER_END, LETTER_C, LETTER_END, LETTER_D, LETTER_END
    }};
    u16 numberText[10];
    GoodsPicture picture;
    u32 window = WINDOW_GOODS_INFO;
    s32 palette = 0;
    u16 tile;
    u16 *text;

    __memcpy(&picture.ids, Goods_GetPictures(goodsId), sizeof(GoodsPictureIds));
    if (shop->openWindows & (1 << WINDOW_GOODS_INFO)) {
        Character_RemoveAllSub();
        Sprite_DeleteSub(sGoodsInfoSprites[0]);
        Sprite_DeleteSub(sGoodsInfoSprites[3]);
    } else {
        shop->openWindows |= 1 << WINDOW_GOODS_INFO;
        shop->windowGraphics[window] = WindowGraphic_LoadSub(GRAPHIC_UPPER_PANEL, -1, (s8)palette);
        setup.flags = WINDOW_SUB;
        setup.x = 11;
        setup.y = 0;
        setup.graphic = shop->windowGraphics[window];
        setup.graphicX = 43;
        setup.graphicY = 0;
        setup.width = 21;
        setup.height = 19;
        setup.frameFill = 0;
        setup.textFill = 0;
        setup.textTiles = 300;
        setup.frameTiles = 0;
        setup.objTiles = NO_TILES;
        setup.callback = 0;
        shop->windows[window] = Window_Open(&setup);
        Character_StartSub();
    }
    if (Training_GetPicture(Goods_GetTraining(goodsId)) != -1) {
        sGoodsInfoSprites[3] = Sprite_CreateSub((u16)Training_GetPicture(Goods_GetTraining(goodsId)), 224, 154, 6, 0);
        Sprite_SetPrioritySub(sGoodsInfoSprites[3], 1);
        Sprite_ClearFlagsSub(sGoodsInfoSprites[3], SPRITE_HIDDEN);
    }
    sGoodsInfoSprites[0] = Sprite_CreateSub(PICTURE_TRAINING_PEN, 128, 104, 4, 0);
    Sprite_SetPrioritySub(sGoodsInfoSprites[0], 1);
    Sprite_ClearFlagsSub(sGoodsInfoSprites[0], SPRITE_HIDDEN);

    Goods_GetPicturePos(goodsId, &picture.x);
    sGoodsCharacter = Character_CreateSub(*(u16 *)&picture.ids.bytes[0], picture.x + 120, picture.y + 140, 0);
    ((MapCharacter *)Character_GetSub(sGoodsCharacter))->priority = 0;
    if (*(s16 *)&picture.ids.bytes[2] != -1) {
        Goods_GetPicturePos(goodsId, &picture.x);
        sGoodsCharacter2 = Character_CreateSub(*(u16 *)&picture.ids.bytes[2], picture.x + 120, picture.y + 140, 0);
        ((MapCharacter *)Character_GetSub(sGoodsCharacter2))->priority = 0;
    }
    Window_FillText(shop->windows[window], WINDOW_ALL, WINDOW_ALL, WINDOW_ALL, WINDOW_ALL, WINDOW_FILL);

    tile = 0;
    effect = *(GoodsEffect *)Goods_GetEffect(goodsId);
    text = Text_Get(&gGoodsNames, Goods_GetNameNumber(goodsId));
    Window_DrawText(shop->windows[window], 7, 2, 10, 2, text, tile, SHOP_FONT, DRAW_UPPER);
    tile += 20;
    text = Text_Get(&gShopTexts, TEXT_GOODS_RANK);
    Window_DrawText(shop->windows[window], 8, 6, 6, 2, text, tile, SHOP_FONT, DRAW_UPPER);
    tile += 12;
    text = Text_Get(&gShopTexts, TEXT_DATA_SIZE);
    Window_DrawText(shop->windows[window], 8, 8, 6, 2, text, tile, SHOP_FONT, DRAW_UPPER);
    tile += 12;
    text = Text_Get(&gShopTexts, TEXT_EFFECT);
    Window_DrawText(shop->windows[window], 8, 10, 4, 2, text, tile, SHOP_FONT, DRAW_UPPER);
    tile += 8;
    text = Text_Get(&gShopTexts, TEXT_MAX_POINTS);
    Window_DrawText(shop->windows[window], 8, 12, 7, 2, text, tile, SHOP_FONT, DRAW_UPPER);
    tile += 14;
    Window_DrawText(shop->windows[window], 17, 6, 2, 2, &ranks.letters[Goods_GetRank(goodsId) * 2], tile,
        SHOP_FONT, DRAW_UPPER);
    tile += 4;
    Text_FromNumber(Goods_GetSpace(goodsId), 3, numberText, 0);
    Window_DrawText(shop->windows[window], 16, 8, 3, 2, numberText, tile, SHOP_FONT, DRAW_UPPER);
    tile += 6;
    text = Text_Get(&gShopTexts, (*(u16 *)&effect.bytes[0] & 0xff) + TEXT_FIRST_EFFECT);
    Window_DrawText(shop->windows[window], 13, 10, 6, 2, text, tile, SHOP_FONT, DRAW_UPPER | DRAW_RIGHT);
    tile += 12;
    if (*(s16 *)&effect.bytes[10] == -1) {
        /* no limit of its own: the group of the effect gives it */
        switch (Effect_GetGroup(*(u16 *)&effect.bytes[0])) {
        case EFFECT_GROUP_VALUE:
            Text_FromNumber(999, 4, numberText, 0);
            Window_DrawText(shop->windows[window], 15, 12, 4, 2, numberText, tile, SHOP_FONT, DRAW_UPPER);
            break;
        case EFFECT_GROUP_RESIST:
            Text_FromNumber(1400, 4, numberText, 0);
            Window_DrawText(shop->windows[window], 15, 12, 4, 2, numberText, tile, SHOP_FONT, DRAW_UPPER);
            break;
        case 0:
        case EFFECT_GROUP_EXP:
        case EFFECT_GROUP_FOOD:
        default:
            numberText[0] = numberText[1] = numberText[2] = numberText[3] = LETTER_MINUS;
            numberText[4] = LETTER_END;
            Window_DrawText(shop->windows[window], 15, 12, 4, 2, numberText, tile, SHOP_FONT, DRAW_UPPER);
            break;
        }
    } else {
        Text_FromNumber(*(s16 *)&effect.bytes[10], 4, numberText, 0);
        Window_DrawText(shop->windows[window], 15, 12, 4, 2, numberText, tile, SHOP_FONT, DRAW_UPPER);
    }
}

/* 0x0228D070 closes the window of GoodsShop_ShowGoodsInfo and removes its characters and sprites. */
void GoodsShop_CloseGoodsInfo(Shop *shop)
{
    u32 i;

    if ((shop->openWindows & (1 << WINDOW_GOODS_INFO)) == 0) {
        return;
    }
    Character_RemoveSub(sGoodsCharacter2);
    Character_RemoveSub(sGoodsCharacter);
    Sprite_DeleteSub(sGoodsInfoSprites[0]);
    Sprite_DeleteSub(sGoodsInfoSprites[3]);
    Character_StopSub();
    shop->openWindows &= ~(1 << WINDOW_GOODS_INFO);
    for (i = 0; i < 8; i++) {
        MenuSprites_Show(i + 7, 0);
    }
    Window_FillText(shop->windows[WINDOW_GOODS_INFO], WINDOW_ALL, WINDOW_ALL, WINDOW_ALL, WINDOW_ALL, WINDOW_FILL);
    Graphic_Release(shop->windowGraphics[WINDOW_GOODS_INFO]);
    Window_Close(shop->windows[WINDOW_GOODS_INFO]);
}

/* 0x0228D130 draws six rows of the shop's farm goods with their prices. Dimmed: too dear. */
void GoodsShop_ShowBuyList(Shop *shop)
{
    WindowSetup setup;
    GoodsPrice record;
    u16 priceText[10];
    u32 window = WINDOW_ITEM_LIST;
    s32 palette = 0;
    u32 i;
    u32 price;
    u16 tile;
    u16 *name;
    s32 count;

    if ((shop->openWindows & (1 << WINDOW_ITEM_LIST)) == 0) {
        shop->openWindows |= 1 << WINDOW_ITEM_LIST;
        shop->windowGraphics[window] = WindowGraphic_LoadMain(GRAPHIC_SHOP_PARTS, -1, (s8)palette);
        setup.flags = 0;
        setup.x = 7;
        setup.y = 5;
        setup.graphic = shop->windowGraphics[window];
        setup.graphicX = 7;
        setup.graphicY = 15;
        setup.width = 24;
        setup.height = 14;
        setup.frameFill = 0;
        setup.textFill = 0;
        setup.textTiles = NO_TILES;
        setup.frameTiles = 336;
        setup.objTiles = NO_TILES;
        setup.callback = 0;
        shop->windows[window] = Window_Open(&setup);
    }
    Window_FillText(shop->windows[window], WINDOW_ALL, WINDOW_ALL, WINDOW_ALL, WINDOW_ALL, WINDOW_FILL);

    tile = 0;
    for (i = 0; i < LIST_ROWS; i++) {
        if (sOpenGoodsStock[i + shop->scrollRow] <= GOODS_ID_LIMIT) {
            record = *(GoodsPrice *)Goods_GetPrice(sOpenGoodsStock[i + shop->scrollRow]);
            price = GOODS_BUYING_PRICE(record);
            name = Text_Get(&gGoodsNames, Goods_GetNameNumber(sOpenGoodsStock[i + shop->scrollRow]));
            if (price > gSaveData.money) {
                Window_DrawFrameTextColored(shop->windows[window], 4, i * 2 + 1, 9, 2, name, tile, 0, 3,
                    SHOP_FONT, DRAW_DIMMED);
            } else {
                Window_DrawFrameTextColored(shop->windows[window], 4, i * 2 + 1, 9, 2, name, tile, 0, 3,
                    SHOP_FONT, DRAW_NORMAL);
            }
            tile += 18;
            Text_FromNumber(price, 7, priceText, 0);
            priceText[7] = LETTER_MONEY;
            priceText[8] = LETTER_END;
            if (price > gSaveData.money) {
                Window_DrawFrameTextColored(shop->windows[window], 12, i * 2 + 1, 8, 2, priceText, tile, 0, 3,
                    SHOP_FONT, DRAW_DIMMED | DRAW_RIGHT);
            } else {
                Window_DrawFrameTextColored(shop->windows[window], 12, i * 2 + 1, 8, 2, priceText, tile, 0, 3,
                    SHOP_FONT, DRAW_RIGHT);
            }
            tile += 16;
        }
        MenuSprites_Show(i + SPRITE_LIST_ICONS, 1);
        MenuSprites_SetAnim(i + SPRITE_LIST_ICONS, GOODS_ICON_FREE);
    }

    count = 0;
    for (i = 0; i < STOCK_SIZE; i++) {
        if (sOpenGoodsStock[i] != STOCK_END) {
            count++;
        }
    }
    if ((u32)count > LIST_ROWS) {
        MenuSprites_Show(SPRITE_SCROLL_BAR, 1);
        MenuSprites_SetPos(SPRITE_SCROLL_BAR, 232, shop->scrollRow * 96 / (u32)(count - LIST_ROWS) + 40);
    }
}

/* 0x0228D498 closes the window of GoodsShop_ShowBuyList and hides its sprites. Called when the player leaves the buying list; after a
 * purchase GoodsShop_CloseSellList does it. */
void GoodsShop_CloseBuyList(Shop *shop)
{
    u32 i;

    if ((shop->openWindows & (1 << WINDOW_ITEM_LIST)) == 0) {
        return;
    }
    MenuSprites_Show(SPRITE_SCROLL_BAR, 0);
    MenuSprites_Show(SPRITE_UPPER_TITLE, 0);
    for (i = 0; i < LIST_ROWS; i++) {
        MenuSprites_Show(i + SPRITE_LIST_ICONS, 0);
    }
    shop->openWindows &= ~(1 << WINDOW_ITEM_LIST);
    Window_FillText(shop->windows[WINDOW_ITEM_LIST], WINDOW_ALL, WINDOW_ALL, WINDOW_ALL, WINDOW_ALL, WINDOW_FILL);
    Graphic_Release(shop->windowGraphics[WINDOW_ITEM_LIST]);
    Window_Close(shop->windows[WINDOW_ITEM_LIST]);
}

/* 0x0228D538 draws six rows of the player's farm goods with what the shop pays; the icon says whether a good stands on
 * a farm. */
void GoodsShop_ShowSellList(Shop *shop)
{
    WindowSetup setup;
    GoodsPrice record;
    u16 priceText[10];
    u32 window = WINDOW_ITEM_LIST;
    s32 palette = 0;
    u32 i;
    u32 count;
    u16 tile;
    u16 goodsId;

    if ((shop->openWindows & (1 << WINDOW_ITEM_LIST)) == 0) {
        shop->openWindows |= 1 << WINDOW_ITEM_LIST;
        shop->windowGraphics[window] = WindowGraphic_LoadMain(GRAPHIC_SHOP_PARTS, -1, (s8)palette);
        setup.flags = 0;
        setup.x = 7;
        setup.y = 5;
        setup.graphic = shop->windowGraphics[window];
        setup.graphicX = 7;
        setup.graphicY = 15;
        setup.width = 24;
        setup.height = 14;
        setup.frameFill = 0;
        setup.textFill = 0;
        setup.textTiles = NO_TILES;
        setup.frameTiles = 336;
        setup.objTiles = NO_TILES;
        setup.callback = 0;
        shop->windows[window] = Window_Open(&setup);
    }
    Window_FillText(shop->windows[window], WINDOW_ALL, WINDOW_ALL, WINDOW_ALL, WINDOW_ALL, WINDOW_FILL);

    tile = 0;
    count = 0;
    for (i = 0; i < MAX_GOODS - 1; i++) {
        if (gSaveData.farmGoods[i].id != 0) {
            count++;
        }
    }
    if (count > LIST_ROWS) {
        count = LIST_ROWS;
    }
    for (i = 0; i < count; i++) {
        goodsId = gSaveData.farmGoods[i + shop->scrollRow].kind;
        if (gSaveData.farmGoods[i + shop->scrollRow].id != 0) {
            Window_DrawFrameTextColored(shop->windows[window], 4, i * 2 + 1, 9, 2,
                Text_Get(&gGoodsNames, Goods_GetNameNumber(goodsId)), tile, 0, 3, SHOP_FONT, DRAW_NORMAL);
            tile += 18;
            record = *(GoodsPrice *)Goods_GetPrice(goodsId);
            Text_FromNumber(GOODS_SELLING_PRICE(record), 7, priceText, 0);
            priceText[7] = LETTER_MONEY;
            priceText[8] = LETTER_END;
            Window_DrawFrameTextColored(shop->windows[window], 12, i * 2 + 1, 8, 2, priceText, tile, 0, 3,
                SHOP_FONT, DRAW_RIGHT);
            tile += 16;
        }
        MenuSprites_Show(i + SPRITE_LIST_ICONS, 1);
        if (Farm_FindByGoods(gSaveData.farmGoods[i + shop->scrollRow].id) == 0) {
            MenuSprites_SetAnim(i + SPRITE_LIST_ICONS, GOODS_ICON_FREE);
        } else {
            MenuSprites_SetAnim(i + SPRITE_LIST_ICONS, GOODS_ICON_ON_FARM);
        }
    }

    count = 0;
    for (i = 0; i < MAX_GOODS - 1; i++) {
        if (gSaveData.farmGoods[i].id != 0) {
            count++;
        }
    }
    if (count > LIST_ROWS) {
        MenuSprites_Show(SPRITE_SCROLL_BAR, 1);
        MenuSprites_SetPos(SPRITE_SCROLL_BAR, 232, shop->scrollRow * 96 / (count - LIST_ROWS) + 40);
    }
}

/* 0x0228D870 the same as GoodsShop_CloseBuyList, line for line, for the player's list. The goods shop also closes its buying list with it
 * after a purchase, and EquipShop_Main its own lists in two states: all of them use WINDOW_ITEM_LIST, so it makes no difference. */
void GoodsShop_CloseSellList(Shop *shop)
{
    u32 i;

    if ((shop->openWindows & (1 << WINDOW_ITEM_LIST)) == 0) {
        return;
    }
    MenuSprites_Show(SPRITE_SCROLL_BAR, 0);
    MenuSprites_Show(SPRITE_UPPER_TITLE, 0);
    for (i = 0; i < LIST_ROWS; i++) {
        MenuSprites_Show(i + SPRITE_LIST_ICONS, 0);
    }
    shop->openWindows &= ~(1 << WINDOW_ITEM_LIST);
    Window_FillText(shop->windows[WINDOW_ITEM_LIST], WINDOW_ALL, WINDOW_ALL, WINDOW_ALL, WINDOW_ALL, WINDOW_FILL);
    Graphic_Release(shop->windowGraphics[WINDOW_ITEM_LIST]);
    Window_Close(shop->windows[WINDOW_ITEM_LIST]);
}

/* 0x0228D910 draws six rows of names and prices: ITEM_LIST_BUY, ITEM_LIST_SELL, EQUIP_LIST_BUY or EQUIP_LIST_SELL.
 * In the buying lists a row that is too dear is dimmed; when selling, the price is half. */
void Shop_ShowItemList(Shop *shop, s32 mode)
{
    WindowSetup setup;
    u16 priceText[10];
    unsigned long i;
    unsigned long price;
    u16 tile;
    u16 *name;
    unsigned long count;
    long owner;
    unsigned long barOffset;
    u16 id;

    if (!(shop->openWindows & (1 << WINDOW_ITEM_LIST))) {
        shop->openWindows |= 1 << WINDOW_ITEM_LIST;
        shop->windowGraphics[WINDOW_ITEM_LIST] = WindowGraphic_LoadMain(GRAPHIC_SHOP_PARTS, -1, 0);
        setup.flags = 0;
        setup.x = 7;
        setup.y = 5;
        setup.graphic = shop->windowGraphics[WINDOW_ITEM_LIST];
        setup.graphicX = 7;
        setup.graphicY = 15;
        setup.width = 24;
        setup.height = 14;
        setup.frameFill = 0;
        setup.textFill = 0;
        setup.textTiles = NO_TILES;
        setup.frameTiles = 336;
        setup.objTiles = NO_TILES;
        setup.callback = 0;
        shop->windows[WINDOW_ITEM_LIST] = Window_Open(&setup);
    }
    Window_FillText(shop->windows[WINDOW_ITEM_LIST], WINDOW_ALL, WINDOW_ALL, WINDOW_ALL, WINDOW_ALL, WINDOW_FILL);
    tile = 0;

    if (mode == ITEM_LIST_BUY) {
        for (i = 0; i < LIST_ROWS; i++) {
            if (sOpenItemStock[i + shop->scrollRow] >= FIRST_WEAPON_ID) {
                continue;
            }
            price = ((ItemRecord *)Item_GetRecord(sOpenItemStock[i + shop->scrollRow]))->price;
            name = Item_GetName((s16)sOpenItemStock[i + shop->scrollRow]);
            if (price > gSaveData.money) {
                Window_DrawFrameTextColored(shop->windows[WINDOW_ITEM_LIST], 4, i * 2 + 1, 9, 2, name, tile, 0, 3,
                    SHOP_FONT, DRAW_DIMMED);
            } else {
                Window_DrawFrameTextColored(shop->windows[WINDOW_ITEM_LIST], 4, i * 2 + 1, 9, 2, name, tile, 0, 3,
                    SHOP_FONT, DRAW_NORMAL);
            }
            tile += 18;
            Text_FromNumber(price, 6, priceText, 0);
            priceText[6] = LETTER_MONEY;
            priceText[7] = LETTER_END;
            if (price > gSaveData.money) {
                Window_DrawFrameTextColored(shop->windows[WINDOW_ITEM_LIST], 12, i * 2 + 1, 7, 2, priceText, tile, 0, 3,
                    SHOP_FONT, DRAW_DIMMED | DRAW_RIGHT);
            } else {
                Window_DrawFrameTextColored(shop->windows[WINDOW_ITEM_LIST], 12, i * 2 + 1, 7, 2, priceText, tile, 0, 3,
                    SHOP_FONT, DRAW_RIGHT);
            }
            tile += 16;
            MenuSprites_Show((u16)(i + SPRITE_LIST_ICONS), 1);
        }
        for (count = 0, i = 0; i < STOCK_SIZE - 1; i++) {
            if (sOpenItemStock[i] != STOCK_END) {
                count++;
            }
        }
        if (count <= LIST_ROWS) {
            return;
        }
        MenuSprites_Show(SPRITE_SCROLL_BAR, 1);
        barOffset = shop->scrollRow * 96 / (count - LIST_ROWS);
        MenuSprites_SetPos(SPRITE_SCROLL_BAR, 232, barOffset + 40);
        return;
    }

    if (mode == ITEM_LIST_SELL) {
        for (i = 0; i < LIST_ROWS; i++) {
            id = gSaveData.itemStacks[i + shop->scrollRow].id;
            if (id >= FIRST_WEAPON_ID) {
                continue;
            }
            name = Item_GetName((s16)id);
            Window_DrawFrameTextColored(shop->windows[WINDOW_ITEM_LIST], 4, i * 2 + 1, 9, 2, name, tile, 0, 3,
                SHOP_FONT, DRAW_NORMAL);
            tile += 18;
            id = gSaveData.itemStacks[i + shop->scrollRow].id;
            Text_FromNumber(((ItemRecord *)Item_GetRecord(id))->price / 2, 6, priceText, 0);
            priceText[6] = LETTER_MONEY;
            priceText[7] = LETTER_END;
            Window_DrawFrameTextColored(shop->windows[WINDOW_ITEM_LIST], 12, i * 2 + 1, 7, 2, priceText, tile, 0, 3,
                SHOP_FONT, DRAW_RIGHT);
            tile += 16;
            MenuSprites_Show((u16)(i + SPRITE_LIST_ICONS), 1);
        }
        for (count = 0, i = 0; i < MAX_STACKS; i++) {
            if (gSaveData.itemStacks[i].count != 0) {
                count++;
            }
        }
        if (count <= LIST_ROWS) {
            return;
        }
        barOffset = shop->scrollRow * 960 / ((count - LIST_ROWS) * 10);
        MenuSprites_Show(SPRITE_SCROLL_BAR, 1);
        MenuSprites_SetPos(SPRITE_SCROLL_BAR, 232, (s16)barOffset + 40);
        return;
    }

    if (mode == EQUIP_LIST_BUY) {
        for (i = 0; i < LIST_ROWS; i++) {
            id = sOpenEquipStock[i + shop->scrollRow];
            if (id >= EQUIP_ID_LIMIT) {
                continue;
            }
            price = ((EquipRecord *)Equip_GetRecord(id))->price;
            name = Item_GetName((s16)sOpenEquipStock[i + shop->scrollRow]);
            if (price > gSaveData.money) {
                Window_DrawFrameTextColored(shop->windows[WINDOW_ITEM_LIST], 4, i * 2 + 1, 9, 2, name, tile, 0, 3,
                    SHOP_FONT, DRAW_DIMMED);
            } else {
                Window_DrawFrameTextColored(shop->windows[WINDOW_ITEM_LIST], 4, i * 2 + 1, 9, 2, name, tile, 0, 3,
                    SHOP_FONT, DRAW_NORMAL);
            }
            tile += 18;
            Text_FromNumber(price, 6, priceText, 0);
            priceText[6] = LETTER_MONEY;
            priceText[7] = LETTER_END;
            if (price > gSaveData.money) {
                Window_DrawFrameTextColored(shop->windows[WINDOW_ITEM_LIST], 12, i * 2 + 1, 7, 2, priceText, tile, 0, 3,
                    SHOP_FONT, DRAW_DIMMED | DRAW_RIGHT);
            } else {
                Window_DrawFrameTextColored(shop->windows[WINDOW_ITEM_LIST], 12, i * 2 + 1, 7, 2, priceText, tile, 0, 3,
                    SHOP_FONT, DRAW_RIGHT);
            }
            tile += 18;
            MenuSprites_Show((u16)(i + SPRITE_LIST_ICONS), 1);
            id = sOpenEquipStock[i + shop->scrollRow];
            if (id < FIRST_ARMOR_ID) {
                MenuSprites_SetAnim((u16)(i + SPRITE_LIST_ICONS), EQUIP_ICON_WEAPON);
            } else if (id < FIRST_ACCESSORY_ID) {
                MenuSprites_SetAnim((u16)(i + SPRITE_LIST_ICONS), EQUIP_ICON_ARMOR);
            } else if (id < EQUIP_ID_END) {
                MenuSprites_SetAnim((u16)(i + SPRITE_LIST_ICONS), EQUIP_ICON_ACCESSORY);
            }
        }
        for (count = 0, i = 0; i < STOCK_SIZE; i++) {
            if (sOpenEquipStock[i] != STOCK_END) {
                count++;
            }
        }
        if (count <= LIST_ROWS) {
            return;
        }
        MenuSprites_Show(SPRITE_SCROLL_BAR, 1);
        barOffset = shop->scrollRow * 96 / (count - LIST_ROWS);
        MenuSprites_SetPos(SPRITE_SCROLL_BAR, 232, barOffset + 40);
        return;
    }

    if (mode == EQUIP_LIST_SELL) {
        for (i = 0; i < LIST_ROWS; i++) {
            id = gSaveData.equipment[i + shop->scrollRow].kind;
            if (id >= EQUIP_ID_LIMIT) {
                continue;
            }
            name = Item_GetName((s16)id);
            Window_DrawFrameTextColored(shop->windows[WINDOW_ITEM_LIST], 4, i * 2 + 1, 9, 2, name, tile, 0, 3,
                SHOP_FONT, DRAW_NORMAL);
            tile += 18;
            id = gSaveData.equipment[i + shop->scrollRow].kind;
            Text_FromNumber(((EquipRecord *)Equip_GetRecord(id))->price / 2, 6, priceText, 0);
            priceText[6] = LETTER_MONEY;
            priceText[7] = LETTER_END;
            Window_DrawFrameTextColored(shop->windows[WINDOW_ITEM_LIST], 12, i * 2 + 1, 7, 2, priceText, tile, 0, 3,
                SHOP_FONT, DRAW_RIGHT);
            tile += 18;
            MenuSprites_Show((u16)(i + SPRITE_LIST_ICONS), 1);
            owner = gSaveData.equipment[i + shop->scrollRow].owner;
            if (owner != -1 && owner != 0) {
                MenuSprites_SetAnim((u16)(i + SPRITE_LIST_ICONS), EQUIP_ICON_WORN);
                continue;
            }
            id = gSaveData.equipment[i + shop->scrollRow].kind;
            if (id < FIRST_ARMOR_ID) {
                MenuSprites_SetAnim((u16)(i + SPRITE_LIST_ICONS), EQUIP_ICON_WEAPON);
            } else if (id < FIRST_ACCESSORY_ID) {
                MenuSprites_SetAnim((u16)(i + SPRITE_LIST_ICONS), EQUIP_ICON_ARMOR);
            } else {
                MenuSprites_SetAnim((u16)(i + SPRITE_LIST_ICONS), EQUIP_ICON_ACCESSORY);
            }
        }
        for (count = 0, i = 0; i < MAX_EQUIPMENT; i++) {
            if (gSaveData.equipment[i].id != 0) {
                count++;
            }
        }
        if (count <= LIST_ROWS) {
            return;
        }
        MenuSprites_Show(SPRITE_SCROLL_BAR, 1);
        barOffset = shop->scrollRow * 96 / (count - LIST_ROWS);
        MenuSprites_SetPos(SPRITE_SCROLL_BAR, 232, barOffset + 40);
        return;
    }
}

/* 0x0228E2C8 closes the window of Shop_ShowItemList and hides its sprites. */
void Shop_CloseItemList(Shop *shop)
{
    u32 i;

    if ((shop->openWindows & (1 << WINDOW_ITEM_LIST)) == 0) {
        return;
    }
    MenuSprites_Show(SPRITE_SCROLL_BAR, 0);
    for (i = 0; i < LIST_ROWS; i++) {
        MenuSprites_Show(i + SPRITE_LIST_ICONS, 0);
    }
    shop->openWindows &= ~(1 << WINDOW_ITEM_LIST);
    Window_FillText(shop->windows[WINDOW_ITEM_LIST], WINDOW_ALL, WINDOW_ALL, WINDOW_ALL, WINDOW_ALL, WINDOW_FILL);
    Graphic_Release(shop->windowGraphics[WINDOW_ITEM_LIST]);
    Window_Close(shop->windows[WINDOW_ITEM_LIST]);
}

/* 0x0228E35C shows one item on the upper screen: name, description, and which of five places it reaches. */
void ItemShop_ShowItemInfo(Shop *shop, u16 itemId)
{
    WindowSetup setup;
    u8 inRange[5];
    ItemRecord *item = Item_GetRecord(itemId);

    if ((shop->openWindows & (1 << WINDOW_ITEM_INFO)) == 0) {
        shop->openWindows |= 1 << WINDOW_ITEM_INFO;
        shop->windowGraphics[WINDOW_ITEM_INFO] = WindowGraphic_LoadSub(GRAPHIC_INFO_FRAME, -1, 3);
        setup.flags = WINDOW_SUB;
        setup.x = 16;
        setup.y = 4;
        setup.graphic = shop->windowGraphics[WINDOW_ITEM_INFO];
        setup.graphicX = 0;
        setup.graphicY = 0;
        setup.width = 15;
        setup.height = 16;
        setup.frameFill = 0;
        setup.textFill = 0;
        setup.textTiles = 360;
        setup.frameTiles = 0;
        setup.objTiles = NO_TILES;
        setup.callback = 0;
        shop->windows[WINDOW_ITEM_INFO] = Window_Open(&setup);
    }
    Window_FillText(shop->windows[WINDOW_ITEM_INFO], WINDOW_ALL, WINDOW_ALL, WINDOW_ALL, WINDOW_ALL, WINDOW_FILL);
    Window_DrawText(shop->windows[WINDOW_ITEM_INFO], 1, 1, 10, 2, Item_GetName(itemId), 0, SHOP_FONT, DRAW_UPPER);
    Window_DrawText(shop->windows[WINDOW_ITEM_INFO], 1, 5, 13, 8, Item_GetDescription(itemId), 20, SHOP_FONT, DRAW_UPPER);
    MenuSprites_Show(ITEM_SPRITE_RANGE_LABEL, 1);
    MenuSprites_Show(ITEM_SPRITE_RANGE_DOTS, 1);
    inRange[0] = item->range1;
    inRange[1] = item->range2;
    inRange[2] = item->range3;
    inRange[3] = item->range4;
    inRange[4] = item->range5;
    ItemShop_LightRangeDots(item->fixedRange, inRange, 4);
}

/* 0x0228E530 closes the window of ItemShop_ShowItemInfo and hides its sprites. */
void ItemShop_CloseItemInfo(Shop *shop)
{
    u32 i;

    if ((shop->openWindows & (1 << WINDOW_ITEM_INFO)) == 0) {
        return;
    }
    MenuSprites_Show(ITEM_SPRITE_RANGE_LABEL, 0);
    MenuSprites_Show(ITEM_SPRITE_RANGE_DOTS, 0);
    shop->openWindows &= ~(1 << WINDOW_ITEM_INFO);
    for (i = 0; i < 8; i++) {
        MenuSprites_Show(i + 7, 0);
    }
    Window_FillText(shop->windows[WINDOW_ITEM_INFO], WINDOW_ALL, WINDOW_ALL, WINDOW_ALL, WINDOW_ALL, WINDOW_FILL);
    Graphic_Release(shop->windowGraphics[WINDOW_ITEM_INFO]);
    Window_Close(shop->windows[WINDOW_ITEM_INFO]);
}

/* 0x0228E5D0 lets the five range dots change colour: bright where the item reaches, dark elsewhere. Each dot has two colours
 * of the palette row, from colour 6 on. */
void ItemShop_LightRangeDots(u8 fixedRange, u8 *inRange, u16 paletteRow)
{
    u16 firstColor;
    u16 i;

    firstColor = paletteRow * 16 + COLORS_OBJ;
    Palette_RestoreSub(firstColor, 16);
    if (fixedRange == 0) {
        for (i = 0; i < 5; i++) {
            if (inRange[i] != 0) {
                Palette_MoveToColor(COLOR_FREE_A, 1, 32, Palette_GetShownSub((s16)(firstColor + 6 + i * 2)));
                Palette_MoveToColor(COLOR_FREE_B, 1, 32, Palette_GetShownSub((s16)(firstColor + 7 + i * 2)));
            } else {
                Palette_MoveToColor(COLOR_GREY_A, 1, 32, Palette_GetShownSub((s16)(firstColor + 6 + i * 2)));
                Palette_MoveToColor(COLOR_GREY_B, 1, 32, Palette_GetShownSub((s16)(firstColor + 7 + i * 2)));
            }
        }
    } else {
        for (i = 0; i < 5; i++) {
            if (inRange[i] != 0) {
                Palette_MoveToColor(COLOR_FIXED_A, 1, 32, Palette_GetShownSub((s16)(firstColor + 6 + i * 2)));
                Palette_MoveToColor(COLOR_FIXED_B, 1, 32, Palette_GetShownSub((s16)(firstColor + 7 + i * 2)));
            } else {
                Palette_MoveToColor(COLOR_GREY_A, 1, 32, Palette_GetShownSub((s16)(firstColor + 6 + i * 2)));
                Palette_MoveToColor(COLOR_GREY_B, 1, 32, Palette_GetShownSub((s16)(firstColor + 7 + i * 2)));
            }
        }
    }
    Palette_MarkChangedSub();
}

/* 0x0228E7A8 draws how many of an item the player has, in the lower right corner. */
void ItemShop_ShowOwnedCount(Shop *shop, u32 itemId)
{
    WindowSetup setup;
    u16 countText[10];
    u32 window = WINDOW_OWNED_COUNT;
    u32 i;
    s32 palette = 0;
    s32 count;
    u16 tile;

    if ((shop->openWindows & (1 << WINDOW_OWNED_COUNT)) == 0) {
        shop->openWindows |= 1 << WINDOW_OWNED_COUNT;
        shop->windowGraphics[window] = WindowGraphic_LoadMain(GRAPHIC_SHOP_PARTS, -1, (s8)palette);
        setup.flags = 0;
        setup.x = 16;
        setup.y = 19;
        setup.graphic = shop->windowGraphics[window];
        setup.graphicX = 16;
        setup.graphicY = 5;
        setup.width = 14;
        setup.height = 4;
        setup.frameFill = 0;
        setup.textFill = 0;
        setup.textTiles = NO_TILES;
        setup.frameTiles = 20;
        setup.objTiles = NO_TILES;
        setup.callback = 0;
        shop->windows[window] = Window_Open(&setup);
    }
    Window_FillText(shop->windows[window], WINDOW_ALL, WINDOW_ALL, WINDOW_ALL, WINDOW_ALL, WINDOW_FILL);

    count = 0;
    for (i = 0; i < MAX_STACKS; i++) {
        if (itemId == gSaveData.itemStacks[i].id) {
            count = gSaveData.itemStacks[i].count;
        }
    }
    tile = 0;
    Window_DrawFrameTextColored(shop->windows[window], 1, 1, 4, 2, Text_Get(&gShopTexts, TEXT_OWNED), tile, 0, 3,
        SHOP_FONT, DRAW_RIGHT);
    tile += 8;
    Text_FromNumber(count, 3, countText, 0);
    countText[3] = LETTER_END;
    Window_DrawFrameTextColored(shop->windows[window], 8, 1, 4, 2, countText, tile, 0, 3, SHOP_FONT, DRAW_RIGHT);
}

/* 0x0228E980 closes the window of ItemShop_ShowOwnedCount. */
void ItemShop_CloseOwnedCount(Shop *shop)
{
    if ((shop->openWindows & (1 << WINDOW_OWNED_COUNT)) == 0) {
        return;
    }
    shop->openWindows &= ~(1 << WINDOW_OWNED_COUNT);
    Window_FillText(shop->windows[WINDOW_OWNED_COUNT], WINDOW_ALL, WINDOW_ALL, WINDOW_ALL, WINDOW_ALL, WINDOW_FILL);
    Graphic_Release(shop->windowGraphics[WINDOW_OWNED_COUNT]);
    Window_Close(shop->windows[WINDOW_OWNED_COUNT]);
}

/* 0x0228E9DC shows one piece of equipment on the upper screen: name, description, who can wear it and from which level. */
void EquipShop_ShowEquipInfo(Shop *shop, u32 equipId)
{
    WindowSetup setup;
    u16 levelText[10];
    u16 *familyName;
    EquipRecord *equip = Equip_GetRecord(equipId);
    u32 window = WINDOW_ITEM_INFO;
    u16 halfTile;               /* number of the next text tile, divided by 2 */
    s32 palette = 3;

    if ((shop->openWindows & (1 << WINDOW_ITEM_INFO)) == 0) {
        shop->openWindows |= 1 << WINDOW_ITEM_INFO;
        shop->windowGraphics[window] = WindowGraphic_LoadSub(GRAPHIC_INFO_FRAME, -1, (s8)palette);
        setup.flags = WINDOW_SUB;
        setup.x = 16;
        setup.y = 4;
        setup.graphic = shop->windowGraphics[window];
        setup.graphicX = 16;
        setup.graphicY = 0;
        setup.width = 15;
        setup.height = 17;
        setup.frameFill = 0;
        setup.textFill = 0;
        setup.textTiles = 384;
        setup.frameTiles = 0;
        setup.objTiles = NO_TILES;
        setup.callback = 0;
        shop->windows[window] = Window_Open(&setup);
    }
    Window_FillText(shop->windows[window], WINDOW_ALL, WINDOW_ALL, WINDOW_ALL, WINDOW_ALL, WINDOW_FILL);

    halfTile = 0;
    Window_DrawText(shop->windows[window], 3, 1, 10, 2, Item_GetName(equipId), (u16)(halfTile * 2), SHOP_FONT, DRAW_UPPER);
    halfTile += 20;
    Window_DrawText(shop->windows[window], 1, 3, 13, 8, Item_GetDescription(equipId), (u16)(halfTile * 2),
        SHOP_FONT, DRAW_UPPER);
    halfTile += 104;
    if (equip->family < FAMILIES) {
        familyName = Text_Get(&gShopTexts, equip->family + TEXT_FIRST_FAMILY);
    } else {
        familyName = Text_Get(&gShopTexts, TEXT_ALL_SPECIES);
    }
    Window_DrawText(shop->windows[window], 2, 14, 6, 2, familyName, (u16)(halfTile * 2), SHOP_FONT, DRAW_UPPER);
    halfTile += 12;
    Text_FromNumber(equip->level, 2, &levelText[3], 0);
    levelText[0] = LETTER_SLASH;
    levelText[1] = LETTER_L;
    levelText[2] = LETTER_V;
    levelText[5] = LETTER_OR_MORE;
    levelText[6] = LETTER_END;
    Window_DrawText(shop->windows[window], 8, 14, 6, 2, levelText, (u16)(halfTile * 2), SHOP_FONT, DRAW_UPPER);

    MenuSprites_Show(EQUIP_SPRITE_ICON, 1);
    if (equipId < FIRST_ARMOR_ID) {
        MenuSprites_SetAnim(EQUIP_SPRITE_ICON, EQUIP_ICON_WEAPON);
    } else if (equipId < FIRST_ACCESSORY_ID) {
        MenuSprites_SetAnim(EQUIP_SPRITE_ICON, EQUIP_ICON_ARMOR);
    } else {
        MenuSprites_SetAnim(EQUIP_SPRITE_ICON, EQUIP_ICON_ACCESSORY);
    }
    if (equip->family < FAMILIES) {
        MenuSprites_Show(EQUIP_SPRITE_FAMILY, 1);
        MenuSprites_SetAnim(EQUIP_SPRITE_FAMILY, equip->family);
    } else {
        MenuSprites_Show(EQUIP_SPRITE_FAMILY, 0);
    }
}

/* 0x0228ECDC closes the window of EquipShop_ShowEquipInfo and hides its sprites. */
void EquipShop_CloseEquipInfo(Shop *shop)
{
    if ((shop->openWindows & (1 << WINDOW_ITEM_INFO)) == 0) {
        return;
    }
    shop->openWindows &= ~(1 << WINDOW_ITEM_INFO);
    MenuSprites_Show(EQUIP_SPRITE_ICON, 0);
    MenuSprites_Show(EQUIP_SPRITE_FAMILY, 0);
    Window_FillText(shop->windows[WINDOW_ITEM_INFO], WINDOW_ALL, WINDOW_ALL, WINDOW_ALL, WINDOW_ALL, WINDOW_FILL);
    Graphic_Release(shop->windowGraphics[WINDOW_ITEM_INFO]);
    Window_Close(shop->windows[WINDOW_ITEM_INFO]);
}

/* 0x0228ED50 puts the Digimon of the party on the upper screen, three in a row; each takes a pose that shows whether its level
 * and its species family allow the piece of equipment. */
void EquipShop_ShowParty(Shop *shop, u16 equipId)
{
    u16 i;
    u16 member;
    u16 conditionsMet;
    DigimonData *digimon;
    EquipRecord *equip;
    MapCharacter *character;

    if (shop->partyShown == 0) {
        member = 0;
        for (i = 0; i < MAX_PARTY; i++) {
            if (gSaveData.party[i] != 0) {
                digimon = Digimon_Find(gSaveData.party[i]);
                sPartyCharacters[member] = Character_CreateSub(Species_GetCharacter(digimon->species),
                    (member / 3) * 8 + 20 + (member % 3) * 40, (member / 3) * 58 + 114, member);
                character = Character_GetSub(sPartyCharacters[member]);
                character->priority = 1;
                Character_SetFlagsSub(sPartyCharacters[member], CHARACTER_ON_SCREEN);
                Character_TurnOffSub(sPartyCharacters[member]);
                Character_SetPose(character, POSE_UP);
                member++;
            }
        }
        shop->partyShown = 1;
    }
    member = 0;
    for (i = 0; i < MAX_PARTY; i++) {
        if (gSaveData.party[i] != 0) {
            digimon = Digimon_Find(gSaveData.party[i]);
            equip = Equip_GetRecord(equipId);
            conditionsMet = 0;
            if (equip->level <= digimon->level) {
                conditionsMet++;
            }
            if (equip->family > FAMILIES - 1) {
                conditionsMet++;
            } else if (equip->family == digimon->family) {
                conditionsMet++;
            }
            character = Character_GetSub(sPartyCharacters[member]);
            if (conditionsMet == 2) {
                Character_SetPose(character, POSE_CHEER);
            } else {
                Character_SetPose(character, POSE_CANNOT_WEAR);
            }
            member++;
        }
    }
}

/* 0x0228EF3C removes the party from the upper screen. */
void EquipShop_RemoveParty(Shop *shop)
{
    if (shop->partyShown == 0) {
        return;
    }
    shop->partyShown = 0;
    Character_RemoveAllSub();
}

/* 0x0228EF5C opens the empty frame behind the party. */
void EquipShop_OpenPartyWindow(Shop *shop)
{
    WindowSetup setup;

    if (shop->openWindows & (1 << WINDOW_PARTY)) {
        return;
    }
    shop->openWindows |= 1 << WINDOW_PARTY;
    shop->windowGraphics[WINDOW_PARTY] = WindowGraphic_LoadSub(GRAPHIC_INFO_FRAME, -1, 3);
    setup.flags = WINDOW_SUB;
    setup.x = 0;
    setup.y = 13;
    setup.graphic = shop->windowGraphics[WINDOW_PARTY];
    setup.graphicX = 47;
    setup.graphicY = 8;
    setup.width = 16;
    setup.height = 10;
    setup.frameFill = 0;
    setup.textFill = 0;
    setup.textTiles = 320;
    setup.frameTiles = 0;
    setup.objTiles = NO_TILES;
    setup.callback = 0;
    shop->windows[WINDOW_PARTY] = Window_Open(&setup);
}

/* 0x0228F008 closes the frame of EquipShop_OpenPartyWindow. */
void EquipShop_ClosePartyWindow(Shop *shop)
{
    if ((shop->openWindows & (1 << WINDOW_PARTY)) == 0) {
        return;
    }
    shop->openWindows &= ~(1 << WINDOW_PARTY);
    Window_FillText(shop->windows[WINDOW_PARTY], WINDOW_ALL, WINDOW_ALL, WINDOW_ALL, WINDOW_ALL, WINDOW_FILL);
    Graphic_Release(shop->windowGraphics[WINDOW_PARTY]);
    Window_Close(shop->windows[WINDOW_PARTY]);
}
