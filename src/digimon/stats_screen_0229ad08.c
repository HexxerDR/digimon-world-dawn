/* Merged source file: ov07 0x0229AD08-0x0229DC28, 34 functions, with the file's own data.
 * Written by hand from src/ov07/func_<ADDR>.c; functions and data are in ROM order. The farm's "View Stats" screen
 * (DWDS menus/farm_stats/stats_screen.c and its neighbours).
 *   .text   0x0229AD08-0x0229DC28
 *   .rodata 0x022A45E8-0x022A4668   sPageAreas, sTraitAreas, sSkillAreas
 *   .bss    0x022A4830-0x022A4880   sTaskId, sScreen, sBg0, sBg1, sBg2
 * Needs -ipa file: 0229BFCC, 0229BEC4 and 0229B060 reach several of the variables from one address. */
#include "types.h"
#include "nitro_hwreg.h"
#include "shared/arm9_lib.h"
#include "shared/arm9_lib_b.h"
#include "shared/arm9_args.h"
#include "shared/arm9_game.h"
#include "shared/arm9_game_b.h"
#include "shared/arm9_game_c.h"
#include "shared/globals.h"
#include "shared/overlays.h"

typedef struct { s16 x, y, w, h; } Area;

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

typedef struct { u8 pad0[0xc]; void *raw; } Palette;
typedef struct { u8 pad0[0x10]; u32 size; void *data; } Chars;
typedef struct { u8 pad0[0xc]; u16 data[1]; } Screen;

/* DWDS struct BgGraphics */
typedef struct {
    void *paletteFile;
    void *charFile;
    void *screenFile;
    Palette *palette;
    Chars *chars;
    Screen *screen;
} BgGraphics;

typedef struct {
    u8 pad0[0x12];
    s16 h12;
    s16 h14;
    u8 pad16[0x12];
} Window;

typedef struct {
    Window help;            /* 0x00 */
    Window title;           /* 0x28 */
    DigimonData digimon;    /* 0x50 */
} StatsData;

typedef struct {
    u8 pad0[0x10];
    void (*end)(void);      /* 0x10 */
    u8 pad14[4];
    u16 frame;              /* 0x18 */
    u8 pad1a[2];
    u16 state;              /* 0x1c */
    u8 pad1e[2];
    s32 cursorSprite;       /* 0x20 */
    s32 frameSprite;        /* 0x24 */
    s32 titleSprite;        /* 0x28 */
    u8 pad2c[4];
    s32 farmSlot;           /* 0x30 */
    u8 win34;               /* 0x34..0x3c: windows, 0xff = closed */
    u8 win35;
    u8 win36;
    u8 win37;
    u8 win38;
    u8 win39;
    u8 win3a;
    u8 win3b;
    u8 win3c;
    u8 pad3d[3];
    s32 subFade;            /* 0x40 */
    s32 mainFade;           /* 0x44 */
    s32 menu;               /* 0x48 */
    s16 page;               /* 0x4c */
    s16 row;                /* 0x4e */
    u32 flags;              /* 0x50: 1 = draw the Digimon's model again */
    StatsData *data;        /* 0x54 */
    s16 drawn;              /* 0x58 */
    u8 pad5a[0xc3];
} StatsScreen;

/* the touch menu's task as the page wheel uses it */
typedef struct {
    u8 pad0[0x50];
    s16 depth[5];           /* 0x50: drawing order of the five icons */
    u8 angle;               /* 0x5a */
    u8 radius;              /* 0x5b */
    s16 state;              /* 0x5c */
} Menu;

typedef void (*MenuProc)(s32 choice, s32 b, Menu *menu);

typedef struct {
    u8 pad0[0x28];
    u8 traits[4];           /* 0x28 */
    u8 pad2c[2];
    u16 h2e;
    u8 pad30[0xd];
    u8 b3d;
} SpeciesInfo;

typedef struct { u8 pad0[2]; s16 x; s16 y; } SpriteSize;
typedef struct { u8 pad0[2]; s16 x; u8 pad4[2]; s16 y; } SpritePos;

typedef struct { u8 window; s16 x; s16 y; s16 speed; } WindowMove;
typedef struct { u8 window; u8 speed; } WindowClose;

typedef struct {
    u8 window; u8 pad01; u16 f02; u16 f04; u8 pad06[2];
    DigimonData *digimon;
    u16 f0c; u16 f0e; u8 pad10[2]; u16 f12; u16 f14; u16 f16; u16 f18; u16 f1a; u16 f1c; u16 f1e; u16 f20; u16 f22;
    u16 f24; u16 f26; u16 f28;
} StatsPanel;

typedef struct {
    u8 window; u8 pad01; u16 f02; u16 f04; u16 f06; u16 f08; u8 pad0a[2];
    DigimonData *digimon;
    u16 f10; u16 f12; u16 f14; u16 f16; u8 pad18[0xa]; u16 f22; u16 f24; u16 f26; u16 f28; u16 f2a; u8 f2c; u8 pad2d[3];
} NamePanel;

typedef struct {
    u8 window; u8 pad01; u16 f02; u16 f04; u8 pad06[2];
    DigimonData *digimon;
    u16 f0c; u16 f0e; u16 f10; u16 f12; u16 f14; u16 f16; u16 f18; u16 f1a; u16 f1c; u16 f1e; u16 f20; u16 f22; u16 f24;
    u16 f26;
} SkillPanel;

typedef struct {
    u8 window; u8 pad01; u16 f02; u16 f04; u16 f06; u16 f08; u16 skill; u16 f0c; u16 f0e; u16 f10; u16 f12; u16 f14;
    u16 f16; u16 f18;
} SkillText;

