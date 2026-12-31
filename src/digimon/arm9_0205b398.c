/* Merged source file (7 functions added): arm9 0x0205B398-0x0205ECC8, 43 functions, with the data.
 * Written by hand from src/arm9/func_<ADDR>.c; functions and data are in ROM order.
 *   .text   0x0205B398-0x0205ECC8
 *   .rodata 0x02119158-0x021191D8   sSkillAreas_02119158, sMenuAreas_02119180, sTraitAreas_021191A8
 *   .bss    0x02170ED8-0x02170F28   sTaskId_02170ED8, sScreen_02170EDC, sBg0_02170EE0, sBg1_02170EF8, sBg2_02170F10
 * The status screen of one Digimon: overview with five round buttons, traits, skills, and the ways to two other screens.
 * Edges: every function that uses this data is here, and the functions of this range are called by nobody else except the
 * three entrances 0x0205B53C, 0x0205B9C0 and (as a task) 0x0205B9E0. The small functions in front (0x0205B2B8-0x0205B398) and
 * those behind (0x0205EC4C on) use none of it. */
#include "types.h"
#include "nitro_hwreg.h"
#include "shared/arm9_lib.h"
#include "shared/arm9_lib_b.h"
#include "shared/arm9_args.h"
#include "shared/arm9_game.h"
#include "shared/arm9_game_b.h"
#include "shared/arm9_game_c.h"
#include "shared/arm9_game_f.h"
#include "shared/globals.h"
#include "shared/overlays.h"
#include "shared/ov07.h"

#define CLOSED 0xff

typedef struct {
    u8 pad0[2];
    s8 unk2;
    u8 pad3[0x29];
    u8 skill;               /* 0x2c */
    u8 unk2d;
    u16 trait;              /* 0x2e */
    u8 pad30[0xd];
    u8 traitLevel;          /* 0x3d */
} Species;

/* a written text and the space it takes */
typedef struct {
    u8 pad0[0x12];
    s16 unk12;
    s16 unk14;
    u8 pad16[0x12];
} Text;                     /* 0x28 */

/* the task */
typedef struct {
    u8 pad0[0x10];
    void (*onEnd)(void);
    u8 pad14[4];
    u16 priority;           /* 0x18 */
    u8 pad1a[2];
    u16 state;              /* 0x1c */
    u8 pad1e[2];
    s32 cursorSprite;       /* 0x20 */
    s32 sprite24;
    s32 titleSprite;        /* 0x28 */
    u8 pad2c[4];
    s32 sprite30;
    DigimonData *digimon;       /* 0x34 */
    u8 panel38;
    u8 panel39;
    u8 panel3a;
    u8 panel3b;
    u8 panel3c;
    u8 panel3d;
    u8 panel3e;
    u8 panel3f;
    u8 panel40;
    u8 panel41;
    u8 pad42[2];
    s32 unk44;              /* what 0x0204d1b0 and 0x0204d180 give for the two screens */
    s32 unk48;
    s32 menu;              /* 0x4c: task id or -1 */
    s16 choice;             /* 0x50 */
    s16 line;               /* 0x52 */
    u32 flags;              /* 0x54 */
    Text *texts;            /* 0x58: two */
    s16 tiles5c;
    s16 tiles5e;
    s16 tiles60;
    s16 tiles62;
    s16 tiles64;
    s16 tiles66;
    u16 tiles68;
    s16 started;            /* 0x6a */
} Screen;

/* the round menu's own task */
typedef struct {
    u8 pad0[0x50];
    s16 depth[5];           /* 0x50: drawing order of the five buttons */
    u8 angle;               /* 0x5a */
    u8 radius;              /* 0x5b */
    s16 state;              /* 0x5c */
} RoundMenu;

/* DWDS struct VramCopy */
typedef struct {
    u16 flags;
    void *src;
    void *dest;
    s16 unkC;
    u16 unkE;
    u16 unk10;
    u16 unk12;
    u16 size;
} VramCopy;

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

typedef struct {
    u8 pad0[0xc];
    void *raw;
} PaletteData;

typedef struct {
    u8 pad0[0x10];
    u32 size;
    void *data;
} CharData;

typedef struct {
    u8 pad0[0xc];
    u16 data[1];
} ScreenData;

/* DWDS struct BgGraphics */
typedef struct {
    void *paletteFile;
    void *charFile;
    void *screenFile;
    PaletteData *palette;
    CharData *chars;
    ScreenData *screen;
} BgGraphics;

typedef struct {
    u8 id;
    s16 x;
    s16 y;
    s16 speed;
} PanelOpen;

typedef struct {
    u8 id;
    u8 speed;
} PanelClose;

typedef struct {
    u8 pad0[2];
    s16 x;
    u8 pad4[2];
    s16 y;
} Sprite;

typedef struct {
    u8 pad0[2];
    s16 x;
    s16 y;
} CharInfo;

/* parameters of the panels' contents */
typedef struct {
    u8 panel;
    s16 h2;
    s16 h4;
    s16 h6;
    DigimonData *digimon;       /* 0x08 */
    s16 hc;
    s16 he;
    s16 h10;
    s16 h12;
    s16 h14;
    s16 h16;
    s16 h18;
    s16 h1a;
    s16 h1c;
    s16 h1e;
    s16 h20;
    s16 h22;
    s16 h24;
    s16 h26;
    s16 h28;
    s16 h2a;
} NameParam;

typedef struct {
    u8 panel;
    s16 h2;
    s16 h4;
    s16 h6;
    s16 h8;
    s16 ha;
    DigimonData *digimon;       /* 0x0c */
    s16 h10;
    s16 h12;
    s16 h14;
    s16 h16;
    s16 h18[4];
    s16 h20;
    s16 h22;
    s16 h24;
    s16 h26;
    s16 h28;
    s16 h2a;
    u8 b2c;
} StatsParam;

typedef struct {
    u8 panel;
    s16 h2;
    s16 h4;
    DigimonData *digimon;       /* 0x08 */
    s16 hc;
    s16 he;
    s16 h10;
    s16 h12;
    s16 h14;
    s16 h16;
    s16 h18;
    s16 h1a;
    s16 h1c;
    s16 h1e;
    s16 h20;
    s16 h22;
    s16 h24;
    s16 h26;
} TraitListParam;

typedef struct {
    u8 panel;
    s16 h2;
    s16 h4;
    s16 h6;
    s16 h8;
    u16 trait;              /* 0x0a */
    s16 hc;
    s16 he;
    s16 h10;
    s16 h12;
    s16 h14;
    s16 h16;
    s16 h18;
} TraitParam;

typedef struct {
    u8 panel;
    s16 h2;
    s16 h4;
    DigimonData *digimon;       /* 0x08 */
    u16 hc;
    s16 he;
    s16 h10;
    s16 h12;
    s16 h14;
} SkillListParam;

typedef struct {
    u8 panel;
    s16 h2;
    s16 h4;
    s16 h6;
    s16 h8;
    s16 skill;              /* 0x0a */
    s32 exp;                /* 0x0c */
    s16 h10;
    s16 h12;
    s16 h14;
    s16 h16;
    s16 h18;
    s16 h1a;
} SkillParam;

/* The screen's file-scope variables, laid out as in DWDS stats_screen.c: task id, screen, three backgrounds.
 * The definition order decides their order in .bss. */
