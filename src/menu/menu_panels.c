/* The panels of the menus: one Digimon with its values, moves, traits and equipment, and the lists of the bag.
 *
 * A panel is one part of a menu, mostly in a window of its own. All kinds work alike:
 *   X_Open(index, setup)   copies the setup of the caller, makes the sprites; the texts are written with the next update
 *   X_Set...(index, ...)   gives it something else to show and marks it with PANEL_REDRAW
 *   X_UpdateAll          every frame, called by MenuPanels_Task: puts the sprites where the window is, writes the texts
 *                          again
 *   X_DeleteSprites(index), then X_Close(index): the callers call both, in this order
 * MenuPanels_Start has to come first, MenuPanels_Stop last.
 * Besides: help texts, buttons at the lower edge, windows that slide and shrink, and the board with the party for the item
 * menu.
 *
 * 134 functions, arm9 0x0206700C-0x02074720.
 *   .rodata 0x021191F8-0x021192A8
 *   .data   0x02125178-0x02125248
 *   .bss    0x0217EA10-0x02180F84
 * Flag: -ipa file. */
#include "types.h"
#include "shared/battle.h"
#include "shared/common.h"
#include "shared/engine.h"
#include "shared/graphics.h"
#include "shared/menu.h"
#include "shared/nitro_sdk.h"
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

/* state of a panel */
enum {
    PANEL_IN_USE = 1,
    PANEL_REDRAW = 2            /* write the texts again with the next update */
};

enum {
    /* NO_WINDOW as the window of a panel: it is drawn without one, and x and y count from the edge of the screen */
    NO_SPRITE = -1,
    NONE = 0xffff,              /* no move, no trait, no equipment, no member */
    PANELS_PRIORITY = 0x11e     /* of MenuPanels_Task */
};

/* flags of WindowShrink, beside SHRINK_CLEAR_TEXT and SHRINK_CLOSE_WINDOW */
enum {
    SHRINK_ACTIVE = 1
};

/* images, numbers for Sprite_CreateMain and Sprite_CreateSub */
enum {
    IMAGE_SWITCH = 0x175,       /* "Y Switch", below the moves of the list */
    IMAGE_RANGE_LABEL = 0x18b,  /* "Range", between name and description of an item */
    IMAGE_HP_MP_LABELS = 0x1ee,
    IMAGE_PARTY_SLOT = 0x1f0,
    IMAGE_PARTY_RESERVE = 0x1f1, /* "ReliefDigimon", in the lower left, where no slot is */
    IMAGE_RANGE_DOTS = 0x1f2,   /* five dots, RangeDots_SetColors lights them */
    IMAGE_FRIENDSHIP = 0x1f4,   /* one of the three marks; animations 0 to 5: empty to full */
    IMAGE_MOVE_LIST_HEADER = 0x1f7 /* animation 0: power and range, 1: level */
};

/* animations of IMAGE_EQUIP_KIND */
enum {
    EQUIP_WEAPON = 0,
    EQUIP_ARMOR = 1,
    EQUIP_ACCESSORY = 2,
    EQUIP_NONE = 6
};

/* what the numbers of the items stand for */
enum {
    FIRST_ITEM = 0x56,
    ITEM_KINDS = 57,
    FIRST_WEAPON = 0x8f,
    LAST_WEAPON = 0xb0,
    LAST_ARMOR = 0xea,
    LAST_ACCESSORY = 0x120,
    FIRST_KEY_ITEM = 0x121,
    KEY_ITEM_KINDS = 131
};

/* letters that text.h does not have */
enum {
    LETTER_TIMES = 0x55         /* the sign x in front of a number of items */
};

/* texts of Text_GetSystemText and Help_GetText */
enum {
    SYSTEM_TEXT_NO_PERSONALITY = 0x10,
    SYSTEM_TEXT_NO_EQUIPMENT = 0x15,
    SYSTEM_TEXT_TRAIT_COUNT = 0xf2,     /* only the number of CODE_INSERT_7 */
    HELP_TEXT_BAG_EMPTY = 0x17
};

/* rows of the lists */
enum {
    SHOWN_ROWS = 6,             /* of items and key items */
    MOVE_ROWS = 6,              /* 0 to 3: the moves of the Digimon, 4: always empty, 5: the move that its species has */
    OWN_MOVE_ROW = 5,
    TRAIT_ROWS = 4
};

/* the two colours of a lit dot, see RangeDots_SetColors */
enum {
    DOT_ORANGE_LIGHT = 0x31f,
    DOT_ORANGE_DARK = 0x115f,
    DOT_BLUE_LIGHT = 0x7f46,
    DOT_BLUE_DARK = 0x7d00
};

/* ---- types ---- */

/* Records of other files, only the parts used here. */

/* The object of a sprite: 0207C2F4 (main screen), 0207C338 (sub screen). */
typedef struct Sprite {
    u8 pad0[2];
    s16 x;                  /* 0x02: pixels */
    u8 pad4[2];
    s16 y;                  /* 0x06 */
} Sprite;

/* An open window: 0204FBDC. */
typedef struct Window {
    u8 pad0[0xe];
    s16 x;                  /* 0x0e: tiles */
    s16 y;                  /* 0x10 */
    s16 width;              /* 0x12 */
    s16 height;             /* 0x14 */
    u8 pad16[0xa];
    u16 *frame;             /* 0x20: map of the frame */
    u8 pad24[5];
    u8 graphic;             /* 0x29: number for Graphic_Get */
    s16 graphicX;           /* 0x2a: place of the window in the graphic, tiles */
    s16 graphicY;           /* 0x2c */
} Window;

/* A written text and the tiles it takes: 02051330, 02051BC4, 020525B0. */
typedef struct Text {
    u32 flags;              /* 0x00: DRAW_ */
    s16 bg;                 /* 0x04 */
    s16 palette;            /* 0x06 */
    s16 color;              /* 0x08 */
    s16 tile;               /* 0x0a */
    s16 font;               /* 0x0c: FONT_ */
    s16 spacing;            /* 0x0e */
    s16 fixedWidth;         /* 0x10 */
    s16 width;              /* 0x12: tiles; 0 = not in use */
    s16 height;             /* 0x14 */
    s16 x;                  /* 0x16 */
    s16 y;                  /* 0x18 */
    void *buffer;           /* 0x1c: the tiles */
    void *map;              /* 0x20 */
    s32 priorities;         /* 0x24: two halfwords, one for the background and one for sprites */
} Text;                     /* 0x28 */

/* A bar with a value: 02052EC8, 02052F98, 020533B4, 0205335C. */
typedef struct Gauge {
    u8 kind;                /* 0x00: 0 HP, 1 MP */
    u8 bg;                  /* 0x01 */
    u16 tile;               /* 0x02 */
    u8 palette;             /* 0x04 */
    u8 backColor;           /* 0x05 */
    u8 width;               /* 0x06: tiles */
    u8 pad7;
    s32 value;              /* 0x08 */
    s32 value2;             /* 0x0c */
    s32 max;                /* 0x10 */
    u8 pad14[0xa4 - 0x14];
} Gauge;                    /* 0xa4 */

/* 02032E4C */
typedef struct Move {
    u8 pad0[2];
    s16 mpCost;
    u8 element;
    u8 kind;                /* 0 = does damage, only then a power is shown */
    u8 pad6[2];
    s16 power;              /* value of the first effect */
    u8 pada[6];
    u32 otherBits : 24;     /* 0x10 */
    u32 zone5 : 1;          /* the five places that the move reaches */
    u32 zone4 : 1;
    u32 zone3 : 1;
    u32 zone2 : 1;
    u32 zone1 : 1;
    u32 moreBits : 2;
    u32 fixed : 1;          /* the player can not move the range */
    u8 pad14[4];
    u8 level;               /* 0x18 */
} Move;

/* 02032D88 */
typedef struct Item {
    u8 pad0[0x10];
    u32 otherBits : 24;     /* 0x10: the same bits as in Move */
    u32 zone5 : 1;
    u32 zone4 : 1;
    u32 zone3 : 1;
    u32 zone2 : 1;
    u32 zone1 : 1;
    u32 moreBits : 2;
    u32 fixed : 1;
} Item;

/* 02032CCC */
typedef struct Equip {
    u8 pad0[2];
    u8 level;               /* the Digimon needs this level */
    u8 family;
} Equip;

typedef struct Task {
    u8 pad0[0x10];
    void (*onEnd)(void);    /* 0x10 */
} Task;

/* The task of 0202A7C4 with what MenuButtons_Start puts in. */
typedef struct ButtonTask {
    u8 pad0[0x50];
    s16 *result;            /* 0x50: gets the value of the chosen button */
    s16 value0;             /* 0x54 */
    u16 keys0;              /* 0x56 */
    s16 value1;             /* 0x58 */
    u16 keys1;              /* 0x5a */
} ButtonTask;

/* A screen file: a map of tiles. */
typedef struct ScreenData {
    u16 width;              /* pixels */
    u16 height;
    u8 pad4[8];
    u8 data[1];             /* 0x0c */
} ScreenData;

/* 0204F4FC */
typedef struct Graphic {
    u8 pad0[6];
    s16 tile;               /* 0x06 */
    u8 pad8[2];
    s16 palette;            /* 0x0a */
    u8 padc[0x1c];
    ScreenData *screen;     /* 0x28 */
} Graphic;

/* The panels of this file. Everywhere: x and y in tiles, from the corner of the window; tile = first of the tiles for the
 * texts; ...Palette = palette of a sprite. tileCount notes how many tiles the texts take, nobody reads it (exception:
 * StatusPanel). A Setup is what the caller fills in. */

typedef struct MenuPanels {
    s8 graphicMain;         /* 0x00: number of the loaded graphic, -1 = none */
    s8 graphicSub;          /* 0x01 */
    s16 users;              /* 0x02 */
    Task *task;             /* 0x04 */
    s32 buttonTask;         /* 0x08: NO_TASK = none */
} MenuPanels;

typedef struct WindowSlide {
    u8 active;
    u8 window;
    s16 goalX;              /* tiles */
    s16 goalY;
    s16 stepX;              /* speed with the sign of the direction, 0 = stays */
    s16 stepY;
    s16 speed;
} WindowSlide;

typedef struct WindowShrink {
    u16 step;
    u8 flags;               /* SHRINK_ */
    u8 window;
    s16 width;              /* 0x04: percent */
    s16 height;             /* 0x06 */
    s16 speed;
} WindowShrink;

typedef struct ProfilePanel {
    u8 window;              /* 0x00 */
    u8 state;
    s16 x;                  /* 0x02 */
    s16 y;                  /* 0x04 */
    u16 pad6;
    DigimonData *digimon;   /* 0x08 */
    s32 sprites[2];         /* 0x0C: labels; IMAGE_HP_LABELS, which is never brought onto the screen */
    u16 labelPalette;       /* 0x14 */
    u16 bestPalette;
    u16 worstPalette;
    u16 pad1a;
    s32 friendshipMarks[3]; /* 0x1C */
    u16 friendshipPalette;  /* 0x28 */
    u16 unreadPalette;      /* 0x2A: guess */
    u8 pad2c[0xa4];
    u16 textColors[5];      /* 0xD0: 0 personality, 1 growth, 2 number of traits; the others are not used */
    s16 priority;           /* 0xDA */
    s16 bg;
    s16 tile;
    u16 font;               /* 0xE0 */
    u16 flags;              /* 0xE2 */
    s16 tileCount;
    u16 padE6;
    Text texts[5];          /* 0xE8: as textColors */
    s16 bestElement;        /* 0x1B0: element with the greatest and with the smallest resistance, -1 = none */
    s16 worstElement;
} ProfilePanel;             /* 0x1B4 */

typedef struct StatusPanel {
    u8 window;              /* 0x000 */
    u8 state;               /* 0x001 */
    s16 x;                  /* 0x002 */
    s16 y;                  /* 0x004 */
    s16 nameX;              /* 0x006 */
    s16 nameY;              /* 0x008 */
    u8 padA[2];
    DigimonData *digimon;   /* 0x00C */
    s32 sprites[4];         /* 0x010: labels of the values, IMAGE_HP_LABELS, family, stage */
    u16 labelPalette;       /* 0x020 */
    u16 hpLabelPalette;     /* 0x022 */
    u16 iconPalette;        /* 0x024 */
    u16 gaugePalette;       /* 0x026 */
    s16 priority;           /* 0x028 */
    u16 textColors[5];      /* 0x02A: the four stats, aptitude */
    s16 bg;                 /* 0x034 */
    s16 tile;               /* 0x036 */
    u16 font;               /* 0x038 */
    u16 flags;              /* 0x03A */
    s16 tileCount;          /* 0x03C: the tiles of the bonus panel start behind them */
    u8 pad3E[2];
    Gauge hp;               /* 0x040 */
    Gauge mp;               /* 0x0E4 */
    Text texts[9];          /* 0x188: name, the four stats, aptitude, HP, MP, level */
    u8 showBonuses;         /* 0x2F0 */
    u8 pad2F1[3];
} StatusPanel;              /* 0x2F4 */

typedef struct StatBonusPanelSetup {
    u8 window;              /* 0x00 */
    u8 pad1;
    s16 x;                  /* 0x02 */
    s16 y;                  /* 0x04 */
    s16 bonuses[4];         /* 0x06 */
    s16 bg;                 /* 0x0E */
    s16 tile;               /* 0x10 */
    u16 font;               /* 0x12 */
    u16 flags;              /* 0x14 */
} StatBonusPanelSetup;
/* 0217F0E8 */
typedef struct StatBonusPanel {
    u8 window;              /* 0x00 */
    u8 state;               /* 0x01 */
    s16 x;                  /* 0x02: tiles */
    s16 y;                  /* 0x04 */
    s16 bonuses[4];         /* 0x06: change of attack, defense, spirit, speed */
    s16 bg;                 /* 0x0E */
    s16 tile;               /* 0x10 */
    u16 font;               /* 0x12 */
    u16 flags;              /* 0x14 */
    s16 tileCount;
    Text texts[4];          /* 0x18 */
} StatBonusPanel;           /* 0xB8 */

typedef struct MovePanel {
    u8 window;
    u8 state;
    s16 x;
    s16 y;
    s16 nameX;              /* 0x06 */
    s16 nameY;
    u16 moveId;             /* 0x0a: NONE = none */
    s32 labels[4];          /* 0x0c: sMovePanelLabels */
    u16 labelPalette;
    u8 pad1e[2];
    s32 rangeDots;          /* 0x20 */
    u16 rangePalette;
    u8 pad26[2];
    s32 elementIcon;        /* 0x28 */
    u16 elementPalette;
    s16 bg;
    s16 tile;
    u16 font;
    u16 flags;
    u16 tileCount;
    Text texts[4];          /* 0x38: name, MP cost, power, description */
} MovePanel;                /* 0xd8 */

typedef struct MoveListPanel {
    u8 window;              /* 0x000 */
    u8 state;               /* 0x001 */
    s16 x;                  /* 0x002 */
    s16 y;                  /* 0x004 */
    u8 pad6[2];
    DigimonData *digimon;   /* 0x008 */
    u8 pad0c[0x10];
    u16 unreadPalette;      /* 0x01c: guess */
    u8 pad1e[2];
    s32 elementIcons[6];    /* 0x020 */
    u16 elementPalette;     /* 0x038 */
    u16 pad3a;
    s32 rangeDots[6];       /* 0x03c */
    u16 rangePalettes[6];   /* 0x054 */
    s32 header;             /* 0x060 */
    u16 headerPalette;
    u16 pad66;
    s32 switchSprite;       /* 0x068: IMAGE_SWITCH */
    u16 arrowPalette;
    s16 bg;                 /* 0x06e */
    s16 tile;               /* 0x070 */
    u16 font;
    u16 flags;              /* 0x074 */
    u16 tileCount;
    Text rows[4][6];        /* 0x078: for each list */
    u16 *nameTexts[6];      /* the texts of the four lists and the text for each row */
    s16 nameOrder[6];
    u16 *costTexts[6];
    s16 costOrder[6];
    u16 *powerTexts[6];
    s16 powerOrder[6];
    u16 *levelTexts[6];
    s16 levelOrder[6];
    s32 lists[4];           /* 0x4c8: names, MP costs, power, levels */
    u8 showLevels;          /* 0x4d8: 1 = the levels instead of power and range */
    u8 pad4d9[3];
} MoveListPanel;            /* 0x4dc */

typedef struct TraitPanel {
    u8 window;
    u8 state;
    s16 x;
    s16 y;
    s16 nameX;              /* 0x06 */
    s16 nameY;
    u16 traitId;            /* 0x0a: NONE or 0xff = none */
    s32 traitSpecies;
    s32 sprite;             /* 0x10: never made, stays 0, see TraitPanel_UpdateAll */
    u16 spritePalette;      /* guess */
    s16 priority;           /* guess */
    s16 bg;
    s16 tile;
    u16 font;
    u16 flags;
    u16 tileCount;
    u8 pad22[2];
    Text texts[3];          /* 0x24: never used, Window_DrawText writes instead */
} TraitPanel;               /* 0x9c */

typedef struct TraitListPanel {
    u8 window;
    u8 state;
    s16 x;
    s16 y;
    u8 pad6[2];
    DigimonData *digimon;   /* 0x08 */
    s32 title;              /* 0x0c */
    u16 titlePalette;
    s16 bg;
    s16 tile;
    u16 font;
    u16 flags;
    u16 tileCount;
    Text rows[4];           /* 0x1c */
    u16 *nameTexts[4];      /* 0xbc */
    s16 nameOrder[4];       /* 0xcc */
    s32 list;               /* 0xd4 */
} TraitListPanel;           /* 0xd8 */

/* 0217ECDC */
typedef struct EquipPanel {
    u8 window;
    u8 state;
    s16 x;
    s16 y;
    u16 equipId;            /* 0x06 */
    s32 sprites[2];         /* 0x08: kind; family, NO_SPRITE until there is something to show */
    u16 kindPalette;
    u16 familyPalette;
    s16 bg;                 /* only copied */
    s16 tile;
    u16 font;
    u16 flags;
    u16 tileCount;
    u8 pad1e[2];
    Text texts[3];          /* 0x20: never used, Window_DrawText writes instead */
} EquipPanel;               /* 0x98 */
typedef struct WornEquipPanel {
    u8 window;              /* 0x00 */
    u8 state;               /* 0x01 */
    s16 x;                  /* 0x02 */
    s16 y;                  /* 0x04 */
    u8 pad6[2];
    DigimonData *digimon;   /* 0x08 */
    s32 title;              /* 0x0C */
    u16 palette;            /* 0x10 */
    u8 pad12[2];
    s32 kindIcons[3];       /* 0x14: weapon, armor, accessory */
    s32 emptyIcons[3];      /* 0x20: at the same places, always EQUIP_NONE */
    u16 unreadPalette;      /* 0x2C: guess */
    s16 bg;                 /* 0x2E */
    s16 tile;               /* 0x30 */
    u16 font;               /* 0x32 */
    u16 flags;              /* 0x34 */
    u16 tileCount;          /* 0x36 */
    u8 pad38[0x128 - 0x38];
} WornEquipPanel;           /* 0x128 */

/* 0217EBE0 */
typedef struct ItemPanel {
    u8 window;
    u8 state;
    s16 x;                  /* place of the description */
    s16 y;
    s16 nameX;              /* 0x06 */
    s16 nameY;
    u16 itemId;             /* 0x0a */
    s32 rangeLabel;         /* 0x0c: IMAGE_RANGE_LABEL */
    u16 rangeLabelPalette;
    u16 pad12;
    s32 icon;               /* 0x14 */
    u16 iconPalette;
    u16 pad1a;
    s32 rangeDots;          /* 0x1c */
    u16 rangePalette;
    s16 bg;
    s16 tile;
    u16 font;
    u16 flags;
    u16 tileCount;
    Text texts[2];          /* 0x2c: name, description */
} ItemPanel;                /* 0x7c */
typedef struct ItemListPanel {
    u8 window;              /* 0x000 */
    u8 state;               /* 0x001 */
    s16 x;                  /* 0x002 */
    s16 y;                  /* 0x004 */
    s16 count;              /* 0x006: kinds of items in the bag */
    s32 icons[6];           /* 0x008 */
    u16 iconPalette;        /* 0x020 */
    u8 pad22[2];
    s32 rangeDots[6];       /* 0x024 */
    u16 rangePalettes[6];   /* 0x03C */
    s16 bg;                 /* 0x048 */
    s16 tile;               /* 0x04A */
    u16 font;               /* 0x04C */
    u16 flags;              /* 0x04E */
    u16 tileCount;          /* 0x050 */
    s16 first;              /* 0x052 */
    Text nameRows[6];       /* 0x054 */
    Text countRows[7];      /* 0x144 */
    u16 *nameTexts[57];     /* 0x25C: of all items */
    s16 items[58];          /* 0x340: the items in the bag, 0 = FIRST_ITEM */
    u16 *countTexts[6];     /* 0x3B4 */
    s16 countOrder[6];      /* 0x3CC */
    s32 nameList;           /* 0x3D8 */
    s32 countList;          /* 0x3DC */
} ItemListPanel;            /* 0x3E0 */

/* 0217EB0C */
typedef struct KeyItemPanel {
    u8 window;
    u8 state;
    s16 x;
    s16 y;
    u16 itemId;             /* 0x06 */
    s32 icon;               /* 0x08 */
    u16 iconPalette;
    s16 bg;
    s16 tile;
    u16 font;
    u16 flags;
    u16 tileCount;
    Text texts[2];          /* 0x18: name, description */
} KeyItemPanel;             /* 0x68 */
typedef struct KeyItemListPanel {
    u8 window;
    u8 state;
    s16 x;
    s16 y;
    s16 count;              /* 0x006 */
    s32 icons[6];           /* 0x008 */
    u16 iconPalette;        /* 0x020 */
    u8 pad22[0x26];
    s16 bg;                 /* 0x048 */
    s16 tile;
    u16 font;
    u16 flags;
    s16 tileCount;
    s16 first;
    Text rows[13];          /* 0x054 */
    u16 *nameTexts[131];    /* 0x25c: of all key items */
    s16 items[132];         /* 0x468: the key items in the bag, 0 = FIRST_KEY_ITEM */
    s32 list;               /* 0x570 */
} KeyItemListPanel;         /* 0x574 */

typedef struct HpMpPanel {
    u8 window;
    u8 state;
    s16 x;
    s16 y;
    u8 pad6[2];
    DigimonData *digimon;   /* 0x08 */
    s32 labels;             /* 0x0c */
    u16 labelPalette;
    u8 pad12[2];
    s32 familyIcon;         /* 0x14 */
    u16 familyPalette;
    u16 gaugePalette;
    s16 bg;
    s16 tile;
    u16 flags;
    s16 tileCount;
    Text texts[3];          /* 0x24: name, HP, MP */
    Gauge hp;               /* 0x9c */
    Gauge mp;               /* 0x140 */
} HpMpPanel;                /* 0x1e4 */

/* 0217EB74 */
typedef struct ItemCountPanel {
    u8 window;
    u8 state;
    s16 x;
    s16 y;
    u8 pad6[2];
    s32 icon;               /* 0x08 */
    u16 iconPalette;
    s16 count;              /* -1 = shows no number */
    u16 givenX;             /* 0x10: x of the caller; not used, the panel stands in the middle */
    s16 tile;
    u16 flags;
    s16 tileCount;
    u16 *name;              /* 0x18 */
    Text texts[2];          /* 0x1c: never used, Window_DrawText writes instead */
} ItemCountPanel;           /* 0x6c */

/* 0217EC5C: battle panels of the party, slots 0 to 4 = active row, 5 to 7 = reserve row, as in Party_GetIds */
typedef struct PartyBoard {
    u16 members[8];         /* 0x00: number of the battle panel, 0 to 2 active, 3 to 5 reserve, NONE = empty slot */
    s32 digimonIds[8];      /* 0x10 */
    s16 slotX[8];           /* 0x30 */
    s16 slotY[8];           /* 0x40 */
    s16 markX[5];           /* 0x50: only written */
    s16 markY[5];           /* 0x5a */
    s32 slotFrames[5];      /* 0x64: sprites */
    s16 x;                  /* 0x78: pixels */
    s16 y;                  /* 0x7a */
    s32 reserveFrame;       /* 0x7c: sprite of IMAGE_PARTY_RESERVE */
} PartyBoard;               /* 0x80 */

typedef void (*SetSpriteAnim)(s32 sprite, s32 anim, s32 rounds);

/* ---- tables and variables ---- */

/* .rodata 0x021191F8-0x021192A8 */

/* 0x021191F8 0 = main screen, 1 = sub screen */
static const SetSpriteAnim sSetSpriteAnim[2] = { Sprite_SetAnimMain, Sprite_SetAnimSub };
/* 0x02119200 x and y of the eight slots of the board; the first five also those of the frames */
static const s16 sBoardPlaces[8 * 2] = {
    8, 104, 56, 104, 104, 104, 152, 104,
    200, 104, 104, 152, 152, 152, 200, 152,
};
/* 0x02119220 The windows of PanelWindow_Open: x, y, width, height in the graphic. Behind them what the callers put in. */
static const s16 sPanelWindowAreas[17 * 4] = {
    0, 0, 15, 16,       /* 0 StatusPanel */
    32, 0, 15, 16,      /* 1 MovePanel, ItemPanel */
    16, 0, 15, 16,      /* 2 ProfilePanel */
    48, 0, 15, 17,      /* 3 EquipPanel */
    0, 24, 28, 14,      /* 4 MoveListPanel */
    0, 24, 30, 14,      /* 5 ItemListPanel */
    31, 24, 14, 14,     /* 6 no caller */
    31, 24, 16, 14,     /* 7 */
    0, 39, 16, 10,      /* 8 TraitListPanel */
    16, 39, 16, 8,      /* 9 WornEquipPanel */
    0, 52, 32, 7,       /* 10 */
    32, 52, 14, 6,      /* 11 */
    0, 59, 28, 4,       /* 12 ItemCountPanel */
    32, 39, 30, 10,     /* 13 */
    16, 47, 16, 4,      /* 14 */
    0, 17, 20, 6,       /* 15 */
    32, 0, 15, 16,      /* 16 TraitPanel */
};

/* .data 0x02125178-0x02125248 */

/* 0x02125178 images: "Range", "MP", "Effect", "Attr." */
static u16 sMovePanelLabels[4] = { 141, 142, 143, 145 };
/* 0x02125190 */
static s16 sMovePanelLabelPlaces[4 * 2] = { 1, 0, 9, 0, 1, 2, 9, 2 };
/* 0x02125180 */
static TilePos sTraitNamePlaces[4] = { { 2, 1 }, { 2, 3 }, { 2, 5 }, { 2, 7 } };
/* 0x021251D0 */
static TilePos sItemNamePlaces[6] = { { 4, 1 }, { 4, 3 }, { 4, 5 }, { 4, 7 }, { 4, 9 }, { 4, 11 } };
/* 0x02125218 */
static TilePos sMoveLevelPlaces[6] = { { 19, 1 }, { 19, 3 }, { 19, 5 }, { 19, 7 }, { 19, 9 }, { 19, 11 } };
/* 0x021251B8 */
static TilePos sMoveNamePlaces[6] = { { 4, 1 }, { 4, 3 }, { 4, 5 }, { 4, 7 }, { 4, 9 }, { 4, 11 } };
/* 0x021251A0 */
static TilePos sKeyItemNamePlaces[6] = { { 4, 1 }, { 4, 3 }, { 4, 5 }, { 4, 7 }, { 4, 9 }, { 4, 11 } };
/* 0x02125200 */
static TilePos sItemCountPlaces[6] = { { 16, 1 }, { 16, 3 }, { 16, 5 }, { 16, 7 }, { 16, 9 }, { 16, 11 } };
/* 0x021251E8 */
static TilePos sMoveCostPlaces[6] = { { 14, 1 }, { 14, 3 }, { 14, 5 }, { 14, 7 }, { 14, 9 }, { 14, 11 } };
/* 0x02125230 */
static TilePos sMovePowerPlaces[6] = { { 23, 1 }, { 23, 3 }, { 23, 5 }, { 23, 7 }, { 23, 9 }, { 23, 11 } };

/* .bss 0x0217EA10-0x02180F84, sorted by size */

/* 0x0217EA10 */
MenuPanels gMenuPanels;
/* 0x0217EA2C ValueMove: targets, steps and addresses of up to eight variables */
s16 gValueMoveTargets[8];
/* 0x0217EA1C */
s16 gValueMoveSteps[8];
/* 0x0217EA3C */
s16 *gValueMoveVariables[8];
/* 0x0217EA5C */
WindowShrink gWindowShrinks[8];
/* 0x0217EAAC */
WindowSlide gWindowSlides[8];
/* 0x0217EB0C */
KeyItemPanel gKeyItemPanels[1];
/* 0x0217EB74 */
ItemCountPanel gItemCountPanel;
/* 0x0217EBE0 */
ItemPanel gItemPanels[1];
/* 0x0217EC5C */
PartyBoard gPartyBoard;
/* 0x0217ECDC */
EquipPanel gEquipPanels[1];
/* 0x0217ED74 */
TraitPanel gTraitPanels[1];
/* 0x0217EEE8 */
TraitListPanel gTraitListPanels[1];
/* 0x0217EE10 */
MovePanel gMovePanels[1];
/* 0x0217EFC0 */
WornEquipPanel gWornEquipPanels[1];
/* 0x0217F0E8 */
StatBonusPanel gStatBonusPanels[2];
/* 0x0217F258 */
ProfilePanel gProfilePanels[2];
/* 0x0217F5C0 */
ItemListPanel gItemListPanels[1];
/* 0x0217F9A0 */
MoveListPanel gMoveListPanels[1];
/* 0x0217FE7C */
KeyItemListPanel gKeyItemListPanels[1];
/* 0x021803F0 */
HpMpPanel gHpMpPanels[3];
/* 0x0218099C */
StatusPanel gStatusPanels[2];

/* ---- the functions of this file ---- */

void MenuButtons_Check(s32 touchedArea, s32 unused, ButtonTask *task);
void MenuPanels_Task(void);
void WindowSlide_End(u8 window);
u8 WindowSlide_Step(u8 windowId, s16 goalX, s16 goalY, s16 stepX, s16 stepY);
void WindowSlide_UpdateAll(void);
s32 WindowShrink_Step(WindowShrink *shrink);
void WindowShrink_UpdateAll(void);
void WindowShrink_ScaleWidth(u16 *map, u16 fill, s16 percent, s16 width, s16 height);
void WindowShrink_ScaleHeight(u16 *map, u16 fill, s32 percent, s32 width, s16 height);
void ProfilePanel_UpdateAll(void);
void StatusPanel_UpdateAll(void);
void StatBonusPanel_Open(s16 index, StatBonusPanelSetup *setup);
void StatBonusPanel_Close(s16 index);
void StatBonusPanel_SetBonuses(s16 index, s16 attack, s16 defense, s16 spirit, s16 speed);
void StatBonusPanel_UpdateAll(void);
void MovePanel_UpdateAll(void);
void MoveListPanel_UpdateAll(void);
void TraitPanel_UpdateAll(void);
void TraitListPanel_UpdateAll(void);
s32 Equip_GetWornIconAnim(DigimonData *digimon, s32 place);
void EquipPanel_UpdateAll(void);
void WornEquipPanel_UpdateAll(void);
void ItemPanel_UpdateAll(void);
void ItemListPanel_UpdateAll(void);
void KeyItemPanel_UpdateAll(void);
void KeyItemListPanel_UpdateAll(void);
void HpMpPanel_UpdateAll(void);
void ItemCountPanel_Update(void);
u16 *Bag_GetCountText(s16 itemId);
void RangeDots_SetColors(u8 fixed, u8 zone1, u8 zone2, u8 zone3, u8 zone4, u8 zone5, s32 palette, u8 sub);
void PartyBoard_AddMember(u32 member, s32 x, s32 y);
s32 PartyBoard_FindSlot(s32 member);
void PartyBoard_RemoveMember(s32 member);
void PartyBoard_MoveMember(s32 member, s32 x, s32 y);
s32 Number_CountDigits(s32 number);
s32 Text_CountPrinted(u16 *text);
void Text_StartColor(u16 color);
void Text_EndColor(u16 color);
void ProfilePanel_FindElements(ProfilePanel *panel);

/* ---- functions ---- */

/* empties the eight slots (part of PartyBoard_Close) */
static inline void ClearSlots(void)
{
    PartyBoard *board = &gPartyBoard;
    s32 i;

    for (i = 0; i < 8; i++) {
        board->members[i] = NONE;
        board->digimonIds[i] = 0;
        board->slotX[i] = 0;
        board->slotY[i] = 0;
    }
}

/* Friendship, help texts, buttons. */

/* 0x0206700C puts the three marks of the friendship beside each other; x and y in pixels */
void Friendship_SetMarkPositions(s32 x, s32 y, s32 mark1, s32 mark2, s32 mark3, u8 sub)
{
    Sprite *sprite1;
    Sprite *sprite2;
    Sprite *sprite3;
    s16 spriteY;

    if (sub == 0) {
        sprite1 = Sprite_GetMain(mark1);
        sprite2 = Sprite_GetMain(mark2);
        sprite3 = Sprite_GetMain(mark3);
    } else {
        sprite1 = Sprite_GetSub(mark1);
        sprite2 = Sprite_GetSub(mark2);
        sprite3 = Sprite_GetSub(mark3);
    }
    spriteY = y;
    sprite1->x = x;
    sprite1->y = spriteY;
    sprite2->x = x + 14;
    sprite2->y = spriteY;
    sprite3->x = x + 28;
    sprite3->y = spriteY;
}

/* 0x02067094 fills the three marks up to a value from 0 to 100, each stands for a third: 0 empty, 4 full, 5 all full at
 * 100 */
