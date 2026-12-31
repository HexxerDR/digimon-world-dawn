/* Merged source file: arm9 0x02077924-0x0207A51C, 35 functions, with the
 * file's own data.
 * Written by hand from src/arm9/func_<ADDR>.c; functions are in ROM order.
 *   .text   0x02077924-0x0207A51C
 *   .rodata 0x021192CC-0x02119344   the start values of the local tables of 0x02077B60, 0x02079078 and 0x02079F4C
 *   .bss    0x02181C38-0x02181C50   sScenes_02181C38
 *   .bss    0x02181C50-             data_02181C50, the running moving messages
 * Two scenes that show one Digimon turning into another (0x02077940, 0x02077A44) or a scanned one becoming real
 * (0x02078664); 0x02079F4C makes their messages, 0x0207A04C moves them over the screen. 0x0207A014 stores in the first
 * word of sScenes_02181C38, so the moving messages belong to this file. */
#include "types.h"
#include "shared/arm9_lib.h"
#include "shared/arm9_lib_b.h"
#include "shared/arm9_args.h"
#include "shared/arm9_game.h"
#include "shared/arm9_game_b.h"
#include "shared/arm9_game_c.h"
#include "shared/arm9_game_f.h"
#include "shared/globals.h"
#include "shared/overlays.h"

typedef struct {
    u8 pad0[2];
    s16 x;
    s16 y;
} CharInfo;

/* the first scene's task */
typedef struct {
    u8 pad0[0x10];
    void (*end)(void);
    u8 pad14[8];
    u16 state;              /* 0x1c */
    s16 timer;              /* 0x1e */
    s16 wait;               /* 0x20 */
    u16 slot1;              /* 0x22 */
    u16 slot2;              /* 0x24 */
    u16 stage;              /* 0x26: 0-4, picks the movie */
    s32 picture1;           /* 0x28 */
    s32 picture2;           /* 0x2c */
    s32 species1;           /* 0x30: before */
    s32 species2;           /* 0x34: after */
    s32 w38;
    s32 w3c;
    void *chr1;             /* 0x40 */
    void *chr2;             /* 0x44 */
    s32 upperText;          /* 0x48 */
    s32 lowerText;          /* 0x4c */
    u8 backwards;           /* 0x50: other messages */
} ChangeTask;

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

/* the second scene's block of the heap */
typedef struct {
    BgGraphics bg;
    DigimonData digimon;    /* 0x18 */
} ConvertWork;

/* the second scene's task (DWDS struct ConvertTask) */
typedef struct {
    u8 pad0[0x10];
    void (*end)(void);
    u8 pad14[8];
    ConvertWork *work;      /* 0x1c */
    u16 state;              /* 0x20 */
    s16 timer;              /* 0x22 */
    s16 wait;               /* 0x24 */
    u16 palette;            /* 0x26 */
    u16 slot;               /* 0x28 */
    u16 stage;              /* 0x2a */
    s32 picture;            /* 0x2c */
    s32 species;            /* 0x30 */
    s32 sprite;             /* 0x34 */
    void *spriteImage;      /* 0x38 */
    void *chr;              /* 0x3c */
    s32 upperText;          /* 0x40 */
    s32 lowerText;          /* 0x44 */
    u8 windows[3];          /* 0x48: 0xff = none */
    s32 paletteEffect;      /* 0x4c */
} ConvertTask;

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

/* parameters of the detail display (0x020688C0) */
typedef struct {
    u8 window;
    s16 h2;
    s16 h4;
    s16 h6;
    DigimonData *digimon;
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
} DetailParam;

/* parameters of the status window (0x02069768) */
typedef struct {
    u8 window;
    s16 h2;
    s16 h4;
    s16 h6;
    s16 h8;
    s16 ha;
    DigimonData *digimon;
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
    u8 b2c;
} StatusParam;

/* one value per stage */
typedef struct {
    u16 v[5];
} StageTable;

/* the task of one moving message */
typedef struct {
    u8 pad0[0x1c];
    u16 state;              /* 0x1c */
    s32 text;               /* 0x20 */
    s16 x;                  /* 0x24 */
    s16 target;             /* 0x26 */
    s16 end2;               /* 0x28: where it goes after the wait */
    Split32 y;              /* 0x2c */
    s32 speed;              /* 0x30 */
    u8 up;                  /* 0x34 */
    u8 waitKey;             /* 0x35 */
    s16 timer;              /* 0x36 */
} MoveTask;

/* the text object of 0203C984 */
typedef struct {
    u8 pad0[0x3c];
    s16 h3c;                /* height */
} TextObj;

void func_arm9_02079FF0(void);
void func_arm9_0207A014(s32 slot, s32 priority);
void func_arm9_0207A03C(void);
s32 func_arm9_0207A04C(u16 *a, s32 b, s16 c, s32 d, s16 e, u8 f);
void func_arm9_0207A22C(s32 h);
u8 func_arm9_0207A274(s32 h);
s32 func_arm9_0207A294(s32 v);
void func_arm9_0207A2C4(void);