static BgGraphics sBg1_02170EF8 = { 0 };         /* 0x02170ef8 */
static BgGraphics sBg0_02170EE0 = { 0 };         /* 0x02170ee0 */
static BgGraphics sBg2_02170F10 = { 0 };         /* 0x02170f10 */
static s32 sTaskId_02170ED8 = 0;                 /* 0x02170ed8 */
static Screen *sScreen_02170EDC = 0;             /* 0x02170edc */

/* the fields the stylus can touch: x, y, width, height each */
static const s16 sSkillAreas_02119158[5 * 4] = { /* 0x02119158 */
    144, 40, 120, 16,
    144, 56, 120, 16,
    144, 72, 120, 16,
    144, 88, 120, 16,
    144, 120, 120, 16,
};

static const s16 sMenuAreas_02119180[5 * 4] = {  /* 0x02119180 */
    176, 8, 40, 40,
    208, 30, 40, 40,
    196, 64, 40, 40,
    156, 64, 40, 40,
    144, 30, 40, 40,
};

static const s16 sTraitAreas_021191A8[6 * 4] = { /* 0x021191a8 */
    16, 32, 224, 16,
    16, 48, 224, 16,
    16, 64, 224, 16,
    16, 80, 224, 16,
    -983, 96, 224, 16,                  /* so in the ROM */
    16, 112, 224, 16,
};

void func_arm9_0205B79C(void);
void func_arm9_0205B96C(void);
void func_arm9_0205B9E0(void);
void func_arm9_0205CBC0(void);
void func_arm9_0205CCC8(Screen *o);
void func_arm9_0205CEC0(Screen *o);
void func_arm9_0205D1C0(void);
void func_arm9_0205D268(void);
void func_arm9_0205D2F0(void);
void func_arm9_0205D338(void);
void func_arm9_0205D360(Screen *o);
void func_arm9_0205D410(Screen *o);
void func_arm9_0205D494(void);
void func_arm9_0205D4AC(Screen *o);
void func_arm9_0205D544(void);
void func_arm9_0205D55C(Screen *o);
void func_arm9_0205D5E8(void);
void func_arm9_0205D600(Screen *o);
void func_arm9_0205D794(void);
void func_arm9_0205D7CC(Screen *o);
void func_arm9_0205D884(void);
void func_arm9_0205D8AC(Screen *o);
void func_arm9_0205DB40(Screen *o);
void func_arm9_0205DB58(Screen *o);
u8 func_arm9_0205DBA8(Screen *o);
void func_arm9_0205DBC4(s32 choice, s32 unused, RoundMenu *menu);
void func_arm9_0205E780(Screen *o);
void func_arm9_0205E828(Screen *o);
void func_arm9_0205E860(s32 line, s32 unused, RoundMenu *menu);
void func_arm9_0205E968(Screen *o);
void func_arm9_0205EA40(Screen *o);
void func_arm9_0205EA80(s32 line, s32 unused, RoundMenu *menu);
void func_arm9_0205EBA0(s16 skill, u8 panel, s16 x, s16 y, u16 tiles, s32 unused, u16 color);

static inline void FreeFile(void *file)
{
    if (file != 0) {
        sub_020807cc();
    }
    sub_020c6d28(g_0218EA0C, file);
}

/* deletes a panel if it is there */
#define DELETE_PANEL(panel) \
    if ((panel) != CLOSED) { \
        sub_0204f99c(panel); \
        (panel) = CLOSED; \
    }

/* starts to open or close a panel; both use the local s of the case */
#define OPEN_PANEL(panel, px, py, pspeed) \
    s.id = (panel); \
    s.x = (px); \
    s.y = (py); \
    s.speed = (pspeed); \
    sub_02067cc0(&s)

#define CLOSE_PANEL(panel) \
    s.id = (panel); \
    s.speed = 2; \
    sub_02067fa8(&s)

/* takes everything of the screen down */
void func_arm9_0205B398(Screen *o)
{
    func_arm9_0205D494();
    func_arm9_0205D544();
    if (o->texts[0].unk12 != 0 && o->texts[0].unk14 != 0) {
        sub_02051bc4(&o->texts[0]);
        sub_0201a154(&o->texts[0], 0, sizeof(Text));
    }
    if (o->texts[1].unk12 != 0 && o->texts[1].unk14 != 0) {
        sub_02051bc4(&o->texts[1]);
        sub_0201a154(&o->texts[1], 0, sizeof(Text));
    }
    func_arm9_0205D2F0();
    func_arm9_0205DB58(o);
    sub_0207ac0c();
    sub_0207ac30();
    sub_021fd070(0);
    sub_021fd070(0x40);
    sub_021fd194();
    func_arm9_0205CCC8(o);
    func_arm9_0205D1C0();
    DELETE_PANEL(o->panel38);
    DELETE_PANEL(o->panel39);
    DELETE_PANEL(o->panel3a);
    DELETE_PANEL(o->panel3b);
    DELETE_PANEL(o->panel3c);
    DELETE_PANEL(o->panel3d);
    DELETE_PANEL(o->panel3e);
    DELETE_PANEL(o->panel3f);
    DELETE_PANEL(o->panel40);
    DELETE_PANEL(o->panel41);
    sub_02068770();
    sub_020687a0();
    sub_0203d3dc();
}

/* opens the screen for a Digimon */
void func_arm9_0205B53C(DigimonData *digimon)
{
    Screen *o;
    Text *texts;
    u32 used;

    sub_0202eb88(9);
    sub_021fc63c(-1, 0x100);
    o = sub_02082320(func_arm9_0205B9E0, 0x11d);
    sTaskId_02170ED8 = sub_020824b8(o);
    sScreen_02170EDC = o;
    o->onEnd = func_arm9_0205B96C;
    texts = sub_020c6d68(g_0218EA0C, 2 * sizeof(Text), 4);
    if (texts != 0) {
        sub_020807b4();
    }
    if (sub_0202a5f4() != 0) {
        used = sub_020807f4();
        if (used <= g_0218EA10) {
            used = g_0218EA10;
        }
        g_0218EA10 = used;
    }
    o->texts = texts;
    sub_0201a154(texts, 0, 2 * sizeof(Text));
    o->state = 0;
    o->flags = 0;
    o->digimon = digimon;
    o->panel38 = CLOSED;
    o->panel3a = CLOSED;
    o->panel39 = CLOSED;
    o->panel3b = CLOSED;
    o->panel3d = CLOSED;
    o->panel3c = CLOSED;
    o->panel3e = CLOSED;
    o->panel3f = CLOSED;
    o->panel40 = CLOSED;
    o->panel41 = CLOSED;
    o->menu = -1;
    o->choice = 0;
    func_arm9_0205CBC0();
    func_arm9_0205CEC0(o);
    sub_0204e82c(2, 1);
    sub_0204e848(2, 1);
    func_arm9_0205D268();
    sub_02067828();
    sub_020686c8(1, 2);
    sub_0206871c(0, 2);
    o->panel38 = sub_020687d0(10, 1, 0, 0);
    o->sprite24 = sub_0207aaa8(0x1e5, 0, 0, 0xf, 0);
    sub_0207c034(o->cursorSprite = sub_0207a944(0x16d, 0x10, 0xa8, 0xf, 0), 1, -1);
    o->titleSprite = sub_0207a944(0x181, 0xa4, 0xb0, 0xf, 0);
    o->tiles5c = sub_0204b90c(2, 0x50);
    o->tiles5e = sub_0204b8e4(2, 0x30);
    o->tiles60 = sub_0204b90c(2, sub_02069dc0(0));
    o->tiles62 = sub_0204b90c(2, sub_02069dc0(0));
    o->tiles64 = sub_0204b8e4(2, sub_02069dc0(0));
    o->tiles66 = sub_0204b8e4(2, 0xaf);
    o->tiles68 = sub_0204b8e4(2, 0x12);
}