void Friendship_ShowMarks(s32 mark1, s32 mark2, s32 mark3, u16 friendship, s32 sub)
{
    SetSpriteAnim setAnim;

    if (friendship == 0) {
        setAnim = sSetSpriteAnim[sub];
        setAnim(mark1, 0, ANIM_FOREVER);
        setAnim(mark2, 0, ANIM_FOREVER);
        setAnim(mark3, 0, ANIM_FOREVER);
        return;
    }
    if (friendship >= 100) {
        setAnim = sSetSpriteAnim[sub];
        setAnim(mark1, 5, ANIM_FOREVER);
        setAnim(mark2, 5, ANIM_FOREVER);
        setAnim(mark3, 5, ANIM_FOREVER);
        return;
    }
    if (friendship == 99) {
        setAnim = sSetSpriteAnim[sub];
        setAnim(mark1, 4, ANIM_FOREVER);
        setAnim(mark2, 4, ANIM_FOREVER);
        setAnim(mark3, 4, ANIM_FOREVER);
        return;
    }
    if (friendship == 1) {
        setAnim = sSetSpriteAnim[sub];
        setAnim(mark1, 1, ANIM_FOREVER);
        setAnim(mark2, 0, ANIM_FOREVER);
        setAnim(mark3, 0, ANIM_FOREVER);
        return;
    }
    if (friendship <= 33) {
        setAnim = sSetSpriteAnim[sub];
        setAnim(mark1, friendship / 9 + 1, ANIM_FOREVER);
        setAnim(mark2, 0, ANIM_FOREVER);
        setAnim(mark3, 0, ANIM_FOREVER);
        return;
    }
    if (friendship <= 66) {
        setAnim = sSetSpriteAnim[sub];
        setAnim(mark1, 4, ANIM_FOREVER);
        setAnim(mark2, (friendship - 33) / 9 + 1, ANIM_FOREVER);
        setAnim(mark3, 0, ANIM_FOREVER);
        return;
    }
    if (friendship > 99) {
        return;
    }
    setAnim = sSetSpriteAnim[sub];
    setAnim(mark1, 4, ANIM_FOREVER);
    setAnim(mark2, 4, ANIM_FOREVER);
    setAnim(mark3, (friendship - 66) / 9 + 1, ANIM_FOREVER);
}

/* 0x020672A4 empties the help box of 20 by 4 tiles at 9, 2 and writes a help text into it; textRecord = Text of the
 * caller */
void Help_Show(s32 textId, void *textRecord, s32 bg, s32 tile, u16 font, u16 flags)
{
    Text *text = textRecord;
    ScreenCopy copy;
    u16 *letters;

    if (text->width != 0 && text->height != 0) {
        Text_Free(text);
        memset(text, 0, sizeof(Text));
    }
    copy.bg = bg;
    copy.firstTile = 0;
    copy.palette = 0;
    copy.x = 9;
    copy.y = 2;
    copy.srcX = 0;
    copy.srcY = 0;
    copy.width = 20;
    copy.height = 4;
    copy.src = NULL;
    copy.srcWidth = 32;
    copy.srcHeight = 32;
    if (flags & DRAW_SUB) {
        Background_CopyScreenSub(&copy);
    } else {
        Background_CopyScreenMain(&copy);
    }
    Text_StartWhite();
    letters = Help_GetText(textId);
    text->bg = bg;
    text->tile = tile + 1;
    text->font = font;
    text->width = 20;
    text->height = 4;
    text->buffer = Video_AllocForFrame(20 * 4 * TILE_BYTES_16);
    text->map = Video_AllocForFrame(20 * 4 * sizeof(u16));
    text->flags = flags;
    Text_Init(text);
    Text_Draw(text, letters, 0, TEXT_NO_LIMIT);
    Text_ShowOnBackground(9, 2, text);
    Text_EndWhite();
}

/* 0x020673DC the same for the small help box, 12 by 4 tiles at 18, 15 */
void Help_ShowSmall(u16 textId, void *textRecord, s32 bg, s32 tile, u16 font, u16 flags)
{
    Text *text = textRecord;
    ScreenCopy copy;
    u16 *letters;

    if (text->width != 0 && text->height != 0) {
        Text_Free(text);
        memset(text, 0, sizeof(Text));
    }
    copy.bg = bg;
    copy.firstTile = 0;
    copy.palette = 0;
    copy.x = 18;
    copy.y = 15;
    copy.srcX = 0;
    copy.srcY = 0;
    copy.width = 12;
    copy.height = 4;
    copy.src = NULL;
    copy.srcWidth = 32;
    copy.srcHeight = 32;
    if (flags & DRAW_SUB) {
        Background_CopyScreenSub(&copy);
    } else {
        Background_CopyScreenMain(&copy);
    }
    Text_StartWhite();
    letters = Help_GetText(textId);
    text->bg = bg;
    text->tile = tile + 1;
    text->font = font;
    text->width = 12;
    text->height = 4;
    text->buffer = Video_AllocForFrame(12 * 4 * TILE_BYTES_16);
    text->map = Video_AllocForFrame(12 * 4 * sizeof(u16));
    text->flags = flags;
    Text_Init(text);
    Text_Draw(text, letters, 0, TEXT_NO_LIMIT);
    Text_ShowOnBackground(18, 15, text);
    Text_EndWhite();
}

/* 0x02067514 empties the small help box */
void Help_ClearSmall(u8 bg, u32 flags)
{
    ScreenCopy copy;

    copy.bg = bg;
    copy.firstTile = 0;
    copy.palette = 0;
    copy.x = 18;
    copy.y = 15;
    copy.srcX = 0;
    copy.srcY = 0;
    copy.width = 12;
    copy.height = 4;
    copy.src = NULL;
    copy.srcWidth = 32;
    copy.srcHeight = 32;
    if (flags & DRAW_SUB) {
        Background_CopyScreenSub(&copy);
    } else {
        Background_CopyScreenMain(&copy);
    }
}

/* 0x02067588 Starts the two buttons at the lower left edge, each with its keys (0 = no such button). The one that is chosen
 * writes its value into *result, mostly the next state of the caller, and ends the task. */
void MenuButtons_Start(void *result, s32 value0, s16 keys0, s16 value1, u16 keys1)
{
    s16 *resultState = result;
    ButtonTask *task;

    if (gMenuPanels.buttonTask != NO_TASK) {
        Cursor_End(gMenuPanels.buttonTask);
        gMenuPanels.buttonTask = NO_TASK;
    }
    gMenuPanels.buttonTask = Cursor_Create(0x38, 0, MenuButtons_Check);
    if (keys0 != 0) {
        Cursor_AddRect(0, 168, 56, 16, 8, gMenuPanels.buttonTask);
    }
    if (keys1 != 0) {
        Cursor_AddRect(56, 168, 56, 16, 8, gMenuPanels.buttonTask);
    }
    task = Task_GetById(gMenuPanels.buttonTask);
    task->result = resultState;
    task->value0 = value0;
    task->keys0 = keys0;
    task->value1 = value1;
    task->keys1 = keys1;
}

/* 0x02067670 the same with one button, which is a little higher */
void MenuButtons_StartOne(void *result, s32 value, s16 keys)
{
    s16 *resultState = result;
    ButtonTask *task;

    if (gMenuPanels.buttonTask != NO_TASK) {
        Cursor_End(gMenuPanels.buttonTask);
        gMenuPanels.buttonTask = NO_TASK;
    }
    gMenuPanels.buttonTask = Cursor_Create(0x38, 0, MenuButtons_Check);
    if (keys != 0) {
        Cursor_AddRect(4, 160, 32, 24, 8, gMenuPanels.buttonTask);
    }
    task = Task_GetById(gMenuPanels.buttonTask);
    task->result = resultState;
    task->value0 = value;
    task->keys0 = keys;
    task->value1 = 0;
    task->keys1 = 0;
}

/* 0x02067720 function of the button task, every frame: was one of the buttons chosen by key or by touch? */
void MenuButtons_Check(s32 touchedArea, s32 unused, ButtonTask *task)
{
    u16 keys = task->keys0;

    if ((keys & Keys_Pressed()) != 0 || (Touch_IsTapped() != 0 && touchedArea == 0)) {
        *task->result = task->value0;
        if (gMenuPanels.buttonTask == NO_TASK) {
            return;
        }
        Cursor_End(gMenuPanels.buttonTask);
        gMenuPanels.buttonTask = NO_TASK;
        return;
    }
    keys = task->keys1;
    if ((keys & Keys_Pressed()) != 0 || (Touch_IsTapped() != 0 && touchedArea == 1)) {
        *task->result = task->value1;
        if (gMenuPanels.buttonTask == NO_TASK) {
            return;
        }
        Cursor_End(gMenuPanels.buttonTask);
        gMenuPanels.buttonTask = NO_TASK;
    }
}

/* 0x020677E0 ends the buttons without a choice */
void MenuButtons_End(void)
{
    if (gMenuPanels.buttonTask == NO_TASK) {
        return;
    }
    Cursor_End(gMenuPanels.buttonTask);
    gMenuPanels.buttonTask = NO_TASK;
}

/* The task of the panels. */

/* 0x02067810 once at the start of the game */
void MenuPanels_Init(void)
{
    gMenuPanels.task = 0;
    gMenuPanels.users = 0;
}

/* 0x02067828 Counts one user more. The first one clears all panels and starts the task that updates them. */
void MenuPanels_Start(void)
{
    s32 i;
    WindowSlide *slide;
    WindowShrink *shrink;

    gMenuPanels.users = gMenuPanels.users + 1;
    if (gMenuPanels.task != 0) {
        return;
    }

    memset(gWindowSlides, -1, sizeof(gWindowSlides));
    slide = gWindowSlides;
    for (i = 0; i < 8; i++, slide++) {
        slide->active = 0;
    }

    memset(gWindowShrinks, -1, sizeof(gWindowShrinks));
    shrink = gWindowShrinks;
    for (i = 0; i < 8; i++, shrink++) {
        shrink->flags = 0;
    }

    __clear(gProfilePanels, sizeof(gProfilePanels));
    __clear(gStatusPanels, sizeof(gStatusPanels));
    __clear(gStatBonusPanels, sizeof(gStatBonusPanels));
    __clear(gMovePanels, sizeof(gMovePanels));
    __clear(gMoveListPanels, sizeof(gMoveListPanels));
    __clear(gTraitPanels, sizeof(gTraitPanels));
    __clear(gTraitListPanels, sizeof(gTraitListPanels));
    __clear(gEquipPanels, sizeof(gEquipPanels));
    __clear(gWornEquipPanels, sizeof(gWornEquipPanels));
    __clear(gItemPanels, sizeof(gItemPanels));
    __clear(gItemListPanels, sizeof(gItemListPanels));
    __clear(gKeyItemPanels, sizeof(gKeyItemPanels));
    __clear(gKeyItemListPanels, sizeof(gKeyItemListPanels));
    __clear(gHpMpPanels, sizeof(gHpMpPanels[0])); /* the original clears only the first of the three */
    __clear(&gItemCountPanel, sizeof(gItemCountPanel));
    __clear(&gPartyBoard, sizeof(gPartyBoard));
    gPartyBoard.reserveFrame = NO_SPRITE;

    for (i = 0; i < 5; i++) {
        gPartyBoard.slotFrames[i] = NO_SPRITE;
    }

    for (i = 0; i < 8; i++) {
        gPartyBoard.members[i] = NONE;
    }

    gMenuPanels.graphicMain = -1;
    gMenuPanels.graphicSub = -1;
    gMenuPanels.buttonTask = NO_TASK;

    gMenuPanels.task = Task_Create(MenuPanels_Task, PANELS_PRIORITY);
    gMenuPanels.task->onEnd = 0;
}

/* 0x02067C30 counts one user less, the last one ends the task */
void MenuPanels_Stop(void)
{
    gMenuPanels.users--;
    if (gMenuPanels.users > 0) {
        return;
    }
    Task_EndByPriority(PANELS_PRIORITY);
    gMenuPanels.task = 0;
    gMenuPanels.users = 0;
}

/* 0x02067C74 every frame: updates all panels, then the windows, so that the sprites follow a sliding window one frame
 * later */
void MenuPanels_Task(void)
{
    ProfilePanel_UpdateAll();
    StatusPanel_UpdateAll();
    StatBonusPanel_UpdateAll();
    MovePanel_UpdateAll();
    MoveListPanel_UpdateAll();
    TraitPanel_UpdateAll();
    TraitListPanel_UpdateAll();
    EquipPanel_UpdateAll();
    WornEquipPanel_UpdateAll();
    ItemPanel_UpdateAll();
    ItemListPanel_UpdateAll();
    KeyItemPanel_UpdateAll();
    KeyItemListPanel_UpdateAll();
    HpMpPanel_UpdateAll();
    ItemCountPanel_Update();
    WindowSlide_UpdateAll();
    WindowShrink_UpdateAll();
}

/* Windows that slide. */

/* 0x02067CC0 Lets a window slide to a place (WindowSlideSetup). Does nothing when all eight entries are taken. */
void WindowSlide_Start(void *setup)
{
    WindowSlideSetup *source = setup;
    s32 i;
    WindowSlide *slide;
    Window *window;

    for (i = 0, slide = gWindowSlides; i < 8; i++, slide++) {
        if (slide->active == 0) {
            break;
        }
    }
    if (i == 8) {
        return;
    }
    slide = &gWindowSlides[i];
    window = Window_Get(source->window);
    slide->active = 1;
    slide->window = source->window;
    slide->goalX = source->goalX;
    slide->goalY = source->goalY;
    slide->speed = source->speed;
    slide->stepX = slide->goalX - window->x;
    if (slide->stepX < 0) {
        slide->stepX = -slide->speed;
    } else if (slide->stepX > 0) {
        slide->stepX = slide->speed;
    } else {
        slide->stepX = 0;
    }
    slide->stepY = slide->goalY - window->y;
    if (slide->stepY < 0) {
        slide->stepY = -slide->speed;
    } else if (slide->stepY > 0) {
        slide->stepY = slide->speed;
    } else {
        slide->stepY = 0;
    }
}

/* 0x02067DB4 1 = nothing moves this window (any more) */
s32 WindowSlide_IsDone(u8 window)
{
    s32 i;
    WindowSlide *slide;

    for (i = 0, slide = gWindowSlides; i < 8; i++, slide++) {
        if ((slide->active & 1) && slide->window == window) {
            return 0;
        }
    }
    return 1;
}

/* 0x02067DF4 frees the entry of this window, which stays where it is */
void WindowSlide_End(u8 window)
{
    s32 i;
    WindowSlide *slide;

    for (i = 0, slide = gWindowSlides; i < 8; i++, slide++) {
        if ((slide->active & 1) && slide->window == window) {
            memset(slide, -1, sizeof(WindowSlide));
            slide->active = 0;
        }
    }
}

/* 0x02067E54 moves the window one step, not further than the goal; 1 = it is there, or there is no such window */
u8 WindowSlide_Step(u8 windowId, s16 goalX, s16 goalY, s16 stepX, s16 stepY)
{
    Window *window;
    s16 x;
    s16 y;
    u8 reached;             /* bit 0: x, bit 1: y */

    reached = 0;
    window = Window_Get(windowId);
    if (window == NULL) {
        return 1;
    }
    x = window->x;
    y = window->y;
    x += stepX;
    if (stepX < 0) {
        if (x <= goalX) {
            reached |= 1;
            x = goalX;
        }
    } else if (stepX > 0) {
        if (x >= goalX) {
            reached |= 1;
            x = goalX;
        }
    } else {
        reached |= 1;
    }
    y += stepY;
    if (stepY < 0) {
        if (y <= goalY) {
            reached |= 2;
            y = goalY;
        }
    } else if (stepY > 0) {
        if (y >= goalY) {
            reached |= 2;
            y = goalY;
        }
    } else {
        reached |= 2;
    }
    Window_MoveTo(windowId, x, y);
    return reached == 3;
}

/* 0x02067F4C every frame */
void WindowSlide_UpdateAll(void)
{
    s32 i;
    WindowSlide *slide;

    for (i = 0, slide = gWindowSlides; i < 8; i++, slide++) {
        if (slide->active & 1) {
            if (WindowSlide_Step(slide->window, slide->goalX, slide->goalY, slide->stepX, slide->stepY) == 1) {
                WindowSlide_End(slide->window);
            }
        }
    }
}

/* Windows that shrink. */

/* 0x02067FA8 Lets the frame of a window shrink until nothing is left (WindowShrinkSetup). Does nothing when all eight
 * entries are taken. */
void WindowShrink_Start(void *setup)
{
    WindowShrinkSetup *source = setup;
    s32 i;
    WindowShrink *shrink;

    for (i = 0; i < 8; i++) {
        if (gWindowShrinks[i].flags == 0) {
            break;
        }
    }
    if (i == 8) {
        return;
    }
    gWindowShrinks[i].step = 0;
    shrink = &gWindowShrinks[i];
    shrink->flags = SHRINK_ACTIVE;
    shrink->flags |= source->flags;
    shrink->window = source->window;
    shrink->width = 100;
    shrink->height = 100;
    shrink->speed = -15;
}

/* 0x02068024 1 = nothing works on this window (any more) */
s32 WindowShrink_IsDone(u8 window)
{
    s32 i;
    WindowShrink *shrink;

    for (i = 0, shrink = gWindowShrinks; i < 8; i++, shrink++) {
        if ((shrink->flags & SHRINK_ACTIVE) && shrink->window == window) {
            return 0;
        }
    }
    return 1;
}

/* 0x02068064 One step: takes the whole frame from the graphic again and squeezes it, first the height down to 10 percent,
 * then the width down to 0. 1 = the end. */
s32 WindowShrink_Step(WindowShrink *shrink)
{
    Window *window;
    Graphic *graphic;
    s16 size;               /* of the screen file: bit 0 = wider, bit 1 = higher than 256 pixels */

    window = Window_Get(shrink->window);
    graphic = Graphic_Get(window->graphic);
    if (graphic->screen == 0) {
        return 1;
    }
    size = 0;
    if (graphic->screen->width > 256) {
        size += 1;
    }
    if (graphic->screen->height > 256) {
        size += 2;
    }
    ScreenData_CopyPart(window->graphicX, window->graphicY, window->width, window->height, graphic->screen->width >> 3,
                        graphic->screen->data, window->frame, size, graphic->tile | (graphic->palette << 12));
    switch (shrink->step) {
    case 0:
        if (shrink->flags & SHRINK_CLEAR_TEXT) {
            Window_FillText(shrink->window, 0, 0, window->width, window->height, 0);
        }
        shrink->step++;
        /* and on with the first step */
    case 1:
        shrink->height += shrink->speed;
        if (shrink->height <= 10) {
            shrink->height = 10;
            shrink->step++;
        }
        WindowShrink_ScaleHeight(window->frame, 0, shrink->height, window->width, window->height);
        Window_Redraw(shrink->window);
        break;
    case 2:
        shrink->width += shrink->speed;
        if (shrink->width <= 0) {
            shrink->width = 0;
            shrink->step++;
        }
        WindowShrink_ScaleHeight(window->frame, 0, shrink->height, window->width, window->height);
        WindowShrink_ScaleWidth(window->frame, 0, shrink->width, window->width, window->height);
        Window_Redraw(shrink->window);
        break;
    case 3:
        if (shrink->flags & SHRINK_CLOSE_WINDOW) {
            shrink->flags &= ~SHRINK_CLOSE_WINDOW;
            if (shrink->window != NO_WINDOW) {
                Window_Close(shrink->window);
                shrink->window = NO_WINDOW;
            }
        }
        memset(shrink, -1, sizeof(WindowShrink));
        shrink->flags = 0;
        return 1;
    }
    return 0;
}

/* 0x0206828C every frame */
void WindowShrink_UpdateAll(void)
{
    s32 i;
    WindowShrink *shrink;

    for (i = 0, shrink = gWindowShrinks; i < 8; i++, shrink++) {
        if (shrink->flags & SHRINK_ACTIVE) {
            WindowShrink_Step(shrink);
        }
    }
}

/* 0x020682C4 Makes a tile map narrower: pushes its left and right edge to the middle, so that the given percent of the width
 * stay, and fills the rest. */
void WindowShrink_ScaleWidth(u16 *map, u16 fill, s16 percent, s16 width, s16 height)
{
    u16 leftMiddle;         /* the columns beside the middle */
    u16 half;
    u16 rightMiddle;
    long kept;              /* columns of each half that stay */
    s32 i;
    s32 row;

    if (width % 2 != 0) {
        leftMiddle = rightMiddle = half = width / 2;
    } else {
        leftMiddle = width / 2 - 1;
        half = width / 2;
        rightMiddle = leftMiddle + 1;
    }
    if (percent > 100) {
        percent = 100;
    }
    if (percent < 0) {
        percent = 0;
    }
    kept = (percent * width / 100) / 2;
    for (i = 0; i < kept; i++) {
        for (row = 0; row < height; row++) {
            map[leftMiddle + row * width - i] = map[leftMiddle + row * width - i - (width / 2 - kept)];
            map[rightMiddle + row * width + i] = map[rightMiddle + row * width + i + (width / 2 - kept)];
        }
    }
    for (i = kept; i < half; i++) {
        for (row = 0; row < height; row++) {
            map[leftMiddle + row * width - i] = fill;
            map[rightMiddle + row * width + i] = fill;
        }
    }
    if (half - kept > 0) {
        for (row = 0; row < height; row++) {
            map[row * width] = fill;
            map[(row + 1) * width - 1] = fill;
        }
    }
}

/* 0x020684B8 the same with the height; at least two rows stay */
void WindowShrink_ScaleHeight(u16 *map, u16 fill, s32 percent, s32 width, s16 height)
{
    u16 lowerMiddle;
    s32 kept;
    u16 half;
    s32 upperMiddle;
    s32 i;
    s32 column;

    if (height % 2 != 0) {
        half = height / 2;
        lowerMiddle = half;
        upperMiddle = half;
    } else {
        upperMiddle = (u16)(height / 2 - 1);
        half = height / 2;
        lowerMiddle = upperMiddle + 1;
    }
    if (percent > 100) {
        percent = 100;
    }
    if (percent < 0) {
        percent = 0;
    }
    kept = percent * height / 100 / 2;
    if (kept <= 0) {
        kept = 1;
    }
    for (i = 0; i < kept; i++) {
        for (column = 0; column < width; column++) {
            map[column + width * (upperMiddle - i)] = map[column + width * (upperMiddle - i - (height / 2 - kept))];
            map[column + width * (lowerMiddle + i)] = map[column + width * (lowerMiddle + i + (height / 2 - kept))];
        }
    }
    for (i = kept; i < half; i++) {
        for (column = 0; column < width; column++) {
            map[column + width * (upperMiddle - i)] = fill;
            map[column + width * (lowerMiddle + i)] = fill;
        }
    }
    if (half - kept > 0) {
        for (column = 0; column < width; column++) {
            map[column] = fill;
            map[column + (height - 1) * width] = fill;
        }
    }
}

/* The windows of the panels. */

/* 0x020686C8 loads the graphic that all windows of the panels are cut from, as number `graphic` of Graphic_Get */
void PanelGraphic_LoadMain(s8 graphic, s8 palette)
{
    char *const *files = Background_GetFiles(0x62);

    if (gMenuPanels.graphicMain != -1) {
        PanelGraphic_ReleaseMain();
    }
    gMenuPanels.graphicMain = graphic;
    WindowGraphic_LoadFilesMain(files, graphic, NEW_TILES, palette);
}

/* 0x0206871C the same for the sub screen */
void PanelGraphic_LoadSub(s8 graphic, s8 palette)
{
    char *const *files = Background_GetFiles(0x62);

    if (gMenuPanels.graphicSub != -1) {
        PanelGraphic_ReleaseSub();
    }
    gMenuPanels.graphicSub = graphic;
    WindowGraphic_LoadFilesSub(files, graphic, NEW_TILES, palette);
}

/* 0x02068770 */
void PanelGraphic_ReleaseMain(void)
{
    if (gMenuPanels.graphicMain == -1) {
        return;
    }
    WindowGraphic_Release(gMenuPanels.graphicMain);
    gMenuPanels.graphicMain = -1;
}

/* 0x020687A0 */
void PanelGraphic_ReleaseSub(void)
{
    if (gMenuPanels.graphicSub == -1) {
        return;
    }
    WindowGraphic_Release(gMenuPanels.graphicSub);
    gMenuPanels.graphicSub = -1;
}

/* 0x020687D0 opens one of the windows of sPanelWindowAreas; flags = WINDOW_. NO_WINDOW when the graphic is not loaded */
s32 PanelWindow_Open(s32 kind, s32 flags, s32 x, s32 y)
{
    WindowDesc desc;
    s32 sub = flags & WINDOW_SUB;

    if (sub != 0) {
        if (gMenuPanels.graphicSub == -1) {
            return NO_WINDOW;
        }
    } else if (gMenuPanels.graphicMain == -1) {
        return NO_WINDOW;
    }
    desc.flags = flags;
    desc.x = x;
    desc.y = y;
    desc.graphic = sub ? gMenuPanels.graphicSub : gMenuPanels.graphicMain;
    desc.graphicX = sPanelWindowAreas[kind * 4];
    desc.graphicY = sPanelWindowAreas[kind * 4 + 1];
    desc.width = sPanelWindowAreas[kind * 4 + 2];
    desc.height = sPanelWindowAreas[kind * 4 + 3];
    desc.textFill = 0;
    desc.frameFill = 0;
    desc.textTiles = NO_TILES;
    desc.frameTiles = NO_TILES;
    desc.objTiles = NO_TILES;
    desc.callback = 0;
    return Window_Open(&desc);
}

/* Profile panel. */

/* 0x020688C0 personality, growth, number of traits, friendship and the best and worst element of a Digimon */
void ProfilePanel_Open(s16 index, void *setup)
{
    ProfilePanelSetup *source = setup;
    ProfilePanel *panel = &gProfilePanels[index];
    Window *window;
    s32 i;

    if (panel->state & PANEL_IN_USE) {
        return;
    }
    panel->window = source->window;
    panel->state = PANEL_IN_USE | PANEL_REDRAW;
    panel->x = source->x;
    panel->y = source->y;
    panel->digimon = source->digimon;
    panel->labelPalette = source->labelPalette;
    panel->bestPalette = source->elementPalette;
    panel->worstPalette = source->elementPalette;
    panel->friendshipPalette = source->friendshipPalette;
    panel->unreadPalette = source->unreadPalette;
    for (i = 0; i < 5; i++) {
        panel->textColors[i] = source->textColors[i];
    }
    panel->priority = source->priority;
    panel->bg = source->bg;
    panel->tile = source->tile;
    panel->font = source->font;
    panel->flags = source->flags | DRAW_RIGHT;
    panel->tileCount = 88;
    memset(&panel->texts[0], 0, sizeof(Text));
    memset(&panel->texts[1], 0, sizeof(Text));
    memset(&panel->texts[2], 0, sizeof(Text));
    memset(&panel->texts[3], 0, sizeof(Text));
    memset(&panel->texts[4], 0, sizeof(Text));

    window = Window_Get(panel->window);
    if (panel->flags & DRAW_SUB) {
        panel->sprites[0] = Sprite_CreateSub(IMAGE_VALUE_LABELS, (s16)((window->x + panel->x) * 8),
                                             (s16)((window->y + panel->y) * 8), source->labelPalette, 0);
        Sprite_SetAnimSub(panel->sprites[0], 1, ANIM_FOREVER);
        Sprite_SetPrioritySub(panel->sprites[0], panel->priority);
        panel->sprites[1] = Sprite_CreateSub(IMAGE_HP_LABELS, OFF_SCREEN, OFF_SCREEN, source->elementPalette, 0);
        panel->friendshipMarks[0] = Sprite_CreateSub(IMAGE_FRIENDSHIP, (window->x + (panel->x + 6)) * 8 + 2,
                                                     (window->y + (panel->y + 10)) * 8, source->friendshipPalette, 0);
        panel->friendshipMarks[1] = Sprite_CreateSub(IMAGE_FRIENDSHIP, (window->x + (panel->x + 6)) * 8 + 16,
                                                     (window->y + (panel->y + 10)) * 8, source->friendshipPalette, 0);
        panel->friendshipMarks[2] = Sprite_CreateSub(IMAGE_FRIENDSHIP, (window->x + (panel->x + 6)) * 8 + 30,
                                                     (window->y + (panel->y + 10)) * 8, source->friendshipPalette, 0);
        Sprite_SetPrioritySub(panel->friendshipMarks[0], panel->priority);
        Sprite_SetPrioritySub(panel->friendshipMarks[1], panel->priority);
        Sprite_SetPrioritySub(panel->friendshipMarks[2], panel->priority);
    } else {
        panel->sprites[0] = Sprite_CreateMain(IMAGE_VALUE_LABELS, (window->x + panel->x) * 8,
                                              (window->y + panel->y) * 8, source->labelPalette, 0);
        Sprite_SetAnimMain(panel->sprites[0], 1, ANIM_FOREVER);
        Sprite_SetPriorityMain(panel->sprites[0], panel->priority);
        panel->sprites[1] = Sprite_CreateMain(IMAGE_HP_LABELS, OFF_SCREEN, OFF_SCREEN, source->elementPalette, 0);
        panel->friendshipMarks[0] = Sprite_CreateMain(IMAGE_FRIENDSHIP, (window->x + (panel->x + 6)) * 8 + 2,
                                                      (window->y + (panel->y + 10)) * 8, source->friendshipPalette, 0);
        panel->friendshipMarks[1] = Sprite_CreateMain(IMAGE_FRIENDSHIP, (window->x + (panel->x + 6)) * 8 + 16,
                                                      (window->y + (panel->y + 10)) * 8, source->friendshipPalette, 0);
        panel->friendshipMarks[2] = Sprite_CreateMain(IMAGE_FRIENDSHIP, (window->x + (panel->x + 6)) * 8 + 30,
                                                      (window->y + (panel->y + 10)) * 8, source->friendshipPalette, 0);
        Sprite_SetPriorityMain(panel->friendshipMarks[0], panel->priority);
        Sprite_SetPriorityMain(panel->friendshipMarks[1], panel->priority);
        Sprite_SetPriorityMain(panel->friendshipMarks[2], panel->priority);
    }
    ProfilePanel_FindElements(panel);
}

/* 0x02068CD8 tiles that a caller has to keep free for the panel */
s32 ProfilePanel_GetTileCount(void)
{
    return 88;
}

/* 0x02068CE0 */
void ProfilePanel_Close(s16 index)
{
    ProfilePanel *panel = &gProfilePanels[index];

    if ((panel->state & PANEL_IN_USE) == 0) {
        return;
    }
    if (panel->texts[0].width != 0 && panel->texts[0].height != 0) {
        Text_Free(&panel->texts[0]);
        memset(&panel->texts[0], 0, sizeof(Text));
    }
    if (panel->texts[1].width != 0 && panel->texts[1].height != 0) {
        Text_Free(&panel->texts[1]);
        memset(&panel->texts[1], 0, sizeof(Text));
    }
    if (panel->texts[2].width != 0 && panel->texts[2].height != 0) {
        Text_Free(&panel->texts[2]);
        memset(&panel->texts[2], 0, sizeof(Text));
    }
    if (panel->texts[3].width != 0 && panel->texts[3].height != 0) {
        Text_Free(&panel->texts[3]);
        memset(&panel->texts[3], 0, sizeof(Text));
    }
    if (panel->texts[4].width != 0 && panel->texts[4].height != 0) {
        Text_Free(&panel->texts[4]);
        memset(&panel->texts[4], 0, sizeof(Text));
    }
    memset(panel, 0, sizeof(ProfilePanel));
}

/* 0x02068E00 the icons of the elements belong to the window, they only go off the screen */
void ProfilePanel_DeleteSprites(s16 index)
{
    ProfilePanel *panel = &gProfilePanels[index];
    s32 i;

    if ((panel->state & PANEL_IN_USE) == 0) {
        return;
    }
    if ((panel->flags & DRAW_SUB) != 0) {
        for (i = 0; i < 2; i++) {
            Sprite_DeleteSub(panel->sprites[i]);
        }
        for (i = 0; i < 3; i++) {
            Sprite_DeleteSub(panel->friendshipMarks[i]);
        }
    } else {
        for (i = 0; i < 2; i++) {
            Sprite_DeleteMain(panel->sprites[i]);
        }
        for (i = 0; i < 3; i++) {
            Sprite_DeleteMain(panel->friendshipMarks[i]);
        }
    }
    Window_SetSpritePosition(panel->window, 1, OFF_SCREEN, OFF_SCREEN);
    Window_SetSpritePosition(panel->window, 2, OFF_SCREEN, OFF_SCREEN);
}

/* 0x02068ECC */
void ProfilePanel_SetDigimon(s16 index, DigimonData *digimon)
{
    ProfilePanel *panel = &gProfilePanels[index];

    if ((panel->state & PANEL_IN_USE) == 0) {
        return;
    }
    panel->state |= PANEL_REDRAW;
    panel->digimon = digimon;
    ProfilePanel_FindElements(panel);
}

/* 0x02068F00 colours for Text_StartColor; the last two are not used. Counts when the texts are written again. */
void ProfilePanel_SetTextColors(s16 index, u16 personality, u16 growth, u16 traits, u16 unused1, u16 unused2)
{
    ProfilePanel *panel = &gProfilePanels[index];

    if ((panel->state & PANEL_IN_USE) == 0) {
        return;
    }
    panel->textColors[0] = personality;
    panel->textColors[1] = growth;
    panel->textColors[2] = traits;
    panel->textColors[3] = unused1;
    panel->textColors[4] = unused2;
}

