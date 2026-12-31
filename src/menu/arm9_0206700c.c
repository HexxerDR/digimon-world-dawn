/* arm9_0206700c: the panels of the menus (a Digimon with its values, skills, traits, equipment, items, lists).
 * 134 functions 0x0206700C-0x02074720 (the last, 020745B4, came from arm9_020745b4: it works on 0217F258; c2).
 *   .rodata 0x021191F8-0x021192A8
 *   .data   0x02125178-0x02125248
 *   .bss    0x0217EA10-0x02180F84
 * Flag: -ipa file. */
#include "types.h"
#include "shared/arm9_args.h"
#include "shared/arm9_game.h"
#include "shared/arm9_game_b.h"
#include "shared/arm9_game_c.h"
#include "shared/arm9_game_d.h"
#include "shared/arm9_game_e.h"
#include "shared/arm9_game_g.h"
#include "shared/arm9_lib.h"
#include "shared/arm9_lib_c.h"
#include "shared/globals.h"
#include "shared/globals_d.h"
#include "shared/globals_f.h"
#include "shared/ov02.h"

/* ---- records of other files ---- */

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
    s16 w;                  /* 0x12 */
    s16 h;                  /* 0x14 */
    u8 pad16[0xa];
    u16 *screen;            /* 0x20 */
    u8 pad24[5];
    u8 b29;
    s16 h2a;
    s16 h2c;
} Window;

/* A written text and the tiles it takes: 02051330, 02051BC4, 020525B0. */
typedef struct TextWindow {
    u32 flags;              /* 0x00: 1 = sub screen */
    s16 bg;                 /* 0x04 */
    s16 h6;
    s16 h8;
    s16 tile;               /* 0x0a */
    s16 palette;            /* 0x0c */
    s16 he;
    s16 h10;
    s16 width;              /* 0x12: tiles; 0 = not in use */
    s16 height;             /* 0x14 */
    s16 h16;
    s16 h18;
    void *pixels;           /* 0x1c */
    void *map;              /* 0x20 */
    s32 w24;
} TextWindow;               /* 0x28 */

/* A part of a screen that is copied to a background layer: 0204A3A4, 0204A3D0. */
typedef struct ScreenCopy {
    u8 bg;
    s16 unk2;
    s16 unk4;
    s16 x;
    s16 y;
    s16 srcX;
    s16 srcY;
    s16 width;
    s16 height;
    u16 *src;
    s16 srcWidth;
    s16 srcHeight;
} ScreenCopy;

/* A bar with a value: 02052EC8, 02052F98, 020533B4, 0205335C. */
typedef struct Gauge {
    u8 kind;                /* 0x00 */
    u8 bg;                  /* 0x01 */
    u16 tile;               /* 0x02 */
    u8 pal;                 /* 0x04 */
    u8 unk5;
    u8 unk6;
    u8 pad7;
    s32 value;              /* 0x08 */
    s32 min;                /* 0x0c */
    s32 max;                /* 0x10 */
    u8 pad14[0xa4 - 0x14];
} Gauge;                    /* 0xa4 */

/* A place in tiles inside a menu. */
typedef struct MenuPos {
    s16 x;
    s16 y;
} MenuPos;

/* What 0205FB14 makes a list from. */
typedef struct MenuParam {
    u16 **texts;            /* 0x00 */
    s16 *order;             /* 0x04 */
    u8 bg;                  /* 0x08 */
    u8 width;               /* 0x09 */
    s16 tile;               /* 0x0a */
    u16 palette;            /* 0x0c */
    s16 unkE;               /* 0x0e */
    s16 visible;            /* 0x10 */
    s16 total;              /* 0x12 */
    MenuPos *places;        /* 0x14 */
    u16 flags;              /* 0x18 */
    u16 unk1A;              /* 0x1a */
    s16 first;              /* 0x1c */
    TextWindow *lines;      /* 0x20 */
    u8 window;              /* 0x24 */
    u8 slots[8];            /* 0x25 */
} MenuParam;

typedef struct Species {
    u8 pad0[0x2e];
    u16 skill;              /* 0x2e */
    u8 pad30[0xd];
    u8 skillLevel[6];       /* 0x3d */
} Species;

/* 02032E4C */
typedef struct Skill {
    u8 pad0[2];
    s16 h2;
    u8 b4;
    u8 b5;
    u8 pad6[2];
    s16 h8;
    u8 pada[6];
    u32 low : 24;           /* 0x10 */
    u32 use5 : 1;
    u32 use4 : 1;
    u32 use3 : 1;
    u32 use2 : 1;
    u32 use1 : 1;
    u32 b29 : 2;
    u32 use0 : 1;
    u8 pad14[4];
    u8 b18;
} Skill;

/* 02032D88 */
typedef struct Item {
    u8 pad0[0x10];
    u32 low : 24;           /* 0x10 */
    u32 use5 : 1;
    u32 use4 : 1;
    u32 use3 : 1;
    u32 use2 : 1;
    u32 use1 : 1;
    u32 b29 : 2;
    u32 use0 : 1;
} Item;

/* 02032CCC */
typedef struct Equip {
    u8 pad0[2];
    u8 b2;
    u8 b3;
} Equip;

typedef struct Task {
    u8 pad0[0x10];
    void (*onEnd)(void);    /* 0x10 */
} Task;

/* The task of 0202A7C4 with what 0x02067588 puts in. */
typedef struct TouchTask {
    u8 pad0[0x50];
    s16 *result;            /* 0x50 */
    s16 value0;             /* 0x54 */
    u16 keys0;              /* 0x56 */
    s16 value1;             /* 0x58 */
    u16 keys1;              /* 0x5a */
} TouchTask;

typedef struct Rec68064 {
    u16 h0;
    u16 h2;
    s16 h4;
    s16 h6;
    s16 h8;
    s16 ha;
    u8 data[1];             /* 0x0c */
} Rec68064;

/* 0204F4FC */
typedef struct Grp68064 {
    u8 pad0[6];
    s16 h6;
    u8 pad8[2];
    s16 ha;
    u8 padc[0x1c];
    Rec68064 *w28;
} Grp68064;

/* ---- the panels of this file: window 0xff = drawn without a window; state 1 = in use, 2 = to be drawn ---- */

typedef struct PanelWork {
    s8 b0;                  /* 0x00: set of 0204E89C, -1 = none */
    s8 b1;                  /* 0x01: set of 0204E8B8, -1 = none */
    s16 users;              /* 0x02 */
    Task *task;             /* 0x04 */
    s32 touchTask;          /* 0x08: -1 = none */
} PanelWork;

typedef struct WindowMove {
    u8 active;
    u8 window;
    s16 x;
    s16 y;
    s16 dx;
    s16 dy;
    s16 speed;
} WindowMove;

typedef struct WindowMoveParam {
    u8 window;
    u8 pad1;
    s16 x;
    s16 y;
    s16 speed;
} WindowMoveParam;

typedef struct WindowClose {
    u16 step;
    u8 flags;
    u8 window;
    s16 width;              /* 0x04: percent */
    s16 height;             /* 0x06 */
    s16 speed;
} WindowClose;

typedef struct WindowCloseParam {
    u8 window;
    u8 flags;
} WindowCloseParam;

typedef struct Config020688C0 {
    u8 window;
    u8 pad1;
    s16 x;                  /* 0x02 */
    s16 y;                  /* 0x04 */
    u16 pad6;
    DigimonData *mon;           /* 0x08 */
    u16 frameAnim;          /* 0x0C */
    u16 cursorAnim;         /* 0x0E */
    u16 unk10;
    u16 digitAnim;          /* 0x12 */
    u16 unk14;
    u16 unk16[5];
    s16 unk20;
    s16 unk22;
    s16 unk24;
    u16 unk26;
    u16 flags;              /* 0x28 */
} Config020688C0;
/* 0217F258 */
typedef struct Slot020688C0 {
    u8 window;              /* 0x00 */
    u8 state;
    s16 x;                  /* 0x02 */
    s16 y;                  /* 0x04 */
    u16 pad6;
    DigimonData *mon;           /* 0x08 */
    s32 sprites[2];         /* 0x0C */
    u16 unk14;
    u16 unk16;
    u16 unk18;
    u16 pad1a;
    s32 digits[3];          /* 0x1C */
    u16 unk28;
    u16 unk2a;
    u8 pad2c[0xa4];
    u16 unkD0[5];
    s16 unkDA;
    s16 unkDC;
    s16 unkDE;
    u16 unkE0;
    u16 flags;              /* 0xE2 */
    s16 unkE4;
    u16 padE6;
    TextWindow text[5];     /* 0xE8 */
    s16 unk1B0;             /* 0x1B0: place of the greatest and of the smallest of the eight values, -1 = none */
    s16 unk1B2;
} Slot020688C0;             /* 0x1B4 */
/* what the caller fills in */
typedef struct PanelParam02069768 {
    u8 window;          /* 0x00 */
    u8 pad1;
    s16 x;              /* 0x02: tiles */
    s16 y;              /* 0x04 */
    s16 nameX;          /* 0x06 */
    s16 nameY;          /* 0x08 */
    u8 padA[2];
    DigimonData *mon;       /* 0x0C */
    u16 palFrame;       /* 0x10 */
    u16 palIcon;        /* 0x12 */
    u16 palMon;         /* 0x14 */
    u16 palGauge;       /* 0x16 */
    u16 unk18[5];       /* 0x18 */
    s16 priority;       /* 0x22 */
    s16 bg;             /* 0x24 */
    s16 tile;           /* 0x26 */
    u16 unk28;          /* 0x28 */
    u16 flags;          /* 0x2A: bit 0 = sub screen */
    u8 showStats;       /* 0x2C */
} PanelParam02069768;
/* 0218099C */
typedef struct Panel02069768 {
    u8 window;          /* 0x000 */
    u8 state;           /* 0x001 */
    s16 x;              /* 0x002 */
    s16 y;              /* 0x004 */
    s16 nameX;          /* 0x006 */
    s16 nameY;          /* 0x008 */
    u8 padA[2];
    DigimonData *mon;       /* 0x00C */
    s32 sprites[4];     /* 0x010 */
    u16 palFrame;       /* 0x020 */
    u16 palIcon;        /* 0x022 */
    u16 palMon;         /* 0x024 */
    u16 palGauge;       /* 0x026 */
    s16 priority;       /* 0x028 */
    u16 unk2A[5];       /* 0x02A */
    s16 bg;             /* 0x034 */
    s16 tile;           /* 0x036 */
    u16 unk38;          /* 0x038 */
    u16 flags;          /* 0x03A */
    s16 nextTile;       /* 0x03C */
    u8 pad3E[2];
    Gauge hp;           /* 0x040 */
    Gauge mp;           /* 0x0E4 */
    TextWindow text[9]; /* 0x188 */
    u8 showStats;       /* 0x2F0 */
    u8 pad2F1[3];
} Panel02069768;        /* 0x2F4 */
typedef struct StatParam0206AF00 {
    u8 window;          /* 0x00 */
    u8 pad1;
    s16 x;              /* 0x02 */
    s16 y;              /* 0x04 */
    s16 stats[4];       /* 0x06 */
    s16 bg;             /* 0x0E */
    s16 tile;           /* 0x10 */
    u16 palette;        /* 0x12 */
    u16 flags;          /* 0x14 */
} StatParam0206AF00;
/* 0217F0E8 */
typedef struct StatPanel0206B0F0 {
    u8 window;          /* 0x00 */
    u8 state;           /* 0x01 */
    s16 x;              /* 0x02: tiles */
    s16 y;              /* 0x04 */
    s16 stats[4];       /* 0x06: change of each stat */
    s16 bg;             /* 0x0E */
    s16 tile;           /* 0x10 */
    u16 palette;        /* 0x12 */
    u16 flags;          /* 0x14 */
    s16 h16;
    TextWindow text[4]; /* 0x18 */
} StatPanel0206B0F0;    /* 0xB8 */
typedef struct SkillParam0206B654 {
    u8 window;
    u8 b1;
    s16 x;
    s16 y;
    s16 h6;
    s16 h8;
    u16 ha;
    u16 hc;
    u16 he;
    u16 h10;
    s16 h12;
    s16 h14;
    u16 h16;
    u16 h18;
} SkillParam0206B654;
/* 0217EE10 */
typedef struct SkillPanel0206B654 {
    u8 window;
    u8 state;
    s16 x;
    s16 y;
    s16 h6;                 /* 0x06: place of the name */
    s16 h8;
    u16 ha;                 /* 0x0a: the skill, 0xffff = none */
    s32 w[4];               /* 0x0c */
    u16 h1c;
    u8 pad1e[2];
    s32 w20;
    u16 h24;
    u8 pad26[2];
    s32 w28;
    u16 h2c;
    s16 h2e;
    s16 h30;
    u16 h32;
    u16 h34;
    u16 h36;
    TextWindow text[4];     /* 0x38 */
} SkillPanel0206B654;       /* 0xd8 */
typedef struct SkillListParam0206C64C {
    u8 window;
    u8 b1;
    s16 x;
    s16 y;
    DigimonData *mon;
    u16 hc;
    u16 he;
    u16 h10;
    u16 h12;
    u16 h14[6];
    s16 h20;
    s16 h22;
    u16 h24;
    u16 h26;
} SkillListParam0206C64C;
/* 0217F9A0: six skills with name and three numbers */
typedef struct SkillList0206C64C {
    u8 window;              /* 0x000 */
    u8 state;               /* 0x001 */
    s16 x;                  /* 0x002 */
    s16 y;                  /* 0x004 */
    u8 pad6[2];
    DigimonData *mon;           /* 0x008 */
    u8 pad0c[0x10];
    u16 h1c;                /* 0x01c */
    u8 pad1e[2];
    s32 icons[6];           /* 0x020 */
    u16 h38;                /* 0x038 */
    u16 pad3a;
    s32 costs[6];           /* 0x03c */
    u16 palettes[6];        /* 0x054 */
    s32 frame;              /* 0x060 */
    u16 h64;
    u16 pad66;
    s32 arrow;              /* 0x068 */
    u16 h6c;
    s16 bg;                 /* 0x06e */
    s16 tile;               /* 0x070 */
    u16 h72;
    u16 flags;              /* 0x074 */
    u16 h76;
    TextWindow lines[4][6]; /* 0x078 */
    u16 *w438[6];
    s16 h450[6];
    u16 *w45c[6];
    s16 h474[6];
    u16 *w480[6];
    s16 h498[6];
    u16 *w4a4[6];
    s16 h4bc[6];
    s32 menus[4];           /* 0x4c8 */
    u8 b4d8;                /* 0x4d8: 1 = the fourth list in place of the third */
    u8 pad4d9[3];
} SkillList0206C64C;        /* 0x4dc */
typedef struct TraitParam0206DE4C {
    u8 window;
    u8 b1;
    s16 x;
    s16 y;
    s16 h6;
    s16 h8;
    u16 ha;
    s32 w0c;
    u16 h10;
    s16 h12;
    s16 h14;
    s16 h16;
    u16 h18;
    u16 h1a;
} TraitParam0206DE4C;
/* 0217ED74 */
typedef struct TraitPanel0206DE4C {
    u8 window;
    u8 state;
    s16 x;
    s16 y;
    s16 h6;                 /* 0x06: place of the name */
    s16 h8;
    u16 ha;                 /* 0x0a: the trait, 0xffff = none */
    s32 w0c;
    s32 w10;
    u16 h14;
    s16 h16;
    s16 h18;
    s16 h1a;
    u16 h1c;
    u16 h1e;
    u16 h20;
    u8 pad22[2];
    TextWindow text[3];     /* 0x24 */
} TraitPanel0206DE4C;       /* 0x9c */
typedef struct TraitListParam0206E1FC {
    u8 window;
    u8 pad1;
    s16 x;
    s16 y;
    u8 pad6[2];
    DigimonData *mon;           /* 0x08 */
    u16 hc;
    s16 he;
    s16 h10;
    u16 h12;
    u16 h14;
} TraitListParam0206E1FC;
/* 0217EEE8 */
typedef struct TraitList0206E1FC {
    u8 window;
    u8 state;
    s16 x;
    s16 y;
    u8 pad6[2];
    DigimonData *mon;           /* 0x08 */
    s32 title;              /* 0x0c */
    u16 h10;
    s16 h12;
    s16 h14;
    u16 h16;
    u16 h18;
    u16 h1a;
    TextWindow lines[4];    /* 0x1c */
    u16 *names[4];          /* 0xbc */
    s16 order[4];           /* 0xcc */
    s32 menu;               /* 0xd4 */
} TraitList0206E1FC;        /* 0xd8 */
/* 0217ECDC */
typedef struct EquipPanel0206E700 {
    u8 window;
    u8 state;
    s16 x;
    s16 y;
    u16 id;                 /* 0x06 */
    s32 sprites[2];         /* 0x08 */
    u16 h10;
    u16 h12;
    s16 h14;
    s16 h16;
    u16 h18;
    u16 h1a;
    u16 h1c;
    u8 pad1e[2];
    TextWindow text[3];     /* 0x20 */
} EquipPanel0206E700;       /* 0x98 */
typedef struct EquipParam0206E700 {
    u8 window;
    u8 pad1;
    s16 x;
    s16 y;
    u16 id;
    u16 h8;
    u16 ha;
    s16 hc;
    s16 he;
    u16 h10;
    u16 h12;
} EquipParam0206E700;
/* what the caller fills in */
typedef struct TypeParam0206F0DC {
    u8 window;          /* 0x00: 0xFF = no window */
    u8 pad1;
    s16 x;              /* 0x02: tiles */
    s16 y;              /* 0x04 */
    u8 pad6[2];
    DigimonData *mon;       /* 0x08 */
    u16 pal;            /* 0x0C */
    u16 unkE;           /* 0x0E */
    s16 unk10;          /* 0x10 */
    s16 unk12;          /* 0x12 */
    u16 unk14;          /* 0x14 */
    u16 flags;          /* 0x16: bit 0 = sub screen */
} TypeParam0206F0DC;
/* 0217EFC0 */
typedef struct TypePanel0206F0DC {
    u8 window;          /* 0x00 */
    u8 state;           /* 0x01 */
    s16 x;              /* 0x02 */
    s16 y;              /* 0x04 */
    u8 pad6[2];
    DigimonData *mon;       /* 0x08 */
    s32 sprTitle;       /* 0x0C */
    u16 pal;            /* 0x10 */
    u8 pad12[2];
    s32 sprIcon[3];     /* 0x14 */
    s32 sprValue[3];    /* 0x20 */
    u16 unk2C;          /* 0x2C */
    s16 unk2E;          /* 0x2E */
    s16 unk30;          /* 0x30 */
    u16 unk32;          /* 0x32 */
    u16 flags;          /* 0x34 */
    u16 unk36;          /* 0x36 */
    u8 pad38[0x128 - 0x38];
} TypePanel0206F0DC;    /* 0x128 */
/* 0217EBE0 */
typedef struct ItemPanel020700D8 {
    u8 window;
    u8 state;
    s16 x;
    s16 y;
    s16 h6;                 /* 0x06: place of the name */
    s16 h8;
    u16 ha;                 /* 0x0a: the item */
    s32 wc;
    u16 h10;
    u16 pad12;
    s32 w14;
    u16 h18;
    u16 pad1a;
    s32 w1c;
    u16 h20;
    s16 h22;
    s16 h24;
    u16 h26;
    u16 h28;
    u16 h2a;
    TextWindow text[2];     /* 0x2c */
} ItemPanel020700D8;        /* 0x7c */
typedef struct ItemParam020700D8 {
    u8 window;
    u8 pad1;
    s16 x;
    s16 y;
    s16 h6;
    s16 h8;
    u16 ha;
    u16 hc;
    u16 he;
    u16 h10;
    s16 h12;
    s16 h14;
    u16 h16;
    u16 h18;
} ItemParam020700D8;
/* what the caller fills in */
typedef struct ListParam02070A90 {
    u8 window;          /* 0x00: 0xFF = no window */
    u8 pad1;
    s16 x;              /* 0x02: tiles */
    s16 y;              /* 0x04 */
    u16 pal;            /* 0x06 */
    u16 palettes[6];    /* 0x08 */
    u8 pad14[2];
    s16 bg;             /* 0x16 */
    s16 tile;           /* 0x18 */
    u16 unk1A;          /* 0x1A */
    u16 flags;          /* 0x1C: bit 0 = sub screen */
    s16 first;          /* 0x1E */
} ListParam02070A90;
/* 0217F5C0 */
typedef struct ListPanel02070A90 {
    u8 window;          /* 0x000 */
    u8 state;           /* 0x001 */
    s16 x;              /* 0x002 */
    s16 y;              /* 0x004 */
    s16 count;          /* 0x006 */
    s32 icons[6];       /* 0x008 */
    u16 pal;            /* 0x020 */
    u8 pad22[2];
    s32 marks[6];       /* 0x024 */
    u16 palettes[6];    /* 0x03C */
    s16 bg;             /* 0x048 */
    s16 tile;           /* 0x04A */
    u16 unk4C;          /* 0x04C */
    u16 flags;          /* 0x04E */
    u16 unk50;          /* 0x050 */
    s16 first;          /* 0x052 */
    TextWindow nameLines[6];  /* 0x054 */
    TextWindow valueLines[7]; /* 0x144 */
    u16 *names[57];     /* 0x25C */
    s16 items[58];      /* 0x340 */
    u16 *values[6];     /* 0x3B4 */
    s16 rows[6];        /* 0x3CC */
    s32 nameMenu;       /* 0x3D8 */
    s32 valueMenu;      /* 0x3DC */
} ListPanel02070A90;    /* 0x3E0 */
/* 0217EB0C */
typedef struct ItemPanel02071724 {
    u8 window;
    u8 state;
    s16 x;
    s16 y;
    u16 h6;                 /* 0x06: the item */
    s32 w8;
    u16 hc;
    s16 he;
    s16 h10;
    u16 h12;
    u16 h14;
    u16 h16;
    TextWindow text[2];     /* 0x18 */
} ItemPanel02071724;        /* 0x68 */
typedef struct ItemParam02071724 {
    u8 window;
    u8 pad1;
    s16 x;
    s16 y;
    u16 h6;
    u16 h8;
    s16 ha;
    s16 hc;
    u16 he;
    u16 h10;
} ItemParam02071724;
typedef struct ListParam02071CA4 {
    u8 window;
    u8 pad1;
    s16 x;
    s16 y;
    u16 h6;
    u8 pad8[2];
    s16 ha;
    s16 hc;
    u16 he;
    u16 h10;
    s16 h12;
} ListParam02071CA4;
/* 0217FE7C */
typedef struct ListPanel02071CA4 {
    u8 window;
    u8 state;
    s16 x;
    s16 y;
    s16 count;              /* 0x006 */
    s32 w8[6];
    u16 h20;
    u8 pad22[0x26];
    s16 h48;
    s16 h4a;
    u16 h4c;
    u16 h4e;
    s16 h50;
    s16 h52;
    TextWindow lines[13];   /* 0x054 */
    u16 *names[0x83];       /* 0x25c */
    s16 items[0x84];        /* 0x468 */
    s32 menu;               /* 0x570 */
} ListPanel02071CA4;        /* 0x574 */
typedef struct BarParam02072428 {
    u8 window;
    u8 pad1;
    s16 x;
    s16 y;
    u8 pad6[2];
    DigimonData *mon;           /* 0x08 */
    u16 hc;
    u16 he;
    u16 h10;
    s16 h12;
    s16 h14;
    u16 h16;
} BarParam02072428;
/* 021803F0 */
typedef struct BarPanel02072428 {
    u8 window;
    u8 state;
    s16 x;
    s16 y;
    u8 pad6[2];
    DigimonData *mon;           /* 0x08 */
    s32 wc;
    u16 h10;
    u8 pad12[2];
    s32 w14;
    u16 h18;
    u16 h1a;
    s16 h1c;
    s16 h1e;
    u16 h20;
    s16 h22;
    TextWindow text[3];     /* 0x24 */
    Gauge hp;               /* 0x9c */
    Gauge mp;               /* 0x140 */
} BarPanel02072428;         /* 0x1e4 */
/* 0217EB74 */
typedef struct NamePanel02072F30 {
    u8 window;
    u8 state;
    s16 x;
    s16 y;
    u8 pad6[2];
    s32 w8;
    u16 hc;
    s16 he;
    u16 h10;
    s16 h12;
    u16 h14;
    s16 h16;
    u16 *name;              /* 0x18 */
    TextWindow text[2];     /* 0x1c */
} NamePanel02072F30;        /* 0x6c */
/* 0217EC5C */
typedef struct Slots02073C64 {
    u16 ids[8];      /* 0x00: 0xffff = free */
    s32 uids[8];     /* 0x10 */
    s16 slotX[8];    /* 0x30 */
    s16 slotY[8];    /* 0x40 */
    s16 markX[5];    /* 0x50 */
    s16 markY[5];    /* 0x5a */
    s32 marks[5];    /* 0x64 */
    s16 x;           /* 0x78 */
    s16 y;           /* 0x7a */
    s32 frame;       /* 0x7c */
} Slots02073C64;     /* 0x80 */

/* ---- 0x021191F8-0x021192A8 ---- */

typedef void (*SetFrame)(s32, s32, s32);

static const SetFrame g_arm9_021191F8[2] = { sub_0207c034, sub_0207c078 };
/* the places of the eight slots; the first five also those of the marks */
static const s16 g_arm9_02119200[8 * 2] = {
    8, 104, 56, 104, 104, 104, 152, 104,
    200, 104, 104, 152, 152, 152, 200, 152,
};
/* the windows of 0x020687D0: x, y, width, height */
static const s16 g_arm9_02119220[17 * 4] = {
    0, 0, 15, 16,
    32, 0, 15, 16,
    16, 0, 15, 16,
    48, 0, 15, 17,
    0, 24, 28, 14,
    0, 24, 30, 14,
    31, 24, 14, 14,
    31, 24, 16, 14,
    0, 39, 16, 10,
    16, 39, 16, 8,
    0, 52, 32, 7,
    32, 52, 14, 6,
    0, 59, 28, 4,
    32, 39, 30, 10,
    16, 47, 16, 4,
    0, 17, 20, 6,
    32, 0, 15, 16,
};

/* ---- 0x02125178-0x02125248 ---- */

static u16 g_arm9_02125178[4] = { 141, 142, 143, 145 };
static s16 g_arm9_02125190[4 * 2] = { 1, 0, 9, 0, 1, 2, 9, 2 };
static MenuPos g_arm9_02125180[4] = { { 2, 1 }, { 2, 3 }, { 2, 5 }, { 2, 7 } };
static MenuPos g_arm9_021251D0[6] = { { 4, 1 }, { 4, 3 }, { 4, 5 }, { 4, 7 }, { 4, 9 }, { 4, 11 } };
static MenuPos g_arm9_02125218[6] = { { 19, 1 }, { 19, 3 }, { 19, 5 }, { 19, 7 }, { 19, 9 }, { 19, 11 } };
static MenuPos g_arm9_021251B8[6] = { { 4, 1 }, { 4, 3 }, { 4, 5 }, { 4, 7 }, { 4, 9 }, { 4, 11 } };
static MenuPos g_arm9_021251A0[6] = { { 4, 1 }, { 4, 3 }, { 4, 5 }, { 4, 7 }, { 4, 9 }, { 4, 11 } };
static MenuPos g_arm9_02125200[6] = { { 16, 1 }, { 16, 3 }, { 16, 5 }, { 16, 7 }, { 16, 9 }, { 16, 11 } };
static MenuPos g_arm9_021251E8[6] = { { 14, 1 }, { 14, 3 }, { 14, 5 }, { 14, 7 }, { 14, 9 }, { 14, 11 } };
static MenuPos g_arm9_02125230[6] = { { 23, 1 }, { 23, 3 }, { 23, 5 }, { 23, 7 }, { 23, 9 }, { 23, 11 } };

/* ---- 0x0217EA10-0x02180F84: one list, sorted by size ---- */

PanelWork g_arm9_0217EA10;
s16 g_arm9_0217EA2C[8];                     /* values that move: the targets */
s16 g_arm9_0217EA1C[8];                     /* the steps */
s16 *g_arm9_0217EA3C[8];                    /* the values */
WindowClose g_arm9_0217EA5C[8];
WindowMove g_arm9_0217EAAC[8];
ItemPanel02071724 g_arm9_0217EB0C[1];
NamePanel02072F30 g_arm9_0217EB74;
ItemPanel020700D8 g_arm9_0217EBE0[1];
Slots02073C64 g_arm9_0217EC5C;
EquipPanel0206E700 g_arm9_0217ECDC[1];
TraitPanel0206DE4C g_arm9_0217ED74[1];
TraitList0206E1FC g_arm9_0217EEE8[1];
SkillPanel0206B654 g_arm9_0217EE10[1];
TypePanel0206F0DC g_arm9_0217EFC0[1];
StatPanel0206B0F0 g_arm9_0217F0E8[2];
Slot020688C0 g_arm9_0217F258[2];
ListPanel02070A90 g_arm9_0217F5C0[1];
SkillList0206C64C g_arm9_0217F9A0[1];
ListPanel02071CA4 g_arm9_0217FE7C[1];
BarPanel02072428 g_arm9_021803F0[3];
Panel02069768 g_arm9_0218099C[2];