/* builds the screen up again after one of the two other screens */
void func_arm9_0205B79C(void)
{
    Screen *o;

    sub_0202eb88(9);
    sub_021fc63c(-1, 0x100);
    o = sub_02082478(sTaskId_02170ED8);
    o->state = 0;
    o->flags = 0;
    o->panel38 = CLOSED;
    o->panel3a = CLOSED;
    o->panel39 = CLOSED;
    o->panel3b = CLOSED;
    o->panel3d = CLOSED;
    o->panel3c = CLOSED;
    o->panel3e = CLOSED;
    o->panel3f = CLOSED;
    o->panel40 = CLOSED;
    o->panel41 = CLOSED;
    o->menu = -1;
    o->choice = 0;
    func_arm9_0205CBC0();
    func_arm9_0205CEC0(o);
    sub_0204e82c(2, 1);
    sub_0204e848(2, 1);
    func_arm9_0205D268();
    sub_020686c8(1, 2);
    sub_0206871c(0, 2);
    o->panel38 = sub_020687d0(10, 1, 0, 0);
    o->sprite24 = sub_0207aaa8(0x1e5, 0, 0, 0xf, 0);
    o->cursorSprite = sub_0207a944(0x16d, 0x10, 0xa8, 0xf, 0);
    sub_0207c034(o->cursorSprite, 1, -1);
    o->titleSprite = sub_0207a944(0x181, 0xa4, 0xb0, 0xf, 0);
    o->tiles5c = sub_0204b90c(2, 0x50);
    o->tiles5e = sub_0204b8e4(2, 0x30);
    o->tiles60 = sub_0204b90c(2, sub_02069dc0(0));
    o->tiles62 = sub_0204b90c(2, sub_02069dc0(0));
    o->tiles64 = sub_0204b8e4(2, sub_02069dc0(0));
    o->tiles66 = sub_0204b8e4(2, 0xaf);
    o->tiles68 = sub_0204b8e4(2, 0x12);
}

void func_arm9_0205B96C(void)
{
    FreeFile(((Screen *)sub_0208245c())->texts);
    sTaskId_02170ED8 = -1;
    sScreen_02170EDC = 0;
    sub_02067c30();
    sub_02068770();
    sub_020687a0();
}

/* is the screen closed? */
u8 func_arm9_0205B9C0(void)
{
    return sScreen_02170EDC == 0;
}

