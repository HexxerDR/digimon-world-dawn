/* Overlay 11, one source file: ov11_022a4ca0, 56 functions 0x022A4CA0-0x022A9118, .rodata
 * 0x022A9118-0x022A91B8, .bss 0x022A91C0. Built without -ipa file. check_file.py: CLEAN. */
#include "types.h"
#include "nitro_hwreg.h"
#include "shared/arm9_lib.h"
#include "shared/arm9_game.h"
#include "shared/overlays.h"
#include "shared/globals.h"
#include "shared/arm9_args.h"

typedef struct {
    u8 kind;
    u8 pad;
    u16 f2;
    u16 f4;
    u16 f6;
} Ov11Msg;
typedef struct {
    u8 kind;
    u8 mode;
} Ov11Msg2;
typedef struct { u8 p0[2]; s16 f2; u8 p4[2]; s16 f6; s16 f8; u8 pa[2]; s16 fc; } Sel;
typedef struct { u8 p0[0xc]; s16 fc; } Cfg;
typedef struct {
    void *f0, *f4, *f8; s32 fc, f10, f14; void *f18, *f1c, *f20; s32 f24, f28, f2c; u8 p30[0x30];
    void *f60, *f64, *f68; s32 f6c, f70, f74; u16 **f78; u16 *f7c; u8 p80[0x140]; /* 0x80: the 8 lines of the first list */
    u16 lists[5][0x30a]; /* 0x1c0: id lists of 0x614 bytes (022A8F1C); f7c points to the one shown */
    u16 *rows[8]; /* 0x2024: texts, set by 022A8E78 */
    u16 rowIds[8]; /* 0x2044: 0 to 7 */
    u8 p2054[0x140]; /* 0x2054: the 8 lines of the second list */
} Sub;
typedef struct { u8 p0[0x20]; s32 f20; u8 p24[4]; Sub *f28; Cfg *f2c; Sel *f30; u8 p34[4]; s32 f38; u8 p3c[4]; s32 f40; u8 p44[4]; s32 f48; s32 f4c; } Obj;
typedef struct Point022A67C4 {
    s16 x;
    s16 y;
    u8 pad4[4];
    s16 angle;          /* 0x08 */
} Point022A67C4;
typedef struct Ring022A67C4 {
    u8 pad0[0x2C];
    Point022A67C4 *point;   /* 0x2C */
    u8 pad30[0x48];
    s32 sprites[4];     /* 0x78 */
} Ring022A67C4;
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
} VCopy022A6FE4;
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
} SCopy022A6FE4;
typedef struct {
    u8 pad0[0xc];
    void *raw;
} Pal022A6FE4;
typedef struct {
    u8 pad0[0x10];
    u32 size;
    void *data;
} Chars022A6FE4;
typedef struct {
    u8 pad0[0xc];
    u16 data[1];
} Screen022A6FE4;
/* DWDS struct BgGraphics */
typedef struct {
    void *paletteFile;
    s32 charFile;
    s32 screenFile;
    Pal022A6FE4 *palette;
    Chars022A6FE4 *chars;
    Screen022A6FE4 *screen;
} Gfx022A6FE4;
typedef struct {
    u8 pad0[0x28];
    Gfx022A6FE4 *gfx;
    u8 pad2c[0xa0 - 0x2c];
    s32 wa0;
    s32 wa4;
} Obj022A6FE4;
typedef struct {
    u16 **f0; u16 *f4; u8 f8; u8 f9; u16 fa; u16 fc; s16 fe; u16 f10; u16 f12; const s16 *f14; u16 f18; u16 f1a; u16 f1c;
    u8 p1e[2]; void *f20; u8 f24; u8 z[8];
} Q;
typedef struct {
    u8 f0; u8 p1; u16 f2; u16 f4; u16 f6; u16 f8; u8 pa[2]; s32 fc;
    u16 f10; u16 f12; u16 f14; u16 f16; u8 p18[0xa]; u16 f22; u16 f24; u16 f26; u16 f28; u16 f2a; u8 f2c;
} S022A7AC4;
typedef struct {
    s32 f0; s16 f4; u8 p6[4]; s16 fa; s16 fc; u8 pe[4]; s16 f12; s16 f14; u8 p16[6]; u8 *f1c; u8 *f20;
} S022A7D24;
typedef struct { u8 p0[0x7c]; s16 *f7c; } Inner;
/* The same object as Obj, seen by 022A80E0: it reads f28->f7c as s16 *, the other bodies store and pass it as u16 *. */
typedef struct { u8 p0[0x20]; s32 f20; u8 p24[4]; Inner *f28; u8 p2c[4]; Sel *f30; u8 p34[4]; s32 f38; } Obj022A80E0;
typedef struct { u32 lo : 20; u32 key : 10; u32 hi : 2; } KeyWord;

void func_ov11_022A8E78(u16 **out, u16 *src, s32 idx);

/* These take the object as void *; the callers hold it as u8 *. */
void func_ov11_022A64E4(void *p);
void func_ov11_022A67C4(void *p);
void func_ov11_022A6CE8(void *p);
void func_ov11_022A6FE4(void *p);
void func_ov11_022A77E0(void *p);

u8 func_ov11_022A4CA0(void);
void func_ov11_022A4CC0(u8 *obj);
void func_ov11_022A4E14(u8 *obj);
void func_ov11_022A4EE0(void);
void func_ov11_022A52FC(void);
void func_ov11_022A5218(void);
void func_ov11_022A6DF0(u8 *obj);
void func_ov11_022A7300(void);
void func_ov11_022A73A8(void);
void func_ov11_022A73D4(void);
void func_ov11_022A73E8(void);
void func_ov11_022A7460(void);
s32 func_ov11_022A74A0(s32 a0, s32 a1);
s32 func_ov11_022A7500(s32 a0, s32 a1);
s32 func_ov11_022A756C(s32 a0, s32 a1);
void func_ov11_022A75D8(u8 *obj, u8 flag);
void func_ov11_022A76AC(u8 *obj);
void func_ov11_022A7704(u8 *obj);
void func_ov11_022A7720(u8 *obj);
void func_ov11_022A77BC(u8 *obj);
void func_ov11_022A7A64(u8 *obj);
void func_ov11_022A7AC4(u8 *obj);
void func_ov11_022A7B9C(u8 *obj);
void func_ov11_022A7C04(void);
void func_ov11_022A7C1C(u8 *obj);
void func_ov11_022A7D24(u8 *obj);
void func_ov11_022A7E0C(u8 *obj);
void func_ov11_022A7EF4(u8 *obj);
void func_ov11_022A7F40(u8 *obj);
void func_ov11_022A7F8C(u8 *obj);
void func_ov11_022A7FD8(u8 *obj);
void func_ov11_022A80A8(u8 *obj);
void func_ov11_022A80E0(s32 a, s32 unused, u8 *ps);
void func_ov11_022A8284(u8 *obj);
void func_ov11_022A835C(u8 *obj);
void func_ov11_022A8384(s32 mode, s32 unused, u8 *p);
void func_ov11_022A89DC(u8 *obj);
void func_ov11_022A8A6C(u8 *obj);
void func_ov11_022A8A94(s32 a, s32 unused, u8 *p);
s16 func_ov11_022A8B8C(void);
void func_ov11_022A8BCC(u16 *out);
void func_ov11_022A8C50(u16 *out);
void func_ov11_022A8CEC(u16 *arr);
void func_ov11_022A8DB0(u16 *arr);
void func_ov11_022A8F1C(u16 *a);
void func_ov11_022A8F34(void);
void func_ov11_022A8F50(u8 *obj);
u8 *func_ov11_022A90A4(s32 idx);
void func_ov11_022A90C8(u8 *obj);

/* .rodata; q.f14 of 022A77E0 takes the address of the two 0x20 byte tables. */
const s16 g_022A9118[8] = {24, 112, 88, 32, 136, 112, 88, 32};
const s16 g_022A9128[8] = {168, 0, 16, 16, 168, 144, 16, 16};
const s16 g_022A9138[16] = {2, 1, 2, 3, 2, 5, 2, 7, 2, 9, 2, 11, 2, 13, 2, 15};
const s16 g_022A9158[16] = {11, 1, 11, 3, 11, 5, 11, 7, 11, 9, 11, 11, 11, 13, 11, 15};
const s16 g_022A9178[32] = {
    112, 16, 96, 16, 112, 32, 96, 16, 112, 48, 96, 16, 112, 64, 96, 16,
    112, 80, 96, 16, 112, 96, 96, 16, 112, 112, 96, 16, 112, 128, 96, 16,
};
/* .bss: the task object, 0 = none. */
u8 *g_022A91C0;

/* 0x022A4CA0 */
u8 func_ov11_022A4CA0(void)
{
    return g_022A91C0 == 0;
}

/* 0x022A4CC0 */
void func_ov11_022A4CC0(u8 *obj)
{
    sub_0207ac0c();
    sub_0207ac30();
    sub_021fd070(0);
    sub_021fd070(0x40);
    sub_021fd194();
    func_ov11_022A6DF0(obj);
    func_ov11_022A73D4();
    func_ov11_022A7460();
    if (obj[0x94] != 0xff) {
        sub_0204f99c(obj[0x94]);
        obj[0x94] = 0xff;
    }
    if (obj[0x95] != 0xff) {
        sub_0204f99c(obj[0x95]);
        obj[0x95] = 0xff;
    }
    if (obj[0x96] != 0xff) {
        sub_0204f99c(obj[0x96]);
        obj[0x96] = 0xff;
    }
    if (obj[0x97] != 0xff) {
        sub_0204f99c(obj[0x97]);
        obj[0x97] = 0xff;
    }
    if (obj[0x98] != 0xff) {
        sub_0204f99c(obj[0x98]);
        obj[0x98] = 0xff;
    }
    if (*(s32 *)(obj + 0x3c) != -1) {
        sub_0202b404(*(s32 *)(obj + 0x3c));
        *(s32 *)(obj + 0x3c) = -1;
    }
    sub_02067c30();
    {
        void *r = *(void **)(obj + 0x28);
        if (r != 0) {
            sub_020807cc();
        }
        sub_020c6d28(g_0218EA0C, r);
    }
    {
        void *r = *(void **)(obj + 0x2c);
        if (r != 0) {
            sub_020807cc();
        }
        sub_020c6d28(g_0218EA0C, r);
    }
    {
        void *r = *(void **)(obj + 0x30);
        if (r != 0) {
            sub_020807cc();
        }
        sub_020c6d28(g_0218EA0C, r);
    }
    {
        void *r = *(void **)(obj + 0x34);
        if (r != 0) {
            sub_020807cc();
        }
        sub_020c6d28(g_0218EA0C, r);
    }
}