/* 0x02068F40 every frame */
void ProfilePanel_UpdateAll(void)
{
    Sprite *sprite;
    s16 traitCount;
    long i;
    long element;
    u16 *letters;
    long index;
    Window *window;
    ProfilePanel *panel;
    Text *text;

    panel = gProfilePanels;
    for (index = 0; index < 2; index++, panel++) {
        if (!(panel->state & PANEL_IN_USE)) {
            continue;
        }

        if (panel->digimon == 0) {
            if (panel->flags & DRAW_SUB) {
                Sprite_AddFlagsSub(panel->sprites[0], SPRITE_HIDDEN);
                Sprite_AddFlagsSub(panel->sprites[1], SPRITE_HIDDEN);
                Sprite_AddFlagsSub(panel->friendshipMarks[0], SPRITE_HIDDEN);
                Sprite_AddFlagsSub(panel->friendshipMarks[1], SPRITE_HIDDEN);
                Sprite_AddFlagsSub(panel->friendshipMarks[2], SPRITE_HIDDEN);
            } else {
                Sprite_AddFlagsMain(panel->sprites[0], SPRITE_HIDDEN);
                Sprite_AddFlagsMain(panel->sprites[1], SPRITE_HIDDEN);
                Sprite_AddFlagsMain(panel->sprites[2], SPRITE_HIDDEN); /* one too far, as in the ROM (+0x14) */
                Sprite_AddFlagsMain(panel->friendshipMarks[0], SPRITE_HIDDEN);
                Sprite_AddFlagsMain(panel->friendshipMarks[1], SPRITE_HIDDEN);
                Sprite_AddFlagsMain(panel->friendshipMarks[2], SPRITE_HIDDEN);
            }
        } else {
            if (panel->flags & DRAW_SUB) {
                Sprite_ClearFlagsSub(panel->sprites[0], SPRITE_HIDDEN);
                Sprite_ClearFlagsSub(panel->sprites[1], SPRITE_HIDDEN);
                Sprite_ClearFlagsSub(panel->friendshipMarks[0], SPRITE_HIDDEN);
                Sprite_ClearFlagsSub(panel->friendshipMarks[1], SPRITE_HIDDEN);
                Sprite_ClearFlagsSub(panel->friendshipMarks[2], SPRITE_HIDDEN);
            } else {
                Sprite_ClearFlagsMain(panel->sprites[0], SPRITE_HIDDEN);
                Sprite_ClearFlagsMain(panel->sprites[1], SPRITE_HIDDEN);
                Sprite_ClearFlagsMain(panel->friendshipMarks[0], SPRITE_HIDDEN);
                Sprite_ClearFlagsMain(panel->friendshipMarks[1], SPRITE_HIDDEN);
                Sprite_ClearFlagsMain(panel->friendshipMarks[2], SPRITE_HIDDEN);
            }
        }

        /* sprites; without a window `window` stays unset, but the elements below need it: the panel only works with one */
        if (panel->window == NO_WINDOW) {
            if (panel->flags & DRAW_SUB) {
                sprite = Sprite_GetSub(panel->sprites[0]);
                if (sprite != 0) {
                    sprite->x = panel->x * 8;
                    sprite->y = panel->y * 8;
                }
                Friendship_SetMarkPositions((panel->x + 6) * 8 + 2, (panel->y + 10) * 8, panel->friendshipMarks[0],
                                            panel->friendshipMarks[1], panel->friendshipMarks[2], 1);
            } else {
                sprite = Sprite_GetMain(panel->sprites[0]);
                if (sprite != 0) {
                    sprite->x = panel->x * 8;
                    sprite->y = panel->y * 8;
                }
                Friendship_SetMarkPositions((panel->x + 6) * 8 + 2, (panel->y + 10) * 8, panel->friendshipMarks[0],
                                            panel->friendshipMarks[1], panel->friendshipMarks[2], 0);
            }
        } else {
            window = Window_Get(panel->window);
            Window_SetSpritePosition(panel->window, 1, (panel->x + window->x) * 8 + 96, (panel->y + window->y) * 8 + 64);
            Window_SetSpritePosition(panel->window, 2, (panel->x + window->x) * 8 + 96, (panel->y + window->y) * 8 + 80);
            if (panel->flags & DRAW_SUB) {
                sprite = Sprite_GetSub(panel->sprites[0]);
                if (sprite != 0) {
                    sprite->x = (window->x + panel->x) * 8;
                    sprite->y = (window->y + panel->y) * 8;
                }
                Friendship_SetMarkPositions((window->x + (panel->x + 6)) * 8,
                                            (window->y + (panel->y + 10)) * 8,
                                            panel->friendshipMarks[0], panel->friendshipMarks[1],
                                            panel->friendshipMarks[2], 1);
            } else {
                sprite = Sprite_GetMain(panel->sprites[0]);
                if (sprite != 0) {
                    sprite->x = (window->x + panel->x) * 8;
                    sprite->y = (window->y + panel->y) * 8;
                }
                Friendship_SetMarkPositions((window->x + (panel->x + 6)) * 8,
                                            (window->y + (panel->y + 10)) * 8,
                                            panel->friendshipMarks[0], panel->friendshipMarks[1],
                                            panel->friendshipMarks[2], 0);
            }
        }

        if (!(panel->state & PANEL_REDRAW)) {
            continue;
        }
        panel->state &= ~PANEL_REDRAW;

        element = panel->bestElement;
        if (element != -1) {
            Window_AddSprite(gElementIcons[element],
                             (panel->x + window->x) * 8 + 96,
                             (panel->y + window->y) * 8 + 64,
                             panel->bestPalette, 0, 0, 0, 0, panel->window, 1);
        } else {
            Window_SetSpritePosition(panel->window, 1, OFF_SCREEN, OFF_SCREEN);
        }

        element = panel->worstElement;
        if (element != -1) {
            Window_AddSprite(gElementIcons[element],
                             (panel->x + window->x) * 8 + 96,
                             (panel->y + window->y) * 8 + 80,
                             panel->worstPalette, 0, 0, 0, 0, panel->window, 2);
        } else {
            Window_SetSpritePosition(panel->window, 2, OFF_SCREEN, OFF_SCREEN);
        }

        Window_FillText(panel->window, panel->x, panel->y, 14, 10, 0);
        if (panel->digimon == 0) {
            Window_Redraw(panel->window);
            continue;
        }

        if (panel->flags & DRAW_SUB) {
            Friendship_ShowMarks(panel->friendshipMarks[0], panel->friendshipMarks[1], panel->friendshipMarks[2],
                                 panel->digimon->friendship, 1);
        } else {
            Friendship_ShowMarks(panel->friendshipMarks[0], panel->friendshipMarks[1], panel->friendshipMarks[2],
                                 panel->digimon->friendship, 0);
        }

        /* personality */
        Text_StartColor(panel->textColors[0]);
        if (panel->texts[0].width != 0 && panel->texts[0].height != 0) {
            Text_Free(&panel->texts[0]);
            memset(&panel->texts[0], 0, sizeof(Text));
        }
        if (panel->digimon->personality == 0xff) {
            letters = Text_GetSystemText(SYSTEM_TEXT_NO_PERSONALITY);
        } else {
            letters = Personality_GetName(panel->digimon->personality);
        }
        panel->texts[0].bg = panel->bg;
        panel->texts[0].tile = panel->tile + 1;
        panel->texts[0].font = panel->font;
        panel->texts[0].width = 8;
        panel->texts[0].height = 2;
        panel->texts[0].buffer = Video_AllocForFrame(8 * 2 * TILE_BYTES_16);
        panel->texts[0].map = Video_AllocForFrame(8 * 2 * sizeof(u16));
        panel->texts[0].flags = panel->flags;
        Text_Init(&panel->texts[0]);
        Text_Draw(&panel->texts[0], letters, 0, TEXT_NO_LIMIT);
        Text_ShowInWindow(&panel->texts[0], panel->x + 5, panel->y, panel->window);
        Text_EndColor(panel->textColors[0]);

        /* growth */
        Text_StartColor(panel->textColors[1]);
        if (panel->texts[1].width != 0 && panel->texts[1].height != 0) {
            Text_Free(&panel->texts[1]);
            memset(&panel->texts[1], 0, sizeof(Text));
        }
        letters = GrowthType_GetName(panel->digimon->growth);
        text = &panel->texts[1];
        text->bg = panel->bg;
        text->tile = panel->tile + 17;
        text->font = panel->font;
        text->width = 8;
        text->height = 2;
        text->buffer = Video_AllocForFrame(8 * 2 * TILE_BYTES_16);
        text->map = Video_AllocForFrame(8 * 2 * sizeof(u16));
        text->flags = panel->flags;
        Text_Init(text);
        Text_Draw(text, letters, 0, TEXT_NO_LIMIT);
        Text_ShowInWindow(text, panel->x + 5, panel->y + 2, panel->window);
        Text_EndColor(panel->textColors[1]);

        /* number of traits */
        Text_StartColor(panel->textColors[2]);
        if (panel->texts[2].width != 0 && panel->texts[2].height != 0) {
            Text_Free(&panel->texts[2]);
            memset(&panel->texts[2], 0, sizeof(Text));
        }
        for (i = 0, traitCount = 0; i < 4; i++) {
            if (panel->digimon->traits[i] != -1) {
                traitCount++;
            }
        }
        TextInsert_SetNumber(7, traitCount, 1);
        letters = Text_Expand(Text_GetSystemText(SYSTEM_TEXT_TRAIT_COUNT));
        Text_GetLength(letters);
        text = &panel->texts[2];
        text->bg = panel->bg;
        text->tile = panel->tile + 33;
        text->font = panel->font;
        text->width = 8;
        text->height = 2;
        text->buffer = Video_AllocForFrame(8 * 2 * TILE_BYTES_16);
        text->map = Video_AllocForFrame(8 * 2 * sizeof(u16));
        text->flags = panel->flags;
        Text_Init(text);
        Text_Draw(text, letters, 0, TEXT_NO_LIMIT);
        Text_ShowInWindow(text, panel->x + 5, panel->y + 4, panel->window);
        Text_EndColor(panel->textColors[2]);
    }
}

/* Status panel. */

/* 0x02069768 name, level, HP, MP, stats, aptitude, family and stage of a Digimon; digimon = 0 is allowed, then it stays
 * empty */
void StatusPanel_Open(s16 index, void *setup)
{
    StatusPanelSetup *source = setup;
    StatusPanel *panel = &gStatusPanels[index];
    Window *window;
    s32 i;

    if (panel->state & PANEL_IN_USE) {
        return;
    }
    panel->window = source->window;
    panel->state = PANEL_IN_USE | PANEL_REDRAW;
    panel->x = source->x;
    panel->y = source->y;
    panel->nameX = source->nameX;
    panel->nameY = source->nameY;
    panel->digimon = source->digimon;
    panel->labelPalette = source->labelPalette;
    panel->hpLabelPalette = source->hpLabelPalette;
    panel->iconPalette = source->iconPalette;
    panel->gaugePalette = source->gaugePalette;
    panel->priority = source->priority;
    for (i = 0; i < 5; i++) {
        panel->textColors[i] = source->textColors[i];
    }
    panel->bg = source->bg;
    panel->tile = source->tile;
    panel->font = source->font;
    panel->flags = source->flags;
    panel->tileCount = 76;

    memset(&panel->texts[6], 0, sizeof(Text));
    memset(&panel->texts[7], 0, sizeof(Text));
    memset(&panel->texts[8], 0, sizeof(Text));
    memset(&panel->texts[0], 0, sizeof(Text));
    memset(&panel->texts[1], 0, sizeof(Text));
    memset(&panel->texts[2], 0, sizeof(Text));
    memset(&panel->texts[3], 0, sizeof(Text));
    memset(&panel->texts[4], 0, sizeof(Text));
    memset(&panel->texts[5], 0, sizeof(Text));
    panel->showBonuses = source->showBonuses;
    window = Window_Get(panel->window);

    if (panel->flags & DRAW_SUB) {
        panel->sprites[0] = Sprite_CreateSub(IMAGE_VALUE_LABELS, (window->x + panel->x) * 8,
                                             (window->y + panel->y) * 8, source->labelPalette, 0);
        Sprite_SetAnimSub(panel->sprites[0], 0, ANIM_FOREVER);
        Sprite_SetPrioritySub(panel->sprites[0], panel->priority);
        panel->sprites[1] = Sprite_CreateSub(IMAGE_HP_LABELS, (window->x + panel->x) * 8,
                                             (window->y + (panel->y - 5)) * 8, source->hpLabelPalette, 0);
        Sprite_SetPrioritySub(panel->sprites[1], panel->priority + 1);
        panel->sprites[2] = Family_CreateIconSub(panel->digimon ? panel->digimon->family : 0,
                                                 (window->x + (panel->x + 9)) * 8, (window->y + (panel->y - 2)) * 8,
                                                 source->iconPalette, NEW_SPRITE);
        Sprite_SetPrioritySub(panel->sprites[1], panel->priority); /* the original sets [1] again, not [2] */
        panel->sprites[3] = Stage_CreateIconSub(panel->digimon ? panel->digimon->species : 0,
                                                (window->x + (panel->x + 9)) * 8, (window->y + (panel->y - 2)) * 8,
                                                source->iconPalette, NEW_SPRITE);
        Sprite_SetPrioritySub(panel->sprites[3], panel->priority);
    } else {
        panel->sprites[0] = Sprite_CreateMain(IMAGE_VALUE_LABELS, (window->x + panel->x) * 8,
                                              (window->y + panel->y) * 8, source->labelPalette, 0);
        Sprite_SetAnimMain(panel->sprites[0], 0, ANIM_FOREVER);
        Sprite_SetPriorityMain(panel->sprites[0], panel->priority);
        panel->sprites[1] = Sprite_CreateMain(IMAGE_HP_LABELS, (window->x + panel->x) * 8,
                                              (window->y + (panel->y - 5)) * 8, source->hpLabelPalette, 0);
        Sprite_SetPriorityMain(panel->sprites[1], panel->priority + 1);
        panel->sprites[2] = Family_CreateIconMain(panel->digimon ? panel->digimon->family : 0,
                                                  (window->x + (panel->x + 9)) * 8, (window->y + (panel->y - 2)) * 8,
                                                  source->iconPalette, NEW_SPRITE);
        Sprite_SetPriorityMain(panel->sprites[2], panel->priority + 1);
        panel->sprites[3] = Stage_CreateIconMain(panel->digimon ? panel->digimon->species : 0,
                                                 (window->x + (panel->x + 9)) * 8, (window->y + (panel->y - 2)) * 8,
                                                 source->iconPalette, NEW_SPRITE);
        Sprite_SetPriorityMain(panel->sprites[3], panel->priority + 1);
    }

    panel->hp.kind = 0;
    panel->hp.bg = panel->bg;
    panel->hp.tile = panel->tile + 59;
    panel->hp.palette = panel->gaugePalette;
    panel->hp.backColor = 0;
    panel->hp.width = 4;
    panel->hp.value = panel->digimon ? panel->digimon->hp : 0;
    panel->hp.value2 = 0;
    panel->hp.max = panel->digimon ? panel->digimon->hpMax : 0;
    if (panel->flags & DRAW_SUB) {
        Gauge_InitSub(&panel->hp);
    } else {
        Gauge_InitMain(&panel->hp);
    }

    panel->mp.kind = 1;
    panel->mp.bg = panel->bg;
    panel->mp.tile = panel->tile + 63;
    panel->mp.palette = panel->gaugePalette;
    panel->mp.backColor = 0;
    panel->mp.width = 4;
    panel->mp.value = panel->digimon ? panel->digimon->mp : 0;
    panel->mp.value2 = 0;
    panel->mp.max = panel->digimon ? panel->digimon->mpMax : 0;
    if (panel->flags & DRAW_SUB) {
        Gauge_InitSub(&panel->mp);
    } else {
        Gauge_InitMain(&panel->mp);
    }

    if (panel->showBonuses) {
        StatBonusPanelSetup bonusSetup;
        DigimonData copy;

        if (panel->digimon) {
            MI_CpuCopy8(panel->digimon, &copy, sizeof(copy));
            if (Digimon_Find(copy.id) == 0) {
                copy.id = 0;
            }
        }
        bonusSetup.window = panel->window;
        bonusSetup.x = panel->x + 9;
        bonusSetup.y = panel->y;
        bonusSetup.bonuses[0] = panel->digimon ? StatBonus_GetAttackOf(0, copy.id, &copy) : 0;
        bonusSetup.bonuses[1] = panel->digimon ? StatBonus_GetDefenseOf(0, copy.id, &copy) : 0;
        bonusSetup.bonuses[2] = panel->digimon ? StatBonus_GetSpiritOf(0, copy.id, &copy) : 0;
        bonusSetup.bonuses[3] = panel->digimon ? StatBonus_GetSpeedOf(0, copy.id, &copy) : 0;
        bonusSetup.bg = panel->bg;
        bonusSetup.tile = panel->tile + panel->tileCount;
        bonusSetup.font = panel->font;
        bonusSetup.flags = panel->flags;
        StatBonusPanel_Open(index, &bonusSetup);
        panel->tileCount += 50;
    }
}

/* 0x02069DC0 tiles that a caller has to keep free, with those of the bonus panel; all 16 callers set index, it is not used
 * here */
s32 StatusPanel_GetTileCount(s32 index)
{
    return 126;
}

/* 0x02069DC8 */
void StatusPanel_Close(s16 index)
{
    StatusPanel *panel = &gStatusPanels[index];

    if ((panel->state & PANEL_IN_USE) == 0) {
        return;
    }
    if (panel->showBonuses != 0) {
        StatBonusPanel_Close(index);
    }
    Gauge_Free(&panel->hp);
    Gauge_Free(&panel->mp);
    if (panel->texts[0].width != 0 && panel->texts[0].height != 0) {
        Text_Free(&panel->texts[0]);
        memset(&panel->texts[0], 0, sizeof(Text));
    }
    if (panel->texts[1].width != 0 && panel->texts[1].height != 0) {
        Text_Free(&panel->texts[1]);
        memset(&panel->texts[1], 0, sizeof(Text));
    }
    if (panel->texts[2].width != 0 && panel->texts[2].height != 0) {
        Text_Free(&panel->texts[2]);
        memset(&panel->texts[2], 0, sizeof(Text));
    }
    if (panel->texts[3].width != 0 && panel->texts[3].height != 0) {
        Text_Free(&panel->texts[3]);
        memset(&panel->texts[3], 0, sizeof(Text));
    }
    if (panel->texts[4].width != 0 && panel->texts[4].height != 0) {
        Text_Free(&panel->texts[4]);
        memset(&panel->texts[4], 0, sizeof(Text));
    }
    if (panel->texts[5].width != 0 && panel->texts[5].height != 0) {
        Text_Free(&panel->texts[5]);
        memset(&panel->texts[5], 0, sizeof(Text));
    }
    if (panel->texts[6].width != 0 && panel->texts[6].height != 0) {
        Text_Free(&panel->texts[6]);
        memset(&panel->texts[6], 0, sizeof(Text));
    }
    if (panel->texts[7].width != 0 && panel->texts[7].height != 0) {
        Text_Free(&panel->texts[7]);
        memset(&panel->texts[7], 0, sizeof(Text));
    }
    if (panel->texts[8].width != 0 && panel->texts[8].height != 0) {
        Text_Free(&panel->texts[8]);
        memset(&panel->texts[8], 0, sizeof(Text));
    }
    memset(panel, 0, sizeof(StatusPanel));
}

/* 0x02069FC8 */
void StatusPanel_DeleteSprites(s16 index)
{
    s32 i;
    StatusPanel *panel = &gStatusPanels[index];

    if ((panel->state & PANEL_IN_USE) == 0) {
        return;
    }
    if (panel->flags & DRAW_SUB) {
        for (i = 0; i < 4; i++) {
            Sprite_DeleteSub(panel->sprites[i]);
        }
    } else {
        for (i = 0; i < 4; i++) {
            Sprite_DeleteMain(panel->sprites[i]);
        }
    }
}

/* 0x0206A030 digimon = 0: empty */
void StatusPanel_SetDigimon(s16 index, void *digimon)
{
    DigimonData *shown = digimon;
    StatusPanel *panel;
    DigimonData copy;
    s16 attack;
    s16 defense;
    s16 spirit;
    s16 speed;

    panel = &gStatusPanels[index];
    if ((panel->state & PANEL_IN_USE) == 0) {
        return;
    }
    panel->state |= PANEL_REDRAW;
    panel->digimon = shown;
    panel->hp.kind = 0;
    panel->hp.bg = panel->bg;
    panel->hp.tile = panel->tile + 59;
    panel->hp.palette = panel->gaugePalette;
    panel->hp.backColor = 0;
    panel->hp.width = 4;
    panel->hp.value = panel->digimon != 0 ? panel->digimon->hp : 0;
    panel->hp.value2 = 0;
    panel->hp.max = panel->digimon != 0 ? panel->digimon->hpMax : 0;
    panel->mp.kind = 1;
    panel->mp.bg = panel->bg;
    panel->mp.tile = panel->tile + 63;
    panel->mp.palette = panel->gaugePalette;
    panel->mp.backColor = 0;
    panel->mp.width = 4;
    panel->mp.value = panel->digimon != 0 ? panel->digimon->mp : 0;
    panel->mp.value2 = 0;
    panel->mp.max = panel->digimon != 0 ? panel->digimon->mpMax : 0;
    if (panel->showBonuses == 0) {
        return;
    }
    if (panel->digimon != 0) {
        MI_CpuCopy8(panel->digimon, &copy, sizeof(copy));
        if (Digimon_Find(copy.id) == 0) {
            copy.id = 0;
        }
    }
    attack = panel->digimon != 0 ? StatBonus_GetAttackOf(0, copy.id, &copy) : 0;
    defense = panel->digimon != 0 ? StatBonus_GetDefenseOf(0, copy.id, &copy) : 0;
    spirit = panel->digimon != 0 ? StatBonus_GetSpiritOf(0, copy.id, &copy) : 0;
    speed = panel->digimon != 0 ? StatBonus_GetSpeedOf(0, copy.id, &copy) : 0;
    StatBonusPanel_SetBonuses(index, attack, defense, spirit, speed);
}

/* 0x0206A208 every frame */
void StatusPanel_UpdateAll(void)
{
    s32 index;
    StatusPanel *panel;
    s32 i;
    Sprite *sprite;
    Window *window;
    u16 *letters;
    Text *text;
    DigimonData *digimon;
    s32 length;

    panel = gStatusPanels;
    for (index = 0; index < 2; index++, panel++) {
        if ((panel->state & PANEL_IN_USE) == 0) {
            continue;
        }
        if (panel->digimon == 0) {
            if (panel->flags & DRAW_SUB) {
                for (i = 0; i < 4; i++) {
                    Sprite_AddFlagsSub(panel->sprites[i], SPRITE_HIDDEN);
                }
            } else {
                for (i = 0; i < 4; i++) {
                    Sprite_AddFlagsMain(panel->sprites[i], SPRITE_HIDDEN);
                }
            }
        } else {
            if (panel->flags & DRAW_SUB) {
                for (i = 0; i < 4; i++) {
                    Sprite_ClearFlagsSub(panel->sprites[i], SPRITE_HIDDEN);
                }
            } else {
                for (i = 0; i < 4; i++) {
                    Sprite_ClearFlagsMain(panel->sprites[i], SPRITE_HIDDEN);
                }
            }
        }

        if (panel->window == NO_WINDOW) {
            sprite = (panel->flags & DRAW_SUB) ? Sprite_GetSub(panel->sprites[0]) : Sprite_GetMain(panel->sprites[0]);
            if (sprite != 0) {
                sprite->x = panel->x * 8;
                sprite->y = panel->y * 8;
            }
            sprite = (panel->flags & DRAW_SUB) ? Sprite_GetSub(panel->sprites[1]) : Sprite_GetMain(panel->sprites[1]);
            if (sprite != 0) {
                sprite->x = panel->x * 8;
                sprite->y = (panel->y - 5) * 8;
            }
            sprite = (panel->flags & DRAW_SUB) ? Sprite_GetSub(panel->sprites[2]) : Sprite_GetMain(panel->sprites[2]);
            if (sprite != 0) {
                sprite->x = (panel->x + 9) * 8;
                sprite->y = (panel->y - 2) * 8;
            }
            sprite = (panel->flags & DRAW_SUB) ? Sprite_GetSub(panel->sprites[3]) : Sprite_GetMain(panel->sprites[3]);
            if (sprite != 0) {
                sprite->x = (panel->x + 9) * 8;
                sprite->y = (panel->y - 2) * 8;
            }
        } else {
            window = Window_Get(panel->window);
            sprite = (panel->flags & DRAW_SUB) ? Sprite_GetSub(panel->sprites[0]) : Sprite_GetMain(panel->sprites[0]);
            if (sprite != 0) {
                sprite->x = (window->x + panel->x) * 8;
                sprite->y = (window->y + panel->y) * 8;
            }
            sprite = (panel->flags & DRAW_SUB) ? Sprite_GetSub(panel->sprites[1]) : Sprite_GetMain(panel->sprites[1]);
            if (sprite != 0) {
                sprite->x = (window->x + panel->x) * 8;
                sprite->y = (window->y + (panel->y - 5)) * 8;
            }
            sprite = (panel->flags & DRAW_SUB) ? Sprite_GetSub(panel->sprites[2]) : Sprite_GetMain(panel->sprites[2]);
            if (sprite != 0) {
                sprite->x = (window->x + (panel->x + 9)) * 8;
                sprite->y = (window->y + (panel->y - 2)) * 8;
            }
            sprite = (panel->flags & DRAW_SUB) ? Sprite_GetSub(panel->sprites[3]) : Sprite_GetMain(panel->sprites[3]);
            if (sprite != 0) {
                sprite->x = (window->x + (panel->x + 9)) * 8;
                sprite->y = (window->y + (panel->y - 2)) * 8;
            }
        }

        if ((panel->state & PANEL_REDRAW) == 0) {
            continue;
        }
        panel->state &= ~PANEL_REDRAW;
        Window_FillText(panel->window, panel->nameX, panel->nameY, 14, 5, 0);
        Window_FillText(panel->window, panel->x, panel->y, 10, 10, 0);
        if (panel->digimon == 0) {
            Window_Redraw(panel->window);
            continue;
        }
        Gauge_ShowInWindow(&panel->hp, panel->x + 2, panel->y - 2, panel->window);
        Gauge_ShowInWindow(&panel->mp, panel->x + 9, panel->y - 2, panel->window);

        /* HP */
        if (panel->texts[6].width != 0 && panel->texts[6].height != 0) {
            Text_Free(&panel->texts[6]);
            memset(&panel->texts[6], 0, sizeof(Text));
        }
        letters = Video_AllocForFrame(10 * sizeof(u16));
        Text_FromNumber(panel->digimon->hp, 4, letters, 0);
        letters[4] = LETTER_SLASH;
        Text_FromNumber(panel->digimon->hpMax, 4, letters + 5, 0);
        text = &panel->texts[6];
        text->bg = panel->bg;
        text->tile = panel->tile + 67;
        text->font = FONT_S;
        text->width = 7;
        text->height = 1;
        text->buffer = Video_AllocForFrame(7 * TILE_BYTES_16);
        text->map = Video_AllocForFrame(7 * sizeof(u16));
        text->flags = panel->flags;
        Text_Init(text);
        Text_SetFixedWidth(text, 5);
        Text_Draw(text, letters, 0, TEXT_NO_LIMIT);
        Text_ShowInWindow(text, panel->x, panel->y - 1, panel->window);

        /* MP */
        if (panel->texts[7].width != 0 && panel->texts[7].height != 0) {
            Text_Free(&panel->texts[7]);
            memset(&panel->texts[7], 0, sizeof(Text));
        }
        letters = Video_AllocForFrame(10 * sizeof(u16));
        Text_FromNumber(panel->digimon->mp, 4, letters, 0);
        letters[4] = LETTER_SLASH;
        Text_FromNumber(panel->digimon->mpMax, 4, letters + 5, 0);
        text = &panel->texts[7];
        text->bg = panel->bg;
        text->tile = panel->tile + 74;
        text->font = FONT_S;
        text->width = 7;
        text->height = 1;
        text->buffer = Video_AllocForFrame(7 * TILE_BYTES_16);
        text->map = Video_AllocForFrame(7 * sizeof(u16));
        text->flags = panel->flags;
        Text_Init(text);
        Text_SetFixedWidth(text, 5);
        Text_Draw(text, letters, 0, TEXT_NO_LIMIT);
        Text_ShowInWindow(text, panel->x + 7, panel->y - 1, panel->window);

        /* level */
        if (panel->texts[8].width != 0 && panel->texts[8].height != 0) {
            Text_Free(&panel->texts[8]);
            memset(&panel->texts[8], 0, sizeof(Text));
        }
        letters = Video_AllocForFrame(3 * sizeof(u16));
        Text_FromNumber(panel->digimon->level, 2, letters, 0);
        text = &panel->texts[8];
        text->bg = panel->bg;
        text->tile = panel->tile + 81;
        text->font = FONT_S2;
        text->width = 2;
        text->height = 1;
        text->buffer = Video_AllocForFrame(2 * TILE_BYTES_16);
        text->map = Video_AllocForFrame(2 * sizeof(u16));
        text->flags = panel->flags;
        Text_Init(text);
        Text_Draw(text, letters, 0, TEXT_NO_LIMIT);
        Text_ShowInWindow(text, panel->x + 12, panel->y - 3, panel->window);

        /* family and stage */
        if (panel->flags & DRAW_SUB) {
            Family_SetIconSub(panel->digimon->family, panel->sprites[2]);
            Stage_SetIconSub(panel->digimon->species, panel->sprites[3]);
        } else {
            Family_SetIconMain(panel->digimon->family, panel->sprites[2]);
            Stage_SetIconMain(panel->digimon->species, panel->sprites[3]);
        }

        /* name */
        if (panel->texts[0].width != 0 && panel->texts[0].height != 0) {
            Text_Free(&panel->texts[0]);
            memset(&panel->texts[0], 0, sizeof(Text));
        }
        digimon = panel->digimon;
        text = &panel->texts[0];
        text->bg = panel->bg;
        text->tile = panel->tile + 1;
        text->font = FONT_DG;
        text->width = 9;
        text->height = 2;
        text->buffer = Video_AllocForFrame(9 * 2 * TILE_BYTES_16);
        text->map = Video_AllocForFrame(9 * 2 * sizeof(u16));
        text->flags = panel->flags;
        Text_Init(text);
        Text_Draw(text, (u16 *)digimon->name, 0, TEXT_NO_LIMIT);
        Text_ShowInWindow(text, panel->nameX, panel->nameY, panel->window);

        /* attack */
        Text_StartColor(panel->textColors[0]);
        if (panel->texts[1].width != 0 && panel->texts[1].height != 0) {
            Text_Free(&panel->texts[1]);
            memset(&panel->texts[1], 0, sizeof(Text));
        }
        letters = Video_AllocForFrame(4 * sizeof(u16));
        Text_FromNumber(panel->digimon->stat[0], 3, letters, 0);
        length = Text_GetLength(letters);
        text = &panel->texts[1];
        text->bg = panel->bg;
        text->tile = panel->tile + 19;
        text->font = panel->font;
        text->width = 4;
        text->height = 2;
        text->buffer = Video_AllocForFrame(4 * 2 * TILE_BYTES_16);
        text->map = Video_AllocForFrame(4 * 2 * sizeof(u16));
        text->flags = panel->flags | DRAW_RIGHT;
        Text_Init(text);
        Text_Draw(text, letters, 0, TEXT_NO_LIMIT);
        Text_ShowInWindow(text, (panel->x + 5) + (3 - length), panel->y, panel->window);
        Text_EndColor(panel->textColors[0]);

        /* defense */
        Text_StartColor(panel->textColors[1]);
        if (panel->texts[2].width != 0 && panel->texts[2].height != 0) {
            Text_Free(&panel->texts[2]);
            memset(&panel->texts[2], 0, sizeof(Text));
        }
        letters = Video_AllocForFrame(4 * sizeof(u16));
        Text_FromNumber(panel->digimon->stat[1], 3, letters, 0);
        length = Text_GetLength(letters);
        text = &panel->texts[2];
        text->bg = panel->bg;
        text->tile = panel->tile + 27;
        text->font = panel->font;
        text->width = 4;
        text->height = 2;
        text->buffer = Video_AllocForFrame(4 * 2 * TILE_BYTES_16);
        text->map = Video_AllocForFrame(4 * 2 * sizeof(u16));
        text->flags = panel->flags | DRAW_RIGHT;
        Text_Init(text);
        Text_Draw(text, letters, 0, TEXT_NO_LIMIT);
        Text_ShowInWindow(text, (panel->x + 5) + (3 - length), panel->y + 2, panel->window);
        Text_EndColor(panel->textColors[1]);

        /* spirit */
        Text_StartColor(panel->textColors[2]);
        if (panel->texts[3].width != 0 && panel->texts[3].height != 0) {
            Text_Free(&panel->texts[3]);
            memset(&panel->texts[3], 0, sizeof(Text));
        }
        letters = Video_AllocForFrame(4 * sizeof(u16));
        Text_FromNumber(panel->digimon->stat[2], 3, letters, 0);
        length = Text_GetLength(letters);
        text = &panel->texts[3];
        text->bg = panel->bg;
        text->tile = panel->tile + 35;
        text->font = panel->font;
        text->width = 4;
        text->height = 2;
        text->buffer = Video_AllocForFrame(4 * 2 * TILE_BYTES_16);
        text->map = Video_AllocForFrame(4 * 2 * sizeof(u16));
        text->flags = panel->flags | DRAW_RIGHT;
        Text_Init(text);
        Text_Draw(text, letters, 0, TEXT_NO_LIMIT);
        Text_ShowInWindow(text, (panel->x + 5) + (3 - length), panel->y + 4, panel->window);
        Text_EndColor(panel->textColors[2]);

        /* speed */
        Text_StartColor(panel->textColors[3]);
        if (panel->texts[4].width != 0 && panel->texts[4].height != 0) {
            Text_Free(&panel->texts[4]);
            memset(&panel->texts[4], 0, sizeof(Text));
        }
        letters = Video_AllocForFrame(4 * sizeof(u16));
        Text_FromNumber(panel->digimon->stat[3], 3, letters, 0);
        length = Text_GetLength(letters);
        text = &panel->texts[4];
        text->bg = panel->bg;
        text->tile = panel->tile + 43;
        text->font = panel->font;
        text->width = 4;
        text->height = 2;
        text->buffer = Video_AllocForFrame(4 * 2 * TILE_BYTES_16);
        text->map = Video_AllocForFrame(4 * 2 * sizeof(u16));
        text->flags = panel->flags | DRAW_RIGHT;
        Text_Init(text);
        Text_Draw(text, letters, 0, TEXT_NO_LIMIT);
        Text_ShowInWindow(text, (panel->x + 5) + (3 - length), panel->y + 6, panel->window);
        Text_EndColor(panel->textColors[3]);

        /* aptitude */
        Text_StartColor(panel->textColors[4]);
        if (panel->texts[5].width != 0 && panel->texts[5].height != 0) {
            Text_Free(&panel->texts[5]);
            memset(&panel->texts[5], 0, sizeof(Text));
        }
        letters = Video_AllocForFrame(4 * sizeof(u16));
        Text_FromNumber(panel->digimon->aptitude, 3, letters, 0);
        length = Text_GetLength(letters);
        text = &panel->texts[5];
        text->bg = panel->bg;
        text->tile = panel->tile + 51;
        text->font = panel->font;
        text->width = 4;
        text->height = 2;
        text->buffer = Video_AllocForFrame(4 * 2 * TILE_BYTES_16);
        text->map = Video_AllocForFrame(4 * 2 * sizeof(u16));
        text->flags = panel->flags | DRAW_RIGHT;
        Text_Init(text);
        Text_Draw(text, letters, 0, TEXT_NO_LIMIT);
        Text_ShowInWindow(text, (panel->x + 5) + (3 - length), panel->y + 8, panel->window);
        Text_EndColor(panel->textColors[4]);
    }
}

/* Stat bonuses beside a status panel. */

/* 0x0206AF00 what equipment and traits add to the four stats, only opened by StatusPanel_Open; index = that of the status
 * panel */