typedef struct {
    u8 window; u8 pad01; u16 f02; u16 f04; u8 pad06[2];
    DigimonData *digimon;
    u16 f0c; u16 f0e; u16 f10; u16 f12; u16 f14; u8 pad16[2];
} TraitPanel;

typedef struct {
    u8 window; u8 pad01; u16 f02; u16 f04; u16 f06; u16 f08; s16 f0a;
    s32 f0c;
    u16 f10; u16 f12; u16 f14; u16 f16; u16 f18; u16 f1a;
} TraitText;

void func_ov07_0229B060(void);
void func_ov07_0229B0C8(void);
void func_ov07_0229BC74(StatsScreen *o);
void func_ov07_0229BD9C(StatsScreen *o);
void func_ov07_0229BDD4(s32 choice, s32 b, Menu *menu);
void func_ov07_0229BEC4(void);
void func_ov07_0229BFCC(StatsScreen *o);
void func_ov07_0229C1C4(StatsScreen *o);
void func_ov07_0229C4C4(void);
void func_ov07_0229C56C(void);
void func_ov07_0229C5F4(void);
void func_ov07_0229C63C(void);
void func_ov07_0229C664(StatsScreen *o);
void func_ov07_0229C710(StatsScreen *o);
void func_ov07_0229C7BC(void);
void func_ov07_0229C7D4(StatsScreen *o);
void func_ov07_0229C894(void);
void func_ov07_0229C8AC(StatsScreen *o);
void func_ov07_0229C960(void);
void func_ov07_0229C978(StatsScreen *o);
void func_ov07_0229CB38(void);
void func_ov07_0229CB70(StatsScreen *o);
void func_ov07_0229CC50(void);
void func_ov07_0229CC78(StatsScreen *o);
void func_ov07_0229CF0C(StatsScreen *o);
void func_ov07_0229CF24(StatsScreen *o);
u8 func_ov07_0229CF74(StatsScreen *o);
void func_ov07_0229CF90(s32 choice, s32 b, Menu *menu);
void func_ov07_0229DA04(StatsScreen *o);
void func_ov07_0229DAAC(StatsScreen *o);
void func_ov07_0229DAE4(s32 choice, s32 b, Menu *menu);

/* touch areas: the four traits and a button; the five page icons (two are used); the five skills and a button.
 * The definition order decides the order of the first two in .rodata (they have one size). */

static const Area sTraitAreas[5] = {
    { 144,  40, 120,  16 },
    { 144,  56, 120,  16 },
    { 144,  72, 120,  16 },
    { 144,  88, 120,  16 },
    { 144, 120, 120,  16 },
};

static const s16 sPageAreas[5 * 4] = {
    176,   8,  40,  40,
    208,  30,  40,  40,
    196,  64,  40,  40,
    156,  64,  40,  40,
    144,  30,  40,  40,
};
static const s16 sSkillAreas[6 * 4] = {
    16,    32, 224,  16,
    16,    48, 224,  16,
    16,    64, 224,  16,
    16,    80, 224,  16,
    -983,  96, 224,  16,        /* -983: as in the ROM */
    16,   112, 224,  16,
};

/* the definition order decides their order in .bss (sBg0, sBg1, sBg2 have one size) */
static BgGraphics sBg1 = {0};
static BgGraphics sBg2 = {0};
static BgGraphics sBg0 = {0};
static StatsScreen *sScreen = 0;
static s32 sTaskId = 0;

#define HEAP_FREE(p) do { \
    if ((p) != 0) sub_020807cc(); \
    sub_020c6d28(g_0218EA0C, (p)); \
} while (0)

#define FREE_FILE(f) do { \
    void *v = (f); \
    if (v != 0) { \
        HEAP_FREE(v); \
        (f) = 0; \
    } \
} while (0)

#define CLOSE_WINDOW(w) do { \
    if ((w) != 0xff) { \
        sub_0204f99c(w); \
        (w) = 0xff; \
    } \
} while (0)

void func_ov07_0229AD08(StatsScreen *o)
{
    func_ov07_0229C7BC();
    func_ov07_0229C894();
    if (o->data->help.h12 != 0 && o->data->help.h14 != 0) {
        sub_02051bc4(&o->data->help);
        sub_0201a154(&o->data->help, 0, sizeof(Window));
    }
    if (o->data->title.h12 != 0 && o->data->title.h14 != 0) {
        sub_02051bc4(&o->data->title);
        sub_0201a154(&o->data->title, 0, sizeof(Window));
    }
    func_ov07_0229C5F4();
    func_ov07_0229CF24(o);
    sub_0207ac0c();
    sub_0207ac30();
    sub_021fd070(0);
    sub_021fd070(0x40);
    sub_021fd194();
    func_ov07_0229BFCC(o);
    func_ov07_0229C4C4();
    CLOSE_WINDOW(o->win34);
    CLOSE_WINDOW(o->win35);
    CLOSE_WINDOW(o->win36);
    CLOSE_WINDOW(o->win37);
    CLOSE_WINDOW(o->win38);
    CLOSE_WINDOW(o->win39);
    CLOSE_WINDOW(o->win3a);
    CLOSE_WINDOW(o->win3b);
    CLOSE_WINDOW(o->win3c);
    sub_02068770();
    sub_020687a0();
}

