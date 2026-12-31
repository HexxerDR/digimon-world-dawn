/* arm9 0x02075124-0x02075C2C, 16 functions: the sprite lists and affine sets of both screens.
 * Written by hand from src\arm9\func_<ADDR>.c; functions are in ROM order.
 * No compiler flag. All 16 match, with all own data (lw). */
#include "types.h"
#include "nitro_hwreg.h"
#include "shared/arm9_args.h"
#include "shared/arm9_game.h"
#include "shared/arm9_game_b.h"
#include "shared/arm9_game_c.h"
#include "shared/arm9_game_d.h"
#include "shared/arm9_game_e.h"
#include "shared/arm9_game_f.h"
#include "shared/arm9_game_g.h"
#include "shared/arm9_lib.h"
#include "shared/arm9_lib_b.h"
#include "shared/arm9_lib_c.h"
#include "shared/arm9_lib_d.h"
#include "shared/arm9_lib_e.h"
#include "shared/arm9_lib_f.h"
#include "shared/arm9_lib_g.h"
#include "shared/globals.h"
#include "shared/globals_b.h"
#include "shared/globals_c.h"
#include "shared/globals_d.h"
#include "shared/globals_e.h"
#include "shared/globals_f.h"
#include "shared/globals_g.h"
#include "shared/overlays.h"
#include "shared/structs.h"
#include "shared/structs_b.h"
#include "shared/structs_c.h"
#include "shared/structs_e.h"

/* one hardware sprite entry */
typedef struct {
    u32 y : 8;
    u32 pad : 8;
    u32 x : 9;
    u32 rest : 7;
    u16 attr2;
    s16 affine;
} Oam;

/* one affine set */
typedef struct {
    s16 h0;
    s16 h2;
    s16 h4;
    s16 h6;
} Affine;

/* request of 02049F5C */
typedef struct {
    s32 w0;
    void *w4;
    s32 w8;
    s32 wc;
    s32 w10;
    s16 h14;
    s16 h16;
} CopyRequest;

/* the parameters of one affine set */
typedef struct {
    u8 pad0[2];
    u16 h2;
    s32 w4;
    s32 w8;
} AffineParam;

typedef struct {
    u8 pad0[0x10];
    void (*end)(void);
} TaskHead;


void func_arm9_02075124(void);
void func_arm9_0207524C(void);
void func_arm9_020752F8(Oam *p, u16 val);
void func_arm9_020754A4(Oam *p, u16 val);
void func_arm9_02075650(void);
void func_arm9_020756EC(void);
void func_arm9_0207578C(void);
void func_arm9_0207582C(void);
void func_arm9_020758CC(u8 index, u8 angle);
void func_arm9_02075928(u8 index, u8 angle);
void func_arm9_02075984(u8 idx, s16 a, s16 b, u8 k);
void func_arm9_02075A28(u8 idx, s16 a, s16 b, u8 k);
s32 func_arm9_02075ACC(AffineParam *p);
s32 func_arm9_02075B30(AffineParam *p);
s32 func_arm9_02075B94(u16 *p);
s32 func_arm9_02075BE0(u16 *p);

static Oam g_arm9_02181808[0x80];       /* main screen, sprites */
static Oam g_arm9_02181408[0x80];       /* sub screen, sprites */
static u16 g_arm9_02181308[0x80];       /* sub screen, priorities */
static Affine g_arm9_02181208[0x20];    /* sub screen, affine sets */
static Affine g_arm9_02181108[0x20];    /* main screen, affine sets */
static u16 g_arm9_02181008[0x80];       /* main screen, priorities */
/* the next free entries: four variables, as in Digimon World DS. The ROM reaches all four from 02181004, which the compiler does
 * for variables with a start value; as one array s8[4], 020752F8 is 13 words off */
static s8 g_arm9_02181006 = 0;          /* sub screen, affine sets */
static s8 g_arm9_02181005 = 0;          /* sub screen, sprites */
static s8 g_arm9_02181004 = 0;          /* main screen, affine sets */
static s8 g_arm9_02181007 = 0;          /* main screen, sprites */

/* 0x02075124 */
void func_arm9_02075124(void)
{
    ((TaskHead *)sub_02082320(func_arm9_02075650, 0xf001))->end = 0;
    ((TaskHead *)sub_02082320(func_arm9_020756EC, 0xf001))->end = 0;
    ((TaskHead *)sub_02082320(func_arm9_0207524C, 0x101))->end = 0;
    g_arm9_02181007 = 0x7f;
    g_arm9_02181004 = 0x1f;
    __clear(g_arm9_02181808, 0x400);
    sub_0201a154(g_arm9_02181108, 0, 0x100);
    sub_02007444(0xff, g_arm9_02181008, 0x100);
    g_arm9_02181005 = 0x7f;
    g_arm9_02181006 = 0x1f;
    __clear(g_arm9_02181408, 0x400);
    sub_0201a154(g_arm9_02181208, 0, 0x100);
    sub_02007444(0xff, g_arm9_02181308, 0x100);
}