/* 0x022A4E14 */
void func_ov11_022A4E14(u8 *obj)
{
    sub_0207ac0c();
    sub_0207ac30();
    sub_021fd070(0);
    sub_021fd070(0x40);
    sub_021fd194();
    func_ov11_022A6DF0(obj);
    func_ov11_022A73D4();
    func_ov11_022A7460();
    if (obj[0x94] != 0xff) {
        sub_0204f99c(obj[0x94]);
        obj[0x94] = 0xff;
    }
    if (obj[0x95] != 0xff) {
        sub_0204f99c(obj[0x95]);
        obj[0x95] = 0xff;
    }
    if (obj[0x96] != 0xff) {
        sub_0204f99c(obj[0x96]);
        obj[0x96] = 0xff;
    }
    if (obj[0x97] != 0xff) {
        sub_0204f99c(obj[0x97]);
        obj[0x97] = 0xff;
    }
    if (obj[0x98] != 0xff) {
        sub_0204f99c(obj[0x98]);
        obj[0x98] = 0xff;
    }
    if (*(s32 *)(obj + 0x3c) == -1) {
        return;
    }
    sub_0202b404(*(s32 *)(obj + 0x3c));
    *(s32 *)(obj + 0x3c) = -1;
}

/* 0x022A4EE0 */
void func_ov11_022A4EE0(void)
{
    g_022A91C0 = 0;
}

/* 0x022A4EF4 */
void func_ov11_022A4EF4(void)
{
    u8 *o;
    u8 *p;
    u32 k;

    sub_0202a610(2);
    sub_02081cc4();
    sub_02081cdc();
    sub_02067828();
    sub_0202eb88(8);
    o = sub_02082320(func_ov11_022A52FC, 0x11d);
    g_022A91C0 = o;
    *(s32 *)(o + 0x10) = (s32)&func_ov11_022A4EE0;
    p = sub_020c6d68(g_0218EA0C, 61896, 4);
    if (p != 0) {
        sub_020807b4();
    }
    if (sub_0202a5f4() != 0) {
        u32 v = sub_020807f4();
        if (v <= g_0218EA10) {
            v = g_0218EA10;
        }
        g_0218EA10 = v;
    }
    *(u8 **)(o + 0x28) = p;
    sub_0201a154(p, 0, 0xf1c8);
    func_ov11_022A90C8(o);
    *(s32 *)(*(s32 *)(o + 0x28) + 0x7c) = *(s32 *)(o + 0x28) + 0x13fc;
    func_ov11_022A8BCC((u16 *)(*(s32 *)(o + 0x28) + 0x1c0));
    func_ov11_022A8C50((u16 *)(*(s32 *)(o + 0x28) + 0x7d4));
    func_ov11_022A8CEC((u16 *)(*(s32 *)(o + 0x28) + 0xde8));
    func_ov11_022A8DB0((u16 *)(*(s32 *)(o + 0x28) + 0x13fc));
    func_ov11_022A8F1C((u16 *)(*(s32 *)(o + 0x28) + 0x1a10));
    p = sub_020c6d68(g_0218EA0C, 16, 4);
    if (p != 0) {
        sub_020807b4();
    }
    if (sub_0202a5f4() != 0) {
        u32 v = sub_020807f4();
        if (v <= g_0218EA10) {
            v = g_0218EA10;
        }
        g_0218EA10 = v;
    }
    *(u8 **)(o + 0x2c) = p;
    k = 4;
    do {
        p[0] = 0;
        p[1] = 0;
        p[2] = 0;
        p[3] = 0;
        p += 4;
        k--;
    } while (k != 0);
    *(s16 *)(*(s32 *)(o + 0x2c) + 0xc) = 1;
    p = sub_020c6d68(g_0218EA0C, 14, 4);
    if (p != 0) {
        sub_020807b4();
    }
    if (sub_0202a5f4() != 0) {
        u32 v = sub_020807f4();
        if (v <= g_0218EA10) {
            v = g_0218EA10;
        }
        g_0218EA10 = v;
    }
    *(u8 **)(o + 0x30) = p;
    p[0x0] = 0;
    p[0x1] = 0;
    p[0x2] = 0;
    p[0x3] = 0;
    p[0x4] = 0;
    p[0x5] = 0;
    p[0x6] = 0;
    p[0x7] = 0;
    p[0x8] = 0;
    p[0x9] = 0;
    p[0xa] = 0;
    p[0xb] = 0;
    p[0xc] = 0;
    p[0xd] = 0;
    p = sub_020c6d68(g_0218EA0C, 14, 4);
    if (p != 0) {
        sub_020807b4();
    }
    if (sub_0202a5f4() != 0) {
        u32 v = sub_020807f4();
        if (v <= g_0218EA10) {
            v = g_0218EA10;
        }
        g_0218EA10 = v;
    }
    *(u8 **)(o + 0x34) = p;
    p[0x0] = 0;
    p[0x1] = 0;
    p[0x2] = 0;
    p[0x3] = 0;
    p[0x4] = 0;
    p[0x5] = 0;
    p[0x6] = 0;
    p[0x7] = 0;
    p[0x8] = 0;
    p[0x9] = 0;
    p[0xa] = 0;
    p[0xb] = 0;
    p[0xc] = 0;
    p[0xd] = 0;
    sub_021fc63c(0x200, -1);
    sub_021fc63c(-1, 0x200);
    *(s32 *)(o + 0x20) = -1;
    *(s32 *)(o + 0x38) = -1;
    *(s32 *)(o + 0x3c) = -1;
    *(s32 *)(o + 0x40) = -1;
    *(s32 *)(o + 0x44) = -1;
    o[0x98] = o[0x97] = o[0x96] = o[0x95] = o[0x94] = 0xff;
    o[0x9e] = 0;
    func_ov11_022A6CE8(o);
    sub_0204e82c(2, 1);
    sub_0204e848(2, 1);
    func_ov11_022A73E8();
    func_ov11_022A73A8();
}

/* 0x022A5218 */
void func_ov11_022A5218(void)
{
    u8 *o;

    sub_02081cc4();
    sub_02081cdc();
    sub_0204c19c();
    sub_0204c1b4();
    sub_0202de40();
    sub_0202de5c();
    sub_0202eb88(8);
    o = g_022A91C0;
    *(s32 *)(o + 0x10) = (s32)&func_ov11_022A4EE0;
    func_ov11_022A8DB0((u16 *)(*(s32 *)(o + 0x28) + 0x13fc));
    sub_021fc63c(0x200, -1);
    sub_021fc63c(-1, 0x200);
    *(s32 *)(o + 0x20) = -1;
    *(s32 *)(*(s32 *)(o + 0x28) + 0x7c) = *(s32 *)(o + 0x28) + 0x13fc;
    *(s16 *)(*(s32 *)(o + 0x2c) + 0xc) = 1;
    *(s32 *)(o + 0x38) = -1;
    *(s32 *)(o + 0x3c) = -1;
    *(s32 *)(o + 0x40) = -1;
    *(s32 *)(o + 0x44) = -1;
    o[0x94] = 0xff;
    o[0x95] = 0xff;
    o[0x96] = 0xff;
    o[0x97] = 0xff;
    o[0x98] = 0xff;
    o[0x9e] = 0;
    func_ov11_022A6CE8(o);
    sub_0204e82c(2, 1);
    sub_0204e848(2, 1);
    func_ov11_022A73E8();
    func_ov11_022A73A8();
}

/* State machine: the state is a u16 at self+0x1c. Cases that fall through to the
   common tail (0x022A6470) increment the state first; cases that return do their own
   increment. Full case set from the ROM's dispatch tree (empty state 0x19 waits for a callback). */