void func_ov07_0229AE90(s32 farmSlot)
{
    StatsScreen *t;
    StatsData *p;
    u32 v;

    sub_0202eb88(9);
    sub_021fc63c(-1, 0);
    t = sub_02082320(func_ov07_0229B0C8, 0x11d);         /* 0x11d as in the ROM */
    sTaskId = sub_020824b8(t);
    sScreen = t;
    t->end = func_ov07_0229B060;
    p = sub_020c6d68(g_0218EA0C, sizeof(StatsData), 4);
    if (p != 0) sub_020807b4();
    if (sub_0202a5f4() != 0) {
        v = sub_020807f4();
        if (v <= g_0218EA10) v = g_0218EA10;
        g_0218EA10 = v;
    }
    t->data = p;
    sub_0201a154(p, 0, sizeof(StatsData));
    t->farmSlot = farmSlot;
    t->state = 0;
    t->flags = 0;
    t->win34 = 0xff;
    t->win36 = 0xff;
    t->win35 = 0xff;
    t->win37 = 0xff;
    t->win39 = 0xff;
    t->win38 = 0xff;
    t->win3a = 0xff;
    t->win3b = 0xff;
    t->win3c = 0xff;
    t->menu = -1;
    t->page = 0;
    func_ov07_0229BEC4();
    func_ov07_0229C1C4(t);
    sub_0204e82c(2, 1);
    sub_0204e848(2, 1);
    func_ov07_0229C56C();
    sub_020686c8(1, 2);
    sub_0206871c(0, 2);
    t->win34 = sub_020687d0(10, 1, 0, 0);
    t->frameSprite = sub_0207aaa8(0x1e5, 0, 0, 0xf, 0);
    t->cursorSprite = sub_0207a944(0x16d, 0x10, 0xa8, 0xf, 0);
    sub_0207c034(t->cursorSprite, 1, -1);
    t->titleSprite = sub_0207a944(0x181, 0xa4, 0xb0, 0xf, 0);
}

void func_ov07_0229B060(void)
{
    StatsData *v = ((StatsScreen *)sub_0208245c())->data;
    HEAP_FREE(v);
    sTaskId = -1;
    sScreen = 0;
}

u8 func_ov07_0229B0A8(void)
{
    return sScreen == 0;
}

