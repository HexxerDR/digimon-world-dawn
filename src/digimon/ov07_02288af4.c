/* ov07_02288af4, 104 functions 0x02288AF4-0x02292078: the digivolution screen of overlay 7 (GUESS): the tree of forms, its
 * choice menu, the change into the chosen form (Task, Tree), and the screen behind it that asks which skill a new one
 * replaces (SkillTask, SkillGfx). 0x02289B88-0x0228CDF4 come from digivolve_screen_02289b88.c.
 * No extra compiler flag: the unused table at 0x022A440E stays (with -ipa file it is dropped). */
#include "types.h"
#include "nitro_hwreg.h"
#include "shared/arm9_lib.h"
#include "shared/arm9_lib_b.h"
#include "shared/arm9_lib_c.h"
#include "shared/arm9_game.h"
#include "shared/arm9_game_b.h"
#include "shared/arm9_game_c.h"
#include "shared/arm9_args.h"
#include "shared/overlays.h"
#include "shared/globals.h"
#include "shared/globals_b.h"
#include "shared/globals_c.h"
#include "shared/structs.h"
#include "shared/structs_b.h"
#include "shared/ov07.h"

/* sixteen of the 18 bytes of DigimonData.name; the ROM copies them byte by byte */
typedef struct {
    u8 b[16];
} Name;

/* a condition of an evolution */
typedef struct {
    s32 type;
    s32 value;
} Condition;

typedef struct {
    s32 prev;               /* 0x00: species it evolves from */
    s32 next[3];            /* 0x04 */
    Condition own[3];       /* 0x10 */
    Condition evolve[3][3]; /* 0x28 */
} Evolution;

/* the choice of a menu */
typedef struct {
    u8 pad0[8];
    s16 row;
    u8 pada[4];
} Choice;

/* the files of one background */
typedef struct {
    void *palFile;          /* 0x00 */
    void *chrFile;          /* 0x04 */
    void *scrFile;          /* 0x08 */
    void *pal;              /* 0x0c */
    void *chr;              /* 0x10 */
    void *scr;              /* 0x14 */
} BgFiles;

/* a text block (0x02051330, 0x02052a0c, 0x020525b0, 0x02051bc4) */
typedef struct {
    s32 kind;               /* 0x00 */
    u16 h04;
    u16 h06;
    u16 h08;
    u16 h0a;
    u16 h0c;
    u16 h0e;
    u16 h10;
    s16 width;              /* 0x12 */
    s16 height;             /* 0x14 */
    u16 h16;
    s32 w18;
    void *w1c;              /* 0x1c: width * height * 0x20 bytes */
    void *w20;              /* 0x20: width * height * 2 bytes */
    s32 w24;
} Text;                     /* 0x28 */

/* a number block (0x02052ec8, 0x02052f98, 0x020533b4) */
typedef struct {
    u8 b0;
    u8 b1;
    s16 h2;
    u8 b4;
    u8 b5;
    u8 b6;
    u8 pad7;
    s32 w8;
    s32 wc;
    s32 w10;
} Gauge;                    /* 0x14 */

/* one of the two windows with a Digimon's name, level and points */
typedef struct {
    u8 window;              /* 0x000: 0xff = none */
    u8 flags;               /* 0x001: 1 = open, 2 = draw */
    s16 x;                  /* 0x002 */
    s16 y;                  /* 0x004 */
    u8 pad6[2];
    DigimonData *digimon;       /* 0x008 */
    s32 frame;              /* 0x00c: sprite */
    u16 h10;
    u8 pad12[2];
    s32 mark;               /* 0x014: sprite */
    u16 h18;
    u16 h1a;
    u16 h1c;
    s16 h1e;
    s16 h20;
    u16 h22;                /* 0x022: bit 0 = the other screen */
    u16 h24;
    u8 pad26[2];
    Text text[4];           /* 0x028 */
    Gauge a;                /* 0x0c8 */
    u8 paddc[0x90];
    Gauge b;                /* 0x16c */
    u8 pad180[0x90];
} StatusPanel;              /* 0x210 */

typedef struct {
    u8 window;
    u8 b1;
    s16 x;
    s16 y;
    u8 pad6[2];
    DigimonData *digimon;
    u16 hc;
    u16 he;
    u16 h10;
    u16 h12;
    s16 h14;
    s16 h16;
    u16 h18;
} StatusSetup;

/* one of the two windows with five values */
typedef struct {
    u8 window;              /* 0x00: 0xff = none */
    u8 flags;               /* 0x01: 1 = open, 2 = draw */
    s16 x;                  /* 0x02 */
    s16 y;                  /* 0x04 */
    u8 pad6[2];
    DigimonData *digimon;       /* 0x08 */
    u16 color[5];           /* 0x0c: 1 = higher than before, 2 = lower */
    u8 pad16[2];
    s32 frame;              /* 0x18: sprite */
    u16 h1c;
    u16 h1e;
    s16 h20;
    s16 h22;
    u16 h24;                /* 0x24: bit 0 = the other screen */
    u16 h26;
    Text text[5];           /* 0x28 */
} ValuePanel;               /* 0xf0 */

typedef struct {
    u8 window;
    u8 b1;
    s16 x;
    s16 y;
    u8 pad6[2];
    DigimonData *digimon;
    u16 color[5];
    u16 h16;
    u16 h18;
    s16 h1a;
    s16 h1c;
    u16 h1e;
} ValueSetup;

typedef struct {
    BgFiles files[3];       /* 0x000 */
    u8 pad48[0x18];
    s32 frame[5];           /* 0x060 */
    s32 subFrame[15];       /* 0x074 */
    s32 mark[5];            /* 0x0b0 */
    s32 subMark[15];        /* 0x0c4 */
    u8 pad100[8];
    s32 light[5];           /* 0x108 */
    s16 lightX;             /* 0x11c */
    s16 lightY;             /* 0x11e */
    s32 cursor;             /* 0x120 */
    s32 effect;             /* 0x124 */
    u16 effectState;        /* 0x128 */
    u8 pad12a[2];
    s32 w12c;
    s32 w130;
    s32 w134;
    s32 w138;
    s32 w13c;
    s32 w140;
    s32 w144;
    u8 pad148[8];
    s32 icon150;            /* 0x150 */
    s32 icon154;            /* 0x154 */
    s32 w158;
    s32 w15c;
    s32 menu[4];            /* 0x160 */
    u8 pad170[0xc];
    s32 icon[5];            /* 0x17c */
    s32 subIcon[15];        /* 0x190 */
    s32 subOwner[5];        /* 0x1cc */
    s16 x;                  /* 0x1e0 */
    s16 y;                  /* 0x1e2 */
    s16 iconX[5];           /* 0x1e4 */
    s16 iconY[5];           /* 0x1ee */
    s16 subIconX[15];       /* 0x1f8 */
    s16 subIconY[15];       /* 0x216 */
    s32 form[5];            /* 0x234: the form of each stage, -1 = none */
    s32 next[15];           /* 0x248: three choices for each stage */
    StatusPanel status[2];  /* 0x284 */
    ValuePanel values[2];   /* 0x6a4 */
    Text condition[3];      /* 0x884 */
    DigimonData changed;    /* 0x8fc: the Digimon as it would be after the change */
} Tree;                     /* 0xa60 */

/* the tree's movement to the selected icon */
typedef struct {
    u16 state;
    u8 pad2[2];
    s32 icon;
    s16 speedX;
    s16 speedY;
    s16 toX;
    s16 toY;
} Scroll;

typedef struct {
    u8 pad0[0x10];
    void (*end)(void);      /* 0x10 */
    u8 pad14[8];
    Tree *tree;             /* 0x1c */
    Scroll *scroll;         /* 0x20 */
    Choice *treeChoice;     /* 0x24 */
    Choice *menuChoice;     /* 0x28 */
    DigimonData *digimon;       /* 0x2c */
    u16 h30;
    u8 pad32[2];
    s32 currentIcon;        /* 0x34 */
    s32 species;            /* 0x38: of the selected icon */
    s32 icon;               /* 0x3c: the selected icon */
    s32 w40;
    u16 state;              /* 0x44 */
    u8 pad46[6];
    s32 treeList;           /* 0x4c */
    s32 menuList;           /* 0x50 */
    u8 win54;               /* 0x54..0x58: windows, 0xff = none */
    u8 win55;
    u8 win56;
    u8 win57;
    u8 win58;
    u8 forward;             /* 0x59: the condition shown is one of a change forwards */
    u8 pad5a[2];
    s32 w5c;                /* 0x5c: from 0x0204d1b0, -1 = none */
    s32 w60;                /* 0x60: from 0x0204d180, -1 = none */
} Task;

/* the skill screen */
typedef struct {
    BgFiles files[2];       /* 0x00 */
    s32 w30;
    s32 w34;
    s32 w38;
    Text text;              /* 0x3c */
} SkillGfx;                 /* 0x64 */

typedef struct {
    u8 pad0[0x10];
    void (*end)(void);      /* 0x10 */
    u8 pad14[8];
    SkillGfx *gfx;          /* 0x1c */
    Choice *choice;         /* 0x20 */
    DigimonData *digimon;       /* 0x24 */
    u16 newSkill;           /* 0x28 */
    u16 state;              /* 0x2a */
    u8 win2c;               /* 0x2c..0x31: windows, 0xff = none */
    u8 win2d;
    u8 win2e;
    u8 win2f;
    u8 win30;
    u8 win31;
    u8 pad32[2];
    s32 list;               /* 0x34 */
    s32 w38;                /* 0x38: from 0x0204d1b0 */
    s32 w3c;                /* 0x3c: from 0x0204d180 */
    u8 b40;
} SkillTask;

/* the task of a touch list */
typedef struct {
    u8 pad0[0x50];
    u8 step;                /* 0x50 */
} List;

typedef void (*ListProc)(s32 choice, s32 b, List *list);

typedef struct {
    u8 pad0[2];
    u16 icon;
} ListEntry;

/* the records of 0x0207c2f4, 0x0207c338 (0x58 bytes) and, with species, h84 and h86, of 0x02062338, 0x02062370 */
typedef struct {
    u8 pad0[2];
    s16 x;                  /* 0x02 */
    u8 pad4[2];
    s16 y;                  /* 0x06 */
    u8 pad8[0x14];
    u8 b1c;
    u8 b1d;
    u16 species;            /* 0x1e */
    u8 pad20[0x64];
    s16 h84;
    s16 h86;
} Sprite;

typedef struct {
    u8 pad0[0xe];
    s16 x;
    s16 y;
    s16 width;
    s16 height;
} Window;

/* the record of 0x0208020c */
typedef struct {
    u8 pad0[2];
    s16 h2;
    s16 h4;
} Offset;

/* the block of 0x0204f510 */
typedef struct {
    u16 f00;
    u8 pad02[2];
    s32 f04;
    s32 f08;
    u8 f0c;
    u8 pad0d[3];
    s32 f10;
    s32 f14;
    s32 f18;
    s32 f1c;
    u16 f20;
    u16 f22;
    u16 f24;
    u16 f26;
    u16 f28;
    u8 pad2a[2];
    s32 f2c;
} WindowSetup;

/* the blocks of 0x0206e1fc, 0x0206de4c and 0x02069768 */
typedef struct {
    u8 f00;
    u8 pad01;
    u16 f02;
    u16 f04;
    u8 pad06[2];
    DigimonData *f08;
    u16 f0c;
    u16 f0e;
    u16 f10;
    u16 f12;
    u16 f14;
    u8 pad16[2];
} SkillListSetup;

typedef struct {
    u8 f00;
    u8 pad01;
    u16 f02;
    u16 f04;
    u16 f06;
    u16 f08;
    s16 f0a;
    s32 f0c;
    u16 f10;
    u16 f12;
    u16 f14;
    u16 f16;
    u16 f18;
    u16 f1a;
} SkillTextSetup;

typedef struct {
    u8 f00;
    u8 pad01;
    u16 f02;
    u16 f04;
    u16 f06;
    u16 f08;
    u8 pad0a[2];
    DigimonData *f0c;
    u16 f10;
    u16 f12;
    u16 f14;
    u16 f16;
    u8 pad18[0xa];
    u16 f22;
    u16 f24;
    u16 f26;
    u16 f28;
    u16 f2a;
    u8 f2c;
    u8 pad2d[3];
} DigimonPanelSetup;

typedef struct { u8 window; u8 pad1; s16 x; s16 y; s16 speed; } WindowMove;
typedef struct { u8 window; u8 speed; } WindowClose;