void StatBonusPanel_Open(s16 index, StatBonusPanelSetup *setup)
{
    StatBonusPanel *panel = &gStatBonusPanels[index];

    if ((panel->state & PANEL_IN_USE) != 0) {
        return;
    }
    panel->window = setup->window;
    panel->state = PANEL_IN_USE | PANEL_REDRAW;
    panel->x = setup->x;
    panel->y = setup->y;
    panel->bonuses[0] = setup->bonuses[0];
    panel->bonuses[1] = setup->bonuses[1];
    panel->bonuses[2] = setup->bonuses[2];
    panel->bonuses[3] = setup->bonuses[3];
    panel->bg = setup->bg;
    panel->tile = setup->tile;
    panel->font = setup->font;
    panel->flags = setup->flags;
    panel->tileCount = 50;
    memset(&panel->texts[0], 0, sizeof(Text));
    memset(&panel->texts[1], 0, sizeof(Text));
    memset(&panel->texts[2], 0, sizeof(Text));
    memset(&panel->texts[3], 0, sizeof(Text));
}

/* 0x0206AFCC */
void StatBonusPanel_Close(s16 index)
{
    StatBonusPanel *panel = &gStatBonusPanels[index];

    if ((panel->state & PANEL_IN_USE) == 0) {
        return;
    }
    if (panel->texts[0].width != 0 && panel->texts[0].height != 0) {
        Text_Free(&panel->texts[0]);
        memset(&panel->texts[0], 0, sizeof(Text));
    }
    if (panel->texts[1].width != 0 && panel->texts[1].height != 0) {
        Text_Free(&panel->texts[1]);
        memset(&panel->texts[1], 0, sizeof(Text));
    }
    if (panel->texts[2].width != 0 && panel->texts[2].height != 0) {
        Text_Free(&panel->texts[2]);
        memset(&panel->texts[2], 0, sizeof(Text));
    }
    if (panel->texts[3].width != 0 && panel->texts[3].height != 0) {
        Text_Free(&panel->texts[3]);
        memset(&panel->texts[3], 0, sizeof(Text));
    }
    memset(panel, 0, sizeof(StatBonusPanel));
}

/* 0x0206B0B0 */
void StatBonusPanel_SetBonuses(s16 index, s16 attack, s16 defense, s16 spirit, s16 speed)
{
    StatBonusPanel *panel = &gStatBonusPanels[index];

    if ((panel->state & PANEL_IN_USE) == 0) {
        return;
    }
    panel->state |= PANEL_REDRAW;
    panel->bonuses[0] = attack;
    panel->bonuses[1] = defense;
    panel->bonuses[2] = spirit;
    panel->bonuses[3] = speed;
}

/* 0x0206B0F0 every frame: gains red with a plus, losses cyan with a minus, nothing for 0 */
void StatBonusPanel_UpdateAll(void)
{
    s32 index;
    u16 *letters;           /* [0]: the sign */
    s32 minus;
    s16 value;
    StatBonusPanel *panel;

    panel = gStatBonusPanels;
    for (index = 0; index < 2; panel++, index++) {
        if ((panel->state & PANEL_IN_USE) && (panel->state & PANEL_REDRAW)) {
            panel->state &= ~PANEL_REDRAW;
            Window_FillText(panel->window, panel->x, panel->y, 6, 10, 0);

            /* attack */
            if (panel->texts[0].width != 0 && panel->texts[0].height != 0) {
                Text_Free(&panel->texts[0]);
                memset(&panel->texts[0], 0, sizeof(Text));
            }
            if (panel->bonuses[0] != 0) {
                value = panel->bonuses[0];
                minus = 0;
                if (value < 0) {
                    minus = 1;
                    value *= -1;
                }
                letters = Video_AllocForFrame(4 * sizeof(u16));
                Text_FromNumber(value, Number_CountDigits(value), letters + 1, 0);
                if (minus) {
                    Text_StartCyan();
                    letters[0] = LETTER_MINUS;
                } else {
                    Text_StartRed();
                    letters[0] = LETTER_PLUS;
                }
                Text_GetLength(letters);
                panel->texts[0].bg = panel->bg;
                panel->texts[0].tile = panel->tile + 19;
                panel->texts[0].font = panel->font;
                panel->texts[0].width = 4;
                panel->texts[0].height = 2;
                panel->texts[0].buffer = Video_AllocForFrame(4 * 2 * TILE_BYTES_16);
                panel->texts[0].map = Video_AllocForFrame(4 * 2 * sizeof(u16));
                panel->texts[0].flags = panel->flags | DRAW_RIGHT;
                Text_Init(&panel->texts[0]);
                Text_Draw(&panel->texts[0], letters, 0, TEXT_NO_LIMIT);
                Text_ShowInWindow(&panel->texts[0], panel->x, panel->y, panel->window);
                if (minus) {
                    Text_EndCyan();
                } else {
                    Text_EndRed();
                }
            }

            /* defense */
            if (panel->texts[1].width != 0 && panel->texts[1].height != 0) {
                Text_Free(&panel->texts[1]);
                memset(&panel->texts[1], 0, sizeof(Text));
            }
            if (panel->bonuses[1] != 0) {
                value = panel->bonuses[1];
                minus = 0;
                if (value < 0) {
                    minus = 1;
                    value *= -1;
                }
                letters = Video_AllocForFrame(4 * sizeof(u16));
                Text_FromNumber(value, Number_CountDigits(value), letters + 1, 0);
                if (minus) {
                    Text_StartCyan();
                    letters[0] = LETTER_MINUS;
                } else {
                    Text_StartRed();
                    letters[0] = LETTER_PLUS;
                }
                Text_CountPrinted(letters);
                panel->texts[1].bg = panel->bg;
                panel->texts[1].tile = panel->tile + 27;
                panel->texts[1].font = panel->font;
                panel->texts[1].width = 4;
                panel->texts[1].height = 2;
                panel->texts[1].buffer = Video_AllocForFrame(4 * 2 * TILE_BYTES_16);
                panel->texts[1].map = Video_AllocForFrame(4 * 2 * sizeof(u16));
                panel->texts[1].flags = panel->flags | DRAW_RIGHT;
                Text_Init(&panel->texts[1]);
                Text_Draw(&panel->texts[1], letters, 0, TEXT_NO_LIMIT);
                Text_ShowInWindow(&panel->texts[1], panel->x, panel->y + 2, panel->window);
                if (minus) {
                    Text_EndCyan();
                } else {
                    Text_EndRed();
                }
            }

            /* spirit */
            if (panel->texts[2].width != 0 && panel->texts[2].height != 0) {
                Text_Free(&panel->texts[2]);
                memset(&panel->texts[2], 0, sizeof(Text));
            }
            if (panel->bonuses[2] != 0) {
                value = panel->bonuses[2];
                minus = 0;
                if (value < 0) {
                    minus = 1;
                    value *= -1;
                }
                letters = Video_AllocForFrame(4 * sizeof(u16));
                Text_FromNumber(value, Number_CountDigits(value), letters + 1, 0);
                if (minus) {
                    Text_StartCyan();
                    letters[0] = LETTER_MINUS;
                } else {
                    Text_StartRed();
                    letters[0] = LETTER_PLUS;
                }
                Text_CountPrinted(letters);
                panel->texts[2].bg = panel->bg;
                panel->texts[2].tile = panel->tile + 35;
                panel->texts[2].font = panel->font;
                panel->texts[2].width = 4;
                panel->texts[2].height = 2;
                panel->texts[2].buffer = Video_AllocForFrame(4 * 2 * TILE_BYTES_16);
                panel->texts[2].map = Video_AllocForFrame(4 * 2 * sizeof(u16));
                panel->texts[2].flags = panel->flags | DRAW_RIGHT;
                Text_Init(&panel->texts[2]);
                Text_Draw(&panel->texts[2], letters, 0, TEXT_NO_LIMIT);
                Text_ShowInWindow(&panel->texts[2], panel->x, panel->y + 4, panel->window);
                if (minus) {
                    Text_EndCyan();
                } else {
                    Text_EndRed();
                }
            }

            /* speed */
            if (panel->texts[3].width != 0 && panel->texts[3].height != 0) {
                Text_Free(&panel->texts[3]);
                memset(&panel->texts[3], 0, sizeof(Text));
            }
            if (panel->bonuses[3] != 0) {
                value = panel->bonuses[3];
                minus = 0;
                if (value < 0) {
                    minus = 1;
                    value *= -1;
                }
                letters = Video_AllocForFrame(4 * sizeof(u16));
                Text_FromNumber(value, Number_CountDigits(value), letters + 1, 0);
                if (minus) {
                    Text_StartCyan();
                    letters[0] = LETTER_MINUS;
                } else {
                    Text_StartRed();
                    letters[0] = LETTER_PLUS;
                }
                Text_CountPrinted(letters);
                panel->texts[3].bg = panel->bg;
                panel->texts[3].tile = panel->tile + 43;
                panel->texts[3].font = panel->font;
                panel->texts[3].width = 4;
                panel->texts[3].height = 2;
                panel->texts[3].buffer = Video_AllocForFrame(4 * 2 * TILE_BYTES_16);
                panel->texts[3].map = Video_AllocForFrame(4 * 2 * sizeof(u16));
                panel->texts[3].flags = panel->flags | DRAW_RIGHT;
                Text_Init(&panel->texts[3]);
                Text_Draw(&panel->texts[3], letters, 0, TEXT_NO_LIMIT);
                Text_ShowInWindow(&panel->texts[3], panel->x, panel->y + 6, panel->window);
                if (minus) {
                    Text_EndCyan();
                } else {
                    Text_EndRed();
                }
            }
        }
    }
}

/* Move panel. */

/* 0x0206B654 one move: name, range, MP cost, power, element, description */
void MovePanel_Open(s16 index, void *setup)
{
    MovePanelSetup *source = setup;
    MovePanel *panel;
    s32 i;
    Window *window;
    Move *move;

    panel = &gMovePanels[index];
    if ((panel->state & PANEL_IN_USE) != 0) {
        return;
    }
    panel->window = source->window;
    panel->state = PANEL_IN_USE | PANEL_REDRAW;
    panel->x = source->x;
    panel->y = source->y;
    panel->nameX = source->nameX;
    panel->nameY = source->nameY;
    panel->moveId = source->moveId;
    move = Move_GetRecord(panel->moveId);
    panel->labelPalette = source->labelPalette;
    panel->elementPalette = source->elementPalette;
    panel->rangePalette = source->rangePalette;
    panel->bg = source->bg;
    panel->tile = source->tile;
    panel->font = source->font;
    panel->flags = source->flags;
    panel->tileCount = 192;
    memset(&panel->texts[0], 0, sizeof(Text));
    memset(&panel->texts[1], 0, sizeof(Text));
    memset(&panel->texts[2], 0, sizeof(Text));
    memset(&panel->texts[3], 0, sizeof(Text));

    if (panel->window != NO_WINDOW) {
        window = Window_Get(panel->window);
        if ((panel->flags & DRAW_SUB) != 0) {
            for (i = 0; i < 4; i++) {
                panel->labels[i] = Sprite_CreateSub(sMovePanelLabels[i],
                    (window->x + (panel->x + sMovePanelLabelPlaces[i * 2])) * 8,
                    (window->y + (panel->y + sMovePanelLabelPlaces[i * 2 + 1])) * 8 + 16,
                    panel->labelPalette, 0);
                Sprite_SetAnimSub(panel->labels[i], 0, ANIM_FOREVER);
            }
            if (move != 0) {
                panel->elementIcon = Element_CreateIconSub(move->element, (window->x + (panel->x + 13)) * 8,
                    (window->y + (panel->y + 4)) * 8, panel->elementPalette, NEW_SPRITE);
            }
            panel->rangeDots = Sprite_CreateSub(IMAGE_RANGE_DOTS, (window->x + (panel->x + 4)) * 8 + 3,
                (window->y + panel->y) * 8, panel->rangePalette, 0);
        } else {
            for (i = 0; i < 4; i++) {
                panel->labels[i] = Sprite_CreateMain(sMovePanelLabels[i],
                    (window->x + (panel->x + sMovePanelLabelPlaces[i * 2])) * 8,
                    (window->y + (panel->y + sMovePanelLabelPlaces[i * 2 + 1])) * 8 + 16,
                    panel->labelPalette, 0);
                Sprite_SetAnimMain(panel->labels[i], 0, ANIM_FOREVER);
            }
            if (move != 0) {
                panel->elementIcon = Element_CreateIconMain(move->element, (window->x + (panel->x + 13)) * 8,
                    (window->y + (panel->y + 4)) * 8, panel->elementPalette, NEW_SPRITE);
            }
            panel->rangeDots = Sprite_CreateMain(IMAGE_RANGE_DOTS, (window->x + (panel->x + 4)) * 8 + 3,
                (window->y + panel->y) * 8, panel->rangePalette, 0);
        }
    } else {
        if ((panel->flags & DRAW_SUB) != 0) {
            for (i = 0; i < 4; i++) {
                panel->labels[i] = Sprite_CreateSub(sMovePanelLabels[i],
                    (panel->x + sMovePanelLabelPlaces[i * 2]) * 8,
                    (panel->y + sMovePanelLabelPlaces[i * 2 + 1]) * 8 + 16,
                    panel->labelPalette, 0);
                Sprite_SetAnimSub(panel->labels[i], 0, ANIM_FOREVER);
            }
            if (move != 0) {
                panel->elementIcon = Element_CreateIconSub(move->element, (panel->x + 13) * 8,
                    (panel->y + 4) * 8, panel->elementPalette, NEW_SPRITE);
            }
            panel->rangeDots = Sprite_CreateSub(IMAGE_RANGE_DOTS, (panel->x + 4) * 8 + 3, panel->y * 8,
                panel->rangePalette, 0);
        } else {
            for (i = 0; i < 4; i++) {
                panel->labels[i] = Sprite_CreateMain(sMovePanelLabels[i],
                    (panel->x + sMovePanelLabelPlaces[i * 2]) * 8,
                    (panel->y + sMovePanelLabelPlaces[i * 2 + 1]) * 8 + 16,
                    panel->labelPalette, 0);
                Sprite_SetAnimMain(panel->labels[i], 0, ANIM_FOREVER);
            }
            if (move != 0) {
                panel->elementIcon = Element_CreateIconMain(move->element, (panel->x + 13) * 8,
                    (panel->y + 4) * 8, panel->elementPalette, NEW_SPRITE);
            }
            panel->rangeDots = Sprite_CreateMain(IMAGE_RANGE_DOTS, (panel->x + 4) * 8 + 3, panel->y * 8,
                panel->rangePalette, 0);
        }
    }
}

/* 0x0206BBCC */
void MovePanel_Close(s16 index)
{
    MovePanel *panel = &gMovePanels[index];

    if ((panel->state & PANEL_IN_USE) == 0) {
        return;
    }
    if (panel->texts[0].width != 0 && panel->texts[0].height != 0) {
        Text_Free(&panel->texts[0]);
        memset(&panel->texts[0], 0, sizeof(Text));
    }
    if (panel->texts[1].width != 0 && panel->texts[1].height != 0) {
        Text_Free(&panel->texts[1]);
        memset(&panel->texts[1], 0, sizeof(Text));
    }
    if (panel->texts[2].width != 0 && panel->texts[2].height != 0) {
        Text_Free(&panel->texts[2]);
        memset(&panel->texts[2], 0, sizeof(Text));
    }
    if (panel->texts[3].width != 0 && panel->texts[3].height != 0) {
        Text_Free(&panel->texts[3]);
        memset(&panel->texts[3], 0, sizeof(Text));
    }
    memset(panel, 0, sizeof(MovePanel));
}

/* 0x0206BCB0 */
void MovePanel_DeleteSprites(s16 index)
{
    s32 i;
    MovePanel *panel = &gMovePanels[index];

    if ((panel->state & PANEL_IN_USE) == 0) {
        return;
    }
    if (panel->flags & DRAW_SUB) {
        for (i = 0; i < 4; i++) {
            Sprite_DeleteSub(panel->labels[i]);
        }
        Sprite_DeleteSub(panel->elementIcon);
        Sprite_DeleteSub(panel->rangeDots);
    } else {
        for (i = 0; i < 4; i++) {
            Sprite_DeleteMain(panel->labels[i]);
        }
        Sprite_DeleteMain(panel->elementIcon);
        Sprite_DeleteMain(panel->rangeDots);
    }
}

/* 0x0206BD38 */
void MovePanel_SetMove(s16 index, u16 moveId)
{
    MovePanel *panel = &gMovePanels[index];

    if ((panel->state & PANEL_IN_USE) != 0) {
        panel->state |= PANEL_REDRAW;
        panel->moveId = moveId;
    }
}

/* 0x0206BD60 every frame; without a move there are only minus signs */
void MovePanel_UpdateAll(void)
{
    s32 i;
    Window *window;
    Move *move;
    s32 place;
    s32 windowPlace;
    s32 label;
    s32 j;
    Sprite *sprite;
    u16 *data;              /* letters or colours */
    u16 *dashes;
    MovePanel *panel;

    panel = gMovePanels;
    if ((gMovePanels[0].state & PANEL_IN_USE) == 0) {
        return;
    }
    move = Move_GetRecord(panel->moveId);
    if (move == 0) {
        if (panel->flags & DRAW_SUB) {
            Sprite_AddFlagsSub(panel->elementIcon, SPRITE_HIDDEN);
        } else {
            Sprite_AddFlagsMain(panel->elementIcon, SPRITE_HIDDEN);
        }
    } else {
        if (panel->flags & DRAW_SUB) {
            Sprite_ClearFlagsSub(panel->elementIcon, SPRITE_HIDDEN);
        } else {
            Sprite_ClearFlagsMain(panel->elementIcon, SPRITE_HIDDEN);
        }
    }
    if (panel->window == NO_WINDOW) {
        for (i = 0, place = 0; i < 4; i++, place += 2) {
            if (panel->flags & DRAW_SUB) {
                sprite = Sprite_GetSub(panel->labels[i]);
            } else {
                sprite = Sprite_GetMain(panel->labels[i]);
            }
            if (sprite != 0) {
                sprite->x = (panel->x + sMovePanelLabelPlaces[place]) * 8;
                sprite->y = (panel->y + sMovePanelLabelPlaces[place + 1]) * 8 + 16;
            }
        }
        if (panel->flags & DRAW_SUB) {
            sprite = Sprite_GetSub(panel->elementIcon);
        } else {
            sprite = Sprite_GetMain(panel->elementIcon);
        }
        if (sprite != 0) {
            sprite->x = (panel->x + 13) * 8;
            sprite->y = (panel->y + 4) * 8;
        }
        if (panel->flags & DRAW_SUB) {
            sprite = Sprite_GetSub(panel->rangeDots);
        } else {
            sprite = Sprite_GetMain(panel->rangeDots);
        }
        if (sprite != 0) {
            sprite->x = (panel->x + 4) * 8 + 3;
            sprite->y = panel->y * 8;
        }
    } else {
        window = Window_Get(panel->window);
        for (label = 0, windowPlace = 0; label < 4; label++, windowPlace += 2) {
            if (panel->flags & DRAW_SUB) {
                sprite = Sprite_GetSub(panel->labels[label]);
            } else {
                sprite = Sprite_GetMain(panel->labels[label]);
            }
            if (sprite != 0) {
                sprite->x = (window->x + (panel->x + sMovePanelLabelPlaces[windowPlace])) * 8;
                sprite->y = (window->y + (panel->y + sMovePanelLabelPlaces[windowPlace + 1])) * 8 + 16;
            }
        }
        if (panel->flags & DRAW_SUB) {
            sprite = Sprite_GetSub(panel->elementIcon);
        } else {
            sprite = Sprite_GetMain(panel->elementIcon);
        }
        if (sprite != 0) {
            sprite->x = (window->x + (panel->x + 13)) * 8;
            sprite->y = (window->y + (panel->y + 4)) * 8;
        }
        if (panel->flags & DRAW_SUB) {
            sprite = Sprite_GetSub(panel->rangeDots);
        } else {
            sprite = Sprite_GetMain(panel->rangeDots);
        }
        if (sprite != 0) {
            sprite->x = (window->x + (panel->x + 4)) * 8 + 3;
            sprite->y = (window->y + panel->y) * 8;
        }
    }

    if ((panel->state & PANEL_REDRAW) == 0) {
        return;
    }
    panel->state &= ~PANEL_REDRAW;

    /* all dots dark again, then light those of the move */
    if (panel->flags & DRAW_SUB) {
        data = Palette_GetShownSub(panel->rangePalette * 16 + COLORS_OBJ);
        MIi_CpuCopy16(Palette_GetLoadedSub(panel->rangePalette * 16 + COLORS_OBJ), data, 16 * sizeof(u16));
    } else {
        data = Palette_GetShownMain(panel->rangePalette * 16 + COLORS_OBJ);
        MIi_CpuCopy16(Palette_GetLoadedMain(panel->rangePalette * 16 + COLORS_OBJ), data, 16 * sizeof(u16));
    }
    if (move != 0) {
        if (panel->flags & DRAW_SUB) {
            Element_CreateIconSub(move->element, (window->x + (panel->x + 13)) * 8, (window->y + (panel->y + 4)) * 8,
                                  panel->elementPalette, panel->elementIcon);
            RangeDots_SetColors(move->fixed, move->zone1, move->zone2, move->zone3, move->zone4, move->zone5,
                                panel->rangePalette, 1);
        } else {
            Element_CreateIconMain(move->element, (window->x + (panel->x + 13)) * 8, (window->y + (panel->y + 4)) * 8,
                                   panel->elementPalette, panel->elementIcon);
            RangeDots_SetColors(move->fixed, move->zone1, move->zone2, move->zone3, move->zone4, move->zone5,
                                panel->rangePalette, 0);
        }
    }
    Window_FillText(panel->window, panel->x, panel->y, 14, 11, 0);
    Text_StartWhite();

    /* name */
    if (panel->texts[0].width != 0 && panel->texts[0].height != 0) {
        Text_Free(&panel->texts[0]);
        memset(&panel->texts[0], 0, sizeof(Text));
    }
    if (panel->moveId == NONE) {
        dashes = Video_AllocForFrame(11 * sizeof(u16));
        for (j = 0; j < 9; j++) {
            dashes[j] = LETTER_MINUS;
        }
        dashes[9] = LETTER_END;
        data = dashes;
    } else {
        data = Move_GetName(panel->moveId);
    }
    panel->texts[0].bg = panel->bg;
    panel->texts[0].tile = panel->tile + 1;
    panel->texts[0].font = panel->font;
    panel->texts[0].width = 10;
    panel->texts[0].height = 2;
    panel->texts[0].buffer = Video_AllocForFrame(10 * 2 * TILE_BYTES_16);
    panel->texts[0].map = Video_AllocForFrame(10 * 2 * sizeof(u16));
    panel->texts[0].flags = panel->flags;
    Text_Init(&panel->texts[0]);
    Text_Draw(&panel->texts[0], data, 0, TEXT_NO_LIMIT);
    Text_ShowInWindow(&panel->texts[0], panel->nameX, panel->nameY, panel->window);

    /* MP cost */
    if (panel->texts[1].width != 0 && panel->texts[1].height != 0) {
        Text_Free(&panel->texts[1]);
        memset(&panel->texts[1], 0, sizeof(Text));
    }
    data = Video_AllocForFrame(4 * sizeof(u16));
    if (move == 0) {
        for (j = 0; j < 3; j++) {
            data[j] = LETTER_MINUS;
        }
        data[3] = LETTER_END;
    } else {
        Text_FromNumber(move->mpCost, 3, data, 0);
    }
    panel->texts[1].bg = panel->bg;
    panel->texts[1].tile = panel->tile + 21;
    panel->texts[1].font = panel->font;
    panel->texts[1].width = 4;
    panel->texts[1].height = 2;
    panel->texts[1].buffer = Video_AllocForFrame(4 * 2 * TILE_BYTES_16);
    panel->texts[1].map = Video_AllocForFrame(4 * 2 * sizeof(u16));
    panel->texts[1].flags = panel->flags;
    Text_Init(&panel->texts[1]);
    Text_Draw(&panel->texts[1], data, 0, TEXT_NO_LIMIT);
    Text_ShowInWindow(&panel->texts[1], panel->x + 11, panel->y, panel->window);

    /* power */
    if (panel->texts[2].width != 0 && panel->texts[2].height != 0) {
        Text_Free(&panel->texts[2]);
        memset(&panel->texts[2], 0, sizeof(Text));
    }
    data = Video_AllocForFrame(4 * sizeof(u16));
    if (move == 0) {
        for (j = 0; j < 3; j++) {
            data[j] = LETTER_MINUS;
        }
        data[3] = LETTER_END;
    } else if (move->kind == 0) {
        Text_FromNumber(move->power, 3, data, 0);
    } else {
        for (j = 0; j < 3; j++) {
            data[j] = LETTER_MINUS;
        }
        data[3] = LETTER_END;
    }
    panel->texts[2].bg = panel->bg;
    panel->texts[2].tile = panel->tile + 29;
    panel->texts[2].font = panel->font;
    panel->texts[2].width = 4;
    panel->texts[2].height = 2;
    panel->texts[2].buffer = Video_AllocForFrame(4 * 2 * TILE_BYTES_16);
    panel->texts[2].map = Video_AllocForFrame(4 * 2 * sizeof(u16));
    panel->texts[2].flags = panel->flags;
    Text_Init(&panel->texts[2]);
    Text_Draw(&panel->texts[2], data, 0, TEXT_NO_LIMIT);
    Text_ShowInWindow(&panel->texts[2], panel->x + 5, panel->y + 2, panel->window);

    /* description */
    if (panel->texts[3].width != 0 && panel->texts[3].height != 0) {
        Text_Free(&panel->texts[3]);
        memset(&panel->texts[3], 0, sizeof(Text));
    }
    if (move != 0) {
        data = Move_GetDescription(panel->moveId);
        panel->texts[3].bg = panel->bg;
        panel->texts[3].tile = panel->tile + 37;
        panel->texts[3].font = panel->font;
        panel->texts[3].width = 13;
        panel->texts[3].height = 6;
        panel->texts[3].buffer = Video_AllocForFrame(13 * 6 * TILE_BYTES_16);
        panel->texts[3].map = Video_AllocForFrame(13 * 6 * sizeof(u16));
        panel->texts[3].flags = panel->flags;
        Text_Init(&panel->texts[3]);
        Text_Draw(&panel->texts[3], data, 0, TEXT_NO_LIMIT);
        Text_ShowInWindow(&panel->texts[3], panel->x + 1, panel->y + 5, panel->window);
    }
    Text_EndWhite();
}

/* List of moves. */

/* 0x0206C64C the moves of a Digimon, and in the last row the one its species has: element, name, MP cost, then power and
 * range, or the level */
void MoveListPanel_Open(s16 index, void *setup)
{
    MoveListPanelSetup *source = setup;
    MoveListPanel *panel;
    Window *window;
    Species *species;
    Move *move;
    TextListSetup listSetup;
    s32 i;
    s32 j;
    s32 moveIndex;
    u16 moveId;

    panel = &gMoveListPanels[index];
    species = Species_GetRecord(source->digimon->species);

    if (panel->state & PANEL_IN_USE) {
        return;
    }

    panel->window = source->window;
    panel->state = PANEL_IN_USE | PANEL_REDRAW;
    panel->x = source->x;
    panel->y = source->y;
    panel->digimon = source->digimon;
    for (i = 0; i < MOVE_ROWS; i++) {
        panel->rangePalettes[i] = source->rangePalettes[i];
    }
    panel->elementPalette = source->elementPalette;
    panel->unreadPalette = source->unreadPalette;
    panel->headerPalette = source->headerPalette;
    panel->arrowPalette = source->arrowPalette;
    panel->bg = source->bg;
    panel->tile = source->tile;
    panel->font = source->font;
    panel->flags = source->flags;
    panel->tileCount = 252;
    panel->showLevels = 0;

    /* sprites; row 4 is not left out here, unlike below */
    if (panel->window != NO_WINDOW) {
        window = Window_Get(panel->window);
        if (panel->flags & DRAW_SUB) {
            moveIndex = 0;
            for (i = 0; i < MOVE_ROWS; i++) {
                if (i == OWN_MOVE_ROW) {
                    moveId = species->ownMove;
                } else {
                    moveId = panel->digimon->moves[moveIndex++];
                }
                move = Move_GetRecord(moveId);
                if (move != 0) {
                    panel->elementIcons[i] = Element_CreateIconSub(move->element,
                                                                (window->x + (panel->x + 2)) * 8,
                                                                i * 16 + (window->y + (panel->y + 3)) * 8,
                                                                panel->elementPalette, NEW_SPRITE);
                    panel->rangeDots[i] = Sprite_CreateSub(IMAGE_RANGE_DOTS,
                                                           (window->x + (panel->x + 17)) * 8,
                                                           i * 16 + (window->y + (panel->y + 1)) * 8,
                                                           panel->rangePalettes[i], 0);
                }
            }
            panel->header = Sprite_CreateSub(IMAGE_MOVE_LIST_HEADER,
                                             (window->x + (panel->x - 3)) * 8,
                                             (window->y + (panel->y - 3)) * 8,
                                             panel->headerPalette, 0);
            panel->switchSprite = Sprite_CreateSub(IMAGE_SWITCH,
                                            (window->x + (panel->x + 17)) * 8,
                                            (window->y + (panel->y + 14)) * 8,
                                            panel->arrowPalette, 0);
        } else {
            moveIndex = 0;
            for (i = 0; i < MOVE_ROWS; i++) {
                if (i == OWN_MOVE_ROW) {
                    moveId = species->ownMove;
                } else {
                    moveId = panel->digimon->moves[moveIndex++];
                }
                move = Move_GetRecord(moveId);
                if (move != 0) {
                    panel->elementIcons[i] = Element_CreateIconMain(move->element,
                                                                (window->x + (panel->x + 2)) * 8,
                                                                i * 16 + (window->y + (panel->y + 3)) * 8,
                                                                panel->elementPalette, NEW_SPRITE);
                    panel->rangeDots[i] = Sprite_CreateMain(IMAGE_RANGE_DOTS,
                                                            (window->x + (panel->x + 17)) * 8,
                                                            i * 16 + (window->y + (panel->y + 1)) * 8,
                                                            panel->rangePalettes[i], 0);
                }
            }
            panel->header = Sprite_CreateMain(IMAGE_MOVE_LIST_HEADER,
                                              (window->x + (panel->x - 3)) * 8,
                                              (window->y + (panel->y - 3)) * 8,
                                              panel->headerPalette, 0);
            panel->switchSprite = Sprite_CreateMain(IMAGE_SWITCH,
                                             (window->x + (panel->x + 17)) * 8,
                                             (window->y + (panel->y + 14)) * 8,
                                             panel->arrowPalette, 0);
        }
    } else {
        if (panel->flags & DRAW_SUB) {
            moveIndex = 0;
            for (i = 0; i < MOVE_ROWS; i++) {
                if (i == OWN_MOVE_ROW) {
                    moveId = species->ownMove;
                } else {
                    moveId = panel->digimon->moves[moveIndex++];
                }
                move = Move_GetRecord(moveId);
                if (move != 0) {
                    panel->elementIcons[i] = Element_CreateIconSub(move->element,
                                                                (panel->x + 2) * 8,
                                                                i * 16 + (panel->y + 3) * 8,
                                                                panel->elementPalette, NEW_SPRITE);
                    panel->rangeDots[i] = Sprite_CreateSub(IMAGE_RANGE_DOTS,
                                                           (panel->x + 17) * 8,
                                                           i * 16 + (panel->y + 1) * 8,
                                                           panel->rangePalettes[i], 0);
                }
            }
            panel->header = Sprite_CreateSub(IMAGE_MOVE_LIST_HEADER,
                                             (panel->x - 3) * 8 + 128,
                                             (panel->y - 3) * 8 + 96,
                                             panel->headerPalette, 0);
            panel->switchSprite = Sprite_CreateSub(IMAGE_SWITCH,
                                            (panel->x + 17) * 8,
                                            (panel->y + 14) * 8,
                                            panel->arrowPalette, 0);
        } else {
            moveIndex = 0;
            for (i = 0; i < MOVE_ROWS; i++) {
                if (i == OWN_MOVE_ROW) {
                    moveId = species->ownMove;
                } else {
                    moveId = panel->digimon->moves[moveIndex++];
                }
                move = Move_GetRecord(moveId);
                if (move != 0) {
                    panel->elementIcons[i] = Element_CreateIconMain(move->element,
                                                                (panel->x + 2) * 8,
                                                                i * 16 + (panel->y + 3) * 8,
                                                                panel->elementPalette, NEW_SPRITE);
                    panel->rangeDots[i] = Sprite_CreateMain(IMAGE_RANGE_DOTS,
                                                            (panel->x + 17) * 8,
                                                            i * 16 + (panel->y + 1) * 8,
                                                            panel->rangePalettes[i], 0);
                }
            }
            panel->header = Sprite_CreateMain(IMAGE_MOVE_LIST_HEADER,
                                              (panel->x - 3) * 8 + 128,
                                              (panel->y - 3) * 8 + 96,
                                              panel->headerPalette, 0);
            panel->switchSprite = Sprite_CreateMain(IMAGE_SWITCH,
                                             (panel->x + 17) * 8,
                                             (panel->y + 14) * 8,
                                             panel->arrowPalette, 0);
        }
    }

    /* texts of the rows */
    moveIndex = 0;
    for (i = 0; i < MOVE_ROWS; i++) {
        if (i == OWN_MOVE_ROW) {
            moveId = species->ownMove;
        } else if (i == 4) {
            moveId = NONE;
        } else {
            moveId = panel->digimon->moves[moveIndex++];
        }
        move = Move_GetRecord(moveId);
        if (move != 0) {
            panel->nameTexts[i] = Move_GetName(moveId);
            panel->nameOrder[i] = i;
            panel->costTexts[i] = Video_AllocForFrame(3 * sizeof(u16));
            panel->costOrder[i] = i;
            Text_FromNumber(move->mpCost, 3, panel->costTexts[i], 0);
            panel->powerTexts[i] = Video_AllocForFrame(3 * sizeof(u16));
            panel->powerOrder[i] = i;
            if (move->kind == 0) {
                Text_FromNumber(move->power, 3, panel->powerTexts[i], 0);
            } else {
                u16 *letters = panel->powerTexts[i];

                for (j = 0; j < 3; j++) {
                    letters[j] = LETTER_MINUS;
                }
                letters[3] = LETTER_END;
            }
            panel->levelTexts[i] = Video_AllocForFrame(5 * sizeof(u16));
            panel->levelOrder[i] = i;
            Text_FromNumber(move->level, 3, panel->levelTexts[i] + 2, 0);
            panel->levelTexts[i][0] = LETTER_SPACE;
            panel->levelTexts[i][1] = LETTER_L;
            panel->levelTexts[i][2] = LETTER_V; /* over the first digit: levels have only two */
        } else {
            panel->nameOrder[i] = -1;
            panel->costOrder[i] = -1;
            panel->powerOrder[i] = -1;
            panel->levelOrder[i] = -1;
        }
    }

    /* names */
    listSetup.texts = panel->nameTexts;
    listSetup.order = panel->nameOrder;
    listSetup.bg = panel->bg;
    listSetup.width = 10;
    listSetup.tile = panel->tile;
    listSetup.font = panel->font;
    listSetup.unusedE = -1;
    listSetup.visible = MOVE_ROWS;
    listSetup.total = MOVE_ROWS;
    listSetup.places = sMoveNamePlaces;
    listSetup.flags = panel->flags;
    listSetup.isWhite = 1;
    listSetup.first = 0;
    listSetup.lines = panel->rows[0];
    listSetup.window = source->window;
    for (i = 0; i < 8; i++) {
        listSetup.rowColors[i] = 0;
    }
    panel->lists[0] = TextList_Create(&listSetup);

    /* MP costs */
    listSetup.texts = panel->costTexts;
    listSetup.order = panel->costOrder;
    listSetup.bg = panel->bg;
    listSetup.width = 3;
    listSetup.tile = panel->tile + 120;
    listSetup.font = panel->font;
    listSetup.unusedE = -1;
    listSetup.visible = MOVE_ROWS;
    listSetup.total = MOVE_ROWS;
    listSetup.places = sMoveCostPlaces;
    listSetup.flags = panel->flags | DRAW_RIGHT;
    listSetup.isWhite = 1;
    listSetup.first = 0;
    listSetup.lines = panel->rows[1];
    listSetup.window = source->window;
    for (i = 0; i < 8; i++) {
        listSetup.rowColors[i] = 0;
    }
    panel->lists[1] = TextList_Create(&listSetup);

    /* power */
    listSetup.texts = panel->powerTexts;
    listSetup.order = panel->powerOrder;
    listSetup.bg = panel->bg;
    listSetup.width = 3;
    listSetup.tile = panel->tile + 156;
    listSetup.font = panel->font;
    listSetup.unusedE = -1;
    listSetup.visible = MOVE_ROWS;
    listSetup.total = MOVE_ROWS;
    listSetup.places = sMovePowerPlaces;
    listSetup.flags = panel->flags | DRAW_RIGHT;
    listSetup.isWhite = 1;
    listSetup.first = 0;
    listSetup.lines = panel->rows[2];
    listSetup.window = source->window;
    for (i = 0; i < 8; i++) {
        listSetup.rowColors[i] = 0;
    }
    panel->lists[2] = TextList_Create(&listSetup);

    /* levels */
    listSetup.texts = panel->levelTexts;
    listSetup.order = panel->levelOrder;
    listSetup.bg = panel->bg;
    listSetup.width = 5;
    listSetup.tile = panel->tile + 192;
    listSetup.font = panel->font;
    listSetup.unusedE = -1;
    listSetup.visible = MOVE_ROWS;
    listSetup.total = MOVE_ROWS;
    listSetup.places = sMoveLevelPlaces;
    listSetup.flags = panel->flags | DRAW_FIXED_WIDTH;
    listSetup.isWhite = 1;
    listSetup.first = 0;
    listSetup.lines = panel->rows[3];
    listSetup.window = source->window;
    for (i = 0; i < 8; i++) {
        listSetup.rowColors[i] = 0;
    }
    panel->lists[3] = TextList_Create(&listSetup);
}