void func_ov07_0229B0C8(void)
{
    StatsScreen *o;
    WindowMove move0;
    WindowMove move1;
    WindowMove move2;
    WindowClose close0;
    WindowClose close1;
    WindowClose close2;
    WindowClose close3;
    s32 a;
    s32 b;
    s32 c;
    s32 d;

    o = sub_0208245c();

    switch (o->state) {
    case 0:
        o->win35 = sub_020687d0(2, 1, -0x11, 7);
        o->win36 = sub_020687d0(0, 0, -0x11, 2);
        o->win37 = sub_020687d0(0xb, 0, 0x20, 0xe);
        func_ov07_0229C63C();
        func_ov07_0229C710(o);
        func_ov07_0229C7D4(o);
        sub_0207a6a4(0x181, 0xa4, 0xb0, 0xf, 0, o->titleSprite);
        o->state++;
        break;
    case 1:
        if (sub_0204cf78(-1) != 0) {
            break;
        }
        move0.window = o->win35;
        move0.x = 1;
        move0.y = 7;
        move0.speed = 1;
        sub_02067cc0(&move0);
        move0.window = o->win36;
        move0.x = 1;
        move0.y = 2;
        move0.speed = 1;
        sub_02067cc0(&move0);
        move0.window = o->win37;
        move0.x = 0x11;
        move0.y = 0xe;
        move0.speed = 1;
        sub_02067cc0(&move0);
        func_ov07_0229CC78(o);
        o->state++;
        break;
    case 2:
        a = sub_02067db4(o->win35);
        b = sub_02067db4(o->win36);
        c = sub_02067db4(o->win37);
        if (a && b && c) {
            o->state++;
        }
        break;
    case 3:
        sub_020672a4(0xb, &o->data->help, 2, 0, 2, 1);
        o->state = 0xa;
        sub_02067588(&o->state, 0x2332, 2, 0, 0);
        sub_0207c034(o->cursorSprite, 1, -1);
        break;
    case 0x3f2:
        close0.window = o->win35;
        close0.speed = 2;
        sub_02067fa8(&close0);
        close0.window = o->win36;
        close0.speed = 2;
        sub_02067fa8(&close0);
        close0.window = o->win37;
        close0.speed = 2;
        sub_02067fa8(&close0);
        sub_02067514(2, 0);
        func_ov07_0229C7BC();
        func_ov07_0229C894();
        func_ov07_0229CF0C(o);
        sub_020677e0();
        sub_0207c034(o->cursorSprite, 2, -1);
        o->state++;
        break;
    case 0x3f3:
        a = sub_02068024(o->win35);
        b = sub_02068024(o->win36);
        c = sub_02068024(o->win37);
        d = func_ov07_0229CF74(o);
        if (a && b && c && d) {
            o->state++;
        }
        break;
    case 0x3f4:
        CLOSE_WINDOW(o->win35);
        CLOSE_WINDOW(o->win36);
        CLOSE_WINDOW(o->win37);
        o->state = 0x14;
        break;
    case 0x7da:
        close1.window = o->win35;
        close1.speed = 2;
        sub_02067fa8(&close1);
        close1.window = o->win36;
        close1.speed = 2;
        sub_02067fa8(&close1);
        close1.window = o->win37;
        close1.speed = 2;
        sub_02067fa8(&close1);
        sub_02067514(2, 0);
        func_ov07_0229C7BC();
        func_ov07_0229C894();
        func_ov07_0229CF0C(o);
        sub_020677e0();
        o->state++;
        break;
    case 0x7db:
        a = sub_02068024(o->win35);
        b = sub_02068024(o->win36);
        c = sub_02068024(o->win37);
        d = func_ov07_0229CF74(o);
        if (a && b && c && d) {
            o->state++;
        }
        break;
    case 0x7dc:
        CLOSE_WINDOW(o->win35);
        CLOSE_WINDOW(o->win36);
        CLOSE_WINDOW(o->win37);
        o->state = 0x28;
        break;
    case 0x14:
        o->win3b = sub_020687d0(1, 1, 0x20, 7);
        o->win3c = sub_020687d0(4, 0, -0x20, 3);
        o->win36 = sub_020687d0(0, 1, -0x11, 7);
        sub_020672a4(0xc, &o->data->help, 2, 0, 2, 1);
        func_ov07_0229C978(o);
        sub_0207a6a4(0x183, 0xa4, 0xb0, 0xf, 0, o->titleSprite);
        func_021FD8BC(0, 0x10, 0x40);
        o->state++;
        break;
    case 0x15:
        move1.window = o->win3b;
        move1.x = 0x10;
        move1.y = 7;
        move1.speed = 1;
        sub_02067cc0(&move1);
        move1.window = o->win3c;
        move1.x = 2;
        move1.y = 3;
        move1.speed = 2;
        sub_02067cc0(&move1);
        move1.window = o->win36;
        move1.x = 1;
        move1.y = 7;
        move1.speed = 1;
        sub_02067cc0(&move1);
        o->state++;
        break;
    case 0x16:
        a = sub_02067db4(o->win3b);
        b = sub_02067db4(o->win3c);
        c = sub_02067db4(o->win36);
        if (a && b && c) {
            o->state++;
        }
        break;
    case 0x17:
        func_ov07_0229DA04(o);
        sub_02067588(&o->state, 0x406, 2, 0, 0);
        o->state = 0x1e;
        break;
    case 0x406:
        sub_0204bfa4(3);
        func_ov07_0229DAAC(o);
        close2.window = o->win3b;
        close2.speed = 2;
        sub_02067fa8(&close2);
        close2.window = o->win3c;
        close2.speed = 2;
        sub_02067fa8(&close2);
        close2.window = o->win36;
        close2.speed = 2;
        sub_02067fa8(&close2);
        func_ov07_0229CB38();
        o->state++;
        break;
    case 0x407:
        a = sub_02068024(o->win3b);
        b = sub_02068024(o->win3c);
        c = sub_02068024(o->win36);
        if (a && b && c) {
            o->state++;
        }
        break;
    case 0x408:
        CLOSE_WINDOW(o->win3b);
        CLOSE_WINDOW(o->win3c);
        CLOSE_WINDOW(o->win36);
        sub_021fd8f4(0, 0x10, 0x40);
        o->state = 0;
        break;
    case 0x28:
        o->win38 = sub_020687d0(0, 1, -0x11, 7);
        o->win39 = sub_020687d0(0x10, 0, -0x11, 2);
        o->win3a = sub_020687d0(8, 0, 0x20, 4);
        sub_020672a4(0xe, &o->data->help, 2, 0, 2, 1);
        func_ov07_0229CB70(o);
        func_ov07_0229C8AC(o);
        sub_0207a6a4(0x182, 0xa4, 0xb0, 0xf, 0, o->titleSprite);
        o->state++;
        break;
    case 0x29:
        move2.window = o->win38;
        move2.x = 1;
        move2.y = 7;
        move2.speed = 1;
        sub_02067cc0(&move2);
        move2.window = o->win39;
        move2.x = 1;
        move2.y = 2;
        move2.speed = 1;
        sub_02067cc0(&move2);
        move2.window = o->win3a;
        move2.x = 0x10;
        move2.y = 4;
        move2.speed = 1;
        sub_02067cc0(&move2);
        o->state++;
        break;
    case 0x2a:
        a = sub_02067db4(o->win38);
        b = sub_02067db4(o->win39);
        c = sub_02067db4(o->win3a);
        if (a && b && c) {
            o->state++;
        }
        break;
    case 0x2b:
        func_ov07_0229BC74(o);
        sub_02067588(&o->state, 0x41a, 2, 0, 0);
        o->state = 0x32;
        break;
    case 0x41a:
        sub_0204bfa4(3);
        close3.window = o->win38;
        close3.speed = 2;
        sub_02067fa8(&close3);
        close3.window = o->win39;
        close3.speed = 2;
        sub_02067fa8(&close3);
        close3.window = o->win3a;
        close3.speed = 2;
        sub_02067fa8(&close3);
        func_ov07_0229C960();
        func_ov07_0229CC50();
        func_ov07_0229BD9C(o);
        o->state++;
        break;
    case 0x41b:
        a = sub_02068024(o->win38);
        b = sub_02068024(o->win39);
        c = sub_02068024(o->win3a);
        if (a && b && c) {
            o->state++;
        }
        break;
    case 0x41c:
        CLOSE_WINDOW(o->win38);
        CLOSE_WINDOW(o->win39);
        CLOSE_WINDOW(o->win3a);
        o->state = 0;
        break;
    case 0x2332:
        sub_0202e110(0, 0, 4);
        sub_0202e1bc(0, 0, 4);
        sub_0204bfa4(3);
        o->state = 0x384;
        break;
    case 0x384:
        if (sub_0204cf78(-1) != 0) {
            break;
        }
        if (sub_0204cf8c(-1) != 0) {
            break;
        }
        func_ov07_0229AD08(o);
        o->state++;
        break;
    case 0x385:
        sub_020823d8(o);
        break;
    case 0xa:
    case 0x1e:
    case 0x32:
        break;
    }
    func_ov07_0229C664(o);
}