/* DWDS struct ScreenCopy */
typedef struct {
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

/* the file's state */
struct {
    s8 fonts[2];            /* 0x00: -1 = none */
    Task *task;             /* 0x04: 0 when closed */
    SkillTask *skillTask;   /* 0x08: 0 when closed */
} g_022A4784;

void func_ov07_02288E2C(void);
void func_ov07_02289130(Task *o);
void func_ov07_022892B0(Task *o);
void func_ov07_02289360(void);
void func_ov07_02289364(Task *o);
void func_ov07_02289490(Task *o);
void func_ov07_022896C4(Task *o);
void func_ov07_0228982C(void);
void func_ov07_022898C4(void);
void func_ov07_0228990C(void);
void func_ov07_022899B0(void);
void func_ov07_02289A08(Task *o);
void func_ov07_02289B88(void);
void func_ov07_0228CDF4(Task *o);
void func_ov07_0228CE10(Task *o);
void func_ov07_0228CE40(Task *o);
s32 func_ov07_0228CF3C(Task *o);
void func_ov07_0228CFBC(Task *o);
u8 func_ov07_0228D218(Task *o);
u8 func_ov07_0228D2A0(Task *o);
s32 func_ov07_0228D30C(Task *o);
s32 func_ov07_0228D398(Task *o, s16 slot);
s32 func_ov07_0228D3B4(Task *o);
s32 func_ov07_0228D440(Task *o, s16 slot);
u8 func_ov07_0228D45C(Task *o);
void func_ov07_0228D514(Task *o);
void func_ov07_0228D870(Task *o);
void func_ov07_0228DAFC(Task *o);
void func_ov07_0228DCAC(Task *o, s32 back);
void func_ov07_0228DF88(Task *o);
u16 *func_ov07_0228E438(Task *o, s32 n);
void func_ov07_0228EAEC(Task *o);
void func_ov07_0228EBEC(void);
void func_ov07_0228ECD4(s32 idx, StatusSetup *s);
void func_ov07_0228EFFC(s16 idx, DigimonData *digimon);
void func_ov07_0228F0F4(void);
void func_ov07_0228F734(s32 idx, ValueSetup *s);
void func_ov07_0228F900(s16 idx);
void func_ov07_0228FA64(s16 idx);
void func_ov07_0228FABC(void);
void func_ov07_022900CC(void);
void func_ov07_022900E4(s8 a, s8 b);
void func_ov07_02290138(s8 a, s8 b);
void func_ov07_0229018C(void);
void func_ov07_022901BC(void);
s32 func_ov07_022901EC(s32 idx, u32 flag, s32 c, s32 d);
void func_ov07_022902DC(s32 mode);
void func_ov07_0229031C(s32 mode);
void func_ov07_0229035C(DigimonData *digimon, u16 newSkill);
void func_ov07_022904D8(void);
void func_ov07_022904DC(SkillTask *o);
u8 func_ov07_022905E0(void);
void func_ov07_02290600(void);
void func_ov07_022912A8(SkillTask *o);
void func_ov07_0229138C(SkillTask *o);
void func_ov07_022914EC(void);
void func_ov07_02291554(void);
void func_ov07_0229158C(SkillTask *o);
void func_ov07_02291748(void);
void func_ov07_022917F0(SkillTask *o);
void func_ov07_02291958(SkillTask *o);
void func_ov07_022919FC(SkillTask *o);
void func_ov07_02291AA4(SkillTask *o);
void func_ov07_02291ADC(SkillTask *o);
void func_ov07_02291BA4(SkillTask *o);
void func_ov07_02291C54(s32 choice, s32 b, List *list);
void func_ov07_02291E5C(void);
void func_ov07_02291E90(SkillTask *o);
void func_ov07_02291ED8(SkillTask *o);
void func_ov07_02291F48(SkillTask *o);
void func_ov07_02291F90(SkillTask *o, u16 yes, u16 no);
void func_ov07_02291FD0(Text *text, s16 skill, u8 window, s32 x, s16 y, u16 tile, s32 a6, u16 a7);

void func_ov07_0228B208(Task *o);
void func_ov07_0228B350(Task *o);
void func_ov07_0228B378(Task *o);
void func_ov07_0228B388(Task *o);
u8 func_ov07_0228B398(Task *o);
void func_ov07_0228B3F4(s32 choice, s32 b, List *list);
void func_ov07_0228B5A0(Task *o);
void func_ov07_0228B718(Task *o);
void func_ov07_0228B744(Task *o);
void func_ov07_0228B7B4(Task *o);
void func_ov07_0228B9CC(Task *o);
void func_ov07_0228B9F4(s32 choice, s32 b, List *list);
void func_ov07_0228BD04(Task *o);
void func_ov07_0228BD78(Task *o);
void func_ov07_0228BDC0(Task *o);
void func_ov07_0228BE34(Task *o);
void func_ov07_0228BE78(s32 *dst, s32 species);
void func_ov07_0228BEA8(Task *o);
void func_ov07_0228BEDC(Task *o);
void func_ov07_0228BF30(Task *o);
EvoLine *func_ov07_0228C0B0(Task *o);
void func_ov07_0228C0BC(Task *o);
void func_ov07_0228C124(Task *o);
void func_ov07_0228C214(Task *o);
void func_ov07_0228C2DC(Task *o);
void func_ov07_0228C3C8(Task *o, s32 keep);
void func_ov07_0228C560(Task *o);
void func_ov07_0228C7BC(Task *o);
void func_ov07_0228C86C(Task *o, s32 species);
void func_ov07_0228C934(Task *o);

/* the tables; the compiler sorts them by size, and the order of definition below gives the ROM's order for those of
 * 0x14 bytes */
typedef struct {
    u16 row[4];
} MenuPictures;

typedef struct {
    s16 pos[6];             /* x, y of each of the three choices */
} ChoiceOffsets;

typedef struct {
    s16 pos[10];            /* x, y of each light */
} LightOffsets;

typedef struct {
    s16 pos[10];            /* x, y of each stage */
} StageOffsets;

static const MenuPictures g_022A43DC = {{0x23b, 0x23d, 0x23f, 0x23e}};

static const u16 D_022A43E4[5] = {0x22e, 0x22f, 0x230, 0x232, 0x233};

static const ChoiceOffsets g_022A43EE = {{0x50, 0, 0x68, 0x30, 0x80, 0x60}};

/* a second copy of g_022A43FA; nothing in the ROM uses it */
static const LightOffsets g_022A440E = {{0x10, 4, 0x60, 4, 0xb0, 4, 0x100, 4, 0x150, 4}};

static const StageOffsets g_022A4422 = {{0x30, 0x30, 0x80, 0x30, 0xd0, 0x30, 0x120, 0x30, 0x170, 0x30}};

static const LightOffsets g_022A43FA = {{0x10, 4, 0x60, 4, 0xb0, 4, 0x100, 4, 0x150, 4}};

/* x, y, width, height of the three kinds of windows of 0x022901EC */
static const s16 g_022A4436[12] = {
    0, 0x18, 0x20, 7,
    0, 8, 0xa, 0xe,
    0x20, 0, 0xf, 0x15,
};

/* x, y, width, height of the five rows of the skill list */
static const s16 g_022A444E[20] = {
    0x90, 0x28, 0x78, 0x10,
    0x90, 0x38, 0x78, 0x10,
    0x90, 0x48, 0x78, 0x10,
    0x90, 0x58, 0x78, 0x10,
    0x90, 0x78, 0x78, 0x10,
};

/* open the screen for a Digimon */
void func_ov07_02288AF4(DigimonData *digimon)
{
    Task *t;
    u8 *p;
    u32 v;
    s32 i;
    u32 k;

    sub_0202a610(2);
    sub_02081cc4();
    sub_02081cdc();
    func_ov07_022900CC();
    sub_0202eb88(7);
    sub_02060440(0x180);
    sub_02060494(0x180);
    t = sub_02082320(func_ov07_02289B88, 0x11e);
    g_022A4784.task = t;
    t->end = func_ov07_02289360;
    t->digimon = digimon;
    t->state = 0;
    t->species = digimon->species;
    t->icon = 0xffff;
    t->w40 = 0xffff;
    t->forward = 0;
    t->w5c = -1;
    t->w60 = -1;
    p = sub_020c6d68(g_0218EA0C, 0xa60, 4);
    if (p != 0) sub_020807b4();
    if (sub_0202a5f4() != 0) {
        v = sub_020807f4();
        if (v <= g_0218EA10) v = g_0218EA10;
        g_0218EA10 = v;
    }
    t->tree = (Tree *)p;
    sub_0201a154(p, 0, 0xa60);
    for (i = 0; i < 5; i++) {
        t->tree->icon[i] = 0xffff;
    }
    for (i = 0; i < 15; i++) {
        t->tree->subIcon[i] = 0xffff;
    }
    for (i = 0; i < 5; i++) {
        t->tree->subOwner[i] = 0xffff;
    }
    t->tree->effect = -1;
    t->tree->effectState = 0;
    p = sub_020c6d68(g_0218EA0C, 0x10, 4);
    if (p != 0) sub_020807b4();
    if (sub_0202a5f4() != 0) {
        v = sub_020807f4();
        if (v <= g_0218EA10) v = g_0218EA10;
        g_0218EA10 = v;
    }
    t->scroll = (Scroll *)p;
    k = 4;
    do {
        p[0] = 0;
        p[1] = 0;
        p[2] = 0;
        p[3] = 0;
        p += 4;
    } while (--k);
    t->scroll->icon = -1;
    p = sub_020c6d68(g_0218EA0C, 0xe, 4);
    if (p != 0) sub_020807b4();
    if (sub_0202a5f4() != 0) {
        v = sub_020807f4();
        if (v <= g_0218EA10) v = g_0218EA10;
        g_0218EA10 = v;
    }
    t->treeChoice = (Choice *)p;
    p[0] = 0;
    p[1] = 0;
    p[2] = 0;
    p[3] = 0;
    p[4] = 0;
    p[5] = 0;
    p[6] = 0;
    p[7] = 0;
    p[8] = 0;
    p[9] = 0;
    p[10] = 0;
    p[11] = 0;
    p[12] = 0;
    p[13] = 0;

    p = sub_020c6d68(g_0218EA0C, 0xe, 4);
    if (p != 0) sub_020807b4();
    if (sub_0202a5f4() != 0) {
        v = sub_020807f4();
        if (v <= g_0218EA10) v = g_0218EA10;
        g_0218EA10 = v;
    }
    t->menuChoice = (Choice *)p;
    p[0] = 0;
    p[1] = 0;
    p[2] = 0;
    p[3] = 0;
    p[4] = 0;
    p[5] = 0;
    p[6] = 0;
    p[7] = 0;
    p[8] = 0;
    p[9] = 0;
    p[10] = 0;
    p[11] = 0;
    p[12] = 0;
    p[13] = 0;

    t->treeList = -1;
    t->menuList = -1;
    t->win54 = 0xff;
    t->win55 = 0xff;
    t->win56 = 0xff;
    t->win57 = 0xff;
    t->win58 = 0xff;
    func_ov07_02289364(t);
    func_ov07_0228982C();
}

/* open it again for the same task, after another screen */
void func_ov07_02288E2C(void)
{
    Task *t;
    u8 *p;
    u32 v;
    s32 i;
    u32 k;

    func_ov07_022900CC();
    sub_02081cc4();
    sub_02081cdc();
    sub_0202eb88(7);
    sub_02060440(0x180);
    sub_02060494(0x180);
    t = g_022A4784.task;
    t->end = func_ov07_02289360;
    t->state = 0;
    t->species = t->digimon->species;
    t->icon = 0xffff;
    t->w40 = 0xffff;
    p = sub_020c6d68(g_0218EA0C, 0xa60, 4);
    if (p != 0) sub_020807b4();
    if (sub_0202a5f4() != 0) {
        v = sub_020807f4();
        if (v <= g_0218EA10) v = g_0218EA10;
        g_0218EA10 = v;
    }
    t->tree = (Tree *)p;
    sub_0201a154(p, 0, 0xa60);
    for (i = 0; i < 5; i++) {
        t->tree->icon[i] = 0xffff;
    }
    for (i = 0; i < 15; i++) {
        t->tree->subIcon[i] = 0xffff;
    }
    for (i = 0; i < 5; i++) {
        t->tree->subOwner[i] = 0xffff;
    }
    t->tree->effect = -1;
    t->tree->effectState = 0;
    p = sub_020c6d68(g_0218EA0C, 0x10, 4);
    if (p != 0) sub_020807b4();
    if (sub_0202a5f4() != 0) {
        v = sub_020807f4();
        if (v <= g_0218EA10) v = g_0218EA10;
        g_0218EA10 = v;
    }
    t->scroll = (Scroll *)p;
    k = 4;
    do {
        p[0] = 0;
        p[1] = 0;
        p[2] = 0;
        p[3] = 0;
        p += 4;
    } while (--k);
    t->scroll->icon = -1;
    p = sub_020c6d68(g_0218EA0C, 0xe, 4);
    if (p != 0) sub_020807b4();
    if (sub_0202a5f4() != 0) {
        v = sub_020807f4();
        if (v <= g_0218EA10) v = g_0218EA10;
        g_0218EA10 = v;
    }
    t->treeChoice = (Choice *)p;
    p[0] = 0;
    p[1] = 0;
    p[2] = 0;
    p[3] = 0;
    p[4] = 0;
    p[5] = 0;
    p[6] = 0;
    p[7] = 0;
    p[8] = 0;
    p[9] = 0;
    p[10] = 0;
    p[11] = 0;
    p[12] = 0;
    p[13] = 0;

    p = sub_020c6d68(g_0218EA0C, 0xe, 4);
    if (p != 0) sub_020807b4();
    if (sub_0202a5f4() != 0) {
        v = sub_020807f4();
        if (v <= g_0218EA10) v = g_0218EA10;
        g_0218EA10 = v;
    }
    t->menuChoice = (Choice *)p;
    p[0] = 0;
    p[1] = 0;
    p[2] = 0;
    p[3] = 0;
    p[4] = 0;
    p[5] = 0;
    p[6] = 0;
    p[7] = 0;
    p[8] = 0;
    p[9] = 0;
    p[10] = 0;
    p[11] = 0;
    p[12] = 0;
    p[13] = 0;

    t->treeList = -1;
    t->menuList = -1;
    t->win54 = 0xff;
    t->win55 = 0xff;
    t->win56 = 0xff;
    t->win57 = 0xff;
    t->win58 = 0xff;
    func_ov07_02289364(t);
    func_ov07_0228982C();
}

#define FREE_H(f) do { \
    h = o->f; \
    if (h != 0) sub_020807cc(); \
    sub_020c6d28(g_0218EA0C, h); \
} while (0)

/* close everything the screen has open */
void func_ov07_02289130(Task *o)
{
    void *h;

    sub_020677e0();
    func_ov07_0228EAEC(o);
    func_ov07_0228CE10(o);
    sub_0207ac0c();
    sub_0207ac30();
    sub_02061c68();
    sub_02061c88();
    sub_020604e8();
    sub_02060524();
    func_ov07_02289490(o);
    func_ov07_022898C4();
    if (o->treeList != -1) {
        sub_0202b404(o->treeList);
        o->treeList = -1;
    }
    if (o->menuList != -1) {
        sub_0202b404(o->menuList);
        o->menuList = -1;
    }
    if (o->win54 != 0xff) {
        sub_0204f99c(o->win54);
        o->win54 = 0xff;
    }
    if (o->win55 != 0xff) {
        sub_0204f99c(o->win55);
        o->win55 = 0xff;
    }
    if (o->win56 != 0xff) {
        sub_0204f99c(o->win56);
        o->win56 = 0xff;
    }
    if (o->win57 != 0xff) {
        sub_0204f99c(o->win57);
        o->win57 = 0xff;
    }
    if (o->win58 != 0xff) {
        sub_0204f99c(o->win58);
        o->win58 = 0xff;
    }
    FREE_H(tree);
    FREE_H(scroll);
    FREE_H(treeChoice);
    FREE_H(menuChoice);
    func_ov07_0228990C();
    sub_0203d3dc();
}

/* clear the lower screen for the scene of the change */
void func_ov07_022892B0(Task *o)
{
    sub_020677e0();
    sub_0207ac0c();
    sub_02061c68();
    func_ov07_022896C4(o);
    if (o->treeList != -1) {
        sub_0202b404(o->treeList);
        o->treeList = -1;
    }
    if (o->menuList != -1) {
        sub_0202b404(o->menuList);
        o->menuList = -1;
    }
    if (o->win57 != 0xff) {
        sub_0204f99c(o->win57);
        o->win57 = 0xff;
    }
    if (o->win58 != 0xff) {
        sub_0204f99c(o->win58);
        o->win58 = 0xff;
    }
    func_ov07_022899B0();
    sub_0203d3dc();
}

u8 func_ov07_02289340(void)
{
    return g_022A4784.task == 0;
}

void func_ov07_02289360(void)
{
}

/* load the backgrounds and fonts */
void func_ov07_02289364(Task *o)
{
    char *const *p;

    p = sub_0205adf0(0x82);
    o->tree->files[0].palFile = sub_02081f10(&o->tree->files[0].pal, p[0]);
    o->tree->files[0].chrFile = sub_02081e68(&o->tree->files[0].chr, p[1]);
    o->tree->files[0].scrFile = sub_02081fb8(&o->tree->files[0].scr, p[2]);
    o->tree->files[1].palFile = sub_02081f10(&o->tree->files[1].pal, p[0]);
    o->tree->files[1].chrFile = sub_02081e68(&o->tree->files[1].chr, p[1]);
    o->tree->files[1].scrFile = sub_02081fb8(&o->tree->files[1].scr, p[2]);
    p = sub_0205adf0(0x60);
    o->tree->files[2].palFile = sub_02081f10(&o->tree->files[2].pal, p[0]);
    o->tree->files[2].chrFile = sub_02081e68(&o->tree->files[2].chr, p[1]);
    o->tree->files[2].scrFile = sub_02081fb8(&o->tree->files[2].scr, p[2]);
    sub_0204e848(0, 1);
    sub_0204e82c(0, 1);
    func_ov07_02290138(1, 2);
    func_ov07_022900E4(0, 2);
}

#define FREE(p) do { \
    void *v = (p); \
    if (v != 0) { \
        if (v != 0) sub_020807cc(); \
        sub_020c6d28(g_0218EA0C, v); \
        (p) = 0; \
    } \
} while (0)

void func_ov07_02289490(Task *o)
{
    if (o->w5c != -1) {
        sub_0204d444(o->w5c);
    }
    if (o->w60 != -1) {
        sub_0204d430(o->w60);
    }
    o->w5c = -1;
    o->w60 = -1;
    FREE(o->tree->files[0].palFile);
    FREE(o->tree->files[0].chrFile);
    FREE(o->tree->files[0].scrFile);
    FREE(o->tree->files[1].palFile);
    FREE(o->tree->files[1].chrFile);
    FREE(o->tree->files[1].scrFile);
    FREE(o->tree->files[2].palFile);
    FREE(o->tree->files[2].chrFile);
    FREE(o->tree->files[2].scrFile);
    func_ov07_022901BC();
    func_ov07_0229018C();
    reg_GX_POWCNT |= 0x8000;
}

void func_ov07_022896C4(Task *o)
{
    if (o->w60 != -1) {
        sub_0204d430(o->w60);
    }
    o->w60 = -1;
    FREE(o->tree->files[0].palFile);
    FREE(o->tree->files[0].chrFile);
    FREE(o->tree->files[0].scrFile);
    FREE(o->tree->files[2].palFile);
    FREE(o->tree->files[2].chrFile);
    FREE(o->tree->files[2].scrFile);
    func_ov07_0229018C();
}

void func_ov07_0228982C(void)
{
    sub_0204edbc(1, 2, 0xf);
    sub_0204edbc(2, 3, 0xf);
    sub_0204edbc(1, 9, 0x18);
    sub_0204edbc(6, 10, 0x19);
    sub_0204ef08(1, 4, 0xf);
    sub_0204ef08(2, 5, 0xf);
    sub_0204ef08(5, 6, 0xf);
    sub_0204ef08(3, 7, 0xf);
    sub_0204ef08(4, 8, 0xf);
}

void func_ov07_022898C4(void)
{
    sub_0204f208(2);
    sub_0204f208(1);
    sub_0204f208(6);
    sub_0204f25c(1);
    sub_0204f25c(5);
    sub_0204f25c(2);
    sub_0204f25c(3);
    sub_0204f25c(4);
}

/* clear the video memory of both screens */
void func_ov07_0228990C(void)
{
    u16 *p;

    sub_020074a4(0, (void *)0x6000000, 0x80000);
    sub_020074a4(0, (void *)0x6400000, 0x40000);
    sub_020074a4(0, (void *)0x7000000, 0x400);
    sub_020014f8();
    sub_020014e4();
    sub_020014c0();
    sub_0200149c();
    sub_020074a4(0, (void *)0x6200000, 0x20000);
    sub_020074a4(0, (void *)0x6600000, 0x20000);
    sub_020074a4(0, (void *)0x7000400, 0x400);
    sub_0200144c();
    sub_02001438();
    sub_02001410();
    sub_020013e8();
    p = (u16 *)0x4000050;
    *p = 0;
    p[0x800] = 0;
}

/* clear the video memory of the main screen */
void func_ov07_022899B0(void)
{
    sub_020074a4(0, (void *)0x6000000, 0x80000);
    sub_020074a4(0, (void *)0x6400000, 0x40000);
    sub_020074a4(0, (void *)0x7000000, 0x400);
    sub_020014f8();
    sub_020014e4();
    sub_020014c0();
    sub_0200149c();
    *(volatile u16 *)0x4000050 = 0;
}

/* put the backgrounds on the screens */
void func_ov07_02289A08(Task *o)
{
    sub_0207f5d4(o->tree, 3, 0, 0, 0, 0, 0, 0x20, 0x20, 0x20, 0x20);
    o->w60 = sub_0204d180(6, 10, 4, 1, 0x2710);
    sub_0207f710(o->tree, 3, 0, 0, 0, 0, 0, 0x20, 0x20, 0x20, 0x20);
    o->w5c = sub_0204d1b0(6, 10, 4, 1, 0x2710);
    sub_0207f84c(&o->tree->files[2], 0, 5, 0, 0, 0, 0, 0x20, 0x20, 0x20, 0x20, 0x380);
    sub_0204b62c(0, 0, 0);
    sub_0204b62c(1, 0, 0);
    sub_0204b62c(2, 0, 0);
    sub_0204b62c(3, 0, 0);
    sub_0204b64c(0, 0, 0);
    sub_0204b64c(1, 0, 0);
    sub_0204b64c(2, 0, 0);
    sub_0204b64c(3, 0, 0);
}