/* the task: overview (0-10), then by choice + 10: 20 traits, 40 skills, 60 and 80 other screens; 900 leaves */
void func_arm9_0205B9E0(void)
{
    Screen *o = sub_0208245c();

    switch (o->state) {
    case 0:
        o->panel39 = sub_020687d0(2, 1, -17, 7);
        o->panel3a = sub_020687d0(0, 0, -17, 2);
        o->panel3b = sub_020687d0(0xb, 0, 0x20, 0xe);
        func_arm9_0205D338();
        func_arm9_0205D410(o);
        func_arm9_0205D4AC(o);
        func_arm9_0205D8AC(o);
        sub_0207a6a4(0x181, 0xa4, 0xb0, 0xf, 0, o->titleSprite);
        o->state++;
        break;
    case 1: {
        PanelOpen s;

        if (sub_0204cf78(-1) != 0) {
            break;
        }
        OPEN_PANEL(o->panel39, 1, 7, 1);
        OPEN_PANEL(o->panel3a, 1, 2, 1);
        OPEN_PANEL(o->panel3b, 0x11, 0xe, 1);
        o->state++;
        break;
    }
    case 2: {
        s32 a = sub_02067db4(o->panel39);
        s32 b = sub_02067db4(o->panel3a);
        s32 c = sub_02067db4(o->panel3b);

        if (a != 0 && b != 0 && c != 0) {
            o->state++;
        }
        break;
    }
    case 3:
        sub_020672a4(0xb, o->texts, 2, 0, 2, 1);
        o->state = 10;
        sub_02067588(&o->state, 9010, 2, 0, 0);
        sub_0207c034(o->cursorSprite, 1, -1);
        break;
    case 10:
        break;
    case 1010: {
        PanelClose s;

        sub_0207c034(o->cursorSprite, 2, -1);
        CLOSE_PANEL(o->panel39);
        CLOSE_PANEL(o->panel3a);
        CLOSE_PANEL(o->panel3b);
        sub_02067514(2, 0);
        func_arm9_0205D494();
        func_arm9_0205D544();
        func_arm9_0205DB40(o);
        sub_020677e0();
        o->state++;
        break;
    }
    case 1011: {
        s32 a = sub_02068024(o->panel39);
        s32 b = sub_02068024(o->panel3a);
        s32 c = sub_02068024(o->panel3b);
        s32 d = func_arm9_0205DBA8(o);

        if (a != 0 && b != 0 && c != 0 && d != 0) {
            o->state++;
        }
        break;
    }
    case 1012:
        DELETE_PANEL(o->panel39);
        DELETE_PANEL(o->panel3a);
        DELETE_PANEL(o->panel3b);
        o->state = 20;
        break;
    case 2010: {
        PanelClose s;

        CLOSE_PANEL(o->panel39);
        CLOSE_PANEL(o->panel3a);
        CLOSE_PANEL(o->panel3b);
        sub_02067514(2, 0);
        func_arm9_0205D494();
        func_arm9_0205D544();
        func_arm9_0205DB40(o);
        sub_020677e0();
        o->state++;
        break;
    }
    case 2011: {
        s32 a = sub_02068024(o->panel39);
        s32 b = sub_02068024(o->panel3a);
        s32 c = sub_02068024(o->panel3b);
        s32 d = func_arm9_0205DBA8(o);

        if (a != 0 && b != 0 && c != 0 && d != 0) {
            o->state++;
        }
        break;
    }
    case 2012:
        DELETE_PANEL(o->panel39);
        DELETE_PANEL(o->panel3a);
        DELETE_PANEL(o->panel3b);
        o->state = 40;
        break;
    case 3010: {
        PanelClose s;

        CLOSE_PANEL(o->panel39);
        CLOSE_PANEL(o->panel3a);
        CLOSE_PANEL(o->panel3b);
        sub_02067514(2, 0);
        func_arm9_0205D494();
        func_arm9_0205D544();
        func_arm9_0205DB40(o);
        sub_020677e0();
        o->state++;
        break;
    }
    case 3011: {
        s32 a = sub_02068024(o->panel39);
        s32 b = sub_02068024(o->panel3a);
        s32 c = sub_02068024(o->panel3b);
        s32 d = func_arm9_0205DBA8(o);

        if (a != 0 && b != 0 && c != 0 && d != 0) {
            o->state++;
        }
        break;
    }
    case 3012:
        DELETE_PANEL(o->panel39);
        DELETE_PANEL(o->panel3a);
        DELETE_PANEL(o->panel3b);
        o->state = 60;
        break;
    case 4010: {
        PanelClose s;

        CLOSE_PANEL(o->panel39);
        CLOSE_PANEL(o->panel3a);
        CLOSE_PANEL(o->panel3b);
        sub_02067514(2, 0);
        func_arm9_0205D494();
        func_arm9_0205D544();
        func_arm9_0205DB40(o);
        sub_020677e0();
        o->state++;
        break;
    }
    case 4011: {
        s32 a = sub_02068024(o->panel39);
        s32 b = sub_02068024(o->panel3a);
        s32 c = sub_02068024(o->panel3b);
        s32 d = func_arm9_0205DBA8(o);

        if (a != 0 && b != 0 && c != 0 && d != 0) {
            o->state++;
        }
        break;
    }
    case 4012:
        DELETE_PANEL(o->panel39);
        DELETE_PANEL(o->panel3a);
        DELETE_PANEL(o->panel3b);
        o->state = 80;
        break;

    /* traits */
    case 20:
        o->panel3f = sub_020687d0(1, 1, 0x20, 7);
        o->panel40 = sub_020687d0(4, 0, -32, 3);
        o->panel3a = sub_020687d0(0, 1, -17, 7);
        sub_020672a4(0xc, o->texts, 2, 0, 2, 1);
        func_arm9_0205D600(o);
        sub_0207a6a4(0x183, 0xa4, 0xb0, 0xf, 0, o->titleSprite);
        func_021FD8BC(0, 0x10, 0x40);
        sub_0207c034(o->cursorSprite, 2, -1);
        o->state++;
        break;
    case 21: {
        PanelOpen s;

        OPEN_PANEL(o->panel3f, 0x10, 7, 1);
        OPEN_PANEL(o->panel40, 2, 3, 2);
        OPEN_PANEL(o->panel3a, 1, 7, 1);
        o->state++;
        break;
    }
    case 22: {
        s32 a = sub_02067db4(o->panel3f);
        s32 b = sub_02067db4(o->panel40);
        s32 c = sub_02067db4(o->panel3a);

        if (a != 0 && b != 0 && c != 0) {
            o->state++;
        }
        break;
    }
    case 23:
        func_arm9_0205E780(o);
        sub_02067588(&o->state, 1030, 2, 0, 0);
        o->state = 30;
        break;
    case 30:
        break;
    case 1030: {
        PanelClose s;

        func_arm9_0205E828(o);
        CLOSE_PANEL(o->panel3f);
        CLOSE_PANEL(o->panel40);
        CLOSE_PANEL(o->panel3a);
        func_arm9_0205D794();
        sub_0204bfa4(3);
        o->state++;
        break;
    }
    case 1031: {
        s32 a = sub_02068024(o->panel3f);
        s32 b = sub_02068024(o->panel40);
        s32 c = sub_02068024(o->panel3a);

        if (a != 0 && b != 0 && c != 0) {
            o->state++;
        }
        break;
    }
    case 1032:
        DELETE_PANEL(o->panel3f);
        DELETE_PANEL(o->panel40);
        DELETE_PANEL(o->panel3a);
        sub_021fd8f4(0, 0x10, 0x40);
        o->state = 0;
        sub_0203d3dc();
        break;

    /* skills */
    case 40:
        o->panel3c = sub_020687d0(0, 1, -17, 7);
        o->panel3d = sub_020687d0(0x10, 0, -17, 2);
        o->panel3e = sub_020687d0(8, 0, 0x20, 4);
        o->panel41 = sub_020687d0(0xe, 0, 0x20, 0xf);
        sub_020672a4(0xe, o->texts, 2, 0, 2, 1);
        func_arm9_0205D7CC(o);
        func_arm9_0205D55C(o);
        sub_0207a6a4(0x182, 0xa4, 0xb0, 0xf, 0, o->titleSprite);
        o->state++;
        break;
    case 41: {
        PanelOpen s;

        OPEN_PANEL(o->panel3c, 1, 7, 1);
        OPEN_PANEL(o->panel3d, 1, 2, 1);
        OPEN_PANEL(o->panel3e, 0x10, 4, 1);
        OPEN_PANEL(o->panel41, 0x10, 0xf, 1);
        func_arm9_0205EBA0(((Species *)sub_02032ba4(o->digimon->species))->skill, o->panel41, 2, 1, o->tiles68, 2, 0);
        o->state++;
        break;
    }
    case 42: {
        s32 a = sub_02067db4(o->panel3c);
        s32 b = sub_02067db4(o->panel3d);
        s32 c = sub_02067db4(o->panel3e);
        s32 d = sub_02067db4(o->panel41);

        if (a != 0 && b != 0 && c != 0 && d != 0) {
            o->state++;
        }
        break;
    }
    case 43:
        func_arm9_0205E968(o);
        sub_02067588(&o->state, 1050, 2, 0, 0);
        o->state = 50;
        break;
    case 50:
        break;
    case 1050: {
        PanelClose s;

        CLOSE_PANEL(o->panel3c);
        CLOSE_PANEL(o->panel3d);
        CLOSE_PANEL(o->panel3e);
        CLOSE_PANEL(o->panel41);
        func_arm9_0205D5E8();
        func_arm9_0205D884();
        func_arm9_0205EA40(o);
        sub_0204bfa4(3);
        o->state++;
        break;
    }
    case 1051: {
        s32 a = sub_02068024(o->panel3c);
        s32 b = sub_02068024(o->panel3d);
        s32 c = sub_02068024(o->panel3e);
        s32 d = sub_02068024(o->panel41);

        if (a != 0 && b != 0 && c != 0 && d != 0) {
            o->state++;
        }
        break;
    }
    case 1052:
        DELETE_PANEL(o->panel3c);
        DELETE_PANEL(o->panel3d);
        DELETE_PANEL(o->panel3e);
        DELETE_PANEL(o->panel41);
        o->state = 0;
        sub_0203d3dc();
        break;

    /* another screen, then this one again */
    case 60:
        sub_0204cd5c(0, 0x100, 0, 0, 4);
        sub_0204cd5c(0x900, 0x100, 0, 0, 4);
        sub_0204cd5c(0xa00, 0x7fd, 0, 0, 4);
        sub_0204cdb4(0, 0x100, 0, 0, 4);
        sub_0204cdb4(0x900, 0x100, 0, 0, 4);
        sub_0204cdb4(0xa00, 0x7fd, 0, 0, 4);
        o->state++;
        return;
    case 61:
        if (sub_0204cf78(-1) == 1) {
            return;
        }
        func_arm9_0205B398(o);
        o->state++;
        return;
    case 62:
        sub_0204d87c(o->digimon);
        o->state++;
        return;
    case 63:
        if (sub_0204e354() == 0) {
            o->state++;
        }
        return;
    case 64:
        func_arm9_0205B79C();
        return;

    case 80:
        sub_0204cd5c(0, 0x100, 0, 0, 4);
        sub_0204cd5c(0x900, 0x100, 0, 0, 4);
        sub_0204cd5c(0xa00, 0x7fd, 0, 0, 4);
        sub_0204cdb4(0, 0x100, 0, 0, 4);
        sub_0204cdb4(0x900, 0x100, 0, 0, 4);
        sub_0204cdb4(0xa00, 0x7fd, 0, 0, 4);
        o->state++;
        return;
    case 81:
        if (sub_0204cf78(-1) == 1) {
            return;
        }
        func_arm9_0205B398(o);
        o->state++;
        return;
    case 82:
        func_ov07_02288AF4(o->digimon);
        o->state++;
        return;
    case 83:
        if (func_ov07_02289340() == 1) {
            o->state++;
        }
        return;
    case 84:
        func_arm9_0205B79C();
        return;

    case 9010:
        sub_0204bfa4(3);
        o->state = 900;
        break;
    case 900:
        if (sub_0204cf78(-1) != 0) {
            break;
        }
        func_arm9_0205B398(o);
        o->state++;
        break;
    case 901:
        sub_020823d8(o);
        break;
    }
    func_arm9_0205D360(o);
}