void func_ov07_0229BC74(StatsScreen *o)
{
    SpeciesInfo *e;

    e = sub_02032ba4(o->farmSlot);
    o->row = 0;
    o->menu = sub_0202a7c4(0x30, 0, func_ov07_0229BDD4);
    if (e->traits[0] != 0xff) {
        sub_0202b93c(sTraitAreas[0].x, sTraitAreas[0].y, sTraitAreas[0].w, sTraitAreas[0].h, 0, o->menu);
    }
    if (e->traits[1] != 0xff) {
        sub_0202b93c(sTraitAreas[1].x, sTraitAreas[1].y, sTraitAreas[1].w, sTraitAreas[1].h, 0, o->menu);
    }
    if (e->traits[2] != 0xff) {
        sub_0202b93c(sTraitAreas[2].x, sTraitAreas[2].y, sTraitAreas[2].w, sTraitAreas[2].h, 0, o->menu);
    }
    if (e->traits[3] != 0xff) {
        sub_0202b93c(sTraitAreas[3].x, sTraitAreas[3].y, sTraitAreas[3].w, sTraitAreas[3].h, 0, o->menu);
    }
    sub_02082478(o->menu);
    sub_0204c8ac(o->row + 0x37, 1, 8);
    sub_0207c034(o->cursorSprite, 2, -1);
}

void func_ov07_0229BD9C(StatsScreen *o)
{
    sub_0204c8ac(0x37, 5, 0);
    if (o->menu == -1) {
        return;
    }
    sub_0202b404(o->menu);
    o->menu = -1;
}

void func_ov07_0229BDD4(s32 choice, s32 b, Menu *menu)
{
    s32 changed;
    StatsScreen *o;
    SpeciesInfo *e;

    o = sub_02082478(sTaskId);
    sub_020824b8(menu);
    changed = 0;
    sub_0208118c();
    sub_0208119c();
    if (choice != -1) {
        if (o->row != choice) {
            changed = 1;
            o->row = choice;
        }
    }
    if (changed == 1) {
        sub_0204c8ac(0x37, 5, 0);
        sub_0204c8ac(o->row + 0x37, 1, 8);
        e = sub_02032ba4(o->farmSlot);
        switch (o->row) {
        case 0:
            sub_0206dfe0(0, e->traits[0], -1);
            break;
        case 1:
            sub_0206dfe0(0, e->traits[1], -1);
            break;
        case 2:
            sub_0206dfe0(0, e->traits[2], -1);
            break;
        case 3:
            sub_0206dfe0(0, e->traits[3], -1);
            break;
        }
    }
}

void func_ov07_0229BEC4(void)
{
    char *const *files;

    files = sub_0205adf0(89);
    sBg0.paletteFile = sub_02081f10(&sBg0.palette, files[0]);
    sBg0.charFile = sub_02081e68(&sBg0.chars, files[1]);
    sBg0.screenFile = sub_02081fb8(&sBg0.screen, files[2]);
    files = sub_0205adf0(89);
    sBg2.paletteFile = sub_02081f10(&sBg2.palette, files[0]);
    sBg2.charFile = sub_02081e68(&sBg2.chars, files[1]);
    sBg2.screenFile = sub_02081fb8(&sBg2.screen, files[2]);
    files = sub_0205adf0(96);
    sBg1.paletteFile = sub_02081f10(&sBg1.palette, files[0]);
    sBg1.charFile = sub_02081e68(&sBg1.chars, files[1]);
    sBg1.screenFile = sub_02081fb8(&sBg1.screen, files[2]);
}

void func_ov07_0229BFCC(StatsScreen *o)
{
    sub_0204d444(o->subFade);
    sub_0204d430(o->mainFade);
    FREE_FILE(sBg0.paletteFile);
    FREE_FILE(sBg0.charFile);
    FREE_FILE(sBg0.screenFile);
    FREE_FILE(sBg2.paletteFile);
    FREE_FILE(sBg2.charFile);
    FREE_FILE(sBg2.screenFile);
    FREE_FILE(sBg1.paletteFile);
    FREE_FILE(sBg1.charFile);
    FREE_FILE(sBg1.screenFile);
}