/* 0x0206D084 */
void MoveListPanel_Close(s16 index)
{
    MoveListPanel *panel = &gMoveListPanels[index];

    if ((panel->state & PANEL_IN_USE) == 0) {
        return;
    }
    TextList_Delete(panel->lists[0]);
    TextList_Delete(panel->lists[1]);
    TextList_Delete(panel->lists[2]);
    TextList_Delete(panel->lists[3]);
    memset(panel, 0, sizeof(MoveListPanel));
}

/* 0x0206D0DC */
void MoveListPanel_DeleteSprites(s16 index)
{
    MoveListPanel *panel = &gMoveListPanels[index];
    s32 i;

    if ((panel->state & PANEL_IN_USE) == 0) {
        return;
    }
    if (panel->flags & DRAW_SUB) {
        for (i = 0; i < MOVE_ROWS; i++) {
            Sprite_DeleteSub(panel->elementIcons[i]);
            Sprite_DeleteSub(panel->rangeDots[i]);
        }
        Sprite_DeleteSub(panel->header);
        Sprite_DeleteSub(panel->switchSprite);
    } else {
        for (i = 0; i < MOVE_ROWS; i++) {
            Sprite_DeleteMain(panel->elementIcons[i]);
            Sprite_DeleteMain(panel->rangeDots[i]);
        }
        Sprite_DeleteMain(panel->header);
        Sprite_DeleteMain(panel->switchSprite);
    }
}

/* 0x0206D180 makes the icons of the elements again, for another Digimon or another order of its moves */
void MoveListPanel_RemakeIcons(s16 index)
{
    s32 i;
    MoveListPanel *panel;
    Window *window;
    Species *species;
    Move *move;
    s32 moveIndex;
    u16 moveId;

    panel = &gMoveListPanels[index];
    window = Window_Get(panel->window);
    species = Species_GetRecord(panel->digimon->species);
    if ((panel->state & PANEL_IN_USE) == 0) {
        return;
    }
    moveIndex = 0;
    for (i = 0; i < MOVE_ROWS; i++) {
        if (i == OWN_MOVE_ROW) {
            moveId = species->ownMove;
        } else if (i == 4) {
            moveId = NONE;
        } else {
            moveId = panel->digimon->moves[moveIndex++];
        }
        move = Move_GetRecord(moveId);
        if (move != 0) {
            if ((panel->flags & DRAW_SUB) != 0) {
                Sprite_DeleteSub(panel->elementIcons[i]);
                panel->elementIcons[i] = Element_CreateIconSub(move->element, (window->x + (panel->x + 2)) * 8,
                                                               i * 16 + (window->y + (panel->y + 3)) * 8,
                                                               panel->elementPalette, NEW_SPRITE);
            } else {
                Sprite_DeleteMain(panel->elementIcons[i]);
                panel->elementIcons[i] = Element_CreateIconMain(move->element, (window->x + (panel->x + 2)) * 8,
                                                                i * 16 + (window->y + (panel->y + 3)) * 8,
                                                                panel->elementPalette, NEW_SPRITE);
            }
        }
    }
}

/* 0x0206D2D8 other texts; the icons stay, see MoveListPanel_RemakeIcons */
void MoveListPanel_SetDigimon(s16 index, DigimonData *digimon)
{
    s32 j;
    u16 *letters;
    Species *species;
    MoveListPanel *panel;
    Move *move;
    s32 moveIndex;
    s32 i;
    u16 moveId;

    panel = &gMoveListPanels[index];
    if ((panel->state & PANEL_IN_USE) == 0) {
        return;
    }
    panel->state |= PANEL_REDRAW;
    panel->digimon = digimon;
    species = Species_GetRecord(digimon->species);
    moveIndex = 0;
    for (i = 0; i < MOVE_ROWS; i++) {
        if (i == OWN_MOVE_ROW) {
            moveId = species->ownMove;
        } else if (i == 4) {
            moveId = NONE;
        } else {
            moveId = panel->digimon->moves[moveIndex++];
        }
        move = Move_GetRecord(moveId);
        if (move != 0) {
            panel->nameTexts[i] = Move_GetName(moveId);
            panel->nameOrder[i] = i;
            panel->costTexts[i] = Video_AllocForFrame(3 * sizeof(u16));
            panel->costOrder[i] = i;
            Text_FromNumber(move->mpCost, 3, panel->costTexts[i], 0);
            panel->powerTexts[i] = Video_AllocForFrame(3 * sizeof(u16));
            panel->powerOrder[i] = i;
            if (move->kind == 0) {
                Text_FromNumber(move->power, 3, panel->powerTexts[i], 0);
            } else {
                letters = panel->powerTexts[i];
                for (j = 0; j < 3; j++) {
                    letters[j] = LETTER_MINUS;
                }
                letters[3] = LETTER_END;
            }
            panel->levelTexts[i] = Video_AllocForFrame(5 * sizeof(u16));
            panel->levelOrder[i] = i;
            Text_FromNumber(move->level, 3, panel->levelTexts[i] + 2, 0);
            panel->levelTexts[i][0] = LETTER_SPACE;
            panel->levelTexts[i][1] = LETTER_L;
            panel->levelTexts[i][2] = LETTER_V;
        } else {
            panel->nameOrder[i] = -1;
            panel->costOrder[i] = -1;
            panel->powerOrder[i] = -1;
            panel->levelOrder[i] = -1;
        }
    }
}

/* 0x0206D49C changes between power with range and level, with a sound */
void MoveListPanel_ToggleView(s16 index, DigimonData *digimon)
{
    MoveListPanel *panel;
    s32 i;

    panel = &gMoveListPanels[index];
    if ((panel->state & PANEL_IN_USE) != 0) {
        panel->showLevels = (panel->showLevels == 0);
        if (panel->flags & DRAW_SUB) {
            if (panel->showLevels == 0) {
                for (i = 0; i < MOVE_ROWS; i++) {
                    Sprite_ClearFlagsSub(panel->rangeDots[i], SPRITE_HIDDEN);
                }
                Sprite_SetAnimSub(panel->header, 0, ANIM_FOREVER);
            } else {
                for (i = 0; i < MOVE_ROWS; i++) {
                    Sprite_AddFlagsSub(panel->rangeDots[i], SPRITE_HIDDEN);
                }
                Sprite_SetAnimSub(panel->header, 1, ANIM_FOREVER);
            }
        } else {
            if (panel->showLevels == 0) {
                for (i = 0; i < MOVE_ROWS; i++) {
                    Sprite_ClearFlagsMain(panel->rangeDots[i], SPRITE_HIDDEN);
                }
                Sprite_SetAnimMain(panel->header, 0, ANIM_FOREVER);
            } else {
                for (i = 0; i < MOVE_ROWS; i++) {
                    Sprite_AddFlagsMain(panel->rangeDots[i], SPRITE_HIDDEN);
                }
                Sprite_SetAnimMain(panel->header, 1, ANIM_FOREVER);
            }
        }
        MoveListPanel_SetDigimon(index, digimon);
        Sound_PlayEffect(SOUND_TURN_PAGE);
    }
}

/* 0x0206D5D8 every frame; a move that is not learned yet shows neither its element nor its range */
void MoveListPanel_UpdateAll(void)
{
    Species *species;
    MoveListPanel *panel = gMoveListPanels;
    Sprite *sprite;
    Window *window;
    Move *move;
    u16 *shownColors;
    s32 i;

    if (!(gMoveListPanels[0].state & PANEL_IN_USE)) {
        return;
    }
    species = Species_GetRecord(panel->digimon->species);

    if (panel->window == NO_WINDOW) {
        if (panel->flags & DRAW_SUB) {
            for (i = 0; i < MOVE_ROWS; i++) {
                sprite = Sprite_GetSub(panel->elementIcons[i]);
                if (sprite != 0) {
                    sprite->x = (panel->x + 2) * 8;
                    sprite->y = (panel->y + 3) * 8 + i * 16;
                }
                sprite = Sprite_GetSub(panel->rangeDots[i]);
                if (sprite != 0) {
                    sprite->x = (panel->x + 17) * 8;
                    sprite->y = (panel->y + 1) * 8 + i * 16;
                }
            }
            sprite = Sprite_GetSub(panel->header);
            if (sprite != 0) {
                sprite->x = (panel->x - 3) * 8 + 128;
                sprite->y = (panel->y - 3) * 8 + 96;
            }
            sprite = Sprite_GetSub(panel->switchSprite);
            if (sprite != 0) {
                sprite->x = (panel->x + 17) * 8;
                sprite->y = (panel->y + 14) * 8;
            }
        } else {
            for (i = 0; i < MOVE_ROWS; i++) {
                Move_GetRecord(panel->digimon->moves[i]);
                sprite = Sprite_GetMain(panel->elementIcons[i]);
                if (sprite != 0) {
                    sprite->x = (panel->x + 2) * 8;
                    sprite->y = (panel->y + 3) * 8 + i * 16;
                }
                sprite = Sprite_GetMain(panel->rangeDots[i]);
                if (sprite != 0) {
                    sprite->x = (panel->x + 17) * 8;
                    sprite->y = (panel->y + 1) * 8 + i * 16;
                }
            }
            sprite = Sprite_GetMain(panel->header);
            if (sprite != 0) {
                sprite->x = (panel->x - 3) * 8 + 128;
                sprite->y = (panel->y - 3) * 8 + 96;
            }
            sprite = Sprite_GetMain(panel->switchSprite);
            if (sprite != 0) {
                sprite->x = (panel->x + 17) * 8;
                sprite->y = (panel->y + 14) * 8;
            }
        }
    } else {
        window = Window_Get(panel->window);
        if (panel->flags & DRAW_SUB) {
            for (i = 0; i < MOVE_ROWS; i++) {
                sprite = Sprite_GetSub(panel->elementIcons[i]);
                if (sprite != 0) {
                    sprite->x = (window->x + (panel->x + 2)) * 8;
                    sprite->y = (window->y + (panel->y + 3)) * 8 + i * 16;
                }
                sprite = Sprite_GetSub(panel->rangeDots[i]);
                if (sprite != 0) {
                    sprite->x = (window->x + (panel->x + 17)) * 8;
                    sprite->y = (window->y + (panel->y + 1)) * 8 + i * 16;
                }
            }
            sprite = Sprite_GetSub(panel->header);
            if (sprite != 0) {
                sprite->x = (window->x + (panel->x - 3)) * 8 + 128;
                sprite->y = (window->y + (panel->y - 3)) * 8 + 96;
            }
            sprite = Sprite_GetSub(panel->switchSprite);
            if (sprite != 0) {
                sprite->x = (window->x + (panel->x + 17)) * 8;
                sprite->y = (window->y + (panel->y + 14)) * 8;
            }
        } else {
            for (i = 0; i < MOVE_ROWS; i++) {
                sprite = Sprite_GetMain(panel->elementIcons[i]);
                if (sprite != 0) {
                    sprite->x = (window->x + (panel->x + 2)) * 8;
                    sprite->y = (window->y + (panel->y + 3)) * 8 + i * 16;
                }
                sprite = Sprite_GetMain(panel->rangeDots[i]);
                if (sprite != 0) {
                    sprite->x = (window->x + (panel->x + 17)) * 8;
                    sprite->y = (window->y + (panel->y + 1)) * 8 + i * 16;
                }
            }
            sprite = Sprite_GetMain(panel->header);
            if (sprite != 0) {
                sprite->x = (window->x + (panel->x - 3)) * 8 + 128;
                sprite->y = (window->y + (panel->y - 3)) * 8 + 96;
            }
            sprite = Sprite_GetMain(panel->switchSprite);
            if (sprite != 0) {
                sprite->x = (window->x + (panel->x + 17)) * 8;
                sprite->y = (window->y + (panel->y + 14)) * 8;
            }
        }
    }

    if (!(panel->state & PANEL_REDRAW)) {
        return;
    }
    panel->state &= ~PANEL_REDRAW;

    if (panel->flags & DRAW_SUB) {
        for (i = 0; i < MOVE_ROWS; i++) {
            if (i == OWN_MOVE_ROW) {
                move = Move_GetRecord(species->ownMove);
            } else {
                move = Move_GetRecord(panel->digimon->moves[i]);
            }
            shownColors = Palette_GetShownSub(panel->rangePalettes[i] * 16 + COLORS_OBJ);
            /* the original takes the colours of the main screen here too */
            MIi_CpuCopy16(Palette_GetLoadedMain(panel->rangePalettes[i] * 16 + COLORS_OBJ), shownColors,
                          16 * sizeof(u16));
            if (move != 0) {
                if (panel->digimon->learnedMoves[i] == NONE) {
                    if (panel->digimon->level < species->learnLevels[i]) {
                        Sprite_AddFlagsSub(panel->elementIcons[i], SPRITE_HIDDEN);
                    } else {
                        Sprite_ClearFlagsSub(panel->elementIcons[i], SPRITE_HIDDEN);
                        RangeDots_SetColors(move->fixed, move->zone1, move->zone2, move->zone3, move->zone4, move->zone5,
                                            panel->rangePalettes[i], 1);
                    }
                } else {
                    Sprite_ClearFlagsSub(panel->elementIcons[i], SPRITE_HIDDEN);
                    RangeDots_SetColors(move->fixed, move->zone1, move->zone2, move->zone3, move->zone4, move->zone5,
                                        panel->rangePalettes[i], 1);
                }
            }
        }
    } else {
        for (i = 0; i < MOVE_ROWS; i++) {
            if (i == OWN_MOVE_ROW) {
                move = Move_GetRecord(species->ownMove);
            } else {
                move = Move_GetRecord(panel->digimon->moves[i]);
            }
            shownColors = Palette_GetShownMain(panel->rangePalettes[i] * 16 + COLORS_OBJ);
            MIi_CpuCopy16(Palette_GetLoadedMain(panel->rangePalettes[i] * 16 + COLORS_OBJ), shownColors,
                          16 * sizeof(u16));
            if (move != 0) {
                if (panel->digimon->learnedMoves[i] == NONE) {
                    if (panel->digimon->level < species->learnLevels[i]) {
                        Sprite_AddFlagsMain(panel->elementIcons[i], SPRITE_HIDDEN);
                    } else {
                        Sprite_ClearFlagsMain(panel->elementIcons[i], SPRITE_HIDDEN);
                        RangeDots_SetColors(move->fixed, move->zone1, move->zone2, move->zone3, move->zone4, move->zone5,
                                            panel->rangePalettes[i], 0);
                    }
                } else {
                    Sprite_ClearFlagsMain(panel->elementIcons[i], SPRITE_HIDDEN);
                    RangeDots_SetColors(move->fixed, move->zone1, move->zone2, move->zone3, move->zone4, move->zone5,
                                        panel->rangePalettes[i], 0);
                }
            }
        }
    }

    Window_FillText(panel->window, panel->x, panel->y, 28, 14, 0);
    TextList_Redraw(panel->lists[0]);
    TextList_Redraw(panel->lists[1]);
    if (panel->showLevels == 0) {
        TextList_Redraw(panel->lists[2]);
    } else {
        TextList_Redraw(panel->lists[3]);
    }
}

/* Trait panel. */

/* 0x0206DE4C one trait: name and description */
void TraitPanel_Open(s16 index, void *setup)
{
    TraitPanelSetup *source = setup;
    TraitPanel *panel = &gTraitPanels[index];

    if ((panel->state & PANEL_IN_USE) != 0) {
        return;
    }
    panel->window = source->window;
    panel->state = PANEL_IN_USE | PANEL_REDRAW;
    panel->x = source->x;
    panel->y = source->y;
    panel->nameX = source->nameX;
    panel->nameY = source->nameY;
    panel->traitId = source->traitId;
    panel->traitSpecies = source->traitSpecies;
    Trait_GetRecord(panel->traitId);
    panel->spritePalette = source->spritePalette;
    panel->priority = source->priority;
    panel->bg = source->bg;
    panel->tile = source->tile;
    panel->font = source->font;
    panel->flags = source->flags;
    panel->tileCount = 174;
    memset(&panel->texts[0], 0, sizeof(Text));
    memset(&panel->texts[1], 0, sizeof(Text));
    memset(&panel->texts[2], 0, sizeof(Text));
}

/* 0x0206DF24 */
void TraitPanel_Close(s16 index)
{
    TraitPanel *panel = &gTraitPanels[index];

    if ((panel->state & PANEL_IN_USE) == 0) {
        return;
    }
    if (panel->texts[0].width != 0 && panel->texts[0].height != 0) {
        Text_Free(&panel->texts[0]);
        memset(&panel->texts[0], 0, sizeof(Text));
    }
    if (panel->texts[1].width != 0 && panel->texts[1].height != 0) {
        Text_Free(&panel->texts[1]);
        memset(&panel->texts[1], 0, sizeof(Text));
    }
    if (panel->texts[2].width != 0 && panel->texts[2].height != 0) {
        Text_Free(&panel->texts[2]);
        memset(&panel->texts[2], 0, sizeof(Text));
    }
    memset(panel, 0, sizeof(TraitPanel));
}

/* 0x0206DFDC Empty, the panel has no sprites. All 4 callers call it where the other panels have theirs. They set
 * index, it is not used here. */
void TraitPanel_DeleteSprites(s16 index)
{
}

/* 0x0206DFE0 traitSpecies: set by all 21 callers, not used here */
void TraitPanel_SetTrait(s16 index, u16 traitId, s32 traitSpecies)
{
    TraitPanel *panel = &gTraitPanels[index];

    if ((panel->state & PANEL_IN_USE) == 0) {
        return;
    }
    panel->state |= PANEL_REDRAW;
    panel->traitId = traitId;
    panel->traitSpecies = -1;
}

/* 0x0206E014 Every frame. Nobody makes panel->sprite, so it is 0 and the original moves whatever sprite 0 of the screen
 * is. */
void TraitPanel_UpdateAll(void)
{
    Window *window;
    TraitPanel *panel;
    Sprite *sprite;
    u16 *letters;

    panel = gTraitPanels;

    if ((gTraitPanels[0].state & PANEL_IN_USE) == 0) {
        return;
    }
    Trait_GetRecord(panel->traitId);
    if (panel->window == NO_WINDOW) {
        if (panel->flags & DRAW_SUB) {
            sprite = Sprite_GetSub(panel->sprite);
        } else {
            sprite = Sprite_GetMain(panel->sprite);
        }
        if (sprite != 0) {
            sprite->x = panel->x * 8;
            sprite->y = (panel->y + 10) * 8;
        }
    } else {
        window = Window_Get(panel->window);
        if (panel->flags & DRAW_SUB) {
            sprite = Sprite_GetSub(panel->sprite);
        } else {
            sprite = Sprite_GetMain(panel->sprite);
        }
        if (sprite != 0) {
            sprite->x = (window->x + panel->x) * 8;
            sprite->y = (window->y + (panel->y + 10)) * 8;
        }
    }
    if ((panel->state & PANEL_REDRAW) == 0) {
        return;
    }
    panel->state &= ~PANEL_REDRAW;
    Window_FillText(panel->window, 0, 0, window->width, window->height, 0);
    if (panel->traitId == NONE || panel->traitId == 0xff) {
        Window_Redraw(panel->window);
        return;
    }
    letters = Trait_GetName(panel->traitId);
    Window_DrawText(panel->window, panel->nameX, panel->nameY, 9, 2, letters, panel->tile + 1 + ABSOLUTE_TILE,
                    panel->font, panel->flags | DRAW_WHITE);
    letters = Trait_GetDescription(panel->traitId);
    Window_DrawText(panel->window, panel->x, panel->y, 14, 10, letters, panel->tile + 19 + ABSOLUTE_TILE,
                    panel->font, panel->flags | DRAW_WHITE);
}

/* List of traits. */

/* 0x0206E1FC the names of the four traits of a Digimon */
void TraitListPanel_Open(s16 index, void *setup)
{
    TraitListPanelSetup *source = setup;
    TraitListPanel *panel;
    Window *window;
    TextListSetup listSetup;
    s32 i;

    panel = &gTraitListPanels[index];
    if ((panel->state & PANEL_IN_USE) != 0) {
        return;
    }
    panel->window = source->window;
    panel->state = PANEL_IN_USE | PANEL_REDRAW;
    panel->x = source->x;
    panel->y = source->y;
    panel->digimon = source->digimon;
    panel->titlePalette = source->titlePalette;
    panel->bg = source->bg;
    panel->tile = source->tile;
    panel->font = source->font;
    panel->flags = source->flags;
    panel->tileCount = 72;
    if (panel->window != NO_WINDOW) {
        window = Window_Get(panel->window);
        if (panel->flags & DRAW_SUB) {
            panel->title = Sprite_CreateSub(IMAGE_LIST_TITLE, (window->x + (panel->x + 9)) * 8,
                                            (window->y + (panel->y - 1)) * 8, panel->titlePalette, 0);
        } else {
            panel->title = Sprite_CreateMain(IMAGE_LIST_TITLE, (window->x + (panel->x + 9)) * 8,
                                             (window->y + (panel->y - 1)) * 8, panel->titlePalette, 0);
        }
    } else {
        if (panel->flags & DRAW_SUB) {
            panel->title = Sprite_CreateSub(IMAGE_LIST_TITLE, (panel->x + 9) * 8, (panel->y - 1) * 8,
                                            panel->titlePalette, 0);
        } else {
            panel->title = Sprite_CreateMain(IMAGE_LIST_TITLE, (panel->x + 9) * 8, (panel->y - 1) * 8,
                                             panel->titlePalette, 0);
        }
    }
    for (i = 0; i < TRAIT_ROWS; i++) {
        if (Trait_GetRecord(panel->digimon->traits[i]) != 0) {
            panel->nameTexts[i] = Trait_GetName(panel->digimon->traits[i]);
            panel->nameOrder[i] = i;
        } else {
            panel->nameOrder[i] = -1;
        }
    }
    listSetup.texts = panel->nameTexts;
    listSetup.order = panel->nameOrder;
    listSetup.bg = panel->bg;
    listSetup.width = 9;
    listSetup.tile = panel->tile;
    listSetup.font = panel->font;
    listSetup.unusedE = -1;
    listSetup.visible = TRAIT_ROWS;
    listSetup.total = TRAIT_ROWS;
    listSetup.places = sTraitNamePlaces;
    listSetup.flags = panel->flags;
    listSetup.isWhite = 1;
    listSetup.first = 0;
    listSetup.lines = panel->rows;
    listSetup.window = source->window;
    for (i = 0; i < 8; i++) {
        listSetup.rowColors[i] = 0;
    }
    panel->list = TextList_Create(&listSetup);
}

/* 0x0206E484 */
void TraitListPanel_Close(s16 index)
{
    TraitListPanel *panel = &gTraitListPanels[index];

    if ((panel->state & PANEL_IN_USE) == 0) {
        return;
    }
    TextList_Delete(panel->list);
    memset(panel, 0, sizeof(TraitListPanel));
}

/* 0x0206E4C0 */
void TraitListPanel_DeleteSprites(s16 index)
{
    TraitListPanel *panel = &gTraitListPanels[index];

    if (!(panel->state & PANEL_IN_USE)) {
        return;
    }
    if (panel->flags & DRAW_SUB) {
        Sprite_DeleteSub(panel->title);
    } else {
        Sprite_DeleteMain(panel->title);
    }
}

/* 0x0206E500 */
void TraitListPanel_SetDigimon(s16 index, DigimonData *digimon)
{
    s32 i;
    TraitListPanel *panel = &gTraitListPanels[index];

    if ((panel->state & PANEL_IN_USE) == 0) {
        return;
    }
    panel->state |= PANEL_REDRAW;
    panel->digimon = digimon;
    for (i = 0; i < TRAIT_ROWS; i++) {
        if (Trait_GetRecord(panel->digimon->traits[i]) != 0) {
            panel->nameTexts[i] = Trait_GetName(panel->digimon->traits[i]);
            panel->nameOrder[i] = i;
        } else {
            panel->nameOrder[i] = -1;
        }
    }
}

/* 0x0206E584 every frame */
void TraitListPanel_UpdateAll(void)
{
    Window *window;
    TraitListPanel *panel;
    Sprite *sprite;

    panel = gTraitListPanels;
    if ((gTraitListPanels[0].state & PANEL_IN_USE) == 0) {
        return;
    }
    if (panel->window == NO_WINDOW) {
        if ((panel->flags & DRAW_SUB) != 0) {
            sprite = Sprite_GetSub(panel->title);
            if (sprite != 0) {
                sprite->x = (panel->x + 9) * 8;
                sprite->y = (panel->y - 1) * 8;
            }
        } else {
            sprite = Sprite_GetMain(panel->title);
            if (sprite != 0) {
                sprite->x = (panel->x + 9) * 8;
                sprite->y = (panel->y - 1) * 8;
            }
        }
    } else {
        window = Window_Get(panel->window);
        if ((panel->flags & DRAW_SUB) != 0) {
            sprite = Sprite_GetSub(panel->title);
            if (sprite != 0) {
                sprite->x = (window->x + (panel->x + 9)) * 8;
                sprite->y = (window->y + (panel->y - 1)) * 8;
            }
        } else {
            sprite = Sprite_GetMain(panel->title);
            if (sprite != 0) {
                sprite->x = (window->x + (panel->x + 9)) * 8;
                sprite->y = (window->y + (panel->y - 1)) * 8;
            }
        }
    }
    if ((panel->state & PANEL_REDRAW) != 0) {
        panel->state &= ~PANEL_REDRAW;
        Window_FillText(panel->window, 0, 0, window->width, window->height, 0);
        TextList_Redraw(panel->list);
    }
}

/* Equipment panel. */

/* 0x0206E700 one piece of equipment: kind, name, description, level and family of the Digimon that can wear it */
void EquipPanel_Open(s16 index, void *setup)
{
    EquipPanelSetup *source = setup;
    EquipPanel *panel;
    Equip *equip;
    Window *window;

    panel = &gEquipPanels[index];
    if (panel->state & PANEL_IN_USE) {
        return;
    }
    panel->window = source->window;
    panel->state = PANEL_IN_USE | PANEL_REDRAW;
    panel->x = source->x;
    panel->y = source->y;
    panel->equipId = source->equipId;
    equip = Equip_GetRecord(panel->equipId);
    panel->kindPalette = source->kindPalette;
    panel->familyPalette = source->familyPalette;
    panel->bg = source->bg;
    panel->tile = source->tile;
    panel->font = source->font;
    panel->flags = source->flags;
    panel->tileCount = 174;
    memset(&panel->texts[0], 0, sizeof(Text));
    memset(&panel->texts[1], 0, sizeof(Text));
    memset(&panel->texts[2], 0, sizeof(Text));
    if (panel->window != NO_WINDOW) {
        window = Window_Get(panel->window);
        if (panel->flags & DRAW_SUB) {
            panel->sprites[0] = Sprite_CreateSub(IMAGE_EQUIP_KIND, (window->x + (panel->x + 1)) * 8,
                                                 (window->y + (panel->y + 1)) * 8, panel->kindPalette, 0);
            Sprite_SetAnimSub(panel->sprites[0], Equip_GetIconAnim(panel->equipId), ANIM_FOREVER);
            if (equip == 0) {
                panel->sprites[1] = NO_SPRITE;
                return;
            }
            panel->sprites[1] = Equip_CreateFamilyIconSub(equip->family, (window->x + (panel->x + 7)) * 8,
                                                          (window->y + (panel->y + 14)) * 8,
                                                          source->familyPalette, NEW_SPRITE);
            return;
        }
        panel->sprites[0] = Sprite_CreateMain(IMAGE_EQUIP_KIND, (window->x + (panel->x + 1)) * 8,
                                              (window->y + (panel->y + 1)) * 8, panel->kindPalette, 0);
        Sprite_SetAnimMain(panel->sprites[0], Equip_GetIconAnim(panel->equipId), ANIM_FOREVER);
        if (equip == 0) {
            panel->sprites[1] = NO_SPRITE;
            return;
        }
        panel->sprites[1] = Equip_CreateFamilyIconMain(equip->family, (window->x + (panel->x + 7)) * 8,
                                                       (window->y + (panel->y + 14)) * 8,
                                                       source->familyPalette, NEW_SPRITE);
        return;
    }
    if (panel->flags & DRAW_SUB) {
        panel->sprites[0] = Sprite_CreateSub(IMAGE_EQUIP_KIND, (panel->x + 1) * 8, (panel->y + 10) * 8,
                                             panel->kindPalette, 0);
        Sprite_SetAnimSub(panel->sprites[0], Equip_GetIconAnim(panel->equipId), ANIM_FOREVER);
        if (equip == 0) {
            panel->sprites[1] = NO_SPRITE;
            return;
        }
        panel->sprites[1] = Equip_CreateFamilyIconSub(equip->family, (panel->x + 7) * 8, (panel->y + 14) * 8,
                                                      source->familyPalette, NEW_SPRITE);
        return;
    }
    panel->sprites[0] = Sprite_CreateMain(IMAGE_EQUIP_KIND, (panel->x + 1) * 8, (panel->y + 10) * 8,
                                          panel->kindPalette, 0);
    Sprite_SetAnimMain(panel->sprites[0], Equip_GetIconAnim(panel->equipId), ANIM_FOREVER);
    if (equip == 0) {
        panel->sprites[1] = NO_SPRITE;
        return;
    }
    panel->sprites[1] = Equip_CreateFamilyIconMain(equip->family, (panel->x + 7) * 8, (panel->y + 14) * 8,
                                                   source->familyPalette, NEW_SPRITE);
}

/* 0x0206EA6C animation of IMAGE_EQUIP_KIND for what a Digimon wears; place: 0 weapon, 1 armor, 2 accessory */
s32 Equip_GetWornIconAnim(DigimonData *digimon, s32 place)
{
    BagStack *stack = Bag_GetEquipOf(digimon->id, place);

    if (stack == NULL) {
        return EQUIP_NONE;
    }
    return Equip_GetIconAnim(stack->id);
}

/* 0x0206EA90 animation of IMAGE_EQUIP_KIND for an item */
s32 Equip_GetIconAnim(u16 equipId)
{
    if (equipId >= FIRST_WEAPON && equipId <= LAST_WEAPON) {
        return EQUIP_WEAPON;
    }
    if (equipId >= FIRST_ARMOR_ID && equipId <= LAST_ARMOR) {
        return EQUIP_ARMOR;
    }
    if (equipId >= FIRST_ACCESSORY_ID && equipId <= LAST_ACCESSORY) {
        return EQUIP_ACCESSORY;
    }
    return EQUIP_NONE;
}

/* 0x0206EAD4 */
void EquipPanel_Close(s16 index)
{
    EquipPanel *panel = &gEquipPanels[index];

    if ((panel->state & PANEL_IN_USE) == 0) {
        return;
    }
    if (panel->texts[0].width != 0 && panel->texts[0].height != 0) {
        Text_Free(&panel->texts[0]);
        memset(&panel->texts[0], 0, sizeof(Text));
    }
    if (panel->texts[1].width != 0 && panel->texts[1].height != 0) {
        Text_Free(&panel->texts[1]);
        memset(&panel->texts[1], 0, sizeof(Text));
    }
    if (panel->texts[2].width != 0 && panel->texts[2].height != 0) {
        Text_Free(&panel->texts[2]);
        memset(&panel->texts[2], 0, sizeof(Text));
    }
    memset(panel, 0, sizeof(EquipPanel));
}