/* 0x0207524C */
void func_arm9_0207524C(void)
{
    sub_02007478(0xc0, g_arm9_02181808, 0x400);
    sub_02007444(0xff, g_arm9_02181008, 0x100);
    sub_0201a154(g_arm9_02181108, 0, 0x100);
    g_arm9_02181007 = 0x7f;
    g_arm9_02181004 = 0x1f;
    sub_02007478(0xc0, g_arm9_02181408, 0x400);
    sub_02007444(0xff, g_arm9_02181308, 0x100);
    sub_0201a154(g_arm9_02181208, 0, 0x100);
    g_arm9_02181005 = 0x7f;
    g_arm9_02181006 = 0x1f;
}

/* 0x020752F8 */
void func_arm9_020752F8(Oam *p, u16 val)
{
    s32 w;
    s32 h;
    s32 idx;
    u32 key;

    idx = g_arm9_02181007;
    if (idx < 0) {
        return;
    }
    key = *(u32 *)p & 0xc000c000;
    switch (key) {
    case 0xC0004000:
        w = 0x40;
        h = 0x20;
        break;
    case 0x00008000:
        w = 8;
        h = 0x10;
        break;
    case 0x40008000:
        w = 8;
        h = 0x20;
        break;
    case 0x80008000:
        w = 0x10;
        h = 0x20;
        break;
    case 0x00000000:
        w = 8;
        h = 8;
        break;
    case 0x00004000:
        w = 0x10;
        h = 8;
        break;
    case 0x40000000:
        w = 0x10;
        h = 0x10;
        break;
    case 0x40004000:
        w = 0x20;
        h = 8;
        break;
    case 0x80000000:
        w = 0x20;
        h = 0x20;
        break;
    case 0x80004000:
        w = 0x20;
        h = 0x10;
        break;
    case 0xC0000000:
        w = 0x40;
        h = 0x40;
        break;
    case 0xC0008000:
        w = 0x20;
        h = 0x40;
        break;
    }
    if (p->x >= 0x100 && p->x + w <= 0x200) {
        return;
    }
    if (p->y >= 0xc0 && p->y + h <= 0x100) {
        return;
    }
    g_arm9_02181008[idx] = val;
    g_arm9_02181808[idx] = *p;
    g_arm9_02181007--;
    func_arm9_0207578C();
}

/* 0x020754A4 */
void func_arm9_020754A4(Oam *p, u16 val)
{
    s32 w;
    s32 h;
    s32 idx;
    u32 key;

    idx = g_arm9_02181005;
    if (idx < 0) {
        return;
    }
    key = *(u32 *)p & 0xc000c000;
    switch (key) {
    case 0xC0004000:
        w = 0x40;
        h = 0x20;
        break;
    case 0x00008000:
        w = 8;
        h = 0x10;
        break;
    case 0x40008000:
        w = 8;
        h = 0x20;
        break;
    case 0x80008000:
        w = 0x10;
        h = 0x20;
        break;
    case 0x00000000:
        w = 8;
        h = 8;
        break;
    case 0x00004000:
        w = 0x10;
        h = 8;
        break;
    case 0x40000000:
        w = 0x10;
        h = 0x10;
        break;
    case 0x40004000:
        w = 0x20;
        h = 8;
        break;
    case 0x80000000:
        w = 0x20;
        h = 0x20;
        break;
    case 0x80004000:
        w = 0x20;
        h = 0x10;
        break;
    case 0xC0000000:
        w = 0x40;
        h = 0x40;
        break;
    case 0xC0008000:
        w = 0x20;
        h = 0x40;
        break;
    }
    if (p->x >= 0x100 && p->x + w <= 0x200) {
        return;
    }
    if (p->y >= 0xc0 && p->y + h <= 0x100) {
        return;
    }
    g_arm9_02181308[idx] = val;
    g_arm9_02181408[idx] = *p;
    g_arm9_02181005--;
    func_arm9_0207582C();
}

/* 0x02075650 */
void func_arm9_02075650(void)
{
    s32 i;
    s32 j;
    j = 0;
    i = j;
    for (; i < 0x20; i++) {
        s16 t0 = g_arm9_02181108[i].h0;
        s16 t1 = g_arm9_02181108[i].h2;
        s16 t2 = g_arm9_02181108[i].h4;
        s16 t3 = g_arm9_02181108[i].h6;
        g_arm9_02181808[j].affine = t0;
        g_arm9_02181808[j + 1].affine = t1;
        g_arm9_02181808[j + 2].affine = t2;
        g_arm9_02181808[j + 3].affine = t3;
        j += 4;
    }
    {
        CopyRequest b = {0};
        b.w4 = g_arm9_02181808;
        b.w8 = 0x7000000;
        b.h14 = 0x400;
        sub_02049f5c(&b);
    }
}