#define ST (*(u16 *)(self + 0x1c))
#define OBJ2C (*(u8 **)(self + 0x2c))
#define OBJ28 (*(u8 **)(self + 0x28))
#define OBJ30 (*(u8 **)(self + 0x30))
#define Q8 (*(s16 *)(*(u8 **)(self + 0x34) + 8))
/* 0x022A52FC */
void func_ov11_022A52FC(void)
{
    s32 r4;
    u8 *self;
    s32 r6;

    self = sub_0208245c();

    switch (ST) {
    case 0x0:
        func_ov11_022A6FE4(self);
        *(u16 *)(self + 0x9a) = 0xb0;
        *(u16 *)(self + 0x9c) = 0xa0;
        *(s32 *)(self + 0x74) = sub_0207aaa8(0x247, 0xb0, 0xa0, 0, 0);
        sub_0207d260(*(s32 *)(self + 0x74), 1);
        *(s32 *)(self + 0x78) = sub_0207a944(0x241, 0, 0, 1, 0);
        *(s32 *)(self + 0x7c) = sub_0207a944(0x242, 0, 0, 1, 0);
        *(s32 *)(self + 0x80) = sub_0207a944(0x243, 0, 0, 1, 0);
        *(s32 *)(self + 0x84) = sub_0207a944(0x244, 0, 0, 1, 0);
        sub_0207d260(*(s32 *)(self + 0x78), 2);
        sub_0207d260(*(s32 *)(self + 0x7c), 2);
        sub_0207d260(*(s32 *)(self + 0x80), 2);
        sub_0207d260(*(s32 *)(self + 0x84), 2);
        *(s32 *)(self + 0x58) = sub_0207a944(0x1e9, 0, 0, 6, 0);
        sub_0207d260(*(s32 *)(self + 0x58), 1);
        *(s32 *)(self + 0x88) = sub_0207a944(0x246, 0x4e, 0x5c, 2, 0);
        sub_0207d260(*(s32 *)(self + 0x88), 2);
        *(s32 *)(self + 0x8c) = sub_0207a944(0x245, 0x44, 0x3a, 3, 0);
        sub_0207c21c(*(s32 *)(self + 0x8c), 0x10);
        sub_0207d260(*(s32 *)(self + 0x8c), 2);
        *(s32 *)(self + 0x54) = sub_0207a944(0x16e, 4, 0xc0, 0xf, 0);
        *(u8 *)(self + 0x94) = sub_020687d0(0, 1, -0x10, 3);
        *(u8 *)(self + 0x95) = func_ov11_022A74A0(0x20, 1);
        func_ov11_022A77E0(self);
        func_ov11_022A7AC4(self);
        *(s16 *)(OBJ2C + 0) = -0xd0;
        *(u16 *)(OBJ2C + 2) = 0x2e;
        *(u16 *)(OBJ2C + 4) = 0x64;
        *(u16 *)(OBJ2C + 6) = 0x64;
        *(u16 *)(OBJ2C + 8) = 0x40;
        sub_0202e000(0, 0, 4);
        sub_0202e088(0, 0, 4);
        ST++;
        break;

    case 0x1: {
        Ov11Msg msg;
        if (sub_0204cf44() != 0)
            break;
        msg.kind = *(u8 *)(self + 0x94);
        msg.f2 = 1; msg.f4 = 3; msg.f6 = 1;
        sub_02067cc0(&msg);
        msg.kind = *(u8 *)(self + 0x95);
        msg.f2 = 0xe; msg.f4 = 1; msg.f6 = 1;
        sub_02067cc0(&msg);
        sub_0207445c(0, (s16 *)OBJ2C, -0x60, 6);
        *(u16 *)(OBJ2C + 0xa) = 0;
        *(s16 *)(OBJ2C + 8) = *(s16 *)(OBJ2C + 8) - 0xa0;
        ST++;
        break;
    }

    case 0x2: {
        s32 r0;
        s32 r3;
        r4 = sub_02067db4(*(u8 *)(self + 0x94));
        r6 = sub_02067db4(*(u8 *)(self + 0x95));
        r0 = sub_0207448c(0);
        if (*(s16 *)(OBJ2C + 0xa) <= -0x60) {
            r3 = 1;
        } else {
            *(s16 *)(OBJ2C + 0xa) = *(s16 *)(OBJ2C + 0xa) - 4;
            *(s16 *)(OBJ2C + 8) = *(s16 *)(OBJ2C + 8) - 4;
            r3 = 0;
        }
        if (r4 && r6 && r0 && r3)
            ST++;
        break;
    }

    case 0x3:
        ST++;
        break;

    case 0x4:
        func_ov11_022A7720(self);
        func_ov11_022A7FD8(self);
        func_ov11_022A8284(self);
        func_ov11_022A76AC(self);
        sub_0207c034(*(s32 *)(self + 0x88), 1, 1);
        sub_0207c284(*(s32 *)(self + 0x8c), 0x10);
        ST = 0xa;
        break;

    case 0xa: {
        u8 *p = sub_0207e8e0(*(s32 *)(self + 0x40));
        if (p[0x1e] == 0 && p[0x1f] == 0 && Q8 == 0) {
            if (sub_02080abc() & 0x200)
                Q8 = 1;
            else if (sub_02080abc() & 0x100)
                Q8 = 2;
        }
        switch (Q8) {
        case 1:
            if (sub_0208113c() != 0) {
                Q8 = 0;
                break;
            }
            sub_0207e9d8(*(s32 *)(self + 0x40), 4);
            if (sub_0207e8ec(*(s32 *)(self + 0x40)) % *(s16 *)(p + 0x36) == 0) {
                Q8 = 0;
                p[0x1f] = 1;
            }
            break;
        case 2:
            if (sub_0208113c() != 0) {
                Q8 = 0;
                break;
            }
            sub_0207e9d8(*(s32 *)(self + 0x40), -4);
            if (sub_0207e8ec(*(s32 *)(self + 0x40)) % *(s16 *)(p + 0x36) == 0) {
                Q8 = 0;
                p[0x1f] = 1;
            }
            break;
        }
        if (p[0x1e] != 0 || Q8 != 0) {
            sub_0207c034(*(s32 *)(self + 0x88), 0, 1);
        } else if (p[0x1f] == 1 && sub_0207c0bc(*(s32 *)(self + 0x88)) == 0) {
            sub_0207c034(*(s32 *)(self + 0x88), 1, 1);
        }
        *(s16 *)(OBJ2C + 8) = (s16)sub_0207e8ec(*(s32 *)(self + 0x40));
        *(s16 *)(OBJ30 + 2) = (s16)sub_020778ac(*(s32 *)(self + 0x38));
        sub_0205ffa0(*(s32 *)(self + 0x48), *(s16 *)(OBJ30 + 2));
        if (*(s16 *)(OBJ30 + 2) != *(s16 *)(OBJ30 + 4)) {
            *(s16 *)(OBJ30 + 4) = *(s16 *)(OBJ30 + 2);
            func_ov11_022A8E78((u16 **)(OBJ28 + 0x2024), *(u16 **)(OBJ28 + 0x7c), *(s16 *)(OBJ30 + 2));
            sub_0205ffb8(*(s32 *)(self + 0x4c));
            *(s32 *)(self + 0x20) = (*(s16 **)(OBJ28 + 0x7c))[*(s16 *)(OBJ30 + 2) + *(s16 *)(OBJ30 + 8)];
            func_ov11_022A8F34();
            func_ov11_022A7B9C(self);
        }
        func_ov11_022A64E4(self);
        break;
    }

    case 0x2332:
        sub_0204bfa4(3);
        func_ov11_022A7A64(self);
        func_ov11_022A7C04();
        func_ov11_022A77BC(self);
        func_ov11_022A80A8(self);
        func_ov11_022A835C(self);
        func_ov11_022A7704(self);
        sub_0202e110(0, 0, 4);
        sub_0202e1bc(0, 0, 4);
        ST++;
        break;

    case 0x2333:
        if (sub_0204cf44() == 0)
            ST = 0x384;
        break;

    case 0x3f2: {
        Ov11Msg msg;
        sub_020677e0();
        func_ov11_022A77BC(self);
        func_ov11_022A80A8(self);
        func_ov11_022A835C(self);
        func_ov11_022A7704(self);
        msg.kind = *(u8 *)(self + 0x95);
        msg.f2 = 0x20; msg.f4 = 1; msg.f6 = 2;
        sub_02067cc0(&msg);
        ST++;
        break;
    }

    case 0x3f3:
        if (sub_02067db4(*(u8 *)(self + 0x95)) != 0)
            ST++;
        break;

    case 0x3f4: {
        u8 a = *(u8 *)(self + 0x95);
        if (a != 0xff) {
            sub_0204f99c(a);
            *(u8 *)(self + 0x95) = 0xff;
        }
        func_ov11_022A7A64(self);
        if (sub_0202eafc(0xe6b) == 0) {
            u32 *p = sub_02033c34(*(s32 *)(self + 0x20));
            if (p != 0 && (((*p) << 2) >> 22) < 0x64) {
                sub_0204bfa4(4);
                ST = 0x1784;
            } else if (sub_02032b74() == -1) {
                sub_0204bfa4(4);
                ST = 0x139c;
            } else {
                sub_0204bfa4(1);
                ST = 0x14;
            }
        } else {
            sub_0204bfa4(1);
            ST = 0x14;
        }
        break;
    }

    case 0x139c:
        *(u8 *)(self + 0x96) = func_ov11_022A7500(0x20, 6);
        func_ov11_022A7D24(self);
        ST++;
        break;

    case 0x139d: {
        Ov11Msg msg;
        msg.kind = *(u8 *)(self + 0x96);
        msg.f2 = 3; msg.f4 = 6; msg.f6 = 2;
        sub_02067cc0(&msg);
        ST++;
        break;
    }

    case 0x139e:
        if (sub_02067db4(*(u8 *)(self + 0x96)) != 0) {
            ST++;
            sub_02067670(self + 0x1c, 0x13a0, 2);
        }
        break;

    case 0x139f:
        if ((sub_02080abc() & 1) || sub_0208114c() != 0) {
            sub_020677e0();
            ST++;
        }
        break;

    case 0x13a0: {
        Ov11Msg2 m;
        func_ov11_022A7F40(self);
        m.kind = *(u8 *)(self + 0x96);
        m.mode = 2;
        sub_02067fa8(&m);
        sub_0204bfa4(3);
        ST++;
        break;
    }

    case 0x13a1:
        if (sub_02068024(*(u8 *)(self + 0x96)) != 0)
            ST++;
        break;

    case 0x13a2:
        ST = 0x1e;
        break;

    case 0x1784:
        *(u8 *)(self + 0x96) = func_ov11_022A7500(0x20, 6);
        func_ov11_022A7E0C(self);
        ST++;
        break;

    case 0x1785: {
        Ov11Msg msg;
        msg.kind = *(u8 *)(self + 0x96);
        msg.f2 = 3; msg.f4 = 6; msg.f6 = 2;
        sub_02067cc0(&msg);
        ST++;
        break;
    }

    case 0x1786:
        if (sub_02067db4(*(u8 *)(self + 0x96)) != 0) {
            ST++;
            sub_02067670(self + 0x1c, 0x1788, 2);
        }
        break;

    case 0x1787:
        if ((sub_02080abc() & 1) || sub_0208114c() != 0) {
            sub_020677e0();
            ST++;
        }
        break;

    case 0x1788: {
        Ov11Msg2 m;
        func_ov11_022A7F8C(self);
        m.kind = *(u8 *)(self + 0x96);
        m.mode = 2;
        sub_02067fa8(&m);
        ST++;
        break;
    }

    case 0x1789:
        if (sub_02068024(*(u8 *)(self + 0x96)) != 0)
            ST++;
        break;

    case 0x178a:
        ST = 0x1e;
        break;

    case 0x14:
        *(u8 *)(self + 0x96) = func_ov11_022A7500(0x20, 6);
        *(u8 *)(self + 0x97) = func_ov11_022A756C(0x20, 0xe);
        func_ov11_022A7C1C(self);
        ST++;
        break;

    case 0x15: {
        Ov11Msg msg;
        msg.kind = *(u8 *)(self + 0x96);
        msg.f2 = 3; msg.f4 = 6; msg.f6 = 2;
        sub_02067cc0(&msg);
        msg.kind = *(u8 *)(self + 0x97);
        msg.f2 = 3; msg.f4 = 0xe; msg.f6 = 2;
        sub_02067cc0(&msg);
        ST++;
        break;
    }

    case 0x16: {
        s32 r4 = sub_02067db4(*(u8 *)(self + 0x96));
        s32 r0 = sub_02067db4(*(u8 *)(self + 0x97));
        if (r4 && r0)
            ST++;
        break;
    }

    case 0x17:
        sub_02067670(self + 0x1c, 0x2341, 2);
        func_ov11_022A89DC(self);
        ST = 0x19;
        break;

    case 0x19:
        break;

    case 0x401: {
        Ov11Msg2 m;
        func_ov11_022A7EF4(self);
        func_ov11_022A8A6C(self);
        m.kind = *(u8 *)(self + 0x96);
        m.mode = 2;
        sub_02067fa8(&m);
        m.kind = *(u8 *)(self + 0x97);
        m.mode = 2;
        sub_02067fa8(&m);
        ST++;
        break;
    }

    case 0x402: {
        s32 r4 = sub_02068024(*(u8 *)(self + 0x96));
        s32 r0 = sub_02068024(*(u8 *)(self + 0x97));
        if (r4 && r0)
            ST++;
        break;
    }

    case 0x403:
        ST++;
        break;

    case 0x404:
        ST = 0x64;
        break;

    case 0x2341: {
        Ov11Msg2 m;
        func_ov11_022A7EF4(self);
        func_ov11_022A8A6C(self);
        m.kind = *(u8 *)(self + 0x96);
        m.mode = 2;
        sub_02067fa8(&m);
        m.kind = *(u8 *)(self + 0x97);
        m.mode = 2;
        sub_02067fa8(&m);
        sub_0204bfa4(3);
        ST++;
        break;
    }

    case 0x2342: {
        s32 r4 = sub_02068024(*(u8 *)(self + 0x96));
        s32 r0 = sub_02068024(*(u8 *)(self + 0x97));
        if (r4 && r0)
            ST++;
        break;
    }

    case 0x2343:
        ST = 0x1e;
        break;

    case 0x1e: {
        u8 a = *(u8 *)(self + 0x96);
        if (a != 0xff) {
            sub_0204f99c(a);
            *(u8 *)(self + 0x96) = 0xff;
        }
        {
            u8 b = *(u8 *)(self + 0x97);
            if (b != 0xff) {
                sub_0204f99c(b);
                *(u8 *)(self + 0x97) = 0xff;
            }
        }
        *(u8 *)(self + 0x95) = func_ov11_022A74A0(0x20, 1);
        func_ov11_022A77E0(self);
        ST++;
        break;
    }

    case 0x1f: {
        Ov11Msg msg;
        msg.kind = *(u8 *)(self + 0x95);
        msg.f2 = 0xe; msg.f4 = 1; msg.f6 = 1;
        sub_02067cc0(&msg);
        ST++;
        break;
    }

    case 0x20:
        if (sub_02067db4(*(u8 *)(self + 0x95)) != 0)
            ST++;
        break;

    case 0x21:
        func_ov11_022A7720(self);
        func_ov11_022A7FD8(self);
        func_ov11_022A8284(self);
        func_ov11_022A76AC(self);
        ST = 0xa;
        break;

    case 0x64:
        sub_0202e110(0, 0, 4);
        sub_0202e1bc(0, 0, 4);
        ST++;
        break;

    case 0x65:
        if (sub_0204cf44() != 0)
            break;
        {
            u8 a = *(u8 *)(self + 0x96);
            if (a != 0xff) {
                sub_0204f99c(a);
                *(u8 *)(self + 0x96) = 0xff;
            }
            {
                u8 b = *(u8 *)(self + 0x97);
                if (b != 0xff) {
                    sub_0204f99c(b);
                    *(u8 *)(self + 0x97) = 0xff;
                }
            }
        }
        func_ov11_022A7C04();
        func_ov11_022A4E14(self);
        ST++;
        return;

    case 0x66:
        func_ov11_022A7300();
        ST++;
        return;

    case 0x67:
        sub_02078658(*(s32 *)(self + 0x20));
        ST++;
        return;

    case 0x68: {
        s32 id = sub_02079f30();
        if (id == 0)
            return;
        *(void **)(self + 0x24) = sub_02032ae4(id);
        ST++;
        return;
    }

    case 0x69:
        ST++;
        return;

    case 0x6a:
        sub_02081cc4();
        sub_02081cdc();
        sub_0202eb88(8);
        ST = 0x190;
        return;

    case 0x190:
        sub_0207fc20(*(void **)(self + 0x24));
        ST++;
        return;

    case 0x191:
        if (sub_0207fd5c() != 0)
            ST++;
        return;

    case 0x192:
        func_ov11_022A5218();
        ST = 0;
        return;

    case 0x384:
        ST++;
        return;

    case 0x385:
        func_ov11_022A4CC0(self);
        ST++;
        return;

    case 0x386:
        func_ov11_022A7300();
        sub_020823d8(g_022A91C0);
        g_022A91C0 = 0;
        return;
    }

    {
        u8 *o = OBJ2C;
        s16 r4 = *(s16 *)(o + 8);

        if (r4 < 0)
            r4 += 0x100;
        r4 %= 0x100;
        sub_0205b154(*(s16 *)(o + 0), *(s16 *)(o + 2));
        o = OBJ2C;
        sub_0205b1a4(*(s16 *)(o + 4), *(s16 *)(o + 6));
        sub_0205b1ec((u8)r4);
        *(s16 *)(OBJ2C + 8) = (s16)r4;
        func_ov11_022A8F50(self);
        func_ov11_022A67C4(self);
    }
}