/* 0x0206EB8C */
void EquipPanel_DeleteSprites(s16 index)
{
    s32 i;
    EquipPanel *panel = &gEquipPanels[index];

    if ((panel->state & PANEL_IN_USE) == 0) {
        return;
    }
    if (panel->flags & DRAW_SUB) {
        for (i = 0; i < 2; i++) {
            Sprite_DeleteSub(panel->sprites[i]);
        }
    } else {
        for (i = 0; i < 2; i++) {
            Sprite_DeleteMain(panel->sprites[i]);
        }
    }
}

/* 0x0206EBF4 */
void EquipPanel_SetEquip(s16 index, u16 equipId)
{
    EquipPanel *panel = &gEquipPanels[index];

    if ((panel->state & PANEL_IN_USE) != 0) {
        panel->state |= PANEL_REDRAW;
        panel->equipId = equipId;
    }
}

/* 0x0206EC1C every frame; stays empty when equipId is no equipment */
void EquipPanel_UpdateAll(void)
{
    u16 *levelText;
    Sprite *sprite;
    u16 iconAnim;
    Window *window;
    Equip *equip;
    EquipPanel *panel = gEquipPanels;

    if ((gEquipPanels[0].state & PANEL_IN_USE) == 0) {
        return;
    }

    equip = Equip_GetRecord(panel->equipId);
    if (panel->window == NO_WINDOW) {
        if (panel->flags & DRAW_SUB) {
            sprite = Sprite_GetSub(panel->sprites[0]);
        } else {
            sprite = Sprite_GetMain(panel->sprites[0]);
        }
        if (sprite != 0) {
            sprite->x = (panel->x + 1) * 8;
            sprite->y = (panel->y + 1) * 8;
        }
        if (panel->flags & DRAW_SUB) {
            sprite = Sprite_GetSub(panel->sprites[1]);
        } else {
            sprite = Sprite_GetMain(panel->sprites[1]);
        }
        if (sprite != 0) {
            sprite->x = (panel->x + 7) * 8;
            sprite->y = (panel->y + 14) * 8;
        }
    } else {
        window = Window_Get(panel->window);
        if (panel->flags & DRAW_SUB) {
            sprite = Sprite_GetSub(panel->sprites[0]);
        } else {
            sprite = Sprite_GetMain(panel->sprites[0]);
        }
        if (sprite != 0) {
            sprite->x = (window->x + (panel->x + 1)) * 8;
            sprite->y = (window->y + (panel->y + 1)) * 8;
        }
        if (panel->flags & DRAW_SUB) {
            sprite = Sprite_GetSub(panel->sprites[1]);
        } else {
            sprite = Sprite_GetMain(panel->sprites[1]);
        }
        if (sprite != 0) {
            sprite->x = (window->x + (panel->x + 7)) * 8;
            sprite->y = (window->y + (panel->y + 14)) * 8;
        }
    }

    if ((panel->state & PANEL_REDRAW) == 0) {
        return;
    }
    panel->state &= ~PANEL_REDRAW;
    Window_FillText(panel->window, 0, 0, window->width, window->height, 0);

    if (equip == 0) {
        Window_Redraw(panel->window);
        if (panel->flags & DRAW_SUB) {
            Sprite_AddFlagsSub(panel->sprites[0], SPRITE_HIDDEN);
            Sprite_AddFlagsSub(panel->sprites[1], SPRITE_HIDDEN);
        } else {
            Sprite_AddFlagsMain(panel->sprites[0], SPRITE_HIDDEN);
            Sprite_AddFlagsMain(panel->sprites[1], SPRITE_HIDDEN);
        }
        return;
    }
    if (panel->flags & DRAW_SUB) {
        Sprite_ClearFlagsSub(panel->sprites[0], SPRITE_HIDDEN);
        Sprite_ClearFlagsSub(panel->sprites[1], SPRITE_HIDDEN);
    } else {
        Sprite_ClearFlagsMain(panel->sprites[0], SPRITE_HIDDEN);
        Sprite_ClearFlagsMain(panel->sprites[1], SPRITE_HIDDEN);
    }

    iconAnim = (u16)Equip_GetIconAnim(panel->equipId);
    if (panel->flags & DRAW_SUB) {
        Sprite_SetAnimSub(panel->sprites[0], iconAnim, ANIM_FOREVER);
    } else {
        Sprite_SetAnimMain(panel->sprites[0], iconAnim, ANIM_FOREVER);
    }

    Window_DrawText(panel->window, panel->x + 3, panel->y + 1, 9, 2,
                    Item_GetName(panel->equipId),
                    panel->tile + 1 + ABSOLUTE_TILE, panel->font, panel->flags | DRAW_WHITE);

    Window_DrawText(panel->window, panel->x + 1, panel->y + 4, 13, 10,
                    Item_GetDescription(panel->equipId),
                    panel->tile + 19 + ABSOLUTE_TILE, panel->font, panel->flags | DRAW_WHITE);

    if (panel->texts[2].width != 0 && panel->texts[2].height != 0) {
        Text_Free(&panel->texts[2]);
        memset(&panel->texts[2], 0, sizeof(Text));
    }
    levelText = Video_AllocForFrame(14 * sizeof(u16));

    if (panel->sprites[1] == NO_SPRITE) {
        if (panel->flags & DRAW_SUB) {
            panel->sprites[1] = Equip_CreateFamilyIconSub(equip->family,
                                                   (window->x + (panel->x + 7)) * 8,
                                                   (window->y + (panel->y + 14)) * 8,
                                                   panel->familyPalette, NEW_SPRITE);
        } else {
            panel->sprites[1] = Equip_CreateFamilyIconMain(equip->family,
                                                   (window->x + (panel->x + 7)) * 8,
                                                   (window->y + (panel->y + 14)) * 8,
                                                   panel->familyPalette, NEW_SPRITE);
        }
    } else {
        u8 family = equip->family;

        if (panel->flags & DRAW_SUB) {
            Equip_SetFamilyIconSub(family, panel->sprites[1]);
        } else {
            Equip_SetFamilyIconMain(family, panel->sprites[1]);
        }
    }

    levelText[0] = LETTER_L;
    levelText[1] = LETTER_V;
    Text_FromNumber(equip->level, 2, levelText + 2, 0);
    levelText[4] = LETTER_TILDE;
    levelText[5] = LETTER_SLASH;
    levelText[6] = LETTER_END;
    Window_DrawText(panel->window, panel->x + 1, panel->y + 14, 13, 2, levelText,
                    panel->tile + 149 + ABSOLUTE_TILE, FONT_00, panel->flags | DRAW_WHITE);
}

/* The three pieces a Digimon wears. */

/* 0x0206F0DC */
void WornEquipPanel_Open(s16 index, void *setup)
{
    WornEquipPanelSetup *source = setup;
    s32 i;
    WornEquipPanel *panel = &gWornEquipPanels[index];
    Window *window;

    if (panel->state & PANEL_IN_USE) {
        return;
    }
    panel->window = source->window;
    panel->state = PANEL_IN_USE | PANEL_REDRAW;
    panel->x = source->x;
    panel->y = source->y;
    panel->digimon = source->digimon;
    panel->palette = source->palette;
    panel->unreadPalette = source->unreadPalette;
    panel->bg = source->bg;
    panel->tile = source->tile;
    panel->font = source->font;
    panel->flags = source->flags;
    panel->tileCount = 78;

    if (panel->window != NO_WINDOW) {
        window = Window_Get(panel->window);
        if (panel->flags & DRAW_SUB) {
            panel->title = Sprite_CreateSub(IMAGE_LIST_TITLE, (window->x + (panel->x + 9)) * 8,
                                            (window->y + (panel->y - 1)) * 8, panel->palette, 0);
            Sprite_SetAnimSub(panel->title, 1, ANIM_FOREVER);
            for (i = 0; i < 3; i++) {
                panel->kindIcons[i] = Sprite_CreateSub(IMAGE_EQUIP_KIND, (window->x + (panel->x + 1)) * 8,
                                                       (window->y + (panel->y + 1 + i * 2)) * 8, panel->palette, 0);
                Sprite_SetAnimSub(panel->kindIcons[i], Equip_GetWornIconAnim(panel->digimon, i), ANIM_FOREVER);
                panel->emptyIcons[i] = Sprite_CreateSub(IMAGE_EQUIP_KIND, (window->x + (panel->x + 1)) * 8,
                                                        (window->y + (panel->y + 1 + i * 2)) * 8, panel->palette, 0);
                Sprite_SetAnimSub(panel->emptyIcons[i], EQUIP_NONE, ANIM_FOREVER);
            }
        } else {
            panel->title = Sprite_CreateMain(IMAGE_LIST_TITLE, (window->x + (panel->x + 9)) * 8,
                                             (window->y + (panel->y - 1)) * 8, panel->palette, 0);
            Sprite_SetAnimMain(panel->title, 1, ANIM_FOREVER);
            for (i = 0; i < 3; i++) {
                panel->kindIcons[i] = Sprite_CreateMain(IMAGE_EQUIP_KIND, (window->x + (panel->x + 1)) * 8,
                                                        (window->y + (panel->y + 1 + i * 2)) * 8, panel->palette, 0);
                Sprite_SetAnimMain(panel->kindIcons[i], Equip_GetWornIconAnim(panel->digimon, i), ANIM_FOREVER);
                panel->emptyIcons[i] = Sprite_CreateMain(IMAGE_EQUIP_KIND, (window->x + (panel->x + 1)) * 8,
                                                         (window->y + (panel->y + 1 + i * 2)) * 8, panel->palette, 0);
                Sprite_SetAnimMain(panel->emptyIcons[i], EQUIP_NONE, ANIM_FOREVER);
            }
        }
    } else {
        if (panel->flags & DRAW_SUB) {
            panel->title = Sprite_CreateSub(IMAGE_LIST_TITLE, (panel->x + 9) * 8, (panel->y - 1) * 8,
                                            panel->palette, 0);
            Sprite_SetAnimSub(panel->title, 1, ANIM_FOREVER);
            for (i = 0; i < 3; i++) {
                panel->kindIcons[i] = Sprite_CreateSub(IMAGE_EQUIP_KIND, (panel->x + 1) * 8,
                                                       (panel->y + 1 + i * 2) * 8, panel->palette, 0);
                Sprite_SetAnimSub(panel->kindIcons[i], Equip_GetWornIconAnim(panel->digimon, i), ANIM_FOREVER);
                panel->emptyIcons[i] = Sprite_CreateSub(IMAGE_EQUIP_KIND, (panel->x + 1) * 8,
                                                        (panel->y + 1 + i * 2) * 8, panel->palette, 0);
                Sprite_SetAnimSub(panel->emptyIcons[i], EQUIP_NONE, ANIM_FOREVER);
            }
        } else {
            panel->title = Sprite_CreateMain(IMAGE_LIST_TITLE, (panel->x + 9) * 8, (panel->y - 1) * 8,
                                             panel->palette, 0);
            Sprite_SetAnimMain(panel->title, 1, ANIM_FOREVER);
            for (i = 0; i < 3; i++) {
                panel->kindIcons[i] = Sprite_CreateMain(IMAGE_EQUIP_KIND, (panel->x + 1) * 8,
                                                        (panel->y + 1 + i * 2) * 8, panel->palette, 0);
                Sprite_SetAnimMain(panel->kindIcons[i], Equip_GetWornIconAnim(panel->digimon, i), ANIM_FOREVER);
                panel->emptyIcons[i] = Sprite_CreateMain(IMAGE_EQUIP_KIND, (panel->x + 1) * 8,
                                                         (panel->y + 1 + i * 2) * 8, panel->palette, 0);
                Sprite_SetAnimMain(panel->emptyIcons[i], EQUIP_NONE, ANIM_FOREVER);
            }
        }
    }
}

/* 0x0206F5C8 */
void WornEquipPanel_Close(s16 index)
{
    WornEquipPanel *panel = &gWornEquipPanels[index];

    if ((panel->state & PANEL_IN_USE) != 0) {
        memset(panel, 0, sizeof(WornEquipPanel));
    }
}

/* 0x0206F5F4 */
void WornEquipPanel_DeleteSprites(s16 index)
{
    WornEquipPanel *panel = &gWornEquipPanels[index];
    s32 i;

    if ((panel->state & PANEL_IN_USE) == 0) {
        return;
    }
    if (panel->flags & DRAW_SUB) {
        Sprite_DeleteSub(panel->title);
        for (i = 0; i < 3; i++) {
            Sprite_DeleteSub(panel->kindIcons[i]);
            Sprite_DeleteSub(panel->emptyIcons[i]);
        }
    } else {
        Sprite_DeleteMain(panel->title);
        for (i = 0; i < 3; i++) {
            Sprite_DeleteMain(panel->kindIcons[i]);
            Sprite_DeleteMain(panel->emptyIcons[i]);
        }
    }
}

/* 0x0206F680 */
void WornEquipPanel_SetDigimon(s16 index, DigimonData *digimon)
{
    WornEquipPanel *panel = &gWornEquipPanels[index];

    if ((panel->state & PANEL_IN_USE) != 0) {
        panel->state |= PANEL_REDRAW;
        panel->digimon = digimon;
    }
}

/* 0x0206F6A8 every frame: name and level of weapon, armor and accessory, in this order; "LV--" where there is none */
void WornEquipPanel_UpdateAll(void)
{
    WornEquipPanel *panel = gWornEquipPanels;
    Window *window;
    Sprite *sprite;
    Equip *equip;
    s32 equipId;
    u16 *name;
    s32 i;
    s32 row;                /* tiles from the first one */
    u16 levelText[32];

    if ((gWornEquipPanels[0].state & PANEL_IN_USE) == 0) {
        return;
    }
    if (panel->window == NO_WINDOW) {
        if (panel->flags & DRAW_SUB) {
            sprite = Sprite_GetSub(panel->title);
            if (sprite != 0) {
                sprite->x = (panel->x + 9) * 8;
                sprite->y = (panel->y - 1) * 8;
            }
            for (i = 0; i < 3; i++) {
                row = i * 2;
                sprite = Sprite_GetSub(panel->kindIcons[i]);
                if (sprite != 0) {
                    sprite->x = (panel->x + 1) * 8;
                    sprite->y = (panel->y + 1 + row) * 8;
                }
                sprite = Sprite_GetSub(panel->emptyIcons[i]);
                if (sprite != 0) {
                    sprite->x = (panel->x + 1) * 8;
                    sprite->y = (panel->y + 1 + row) * 8;
                }
                Sprite_SetAnimSub(panel->kindIcons[i], Equip_GetWornIconAnim(panel->digimon, i), ANIM_FOREVER);
            }
        } else {
            sprite = Sprite_GetMain(panel->title);
            if (sprite != 0) {
                sprite->x = (panel->x + 9) * 8;
                sprite->y = (panel->y - 1) * 8;
            }
            for (i = 0; i < 3; i++) {
                row = i * 2;
                sprite = Sprite_GetSub(panel->kindIcons[i]); /* the original takes the sub screen here and below */
                if (sprite != 0) {
                    sprite->x = (panel->x + 1) * 8;
                    sprite->y = (panel->y + 1 + row) * 8;
                }
                sprite = Sprite_GetSub(panel->emptyIcons[i]);
                if (sprite != 0) {
                    sprite->x = (panel->x + 1) * 8;
                    sprite->y = (panel->y + 1 + row) * 8;
                }
                Sprite_SetAnimMain(panel->kindIcons[i], Equip_GetWornIconAnim(panel->digimon, i), ANIM_FOREVER);
            }
        }
    } else {
        window = Window_Get(panel->window);
        if (panel->flags & DRAW_SUB) {
            sprite = Sprite_GetSub(panel->title);
            if (sprite != 0) {
                sprite->x = (window->x + (panel->x + 9)) * 8;
                sprite->y = (window->y + (panel->y - 1)) * 8;
            }
            for (i = 0; i < 3; i++) {
                row = i * 2;
                sprite = Sprite_GetSub(panel->kindIcons[i]);
                if (sprite != 0) {
                    sprite->x = (window->x + (panel->x + 1)) * 8;
                    sprite->y = (window->y + (panel->y + 1 + row)) * 8;
                }
                sprite = Sprite_GetSub(panel->emptyIcons[i]);
                if (sprite != 0) {
                    sprite->x = (window->x + (panel->x + 1)) * 8;
                    sprite->y = (window->y + (panel->y + 1 + row)) * 8;
                }
                Sprite_SetAnimSub(panel->kindIcons[i], Equip_GetWornIconAnim(panel->digimon, i), ANIM_FOREVER);
            }
        } else {
            sprite = Sprite_GetMain(panel->title);
            if (sprite != 0) {
                sprite->x = (window->x + (panel->x + 9)) * 8;
                sprite->y = (window->y + (panel->y - 1)) * 8;
            }
            for (i = 0; i < 3; i++) {
                row = i * 2;
                sprite = Sprite_GetMain(panel->kindIcons[i]);
                if (sprite != 0) {
                    sprite->x = (window->x + (panel->x + 1)) * 8;
                    sprite->y = (window->y + (panel->y + 1 + row)) * 8;
                }
                sprite = Sprite_GetMain(panel->emptyIcons[i]);
                if (sprite != 0) {
                    sprite->x = (window->x + (panel->x + 1)) * 8;
                    sprite->y = (window->y + (panel->y + 1 + row)) * 8;
                }
                Sprite_SetAnimMain(panel->kindIcons[i], Equip_GetWornIconAnim(panel->digimon, i), ANIM_FOREVER);
            }
        }
    }

    if ((panel->state & PANEL_REDRAW) == 0) {
        return;
    }
    panel->state &= ~PANEL_REDRAW;
    Window_FillText(panel->window, 0, 0, window->width, window->height, 0);
    Window_Redraw(panel->window);

    /* weapon */
    equipId = Bag_GetEquipKindOf(panel->digimon->id, 0);
    if (equipId != NONE) {
        name = Item_GetName(equipId);
        if (name != 0) {
            equip = Equip_GetRecord(equipId);
            Window_DrawText(panel->window, panel->x + 3, panel->y + 1, 9, 2, name, panel->tile + 1 + ABSOLUTE_TILE,
                            panel->font, panel->flags | DRAW_WHITE);
            levelText[0] = LETTER_L;
            levelText[1] = LETTER_V;
            Text_FromNumber(equip->level, 2, &levelText[2], 0);
            Window_DrawText(panel->window, panel->x + 12, panel->y + 1, 4, 2, levelText,
                            panel->tile + 55 + ABSOLUTE_TILE, FONT_N, panel->flags | (DRAW_WHITE | DRAW_FIXED_WIDTH));
        }
    } else {
        Window_DrawText(panel->window, panel->x + 3, panel->y + 1, 9, 2, Text_GetSystemText(SYSTEM_TEXT_NO_EQUIPMENT),
                        panel->tile + 1 + ABSOLUTE_TILE, panel->font, panel->flags | DRAW_WHITE);
        levelText[0] = LETTER_L;
        levelText[1] = LETTER_V;
        levelText[3] = LETTER_MINUS;
        levelText[2] = LETTER_MINUS;
        levelText[4] = LETTER_END;
        Window_DrawText(panel->window, panel->x + 12, panel->y + 1, 4, 2, levelText,
                        panel->tile + 55 + ABSOLUTE_TILE, FONT_N, panel->flags | (DRAW_WHITE | DRAW_FIXED_WIDTH));
    }

    /* armor */
    equipId = Bag_GetEquipKindOf(panel->digimon->id, 1);
    if (equipId != NONE) {
        name = Item_GetName(equipId);
        if (name != 0) {
            equip = Equip_GetRecord(equipId);
            Window_DrawText(panel->window, panel->x + 3, panel->y + 3, 9, 2, name, panel->tile + 19 + ABSOLUTE_TILE,
                            panel->font, panel->flags | DRAW_WHITE);
            levelText[0] = LETTER_L;
            levelText[1] = LETTER_V;
            Text_FromNumber(equip->level, 2, &levelText[2], 0);
            Window_DrawText(panel->window, panel->x + 12, panel->y + 3, 4, 2, levelText,
                            panel->tile + 63 + ABSOLUTE_TILE, FONT_N, panel->flags | (DRAW_WHITE | DRAW_FIXED_WIDTH));
        }
    } else {
        Window_DrawText(panel->window, panel->x + 3, panel->y + 3, 9, 2, Text_GetSystemText(SYSTEM_TEXT_NO_EQUIPMENT),
                        panel->tile + 19 + ABSOLUTE_TILE, panel->font, panel->flags | DRAW_WHITE);
        levelText[0] = LETTER_L;
        levelText[1] = LETTER_V;
        levelText[3] = LETTER_MINUS;
        levelText[2] = LETTER_MINUS;
        levelText[4] = LETTER_END;
        Window_DrawText(panel->window, panel->x + 12, panel->y + 3, 4, 2, levelText,
                        panel->tile + 63 + ABSOLUTE_TILE, FONT_N, panel->flags | (DRAW_WHITE | DRAW_FIXED_WIDTH));
    }

    /* accessory */
    equipId = Bag_GetEquipKindOf(panel->digimon->id, 2);
    if (equipId != NONE) {
        name = Item_GetName(equipId);
        if (name == 0) {
            return;
        }
        equip = Equip_GetRecord(equipId);
        Window_DrawText(panel->window, panel->x + 3, panel->y + 5, 9, 2, name, panel->tile + 37 + ABSOLUTE_TILE,
                        panel->font, panel->flags | DRAW_WHITE);
        levelText[0] = LETTER_L;
        levelText[1] = LETTER_V;
        Text_FromNumber(equip->level, 2, &levelText[2], 0);
        Window_DrawText(panel->window, panel->x + 12, panel->y + 5, 4, 2, levelText,
                        panel->tile + 71 + ABSOLUTE_TILE, FONT_N, panel->flags | (DRAW_WHITE | DRAW_FIXED_WIDTH));
    } else {
        Window_DrawText(panel->window, panel->x + 3, panel->y + 5, 9, 2, Text_GetSystemText(SYSTEM_TEXT_NO_EQUIPMENT),
                        panel->tile + 37 + ABSOLUTE_TILE, panel->font, panel->flags | DRAW_WHITE);
        levelText[0] = LETTER_L;
        levelText[1] = LETTER_V;
        levelText[3] = LETTER_MINUS;
        levelText[2] = LETTER_MINUS;
        levelText[4] = LETTER_END;
        Window_DrawText(panel->window, panel->x + 12, panel->y + 5, 4, 2, levelText,
                        panel->tile + 71 + ABSOLUTE_TILE, FONT_N, panel->flags | (DRAW_WHITE | DRAW_FIXED_WIDTH));
    }
}

/* Item panel. */

/* 0x020700D8 one item: name, range, description. Does not open when itemId is no item. */
void ItemPanel_Open(s16 index, void *setup)
{
    ItemPanelSetup *source = setup;
    ItemPanel *panel;
    Window *window;

    panel = &gItemPanels[index];
    if (panel->state & PANEL_IN_USE) {
        return;
    }
    if (Item_GetRecord(source->itemId) == 0) {
        return;
    }
    panel->itemId = source->itemId;
    panel->window = source->window;
    panel->state = PANEL_IN_USE | PANEL_REDRAW;
    panel->x = source->x;
    panel->y = source->y;
    panel->nameX = source->nameX;
    panel->nameY = source->nameY;
    panel->rangeLabelPalette = source->rangeLabelPalette;
    panel->iconPalette = source->iconPalette;
    panel->rangePalette = source->rangePalette;
    panel->bg = source->bg;
    panel->tile = source->tile;
    panel->font = source->font;
    panel->flags = source->flags;
    panel->tileCount = 126;
    memset(&panel->texts[0], 0, sizeof(Text));
    memset(&panel->texts[1], 0, sizeof(Text));
    if (panel->window != NO_WINDOW) {
        window = Window_Get(panel->window);
        if (panel->flags & DRAW_SUB) {
            panel->rangeLabel = Sprite_CreateSub(IMAGE_RANGE_LABEL, (window->x + panel->x) * 8,
                                                 (window->y + (panel->y - 1)) * 8, panel->rangeLabelPalette, 0);
            panel->icon = Sprite_CreateSub(IMAGE_BAG_ITEM, (window->x + panel->x) * 8,
                                           (window->y + (panel->y - 6)) * 8, panel->iconPalette, 0);
            panel->rangeDots = Sprite_CreateSub(IMAGE_RANGE_DOTS, (window->x + (panel->x + 4)) * 8,
                                                (window->y + (panel->y - 3)) * 8, panel->rangePalette, 0);
            return;
        }
        panel->rangeLabel = Sprite_CreateMain(IMAGE_RANGE_LABEL, (window->x + panel->x) * 8,
                                              (window->y + (panel->y - 1)) * 8, panel->rangeLabelPalette, 0);
        panel->icon = Sprite_CreateMain(IMAGE_BAG_ITEM, (window->x + panel->x) * 8,
                                        (window->y + (panel->y - 6)) * 8, panel->iconPalette, 0);
        panel->rangeDots = Sprite_CreateMain(IMAGE_RANGE_DOTS, (window->x + (panel->x + 4)) * 8,
                                             (window->y + (panel->y - 3)) * 8, panel->rangePalette, 0);
        return;
    }
    if (panel->flags & DRAW_SUB) {
        panel->rangeLabel = Sprite_CreateSub(IMAGE_RANGE_LABEL, panel->x * 8, (panel->y - 1) * 8,
                                             panel->rangeLabelPalette, 0);
        panel->icon = Sprite_CreateSub(IMAGE_BAG_ITEM, panel->x * 8, (panel->y - 6) * 8, panel->iconPalette, 0);
        panel->rangeDots = Sprite_CreateSub(IMAGE_RANGE_DOTS, (panel->x + 4) * 8, (panel->y - 3) * 8,
                                            panel->rangePalette, 0);
        return;
    }
    panel->rangeLabel = Sprite_CreateMain(IMAGE_RANGE_LABEL, panel->x * 8, (panel->y - 1) * 8,
                                          panel->rangeLabelPalette, 0);
    panel->icon = Sprite_CreateMain(IMAGE_BAG_ITEM, panel->x * 8, (panel->y - 6) * 8, panel->iconPalette, 0);
    panel->rangeDots = Sprite_CreateMain(IMAGE_RANGE_DOTS, (panel->x + 4) * 8, (panel->y - 3) * 8,
                                         panel->rangePalette, 0);
}

/* 0x0207045C */
void ItemPanel_Close(s16 index)
{
    ItemPanel *panel = &gItemPanels[index];

    if (!(panel->state & PANEL_IN_USE)) {
        return;
    }
    if (panel->texts[0].width != 0 && panel->texts[0].height != 0) {
        Text_Free(&panel->texts[0]);
        memset(&panel->texts[0], 0, sizeof(Text));
    }
    if (panel->texts[1].width != 0 && panel->texts[1].height != 0) {
        Text_Free(&panel->texts[1]);
        memset(&panel->texts[1], 0, sizeof(Text));
    }
    memset(panel, 0, sizeof(ItemPanel));
}

/* 0x020704E8 */
void ItemPanel_DeleteSprites(s16 index)
{
    ItemPanel *panel = &gItemPanels[index];

    if ((panel->state & PANEL_IN_USE) == 0) {
        return;
    }
    if ((panel->flags & DRAW_SUB) != 0) {
        Sprite_DeleteSub(panel->rangeLabel);
        Sprite_DeleteSub(panel->icon);
        Sprite_DeleteSub(panel->rangeDots);
    } else {
        Sprite_DeleteMain(panel->rangeLabel);
        Sprite_DeleteMain(panel->icon);
        Sprite_DeleteMain(panel->rangeDots);
    }
}

/* 0x02070548 */
void ItemPanel_SetItem(s16 index, u16 itemId)
{
    ItemPanel *panel = &gItemPanels[index];

    if ((panel->state & PANEL_IN_USE) != 0) {
        panel->state |= PANEL_REDRAW;
        panel->itemId = itemId;
    }
}

/* 0x02070570 every frame */
void ItemPanel_UpdateAll(void)
{
    Window *window;
    u16 *shownColors;
    u16 *letters;
    Sprite *sprite;
    Item *item;
    ItemPanel *panel = gItemPanels;

    if (!(gItemPanels[0].state & PANEL_IN_USE)) {
        return;
    }
    item = Item_GetRecord(panel->itemId);

    if (panel->window == NO_WINDOW) {
        if (panel->flags & DRAW_SUB) {
            sprite = Sprite_GetSub(panel->rangeLabel);
        } else {
            sprite = Sprite_GetMain(panel->rangeLabel);
        }
        if (sprite != 0) {
            sprite->x = panel->x * 8;
            sprite->y = (panel->y - 1) * 8;
        }
        if (panel->flags & DRAW_SUB) {
            sprite = Sprite_GetSub(panel->icon);
        } else {
            sprite = Sprite_GetMain(panel->icon);
        }
        if (sprite != 0) {
            sprite->x = panel->x * 8;
            sprite->y = (panel->y - 6) * 8;
        }
        if (panel->flags & DRAW_SUB) {
            sprite = Sprite_GetSub(panel->rangeDots);
        } else {
            sprite = Sprite_GetMain(panel->rangeDots);
        }
        if (sprite != 0) {
            sprite->x = (panel->x + 4) * 8;
            sprite->y = (panel->y - 3) * 8;
        }
    } else {
        window = Window_Get(panel->window);
        if (panel->flags & DRAW_SUB) {
            sprite = Sprite_GetSub(panel->rangeLabel);
        } else {
            sprite = Sprite_GetMain(panel->rangeLabel);
        }
        if (sprite != 0) {
            sprite->x = (window->x + panel->x) * 8;
            sprite->y = (window->y + (panel->y - 1)) * 8;
        }
        if (panel->flags & DRAW_SUB) {
            sprite = Sprite_GetSub(panel->icon);
        } else {
            sprite = Sprite_GetMain(panel->icon);
        }
        if (sprite != 0) {
            sprite->x = (window->x + panel->x) * 8;
            sprite->y = (window->y + (panel->y - 6)) * 8;
        }
        if (panel->flags & DRAW_SUB) {
            sprite = Sprite_GetSub(panel->rangeDots);
        } else {
            sprite = Sprite_GetMain(panel->rangeDots);
        }
        if (sprite != 0) {
            sprite->x = (window->x + (panel->x + 4)) * 8;
            sprite->y = (window->y + (panel->y - 3)) * 8;
        }
    }

    if (!(panel->state & PANEL_REDRAW)) {
        return;
    }
    panel->state &= ~PANEL_REDRAW;

    /* all dots dark again, then light those of the item */
    if (panel->flags & DRAW_SUB) {
        shownColors = Palette_GetShownSub(panel->rangePalette * 16 + COLORS_OBJ);
        MIi_CpuCopy16(Palette_GetLoadedSub(panel->rangePalette * 16 + COLORS_OBJ), shownColors, 16 * sizeof(u16));
        RangeDots_SetColors(item->fixed, item->zone1, item->zone2, item->zone3, item->zone4, item->zone5,
                            panel->rangePalette, 1);
    } else {
        shownColors = Palette_GetShownMain(panel->rangePalette * 16 + COLORS_OBJ);
        MIi_CpuCopy16(Palette_GetLoadedMain(panel->rangePalette * 16 + COLORS_OBJ), shownColors, 16 * sizeof(u16));
        RangeDots_SetColors(item->fixed, item->zone1, item->zone2, item->zone3, item->zone4, item->zone5,
                            panel->rangePalette, 0);
    }

    Window_FillText(panel->window, panel->nameX, panel->nameY, 8, 2, 0);
    Window_FillText(panel->window, panel->x, panel->y, 13, 8, 0);
    Text_StartWhite();

    if (panel->texts[0].width != 0 && panel->texts[0].height != 0) {
        Text_Free(&panel->texts[0]);
        memset(&panel->texts[0], 0, sizeof(Text));
    }
    letters = Item_GetName(panel->itemId);
    panel->texts[0].bg = panel->bg;
    panel->texts[0].tile = panel->tile + 1;
    panel->texts[0].font = panel->font;
    panel->texts[0].width = 11;
    panel->texts[0].height = 2;
    panel->texts[0].buffer = Video_AllocForFrame(11 * 2 * TILE_BYTES_16);
    panel->texts[0].map = Video_AllocForFrame(11 * 2 * sizeof(u16));
    panel->texts[0].flags = panel->flags;
    Text_Init(&panel->texts[0]);
    Text_Draw(&panel->texts[0], letters, 0, TEXT_NO_LIMIT);
    Text_ShowInWindow(&panel->texts[0], panel->nameX, panel->nameY, panel->window);

    if (panel->texts[1].width != 0 && panel->texts[1].height != 0) {
        Text_Free(&panel->texts[1]);
        memset(&panel->texts[1], 0, sizeof(Text));
    }
    letters = Item_GetDescription(panel->itemId);
    panel->texts[1].bg = panel->bg;
    panel->texts[1].tile = panel->tile + 23;
    panel->texts[1].font = panel->font;
    panel->texts[1].width = 13;
    panel->texts[1].height = 8;
    panel->texts[1].buffer = Video_AllocForFrame(13 * 8 * TILE_BYTES_16);
    panel->texts[1].map = Video_AllocForFrame(13 * 8 * sizeof(u16));
    panel->texts[1].flags = panel->flags;
    Text_Init(&panel->texts[1]);
    Text_Draw(&panel->texts[1], letters, 0, TEXT_NO_LIMIT);
    Text_ShowInWindow(&panel->texts[1], panel->x, panel->y, panel->window);

    Text_EndWhite();
}

/* List of the items in the bag. */