/* ---- prototypes ---- */

void func_arm9_02067720(s32 k, s32 unused, TouchTask *o);
void func_arm9_02067C74(void);
void func_arm9_02067DF4(u8 a);
u8 func_arm9_02067E54(u8 id, s16 x, s16 y, s16 dx, s16 dy);
void func_arm9_02067F4C(void);
s32 func_arm9_02068064(WindowClose *o);
void func_arm9_0206828C(void);
void func_arm9_020682C4(u16 *buf, u16 fill, s16 pct, s16 w, s16 h);
void func_arm9_020684B8(u16 *buf, u16 v, s32 pct, s32 w, s16 h);
void func_arm9_02068770(void);
void func_arm9_020687A0(void);
void func_arm9_02068F40(void);
void func_arm9_0206A208(void);
void func_arm9_0206AF00(s16 idx, StatParam0206AF00 *s);
void func_arm9_0206AFCC(s16 idx);
void func_arm9_0206B0B0(s16 idx, s16 a, s16 b, s16 c, s16 d);
void func_arm9_0206B0F0(void);
void func_arm9_0206BD60(void);
void func_arm9_0206D2D8(s16 idx, DigimonData *mon);
void func_arm9_0206D5D8(void);
void func_arm9_0206E014(void);
void func_arm9_0206E584(void);
s32 func_arm9_0206EA6C(DigimonData *mon, s32 slot);
s32 func_arm9_0206EA90(u16 id);
void func_arm9_0206EC1C(void);
void func_arm9_0206F6A8(void);
void func_arm9_02070570(void);
void func_arm9_020711E0(void);
void func_arm9_02071A04(void);
void func_arm9_02072184(void);
void func_arm9_020729F4(void);
void func_arm9_020732AC(void);
u16 *func_arm9_020734D8(s16 id);
void func_arm9_02073524(u8 a, u8 b, u8 c, u8 d, u8 e, u8 f, s32 g, u8 h);
void func_arm9_02073B6C(u32 a, s32 x, s32 y);
s32 func_arm9_02073F8C(s32 id);
void func_arm9_02073FD4(s32 a);
void func_arm9_02074164(s32 a, s32 x, s32 y);
s32 func_arm9_02074384(s32 x);
s32 func_arm9_020743D4(u16 *arr);
s32 func_arm9_02074410(u16 *p);
void func_arm9_02074534(u16 x);
void func_arm9_02074574(u16 x);
void func_arm9_020745B4(Slot020688C0 *o);

static inline void clearAll(void)
{
    Slots02073C64 *t = &g_arm9_0217EC5C;
    s32 i;

    for (i = 0; i < 8; i++) {
        t->ids[i] = 0xffff;
        t->uids[i] = 0;
        t->slotX[i] = 0;
        t->slotY[i] = 0;
    }
}

/* 0x0206700C */
void func_arm9_0206700C(s32 x, s32 y, s32 a, s32 b, s32 c, u8 flag)
{
    Sprite *p;
    Sprite *q;
    Sprite *r;
    s16 yy;

    if (flag == 0) {
        p = sub_0207c2f4(a);
        q = sub_0207c2f4(b);
        r = sub_0207c2f4(c);
    } else {
        p = sub_0207c338(a);
        q = sub_0207c338(b);
        r = sub_0207c338(c);
    }
    yy = y;
    p->x = x;
    p->y = yy;
    q->x = x + 0xe;
    q->y = yy;
    r->x = x + 0x1c;
    r->y = yy;
}

/* 0x02067094 */
void func_arm9_02067094(s32 a, s32 b, s32 c, u16 n, s32 idx)
{
    SetFrame f;

    if (n == 0) {
        f = g_arm9_021191F8[idx];
        f(a, 0, -1);
        f(b, 0, -1);
        f(c, 0, -1);
        return;
    }
    if (n >= 100) {
        f = g_arm9_021191F8[idx];
        f(a, 5, -1);
        f(b, 5, -1);
        f(c, 5, -1);
        return;
    }
    if (n == 99) {
        f = g_arm9_021191F8[idx];
        f(a, 4, -1);
        f(b, 4, -1);
        f(c, 4, -1);
        return;
    }
    if (n == 1) {
        f = g_arm9_021191F8[idx];
        f(a, 1, -1);
        f(b, 0, -1);
        f(c, 0, -1);
        return;
    }
    if (n <= 0x21) {
        f = g_arm9_021191F8[idx];
        f(a, n / 9 + 1, -1);
        f(b, 0, -1);
        f(c, 0, -1);
        return;
    }
    if (n <= 0x42) {
        f = g_arm9_021191F8[idx];
        f(a, 4, -1);
        f(b, (n - 0x21) / 9 + 1, -1);
        f(c, 0, -1);
        return;
    }
    if (n > 99) return;
    f = g_arm9_021191F8[idx];
    f(a, 4, -1);
    f(b, 4, -1);
    f(c, (n - 0x42) / 9 + 1, -1);
}

/* 0x020672A4 */
void func_arm9_020672A4(s32 id, TextWindow *o, s32 bg, s32 tile, u16 palette, u16 flags)
{
    ScreenCopy c;
    u16 *text;

    if (o->width != 0 && o->height != 0) {
        sub_02051bc4(o);
        sub_0201a154(o, 0, sizeof(TextWindow));
    }
    c.bg = bg;
    c.unk2 = 0;
    c.unk4 = 0;
    c.x = 9;
    c.y = 2;
    c.srcX = 0;
    c.srcY = 0;
    c.width = 0x14;
    c.height = 4;
    c.src = NULL;
    c.srcWidth = 0x20;
    c.srcHeight = 0x20;
    if (flags & 1) {
        sub_0204a3d0(&c);
    } else {
        sub_0204a3a4(&c);
    }
    sub_020529ac();
    text = sub_0203df2c(id);
    o->bg = bg;
    o->tile = tile + 1;
    o->palette = palette;
    o->width = 0x14;
    o->height = 4;
    o->pixels = sub_0204a05c(0xa00);
    o->map = sub_0204a05c(0xa0);
    o->flags = flags;
    sub_02051330(o);
    sub_02052a0c(o, text, 0, 0x270f);
    sub_02052474(9, 2, o);
    sub_020529c4();
}

/* 0x020673DC */
void func_arm9_020673DC(u16 id, TextWindow *o, s32 bg, s32 tile, u16 palette, u16 flags)
{
    ScreenCopy c;
    u16 *text;

    if (o->width != 0 && o->height != 0) {
        sub_02051bc4(o);
        sub_0201a154(o, 0, sizeof(TextWindow));
    }
    c.bg = bg;
    c.unk2 = 0;
    c.unk4 = 0;
    c.x = 0x12;
    c.y = 0xf;
    c.srcX = 0;
    c.srcY = 0;
    c.width = 0xc;
    c.height = 4;
    c.src = NULL;
    c.srcWidth = 0x20;
    c.srcHeight = 0x20;
    if (flags & 1) {
        sub_0204a3d0(&c);
    } else {
        sub_0204a3a4(&c);
    }
    sub_020529ac();
    text = sub_0203df2c(id);
    o->bg = bg;
    o->tile = tile + 1;
    o->palette = palette;
    o->width = 0xc;
    o->height = 4;
    o->pixels = sub_0204a05c(0x600);
    o->map = sub_0204a05c(0x60);
    o->flags = flags;
    sub_02051330(o);
    sub_02052a0c(o, text, 0, 0x270f);
    sub_02052474(0x12, 0xf, o);
    sub_020529c4();
}

/* 0x02067514 */
void func_arm9_02067514(u8 a, u32 f)
{
    ScreenCopy c;
    c.bg = a;
    c.unk2 = 0;
    c.unk4 = 0;
    c.x = 0x12;
    c.y = 0xf;
    c.srcX = 0;
    c.srcY = 0;
    c.width = 0xc;
    c.height = 4;
    c.src = 0;
    c.srcWidth = 0x20;
    c.srcHeight = 0x20;
    if ((f & 1) != 0) {
        sub_0204a3d0(&c);
    } else {
        sub_0204a3a4(&c);
    }
}

/* 0x02067588 */
void func_arm9_02067588(s16 *a, s32 b, s16 c, s16 d, u16 e)
{
    if (g_arm9_0217EA10.touchTask != -1) {
        sub_0202b404(g_arm9_0217EA10.touchTask);
        g_arm9_0217EA10.touchTask = -1;
    }
    g_arm9_0217EA10.touchTask = sub_0202a7c4(0x38, 0, func_arm9_02067720);
    if (c != 0) {
        sub_0202b93c(0, 0xa8, 0x38, 0x10, 8, g_arm9_0217EA10.touchTask);
    }
    if (e != 0) {
        sub_0202b93c(0x38, 0xa8, 0x38, 0x10, 8, g_arm9_0217EA10.touchTask);
    }
    {
        TouchTask *p = sub_02082478(g_arm9_0217EA10.touchTask);
        p->result = a;
        p->value0 = b;
        p->keys0 = c;
        p->value1 = d;
        p->keys1 = e;
    }
}

/* 0x02067670 */
void func_arm9_02067670(s16 *a, s32 b, s16 c)
{
    if (g_arm9_0217EA10.touchTask != -1) {
        sub_0202b404(g_arm9_0217EA10.touchTask);
        g_arm9_0217EA10.touchTask = -1;
    }
    g_arm9_0217EA10.touchTask = sub_0202a7c4(0x38, 0, func_arm9_02067720);
    if (c != 0) {
        sub_0202b93c(4, 0xa0, 0x20, 0x18, 8, g_arm9_0217EA10.touchTask);
    }
    {
        TouchTask *p = sub_02082478(g_arm9_0217EA10.touchTask);
        p->result = a;
        p->value0 = b;
        p->keys0 = c;
        p->value1 = 0;
        p->keys1 = 0;
    }
}

/* 0x02067720 */
void func_arm9_02067720(s32 k, s32 unused, TouchTask *o)
{
    u16 m = o->keys0;
    if ((m & sub_02080abc()) != 0 || (sub_0208117c() != 0 && k == 0)) {
        *o->result = o->value0;
        if (g_arm9_0217EA10.touchTask == -1) {
            return;
        }
        sub_0202b404(g_arm9_0217EA10.touchTask);
        g_arm9_0217EA10.touchTask = -1;
        return;
    }
    m = o->keys1;
    if ((m & sub_02080abc()) != 0 || (sub_0208117c() != 0 && k == 1)) {
        *o->result = o->value1;
        if (g_arm9_0217EA10.touchTask == -1) {
            return;
        }
        sub_0202b404(g_arm9_0217EA10.touchTask);
        g_arm9_0217EA10.touchTask = -1;
    }
}

/* 0x020677E0 */
void func_arm9_020677E0(void)
{
    if (g_arm9_0217EA10.touchTask == -1) {
        return;
    }
    sub_0202b404(g_arm9_0217EA10.touchTask);
    g_arm9_0217EA10.touchTask = -1;
}

/* 0x02067810 */
void func_arm9_02067810(void)
{
    g_arm9_0217EA10.task = 0;
    g_arm9_0217EA10.users = 0;
}

/* 0x02067828 */
void func_arm9_02067828(void)
{
    s32 i;
    WindowMove *m;
    WindowClose *c;

    g_arm9_0217EA10.users = g_arm9_0217EA10.users + 1;
    if (g_arm9_0217EA10.task != 0) {
        return;
    }

    sub_0201a154(g_arm9_0217EAAC, -1, 0x60);
    m = g_arm9_0217EAAC;
    for (i = 0; i < 8; i++) {
        m->active = 0;
        m++;
    }

    sub_0201a154(g_arm9_0217EA5C, -1, 0x50);
    c = g_arm9_0217EA5C;
    for (i = 0; i < 8; i++) {
        c->flags = 0;
        c++;
    }

    __clear(g_arm9_0217F258, 0x368);
    __clear(g_arm9_0218099C, 0x5e8);
    __clear(g_arm9_0217F0E8, 0x170);
    __clear(g_arm9_0217EE10, 0xd8);
    __clear(g_arm9_0217F9A0, 0x4dc);
    __clear(g_arm9_0217ED74, 0x9c);
    __clear(g_arm9_0217EEE8, 0xd8);
    __clear(g_arm9_0217ECDC, 0x98);
    __clear(g_arm9_0217EFC0, 0x128);
    __clear(g_arm9_0217EBE0, 0x7c);
    __clear(g_arm9_0217F5C0, 0x3e0);
    __clear(g_arm9_0217EB0C, 0x68);
    __clear(g_arm9_0217FE7C, 0x574);
    __clear(g_arm9_021803F0, 0x1e4);
    __clear(&g_arm9_0217EB74, 0x6c);
    __clear(&g_arm9_0217EC5C, 0x80);
    g_arm9_0217EC5C.frame = -1;

    for (i = 0; i < 5; i++) {
        g_arm9_0217EC5C.marks[i] = -1;
    }

    for (i = 0; i < 8; i++) {
        g_arm9_0217EC5C.ids[i] = 0xffff;
    }

    g_arm9_0217EA10.b0 = -1;
    g_arm9_0217EA10.b1 = -1;
    g_arm9_0217EA10.touchTask = -1;

    g_arm9_0217EA10.task = sub_02082320(func_arm9_02067C74, 0x11e);
    g_arm9_0217EA10.task->onEnd = 0;
}

/* 0x02067C30 */
void func_arm9_02067C30(void)
{
    g_arm9_0217EA10.users--;
    if (g_arm9_0217EA10.users > 0) {
        return;
    }
    sub_0208244c(0x11e);
    g_arm9_0217EA10.task = 0;
    g_arm9_0217EA10.users = 0;
}

/* 0x02067C74 */
void func_arm9_02067C74(void)
{
    func_arm9_02068F40();
    func_arm9_0206A208();
    func_arm9_0206B0F0();
    func_arm9_0206BD60();
    func_arm9_0206D5D8();
    func_arm9_0206E014();
    func_arm9_0206E584();
    func_arm9_0206EC1C();
    func_arm9_0206F6A8();
    func_arm9_02070570();
    func_arm9_020711E0();
    func_arm9_02071A04();
    func_arm9_02072184();
    func_arm9_020729F4();
    func_arm9_020732AC();
    func_arm9_02067F4C();
    func_arm9_0206828C();
}

/* 0x02067CC0 */
void func_arm9_02067CC0(WindowMoveParam *src)
{
    s32 i;
    WindowMove *p;
    Window *r;

    i = 0;
    p = g_arm9_0217EAAC;
    do {
        if (p->active == 0) {
            break;
        }
        i++;
        p++;
    } while (i < 8);
    if (i == 8) {
        return;
    }
    p = &g_arm9_0217EAAC[i];
    r = sub_0204fbdc(src->window);
    p->active = 1;
    p->window = src->window;
    p->x = src->x;
    p->y = src->y;
    p->speed = src->speed;
    p->dx = p->x - r->x;
    if (p->dx < 0) {
        p->dx = -p->speed;
    } else if (p->dx > 0) {
        p->dx = p->speed;
    } else {
        p->dx = 0;
    }
    p->dy = p->y - r->y;
    if (p->dy < 0) {
        p->dy = -p->speed;
    } else if (p->dy > 0) {
        p->dy = p->speed;
    } else {
        p->dy = 0;
    }
}

/* 0x02067DB4 */
s32 func_arm9_02067DB4(u8 x)
{
    s32 i;
    WindowMove *p;
    p = g_arm9_0217EAAC;
    for (i = 0; i < 8; i++) {
        if (p->active & 1) {
            if (p->window == x) {
                return 0;
            }
        }
        p++;
    }
    return 1;
}

/* 0x02067DF4 */
void func_arm9_02067DF4(u8 a)
{
    s32 i;
    WindowMove *p;
    i = 0;
    p = g_arm9_0217EAAC;
    do {
        if ((p->active & 1) != 0 && p->window == a) {
            sub_0201a154(p, -1, 12);
            p->active = 0;
        }
        i++;
        p++;
    } while (i < 8);
}

/* 0x02067E54 */
u8 func_arm9_02067E54(u8 id, s16 x, s16 y, s16 dx, s16 dy)
{
    Window *r;
    s16 t1;
    s16 t2;
    u8 flag;

    flag = 0;
    r = sub_0204fbdc(id);
    if (r == NULL) {
        return 1;
    }
    t1 = r->x;
    t2 = r->y;
    t1 += dx;
    if (dx < 0) {
        if (t1 <= x) {
            flag |= 1;
            t1 = x;
        }
    } else if (dx > 0) {
        if (t1 >= x) {
            flag |= 1;
            t1 = x;
        }
    } else {
        flag |= 1;
    }
    t2 += dy;
    if (dy < 0) {
        if (t2 <= y) {
            flag |= 2;
            t2 = y;
        }
    } else if (dy > 0) {
        if (t2 >= y) {
            flag |= 2;
            t2 = y;
        }
    } else {
        flag |= 2;
    }
    sub_0204fbf8(id, t1, t2);
    return flag == 3;
}

/* 0x02067F4C */
void func_arm9_02067F4C(void)
{
    s32 i;
    WindowMove *p = g_arm9_0217EAAC;
    i = 0;
    do {
        if ((p->active & 1) != 0) {
            if (func_arm9_02067E54(p->window, p->x, p->y, p->dx, p->dy) == 1) {
                func_arm9_02067DF4(p->window);
            }
        }
        i++;
        p++;
    } while (i < 8);
}

/* 0x02067FA8 */
void func_arm9_02067FA8(WindowCloseParam *p)
{
    s32 i;
    WindowClose *e;
    for (i = 0; i < 8; i++) {
        if (g_arm9_0217EA5C[i].flags == 0) break;
    }
    if (i == 8) return;
    g_arm9_0217EA5C[i].step = 0;
    e = &g_arm9_0217EA5C[i];
    e->flags = 1;
    e->flags |= p->flags;
    e->window = p->window;
    e->width = 100;
    e->height = 100;
    e->speed = -15;
}

/* 0x02068024 */
s32 func_arm9_02068024(u8 x)
{
    s32 i;
    WindowClose *p;
    p = g_arm9_0217EA5C;
    for (i = 0; i < 8; i++) {
        if (p->flags & 1) {
            if (p->window == x) {
                return 0;
            }
        }
        p++;
    }
    return 1;
}

/* 0x02068064 */
s32 func_arm9_02068064(WindowClose *o)
{
    Window *e;
    Grp68064 *g;
    s16 n;

    e = sub_0204fbdc(o->window);
    g = sub_0204f4fc(e->b29);
    if (g->w28 == 0) {
        return 1;
    }
    n = 0;
    if (g->w28->h0 > 0x100) {
        n += 1;
    }
    if (g->w28->h2 > 0x100) {
        n += 2;
    }
    sub_0204add4(e->h2a, e->h2c, e->w, e->h, g->w28->h0 >> 3, g->w28->data, e->screen, n, g->h6 | (g->ha << 12));
    switch (o->step) {
    case 0:
        if (o->flags & 2) {
            sub_0204fe74(o->window, 0, 0, e->w, e->h, 0);
        }
        o->step = o->step + 1;
    case 1:
        o->height = o->height + o->speed;
        if (o->height <= 10) {
            o->height = 10;
            o->step = o->step + 1;
        }
        func_arm9_020684B8(e->screen, 0, o->height, e->w, e->h);
        sub_0204ff40(o->window);
        break;
    case 2:
        o->width = o->width + o->speed;
        if (o->width <= 0) {
            o->width = 0;
            o->step = o->step + 1;
        }
        func_arm9_020684B8(e->screen, 0, o->height, e->w, e->h);
        func_arm9_020682C4(e->screen, 0, o->width, e->w, e->h);
        sub_0204ff40(o->window);
        break;
    case 3:
        if (o->flags & 4) {
            o->flags = o->flags & ~4;
            if (o->window != 0xff) {
                sub_0204f99c(o->window);
                o->window = 0xff;
            }
        }
        sub_0201a154(o, -1, 10);
        o->flags = 0;
        return 1;
    }
    return 0;
}

/* 0x0206828C */
void func_arm9_0206828C(void)
{
    s32 i;
    WindowClose *p;
    i = 0;
    p = g_arm9_0217EA5C;
    do {
        if ((p->flags & 1) != 0) {
            func_arm9_02068064(p);
        }
        i++;
        p++;
    } while (i < 8);
}

/* 0x020682C4 */
void func_arm9_020682C4(u16 *buf, u16 fill, s16 pct, s16 w, s16 h)
{
    u16 c;
    u16 e1;
    u16 e2;
    long n;
    s32 i;
    s32 j;

    if (w % 2 != 0) {
        c = e2 = e1 = w / 2;
    } else {
        c = w / 2 - 1;
        e1 = w / 2;
        e2 = c + 1;
    }
    if (pct > 100) pct = 100;
    if (pct < 0) pct = 0;
    n = (pct * w / 100) / 2;
    for (i = 0; i < n; i++) {
        for (j = 0; j < h; j++) {
            buf[c + j * w - i] = buf[c + j * w - i - (w / 2 - n)];
            buf[e2 + j * w + i] = buf[e2 + j * w + i + (w / 2 - n)];
        }
    }
    for (i = n; i < e1; i++) {
        for (j = 0; j < h; j++) {
            buf[c + j * w - i] = fill;
            buf[e2 + j * w + i] = fill;
        }
    }
    if (e1 - n > 0) {
        for (j = 0; j < h; j++) {
            buf[j * w] = fill;
            buf[(j + 1) * w - 1] = fill;
        }
    }
}

/* 0x020684B8 */
void func_arm9_020684B8(u16 *buf, u16 v, s32 pct, s32 w, s16 h)
{
    u16 c;
    s32 n;
    u16 b;
    s32 a;
    s32 i;
    s32 k;

    if (h % 2 != 0) {
        b = h / 2;
        c = b;
        a = b;
    } else {
        a = (u16)(h / 2 - 1);
        b = h / 2;
        c = a + 1;
    }
    if (pct > 100) {
        pct = 100;
    }
    if (pct < 0) {
        pct = 0;
    }
    n = pct * h / 100 / 2;
    if (n <= 0) {
        n = 1;
    }
    for (i = 0; i < n; i++) {
        for (k = 0; k < w; k++) {
            buf[k + w * (a - i)] = buf[k + w * (a - i - (h / 2 - n))];
            buf[k + w * (c + i)] = buf[k + w * (c + i + (h / 2 - n))];
        }
    }
    for (i = n; i < b; i++) {
        for (k = 0; k < w; k++) {
            buf[k + w * (a - i)] = v;
            buf[k + w * (c + i)] = v;
        }
    }
    if (b - n > 0) {
        for (k = 0; k < w; k++) {
            buf[k] = v;
            buf[k + (h - 1) * w] = v;
        }
    }
}

/* 0x020686C8 */
void func_arm9_020686C8(s8 a, s8 b)
{
    char *const *p = sub_0205adf0(0x62);
    if (g_arm9_0217EA10.b0 != -1) {
        func_arm9_02068770();
    }
    g_arm9_0217EA10.b0 = a;
    sub_0204e89c(p, a, -1, b);
}

/* 0x0206871C */
void func_arm9_0206871C(s8 a, s8 b)
{
    char *const *p = sub_0205adf0(0x62);
    if (g_arm9_0217EA10.b1 != -1) {
        func_arm9_020687A0();
    }
    g_arm9_0217EA10.b1 = a;
    sub_0204e8b8(p, a, -1, b);
}

/* 0x02068770 */
void func_arm9_02068770(void)
{
    if (g_arm9_0217EA10.b0 == -1) {
        return;
    }
    sub_0204f4a4(g_arm9_0217EA10.b0);
    g_arm9_0217EA10.b0 = -1;
}

/* 0x020687A0 */
void func_arm9_020687A0(void)
{
    if (g_arm9_0217EA10.b1 == -1) {
        return;
    }
    sub_0204f4a4(g_arm9_0217EA10.b1);
    g_arm9_0217EA10.b1 = -1;
}

/* 0x020687D0 */
s32 func_arm9_020687D0(s32 k, s32 flags, s32 a, s32 b)
{
    WindowDesc c;
    s32 odd = flags & 1;

    if (odd != 0) {
        if (g_arm9_0217EA10.b1 == -1) {
            return 0xff;
        }
    } else {
        if (g_arm9_0217EA10.b0 == -1) {
            return 0xff;
        }
    }
    c.unk0 = flags;
    c.unk4 = a;
    c.unk8 = b;
    c.unkC = odd ? g_arm9_0217EA10.b1 : g_arm9_0217EA10.b0;
    c.unk10 = g_arm9_02119220[k * 4];
    c.unk14 = g_arm9_02119220[k * 4 + 1];
    c.unk18 = g_arm9_02119220[k * 4 + 2];
    c.unk1C = g_arm9_02119220[k * 4 + 3];
    c.unk20 = 0;
    c.unk22 = 0;
    c.unk24 = 0xffff;
    c.unk26 = 0xffff;
    c.unk28 = 0xffff;
    c.unk2C = 0;
    return sub_0204f510(&c);
}

/* 0x020688C0 */
void func_arm9_020688C0(s16 idx, Config020688C0 *src)
{
    Slot020688C0 *p = &g_arm9_0217F258[idx];
    Window *o;
    s32 i;

    if (p->state & 1) {
        return;
    }
    p->window = src->window;
    p->state = 3;
    p->x = src->x;
    p->y = src->y;
    p->mon = src->mon;
    p->unk14 = src->frameAnim;
    p->unk16 = src->cursorAnim;
    p->unk18 = src->cursorAnim;
    p->unk28 = src->digitAnim;
    p->unk2a = src->unk14;
    for (i = 0; i < 5; i++) {
        p->unkD0[i] = src->unk16[i];
    }
    p->unkDA = src->unk20;
    p->unkDC = src->unk22;
    p->unkDE = src->unk24;
    p->unkE0 = src->unk26;
    p->flags = src->flags | 8;
    p->unkE4 = 0x58;
    sub_0201a154(&p->text[0], 0, 0x28);
    sub_0201a154(&p->text[1], 0, 0x28);
    sub_0201a154(&p->text[2], 0, 0x28);
    sub_0201a154(&p->text[3], 0, 0x28);
    sub_0201a154(&p->text[4], 0, 0x28);

    o = sub_0204fbdc(p->window);
    if (p->flags & 1) {
        p->sprites[0] = sub_0207aaa8(0x1f3, (s16)((o->x + p->x) << 3), (s16)((o->y + p->y) << 3), src->frameAnim, 0);
        sub_0207c078(p->sprites[0], 1, -1);
        sub_0207d298(p->sprites[0], p->unkDA);
        p->sprites[1] = sub_0207aaa8(0x1ed, 0x3e7, 0x3e7, src->cursorAnim, 0);
        p->digits[0] = sub_0207aaa8(0x1f4, ((o->x + (p->x + 6)) << 3) + 2, (o->y + (p->y + 0xa)) << 3, src->digitAnim, 0);
        p->digits[1] = sub_0207aaa8(0x1f4, ((o->x + (p->x + 6)) << 3) + 0x10, (o->y + (p->y + 0xa)) << 3, src->digitAnim, 0);
        p->digits[2] = sub_0207aaa8(0x1f4, ((o->x + (p->x + 6)) << 3) + 0x1e, (o->y + (p->y + 0xa)) << 3, src->digitAnim, 0);
        sub_0207d298(p->digits[0], p->unkDA);
        sub_0207d298(p->digits[1], p->unkDA);
        sub_0207d298(p->digits[2], p->unkDA);
    } else {
        p->sprites[0] = sub_0207a944(0x1f3, (o->x + p->x) << 3, (o->y + p->y) << 3, src->frameAnim, 0);
        sub_0207c034(p->sprites[0], 1, -1);
        sub_0207d260(p->sprites[0], p->unkDA);
        p->sprites[1] = sub_0207a944(0x1ed, 0x3e7, 0x3e7, src->cursorAnim, 0);
        p->digits[0] = sub_0207a944(0x1f4, ((o->x + (p->x + 6)) << 3) + 2, (o->y + (p->y + 0xa)) << 3, src->digitAnim, 0);
        p->digits[1] = sub_0207a944(0x1f4, ((o->x + (p->x + 6)) << 3) + 0x10, (o->y + (p->y + 0xa)) << 3, src->digitAnim, 0);
        p->digits[2] = sub_0207a944(0x1f4, ((o->x + (p->x + 6)) << 3) + 0x1e, (o->y + (p->y + 0xa)) << 3, src->digitAnim, 0);
        sub_0207d260(p->digits[0], p->unkDA);
        sub_0207d260(p->digits[1], p->unkDA);
        sub_0207d260(p->digits[2], p->unkDA);
    }
    func_arm9_020745B4(p);
}

/* 0x02068CD8 */
s32 func_arm9_02068CD8(void)
{
    return 0x58;
}