/* loads the three backgrounds; palette, characters and screen of each from its list of files */
void func_arm9_0205CBC0(void)
{
    char *const *files = sub_0205adf0(0x59);

    sBg0_02170EE0.paletteFile = sub_02081f10(&sBg0_02170EE0.palette, files[0]);
    sBg0_02170EE0.charFile = sub_02081e68(&sBg0_02170EE0.chars, files[1]);
    sBg0_02170EE0.screenFile = sub_02081fb8(&sBg0_02170EE0.screen, files[2]);
    files = sub_0205adf0(0x59);
    sBg2_02170F10.paletteFile = sub_02081f10(&sBg2_02170F10.palette, files[0]);
    sBg2_02170F10.charFile = sub_02081e68(&sBg2_02170F10.chars, files[1]);
    sBg2_02170F10.screenFile = sub_02081fb8(&sBg2_02170F10.screen, files[2]);
    files = sub_0205adf0(0x60);
    sBg1_02170EF8.paletteFile = sub_02081f10(&sBg1_02170EF8.palette, files[0]);
    sBg1_02170EF8.charFile = sub_02081e68(&sBg1_02170EF8.chars, files[1]);
    sBg1_02170EF8.screenFile = sub_02081fb8(&sBg1_02170EF8.screen, files[2]);
}

void func_arm9_0205CCC8(Screen *o)
{
    sub_0204d444(o->unk44);
    sub_0204d430(o->unk48);
    if (sBg0_02170EE0.paletteFile != 0) {
        FreeFile(sBg0_02170EE0.paletteFile);
        sBg0_02170EE0.paletteFile = 0;
    }
    if (sBg0_02170EE0.charFile != 0) {
        FreeFile(sBg0_02170EE0.charFile);
        sBg0_02170EE0.charFile = 0;
    }
    if (sBg0_02170EE0.screenFile != 0) {
        FreeFile(sBg0_02170EE0.screenFile);
        sBg0_02170EE0.screenFile = 0;
    }
    if (sBg2_02170F10.paletteFile != 0) {
        FreeFile(sBg2_02170F10.paletteFile);
        sBg2_02170F10.paletteFile = 0;
    }
    if (sBg2_02170F10.charFile != 0) {
        FreeFile(sBg2_02170F10.charFile);
        sBg2_02170F10.charFile = 0;
    }
    if (sBg2_02170F10.screenFile != 0) {
        FreeFile(sBg2_02170F10.screenFile);
        sBg2_02170F10.screenFile = 0;
    }
    if (sBg1_02170EF8.paletteFile != 0) {
        FreeFile(sBg1_02170EF8.paletteFile);
        sBg1_02170EF8.paletteFile = 0;
    }
    if (sBg1_02170EF8.charFile != 0) {
        FreeFile(sBg1_02170EF8.charFile);
        sBg1_02170EF8.charFile = 0;
    }
    if (sBg1_02170EF8.screenFile != 0) {
        FreeFile(sBg1_02170EF8.screenFile);
        sBg1_02170EF8.screenFile = 0;
    }
}

/* copies the three backgrounds into the video memory */
void func_arm9_0205CEC0(Screen *o)
{
    VramCopy d = { 0 };
    ScreenCopy x = { 0 };
    CharData *chars;
    PaletteData *pal;
    ScreenData *scr;
    u32 palSize;

    chars = sBg0_02170EE0.chars;
    d.src = chars->data;
    d.dest = sub_020024e0();
    d.size = chars->size;
    sub_02049f5c(&d);
    pal = sBg0_02170EE0.palette;
    palSize = sub_0207e2e4(sBg0_02170EE0.paletteFile, pal) >> 1;
    sub_0204cbb4(0, (u16)palSize, pal->raw);
    o->unk44 = sub_0204d1b0(2, 0xe, 6, 1, 0x2710);
    scr = sBg0_02170EE0.screen;
    x.bg = 0;
    x.unk2 = 0;
    x.unk4 = 0;
    x.x = 0;
    x.y = 0;
    x.srcX = 0;
    x.srcY = 0;
    x.width = 0x20;
    x.height = 0x20;
    x.src = scr->data;
    x.srcWidth = 0x20;
    x.srcHeight = 0x20;
    sub_0204a3d0(&x);

    chars = sBg2_02170F10.chars;
    d.src = chars->data;
    d.dest = sub_02002500();
    d.size = chars->size;
    sub_02049f5c(&d);
    pal = sBg2_02170F10.palette;
    palSize = sub_0207e2e4(sBg2_02170F10.paletteFile, pal) >> 1;
    sub_0204cba0(0, (u16)palSize, pal->raw);
    o->unk48 = sub_0204d180(2, 0xe, 6, 1, 0x2710);
    scr = sBg2_02170F10.screen;
    x.bg = 0;
    x.unk2 = 0;
    x.unk4 = 0;
    x.x = 0;
    x.y = 0;
    x.srcX = 0;
    x.srcY = 0;
    x.width = 0x20;
    x.height = 0x20;
    x.src = scr->data;
    x.srcWidth = 0x20;
    x.srcHeight = 0x20;
    sub_0204a3a4(&x);

    chars = sBg1_02170EF8.chars;
    d.src = chars->data;
    d.dest = (u8 *)sub_02002434() + 0x7000;
    d.size = chars->size;
    sub_02049f5c(&d);
    pal = sBg1_02170EF8.palette;
    palSize = sub_0207e2e4(sBg1_02170EF8.paletteFile, pal) >> 1;
    sub_0204cba0(0x50, (u16)palSize, pal->raw);
    scr = sBg1_02170EF8.screen;
    x.bg = 2;
    x.unk2 = 0x380;
    x.unk4 = 5;
    x.x = 0;
    x.y = 0;
    x.srcX = 0;
    x.srcY = 0;
    x.width = 0x20;
    x.height = 0x20;
    x.src = scr->data;
    x.srcWidth = 0x20;
    x.srcHeight = 0x20;
    sub_0204a3a4(&x);

    sub_0204b62c(0, 0, 0);
    sub_0204b62c(1, 0, 0);
    sub_0204b62c(2, 0, 0);
    sub_0204b62c(3, 0, 0);
    sub_0204b64c(0, 0, 0);
    sub_0204b64c(1, 0, 0);
    sub_0204b64c(2, 0, 0);
    sub_0204b64c(3, 0, 0);
}

/* clears the video memory of both screens */
void func_arm9_0205D1C0(void)
{
    sub_020074a4(0, (void *)0x06000000, 0x80000);
    sub_020074a4(0, (void *)0x06400000, 0x40000);
    sub_020074a4(0, (void *)0x07000000, 0x400);
    sub_020014f8();
    sub_020014e4();
    sub_020014c0();
    sub_0200149c();
    reg_G2_BLDCNT = 0;
    sub_020074a4(0, (void *)0x06200000, 0x20000);
    sub_020074a4(0, (void *)0x06600000, 0x20000);
    sub_020074a4(0, (void *)0x07000400, 0x400);
    sub_0200144c();
    sub_02001438();
    sub_02001410();
    sub_020013e8();
    reg_G2S_DB_BLDCNT = 0;
}