void func_arm9_02077B60(void);
void func_arm9_02078664(s32 species);
void func_arm9_020787EC(void);
void func_arm9_02078808(ConvertTask *o);
void func_arm9_020788B8(ConvertTask *o);
void func_arm9_02078918(ConvertTask *o);
void func_arm9_020789C4(ConvertTask *o);
void func_arm9_02078B5C(void);
void func_arm9_02078B70(void);
void func_arm9_02078B7C(void);
void func_arm9_02078BC4(void);
void func_arm9_02078BEC(ConvertTask *o);
void func_arm9_02078D18(ConvertTask *o);
void func_arm9_02078DC0(void);
void func_arm9_02078DE8(s32 species, s32 x, s32 y);
void func_arm9_02078F60(s32 species);
void func_arm9_02079058(s32 species);
void func_arm9_02079078(void);
u16 *func_arm9_02079F4C(s32 message, s32 species);

/* the running moving messages (task ids) and the running scenes; uninitialised, so the order is the reverse */
static s32 data_02181C50[4];
static struct {
    u16 textPriority;           /* 0x00 */
    ConvertTask *convertTask;   /* 0x04 */
    s32 changeId;               /* 0x08 */
    s32 result;                 /* 0x0c: first word of the new Digimon */
    s32 convertId;              /* 0x10 */
    ChangeTask *changeTask;     /* 0x14 */
} sScenes_02181C38;

void func_arm9_02077924(void)
{
    sScenes_02181C38.changeId = -1;
    sScenes_02181C38.changeTask = NULL;
}

void func_arm9_02077940(s32 species1, s32 species2)
{
    ChangeTask *o;

    if (sScenes_02181C38.changeTask != NULL) return;
    func_arm9_02079FF0();
    o = sub_02082320(func_arm9_02077B60, 0x123);
    sScenes_02181C38.changeId = sub_020824b8(o);
    sScenes_02181C38.changeTask = o;
    o->state = 0;
    o->timer = 0;
    o->wait = 0;
    o->slot1 = 0;
    o->slot2 = 1;
    o->species1 = species1;
    o->species2 = species2;
    o->picture1 = sub_020306dc(species1);
    o->picture2 = sub_020306dc(species2);
    switch (sub_02030714(species2)) {
    case 0:
        o->stage = 4;
        break;
    case 1:
        o->stage = 0;
        break;
    case 2:
        o->stage = 1;
        break;
    case 3:
    case 5:
        o->stage = 2;
        break;
    case 4:
        o->stage = 3;
        break;
    }
    o->backwards = 0;
    o->end = func_arm9_02077924;
}

void func_arm9_02077A44(s32 species1, s32 species2)
{
    ChangeTask *o;

    if (sScenes_02181C38.changeTask != NULL) return;
    func_arm9_02079FF0();
    o = sub_02082320(func_arm9_02077B60, 0x123);
    sScenes_02181C38.changeId = sub_020824b8(o);
    sScenes_02181C38.changeTask = o;
    o->state = 0;
    o->timer = 0;
    o->wait = 0;
    o->slot1 = 0;
    o->slot2 = 1;
    o->species1 = species1;
    o->species2 = species2;
    o->picture1 = sub_020306dc(species1);
    o->picture2 = sub_020306dc(species2);
    switch (sub_02030714(species2)) {
    case 0:
        o->stage = 4;
        break;
    case 1:
        o->stage = 0;
        break;
    case 2:
        o->stage = 1;
        break;
    case 3:
    case 5:
        o->stage = 2;
        break;
    case 4:
        o->stage = 3;
        break;
    }
    o->backwards = 1;
    o->end = func_arm9_02077924;
}

void func_arm9_02077B48(s32 species1, s32 species2)
{
    func_arm9_02077940(species1, species2);
}

void func_arm9_02077B54(s32 species1, s32 species2)
{
    func_arm9_02077A44(species1, species2);
}