/* 0x02068CE0 */
void func_arm9_02068CE0(s16 idx)
{
    Slot020688C0 *o = &g_arm9_0217F258[idx];

    if ((o->state & 1) == 0) {
        return;
    }
    if (o->text[0].width != 0 && o->text[0].height != 0) {
        sub_02051bc4(&o->text[0]);
        sub_0201a154(&o->text[0], 0, 0x28);
    }
    if (o->text[1].width != 0 && o->text[1].height != 0) {
        sub_02051bc4(&o->text[1]);
        sub_0201a154(&o->text[1], 0, 0x28);
    }
    if (o->text[2].width != 0 && o->text[2].height != 0) {
        sub_02051bc4(&o->text[2]);
        sub_0201a154(&o->text[2], 0, 0x28);
    }
    if (o->text[3].width != 0 && o->text[3].height != 0) {
        sub_02051bc4(&o->text[3]);
        sub_0201a154(&o->text[3], 0, 0x28);
    }
    if (o->text[4].width != 0 && o->text[4].height != 0) {
        sub_02051bc4(&o->text[4]);
        sub_0201a154(&o->text[4], 0, 0x28);
    }
    sub_0201a154(o, 0, 0x1b4);
}

/* 0x02068E00 */
void func_arm9_02068E00(s16 idx)
{
    Slot020688C0 *o = &g_arm9_0217F258[idx];
    s32 i;

    if ((o->state & 1) == 0) {
        return;
    }
    if ((o->flags & 1) != 0) {
        for (i = 0; i < 2; i++) {
            sub_0207ad14(o->sprites[i]);
        }
        for (i = 0; i < 3; i++) {
            sub_0207ad14(o->digits[i]);
        }
    } else {
        for (i = 0; i < 2; i++) {
            sub_0207ac54(o->sprites[i]);
        }
        for (i = 0; i < 3; i++) {
            sub_0207ac54(o->digits[i]);
        }
    }
    sub_02050304(o->window, 1, 999, 999);
    sub_02050304(o->window, 2, 999, 999);
}

/* 0x02068ECC */
void func_arm9_02068ECC(s16 a, DigimonData *b)
{
    Slot020688C0 *e;
    e = &g_arm9_0217F258[a];
    if ((e->state & 1) == 0) {
        return;
    }
    e->state = e->state | 2;
    e->mon = b;
    func_arm9_020745B4(e);
}

/* 0x02068F00 */
void func_arm9_02068F00(s16 idx, u16 a, u16 b, u16 c, u16 d, u16 e)
{
    Slot020688C0 *p;
    p = &g_arm9_0217F258[idx];
    if ((p->state & 1) == 0) {
        return;
    }
    p->unkD0[0] = a;
    p->unkD0[1] = b;
    p->unkD0[2] = c;
    p->unkD0[3] = d;
    p->unkD0[4] = e;
}

/* 0x02068F40 */
void func_arm9_02068F40(void)
{
    Sprite *p;
    s16 cnt;
    long i;
    long k;
    u16 *str;
    long r5;
    Window *r6;
    Slot020688C0 *e;
    TextWindow *r8;

    e = g_arm9_0217F258;
    for (r5 = 0; r5 < 2; r5++, e++) {
        if (!(e->state & 1)) continue;

        if (e->mon == 0) {
            if (e->flags & 1) {
                sub_0207c250(e->sprites[0], 16);
                sub_0207c250(e->sprites[1], 16);
                sub_0207c250(e->digits[0], 16);
                sub_0207c250(e->digits[1], 16);
                sub_0207c250(e->digits[2], 16);
            } else {
                sub_0207c21c(e->sprites[0], 16);
                sub_0207c21c(e->sprites[1], 16);
                sub_0207c21c(e->sprites[2], 16); /* one too far, as in the ROM (+0x14) */
                sub_0207c21c(e->digits[0], 16);
                sub_0207c21c(e->digits[1], 16);
                sub_0207c21c(e->digits[2], 16);
            }
        } else {
            if (e->flags & 1) {
                sub_0207c2bc(e->sprites[0], 16);
                sub_0207c2bc(e->sprites[1], 16);
                sub_0207c2bc(e->digits[0], 16);
                sub_0207c2bc(e->digits[1], 16);
                sub_0207c2bc(e->digits[2], 16);
            } else {
                sub_0207c284(e->sprites[0], 16);
                sub_0207c284(e->sprites[1], 16);
                sub_0207c284(e->digits[0], 16);
                sub_0207c284(e->digits[1], 16);
                sub_0207c284(e->digits[2], 16);
            }
        }

        if (e->window == 0xff) {
            if (e->flags & 1) {
                p = sub_0207c338(e->sprites[0]);
                if (p != 0) {
                    p->x = e->x << 3;
                    p->y = e->y << 3;
                }
                func_arm9_0206700C(((e->x + 6) << 3) + 2, (e->y + 10) << 3, e->digits[0], e->digits[1], e->digits[2], 1);
            } else {
                p = sub_0207c2f4(e->sprites[0]);
                if (p != 0) {
                    p->x = e->x << 3;
                    p->y = e->y << 3;
                }
                func_arm9_0206700C(((e->x + 6) << 3) + 2, (e->y + 10) << 3, e->digits[0], e->digits[1], e->digits[2], 0);
            }
        } else {
            r6 = sub_0204fbdc(e->window);
            sub_02050304(e->window, 1, ((e->x + r6->x) << 3) + 0x60,
                         ((e->y + r6->y) << 3) + 0x40);
            sub_02050304(e->window, 2, ((e->x + r6->x) << 3) + 0x60,
                         ((e->y + r6->y) << 3) + 0x50);
            if (e->flags & 1) {
                p = sub_0207c338(e->sprites[0]);
                if (p != 0) {
                    p->x = (r6->x + e->x) << 3;
                    p->y = (r6->y + e->y) << 3;
                }
                func_arm9_0206700C((r6->x + (e->x + 6)) << 3,
                             (r6->y + (e->y + 10)) << 3,
                             e->digits[0], e->digits[1], e->digits[2], 1);
            } else {
                p = sub_0207c2f4(e->sprites[0]);
                if (p != 0) {
                    p->x = (r6->x + e->x) << 3;
                    p->y = (r6->y + e->y) << 3;
                }
                func_arm9_0206700C((r6->x + (e->x + 6)) << 3,
                             (r6->y + (e->y + 10)) << 3,
                             e->digits[0], e->digits[1], e->digits[2], 0);
            }
        }

        /* tail */
        if (!(e->state & 2)) continue;
        e->state = e->state & ~2;

        k = e->unk1B0;
        if (k != -1) {
            sub_0205014c(D_02100F14[k],
                         ((e->x + r6->x) << 3) + 0x60,
                         ((e->y + r6->y) << 3) + 0x40,
                         e->unk16, 0, 0, 0, 0, e->window, 1);
        } else {
            sub_02050304(e->window, 1, 0x3e7, 0x3e7);
        }

        k = e->unk1B2;
        if (k != -1) {
            sub_0205014c(D_02100F14[k],
                         ((e->x + r6->x) << 3) + 0x60,
                         ((e->y + r6->y) << 3) + 0x50,
                         e->unk18, 0, 0, 0, 0, e->window, 2);
        } else {
            sub_02050304(e->window, 2, 0x3e7, 0x3e7);
        }

        sub_0204fe74(e->window, e->x, e->y, 0xe, 0xa, 0);
        if (e->mon == 0) {
            sub_0204ff40(e->window);
            continue;
        }

        if (e->flags & 1) {
            func_arm9_02067094(e->digits[0], e->digits[1], e->digits[2], e->mon->unk70, 1);
        } else {
            func_arm9_02067094(e->digits[0], e->digits[1], e->digits[2], e->mon->unk70, 0);
        }

        func_arm9_02074534(e->unkD0[0]);
        if (e->text[0].width != 0 && e->text[0].height != 0) {
            sub_02051bc4(&e->text[0]);
            sub_0201a154(&e->text[0], 0, 0x28);
        }
        if (e->mon->unk1D == 0xff) {
            str = sub_0203deb4(0x10);
        } else {
            str = sub_0203dcd4(e->mon->unk1D);
        }
        e->text[0].bg = e->unkDC;
        e->text[0].tile = e->unkDE + 1;
        e->text[0].palette = e->unkE0;
        e->text[0].width = 8;
        e->text[0].height = 2;
        e->text[0].pixels = sub_0204a05c(0x200);
        e->text[0].map = sub_0204a05c(0x20);
        e->text[0].flags = e->flags;
        sub_02051330(&e->text[0]);
        sub_02052a0c(&e->text[0], str, 0, 0x270f);
        sub_020525b0(&e->text[0], e->x + 5, e->y, e->window);
        func_arm9_02074574(e->unkD0[0]);
        func_arm9_02074534(e->unkD0[1]);
        if (e->text[1].width != 0 && e->text[1].height != 0) {
            sub_02051bc4(&e->text[1]);
            sub_0201a154(&e->text[1], 0, 0x28);
        }
        str = sub_0203ddb4(e->mon->growth);
        r8 = &e->text[1];
        r8->bg = e->unkDC;
        r8->tile = e->unkDE + 0x11;
        r8->palette = e->unkE0;
        r8->width = 8;
        r8->height = 2;
        r8->pixels = sub_0204a05c(0x200);
        r8->map = sub_0204a05c(0x20);
        r8->flags = e->flags;
        sub_02051330(r8);
        sub_02052a0c(r8, str, 0, 0x270f);
        sub_020525b0(r8, e->x + 5, e->y + 2, e->window);
        func_arm9_02074574(e->unkD0[1]);
        func_arm9_02074534(e->unkD0[2]);

        if (e->text[2].width != 0 && e->text[2].height != 0) {
            sub_02051bc4(&e->text[2]);
            sub_0201a154(&e->text[2], 0, 0x28);
        }
        for (i = 0, cnt = 0; i < 4; i++) {
            if (e->mon->skill[i] != -1) cnt++;
        }
        sub_0203dbac(7, cnt, 1);
        str = sub_0203c5e8(sub_0203deb4(0xf2));
        func_arm9_020743D4(str);
        r8 = &e->text[2];
        r8->bg = e->unkDC;
        r8->tile = e->unkDE + 0x21;
        r8->palette = e->unkE0;
        r8->width = 8;
        r8->height = 2;
        r8->pixels = sub_0204a05c(0x200);
        r8->map = sub_0204a05c(0x20);
        r8->flags = e->flags;
        sub_02051330(r8);
        sub_02052a0c(r8, str, 0, 0x270f);
        sub_020525b0(r8, e->x + 5, e->y + 4, e->window);
        func_arm9_02074574(e->unkD0[2]);
    }
}

/* 0x02069768 */
void func_arm9_02069768(s16 idx, PanelParam02069768 *param)
{
    Panel02069768 *panel = &g_arm9_0218099C[idx];
    Window *pos;
    s32 i;

    if (panel->state & 1) {
        return;
    }
    panel->window = param->window;
    panel->state = 3;
    panel->x = param->x;
    panel->y = param->y;
    panel->nameX = param->nameX;
    panel->nameY = param->nameY;
    panel->mon = param->mon;
    panel->palFrame = param->palFrame;
    panel->palIcon = param->palIcon;
    panel->palMon = param->palMon;
    panel->palGauge = param->palGauge;
    panel->priority = param->priority;
    for (i = 0; i < 5; i++) {
        panel->unk2A[i] = param->unk18[i];
    }
    panel->bg = param->bg;
    panel->tile = param->tile;
    panel->unk38 = param->unk28;
    panel->flags = param->flags;
    panel->nextTile = 0x4c;

    sub_0201a154(&panel->text[6], 0, 0x28);
    sub_0201a154(&panel->text[7], 0, 0x28);
    sub_0201a154(&panel->text[8], 0, 0x28);
    sub_0201a154(&panel->text[0], 0, 0x28);
    sub_0201a154(&panel->text[1], 0, 0x28);
    sub_0201a154(&panel->text[2], 0, 0x28);
    sub_0201a154(&panel->text[3], 0, 0x28);
    sub_0201a154(&panel->text[4], 0, 0x28);
    sub_0201a154(&panel->text[5], 0, 0x28);
    panel->showStats = param->showStats;
    pos = sub_0204fbdc(panel->window);

    if (panel->flags & 1) {
        panel->sprites[0] = sub_0207aaa8(0x1f3, (pos->x + panel->x) << 3, (pos->y + panel->y) << 3, param->palFrame, 0);
        sub_0207c078(panel->sprites[0], 0, -1);
        sub_0207d298(panel->sprites[0], panel->priority);
        panel->sprites[1] = sub_0207aaa8(0x1ed, (pos->x + panel->x) << 3, (pos->y + (panel->y - 5)) << 3, param->palIcon, 0);
        sub_0207d298(panel->sprites[1], panel->priority + 1);
        panel->sprites[2] = sub_02033448(panel->mon ? panel->mon->unk1A : 0, (pos->x + (panel->x + 9)) << 3,
                                      (pos->y + (panel->y - 2)) << 3, param->palMon, 0xffff);
        sub_0207d298(panel->sprites[1], panel->priority); /* the original sets [1] again, not [2] */
        panel->sprites[3] = sub_020335c0(panel->mon ? panel->mon->species : 0, (pos->x + (panel->x + 9)) << 3,
                                     (pos->y + (panel->y - 2)) << 3, param->palMon, 0xffff);
        sub_0207d298(panel->sprites[3], panel->priority);
    } else {
        panel->sprites[0] = sub_0207a944(0x1f3, (pos->x + panel->x) << 3, (pos->y + panel->y) << 3, param->palFrame, 0);
        sub_0207c034(panel->sprites[0], 0, -1);
        sub_0207d260(panel->sprites[0], panel->priority);
        panel->sprites[1] = sub_0207a944(0x1ed, (pos->x + panel->x) << 3, (pos->y + (panel->y - 5)) << 3, param->palIcon, 0);
        sub_0207d260(panel->sprites[1], panel->priority + 1);
        panel->sprites[2] = sub_020333c4(panel->mon ? panel->mon->unk1A : 0, (pos->x + (panel->x + 9)) << 3,
                                      (pos->y + (panel->y - 2)) << 3, param->palMon, 0xffff);
        sub_0207d260(panel->sprites[2], panel->priority + 1);
        panel->sprites[3] = sub_02033524(panel->mon ? panel->mon->species : 0, (pos->x + (panel->x + 9)) << 3,
                                     (pos->y + (panel->y - 2)) << 3, param->palMon, 0xffff);
        sub_0207d260(panel->sprites[3], panel->priority + 1);
    }

    panel->hp.kind = 0;
    panel->hp.bg = panel->bg;
    panel->hp.tile = panel->tile + 0x3b;
    panel->hp.pal = panel->palGauge;
    panel->hp.unk5 = 0;
    panel->hp.unk6 = 4;
    panel->hp.value = panel->mon ? panel->mon->hp : 0;
    panel->hp.min = 0;
    panel->hp.max = panel->mon ? panel->mon->hpMax : 0;
    if (panel->flags & 1) {
        sub_02052f98(&panel->hp);
    } else {
        sub_02052ec8(&panel->hp);
    }

    panel->mp.kind = 1;
    panel->mp.bg = panel->bg;
    panel->mp.tile = panel->tile + 0x3f;
    panel->mp.pal = panel->palGauge;
    panel->mp.unk5 = 0;
    panel->mp.unk6 = 4;
    panel->mp.value = panel->mon ? panel->mon->mp : 0;
    panel->mp.min = 0;
    panel->mp.max = panel->mon ? panel->mon->mpMax : 0;
    if (panel->flags & 1) {
        sub_02052f98(&panel->mp);
    } else {
        sub_02052ec8(&panel->mp);
    }

    if (panel->showStats) {
        StatParam0206AF00 stat;
        DigimonData mon;

        if (panel->mon) {
            sub_020075bc(panel->mon, &mon, sizeof(mon));
            if (sub_02032ae4(mon.id) == 0) {
                mon.id = 0;
            }
        }
        stat.window = panel->window;
        stat.x = panel->x + 9;
        stat.y = panel->y;
        stat.stats[0] = panel->mon ? sub_02055020(0, mon.id, &mon) : 0;
        stat.stats[1] = panel->mon ? sub_020550e8(0, mon.id, &mon) : 0;
        stat.stats[2] = panel->mon ? sub_020551b0(0, mon.id, &mon) : 0;
        stat.stats[3] = panel->mon ? sub_02055278(0, mon.id, &mon) : 0;
        stat.bg = panel->bg;
        stat.tile = panel->tile + panel->nextTile;
        stat.palette = panel->unk38;
        stat.flags = panel->flags;
        func_arm9_0206AF00(idx, &stat);
        panel->nextTile += 0x32;
    }
}

/* 0x02069DC0 */
/* i: set by all 16 callers, not used here */
s32 func_arm9_02069DC0(s32 i)
{
    return 0x7e;
}

/* 0x02069DC8 */
void func_arm9_02069DC8(s16 idx)
{
    Panel02069768 *p = &g_arm9_0218099C[idx];

    if ((p->state & 1) == 0) return;
    if (p->showStats != 0) {
        func_arm9_0206AFCC(idx);
    }
    sub_0205335c(&p->hp);
    sub_0205335c(&p->mp);
    if (p->text[0].width != 0 && p->text[0].height != 0) {
        sub_02051bc4(&p->text[0]);
        sub_0201a154(&p->text[0], 0, 0x28);
    }
    if (p->text[1].width != 0 && p->text[1].height != 0) {
        sub_02051bc4(&p->text[1]);
        sub_0201a154(&p->text[1], 0, 0x28);
    }
    if (p->text[2].width != 0 && p->text[2].height != 0) {
        sub_02051bc4(&p->text[2]);
        sub_0201a154(&p->text[2], 0, 0x28);
    }
    if (p->text[3].width != 0 && p->text[3].height != 0) {
        sub_02051bc4(&p->text[3]);
        sub_0201a154(&p->text[3], 0, 0x28);
    }
    if (p->text[4].width != 0 && p->text[4].height != 0) {
        sub_02051bc4(&p->text[4]);
        sub_0201a154(&p->text[4], 0, 0x28);
    }
    if (p->text[5].width != 0 && p->text[5].height != 0) {
        sub_02051bc4(&p->text[5]);
        sub_0201a154(&p->text[5], 0, 0x28);
    }
    if (p->text[6].width != 0 && p->text[6].height != 0) {
        sub_02051bc4(&p->text[6]);
        sub_0201a154(&p->text[6], 0, 0x28);
    }
    if (p->text[7].width != 0 && p->text[7].height != 0) {
        sub_02051bc4(&p->text[7]);
        sub_0201a154(&p->text[7], 0, 0x28);
    }
    if (p->text[8].width != 0 && p->text[8].height != 0) {
        sub_02051bc4(&p->text[8]);
        sub_0201a154(&p->text[8], 0, 0x28);
    }
    sub_0201a154(p, 0, 0x2f4);
}

/* 0x02069FC8 */
void func_arm9_02069FC8(s16 idx)
{
    s32 i;
    Panel02069768 *p = &g_arm9_0218099C[idx];
    if ((p->state & 1) == 0) return;
    i = 0;
    if ((p->flags & 1) != 0) {
        do {
            sub_0207ad14(p->sprites[i]);
            i++;
        } while (i < 4);
    } else {
        do {
            sub_0207ac54(p->sprites[i]);
            i++;
        } while (i < 4);
    }
}

/* 0x0206A030 */
void func_arm9_0206A030(s16 idx, DigimonData *s)
{
    Panel02069768 *e;
    DigimonData mon;
    s16 a;
    s16 b;
    s16 c;
    s16 d;

    e = &g_arm9_0218099C[idx];
    if ((e->state & 1) == 0) {
        return;
    }
    e->state = e->state | 2;
    e->mon = s;
    e->hp.kind = 0;
    e->hp.bg = e->bg;
    e->hp.tile = e->tile + 0x3b;
    e->hp.pal = e->palGauge;
    e->hp.unk5 = 0;
    e->hp.unk6 = 4;
    e->hp.value = e->mon != 0 ? e->mon->hp : 0;
    e->hp.min = 0;
    e->hp.max = e->mon != 0 ? e->mon->hpMax : 0;
    e->mp.kind = 1;
    e->mp.bg = e->bg;
    e->mp.tile = e->tile + 0x3f;
    e->mp.pal = e->palGauge;
    e->mp.unk5 = 0;
    e->mp.unk6 = 4;
    e->mp.value = e->mon != 0 ? e->mon->mp : 0;
    e->mp.min = 0;
    e->mp.max = e->mon != 0 ? e->mon->mpMax : 0;
    if (e->showStats == 0) {
        return;
    }
    if (e->mon != 0) {
        sub_020075bc(e->mon, &mon, 0x164);
        if (sub_02032ae4(mon.id) == 0) {
            mon.id = 0;
        }
    }
    a = e->mon != 0 ? sub_02055020(0, mon.id, &mon) : 0;
    b = e->mon != 0 ? sub_020550e8(0, mon.id, &mon) : 0;
    c = e->mon != 0 ? sub_020551b0(0, mon.id, &mon) : 0;
    d = e->mon != 0 ? sub_02055278(0, mon.id, &mon) : 0;
    func_arm9_0206B0B0(idx, a, b, c, d);
}

/* 0x0206A208 */
void func_arm9_0206A208(void)
{
    s32 i;
    Panel02069768 *p;
    s32 j;
    Sprite *o;
    Window *q;
    u16 *buf;
    TextWindow *b;
    DigimonData *mon;
    s32 w;

    p = g_arm9_0218099C;
    for (i = 0; i < 2; i++, p++) {
        if ((p->state & 1) == 0) {
            continue;
        }
        if (p->mon == 0) {
            if (p->flags & 1) {
                for (j = 0; j < 4; j++) {
                    sub_0207c250(p->sprites[j], 0x10);
                }
            } else {
                for (j = 0; j < 4; j++) {
                    sub_0207c21c(p->sprites[j], 0x10);
                }
            }
        } else {
            if (p->flags & 1) {
                for (j = 0; j < 4; j++) {
                    sub_0207c2bc(p->sprites[j], 0x10);
                }
            } else {
                for (j = 0; j < 4; j++) {
                    sub_0207c284(p->sprites[j], 0x10);
                }
            }
        }

        if (p->window == 0xff) {
            o = (p->flags & 1) ? sub_0207c338(p->sprites[0]) : sub_0207c2f4(p->sprites[0]);
            if (o != 0) {
                o->x = p->x << 3;
                o->y = p->y << 3;
            }
            o = (p->flags & 1) ? sub_0207c338(p->sprites[1]) : sub_0207c2f4(p->sprites[1]);
            if (o != 0) {
                o->x = p->x << 3;
                o->y = (p->y - 5) << 3;
            }
            o = (p->flags & 1) ? sub_0207c338(p->sprites[2]) : sub_0207c2f4(p->sprites[2]);
            if (o != 0) {
                o->x = (p->x + 9) << 3;
                o->y = (p->y - 2) << 3;
            }
            o = (p->flags & 1) ? sub_0207c338(p->sprites[3]) : sub_0207c2f4(p->sprites[3]);
            if (o != 0) {
                o->x = (p->x + 9) << 3;
                o->y = (p->y - 2) << 3;
            }
        } else {
            q = sub_0204fbdc(p->window);
            o = (p->flags & 1) ? sub_0207c338(p->sprites[0]) : sub_0207c2f4(p->sprites[0]);
            if (o != 0) {
                o->x = (q->x + p->x) << 3;
                o->y = (q->y + p->y) << 3;
            }
            o = (p->flags & 1) ? sub_0207c338(p->sprites[1]) : sub_0207c2f4(p->sprites[1]);
            if (o != 0) {
                o->x = (q->x + p->x) << 3;
                o->y = (q->y + (p->y - 5)) << 3;
            }
            o = (p->flags & 1) ? sub_0207c338(p->sprites[2]) : sub_0207c2f4(p->sprites[2]);
            if (o != 0) {
                o->x = (q->x + (p->x + 9)) << 3;
                o->y = (q->y + (p->y - 2)) << 3;
            }
            o = (p->flags & 1) ? sub_0207c338(p->sprites[3]) : sub_0207c2f4(p->sprites[3]);
            if (o != 0) {
                o->x = (q->x + (p->x + 9)) << 3;
                o->y = (q->y + (p->y - 2)) << 3;
            }
        }

        if ((p->state & 2) == 0) {
            continue;
        }
        p->state &= ~2;
        sub_0204fe74(p->window, p->nameX, p->nameY, 0xe, 5, 0);
        sub_0204fe74(p->window, p->x, p->y, 0xa, 0xa, 0);
        if (p->mon == 0) {
            sub_0204ff40(p->window);
            continue;
        }
        sub_020533b4(&p->hp, p->x + 2, p->y - 2, p->window);
        sub_020533b4(&p->mp, p->x + 9, p->y - 2, p->window);

        if (p->text[6].width != 0 && p->text[6].height != 0) {
            sub_02051bc4(&p->text[6]);
            sub_0201a154(&p->text[6], 0, 0x28);
        }
        buf = sub_0204a05c(0x14);
        sub_0203d86c(p->mon->hp, 4, buf, 0);
        buf[4] = 0xb;
        sub_0203d86c(p->mon->hpMax, 4, buf + 5, 0);
        b = &p->text[6];
        b->bg = p->bg;
        b->tile = p->tile + 0x43;
        b->palette = 4;
        b->width = 7;
        b->height = 1;
        b->pixels = sub_0204a05c(0xe0);
        b->map = sub_0204a05c(0xe);
        b->flags = p->flags;
        sub_02051330(b);
        sub_0205215c(b, 5);
        sub_02052a0c(b, buf, 0, 0x270f);
        sub_020525b0(b, p->x, p->y - 1, p->window);

        if (p->text[7].width != 0 && p->text[7].height != 0) {
            sub_02051bc4(&p->text[7]);
            sub_0201a154(&p->text[7], 0, 0x28);
        }
        buf = sub_0204a05c(0x14);
        sub_0203d86c(p->mon->mp, 4, buf, 0);
        buf[4] = 0xb;
        sub_0203d86c(p->mon->mpMax, 4, buf + 5, 0);
        b = &p->text[7];
        b->bg = p->bg;
        b->tile = p->tile + 0x4a;
        b->palette = 4;
        b->width = 7;
        b->height = 1;
        b->pixels = sub_0204a05c(0xe0);
        b->map = sub_0204a05c(0xe);
        b->flags = p->flags;
        sub_02051330(b);
        sub_0205215c(b, 5);
        sub_02052a0c(b, buf, 0, 0x270f);
        sub_020525b0(b, p->x + 7, p->y - 1, p->window);

        if (p->text[8].width != 0 && p->text[8].height != 0) {
            sub_02051bc4(&p->text[8]);
            sub_0201a154(&p->text[8], 0, 0x28);
        }
        buf = sub_0204a05c(6);
        sub_0203d86c(p->mon->level, 2, buf, 0);
        b = &p->text[8];
        b->bg = p->bg;
        b->tile = p->tile + 0x51;
        b->palette = 5;
        b->width = 2;
        b->height = 1;
        b->pixels = sub_0204a05c(0x40);
        b->map = sub_0204a05c(4);
        b->flags = p->flags;
        sub_02051330(b);
        sub_02052a0c(b, buf, 0, 0x270f);
        sub_020525b0(b, p->x + 0xc, p->y - 3, p->window);

        if (p->flags & 1) {
            sub_020334f8(p->mon->unk1A, p->sprites[2]);
            sub_02033688(p->mon->species, p->sprites[3]);
        } else {
            sub_020334cc(p->mon->unk1A, p->sprites[2]);
            sub_0203365c(p->mon->species, p->sprites[3]);
        }

        if (p->text[0].width != 0 && p->text[0].height != 0) {
            sub_02051bc4(&p->text[0]);
            sub_0201a154(&p->text[0], 0, 0x28);
        }
        mon = p->mon;
        b = &p->text[0];
        b->bg = p->bg;
        b->tile = p->tile + 1;
        b->palette = 1;
        b->width = 9;
        b->height = 2;
        b->pixels = sub_0204a05c(0x240);
        b->map = sub_0204a05c(0x24);
        b->flags = p->flags;
        sub_02051330(b);
        sub_02052a0c(b, (u16 *)mon->name, 0, 0x270f);
        sub_020525b0(b, p->nameX, p->nameY, p->window);
        func_arm9_02074534(p->unk2A[0]);

        if (p->text[1].width != 0 && p->text[1].height != 0) {
            sub_02051bc4(&p->text[1]);
            sub_0201a154(&p->text[1], 0, 0x28);
        }
        buf = sub_0204a05c(8);
        sub_0203d86c(p->mon->stat[0], 3, buf, 0);
        w = func_arm9_020743D4(buf);
        b = &p->text[1];
        b->bg = p->bg;
        b->tile = p->tile + 0x13;
        b->palette = p->unk38;
        b->width = 4;
        b->height = 2;
        b->pixels = sub_0204a05c(0x100);
        b->map = sub_0204a05c(0x10);
        b->flags = p->flags | 8;
        sub_02051330(b);
        sub_02052a0c(b, buf, 0, 0x270f);
        sub_020525b0(b, (p->x + 5) + (3 - w), p->y, p->window);
        func_arm9_02074574(p->unk2A[0]);
        func_arm9_02074534(p->unk2A[1]);

        if (p->text[2].width != 0 && p->text[2].height != 0) {
            sub_02051bc4(&p->text[2]);
            sub_0201a154(&p->text[2], 0, 0x28);
        }
        buf = sub_0204a05c(8);
        sub_0203d86c(p->mon->stat[1], 3, buf, 0);
        w = func_arm9_020743D4(buf);
        b = &p->text[2];
        b->bg = p->bg;
        b->tile = p->tile + 0x1b;
        b->palette = p->unk38;
        b->width = 4;
        b->height = 2;
        b->pixels = sub_0204a05c(0x100);
        b->map = sub_0204a05c(0x10);
        b->flags = p->flags | 8;
        sub_02051330(b);
        sub_02052a0c(b, buf, 0, 0x270f);
        sub_020525b0(b, (p->x + 5) + (3 - w), p->y + 2, p->window);
        func_arm9_02074574(p->unk2A[1]);
        func_arm9_02074534(p->unk2A[2]);

        if (p->text[3].width != 0 && p->text[3].height != 0) {
            sub_02051bc4(&p->text[3]);
            sub_0201a154(&p->text[3], 0, 0x28);
        }
        buf = sub_0204a05c(8);
        sub_0203d86c(p->mon->stat[2], 3, buf, 0);
        w = func_arm9_020743D4(buf);
        b = &p->text[3];
        b->bg = p->bg;
        b->tile = p->tile + 0x23;
        b->palette = p->unk38;
        b->width = 4;
        b->height = 2;
        b->pixels = sub_0204a05c(0x100);
        b->map = sub_0204a05c(0x10);
        b->flags = p->flags | 8;
        sub_02051330(b);
        sub_02052a0c(b, buf, 0, 0x270f);
        sub_020525b0(b, (p->x + 5) + (3 - w), p->y + 4, p->window);
        func_arm9_02074574(p->unk2A[2]);
        func_arm9_02074534(p->unk2A[3]);

        if (p->text[4].width != 0 && p->text[4].height != 0) {
            sub_02051bc4(&p->text[4]);
            sub_0201a154(&p->text[4], 0, 0x28);
        }
        buf = sub_0204a05c(8);
        sub_0203d86c(p->mon->stat[3], 3, buf, 0);
        w = func_arm9_020743D4(buf);
        b = &p->text[4];
        b->bg = p->bg;
        b->tile = p->tile + 0x2b;
        b->palette = p->unk38;
        b->width = 4;
        b->height = 2;
        b->pixels = sub_0204a05c(0x100);
        b->map = sub_0204a05c(0x10);
        b->flags = p->flags | 8;
        sub_02051330(b);
        sub_02052a0c(b, buf, 0, 0x270f);
        sub_020525b0(b, (p->x + 5) + (3 - w), p->y + 6, p->window);
        func_arm9_02074574(p->unk2A[3]);
        func_arm9_02074534(p->unk2A[4]);

        if (p->text[5].width != 0 && p->text[5].height != 0) {
            sub_02051bc4(&p->text[5]);
            sub_0201a154(&p->text[5], 0, 0x28);
        }
        buf = sub_0204a05c(8);
        sub_0203d86c(p->mon->unk52, 3, buf, 0);
        w = func_arm9_020743D4(buf);
        b = &p->text[5];
        b->bg = p->bg;
        b->tile = p->tile + 0x33;
        b->palette = p->unk38;
        b->width = 4;
        b->height = 2;
        b->pixels = sub_0204a05c(0x100);
        b->map = sub_0204a05c(0x10);
        b->flags = p->flags | 8;
        sub_02051330(b);
        sub_02052a0c(b, buf, 0, 0x270f);
        sub_020525b0(b, (p->x + 5) + (3 - w), p->y + 8, p->window);
        func_arm9_02074574(p->unk2A[4]);
    }
}