void func_arm9_0205D268(void)
{
    sub_0204edbc(1, 3, 0xf);
    sub_0204edbc(2, 5, 0xf);
    sub_0204edbc(4, 7, 0xf);
    sub_0204edbc(5, 9, 0xf);
    sub_0204ef08(1, 2, 0xf);
    sub_0204ef08(2, 4, 0xf);
    sub_0204ef08(4, 6, 0xf);
    sub_0204ef08(5, 8, 0xf);
}

void func_arm9_0205D2F0(void)
{
    sub_0204f208(1);
    sub_0204f208(2);
    sub_0204f208(4);
    sub_0204f208(5);
    sub_0204f25c(1);
    sub_0204f25c(2);
    sub_0204f25c(4);
    sub_0204f25c(5);
}

/* asks for the Digimon's picture; 0x0205D360 loads it */
void func_arm9_0205D338(void)
{
    Screen *o = sub_02082478(sTaskId_02170ED8);

    if (o != 0) {
        o->flags |= 1;
    }
}

void func_arm9_0205D360(Screen *o)
{
    s32 picture;
    CharInfo *info;

    if ((o->flags & 1) != 0) {
        o->flags &= ~1;
        picture = sub_020306dc(o->digimon->species);
        info = sub_0208020c(picture);
        func_021FCD24(picture, info->x + 0xc0, info->y + info->y / 2 + 0xa6, 0, 0, 0, 0, 0, 5, o->priority, 1, 0x40);
    }
    sub_021fec18(0, 1, 0x40);
}

/* overview: the panel with the name */
void func_arm9_0205D410(Screen *o)
{
    NameParam s;

    s.digimon = o->digimon;
    s.panel = o->panel39;
    s.h2 = 1;
    s.h4 = 1;
    s.hc = 0;
    s.he = 1;
    s.h12 = 2;
    s.h14 = 0xe;
    s.h16 = 0;
    s.h18 = 0;
    s.h1a = 0;
    s.h1c = 0;
    s.h1e = 0;
    s.h20 = 2;
    s.h22 = 2;
    s.h24 = o->tiles60;
    s.h26 = 2;
    s.h28 = 9;
    sub_020688c0(0, &s);
}

void func_arm9_0205D494(void)
{
    sub_02068e00(0);
    sub_02068ce0(0);
}

/* overview: the panel with the values */
void func_arm9_0205D4AC(Screen *o)
{
    StatsParam s;

    sub_02007528(&s, 0, sizeof(s));
    s.digimon = o->digimon;
    s.panel = o->panel3a;
    s.h2 = 1;
    s.h4 = 5;
    s.h6 = 1;
    s.h8 = 1;
    s.h10 = 7;
    s.h12 = 8;
    s.h14 = 9;
    s.h16 = 0xe;
    s.h24 = 2;
    s.h26 = o->tiles64;
    s.h28 = 2;
    s.h2a = 0;
    s.h22 = 1;
    s.b2c = 0;
    sub_02069768(0, &s);
}

void func_arm9_0205D544(void)
{
    sub_02069fc8(0);
    sub_02069dc8(0);
}

/* skills: the panel with the values */
void func_arm9_0205D55C(Screen *o)
{
    StatsParam s;

    sub_02007528(&s, 0, sizeof(s));
    s.digimon = o->digimon;
    s.panel = o->panel3c;
    s.h4 = 5;
    s.h2 = 1;
    s.h6 = 1;
    s.h8 = 1;
    s.h10 = 0;
    s.h16 = 0xe;
    s.h12 = 1;
    s.h14 = 2;
    s.h24 = 2;
    s.h26 = o->tiles62;
    s.h28 = 2;
    s.h2a = 1;
    s.h22 = 2;
    s.b2c = 1;
    sub_02069768(0, &s);
}

void func_arm9_0205D5E8(void)
{
    sub_02069fc8(0);
    sub_02069dc8(0);
}

/* traits: the list, the explanation of the first one, and the panel with the values */
void func_arm9_0205D600(Screen *o)
{
    StatsParam stats;
    TraitParam trait;
    TraitListParam list;
    Species *species;

    list.digimon = o->digimon;
    species = sub_02032ba4(list.digimon->species);
    list.panel = o->panel40;
    list.h2 = 1;
    list.h4 = 0;
    list.hc = 7;
    list.h10 = 8;
    list.he = 9;
    list.h12 = 0;
    list.h14 = 1;
    list.h16 = 2;
    list.h18 = 3;
    list.h1a = 4;
    list.h1c = 5;
    list.h1e = 6;
    list.h20 = 2;
    list.h22 = o->tiles64;
    list.h24 = 2;
    list.h26 = 0;
    sub_0206c64c(0, &list);

    if (list.digimon->level >= species->traitLevel) {
        trait.trait = list.digimon->equip[0];
    } else {
        trait.trait = 0xffff;
    }
    trait.panel = o->panel3f;
    trait.h2 = 0;
    trait.h4 = 4;
    trait.h6 = 1;
    trait.h8 = 1;
    trait.hc = 3;
    trait.he = 5;
    trait.h10 = 4;
    trait.h12 = 2;
    trait.h14 = o->tiles62;
    trait.h16 = 2;
    trait.h18 = 1;
    sub_0206b654(0, &trait);

    sub_02007528(&stats, 0, sizeof(stats));
    stats.digimon = o->digimon;
    stats.panel = o->panel3a;
    stats.h2 = 1;
    stats.h4 = 5;
    stats.h6 = 1;
    stats.h8 = 1;
    stats.h10 = 0;
    stats.h12 = 1;
    stats.h14 = 2;
    stats.h16 = 0xe;
    stats.h24 = 2;
    stats.h26 = o->tiles60;
    stats.h28 = 2;
    stats.h2a = 1;
    stats.h22 = 2;
    stats.b2c = 0;
    sub_02069768(0, &stats);
}

void func_arm9_0205D794(void)
{
    sub_02069fc8(0);
    sub_02069dc8(0);
    sub_0206bcb0(0);
    sub_0206bbcc(0);
    sub_0206d0dc(0);
    sub_0206d084(0);
}

/* skills: the list and the explanation of the first one */
void func_arm9_0205D7CC(Screen *o)
{
    SkillParam skill;
    SkillListParam list;

    list.panel = o->panel3e;
    list.h2 = 0;
    list.h4 = 0;
    list.digimon = o->digimon;
    list.hc = 1;
    list.he = 2;
    list.h10 = o->tiles64;
    list.h12 = 2;
    list.h14 = 0;
    sub_0206e1fc(0, &list);

    skill.skill = list.digimon->skill[0];
    skill.exp = list.digimon->unk2C[0];
    skill.panel = o->panel3d;
    skill.h2 = 1;
    skill.h4 = 4;
    skill.h6 = 1;
    skill.h8 = 1;
    skill.h10 = 0;
    skill.h12 = 1;
    skill.h14 = 2;
    skill.h16 = o->tiles66;
    skill.h18 = 2;
    skill.h1a = 0;
    sub_0206de4c(0, &skill);
}

void func_arm9_0205D884(void)
{
    sub_0206e4c0(0);
    sub_0206e484(0);
    sub_0206dfdc(0);
    sub_0206df24(0);
}