/* 0x022A64E4 */
void func_ov11_022A64E4(void *p)
{
    Obj *obj = p;
    s32 v;

    v = sub_0207ea2c(obj->f40);
    if (v == obj->f2c->fc) {
        return;
    }
    obj->f2c->fc = v;
    switch (obj->f2c->fc) {
    case 0:
        obj->f28->f7c = obj->f28->lists[0];
        sub_02060004(obj->f48, obj->f28->f7c);
        func_ov11_022A8E78(obj->f28->rows, obj->f28->f7c, obj->f30->f2);
        sub_02060004(obj->f4c, obj->f28->rowIds);
        obj->f20 = ((s16 *)obj->f28->f7c)[obj->f30->f2 + obj->f30->f8];
        func_ov11_022A8F34();
        func_ov11_022A7B9C((u8 *)obj);
        break;
    case 3:
        obj->f28->f7c = obj->f28->lists[1];
        sub_02060004(obj->f48, obj->f28->f7c);
        func_ov11_022A8E78(obj->f28->rows, obj->f28->f7c, obj->f30->f2);
        sub_02060004(obj->f4c, obj->f28->rowIds);
        obj->f20 = ((s16 *)obj->f28->f7c)[obj->f30->f2 + obj->f30->f8];
        func_ov11_022A8F34();
        func_ov11_022A7B9C((u8 *)obj);
        break;
    case 2:
        obj->f28->f7c = obj->f28->lists[2];
        sub_02060004(obj->f48, obj->f28->f7c);
        func_ov11_022A8E78(obj->f28->rows, obj->f28->f7c, obj->f30->f2);
        sub_02060004(obj->f4c, obj->f28->rowIds);
        obj->f20 = ((s16 *)obj->f28->f7c)[obj->f30->f2 + obj->f30->f8];
        func_ov11_022A8F34();
        func_ov11_022A7B9C((u8 *)obj);
        break;
    case 1:
        obj->f28->f7c = obj->f28->lists[3];
        sub_02060004(obj->f48, obj->f28->f7c);
        func_ov11_022A8E78(obj->f28->rows, obj->f28->f7c, obj->f30->f2);
        sub_02060004(obj->f4c, obj->f28->rowIds);
        obj->f20 = ((s16 *)obj->f28->f7c)[obj->f30->f2 + obj->f30->f8];
        func_ov11_022A8F34();
        func_ov11_022A7B9C((u8 *)obj);
        break;
    case -1:
        obj->f28->f7c = obj->f28->lists[4];
        sub_02060004(obj->f48, obj->f28->f7c);
        sub_02060004(obj->f4c, obj->f28->lists[4]);
        obj->f20 = ((s16 *)obj->f28->f7c)[obj->f30->f2 + obj->f30->f8];
        func_ov11_022A8F34();
        func_ov11_022A7B9C((u8 *)obj);
    }
    if (obj->f2c->fc != -1) {
        sub_0204bfa4(0xe);
    }
}

/* 0x022A67C4 */
/* Four ring sprites around the point; the same code as ov07 0x0229F820. */
void func_ov11_022A67C4(void *p)
{
    Ring022A67C4 *ring = p;
    s16 a;
    s16 c;
    s16 x;
    s16 y;
    Fx32 sx1;
    Fx32 sy1;
    Fx32 sy4;
    Fx32 sy3;
    Fx32 sy2;
    Fx32 sx4;
    Fx32 sx3;
    Fx32 sx2;

    sub_0207d260(ring->sprites[0], 2);
    a = 0xe0 - ring->point->angle;
    if (a < 0) a += 0x100;
    a %= 256;
    x = (data_02100B08[a] * 0x58) / 256;
    y = (data_02100D08[a] * 0x58) / 256;
    x += ring->point->x + 100;
    y += ring->point->y + 100;
    sub_0207c37c(ring->sprites[0], x, y);
    c = 0x100 - ring->point->angle;
    if (c < 0) c += 0x100;
    c %= 256;
    if (c > 0xc0) {
        sx1.v = sy1.v = ((c - 0xc0) * 0x400) / 2 + 0x8000;
    } else if (c < 0x40) {
        sx1.v = sy1.v = ((0x40 - c) * 0x400) / 2 + 0x8000;
    } else {
        sx1.v = sy1.v = 0x8000;
    }
    sub_0207c414(ring->sprites[0], sx1, sy1);

    sub_0207d260(ring->sprites[1], 2);
    a -= 0x40;
    if (a < 0) a += 0x100;
    a %= 256;
    x = (data_02100B08[a] * 0x58) / 256;
    y = (data_02100D08[a] * 0x58) / 256;
    x += ring->point->x + 100;
    y += ring->point->y + 100;
    sub_0207c37c(ring->sprites[1], x, y);
    c -= 0x40;
    if (c < 0) c += 0x100;
    c %= 256;
    if (c > 0xc0) {
        sx2.v = sy2.v = ((c - 0xc0) * 0x400) / 2 + 0x8000;
    } else if (c < 0x40) {
        sx2.v = sy2.v = ((0x40 - c) * 0x400) / 2 + 0x8000;
    } else {
        sx2.v = sy2.v = 0x8000;
    }
    sub_0207c414(ring->sprites[1], sx2, sy2);

    sub_0207d260(ring->sprites[2], 2);
    a -= 0x40;
    if (a < 0) a += 0x100;
    a %= 256;
    x = (data_02100B08[a] * 0x58) / 256;
    y = (data_02100D08[a] * 0x58) / 256;
    x += ring->point->x + 100;
    y += ring->point->y + 100;
    sub_0207c37c(ring->sprites[2], x, y);
    c -= 0x40;
    if (c < 0) c += 0x100;
    c %= 256;
    if (c > 0xc0) {
        sx3.v = sy3.v = ((c - 0xc0) * 0x400) / 2 + 0x8000;
    } else if (c < 0x40) {
        sx3.v = sy3.v = ((0x40 - c) * 0x400) / 2 + 0x8000;
    } else {
        sx3.v = sy3.v = 0x8000;
    }
    sub_0207c414(ring->sprites[2], sx3, sy3);

    sub_0207d260(ring->sprites[3], 2);
    a -= 0x40;
    if (a < 0) a += 0x100;
    a %= 256;
    x = (data_02100B08[a] * 0x58) / 256;
    y = (data_02100D08[a] * 0x58) / 256;
    x += ring->point->x + 100;
    y += ring->point->y + 100;
    sub_0207c37c(ring->sprites[3], x, y);
    c -= 0x40;
    if (c < 0) c += 0x100;
    c %= 256;
    if (c > 0xc0) {
        sx4.v = sy4.v = ((c - 0xc0) * 0x400) / 2 + 0x8000;
    } else if (c < 0x40) {
        sx4.v = sy4.v = ((0x40 - c) * 0x400) / 2 + 0x8000;
    } else {
        sx4.v = sy4.v = 0x8000;
    }
    sub_0207c414(ring->sprites[3], sx4, sy4);
}

/* 0x022A6CE8 */
void func_ov11_022A6CE8(void *self)
{
    Obj *obj = self;
    char *const *p;

    p = sub_0205adf0(0x59);
    obj->f28->f18 = sub_02081f10(&obj->f28->f24, p[0]);
    obj->f28->f1c = sub_02081e68(&obj->f28->f28, p[1]);
    obj->f28->f20 = sub_02081fb8(&obj->f28->f2c, p[2]);
    p = sub_0205adf0(0x59);
    obj->f28->f0 = sub_02081f10(&obj->f28->fc, p[0]);
    obj->f28->f4 = sub_02081e68(&obj->f28->f10, p[1]);
    obj->f28->f8 = sub_02081fb8(&obj->f28->f14, p[2]);
    p = sub_0205adf0(0x7d);
    obj->f28->f60 = sub_02081f10(&obj->f28->f6c, p[0]);
    obj->f28->f64 = sub_02081e68(&obj->f28->f70, p[1]);
    obj->f28->f68 = sub_02081fb8(&obj->f28->f74, p[2]);
}