/* 0x0206AF00 */
void func_arm9_0206AF00(s16 idx, StatParam0206AF00 *s)
{
    StatPanel0206B0F0 *e = &g_arm9_0217F0E8[idx];

    if ((e->state & 1) != 0) {
        return;
    }
    e->window = s->window;
    e->state = 3;
    e->x = s->x;
    e->y = s->y;
    e->stats[0] = s->stats[0];
    e->stats[1] = s->stats[1];
    e->stats[2] = s->stats[2];
    e->stats[3] = s->stats[3];
    e->bg = s->bg;
    e->tile = s->tile;
    e->palette = s->palette;
    e->flags = s->flags;
    e->h16 = 0x32;
    sub_0201a154(&e->text[0], 0, 0x28);
    sub_0201a154(&e->text[1], 0, 0x28);
    sub_0201a154(&e->text[2], 0, 0x28);
    sub_0201a154(&e->text[3], 0, 0x28);
}

/* 0x0206AFCC */
void func_arm9_0206AFCC(s16 idx)
{
    StatPanel0206B0F0 *e = &g_arm9_0217F0E8[idx];
    if ((e->state & 1) == 0) {
        return;
    }
    if (e->text[0].width != 0 && e->text[0].height != 0) {
        sub_02051bc4(&e->text[0]);
        sub_0201a154(&e->text[0], 0, 0x28);
    }
    if (e->text[1].width != 0 && e->text[1].height != 0) {
        sub_02051bc4(&e->text[1]);
        sub_0201a154(&e->text[1], 0, 0x28);
    }
    if (e->text[2].width != 0 && e->text[2].height != 0) {
        sub_02051bc4(&e->text[2]);
        sub_0201a154(&e->text[2], 0, 0x28);
    }
    if (e->text[3].width != 0 && e->text[3].height != 0) {
        sub_02051bc4(&e->text[3]);
        sub_0201a154(&e->text[3], 0, 0x28);
    }
    sub_0201a154(e, 0, 0xb8);
}

/* 0x0206B0B0 */
void func_arm9_0206B0B0(s16 idx, s16 a, s16 b, s16 c, s16 d)
{
    StatPanel0206B0F0 *p;
    p = &g_arm9_0217F0E8[idx];
    if ((p->state & 1) == 0) {
        return;
    }
    p->state = p->state | 2;
    p->stats[0] = a;
    p->stats[1] = b;
    p->stats[2] = c;
    p->stats[3] = d;
}

/* 0x0206B0F0 */
void func_arm9_0206B0F0(void)
{
    s32 i;
    u16 *str;               /* [0]: 0x17 = plus, 0x18 = minus */
    s32 minus;
    s16 value;
    StatPanel0206B0F0 *panel;

    panel = g_arm9_0217F0E8;
    for (i = 0; i < 2; panel++, i++) {
        if ((panel->state & 1) && (panel->state & 2)) {
            panel->state &= ~2;
            sub_0204fe74(panel->window, panel->x, panel->y, 6, 10, 0);
            if (panel->text[0].width != 0 && panel->text[0].height != 0) {
                sub_02051bc4(&panel->text[0]);
                sub_0201a154(&panel->text[0], 0, sizeof(TextWindow));
            }
            if (panel->stats[0] != 0) {
                value = panel->stats[0];
                minus = 0;
                if (value < 0) {
                    minus = 1;
                    value *= -1;
                }
                str = sub_0204a05c(8);
                sub_0203d86c(value, func_arm9_02074384(value), str + 1, 0);
                if (minus) {
                    sub_020529dc();
                    str[0] = 0x18;
                } else {
                    sub_0205294c();
                    str[0] = 0x17;
                }
                func_arm9_020743D4(str);
                panel->text[0].bg = panel->bg;
                panel->text[0].tile = panel->tile + 0x13;
                panel->text[0].palette = panel->palette;
                panel->text[0].width = 4;
                panel->text[0].height = 2;
                panel->text[0].pixels = sub_0204a05c(0x100);
                panel->text[0].map = sub_0204a05c(0x10);
                panel->text[0].flags = panel->flags | 8;
                sub_02051330(&panel->text[0]);
                sub_02052a0c(&panel->text[0], str, 0, 9999);
                sub_020525b0(&panel->text[0], panel->x, panel->y, panel->window);
                if (minus) {
                    sub_020529f4();
                } else {
                    sub_02052964();
                }
            }
            if (panel->text[1].width != 0 && panel->text[1].height != 0) {
                sub_02051bc4(&panel->text[1]);
                sub_0201a154(&panel->text[1], 0, sizeof(TextWindow));
            }
            if (panel->stats[1] != 0) {
                value = panel->stats[1];
                minus = 0;
                if (value < 0) {
                    minus = 1;
                    value *= -1;
                }
                str = sub_0204a05c(8);
                sub_0203d86c(value, func_arm9_02074384(value), str + 1, 0);
                if (minus) {
                    sub_020529dc();
                    str[0] = 0x18;
                } else {
                    sub_0205294c();
                    str[0] = 0x17;
                }
                func_arm9_02074410(str);
                panel->text[1].bg = panel->bg;
                panel->text[1].tile = panel->tile + 0x1b;
                panel->text[1].palette = panel->palette;
                panel->text[1].width = 4;
                panel->text[1].height = 2;
                panel->text[1].pixels = sub_0204a05c(0x100);
                panel->text[1].map = sub_0204a05c(0x10);
                panel->text[1].flags = panel->flags | 8;
                sub_02051330(&panel->text[1]);
                sub_02052a0c(&panel->text[1], str, 0, 9999);
                sub_020525b0(&panel->text[1], panel->x, panel->y + 2, panel->window);
                if (minus) {
                    sub_020529f4();
                } else {
                    sub_02052964();
                }
            }
            if (panel->text[2].width != 0 && panel->text[2].height != 0) {
                sub_02051bc4(&panel->text[2]);
                sub_0201a154(&panel->text[2], 0, sizeof(TextWindow));
            }
            if (panel->stats[2] != 0) {
                value = panel->stats[2];
                minus = 0;
                if (value < 0) {
                    minus = 1;
                    value *= -1;
                }
                str = sub_0204a05c(8);
                sub_0203d86c(value, func_arm9_02074384(value), str + 1, 0);
                if (minus) {
                    sub_020529dc();
                    str[0] = 0x18;
                } else {
                    sub_0205294c();
                    str[0] = 0x17;
                }
                func_arm9_02074410(str);
                panel->text[2].bg = panel->bg;
                panel->text[2].tile = panel->tile + 0x23;
                panel->text[2].palette = panel->palette;
                panel->text[2].width = 4;
                panel->text[2].height = 2;
                panel->text[2].pixels = sub_0204a05c(0x100);
                panel->text[2].map = sub_0204a05c(0x10);
                panel->text[2].flags = panel->flags | 8;
                sub_02051330(&panel->text[2]);
                sub_02052a0c(&panel->text[2], str, 0, 9999);
                sub_020525b0(&panel->text[2], panel->x, panel->y + 4, panel->window);
                if (minus) {
                    sub_020529f4();
                } else {
                    sub_02052964();
                }
            }
            if (panel->text[3].width != 0 && panel->text[3].height != 0) {
                sub_02051bc4(&panel->text[3]);
                sub_0201a154(&panel->text[3], 0, sizeof(TextWindow));
            }
            if (panel->stats[3] != 0) {
                value = panel->stats[3];
                minus = 0;
                if (value < 0) {
                    minus = 1;
                    value *= -1;
                }
                str = sub_0204a05c(8);
                sub_0203d86c(value, func_arm9_02074384(value), str + 1, 0);
                if (minus) {
                    sub_020529dc();
                    str[0] = 0x18;
                } else {
                    sub_0205294c();
                    str[0] = 0x17;
                }
                func_arm9_02074410(str);
                panel->text[3].bg = panel->bg;
                panel->text[3].tile = panel->tile + 0x2b;
                panel->text[3].palette = panel->palette;
                panel->text[3].width = 4;
                panel->text[3].height = 2;
                panel->text[3].pixels = sub_0204a05c(0x100);
                panel->text[3].map = sub_0204a05c(0x10);
                panel->text[3].flags = panel->flags | 8;
                sub_02051330(&panel->text[3]);
                sub_02052a0c(&panel->text[3], str, 0, 9999);
                sub_020525b0(&panel->text[3], panel->x, panel->y + 6, panel->window);
                if (minus) {
                    sub_020529f4();
                } else {
                    sub_02052964();
                }
            }
        }
    }
}

/* 0x0206B654 */
void func_arm9_0206B654(s16 idx, SkillParam0206B654 *src)
{
    SkillPanel0206B654 *g;
    s32 i;
    Window *b;
    Skill *ent;

    g = &g_arm9_0217EE10[idx];
    if ((g->state & 1) != 0) {
        return;
    }
    g->window = src->window;
    g->state = 3;
    g->x = src->x;
    g->y = src->y;
    g->h6 = src->h6;
    g->h8 = src->h8;
    g->ha = src->ha;
    ent = sub_02032e4c(g->ha);
    g->h1c = src->hc;
    g->h2c = src->h10;
    g->h24 = src->he;
    g->h2e = src->h12;
    g->h30 = src->h14;
    g->h32 = src->h16;
    g->h34 = src->h18;
    g->h36 = 0xc0;
    sub_0201a154(&g->text[0], 0, 0x28);
    sub_0201a154(&g->text[1], 0, 0x28);
    sub_0201a154(&g->text[2], 0, 0x28);
    sub_0201a154(&g->text[3], 0, 0x28);

    if (g->window != 0xff) {
        b = sub_0204fbdc(g->window);
        if ((g->h34 & 1) != 0) {
            for (i = 0; i < 4; i++) {
                g->w[i] = sub_0207aaa8(g_arm9_02125178[i],
                    (b->x + (g->x + g_arm9_02125190[i * 2])) * 8,
                    (b->y + (g->y + g_arm9_02125190[i * 2 + 1])) * 8 + 0x10,
                    g->h1c, 0);
                sub_0207c078(g->w[i], 0, -1);
            }
            if (ent != 0) {
                g->w28 = sub_0203334c(ent->b4, (b->x + (g->x + 13)) * 8,
                    (b->y + (g->y + 4)) * 8, g->h2c, 0xffff);
            }
            g->w20 = sub_0207aaa8(0x1f2, (b->x + (g->x + 4)) * 8 + 3,
                (b->y + g->y) * 8, g->h24, 0);
        } else {
            for (i = 0; i < 4; i++) {
                g->w[i] = sub_0207a944(g_arm9_02125178[i],
                    (b->x + (g->x + g_arm9_02125190[i * 2])) * 8,
                    (b->y + (g->y + g_arm9_02125190[i * 2 + 1])) * 8 + 0x10,
                    g->h1c, 0);
                sub_0207c034(g->w[i], 0, -1);
            }
            if (ent != 0) {
                g->w28 = sub_020332d4(ent->b4, (b->x + (g->x + 13)) * 8,
                    (b->y + (g->y + 4)) * 8, g->h2c, 0xffff);
            }
            g->w20 = sub_0207a944(0x1f2, (b->x + (g->x + 4)) * 8 + 3,
                (b->y + g->y) * 8, g->h24, 0);
        }
    } else {
        if ((g->h34 & 1) != 0) {
            for (i = 0; i < 4; i++) {
                g->w[i] = sub_0207aaa8(g_arm9_02125178[i],
                    (g->x + g_arm9_02125190[i * 2]) * 8,
                    (g->y + g_arm9_02125190[i * 2 + 1]) * 8 + 0x10,
                    g->h1c, 0);
                sub_0207c078(g->w[i], 0, -1);
            }
            if (ent != 0) {
                g->w28 = sub_0203334c(ent->b4, (g->x + 13) * 8,
                    (g->y + 4) * 8, g->h2c, 0xffff);
            }
            g->w20 = sub_0207aaa8(0x1f2, (g->x + 4) * 8 + 3, g->y * 8, g->h24, 0);
        } else {
            for (i = 0; i < 4; i++) {
                g->w[i] = sub_0207a944(g_arm9_02125178[i],
                    (g->x + g_arm9_02125190[i * 2]) * 8,
                    (g->y + g_arm9_02125190[i * 2 + 1]) * 8 + 0x10,
                    g->h1c, 0);
                sub_0207c034(g->w[i], 0, -1);
            }
            if (ent != 0) {
                g->w28 = sub_020332d4(ent->b4, (g->x + 13) * 8,
                    (g->y + 4) * 8, g->h2c, 0xffff);
            }
            g->w20 = sub_0207a944(0x1f2, (g->x + 4) * 8 + 3, g->y * 8, g->h24, 0);
        }
    }
}

/* 0x0206BBCC */
void func_arm9_0206BBCC(s16 idx)
{
    SkillPanel0206B654 *e = &g_arm9_0217EE10[idx];
    if ((e->state & 1) == 0) {
        return;
    }
    if (e->text[0].width != 0 && e->text[0].height != 0) {
        sub_02051bc4(&e->text[0]);
        sub_0201a154(&e->text[0], 0, 0x28);
    }
    if (e->text[1].width != 0 && e->text[1].height != 0) {
        sub_02051bc4(&e->text[1]);
        sub_0201a154(&e->text[1], 0, 0x28);
    }
    if (e->text[2].width != 0 && e->text[2].height != 0) {
        sub_02051bc4(&e->text[2]);
        sub_0201a154(&e->text[2], 0, 0x28);
    }
    if (e->text[3].width != 0 && e->text[3].height != 0) {
        sub_02051bc4(&e->text[3]);
        sub_0201a154(&e->text[3], 0, 0x28);
    }
    sub_0201a154(e, 0, 0xd8);
}

/* 0x0206BCB0 */
void func_arm9_0206BCB0(s16 idx)
{
    s32 i;
    SkillPanel0206B654 *e = &g_arm9_0217EE10[idx];

    if ((e->state & 1) == 0) {
        return;
    }
    i = 0;
    if ((e->h34 & 1) != 0) {
        do {
            sub_0207ad14(e->w[i]);
            i++;
        } while (i < 4);
        sub_0207ad14(e->w28);
        sub_0207ad14(e->w20);
    } else {
        do {
            sub_0207ac54(e->w[i]);
            i++;
        } while (i < 4);
        sub_0207ac54(e->w28);
        sub_0207ac54(e->w20);
    }
}

/* 0x0206BD38 */
void func_arm9_0206BD38(s16 idx, u16 id)
{
    SkillPanel0206B654 *p = &g_arm9_0217EE10[idx];

    if ((p->state & 1) != 0) {
        p->state = p->state | 2;
        p->ha = id;
    }
}

/* 0x0206BD60 */
void func_arm9_0206BD60(void)
{
    s32 i;
    Window *sb;
    Skill *e8;
    s32 off;
    s32 off2;
    s32 i2;
    s32 j;
    Sprite *t;
    u16 *r5;
    u16 *d;
    SkillPanel0206B654 *g;

    g = g_arm9_0217EE10;
    if ((g_arm9_0217EE10[0].state & 1) == 0) {
        return;
    }
    e8 = sub_02032e4c(g->ha);
    if (e8 == 0) {
        if (g->h34 & 1) {
            sub_0207c250(g->w28, 0x10);
        } else {
            sub_0207c21c(g->w28, 0x10);
        }
    } else {
        if (g->h34 & 1) {
            sub_0207c2bc(g->w28, 0x10);
        } else {
            sub_0207c284(g->w28, 0x10);
        }
    }
    if (g->window == 0xff) {
        for (i = 0, off = 0; i < 4; i++, off += 2) {
            if (g->h34 & 1) {
                t = sub_0207c338(g->w[i]);
            } else {
                t = sub_0207c2f4(g->w[i]);
            }
            if (t != 0) {
                t->x = (g->x + g_arm9_02125190[off]) << 3;
                t->y = ((g->y + g_arm9_02125190[off + 1]) << 3) + 0x10;
            }
        }
        if (g->h34 & 1) {
            t = sub_0207c338(g->w28);
        } else {
            t = sub_0207c2f4(g->w28);
        }
        if (t != 0) {
            t->x = (g->x + 0xd) << 3;
            t->y = (g->y + 4) << 3;
        }
        if (g->h34 & 1) {
            t = sub_0207c338(g->w20);
        } else {
            t = sub_0207c2f4(g->w20);
        }
        if (t != 0) {
            t->x = ((g->x + 4) << 3) + 3;
            t->y = g->y << 3;
        }
    } else {
        sb = sub_0204fbdc(g->window);
        for (i2 = 0, off2 = 0; i2 < 4; i2++, off2 += 2) {
            if (g->h34 & 1) {
                t = sub_0207c338(g->w[i2]);
            } else {
                t = sub_0207c2f4(g->w[i2]);
            }
            if (t != 0) {
                t->x = (sb->x + (g->x + g_arm9_02125190[off2])) << 3;
                t->y = ((sb->y + (g->y + g_arm9_02125190[off2 + 1])) << 3) + 0x10;
            }
        }
        if (g->h34 & 1) {
            t = sub_0207c338(g->w28);
        } else {
            t = sub_0207c2f4(g->w28);
        }
        if (t != 0) {
            t->x = (sb->x + (g->x + 0xd)) << 3;
            t->y = (sb->y + (g->y + 4)) << 3;
        }
        if (g->h34 & 1) {
            t = sub_0207c338(g->w20);
        } else {
            t = sub_0207c2f4(g->w20);
        }
        if (t != 0) {
            t->x = ((sb->x + (g->x + 4)) << 3) + 3;
            t->y = (sb->y + g->y) << 3;
        }
    }

    if ((g->state & 2) == 0) {
        return;
    }
    g->state = g->state & ~2;
    if (g->h34 & 1) {
        r5 = sub_0204d82c(g->h24 * 16 + 0x900);
        sub_0200745c(sub_0204d86c(g->h24 * 16 + 0x900), r5, 0x20);
    } else {
        r5 = sub_0204d81c(g->h24 * 16 + 0x900);
        sub_0200745c(sub_0204d85c(g->h24 * 16 + 0x900), r5, 0x20);
    }
    if (e8 != 0) {
        if (g->h34 & 1) {
            sub_0203334c(e8->b4, (sb->x + (g->x + 0xd)) << 3, (sb->y + (g->y + 4)) << 3, g->h2c, g->w28);
            func_arm9_02073524(e8->use0, e8->use1, e8->use2, e8->use3, e8->use4, e8->use5, g->h24, 1);
        } else {
            sub_020332d4(e8->b4, (sb->x + (g->x + 0xd)) << 3, (sb->y + (g->y + 4)) << 3, g->h2c, g->w28);
            func_arm9_02073524(e8->use0, e8->use1, e8->use2, e8->use3, e8->use4, e8->use5, g->h24, 0);
        }
    }
    sub_0204fe74(g->window, g->x, g->y, 0xe, 0xb, 0);
    sub_020529ac();

    if (g->text[0].width != 0 && g->text[0].height != 0) {
        sub_02051bc4(&g->text[0]);
        sub_0201a154(&g->text[0], 0, 0x28);
    }
    {
        if (g->ha == 0xffff) {
            d = sub_0204a05c(0x16);
            for (j = 0; j < 9; j++) {
                d[j] = 0x18;
            }
            d[9] = 0xffff;
            r5 = d;
        } else {
            r5 = sub_0203d77c(g->ha);
        }
        g->text[0].bg = g->h2e;
        g->text[0].tile = g->h30 + 1;
        g->text[0].palette = g->h32;
        g->text[0].width = 0xa;
        g->text[0].height = 2;
        g->text[0].pixels = sub_0204a05c(0x280);
        g->text[0].map = sub_0204a05c(0x28);
        g->text[0].flags = g->h34;
        sub_02051330(&g->text[0]);
        sub_02052a0c(&g->text[0], r5, 0, 9999);
        sub_020525b0(&g->text[0], g->h6, g->h8, g->window);
    }
    if (g->text[1].width != 0 && g->text[1].height != 0) {
        sub_02051bc4(&g->text[1]);
        sub_0201a154(&g->text[1], 0, 0x28);
    }
    {
        r5 = sub_0204a05c(8);
        if (e8 == 0) {
            for (j = 0; j < 3; j++) {
                r5[j] = 0x18;
            }
            r5[3] = 0xffff;
        } else {
            sub_0203d86c(e8->h2, 3, r5, 0);
        }
        g->text[1].bg = g->h2e;
        g->text[1].tile = g->h30 + 0x15;
        g->text[1].palette = g->h32;
        g->text[1].width = 4;
        g->text[1].height = 2;
        g->text[1].pixels = sub_0204a05c(0x100);
        g->text[1].map = sub_0204a05c(0x10);
        g->text[1].flags = g->h34;
        sub_02051330(&g->text[1]);
        sub_02052a0c(&g->text[1], r5, 0, 9999);
        sub_020525b0(&g->text[1], g->x + 0xb, g->y, g->window);
    }
    if (g->text[2].width != 0 && g->text[2].height != 0) {
        sub_02051bc4(&g->text[2]);
        sub_0201a154(&g->text[2], 0, 0x28);
    }
    {
        r5 = sub_0204a05c(8);
        if (e8 == 0) {
            for (j = 0; j < 3; j++) {
                r5[j] = 0x18;
            }
            r5[3] = 0xffff;
        } else if (e8->b5 == 0) {
            sub_0203d86c(e8->h8, 3, r5, 0);
        } else {
            for (j = 0; j < 3; j++) {
                r5[j] = 0x18;
            }
            r5[3] = 0xffff;
        }
        g->text[2].bg = g->h2e;
        g->text[2].tile = g->h30 + 0x1d;
        g->text[2].palette = g->h32;
        g->text[2].width = 4;
        g->text[2].height = 2;
        g->text[2].pixels = sub_0204a05c(0x100);
        g->text[2].map = sub_0204a05c(0x10);
        g->text[2].flags = g->h34;
        sub_02051330(&g->text[2]);
        sub_02052a0c(&g->text[2], r5, 0, 9999);
        sub_020525b0(&g->text[2], g->x + 5, g->y + 2, g->window);
    }
    if (g->text[3].width != 0 && g->text[3].height != 0) {
        sub_02051bc4(&g->text[3]);
        sub_0201a154(&g->text[3], 0, 0x28);
    }
    {
        if (e8 != 0) {
            r5 = sub_0203d794(g->ha);
            g->text[3].bg = g->h2e;
            g->text[3].tile = g->h30 + 0x25;
            g->text[3].palette = g->h32;
            g->text[3].width = 0xd;
            g->text[3].height = 6;
            g->text[3].pixels = sub_0204a05c(0x9c0);
            g->text[3].map = sub_0204a05c(0x9c);
            g->text[3].flags = g->h34;
            sub_02051330(&g->text[3]);
            sub_02052a0c(&g->text[3], r5, 0, 9999);
            sub_020525b0(&g->text[3], g->x + 1, g->y + 5, g->window);
        }
    }
    sub_020529c4();
}