/* overview: the five round buttons and their menu */
void func_arm9_0205D8AC(Screen *o)
{
    RoundMenu *menu;
    s32 i;

    sub_0207a6a4(0x1f9, 0xa4, 0x32, 0, 0, 5);
    sub_0207a6a4(0x1f9, 0xb0, 0x54, 0, 0, 4);
    sub_0207a6a4(0x1f9, 0xd8, 0x54, 0, 0, 3);
    sub_0207a6a4(0x1f9, 0xe4, 0x32, 0, 0, 2);
    sub_0207a6a4(0x1f9, 0xc4, 0x1c, 0, 0, 1);
    sub_0207c21c(1, 0x10);
    sub_0207c21c(2, 0x10);
    sub_0207c21c(3, 0x10);
    sub_0207c21c(4, 0x10);
    sub_0207c21c(5, 0x10);
    sub_0207d260(1, 0);
    sub_0207d260(2, 0);
    sub_0207d260(3, 0);
    sub_0207d260(4, 0);
    sub_0207d260(5, 0);
    sub_0207c034(1, 0, -1);
    sub_0207c034(2, 6, -1);
    sub_0207c034(3, 0xc, -1);
    sub_0207c034(4, 9, -1);
    sub_0207c034(5, 5, -1);
    o->menu = sub_0202a7c4(0x38, o->choice, func_arm9_0205DBC4);
    for (i = 0; i < 4; i++) {
        sub_0202b93c(sMenuAreas_02119180[i * 4], sMenuAreas_02119180[i * 4 + 1], sMenuAreas_02119180[i * 4 + 2], sMenuAreas_02119180[i * 4 + 3], 0, o->menu);
    }
    menu = sub_02082478(o->menu);
    menu->depth[0] = 0;
    menu->depth[1] = 1;
    menu->depth[2] = 2;
    menu->depth[3] = 3;
    menu->depth[4] = 4;
    sub_0207d320(1, menu->depth[0] + 0x40);
    sub_0207d320(2, menu->depth[1] + 0x40);
    sub_0207d320(3, menu->depth[2] + 0x40);
    sub_0207d320(4, menu->depth[3] + 0x40);
    sub_0207d320(5, menu->depth[4] + 0x40);
    *(s16 *)&menu->angle = 0;       /* angle and radius at once, as the ROM does */
    menu->state = 0;
}

/* lets the round menu close itself */
void func_arm9_0205DB40(Screen *o)
{
    RoundMenu *menu = sub_02082478(o->menu);

    menu->state = 0x14;
}

void func_arm9_0205DB58(Screen *o)
{
    sub_0207ac54(1);
    sub_0207ac54(2);
    sub_0207ac54(3);
    sub_0207ac54(4);
    sub_0207ac54(5);
    if (o->menu == -1) {
        return;
    }
    sub_0202b404(o->menu);
    o->menu = -1;
}

/* is the menu gone? */
u8 func_arm9_0205DBA8(Screen *o)
{
    return o->menu == -1;
}

/* puts one button on the circle: a is the angle, 256 to the circle */
#define PLACE_BUTTON(button) do { \
    if (a < 0) { \
        a += 0xff; \
    } \
    a %= 0x100; \
    sprite = sub_0207c2f4(button); \
    sprite->x = menu->radius * data_02100B08[a] / 0x100 + 0xc4; \
    sprite->y = menu->radius * data_02100D08[a] / 0x100 + 0x3c; \
} while (0)

/* puts the five buttons a fifth of the circle apart */
#define PLACE_BUTTONS(first) do { \
    a = (first); \
    PLACE_BUTTON(1); \
    a += 0x33; \
    PLACE_BUTTON(2); \
    a += 0x33; \
    PLACE_BUTTON(3); \
    a += 0x33; \
    PLACE_BUTTON(4); \
    a += 0x33; \
    PLACE_BUTTON(5); \
} while (0)

/* moves a button's drawing order one back if it was in front of the chosen one */
#define MOVE_BACK(n) \
    if (menu->depth[n] < v) { \
        menu->depth[n] = menu->depth[n] + 1; \
    }

/* the round menu: turns in (0-2), waits for a choice (10), turns out (0x14-0x16) */
void func_arm9_0205DBC4(s32 choice, s32 unused, RoundMenu *menu)
{
    s32 menuId;
    s32 changed;
    Screen *o;
    Sprite *sprite;
    s16 a;
    s32 v;

    o = sub_02082478(sTaskId_02170ED8);
    menuId = sub_020824b8(menu);
    changed = 0;
    sub_0208118c();
    sub_0208119c();
    switch (menu->state) {
    case 0:
        menu->angle = 0x22;
        menu->radius = 0xff;
        menu->state = menu->state + 1;
        return;
    case 1:
        sub_0207c284(1, 0x10);
        sub_0207c284(2, 0x10);
        sub_0207c284(3, 0x10);
        sub_0207c284(4, 0x10);
        sub_0207c284(5, 0x10);
        v = menu->angle + 4;
        if ((s16)v < 0xff) {
            menu->angle = (u8)v;
        } else {
            menu->angle = 0xff;
            menu->state = menu->state + 1;
        }
        menu->radius = menu->radius - 4;
        if (menu->radius <= 0x22) {
            menu->radius = 0x22;
        }
        PLACE_BUTTONS((s16)(menu->angle - 0x40));
        return;
    case 2:
        switch (o->choice) {
        case 0:
            sub_0207c034(1, 1, -1);
            break;
        case 1:
            sub_0207c034(2, 7, -1);
            break;
        }
        sub_020673dc((u16)(o->choice + 6), &o->texts[1], 2, 0, 2, 0);
        sub_0202b7fc(o->choice, o->menu);
        o->started = 0;
        menu->state = 0xa;
        return;
    case 0x14:
        menu->angle = 0xff;
        menu->radius = 0x22;
        menu->state = menu->state + 1;
        return;
    case 0x15:
        menu->angle = menu->angle - 8;
        if (menu->angle <= 0x22) {
            menu->angle = 0x22;
            menu->state = menu->state + 1;
        }
        v = menu->radius + 8;
        if ((s16)v >= 0xff) {
            menu->radius = 0xff;
        } else {
            menu->radius = (u8)v;
        }
        PLACE_BUTTONS((s16)(menu->angle - 0x40));
        return;
    case 0x16:
        func_arm9_0205DB58(o);
        return;
    case 0xa:
        if (o->started == 0) {
            changed = 1;
            o->started = 1;
        }
        switch (choice) {
        case 0:
            if (o->choice == choice) {
                break;
            }
            sub_0204bfa4(0);
            o->choice = choice;
            changed = 1;
            break;
        case 1:
            if (o->choice == choice) {
                break;
            }
            sub_0204bfa4(0);
            o->choice = choice;
            changed = 1;
            break;
        case 2:
            if (o->choice == choice) {
                break;
            }
            sub_0204bfa4(0);
            o->choice = choice;
            changed = 1;
            break;
        case 3:
            if (o->choice == choice) {
                break;
            }
            sub_0204bfa4(0);
            o->choice = choice;
            changed = 1;
            break;
        case 4:
            if (o->choice == choice) {
                break;
            }
            sub_0204bfa4(0);
            o->choice = choice;
            changed = 1;
            break;
        }
        if (changed == 1) {
            sub_020673dc((u16)(o->choice + 6), &o->texts[1], 2, 0, 2, 0);
            sub_0207c034(1, 0, -1);
            sub_0207c034(2, 6, -1);
            sub_0207c034(3, 0xc, -1);
            sub_0207c034(4, 9, -1);
            sub_0207c034(5, 5, -1);
            switch (o->choice) {
            case 0:
                sub_0207c034(1, 1, -1);
                v = (u16)menu->depth[0];
                MOVE_BACK(1)
                MOVE_BACK(2)
                MOVE_BACK(3)
                MOVE_BACK(4)
                menu->depth[0] = 0;
                break;
            case 1:
                sub_0207c034(2, 7, -1);
                v = (u16)menu->depth[1];
                MOVE_BACK(0)
                MOVE_BACK(2)
                MOVE_BACK(3)
                MOVE_BACK(4)
                menu->depth[1] = 0;
                break;
            case 2:
                sub_0207c034(3, 0xd, -1);
                v = (u16)menu->depth[2];
                MOVE_BACK(0)
                MOVE_BACK(1)
                MOVE_BACK(3)
                MOVE_BACK(4)
                menu->depth[2] = 0;
                break;
            case 3:
                sub_0207c034(4, 0xa, -1);
                v = (u16)menu->depth[3];
                MOVE_BACK(0)
                MOVE_BACK(1)
                MOVE_BACK(2)
                MOVE_BACK(4)
                menu->depth[3] = 0;
                break;
            }
            sub_0207d320(1, (u16)(menu->depth[0] + 0x40));
            sub_0207d320(2, (u16)(menu->depth[1] + 0x40));
            sub_0207d320(3, (u16)(menu->depth[2] + 0x40));
            sub_0207d320(4, (u16)(menu->depth[3] + 0x40));
            sub_0207d320(5, (u16)(menu->depth[4] + 0x40));
        }
        if (((sub_02080abc() & 1) && sub_0208113c() == 0) || sub_020801a8(0x38, 0xa8, 0x38, 0x10) != 0
            || sub_0202b828(menuId) != 0) {
            switch (o->choice) {
            case 0:
                sub_0204bfa4(1);
                o->state = 1010;
                return;
            case 1:
                sub_0204bfa4(1);
                o->state = 2010;
                return;
            case 2:
                sub_0204bfa4(1);
                o->state = 3010;
                return;
            case 3:
                sub_0204bfa4(1);
                o->state = 4010;
                return;
            }
        }
        return;
    }
}