void func_arm9_02077B60(void)
{
    StageTable z = {0};
    StageTable a = {0x1d, 0x1d, 0x1d, 0x1d, 0x1d};
    StageTable b = {0x1e, 0x1e, 0x1e, 0x1e, 0x1e};
    StageTable c = {0xffff, 0xffff, 0xffff, 0xffff, 0xffff};
    ChangeTask *o;
    s16 v;
    CharInfo *e;

    o = sub_0208245c();
    switch (o->state) {
    case 0:
        sub_0204becc(0x1f);
        sub_020747b4(o->stage, z.v[o->stage], a.v[o->stage], -1);
        sub_021fc63c(0x200, -1);
        e = sub_0208020c(o->picture1);
        sub_021fc7d0(o->picture1, e->x + 0x80, e->y + 0x88, o->slot1, 0, 0, 0, 0, 0);
        o->chr1 = func_021FD930(0, 0);
        e = sub_0208020c(o->picture2);
        sub_021fc7d0(o->picture2, e->x + 0x80, e->y + 0x88, o->slot2, 1, 1, 0, 0, 0);
        o->chr2 = func_021FD930(1, 0);
        func_arm9_0207A014(0xf, 0);
        sub_0204cca4(0, 0x100, 0, 0, 4);
        sub_0204cca4(0x900, 0x100, 0, 0, 4);
        sub_0204cca4(0x100, 0x7fd, 0, 0, 4);
        sub_0204cca4(0xa00, 0x7fd, 0, 0, 4);
        o->state++;
        return;
    case 1:
        if (sub_0204cf78(-1) == 1) {
            return;
        }
        o->wait++;
        if (o->wait < 0x3c) {
            return;
        }
        o->wait = 0;
        o->state = 10;
        return;
    case 10:
        sub_021fd8f4(0, 0x10, 0);
        sub_0204c8ac((o->slot1 << 8) + 0xa00, 0x100, 0x1f);
        sub_0204c1fc();
        o->state++;
        return;
    case 11:
        o->timer = 0;
        o->state = 20;
        return;
    case 20:
        o->timer++;
        v = 0x1f - o->timer / 2;
        sub_0204c8ac((o->slot1 << 8) + 0xa00, 0x100, v);
        sub_0204c1fc();
        if (v > 0) {
            return;
        }
        o->timer = 0;
        o->state++;
        return;
    case 21:
        o->state = 30;
        return;
    case 30:
        sub_0204bfa4(9);
        if (o->backwards) {
            o->lowerText = func_arm9_0207A04C(func_arm9_02079F4C(0xa, o->species1), 0, 0xac, 0xf8, 0x200, 0);
        } else {
            o->lowerText = func_arm9_0207A04C(func_arm9_02079F4C(0, o->species1), 0, 0xac, 0xf8, 0x200, 0);
        }
        o->state++;
        return;
    case 31:
        if (func_arm9_0207A274(o->lowerText) == 0) {
            return;
        }
        o->state++;
        return;
    case 32:
        o->state = 40;
        return;
    case 40:
        o->timer = 0;
        o->state++;
        return;
    case 41:
        o->timer++;
        v = o->timer / 3;
        sub_0204c8ac((o->slot1 << 8) + 0xa00, 0x100, v);
        sub_0204c8ac(0x100, 0x100, v);
        sub_0204c1fc();
        if (v < 0x1f) {
            return;
        }
        o->timer = 0;
        o->state++;
        return;
    case 42:
        sub_02074cd4(b.v[o->stage], c.v[o->stage], -1);
        o->wait = 0;
        o->state++;
    case 43:
        o->wait++;
        if (o->wait < 4) {
            return;
        }
        o->wait = 0;
        o->state = 50;
        return;
    case 50:
        func_021FD8BC(0, 0x10, 0);
        o->state++;
        return;
    case 51:
        sub_021fd8f4(1, 0x10, 0);
        sub_0204c8ac((o->slot2 << 8) + 0xa00, 0x100, 0x1f);
        sub_0204c1fc();
        o->state++;
        return;
    case 52:
        o->timer = 0;
        o->state = 60;
        return;
    case 60:
        o->timer++;
        v = 0x1f - o->timer;
        sub_0204c8ac(0x100, 0x100, v);
        sub_0204c1fc();
        if (v > 0) {
            return;
        }
        o->timer = 0;
        o->state++;
        return;
    case 61:
        o->state++;
        return;
    case 62:
        sub_02074d34(z.v[o->stage], a.v[o->stage], -1);
        o->state++;
    case 63:
        if (sub_02075108() != 0) {
            o->state = 65;
        }
        return;
    case 65:
        o->timer++;
        v = 0x1f - o->timer;
        sub_0204c8ac((o->slot2 << 8) + 0xa00, 0x100, v);
        sub_0204c1fc();
        if (v > 0) {
            return;
        }
        o->timer = 0;
        o->state++;
        return;
    case 66:
        o->state = 70;
        return;
    case 70:
        sub_0204bfa4(9);
        if (o->backwards) {
            o->upperText = func_arm9_0207A04C(func_arm9_02079F4C(0xb, o->species2), 0x100, 0, 8, -0x100, 1);
            o->lowerText = func_arm9_0207A04C(func_arm9_02079F4C(0xc, o->species2), 0, 0xac, 0xf8, 0x200, 1);
        } else {
            o->upperText = func_arm9_0207A04C(func_arm9_02079F4C(1, o->species2), 0x100, 0, 8, -0x100, 1);
            o->lowerText = func_arm9_0207A04C(func_arm9_02079F4C(2, o->species2), 0, 0xac, 0xf8, 0x200, 1);
        }
        o->state++;
        return;
    case 71:
        if (func_arm9_0207A274(o->upperText) == 0) {
            return;
        }
        if (func_arm9_0207A274(o->lowerText) != 0) {
            o->state = 80;
        }
        return;
    case 80:
        sub_0204bfa4(9);
        if (o->backwards) {
            o->upperText = func_arm9_0207A04C(func_arm9_02079F4C(0xd, -1), 0x100, 0, 8, -0x100, 1);
        } else {
            o->upperText = func_arm9_0207A04C(func_arm9_02079F4C(3, -1), 0x100, 0, 8, -0x100, 1);
        }
        o->state++;
        return;
    case 81:
        if (func_arm9_0207A274(o->upperText) != 0) {
            o->state = 90;
        }
        return;
    case 90:
        sub_0204cd5c(0, 0x100, 0, 0, 4);
        sub_0204cd5c(0x900, 0x100, 0, 0, 4);
        sub_0204cd5c(0x100, 0x7fd, 0, 0, 4);
        sub_0204cd5c(0xa00, 0x7fd, 0, 0, 4);
        o->state++;
        return;
    case 91:
        if (sub_0204cf78(-1) == 1) {
            return;
        }
        sub_021fd258(0, 0);
        sub_021fd258(1, 0);
        sub_0207ac54(0);
        sub_0207ac54(1);
        sub_0207ac54(2);
        func_arm9_0207A03C();
        sub_020748c8();
        o->state = 100;
        o->timer = 0;
        return;
    case 100:
        o->timer++;
        if (o->timer <= 4) {
            return;
        }
        sub_0204becc(0x1c);
        sub_020823d8(o);
        sub_021fd194();
        return;
    }
}