/* 0x0206C64C */
void func_arm9_0206C64C(s16 idx, SkillListParam0206C64C *src)
{
    SkillList0206C64C *e;
    Window *r5;
    Species *q;
    Skill *pr;
    MenuParam cfg;
    s32 i;
    s32 j;
    s32 idx7;
    u16 id;

    e = &g_arm9_0217F9A0[idx];
    q = sub_02032ba4(src->mon->species);

    if (e->state & 1) {
        return;
    }

    e->window = src->window;
    e->state = 3;
    e->x = src->x;
    e->y = src->y;
    e->mon = src->mon;
    for (i = 0; i < 6; i++) {
        e->palettes[i] = src->h14[i];
    }
    e->h38 = src->h12;
    e->h1c = src->hc;
    e->h64 = src->he;
    e->h6c = src->h10;
    e->bg = src->h20;
    e->tile = src->h22;
    e->h72 = src->h24;
    e->flags = src->h26;
    e->h76 = 0xfc;
    e->b4d8 = 0;

    if (e->window != 0xff) {
        r5 = sub_0204fbdc(e->window);
        if (e->flags & 1) {
            idx7 = 0;
            for (i = 0; i < 6; i++) {
                if (i == 5) {
                    id = q->skill;
                } else {
                    id = e->mon->equip[idx7++];
                }
                pr = sub_02032e4c(id);
                if (pr != 0) {
                    e->icons[i] = sub_0203334c(pr->b4,
                                              (r5->x + (e->x + 2)) * 8,
                                              i * 0x10 + (r5->y + (e->y + 3)) * 8,
                                              e->h38, 0xffff);
                    e->costs[i] = sub_0207aaa8(0x1f2,
                                              (r5->x + (e->x + 0x11)) * 8,
                                              i * 0x10 + (r5->y + (e->y + 1)) * 8,
                                              e->palettes[i], 0);
                }
            }
            e->frame = sub_0207aaa8(0x1f7,
                                  (r5->x + (e->x - 3)) * 8,
                                  (r5->y + (e->y - 3)) * 8,
                                  e->h64, 0);
            e->arrow = sub_0207aaa8(0x175,
                                  (r5->x + (e->x + 0x11)) * 8,
                                  (r5->y + (e->y + 0xe)) * 8,
                                  e->h6c, 0);
        } else {
            idx7 = 0;
            for (i = 0; i < 6; i++) {
                if (i == 5) {
                    id = q->skill;
                } else {
                    id = e->mon->equip[idx7++];
                }
                pr = sub_02032e4c(id);
                if (pr != 0) {
                    e->icons[i] = sub_020332d4(pr->b4,
                                             (r5->x + (e->x + 2)) * 8,
                                             i * 0x10 + (r5->y + (e->y + 3)) * 8,
                                             e->h38, 0xffff);
                    e->costs[i] = sub_0207a944(0x1f2,
                                             (r5->x + (e->x + 0x11)) * 8,
                                             i * 0x10 + (r5->y + (e->y + 1)) * 8,
                                             e->palettes[i], 0);
                }
            }
            e->frame = sub_0207a944(0x1f7,
                                  (r5->x + (e->x - 3)) * 8,
                                  (r5->y + (e->y - 3)) * 8,
                                  e->h64, 0);
            e->arrow = sub_0207a944(0x175,
                                  (r5->x + (e->x + 0x11)) * 8,
                                  (r5->y + (e->y + 0xe)) * 8,
                                  e->h6c, 0);
        }
    } else {
        if (e->flags & 1) {
            idx7 = 0;
            for (i = 0; i < 6; i++) {
                if (i == 5) {
                    id = q->skill;
                } else {
                    id = e->mon->equip[idx7++];
                }
                pr = sub_02032e4c(id);
                if (pr != 0) {
                    e->icons[i] = sub_0203334c(pr->b4,
                                             (e->x + 2) * 8,
                                             i * 0x10 + (e->y + 3) * 8,
                                             e->h38, 0xffff);
                    e->costs[i] = sub_0207aaa8(0x1f2,
                                             (e->x + 0x11) * 8,
                                             i * 0x10 + (e->y + 1) * 8,
                                             e->palettes[i], 0);
                }
            }
            e->frame = sub_0207aaa8(0x1f7,
                                  (e->x - 3) * 8 + 0x80,
                                  (e->y - 3) * 8 + 0x60,
                                  e->h64, 0);
            e->arrow = sub_0207aaa8(0x175,
                                  (e->x + 0x11) * 8,
                                  (e->y + 0xe) * 8,
                                  e->h6c, 0);
        } else {
            idx7 = 0;
            for (i = 0; i < 6; i++) {
                if (i == 5) {
                    id = q->skill;
                } else {
                    id = e->mon->equip[idx7++];
                }
                pr = sub_02032e4c(id);
                if (pr != 0) {
                    e->icons[i] = sub_020332d4(pr->b4,
                                             (e->x + 2) * 8,
                                             i * 0x10 + (e->y + 3) * 8,
                                             e->h38, 0xffff);
                    e->costs[i] = sub_0207a944(0x1f2,
                                             (e->x + 0x11) * 8,
                                             i * 0x10 + (e->y + 1) * 8,
                                             e->palettes[i], 0);
                }
            }
            e->frame = sub_0207a944(0x1f7,
                                  (e->x - 3) * 8 + 0x80,
                                  (e->y - 3) * 8 + 0x60,
                                  e->h64, 0);
            e->arrow = sub_0207a944(0x175,
                                  (e->x + 0x11) * 8,
                                  (e->y + 0xe) * 8,
                                  e->h6c, 0);
        }
    }

    idx7 = 0;
    for (i = 0; i < 6; i++) {
        if (i == 5) {
            id = q->skill;
        } else if (i == 4) {
            id = 0xffff;
        } else {
            id = e->mon->equip[idx7++];
        }
        pr = sub_02032e4c(id);
        if (pr != 0) {
            e->w438[i] = sub_0203d77c(id);
            e->h450[i] = i;
            e->w45c[i] = sub_0204a05c(6);
            e->h474[i] = i;
            sub_0203d86c(pr->h2, 3, e->w45c[i], 0);
            e->w480[i] = sub_0204a05c(6);
            e->h498[i] = i;
            if (pr->b5 == 0) {
                sub_0203d86c(pr->h8, 3, e->w480[i], 0);
            } else {
                u16 *p = e->w480[i];

                for (j = 0; j < 3; j++) {
                    p[j] = 0x18;
                }
                p[3] = 0xffff;
            }
            e->w4a4[i] = sub_0204a05c(0xa);
            e->h4bc[i] = i;
            sub_0203d86c(pr->b18, 3, e->w4a4[i] + 2, 0);
            e->w4a4[i][0] = 0;
            e->w4a4[i][1] = 0x2b;
            e->w4a4[i][2] = 0x35;
        } else {
            e->h450[i] = -1;
            e->h474[i] = -1;
            e->h498[i] = -1;
            e->h4bc[i] = -1;
        }
    }
    /* the names */
    cfg.texts = e->w438;
    cfg.order = e->h450;
    cfg.bg = e->bg;
    cfg.width = 0xa;
    cfg.tile = e->tile;
    cfg.palette = e->h72;
    cfg.unkE = -1;
    cfg.visible = 6;
    cfg.total = 6;
    cfg.places = g_arm9_021251B8;
    cfg.flags = e->flags;
    cfg.unk1A = 1;
    cfg.first = 0;
    cfg.lines = e->lines[0];
    cfg.window = src->window;
    for (i = 0; i < 8; i++) {
        cfg.slots[i] = 0;
    }
    e->menus[0] = sub_0205fb14(&cfg);

    /* Skill.h2 */
    cfg.texts = e->w45c;
    cfg.order = e->h474;
    cfg.bg = e->bg;
    cfg.width = 3;
    cfg.tile = e->tile + 0x78;
    cfg.palette = e->h72;
    cfg.unkE = -1;
    cfg.visible = 6;
    cfg.total = 6;
    cfg.places = g_arm9_021251E8;
    cfg.flags = e->flags | 8;
    cfg.unk1A = 1;
    cfg.first = 0;
    cfg.lines = e->lines[1];
    cfg.window = src->window;
    for (i = 0; i < 8; i++) {
        cfg.slots[i] = 0;
    }
    e->menus[1] = sub_0205fb14(&cfg);

    /* Skill.h8 */
    cfg.texts = e->w480;
    cfg.order = e->h498;
    cfg.bg = e->bg;
    cfg.width = 3;
    cfg.tile = e->tile + 0x9c;
    cfg.palette = e->h72;
    cfg.unkE = -1;
    cfg.visible = 6;
    cfg.total = 6;
    cfg.places = g_arm9_02125230;
    cfg.flags = e->flags | 8;
    cfg.unk1A = 1;
    cfg.first = 0;
    cfg.lines = e->lines[2];
    cfg.window = src->window;
    for (i = 0; i < 8; i++) {
        cfg.slots[i] = 0;
    }
    e->menus[2] = sub_0205fb14(&cfg);

    /* Skill.b18 */
    cfg.texts = e->w4a4;
    cfg.order = e->h4bc;
    cfg.bg = e->bg;
    cfg.width = 5;
    cfg.tile = e->tile + 0xc0;
    cfg.palette = e->h72;
    cfg.unkE = -1;
    cfg.visible = 6;
    cfg.total = 6;
    cfg.places = g_arm9_02125218;
    cfg.flags = e->flags | 2;
    cfg.unk1A = 1;
    cfg.first = 0;
    cfg.lines = e->lines[3];
    cfg.window = src->window;
    for (i = 0; i < 8; i++) {
        cfg.slots[i] = 0;
    }
    e->menus[3] = sub_0205fb14(&cfg);
}

/* 0x0206D084 */
void func_arm9_0206D084(s16 idx)
{
    SkillList0206C64C *p = &g_arm9_0217F9A0[idx];
    if ((p->state & 1) == 0) {
        return;
    }
    sub_0205fc44(p->menus[0]);
    sub_0205fc44(p->menus[1]);
    sub_0205fc44(p->menus[2]);
    sub_0205fc44(p->menus[3]);
    sub_0201a154(p, 0, sizeof(SkillList0206C64C));
}

/* 0x0206D0DC */
void func_arm9_0206D0DC(s16 idx)
{
    SkillList0206C64C *p = &g_arm9_0217F9A0[idx];
    s32 i;

    if ((p->state & 1) == 0) {
        return;
    }
    i = 0;
    if ((p->flags & 1) != 0) {
        do {
            sub_0207ad14(p->icons[i]);
            sub_0207ad14(p->costs[i]);
            i++;
        } while (i < 6);
        sub_0207ad14(p->frame);
        sub_0207ad14(p->arrow);
    } else {
        do {
            sub_0207ac54(p->icons[i]);
            sub_0207ac54(p->costs[i]);
            i++;
        } while (i < 6);
        sub_0207ac54(p->frame);
        sub_0207ac54(p->arrow);
    }
}

/* 0x0206D180 */
void func_arm9_0206D180(s16 idx)
{
    s32 i;
    SkillList0206C64C *p;
    Window *b;
    Species *c;
    Skill *ent;
    s32 k;
    u16 v;

    p = &g_arm9_0217F9A0[idx];
    b = sub_0204fbdc(p->window);
    c = sub_02032ba4(p->mon->species);
    if ((p->state & 1) == 0) {
        return;
    }
    k = 0;
    i = 0;
    for (; i < 6; i++) {
        if (i == 5) {
            v = c->skill;
        } else if (i == 4) {
            v = 0xffff;
        } else {
            v = p->mon->equip[k++];
        }
        ent = sub_02032e4c(v);
        if (ent != 0) {
            if ((p->flags & 1) != 0) {
                sub_0207ad14(p->icons[i]);
                p->icons[i] = sub_0203334c(ent->b4, (b->x + (p->x + 2)) << 3, i * 0x10 + ((b->y + (p->y + 3)) << 3), p->h38, 0xffff);
            } else {
                sub_0207ac54(p->icons[i]);
                p->icons[i] = sub_020332d4(ent->b4, (b->x + (p->x + 2)) << 3, i * 0x10 + ((b->y + (p->y + 3)) << 3), p->h38, 0xffff);
            }
        }
    }
}

/* 0x0206D2D8 */
void func_arm9_0206D2D8(s16 idx, DigimonData *mon)
{
    s32 t;
    s32 k;
    u16 *q;
    Species *info;
    SkillList0206C64C *p;
    Skill *e;
    s32 j;
    s32 i;
    u16 id;

    p = &g_arm9_0217F9A0[idx];
    if ((p->state & 1) == 0) return;
    p->state |= 2;
    p->mon = mon;
    info = sub_02032ba4(mon->species);
    j = 0;
    for (i = 0; i < 6; i++) {
        if (i == 5) {
            id = info->skill;
        } else if (i == 4) {
            id = 0xffff;
        } else {
            t = j++;
            id = p->mon->equip[t];
        }
        e = sub_02032e4c(id);
        if (e != 0) {
            p->w438[i] = sub_0203d77c(id);
            p->h450[i] = i;
            p->w45c[i] = sub_0204a05c(6);
            p->h474[i] = i;
            sub_0203d86c(e->h2, 3, p->w45c[i], 0);
            p->w480[i] = sub_0204a05c(6);
            p->h498[i] = i;
            if (e->b5 == 0) {
                sub_0203d86c(e->h8, 3, p->w480[i], 0);
            } else {
                q = p->w480[i];
                k = 0;
                do {
                    q[k] = 0x18;
                    k++;
                } while (k < 3);
                q[3] = 0xffff;
            }
            p->w4a4[i] = sub_0204a05c(10);
            p->h4bc[i] = i;
            sub_0203d86c(e->b18, 3, p->w4a4[i] + 2, 0);
            p->w4a4[i][0] = 0;
            p->w4a4[i][1] = 0x2b;
            p->w4a4[i][2] = 0x35;
        } else {
            p->h450[i] = -1;
            p->h474[i] = -1;
            p->h498[i] = -1;
            p->h4bc[i] = -1;
        }
    }
}

/* 0x0206D49C */
void func_arm9_0206D49C(s16 idx, DigimonData *mon)
{
    SkillList0206C64C *p;
    s32 k;

    p = &g_arm9_0217F9A0[idx];
    if ((p->state & 1) != 0) {
        p->b4d8 = (p->b4d8 == 0);
        if ((p->flags & 1) != 0) {
            if (p->b4d8 == 0) {
                k = 0;
                do {
                    sub_0207c2bc(p->costs[k], 0x10);
                    k++;
                } while (k < 6);
                sub_0207c078(p->frame, 0, -1);
            } else {
                k = 0;
                do {
                    sub_0207c250(p->costs[k], 0x10);
                    k++;
                } while (k < 6);
                sub_0207c078(p->frame, 1, -1);
            }
        } else if (p->b4d8 == 0) {
            k = 0;
            do {
                sub_0207c284(p->costs[k], 0x10);
                k++;
            } while (k < 6);
            sub_0207c034(p->frame, 0, -1);
        } else {
            k = 0;
            do {
                sub_0207c21c(p->costs[k], 0x10);
                k++;
            } while (k < 6);
            sub_0207c034(p->frame, 1, -1);
        }
        func_arm9_0206D2D8(idx, mon);
        sub_0204bfa4(0xd);
    }
}

/* 0x0206D5D8 */
void func_arm9_0206D5D8(void)
{
    Species *species;
    SkillList0206C64C *p = g_arm9_0217F9A0;
    Sprite *spr;
    Window *win;
    Skill *skill;
    u16 *src;
    s32 i;

    if (!(g_arm9_0217F9A0[0].state & 1)) {
        return;
    }
    species = sub_02032ba4(p->mon->species);

    if (p->window == 0xff) {
        if (p->flags & 1) {
            for (i = 0; i < 6; i++) {
                spr = sub_0207c338(p->icons[i]);
                if (spr != 0) {
                    spr->x = (p->x + 2) * 8;
                    spr->y = (p->y + 3) * 8 + i * 16;
                }
                spr = sub_0207c338(p->costs[i]);
                if (spr != 0) {
                    spr->x = (p->x + 0x11) * 8;
                    spr->y = (p->y + 1) * 8 + i * 16;
                }
            }
            spr = sub_0207c338(p->frame);
            if (spr != 0) {
                spr->x = (p->x - 3) * 8 + 0x80;
                spr->y = (p->y - 3) * 8 + 0x60;
            }
            spr = sub_0207c338(p->arrow);
            if (spr != 0) {
                spr->x = (p->x + 0x11) * 8;
                spr->y = (p->y + 0xe) * 8;
            }
        } else {
            for (i = 0; i < 6; i++) {
                sub_02032e4c(p->mon->equip[i]);
                spr = sub_0207c2f4(p->icons[i]);
                if (spr != 0) {
                    spr->x = (p->x + 2) * 8;
                    spr->y = (p->y + 3) * 8 + i * 16;
                }
                spr = sub_0207c2f4(p->costs[i]);
                if (spr != 0) {
                    spr->x = (p->x + 0x11) * 8;
                    spr->y = (p->y + 1) * 8 + i * 16;
                }
            }
            spr = sub_0207c2f4(p->frame);
            if (spr != 0) {
                spr->x = (p->x - 3) * 8 + 0x80;
                spr->y = (p->y - 3) * 8 + 0x60;
            }
            spr = sub_0207c2f4(p->arrow);
            if (spr != 0) {
                spr->x = (p->x + 0x11) * 8;
                spr->y = (p->y + 0xe) * 8;
            }
        }
    } else {
        win = sub_0204fbdc(p->window);
        if (p->flags & 1) {
            for (i = 0; i < 6; i++) {
                spr = sub_0207c338(p->icons[i]);
                if (spr != 0) {
                    spr->x = (win->x + (p->x + 2)) * 8;
                    spr->y = (win->y + (p->y + 3)) * 8 + i * 16;
                }
                spr = sub_0207c338(p->costs[i]);
                if (spr != 0) {
                    spr->x = (win->x + (p->x + 0x11)) * 8;
                    spr->y = (win->y + (p->y + 1)) * 8 + i * 16;
                }
            }
            spr = sub_0207c338(p->frame);
            if (spr != 0) {
                spr->x = (win->x + (p->x - 3)) * 8 + 0x80;
                spr->y = (win->y + (p->y - 3)) * 8 + 0x60;
            }
            spr = sub_0207c338(p->arrow);
            if (spr != 0) {
                spr->x = (win->x + (p->x + 0x11)) * 8;
                spr->y = (win->y + (p->y + 0xe)) * 8;
            }
        } else {
            for (i = 0; i < 6; i++) {
                spr = sub_0207c2f4(p->icons[i]);
                if (spr != 0) {
                    spr->x = (win->x + (p->x + 2)) * 8;
                    spr->y = (win->y + (p->y + 3)) * 8 + i * 16;
                }
                spr = sub_0207c2f4(p->costs[i]);
                if (spr != 0) {
                    spr->x = (win->x + (p->x + 0x11)) * 8;
                    spr->y = (win->y + (p->y + 1)) * 8 + i * 16;
                }
            }
            spr = sub_0207c2f4(p->frame);
            if (spr != 0) {
                spr->x = (win->x + (p->x - 3)) * 8 + 0x80;
                spr->y = (win->y + (p->y - 3)) * 8 + 0x60;
            }
            spr = sub_0207c2f4(p->arrow);
            if (spr != 0) {
                spr->x = (win->x + (p->x + 0x11)) * 8;
                spr->y = (win->y + (p->y + 0xe)) * 8;
            }
        }
    }

    if (!(p->state & 2)) {
        return;
    }
    p->state &= ~2;

    if (p->flags & 1) {
        for (i = 0; i < 6; i++) {
            if (i == 5) {
                skill = sub_02032e4c(species->skill);
            } else {
                skill = sub_02032e4c(p->mon->equip[i]);
            }
            src = sub_0204d82c(p->palettes[i] * 16 + 0x900);
            sub_0200745c(sub_0204d85c(p->palettes[i] * 16 + 0x900), src, 0x20);
            if (skill != 0) {
                if (p->mon->unk62[i] == 0xffff) {
                    if (p->mon->level < species->skillLevel[i]) {
                        sub_0207c250(p->icons[i], 0x10);
                    } else {
                        sub_0207c2bc(p->icons[i], 0x10);
                        func_arm9_02073524(skill->use0, skill->use1, skill->use2, skill->use3, skill->use4, skill->use5,
                                     p->palettes[i], 1);
                    }
                } else {
                    sub_0207c2bc(p->icons[i], 0x10);
                    func_arm9_02073524(skill->use0, skill->use1, skill->use2, skill->use3, skill->use4, skill->use5,
                                 p->palettes[i], 1);
                }
            }
        }
    } else {
        for (i = 0; i < 6; i++) {
            if (i == 5) {
                skill = sub_02032e4c(species->skill);
            } else {
                skill = sub_02032e4c(p->mon->equip[i]);
            }
            src = sub_0204d81c(p->palettes[i] * 16 + 0x900);
            sub_0200745c(sub_0204d85c(p->palettes[i] * 16 + 0x900), src, 0x20);
            if (skill != 0) {
                if (p->mon->unk62[i] == 0xffff) {
                    if (p->mon->level < species->skillLevel[i]) {
                        sub_0207c21c(p->icons[i], 0x10);
                    } else {
                        sub_0207c284(p->icons[i], 0x10);
                        func_arm9_02073524(skill->use0, skill->use1, skill->use2, skill->use3, skill->use4, skill->use5,
                                     p->palettes[i], 0);
                    }
                } else {
                    sub_0207c284(p->icons[i], 0x10);
                    func_arm9_02073524(skill->use0, skill->use1, skill->use2, skill->use3, skill->use4, skill->use5,
                                 p->palettes[i], 0);
                }
            }
        }
    }

    sub_0204fe74(p->window, p->x, p->y, 0x1c, 0xe, 0);
    sub_0205ffb8(p->menus[0]);
    sub_0205ffb8(p->menus[1]);
    if (p->b4d8 == 0) {
        sub_0205ffb8(p->menus[2]);
    } else {
        sub_0205ffb8(p->menus[3]);
    }
}

/* 0x0206DE4C */
void func_arm9_0206DE4C(s16 idx, TraitParam0206DE4C *s)
{
    TraitPanel0206DE4C *e = &g_arm9_0217ED74[idx];
    if ((e->state & 1) != 0) {
        return;
    }
    e->window = s->window;
    e->state = 3;
    e->x = s->x;
    e->y = s->y;
    e->h6 = s->h6;
    e->h8 = s->h8;
    e->ha = s->ha;
    e->w0c = s->w0c;
    sub_02032e70(e->ha);
    e->h14 = s->h10;
    e->h16 = s->h12;
    e->h18 = s->h14;
    e->h1a = s->h16;
    e->h1c = s->h18;
    e->h1e = s->h1a;
    e->h20 = 0xae;
    sub_0201a154(&e->text[0], 0, 0x28);
    sub_0201a154(&e->text[1], 0, 0x28);
    sub_0201a154(&e->text[2], 0, 0x28);
}

/* 0x0206DF24 */
void func_arm9_0206DF24(s16 idx)
{
    TraitPanel0206DE4C *e = &g_arm9_0217ED74[idx];
    if ((e->state & 1) == 0) {
        return;
    }
    if (e->text[0].width != 0 && e->text[0].height != 0) {
        sub_02051bc4(&e->text[0]);
        sub_0201a154(&e->text[0], 0, 0x28);
    }
    if (e->text[1].width != 0 && e->text[1].height != 0) {
        sub_02051bc4(&e->text[1]);
        sub_0201a154(&e->text[1], 0, 0x28);
    }
    if (e->text[2].width != 0 && e->text[2].height != 0) {
        sub_02051bc4(&e->text[2]);
        sub_0201a154(&e->text[2], 0, 0x28);
    }
    sub_0201a154(e, 0, 0x9c);
}

/* 0x0206DFDC */
/* idx: set by all 4 callers, not used here */
void func_arm9_0206DFDC(s16 idx)
{
}

/* 0x0206DFE0 */
/* w: set by all 21 callers, not used here */
void func_arm9_0206DFE0(s16 idx, u16 id, s32 w)
{
    TraitPanel0206DE4C *e;
    e = &g_arm9_0217ED74[idx];
    if ((e->state & 1) == 0) {
        return;
    }
    e->state = e->state | 2;
    e->ha = id;
    e->w0c = -1;
}

/* 0x0206E014 */
void func_arm9_0206E014(void)
{
    Window *r;
    TraitPanel0206DE4C *e;
    Sprite *t;

    e = g_arm9_0217ED74;

    if ((g_arm9_0217ED74[0].state & 1) == 0) {
        return;
    }
    sub_02032e70(e->ha);
    if (e->window == 0xff) {
        if (e->h1e & 1) {
            t = sub_0207c338(e->w10);
        } else {
            t = sub_0207c2f4(e->w10);
        }
        if (t != 0) {
            t->x = e->x << 3;
            t->y = (e->y + 10) << 3;
        }
    } else {
        r = sub_0204fbdc(e->window);
        if (e->h1e & 1) {
            t = sub_0207c338(e->w10);
        } else {
            t = sub_0207c2f4(e->w10);
        }
        if (t != 0) {
            t->x = (r->x + e->x) << 3;
            t->y = (r->y + (e->y + 10)) << 3;
        }
    }
    if ((e->state & 2) == 0) {
        return;
    }
    e->state = e->state & ~2;
    sub_0204fe74(e->window, 0, 0, r->w, r->h, 0);
    if (e->ha == 0xffff || e->ha == 0xff) {
        sub_0204ff40(e->window);
        return;
    }
    {
        u16 *v = sub_0203d800(e->ha);
        sub_02051724(e->window, e->h6, e->h8, 9, 2, v, e->h1a + 0x10001, e->h1c, e->h1e | 0x80);
        v = sub_0203d818(e->ha);
        sub_02051724(e->window, e->x, e->y, 0xe, 10, v, e->h1a + 0x10013, e->h1c, e->h1e | 0x80);
    }
}

/* 0x0206E1FC */
void func_arm9_0206E1FC(s16 idx, TraitListParam0206E1FC *in)
{
    TraitList0206E1FC *e;
    Window *r;
    MenuParam c;
    s32 i;

    e = &g_arm9_0217EEE8[idx];
    if ((e->state & 1) != 0) {
        return;
    }
    e->window = in->window;
    e->state = 3;
    e->x = in->x;
    e->y = in->y;
    e->mon = in->mon;
    e->h10 = in->hc;
    e->h12 = in->he;
    e->h14 = in->h10;
    e->h16 = in->h12;
    e->h18 = in->h14;
    e->h1a = 0x48;
    if (e->window != 0xff) {
        r = sub_0204fbdc(e->window);
        if (e->h18 & 1) {
            e->title = sub_0207aaa8(0x1f6, (r->x + (e->x + 9)) * 8, (r->y + (e->y - 1)) * 8, e->h10, 0);
        } else {
            e->title = sub_0207a944(0x1f6, (r->x + (e->x + 9)) * 8, (r->y + (e->y - 1)) * 8, e->h10, 0);
        }
    } else {
        if (e->h18 & 1) {
            e->title = sub_0207aaa8(0x1f6, (e->x + 9) * 8, (e->y - 1) * 8, e->h10, 0);
        } else {
            e->title = sub_0207a944(0x1f6, (e->x + 9) * 8, (e->y - 1) * 8, e->h10, 0);
        }
    }
    i = 0;
    do {
        if (sub_02032e70(e->mon->skill[i]) != 0) {
            e->names[i] = sub_0203d800(e->mon->skill[i]);
            e->order[i] = i;
        } else {
            e->order[i] = -1;
        }
        i = i + 1;
    } while (i < 4);
    c.texts = e->names;
    c.order = e->order;
    c.bg = e->h12;
    c.width = 9;
    c.tile = e->h14;
    c.palette = e->h16;
    c.unkE = -1;
    c.visible = 4;
    c.total = 4;
    c.places = g_arm9_02125180;
    c.flags = e->h18;
    c.unk1A = 1;
    c.first = 0;
    c.lines = e->lines;
    c.window = in->window;
    i = 0;
    do {
        c.slots[i] = 0;
        i++;
    } while (i < 8);
    e->menu = sub_0205fb14(&c);
}

/* 0x0206E484 */
void func_arm9_0206E484(s16 idx)
{
    TraitList0206E1FC *p;
    p = &g_arm9_0217EEE8[idx];
    if ((p->state & 1) == 0) {
        return;
    }
    sub_0205fc44(p->menu);
    sub_0201a154(p, 0, 0xd8);
}

/* 0x0206E4C0 */
void func_arm9_0206E4C0(s16 idx)
{
    TraitList0206E1FC *p;
    p = &g_arm9_0217EEE8[idx];
    if (!(p->state & 1)) {
        return;
    }
    if (p->h18 & 1) {
        sub_0207ad14(p->title);
    } else {
        sub_0207ac54(p->title);
    }
}

/* 0x0206E500 */
void func_arm9_0206E500(s16 idx, DigimonData *mon)
{
    s32 i;
    s16 m;
    TraitList0206E1FC *e;
    e = &g_arm9_0217EEE8[idx];
    if ((e->state & 1) == 0) return;
    e->state |= 2;
    e->mon = mon;
    i = 0;
    m = -1;
    for (; i < 4; i++) {
        if (sub_02032e70(e->mon->skill[i]) != 0) {
            e->names[i] = sub_0203d800(e->mon->skill[i]);
            e->order[i] = i;
        } else {
            e->order[i] = m;
        }
    }
}

/* 0x0206E584 */
void func_arm9_0206E584(void)
{
    Window *t;
    TraitList0206E1FC *p;
    Sprite *r;

    p = g_arm9_0217EEE8;
    if ((g_arm9_0217EEE8[0].state & 1) == 0) {
        return;
    }
    if (p->window == 0xff) {
        if ((p->h18 & 1) != 0) {
            r = sub_0207c338(p->title);
            if (r != 0) {
                r->x = (p->x + 9) * 8;
                r->y = (p->y - 1) * 8;
            }
        } else {
            r = sub_0207c2f4(p->title);
            if (r != 0) {
                r->x = (p->x + 9) * 8;
                r->y = (p->y - 1) * 8;
            }
        }
    } else {
        t = sub_0204fbdc(p->window);
        if ((p->h18 & 1) != 0) {
            r = sub_0207c338(p->title);
            if (r != 0) {
                r->x = (t->x + (p->x + 9)) * 8;
                r->y = (t->y + (p->y - 1)) * 8;
            }
        } else {
            r = sub_0207c2f4(p->title);
            if (r != 0) {
                r->x = (t->x + (p->x + 9)) * 8;
                r->y = (t->y + (p->y - 1)) * 8;
            }
        }
    }
    if ((p->state & 2) != 0) {
        p->state = p->state & ~2;
        sub_0204fe74(p->window, 0, 0, t->w, t->h, 0);
        sub_0205ffb8(p->menu);
    }
}