void func_ov07_0229C1C4(StatsScreen *o)
{
    VramCopy d = {0};
    ScreenCopy x = {0};
    Chars *chars;
    Palette *pal;
    Screen *scr;
    u32 palSize;

    chars = sBg0.chars;
    d.src = chars->data;
    d.dest = sub_020024e0();
    d.size = chars->size;
    sub_02049f5c(&d);
    pal = sBg0.palette;
    palSize = (u16)sub_0207e2e4(sBg0.paletteFile, pal);
    sub_0204cbb4(0, palSize >> 1, pal->raw);
    o->subFade = sub_0204d1b0(2, 0xe, 6, 1, 0x2710);
    scr = sBg0.screen;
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

    chars = sBg2.chars;
    d.src = chars->data;
    d.dest = sub_02002500();
    d.size = chars->size;
    sub_02049f5c(&d);
    pal = sBg2.palette;
    palSize = sub_0207e2e4(sBg2.paletteFile, pal) >> 1;
    sub_0204cba0(0, (u16)palSize, pal->raw);
    o->mainFade = sub_0204d180(2, 0xe, 6, 1, 0x2710);
    scr = sBg2.screen;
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

    chars = sBg1.chars;
    d.src = chars->data;
    d.dest = (u8 *)sub_02002434() + 0x7000;
    d.size = chars->size;
    sub_02049f5c(&d);
    pal = sBg1.palette;
    palSize = sub_0207e2e4(sBg1.paletteFile, pal) >> 1;
    sub_0204cba0(0x50, (u16)palSize, pal->raw);
    scr = sBg1.screen;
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

void func_ov07_0229C4C4(void)
{
    sub_020074a4(0, (void *)0x6000000, 0x80000); /* main screen: background and object pictures, objects */
    sub_020074a4(0, (void *)0x6400000, 0x40000);
    sub_020074a4(0, (void *)0x7000000, 0x400);
    sub_020014f8();
    sub_020014e4();
    sub_020014c0();
    sub_0200149c();
    reg_G2_BLDCNT = 0;
    sub_020074a4(0, (void *)0x6200000, 0x20000); /* sub screen */
    sub_020074a4(0, (void *)0x6600000, 0x20000);
    sub_020074a4(0, (void *)0x7000400, 0x400);
    sub_0200144c();
    sub_02001438();
    sub_02001410();
    sub_020013e8();
    reg_G2S_DB_BLDCNT = 0;
}

void func_ov07_0229C56C(void)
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

void func_ov07_0229C5F4(void)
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

void func_ov07_0229C63C(void)
{
    StatsScreen *o = sub_02082478(sTaskId);
    if (o != NULL) {
        o->flags |= 1;
    }
}

void func_ov07_0229C664(StatsScreen *o)
{
    if (o->flags & 1) {
        s32 id;
        SpriteSize *e;
        o->flags &= ~1;
        id = sub_020306dc(o->farmSlot);
        e = sub_0208020c(id);
        func_021FCD24(id, e->x + 0xc0, e->y + e->y / 2 + 0xa6, 0, 0, 0, 0, 0, 5, o->frame, 1, 0x40);
    }
    sub_021fec18(0, 3, 0x40);
}

void func_ov07_0229C710(StatsScreen *o)
{
    StatsPanel d;

    sub_02030d44(o->farmSlot, &o->data->digimon);
    o->data->digimon.unk1B = 0xff;
    o->data->digimon.unk1D = 0xff;
    d.digimon = &o->data->digimon;
    d.window = o->win35;
    d.f02 = 1;
    d.f04 = 1;
    d.f0c = 0;
    d.f0e = 1;
    d.f12 = 2;
    d.f14 = 0xe;
    d.f16 = 0;
    d.f18 = 0;
    d.f1a = 0;
    d.f1c = 0;
    d.f1e = 0;
    d.f20 = 2;
    d.f22 = 2;
    d.f24 = 0x50;
    d.f26 = 2;
    d.f28 = 9;
    sub_020688c0(0, &d);
}

void func_ov07_0229C7BC(void)
{
    sub_02068e00(0);
    sub_02068ce0(0);
}

void func_ov07_0229C7D4(StatsScreen *o)
{
    NamePanel d;

    sub_02007528(&d, 0, sizeof(d));
    sub_02030d44(o->farmSlot, &o->data->digimon);
    o->data->digimon.unk1B = 0xff;
    o->data->digimon.unk1D = 0xff;
    d.digimon = &o->data->digimon;
    d.window = o->win36;
    d.f04 = 5;
    d.f02 = 1;
    d.f06 = 1;
    d.f08 = 1;
    d.f10 = 7;
    d.f12 = 8;
    d.f14 = 9;
    d.f16 = 0xe;
    d.f24 = 2;
    d.f26 = 0x30;
    d.f28 = 2;
    d.f2a = 0;
    d.f22 = 1;
    d.f2c = 0;
    sub_02069768(0, &d);
}

void func_ov07_0229C894(void)
{
    sub_02069fc8(0);
    sub_02069dc8(0);
}

void func_ov07_0229C8AC(StatsScreen *o)
{
    NamePanel d;

    sub_02007528(&d, 0, sizeof(d));
    sub_02030d44(o->farmSlot, &o->data->digimon);
    o->data->digimon.unk1B = 0xff;
    o->data->digimon.unk1D = 0xff;
    d.digimon = &o->data->digimon;
    d.window = o->win38;
    d.f02 = 1;
    d.f04 = 5;
    d.f06 = 1;
    d.f08 = 1;
    d.f10 = 0;
    d.f12 = 1;
    d.f14 = 2;
    d.f16 = 0xe;
    d.f24 = 2;
    d.f26 = 0x50;
    d.f28 = 2;
    d.f2a = 1;
    d.f22 = 2;
    d.f2c = 1;
    sub_02069768(0, &d);
}

void func_ov07_0229C960(void)
{
    sub_02069fc8(0);
    sub_02069dc8(0);
}

void func_ov07_0229C978(StatsScreen *o)
{
    NamePanel name;
    SkillText text;
    SkillPanel panel;
    SpeciesInfo *e;

    sub_02030d44(o->farmSlot, &o->data->digimon);
    o->data->digimon.unk1B = 0xff;
    o->data->digimon.unk1D = 0xff;
    panel.digimon = &o->data->digimon;
    e = sub_02032ba4(panel.digimon->species);
    panel.window = o->win3c;
    panel.f0c = 7;
    panel.f10 = 8;
    panel.f0e = 9;
    panel.f02 = 1;
    panel.f04 = 0;
    panel.f12 = 0;
    panel.f14 = 1;
    panel.f16 = 2;
    panel.f18 = 3;
    panel.f1a = 4;
    panel.f1c = 5;
    panel.f1e = 6;
    panel.f20 = 2;
    panel.f22 = 1;
    panel.f24 = 2;
    panel.f26 = 0;
    sub_0206c64c(0, &panel);
    if (panel.digimon->level >= e->b3d) {
        text.skill = panel.digimon->equip[0];
    } else {
        text.skill = 0xffff;
    }
    text.window = o->win3b;
    text.f02 = 0;
    text.f04 = 4;
    text.f06 = 1;
    text.f08 = 1;
    text.f0c = 3;
    text.f10 = 4;
    text.f0e = 5;
    text.f12 = 2;
    text.f14 = 0x50;
    text.f16 = 2;
    text.f18 = 1;
    sub_0206b654(0, &text);
    sub_02007528(&name, 0, sizeof(name));
    name.digimon = &o->data->digimon;
    name.window = o->win36;
    name.f02 = 1;
    name.f04 = 5;
    name.f06 = 1;
    name.f08 = 1;
    name.f10 = 0;
    name.f12 = 1;
    name.f14 = 2;
    name.f16 = 0xe;
    name.f24 = 2;
    name.f26 = 0xc2;
    name.f28 = 2;
    name.f2a = 1;
    name.f22 = 2;
    name.f2c = 0;
    sub_02069768(0, &name);
}

void func_ov07_0229CB38(void)
{
    sub_02069fc8(0);
    sub_02069dc8(0);
    sub_0206bcb0(0);
    sub_0206bbcc(0);
    sub_0206d0dc(0);
    sub_0206d084(0);
}

void func_ov07_0229CB70(StatsScreen *o)
{
    TraitText text;
    TraitPanel panel;

    panel.window = o->win3a;
    panel.f02 = 0;
    panel.f04 = 0;
    sub_02030d44(o->farmSlot, &o->data->digimon);
    o->data->digimon.unk1B = 0xff;
    o->data->digimon.unk1D = 0xff;
    panel.digimon = &o->data->digimon;
    panel.f0c = 1;
    panel.f0e = 2;
    panel.f10 = 0xd0;
    panel.f12 = 2;
    panel.f14 = 0;
    sub_0206e1fc(0, &panel);
    text.f0a = panel.digimon->skill[0];
    text.f0c = panel.digimon->unk2C[0];
    text.window = o->win39;
    text.f02 = 1;
    text.f04 = 4;
    text.f06 = 1;
    text.f08 = 1;
    text.f10 = 0;
    text.f12 = 1;
    text.f14 = 2;
    text.f16 = 0;
    text.f18 = 2;
    text.f1a = 0;
    sub_0206de4c(0, &text);
}

void func_ov07_0229CC50(void)
{
    sub_0206e4c0(0);
    sub_0206e484(0);
    sub_0206dfdc(0);
    sub_0206df24(0);
}

void func_ov07_0229CC78(StatsScreen *o)
{
    s32 i;
    s32 k;
    Menu *menu;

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
    sub_0207c034(3, 0xe, -1);
    sub_0207c034(4, 0xb, -1);
    sub_0207c034(5, 5, -1);
    o->menu = sub_0202a7c4(0x38, o->page, func_ov07_0229CF90);
    i = 0;
    k = 0;
    do {
        sub_0202b93c(sPageAreas[k], sPageAreas[k + 1], sPageAreas[k + 2], sPageAreas[k + 3], 0, o->menu);
        i = i + 1;
        k = k + 4;
    } while (i < 2);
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
    *(s16 *)&menu->angle = 0;
    menu->state = 0;
}

void func_ov07_0229CF0C(StatsScreen *o)
{
    Menu *menu = sub_02082478(o->menu);
    menu->state = 0x14;
}

void func_ov07_0229CF24(StatsScreen *o)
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

u8 func_ov07_0229CF74(StatsScreen *o)
{
    return o->menu == -1;
}

/* icon n on the wheel; 0x33 = a fifth of a turn */
#define PLACE_ICON(n) do { \
    p = sub_0207c2f4(n); \
    p->x = menu->radius * data_02100B08[idx] / 256 + 0xc4; \
    p->y = menu->radius * data_02100D08[idx] / 256 + 0x3c; \
} while (0)