u8 func_arm9_02078638(void)
{
    return sScenes_02181C38.changeTask == NULL;
}

void func_arm9_02078658(s32 species)
{
    func_arm9_02078664(species);
}

void func_arm9_02078664(s32 species)
{
    ConvertTask *o;
    ConvertWork *work;
    u32 most;

    if (sScenes_02181C38.convertTask != NULL) {
        return;
    }
    func_arm9_02079FF0();
    sub_0202eb88(7);
    o = sub_02082320(func_arm9_02079078, 0x123);
    o->end = func_arm9_020787EC;
    sScenes_02181C38.convertId = sub_020824b8(o);
    sScenes_02181C38.convertTask = o;
    sScenes_02181C38.result = 0;
    work = sub_020c6d68(g_0218EA0C, sizeof(ConvertWork), 4);
    if (work != NULL) {
        sub_020807b4();
    }
    if (sub_0202a5f4() != 0) {
        most = sub_020807f4();
        if (most <= g_0218EA10) {
            most = g_0218EA10;
        }
        g_0218EA10 = most;
    }
    o->work = work;
    sub_0201a154(work, 0, sizeof(ConvertWork));
    o->state = 0;
    o->timer = 0;
    o->wait = 0;
    o->palette = 0;
    o->slot = 1;
    o->species = species;
    o->picture = sub_020306dc(species);
    o->windows[0] = 0xff;
    o->windows[1] = 0xff;
    o->windows[2] = 0xff;
    switch (sub_02030714(species)) {
    case 0:
        o->stage = 4;
        break;
    case 1:
        o->stage = 0;
        break;
    case 2:
        o->stage = 1;
        break;
    case 3:
    case 5:
        o->stage = 2;
        break;
    case 4:
        o->stage = 3;
        break;
    }
    sub_0204e848(0, 1);
    func_arm9_020788B8(o);
    func_arm9_02078B5C();
    func_arm9_02078B7C();
}

void func_arm9_020787EC(void)
{
    sScenes_02181C38.convertId = -1;
    sScenes_02181C38.convertTask = NULL;
}

void func_arm9_02078808(ConvertTask *o)
{
    ConvertWork *work;

    sub_0204d444(o->paletteEffect);
    sub_021fd070(0);
    sub_021fd194();
    sub_0207ac0c();
    sub_0207ac30();
    func_arm9_0207A03C();
    sub_020748c8();
    func_arm9_02078DC0();
    if (o->windows[0] != 0xff) {
        sub_0204f99c(o->windows[0]);
        o->windows[0] = 0xff;
    }
    if (o->windows[1] != 0xff) {
        sub_0204f99c(o->windows[1]);
        o->windows[1] = 0xff;
    }
    if (o->windows[2] != 0xff) {
        sub_0204f99c(o->windows[2]);
        o->windows[2] = 0xff;
    }
    func_arm9_02078B70();
    func_arm9_02078BC4();
    func_arm9_02078918(o);
    work = o->work;
    if (work != NULL) {
        sub_020807cc();
    }
    sub_020c6d28(g_0218EA0C, work);
}

void func_arm9_020788B8(ConvertTask *o)
{
    char *const *files = sub_0205adf0(0x59);

    o->work->bg.paletteFile = sub_02081f10(&o->work->bg.palette, files[0]);
    o->work->bg.charFile = sub_02081e68(&o->work->bg.chars, files[1]);
    o->work->bg.screenFile = sub_02081fb8(&o->work->bg.screen, files[2]);
}

void func_arm9_02078918(ConvertTask *o)
{
    void *file;

    file = o->work->bg.paletteFile;
    if (file != 0) {
        if (file != 0) {
            sub_020807cc();
        }
        sub_020c6d28(g_0218EA0C, file);
        o->work->bg.paletteFile = 0;
    }
    file = o->work->bg.charFile;
    if (file != 0) {
        if (file != 0) {
            sub_020807cc();
        }
        sub_020c6d28(g_0218EA0C, file);
        o->work->bg.charFile = 0;
    }
    file = o->work->bg.screenFile;
    if (file != 0) {
        if (file != 0) {
            sub_020807cc();
        }
        sub_020c6d28(g_0218EA0C, file);
        o->work->bg.screenFile = 0;
    }
}