/* 0x0206E700 */
void func_arm9_0206E700(s16 idx, EquipParam0206E700 *in)
{
    EquipPanel0206E700 *rec;
    Equip *q;
    Window *t;

    rec = &g_arm9_0217ECDC[idx];
    if (rec->state & 1) {
        return;
    }
    rec->window = in->window;
    rec->state = 3;
    rec->x = in->x;
    rec->y = in->y;
    rec->id = in->id;
    q = sub_02032ccc(rec->id);
    rec->h10 = in->h8;
    rec->h12 = in->ha;
    rec->h14 = in->hc;
    rec->h16 = in->he;
    rec->h18 = in->h10;
    rec->h1a = in->h12;
    rec->h1c = 0xae;
    sub_0201a154(&rec->text[0], 0, 0x28);
    sub_0201a154(&rec->text[1], 0, 0x28);
    sub_0201a154(&rec->text[2], 0, 0x28);
    if (rec->window != 0xff) {
        t = sub_0204fbdc(rec->window);
        if (rec->h1a & 1) {
            rec->sprites[0] = sub_0207aaa8(0x200, (t->x + (rec->x + 1)) * 8, (t->y + (rec->y + 1)) * 8, rec->h10, 0);
            sub_0207c078(rec->sprites[0], func_arm9_0206EA90(rec->id), -1);
            if (q == 0) {
                rec->sprites[1] = -1;
                return;
            }
            rec->sprites[1] = sub_02033724(q->b3, (t->x + (rec->x + 7)) * 8, (t->y + (rec->y + 0xe)) * 8, in->ha, 0xffff);
            return;
        }
        rec->sprites[0] = sub_0207a944(0x200, (t->x + (rec->x + 1)) * 8, (t->y + (rec->y + 1)) * 8, rec->h10, 0);
        sub_0207c034(rec->sprites[0], func_arm9_0206EA90(rec->id), -1);
        if (q == 0) {
            rec->sprites[1] = -1;
            return;
        }
        rec->sprites[1] = sub_020336b4(q->b3, (t->x + (rec->x + 7)) * 8, (t->y + (rec->y + 0xe)) * 8, in->ha, 0xffff);
        return;
    }
    if (rec->h1a & 1) {
        rec->sprites[0] = sub_0207aaa8(0x200, (rec->x + 1) * 8, (rec->y + 10) * 8, rec->h10, 0);
        sub_0207c078(rec->sprites[0], func_arm9_0206EA90(rec->id), -1);
        if (q == 0) {
            rec->sprites[1] = -1;
            return;
        }
        rec->sprites[1] = sub_02033724(q->b3, (rec->x + 7) * 8, (rec->y + 0xe) * 8, in->ha, 0xffff);
        return;
    }
    rec->sprites[0] = sub_0207a944(0x200, (rec->x + 1) * 8, (rec->y + 10) * 8, rec->h10, 0);
    sub_0207c034(rec->sprites[0], func_arm9_0206EA90(rec->id), -1);
    if (q == 0) {
        rec->sprites[1] = -1;
        return;
    }
    rec->sprites[1] = sub_020336b4(q->b3, (rec->x + 7) * 8, (rec->y + 0xe) * 8, in->ha, 0xffff);
}

/* 0x0206EA6C */
s32 func_arm9_0206EA6C(DigimonData *mon, s32 slot)
{
    BagStack *r = sub_0205f190(mon->id, slot);
    if (r == NULL) {
        return 6;
    }
    return func_arm9_0206EA90(r->id);
}

/* 0x0206EA90 */
s32 func_arm9_0206EA90(u16 id)
{
    if (id >= 0x8f && id <= 0xb0) {
        return 0;
    }
    if (id >= 0xb1 && id <= 0xea) {
        return 1;
    }
    if (id >= 0xeb && id <= 0x120) {
        return 2;
    }
    return 6;
}

/* 0x0206EAD4 */
void func_arm9_0206EAD4(s16 idx)
{
    EquipPanel0206E700 *e = &g_arm9_0217ECDC[idx];
    if ((e->state & 1) == 0) {
        return;
    }
    if (e->text[0].width != 0 && e->text[0].height != 0) {
        sub_02051bc4(&e->text[0]);
        sub_0201a154(&e->text[0], 0, 0x28);
    }
    if (e->text[1].width != 0 && e->text[1].height != 0) {
        sub_02051bc4(&e->text[1]);
        sub_0201a154(&e->text[1], 0, 0x28);
    }
    if (e->text[2].width != 0 && e->text[2].height != 0) {
        sub_02051bc4(&e->text[2]);
        sub_0201a154(&e->text[2], 0, 0x28);
    }
    sub_0201a154(e, 0, 0x98);
}

/* 0x0206EB8C */
void func_arm9_0206EB8C(s16 idx)
{
    s32 i;
    EquipPanel0206E700 *p = &g_arm9_0217ECDC[idx];
    if ((p->state & 1) == 0) return;
    i = 0;
    if ((p->h1a & 1) != 0) {
        do {
            sub_0207ad14(p->sprites[i]);
            i++;
        } while (i < 2);
    } else {
        do {
            sub_0207ac54(p->sprites[i]);
            i++;
        } while (i < 2);
    }
}

/* 0x0206EBF4 */
void func_arm9_0206EBF4(s16 idx, u16 id)
{
    EquipPanel0206E700 *p = &g_arm9_0217ECDC[idx];

    if ((p->state & 1) != 0) {
        p->state = p->state | 2;
        p->id = id;
    }
}

/* 0x0206EC1C */
void func_arm9_0206EC1C(void)
{
    u16 *r4;
    Sprite *q;
    u16 idv;
    Window *r5;
    Equip *r6;
    EquipPanel0206E700 *s = g_arm9_0217ECDC;

    if ((g_arm9_0217ECDC[0].state & 1) == 0) {
        return;
    }

    r6 = sub_02032ccc(s->id);
    if (s->window == 0xFF) {
        if (s->h1a & 1) {
            q = sub_0207c338(s->sprites[0]);
        } else {
            q = sub_0207c2f4(s->sprites[0]);
        }
        if (q != 0) {
            q->x = (s->x + 1) << 3;
            q->y = (s->y + 1) << 3;
        }
        if (s->h1a & 1) {
            q = sub_0207c338(s->sprites[1]);
        } else {
            q = sub_0207c2f4(s->sprites[1]);
        }
        if (q != 0) {
            q->x = (s->x + 7) << 3;
            q->y = (s->y + 0xe) << 3;
        }
    } else {
        r5 = sub_0204fbdc(s->window);
        if (s->h1a & 1) {
            q = sub_0207c338(s->sprites[0]);
        } else {
            q = sub_0207c2f4(s->sprites[0]);
        }
        if (q != 0) {
            q->x = (r5->x + (s->x + 1)) << 3;
            q->y = (r5->y + (s->y + 1)) << 3;
        }
        if (s->h1a & 1) {
            q = sub_0207c338(s->sprites[1]);
        } else {
            q = sub_0207c2f4(s->sprites[1]);
        }
        if (q != 0) {
            q->x = (r5->x + (s->x + 7)) << 3;
            q->y = (r5->y + (s->y + 0xe)) << 3;
        }
    }

    if ((s->state & 2) == 0) {
        return;
    }
    s->state &= ~2;
    sub_0204fe74(s->window, 0, 0, r5->w, r5->h, 0);

    if (r6 == 0) {
        sub_0204ff40(s->window);
        if (s->h1a & 1) {
            sub_0207c250(s->sprites[0], 0x10);
            sub_0207c250(s->sprites[1], 0x10);
        } else {
            sub_0207c21c(s->sprites[0], 0x10);
            sub_0207c21c(s->sprites[1], 0x10);
        }
        return;
    }
    if (s->h1a & 1) {
        sub_0207c2bc(s->sprites[0], 0x10);
        sub_0207c2bc(s->sprites[1], 0x10);
    } else {
        sub_0207c284(s->sprites[0], 0x10);
        sub_0207c284(s->sprites[1], 0x10);
    }

    idv = (u16)func_arm9_0206EA90(s->id);
    if (s->h1a & 1) {
        sub_0207c078(s->sprites[0], idv, -1);
    } else {
        sub_0207c034(s->sprites[0], idv, -1);
    }

    sub_02051724(s->window, s->x + 3, s->y + 1, 9, 2,
                 sub_0203d528(s->id),
                 s->h16 + 1 + 0x10000, s->h18, s->h1a | 0x80);

    sub_02051724(s->window, s->x + 1, s->y + 4, 0xD, 0xA,
                 sub_0203d5d0(s->id),
                 s->h16 + 0x13 + 0x10000, s->h18, s->h1a | 0x80);

    if (s->text[2].width != 0 && s->text[2].height != 0) {
        sub_02051bc4(&s->text[2]);
        sub_0201a154(&s->text[2], 0, 0x28);
    }
    r4 = sub_0204a05c(0x1C);

    if (s->sprites[1] == -1) {
        if (s->h1a & 1) {
            s->sprites[1] = sub_02033724(r6->b3,
                                  (r5->x + (s->x + 7)) << 3,
                                  (r5->y + (s->y + 0xe)) << 3,
                                  s->h12, 0xFFFF);
        } else {
            s->sprites[1] = sub_020336b4(r6->b3,
                                  (r5->x + (s->x + 7)) << 3,
                                  (r5->y + (s->y + 0xe)) << 3,
                                  s->h12, 0xFFFF);
        }
    } else {
        u8 rank = r6->b3;

        if (s->h1a & 1) {
            sub_020337e8(rank, s->sprites[1]);
        } else {
            sub_02033794(rank, s->sprites[1]);
        }
    }

    r4[0] = 0x2B;
    r4[1] = 0x35;
    sub_0203d86c(r6->b2, 2, r4 + 2, 0);
    r4[4] = 0x1B;
    r4[5] = 0xB;
    r4[6] = 0xFFFF;
    sub_02051724(s->window, s->x + 1, s->y + 0xE, 0xD, 2, r4,
                 s->h16 + 0x95 + 0x10000, 2, s->h1a | 0x80);
}

/* 0x0206F0DC */
void func_arm9_0206F0DC(s16 idx, TypeParam0206F0DC *param)
{
    s32 i;
    TypePanel0206F0DC *panel = &g_arm9_0217EFC0[idx];
    Window *pos;

    if (panel->state & 1) {
        return;
    }
    panel->window = param->window;
    panel->state = 3;
    panel->x = param->x;
    panel->y = param->y;
    panel->mon = param->mon;
    panel->pal = param->pal;
    panel->unk2C = param->unkE;
    panel->unk2E = param->unk10;
    panel->unk30 = param->unk12;
    panel->unk32 = param->unk14;
    panel->flags = param->flags;
    panel->unk36 = 0x4e;

    if (panel->window != 0xff) {
        pos = sub_0204fbdc(panel->window);
        if (panel->flags & 1) {
            panel->sprTitle = sub_0207aaa8(0x1f6, (pos->x + (panel->x + 9)) * 8, (pos->y + (panel->y - 1)) * 8, panel->pal, 0);
            sub_0207c078(panel->sprTitle, 1, -1);
            for (i = 0; i < 3; i++) {
                panel->sprIcon[i] = sub_0207aaa8(0x200, (pos->x + (panel->x + 1)) * 8, (pos->y + (panel->y + 1 + i * 2)) * 8, panel->pal, 0);
                sub_0207c078(panel->sprIcon[i], func_arm9_0206EA6C(panel->mon, i), -1);
                panel->sprValue[i] = sub_0207aaa8(0x200, (pos->x + (panel->x + 1)) * 8, (pos->y + (panel->y + 1 + i * 2)) * 8, panel->pal, 0);
                sub_0207c078(panel->sprValue[i], 6, -1);
            }
        } else {
            panel->sprTitle = sub_0207a944(0x1f6, (pos->x + (panel->x + 9)) * 8, (pos->y + (panel->y - 1)) * 8, panel->pal, 0);
            sub_0207c034(panel->sprTitle, 1, -1);
            for (i = 0; i < 3; i++) {
                panel->sprIcon[i] = sub_0207a944(0x200, (pos->x + (panel->x + 1)) * 8, (pos->y + (panel->y + 1 + i * 2)) * 8, panel->pal, 0);
                sub_0207c034(panel->sprIcon[i], func_arm9_0206EA6C(panel->mon, i), -1);
                panel->sprValue[i] = sub_0207a944(0x200, (pos->x + (panel->x + 1)) * 8, (pos->y + (panel->y + 1 + i * 2)) * 8, panel->pal, 0);
                sub_0207c034(panel->sprValue[i], 6, -1);
            }
        }
    } else {
        if (panel->flags & 1) {
            panel->sprTitle = sub_0207aaa8(0x1f6, (panel->x + 9) * 8, (panel->y - 1) * 8, panel->pal, 0);
            sub_0207c078(panel->sprTitle, 1, -1);
            for (i = 0; i < 3; i++) {
                panel->sprIcon[i] = sub_0207aaa8(0x200, (panel->x + 1) * 8, (panel->y + 1 + i * 2) * 8, panel->pal, 0);
                sub_0207c078(panel->sprIcon[i], func_arm9_0206EA6C(panel->mon, i), -1);
                panel->sprValue[i] = sub_0207aaa8(0x200, (panel->x + 1) * 8, (panel->y + 1 + i * 2) * 8, panel->pal, 0);
                sub_0207c078(panel->sprValue[i], 6, -1);
            }
        } else {
            panel->sprTitle = sub_0207a944(0x1f6, (panel->x + 9) * 8, (panel->y - 1) * 8, panel->pal, 0);
            sub_0207c034(panel->sprTitle, 1, -1);
            for (i = 0; i < 3; i++) {
                panel->sprIcon[i] = sub_0207a944(0x200, (panel->x + 1) * 8, (panel->y + 1 + i * 2) * 8, panel->pal, 0);
                sub_0207c034(panel->sprIcon[i], func_arm9_0206EA6C(panel->mon, i), -1);
                panel->sprValue[i] = sub_0207a944(0x200, (panel->x + 1) * 8, (panel->y + 1 + i * 2) * 8, panel->pal, 0);
                sub_0207c034(panel->sprValue[i], 6, -1);
            }
        }
    }
}

/* 0x0206F5C8 */
void func_arm9_0206F5C8(s16 idx)
{
    TypePanel0206F0DC *p = &g_arm9_0217EFC0[idx];
    if ((p->state & 1) != 0) {
        sub_0201a154(p, 0, 0x128);
    }
}

/* 0x0206F5F4 */
void func_arm9_0206F5F4(s16 idx)
{
    TypePanel0206F0DC *e = &g_arm9_0217EFC0[idx];
    s32 i;
    if ((e->state & 1) == 0) {
        return;
    }
    i = 0;
    if ((e->flags & 1) != 0) {
        sub_0207ad14(e->sprTitle);
        do {
            sub_0207ad14(e->sprIcon[i]);
            sub_0207ad14(e->sprValue[i]);
            i++;
        } while (i < 3);
    } else {
        sub_0207ac54(e->sprTitle);
        do {
            sub_0207ac54(e->sprIcon[i]);
            sub_0207ac54(e->sprValue[i]);
            i++;
        } while (i < 3);
    }
}

/* 0x0206F680 */
void func_arm9_0206F680(s16 idx, DigimonData *mon)
{
    TypePanel0206F0DC *e = &g_arm9_0217EFC0[idx];
    if ((e->state & 1) != 0) {
        e->state = e->state | 2;
        e->mon = mon;
    }
}

/* 0x0206F6A8 */
void func_arm9_0206F6A8(void)
{
    TypePanel0206F0DC *e = g_arm9_0217EFC0;
    Window *sb;
    Sprite *t;
    Equip *q;
    s32 r6;
    u16 *r4;
    s32 i;
    s32 off;
    u16 a[32];

    if ((g_arm9_0217EFC0[0].state & 1) == 0) {
        return;
    }
    if (e->window == 0xff) {
        if (e->flags & 1) {
            t = sub_0207c338(e->sprTitle);
            if (t != 0) {
                t->x = (e->x + 9) << 3;
                t->y = (e->y - 1) << 3;
            }
            for (i = 0; i < 3; i++) {
                off = i * 2;
                t = sub_0207c338(e->sprIcon[i]);
                if (t != 0) {
                    t->x = (e->x + 1) << 3;
                    t->y = (e->y + 1 + off) << 3;
                }
                t = sub_0207c338(e->sprValue[i]);
                if (t != 0) {
                    t->x = (e->x + 1) << 3;
                    t->y = (e->y + 1 + off) << 3;
                }
                sub_0207c078(e->sprIcon[i], func_arm9_0206EA6C(e->mon, i), -1);
            }
        } else {
            t = sub_0207c2f4(e->sprTitle);
            if (t != 0) {
                t->x = (e->x + 9) << 3;
                t->y = (e->y - 1) << 3;
            }
            for (i = 0; i < 3; i++) {
                off = i * 2;
                t = sub_0207c338(e->sprIcon[i]);
                if (t != 0) {
                    t->x = (e->x + 1) << 3;
                    t->y = (e->y + 1 + off) << 3;
                }
                t = sub_0207c338(e->sprValue[i]);
                if (t != 0) {
                    t->x = (e->x + 1) << 3;
                    t->y = (e->y + 1 + off) << 3;
                }
                sub_0207c034(e->sprIcon[i], func_arm9_0206EA6C(e->mon, i), -1);
            }
        }
    } else {
        sb = sub_0204fbdc(e->window);
        if (e->flags & 1) {
            t = sub_0207c338(e->sprTitle);
            if (t != 0) {
                t->x = (sb->x + (e->x + 9)) << 3;
                t->y = (sb->y + (e->y - 1)) << 3;
            }
            for (i = 0; i < 3; i++) {
                off = i * 2;
                t = sub_0207c338(e->sprIcon[i]);
                if (t != 0) {
                    t->x = (sb->x + (e->x + 1)) << 3;
                    t->y = (sb->y + (e->y + 1 + off)) << 3;
                }
                t = sub_0207c338(e->sprValue[i]);
                if (t != 0) {
                    t->x = (sb->x + (e->x + 1)) << 3;
                    t->y = (sb->y + (e->y + 1 + off)) << 3;
                }
                sub_0207c078(e->sprIcon[i], func_arm9_0206EA6C(e->mon, i), -1);
            }
        } else {
            t = sub_0207c2f4(e->sprTitle);
            if (t != 0) {
                t->x = (sb->x + (e->x + 9)) << 3;
                t->y = (sb->y + (e->y - 1)) << 3;
            }
            for (i = 0; i < 3; i++) {
                off = i * 2;
                t = sub_0207c2f4(e->sprIcon[i]);
                if (t != 0) {
                    t->x = (sb->x + (e->x + 1)) << 3;
                    t->y = (sb->y + (e->y + 1 + off)) << 3;
                }
                t = sub_0207c2f4(e->sprValue[i]);
                if (t != 0) {
                    t->x = (sb->x + (e->x + 1)) << 3;
                    t->y = (sb->y + (e->y + 1 + off)) << 3;
                }
                sub_0207c034(e->sprIcon[i], func_arm9_0206EA6C(e->mon, i), -1);
            }
        }
    }

    if ((e->state & 2) == 0) {
        return;
    }
    e->state = e->state & ~2;
    sub_0204fe74(e->window, 0, 0, sb->w, sb->h, 0);
    sub_0204ff40(e->window);

    r6 = sub_0205f804(e->mon->id, 0);
    if (r6 != 0xffff) {
        r4 = sub_0203d528(r6);
        if (r4 != 0) {
            q = sub_02032ccc(r6);
            sub_02051724(e->window, e->x + 3, e->y + 1, 9, 2, r4, e->unk30 + 0x10001, e->unk32, e->flags | 0x80);
            a[0] = 0x2b;
            a[1] = 0x35;
            sub_0203d86c(q->b2, 2, &a[2], 0);
            sub_02051724(e->window, e->x + 0xc, e->y + 1, 4, 2, a, e->unk30 + 0x10037, 3, e->flags | 0x82);
        }
    } else {
        sub_02051724(e->window, e->x + 3, e->y + 1, 9, 2, sub_0203deb4(0x15), e->unk30 + 0x10001, e->unk32, e->flags | 0x80);
        a[0] = 0x2b;
        a[1] = 0x35;
        a[3] = 0x18;
        a[2] = 0x18;
        a[4] = 0xffff;
        sub_02051724(e->window, e->x + 0xc, e->y + 1, 4, 2, a, e->unk30 + 0x10037, 3, e->flags | 0x82);
    }

    r6 = sub_0205f804(e->mon->id, 1);
    if (r6 != 0xffff) {
        r4 = sub_0203d528(r6);
        if (r4 != 0) {
            q = sub_02032ccc(r6);
            sub_02051724(e->window, e->x + 3, e->y + 3, 9, 2, r4, e->unk30 + 0x10013, e->unk32, e->flags | 0x80);
            a[0] = 0x2b;
            a[1] = 0x35;
            sub_0203d86c(q->b2, 2, &a[2], 0);
            sub_02051724(e->window, e->x + 0xc, e->y + 3, 4, 2, a, e->unk30 + 0x1003f, 3, e->flags | 0x82);
        }
    } else {
        sub_02051724(e->window, e->x + 3, e->y + 3, 9, 2, sub_0203deb4(0x15), e->unk30 + 0x10013, e->unk32, e->flags | 0x80);
        a[0] = 0x2b;
        a[1] = 0x35;
        a[3] = 0x18;
        a[2] = 0x18;
        a[4] = 0xffff;
        sub_02051724(e->window, e->x + 0xc, e->y + 3, 4, 2, a, e->unk30 + 0x1003f, 3, e->flags | 0x82);
    }

    r6 = sub_0205f804(e->mon->id, 2);
    if (r6 != 0xffff) {
        r4 = sub_0203d528(r6);
        if (r4 == 0) {
            return;
        }
        q = sub_02032ccc(r6);
        sub_02051724(e->window, e->x + 3, e->y + 5, 9, 2, r4, e->unk30 + 0x10025, e->unk32, e->flags | 0x80);
        a[0] = 0x2b;
        a[1] = 0x35;
        sub_0203d86c(q->b2, 2, &a[2], 0);
        sub_02051724(e->window, e->x + 0xc, e->y + 5, 4, 2, a, e->unk30 + 0x10047, 3, e->flags | 0x82);
    } else {
        sub_02051724(e->window, e->x + 3, e->y + 5, 9, 2, sub_0203deb4(0x15), e->unk30 + 0x10025, e->unk32, e->flags | 0x80);
        a[0] = 0x2b;
        a[1] = 0x35;
        a[3] = 0x18;
        a[2] = 0x18;
        a[4] = 0xffff;
        sub_02051724(e->window, e->x + 0xc, e->y + 5, 4, 2, a, e->unk30 + 0x10047, 3, e->flags | 0x82);
    }
}

/* 0x020700D8 */
void func_arm9_020700D8(s16 idx, ItemParam020700D8 *in)
{
    ItemPanel020700D8 *rec;
    Window *t;

    rec = &g_arm9_0217EBE0[idx];
    if (rec->state & 1) {
        return;
    }
    if (sub_02032d88(in->ha) == 0) {
        return;
    }
    rec->ha = in->ha;
    rec->window = in->window;
    rec->state = 3;
    rec->x = in->x;
    rec->y = in->y;
    rec->h6 = in->h6;
    rec->h8 = in->h8;
    rec->h10 = in->hc;
    rec->h18 = in->he;
    rec->h20 = in->h10;
    rec->h22 = in->h12;
    rec->h24 = in->h14;
    rec->h26 = in->h16;
    rec->h28 = in->h18;
    rec->h2a = 0x7e;
    sub_0201a154(&rec->text[0], 0, 0x28);
    sub_0201a154(&rec->text[1], 0, 0x28);
    if (rec->window != 0xff) {
        t = sub_0204fbdc(rec->window);
        if (rec->h28 & 1) {
            rec->wc = sub_0207aaa8(0x18b, (t->x + rec->x) * 8, (t->y + (rec->y - 1)) * 8, rec->h10, 0);
            rec->w14 = sub_0207aaa8(0x201, (t->x + rec->x) * 8, (t->y + (rec->y - 6)) * 8, rec->h18, 0);
            rec->w1c = sub_0207aaa8(0x1f2, (t->x + (rec->x + 4)) * 8, (t->y + (rec->y - 3)) * 8, rec->h20, 0);
            return;
        }
        rec->wc = sub_0207a944(0x18b, (t->x + rec->x) * 8, (t->y + (rec->y - 1)) * 8, rec->h10, 0);
        rec->w14 = sub_0207a944(0x201, (t->x + rec->x) * 8, (t->y + (rec->y - 6)) * 8, rec->h18, 0);
        rec->w1c = sub_0207a944(0x1f2, (t->x + (rec->x + 4)) * 8, (t->y + (rec->y - 3)) * 8, rec->h20, 0);
        return;
    }
    if (rec->h28 & 1) {
        rec->wc = sub_0207aaa8(0x18b, rec->x << 3, (rec->y - 1) * 8, rec->h10, 0);
        rec->w14 = sub_0207aaa8(0x201, rec->x << 3, (rec->y - 6) * 8, rec->h18, 0);
        rec->w1c = sub_0207aaa8(0x1f2, (rec->x + 4) * 8, (rec->y - 3) * 8, rec->h20, 0);
        return;
    }
    rec->wc = sub_0207a944(0x18b, rec->x << 3, (rec->y - 1) * 8, rec->h10, 0);
    rec->w14 = sub_0207a944(0x201, rec->x << 3, (rec->y - 6) * 8, rec->h18, 0);
    rec->w1c = sub_0207a944(0x1f2, (rec->x + 4) * 8, (rec->y - 3) * 8, rec->h20, 0);
}

/* 0x0207045C */
void func_arm9_0207045C(s16 idx)
{
    ItemPanel020700D8 *r = &g_arm9_0217EBE0[idx];
    if (!(r->state & 1)) {
        return;
    }
    if (r->text[0].width != 0 && r->text[0].height != 0) {
        sub_02051bc4(&r->text[0]);
        sub_0201a154(&r->text[0], 0, 0x28);
    }
    if (r->text[1].width != 0 && r->text[1].height != 0) {
        sub_02051bc4(&r->text[1]);
        sub_0201a154(&r->text[1], 0, 0x28);
    }
    sub_0201a154(r, 0, 0x7c);
}

/* 0x020704E8 */
void func_arm9_020704E8(s16 a)
{
    ItemPanel020700D8 *e = &g_arm9_0217EBE0[a];
    if ((e->state & 1) == 0) return;
    if ((e->h28 & 1) != 0) {
        sub_0207ad14(e->wc);
        sub_0207ad14(e->w14);
        sub_0207ad14(e->w1c);
    } else {
        sub_0207ac54(e->wc);
        sub_0207ac54(e->w14);
        sub_0207ac54(e->w1c);
    }
}

/* 0x02070548 */
void func_arm9_02070548(s16 idx, u16 id)
{
    ItemPanel020700D8 *p = &g_arm9_0217EBE0[idx];

    if ((p->state & 1) != 0) {
        p->state = p->state | 2;
        p->ha = id;
    }
}

/* 0x02070570 */
void func_arm9_02070570(void)
{
    Window *win;
    u16 *p;
    u16 *v4;
    Sprite *r;
    Item *info;
    ItemPanel020700D8 *o = g_arm9_0217EBE0;

    if (!(g_arm9_0217EBE0[0].state & 1)) {
        return;
    }
    info = sub_02032d88(o->ha);

    if (o->window == 0xff) {
        if (o->h28 & 1) {
            r = sub_0207c338(o->wc);
        } else {
            r = sub_0207c2f4(o->wc);
        }
        if (r != 0) {
            r->x = o->x << 3;
            r->y = (o->y - 1) << 3;
        }
        if (o->h28 & 1) {
            r = sub_0207c338(o->w14);
        } else {
            r = sub_0207c2f4(o->w14);
        }
        if (r != 0) {
            r->x = o->x << 3;
            r->y = (o->y - 6) << 3;
        }
        if (o->h28 & 1) {
            r = sub_0207c338(o->w1c);
        } else {
            r = sub_0207c2f4(o->w1c);
        }
        if (r != 0) {
            r->x = (o->x + 4) << 3;
            r->y = (o->y - 3) << 3;
        }
    } else {
        win = sub_0204fbdc(o->window);
        if (o->h28 & 1) {
            r = sub_0207c338(o->wc);
        } else {
            r = sub_0207c2f4(o->wc);
        }
        if (r != 0) {
            r->x = (win->x + o->x) << 3;
            r->y = (win->y + (o->y - 1)) << 3;
        }
        if (o->h28 & 1) {
            r = sub_0207c338(o->w14);
        } else {
            r = sub_0207c2f4(o->w14);
        }
        if (r != 0) {
            r->x = (win->x + o->x) << 3;
            r->y = (win->y + (o->y - 6)) << 3;
        }
        if (o->h28 & 1) {
            r = sub_0207c338(o->w1c);
        } else {
            r = sub_0207c2f4(o->w1c);
        }
        if (r != 0) {
            r->x = (win->x + (o->x + 4)) << 3;
            r->y = (win->y + (o->y - 3)) << 3;
        }
    }

    if (!(o->state & 2)) {
        return;
    }
    o->state &= ~2;

    if (o->h28 & 1) {
        p = sub_0204d82c((o->h20 << 4) + 0x900);
        sub_0200745c(sub_0204d86c((o->h20 << 4) + 0x900), p, 0x20);
        func_arm9_02073524(info->use0, info->use1, info->use2, info->use3, info->use4, info->use5,
                     o->h20, 1);
    } else {
        p = sub_0204d81c((o->h20 << 4) + 0x900);
        sub_0200745c(sub_0204d85c((o->h20 << 4) + 0x900), p, 0x20);
        func_arm9_02073524(info->use0, info->use1, info->use2, info->use3, info->use4, info->use5,
                     o->h20, 0);
    }

    sub_0204fe74(o->window, o->h6, o->h8, 8, 2, 0);
    sub_0204fe74(o->window, o->x, o->y, 0xd, 8, 0);
    sub_020529ac();

    if (o->text[0].width != 0 && o->text[0].height != 0) {
        sub_02051bc4(&o->text[0]);
        sub_0201a154(&o->text[0], 0, 0x28);
    }
    {
        v4 = sub_0203d528(o->ha);
        o->text[0].bg = o->h22;
        o->text[0].tile = o->h24 + 1;
        o->text[0].palette = o->h26;
        o->text[0].width = 0xb;
        o->text[0].height = 2;
        o->text[0].pixels = sub_0204a05c(0x2c0);
        o->text[0].map = sub_0204a05c(0x2c);
        o->text[0].flags = o->h28;
        sub_02051330(&o->text[0]);
        sub_02052a0c(&o->text[0], v4, 0, 9999);
        sub_020525b0(&o->text[0], o->h6, o->h8, o->window);
    }

    if (o->text[1].width != 0 && o->text[1].height != 0) {
        sub_02051bc4(&o->text[1]);
        sub_0201a154(&o->text[1], 0, 0x28);
    }
    {
        v4 = sub_0203d5d0(o->ha);
        o->text[1].bg = o->h22;
        o->text[1].tile = o->h24 + 0x17;
        o->text[1].palette = o->h26;
        o->text[1].width = 0xd;
        o->text[1].height = 8;
        o->text[1].pixels = sub_0204a05c(0xd00);
        o->text[1].map = sub_0204a05c(0xd0);
        o->text[1].flags = o->h28;
        sub_02051330(&o->text[1]);
        sub_02052a0c(&o->text[1], v4, 0, 9999);
        sub_020525b0(&o->text[1], o->x, o->y, o->window);
    }

    sub_020529c4();
}