/* main state machine */
void func_ov07_02289B88(void)
{
    Task *o;
    WindowMove move;
    WindowClose close;
    s32 i;
    s32 a;
    s32 b;
    s32 c;
    Window *w;
    Sprite *q;

    o = sub_0208245c();
    switch (o->state) {
    case 0:
        func_ov07_02289A08(o);
        o->win56 = func_ov07_022901EC(0, 1, 0, 0);
        o->win54 = func_ov07_022901EC(2, 1, 1, 8);
        o->win55 = func_ov07_022901EC(2, 1, 0x10, 8);
        o->tree->w134 = sub_0207aaa8(0x1e5, 0, 0, 0xf, 0);
        o->tree->cursor = sub_0207a944(0x22d, 0, 0, 0xd, 0);
        sub_0207c21c(o->tree->cursor, 0x10);
        sub_0207d260(o->tree->cursor, 1);
        o->tree->w12c = sub_0207a944(0x16d, 0x10, 0xa8, 0xf, 0);
        sub_0207c034(o->tree->w12c, 1, -1);
        o->tree->w130 = sub_0207a944(0x171, 0x14, 0x88, 0xf, 0);
        sub_0207d260(o->tree->w130, 1);
        o->tree->w138 = sub_0207a944(0x17e, 0xa4, 0xb0, 0xe, 0);
        for (i = 0; i < 5; i++) {
            o->tree->light[i] = sub_0207a944(D_022A43E4[i], 0, 0, 0xc, 0);
            sub_0207c21c(o->tree->light[i], 0x10);
            sub_0207d260(o->tree->light[i], 3);
        }
        func_ov07_0228BEA8(o);
        func_ov07_0228BEDC(o);
        func_ov07_0228C0BC(o);
        func_ov07_0228C124(o);
        func_ov07_0228C214(o);
        func_ov07_0228C2DC(o);
        func_ov07_0228C3C8(o, 0);
        func_ov07_0228C560(o);
        func_ov07_0228D514(o);
        func_ov07_0228DF88(o);
        func_ov07_0228CDF4(o);
        sub_0204cca4(0, 0x100, 0, 0, 4);
        sub_0204cca4(0x900, 0x100, 0, 0, 4);
        sub_0204cd00(0, 0x100, 0, 0, 4);
        sub_0204cd00(0x900, 0x100, 0, 0, 4);
        o->state++;
        break;
    case 1:
        if (sub_0204cf78(-1) == 1) {
            break;
        }
        func_ov07_0228B208(o);
        func_ov07_0228EBEC();
        sub_02067588(&o->state, 0x2332, 2, 0, 0);
        o->state = 0xa;
        break;
    case 2:
    case 0xa:
    case 0x64:
        break;
    case 0x3f2:
        func_ov07_0228BF30(o);
        func_ov07_0228B350(o);
        func_ov07_0228C560(o);
        o->state++;
        break;
    case 0x3f3:
        func_ov07_0228B208(o);
        o->state = 0xa;
        break;
    case 0x7da:
        sub_0204bfa4(1);
        func_ov07_0228EBEC();
        func_ov07_0228B378(o);
        o->win57 = func_ov07_022901EC(1, 0, -7, 3);
        func_ov07_0228B5A0(o);
        o->state++;
        break;
    case 0x7db:
        move.window = o->win57; move.x = 1; move.y = 3; move.speed = 1;
        sub_02067cc0(&move);
        o->state++;
        break;
    case 0x7dc:
        if (sub_02067db4(o->win57) == 0) {
            break;
        }
        o->state++;
        break;
    case 0x7dd:
        func_ov07_0228B7B4(o);
        sub_02067588(&o->state, 0x238c, 2, 0, 0);
        o->state = 0x64;
        break;
    case 0x2332:
        sub_0204bfa4(3);
        sub_0204cd5c(0, 0x100, 0, 0, 4);
        sub_0204cd5c(0x900, 0x100, 0, 0, 4);
        sub_0204cd5c(0xa00, 0x7fd, 0, 0, 4);
        sub_0204cdb4(0, 0x100, 0, 0, 4);
        sub_0204cdb4(0x900, 0x100, 0, 0, 4);
        sub_0204cdb4(0xa00, 0x7fd, 0, 0, 4);
        o->state++;
        break;
    case 0x2333:
        if (sub_0204cf78(-1) == 1) {
            break;
        }
        o->state++;
        break;
    case 0x2334:
        func_ov07_0228B350(o);
        sub_020677e0();
        o->state++;
        break;
    case 0x2335:
        func_ov07_02289130(o);
        sub_020823d8(sub_0208245c());
        g_022A4784.task = NULL;
        return;
    case 0x44c:
        sub_020677e0();
        func_ov07_0228B718(o);
        func_ov07_0228B9CC(o);
        close.window = o->win57; close.speed = 2;
        sub_02067fa8(&close);
        o->state++;
        break;
    case 0x44d:
        if (sub_02068024(o->win57) == 0) {
            break;
        }
        o->state++;
        break;
    case 0x44e:
        if (o->win57 != 0xff) {
            sub_0204f99c(o->win57);
            o->win57 = 0xff;
        }
        o->state++;
        break;
    case 0x44f:
        switch (o->menuChoice->row) {
        case 0:
            o->state = 0x78;
            break;
        case 1:
            o->state = 0x96;
            break;
        case 2:
            o->state = 0xc8;
            break;
        case 3:
            o->state = 0x238c;
            break;
        }
        break;
    case 0x238c:
        sub_0204bfa4(3);
        sub_020677e0();
        func_ov07_0228B718(o);
        func_ov07_0228B9CC(o);
        close.window = o->win57; close.speed = 2;
        sub_02067fa8(&close);
        o->state++;
        break;
    case 0x238d:
        if (sub_02068024(o->win57) == 0) {
            break;
        }
        o->state++;
        break;
    case 0x238e:
        if (o->win57 != 0xff) {
            sub_0204f99c(o->win57);
            o->win57 = 0xff;
        }
        o->state++;
        break;
    case 0x238f:
        func_ov07_0228B388(o);
        sub_02067588(&o->state, 0x2332, 2, 0, 0);
        o->state = 0xa;
        break;

    /* row 0: the status screen */
    case 0x78:
        sub_0204cd5c(0, 0x100, 0, 0, 4);
        sub_0204cd5c(0x900, 0x100, 0, 0, 4);
        sub_0204cd5c(0xa00, 0x7fd, 0, 0, 4);
        sub_0204cdb4(0, 0x100, 0, 0, 4);
        sub_0204cdb4(0x900, 0x100, 0, 0, 4);
        sub_0204cdb4(0xa00, 0x7fd, 0, 0, 4);
        o->state++;
        break;
    case 0x79:
        if (sub_0204cf78(-1) == 1) {
            break;
        }
        func_ov07_02289130(o);
        o->state++;
        return;
    case 0x7a:
        func_ov07_0229AE90(o->species);
        o->state++;
        return;
    case 0x7b:
        if (func_ov07_0229B0A8() != 0) {
            o->state++;
        }
        return;
    case 0x7c:
        func_ov07_02288E2C();
        return;

    /* row 1: change forwards */
    case 0x96: {
        ScreenCopy copy;

        move.window = o->win54; move.x = 1; move.y = 3; move.speed = 1;
        sub_02067cc0(&move);
        move.window = o->win55; move.x = 0x10; move.y = 3; move.speed = 1;
        sub_02067cc0(&move);
        move.window = o->win56; move.x = 0; move.y = -8; move.speed = 1;
        sub_02067cc0(&move);
        sub_0207c21c(o->tree->w12c, 0x10);
        sub_0207c21c(o->tree->w130, 0x10);
        sub_0207c21c(o->tree->w138, 0x10);
        copy.bg = 0;
        copy.unk2 = 0;
        copy.unk4 = 5;
        copy.x = 0;
        copy.y = 0x14;
        copy.srcX = 0;
        copy.srcY = 0x14;
        copy.width = 0x20;
        copy.height = 4;
        copy.src = NULL;
        copy.srcWidth = 0x20;
        copy.srcHeight = 4;
        sub_0204a3a4(&copy);
        o->state++;
        break;
    }
    case 0x97:
        a = sub_02067db4(o->win54);
        b = sub_02067db4(o->win55);
        c = sub_02067db4(o->win56);
        w = sub_0204fbdc(o->win56);
        q = sub_0207c338(o->tree->w134);
        q->x = w->x << 3;
        q->y = w->y << 3;
        if (a == 0 || b == 0 || c == 0) {
            break;
        }
        o->state++;
        break;
    case 0x98:
        func_ov07_0228BD04(o);
        func_ov07_0228EAEC(o);
        func_ov07_0228DCAC(o, 0);
        o->state = 0x9b;
        break;
    case 0x9b:
        func_ov07_0228BD78(o);
        break;
    case 0x47e:
        sub_0204cd5c(0, 0x100, 0, 0, 4);
        sub_0204cd5c(0x900, 0x100, 0, 0, 4);
        sub_0204cd5c(0xa00, 0x7fd, 0, 0, 4);
        o->state++;
        break;
    case 0x47f:
        if (sub_0204cf78(-1) == 1) {
            break;
        }
        func_ov07_0228B350(o);
        o->state++;
        break;
    case 0x480:
        func_ov07_022892B0(o);
        o->state++;
        return;
    case 0x481:
        sub_02077b48(o->digimon->species, o->species);
        o->state++;
        return;
    case 0x482:
        if (sub_02078638() != 0) {
            o->state = 0x866;
        }
        return;
    case 0x866:
        sub_0204cdb4(0, 0x100, 0, 0, 4);
        sub_0204cdb4(0x900, 0x100, 0, 0, 4);
        sub_0204cdb4(0xa00, 0x7fd, 0, 0, 4);
        o->state++;
        return;
    case 0x867:
        if (sub_0204cf8c(-1) == 1) {
            break;
        }
        sub_0203109c(o->digimon, o->species, &o->h30);
        sub_0205f204(o->digimon->id, 2);
        sub_0205f204(o->digimon->id, 1);
        sub_0205f204(o->digimon->id, 0);
        sub_020330b8(o->species);
        func_ov07_02289130(o);
        o->state = 0x190;
        return;
    case 0x868:
        func_ov07_02288E2C();
        return;
    case 0x23be:
        func_ov07_0228FA64(0);
        func_ov07_0228FA64(1);
        func_ov07_0228F900(0);
        func_ov07_0228F900(1);
        o->state++;
        break;
    case 0x23bf:
        move.window = o->win54; move.x = 1; move.y = 8; move.speed = 1;
        sub_02067cc0(&move);
        move.window = o->win55; move.x = 0x10; move.y = 8; move.speed = 1;
        sub_02067cc0(&move);
        move.window = o->win56; move.x = 0; move.y = 0; move.speed = 1;
        sub_02067cc0(&move);
        sub_0207c284(o->tree->w12c, 0x10);
        sub_0207c284(o->tree->w130, 0x10);
        sub_0207c284(o->tree->w138, 0x10);
        sub_0207f84c(&o->tree->files[2], 0, 5, 0, 0, 0, 0, 0x20, 0x20, 0x20, 0x20, 0x380);
        o->state++;
        break;
    case 0x23c0:
        a = sub_02067db4(o->win54);
        b = sub_02067db4(o->win55);
        c = sub_02067db4(o->win56);
        w = sub_0204fbdc(o->win56);
        q = sub_0207c338(o->tree->w134);
        q->x = w->x << 3;
        q->y = w->y << 3;
        if (a == 0 || b == 0 || c == 0) {
            break;
        }
        o->state++;
        break;
    case 0x23c1:
        func_ov07_0228DF88(o);
        o->state = 0x7da;
        break;

    /* row 2: change backwards */
    case 0xc8: {
        ScreenCopy copy;

        move.window = o->win54; move.x = 1; move.y = 3; move.speed = 1;
        sub_02067cc0(&move);
        move.window = o->win55; move.x = 0x10; move.y = 3; move.speed = 1;
        sub_02067cc0(&move);
        move.window = o->win56; move.x = 0; move.y = -8; move.speed = 1;
        sub_02067cc0(&move);
        sub_0207c21c(o->tree->w12c, 0x10);
        sub_0207c21c(o->tree->w130, 0x10);
        sub_0207c21c(o->tree->w138, 0x10);
        copy.bg = 0;
        copy.unk2 = 0;
        copy.unk4 = 5;
        copy.x = 0;
        copy.y = 0x14;
        copy.srcX = 0;
        copy.srcY = 0x14;
        copy.width = 0x20;
        copy.height = 4;
        copy.src = NULL;
        copy.srcWidth = 0x20;
        copy.srcHeight = 4;
        sub_0204a3a4(&copy);
        o->state++;
        break;
    }
    case 0xc9:
        a = sub_02067db4(o->win54);
        b = sub_02067db4(o->win55);
        c = sub_02067db4(o->win56);
        w = sub_0204fbdc(o->win56);
        q = sub_0207c338(o->tree->w134);
        q->x = w->x << 3;
        q->y = w->y << 3;
        if (a == 0 || b == 0 || c == 0) {
            break;
        }
        o->state++;
        break;
    case 0xca:
        func_ov07_0228BDC0(o);
        func_ov07_0228EAEC(o);
        func_ov07_0228DCAC(o, 1);
        o->state = 0xcd;
        break;
    case 0xcd:
        func_ov07_0228BE34(o);
        break;
    case 0x4b0:
        sub_0204cd5c(0, 0x100, 0, 0, 4);
        sub_0204cd5c(0x900, 0x100, 0, 0, 4);
        sub_0204cd5c(0xa00, 0x7fd, 0, 0, 4);
        o->state++;
        break;
    case 0x4b1:
        if (sub_0204cf78(-1) == 1) {
            break;
        }
        func_ov07_0228B350(o);
        o->state++;
        break;
    case 0x4b2:
        func_ov07_022892B0(o);
        o->state++;
        return;
    case 0x4b3:
        sub_02077b54(o->digimon->species, o->species);
        o->state++;
        return;
    case 0x4b4:
        if (sub_02078638() != 0) {
            o->state = 0x898;
        }
        return;
    case 0x898:
        sub_0204cdb4(0, 0x100, 0, 0, 4);
        sub_0204cdb4(0x900, 0x100, 0, 0, 4);
        sub_0204cdb4(0xa00, 0x7fd, 0, 0, 4);
        o->state++;
        return;
    case 0x899:
        if (sub_0204cf8c(-1) == 1) {
            break;
        }
        sub_0203154c(o->digimon, o->species, &o->h30);
        sub_0205f204(o->digimon->id, 2);
        sub_0205f204(o->digimon->id, 1);
        sub_0205f204(o->digimon->id, 0);
        sub_020330b8(o->species);
        func_ov07_02289130(o);
        o->state = 0x190;
        return;
    case 0x89a:
        func_ov07_02288E2C();
        return;
    case 0x23f0:
        func_ov07_0228FA64(0);
        func_ov07_0228FA64(1);
        func_ov07_0228F900(0);
        func_ov07_0228F900(1);
        o->state++;
        break;
    case 0x23f1:
        move.window = o->win54; move.x = 1; move.y = 8; move.speed = 1;
        sub_02067cc0(&move);
        move.window = o->win55; move.x = 0x10; move.y = 8; move.speed = 1;
        sub_02067cc0(&move);
        move.window = o->win56; move.x = 0; move.y = 0; move.speed = 1;
        sub_02067cc0(&move);
        sub_0207c284(o->tree->w12c, 0x10);
        sub_0207c284(o->tree->w130, 0x10);
        sub_0207c284(o->tree->w138, 0x10);
        sub_0207f84c(&o->tree->files[2], 0, 5, 0, 0, 0, 0, 0x20, 0x20, 0x20, 0x20, 0x380);
        o->state++;
        break;
    case 0x23f2:
        a = sub_02067db4(o->win54);
        b = sub_02067db4(o->win55);
        c = sub_02067db4(o->win56);
        w = sub_0204fbdc(o->win56);
        q = sub_0207c338(o->tree->w134);
        q->x = w->x << 3;
        q->y = w->y << 3;
        if (a == 0 || b == 0 || c == 0) {
            break;
        }
        o->state++;
        break;
    case 0x23f3:
        func_ov07_0228DF88(o);
        o->state = 0x7da;
        break;

    case 0x12c:
        func_ov07_0229035C(o->digimon, o->h30);
        o->state++;
        return;
    case 0x12d:
        if (func_ov07_022905E0() != 0) {
            o->state++;
        }
        return;
    case 0x12e:
        o->state = 0x190;
        return;
    case 0x190:
        sub_0207fc20(o->digimon);
        o->state++;
        return;
    case 0x191:
        if (sub_0207fd5c() != 0) {
            o->state++;
        }
        return;
    case 0x192:
        func_ov07_02288E2C();
        return;
    }
    func_ov07_0228B744(o);
    func_ov07_0228CFBC(o);
    func_ov07_0228C934(o);
    func_ov07_0228F0F4();
    func_ov07_0228FABC();
    func_ov07_0228DAFC(o);
}

/* open the touch list over the tree's icons */
void func_ov07_0228B208(Task *o)
{
    s32 i;
    s32 j;
    s32 k;
    ListEntry *e;
    Sprite *s;

    if (o->treeList != -1) {
        sub_0202b404(o->treeList);
        o->treeList = -1;
    }
    o->treeList = sub_0202a7c4(0x32, o->treeChoice->row, func_ov07_0228B3F4);
    for (i = 0; i < 5; i++) {
        if (o->tree->icon[i] != 0xffff) {
            sub_0202bb44(o->tree->icon[i], 0x40, o->treeList);
        }
    }
    i = 0;
    k = 0;
    do {
        j = 0;
        do {
            if (o->tree->subIcon[k + j] != 0xffff) {
                sub_0202bb44(o->tree->subIcon[k + j], 0x40, o->treeList);
            }
            j++;
        } while (j < 3);
        i++;
        k += 3;
    } while (i < 5);
    ((List *)sub_02082478(o->treeList))->step = 0;
    e = sub_0202b8fc(o->treeChoice->row, o->treeList);
    s = sub_02062338(e->icon);
    o->species = sub_020306a8(s->species);
    o->icon = e->icon;
    o->w40 = e->icon;
    sub_02066c34(e->icon);
    sub_02062b9c(s, 0x11);
}

void func_ov07_0228B350(Task *o)
{
    if (o->treeList == -1) {
        return;
    }
    sub_0202b404(o->treeList);
    o->treeList = -1;
}

void func_ov07_0228B378(Task *o)
{
    sub_0202b7b8(o->treeList);
}

void func_ov07_0228B388(Task *o)
{
    sub_0202b7d4(o->treeList);
}

/* may the selected species be opened in the tree? */
u8 func_ov07_0228B398(Task *o)
{
    s32 n;
    EvoLine *line;

    n = sub_020307fc(sub_02030714(o->species));
    line = func_ov07_0228C0B0(o);
    if (n >= 3) {
        return line->stages == 0;
    }
    return (line->stages & (1 << (n + 1))) == 0;
}

/* the tree list's callback */
void func_ov07_0228B3F4(s32 choice, s32 b, List *list)
{
    Task *o;
    s32 id;
    ListEntry *e;
    s32 moved;
    Sprite *x;
    Sprite *y;

    o = g_022A4784.task;
    id = sub_020824b8(list);
    moved = 0;
    switch (list->step) {
    case 0:
        list->step = list->step + 1;
        return;
    case 1:
        if (o->state != 10) {
            return;
        }
        if (choice != -1 && choice != o->treeChoice->row) {
            o->treeChoice->row = choice;
            moved = 1;
        }
        if (moved == 1) {
            e = sub_0202b8fc(o->treeChoice->row, id);
            if (e != 0) {
                x = sub_02062338(e->icon);
                y = sub_02062338(o->icon);
                o->species = sub_020306a8(x->species);
                o->icon = e->icon;
                sub_02066c34(o->icon);
                sub_02062b9c(y, 7);
                sub_02066c34(e->icon);
                sub_02062b9c(x, 0x11);
                func_ov07_0228D870(o);
                func_ov07_0228CDF4(o);
            }
        }
        if ((sub_02080abc() & 1) != 0 || sub_0202b828(id) != 0 || sub_020801a8(0x38, 0xa8, 0x38, 0x10) != 0) {
            if (func_ov07_0228B398(o) != 0) {
                o->w40 = o->icon;
                o->state = 0x3f2;
                sub_0204bfa4(1);
                return;
            }
            sub_0204bfa4(3);
            return;
        }
        if ((sub_02080abc() & 0x400) == 0 && sub_0202bf7c(o->tree->w130) == 0) {
            return;
        }
        o->menuChoice->row = 0;
        o->state = 0x7da;
        return;
    }
}

/* the four rows of the menu */
void func_ov07_0228B5A0(Task *o)
{
    MenuPictures pictures = g_022A43DC;
    s32 i;

    for (i = 0; i < 4; i++) {
        o->tree->menu[i] = sub_0207a944(pictures.row[i], 0, 0, 7, 0);
        if (i == 0) {
            if (o->currentIcon != o->icon) {
                sub_0207c034(o->tree->menu[i], 0, -1);
            } else {
                sub_0207c034(o->tree->menu[i], 2, -1);
            }
        }
        if (i == 1) {
            if (func_ov07_0228D218(o) != 0 && func_ov07_0228D30C(o) != 0) {
                sub_0207c034(o->tree->menu[i], 0, -1);
            } else {
                sub_0207c034(o->tree->menu[i], 2, -1);
            }
        }
        if (i == 2) {
            if (func_ov07_0228D45C(o) != 0) {
                sub_0207c034(o->tree->menu[i], 0, -1);
            } else {
                sub_0207c034(o->tree->menu[i], 2, -1);
            }
        }
    }
}