/* 0x022A6DF0 */
void func_ov11_022A6DF0(u8 *obj)
{
    void *r;

    sub_0204d444(*(s32 *)(obj + 0xa0));
    sub_0204d430(*(s32 *)(obj + 0xa4));
    r = *(void **)(*(s32 *)(obj + 0x28) + 0x18);
    if (r != 0) {
        if (r != 0) {
            sub_020807cc();
        }
        sub_020c6d28(g_0218EA0C, r);
        *(s32 *)(*(s32 *)(obj + 0x28) + 0x18) = 0;
    }
    r = *(void **)(*(s32 *)(obj + 0x28) + 0x1c);
    if (r != 0) {
        if (r != 0) {
            sub_020807cc();
        }
        sub_020c6d28(g_0218EA0C, r);
        *(s32 *)(*(s32 *)(obj + 0x28) + 0x1c) = 0;
    }
    r = *(void **)(*(s32 *)(obj + 0x28) + 0x20);
    if (r != 0) {
        if (r != 0) {
            sub_020807cc();
        }
        sub_020c6d28(g_0218EA0C, r);
        *(s32 *)(*(s32 *)(obj + 0x28) + 0x20) = 0;
    }
    r = *(void **)(*(s32 *)(obj + 0x28) + 0x0);
    if (r != 0) {
        if (r != 0) {
            sub_020807cc();
        }
        sub_020c6d28(g_0218EA0C, r);
        *(s32 *)(*(s32 *)(obj + 0x28) + 0x0) = 0;
    }
    r = *(void **)(*(s32 *)(obj + 0x28) + 0x4);
    if (r != 0) {
        if (r != 0) {
            sub_020807cc();
        }
        sub_020c6d28(g_0218EA0C, r);
        *(s32 *)(*(s32 *)(obj + 0x28) + 0x4) = 0;
    }
    r = *(void **)(*(s32 *)(obj + 0x28) + 0x8);
    if (r != 0) {
        if (r != 0) {
            sub_020807cc();
        }
        sub_020c6d28(g_0218EA0C, r);
        *(s32 *)(*(s32 *)(obj + 0x28) + 0x8) = 0;
    }
    r = *(void **)(*(s32 *)(obj + 0x28) + 0x60);
    if (r != 0) {
        if (r != 0) {
            sub_020807cc();
        }
        sub_020c6d28(g_0218EA0C, r);
        *(s32 *)(*(s32 *)(obj + 0x28) + 0x60) = 0;
    }
    r = *(void **)(*(s32 *)(obj + 0x28) + 0x64);
    if (r != 0) {
        if (r != 0) {
            sub_020807cc();
        }
        sub_020c6d28(g_0218EA0C, r);
        *(s32 *)(*(s32 *)(obj + 0x28) + 0x64) = 0;
    }
    r = *(void **)(*(s32 *)(obj + 0x28) + 0x68);
    if (r != 0) {
        if (r != 0) {
            sub_020807cc();
        }
        sub_020c6d28(g_0218EA0C, r);
        *(s32 *)(*(s32 *)(obj + 0x28) + 0x68) = 0;
    }
}

/* 0x022A6FE4 */
void func_ov11_022A6FE4(void *p)
{
    Obj022A6FE4 *o = p;
    VCopy022A6FE4 d = {0};
    SCopy022A6FE4 x = {0};
    Chars022A6FE4 *chars;
    Pal022A6FE4 *pal;
    Screen022A6FE4 *scr;
    u32 palSize;

    x.bg = 2;
    x.unk2 = 0;
    x.unk4 = 0;
    x.x = 0;
    x.y = 0;
    x.srcX = 0;
    x.srcY = 0;
    x.width = 0x20;
    x.height = 0x20;
    x.src = 0;
    x.srcWidth = 0x20;
    x.srcHeight = 0x20;
    sub_0204a3a4(&x);

    chars = o->gfx[0].chars;
    d.src = chars->data;
    d.dest = (void *)sub_020024e0();
    d.size = chars->size;
    sub_02049f5c(&d);
    pal = o->gfx[0].palette;
    palSize = sub_0207e2e4(o->gfx[0].paletteFile, pal);
    sub_0204cbb4(0, (u16)(palSize >> 1), pal->raw);
    o->wa0 = sub_0204d1b0(2, 0xe, 6, 1, 0x2710);
    scr = o->gfx[0].screen;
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

    chars = o->gfx[1].chars;
    d.src = chars->data;
    d.dest = (void *)sub_02002500();
    d.size = chars->size;
    sub_02049f5c(&d);
    pal = o->gfx[1].palette;
    palSize = sub_0207e2e4(o->gfx[1].paletteFile, pal);
    sub_0204cba0(0, (u16)(palSize >> 1), pal->raw);
    o->wa4 = sub_0204d180(2, 0xe, 6, 1, 0x2710);
    scr = o->gfx[1].screen;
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

    chars = o->gfx[4].chars;
    d.src = chars->data;
    d.dest = (void *)sub_0200238c();
    d.size = chars->size;
    sub_02049f5c(&d);
    pal = o->gfx[4].palette;
    palSize = sub_0207e2e4(o->gfx[4].paletteFile, pal);
    sub_0204cba0(0x100, (u16)(palSize >> 1), pal->raw);
    scr = o->gfx[4].screen;
    x.bg = 3;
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
    sub_0204b62c(0, 0, 0);
    sub_0204b62c(1, 0, 0);
    sub_0204b62c(2, 0, 0);
    sub_0204b64c(0, 0, 0);
    sub_0204b64c(1, 0, 0);
    sub_0204b64c(2, 0, 0);
    sub_0204b64c(3, 0, 0);
}

/* 0x022A7300 */
void func_ov11_022A7300(void)
{
    sub_020074a4(0, (void *)0x6000000, 0x80000);
    sub_020074a4(0, (void *)0x6400000, 0x40000);
    sub_020074a4(0, (void *)0x7000000, 0x400);
    sub_020014f8();
    sub_020014e4();
    sub_020014c0();
    sub_0200149c();
    reg_G2_BLDCNT = 0;
    sub_020074a4(0, (void *)0x6200000, 0x20000);
    sub_020074a4(0, (void *)0x6600000, 0x20000);
    sub_020074a4(0, (void *)0x7000400, 0x400);
    sub_0200144c();
    sub_02001438();
    sub_02001410();
    sub_020013e8();
    reg_G2S_DB_BLDCNT = 0;
}

/* 0x022A73A8 */
void func_ov11_022A73A8(void)
{
    char *const *v;

    sub_0206871c(1, 2);
    v = sub_0205adf0(0x7b);
    sub_0204e89c(v, 0, -1, 2);
}

/* 0x022A73D4 */
void func_ov11_022A73D4(void)
{
    sub_020687a0();
    sub_0204f4a4(0);
}

/* 0x022A73E8 */
void func_ov11_022A73E8(void)
{
    sub_0204ef08(1, 2, 0xf);
    sub_0204ef08(2, 4, 0xf);
    sub_0204ef08(4, 7, 0xf);
    sub_0204ef08(5, 8, 0xf);
    sub_0204edbc(1, 3, 0xf);
    sub_0204edbc(2, 5, 0xf);
    sub_0204edbc(3, 6, 0xf);
}

/* 0x022A7460 */
void func_ov11_022A7460(void)
{
    sub_0204f25c(1);
    sub_0204f25c(2);
    sub_0204f25c(4);
    sub_0204f25c(5);
    sub_0204f208(1);
    sub_0204f208(2);
    sub_0204f208(3);
}

/* 0x022A74A0 */
s32 func_ov11_022A74A0(s32 a0, s32 a1)
{
    struct {
        u16 f00;
        s32 f04;
        s32 f08;
        u8 f0c;
        s32 f10;
        s32 f14;
        s32 f18;
        s32 f1c;
        u16 f20;
        u16 f22;
        u16 f24;
        u16 f26;
        u16 f28;
        s32 f2c;
    } s;

    s.f00 = 0;
    s.f04 = a0;
    s.f08 = a1;
    s.f0c = 0;
    s.f10 = 0;
    s.f14 = 0;
    s.f18 = 0x12;
    s.f1c = 0x12;
    s.f20 = 0;
    s.f22 = 0;
    s.f24 = 0xffff;
    s.f26 = 0xffff;
    s.f28 = 0xffff;
    s.f2c = 0;
    return sub_0204f510(&s);
}

/* 0x022A7500 */
s32 func_ov11_022A7500(s32 a0, s32 a1)
{
    struct {
        u16 f00;
        s32 f04;
        s32 f08;
        u8 f0c;
        s32 f10;
        s32 f14;
        s32 f18;
        s32 f1c;
        u16 f20;
        u16 f22;
        u16 f24;
        u16 f26;
        u16 f28;
        s32 f2c;
    } s;

    s.f00 = 0;
    s.f04 = a0;
    s.f08 = a1;
    s.f0c = 0;
    s.f10 = 0x11;
    s.f14 = 0x14;
    s.f18 = 0x1a;
    s.f1c = 8;
    s.f20 = 0;
    s.f22 = 0;
    s.f24 = 0xffff;
    s.f26 = 0xffff;
    s.f28 = 0xffff;
    s.f2c = 0;
    return sub_0204f510(&s);
}

/* 0x022A756C */
s32 func_ov11_022A756C(s32 a0, s32 a1)
{
    struct {
        u16 f00;
        s32 f04;
        s32 f08;
        u8 f0c;
        s32 f10;
        s32 f14;
        s32 f18;
        s32 f1c;
        u16 f20;
        u16 f22;
        u16 f24;
        u16 f26;
        u16 f28;
        s32 f2c;
    } s;

    s.f00 = 0;
    s.f04 = a0;
    s.f08 = a1;
    s.f0c = 0;
    s.f10 = 0x11;
    s.f14 = 0x1c;
    s.f18 = 0x1a;
    s.f1c = 4;
    s.f20 = 0;
    s.f22 = 0;
    s.f24 = 0xffff;
    s.f26 = 0xffff;
    s.f28 = 0xffff;
    s.f2c = 0;
    return sub_0204f510(&s);
}

/* 0x022A75D8 */
void func_ov11_022A75D8(u8 *obj, u8 flag)
{
    Rect16 r;
    if (flag == 0) {
        r.x = 0x11;
        r.y = 0x20;
        r.w = 0x1a;
        r.h = 4;
        sub_0204ff5c(obj[0x97], 0, r, 0, 0);
    } else {
        r.x = 0x11;
        r.y = 0x1c;
        r.w = 0x1a;
        r.h = 4;
        sub_0204ff5c(obj[0x97], 0, r, 0, 0);
    }
    sub_0204ff40(obj[0x97]);
}