#define NEXT_ICON() do { \
    idx += 0x33; \
    if (idx < 0) { \
        idx += 0xff; \
    } \
    idx %= 256; \
} while (0)

#define PLACE_WHEEL() do { \
    idx = menu->angle - 0x40; \
    if (idx < 0) { \
        idx += 0xff; \
    } \
    idx %= 256; \
    PLACE_ICON(1); \
    NEXT_ICON(); \
    PLACE_ICON(2); \
    NEXT_ICON(); \
    PLACE_ICON(3); \
    NEXT_ICON(); \
    PLACE_ICON(4); \
    NEXT_ICON(); \
    PLACE_ICON(5); \
} while (0)

#define PUSH_BACK(n) do { \
    if (menu->depth[n] < top) { \
        menu->depth[n] = menu->depth[n] + 1; \
    } \
} while (0)

void func_ov07_0229CF90(s32 choice, s32 b, Menu *menu)
{
    s32 task;
    s32 redraw;
    StatsScreen *o;
    s16 idx;
    SpritePos *p;
    u16 top;

    o = sub_02082478(sTaskId);
    task = sub_020824b8(menu);
    redraw = 0;
    sub_0208118c();
    sub_0208119c();

    switch (menu->state) {
    case 0:
        menu->angle = 0x22;
        menu->radius = 0xff;
        menu->state = menu->state + 1;
        break;
    case 1:
        sub_0207c284(1, 0x10);
        sub_0207c284(2, 0x10);
        sub_0207c284(3, 0x10);
        sub_0207c284(4, 0x10);
        sub_0207c284(5, 0x10);
        if ((s16)(menu->angle + 4) < 0xff) {
            menu->angle += 4;
        } else {
            menu->angle = 0xff;
            menu->state = menu->state + 1;
        }
        menu->radius -= 4;
        if (menu->radius <= 0x22) {
            menu->radius = 0x22;
        }
        PLACE_WHEEL();
        break;
    case 2:
        switch (o->page) {
        case 0:
            sub_0207c034(1, 1, -1);
            break;
        case 1:
            sub_0207c034(2, 7, -1);
            break;
        }
        sub_020673dc((u16)(o->page + 6), &o->data->title, 2, 0, 2, 0);
        sub_0202b7fc(o->page, o->menu);
        o->drawn = 0;
        menu->state = 0x0a;
        break;
    case 0x14:
        menu->angle = 0xff;
        menu->radius = 0x22;
        menu->state = menu->state + 1;
        break;
    case 0x15:
        menu->angle -= 8;
        if (menu->angle <= 0x22) {
            menu->angle = 0x22;
            menu->state = menu->state + 1;
        }
        if ((s16)(menu->radius + 8) >= 0xff) {
            menu->radius = 0xff;
        } else {
            menu->radius += 8;
        }
        PLACE_WHEEL();
        break;
    case 0x16:
        func_ov07_0229CF24(o);
        break;
    case 0x0a:
        if (o->drawn == 0) {
            redraw = 1;
            o->drawn = 1;
        }
        switch (choice) {
        case 0:
            if (o->page != choice) {
                sub_0204bfa4(0);
                o->page = choice;
                redraw = 1;
            }
            break;
        case 1:
            if (o->page != choice) {
                sub_0204bfa4(0);
                o->page = choice;
                redraw = 1;
            }
            break;
        case 2:
        case 3:
        case 4:
            return;
        }
        if (redraw == 1) {
            sub_020673dc((u16)(o->page + 6), &o->data->title, 2, 0, 2, 0);
            sub_0207c034(1, 0, -1);
            sub_0207c034(2, 6, -1);
            sub_0207c034(3, 0xe, -1);
            sub_0207c034(4, 0xb, -1);
            sub_0207c034(5, 5, -1);
            switch (o->page) {
            case 0:
                sub_0207c034(1, 1, -1);
                top = menu->depth[0];
                PUSH_BACK(1);
                PUSH_BACK(2);
                PUSH_BACK(3);
                PUSH_BACK(4);
                menu->depth[0] = 0;
                break;
            case 1:
                sub_0207c034(2, 7, -1);
                top = menu->depth[1];
                PUSH_BACK(0);
                PUSH_BACK(2);
                PUSH_BACK(3);
                PUSH_BACK(4);
                menu->depth[1] = 0;
                break;
            }
            sub_0207d320(1, (u16)(menu->depth[0] + 0x40));
            sub_0207d320(2, (u16)(menu->depth[1] + 0x40));
            sub_0207d320(3, (u16)(menu->depth[2] + 0x40));
            sub_0207d320(4, (u16)(menu->depth[3] + 0x40));
            sub_0207d320(5, (u16)(menu->depth[4] + 0x40));
        }
        if (!((sub_02080abc() & 1) && sub_0208113c() == 0)) {
            if (sub_0202b828(task) == 0 && sub_020801a8(0x38, 0xa8, 0x38, 0x10) == 0) {
                return;
            }
        }
        if (o->state != 0x0a) {
            return;
        }
        switch (o->page) {
        case 0:
            sub_0204bfa4(1);
            o->state = 0x3f2;
            break;
        case 1:
            sub_0204bfa4(1);
            o->state = 0x7da;
            break;
        }
        break;
    }
}