void func_ov07_0228B718(Task *o)
{
    s32 i;

    for (i = 0; i < 4; i++) {
        sub_0207ac54(o->tree->menu[i]);
    }
}

/* the menu's rows follow their window */
void func_ov07_0228B744(Task *o)
{
    Window *w;
    Sprite *s;
    s32 i;
    s32 y;

    if (o->win57 == 0xff) {
        return;
    }
    w = sub_0204fbdc(o->win57);
    i = 0;
    y = 0;
    do {
        s = sub_0207c2f4(o->tree->menu[i]);
        if (s != 0) {
            s->x = (w->x + 2) * 8;
            s->y = y + (w->y + 1) * 8;
        }
        i++;
        y += 0x10;
    } while (i < 4);
}

/* open the touch list of the menu */
void func_ov07_0228B7B4(Task *o)
{
    s32 i;

    o->menuList = sub_0202a7c4(0x34, o->menuChoice->row, func_ov07_0228B9F4);
    for (i = 0; i < 4; i++) {
        sub_0202ba14(o->tree->menu[i], 0, o->menuList);
    }
    for (i = 0; i < 4; i++) {
        sub_0207c034(o->tree->menu[i], 0, -1);
        if (i == 0 && o->currentIcon == o->icon) {
            sub_0207c034(o->tree->menu[i], 2, -1);
        }
        if (i == 1 && (func_ov07_0228D218(o) == 0 || func_ov07_0228D30C(o) == 0)) {
            sub_0207c034(o->tree->menu[i], 2, -1);
        }
        if (i == 2 && func_ov07_0228D45C(o) == 0) {
            sub_0207c034(o->tree->menu[i], 2, -1);
        }
    }
    sub_0207c034(o->tree->menu[o->menuChoice->row], 1, -1);
    if (o->menuChoice->row == 0 && o->currentIcon == o->icon) {
        sub_0207c034(o->tree->menu[o->menuChoice->row], 3, -1);
    }
    if (o->menuChoice->row == 1 && (func_ov07_0228D218(o) == 0 || func_ov07_0228D30C(o) == 0)) {
        sub_0207c034(o->tree->menu[o->menuChoice->row], 3, -1);
    }
    if (o->menuChoice->row == 2 && func_ov07_0228D45C(o) == 0) {
        sub_0207c034(o->tree->menu[o->menuChoice->row], 3, -1);
    }
}

void func_ov07_0228B9CC(Task *o)
{
    if (o->menuList == -1) {
        return;
    }
    sub_0202b404(o->menuList);
    o->menuList = -1;
}

/* the menu list's callback */
void func_ov07_0228B9F4(s32 choice, s32 b, List *list)
{
    Task *o;
    s32 id;
    s32 f;
    s32 i;

    o = g_022A4784.task;
    id = sub_020824b8(list);
    f = 0;
    if (choice != -1) {
        Choice *p = o->menuChoice;
        if (choice != p->row) {
            f = 1;
            p->row = choice;
        }
    }
    if (f == 1) {
        for (i = 0; i < 4; i++) {
            sub_0207c034(o->tree->menu[i], 0, -1);
            if (i == 0 && o->currentIcon == o->icon) {
                sub_0207c034(o->tree->menu[i], 2, -1);
            }
            if (i == 1 && (func_ov07_0228D218(o) == 0 || func_ov07_0228D30C(o) == 0)) {
                sub_0207c034(o->tree->menu[i], 2, -1);
            }
            if (i == 2 && func_ov07_0228D45C(o) == 0) {
                sub_0207c034(o->tree->menu[i], 2, -1);
            }
        }
        sub_0207c034(o->tree->menu[o->menuChoice->row], 1, -1);
        if (o->menuChoice->row == 0 && o->currentIcon == o->icon) {
            sub_0207c034(o->tree->menu[o->menuChoice->row], 3, -1);
        }
        if (o->menuChoice->row == 1 && (func_ov07_0228D218(o) == 0 || func_ov07_0228D30C(o) == 0)) {
            sub_0207c034(o->tree->menu[o->menuChoice->row], 3, -1);
        }
        if (o->menuChoice->row == 2 && func_ov07_0228D45C(o) == 0) {
            sub_0207c034(o->tree->menu[o->menuChoice->row], 3, -1);
        }
    }
    if ((sub_02080abc() & 1) != 0 || sub_0202b828(id) != 0) {
        switch (o->menuChoice->row) {
        case 0:
            if (o->currentIcon != o->icon) {
                sub_0204bfa4(1);
                f = 0xff;
            }
            break;
        case 1:
            if (sub_0202eafc(0xe6b) == 0) {
                if (func_ov07_0228D218(o) != 0 && func_ov07_0228D30C(o) != 0) {
                    sub_0204bfa4(1);
                    f = 0xff;
                }
            } else {
                f = 0xff;
            }
            break;
        case 2:
            if (sub_0202eafc(0xe6b) == 0) {
                if (func_ov07_0228D45C(o) != 0) {
                    sub_0204bfa4(1);
                    f = 0xff;
                }
            } else {
                f = 0xff;
            }
            break;
        case 3:
            o->state = 0x238c;
            f = 0;
            sub_020677e0();
            break;
        }
        if (f == 0xff) {
            o->state = 0x44c;
        }
    }
}

/* ask before the change forwards */
void func_ov07_0228BD04(Task *o)
{
    u16 *name;

    name = sub_0203d720(o->digimon->species);
    sub_0203db84(0, name);
    name = sub_0203d720(o->species);
    sub_0203db84(1, name);
    sub_0202c1a8(0x5e, 1, 0xb, 0xc, 6, 4);
}

void func_ov07_0228BD78(Task *o)
{
    switch (sub_0202cbc4()) {
    case 0:
        sub_0202cb34();
        o->state = 0x47e;
        break;
    case 1:
        sub_0202cb34();
        o->state = 0x23be;
        break;
    }
}

/* ask before the change backwards */
void func_ov07_0228BDC0(Task *o)
{
    u16 *name;

    name = sub_0203d720(o->digimon->species);
    sub_0203db84(0, name);
    name = sub_0203d720(o->species);
    sub_0203db84(1, name);
    sub_0202c1a8(0x5f, 1, 0xb, 0xc, 6, 4);
}

void func_ov07_0228BE34(Task *o)
{
    switch (sub_0202cbc4()) {
    case 0:
        sub_0202cb34();
        o->state = 0x4b0;
        break;
    case 1:
        sub_0202cb34();
        o->state = 0x23f0;
        break;
    }
}

/* the three species a species can change into */
void func_ov07_0228BE78(s32 *dst, s32 species)
{
    s32 *src;
    s32 i;

    src = sub_02032db8(species);
    for (i = 0; i < 3; i++) {
        dst[i] = src[i + 1];
    }
}

void func_ov07_0228BEA8(Task *o)
{
    EvoLine *line;
    s32 i;

    line = func_ov07_0228C0B0(o);
    for (i = 0; i < 5; i++) {
        o->tree->form[i] = line->species[i];
    }
}

void func_ov07_0228BEDC(Task *o)
{
    s32 n;

    n = sub_020307fc(sub_02030714(o->species));
    sub_0201a154(o->tree->next, -1, 0x3c);
    n = n + 1;
    if (n >= 5) {
        return;
    }
    func_ov07_0228BE78(&o->tree->next[n * 3], o->species);
}

/* is choice j of the given stage the one already picked there? */
static inline s32 IsPicked(Tree *t, const s32 stage, s32 j)
{
    return t->form[stage] == t->next[stage * 3 + j];
}

void func_ov07_0228BF30(Task *o)
{
    s32 found;
    s32 mode;
    s32 m;
    s32 k;
    s32 row;
    s32 i;
    s32 j;
    s32 n;
    Tree *t;

    mode = func_ov07_0228CF3C(o);
    n = sub_020307fc(sub_02030714(o->species));
    m = sub_020307fc(sub_02030714(o->digimon->species));
    if (mode == 0) {
        sub_0201a154(&o->tree->next[0], -1, 0x3c);
    } else if (mode == 1) {
        for (i = n + 1; i < 5; i++) {
            for (j = 0; j < 3; j++) {
                if (o->tree->next[i * 3 + j] != 0xffff) {
                    o->tree->next[i * 3 + j] = -1;
                }
            }
        }
    }
    k = n + 1;
    if (k >= 5) return;
    row = k * 3;
    func_ov07_0228BE78(&o->tree->next[row], o->species);
    if (mode != 0) return;
    if (k > m) return;
    t = o->tree;
    found = 0;
    for (j = 0; j < 3; j++) {
        if (IsPicked(t, n + 1, j)) {
            found = 1;
            break;
        }
    }
    if (found && j == 0) {
        t->next[j + row] = -1;
        return;
    }
    if (found) {
        t->next[j + (n + 1) * 3] = t->next[(n + 1) * 3];
        o->tree->next[(n + 1) * 3] = -1;
    }
}

EvoLine *func_ov07_0228C0B0(Task *o)
{
    return &o->digimon->line;
}

void func_ov07_0228C0BC(Task *o)
{
    s32 i = 1;

    do {
        o->tree->frame[i] = sub_0207a944(0x22a, 0, 0, 10, 0);
        sub_0207c21c(o->tree->frame[i], 0x10);
        i++;
    } while (i < 5);
}

void func_ov07_0228C124(Task *o)
{
    s32 i;
    s32 n;

    i = 1;
    n = 3;
    do {
        o->tree->subFrame[n] = sub_0207a944(0x22b, 0, 0, 10, 0);
        sub_0207c21c(o->tree->subFrame[n], 0x10);
        o->tree->subFrame[n + 1] = sub_0207a944(0x22c, 0, 0, 10, 0);
        sub_0207c21c(o->tree->subFrame[n + 1], 0x10);
        o->tree->subFrame[n + 2] = sub_0207a944(0x22c, 0, 0, 10, 0);
        sub_0207c21c(o->tree->subFrame[n + 2], 0x10);
        n += 3;
        i++;
    } while (i < 5);
}

void func_ov07_0228C214(Task *o)
{
    s32 i;
    s32 k;

    k = sub_020307fc(sub_02030714(o->digimon->species));
    i = 0;
    do {
        if (k == i) {
            o->tree->mark[i] = sub_0207a944(0x226, 0, 0, 0xb, 0);
            sub_0207c21c(o->tree->mark[i], 0x10);
        } else {
            o->tree->mark[i] = sub_0207a944(0x227, 0, 0, 0xb, 0);
            sub_0207c21c(o->tree->mark[i], 0x10);
        }
        i++;
    } while (i < 5);
}

void func_ov07_0228C2DC(Task *o)
{
    s32 i;
    s32 n;

    i = 1;
    n = 3;
    do {
        o->tree->subMark[n] = sub_0207a944(0x225, 0, 0, 0xb, 0);
        sub_0207c21c(o->tree->subMark[n], 0x10);
        o->tree->subMark[n + 1] = sub_0207a944(0x225, 0, 0, 0xb, 0);
        sub_0207c21c(o->tree->subMark[n + 1], 0x10);
        o->tree->subMark[n + 2] = sub_0207a944(0x225, 0, 0, 0xb, 0);
        sub_0207c21c(o->tree->subMark[n + 2], 0x10);
        n += 3;
        i++;
    } while (i < 5);
}

/* one icon for each stage that has a form */
void func_ov07_0228C3C8(Task *o, s32 keep)
{
    StageOffsets offset = g_022A4422;
    s16 j;
    s32 k;
    s32 i;
    s32 h;

    j = 0;
    i = 0;
    k = 0;
    do {
        o->tree->iconX[i] = offset.pos[k];
        o->tree->iconY[i] = offset.pos[k + 1];
        if (o->tree->form[i] != -1) {
            h = sub_02030698(o->tree->form[i]);
            o->tree->icon[i] = sub_02060560(h, o->tree->x + o->tree->iconX[i], o->tree->y + o->tree->iconY[i], i);
            if (i > 0) {
                sub_0207c284(o->tree->frame[i], 0x10);
            }
            sub_0207c284(o->tree->mark[i], 0x10);
            if (keep == 0) {
                o->currentIcon = o->tree->icon[i];
                o->icon = o->tree->icon[i];
                o->species = o->tree->form[i];
                o->treeChoice->row = j;
                j = j + 1;
            }
        } else {
            o->tree->icon[i] = 0xffff;
        }
        i++;
        k += 2;
    } while (i < 5);
}

/* the icons of the three species the selected one can change into. The y position passed to 0x02060560 is made from the
 * x offset: an original-game bug (0x0228C934 sets the right one afterwards) */
void func_ov07_0228C560(Task *o)
{
    ChoiceOffsets offset = g_022A43EE;
    s32 i;
    Sprite *q;
    s32 k;
    s32 j;
    s32 b;
    s32 r;
    s32 h;
    s32 t;

    t = o->species;
    b = func_ov07_0228CF3C(o);
    h = sub_02030714(t);
    r = sub_020307fc(h) + 1;
    if (r >= 5) {
        return;
    }
    if (b == 0) {
        func_ov07_0228C7BC(o);
    } else if (b == 1) {
        func_ov07_0228C86C(o, h);
    }
    q = sub_02062338(o->icon);
    b = r * 3;
    i = 0;
    k = 0;
    j = b;
    do {
        if (o->tree->next[b + i] != -1) {
            h = sub_02030698(o->tree->next[b + i]);
            o->tree->subIconX[b + i] = q->x - o->tree->x + offset.pos[k];
            o->tree->subIconY[b + i] = q->y - o->tree->y + offset.pos[k + 1];
            o->tree->subIcon[b + i] = sub_02060560(h, o->tree->x + o->tree->subIconX[b + i],
                                                   o->tree->y + o->tree->subIconX[b + i], j + 5);
            o->tree->subOwner[r] = o->icon;
            if (r > 0) {
                sub_0207c284(o->tree->subFrame[b + i], 0x10);
                sub_0207c284(o->tree->subMark[b + i], 0x10);
            }
        } else {
            o->tree->subIcon[b + i] = 0xffff;
        }
        i++;
        k += 2;
        j++;
    } while (i < 3);
    if (o->tree->subIcon[b] == 0xffff && o->tree->subIcon[b + 1] == 0xffff && o->tree->subIcon[b + 2] == 0xffff) {
        o->tree->subOwner[r] = 0xffff;
    }
}

/* remove every choice icon */
void func_ov07_0228C7BC(Task *o)
{
    s32 i;
    s32 j;
    s32 k;

    i = 0;
    k = 0;
    do {
        j = 0;
        do {
            if ((&o->tree->subIcon[k])[j] != 0xffff) {
                sub_02061ca8((&o->tree->subIcon[k])[j]);
                (&o->tree->subIcon[k])[j] = 0xffff;
                sub_0207c21c((&o->tree->subFrame[k])[j], 0x10);
                sub_0207c21c((&o->tree->subMark[k])[j], 0x10);
            }
            j = j + 1;
        } while (j < 3);
        o->tree->subOwner[i] = 0xffff;
        i = i + 1;
        k = k + 3;
    } while (i < 5);
}

/* remove the choice icons of the stages after the given species */
void func_ov07_0228C86C(Task *o, s32 species)
{
    s32 i;
    s32 j;
    s32 n;

    i = (s16)(sub_020307fc(species) + 1);
    if (i >= 5) {
        return;
    }
    n = i * 3;
    do {
        j = 0;
        do {
            if (o->tree->subIcon[n + j] != 0xffff) {
                sub_02061ca8(o->tree->subIcon[n + j]);
                o->tree->subIcon[n + j] = 0xffff;
                sub_0207c21c(o->tree->subFrame[n + j], 0x10);
                sub_0207c21c(o->tree->subMark[n + j], 0x10);
            }
            j++;
        } while (j < 3);
        o->tree->subOwner[i] = 0xffff;
        i++;
        n += 3;
    } while (i < 5);
}

/* place everything for the tree's scroll position */
void func_ov07_0228C934(Task *o)
{
    LightOffsets offset = g_022A43FA;
    Split32 x;
    Split32 y;
    Sprite *icon;
    Sprite *spr;
    Sprite *target;
    s32 i;
    s32 j;

    x.w = 0;
    y.w = 0;
    for (i = 0; i < 5; i++) {
        if (o->tree->icon[i] != -1) {
            icon = sub_02062338(o->tree->icon[i]);
            if (icon != 0) {
                spr = sub_0207c2f4(o->tree->frame[i]);
                if (spr != 0) {
                    spr->x = o->tree->x + o->tree->iconX[i] - 0x38;
                    spr->y = o->tree->y + o->tree->iconY[i];
                    sub_0207d260(o->tree->frame[i], 2);
                    sub_0207d320(o->tree->frame[i], 0x43);
                }
                spr = sub_0207c2f4(o->tree->mark[i]);
                if (spr != 0) {
                    spr->x = o->tree->x + o->tree->iconX[i] - 0x10;
                    spr->y = o->tree->y + o->tree->iconY[i] - 8;
                    sub_0207d260(o->tree->mark[i], 2);
                    sub_0207d320(o->tree->mark[i], 0x43);
                }
                icon->x = o->tree->x + o->tree->iconX[i];
                icon->y = o->tree->y + o->tree->iconY[i];
                icon->h84 = 2;
                icon->h86 = 0x40;
            }
        }
        for (j = 0; j < 3; j++) {
            if (o->tree->subIcon[i * 3 + j] != -1) {
                icon = sub_02062338(o->tree->subIcon[i * 3 + j]);
                if (icon != 0) {
                    spr = sub_0207c2f4(o->tree->subFrame[i * 3 + j]);
                    if (spr != 0) {
                        spr->x = o->tree->x + o->tree->subIconX[i * 3 + j] - 0x10;
                        spr->y = o->tree->y + o->tree->subIconY[i * 3 + j] + 8;
                        sub_0207d260(o->tree->subFrame[i * 3 + j], 2);
                        sub_0207d320(o->tree->subFrame[i * 3 + j], 0x43);
                    }
                    spr = sub_0207c2f4(o->tree->subMark[i * 3 + j]);
                    if (spr != 0) {
                        spr->x = o->tree->x + o->tree->subIconX[i * 3 + j] - 0x10;
                        spr->y = o->tree->y + o->tree->subIconY[i * 3 + j] - 8;
                        sub_0207d260(o->tree->subMark[i * 3 + j], 2);
                        sub_0207d320(o->tree->subMark[i * 3 + j], 0x43);
                    }
                    icon->x = o->tree->x + o->tree->subIconX[i * 3 + j];
                    icon->y = o->tree->y + o->tree->subIconY[i * 3 + j];
                    icon->h84 = 2;
                    icon->h86 = 0x40;
                }
            }
        }
    }
    spr = sub_0207c2f4(o->tree->cursor);
    if (spr != 0) {
        target = sub_02062338(o->icon);
        if (target != 0) {
            spr->x = target->x + 0x10;
            spr->y = target->y - 0x20;
            sub_0207c284(o->tree->cursor, 0x10);
            func_ov07_0228CE40(o);
            if (o->tree->effect != -1) {
                x.h.hi = spr->x + 8;
                y.h.hi = spr->y;
                sub_0203d14c(o->tree->effect, x, y);
            }
        }
    }
    for (i = 0; i < 5; i++) {
        spr = sub_0207c2f4(o->tree->light[i]);
        if (spr != 0) {
            spr->x = o->tree->lightX + offset.pos[i * 2];
            spr->y = o->tree->lightY + offset.pos[i * 2 + 1];
            sub_0207c284(o->tree->light[i], 0x10);
        }
    }
}