/* 0x022A76AC */
void func_ov11_022A76AC(u8 *obj)
{
    u16 a[7];
    s32 r;

    a[0] = 4;
    a[1] = 0x92;
    a[2] = 100;
    a[3] = 0x21;
    a[4] = 0x30;
    a[5] = 4;
    a[6] = *(s16 *)(*(u8 **)(obj + 0x2c) + 0xc);
    r = sub_0207e360(a);
    *(s32 *)(obj + 0x40) = r;
}

/* 0x022A7704 */
void func_ov11_022A7704(u8 *obj)
{
    sub_0207e450(*(s32 *)(obj + 0x40));
    *(s32 *)(obj + 0x40) = -1;
}

/* 0x022A7720 */
void func_ov11_022A7720(u8 *obj)
{
    struct {
        u16 f00;
        u16 f02;
        s16 f04;
        u16 f06;
        u16 f08;
        u16 f0a;
        u16 f0c;
        s32 f10;
        u16 f14;
        s16 f16;
    } s;

    *(s32 *)(obj + 0x60) = sub_0207a944(0x15c, 0, 0, 5, 0);
    s.f00 = *(s16 *)(*(u8 **)(obj + 0x30) + 2);
    s.f02 = *(s16 *)(*(u8 **)(obj + 0x30) + 0xc);
    s.f04 = *(s16 *)(*(u8 **)(obj + 0x30) + 6) + *(s16 *)(*(u8 **)(obj + 0x30) + 0xc);
    s.f06 = 0xe8;
    s.f08 = 0x10;
    s.f0a = 0x10;
    s.f0c = 0x80;
    s.f10 = *(s32 *)(obj + 0x60);
    s.f14 = 0;
    s.f16 = -8;
    *(s32 *)(obj + 0x38) = sub_020774a4(0, &s);
}

/* 0x022A77BC */
void func_ov11_022A77BC(u8 *obj)
{
    sub_0207ac54(*(s32 *)(obj + 0x60));
    sub_0207765c(*(s32 *)(obj + 0x38));
    *(s32 *)(obj + 0x38) = -1;
}

/* 0x022A77E0 */
void func_ov11_022A77E0(void *p)
{
    Obj *obj = p;
    Q q;
    s32 i;
    Sel *s;

    if (obj->f28->f78 == 0) {
        obj->f28->f78 = sub_0206006c();
    }
    switch (obj->f2c->fc) {
    case 0:
        obj->f28->f7c = obj->f28->lists[0];
        break;
    case 3:
        obj->f28->f7c = obj->f28->lists[1];
        break;
    case 2:
        obj->f28->f7c = obj->f28->lists[2];
        break;
    case 1:
        obj->f28->f7c = obj->f28->lists[3];
        break;
    case -1:
        obj->f28->f7c = obj->f28->lists[4];
        break;
    }
    obj->f30->fc = 8;
    s = obj->f30;
    s->f6 = func_ov11_022A8B8C() - s->fc;
    q.f8 = 2;
    q.f9 = 9;
    q.fa = 1;
    q.fc = 1;
    q.f0 = obj->f28->f78;
    q.f4 = obj->f28->f7c;
    q.fe = -1;
    q.f10 = obj->f30->fc;
    q.f12 = obj->f30->f6 + obj->f30->fc;
    q.f14 = g_022A9138;
    q.f1c = obj->f30->f2;
    q.f24 = *((u8 *)obj + 0x95);
    q.f18 = 0;
    q.f1a = 0;
    q.f20 = obj->f28->p80;
    for (i = 0; i < 8; i++) {
        q.z[i] = 0;
    }
    obj->f48 = sub_0205fb14(&q);
    func_ov11_022A8E78(obj->f28->rows, obj->f28->f7c, obj->f30->f2);
    for (i = 0; i < 8; i++) {
        obj->f28->rowIds[i] = i;
    }
    q.f8 = 2;
    q.f9 = 5;
    q.fa = 0x91;
    q.fc = 3;
    q.f0 = obj->f28->rows;
    q.f4 = obj->f28->rowIds;
    q.fe = -1;
    q.f10 = 8;
    q.f12 = 8;
    q.f1c = 0;
    q.f14 = g_022A9158;
    q.f24 = *((u8 *)obj + 0x95);
    q.f18 = 0;
    q.f1a = 1;
    q.f20 = obj->f28->p2054;
    for (i = 0; i < 8; i++) {
        q.z[i] = 0;
    }
    obj->f4c = sub_0205fb14(&q);
}

/* 0x022A7A64 */
void func_ov11_022A7A64(u8 *obj)
{
    void *v = *(void **)(*(u8 **)(obj + 0x28) + 0x78);

    if (v != 0) {
        sub_020807cc();
    }
    sub_020c6d28(g_0218EA0C, v);
    *(s32 *)(*(u8 **)(obj + 0x28) + 0x78) = 0;
    sub_0205fc44(*(s32 *)(obj + 0x48));
    *(s32 *)(obj + 0x48) = -1;
    sub_0205fc44(*(s32 *)(obj + 0x4c));
    *(s32 *)(obj + 0x4c) = -1;
}

/* 0x022A7AC4 */
void func_ov11_022A7AC4(u8 *obj)
{
    S022A7AC4 s;

    sub_02007528(&s, 0, 0x30);
    if (*(s32 *)(obj + 0x20) >= 0) {
        sub_02030d44(*(s32 *)(obj + 0x20), *(u8 **)(obj + 0x28) + 0x21bc);
        *(u8 *)(*(s32 *)(obj + 0x28) + 0x21d7) = 0xff;
        *(u8 *)(*(s32 *)(obj + 0x28) + 0x21d9) = 0xff;
    }
    s.fc = (*(s32 *)(obj + 0x20) >= 0) ? *(s32 *)(obj + 0x28) + 0x21bc : 0;
    s.f0 = obj[0x94];
    s.f2 = 1;
    s.f4 = 5;
    s.f6 = 1;
    s.f8 = 1;
    s.f10 = 0;
    s.f12 = 1;
    s.f14 = 2;
    s.f16 = 0xe;
    s.f24 = 2;
    s.f26 = 1;
    s.f28 = 2;
    s.f2a = 1;
    s.f22 = 2;
    s.f2c = 0;
    sub_02069768(0, &s);
}

/* 0x022A7B9C */
void func_ov11_022A7B9C(u8 *obj)
{
    if (*(s32 *)(obj + 0x20) >= 0) {
        sub_02030d44(*(s32 *)(obj + 0x20), *(u8 **)(obj + 0x28) + 0x21bc);
        *(*(u8 **)(obj + 0x28) + 0x21d7) = 0xff;
        *(*(u8 **)(obj + 0x28) + 0x21d9) = 0xff;
    }
    sub_0206a030(0, *(s32 *)(obj + 0x20) >= 0 ? *(u8 **)(obj + 0x28) + 0x21bc : 0);
}

/* 0x022A7C04 */
void func_ov11_022A7C04(void)
{
    sub_02069fc8(0);
    sub_02069dc8(0);
}

/* 0x022A7C1C */
void func_ov11_022A7C1C(u8 *obj)
{
    u8 *base;
    u16 *h;
    S022A7D24 *s;

    base = *(u8 **)(obj + 0x28);
    if (*(s16 *)(base + 0x21a6) != 0 && *(s16 *)(base + 0x21a8) != 0) {
        sub_02051bc4(base + 0x2194);
        sub_0201a154(*(u8 **)(obj + 0x28) + 0x2194, 0, 0x28);
    }
    sub_0203db84(0, sub_0203d720(*(s32 *)(obj + 0x20)));
    h = sub_0203c5e8(sub_0203df2c(0x18));
    sub_020529ac();
    base = *(u8 **)(obj + 0x28);
    s = (S022A7D24 *)(base + 0x2194);
    s->f4 = 2;
    s->fa = 1;
    s->fc = 2;
    s->f12 = 0x17;
    s->f14 = 4;
    s->f1c = sub_0204a05c(0xb80);
    s->f20 = sub_0204a05c(0xb8);
    s->f0 = 0;
    sub_02051330((u8 *)s);
    sub_02052a0c((u8 *)s, h, 0, 0x270f);
    sub_020525b0((u8 *)s, 2, 1, obj[0x96]);
    sub_020529c4();
}

/* 0x022A7D24 */
void func_ov11_022A7D24(u8 *obj)
{
    u8 *base;
    u16 *h;
    S022A7D24 *s;

    base = *(u8 **)(obj + 0x28);
    if (*(s16 *)(base + 0x21a6) != 0 && *(s16 *)(base + 0x21a8) != 0) {
        sub_02051bc4(base + 0x2194);
        sub_0201a154(*(u8 **)(obj + 0x28) + 0x2194, 0, 0x28);
    }
    h = sub_0203df2c(0x19);
    sub_020529ac();
    base = *(u8 **)(obj + 0x28);
    s = (S022A7D24 *)(base + 0x2194);
    s->f4 = 2;
    s->fa = 1;
    s->fc = 2;
    s->f12 = 0x17;
    s->f14 = 4;
    s->f1c = sub_0204a05c(0xb80);
    s->f20 = sub_0204a05c(0xb8);
    s->f0 = 0;
    sub_02051330((u8 *)s);
    sub_02052a0c((u8 *)s, h, 0, 0x270f);
    sub_020525b0((u8 *)s, 2, 1, obj[0x96]);
    sub_020529c4();
}

/* 0x022A7E0C */
void func_ov11_022A7E0C(u8 *obj)
{
    u8 *base;
    u16 *h;
    S022A7D24 *s;

    base = *(u8 **)(obj + 0x28);
    if (*(s16 *)(base + 0x21a6) != 0 && *(s16 *)(base + 0x21a8) != 0) {
        sub_02051bc4(base + 0x2194);
        sub_0201a154(*(u8 **)(obj + 0x28) + 0x2194, 0, 0x28);
    }
    h = sub_0203df2c(0x1a);
    sub_020529ac();
    base = *(u8 **)(obj + 0x28);
    s = (S022A7D24 *)(base + 0x2194);
    s->f4 = 2;
    s->fa = 1;
    s->fc = 2;
    s->f12 = 0x17;
    s->f14 = 4;
    s->f1c = sub_0204a05c(0xb80);
    s->f20 = sub_0204a05c(0xb8);
    s->f0 = 0;
    sub_02051330((u8 *)s);
    sub_02052a0c((u8 *)s, h, 0, 0x270f);
    sub_020525b0((u8 *)s, 2, 1, obj[0x96]);
    sub_020529c4();
}

/* 0x022A7EF4 */
void func_ov11_022A7EF4(u8 *obj)
{
    u8 *base = *(u8 **)(obj + 0x28);

    if (*(s16 *)(base + 0x21a6) != 0 && *(s16 *)(base + 0x21a8) != 0) {
        sub_02051bc4(base + 0x2194);
        sub_0201a154(*(u8 **)(obj + 0x28) + 0x2194, 0, 0x28);
    }
}

/* 0x022A7F40 */
void func_ov11_022A7F40(u8 *obj)
{
    u8 *base = *(u8 **)(obj + 0x28);

    if (*(s16 *)(base + 0x21a6) != 0 && *(s16 *)(base + 0x21a8) != 0) {
        sub_02051bc4(base + 0x2194);
        sub_0201a154(*(u8 **)(obj + 0x28) + 0x2194, 0, 0x28);
    }
}