/* 0x02070A90 six rows with name, number and range */
void ItemListPanel_Open(s16 index, void *setup)
{
    ItemListPanelSetup *source = setup;
    s32 i;
    ItemListPanel *panel = &gItemListPanels[index];
    Window *window;
    TextListSetup listSetup;
    s32 visible;

    if (panel->state & PANEL_IN_USE) {
        return;
    }
    panel->window = source->window;
    panel->state = PANEL_IN_USE | PANEL_REDRAW;
    panel->x = source->x;
    panel->y = source->y;
    panel->iconPalette = source->iconPalette;
    for (i = 0; i < SHOWN_ROWS; i++) {
        panel->rangePalettes[i] = source->rangePalettes[i];
    }
    panel->bg = source->bg;
    panel->tile = source->tile;
    panel->font = source->font;
    panel->flags = source->flags;
    panel->tileCount = 132;
    panel->first = source->first;

    for (i = 0; i < ITEM_KINDS; i++) {
        panel->nameTexts[i] = Item_GetName(i + FIRST_ITEM);
    }
    panel->count = Bag_ListStacks(panel->items, gSaveData.itemStacks);
    visible = SHOWN_ROWS;
    if (panel->count < SHOWN_ROWS) {
        visible = panel->count;
    }
    for (i = 0; i < visible; i++) {
        panel->countTexts[i] = Bag_GetCountText(panel->items[panel->first + i] + FIRST_ITEM);
        panel->countOrder[i] = i;
    }

    if (panel->window != NO_WINDOW) {
        window = Window_Get(panel->window);
        if (panel->flags & DRAW_SUB) {
            for (i = 0; i < visible; i++) {
                panel->icons[i] = Sprite_CreateSub(IMAGE_BAG_ITEM, (window->x + (panel->x + 2)) * 8,
                                                   (window->y + (panel->y + 1 + i * 2)) * 8, panel->iconPalette, 0);
                panel->rangeDots[i] = Sprite_CreateSub(IMAGE_RANGE_DOTS, (window->x + (panel->x + 20)) * 8,
                                                       (window->y + (panel->y + 1 + i * 2)) * 8,
                                                       panel->rangePalettes[i], 0);
            }
        } else {
            for (i = 0; i < visible; i++) {
                panel->icons[i] = Sprite_CreateMain(IMAGE_BAG_ITEM, (window->x + (panel->x + 2)) * 8,
                                                    (window->y + (panel->y + 1 + i * 2)) * 8, panel->iconPalette, 0);
                panel->rangeDots[i] = Sprite_CreateMain(IMAGE_RANGE_DOTS, (window->x + (panel->x + 20)) * 8,
                                                        (window->y + (panel->y + 1 + i * 2)) * 8,
                                                        panel->rangePalettes[i], 0);
            }
        }
    } else {
        if (panel->flags & DRAW_SUB) {
            for (i = 0; i < visible; i++) {
                panel->icons[i] = Sprite_CreateSub(IMAGE_BAG_ITEM, (panel->x + 2) * 8, (panel->y + 1 + i * 2) * 8,
                                                   panel->iconPalette, 0);
                panel->rangeDots[i] = Sprite_CreateSub(IMAGE_RANGE_DOTS, (panel->x + 20) * 8,
                                                       (panel->y + 1 + i * 2) * 8, panel->rangePalettes[i], 0);
            }
        } else {
            /* the original calls the sub-screen function here too */
            for (i = 0; i < visible; i++) {
                panel->icons[i] = Sprite_CreateSub(IMAGE_BAG_ITEM, (panel->x + 2) * 8, (panel->y + 1 + i * 2) * 8,
                                                   panel->iconPalette, 0);
                panel->rangeDots[i] = Sprite_CreateSub(IMAGE_RANGE_DOTS, (panel->x + 20) * 8,
                                                       (panel->y + 1 + i * 2) * 8, panel->rangePalettes[i], 0);
            }
        }
    }

    listSetup.texts = panel->nameTexts;
    listSetup.order = panel->items;
    listSetup.bg = panel->bg;
    listSetup.width = 11;
    listSetup.tile = panel->tile;
    listSetup.font = panel->font;
    listSetup.unusedE = -1;
    listSetup.visible = visible;
    listSetup.total = ITEM_KINDS;
    listSetup.places = sItemNamePlaces;
    listSetup.flags = panel->flags;
    listSetup.isWhite = 1;
    listSetup.first = panel->first;
    listSetup.lines = panel->nameRows;
    listSetup.window = source->window;
    for (i = 0; i < 8; i++) {
        listSetup.rowColors[i] = 0;
    }
    panel->nameList = TextList_Create(&listSetup);

    listSetup.texts = panel->countTexts;
    listSetup.order = panel->countOrder;
    listSetup.bg = panel->bg;
    listSetup.width = 3;
    listSetup.tile = panel->tile + 132;
    listSetup.font = panel->font;
    listSetup.unusedE = -1;
    listSetup.visible = visible;
    listSetup.total = (panel->count < SHOWN_ROWS) ? SHOWN_ROWS : visible;
    listSetup.places = sItemCountPlaces;
    listSetup.flags = panel->flags | DRAW_FIXED_WIDTH;
    listSetup.isWhite = 1;
    listSetup.first = 0;
    listSetup.lines = panel->countRows;
    listSetup.window = source->window;
    for (i = 0; i < 8; i++) {
        listSetup.rowColors[i] = 0;
    }
    panel->countList = TextList_Create(&listSetup);
}

/* 0x0207100C */
void ItemListPanel_Close(s16 index)
{
    ItemListPanel *panel = &gItemListPanels[index];

    if ((panel->state & PANEL_IN_USE) == 0) {
        return;
    }
    TextList_Delete(panel->nameList);
    TextList_Delete(panel->countList);
    memset(panel, 0, sizeof(ItemListPanel));
}

/* 0x02071050 all six rows, also those that had no sprites because the bag held fewer kinds (their numbers are 0 then) */
void ItemListPanel_DeleteSprites(s16 index)
{
    ItemListPanel *panel = &gItemListPanels[index];
    s32 i;

    if ((panel->state & PANEL_IN_USE) == 0) {
        return;
    }
    if (panel->flags & DRAW_SUB) {
        for (i = 0; i < SHOWN_ROWS; i++) {
            Sprite_DeleteSub(panel->icons[i]);
            Sprite_DeleteSub(panel->rangeDots[i]);
        }
    } else {
        for (i = 0; i < SHOWN_ROWS; i++) {
            Sprite_DeleteMain(panel->icons[i]);
            Sprite_DeleteMain(panel->rangeDots[i]);
        }
    }
}

/* 0x020710D0 reads the bag again and shows it from row `first` on; the three kinds do the same */
void ItemListPanel_Refresh(s16 index, s32 kind, s32 first)
{
    s32 i;
    s32 visible;
    ItemListPanel *panel = &gItemListPanels[index];

    if ((panel->state & PANEL_IN_USE) == 0) {
        return;
    }
    panel->state |= PANEL_REDRAW;
    switch (kind) {
    case 0:
        panel->count = Bag_ListStacks(panel->items, gSaveData.itemStacks);
        break;
    case 1:
        panel->count = Bag_ListStacks(panel->items, gSaveData.itemStacks);
        break;
    case 2:
        panel->count = Bag_ListStacks(panel->items, gSaveData.itemStacks);
        break;
    }
    panel->first = first;
    visible = SHOWN_ROWS;
    if (panel->count < SHOWN_ROWS) {
        visible = panel->count;
    }
    for (i = 0; i < visible; i++) {
        panel->countTexts[i] = Bag_GetCountText(panel->items[panel->first + i] + FIRST_ITEM);
        panel->countOrder[i] = i;
    }
}

/* 0x020711BC the items of the rows, 0 = FIRST_ITEM */
s16 *ItemListPanel_GetItems(s16 index)
{
    ItemListPanel *panel = &gItemListPanels[index];

    if (panel->state & PANEL_IN_USE) {
        return panel->items;
    }
    return 0;
}

/* 0x020711E0 every frame */
void ItemListPanel_UpdateAll(void)
{
    s32 visible;
    Window *window;
    ItemListPanel *panel = gItemListPanels;
    s32 i;
    Sprite *sprite;

    if (!(gItemListPanels[0].state & PANEL_IN_USE)) {
        return;
    }
    visible = SHOWN_ROWS;
    if (panel->count < SHOWN_ROWS) {
        visible = panel->count;
    }

    if (panel->window == NO_WINDOW) {
        if (panel->flags & DRAW_SUB) {
            for (i = 0; i < visible; i++) {
                sprite = Sprite_GetSub(panel->icons[i]);
                if (sprite != 0) {
                    sprite->x = (panel->x + 2) * 8;
                    sprite->y = (panel->y + 1 + i * 2) * 8;
                }
                sprite = Sprite_GetSub(panel->rangeDots[i]);
                if (sprite != 0) {
                    sprite->x = (panel->x + 20) * 8;
                    sprite->y = (panel->y + 1 + i * 2) * 8;
                }
            }
        } else {
            for (i = 0; i < visible; i++) {
                sprite = Sprite_GetMain(panel->icons[i]);
                if (sprite != 0) {
                    sprite->x = (panel->x + 2) * 8;
                    sprite->y = (panel->y + 1 + i * 2) * 8;
                }
                sprite = Sprite_GetMain(panel->rangeDots[i]);
                if (sprite != 0) {
                    sprite->x = (panel->x + 20) * 8;
                    sprite->y = (panel->y + 1 + i * 2) * 8;
                }
            }
        }
    } else {
        window = Window_Get(panel->window);
        if (panel->flags & DRAW_SUB) {
            for (i = 0; i < visible; i++) {
                sprite = Sprite_GetSub(panel->icons[i]);
                if (sprite != 0) {
                    sprite->x = (window->x + (panel->x + 2)) * 8;
                    sprite->y = (window->y + (panel->y + 1 + i * 2)) * 8;
                }
                sprite = Sprite_GetSub(panel->rangeDots[i]);
                if (sprite != 0) {
                    sprite->x = (window->x + (panel->x + 20)) * 8;
                    sprite->y = (window->y + (panel->y + 1 + i * 2)) * 8;
                }
            }
        } else {
            for (i = 0; i < visible; i++) {
                sprite = Sprite_GetMain(panel->icons[i]);
                if (sprite != 0) {
                    sprite->x = (window->x + (panel->x + 2)) * 8;
                    sprite->y = (window->y + (panel->y + 1 + i * 2)) * 8;
                }
                sprite = Sprite_GetMain(panel->rangeDots[i]);
                if (sprite != 0) {
                    sprite->x = (window->x + (panel->x + 20)) * 8;
                    sprite->y = (window->y + (panel->y + 1 + i * 2)) * 8;
                }
            }
        }
    }

    if (!(panel->state & PANEL_REDRAW)) {
        return;
    }
    panel->state &= ~PANEL_REDRAW;
    for (i = 0; i < visible; i++) {
        Item *item = Item_GetRecord(panel->items[panel->first + i] + FIRST_ITEM);
        u16 *shownColors;

        if (panel->flags & DRAW_SUB) {
            shownColors = Palette_GetShownSub(panel->rangePalettes[i] * 16 + COLORS_OBJ);
            MIi_CpuCopy16(Palette_GetLoadedSub(panel->rangePalettes[i] * 16 + COLORS_OBJ), shownColors,
                          16 * sizeof(u16));
            RangeDots_SetColors(item->fixed, item->zone1, item->zone2, item->zone3, item->zone4, item->zone5,
                                panel->rangePalettes[i], 1);
        } else {
            shownColors = Palette_GetShownMain(panel->rangePalettes[i] * 16 + COLORS_OBJ);
            MIi_CpuCopy16(Palette_GetLoadedMain(panel->rangePalettes[i] * 16 + COLORS_OBJ), shownColors,
                          16 * sizeof(u16));
            RangeDots_SetColors(item->fixed, item->zone1, item->zone2, item->zone3, item->zone4, item->zone5,
                                panel->rangePalettes[i], 0);
        }
    }
    Window_FillText(panel->window, panel->x, panel->y, 18, 12, 0);
    if (visible > 0) {
        TextList_SetTop(panel->nameList, panel->first);
        TextList_Redraw(panel->nameList);
        TextList_Redraw(panel->countList);
    } else {
        u16 *letters = Help_GetText(HELP_TEXT_BAG_EMPTY);
        s8 length = Text_GetLength(letters) + 1;

        /* original bug: window is never set when panel->window is NO_WINDOW (see bugs.md) */
        Window_DrawText(panel->window, (window->width - length) / 2, 5, length, 2, letters, panel->tile + 1, FONT_00,
                        DRAW_WHITE | DRAW_CENTERED);
    }
}

/* Key item panel. */

/* 0x02071724 one key item: name and description */
void KeyItemPanel_Open(s16 index, void *setup)
{
    KeyItemPanelSetup *source = setup;
    KeyItemPanel *panel = &gKeyItemPanels[index];
    Window *window;

    if (panel->state & PANEL_IN_USE) {
        return;
    }
    panel->itemId = source->itemId;
    panel->window = source->window;
    panel->state = PANEL_IN_USE | PANEL_REDRAW;
    panel->x = source->x;
    panel->y = source->y;
    panel->iconPalette = source->iconPalette;
    panel->bg = source->bg;
    panel->tile = source->tile;
    panel->font = source->font;
    panel->flags = source->flags;
    panel->tileCount = 152;
    memset(&panel->texts[0], 0, sizeof(Text));
    memset(&panel->texts[1], 0, sizeof(Text));
    if (panel->window != NO_WINDOW) {
        window = Window_Get(panel->window);
        if (panel->flags & DRAW_SUB) {
            panel->icon = Sprite_CreateSub(IMAGE_BAG_ITEM, (window->x + (panel->x + 1)) * 8,
                                           (window->y + (panel->y + 1)) * 8, panel->iconPalette, 0);
            Sprite_SetAnimSub(panel->icon, 1, ANIM_FOREVER);
        } else {
            panel->icon = Sprite_CreateMain(IMAGE_BAG_ITEM, (window->x + (panel->x + 1)) * 8,
                                            (window->y + (panel->y + 1)) * 8, panel->iconPalette, 0);
            Sprite_SetAnimMain(panel->icon, 1, ANIM_FOREVER);
        }
    } else {
        if (panel->flags & DRAW_SUB) {
            panel->icon = Sprite_CreateSub(IMAGE_BAG_ITEM, (panel->x + 1) * 8, (panel->y + 1) * 8,
                                           panel->iconPalette, 0);
            Sprite_SetAnimSub(panel->icon, 1, ANIM_FOREVER);
        } else {
            panel->icon = Sprite_CreateMain(IMAGE_BAG_ITEM, (panel->x + 1) * 8, (panel->y + 1) * 8,
                                            panel->iconPalette, 0);
            Sprite_SetAnimMain(panel->icon, 1, ANIM_FOREVER);
        }
    }
}

/* 0x02071910 */
void KeyItemPanel_Close(s16 index)
{
    KeyItemPanel *panel = &gKeyItemPanels[index];

    if (!(panel->state & PANEL_IN_USE)) {
        return;
    }
    if (panel->texts[0].width != 0 && panel->texts[0].height != 0) {
        Text_Free(&panel->texts[0]);
        memset(&panel->texts[0], 0, sizeof(Text));
    }
    if (panel->texts[1].width != 0 && panel->texts[1].height != 0) {
        Text_Free(&panel->texts[1]);
        memset(&panel->texts[1], 0, sizeof(Text));
    }
    memset(panel, 0, sizeof(KeyItemPanel));
}

/* 0x0207199C */
void KeyItemPanel_DeleteSprites(s16 index)
{
    KeyItemPanel *panel = &gKeyItemPanels[index];

    if (!(panel->state & PANEL_IN_USE)) {
        return;
    }
    if (panel->flags & DRAW_SUB) {
        Sprite_DeleteSub(panel->icon);
    } else {
        Sprite_DeleteMain(panel->icon);
    }
}

/* 0x020719DC */
void KeyItemPanel_SetItem(s16 index, u16 itemId)
{
    KeyItemPanel *panel = &gKeyItemPanels[index];

    if ((panel->state & PANEL_IN_USE) != 0) {
        panel->state |= PANEL_REDRAW;
        panel->itemId = itemId;
    }
}

/* 0x02071A04 every frame */
void KeyItemPanel_UpdateAll(void)
{
    KeyItemPanel *panel;
    Window *window;
    Sprite *sprite;
    u16 *letters;

    panel = gKeyItemPanels;
    if ((gKeyItemPanels[0].state & PANEL_IN_USE) == 0) {
        return;
    }
    if (panel->window == NO_WINDOW) {
        if (panel->flags & DRAW_SUB) {
            sprite = Sprite_GetSub(panel->icon);
        } else {
            sprite = Sprite_GetMain(panel->icon);
        }
        if (sprite != 0) {
            sprite->x = (panel->x + 1) * 8;
            sprite->y = (panel->y + 1) * 8;
        }
    } else {
        window = Window_Get(panel->window);
        if (panel->flags & DRAW_SUB) {
            sprite = Sprite_GetSub(panel->icon);
        } else {
            sprite = Sprite_GetMain(panel->icon);
        }
        if (sprite != 0) {
            sprite->x = (window->x + (panel->x + 1)) * 8;
            sprite->y = (window->y + (panel->y + 1)) * 8;
        }
    }
    if ((panel->state & PANEL_REDRAW) == 0) {
        return;
    }
    panel->state &= ~PANEL_REDRAW;
    Window_FillText(panel->window, 0, 0, window->width, window->height, 0);
    Text_StartWhite();
    if (panel->texts[0].width != 0 && panel->texts[0].height != 0) {
        Text_Free(&panel->texts[0]);
        memset(&panel->texts[0], 0, sizeof(Text));
    }
    letters = Item_GetName(panel->itemId);
    if (letters != 0) {
        panel->texts[0].bg = panel->bg;
        panel->texts[0].tile = panel->tile + 1;
        panel->texts[0].font = panel->font;
        panel->texts[0].width = 11;
        panel->texts[0].height = 2;
        panel->texts[0].buffer = Video_AllocForFrame(11 * 2 * TILE_BYTES_16);
        panel->texts[0].map = Video_AllocForFrame(11 * 2 * sizeof(u16));
        panel->texts[0].flags = panel->flags;
        Text_Init(&panel->texts[0]);
        Text_Draw(&panel->texts[0], letters, 0, TEXT_NO_LIMIT);
        Text_ShowInWindow(&panel->texts[0], panel->x + 3, panel->y + 1, panel->window);
    }
    if (panel->texts[1].width != 0 && panel->texts[1].height != 0) {
        Text_Free(&panel->texts[1]);
        memset(&panel->texts[1], 0, sizeof(Text));
    }
    letters = Item_GetDescription(panel->itemId);
    if (letters != 0) {
        panel->texts[1].bg = panel->bg;
        panel->texts[1].tile = panel->tile + 23;
        panel->texts[1].font = panel->font;
        panel->texts[1].width = 13;
        panel->texts[1].height = 10;
        panel->texts[1].buffer = Video_AllocForFrame(13 * 10 * TILE_BYTES_16);
        panel->texts[1].map = Video_AllocForFrame(13 * 10 * sizeof(u16));
        panel->texts[1].flags = panel->flags;
        Text_Init(&panel->texts[1]);
        Text_Draw(&panel->texts[1], letters, 0, TEXT_NO_LIMIT);
        Text_ShowInWindow(&panel->texts[1], panel->x + 1, panel->y + 4, panel->window);
    }
    Text_EndWhite();
}

/* List of the key items in the bag. */

/* 0x02071CA4 six rows with the name */
void KeyItemListPanel_Open(s16 index, void *setup)
{
    KeyItemListPanelSetup *source = setup;
    s32 visible;
    KeyItemListPanel *panel;
    Window *window;
    TextListSetup listSetup;
    s32 i;

    panel = &gKeyItemListPanels[index];
    if ((panel->state & PANEL_IN_USE) != 0) {
        return;
    }
    panel->window = source->window;
    panel->state = PANEL_IN_USE | PANEL_REDRAW;
    panel->x = source->x;
    panel->y = source->y;
    panel->iconPalette = source->iconPalette;
    panel->bg = source->bg;
    panel->tile = source->tile;
    panel->font = source->font;
    panel->flags = source->flags;
    panel->tileCount = 132;
    panel->first = source->first;
    for (i = 0; i < KEY_ITEM_KINDS; i++) {
        panel->nameTexts[i] = Item_GetName(i + FIRST_KEY_ITEM);
    }
    panel->count = Bag_ListKeyItems(panel->items, gSaveData.keyItems);
    visible = SHOWN_ROWS;
    if (panel->count < SHOWN_ROWS) {
        visible = panel->count;
    }
    if (panel->window != NO_WINDOW) {
        window = Window_Get(panel->window);
        if (panel->flags & DRAW_SUB) {
            for (i = 0; i < visible; i++) {
                panel->icons[i] = Sprite_CreateSub(IMAGE_BAG_ITEM, (window->x + (panel->x + 2)) * 8,
                                                   (window->y + (panel->y + 1 + i * 2)) * 8, panel->iconPalette, 0);
                Sprite_SetAnimSub(panel->icons[i], 1, ANIM_FOREVER);
            }
        } else {
            for (i = 0; i < visible; i++) {
                panel->icons[i] = Sprite_CreateMain(IMAGE_BAG_ITEM, (window->x + (panel->x + 2)) * 8,
                                                    (window->y + (panel->y + 1 + i * 2)) * 8, panel->iconPalette, 0);
                Sprite_SetAnimMain(panel->icons[i], 1, ANIM_FOREVER);
            }
        }
    } else {
        if (panel->flags & DRAW_SUB) {
            for (i = 0; i < visible; i++) {
                panel->icons[i] = Sprite_CreateSub(IMAGE_BAG_ITEM, (panel->x + 2) * 8, (panel->y + 1 + i * 2) * 8,
                                                   panel->iconPalette, 0);
                Sprite_SetAnimSub(panel->icons[i], 1, ANIM_FOREVER);
            }
        } else {
            for (i = 0; i < visible; i++) {
                /* the original makes the sprite on the sub screen here too */
                panel->icons[i] = Sprite_CreateSub(IMAGE_BAG_ITEM, (panel->x + 2) * 8, (panel->y + 1 + i * 2) * 8,
                                                   panel->iconPalette, 0);
                Sprite_SetAnimMain(panel->icons[i], 1, ANIM_FOREVER);
            }
        }
    }
    listSetup.texts = panel->nameTexts;
    listSetup.order = panel->items;
    listSetup.bg = panel->bg;
    listSetup.width = 11;
    listSetup.tile = panel->tile;
    listSetup.font = panel->font;
    listSetup.unusedE = -1;
    listSetup.visible = visible;
    listSetup.total = ITEM_KINDS; /* the original gives the number of the items here, not KEY_ITEM_KINDS */
    listSetup.places = sKeyItemNamePlaces;
    listSetup.flags = panel->flags;
    listSetup.isWhite = 1;
    listSetup.first = panel->first;
    listSetup.lines = panel->rows;
    listSetup.window = source->window;
    for (i = 0; i < 8; i++) {
        listSetup.rowColors[i] = 0;
    }
    panel->list = TextList_Create(&listSetup);
}

/* 0x02072030 */
void KeyItemListPanel_Close(s16 index)
{
    KeyItemListPanel *panel = &gKeyItemListPanels[index];

    if (!(panel->state & PANEL_IN_USE)) {
        return;
    }
    TextList_Delete(panel->list);
    memset(panel, 0, sizeof(KeyItemListPanel));
}

/* 0x02072070 */
void KeyItemListPanel_DeleteSprites(s16 index)
{
    s32 i;
    KeyItemListPanel *panel = &gKeyItemListPanels[index];

    if ((panel->state & PANEL_IN_USE) == 0) {
        return;
    }
    if (panel->flags & DRAW_SUB) {
        for (i = 0; i < SHOWN_ROWS; i++) {
            Sprite_DeleteSub(panel->icons[i]);
        }
    } else {
        for (i = 0; i < SHOWN_ROWS; i++) {
            Sprite_DeleteMain(panel->icons[i]);
        }
    }
}

/* 0x020720DC reads the bag again and shows it from row `first` on; both kinds do the same */
void KeyItemListPanel_Refresh(s16 index, s32 kind, s16 first)
{
    KeyItemListPanel *panel = &gKeyItemListPanels[index];

    if ((panel->state & PANEL_IN_USE) == 0) {
        return;
    }
    panel->state |= PANEL_REDRAW;
    switch (kind) {
    case 0:
        panel->count = Bag_ListKeyItems(panel->items, gSaveData.keyItems);
        break;
    case 1:
        panel->count = Bag_ListKeyItems(panel->items, gSaveData.keyItems);
        break;
    }
    panel->first = first;
}

/* 0x02072158 the key items of the rows, 0 = FIRST_KEY_ITEM */
s16 *KeyItemListPanel_GetItems(s16 index)
{
    KeyItemListPanel *panel = &gKeyItemListPanels[index];

    if ((panel->state & PANEL_IN_USE) != 0) {
        return panel->items;
    }
    return 0;
}

/* 0x02072184 every frame */
void KeyItemListPanel_UpdateAll(void)
{
    s32 i;
    Sprite *sprite;
    s32 visible;
    Window *window;
    KeyItemListPanel *panel;
    s32 length;
    u16 *letters;

    panel = gKeyItemListPanels;
    if ((gKeyItemListPanels[0].state & PANEL_IN_USE) == 0) {
        return;
    }
    visible = SHOWN_ROWS;
    if (panel->count < SHOWN_ROWS) {
        visible = panel->count;
    }
    if (panel->window == NO_WINDOW) {
        if (panel->flags & DRAW_SUB) {
            for (i = 0; i < visible; i++) {
                sprite = Sprite_GetSub(panel->icons[i]);
                if (sprite != 0) {
                    sprite->x = (panel->x + 2) * 8;
                    sprite->y = (panel->y + 1 + i * 2) * 8;
                }
            }
        } else {
            for (i = 0; i < visible; i++) {
                sprite = Sprite_GetMain(panel->icons[i]);
                if (sprite != 0) {
                    sprite->x = (panel->x + 2) * 8;
                    sprite->y = (panel->y + 1 + i * 2) * 8;
                }
            }
        }
    } else {
        window = Window_Get(panel->window);
        if (panel->flags & DRAW_SUB) {
            for (i = 0; i < visible; i++) {
                sprite = Sprite_GetSub(panel->icons[i]);
                if (sprite != 0) {
                    sprite->x = (window->x + (panel->x + 2)) * 8;
                    sprite->y = (window->y + (panel->y + 1 + i * 2)) * 8;
                }
            }
        } else {
            for (i = 0; i < visible; i++) {
                sprite = Sprite_GetMain(panel->icons[i]);
                if (sprite != 0) {
                    sprite->x = (window->x + (panel->x + 2)) * 8;
                    sprite->y = (window->y + (panel->y + 1 + i * 2)) * 8;
                }
            }
        }
    }
    if ((panel->state & PANEL_REDRAW) == 0) {
        return;
    }
    panel->state &= ~PANEL_REDRAW;
    /* original bug: window is never set when panel->window is NO_WINDOW */
    Window_FillText(panel->window, 0, 0, window->width, window->height, 0);
    if (visible > 0) {
        TextList_SetTop(panel->list, panel->first);
        TextList_Redraw(panel->list);
        return;
    }
    letters = Help_GetText(HELP_TEXT_BAG_EMPTY);
    length = (s8)(Text_GetLength(letters) + 1);
    Window_DrawText(panel->window, (window->width - length) / 2, 5, length, 2, letters, panel->tile + 1, FONT_00,
                    DRAW_WHITE | DRAW_CENTERED);
}

/* HP and MP of one Digimon, up to three side by side. */

/* 0x02072428 name, family, HP and MP */
void HpMpPanel_Open(s16 index, void *setup)
{
    HpMpPanelSetup *source = setup;
    HpMpPanel *panel;
    Window *window;
    Gauge *mpGauge;
    s32 value;
    s32 max;

    panel = &gHpMpPanels[index];
    if ((panel->state & PANEL_IN_USE) != 0) {
        return;
    }
    panel->window = source->window;
    panel->state = PANEL_IN_USE | PANEL_REDRAW;
    panel->x = source->x;
    panel->y = source->y;
    panel->digimon = source->digimon;
    panel->labelPalette = source->labelPalette;
    panel->familyPalette = source->familyPalette;
    panel->gaugePalette = source->gaugePalette;
    panel->bg = source->bg;
    panel->tile = source->tile;
    panel->flags = source->flags;
    panel->tileCount = 38;
    memset(&panel->texts[0], 0, sizeof(Text));
    memset(&panel->texts[1], 0, sizeof(Text));
    memset(&panel->texts[2], 0, sizeof(Text));
    if (panel->window != NO_WINDOW) {
        window = Window_Get(panel->window);
        if ((panel->flags & DRAW_SUB) != 0) {
            panel->labels = Sprite_CreateSub(IMAGE_HP_MP_LABELS, (window->x + panel->x) * 8,
                                             (window->y + (panel->y + 1)) * 8, panel->labelPalette, 0);
            Sprite_SetPrioritySub(panel->labels, 2);
            Sprite_AddFlagsSub(panel->labels, SPRITE_HIDDEN);
            panel->familyIcon = Family_CreateIconSub(0, (window->x + panel->x) * 8, (window->y + (panel->y + 6)) * 8,
                                                     panel->familyPalette, NEW_SPRITE);
            Sprite_AddFlagsSub(panel->familyIcon, SPRITE_HIDDEN);
        } else {
            panel->labels = Sprite_CreateMain(IMAGE_HP_MP_LABELS, (window->x + panel->x) * 8,
                                              (window->y + (panel->y + 1)) * 8, panel->labelPalette, 0);
            Sprite_SetPriorityMain(panel->labels, 2);
            Sprite_AddFlagsMain(panel->labels, SPRITE_HIDDEN);
            panel->familyIcon = Family_CreateIconMain(0, (window->x + panel->x) * 8, (window->y + (panel->y + 6)) * 8,
                                                      panel->familyPalette, NEW_SPRITE);
            Sprite_AddFlagsMain(panel->familyIcon, SPRITE_HIDDEN);
        }
    } else {
        if ((panel->flags & DRAW_SUB) != 0) {
            panel->labels = Sprite_CreateSub(IMAGE_HP_MP_LABELS, panel->x * 8, (panel->y + 1) * 8,
                                             panel->labelPalette, 0);
            Sprite_SetPrioritySub(panel->labels, 2);
            Sprite_AddFlagsSub(panel->labels, SPRITE_HIDDEN);
            panel->familyIcon = Family_CreateIconSub(0, panel->x * 8, (panel->y + 6) * 8,
                                                     panel->familyPalette, NEW_SPRITE);
            Sprite_AddFlagsSub(panel->familyIcon, SPRITE_HIDDEN);
        } else {
            panel->labels = Sprite_CreateMain(IMAGE_HP_MP_LABELS, panel->x * 8, (panel->y + 1) * 8,
                                              panel->labelPalette, 0);
            Sprite_SetPriorityMain(panel->labels, 2);
            Sprite_AddFlagsMain(panel->labels, SPRITE_HIDDEN);
            panel->familyIcon = Family_CreateIconMain(0, panel->x * 8, (panel->y + 6) * 8,
                                                      panel->familyPalette, NEW_SPRITE);
            Sprite_AddFlagsMain(panel->familyIcon, SPRITE_HIDDEN);
        }
    }
    panel->hp.kind = 0;
    panel->hp.bg = panel->bg;
    panel->hp.tile = panel->tile + 31;
    panel->hp.palette = panel->gaugePalette;
    panel->hp.backColor = 0;
    panel->hp.width = 4;
    value = 0;
    if (panel->digimon != 0) {
        value = panel->digimon->hp;
    }
    panel->hp.value = value;
    panel->hp.value2 = 0;
    max = 0;
    if (panel->digimon != 0) {
        max = panel->digimon->hpMax;
    }
    panel->hp.max = max;
    if ((panel->flags & DRAW_SUB) != 0) {
        Gauge_InitSub(&panel->hp);
    } else {
        Gauge_InitMain(&panel->hp);
    }
    mpGauge = &panel->mp;
    mpGauge->kind = 1;
    mpGauge->bg = panel->bg;
    mpGauge->tile = panel->tile + 35;
    mpGauge->palette = panel->gaugePalette;
    mpGauge->backColor = 0;
    mpGauge->width = 4;
    value = 0;
    if (panel->digimon != 0) {
        value = panel->digimon->mp;
    }
    mpGauge->value = value;
    mpGauge->value2 = 0;
    max = 0;
    if (panel->digimon != 0) {
        max = panel->digimon->mpMax;
    }
    mpGauge->max = max;
    if ((panel->flags & DRAW_SUB) != 0) {
        Gauge_InitSub(mpGauge);
    } else {
        Gauge_InitMain(mpGauge);
    }
}

/* 0x02072808 frees the texts; the gauges are not freed, unlike in StatusPanel_Close */
void HpMpPanel_Close(s16 index)
{
    HpMpPanel *panel = &gHpMpPanels[index];

    if ((panel->state & PANEL_IN_USE) == 0) {
        return;
    }
    if (panel->texts[0].width != 0 && panel->texts[0].height != 0) {
        Text_Free(&panel->texts[0]);
        memset(&panel->texts[0], 0, sizeof(Text));
    }
    if (panel->texts[1].width != 0 && panel->texts[1].height != 0) {
        Text_Free(&panel->texts[1]);
        memset(&panel->texts[1], 0, sizeof(Text));
    }
    if (panel->texts[2].width != 0 && panel->texts[2].height != 0) {
        Text_Free(&panel->texts[2]);
        memset(&panel->texts[2], 0, sizeof(Text));
    }
    memset(panel, 0, sizeof(HpMpPanel));
}

/* 0x020728C0 */
void HpMpPanel_DeleteSprites(s16 index)
{
    HpMpPanel *panel = &gHpMpPanels[index];

    if ((panel->state & PANEL_IN_USE) == 0) {
        return;
    }
    if ((panel->flags & DRAW_SUB) != 0) {
        Sprite_DeleteSub(panel->labels);
        Sprite_DeleteSub(panel->familyIcon);
    } else {
        Sprite_DeleteMain(panel->labels);
        Sprite_DeleteMain(panel->familyIcon);
    }
}

/* 0x02072910 digimon = 0: empty */
void HpMpPanel_SetDigimon(s16 index, DigimonData *digimon)
{
    HpMpPanel *panel;
    Gauge *mpGauge;
    s32 value;
    s32 max;

    panel = &gHpMpPanels[index];
    if ((panel->state & PANEL_IN_USE) == 0) {
        return;
    }
    panel->state |= PANEL_REDRAW;
    panel->digimon = digimon;
    panel->hp.kind = 0;
    panel->hp.bg = panel->bg;
    panel->hp.tile = panel->tile + 31;
    panel->hp.palette = panel->gaugePalette;
    panel->hp.backColor = 0;
    panel->hp.width = 4;
    value = 0;
    if (panel->digimon != 0) {
        value = panel->digimon->hp;
    }
    panel->hp.value = value;
    panel->hp.value2 = 0;
    max = 0;
    if (panel->digimon != 0) {
        max = panel->digimon->hpMax;
    }
    panel->hp.max = max;
    mpGauge = &panel->mp;
    mpGauge->kind = 1;
    mpGauge->bg = panel->bg;
    mpGauge->tile = panel->tile + 35;
    mpGauge->palette = panel->gaugePalette;
    mpGauge->backColor = 0;
    mpGauge->width = 4;
    value = 0;
    if (panel->digimon != 0) {
        value = panel->digimon->mp;
    }
    mpGauge->value = value;
    mpGauge->value2 = 0;
    max = 0;
    if (panel->digimon != 0) {
        max = panel->digimon->mpMax;
    }
    mpGauge->max = max;
}