void func_ov07_0229DA04(StatsScreen *o)
{
    s32 i;
    s32 k;

    sub_02030d44(o->farmSlot, &o->data->digimon);
    o->row = 0;
    o->menu = sub_0202a7c4(0x32, 0, func_ov07_0229DAE4);
    i = 0;
    k = 0;
    do {
        sub_0202b93c(sSkillAreas[k], sSkillAreas[k + 1], sSkillAreas[k + 2], sSkillAreas[k + 3], 0, o->menu);
        i = i + 1;
        k = k + 4;
    } while (i < 6);
    sub_02082478(o->menu);
    sub_0204c8ac(o->row + 0x31, 1, 8);
}

void func_ov07_0229DAAC(StatsScreen *o)
{
    sub_0204c8ac(0x31, 6, 0);
    if (o->menu == -1) {
        return;
    }
    sub_0202b404(o->menu);
    o->menu = -1;
}

void func_ov07_0229DAE4(s32 choice, s32 b, Menu *menu)
{
    StatsScreen *o;
    s32 changed;

    o = sub_02082478(sTaskId);
    sub_020824b8(menu);
    changed = 0;
    sub_0208118c();
    sub_0208119c();
    switch (choice) {
    case 0:
    case 1:
    case 2:
    case 3:
    case 4:
    case 5:
        if (o->row != choice) {
            o->row = choice;
            changed = 1;
        }
        break;
    }
    if (changed == 1) {
        sub_0204c8ac(0x31, 6, 0);
        sub_0204c8ac(o->row + 0x31, 1, 8);
        if (o->row == 5) {
            sub_0206bd38(0, ((SpeciesInfo *)sub_02032ba4(o->data->digimon.species))->h2e);
        } else {
            sub_02030d44(o->farmSlot, &o->data->digimon);
            sub_0206bd38(0, o->data->digimon.equip[o->row]);
        }
    }
    if ((sub_02080abc() & 0x800) == 0 && sub_020801a8(0xa0, 0x84, 0x4c, 0x10) == 0) {
        return;
    }
    sub_02030d44(o->farmSlot, &o->data->digimon);
    o->data->digimon.unk1B = 0xff;
    o->data->digimon.unk1D = 0xff;
    sub_0206d49c(0, &o->data->digimon);
}