/* 0x022A7F8C */
void func_ov11_022A7F8C(u8 *obj)
{
    u8 *base = *(u8 **)(obj + 0x28);

    if (*(s16 *)(base + 0x21a6) != 0 && *(s16 *)(base + 0x21a8) != 0) {
        sub_02051bc4(base + 0x2194);
        sub_0201a154(*(u8 **)(obj + 0x28) + 0x2194, 0, 0x28);
    }
}

/* 0x022A7FD8 */
void func_ov11_022A7FD8(u8 *obj)
{
    s32 i;
    s32 j;
    u8 *p;

    *(s32 *)(obj + 0x50) = sub_0202a7c4(0x32, 0, &func_ov11_022A80E0);
    i = 0;
    j = 0;
    do {
        sub_0202b93c(g_022A9128[j], g_022A9128[j + 1], g_022A9128[j + 2], g_022A9128[j + 3], 0,
                     *(s32 *)(obj + 0x50));
        i++;
        j += 4;
    } while (i < 2);
    p = sub_02082478(*(s32 *)(obj + 0x50));
    *(u16 *)(p + 0x50) = 0x20;
    *(u16 *)(p + 0x52) = 0x20;
    *(s32 *)(obj + 0x64) = sub_0207a944(0x161, 0xa8, 0, 4, 0);
    *(s32 *)(obj + 0x68) = sub_0207a944(0x162, 0xa8, 0x90, 4, 0);
}

/* 0x022A80A8 */
void func_ov11_022A80A8(u8 *obj)
{
    if (*(s32 *)(obj + 0x50) != -1) {
        sub_0202b404(*(s32 *)(obj + 0x50));
        *(s32 *)(obj + 0x50) = -1;
    }
    sub_0207ac54(*(s32 *)(obj + 0x64));
    sub_0207ac54(*(s32 *)(obj + 0x68));
}

/* 0x022A80E0 */
void func_ov11_022A80E0(s32 a, s32 unused, u8 *ps)
{
    Obj022A80E0 *o;

    o = (Obj022A80E0 *)g_022A91C0;
    if (sub_02073428(g_022A9128, 2) == 0) {
        return;
    }
    if (a == -1) {
        *(s16 *)(ps + 0x50) = 0x20;
        *(s16 *)(ps + 0x52) = 0x20;
    }
    switch (a) {
    case 0:
        if (o->f30->f2 <= 0) {
            return;
        }
        *(s16 *)(ps + 0x50) = *(s16 *)(ps + 0x50) + 1;
        if (*(s16 *)(ps + 0x50) < *(s16 *)(ps + 0x52)) {
            return;
        }
        o->f30->f2 = o->f30->f2 - 1;
        sub_020778c4(o->f38, o->f30->f2);
        o->f20 = o->f28->f7c[o->f30->f2 + o->f30->f8];
        func_ov11_022A8F34();
        func_ov11_022A7B9C((u8 *)o);
        *(s16 *)(ps + 0x50) = 0;
        *(s16 *)(ps + 0x52) = *(s16 *)(ps + 0x52) - 8;
        if (*(s16 *)(ps + 0x52) < 4) {
            *(s16 *)(ps + 0x52) = 4;
        }
        return;
    case 1:
        if (o->f30->f2 >= o->f30->f6) {
            return;
        }
        *(s16 *)(ps + 0x50) = *(s16 *)(ps + 0x50) + 1;
        if (*(s16 *)(ps + 0x50) < *(s16 *)(ps + 0x52)) {
            return;
        }
        o->f30->f2 = o->f30->f2 + 1;
        sub_020778c4(o->f38, o->f30->f2);
        o->f20 = o->f28->f7c[o->f30->f2 + o->f30->f8];
        func_ov11_022A8F34();
        func_ov11_022A7B9C((u8 *)o);
        *(s16 *)(ps + 0x50) = 0;
        *(s16 *)(ps + 0x52) = *(s16 *)(ps + 0x52) - 8;
        if (*(s16 *)(ps + 0x52) < 4) {
            *(s16 *)(ps + 0x52) = 4;
        }
        return;
    }
}

/* 0x022A8284 */
void func_ov11_022A8284(u8 *obj)
{
    s32 i;
    s32 j;
    u8 *p;

    *(s32 *)(obj + 0x3c) = sub_0202a7c4(0x3a, *(s16 *)(*(s32 *)(obj + 0x30) + 8), &func_ov11_022A8384);
    i = 0;
    j = 0;
    do {
        sub_0202b93c(g_022A9178[j], g_022A9178[j + 1], g_022A9178[j + 2], g_022A9178[j + 3], 0,
                     *(s32 *)(obj + 0x3c));
        i++;
        j += 4;
    } while (i < 8);
    *(s32 *)(obj + 0x20) = ((s16 *)*(s32 *)(*(s32 *)(obj + 0x28) + 0x7c))
        [*(s16 *)(*(s32 *)(obj + 0x30) + 2) + *(s16 *)(*(s32 *)(obj + 0x30) + 8)];
    func_ov11_022A8F34();
    func_ov11_022A7B9C(obj);
    p = sub_02082478(*(s32 *)(obj + 0x3c));
    *(u16 *)(p + 0x50) = 0x20;
    *(u16 *)(p + 0x52) = 0x20;
    *(u16 *)(p + 0x5a) = 0x40;
    *(s16 *)(p + 0x5c) = -4;
    *(u16 *)(p + 0x5e) = 0;
}

/* 0x022A835C */
void func_ov11_022A835C(u8 *obj)
{
    if (*(s32 *)(obj + 0x3c) == -1) {
        return;
    }
    sub_0202b404(*(s32 *)(obj + 0x3c));
    *(s32 *)(obj + 0x3c) = -1;
}

#define G_PT (*(u8 **)(g + 0x30))
#define TABVAL (*(s16 **)(*(u8 **)(g + 0x28) + 0x7c))[*(s16 *)(G_PT + 2) + *(s16 *)(G_PT + 8)]
/* 0x022A8384 */
void func_ov11_022A8384(s32 mode, s32 unused, u8 *p)
{
    s32 i;
    u8 f4;
    s32 v0;
    s32 r5;
    u8 *q;
    u8 *g = g_022A91C0;

    q = sub_0207e8e0(*(s32 *)(g + 0x40));
    v0 = sub_020824b8(p);
    r5 = 0;
    f4 = 0;

    if (sub_0208113c() != 0 || sub_0208115c() != 0) {
        sub_0208118c();
        sub_0208119c();
        if (sub_0208115c() != 0) {
            *(s16 *)(p + 0x5e) = 0;
            q[0x1f] = 1;
        }
        for (i = 0; i < 8; i++) {
            sub_0204c8ac(i + 0x31, 1, 0);
        }
        sub_0204c1fc();
    }

    if (sub_02073428(g_022A9178, 8) == 0) {
        if (sub_0208114c() != 0) {
            *(s16 *)(p + 0x5e) = 1;
        }
    }
    if (*(s16 *)(p + 0x5e) == 1) {
        return;
    }

    if (*(s16 *)(*(u8 **)(g + 0x2c) + 0xc) == -1) {
        for (i = 0; i < 8; i++) {
            sub_0204c8ac(i + 0x31, 1, 0);
        }
        sub_0204c1fc();
        *(s16 *)(p + 0x26) = *(s16 *)(G_PT + 8);
        *(s16 *)(p + 0x28) = *(s16 *)(G_PT + 8);
        return;
    }

    if ((sub_02080abc() & 1) != 0 && sub_0208113c() == 0 && q[0x1e] == 0 && q[0x1f] == 0) {
        if ((s16)*(s32 *)(g + 0x20) < 0) {
            r5 = 1;
        } else {
            f4 = 1;
            *(s16 *)(g + 0x1c) = 0x3f2;
        }
    } else if (sub_0202b828(v0) != 0) {
        if ((s16)*(s32 *)(g + 0x20) < 0) {
            r5 = 1;
        } else {
            f4 = 1;
            *(s16 *)(g + 0x1c) = 0x3f2;
        }
    } else {
        if ((sub_02080abc() & 2) != 0 || sub_020801a8(0, 0xa8, 0x38, 0x10) != 0) {
            *(s16 *)(g + 0x1c) = 0x2332;
        }
    }

    if (mode == -1) {
        *(s16 *)(p + 0x50) = 0x20;
        *(s16 *)(p + 0x52) = 0x20;
    }

    if (*(s16 *)(G_PT + 2) <= 0) {
        sub_0207c21c(*(s32 *)(g + 0x64), 0x10);
    } else {
        sub_0207c284(*(s32 *)(g + 0x64), 0x10);
    }
    if (*(s16 *)(G_PT + 2) >= *(s16 *)(G_PT + 6)) {
        sub_0207c21c(*(s32 *)(g + 0x68), 0x10);
    } else {
        sub_0207c284(*(s32 *)(g + 0x68), 0x10);
    }

    switch (*(s16 *)(G_PT + 8)) {
    case 0:
        if (*(s16 *)(G_PT + 2) > 0) {
            if ((sub_02080aec() & 0x40) != 0 && sub_02073428(g_022A9178, 8) != 1) {
                *(s16 *)(G_PT + 2) -= 1;
                sub_0204bfa4(0);
                sub_020778c4(*(s32 *)(g + 0x38), *(s16 *)(G_PT + 2));
                *(s32 *)(g + 0x20) = TABVAL;
                func_ov11_022A8F34();
                func_ov11_022A7B9C(g);
                r5 = 1;
            }
        }
        break;
    case 7:
        if (*(s16 *)(G_PT + 2) < *(s16 *)(G_PT + 6)) {
            if ((sub_02080aec() & 0x80) != 0 && sub_02073428(g_022A9178, 8) != 1) {
                *(s16 *)(G_PT + 2) += 1;
                sub_0204bfa4(0);
                sub_020778c4(*(s32 *)(g + 0x38), *(s16 *)(G_PT + 2));
                *(s32 *)(g + 0x20) = TABVAL;
                func_ov11_022A8F34();
                func_ov11_022A7B9C(g);
                r5 = 1;
            }
        }
        break;
    }

    if ((sub_02080aec() & 0x20) != 0) {
        if (*(s16 *)(G_PT + 2) > 0) {
            *(s16 *)(G_PT + 2) -= 7;
            if (*(s16 *)(G_PT + 2) <= 0) {
                *(s16 *)(G_PT + 2) = 0;
            }
            sub_0204bfa4(0);
            sub_020778c4(*(s32 *)(g + 0x38), *(s16 *)(G_PT + 2));
            r5 = 1;
        }
    } else if ((sub_02080aec() & 0x10) != 0) {
        if (*(s16 *)(G_PT + 2) < *(s16 *)(G_PT + 6)) {
            *(s16 *)(G_PT + 2) += 7;
            if (*(s16 *)(G_PT + 2) >= *(s16 *)(G_PT + 6)) {
                *(s16 *)(G_PT + 2) = *(s16 *)(G_PT + 6);
            }
            sub_0204bfa4(0);
            sub_020778c4(*(s32 *)(g + 0x38), *(s16 *)(G_PT + 2));
            r5 = 1;
        }
    }

    switch (mode) {
    case 0:
    case 7:
        if (*(s16 *)(G_PT + 8) != mode) {
            *(s16 *)(G_PT + 8) = mode;
            *(s32 *)(g + 0x20) = TABVAL;
            func_ov11_022A8F34();
            func_ov11_022A7B9C(g);
            r5 = 1;
        }
        break;
    case 1:
    case 2:
    case 3:
    case 4:
    case 5:
    case 6:
        *(s16 *)(p + 0x50) = 0x20;
        *(s16 *)(p + 0x52) = 0x20;
        if (*(s16 *)(G_PT + 8) != mode) {
            *(s16 *)(G_PT + 8) = mode;
            *(s32 *)(g + 0x20) = TABVAL;
            func_ov11_022A8F34();
            func_ov11_022A7B9C(g);
            r5 = 1;
        }
        break;
    }

    if (f4 == 1) {
        for (i = 0; i < 8; i++) {
            sub_0204c8ac(i + 0x31, 1, 0);
        }
        sub_0204c1fc();
        return;
    }

    if (r5 == 1) {
        sub_0204bfa4(0);
        *(s16 *)(p + 0x5a) = 0x40;
        *(s16 *)(p + 0x5c) = 0x40 - 0x44;
        for (i = 0; i < 8; i++) {
            if (*(s16 *)(G_PT + 8) == i) {
                sub_0204c8ac(i + 0x31, 1, 8);
            } else {
                sub_0204c8ac(i + 0x31, 1, 0);
            }
        }
        sub_0204c1fc();
        return;
    } else {
        *(s16 *)(p + 0x5a) += *(s16 *)(p + 0x5c);
        if (*(s16 *)(p + 0x5a) < 0) {
            *(s16 *)(p + 0x5a) = 0;
            *(s16 *)(p + 0x5c) *= -1;
        } else if (*(s16 *)(p + 0x5a) > 0x40) {
            *(s16 *)(p + 0x5a) = 0x40;
            *(s16 *)(p + 0x5c) *= -1;
        }
    }

    sub_0204c8ac(*(s16 *)(G_PT + 8) + 0x31, 1, *(s16 *)(p + 0x5a) / 8);
    sub_0204c1fc();
}