void func_arm9_020789C4(ConvertTask *o)
{
    VramCopy copy = {0};
    ScreenCopy map = {0};
    CharData *chars;
    PaletteData *palette;
    ScreenData *screen;

    chars = o->work->bg.chars;
    copy.src = chars->data;
    copy.dest = sub_0200233c();
    copy.size = chars->size;
    sub_02049f5c(&copy);
    palette = o->work->bg.palette;
    sub_0204cbb4(0, (u16)(sub_0207e2e4(o->work->bg.paletteFile, palette) >> 1), palette->raw);
    o->paletteEffect = sub_0204d1b0(2, 0xe, 6, 1, 0x2710);
    screen = o->work->bg.screen;
    map.bg = 3;
    map.unk2 = 0;
    map.unk4 = 0;
    map.x = 0;
    map.y = 0;
    map.srcX = 0;
    map.srcY = 0;
    map.width = 0x20;
    map.height = 0x20;
    map.src = screen->data;
    map.srcWidth = 0x20;
    map.srcHeight = 0x20;
    sub_0204a3d0(&map);

    sub_0204b62c(0, 0, 0);
    sub_0204b62c(1, 0, 0);
    sub_0204b62c(2, 0, 0);
    sub_0204b62c(3, 0, 0);
    sub_0204b64c(0, 0, 0);
    sub_0204b64c(1, 0, 0);
    sub_0204b64c(2, 0, 0);
    sub_0204b64c(3, 0, 0);
}

void func_arm9_02078B5C(void)
{
    sub_0206871c(0, 2);
}

void func_arm9_02078B70(void)
{
    sub_020687a0();
}

void func_arm9_02078B7C(void)
{
    sub_0204ef08(2, 1, 0xe);
    sub_0204ef08(1, 2, 0xe);
    sub_0204ef08(4, 3, 0xe);
    sub_0204ef08(5, 4, 0xe);
}

void func_arm9_02078BC4(void)
{
    sub_0204f25c(1);
    sub_0204f25c(2);
    sub_0204f25c(4);
    sub_0204f25c(5);
}

void func_arm9_02078BEC(ConvertTask *o)
{
    DetailParam detail;
    StatusParam status;

    sub_02030d44(o->species, &o->work->digimon);
    o->work->digimon.unk1B = 0xff;
    o->work->digimon.unk1D = 0xff;
    detail.digimon = &o->work->digimon;
    detail.window = o->windows[0];
    detail.h2 = 1;
    detail.h4 = 1;
    detail.hc = 0;
    detail.he = 1;
    detail.h12 = 2;
    detail.h14 = 5;
    detail.h16 = 0;
    detail.h18 = 0;
    detail.h1a = 0;
    detail.h1c = 0;
    detail.h1e = 0;
    detail.h20 = 0;
    detail.h22 = 0;
    detail.h24 = 1;
    detail.h26 = 2;
    detail.h28 = 9;
    sub_020688c0(0, &detail);
    sub_02007528(&status, 0, sizeof(StatusParam));
    status.digimon = &o->work->digimon;
    status.window = o->windows[1];
    status.h2 = 1;
    status.h4 = 5;
    status.h6 = 1;
    status.h8 = 1;
    status.h10 = 3;
    status.h12 = 4;
    status.h14 = 5;
    status.h16 = 6;
    status.h24 = 0;
    status.h26 = 0x7a;
    status.h28 = 2;
    status.h2a = 1;
    status.h22 = 1;
    status.b2c = 0;
    sub_02069768(0, &status);
}

void func_arm9_02078D18(ConvertTask *o)
{
    DigimonData *digimon;

    sub_02032220(&o->work->digimon, o->species);
    digimon = sub_02032b4c(sub_02030c64(o->species));
    sScenes_02181C38.result = digimon->id;
    sub_020075bc(&o->work->digimon, digimon, sizeof(DigimonData));
    digimon->id = sScenes_02181C38.result;
    sub_020330b8(o->species);
    sub_02068ecc(0, &o->work->digimon);
    sub_02068f00(0, 0, 0, 0, 0, 0);
    sub_0206a030(0, &o->work->digimon);
}

void func_arm9_02078DC0(void)
{
    sub_02068e00(0);
    sub_02068ce0(0);
    sub_02069fc8(0);
    sub_02069dc8(0);
}

void func_arm9_02078DE8(s32 species, s32 x, s32 y)
{
    SpeciesCount *p;
    s32 n;

    p = sub_02033c34(species);
    n = p->c;
    sub_0207a7f0(0x253, x, y, 6, 0, 0);
    sub_0207a7f0(0x253, x + 0x16, y, 6, 0, 1);
    sub_0207a7f0(0x253, x + 0x2c, y, 6, 0, 2);
    sub_0207a7f0(0x252, x + 0x42, y, 6, 0, 3);
    sub_0207c078(2, (s8)(n % 10), -1);
    sub_0207c078(1, (s8)((n % 100) / 10), -1);
    sub_0207c078(0, (s8)((n % 1000) / 100), -1);
}

void func_arm9_02078F60(s32 species)
{
    SpeciesCount *p;
    s32 n;

    p = sub_02033c34(species);
    n = p->c - 1;
    if (n < 0) {
        n = 0;
    }
    p->c = n;
    sub_0207c078(2, (s8)(n % 10), -1);
    sub_0207c078(1, (s8)((n % 100) / 10), -1);
    sub_0207c078(0, (s8)((n % 1000) / 100), -1);
}

void func_arm9_02079058(s32 species)
{
    SpeciesCount *p = sub_02033c34(species);

    p->c = 0;
}