/* 0x020729F4 every frame */
void HpMpPanel_UpdateAll(void)
{
    s32 index;
    Window *window;
    Sprite *sprite;
    HpMpPanel *panel = gHpMpPanels;
    u16 *letters;

    for (index = 0; index < 3; panel++, index++) {
        if (panel->state & PANEL_IN_USE) {
            if (panel->digimon == 0) {
                if (panel->flags & DRAW_SUB) {
                    Sprite_AddFlagsSub(panel->labels, SPRITE_HIDDEN);
                    Sprite_AddFlagsSub(panel->familyIcon, SPRITE_HIDDEN);
                } else {
                    Sprite_AddFlagsMain(panel->labels, SPRITE_HIDDEN);
                    Sprite_AddFlagsMain(panel->familyIcon, SPRITE_HIDDEN);
                }
            } else {
                if (panel->flags & DRAW_SUB) {
                    Sprite_ClearFlagsSub(panel->labels, SPRITE_HIDDEN);
                    Sprite_ClearFlagsSub(panel->familyIcon, SPRITE_HIDDEN);
                } else {
                    Sprite_ClearFlagsMain(panel->labels, SPRITE_HIDDEN);
                    Sprite_ClearFlagsMain(panel->familyIcon, SPRITE_HIDDEN);
                }
            }

            if (panel->window == NO_WINDOW) {
                if (panel->flags & DRAW_SUB) {
                    sprite = Sprite_GetSub(panel->labels);
                } else {
                    sprite = Sprite_GetMain(panel->labels);
                }
                if (sprite != 0) {
                    sprite->x = panel->x * 8;
                    sprite->y = (panel->y + 1) * 8;
                }
                if (panel->flags & DRAW_SUB) {
                    sprite = Sprite_GetSub(panel->familyIcon);
                } else {
                    sprite = Sprite_GetMain(panel->familyIcon);
                }
                if (sprite != 0) {
                    sprite->x = panel->x * 8;
                    sprite->y = (panel->y + 6) * 8;
                }
            } else {
                window = Window_Get(panel->window);
                if (panel->flags & DRAW_SUB) {
                    sprite = Sprite_GetSub(panel->labels);
                } else {
                    sprite = Sprite_GetMain(panel->labels);
                }
                if (sprite != 0) {
                    sprite->x = (window->x + panel->x) * 8;
                    sprite->y = (window->y + (panel->y + 1)) * 8;
                }
                if (panel->flags & DRAW_SUB) {
                    sprite = Sprite_GetSub(panel->familyIcon);
                } else {
                    sprite = Sprite_GetMain(panel->familyIcon);
                }
                if (sprite != 0) {
                    sprite->x = (window->x + panel->x) * 8;
                    sprite->y = (window->y + (panel->y + 6)) * 8;
                }
            }

            if (panel->state & PANEL_REDRAW) {
                panel->state &= ~PANEL_REDRAW;
                /* original bug: window is never set when panel->window is NO_WINDOW */
                Window_FillText(panel->window, panel->x, 0, 8, window->height, 0);
                if (panel->digimon == 0) {
                    Window_Redraw(panel->window);
                    return; /* the panels behind this one wait for the next frame */
                }
                if (panel->flags & DRAW_SUB) {
                    Family_SetIconSub(panel->digimon->family, panel->familyIcon);
                } else {
                    Family_SetIconMain(panel->digimon->family, panel->familyIcon);
                }
                Gauge_ShowInWindow(&panel->hp, panel->x + 4, panel->y + 3, panel->window);
                Gauge_ShowInWindow(&panel->mp, panel->x + 4, panel->y + 5, panel->window);

                /* name */
                if (panel->texts[0].width != 0 && panel->texts[0].height != 0) {
                    Text_Free(&panel->texts[0]);
                    memset(&panel->texts[0], 0, sizeof(Text));
                }
                letters = (u16 *)panel->digimon->name;
                panel->texts[0].bg = panel->bg;
                panel->texts[0].tile = panel->tile + 1;
                panel->texts[0].font = FONT_DG;
                panel->texts[0].width = 8;
                panel->texts[0].height = 2;
                panel->texts[0].buffer = Video_AllocForFrame(8 * 2 * TILE_BYTES_16);
                panel->texts[0].map = Video_AllocForFrame(8 * 2 * sizeof(u16));
                panel->texts[0].flags = panel->flags;
                Text_Init(&panel->texts[0]);
                Text_Draw(&panel->texts[0], letters, 0, TEXT_NO_LIMIT);
                Text_ShowInWindow(&panel->texts[0], panel->x, panel->y, panel->window);

                /* HP */
                if (panel->texts[1].width != 0 && panel->texts[1].height != 0) {
                    Text_Free(&panel->texts[1]);
                    memset(&panel->texts[1], 0, sizeof(Text));
                }
                letters = Video_AllocForFrame(10 * sizeof(u16));
                Text_FromNumber(panel->digimon->hp, 4, letters, 0);
                letters[4] = LETTER_SLASH;
                Text_FromNumber(panel->digimon->hpMax, 4, letters + 5, 0);
                panel->texts[1].bg = panel->bg;
                panel->texts[1].tile = panel->tile + 17;
                panel->texts[1].font = FONT_S;
                panel->texts[1].width = 7;
                panel->texts[1].height = 1;
                panel->texts[1].buffer = Video_AllocForFrame(7 * TILE_BYTES_16);
                panel->texts[1].map = Video_AllocForFrame(7 * sizeof(u16));
                panel->texts[1].flags = panel->flags;
                Text_Init(&panel->texts[1]);
                Text_Draw(&panel->texts[1], letters, 0, TEXT_NO_LIMIT);
                Text_ShowInWindow(&panel->texts[1], panel->x + 2, panel->y + 4, panel->window);

                /* MP */
                if (panel->texts[2].width != 0 && panel->texts[2].height != 0) {
                    Text_Free(&panel->texts[2]);
                    memset(&panel->texts[2], 0, sizeof(Text));
                }
                letters = Video_AllocForFrame(10 * sizeof(u16));
                Text_FromNumber(panel->digimon->mp, 4, letters, 0);
                letters[4] = LETTER_SLASH;
                Text_FromNumber(panel->digimon->mpMax, 4, letters + 5, 0);
                panel->texts[2].bg = panel->bg;
                panel->texts[2].tile = panel->tile + 24;
                panel->texts[2].font = FONT_S;
                panel->texts[2].width = 7;
                panel->texts[2].height = 1;
                panel->texts[2].buffer = Video_AllocForFrame(7 * TILE_BYTES_16);
                panel->texts[2].map = Video_AllocForFrame(7 * sizeof(u16));
                panel->texts[2].flags = panel->flags;
                Text_Init(&panel->texts[2]);
                Text_Draw(&panel->texts[2], letters, 0, TEXT_NO_LIMIT);
                Text_ShowInWindow(&panel->texts[2], panel->x + 2, panel->y + 6, panel->window);
            }
        }
    }
}

/* Item line: icon, name and number of one item. */

/* 0x02072F30 Shows an icon, a name and a number in the middle of a window; count -1 = no number, iconImage 0xffff = no
 * icon. The only caller gives the item that is about to be used. x is noted, but not used. */
void ItemCountPanel_Open(u8 windowId, u16 x, s16 y, s32 flags, s16 tile, u16 iconImage, u16 iconPalette, u16 *name,
                         s32 count)
{
    ItemCountPanel *panel = &gItemCountPanel;
    Window *window;
    u16 countText[8];
    s32 countLength;

    if ((gItemCountPanel.state & PANEL_IN_USE) != 0) {
        return;
    }
    if (name == 0) {
        return;
    }
    countLength = 0;
    panel->state |= PANEL_IN_USE;
    if (count != -1) {
        countText[0] = LETTER_TIMES;
        Text_FromNumber(count, 3, countText + 1, 0);
        countLength = Text_GetLength(countText);
    }
    panel->window = windowId;
    panel->y = y;
    window = Window_Get(windowId);
    panel->x = (window->width - (countLength + 15)) / 2;
    panel->givenX = x;
    panel->tile = tile;
    panel->flags = flags;
    panel->tileCount = (countLength + 11) * 2;
    panel->icon = NO_SPRITE;
    panel->iconPalette = iconPalette;
    if (iconImage != 0xffff) {
        if (panel->flags & DRAW_SUB) {
            panel->icon = Sprite_CreateSub(iconImage, (window->x + (panel->x - 2)) * 8, (window->y + panel->y) * 8,
                                           panel->iconPalette, 0);
        } else {
            panel->icon = Sprite_CreateMain(iconImage, (window->x + (panel->x - 2)) * 8, (window->y + panel->y) * 8,
                                            panel->iconPalette, 0);
        }
    }
    panel->count = count;
    panel->name = name;
    Window_DrawText(panel->window, panel->x, panel->y, 11, 2, panel->name, panel->tile + 1 + ABSOLUTE_TILE, FONT_00,
                    panel->flags | DRAW_WHITE);
    if (count == -1) {
        return;
    }
    Window_DrawText(panel->window, panel->x + 15, panel->y, countLength, 2, countText,
                    panel->tile + 23 + ABSOLUTE_TILE, FONT_00, panel->flags | DRAW_WHITE);
}

/* 0x02073160 shows another number, and another name if name is not 0; the icon stays */
void ItemCountPanel_SetItem(u16 *name, s32 count)
{
    ItemCountPanel *panel = &gItemCountPanel;
    Window *window;
    u16 *countText;
    s32 countLength;

    if ((gItemCountPanel.state & PANEL_IN_USE) == 0) {
        return;
    }
    if (name != 0) {
        panel->name = name;
    }
    panel->count = 0;
    countLength = 0;
    if (count != -1) {
        countText = Video_AllocForFrame(4 * sizeof(u16));
        countText[0] = LETTER_TIMES;
        Text_FromNumber(count, 3, countText + 1, 0);
        countLength = Text_GetLength(countText);
        panel->count = count;
    }
    window = Window_Get(panel->window);
    panel->x = (window->width - (countLength + 15)) / 2;
    Window_DrawText(panel->window, panel->x, panel->y, 11, 2, panel->name, panel->tile + 1 + ABSOLUTE_TILE, FONT_00,
                    panel->flags | DRAW_WHITE);
    if (count == -1) {
        return;
    }
    Window_DrawText(panel->window, panel->x + 15, panel->y, countLength, 2, countText,
                    panel->tile + 23 + ABSOLUTE_TILE, FONT_00, panel->flags | DRAW_WHITE);
}

/* 0x020732AC every frame: puts the icon beside the name */
void ItemCountPanel_Update(void)
{
    ItemCountPanel *panel = &gItemCountPanel;
    Window *window;
    Sprite *sprite;

    if ((gItemCountPanel.state & PANEL_IN_USE) == 0) {
        return;
    }
    window = Window_Get(panel->window);
    if (panel->flags & DRAW_SUB) {
        sprite = Sprite_GetSub(panel->icon);
    } else {
        sprite = Sprite_GetMain(panel->icon);
    }
    if (sprite == 0) {
        return;
    }
    sprite->x = (window->x + (panel->x - 2)) * 8;
    sprite->y = (window->y + panel->y) * 8;
}

/* 0x0207332C deletes the icon too, unlike the other panels */
void ItemCountPanel_Close(void)
{
    ItemCountPanel *panel;
    s32 icon;
    Window *window;

    panel = &gItemCountPanel;
    if ((gItemCountPanel.state & PANEL_IN_USE) == 0) {
        return;
    }
    if (panel->flags & DRAW_SUB) {
        icon = panel->icon;
        if (icon != NO_SPRITE) {
            Sprite_DeleteSub(icon);
        }
    } else {
        icon = panel->icon;
        if (icon != NO_SPRITE) {
            Sprite_DeleteMain(icon);
        }
    }
    window = Window_Get(panel->window);
    Window_FillText(panel->window, 0, 0, window->width, window->height, 0);
    if (panel->texts[0].width != 0 && panel->texts[0].height != 0) {
        Text_Free(&panel->texts[0]);
        memset(&panel->texts[0], 0, sizeof(Text));
    }
    if (panel->count != -1 && panel->texts[1].width != 0 && panel->texts[1].height != 0) {
        Text_Free(&panel->texts[1]);
        memset(&panel->texts[1], 0, sizeof(Text));
    }
    memset(panel, 0, sizeof(ItemCountPanel));
}

/* Touch, number of an item, range dots. */

/* 0x02073428 1 = the pen is, or was until this frame, in one of the rectangles; rects = x, y, width, height of each, in
 * pixels */
s32 Touch_IsInRects(const s16 *rects, s32 count)
{
    s32 x = -1;
    s32 y = -1;
    s32 i;

    if (Touch_IsHeld() != 0 || Touch_IsReleased() != 0) {
        x = (s16)Touch_GetX();
        y = (s16)Touch_GetY();
    }
    for (i = 0; i < count; i++) {
        if (rects[i * 4] <= x && rects[i * 4] + rects[i * 4 + 2] >= x &&
            rects[i * 4 + 1] <= y && rects[i * 4 + 1] + rects[i * 4 + 3] >= y) {
            return 1;
        }
    }
    return 0;
}

/* 0x020734D8 "X" and how many of an item are in the bag; 0 = there is none. The text lives for one frame. */
u16 *Bag_GetCountText(s16 itemId)
{
    BagStack *stack = Bag_GetStack(itemId);
    u16 *text;

    if (stack == 0) {
        return 0;
    }
    text = Video_AllocForFrame(4 * sizeof(u16));
    Text_FromNumber(stack->count, 2, text + 1, 0);
    text[0] = LETTER_X;
    return text;
}

/* the two colours of one of the five dots, in the palette of the main or the sub screen */
#define SET_DOT(getColors, light, dark, lightColor, darkColor) \
    { \
        Palette_MoveToColor(light, 1, 32, getColors((lightColor))); \
        Palette_MoveToColor(dark, 1, 32, getColors((darkColor))); \
    }

/* 0x02073524 Lights the dots of the places that a move or an item reaches: orange, or blue when the range is fixed. Dot n
 * has the colours 4 + 2n and 5 + 2n of the sprite palette. The callers put the palette back first, which makes all dots
 * dark. (0x108 + 0x800 and 0x10c + 0x800 are COLORS_OBJ + 8 and + 12; written as those, the compiler makes other code.) */
void RangeDots_SetColors(u8 fixed, u8 zone1, u8 zone2, u8 zone3, u8 zone4, u8 zone5, s32 palette, u8 sub)
{
    if (sub == 0) {
        if (fixed == 0) {
            if (zone1) {
                SET_DOT(Palette_GetShownMain, DOT_ORANGE_LIGHT, DOT_ORANGE_DARK, palette * 16 + 6 + COLORS_OBJ,
                        palette * 16 + 7 + COLORS_OBJ);
            }
            if (zone2) {
                SET_DOT(Palette_GetShownMain, DOT_ORANGE_LIGHT, DOT_ORANGE_DARK, palette * 16 + 0x108 + 0x800,
                        palette * 16 + 9 + COLORS_OBJ);
            }
            if (zone3) {
                SET_DOT(Palette_GetShownMain, DOT_ORANGE_LIGHT, DOT_ORANGE_DARK, palette * 16 + 10 + COLORS_OBJ,
                        palette * 16 + 11 + COLORS_OBJ);
            }
            if (zone4) {
                SET_DOT(Palette_GetShownMain, DOT_ORANGE_LIGHT, DOT_ORANGE_DARK, palette * 16 + 0x10c + 0x800,
                        palette * 16 + 13 + COLORS_OBJ);
            }
            if (zone5) {
                SET_DOT(Palette_GetShownMain, DOT_ORANGE_LIGHT, DOT_ORANGE_DARK, palette * 16 + 14 + COLORS_OBJ,
                        palette * 16 + 15 + COLORS_OBJ);
            }
        } else {
            if (zone1) {
                SET_DOT(Palette_GetShownMain, DOT_BLUE_LIGHT, DOT_BLUE_DARK, palette * 16 + 6 + COLORS_OBJ,
                        palette * 16 + 7 + COLORS_OBJ);
            }
            if (zone2) {
                SET_DOT(Palette_GetShownMain, DOT_BLUE_LIGHT, DOT_BLUE_DARK, palette * 16 + 0x108 + 0x800,
                        palette * 16 + 9 + COLORS_OBJ);
            }
            if (zone3) {
                SET_DOT(Palette_GetShownMain, DOT_BLUE_LIGHT, DOT_BLUE_DARK, palette * 16 + 10 + COLORS_OBJ,
                        palette * 16 + 11 + COLORS_OBJ);
            }
            if (zone4) {
                SET_DOT(Palette_GetShownMain, DOT_BLUE_LIGHT, DOT_BLUE_DARK, palette * 16 + 0x10c + 0x800,
                        palette * 16 + 13 + COLORS_OBJ);
            }
            if (zone5) {
                SET_DOT(Palette_GetShownMain, DOT_BLUE_LIGHT, DOT_BLUE_DARK, palette * 16 + 14 + COLORS_OBJ,
                        palette * 16 + 15 + COLORS_OBJ);
            }
        }
        Palette_MarkChangedMain();
    } else {
        if (fixed == 0) {
            if (zone1) {
                SET_DOT(Palette_GetShownSub, DOT_ORANGE_LIGHT, DOT_ORANGE_DARK, palette * 16 + 6 + COLORS_OBJ,
                        palette * 16 + 7 + COLORS_OBJ);
            }
            if (zone2) {
                SET_DOT(Palette_GetShownSub, DOT_ORANGE_LIGHT, DOT_ORANGE_DARK, palette * 16 + 0x108 + 0x800,
                        palette * 16 + 9 + COLORS_OBJ);
            }
            if (zone3) {
                SET_DOT(Palette_GetShownSub, DOT_ORANGE_LIGHT, DOT_ORANGE_DARK, palette * 16 + 10 + COLORS_OBJ,
                        palette * 16 + 11 + COLORS_OBJ);
            }
            if (zone4) {
                SET_DOT(Palette_GetShownSub, DOT_ORANGE_LIGHT, DOT_ORANGE_DARK, palette * 16 + 0x10c + 0x800,
                        palette * 16 + 13 + COLORS_OBJ);
            }
            if (zone5) {
                SET_DOT(Palette_GetShownSub, DOT_ORANGE_LIGHT, DOT_ORANGE_DARK, palette * 16 + 14 + COLORS_OBJ,
                        palette * 16 + 15 + COLORS_OBJ);
            }
        } else {
            if (zone1) {
                SET_DOT(Palette_GetShownSub, DOT_BLUE_LIGHT, DOT_BLUE_DARK, palette * 16 + 6 + COLORS_OBJ,
                        palette * 16 + 7 + COLORS_OBJ);
            }
            if (zone2) {
                SET_DOT(Palette_GetShownSub, DOT_BLUE_LIGHT, DOT_BLUE_DARK, palette * 16 + 0x108 + 0x800,
                        palette * 16 + 9 + COLORS_OBJ);
            }
            if (zone3) {
                SET_DOT(Palette_GetShownSub, DOT_BLUE_LIGHT, DOT_BLUE_DARK, palette * 16 + 10 + COLORS_OBJ,
                        palette * 16 + 11 + COLORS_OBJ);
            }
            if (zone4) {
                SET_DOT(Palette_GetShownSub, DOT_BLUE_LIGHT, DOT_BLUE_DARK, palette * 16 + 0x10c + 0x800,
                        palette * 16 + 13 + COLORS_OBJ);
            }
            if (zone5) {
                SET_DOT(Palette_GetShownSub, DOT_BLUE_LIGHT, DOT_BLUE_DARK, palette * 16 + 14 + COLORS_OBJ,
                        palette * 16 + 15 + COLORS_OBJ);
            }
        }
        Palette_MarkChangedSub();
    }
}

/* The party on the board.
 * A member is the number of its battle panel in overlay 2: 0 to 2 the active Digimon, 3 to 5 the reserve, without gaps.
 * A slot is its place in the party, 0 to 4 active, 5 to 7 reserve. */

/* 0x02073B6C makes the battle panel of a member at its slot, if there is such a member; x and y = corner of the board */
void PartyBoard_AddMember(u32 member, s32 x, s32 y)
{
    PartyBoard *board;
    s32 slotY;
    s32 slotX;
    u32 digimonId;
    u32 *partyIds;
    DigimonData *digimon;
    s32 i;

    board = &gPartyBoard;
    if (member < 3) {
        digimonId = Party_GetActive(member);
    } else {
        digimonId = Party_GetReserve(member - 3);
    }
    if (digimonId == 0) {
        return;
    }
    partyIds = Party_GetIds();
    for (i = 0; i < 8; i++) {
        if (partyIds[i] == digimonId) {
            break;
        }
    }
    if (i == 8) {
        return;
    }
    board->members[i] = member;
    slotX = x + sBoardPlaces[2 * i];
    slotY = y + sBoardPlaces[2 * i + 1];
    board->slotX[i] = slotX;
    board->slotY[i] = slotY;
    board->digimonIds[i] = digimonId;
    digimon = Digimon_Find(digimonId);
    Battle_SetPanelStat(member, digimonId, digimon->hp, digimon->mp);
    Battle_ReservePanel(member);
    Battle_CreatePanel(member, slotX, slotY);
}

/* 0x02073C64 Makes the board on the main screen. A second call uses the sprites that are there again, but puts another
 * image at another place for the reserve frame. */
void PartyBoard_Open(s16 x, s16 y, u16 palette)
{
    PartyBoard *board = &gPartyBoard;
    u32 *partyIds;
    s32 i;

    gPartyBoard.x = x;
    gPartyBoard.y = y;
    if (gPartyBoard.reserveFrame != NO_SPRITE) {
        Sprite_CreateAtMain(IMAGE_PARTY_SLOT, x + 8, y + 104, palette, 0, board->reserveFrame);
    } else {
        board->reserveFrame = Sprite_CreateMain(IMAGE_PARTY_RESERVE, 24, 152, palette, 0);
    }
    Sprite_SetPriorityMain(board->reserveFrame, 3);
    Sprite_SetOrderMain(board->reserveFrame, 63);
    for (i = 0; i < 5; i++) {
        board->markX[i] = x;
        board->markY[i] = y;
        if (board->slotFrames[i] != NO_SPRITE) {
            Sprite_CreateAtMain(IMAGE_PARTY_SLOT, x + sBoardPlaces[i * 2], y + sBoardPlaces[i * 2 + 1], palette, 0,
                                board->slotFrames[i]);
        } else {
            board->slotFrames[i] = Sprite_CreateMain(IMAGE_PARTY_SLOT, x + sBoardPlaces[i * 2],
                                                     y + sBoardPlaces[i * 2 + 1], palette, 0);
        }
        Sprite_SetPriorityMain(board->slotFrames[i], 3);
        Sprite_SetOrderMain(board->slotFrames[i], 63);
    }
    PartyBoard_AddMember(0, x, y);
    PartyBoard_AddMember(1, x, y);
    PartyBoard_AddMember(2, x, y);
    PartyBoard_AddMember(3, x, y);
    PartyBoard_AddMember(4, x, y);
    PartyBoard_AddMember(5, x, y);
    partyIds = Party_GetIds();
    for (i = 0; i < 8; i++) {
        if (partyIds[i] == 0) {
            board->members[i] = NONE;
            board->slotX[i] = x;
            board->slotY[i] = y;
            board->digimonIds[i] = 0;
        }
    }
}

/* 0x02073E78 exchanges two slots; the panels go to their places on a board at 0, 0 */
void PartyBoard_SwapSlots(s32 slotA, s32 slotB)
{
    u16 *members = gPartyBoard.members;
    u16 member = members[slotB];
    s32 digimonId = gPartyBoard.digimonIds[slotB];
    s16 x = gPartyBoard.slotX[slotB];
    s16 y = gPartyBoard.slotY[slotB];

    members[slotB] = members[slotA];
    gPartyBoard.digimonIds[slotB] = gPartyBoard.digimonIds[slotA];
    gPartyBoard.slotX[slotB] = gPartyBoard.slotX[slotA];
    gPartyBoard.slotY[slotB] = gPartyBoard.slotY[slotA];
    members[slotA] = member;
    gPartyBoard.digimonIds[slotA] = digimonId;
    gPartyBoard.slotX[slotA] = x;
    gPartyBoard.slotY[slotA] = y;
    /* original bug: the members are u16, so they are never -1 */
    if (members[slotA] != -1) {
        Battle_SetPanelPos(members[slotA], sBoardPlaces[slotA * 2], sBoardPlaces[slotA * 2 + 1]);
    }
    if (members[slotB] != -1) {
        Battle_SetPanelPos(members[slotB], sBoardPlaces[slotB * 2], sBoardPlaces[slotB * 2 + 1]);
    }
}

/* 0x02073F5C priority of the battle panel of a member */
void PartyBoard_SetPriority(s32 member, u16 priority)
{
    if (PartyBoard_FindSlot(member) == -1) {
        return;
    }
    Battle_SetPanelPriority(member, priority);
}

/* 0x02073F8C slot of a member, -1 = it is not on the board */
s32 PartyBoard_FindSlot(s32 member)
{
    s32 slot;

    for (slot = 0; slot < 8; slot++) {
        if (member == gPartyBoard.members[slot]) {
            return slot;
        }
    }
    return -1;
}

/* 0x02073FC0 member in a slot, 0xffff = empty */
u16 PartyBoard_GetMember(s32 slot)
{
    return gPartyBoard.members[slot];
}

/* 0x02073FD4 deletes the battle panel of a member and empties its slot */
void PartyBoard_RemoveMember(s32 member)
{
    s32 slot = PartyBoard_FindSlot(member);

    if (slot == -1) {
        return;
    }
    Battle_DeletePanel(member);
    gPartyBoard.members[slot] = NONE;
    gPartyBoard.digimonIds[slot] = 0;
    gPartyBoard.slotX[slot] = 0;
    gPartyBoard.slotY[slot] = 0;
}

/* 0x02074040 */
void PartyBoard_Close(void)
{
    s32 i;
    PartyBoard *board = &gPartyBoard;

    Sprite_DeleteMain(gPartyBoard.reserveFrame);
    gPartyBoard.reserveFrame = NO_SPRITE;
    gPartyBoard.x = 0;
    gPartyBoard.y = 0;
    for (i = 0; i < 5; i++) {
        Sprite_DeleteMain(board->slotFrames[i]);
        board->slotFrames[i] = NO_SPRITE;
        board->markX[i] = 0;
        board->markY[i] = 0;
    }
    PartyBoard_RemoveMember(0);
    PartyBoard_RemoveMember(1);
    PartyBoard_RemoveMember(2);
    PartyBoard_RemoveMember(3);
    PartyBoard_RemoveMember(4);
    PartyBoard_RemoveMember(5);
    Party_GetIds();
    ClearSlots();
}

/* 0x02074120 lets the gauges of a member run from these HP and MP to those the Digimon has now, after an item was used */
void PartyBoard_RunGauges(u16 member, s16 fromHp, s16 fromMp)
{
    s32 slot = PartyBoard_FindSlot(member);

    if (slot == -1) {
        return;
    }
    Battle_SetPanelStat(member, gPartyBoard.digimonIds[slot], fromHp, fromMp);
}

/* 0x02074164 puts the battle panel of a member at its slot; x and y = corner of the board */
void PartyBoard_MoveMember(s32 member, s32 x, s32 y)
{
    PartyBoard *board = &gPartyBoard;
    s32 slot = PartyBoard_FindSlot(member);

    if (slot == -1) {
        return;
    }
    board->slotX[slot] = x;
    board->slotY[slot] = y;
    Battle_SetPanelPos(member, x + sBoardPlaces[slot * 2], y + sBoardPlaces[slot * 2 + 1]);
}

/* 0x020741E0 moves the board with everything on it */
void PartyBoard_SetPos(s16 x, s16 y)
{
    s32 i;
    PartyBoard *board;

    gPartyBoard.x = x;
    gPartyBoard.y = y;
    board = &gPartyBoard;
    Sprite_SetPosMain(gPartyBoard.reserveFrame, x + 24, y + 152);
    for (i = 0; i < 5; i++) {
        board->markX[i] = x;
        board->markY[i] = y;
        Sprite_SetPosMain(board->slotFrames[i], x + sBoardPlaces[i * 2], y + sBoardPlaces[i * 2 + 1]);
    }
    PartyBoard_MoveMember(0, x, y);
    PartyBoard_MoveMember(1, x, y);
    PartyBoard_MoveMember(2, x, y);
    PartyBoard_MoveMember(3, x, y);
    PartyBoard_MoveMember(4, x, y);
    PartyBoard_MoveMember(5, x, y);
}

/* 0x020742D0 Which Digimon does an item reach? targets = three ids, 0 = not reached; the place in it is the number of the
 * Digimon in its row. zones = one bit for each slot of the row, bit 4 = the first (active), bit 3 = the first (reserve). */
void PartyBoard_GetTargets(void *targets, u32 zones, s32 reserve)
{
    u8 *targetBytes = targets;
    s32 count;
    PartyBoard *board;
    s32 i;

    /* the original clears the three ids byte by byte */
    targetBytes[0] = 0;
    targetBytes[1] = 0;
    targetBytes[2] = 0;
    targetBytes[3] = 0;
    targetBytes[4] = 0;
    targetBytes[5] = 0;
    targetBytes[6] = 0;
    targetBytes[7] = 0;
    targetBytes[8] = 0;
    targetBytes[9] = 0;
    targetBytes[10] = 0;
    targetBytes[11] = 0;
    board = &gPartyBoard;
    if (reserve == 0) {
        for (i = 0, count = 0; i < 5; i++) {
            s32 digimonId = board->digimonIds[i];

            if (digimonId != 0) {
                if (zones & (1 << (4 - i))) {
                    ((s32 *)targetBytes)[count] = digimonId;
                }
                count++;
            }
        }
    } else {
        for (i = 0, count = 0; i < 3; i++) {
            s32 digimonId = board->digimonIds[5 + i];

            if (digimonId != 0) {
                if (zones & (2 << (2 - i))) {
                    ((s32 *)targetBytes)[count] = digimonId;
                }
                count++;
            }
        }
    }
}

/* Small helpers for numbers and texts. */

/* 0x02074384 decimal digits of a number; 1 for 0 and for numbers with more than six digits */
s32 Number_CountDigits(s32 number)
{
    s32 digits;
    s32 divisor;

    if (number == 0) {
        return 1;
    }
    divisor = 1;
    for (digits = 1; digits < 8; digits++) {
        if (number / divisor == 0) {
            return digits - 1;
        }
        divisor *= 10;
    }
    return 1;
}

/* 0x020743D4 letters up to LETTER_END or CODE_PAGE_END; 0 when none of them is among the first 32 */
s32 Text_GetLength(u16 *text)
{
    s32 i;

    for (i = 0; i < 32; i++) {
        if (text[i] == CODE_PAGE_END || text[i] == LETTER_END) {
            return (s8)i;
        }
    }
    return 0;
}

/* 0x02074410 The same without the spaces, but with the end mark, so one more than the letters. Its only caller does not
 * use the answer. */
s32 Text_CountPrinted(u16 *text)
{
    s32 i;
    s32 count = 0;

    for (i = 0; i < 16; i++) {
        u16 letter = text[i];

        if (letter != LETTER_SPACE) {
            count++;
            if (letter == CODE_PAGE_END || letter == LETTER_END) {
                return (s8)count;
            }
        }
    }
    return 0;
}

/* 0x0207445C notes a value that ValueMove_Step shall move to a target, as number `index` of eight */
void ValueMove_Start(s32 index, s16 *value, s16 target, s16 step)
{
    gValueMoveVariables[index] = value;
    gValueMoveTargets[index] = target;
    gValueMoveSteps[index] = step;
}

/* 0x0207448C one step, called by the owner every frame; 1 = the target is reached */
s32 ValueMove_Step(s32 index)
{
    *gValueMoveVariables[index] += gValueMoveSteps[index];
    if (gValueMoveSteps[index] > 0) {
        if (*gValueMoveVariables[index] >= gValueMoveTargets[index]) {
            *gValueMoveVariables[index] = gValueMoveTargets[index];
            return 1;
        }
    } else if (gValueMoveSteps[index] < 0) {
        if (*gValueMoveVariables[index] <= gValueMoveTargets[index]) {
            *gValueMoveVariables[index] = gValueMoveTargets[index];
            return 1;
        }
    } else {
        *gValueMoveVariables[index] = gValueMoveTargets[index];
        return 1;
    }
    return 0;
}

/* 0x02074534 colour of the next texts: 0 white, 1 red, 2 grey, others white */
void Text_StartColor(u16 color)
{
    switch (color) {
    case 0:
        Text_StartWhite();
        break;
    case 1:
        Text_StartRed();
        break;
    case 2:
        Text_StartGrey();
        break;
    default:
        Text_StartWhite();
        break;
    }
}

/* 0x02074574 ends what Text_StartColor began with the same number */
void Text_EndColor(u16 color)
{
    switch (color) {
    case 0:
        Text_EndWhite();
        break;
    case 1:
        Text_EndRed();
        break;
    case 2:
        Text_EndGrey();
        break;
    default:
        Text_EndWhite();
        break;
    }
}

/* 0x020745B4 Finds the elements that the Digimon of a profile panel resists best and worst, compared with the average of
 * all eight (-1 = all are equal), and makes their icons, still outside the screen. */
void ProfilePanel_FindElements(ProfilePanel *panel)
{
    s32 i;
    s32 sum;
    s32 average;
    s32 max;
    s32 min;

    for (i = 0, sum = 0; i < 8; i++) {
        sum += panel->digimon->resist[i];
    }
    panel->bestElement = panel->worstElement = -1;
    average = sum / 8;
    min = average;
    max = average;
    for (i = 0; i < 8; i++) {
        if (panel->digimon->resist[i] > max) {
            panel->bestElement = i;
            max = panel->digimon->resist[i];
        }
        if (panel->digimon->resist[i] < min) {
            panel->worstElement = i;
            min = panel->digimon->resist[i];
        }
    }
    if (panel->bestElement != -1) {
        Window_AddSprite(gElementIcons[panel->bestElement], OFF_SCREEN, OFF_SCREEN, panel->bestPalette, 0, 0, 0, 0,
                         panel->window, 1);
    }
    if (panel->worstElement != -1) {
        Window_AddSprite(gElementIcons[panel->worstElement], OFF_SCREEN, OFF_SCREEN, panel->worstPalette, 0, 0, 0, 0,
                         panel->window, 2);
    }
}