/* 0x020756EC */
void func_arm9_020756EC(void)
{
    s32 i;
    s32 j;
    j = 0;
    i = j;
    for (; i < 0x20; i++) {
        s16 t0 = g_arm9_02181208[i].h0;
        s16 t1 = g_arm9_02181208[i].h2;
        s16 t2 = g_arm9_02181208[i].h4;
        s16 t3 = g_arm9_02181208[i].h6;
        g_arm9_02181408[j].affine = t0;
        g_arm9_02181408[j + 1].affine = t1;
        g_arm9_02181408[j + 2].affine = t2;
        g_arm9_02181408[j + 3].affine = t3;
        j += 4;
    }
    {
        CopyRequest b = {0};
        b.w4 = g_arm9_02181408;
        b.w8 = 0x7000400;
        b.h14 = 0x400;
        sub_02049f5c(&b);
    }
}

/* 0x0207578C */
void func_arm9_0207578C(void)
{
    s16 i = g_arm9_02181007 + 1;

    while (i < 0x7f) {
        u16 b = g_arm9_02181008[i + 1];
        u16 a = g_arm9_02181008[i];
        if (a > b) {
            Oam t;
            g_arm9_02181008[i] = b;
            g_arm9_02181008[i + 1] = a;
            t = g_arm9_02181808[i];
            g_arm9_02181808[i] = g_arm9_02181808[i + 1];
            g_arm9_02181808[i + 1] = t;
        }
        i = i + 1;
    }
}

/* 0x0207582C */
void func_arm9_0207582C(void)
{
    s16 i = g_arm9_02181005 + 1;

    while (i < 0x7f) {
        u16 b = g_arm9_02181308[i + 1];
        u16 a = g_arm9_02181308[i];
        if (a > b) {
            Oam t;
            g_arm9_02181308[i] = b;
            g_arm9_02181308[i + 1] = a;
            t = g_arm9_02181408[i];
            g_arm9_02181408[i] = g_arm9_02181408[i + 1];
            g_arm9_02181408[i + 1] = t;
        }
        i = i + 1;
    }
}

/* 0x020758CC */
void func_arm9_020758CC(u8 index, u8 angle)
{
    g_arm9_02181108[index].h6 = data_02100B08[angle];
    g_arm9_02181108[index].h0 = g_arm9_02181108[index].h6;
    g_arm9_02181108[index].h4 = data_02100D08[angle];
    g_arm9_02181108[index].h2 = -data_02100D08[angle];
}

/* 0x02075928 */
void func_arm9_02075928(u8 index, u8 angle)
{
    g_arm9_02181208[index].h6 = data_02100B08[angle];
    g_arm9_02181208[index].h0 = g_arm9_02181208[index].h6;
    g_arm9_02181208[index].h4 = data_02100D08[angle];
    g_arm9_02181208[index].h2 = -data_02100D08[angle];
}

/* 0x02075984 */
void func_arm9_02075984(u8 idx, s16 a, s16 b, u8 k)
{
    s32 s = data_02100B08[k] << 8;
    s32 c = data_02100D08[k] << 8;

    g_arm9_02181108[idx].h0 = s / a;
    g_arm9_02181108[idx].h4 = -c / b;
    g_arm9_02181108[idx].h2 = c / a;
    g_arm9_02181108[idx].h6 = s / b;
}

/* 0x02075A28 */
void func_arm9_02075A28(u8 idx, s16 a, s16 b, u8 k)
{
    s32 s = data_02100B08[k] << 8;
    s32 c = data_02100D08[k] << 8;

    g_arm9_02181208[idx].h0 = s / a;
    g_arm9_02181208[idx].h4 = -c / b;
    g_arm9_02181208[idx].h2 = c / a;
    g_arm9_02181208[idx].h6 = s / b;
}

/* 0x02075ACC */
s32 func_arm9_02075ACC(AffineParam *p)
{
    s8 c = g_arm9_02181004;
    func_arm9_02075984(c, p->w4 >> 4, p->w8 >> 4, p->h2 >> 8);
    g_arm9_02181004 = g_arm9_02181004 - 1;
    if (g_arm9_02181004 < 0) {
        g_arm9_02181004 = 0;
    }
    return c;
}

/* 0x02075B30 */
s32 func_arm9_02075B30(AffineParam *p)
{
    s8 c = g_arm9_02181006;
    func_arm9_02075A28(c, p->w4 >> 4, p->w8 >> 4, p->h2 >> 8);
    g_arm9_02181006 = g_arm9_02181006 - 1;
    if (g_arm9_02181006 < 0) {
        g_arm9_02181006 = 0;
    }
    return c;
}

/* 0x02075B94 */
s32 func_arm9_02075B94(u16 *p)
{
    s8 c = g_arm9_02181004;

    func_arm9_020758CC(c, p[1] >> 8);
    g_arm9_02181004 = g_arm9_02181004 - 1;
    if (g_arm9_02181004 < 0) {
        g_arm9_02181004 = 0;
    }
    return c;
}

/* 0x02075BE0 */
s32 func_arm9_02075BE0(u16 *p)
{
    s8 c = g_arm9_02181006;
    func_arm9_02075928(c, p[1] >> 8);
    g_arm9_02181006 = g_arm9_02181006 - 1;
    if (g_arm9_02181006 < 0) {
        g_arm9_02181006 = 0;
    }
    return c;
}