/* traits: the menu over the six lines */
void func_arm9_0205E780(Screen *o)
{
    s32 i;

    o->line = 0;
    o->menu = sub_0202a7c4(0x32, 0, func_arm9_0205E860);
    for (i = 0; i < 6; i++) {
        sub_0202b93c(sTraitAreas_021191A8[i * 4], sTraitAreas_021191A8[i * 4 + 1], sTraitAreas_021191A8[i * 4 + 2], sTraitAreas_021191A8[i * 4 + 3], 0, o->menu);
    }
    sub_02082478(o->menu);
    sub_0204c8ac(o->line + 0x31, 1, 8);
    sub_0207c034(o->cursorSprite, 2, -1);
}

void func_arm9_0205E828(Screen *o)
{
    sub_0204c8ac(0x31, 6, 0);
    if (o->menu == -1) {
        return;
    }
    sub_0202b404(o->menu);
    o->menu = -1;
}

/* traits: shows the explanation of the chosen line */
void func_arm9_0205E860(s32 line, s32 unused, RoundMenu *menu)
{
    Screen *o = sub_02082478(sTaskId_02170ED8);
    s32 changed;

    sub_020824b8(menu);
    changed = 0;
    sub_0208118c();
    sub_0208119c();
    switch (line) {
    case 0:
    case 1:
    case 2:
    case 3:
    case 4:
    case 5:
        if (o->line != line) {
            o->line = line;
            changed = 1;
        }
        break;
    default:
        break;
    }
    if (changed == 1) {
        sub_0204c8ac(0x31, 6, 0);
        sub_0204c8ac(o->line + 0x31, 1, 8);
        if (o->line == 5) {
            sub_0206bd38(0, ((Species *)sub_02032ba4(o->digimon->species))->trait);
        } else {
            sub_0206bd38(0, o->digimon->equip[o->line]);
        }
    }
    if ((sub_02080abc() & 0x800) == 0 && sub_020801a8(0xa0, 0x84, 0x4c, 0x10) == 0) {
        return;
    }
    sub_0206d49c(0, o->digimon);
}

/* skills: the menu over the five lines */
void func_arm9_0205E968(Screen *o)
{
    s32 i;

    o->line = 0;
    o->menu = sub_0202a7c4(0x30, 0, func_arm9_0205EA80);
    for (i = 0; i < 5; i++) {
        sub_0202b93c(sSkillAreas_02119158[i * 4], sSkillAreas_02119158[i * 4 + 1], sSkillAreas_02119158[i * 4 + 2], sSkillAreas_02119158[i * 4 + 3], 0, o->menu);
    }
    sub_02082478(o->menu);
    sub_0204c8ac(o->line + 0x37, 1, 8);
    sub_0207c034(o->cursorSprite, 2, -1);
    o->sprite30 = sub_0207a944(0x1f6, 0xc8, 0x70, 2, 0);
    sub_0207c034(o->sprite30, 2, -1);
}

void func_arm9_0205EA40(Screen *o)
{
    sub_0204c8ac(0x37, 5, 0);
    if (o->menu != -1) {
        sub_0202b404(o->menu);
        o->menu = -1;
    }
    sub_0207ac54(o->sprite30);
}

/* skills: shows the explanation of the chosen line */
void func_arm9_0205EA80(s32 line, s32 unused, RoundMenu *menu)
{
    u32 changed;
    Screen *o;

    o = sub_02082478(sTaskId_02170ED8);
    sub_020824b8(menu);
    changed = 0;
    sub_0208118c();
    sub_0208119c();
    if (line != -1 && o->line != line) {
        o->line = line;
        changed = 1;
    }
    if (changed != 1) {
        return;
    }
    sub_0204c8ac(0x37, 5, 0);
    sub_0204c8ac(o->line + 0x37, 1, 8);
    switch (o->line) {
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
        sub_0206dfe0(0, ((Species *)sub_02032ba4(o->digimon->species))->skill, -1);
        break;
    }
}

/* writes a skill's name into a panel, nothing for 0xff. skill: goes on unextended to the s16 of 0x0203D800 */
void func_arm9_0205EBA0(s16 skill, u8 panel, s16 x, s16 y, u16 tiles, s32 unused, u16 color)
{
    sub_0204fe74(panel, x, y, 8, 2, 0);
    if (skill == 0xff) {
        sub_0204ff40(panel);
        return;
    }
    sub_02051724(panel, x, y, 8, 2, sub_0203d800(skill), tiles + 1 + 0x10000, 2, color | 0x80);
}

/* The small functions behind the status screen: they use none of its data. */
void func_arm9_0205EC4C(void)
{
}

void func_arm9_0205EC50(void)
{
    sub_020d43f4();
}

u8 func_arm9_0205EC5C(void)
{
    return sub_020d443c() == 1;
}

void func_arm9_0205EC78(void)
{
    sub_020d5760();
}

u8 func_arm9_0205EC84(void)
{
    return sub_020d57ac() == 1;
}

void func_arm9_0205ECA0(void)
{
    sub_020d3bd0();
}

u8 func_arm9_0205ECAC(void)
{
    return sub_020d3c18() == 1;
}