/* start the name effect over the selected icon */
void func_ov07_0228CDF4(Task *o)
{
    Tree *t = o->tree;

    if (t->effectState == 0) {
        t->effectState = 10;
    }
}

void func_ov07_0228CE10(Task *o)
{
    Tree *t;

    t = o->tree;
    if (t->effect == -1) {
        return;
    }
    sub_0203d174(t->effect);
    t = o->tree;
    t->effect = -1;
}

void func_ov07_0228CE40(Task *o)
{
    u16 *name;
    Sprite *s;

    switch (o->tree->effectState) {
    case 0:
        return;
    case 10:
        func_ov07_0228CE10(o);
        o->tree->effectState++;
        return;
    case 11:
        name = sub_0203d720(o->species);
        s = sub_0207c2f4(o->tree->cursor);
        if (s == 0) {
            o->tree->effectState = 0;
            return;
        }
        o->tree->effect = sub_0203c984(name, s->x + 8, s->y, 8, s->b1d - 1, s->b1c, 1, 0);
        o->tree->effectState = 0;
        return;
    }
}

/* where the selected icon stands: 0 = a stage, 1 = a choice, -1 = nowhere */
s32 func_ov07_0228CF3C(Task *o)
{
    s32 i;
    s32 j;
    s32 key;
    s32 base;

    key = o->icon;
    if (key == 0xffff) {
        return -1;
    }
    i = 0;
    base = 0;
    do {
        if (key == o->tree->icon[i]) {
            return 0;
        }
        j = 0;
        do {
            if (key == o->tree->subIcon[base + j]) {
                return 1;
            }
            j = j + 1;
        } while (j < 3);
        i = i + 1;
        base = base + 3;
    } while (i < 5);
    return -1;
}

/* move the tree until the selected icon is in the middle */
void func_ov07_0228CFBC(Task *o)
{
    s32 a = 0;
    s32 b = 0;

    switch (o->scroll->state) {
    case 0:
        if (o->scroll->icon != o->icon) {
            o->scroll->icon = o->icon;
            o->scroll->state++;
        }
        break;
    case 1: {
        Sprite *q = sub_02062338(o->scroll->icon);
        o->scroll->toX = o->tree->x - (q->x - 0x80);
        o->scroll->toY = o->tree->y - (q->y - 0x60);
        o->scroll->speedX = (o->tree->x >= o->scroll->toX) ? -6 : 6;
        o->scroll->speedY = (o->tree->y >= o->scroll->toY) ? -4 : 4;
        o->scroll->state = 10;
        break;
    }
    case 10: {
        o->tree->x += o->scroll->speedX;
        o->tree->y += o->scroll->speedY;
        if (o->scroll->speedX < 0 && (o->tree->x <= o->scroll->toX || o->tree->x <= -0x100)) {
            if (o->tree->x <= -0x100) {
                o->tree->x = -0x100;
            } else {
                o->tree->x = o->scroll->toX;
            }
            a = 1;
        } else if (o->scroll->speedX > 0) {
            if (!(o->tree->x < o->scroll->toX && o->tree->x < 0)) {
                if (o->tree->x >= 0) {
                    o->tree->x = 0;
                } else {
                    o->tree->x = o->scroll->toX;
                }
                a = 1;
            }
        }
        if (o->scroll->speedY < 0 && o->tree->y <= o->scroll->toY) {
            o->tree->y = o->scroll->toY;
            b = 1;
        } else if (o->scroll->speedY > 0) {
            if (!(o->tree->y < o->scroll->toY && o->tree->y < 0)) {
                if (o->tree->y >= 0) {
                    o->tree->y = 0;
                } else {
                    o->tree->y = o->scroll->toY;
                }
                b = 1;
            }
        }
        if (a && b) {
            o->scroll->state = 0;
        }
        break;
    }
    }
    o->tree->lightX = o->tree->x;
    o->tree->lightY = 0;
}

/* is the selected species the next form of the current one? */
u8 func_ov07_0228D218(Task *o)
{
    s32 a;
    s32 b;
    Evolution *p;

    a = sub_020307fc(sub_02030714(o->digimon->species));
    b = sub_020307fc(sub_02030714(o->species));
    sub_0204a05c(0xc);
    if (a != b - 1) {
        return 0;
    }
    p = sub_02032db8(o->species);
    if (o->digimon->species != p->prev) {
        return 0;
    }
    return o->currentIcon == o->tree->subOwner[b];
}

/* is the selected species the form in front of the current one? */
u8 func_ov07_0228D2A0(Task *o)
{
    s32 a;
    s32 b;
    Evolution *p;

    a = sub_020307fc(sub_02030714(o->digimon->species));
    b = sub_020307fc(sub_02030714(o->species));
    sub_0204a05c(0xc);
    if (a != b + 1) {
        return 0;
    }
    p = sub_02032db8(o->digimon->species);
    return o->species == p->prev;
}

/* does the Digimon meet all three conditions of the change forwards? */
s32 func_ov07_0228D30C(Task *o)
{
    u8 v[3];
    s32 i;

    if ((sub_02030c20(o->digimon) & 0x14) != 0 || o->digimon->id == sub_02033ddc()) {
        return 0;
    }
    for (i = 0; i < 3; i++) {
        v[i] = func_ov07_0228D398(o, i);
    }
    if (v[0] != 0 && v[1] != 0 && v[2] != 0) {
        return 1;
    }
    return 0;
}

s32 func_ov07_0228D398(Task *o, s16 slot)
{
    return sub_020324dc(o->digimon, o->species, slot);
}

/* the same for the change backwards */
s32 func_ov07_0228D3B4(Task *o)
{
    u8 v[3];
    s32 i;

    if ((sub_02030c20(o->digimon) & 0x14) != 0 || o->digimon->id == sub_02033ddc()) {
        return 0;
    }
    for (i = 0; i < 3; i++) {
        v[i] = func_ov07_0228D440(o, i);
    }
    if (v[0] != 0 && v[1] != 0 && v[2] != 0) {
        return 1;
    }
    return 0;
}

s32 func_ov07_0228D440(Task *o, s16 slot)
{
    return sub_02032a5c(o->digimon, o->species, slot);
}

/* can the Digimon change backwards into the selected form? */
u8 func_ov07_0228D45C(Task *o)
{
    DigimonData *q;
    s32 a;
    s32 b;
    s32 i;

    if ((sub_02030c20(o->digimon) & 0x14) != 0 || o->digimon->id == sub_02033ddc()) {
        return 0;
    }
    q = o->digimon;
    a = sub_020307fc(sub_02030714(q->species));
    b = sub_020307fc(sub_02030714(o->species));
    if (a <= b) {
        return 0;
    }
    if (a != b + 1) {
        return 0;
    }
    for (i = 0; i < 5; i++) {
        if (o->icon == o->tree->icon[i]) {
            return func_ov07_0228D3B4(o) != 0;
        }
    }
    return 0;
}

/* set up the two windows with name and points: the Digimon now, and as the selected species */
void func_ov07_0228D514(Task *o)
{
    u8 loc[4];
    StatusSetup x;

    x.window = o->win54;
    x.x = 1;
    x.y = 3;
    x.digimon = o->digimon;
    x.hc = 0xd;
    x.he = 0xe;
    x.h10 = 5;
    x.h12 = 1;
    x.h14 = 0;
    x.h16 = 0;
    x.h18 = 1;
    func_ov07_0228ECD4(0, &x);
    x.window = o->win55;
    x.x = 1;
    x.y = 3;
    if (o->currentIcon == o->icon) {
        x.digimon = o->digimon;
    } else if (func_ov07_0228D218(o) != 0) {
        sub_0201a0e8(&o->tree->changed, o->digimon, 0x164);
        sub_0203109c(&o->tree->changed, o->species, loc);
        x.digimon = &o->tree->changed;
        *(Name *)x.digimon->name = *(Name *)sub_0203d720(o->species);
    } else if (func_ov07_0228D45C(o) != 0) {
        sub_0201a0e8(&o->tree->changed, o->digimon, 0x164);
        sub_0203154c(&o->tree->changed, o->species, loc);
        x.digimon = &o->tree->changed;
        *(Name *)x.digimon->name = *(Name *)sub_0203d720(o->species);
    } else {
        sub_02030d44(o->species, &o->tree->changed);
        o->tree->changed.unk1B = 0xff;
        o->tree->changed.unk1D = 0xff;
        x.digimon = &o->tree->changed;
    }
    x.hc = 0xd;
    x.he = 0xe;
    x.h10 = 5;
    x.h12 = 1;
    x.h14 = 0;
    x.h16 = 0x29;
    x.h18 = 1;
    func_ov07_0228ECD4(1, &x);
    o->tree->w13c = sub_0207aaa8(0x235, 0, 0, 0xc, 0);
    o->tree->w140 = sub_0207aaa8(0x236, 0, 0, 0xc, 0);
    o->tree->w144 = sub_0207aaa8(0x238, 0, 0, 0xc, 0);
    sub_0207c250(o->tree->w144, 0x10);
    o->tree->icon150 = sub_02060a74(sub_02030698(o->digimon->species), 0, 0, 0);
    o->tree->icon154 = sub_02060a74(sub_02030698(o->species), 0, 0, 1);
    o->tree->w158 = sub_0207aaa8(0x228, 0, 0, 0xa, 0);
    sub_0207c250(o->tree->w158, 0x10);
    o->tree->w15c = sub_0207aaa8(0x229, 0, 0, 0xa, 0);
    sub_0207c250(o->tree->w15c, 0x10);
}

/* the selection moved: fill the second window again */
void func_ov07_0228D870(Task *o)
{
    u8 loc[4];
    DigimonData *blk;

    if (o->currentIcon == o->icon) {
        blk = o->digimon;
    } else if (func_ov07_0228D218(o) != 0) {
        sub_0201a0e8(&o->tree->changed, o->digimon, 0x164);
        sub_0203109c(&o->tree->changed, o->species, loc);
        blk = &o->tree->changed;
        *(Name *)blk->name = *(Name *)sub_0203d720(o->species);
    } else if (func_ov07_0228D45C(o) != 0) {
        sub_0201a0e8(&o->tree->changed, o->digimon, 0x164);
        sub_0203154c(&o->tree->changed, o->species, loc);
        blk = &o->tree->changed;
        *(Name *)blk->name = *(Name *)sub_0203d720(o->species);
    } else {
        sub_02030d44(o->species, &o->tree->changed);
        o->tree->changed.unk1B = 0xff;
        o->tree->changed.unk1D = 0xff;
        blk = &o->tree->changed;
    }
    func_ov07_0228EFFC(1, blk);
    sub_0206143c(sub_02030698(o->species), 0, 0, 1, o->tree->icon154);
    func_ov07_0228DF88(o);
    if (func_ov07_0228D218(o) != 0) {
        if (func_ov07_0228D30C(o) != 0) {
            sub_0207c2bc(o->tree->w158, 0x10);
            sub_0207c250(o->tree->w15c, 0x10);
        } else {
            sub_0207c250(o->tree->w158, 0x10);
            sub_0207c2bc(o->tree->w15c, 0x10);
        }
    } else if (func_ov07_0228D2A0(o) != 0) {
        if (func_ov07_0228D3B4(o) != 0) {
            sub_0207c2bc(o->tree->w158, 0x10);
            sub_0207c250(o->tree->w15c, 0x10);
        } else {
            sub_0207c250(o->tree->w158, 0x10);
            sub_0207c2bc(o->tree->w15c, 0x10);
        }
    } else {
        sub_0207c250(o->tree->w158, 0x10);
        sub_0207c250(o->tree->w15c, 0x10);
    }
}

/* the sprites of the two windows follow them */
void func_ov07_0228DAFC(Task *o)
{
    Window *a;
    Window *b;
    Sprite *s;

    if (o->win54 == 0xff || o->win55 == 0xff) {
        return;
    }
    a = sub_0204fbdc(o->win54);
    b = sub_0204fbdc(o->win55);
    s = sub_0207c338(o->tree->w13c);
    if (s != 0) {
        s->x = (a->x + 5) << 3;
        s->y = (a->y + 1) << 3;
    }
    s = sub_02062370(o->tree->icon150);
    if (s != 0) {
        s->x = (a->x + 3) << 3;
        s->y = (a->y + 3) << 3;
        s->h84 = 1;
    }
    s = sub_0207c338(o->tree->w140);
    if (s != 0) {
        s->x = (b->x + 1) << 3;
        s->y = (b->y + 1) << 3;
    }
    s = sub_0207c338(o->tree->w144);
    if (s != 0) {
        s->x = (b->x + 1) << 3;
        s->y = (b->y + 1) << 3;
    }
    s = sub_02062370(o->tree->icon154);
    if (s != 0) {
        s->x = (b->x + 0xc) << 3;
        s->y = (b->y + 3) << 3;
        s->h84 = 1;
    }
    s = sub_0207c338(o->tree->w158);
    if (s != 0) {
        s->x = (b->x + 0xa) << 3;
        s->y = (b->y + 1) << 3;
    }
    s = sub_0207c338(o->tree->w15c);
    if (s != 0) {
        s->x = (b->x + 0xa) << 3;
        s->y = (b->y + 1) << 3;
    }
}

/* set up the two windows with the five values before and after the change */
void func_ov07_0228DCAC(Task *o, s32 back)
{
    u8 loc[4];
    ValueSetup x;

    x.window = o->win54;
    x.x = 1;
    x.y = 8;
    x.digimon = o->digimon;
    x.h16 = 0xb;
    x.color[0] = 0;
    x.color[1] = 0;
    x.color[2] = 0;
    x.color[3] = 0;
    x.color[4] = 0;
    x.h18 = 1;
    x.h1a = 0;
    x.h1c = 0x52;
    x.h1e = 9;
    func_ov07_0228F734(0, &x);
    x.window = o->win55;
    x.x = 1;
    x.y = 8;
    if (o->currentIcon == o->icon) {
        x.digimon = o->digimon;
    } else {
        sub_0201a0e8(&o->tree->changed, o->digimon, 0x164);
        if (back != 0) {
            sub_0203154c(&o->tree->changed, o->species, loc);
            *(Name *)o->tree->changed.name = *(Name *)sub_0203d720(o->species);
        } else {
            sub_0203109c(&o->tree->changed, o->species, loc);
            *(Name *)o->tree->changed.name = *(Name *)sub_0203d720(o->species);
        }
        x.digimon = &o->tree->changed;
    }
    x.h16 = 0xb;
    if (x.digimon->stat[0] > o->digimon->stat[0]) {
        x.color[0] = 1;
    } else if (x.digimon->stat[0] < o->digimon->stat[0]) {
        x.color[0] = 2;
    } else {
        x.color[0] = 0;
    }
    if (x.digimon->stat[1] > o->digimon->stat[1]) {
        x.color[1] = 1;
    } else if (x.digimon->stat[1] < o->digimon->stat[1]) {
        x.color[1] = 2;
    } else {
        x.color[1] = 0;
    }
    if (x.digimon->stat[2] > o->digimon->stat[2]) {
        x.color[2] = 1;
    } else if (x.digimon->stat[2] < o->digimon->stat[2]) {
        x.color[2] = 2;
    } else {
        x.color[2] = 0;
    }
    if (x.digimon->stat[3] > o->digimon->stat[3]) {
        x.color[3] = 1;
    } else if (x.digimon->stat[3] < o->digimon->stat[3]) {
        x.color[3] = 2;
    } else {
        x.color[3] = 0;
    }
    if (x.digimon->unk52 > o->digimon->unk52) {
        x.color[4] = 1;
    } else if (x.digimon->unk52 < o->digimon->unk52) {
        x.color[4] = 2;
    } else {
        x.color[4] = 0;
    }
    x.h18 = 1;
    x.h1a = 0;
    x.h1c = 0x70;
    x.h1e = 9;
    func_ov07_0228F734(1, &x);
    sub_0207c2bc(o->tree->w13c, 0x10);
    if (back == 0) {
        sub_0207c250(o->tree->w140, 0x10);
        sub_0207c2bc(o->tree->w144, 0x10);
    }
}

/* write the three conditions of the change. The third one takes its height from the second one's line count: an
 * original-game bug (when the second condition is empty, n1 was never set) */