void func_arm9_02079078(void)
{
    StageTable z = {0};
    StageTable a = {0x1d, 0x1d, 0x1d, 0x1d, 0x1d};
    StageTable b = {0x1e, 0x1e, 0x1e, 0x1e, 0x1e};
    StageTable c = {0xffff, 0xffff, 0xffff, 0xffff, 0xffff};
    ConvertTask *o;
    s16 v;
    CharInfo *e;

    o = sub_0208245c();
    switch (o->state) {
    case 0:
        sub_0204becc(0x1f);
        func_arm9_020789C4(o);
        o->windows[0] = sub_020687d0(2, 1, 0x10, 7);
        o->windows[1] = sub_020687d0(0, 1, 1, 7);
        o->windows[2] = sub_020687d0(0xf, 1, 6, 0);
        func_arm9_02078DE8(o->species, 0x50, 0x10);
        func_arm9_02078BEC(o);
        sub_020747b4(o->stage, z.v[o->stage], a.v[o->stage], -1);
        sub_021fc63c(0x200, -1);
        o->sprite = sub_0207a944(0xdd, 0x80, 0x56, 0, 0);
        o->spriteImage = sub_0207c2f4(0);
        sub_0207c21c(o->sprite, 0x10);
        e = sub_0208020c(o->picture);
        sub_021fc7d0(o->picture, e->x + 0x80, e->y + 0x88, o->slot, 1, 1, 0, 0, 0);
        o->chr = func_021FD930(1, 0);
        func_arm9_0207A014(5, 0xf);
        sub_0204cca4(0, 0x100, 0, 0, 4);
        sub_0204cca4(0x900, 0x100, 0, 0, 4);
        sub_0204cca4(0x100, 0x7fd, 0, 0, 4);
        sub_0204cca4(0xa00, 0x7fd, 0, 0, 4);
        sub_0204cd00(0, 0x100, 0, 0, 4);
        sub_0204cd00(0x900, 0x100, 0, 0, 4);
        sub_0204cd00(0x100, 0x7fd, 0, 0, 4);
        sub_0204cd00(0xa00, 0x7fd, 0, 0, 4);
        o->state++;
        return;
    case 1:
        if (sub_0204cf78(-1) == 1) {
            return;
        }
        o->wait++;
        if (o->wait < 0x3c) {
            return;
        }
        o->wait = 0;
        o->state = 10;
        return;
    case 10:
        sub_0207c284(o->sprite, 0x10);
        sub_0204c8ac((o->palette << 4) + 0x900, 0x10, 0x1f);
        sub_0204c1fc();
        o->state++;
        return;
    case 11:
        o->timer = 0;
        o->state = 20;
        return;
    case 20:
        o->timer++;
        v = 0x1f - o->timer / 2;
        sub_0204c8ac((o->palette << 4) + 0x900, 0x10, v);
        sub_0204c1fc();
        if (v > 0) {
            return;
        }
        o->timer = 0;
        o->state++;
        return;
    case 21:
        o->state = 30;
        return;
    case 30:
        sub_0204bfa4(9);
        o->upperText = func_arm9_0207A04C(func_arm9_02079F4C(0x14, -1), 0x100, 0, 8, -0x100, 0);
        o->state++;
        return;
    case 31:
        if (func_arm9_0207A274(o->upperText) == 0) {
            return;
        }
        o->state++;
        return;
    case 32:
        o->state = 40;
        return;
    case 40:
        o->timer = 0;
        o->state++;
        return;
    case 41:
        o->timer++;
        v = o->timer / 3;
        sub_0204c8ac((o->palette << 4) + 0x900, 0x10, v);
        sub_0204c8ac(0x100, 0x100, v);
        sub_0204c1fc();
        if (v < 0x1f) {
            return;
        }
        o->timer = 0;
        o->state++;
        return;
    case 42:
        sub_02074cd4(b.v[o->stage], c.v[o->stage], -1);
        o->wait = 0;
        o->state++;
    case 43:
        o->wait++;
        if (o->wait < 4) {
            return;
        }
        o->wait = 0;
        o->state = 50;
        return;
    case 50:
        sub_0207c21c(o->sprite, 0x10);
        o->state++;
        return;
    case 51:
        sub_021fd8f4(1, 0x10, 0);
        sub_0204c8ac((o->slot << 8) + 0xa00, 0x100, 0x1f);
        sub_0204c1fc();
        o->state++;
        return;
    case 52:
        o->timer = 0;
        o->state = 60;
        return;
    case 60:
        o->timer++;
        v = 0x1f - o->timer;
        sub_0204c8ac(0x100, 0x100, v);
        sub_0204c1fc();
        if (v > 0) {
            return;
        }
        o->timer = 0;
        o->state++;
        return;
    case 61:
        o->state++;
        return;
    case 62:
        sub_02074d34(z.v[o->stage], a.v[o->stage], -1);
        o->state++;
    case 63:
        if (sub_02075108() != 0) {
            o->state = 65;
        }
        return;
    case 65:
        o->timer++;
        v = 0x1f - o->timer;
        sub_0204c8ac((o->slot << 8) + 0xa00, 0x100, v);
        sub_0204c1fc();
        if (v > 0) {
            return;
        }
        o->timer = 0;
        o->state++;
        return;
    case 66:
        o->state = 70;
        return;
    case 70:
        sub_0204bfa4(9);
        o->upperText = func_arm9_0207A04C(func_arm9_02079F4C(0x15, o->species), 0x100, 0, 8, -0x100, 1);
        o->lowerText = func_arm9_0207A04C(func_arm9_02079F4C(0x16, o->species), 0, 0xac, 0xf8, 0x200, 1);
        o->state++;
        return;
    case 71:
        if (func_arm9_0207A274(o->upperText) == 0) {
            return;
        }
        if (func_arm9_0207A274(o->lowerText) != 0) {
            o->state = 80;
        }
        return;
    case 80:
        func_arm9_02078F60(o->species);
        sub_0204cdb4(0, 0x100, 0xffff, 0, 0x10);
        sub_0204cdb4(0x900, 0x100, 0xffff, 0, 0x10);
        sub_0204cdb4(0x100, 0x7fd, 0xffff, 0, 0x10);
        sub_0204cdb4(0xa00, 0x7fd, 0xffff, 0, 0x10);
        o->state++;
        return;
    case 81:
        func_arm9_02078F60(o->species);
        if (sub_0204cf8c(-1) == 1) {
            return;
        }
        sub_0204cd00(0, 0x100, 0xffff, 0, 0x10);
        sub_0204cd00(0x900, 0x100, 0xffff, 0, 0x10);
        sub_0204cd00(0x100, 0x7fd, 0xffff, 0, 0x10);
        sub_0204cd00(0xa00, 0x7fd, 0xffff, 0, 0x10);
        o->state++;
        return;
    case 82:
        func_arm9_02078F60(o->species);
        if (sub_0204cf8c(-1) == 1) {
            return;
        }
        sub_0204cdb4(0, 0x100, 0xffff, 0, 0x10);
        sub_0204cdb4(0x900, 0x100, 0xffff, 0, 0x10);
        sub_0204cdb4(0x100, 0x7fd, 0xffff, 0, 0x10);
        sub_0204cdb4(0xa00, 0x7fd, 0xffff, 0, 0x10);
        o->state++;
        return;
    case 83:
        func_arm9_02078F60(o->species);
        if (sub_0204cf8c(-1) == 1) {
            return;
        }
        sub_0204cd00(0, 0x100, 0xffff, 0, 0x10);
        sub_0204cd00(0x900, 0x100, 0xffff, 0, 0x10);
        sub_0204cd00(0x100, 0x7fd, 0xffff, 0, 0x10);
        sub_0204cd00(0xa00, 0x7fd, 0xffff, 0, 0x10);
        o->state++;
        return;
    case 84:
        func_arm9_02078F60(o->species);
        if (sub_0204cf8c(-1) == 1) {
            return;
        }
        sub_0204cdb4(0, 0x100, 0xffff, 0, 1);
        sub_0204cdb4(0x900, 0x100, 0xffff, 0, 1);
        sub_0204cdb4(0x100, 0x7fd, 0xffff, 0, 1);
        sub_0204cdb4(0xa00, 0x7fd, 0xffff, 0, 1);
        o->state++;
        return;
    case 85:
        func_arm9_02078F60(o->species);
        if (sub_0204cf8c(-1) == 1) {
            return;
        }
        if (o->timer++ < 0) {
            return;
        }
        func_arm9_02078D18(o);
        func_arm9_02079058(o->species);
        func_arm9_02078F60(o->species);
        o->timer = 0;
        o->state++;
        return;
    case 86:
        sub_0204cd00(0, 0x100, 0xffff, 0, 2);
        sub_0204cd00(0x900, 0x100, 0xffff, 0, 2);
        sub_0204cd00(0x100, 0x7fd, 0xffff, 0, 2);
        sub_0204cd00(0xa00, 0x7fd, 0xffff, 0, 2);
        o->state++;
        return;
    case 87:
        if (sub_0204cf8c(-1) == 1) {
            return;
        }
        o->state++;
        return;
    case 88:
        if (sub_02080abc() & 1) {
            o->state = 90;
        }
        return;
    case 90:
        sub_0204cd5c(0, 0x100, 0, 0, 4);
        sub_0204cd5c(0x900, 0x100, 0, 0, 4);
        sub_0204cd5c(0x100, 0x7fd, 0, 0, 4);
        sub_0204cd5c(0xa00, 0x7fd, 0, 0, 4);
        sub_0204cdb4(0, 0x100, 0, 0, 4);
        sub_0204cdb4(0x900, 0x100, 0, 0, 4);
        sub_0204cdb4(0x100, 0x7fd, 0, 0, 4);
        sub_0204cdb4(0xa00, 0x7fd, 0, 0, 4);
        o->state++;
        return;
    case 91:
        if (sub_0204cf78(-1) == 1) {
            return;
        }
        func_arm9_02078808(o);
        o->state = 100;
        o->timer = 0;
        return;
    case 100:
        o->timer++;
        if (o->timer <= 4) {
            return;
        }
        sub_0204becc(0x1c);
        sub_020823d8(o);
        return;
    }
}