/* 0x022A89DC */
void func_ov11_022A89DC(u8 *obj)
{
    s32 i;
    s32 j;
    u8 *p;

    *(s32 *)(obj + 0x44) = sub_0202a7c4(0x32, 1, &func_ov11_022A8A94);
    i = 0;
    j = 0;
    do {
        sub_0202b93c(g_022A9118[j], g_022A9118[j + 1], g_022A9118[j + 2], g_022A9118[j + 3], 0,
                     *(s32 *)(obj + 0x44));
        i++;
        j += 4;
    } while (i < 2);
    p = sub_02082478(*(s32 *)(obj + 0x44));
    *(u16 *)(p + 0x50) = 1;
    *(u16 *)(p + 0x5e) = 0;
}

/* 0x022A8A6C */
void func_ov11_022A8A6C(u8 *obj)
{
    if (*(s32 *)(obj + 0x44) == -1) {
        return;
    }
    sub_0202b404(*(s32 *)(obj + 0x44));
    *(s32 *)(obj + 0x44) = -1;
}

/* 0x022A8A94 */
void func_ov11_022A8A94(s32 a, s32 unused, u8 *p)
{
    s32 changed;
    s32 h;
    u8 *o;

    o = g_022A91C0;
    h = sub_020824b8(p);
    changed = 0;
    switch (a) {
    case 0:
        if (*(s16 *)(p + 0x50) != a) {
            *(s16 *)(p + 0x50) = a;
            changed = 1;
        }
        break;
    case 1:
        if (*(s16 *)(p + 0x50) != a) {
            *(s16 *)(p + 0x50) = a;
            changed = 1;
        }
        break;
    }
    if (changed == 1) {
        func_ov11_022A75D8(o, *(s16 *)(p + 0x50));
    }
    if ((sub_02080abc() & 1) == 0 && sub_0202b828(h) == 0) {
        return;
    }
    switch (*(s16 *)(p + 0x50)) {
    case 0:
        sub_0204bfa4(1);
        sub_020677e0();
        *(s16 *)(o + 0x1c) = 0x401;
        func_021FD994(0, 1, 1, 0x40);
        break;
    case 1:
        sub_0204bfa4(1);
        sub_020677e0();
        *(s16 *)(o + 0x1c) = 0x2341;
        break;
    }
}

/* 0x022A8B8C */
s16 func_ov11_022A8B8C(void)
{
    s32 i; s32 n; i = n = 0; do { u8 *p = func_ov11_022A90A4(i); i++; if (p[0x3b] != 0) { n++; } } while (i < 0x30a); return (s16)n;
}

/* 0x022A8BCC */
void func_ov11_022A8BCC(u16 *out)
{
    s32 i;
    s32 k;
    s32 a;
    s32 b;

    sub_0201a154(out, -1, 0x614);
    k = 0;
    i = 0;
    do {
        if (func_ov11_022A90A4(i)[0x3b] != 0) {
            a = sub_020330f0(i);
            b = sub_020331d4(i);
            if (a != 0 || b != 0) {
                out[k] = (u16)i;
            } else {
                out[k] = 0xfffe;
            }
            k++;
        }
        i++;
    } while (i < 0x30a);
}

/* 0x022A8C50 */
void func_ov11_022A8C50(u16 *out)
{
    s32 cnt;
    s32 *list;
    s32 n;
    s32 k;
    s32 a;
    s32 b;

    sub_0201a154(out, -1, 0x614);
    list = sub_02032e88();
    n = sub_02032e94();
    cnt = 0;
    k = 0;
    if (n > 0) {
        do {
            if (func_ov11_022A90A4(list[k])[0x3b] != 0) {
                a = sub_020330f0(list[k]);
                b = sub_020331d4(list[k]);
                if (a != 0 || b != 0) {
                    out[cnt] = (u16)list[k];
                } else {
                    out[cnt] = 0xfffe;
                }
                cnt++;
            }
            k++;
        } while (k < n);
    }
}

/* 0x022A8CEC */
void func_ov11_022A8CEC(u16 *arr)
{
    s16 i;
    s16 j;
    u16 a;
    u16 b;

    func_ov11_022A8BCC(arr);
    for (i = 0; i < 0x30a; i++) {
        for (j = 0x309; i < j; j--) {
            a = arr[j];
            b = arr[j - 1];
            if ((s16)a >= 0) {
                if ((s16)b < 0) {
                    arr[j] = b;
                    arr[j - 1] = a;
                } else {
                    if (func_ov11_022A90A4(a)[3] < func_ov11_022A90A4(b)[3]) {
                        u16 t = arr[j];
                        arr[j] = arr[j - 1];
                        arr[j - 1] = t;
                    }
                }
            }
        }
    }
}

/* 0x022A8DB0 */
void func_ov11_022A8DB0(u16 *arr)
{
    s16 i;
    s16 j;
    u16 a;
    u16 b;

    func_ov11_022A8BCC(arr);
    for (i = 0; i < 0x30a; i++) {
        for (j = 0x309; i < j; j--) {
            a = arr[j];
            b = arr[j - 1];
            if ((s16)a >= 0) {
                if ((s16)b < 0) {
                    arr[j] = b;
                    arr[j - 1] = a;
                } else {
                    KeyWord *ka = sub_02033c34(a);
                    KeyWord *kb = sub_02033c34(b);
                    if (ka->key > kb->key) {
                        u16 t = arr[j];
                        arr[j] = arr[j - 1];
                        arr[j - 1] = t;
                    }
                }
            }
        }
    }
}

/* 0x022A8E78 */
void func_ov11_022A8E78(u16 **out, u16 *src, s32 idx)
{
    s32 k;
    u16 *p;
    s32 end;
    u16 t;

    end = idx + 8;
    k = 0;
    if (idx < end) {
        do {
            p = (u16 *)sub_0204a05c(10);
            t = src[idx];
            if (((s32)(t << 16) >> 16) >= 0) {
                KeyWord *k = sub_02033c34(t);
                sub_0203d86c(k->key, 3, p, 0);
                p[3] = 0xc;
            } else {
                p[0] = 0;
                p[1] = 0;
                p[2] = 0;
                p[3] = 0;
            }
            idx++;
            p[4] = 0xffff;
            out[k] = p;
            k++;
        } while (idx < end);
    }
}

/* 0x022A8F1C */
void func_ov11_022A8F1C(u16 *a)
{
    sub_0201a154(a, -1, 0x614);
}

/* 0x022A8F34 */
void func_ov11_022A8F34(void)
{
    if (g_022A91C0 != NULL) {
        g_022A91C0[0x9e] = 1;
    }
}

/* 0x022A8F50 */
void func_ov11_022A8F50(u8 *obj)
{
    s16 *r4;
    s16 *q;

    if (*(s32 *)(obj + 0x20) < 0) {
        func_021FD8BC(0, 0x10, 0x40);
        return;
    }
    r4 = sub_0207c338(*(s32 *)(obj + 0x74));
    if (obj[0x9e] == 1 && r4 != 0) {
        obj[0x9e] = 0;
        func_021FCD24(sub_020306dc(*(s32 *)(obj + 0x20)), r4[1], r4[3], 0, 0, 0, 0, 0, 5,
                      *(u16 *)(obj + 0x18), 0, 0x40);
    }
    if (r4 != 0) {
        q = func_021FD930(0, 0x40);
        r4[1] = *(s16 *)(obj + 0x9a);
        r4[3] = *(s16 *)(obj + 0x9c);
        if (q != 0) {
            q[1] = *(s16 *)(obj + 0x9a);
            q[3] = *(s16 *)(obj + 0x9c) - 0x60;
            if (func_021FED14(0, 0x40) != 0) {
                func_021FD994(0, 0, -1, 0x40);
            }
        }
    }
    if (*(s32 *)(obj + 0x20) >= 0) {
        sub_021fd8f4(0, 0x10, 0x40);
    } else {
        func_021FD8BC(0, 0x10, 0x40);
    }
    if (q != 0) {
        sub_021fec18(0, 0, 0x40);
    }
}

/* 0x022A90A4 */
u8 *func_ov11_022A90A4(s32 idx)
{
    return *(u8 **)(g_022A91C0 + 0x28) + 0x2320 + idx * 0x44;
}

/* 0x022A90C8 */
void func_ov11_022A90C8(u8 *obj)
{
    s32 i;
    s32 j;

    i = 0;
    j = 0;
    do {
        sub_020075bc(sub_02032ba4(i), *(u8 **)(obj + 0x28) + 0x2320 + j, 0x44);
        i++;
        j += 0x44;
    } while (i < 0x30a);
}