void func_ov07_0228DF88(Task *o)
{
    Tree *s;
    Text *b;
    Text *b1;
    u16 *t;
    s32 lines;
    s32 n;
    s32 n1;

    sub_0204fe74(o->win55, 1, 7, 0xd, 8, 0);
    sub_0204ff40(o->win55);

    s = o->tree;
    if (s->condition[0].width != 0 && s->condition[0].height != 0) {
        sub_02051bc4(&s->condition[0]);
        sub_0201a154(&o->tree->condition[0], 0, 0x28);
    }
    s = o->tree;
    if (s->condition[1].width != 0 && s->condition[1].height != 0) {
        sub_02051bc4(&s->condition[1]);
        sub_0201a154(&o->tree->condition[1], 0, 0x28);
    }
    s = o->tree;
    if (s->condition[2].width != 0 && s->condition[2].height != 0) {
        sub_02051bc4(&s->condition[2]);
        sub_0201a154(&o->tree->condition[2], 0, 0x28);
    }

    /* index 0 */
    lines = 0;
    b = &o->tree->condition[0];
    if (func_ov07_0228D398(o, 0) || func_ov07_0228D440(o, 0)) {
        sub_020529ac();
    } else {
        sub_0205297c();
    }
    t = func_ov07_0228E438(o, 0);
    if (t != 0 && *t != 0xffff) {
        n = sub_0203db14(t);
        b->h04 = 0;
        b->h0a = 0x53;
        b->h0c = 2;
        b->width = 0xd;
        b->height = n << 1;
        b->w1c = sub_0204a05c(n * 0x340);
        b->w20 = sub_0204a05c(n * 0x34);
        b->kind = 1;
        sub_02051330(b);
        sub_02052a0c(b, t, 0, 0x270f);
        sub_020525b0(b, 1, 7, o->win55);
        lines += n;
    }
    if (func_ov07_0228D398(o, 0) || func_ov07_0228D440(o, 0)) {
        sub_020529c4();
    } else {
        sub_02052994();
    }

    /* index 1 */
    s = o->tree;
    b1 = &s->condition[1];
    if (func_ov07_0228D398(o, 1) || func_ov07_0228D440(o, 1)) {
        sub_020529ac();
    } else {
        sub_0205297c();
    }
    t = func_ov07_0228E438(o, 1);
    if (t != 0 && *t != 0xffff) {
        n1 = sub_0203db14(t);
        b1->h04 = 0;
        b1->h0a = lines * 0x1a + 0x53;
        b1->h0c = 2;
        b1->width = 0xd;
        b1->height = n1 << 1;
        b1->w1c = sub_0204a05c(n1 * 0x340);
        b1->w20 = sub_0204a05c(n1 * 0x34);
        b1->kind = 1;
        sub_02051330(b1);
        sub_02052a0c(b1, t, 0, 0x270f);
        sub_020525b0(b1, 1, lines * 2 + 7, o->win55);
        lines += n1;
    }
    if (func_ov07_0228D398(o, 1) || func_ov07_0228D440(o, 1)) {
        sub_020529c4();
    } else {
        sub_02052994();
    }

    /* index 2 */
    s = o->tree;
    b = &s->condition[2];
    if (func_ov07_0228D398(o, 2) || func_ov07_0228D440(o, 2)) {
        sub_020529ac();
    } else {
        sub_0205297c();
    }
    t = func_ov07_0228E438(o, 2);
    if (t != 0 && *t != 0xffff) {
        n = sub_0203db14(t);
        b->h04 = 0;
        b->h0a = lines * 0x1a + 0x53;
        b->h0c = 2;
        b->width = 0xd;
        b->height = n1 << 1;
        b->w1c = sub_0204a05c(n * 0x340);
        b->w20 = sub_0204a05c(n * 0x34);
        b->kind = 1;
        sub_02051330(b);
        sub_02052a0c(b, t, 0, 0x270f);
        sub_020525b0(b, 1, lines * 2 + 7, o->win55);
    }
    if (func_ov07_0228D398(o, 2) || func_ov07_0228D440(o, 2)) {
        sub_020529c4();
    } else {
        sub_02052994();
    }

    sub_0207c2bc(o->tree->w13c, 0x10);
    sub_0207c2bc(o->tree->w140, 0x10);
    sub_0207c250(o->tree->w144, 0x10);
}

/* is this the species the screen asks about? */
static inline BOOL IsTarget(const Task *o, const s32 species)
{
    return species == o->species;
}

/* the text of condition n (0 to 2) of the change into the selected species, 0 = none */
u16 *func_ov07_0228E438(Task *o, s32 n)
{
    s32 i;
    s32 species;
    s32 rank = sub_020307fc(sub_02030714(o->species));
    Evolution *evo;
    Condition *cond;
    u16 *buf;

    if (rank >= sub_020307fc(sub_02030714(o->digimon->species))) {
        species = ((Evolution *)sub_02032db8(o->species))->prev;
    } else {
        species = o->digimon->species;
        for (i = 0; i < 5; i++) {
            evo = sub_02032db8(species);
            if (IsTarget(o, evo->prev)) {
                break;
            }
            species = evo->prev;
        }
        if (i == 5) {
            species = ((Evolution *)sub_02032db8(o->species))->prev;
        }
    }

    evo = sub_02032db8(species);
    cond = 0;
    for (i = 0; i < 3; i++) {
        if (o->species == evo->next[i]) {
            cond = &evo->evolve[i][n];
            o->forward = 1;
            break;
        }
    }
    if (evo->prev == o->species) {
        cond = &evo->own[n];
        o->forward = 0;
    }
    if (cond == 0) {
        return 0;
    }

    switch (cond->type) {
    case 0:
        return sub_0203d68c(cond->type, 0, 0, 0);
    case 1:
        buf = sub_0204a05c(6);
        sub_0203d86c(cond->value, 2, buf, 0);
        return sub_0203d68c(cond->type, buf, 0, 0);
    case 2:
        buf = sub_0204a05c(14);
        sub_0203d86c(cond->value, 6, buf, 0);
        return sub_0203d68c(cond->type, buf, 0, 0);
    case 3:
        buf = sub_0204a05c(14);
        sub_0203d86c(cond->value, 6, buf, 0);
        return sub_0203d68c(cond->type, buf, 0, 0);
    case 4:
        buf = sub_0204a05c(14);
        sub_0203d86c(cond->value, 6, buf, 0);
        return sub_0203d68c(cond->type, buf, 0, 0);
    case 5:
        buf = sub_0204a05c(14);
        sub_0203d86c(cond->value, 6, buf, 0);
        return sub_0203d68c(cond->type, buf, 0, 0);
    case 6:
        buf = sub_0204a05c(14);
        sub_0203d86c(cond->value, 6, buf, 0);
        return sub_0203d68c(cond->type, buf, 0, 0);
    case 7:
        buf = sub_0204a05c(14);
        sub_0203d86c(cond->value, 6, buf, 0);
        return sub_0203d68c(cond->type, buf, 0, 0);
    case 8:
        buf = sub_0204a05c(14);
        sub_0203d86c(cond->value, 6, buf, 0);
        return sub_0203d68c(cond->type, buf, 0, 0);
    case 9:
        buf = sub_0204a05c(14);
        sub_0203d86c(cond->value, 6, buf, 0);
        return sub_0203d68c(cond->type, buf, 0, 0);
    case 10:
        buf = sub_0204a05c(14);
        sub_0203d86c(cond->value, 6, buf, 0);
        return sub_0203d68c(cond->type, buf, 0, 0);
    case 11:
        buf = sub_0204a05c(8);
        sub_0203d86c(cond->value, 3, buf, 0);
        return sub_0203d68c(cond->type, buf, 0, 0);
    case 12:
        buf = sub_0204a05c(8);
        sub_0203d86c(cond->value, 3, buf, 0);
        return sub_0203d68c(cond->type, buf, 0, 0);
    case 14:
        buf = sub_0204a05c(8);
        sub_0203d86c(cond->value, 3, buf, 0);
        return sub_0203d68c(cond->type, buf, 0, 0);
    case 15:
        buf = sub_0204a05c(8);
        sub_0203d86c(cond->value, 3, buf, 0);
        return sub_0203d68c(cond->type, buf, 0, 0);
    case 16:
    case 17:
        buf = sub_0204a05c(8);
        sub_0203d86c(cond->value, 3, buf, 0);
        return sub_0203d68c(cond->type, buf, 0, 0);
    case 18:
    case 19:
        buf = sub_0204a05c(8);
        sub_0203d86c(cond->value, 3, buf, 0);
        return sub_0203d68c(cond->type, buf, 0, 0);
    case 20:
        return sub_0203d68c(cond->type, sub_0203d528(cond->value), 0, 0);
    case 21:
        return sub_0203d68c(cond->type, sub_0203d720(cond->value), 0, 0);
    case 22:
        return sub_0203d68c(cond->type, sub_0203d720(cond->value), 0, 0);
    case 23:
        return 0;
    case 24:
        buf = sub_0204a05c(6);
        sub_0203d86c(cond->value, 2, buf, 0);
        return sub_0203d68c(cond->type, buf, 0, 0);
    case 13:
        buf = sub_0204a05c(8);
        sub_0203d86c(cond->value, 3, buf, 0);
        return sub_0203d68c(cond->type, buf, 0, 0);
    }
    return 0;
}

/* remove the three condition texts */
void func_ov07_0228EAEC(Task *o)
{
    if (o->tree->condition[0].width != 0 && o->tree->condition[0].height != 0) {
        sub_02051bc4(&o->tree->condition[0]);
        sub_0201a154(&o->tree->condition[0], 0, 0x28);
    }
    if (o->tree->condition[1].width != 0 && o->tree->condition[1].height != 0) {
        sub_02051bc4(&o->tree->condition[1]);
        sub_0201a154(&o->tree->condition[1], 0, 0x28);
    }
    if (o->tree->condition[2].width != 0 && o->tree->condition[2].height != 0) {
        sub_02051bc4(&o->tree->condition[2]);
        sub_0201a154(&o->tree->condition[2], 0, 0x28);
    }
    sub_0204fe74(o->win55, 1, 7, 0xd, 8, 0);
    sub_0204ff40(o->win55);
}

/* the help line at the bottom */
void func_ov07_0228EBEC(void)
{
    Text o;
    u16 *t;

    t = sub_0203df2c(0x10);
    sub_020529ac();
    o.h04 = 0;
    o.h0a = 0x380;
    o.h0c = 2;
    o.width = 0x14;
    o.height = 4;
    o.w1c = sub_0204a05c(o.width * o.height * 32);
    o.w20 = sub_0204a05c(o.width * o.height * 2);
    o.kind = 1;
    sub_02051330(&o);
    sub_02052a0c(&o, t, 0, 9999);
    sub_02052474(9, 2, &o);
    if (o.width != 0 && o.height != 0) {
        sub_02051bc4(&o);
        __builtin__clear(&o, sizeof(o));
    }
    sub_020529c4();
}

/* open a window with name and points */
void func_ov07_0228ECD4(s32 idx, StatusSetup *s)
{
    StatusPanel *e;
    Window *pos;
    Gauge *q;
    s32 x;
    s32 y;
    s32 z;
    s32 w;

    if (g_022A4784.task == 0) {
        return;
    }
    e = &g_022A4784.task->tree->status[idx];
    if (e->flags & 1) {
        return;
    }
    e->window = s->window;
    e->flags = 3;
    e->x = s->x;
    e->y = s->y;
    e->digimon = s->digimon;
    e->h10 = s->hc;
    e->h18 = s->he;
    e->h1a = s->h10;
    e->h1c = s->h12;
    e->h1e = s->h14;
    e->h20 = s->h16;
    e->h22 = s->h18;
    e->h24 = 0x29;
    sub_0201a154(&e->text[0], 0, 0x28);
    sub_0201a154(&e->text[1], 0, 0x28);
    sub_0201a154(&e->text[2], 0, 0x28);
    sub_0201a154(&e->text[3], 0, 0x28);
    pos = sub_0204fbdc(e->window);
    if (e->h22 & 1) {
        e->frame = sub_0207aaa8(0x1ed, (pos->x + e->x) * 8, (pos->y + (e->y + 1)) * 8, e->h10, 0);
        sub_0207d298(e->frame, e->h1c);
        sub_0207c250(e->frame, 0x10);
        e->mark = sub_02033448(0, (pos->x + e->x) * 8, (pos->y + (e->y + 6)) * 8, e->h18, 0xffff);
        sub_0207d298(e->mark, e->h1c);
        sub_0207c250(e->mark, 0x10);
    } else {
        e->frame = sub_0207a944(0x1ed, (pos->x + e->x) * 8, (pos->y + (e->y + 1)) * 8, e->h10, 0);
        sub_0207d260(e->frame, e->h1c);
        sub_0207c21c(e->frame, 0x10);
        e->mark = sub_020333c4(0, (pos->x + e->x) * 8, (pos->y + (e->y + 6)) * 8, e->h18, 0xffff);
        sub_0207d260(e->mark, e->h1c);
        sub_0207c21c(e->mark, 0x10);
    }
    e->a.b0 = 0;
    e->a.b1 = e->h1e;
    e->a.h2 = e->h20 + 0x1b;
    e->a.b4 = e->h1a;
    e->a.b5 = 0;
    e->a.b6 = 4;
    x = 0;
    if (e->digimon != 0) {
        x = e->digimon->hp;
    }
    e->a.w8 = x;
    e->a.wc = 0;
    y = 0;
    if (e->digimon != 0) {
        y = e->digimon->hpMax;
    }
    e->a.w10 = y;
    if (e->h22 & 1) {
        sub_02052f98(&e->a);
    } else {
        sub_02052ec8(&e->a);
    }
    e->b.b0 = 1;
    q = &e->b;
    q->b1 = e->h1e;
    q->h2 = e->h20 + 0x26;
    q->b4 = e->h1a;
    q->b5 = 0;
    q->b6 = 4;
    z = 0;
    if (e->digimon != 0) {
        z = e->digimon->mp;
    }
    q->w8 = z;
    q->wc = 0;
    w = 0;
    if (e->digimon != 0) {
        w = e->digimon->mpMax;
    }
    q->w10 = w;
    if (e->h22 & 1) {
        sub_02052f98(q);
    } else {
        sub_02052ec8(q);
    }
}

/* show another Digimon in such a window */
void func_ov07_0228EFFC(s16 idx, DigimonData *digimon)
{
    StatusPanel *s;
    s32 x;
    s32 y;
    s32 w;
    Gauge *q;
    s32 z;

    if (g_022A4784.task == 0) {
        return;
    }
    s = &g_022A4784.task->tree->status[idx];
    if ((s->flags & 1) == 0) {
        return;
    }
    s->flags |= 2;
    s->digimon = digimon;
    s->a.b0 = 0;
    s->a.b1 = s->h1e;
    s->a.h2 = s->h20 + 0x1b;
    s->a.b4 = s->h1a;
    s->a.b5 = 0;
    s->a.b6 = 4;
    x = 0;
    if (s->digimon != 0) {
        x = s->digimon->hp;
    }
    s->a.w8 = x;
    s->a.wc = 0;
    y = 0;
    if (s->digimon != 0) {
        y = s->digimon->hpMax;
    }
    s->a.w10 = y;
    s->b.b0 = 1;
    q = &s->b;
    q->b1 = s->h1e;
    q->h2 = s->h20 + 0x26;
    q->b4 = s->h1a;
    q->b5 = 0;
    q->b6 = 4;
    z = 0;
    if (s->digimon != 0) {
        z = s->digimon->mp;
    }
    q->w8 = z;
    q->wc = 0;
    w = 0;
    if (s->digimon != 0) {
        w = s->digimon->mpMax;
    }
    q->w10 = w;
}

/* every frame: place the sprites of these windows and draw what changed */
void func_ov07_0228F0F4(void)
{
    StatusPanel *u;
    Sprite *p;
    Window *w;
    u16 *text;
    DigimonData *digimon;
    s32 i;
    s32 off;

    if (g_022A4784.task == NULL) {
        return;
    }
    i = 0;
    off = 0;
    for (; i < 2; i++) {
        u = (StatusPanel *)((u8 *)g_022A4784.task->tree->status + off);
        if (u->flags & 1) {
            if (u->digimon == 0) {
                if (u->h22 & 1) {
                    sub_0207c250(u->frame, 0x10);
                    sub_0207c250(u->mark, 0x10);
                } else {
                    sub_0207c21c(u->frame, 0x10);
                    sub_0207c21c(u->mark, 0x10);
                }
            } else {
                if (u->h22 & 1) {
                    sub_0207c2bc(u->frame, 0x10);
                    sub_0207c2bc(u->mark, 0x10);
                } else {
                    sub_0207c284(u->frame, 0x10);
                    sub_0207c284(u->mark, 0x10);
                }
            }

            if (u->window == 0xff) {
                if (u->h22 & 1) {
                    p = sub_0207c338(u->frame);
                } else {
                    p = sub_0207c2f4(u->frame);
                }
                if (p != NULL) {
                    p->x = u->x * 8;
                    p->y = (u->y - 1) * 8;
                }
                if (u->h22 & 1) {
                    p = sub_0207c338(u->mark);
                } else {
                    p = sub_0207c2f4(u->mark);
                }
                if (p != NULL) {
                    p->x = (u->x + 9) * 8;
                    p->y = (u->y + 2) * 8;
                }
            } else {
                w = sub_0204fbdc(u->window);
                if (u->h22 & 1) {
                    p = sub_0207c338(u->frame);
                } else {
                    p = sub_0207c2f4(u->frame);
                }
                if (p != NULL) {
                    p->x = (w->x + u->x) * 8;
                    p->y = (w->y + (u->y - 1)) * 8;
                }
                if (u->h22 & 1) {
                    p = sub_0207c338(u->mark);
                } else {
                    p = sub_0207c2f4(u->mark);
                }
                if (p != NULL) {
                    p->x = (w->x + (u->x + 9)) * 8;
                    p->y = (w->y + (u->y + 2)) * 8;
                }
            }

            if (u->flags & 2) {
                u->flags &= ~2;
                sub_0204fe74(u->window, u->x, u->y, 0xd, 4, 0);
                digimon = u->digimon;
                if (digimon == NULL) {
                    sub_0204ff40(u->window);
                    return;
                }
                if (u->h22 & 1) {
                    sub_020334f8(digimon->unk1A, u->mark);
                } else {
                    sub_020334cc(digimon->unk1A, u->mark);
                }
                sub_020533b4(&u->a, u->x + 2, u->y + 2, u->window);
                sub_020533b4(&u->b, u->x + 9, u->y + 2, u->window);

                if (u->text[1].width != 0 && u->text[1].height != 0) {
                    sub_02051bc4(&u->text[1]);
                    sub_0201a154(&u->text[1], 0, 0x28);
                }
                text = sub_0204a05c(6);
                sub_0203d86c(u->digimon->level, 2, text, 0);
                u->text[1].h04 = u->h1e;
                u->text[1].h0a = u->h20 + 1;
                u->text[1].h0c = 5;
                u->text[1].width = 3;
                u->text[1].height = 1;
                u->text[1].w1c = sub_0204a05c(0x60);
                u->text[1].w20 = sub_0204a05c(6);
                u->text[1].kind = u->h22;
                sub_02051330(&u->text[1]);
                sub_02052a0c(&u->text[1], text, 0, 0x270f);
                sub_020525b0(&u->text[1], u->x + 0xc, u->y + 1, u->window);

                if (u->text[1].width != 0 && u->text[1].height != 0) {
                    sub_02051bc4(&u->text[1]);
                    sub_0201a154(&u->text[1], 0, 0x28);
                }
                digimon = u->digimon;
                u->text[1].h04 = u->h1e;
                u->text[1].h0a = u->h20 + 4;
                u->text[1].h0c = 1;
                u->text[1].width = 8;
                u->text[1].height = 2;
                u->text[1].w1c = sub_0204a05c(0x200);
                u->text[1].w20 = sub_0204a05c(0x20);
                u->text[1].kind = u->h22;
                sub_02051330(&u->text[1]);
                sub_02052a0c(&u->text[1], (u16 *)digimon->name, 0, 0x270f);
                sub_020525b0(&u->text[1], u->x, u->y, u->window);

                if (u->text[2].width != 0 && u->text[2].height != 0) {
                    sub_02051bc4(&u->text[2]);
                    sub_0201a154(&u->text[2], 0, 0x28);
                }
                text = sub_0204a05c(0xe);
                sub_0203d86c(u->digimon->hp, 4, text, 0);
                text[4] = 0xb;
                sub_0203d86c(u->digimon->hpMax, 4, text + 5, 0);
                u->text[2].h04 = u->h1e;
                u->text[2].h0a = u->h20 + 0x14;
                u->text[2].h0c = 4;
                u->text[2].width = 7;
                u->text[2].height = 1;
                u->text[2].w1c = sub_0204a05c(0xe0);
                u->text[2].w20 = sub_0204a05c(0xe);
                u->text[2].kind = u->h22;
                sub_02051330(&u->text[2]);
                sub_02052a0c(&u->text[2], text, 0, 0x270f);
                sub_020525b0(&u->text[2], u->x, u->y + 3, u->window);

                if (u->text[3].width != 0 && u->text[3].height != 0) {
                    sub_02051bc4(&u->text[3]);
                    sub_0201a154(&u->text[3], 0, 0x28);
                }
                text = sub_0204a05c(0xe);
                sub_0203d86c(u->digimon->mp, 4, text, 0);
                text[4] = 0xb;
                sub_0203d86c(u->digimon->mpMax, 4, text + 5, 0);
                u->text[3].h04 = u->h1e;
                u->text[3].h0a = u->h20 + 0x1f;
                u->text[3].h0c = 4;
                u->text[3].width = 7;
                u->text[3].height = 1;
                u->text[3].w1c = sub_0204a05c(0xe0);
                u->text[3].w20 = sub_0204a05c(0xe);
                u->text[3].kind = u->h22;
                sub_02051330(&u->text[3]);
                sub_02052a0c(&u->text[3], text, 0, 0x270f);
                sub_020525b0(&u->text[3], u->x + 7, u->y + 3, u->window);
            }
        }
        off += 0x210;
    }
}