/* 0x02070A90 */
void func_arm9_02070A90(s16 idx, ListParam02070A90 *param)
{
    s32 i;
    ListPanel02070A90 *panel = &g_arm9_0217F5C0[idx];
    Window *pos;
    MenuParam menu;
    s32 visible;

    if (panel->state & 1) {
        return;
    }
    panel->window = param->window;
    panel->state = 3;
    panel->x = param->x;
    panel->y = param->y;
    panel->pal = param->pal;
    for (i = 0; i < 6; i++) {
        panel->palettes[i] = param->palettes[i];
    }
    panel->bg = param->bg;
    panel->tile = param->tile;
    panel->unk4C = param->unk1A;
    panel->flags = param->flags;
    panel->unk50 = 0x84;
    panel->first = param->first;

    for (i = 0; i < 57; i++) {
        panel->names[i] = sub_0203d528(i + 0x56);
    }
    panel->count = sub_0205f678(panel->items, g_021357C8.stacks);
    visible = 6;
    if (panel->count < 6) {
        visible = panel->count;
    }
    for (i = 0; i < visible; i++) {
        panel->values[i] = func_arm9_020734D8(panel->items[panel->first + i] + 0x56);
        panel->rows[i] = i;
    }

    if (panel->window != 0xff) {
        pos = sub_0204fbdc(panel->window);
        if (panel->flags & 1) {
            for (i = 0; i < visible; i++) {
                panel->icons[i] = sub_0207aaa8(0x201, (pos->x + (panel->x + 2)) * 8, (pos->y + (panel->y + 1 + i * 2)) * 8, panel->pal, 0);
                panel->marks[i] = sub_0207aaa8(0x1f2, (pos->x + (panel->x + 20)) * 8, (pos->y + (panel->y + 1 + i * 2)) * 8, panel->palettes[i], 0);
            }
        } else {
            for (i = 0; i < visible; i++) {
                panel->icons[i] = sub_0207a944(0x201, (pos->x + (panel->x + 2)) * 8, (pos->y + (panel->y + 1 + i * 2)) * 8, panel->pal, 0);
                panel->marks[i] = sub_0207a944(0x1f2, (pos->x + (panel->x + 20)) * 8, (pos->y + (panel->y + 1 + i * 2)) * 8, panel->palettes[i], 0);
            }
        }
    } else {
        if (panel->flags & 1) {
            for (i = 0; i < visible; i++) {
                panel->icons[i] = sub_0207aaa8(0x201, (panel->x + 2) * 8, (panel->y + 1 + i * 2) * 8, panel->pal, 0);
                panel->marks[i] = sub_0207aaa8(0x1f2, (panel->x + 20) * 8, (panel->y + 1 + i * 2) * 8, panel->palettes[i], 0);
            }
        } else {
            /* the original calls the sub-screen function here too */
            for (i = 0; i < visible; i++) {
                panel->icons[i] = sub_0207aaa8(0x201, (panel->x + 2) * 8, (panel->y + 1 + i * 2) * 8, panel->pal, 0);
                panel->marks[i] = sub_0207aaa8(0x1f2, (panel->x + 20) * 8, (panel->y + 1 + i * 2) * 8, panel->palettes[i], 0);
            }
        }
    }

    menu.texts = panel->names;
    menu.order = panel->items;
    menu.bg = panel->bg;
    menu.width = 11;
    menu.tile = panel->tile;
    menu.palette = panel->unk4C;
    menu.unkE = -1;
    menu.visible = visible;
    menu.total = 57;
    menu.places = g_arm9_021251D0;
    menu.flags = panel->flags;
    menu.unk1A = 1;
    menu.first = panel->first;
    menu.lines = panel->nameLines;
    menu.window = param->window;
    for (i = 0; i < 8; i++) {
        menu.slots[i] = 0;
    }
    panel->nameMenu = sub_0205fb14(&menu);

    menu.texts = panel->values;
    menu.order = panel->rows;
    menu.bg = panel->bg;
    menu.width = 3;
    menu.tile = panel->tile + 0x84;
    menu.palette = panel->unk4C;
    menu.unkE = -1;
    menu.visible = visible;
    menu.total = (panel->count < 6) ? 6 : visible;
    menu.places = g_arm9_02125200;
    menu.flags = panel->flags | 2;
    menu.unk1A = 1;
    menu.first = 0;
    menu.lines = panel->valueLines;
    menu.window = param->window;
    for (i = 0; i < 8; i++) {
        menu.slots[i] = 0;
    }
    panel->valueMenu = sub_0205fb14(&menu);
}

/* 0x0207100C */
void func_arm9_0207100C(s16 idx)
{
    ListPanel02070A90 *p = &g_arm9_0217F5C0[idx];

    if ((p->state & 1) == 0) {
        return;
    }
    sub_0205fc44(p->nameMenu);
    sub_0205fc44(p->valueMenu);
    sub_0201a154(p, 0, 0x3e0);
}

/* 0x02071050 */
void func_arm9_02071050(s16 idx)
{
    ListPanel02070A90 *o = &g_arm9_0217F5C0[idx];
    s32 i;
    if ((o->state & 1) == 0) return;
    i = 0;
    if (o->flags & 1) {
        do {
            sub_0207ad14(o->icons[i]);
            sub_0207ad14(o->marks[i]);
            i++;
        } while (i < 6);
    } else {
        do {
            sub_0207ac54(o->icons[i]);
            sub_0207ac54(o->marks[i]);
            i++;
        } while (i < 6);
    }
}

/* 0x020710D0 */
void func_arm9_020710D0(s16 idx, s32 k, s32 p3)
{
    s32 i;
    s32 n;
    ListPanel02070A90 *e = &g_arm9_0217F5C0[idx];

    if ((e->state & 1) == 0) {
        return;
    }
    e->state = e->state | 2;
    switch (k) {
    case 0:
        e->count = sub_0205f678(e->items, g_021357C8.stacks);
        break;
    case 1:
        e->count = sub_0205f678(e->items, g_021357C8.stacks);
        break;
    case 2:
        e->count = sub_0205f678(e->items, g_021357C8.stacks);
        break;
    }
    e->first = p3;
    n = 6;
    i = 0;
    if (e->count < 6) {
        n = e->count;
    }
    if (n <= 0) {
        return;
    }
    do {
        e->values[i] = func_arm9_020734D8(e->items[e->first + i] + 0x56);
        e->rows[i] = i;
        i++;
    } while (i < n);
}

/* 0x020711BC */
s16 *func_arm9_020711BC(s16 idx)
{
    ListPanel02070A90 *p = &g_arm9_0217F5C0[idx];
    if (p->state & 1) {
        return p->items;
    }
    return 0;
}

/* 0x020711E0 */
void func_arm9_020711E0(void)
{
    s32 count;
    Window *win;
    ListPanel02070A90 *p = g_arm9_0217F5C0;
    s32 i;
    Sprite *spr;

    if (!(g_arm9_0217F5C0[0].state & 1)) {
        return;
    }
    count = 6;
    if (p->count < 6) {
        count = p->count;
    }

    if (p->window == 0xff) {
        if (p->flags & 1) {
            for (i = 0; i < count; i++) {
                spr = sub_0207c338(p->icons[i]);
                if (spr != 0) {
                    spr->x = (p->x + 2) * 8;
                    spr->y = (p->y + 1 + i * 2) * 8;
                }
                spr = sub_0207c338(p->marks[i]);
                if (spr != 0) {
                    spr->x = (p->x + 0x14) * 8;
                    spr->y = (p->y + 1 + i * 2) * 8;
                }
            }
        } else {
            for (i = 0; i < count; i++) {
                spr = sub_0207c2f4(p->icons[i]);
                if (spr != 0) {
                    spr->x = (p->x + 2) * 8;
                    spr->y = (p->y + 1 + i * 2) * 8;
                }
                spr = sub_0207c2f4(p->marks[i]);
                if (spr != 0) {
                    spr->x = (p->x + 0x14) * 8;
                    spr->y = (p->y + 1 + i * 2) * 8;
                }
            }
        }
    } else {
        win = sub_0204fbdc(p->window);
        if (p->flags & 1) {
            for (i = 0; i < count; i++) {
                spr = sub_0207c338(p->icons[i]);
                if (spr != 0) {
                    spr->x = (win->x + (p->x + 2)) * 8;
                    spr->y = (win->y + (p->y + 1 + i * 2)) * 8;
                }
                spr = sub_0207c338(p->marks[i]);
                if (spr != 0) {
                    spr->x = (win->x + (p->x + 0x14)) * 8;
                    spr->y = (win->y + (p->y + 1 + i * 2)) * 8;
                }
            }
        } else {
            for (i = 0; i < count; i++) {
                spr = sub_0207c2f4(p->icons[i]);
                if (spr != 0) {
                    spr->x = (win->x + (p->x + 2)) * 8;
                    spr->y = (win->y + (p->y + 1 + i * 2)) * 8;
                }
                spr = sub_0207c2f4(p->marks[i]);
                if (spr != 0) {
                    spr->x = (win->x + (p->x + 0x14)) * 8;
                    spr->y = (win->y + (p->y + 1 + i * 2)) * 8;
                }
            }
        }
    }

    if (!(p->state & 2)) {
        return;
    }
    p->state &= ~2;
    for (i = 0; i < count; i++) {
        Item *skill = sub_02032d88(p->items[p->first + i] + 0x56);
        u16 *src;

        if (p->flags & 1) {
            src = sub_0204d82c(p->palettes[i] * 16 + 0x900);
            sub_0200745c(sub_0204d86c(p->palettes[i] * 16 + 0x900), src, 0x20);
            func_arm9_02073524(skill->use0, skill->use1, skill->use2, skill->use3, skill->use4, skill->use5, p->palettes[i],
                         1);
        } else {
            src = sub_0204d81c(p->palettes[i] * 16 + 0x900);
            sub_0200745c(sub_0204d85c(p->palettes[i] * 16 + 0x900), src, 0x20);
            func_arm9_02073524(skill->use0, skill->use1, skill->use2, skill->use3, skill->use4, skill->use5, p->palettes[i],
                         0);
        }
    }
    sub_0204fe74(p->window, p->x, p->y, 0x12, 0xc, 0);
    if (count > 0) {
        sub_0205ffa0(p->nameMenu, p->first);
        sub_0205ffb8(p->nameMenu);
        sub_0205ffb8(p->valueMenu);
    } else {
        u16 *text = sub_0203df2c(0x17);
        s8 w = func_arm9_020743D4(text) + 1;

        /* original bug: win is never set when p->window is 0xff (see bugs.md) */
        sub_02051724(p->window, (win->w - w) / 2, 5, w, 2, text, p->tile + 1, 2, 0x84);
    }
}

/* 0x02071724 */
void func_arm9_02071724(s16 idx, ItemParam02071724 *in)
{
    ItemPanel02071724 *p = &g_arm9_0217EB0C[idx];
    Window *q;

    if (p->state & 1) return;
    p->h6 = in->h6;
    p->window = in->window;
    p->state = 3;
    p->x = in->x;
    p->y = in->y;
    p->hc = in->h8;
    p->he = in->ha;
    p->h10 = in->hc;
    p->h12 = in->he;
    p->h14 = in->h10;
    p->h16 = 0x98;
    sub_0201a154(&p->text[0], 0, 0x28);
    sub_0201a154(&p->text[1], 0, 0x28);
    if (p->window != 0xff) {
        q = sub_0204fbdc(p->window);
        if (p->h14 & 1) {
            p->w8 = sub_0207aaa8(0x201, (q->x + (p->x + 1)) << 3, (q->y + (p->y + 1)) << 3, p->hc, 0);
            sub_0207c078(p->w8, 1, -1);
        } else {
            p->w8 = sub_0207a944(0x201, (q->x + (p->x + 1)) << 3, (q->y + (p->y + 1)) << 3, p->hc, 0);
            sub_0207c034(p->w8, 1, -1);
        }
    } else {
        if (p->h14 & 1) {
            p->w8 = sub_0207aaa8(0x201, (p->x + 1) << 3, (p->y + 1) << 3, p->hc, 0);
            sub_0207c078(p->w8, 1, -1);
        } else {
            p->w8 = sub_0207a944(0x201, (p->x + 1) << 3, (p->y + 1) << 3, p->hc, 0);
            sub_0207c034(p->w8, 1, -1);
        }
    }
}

/* 0x02071910 */
void func_arm9_02071910(s16 idx)
{
    ItemPanel02071724 *r = &g_arm9_0217EB0C[idx];
    if (!(r->state & 1)) {
        return;
    }
    if (r->text[0].width != 0 && r->text[0].height != 0) {
        sub_02051bc4(&r->text[0]);
        sub_0201a154(&r->text[0], 0, 0x28);
    }
    if (r->text[1].width != 0 && r->text[1].height != 0) {
        sub_02051bc4(&r->text[1]);
        sub_0201a154(&r->text[1], 0, 0x28);
    }
    sub_0201a154(r, 0, 0x68);
}

/* 0x0207199C */
void func_arm9_0207199C(s16 idx)
{
    ItemPanel02071724 *p;
    p = &g_arm9_0217EB0C[idx];
    if (!(p->state & 1)) {
        return;
    }
    if (p->h14 & 1) {
        sub_0207ad14(p->w8);
    } else {
        sub_0207ac54(p->w8);
    }
}

/* 0x020719DC */
void func_arm9_020719DC(s16 idx, u16 id)
{
    ItemPanel02071724 *p = &g_arm9_0217EB0C[idx];

    if ((p->state & 1) != 0) {
        p->state = p->state | 2;
        p->h6 = id;
    }
}

/* 0x02071A04 */
void func_arm9_02071A04(void)
{
    ItemPanel02071724 *o;
    Window *q;
    Sprite *t;
    u16 *r;

    o = g_arm9_0217EB0C;
    if ((g_arm9_0217EB0C[0].state & 1) == 0) {
        return;
    }
    if (o->window == 0xff) {
        if (o->h14 & 1) {
            t = sub_0207c338(o->w8);
        } else {
            t = sub_0207c2f4(o->w8);
        }
        if (t != 0) {
            t->x = (o->x + 1) << 3;
            t->y = (o->y + 1) << 3;
        }
    } else {
        q = sub_0204fbdc(o->window);
        if (o->h14 & 1) {
            t = sub_0207c338(o->w8);
        } else {
            t = sub_0207c2f4(o->w8);
        }
        if (t != 0) {
            t->x = (q->x + (o->x + 1)) << 3;
            t->y = (q->y + (o->y + 1)) << 3;
        }
    }
    if ((o->state & 2) == 0) {
        return;
    }
    o->state = o->state & ~2;
    sub_0204fe74(o->window, 0, 0, q->w, q->h, 0);
    sub_020529ac();
    if (o->text[0].width != 0 && o->text[0].height != 0) {
        sub_02051bc4(&o->text[0]);
        sub_0201a154(&o->text[0], 0, 0x28);
    }
    r = sub_0203d528(o->h6);
    if (r != 0) {
        o->text[0].bg = o->he;
        o->text[0].tile = o->h10 + 1;
        o->text[0].palette = o->h12;
        o->text[0].width = 0xb;
        o->text[0].height = 2;
        o->text[0].pixels = sub_0204a05c(0x2c0);
        o->text[0].map = sub_0204a05c(0x2c);
        o->text[0].flags = o->h14;
        sub_02051330(&o->text[0]);
        sub_02052a0c(&o->text[0], r, 0, 9999);
        sub_020525b0(&o->text[0], o->x + 3, o->y + 1, o->window);
    }
    if (o->text[1].width != 0 && o->text[1].height != 0) {
        sub_02051bc4(&o->text[1]);
        sub_0201a154(&o->text[1], 0, 0x28);
    }
    r = sub_0203d5d0(o->h6);
    if (r != 0) {
        o->text[1].bg = o->he;
        o->text[1].tile = o->h10 + 0x17;
        o->text[1].palette = o->h12;
        o->text[1].width = 0xd;
        o->text[1].height = 0xa;
        o->text[1].pixels = sub_0204a05c(0x1040);
        o->text[1].map = sub_0204a05c(0x104);
        o->text[1].flags = o->h14;
        sub_02051330(&o->text[1]);
        sub_02052a0c(&o->text[1], r, 0, 9999);
        sub_020525b0(&o->text[1], o->x + 1, o->y + 4, o->window);
    }
    sub_020529c4();
}

/* 0x02071CA4 */
void func_arm9_02071CA4(s16 idx, ListParam02071CA4 *in)
{
    s32 n;
    ListPanel02071CA4 *p;
    Window *r;
    MenuParam c;
    s32 i;
    s32 off;
    s32 j;

    p = &g_arm9_0217FE7C[idx];
    if ((p->state & 1) != 0) {
        return;
    }
    p->window = in->window;
    p->state = 3;
    p->x = in->x;
    p->y = in->y;
    p->h20 = in->h6;
    p->h48 = in->ha;
    p->h4a = in->hc;
    p->h4c = in->he;
    p->h4e = in->h10;
    p->h50 = 0x84;
    p->h52 = in->h12;
    i = 0;
    do {
        p->names[i] = sub_0203d528(i + 0x121);
        i = i + 1;
    } while (i < 0x83);
    p->count = sub_0205f7a4(p->items, g_021357C8.unk46F8);
    n = 6;
    if (p->count < 6) {
        n = p->count;
    }
    j = 0;
    if (p->window != 0xff) {
        r = sub_0204fbdc(p->window);
        if ((p->h4e & 1) != 0) {
            if (n > 0) {
                off = 0;
                do {
                    p->w8[j] = sub_0207aaa8(0x201, (r->x + (p->x + 2)) * 8, (r->y + (p->y + 1 + off)) * 8, p->h20, 0);
                    sub_0207c078(p->w8[j], 1, -1);
                    j = j + 1;
                    off = off + 2;
                } while (j < n);
            }
        } else {
            if (n > 0) {
                off = 0;
                do {
                    p->w8[j] = sub_0207a944(0x201, (r->x + (p->x + 2)) * 8, (r->y + (p->y + 1 + off)) * 8, p->h20, 0);
                    sub_0207c034(p->w8[j], 1, -1);
                    j = j + 1;
                    off = off + 2;
                } while (j < n);
            }
        }
    } else {
        if ((p->h4e & 1) != 0) {
            if (n > 0) {
                off = 0;
                do {
                    p->w8[j] = sub_0207aaa8(0x201, (p->x + 2) * 8, (p->y + 1 + off) * 8, p->h20, 0);
                    sub_0207c078(p->w8[j], 1, -1);
                    j = j + 1;
                    off = off + 2;
                } while (j < n);
            }
        } else {
            if (n > 0) {
                off = 0;
                do {
                    p->w8[j] = sub_0207aaa8(0x201, (p->x + 2) * 8, (p->y + 1 + off) * 8, p->h20, 0);
                    sub_0207c034(p->w8[j], 1, -1);
                    j = j + 1;
                    off = off + 2;
                } while (j < n);
            }
        }
    }
    c.texts = p->names;
    c.order = p->items;
    c.bg = p->h48;
    c.width = 0xb;
    c.tile = p->h4a;
    c.palette = p->h4c;
    c.unkE = -1;
    c.visible = n;
    c.total = 0x39;
    c.places = g_arm9_021251A0;
    c.flags = p->h4e;
    c.unk1A = 1;
    c.first = p->h52;
    c.lines = p->lines;
    c.window = in->window;
    for (i = 0; i < 8; i++) {
        c.slots[i] = 0;
    }
    p->menu = sub_0205fb14(&c);
}

/* 0x02072030 */
void func_arm9_02072030(s16 idx)
{
    ListPanel02071CA4 *p;
    p = &g_arm9_0217FE7C[idx];
    if (!(p->state & 1)) {
        return;
    }
    sub_0205fc44(p->menu);
    sub_0201a154(p, 0, 0x574);
}

/* 0x02072070 */
void func_arm9_02072070(s16 idx)
{
    s32 i;
    ListPanel02071CA4 *p = &g_arm9_0217FE7C[idx];
    if ((p->state & 1) == 0) return;
    i = 0;
    if (p->h4e & 1) {
        for (; i < 6; i++) sub_0207ad14(p->w8[i]);
    } else {
        for (; i < 6; i++) sub_0207ac54(p->w8[i]);
    }
}

/* 0x020720DC */
void func_arm9_020720DC(s16 idx, s32 kind, s16 val)
{
    ListPanel02071CA4 *o = &g_arm9_0217FE7C[idx];
    if ((o->state & 1) == 0) return;
    o->state |= 2;
    switch (kind) {
    case 0:
        o->count = sub_0205f7a4(o->items, g_021357C8.unk46F8);
        break;
    case 1:
        o->count = sub_0205f7a4(o->items, g_021357C8.unk46F8);
        break;
    }
    o->h52 = val;
}

/* 0x02072158 */
s16 *func_arm9_02072158(s16 idx)
{
    ListPanel02071CA4 *p = &g_arm9_0217FE7C[idx];
    if ((p->state & 1) != 0) {
        return p->items;
    }
    return 0;
}

/* 0x02072184 */
void func_arm9_02072184(void)
{
    s32 i;
    Sprite *t;
    s32 n;
    Window *p;
    ListPanel02071CA4 *s;
    s32 j;
    s32 m;
    u16 *r;

    s = g_arm9_0217FE7C;
    if ((g_arm9_0217FE7C[0].state & 1) == 0) {
        return;
    }
    n = 6;
    if (s->count < 6) {
        n = s->count;
    }
    if (s->window == 0xff) {
        if ((s->h4e & 1) != 0) {
            i = 0;
            if (n > 0) {
                j = 0;
                do {
                    t = sub_0207c338(s->w8[i]);
                    if (t != 0) {
                        t->x = (s->x + 2) * 8;
                        t->y = (s->y + 1 + j) * 8;
                    }
                    i++;
                    j += 2;
                } while (i < n);
            }
        } else {
            j = 0;
            if (n > 0) {
                i = 0;
                do {
                    t = sub_0207c2f4(s->w8[j]);
                    if (t != 0) {
                        t->x = (s->x + 2) * 8;
                        t->y = (s->y + 1 + i) * 8;
                    }
                    j++;
                    i += 2;
                } while (j < n);
            }
        }
    } else {
        p = sub_0204fbdc(s->window);
        j = 0;
        if ((s->h4e & 1) != 0) {
            if (n > 0) {
                i = j;
                do {
                    t = sub_0207c338(s->w8[j]);
                    if (t != 0) {
                        t->x = (p->x + (s->x + 2)) * 8;
                        t->y = (p->y + (s->y + 1 + i)) * 8;
                    }
                    j++;
                    i += 2;
                } while (j < n);
            }
        } else {
            if (n > 0) {
                i = j;
                do {
                    t = sub_0207c2f4(s->w8[j]);
                    if (t != 0) {
                        t->x = (p->x + (s->x + 2)) * 8;
                        t->y = (p->y + (s->y + 1 + i)) * 8;
                    }
                    j++;
                    i += 2;
                } while (j < n);
            }
        }
    }
    if ((s->state & 2) == 0) {
        return;
    }
    s->state = s->state & ~2;
    /* original bug: p is never set when s->window is 0xff */
    sub_0204fe74(s->window, 0, 0, p->w, p->h, 0);
    if (n > 0) {
        sub_0205ffa0(s->menu, s->h52);
        sub_0205ffb8(s->menu);
        return;
    }
    r = sub_0203df2c(0x17);
    m = (s8)(func_arm9_020743D4(r) + 1);
    sub_02051724(s->window, (p->w - m) / 2, 5, m, 2, r, s->h4a + 1, 2, 0x84);
}

/* 0x02072428 */
void func_arm9_02072428(s16 idx, BarParam02072428 *in)
{
    BarPanel02072428 *p;
    Window *e;
    Gauge *q;
    s32 t0;
    s32 t1;

    p = &g_arm9_021803F0[idx];
    if ((p->state & 1) != 0) {
        return;
    }
    p->window = in->window;
    p->state = 3;
    p->x = in->x;
    p->y = in->y;
    p->mon = in->mon;
    p->h10 = in->hc;
    p->h18 = in->he;
    p->h1a = in->h10;
    p->h1c = in->h12;
    p->h1e = in->h14;
    p->h20 = in->h16;
    p->h22 = 0x26;
    sub_0201a154(&p->text[0], 0, 0x28);
    sub_0201a154(&p->text[1], 0, 0x28);
    sub_0201a154(&p->text[2], 0, 0x28);
    if (p->window != 0xff) {
        e = sub_0204fbdc(p->window);
        if ((p->h20 & 1) != 0) {
            p->wc = sub_0207aaa8(0x1ee, (e->x + p->x) * 8, (e->y + (p->y + 1)) * 8, p->h10, 0);
            sub_0207d298(p->wc, 2);
            sub_0207c250(p->wc, 0x10);
            p->w14 = sub_02033448(0, (e->x + p->x) * 8, (e->y + (p->y + 6)) * 8, p->h18, 0xffff);
            sub_0207c250(p->w14, 0x10);
        } else {
            p->wc = sub_0207a944(0x1ee, (e->x + p->x) * 8, (e->y + (p->y + 1)) * 8, p->h10, 0);
            sub_0207d260(p->wc, 2);
            sub_0207c21c(p->wc, 0x10);
            p->w14 = sub_020333c4(0, (e->x + p->x) * 8, (e->y + (p->y + 6)) * 8, p->h18, 0xffff);
            sub_0207c21c(p->w14, 0x10);
        }
    } else {
        if ((p->h20 & 1) != 0) {
            p->wc = sub_0207aaa8(0x1ee, p->x << 3, (p->y + 1) * 8, p->h10, 0);
            sub_0207d298(p->wc, 2);
            sub_0207c250(p->wc, 0x10);
            p->w14 = sub_02033448(0, p->x << 3, (p->y + 6) * 8, p->h18, 0xffff);
            sub_0207c250(p->w14, 0x10);
        } else {
            p->wc = sub_0207a944(0x1ee, p->x << 3, (p->y + 1) * 8, p->h10, 0);
            sub_0207d260(p->wc, 2);
            sub_0207c21c(p->wc, 0x10);
            p->w14 = sub_020333c4(0, p->x << 3, (p->y + 6) * 8, p->h18, 0xffff);
            sub_0207c21c(p->w14, 0x10);
        }
    }
    p->hp.kind = 0;
    p->hp.bg = p->h1c;
    p->hp.tile = p->h1e + 0x1f;
    p->hp.pal = p->h1a;
    p->hp.unk5 = 0;
    p->hp.unk6 = 4;
    t0 = 0;
    if (p->mon != 0) {
        t0 = p->mon->hp;
    }
    p->hp.value = t0;
    p->hp.min = 0;
    t1 = 0;
    if (p->mon != 0) {
        t1 = p->mon->hpMax;
    }
    p->hp.max = t1;
    if ((p->h20 & 1) != 0) {
        sub_02052f98(&p->hp);
    } else {
        sub_02052ec8(&p->hp);
    }
    q = &p->mp;
    q->kind = 1;
    q->bg = p->h1c;
    q->tile = p->h1e + 0x23;
    q->pal = p->h1a;
    q->unk5 = 0;
    q->unk6 = 4;
    t0 = 0;
    if (p->mon != 0) {
        t0 = p->mon->mp;
    }
    q->value = t0;
    q->min = 0;
    t1 = 0;
    if (p->mon != 0) {
        t1 = p->mon->mpMax;
    }
    q->max = t1;
    if ((p->h20 & 1) != 0) {
        sub_02052f98(q);
    } else {
        sub_02052ec8(q);
    }
}

/* 0x02072808 */
void func_arm9_02072808(s16 idx)
{
    BarPanel02072428 *e = &g_arm9_021803F0[idx];
    if ((e->state & 1) == 0) {
        return;
    }
    if (e->text[0].width != 0 && e->text[0].height != 0) {
        sub_02051bc4(&e->text[0]);
        sub_0201a154(&e->text[0], 0, 0x28);
    }
    if (e->text[1].width != 0 && e->text[1].height != 0) {
        sub_02051bc4(&e->text[1]);
        sub_0201a154(&e->text[1], 0, 0x28);
    }
    if (e->text[2].width != 0 && e->text[2].height != 0) {
        sub_02051bc4(&e->text[2]);
        sub_0201a154(&e->text[2], 0, 0x28);
    }
    sub_0201a154(e, 0, 0x1e4);
}