u32 func_arm9_02079F30(void)
{
    return sScenes_02181C38.convertTask != NULL ? 0 : sScenes_02181C38.result;
}

u16 *func_arm9_02079F4C(s32 message, s32 species)
{
    u16 texts[30] = {
        0x1b, 0x1c, 0x1d, 0x1e, 0, 0, 0, 0, 0, 0,
        0x1f, 0x20, 0x21, 0x22, 0, 0, 0, 0, 0, 0,
        0x23, 0x24, 0x25, 0, 0, 0, 0, 0, 0, 0
    };
    u16 *text = sub_0203df2c(texts[message]);

    if (species != -1) {
        sub_0203db84(0, sub_0203d720(species));
        sub_0203db84(1, sub_0203dd40(sub_02030714(species)));
    }
    return sub_0203c5e8(text);
}

/* 0x02079FF0 */
void func_arm9_02079FF0(void) {
    s32 i = 0;
    do {
        data_02181C50[i] = -1;
        i = i + 1;
    } while (i < 4);
}

/* 0x0207A014 */
void func_arm9_0207A014(s32 slot, s32 priority)
{
    sub_0204edbc(6, slot, priority + 0x10);
    sScenes_02181C38.textPriority = priority;
}

/* 0x0207A03C */
void func_arm9_0207A03C(void)
{
    sub_0204f208(6);
}