/* open a window with five values */
void func_ov07_0228F734(s32 idx, ValueSetup *s)
{
    ValuePanel *e;
    Window *pos;

    if (g_022A4784.task == 0) {
        return;
    }
    e = &g_022A4784.task->tree->values[idx];
    if (e->flags & 1) {
        return;
    }
    e->window = s->window;
    e->flags = 3;
    e->x = s->x;
    e->y = s->y;
    e->digimon = s->digimon;
    e->color[0] = s->color[0];
    e->color[1] = s->color[1];
    e->color[2] = s->color[2];
    e->color[3] = s->color[3];
    e->color[4] = s->color[4];
    e->h1c = s->h16;
    e->h1e = s->h18;
    e->h20 = s->h1a;
    e->h22 = s->h1c;
    e->h24 = s->h1e;
    e->h26 = 0x29;
    sub_0201a154(&e->text[0], 0, 0x28);
    sub_0201a154(&e->text[1], 0, 0x28);
    sub_0201a154(&e->text[2], 0, 0x28);
    sub_0201a154(&e->text[3], 0, 0x28);
    sub_0201a154(&e->text[4], 0, 0x28);
    pos = sub_0204fbdc(e->window);
    if (e->h24 & 1) {
        e->frame = sub_0207aaa8(0x1f3, (pos->x + e->x) * 8, (pos->y + e->y) * 8, e->h1c, 0);
        sub_0207d298(e->frame, e->h1e);
        sub_0207c250(e->frame, 0x10);
    } else {
        e->frame = sub_0207a944(0x1f3, (pos->x + e->x) * 8, (pos->y + e->y) * 8, e->h1c, 0);
        sub_0207d260(e->frame, e->h1e);
        sub_0207c21c(e->frame, 0x10);
    }
}

#define CLR(k) do { \
    if (p->text[k].width != 0 && p->text[k].height != 0) { \
        sub_02051bc4(&p->text[k]); \
        sub_0201a154(&p->text[k], 0, 0x28); \
    } \
} while (0)

/* close it */
void func_ov07_0228F900(s16 idx)
{
    ValuePanel *p;

    if (g_022A4784.task == 0) return;
    p = &g_022A4784.task->tree->values[idx];
    if ((p->flags & 1) == 0) return;
    sub_0204fe74(p->window, p->x, p->y, 9, 0xa, 0);
    sub_0204ff40(p->window);
    CLR(0);
    CLR(1);
    CLR(2);
    CLR(3);
    CLR(4);
    sub_0201a154(p, 0, 0xf0);
}

void func_ov07_0228FA64(s16 idx)
{
    ValuePanel *e;

    if (g_022A4784.task == NULL) {
        return;
    }
    e = &g_022A4784.task->tree->values[idx];
    if ((e->flags & 1) == 0) {
        return;
    }
    if (e->h24 & 1) {
        sub_0207ad14(e->frame);
        return;
    }
    sub_0207ac54(e->frame);
}

/* every frame: place the sprites of these windows and draw what changed */
void func_ov07_0228FABC(void)
{
    ValuePanel *e;
    Sprite *s;
    Window *q;
    u16 *text;
    s32 i;
    s32 off;

    if (g_022A4784.task == 0) {
        return;
    }

    i = 0;
    off = 0;
    for (; i < 2; i++) {
        e = (ValuePanel *)((u8 *)g_022A4784.task->tree->values + off);
        if (e->flags & 1) {
            if (e->digimon == 0) {
                if (e->h24 & 1) {
                    sub_0207c250(e->frame, 0x10);
                } else {
                    sub_0207c21c(e->frame, 0x10);
                }
            } else {
                if (e->h24 & 1) {
                    sub_0207c2bc(e->frame, 0x10);
                } else {
                    sub_0207c284(e->frame, 0x10);
                }
            }

            if (e->window == 0xff) {
                if (e->h24 & 1) {
                    s = sub_0207c338(e->frame);
                } else {
                    s = sub_0207c2f4(e->frame);
                }
                if (s != 0) {
                    s->x = e->x << 3;
                    s->y = e->y << 3;
                }
            } else {
                q = sub_0204fbdc(e->window);
                if (e->h24 & 1) {
                    s = sub_0207c338(e->frame);
                } else {
                    s = sub_0207c2f4(e->frame);
                }
                if (s != 0) {
                    s->x = (q->x + e->x) << 3;
                    s->y = (q->y + e->y) << 3;
                }
            }

            if (e->flags & 2) {
                e->flags &= ~2;
                sub_0204fe74(e->window, e->x, e->y, 9, 10, 0);
                if (e->digimon == 0) {
                    sub_0204ff40(e->window);
                    return;
                }

                /* block 0 */
                func_ov07_022902DC(e->color[0]);
                if (e->text[0].width != 0 && e->text[0].height != 0) {
                    sub_02051bc4(&e->text[0]);
                    sub_0201a154(&e->text[0], 0, 0x28);
                }
                text = sub_0204a05c(8);
                sub_0203d86c(e->digimon->stat[0], 3, text, 0);
                e->text[0].h04 = e->h20;
                e->text[0].h0a = e->h22 + 1;
                e->text[0].h0c = 2;
                e->text[0].width = 3;
                e->text[0].height = 2;
                e->text[0].w1c = sub_0204a05c(0xc0);
                e->text[0].w20 = sub_0204a05c(0xc);
                e->text[0].kind = e->h24;
                sub_02051330(&e->text[0]);
                sub_02052a0c(&e->text[0], text, 0, 0x270f);
                sub_020525b0(&e->text[0], e->x + 5, e->y, e->window);
                func_ov07_0229031C(e->color[0]);
                func_ov07_022902DC(e->color[1]);

                /* block 1 */
                if (e->text[1].width != 0 && e->text[1].height != 0) {
                    sub_02051bc4(&e->text[1]);
                    sub_0201a154(&e->text[1], 0, 0x28);
                }
                text = sub_0204a05c(8);
                sub_0203d86c(e->digimon->stat[1], 3, text, 0);
                e->text[1].h04 = e->h20;
                e->text[1].h0a = e->h22 + 7;
                e->text[1].h0c = 2;
                e->text[1].width = 3;
                e->text[1].height = 2;
                e->text[1].w1c = sub_0204a05c(0xc0);
                e->text[1].w20 = sub_0204a05c(0xc);
                e->text[1].kind = e->h24;
                sub_02051330(&e->text[1]);
                sub_02052a0c(&e->text[1], text, 0, 0x270f);
                sub_020525b0(&e->text[1], e->x + 5, e->y + 2, e->window);
                func_ov07_0229031C(e->color[1]);
                func_ov07_022902DC(e->color[2]);

                /* block 2 */
                if (e->text[2].width != 0 && e->text[2].height != 0) {
                    sub_02051bc4(&e->text[2]);
                    sub_0201a154(&e->text[2], 0, 0x28);
                }
                text = sub_0204a05c(8);
                sub_0203d86c(e->digimon->stat[2], 3, text, 0);
                e->text[2].h04 = e->h20;
                e->text[2].h0a = e->h22 + 0xd;
                e->text[2].h0c = 2;
                e->text[2].width = 3;
                e->text[2].height = 2;
                e->text[2].w1c = sub_0204a05c(0xc0);
                e->text[2].w20 = sub_0204a05c(0xc);
                e->text[2].kind = e->h24;
                sub_02051330(&e->text[2]);
                sub_02052a0c(&e->text[2], text, 0, 0x270f);
                sub_020525b0(&e->text[2], e->x + 5, e->y + 4, e->window);
                func_ov07_0229031C(e->color[2]);
                func_ov07_022902DC(e->color[3]);

                /* block 3 */
                if (e->text[3].width != 0 && e->text[3].height != 0) {
                    sub_02051bc4(&e->text[3]);
                    sub_0201a154(&e->text[3], 0, 0x28);
                }
                text = sub_0204a05c(8);
                sub_0203d86c(e->digimon->stat[3], 3, text, 0);
                e->text[3].h04 = e->h20;
                e->text[3].h0a = e->h22 + 0x13;
                e->text[3].h0c = 2;
                e->text[3].width = 3;
                e->text[3].height = 2;
                e->text[3].w1c = sub_0204a05c(0xc0);
                e->text[3].w20 = sub_0204a05c(0xc);
                e->text[3].kind = e->h24;
                sub_02051330(&e->text[3]);
                sub_02052a0c(&e->text[3], text, 0, 0x270f);
                sub_020525b0(&e->text[3], e->x + 5, e->y + 6, e->window);
                func_ov07_0229031C(e->color[3]);
                func_ov07_022902DC(e->color[4]);

                /* block 4 */
                if (e->text[4].width != 0 && e->text[4].height != 0) {
                    sub_02051bc4(&e->text[4]);
                    sub_0201a154(&e->text[4], 0, 0x28);
                }
                text = sub_0204a05c(8);
                sub_0203d86c(e->digimon->unk52, 3, text, 0);
                e->text[4].h04 = e->h20;
                e->text[4].h0a = e->h22 + 0x19;
                e->text[4].h0c = 2;
                e->text[4].width = 3;
                e->text[4].height = 2;
                e->text[4].w1c = sub_0204a05c(0xc0);
                e->text[4].w20 = sub_0204a05c(0xc);
                e->text[4].kind = e->h24;
                sub_02051330(&e->text[4]);
                sub_02052a0c(&e->text[4], text, 0, 0x270f);
                sub_020525b0(&e->text[4], e->x + 5, e->y + 8, e->window);
                func_ov07_0229031C(e->color[4]);
            }
        }
        off += 0xf0;
    }
}

void func_ov07_022900CC(void)
{
    g_022A4784.fonts[1] = -1;
    g_022A4784.fonts[0] = -1;
}

void func_ov07_022900E4(s8 a, s8 b)
{
    char *const *h = sub_0205adf0(0x84);

    if (g_022A4784.fonts[1] != -1) {
        func_ov07_0229018C();
    }
    g_022A4784.fonts[1] = a;
    sub_0204e89c(h, a, -1, b);
}

void func_ov07_02290138(s8 a, s8 b)
{
    char *const *h = sub_0205adf0(0x84);

    if (g_022A4784.fonts[0] != -1) {
        func_ov07_022901BC();
    }
    g_022A4784.fonts[0] = a;
    sub_0204e8b8(h, a, -1, b);
}

void func_ov07_0229018C(void)
{
    if (g_022A4784.fonts[1] == -1) {
        return;
    }
    sub_0204f4a4(g_022A4784.fonts[1]);
    g_022A4784.fonts[1] = -1;
}

void func_ov07_022901BC(void)
{
    if (g_022A4784.fonts[0] == -1) {
        return;
    }
    sub_0204f4a4(g_022A4784.fonts[0]);
    g_022A4784.fonts[0] = -1;
}

/* open a window of kind idx at c, d; returns its number, 0xff = none */
s32 func_ov07_022901EC(s32 idx, u32 flag, s32 c, s32 d)
{
    WindowSetup t;
    u32 side = flag & 1;

    if (side != 0) {
        if (g_022A4784.fonts[0] == -1) {
            return 0xff;
        }
    } else {
        if (g_022A4784.fonts[1] == -1) {
            return 0xff;
        }
    }
    t.f00 = flag;
    t.f04 = c;
    t.f08 = d;
    t.f0c = side != 0 ? g_022A4784.fonts[0] : g_022A4784.fonts[1];
    t.f10 = g_022A4436[idx * 4];
    t.f14 = g_022A4436[idx * 4 + 1];
    t.f18 = g_022A4436[idx * 4 + 2];
    t.f1c = g_022A4436[idx * 4 + 3];
    t.f20 = 0;
    t.f22 = 0;
    t.f24 = 0xffff;
    t.f26 = 0xffff;
    t.f28 = 0xffff;
    t.f2c = 0;
    return sub_0204f510(&t);
}

/* set the text colour: 1 = higher, 2 = lower */
void func_ov07_022902DC(s32 mode)
{
    switch (mode) {
    case 0:
        sub_020529ac();
        return;
    case 1:
        sub_0205294c();
        return;
    case 2:
        sub_020529dc();
        return;
    default:
        sub_020529ac();
        return;
    }
}

/* and back */
void func_ov07_0229031C(s32 mode)
{
    switch (mode) {
    case 0:
        sub_020529c4();
        return;
    case 1:
        sub_02052964();
        return;
    case 2:
        sub_020529f4();
        return;
    default:
        sub_020529c4();
        return;
    }
}

/* open the skill screen */
void func_ov07_0229035C(DigimonData *digimon, u16 newSkill)
{
    SkillTask *t;
    u8 *p;
    u32 v;

    sub_0202eb88(9);
    sub_021fc63c(-1, 0x200);
    t = sub_02082320(func_ov07_02290600, 0x11d);
    g_022A4784.skillTask = t;
    t->end = func_ov07_022904D8;
    t->digimon = digimon;
    t->newSkill = newSkill;
    t->state = 0;
    p = sub_020c6d68(g_0218EA0C, 0x64, 4);
    if (p != 0) sub_020807b4();
    if (sub_0202a5f4() != 0) {
        v = sub_020807f4();
        if (v <= g_0218EA10) v = g_0218EA10;
        g_0218EA10 = v;
    }
    t->gfx = (SkillGfx *)p;
    sub_0201a154(p, 0, 0x64);
    p = sub_020c6d68(g_0218EA0C, 0xe, 4);
    if (p != 0) sub_020807b4();
    if (sub_0202a5f4() != 0) {
        v = sub_020807f4();
        if (v <= g_0218EA10) v = g_0218EA10;
        g_0218EA10 = v;
    }
    t->choice = (Choice *)p;
    p[0] = 0;
    p[1] = 0;
    p[2] = 0;
    p[3] = 0;
    p[4] = 0;
    p[5] = 0;
    p[6] = 0;
    p[7] = 0;
    p[8] = 0;
    p[9] = 0;
    p[10] = 0;
    p[11] = 0;
    p[12] = 0;
    p[13] = 0;
    t->win2c = 0xff;
    t->win2d = 0xff;
    t->win2e = 0xff;
    t->win2f = 0xff;
    t->win30 = 0xff;
    t->win31 = 0xff;
    t->b40 = 0;
    func_ov07_022912A8(t);
    func_ov07_022914EC();
}

void func_ov07_022904D8(void)
{
}

/* close everything the skill screen has open */
void func_ov07_022904DC(SkillTask *o)
{
    void *v;

    sub_020677e0();
    func_ov07_02291958(o);
    func_ov07_02291AA4(o);
    sub_021fd070(0x40);
    sub_021fd194();
    sub_0207ac0c();
    sub_0207ac30();
    if (o->win2c != 0xff) {
        sub_0204f99c(o->win2c);
        o->win2c = 0xff;
    }
    if (o->win2d != 0xff) {
        sub_0204f99c(o->win2d);
        o->win2d = 0xff;
    }
    if (o->win2f != 0xff) {
        sub_0204f99c(o->win2f);
        o->win2f = 0xff;
    }
    if (o->win30 != 0xff) {
        sub_0204f99c(o->win30);
        o->win30 = 0xff;
    }
    if (o->win31 != 0xff) {
        sub_0204f99c(o->win31);
        o->win31 = 0xff;
    }
    func_ov07_0229138C(o);
    func_ov07_02291554();
    v = o->gfx;
    if (v != 0) {
        sub_020807cc();
    }
    sub_020c6d28(g_0218EA0C, v);
    v = o->choice;
    if (v != 0) {
        sub_020807cc();
    }
    sub_020c6d28(g_0218EA0C, v);
    func_ov07_02291748();
    sub_0203d3dc();
}

u8 func_ov07_022905E0(void)
{
    return g_022A4784.skillTask == 0;
}

/* put rows 0x14 to 0x17 of the help line's background back */
static inline void SetCfg_02290600(ScreenCopy *pc)
{
    __builtin__clear(pc, sizeof(*pc));
    pc->bg = 2;
    pc->unk2 = 0;
    pc->unk4 = 0xe;
    pc->x = 0;
    pc->y = 0x14;
    pc->srcX = 0;
    pc->srcY = 0x14;
    pc->width = 0x20;
    pc->height = 4;
    pc->src = 0;
    pc->srcWidth = 0x20;
    pc->srcHeight = 4;
    sub_0204a3a4(pc);
}