/* 0x020728C0 */
void func_arm9_020728C0(s16 idx)
{
    BarPanel02072428 *p = &g_arm9_021803F0[idx];
    if ((p->state & 1) == 0) {
        return;
    }
    if ((p->h20 & 1) != 0) {
        sub_0207ad14(p->wc);
        sub_0207ad14(p->w14);
    } else {
        sub_0207ac54(p->wc);
        sub_0207ac54(p->w14);
    }
}

/* 0x02072910 */
void func_arm9_02072910(s16 idx, DigimonData *mon)
{
    BarPanel02072428 *p;
    Gauge *q;
    s32 t0;
    s32 t1;

    p = &g_arm9_021803F0[idx];
    if ((p->state & 1) == 0) {
        return;
    }
    p->state = p->state | 2;
    p->mon = mon;
    p->hp.kind = 0;
    p->hp.bg = p->h1c;
    p->hp.tile = p->h1e + 0x1f;
    p->hp.pal = p->h1a;
    p->hp.unk5 = 0;
    p->hp.unk6 = 4;
    t0 = 0;
    if (p->mon != 0) {
        t0 = p->mon->hp;
    }
    p->hp.value = t0;
    p->hp.min = 0;
    t1 = 0;
    if (p->mon != 0) {
        t1 = p->mon->hpMax;
    }
    p->hp.max = t1;
    q = &p->mp;
    q->kind = 1;
    q->bg = p->h1c;
    q->tile = p->h1e + 0x23;
    q->pal = p->h1a;
    q->unk5 = 0;
    q->unk6 = 4;
    t0 = 0;
    if (p->mon != 0) {
        t0 = p->mon->mp;
    }
    q->value = t0;
    q->min = 0;
    t1 = 0;
    if (p->mon != 0) {
        t1 = p->mon->mpMax;
    }
    q->max = t1;
}

/* 0x020729F4 */
void func_arm9_020729F4(void)
{
    s32 i;
    Window *e;
    Sprite *r;
    BarPanel02072428 *o = g_arm9_021803F0;
    u16 *str;

    for (i = 0; i < 3; o++, i++) {
        if (o->state & 1) {
            if (o->mon == 0) {
                if (o->h20 & 1) {
                    sub_0207c250(o->wc, 0x10);
                    sub_0207c250(o->w14, 0x10);
                } else {
                    sub_0207c21c(o->wc, 0x10);
                    sub_0207c21c(o->w14, 0x10);
                }
            } else {
                if (o->h20 & 1) {
                    sub_0207c2bc(o->wc, 0x10);
                    sub_0207c2bc(o->w14, 0x10);
                } else {
                    sub_0207c284(o->wc, 0x10);
                    sub_0207c284(o->w14, 0x10);
                }
            }

            if (o->window == 0xff) {
                if (!(o->h20 & 1)) r = sub_0207c2f4(o->wc);
                else r = sub_0207c338(o->wc);
                if (r != 0) {
                    r->x = o->x << 3;
                    r->y = (o->y + 1) << 3;
                }
                if (!(o->h20 & 1)) r = sub_0207c2f4(o->w14);
                else r = sub_0207c338(o->w14);
                if (r != 0) {
                    r->x = o->x << 3;
                    r->y = (o->y + 6) << 3;
                }
            } else {
                e = sub_0204fbdc(o->window);
                if (!(o->h20 & 1)) r = sub_0207c2f4(o->wc);
                else r = sub_0207c338(o->wc);
                if (r != 0) {
                    r->x = (e->x + o->x) << 3;
                    r->y = (e->y + (o->y + 1)) << 3;
                }
                if (!(o->h20 & 1)) r = sub_0207c2f4(o->w14);
                else r = sub_0207c338(o->w14);
                if (r != 0) {
                    r->x = (e->x + o->x) << 3;
                    r->y = (e->y + (o->y + 6)) << 3;
                }
            }

            if (o->state & 2) {
                o->state &= ~2;
                /* original bug: e is never set when o->window is 0xff */
                sub_0204fe74(o->window, o->x, 0, 8, e->h, 0);
                if (o->mon == 0) {
                    sub_0204ff40(o->window);
                    return;
                }
                if (o->h20 & 1) sub_020334f8(o->mon->unk1A, o->w14);
                else sub_020334cc(o->mon->unk1A, o->w14);
                sub_020533b4(&o->hp, o->x + 4, o->y + 3, o->window);
                sub_020533b4(&o->mp, o->x + 4, o->y + 5, o->window);

                if (o->text[0].width != 0 && o->text[0].height != 0) {
                    sub_02051bc4(&o->text[0]);
                    sub_0201a154(&o->text[0], 0, 0x28);
                }
                {
                    str = (u16 *)o->mon->name;
                    o->text[0].bg = o->h1c;
                    o->text[0].tile = o->h1e + 1;
                    o->text[0].palette = 1;
                    o->text[0].width = 8;
                    o->text[0].height = 2;
                    o->text[0].pixels = sub_0204a05c(0x200);
                    o->text[0].map = sub_0204a05c(0x20);
                    o->text[0].flags = o->h20;
                    sub_02051330(&o->text[0]);
                    sub_02052a0c(&o->text[0], str, 0, 9999);
                    sub_020525b0(&o->text[0], o->x, o->y, o->window);
                }

                if (o->text[1].width != 0 && o->text[1].height != 0) {
                    sub_02051bc4(&o->text[1]);
                    sub_0201a154(&o->text[1], 0, 0x28);
                }
                {
                    str = sub_0204a05c(0x14);
                    sub_0203d86c(o->mon->hp, 4, str, 0);
                    str[4] = 0xb;
                    sub_0203d86c(o->mon->hpMax, 4, str + 5, 0);
                    o->text[1].bg = o->h1c;
                    o->text[1].tile = o->h1e + 0x11;
                    o->text[1].palette = 4;
                    o->text[1].width = 7;
                    o->text[1].height = 1;
                    o->text[1].pixels = sub_0204a05c(0xe0);
                    o->text[1].map = sub_0204a05c(0xe);
                    o->text[1].flags = o->h20;
                    sub_02051330(&o->text[1]);
                    sub_02052a0c(&o->text[1], str, 0, 9999);
                    sub_020525b0(&o->text[1], o->x + 2, o->y + 4, o->window);
                }

                if (o->text[2].width != 0 && o->text[2].height != 0) {
                    sub_02051bc4(&o->text[2]);
                    sub_0201a154(&o->text[2], 0, 0x28);
                }
                {
                    str = sub_0204a05c(0x14);
                    sub_0203d86c(o->mon->mp, 4, str, 0);
                    str[4] = 0xb;
                    sub_0203d86c(o->mon->mpMax, 4, str + 5, 0);
                    o->text[2].bg = o->h1c;
                    o->text[2].tile = o->h1e + 0x18;
                    o->text[2].palette = 4;
                    o->text[2].width = 7;
                    o->text[2].height = 1;
                    o->text[2].pixels = sub_0204a05c(0xe0);
                    o->text[2].map = sub_0204a05c(0xe);
                    o->text[2].flags = o->h20;
                    sub_02051330(&o->text[2]);
                    sub_02052a0c(&o->text[2], str, 0, 9999);
                    sub_020525b0(&o->text[2], o->x + 2, o->y + 6, o->window);
                }
            }
        }
    }
}

/* 0x02072F30 */
void func_arm9_02072F30(u8 id, u16 x, s16 y, s32 w, s16 p5, u16 p6, u16 p7, u16 *p8, s32 p9)
{
    NamePanel02072F30 *g = &g_arm9_0217EB74;
    Window *rec;
    u16 buf[8];
    s32 n;

    if ((g_arm9_0217EB74.state & 1) != 0) {
        return;
    }
    if (p8 == 0) {
        return;
    }
    n = 0;
    g->state = g->state | 1;
    if (p9 != -1) {
        buf[0] = 0x55;
        sub_0203d86c(p9, 3, buf + 1, 0);
        n = func_arm9_020743D4(buf);
    }
    g->window = id;
    g->y = y;
    rec = sub_0204fbdc(id);
    g->x = (rec->w - (n + 15)) / 2;
    g->h10 = x;
    g->h12 = p5;
    g->h14 = w;
    g->h16 = (n + 11) * 2;
    g->w8 = -1;
    g->hc = p7;
    if (p6 != 0xffff) {
        if (g->h14 & 1) {
            g->w8 = sub_0207aaa8(p6, (rec->x + (g->x - 2)) * 8, (rec->y + g->y) * 8, g->hc, 0);
        } else {
            g->w8 = sub_0207a944(p6, (rec->x + (g->x - 2)) * 8, (rec->y + g->y) * 8, g->hc, 0);
        }
    }
    g->he = p9;
    g->name = p8;
    sub_02051724(g->window, g->x, g->y, 0xb, 2, g->name, g->h12 + 1 + 0x10000, 2, g->h14 | 0x80);
    if (p9 == -1) {
        return;
    }
    sub_02051724(g->window, g->x + 0xf, g->y, n, 2, buf, g->h12 + 0x17 + 0x10000, 2, g->h14 | 0x80);
}

/* 0x02073160 */
void func_arm9_02073160(u16 *a, s32 b)
{
    NamePanel02072F30 *g = &g_arm9_0217EB74;
    Window *rec;
    u16 *buf;
    s32 w;

    if ((g_arm9_0217EB74.state & 1) == 0) {
        return;
    }
    if (a != 0) {
        g->name = a;
    }
    w = g->he = 0;
    if (b != -1) {
        buf = sub_0204a05c(8);
        buf[0] = 0x55;
        sub_0203d86c(b, 3, buf + 1, 0);
        w = func_arm9_020743D4(buf);
        g->he = b;
    }
    rec = sub_0204fbdc(g->window);
    g->x = (rec->w - (w + 15)) / 2;
    sub_02051724(g->window, g->x, g->y, 0xb, 2, g->name, g->h12 + 1 + 0x10000, 2, g->h14 | 0x80);
    if (b == -1) {
        return;
    }
    sub_02051724(g->window, g->x + 0xf, g->y, w, 2, buf, g->h12 + 0x17 + 0x10000, 2, g->h14 | 0x80);
}

/* 0x020732AC */
void func_arm9_020732AC(void)
{
    NamePanel02072F30 *g = &g_arm9_0217EB74;
    Window *rec;
    Sprite *d;
    if ((g_arm9_0217EB74.state & 1) == 0) return;
    rec = sub_0204fbdc(g->window);
    if (g->h14 & 1) {
        d = sub_0207c338(g->w8);
    } else {
        d = sub_0207c2f4(g->w8);
    }
    if (d == 0) return;
    d->x = (rec->x + (g->x - 2)) * 8;
    d->y = (rec->y + g->y) * 8;
}

/* 0x0207332C */
void func_arm9_0207332C(void)
{
    NamePanel02072F30 *g;
    s32 w;
    Window *rec;

    g = &g_arm9_0217EB74;
    if ((g_arm9_0217EB74.state & 1) == 0) {
        return;
    }
    if (g->h14 & 1) {
        w = g->w8;
        if (w != -1) {
            sub_0207ad14(w);
        }
    } else {
        w = g->w8;
        if (w != -1) {
            sub_0207ac54(w);
        }
    }
    rec = sub_0204fbdc(g->window);
    sub_0204fe74(g->window, 0, 0, rec->w, rec->h, 0);
    if (g->text[0].width != 0 && g->text[0].height != 0) {
        sub_02051bc4(&g->text[0]);
        sub_0201a154(&g->text[0], 0, 0x28);
    }
    if (g->he != -1 && g->text[1].width != 0 && g->text[1].height != 0) {
        sub_02051bc4(&g->text[1]);
        sub_0201a154(&g->text[1], 0, 0x28);
    }
    sub_0201a154(g, 0, 0x6c);
}

/* 0x02073428 */
s32 func_arm9_02073428(const s16 *r, s32 n)
{
    s32 x = -1;
    s32 y = -1;
    s32 i;

    if (sub_0208113c() != 0 || sub_0208115c() != 0) {
        x = (s16)sub_0208118c();
        y = (s16)sub_0208119c();
    }
    for (i = 0; i < n; i++) {
        if (r[i * 4] <= x && r[i * 4] + r[i * 4 + 2] >= x && r[i * 4 + 1] <= y && r[i * 4 + 1] + r[i * 4 + 3] >= y) {
            return 1;
        }
    }
    return 0;
}

/* 0x020734D8 */
u16 *func_arm9_020734D8(s16 id)
{
    BagStack *e = sub_0205f498(id);
    u16 *r;

    if (e == 0) {
        return 0;
    }
    r = sub_0204a05c(8);
    sub_0203d86c(e->count, 2, r + 1, 0);
    r[0] = 0x37;
    return r;
}

/* the two colours of one of the five marks, in the palette of the main or the sub screen */
#define PAIR(G, v1, v2, o1, o2) \
    { \
        sub_0204ca6c(v1, 1, 0x20, G((o1))); \
        sub_0204ca6c(v2, 1, 0x20, G((o2))); \
    }

/* 0x02073524 */
void func_arm9_02073524(u8 a, u8 b, u8 c, u8 d, u8 e, u8 f, s32 g, u8 h)
{
    if (h == 0) {
        if (a == 0) {
            if (b) PAIR(sub_0204d81c, 0x31f, 0x115f, (g << 4) + 6 + 0x900, (g << 4) + 7 + 0x900)
            if (c) PAIR(sub_0204d81c, 0x31f, 0x115f, (g << 4) + 0x108 + 0x800, (g << 4) + 9 + 0x900)
            if (d) PAIR(sub_0204d81c, 0x31f, 0x115f, (g << 4) + 0xa + 0x900, (g << 4) + 0xb + 0x900)
            if (e) PAIR(sub_0204d81c, 0x31f, 0x115f, (g << 4) + 0x10c + 0x800, (g << 4) + 0xd + 0x900)
            if (f) PAIR(sub_0204d81c, 0x31f, 0x115f, (g << 4) + 0xe + 0x900, (g << 4) + 0xf + 0x900)
        } else {
            if (b) PAIR(sub_0204d81c, 0x7f46, 0x7d00, (g << 4) + 6 + 0x900, (g << 4) + 7 + 0x900)
            if (c) PAIR(sub_0204d81c, 0x7f46, 0x7d00, (g << 4) + 0x108 + 0x800, (g << 4) + 9 + 0x900)
            if (d) PAIR(sub_0204d81c, 0x7f46, 0x7d00, (g << 4) + 0xa + 0x900, (g << 4) + 0xb + 0x900)
            if (e) PAIR(sub_0204d81c, 0x7f46, 0x7d00, (g << 4) + 0x10c + 0x800, (g << 4) + 0xd + 0x900)
            if (f) PAIR(sub_0204d81c, 0x7f46, 0x7d00, (g << 4) + 0xe + 0x900, (g << 4) + 0xf + 0x900)
        }
        sub_0204c1fc();
    } else {
        if (a == 0) {
            if (b) PAIR(sub_0204d82c, 0x31f, 0x115f, (g << 4) + 6 + 0x900, (g << 4) + 7 + 0x900)
            if (c) PAIR(sub_0204d82c, 0x31f, 0x115f, (g << 4) + 0x108 + 0x800, (g << 4) + 9 + 0x900)
            if (d) PAIR(sub_0204d82c, 0x31f, 0x115f, (g << 4) + 0xa + 0x900, (g << 4) + 0xb + 0x900)
            if (e) PAIR(sub_0204d82c, 0x31f, 0x115f, (g << 4) + 0x10c + 0x800, (g << 4) + 0xd + 0x900)
            if (f) PAIR(sub_0204d82c, 0x31f, 0x115f, (g << 4) + 0xe + 0x900, (g << 4) + 0xf + 0x900)
        } else {
            if (b) PAIR(sub_0204d82c, 0x7f46, 0x7d00, (g << 4) + 6 + 0x900, (g << 4) + 7 + 0x900)
            if (c) PAIR(sub_0204d82c, 0x7f46, 0x7d00, (g << 4) + 0x108 + 0x800, (g << 4) + 9 + 0x900)
            if (d) PAIR(sub_0204d82c, 0x7f46, 0x7d00, (g << 4) + 0xa + 0x900, (g << 4) + 0xb + 0x900)
            if (e) PAIR(sub_0204d82c, 0x7f46, 0x7d00, (g << 4) + 0x10c + 0x800, (g << 4) + 0xd + 0x900)
            if (f) PAIR(sub_0204d82c, 0x7f46, 0x7d00, (g << 4) + 0xe + 0x900, (g << 4) + 0xf + 0x900)
        }
        sub_0204c214();
    }
}

/* 0x02073B6C */
void func_arm9_02073B6C(u32 a, s32 x, s32 y)
{
    Slots02073C64 *g;
    s32 posY;
    s32 posX;
    u32 id;
    u32 *tab;
    DigimonData *obj;
    s32 i;

    g = &g_arm9_0217EC5C;
    if (a < 3) {
        id = sub_02032eac(a);
    } else {
        id = sub_02032efc(a - 3);
    }
    if (id == 0) {
        return;
    }
    tab = sub_02032ea0();
    for (i = 0; i < 8; i++) {
        if (tab[i] == id) {
            break;
        }
    }
    if (i == 8) {
        return;
    }
    g->ids[i] = a;
    posX = x + g_arm9_02119200[2 * i];
    posY = y + g_arm9_02119200[2 * i + 1];
    g->slotX[i] = posX;
    g->slotY[i] = posY;
    g->uids[i] = id;
    obj = sub_02032ae4(id);
    func_ov02_02229304(a, id, obj->hp, obj->mp);
    func_ov02_022292C8(a);
    func_ov02_022292D4(a, posX, posY);
}

/* 0x02073C64 */
void func_arm9_02073C64(s16 x, s16 y, u16 z)
{
    Slots02073C64 *p = &g_arm9_0217EC5C;
    u32 *t;
    s32 i;
    s32 j;

    g_arm9_0217EC5C.x = x;
    g_arm9_0217EC5C.y = y;
    if (g_arm9_0217EC5C.frame != -1) {
        sub_0207a6a4(0x1f0, x + 8, y + 0x68, z, 0, p->frame);
    } else {
        p->frame = sub_0207a944(0x1f1, 0x18, 0x98, z, 0);
    }
    sub_0207d260(p->frame, 3);
    sub_0207d320(p->frame, 0x3f);
    for (i = 0, j = 0; i < 5; j += 2, i++) {
        p->markX[i] = x;
        p->markY[i] = y;
        if (p->marks[i] != -1) {
            sub_0207a6a4(0x1f0, x + g_arm9_02119200[j], y + g_arm9_02119200[j + 1], z, 0, p->marks[i]);
        } else {
            p->marks[i] = sub_0207a944(0x1f0, x + g_arm9_02119200[j], y + g_arm9_02119200[j + 1], z, 0);
        }
        sub_0207d260(p->marks[i], 3);
        sub_0207d320(p->marks[i], 0x3f);
    }
    func_arm9_02073B6C(0, x, y);
    func_arm9_02073B6C(1, x, y);
    func_arm9_02073B6C(2, x, y);
    func_arm9_02073B6C(3, x, y);
    func_arm9_02073B6C(4, x, y);
    func_arm9_02073B6C(5, x, y);
    t = sub_02032ea0();
    for (i = 0; i < 8; i++) {
        if (t[i] == 0) {
            p->ids[i] = 0xffff;
            p->slotX[i] = x;
            p->slotY[i] = y;
            p->uids[i] = 0;
        }
    }
}

/* 0x02073E78 */
void func_arm9_02073E78(s32 a, s32 b)
{
    u16 *ids = g_arm9_0217EC5C.ids;
    u16 id = ids[b];
    s32 w = g_arm9_0217EC5C.uids[b];
    s16 x = g_arm9_0217EC5C.slotX[b];
    s16 y = g_arm9_0217EC5C.slotY[b];

    ids[b] = ids[a];
    g_arm9_0217EC5C.uids[b] = g_arm9_0217EC5C.uids[a];
    g_arm9_0217EC5C.slotX[b] = g_arm9_0217EC5C.slotX[a];
    g_arm9_0217EC5C.slotY[b] = g_arm9_0217EC5C.slotY[a];
    ids[a] = id;
    g_arm9_0217EC5C.uids[a] = w;
    g_arm9_0217EC5C.slotX[a] = x;
    g_arm9_0217EC5C.slotY[a] = y;
    /* original bug: the ids are u16, so they are never -1 */
    if (ids[a] != -1) {
        func_ov02_022292EC(ids[a], g_arm9_02119200[a * 2], g_arm9_02119200[a * 2 + 1]);
    }
    if (ids[b] != -1) {
        func_ov02_022292EC(ids[b], g_arm9_02119200[b * 2], g_arm9_02119200[b * 2 + 1]);
    }
}

/* 0x02073F5C */
void func_arm9_02073F5C(s32 a, u16 b)
{
    if (func_arm9_02073F8C(a) == -1) {
        return;
    }
    func_ov02_022292F8(a, b);
}

/* 0x02073F8C */
s32 func_arm9_02073F8C(s32 a)
{
    u16 *b;
    s32 i;
    b = g_arm9_0217EC5C.ids;
    i = 0;
    do {
        if (a == b[i]) {
            return i;
        }
        i++;
    } while (i < 8);
    return -1;
}

/* 0x02073FC0 */
u16 func_arm9_02073FC0(s32 i)
{
    return g_arm9_0217EC5C.ids[i];
}

/* 0x02073FD4 */
void func_arm9_02073FD4(s32 a)
{
    s32 i = func_arm9_02073F8C(a);
    if (i == -1) return;
    func_ov02_022292E0(a);
    g_arm9_0217EC5C.ids[i] = 0xffff;
    g_arm9_0217EC5C.uids[i] = 0;
    g_arm9_0217EC5C.slotX[i] = 0;
    g_arm9_0217EC5C.slotY[i] = 0;
}

/* 0x02074040 */
void func_arm9_02074040(void)
{
    s32 i;
    Slots02073C64 *t = &g_arm9_0217EC5C;

    sub_0207ac54(g_arm9_0217EC5C.frame);
    g_arm9_0217EC5C.frame = -1;
    g_arm9_0217EC5C.x = 0;
    g_arm9_0217EC5C.y = 0;
    for (i = 0; i < 5; i++) {
        sub_0207ac54(t->marks[i]);
        t->marks[i] = -1;
        t->markX[i] = 0;
        t->markY[i] = 0;
    }
    func_arm9_02073FD4(0);
    func_arm9_02073FD4(1);
    func_arm9_02073FD4(2);
    func_arm9_02073FD4(3);
    func_arm9_02073FD4(4);
    func_arm9_02073FD4(5);
    sub_02032ea0();
    clearAll();
}

/* 0x02074120 */
void func_arm9_02074120(u16 a, s16 b, s16 c)
{
    s32 i = func_arm9_02073F8C(a);

    if (i == -1) {
        return;
    }
    func_ov02_02229304(a, g_arm9_0217EC5C.uids[i], b, c);
}

/* 0x02074164 */
void func_arm9_02074164(s32 a, s32 x, s32 y)
{
    Slots02073C64 *g = &g_arm9_0217EC5C;
    s32 id = func_arm9_02073F8C(a);
    if (id == -1) return;
    g->slotX[id] = x;
    g->slotY[id] = y;
    func_ov02_022292EC(a, x + g_arm9_02119200[id * 2], y + g_arm9_02119200[id * 2 + 1]);
}

/* 0x020741E0 */
void func_arm9_020741E0(s16 a, s16 b)
{
    s32 i;
    Slots02073C64 *p;
    s32 k;

    g_arm9_0217EC5C.x = a;
    g_arm9_0217EC5C.y = b;
    p = &g_arm9_0217EC5C;
    sub_0207c37c(g_arm9_0217EC5C.frame, a + 0x18, b + 0x98);
    i = 0;
    k = i;
    do {
        p->markX[i] = a;
        p->markY[i] = b;
        sub_0207c37c(p->marks[i], a + g_arm9_02119200[k], b + g_arm9_02119200[k + 1]);
        i++;
        k += 2;
    } while (i < 5);
    func_arm9_02074164(0, a, b);
    func_arm9_02074164(1, a, b);
    func_arm9_02074164(2, a, b);
    func_arm9_02074164(3, a, b);
    func_arm9_02074164(4, a, b);
    func_arm9_02074164(5, a, b);
}

/* 0x020742D0 */
void func_arm9_020742D0(u8 *out, u32 mask, s32 kind)
{
    s32 n;
    Slots02073C64 *t;
    s32 i;
    out[0] = 0;
    out[1] = 0;
    out[2] = 0;
    out[3] = 0;
    out[4] = 0;
    out[5] = 0;
    out[6] = 0;
    out[7] = 0;
    out[8] = 0;
    out[9] = 0;
    out[10] = 0;
    out[11] = 0;
    t = &g_arm9_0217EC5C;
    if (kind == 0) {
        for (i = 0, n = 0; i < 5; i++) {
            s32 v = t->uids[i];
            if (v != 0) {
                if (mask & (1 << (4 - i))) {
                    ((s32 *)out)[n] = v;
                }
                n++;
            }
        }
    } else {
        for (i = 0, n = 0; i < 3; i++) {
            s32 v = t->uids[5 + i];
            if (v != 0) {
                if (mask & (2 << (2 - i))) {
                    ((s32 *)out)[n] = v;
                }
                n++;
            }
        }
    }
}

/* 0x02074384 */
s32 func_arm9_02074384(s32 x)
{
    s32 n;
    s32 d;
    if (x == 0) {
        return 1;
    }
    d = 1;
    n = 1;
    do {
        if (x / d == 0) {
            return n - 1;
        }
        d = d * 10;
        n = n + 1;
    } while (n < 8);
    return 1;
}

/* 0x020743D4 */
s32 func_arm9_020743D4(u16 *arr)
{
    s32 i;
    i = 0;
    do {
        if ((u16)(arr[i] + 2) <= 1) {
            return (s8)i;
        }
        i++;
    } while (i < 0x20);
    return 0;
}

/* 0x02074410 */
s32 func_arm9_02074410(u16 *p)
{
    s32 i;
    s32 n = 0;

    for (i = 0; i < 0x10; i++) {
        u16 v = p[i];
        if (v != 0) {
            n++;
            if ((u16)(v + 2) <= 1) {
                return (s8)n;
            }
        }
    }
    return 0;
}

/* 0x0207445C */
void func_arm9_0207445C(s32 idx, s16 *value, s16 target, s16 step)
{
    g_arm9_0217EA3C[idx] = value;
    g_arm9_0217EA2C[idx] = target;
    g_arm9_0217EA1C[idx] = step;
}

/* 0x0207448C */
s32 func_arm9_0207448C(s32 i)
{
    *g_arm9_0217EA3C[i] += g_arm9_0217EA1C[i];
    if (g_arm9_0217EA1C[i] > 0) {
        if (*g_arm9_0217EA3C[i] >= g_arm9_0217EA2C[i]) {
            *g_arm9_0217EA3C[i] = g_arm9_0217EA2C[i];
            return 1;
        }
    } else if (g_arm9_0217EA1C[i] < 0) {
        if (*g_arm9_0217EA3C[i] <= g_arm9_0217EA2C[i]) {
            *g_arm9_0217EA3C[i] = g_arm9_0217EA2C[i];
            return 1;
        }
    } else {
        *g_arm9_0217EA3C[i] = g_arm9_0217EA2C[i];
        return 1;
    }
    return 0;
}

/* 0x02074534 */
void func_arm9_02074534(u16 x)
{
    switch (x) {
    case 0:
        sub_020529ac();
        break;
    case 1:
        sub_0205294c();
        break;
    case 2:
        sub_0205297c();
        break;
    default:
        sub_020529ac();
        break;
    }
}

/* 0x02074574 */
void func_arm9_02074574(u16 x)
{
    switch (x) {
    case 0:
        sub_020529c4();
        break;
    case 1:
        sub_02052964();
        break;
    case 2:
        sub_02052994();
        break;
    default:
        sub_020529c4();
        break;
    }
}

/* 0x020745B4: marks the greatest and the smallest of the Digimon's eight values */
void func_arm9_020745B4(Slot020688C0 *o)
{
    s32 i;
    s32 sum;
    s32 avg;
    s32 max;
    s32 min;
    s32 v;

    i = 0;
    sum = 0;
    do {
        sum += o->mon->resist[i];
        i++;
    } while (i < 8);
    o->unk1B0 = o->unk1B2 = -1;
    avg = sum / 8;
    min = avg;
    max = avg;
    i = 0;
    do {
        v = o->mon->resist[i];
        if (v > max) {
            o->unk1B0 = i;
            v = o->mon->resist[i];
            max = v;
        }
        if (v < min) {
            o->unk1B2 = i;
            min = o->mon->resist[i];
        }
        i++;
    } while (i < 8);
    if (o->unk1B0 != -1) {
        sub_0205014c(D_02100F14[o->unk1B0], 999, 999, o->unk16, 0, 0, 0, 0, o->window, 1);
    }
    if (o->unk1B2 != -1) {
        sub_0205014c(D_02100F14[o->unk1B2], 999, 999, o->unk18, 0, 0, 0, 0, o->window, 2);
    }
}