/* 0x0207A04C */
s32 func_arm9_0207A04C(u16 *a, s32 b, s16 c, s32 d, s16 e, u8 f)
{
    s32 slot;
    MoveTask *o;
    s32 diff;
    TextObj *p;
    s32 i;
    Split32 W;
    Split32 D;
    Split32 T;
    s32 t;

    slot = 0;
    do {
        if (data_02181C50[slot] == -1) {
            break;
        }
        slot = slot + 1;
    } while (slot < 4);
    if (slot == 4) {
        return -1;
    }
    o = sub_02082320(func_arm9_0207A2C4, 0x123);
    data_02181C50[slot] = sub_020824b8(o);
    o->text = sub_0203c984(a, b, b, sScenes_02181C38.textPriority, 0, 0, 6, 0);
    o->y.w = 0;
    o->y.h.hi = b;
    diff = d - b;
    o->x = c;
    o->target = d;
    o->end2 = e;
    if (diff < 0) {
        diff *= -1;
        o->up = 1;
    } else {
        o->up = 0;
    }
    if (o->up == 0) {
        p = sub_02082478(o->text);
        o->y.h.hi = o->y.h.hi - p->h3c;
        o->target = o->target - p->h3c;
        o->end2 = o->end2 - p->h3c;
        T.w = 0;
        T.h.hi = c;
        sub_0203d14c(o->text, o->y, T);
    }
    i = 0;
    D.w = 0;
    do {
        W.w = 0;
        W.h.hi = i * i;
        D.w += W.w / 16;
        t = D.h.hi;
        if (diff <= t) {
            if (o->up != 0) {
                t = -t;
            } else {
                t = t + p->h3c;
            }
            o->y.h.hi = d - t;
            break;
        }
        i = i - 1;
    } while (i >= -30000);
    o->speed = i;
    o->waitKey = f;
    o->timer = 0;
    return data_02181C50[slot];
}

/* 0x0207A22C */
void func_arm9_0207A22C(s32 h)
{
    s32 i = func_arm9_0207A294(h);
    if (i == -1) {
        return;
    }
    sub_0203d174(((MoveTask *)sub_02082478(h))->text);
    sub_020823e8(h);
    data_02181C50[i] = -1;
}

/* 0x0207A274 */
u8 func_arm9_0207A274(s32 h) {
    s32 r = func_arm9_0207A294(h);
    return r == -1;
}

/* 0x0207A294 */
s32 func_arm9_0207A294(s32 v)
{
    s32 i = 0;
    do {
        if (v == data_02181C50[i]) {
            return i;
        }
        i++;
    } while (i < 4);
    return -1;
}

/* 0x0207A2C4 */
void func_arm9_0207A2C4(void)
{
    MoveTask *o;
    Split32 T;
    Split32 W;
    Split32 U;
    s32 d;

    o = sub_0208245c();
    W.w = 0;
    switch (o->state) {
    case 0:
        T.w = 0;
        T.h.hi = o->speed * o->speed;
        if (o->up != 0) {
            d = -(T.w / 16);
        } else {
            d = T.w / 16;
        }
        o->y.w = o->y.w + d;
        if (o->speed == 0 && o->up != 0) {
            o->state = o->state + 1;
        } else if (o->speed == 0 && o->up == 0) {
            o->state = o->state + 1;
        }
        W.h.hi = o->x;
        sub_0203d14c(o->text, o->y, W);
        o->speed = o->speed + 1;
        return;
    case 1:
        if (o->waitKey != 0) {
            if ((sub_02080abc() & 1) == 0) {
                return;
            }
            o->state = o->state + 1;
            return;
        }
        if (o->timer++ >= 0x3c) {
            o->timer = 0;
            o->state = o->state + 1;
        }
        return;
    case 2:
        U.w = 0;
        U.h.hi = o->speed * o->speed;
        if (o->up != 0) {
            d = -(U.w / 16);
        } else {
            d = U.w / 16;
        }
        o->y.w = o->y.w + d;
        if (o->up != 0 && o->y.h.hi <= o->end2) {
            o->y.h.hi = o->end2;
            o->state = o->state + 1;
        } else if (o->up == 0 && o->y.h.hi >= o->end2) {
            o->y.h.hi = o->end2;
            o->state = o->state + 1;
        }
        W.h.hi = o->x;
        sub_0203d14c(o->text, o->y, W);
        o->speed = o->speed + 1;
        return;
    case 3:
        if (o->timer++ < 0x3c) {
            return;
        }
        func_arm9_0207A22C(sub_020824b8(o));
        return;
    }
}