/* main state machine of the skill screen */
void func_ov07_02290600(void)
{
    SkillTask *o = sub_0208245c();
    ScreenCopy cfg;

    switch (o->state) {
    case 0: {
        s32 id;
        Offset *q;
        func_ov07_0229158C(o);
        o->win2d = sub_020687d0(0, 1, -17, 7);
        o->win2f = sub_020687d0(3, 0, -17, 2);
        o->win30 = sub_020687d0(8, 0, 0x20, 4);
        o->win31 = sub_020687d0(0xe, 0, 0x20, 0xf);
        o->win2c = sub_020687d0(0xa, 1, 0, 0);
        func_ov07_022917F0(o);
        o->gfx->w34 = sub_0207aaa8(0x1e5, 0, 0, 5, 0);
        o->gfx->w30 = sub_0207a944(0x16d, 0x10, 0xa8, 0xe, 0);
        sub_0207c034(o->gfx->w30, 1, -1);
        o->gfx->w38 = sub_0207a944(0x182, 0xa4, 0xb0, 0xf, 0);
        id = sub_020306dc(o->digimon->species);
        q = sub_0208020c(id);
        sub_021fc7d0(id, q->h2 + 0xb8, q->h4 + q->h4 / 2 + 0xa8, 0, 0, 0, 0, 0, 0x40);
        sub_021fd8f4(0, 0x10, 0x40);
        sub_021fec18(0, 3, 0x40);
        sub_0204cca4(0, 0x100, 0, 0, 4);
        sub_0204cca4(0x900, 0x100, 0, 0, 4);
        sub_0204cca4(0xa00, 0x7fd, 0, 0, 4);
        sub_0204cd00(0, 0x100, 0, 0, 4);
        sub_0204cd00(0x900, 0x100, 0, 0, 4);
        sub_0204cd00(0xa00, 0x7fd, 0, 0, 4);
        o->state++;
        return;
    }
    case 1: {
        WindowMove s;
        if (sub_0204cf78(-1) == 1) return;
        s.window = o->win2d; s.x = 1; s.y = 7; s.speed = 1;
        sub_02067cc0(&s);
        s.window = o->win2f; s.x = 1; s.y = 2; s.speed = 1;
        sub_02067cc0(&s);
        s.window = o->win30; s.x = 0x10; s.y = 4; s.speed = 1;
        sub_02067cc0(&s);
        s.window = o->win31; s.x = 0x10; s.y = 0xf; s.speed = 1;
        sub_02067cc0(&s);
        o->state++;
        return;
    }
    case 2: {
        s32 a = sub_02067db4(o->win2d);
        s32 b = sub_02067db4(o->win2f);
        s32 c = sub_02067db4(o->win30);
        s32 d = sub_02067db4(o->win31);
        if (a == 0 || b == 0 || c == 0 || d == 0) return;
        o->state++;
        return;
    }
    case 3:
        func_ov07_022919FC(o);
        func_ov07_02291ADC(o);
        o->state = 10;
        return;
    case 10: {
        sub_0207c21c(o->gfx->w30, 0x10);
        sub_0207c21c(o->gfx->w38, 0x10);
        SetCfg_02290600(&cfg);
        func_ov07_02291E5C();
        o->state++;
        return;
    }
    case 11:
        func_ov07_02291F90(o, 1010, 2010);
        return;
    case 1010:
        func_ov07_02291BA4(o);
        sub_02067588(&o->state, 9100, 2, 0, 0);
        o->state = 100;
        return;
    case 2010:
        sub_0207c284(o->gfx->w30, 0x10);
        sub_0207c284(o->gfx->w38, 0x10);
        sub_0207f84c(&o->gfx->files[1], 2, 0xe, 0, 0, 0, 0, 0x20, 0x20, 0x20, 0x20, 0x380);
        o->state = 20;
        return;
    case 20: {
        sub_0207c21c(o->gfx->w30, 0x10);
        sub_0207c21c(o->gfx->w38, 0x10);
        SetCfg_02290600(&cfg);
        func_ov07_02291E90(o);
        o->state++;
        return;
    }
    case 21:
        func_ov07_02291F90(o, 1020, 2020);
        return;
    case 1020:
        o->state = 9010;
        return;
    case 2020:
        sub_0207c284(o->gfx->w30, 0x10);
        sub_0207c284(o->gfx->w38, 0x10);
        sub_0207f84c(&o->gfx->files[1], 2, 0xe, 0, 0, 0, 0, 0x20, 0x20, 0x20, 0x20, 0x380);
        o->state = 10;
        return;
    case 30: {
        sub_0207c21c(o->gfx->w30, 0x10);
        sub_0207c21c(o->gfx->w38, 0x10);
        SetCfg_02290600(&cfg);
        func_ov07_02291ED8(o);
        o->state++;
        return;
    }
    case 31:
        func_ov07_02291F90(o, 1030, 2030);
        return;
    case 1030:
        o->state = 200;
        sub_02067588(&o->state, 9100, 2, 0, 0);
        sub_0207c284(o->gfx->w30, 0x10);
        sub_0207c284(o->gfx->w38, 0x10);
        sub_0207f84c(&o->gfx->files[1], 2, 0xe, 0, 0, 0, 0, 0x20, 0x20, 0x20, 0x20, 0x380);
        return;
    case 2030:
        func_ov07_02291BA4(o);
        sub_02067588(&o->state, 9100, 2, 0, 0);
        sub_0207c284(o->gfx->w30, 0x10);
        sub_0207c284(o->gfx->w38, 0x10);
        sub_0207f84c(&o->gfx->files[1], 2, 0xe, 0, 0, 0, 0, 0x20, 0x20, 0x20, 0x20, 0x380);
        o->state = 100;
        return;
    case 40: {
        sub_0207c21c(o->gfx->w30, 0x10);
        sub_0207c21c(o->gfx->w38, 0x10);
        SetCfg_02290600(&cfg);
        func_ov07_02291F48(o);
        o->state++;
        return;
    }
    case 41:
        func_ov07_02291F90(o, 1040, 2040);
        return;
    case 1040:
        o->state = 9010;
        return;
    case 2040:
        func_ov07_02291BA4(o);
        sub_02067588(&o->state, 9100, 2, 0, 0);
        sub_0207c284(o->gfx->w30, 0x10);
        sub_0207c284(o->gfx->w38, 0x10);
        sub_0207f84c(&o->gfx->files[1], 2, 0xe, 0, 0, 0, 0, 0x20, 0x20, 0x20, 0x20, 0x380);
        o->state = 100;
        return;
    case 100:
        return;
    case 1100:
        sub_020677e0();
        o->state = 30;
        return;
    case 9100:
        func_ov07_02291ADC(o);
        sub_020677e0();
        o->state = 40;
        return;
    case 200:
        o->digimon->skill[o->choice->row] = o->newSkill;
        o->digimon->unk2C[o->choice->row] = o->digimon->species;
        sub_020677e0();
        o->state = 900;
        return;
    case 9010:
        sub_020677e0();
        o->state = 900;
        return;
    case 900:
        sub_0204cd5c(0, 0x100, 0, 0, 4);
        sub_0204cd5c(0x900, 0x100, 0, 0, 4);
        sub_0204cd5c(0xa00, 0x7fd, 0, 0, 4);
        sub_0204cdb4(0, 0x100, 0, 0, 4);
        sub_0204cdb4(0x900, 0x100, 0, 0, 4);
        sub_0204cdb4(0xa00, 0x7fd, 0, 0, 4);
        o->state++;
        return;
    case 901:
        if (sub_0204cf78(-1) == 1) return;
        func_ov07_022904DC(o);
        o->state++;
        return;
    case 902:
        sub_020823d8(sub_0208245c());
        g_022A4784.skillTask = 0;
        return;
    }
}

/* load the backgrounds and fonts of the skill screen */
void func_ov07_022912A8(SkillTask *o)
{
    char *const *q;

    q = sub_0205adf0(0x59);
    o->gfx->files[0].palFile = sub_02081f10(&o->gfx->files[0].pal, q[0]);
    o->gfx->files[0].chrFile = sub_02081e68(&o->gfx->files[0].chr, q[1]);
    o->gfx->files[0].scrFile = sub_02081fb8(&o->gfx->files[0].scr, q[2]);
    q = sub_0205adf0(0x60);
    o->gfx->files[1].palFile = sub_02081f10(&o->gfx->files[1].pal, q[0]);
    o->gfx->files[1].chrFile = sub_02081e68(&o->gfx->files[1].chr, q[1]);
    o->gfx->files[1].scrFile = sub_02081fb8(&o->gfx->files[1].scr, q[2]);
    sub_0204e82c(2, 1);
    sub_0204e848(2, 1);
    sub_020686c8(0, 2);
    sub_0206871c(1, 2);
}

void func_ov07_0229138C(SkillTask *o)
{
    sub_0204d444(o->w38);
    sub_0204d430(o->w3c);
    FREE(o->gfx->files[0].palFile);
    FREE(o->gfx->files[0].chrFile);
    FREE(o->gfx->files[0].scrFile);
    FREE(o->gfx->files[1].palFile);
    FREE(o->gfx->files[1].chrFile);
    FREE(o->gfx->files[1].scrFile);
    sub_02068770();
    sub_020687a0();
}

void func_ov07_022914EC(void)
{
    sub_0204edbc(1, 2, 0xf);
    sub_0204edbc(2, 3, 0xf);
    sub_0204ef08(1, 4, 0xf);
    sub_0204ef08(2, 5, 0xf);
    sub_0204ef08(4, 6, 0xf);
    sub_0204ef08(5, 7, 0xf);
}

void func_ov07_02291554(void)
{
    sub_0204f208(1);
    sub_0204f208(2);
    sub_0204f25c(1);
    sub_0204f25c(2);
    sub_0204f25c(4);
    sub_0204f25c(5);
}

/* put the backgrounds of the skill screen on the screens. The ROM clears both unused tables */
void func_ov07_0229158C(SkillTask *o)
{
    s32 a[6] = {0};
    s32 b[7] = {0};

    sub_0207f710(o->gfx, 0, 0, 0, 0, 0, 0, 0x20, 0x20, 0x20, 0x20);
    o->w38 = sub_0204d1b0(2, 14, 6, 1, 0x2710);
    sub_0207f5d4(o->gfx, 0, 0, 0, 0, 0, 0, 0x20, 0x20, 0x20, 0x20);
    o->w3c = sub_0204d180(2, 14, 6, 1, 0x2710);
    sub_0207f84c(&o->gfx->files[1], 2, 14, 0, 0, 0, 0, 0x20, 0x20, 0x20, 0x20, 0x380);
    sub_0204b62c(0, 0, 0);
    sub_0204b62c(1, 0, 0);
    sub_0204b62c(2, 0, 0);
    sub_0204b62c(3, 0, 0);
    sub_0204b64c(0, 0, 0);
    sub_0204b64c(1, 0, 0);
    sub_0204b64c(2, 0, 0);
    sub_0204b64c(3, 0, 0);
}

/* clear the video memory of both screens */
void func_ov07_02291748(void)
{
    sub_020074a4(0, (void *)0x6000000, 0x80000);
    sub_020074a4(0, (void *)0x6400000, 0x40000);
    sub_020074a4(0, (void *)0x7000000, 0x400);
    sub_020014f8();
    sub_020014e4();
    sub_020014c0();
    sub_0200149c();
    *(u16 *)0x4000050 = 0;
    sub_020074a4(0, (void *)0x6200000, 0x20000);
    sub_020074a4(0, (void *)0x6600000, 0x20000);
    sub_020074a4(0, (void *)0x7000400, 0x400);
    sub_0200144c();
    sub_02001438();
    sub_02001410();
    sub_020013e8();
    *(u16 *)0x4001050 = 0;
}

/* fill the windows of the skill screen */
void func_ov07_022917F0(SkillTask *o)
{
    SkillTextSetup b;
    SkillListSetup a;
    DigimonPanelSetup c;

    a.f08 = o->digimon;
    a.f00 = o->win30;
    a.f02 = 0;
    a.f04 = 0;
    a.f0c = 0;
    a.f0e = 2;
    a.f10 = 0x338;
    a.f12 = 2;
    a.f14 = 0;
    sub_0206e1fc(0, &a);
    b.f0a = o->digimon->skill[0];
    b.f0c = o->digimon->unk2C[0];
    b.f00 = o->win2f;
    b.f02 = 1;
    b.f04 = 4;
    b.f06 = 1;
    b.f08 = 1;
    b.f10 = 1;
    b.f12 = 2;
    b.f14 = 2;
    b.f16 = 0x26c;
    b.f18 = 2;
    b.f1a = 0;
    sub_0206de4c(0, &b);
    sub_02007528(&c, 0, 0x30);
    c.f0c = o->digimon;
    c.f00 = o->win2d;
    c.f04 = 5;
    c.f12 = 3;
    c.f14 = 4;
    c.f16 = 0xd;
    c.f02 = 1;
    c.f06 = 1;
    c.f08 = 1;
    c.f10 = 2;
    c.f24 = 2;
    c.f26 = 1;
    c.f2a = 1;
    c.f28 = 2;
    c.f22 = 2;
    c.f2c = 0;
    sub_02069768(0, &c);
    func_ov07_02291FD0(&o->gfx->text, o->newSkill, o->win31, 2, 1, 0x25c, 2, 0);
}

void func_ov07_02291958(SkillTask *o)
{
    sub_02069fc8(0);
    sub_02069dc8(0);
    sub_0206e4c0(0);
    sub_0206e484(0);
    sub_0206dfdc(0);
    sub_0206df24(0);
    if (o->gfx->text.width != 0 && o->gfx->text.height != 0) {
        sub_02051bc4(&o->gfx->text);
        sub_0201a154(&o->gfx->text, 0, 0x28);
    }
    sub_0204fe74(o->win31, 1, 1, 8, 2, 0);
    sub_0204ff40(o->win31);
}

/* open the touch list of the five rows */
void func_ov07_022919FC(SkillTask *o)
{
    s32 i;
    s32 k;

    o->choice->row = 0;
    o->list = sub_0202a7c4(0x30, o->choice->row, func_ov07_02291C54);
    i = 0;
    k = 0;
    do {
        sub_0202b93c(g_022A444E[k], g_022A444E[k + 1], g_022A444E[k + 2], g_022A444E[k + 3], 0, o->list);
        i = i + 1;
        k = k + 4;
    } while (i < 5);
    sub_02082478(o->list);
    sub_0204c8ac(o->choice->row + 0x37, 1, 8);
}

void func_ov07_02291AA4(SkillTask *o)
{
    sub_0204c8ac(0x37, 5, 0);
    if (o->list == -1) {
        return;
    }
    sub_0202b404(o->list);
    o->list = -1;
}

/* empty the windows while a question is shown */
void func_ov07_02291ADC(SkillTask *o)
{
    Window *p;

    p = sub_0204fbdc(o->win2f);
    sub_0204fe74(o->win2f, 0, 4, p->width, p->height - 4, 0);
    sub_0204ff40(o->win2f);
    p = sub_0204fbdc(o->win30);
    sub_0204fe74(o->win30, 0, 0, p->width, p->height, 0);
    sub_0204ff40(o->win30);
    p = sub_0204fbdc(o->win31);
    sub_0204fe74(o->win31, 0, 0, p->width, p->height, 0);
    sub_0204ff40(o->win31);
    sub_0204c8ac(0x37, 5, 0);
    sub_0202b7b8(o->list);
}

/* and fill them again */
void func_ov07_02291BA4(SkillTask *o)
{
    s16 i = o->choice->row;

    if (i < 4) {
        sub_0206dfe0(0, o->digimon->skill[i], o->digimon->unk2C[i]);
    } else {
        sub_0206dfe0(0, o->newSkill, -1);
    }
    sub_0206e500(0, o->digimon);
    func_ov07_02291FD0(&o->gfx->text, o->newSkill, o->win31, 2, 1, 0x25c, 2, 0);
    sub_0204c8ac(o->choice->row + 0x37, 1, 8);
    sub_0202b7d4(o->list);
}

/* the list's callback */
void func_ov07_02291C54(s32 choice, s32 b, List *list)
{
    s32 h;
    s32 changed;
    SkillTask *o;
    SkillTask *g;

    o = g_022A4784.skillTask;
    h = sub_020824b8(list);
    changed = 0;
    sub_0208118c();
    sub_0208119c();
    if (choice != -1) {
        g = o;
        if (g->choice->row != choice) {
            changed = 1;
            g->choice->row = choice;
        }
    }
    if (changed == 1) {
        sub_0204c8ac(0x37, 5, 0);
        sub_0204c8ac(o->choice->row + 0x37, 1, 8);
        switch (o->choice->row) {
        case 0:
            sub_0206dfe0(0, o->digimon->skill[0], o->digimon->unk2C[0]);
            break;
        case 1:
            sub_0206dfe0(0, o->digimon->skill[1], o->digimon->unk2C[1]);
            break;
        case 2:
            sub_0206dfe0(0, o->digimon->skill[2], o->digimon->unk2C[2]);
            break;
        case 3:
            sub_0206dfe0(0, o->digimon->skill[3], o->digimon->unk2C[3]);
            break;
        case 4:
            sub_0206dfe0(0, o->newSkill, -1);
            break;
        }
    }
    if ((sub_02080abc() & 1) || sub_0202b828(h) != 0) {
        switch (o->choice->row) {
        case 0:
            if (o->digimon->skill[0] == -1) {
                return;
            }
            func_ov07_02291ADC(o);
            o->state = 0x44c;
            sub_020677e0();
            break;
        case 1:
            if (o->digimon->skill[1] == -1) {
                return;
            }
            func_ov07_02291ADC(o);
            o->state = 0x44c;
            sub_020677e0();
            break;
        case 2:
            if (o->digimon->skill[2] == -1) {
                return;
            }
            func_ov07_02291ADC(o);
            o->state = 0x44c;
            sub_020677e0();
            break;
        case 3:
            if (o->digimon->skill[3] == -1) {
                return;
            }
            func_ov07_02291ADC(o);
            o->state = 0x44c;
            sub_020677e0();
            break;
        case 4:
            return;
        }
    }
}

void func_ov07_02291E5C(void)
{
    sub_0202c1a8(0x60, 1, 8, 0xb, 0xd, 4);
}

void func_ov07_02291E90(SkillTask *o)
{
    u16 *name = sub_0203d800(o->newSkill);

    sub_0203db84(0, name);
    sub_0202c1a8(0x61, 1, 8, 0xb, 0xd, 4);
}

void func_ov07_02291ED8(SkillTask *o)
{
    u16 *name;

    name = sub_0203d800(o->newSkill);
    sub_0203db84(0, name);
    name = sub_0203d800(o->digimon->skill[o->choice->row]);
    sub_0203db84(1, name);
    sub_0202c1a8(0x62, 1, 8, 0xb, 0xd, 4);
}

void func_ov07_02291F48(SkillTask *o)
{
    u16 *name = sub_0203d800(o->newSkill);

    sub_0203db84(0, name);
    sub_0202c1a8(0x63, 1, 8, 0xb, 0xd, 4);
}

/* wait for the answer to the question */
void func_ov07_02291F90(SkillTask *o, u16 yes, u16 no)
{
    s32 r;

    r = sub_0202cbc4();
    switch (r) {
    case 0:
        sub_0202cb34();
        o->state = yes;
        return;
    case 1:
        sub_0202cb34();
        o->state = no;
        return;
    default:
        return;
    }
}

/* write a skill's name into a window. The text block is handed over but not used */
void func_ov07_02291FD0(Text *text, s16 skill, u8 window, s32 x, s16 y, u16 tile, s32 a6, u16 a7)
{
    sub_0204fe74(window, x, y, 8, 2, 0);
    if (skill == 0xff) {
        sub_0204ff40(window);
        return;
    }
    sub_02051724(window, x, y, 8, 2, sub_0203d800(skill), tile + 0x10001, 2, a7 | 0x80);
}
