/* arm9 0x020D760C-0x020D8DB8, 15 functions: the scene that exchanges friend data with a second console, local wireless (c3,
 * ). Its sister over the Nintendo Wi-Fi Connection is arm9_020d6114.
 *   .rodata 0x0211C074-0x0211C094, .data 0x0212ECD0-0x0212ED10, .bss 0x021F8184
 * Border in front: the .rodata goes by size, 16 bytes at 0211C064 (used by 020D63E4) and then again 4, 4, 4, 4, 16. 020D760C is on this
 * side because only 020D7A74 calls it, with its task. */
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
#include "shared/arm9_game_h.h"
#include "shared/arm9_game_i.h"
#include "shared/arm9_lib.h"
#include "shared/arm9_lib_b.h"
#include "shared/arm9_lib_c.h"
#include "shared/arm9_lib_d.h"
#include "shared/arm9_lib_e.h"
#include "shared/arm9_lib_f.h"
#include "shared/arm9_lib_g.h"
#include "shared/arm9_lib_h.h"
#include "shared/heap.h"
#include "shared/globals.h"
#include "shared/globals_b.h"
#include "shared/globals_c.h"
#include "shared/globals_d.h"
#include "shared/globals_e.h"
#include "shared/globals_f.h"
#include "shared/globals_g.h"
#include "shared/globals_h.h"
#include "shared/structs.h"
#include "shared/structs_b.h"
#include "shared/structs_c.h"
#include "shared/structs_e.h"
#include "shared/structs_h.h"

/* The task of the scene (020D76B4) */
typedef struct {
    u8 unk0[0x10];
    void (*destroy)(void); /* 0x10 */
    u8 unk14[8];
    s32 state;             /* 0x1c */
    s32 w20;
    s32 w24;
    s32 w28;
    s32 w2c;
    s32 w30;               /* answer of the last question */
    s32 w34;               /* what 020D774C returns */
    s32 w38;
    s32 w3c;
    s32 w40;
    s32 w44;
    s32 w48;               /* sprites, -1 = none */
    u8 b4c;                /* two windows, 0xff = none */
    u8 b4d;
    u8 unk4E[2];
    s32 w50;               /* cursor */
    s32 w54;               /* timer */
    s32 w58;               /* SaveData.unk3A2C, sent to the partner */
} Work020D76B4;

/* 16 bytes of text */
typedef struct {
    u16 h[8];
} Text020D63E4;

void func_arm9_020D760C(Work020D76B4 *o);
Work020D76B4 *func_arm9_020D7690(void);
void func_arm9_020D76B4(s32 a, s32 b, s32 c);
s32 func_arm9_020D774C(void);
void func_arm9_020D7764(s32 p);
void func_arm9_020D77C8(void);
s32 func_arm9_020D77E8(void);
void func_arm9_020D7804(Work020D76B4 *o);
void func_arm9_020D78F4(Work020D76B4 *o);
void func_arm9_020D7948(void);
void func_arm9_020D7A10(void);
void func_arm9_020D7A34(Work020D76B4 *o);
void func_arm9_020D7A50(void);
void func_arm9_020D7A74(void);
s32 func_arm9_020D8A0C(Work020D76B4 *o);

/* the list of friends, in tiles. Four objects, not one struct: the ROM copies 0211C078 as an argument with two loads and two stores
   (020D7F10), a member of a struct with one load after the other. The definition order gives the ROM's order of the equal sizes */
const Box8 g_arm9_0211C074 = { 17, 0, 6, 2 };   /* number of the partner */
const Box8 g_arm9_0211C080 = { 0, 0, 5, 2 };    /* name */
const Box8 g_arm9_0211C07C = { 8, 0, 6, 2 };    /* kind of the game */
const Box8 g_arm9_0211C078 = { 5, 8, 23, 2 };   /* the four lines that can be touched */
const Text020D63E4 g_arm9_0211C084 = { { 0xffff, 0xffff, 0xffff, 0xffff, 0xffff, 0xffff, 0xffff, 0xffff } };

SpriteEntry g_arm9_0212ECD0[4] = {
    { 535, 24, 32, 1, 0, 1, 0, 0, -1, 0 },
    { 366, 8, 192, 1, 0, 1, 0, 0, -1, 0 },
    { 534, 168, 168, 1, 0, 1, 0, 0, -1, 0 },
    { 361, 32, 64, 2, 0, 0, 0, 0, -1, 0 },
};

s32 g_arm9_021F8184; /* number of the task, 0 = none */

/* What 020DC1C8 writes: WirelessEntry with the word at the start of its information */
typedef struct {
    FriendName name;
    u32 w10;
    u8 unk14[0x3c];
} Rec020D7A74;

/* 0x020D760C */
void func_arm9_020D760C(Work020D76B4 *o)
{
    switch (o->w38) {
    case 0:
        sub_020e731c(1, 3);
        return;
    case 1:
        sub_020e731c(1, 4);
        return;
    case 2:
        sub_020e731c(1, 5);
        return;
    case 3:
        sub_020e731c(1, 6);
        return;
    case 4:
        sub_020e731c(1, 7);
        return;
    case 5:
        sub_020e73b0();
        return;
    }
}

/* 0x020D7690 */
Work020D76B4 *func_arm9_020D7690(void)
{
    if (g_arm9_021F8184 != 0) {
        return sub_02082478(g_arm9_021F8184);
    }
    return 0;
}

/* 0x020D76B4 */
void func_arm9_020D76B4(s32 a, s32 b, s32 c)
{
    Work020D76B4 *o = sub_02082320(func_arm9_020D7A74, 0x110);
    o->destroy = func_arm9_020D7A50;
    o->state = 0;
    o->w20 = 0;
    o->w24 = 0;
    o->w28 = 0;
    o->w2c = 0;
    o->w40 = a;
    o->w44 = c;
    o->w48 = -1;
    o->b4c = 0xff;
    o->b4d = 0xff;
    o->w38 = a;
    o->w3c = b;
    o->w58 = g_021357C8.unk3A2C;
    func_arm9_020D7A34(o);
    g_arm9_021F8184 = sub_020824b8(o);
}

/* 0x020D774C */
s32 func_arm9_020D774C(void)
{
    Work020D76B4 *p = func_arm9_020D7690();
    if (p == NULL) {
        return 0;
    }
    return p->w34;
}

/* 0x020D7764 */
void func_arm9_020D7764(s32 p)
{
    Work020D76B4 *o = func_arm9_020D7690();
    if (o == 0) return;
    if (p == 1) {
        if (o->w20 == 1) {
            o->w24 = 1;
        }
        if (sub_020d9a54() != 0) {
            o->w20 = 1;
            o->w24 = 1;
            o->state = 0x4b0;
        }
    }
    if (p == 2 && o->w28 == 1) {
        o->w2c = 1;
    }
}

/* 0x020D77C8 */
void func_arm9_020D77C8(void)
{
    s32 v = g_arm9_021F8184;

    if (v != 0) {
        sub_020823e8(v);
    }
}

/* 0x020D77E8 */
s32 func_arm9_020D77E8(void)
{
    return g_arm9_021F8184 == 0;
}

/* 0x020D7804 */
void func_arm9_020D7804(Work020D76B4 *o)
{
    WindowDesc b;
    WindowDesc a;

    func_arm9_020D78F4(o);
    o->w48 = sub_020cf314(g_arm9_0212ECD0, 4, 0, 1);
    b.unk0 = 5;
    b.unk4 = 5;
    b.unk8 = 8;
    b.unkC = 0;
    b.unk10 = 5;
    b.unk14 = 8;
    b.unk18 = 0x1c;
    b.unk1C = 8;
    b.unk20 = 0;
    b.unk22 = 0;
    b.unk24 = 0x88;
    b.unk26 = 0xffff;
    b.unk28 = 0xffff;
    b.unk2C = 0;
    o->b4c = sub_0204f510(&b);
    a.unk0 = 5;
    a.unk4 = 0;
    a.unk8 = 1;
    a.unkC = 0;
    a.unk10 = 0;
    a.unk14 = 1;
    a.unk18 = 0x20;
    a.unk1C = 4;
    a.unk20 = 0;
    a.unk22 = 0;
    a.unk24 = 0x80;
    a.unk26 = 0xffff;
    a.unk28 = 0xffff;
    a.unk2C = 0;
    o->b4d = sub_0204f510(&a);
}

/* 0x020D78F4 */
void func_arm9_020D78F4(Work020D76B4 *o)
{
    if (o->w48 >= 0) {
        sub_020cf6bc(o->w48);
        o->w48 = -1;
    }
    if (o->b4c != 0xff) {
        sub_0204f99c(o->b4c);
        o->b4c = 0xff;
    }
    if (o->b4d != 0xff) {
        sub_0204f99c(o->b4d);
        o->b4d = 0xff;
    }
}

/* 0x020D7948 */
void func_arm9_020D7948(void)
{
    s32 i;
    s32 a;
    s32 b;
    sub_0202de40();
    sub_0202de5c();
    sub_0202eb88(0xb);
    reg_GX_POWCNT = reg_GX_POWCNT | 0x8000;
    i = 0;
    a = i;
    b = i;
    do {
        sub_0204b62c(i, a, a);
        sub_0204b64c(i, b, b);
        i++;
    } while (i < 4);
    sub_0204e82c(0, 1);
    sub_0204e848(0, 1);
    sub_0204ef08(2, -1, 0xf);
    sub_0204ef08(0, -1, 0xe);
    sub_020d3a8c(1, 0, 6);
    sub_020d3aa4(0);
    sub_020d8ddc(0, 0, 0);
    sub_020d8e94();
}

/* 0x020D7A10 */
void func_arm9_020D7A10(void)
{
    sub_020d8ecc();
    sub_0204f25c(0);
    sub_0204f25c(2);
    sub_0202de40();
    sub_0202de5c();
}

/* 0x020D7A34 */
void func_arm9_020D7A34(Work020D76B4 *o)
{
    func_arm9_020D7948();
    o->w34 = 0;
    o->state = 0;
}

/* 0x020D7A50 */
void func_arm9_020D7A50(void)
{
    func_arm9_020D78F4(sub_0208245c());
    func_arm9_020D7A10();
    g_arm9_021F8184 = 0;
}

/* 0x020D7A74 */
void func_arm9_020D7A74(void)
{
    Work020D76B4 *o;
    s32 v;
    u16 i;
    s32 sel;
    s32 flags;
    s32 res;
    s32 b;
    s32 a;
    s32 t;
    u16 *p;
    u16 *s;
    Text020D63E4 tmp;
    Rec020D7A74 rec;

    o = sub_0208245c();
    o->w34 = 0;
    switch (o->state) {
    case 0:
        sub_020d2ee8(0, 0, 0);
        sub_020e7090(2, 8);
        func_arm9_020D760C(o);
        sub_020cc960(1, 0, 4);
        sub_020cc960(0, 0, 4);
        o->state = 0x64;
        break;
    case 0x64:
        if (sub_020ccba0(0) == 1) {
            break;
        }
        if (sub_020ccba0(1) == 1) {
            break;
        }
        if (o->w38 == 5) {
            o->state = 0xc8;
            break;
        }
        sub_020d3598(0xb, 0, 6, 0);
        o->state = 0x65;
        break;
    case 0x65:
        o->w30 = sub_020d3618();
        if (o->w30 == -1) {
            break;
        }
        if (o->w30 == 1) {
            o->state = 0xc8;
        } else {
            o->state = 0x514;
        }
        break;
    case 0xc8:
        v = 0x800;
        if (o->w40 == 1) {
            v = 0x3d80;
        }
        sub_020dbf34(1, v);
        sub_020dc114(&o->w58, 4);
        sub_020d3ab4(0x2d, 1);
        o->state = 0xc9;
        break;
    case 0xc9:
        v = sub_020d3ae4(1);
        if (v == -1) {
            break;
        }
        sub_020d3b34();
        if (v == 1) {
            o->state = 0x514;
            break;
        }
        sub_020d8e5c();
        o->state = 0x1f4;
        break;
    case 0x1f4:
        sub_020dc018(1, o->w40);
        sub_020dc28c(g_021357C8.unk20);
        tmp = g_arm9_0211C084;
        i = 0;
        while (g_021357C8.name[i] != -1) {
            i++;
        }
        sub_020df874((u16 *)g_021357C8.name, tmp.h, i);
        sub_020dc204(tmp.h, i);
        sub_020dc018(3, 0);
        func_arm9_020D7804(o);
        o->w50 = 0;
        sub_020cfec4(o->w48, 3, (o->w50 << 4) + 0x40, 0);
        o->state = 0x1f5;
        break;
    case 0x1f5:
        func_arm9_020D8A0C(o);
        flags = 0;
        if (sub_0208113c() != 0) {
            a = sub_0208118c();
            b = sub_0208119c();
            res = sub_020ccd2c(g_arm9_0211C078, 4, a, b);
            sel = o->w50;
            if (res >= 0 && res <= 3) {
                sel = res;
            } else if (sub_020cfb40(o->w48, 2, a, b) != -1) {
                res = 4;
                sel = res;
            }
            if (sub_0208114c() != 0) {
                if (sub_020cfb40(o->w48, 1, a, b) != -1) {
                    flags |= 2;
                } else if (o->w50 == sel && res != -1) {
                    flags |= 1;
                }
            }
        } else {
            sel = o->w50;
            if (sub_020ccbdc(0x40, sel == 0) != 0) {
                sel = (o->w50 + 4) % 5;
            } else if (sub_020ccbdc(0x80, o->w50 == 4) != 0) {
                sel = (o->w50 + 6) % 5;
            } else if ((sub_02080abc() & 0x10) && o->w50 != 4) {
                sel = 4;
            } else if ((sub_02080abc() & 0x20) && o->w50 == 4) {
                sel = 3;
            } else if (sub_02080abc() & 2) {
                flags |= 2;
            } else if (sub_02080abc() & 1) {
                flags |= 1;
            }
        }
        if (sel != o->w50) {
            if (sel >= 0 && sel <= 3) {
                sub_020cfe24(o->w48, 3, 0x20, 1);
                sub_020cfec4(o->w48, 3, (sel << 4) + 0x40, 1);
            } else {
                sub_020cfe24(o->w48, 3, 0xa8, 1);
                sub_020cfec4(o->w48, 3, 0xa8, 1);
            }
            sub_0204bfa4(0);
            o->w50 = sel;
        }
        if (flags & 1) {
            if (o->w50 == 4) {
                flags = (flags & ~1) | 4;
            }
        }
        if ((flags & 1) && o->w50 >= 0 && o->w50 <= 3) {
            if (sub_020dc1c8(o->w50, 0) == 1) {
                if (sub_020dc018(5, o->w50) == 1) {
                    sub_0204bfa4(1);
                    func_arm9_020D78F4(o);
                    o->state = 0x1fe;
                    break;
                }
            } else {
                sub_0204bfa4(4);
            }
        }
        if (flags & 2) {
            sub_0204bfa4(3);
            func_arm9_020D78F4(o);
            sub_020dc018(4, 0);
            o->state = 0x1f6;
            break;
        }
        if (flags & 4) {
            sub_0204bfa4(1);
            func_arm9_020D78F4(o);
            sub_020dc018(4, 0);
            o->state = 0x1f7;
        }
        break;
    case 0x1f6:
        if (sub_020dc0d4(0) != 0) {
            o->state = 0x514;
        }
        break;
    case 0x1f7:
        if (sub_020dc0d4(0) != 0) {
            o->state = 0x2bc;
        }
        break;
    case 0x1fe:
        sub_020d3ab4(0x2e, -1);
        o->state = 0x1ff;
        break;
    case 0x1ff:
        if (sub_020dc0d4(4) != 0) {
            sub_020d3b34();
            sub_020dc018(4, 0);
            o->state = 0x203;
            break;
        }
        if (sub_020dc0d4(5) == 0) {
            break;
        }
        sub_020d3b34();
        sub_020cca80(1, 0, 4);
        sub_020cca80(0, 0, 4);
        o->state = 0x208;
        break;
    case 0x200:
        if (sub_020dc0d4(0) != 0) {
            o->state = 0x1f4;
        }
        break;
    case 0x203:
        sub_020d3ab4(0x39, -1);
        o->state = 0x204;
        break;
    case 0x204:
        if (sub_020d3ae4(0) == -1) {
            break;
        }
        sub_020d3b34();
        o->state = 0x200;
        break;
    case 0x208:
        if (sub_020ccba0(0) == 1) {
            break;
        }
        if (sub_020ccba0(1) == 1) {
            break;
        }
        sub_020d2f58();
        sub_020e7100();
        o->state = 0x209;
        break;
    case 0x209:
        if (sub_020d2f78() == 0) {
            break;
        }
        if (sub_020e7120() == 0) {
            break;
        }
        func_arm9_020D7A10();
        o->w28 = 1;
        o->w34 = 1;
        o->state = 0x3e8;
        break;
    case 0x2bc:
        sub_020dc018(1, o->w40);
        sub_020dc018(2, 0);
        sub_020d3ab4(0x30, -1);
        o->state = 0x2bd;
        break;
    case 0x2bd:
        if (sub_02080abc() & 2) {
            sub_0204bfa4(3);
            sub_020d3b34();
            sub_020dc018(4, 0);
            o->state = 0x2be;
            break;
        }
        if (sub_020dc194() > 0) {
            sub_0204bfa4(0x14);
            sub_020d3b34();
            o->state = 0x2c6;
        }
        break;
    case 0x2be:
        if (sub_020dc0d4(0) != 0) {
            o->state = 0x1f4;
        }
        break;
    case 0x2c6:
        if (sub_020dc1c8(0, &rec) == 0) {
            sub_020dc018(4, 0);
            o->state = 0x2be;
            break;
        }
        if (rec.name.length == 0) {
            break;
        }
        p = sub_0204a05c(0x18);
        *sub_020df8c8(rec.name.text, p, rec.name.length) = 0xffff;
        sub_0203db84(0, p);
        t = rec.name.kind & 0xf;
        if (t == 0) {
            s = sub_0203df14(0x3a);
        } else if (t == 1) {
            s = sub_0203df14(0x3b);
        } else {
            s = sub_0203df14(0x3c);
        }
        sub_0203db84(1, s);
        sub_020d3ac4(0x31, 0);
        o->state = 0x2c7;
        break;
    case 0x2c7:
        v = sub_020d3ae4(1);
        if (sub_020dc194() == 0) {
            v = -2;
        }
        if (v == -1) {
            break;
        }
        sub_020d3b34();
        if (v == 1) {
            sub_020dc018(4, 0);
            o->state = 0x1f7;
            break;
        }
        if (v == -2) {
            sub_020dc018(4, 0);
            o->state = 0x2cb;
            break;
        }
        sub_020cca80(1, 0, 4);
        sub_020cca80(0, 0, 4);
        o->state = 0x2c8;
        break;
    case 0x2c8:
        if (sub_020ccba0(0) == 1) {
            break;
        }
        if (sub_020ccba0(1) == 1) {
            break;
        }
        sub_020d2f58();
        sub_020e7100();
        o->state = 0x2c9;
        break;
    case 0x2c9:
        if (sub_020d2f78() == 0) {
            break;
        }
        if (sub_020e7120() == 0) {
            break;
        }
        func_arm9_020D7A10();
        sub_020dc018(5, 0);
        o->w28 = 1;
        o->w34 = 1;
        o->state = 0x3e8;
        break;
    case 0x2cb:
        sub_020d3ab4(0x39, -1);
        o->state = 0x2cc;
        break;
    case 0x2cc:
        if (sub_020d3ae4(0) == -1) {
            break;
        }
        sub_020d3b34();
        o->state = 0x1f7;
        break;
    case 0x3e8:
        if (o->w2c == 0) {
            break;
        }
        o->w28 = 0;
        func_arm9_020D7948();
        sub_020d8e5c();
        sub_020d2ee8(0, 0, 0);
        sub_020e7090(2, 8);
        func_arm9_020D760C(o);
        sub_020cc960(1, 0, 4);
        sub_020cc960(0, 0, 4);
        o->state = 0x3e9;
        break;
    case 0x3e9:
        if (sub_020ccba0(0) == 1) {
            break;
        }
        if (sub_020ccba0(1) != 1) {
            o->state = 0x44c;
        }
        break;
    case 0x44c:
        sub_020d3ab4(0x32, -1);
        o->state = 0x44d;
        break;
    case 0x44d:
        if (sub_020d3b28() == 1) {
            break;
        }
        sub_020dc018(4, 0);
        o->w54 = 0x1e;
        o->state = 0x44e;
        break;
    case 0x44e:
        if (o->w54 > 0) {
            o->w54--;
            break;
        }
        if (sub_020dc0d4(0) == 0) {
            break;
        }
        sub_020d3b34();
        o->state = 0x514;
        break;
    case 0x4b0:
        if (o->w28 == 0) {
            sub_020d3b34();
            o->state = 0x4ba;
            break;
        }
        if (o->w24 == 0) {
            break;
        }
        sub_020d3b34();
        if (o->w28 == 1) {
            o->state = 0x4b1;
        } else {
            o->state = 0x4ba;
        }
        break;
    case 0x4b1:
        func_arm9_020D7948();
        sub_020d8e5c();
        sub_020d2ee8(0, 0, 0);
        sub_020e7090(2, 8);
        func_arm9_020D760C(o);
        sub_020cc960(1, 0, 4);
        sub_020cc960(0, 0, 4);
        o->state = 0x4b2;
        break;
    case 0x4b2:
        if (sub_020ccba0(0) == 1) {
            break;
        }
        if (sub_020ccba0(1) != 1) {
            o->state = 0x4ba;
        }
        break;
    case 0x4ba:
        sub_020d3ab4(0x38, -1);
        o->state = 0x4bb;
        break;
    case 0x4bb:
        if (sub_020d3ae4(0) == -1) {
            break;
        }
        sub_020d3b34();
        o->state = 0x44c;
        break;
    case 0x514:
        sub_020d8e94();
        sub_020dcf18(g_021357C8.unk20);
        if (sub_020dc960(g_021357C8.unk20) == 0) {
            o->state = 0x51e;
            break;
        }
        sub_020dc9b0(g_021357C8.unk20);
        sub_020d3598(1, 0, 6, 0);
        o->state = 0x515;
        break;
    case 0x515:
        o->w30 = sub_020d3618();
        if (o->w30 == -1) {
            break;
        }
        if (o->w30 == 1) {
            o->state = 0x51e;
        }
        break;
    case 0x51e:
        sub_020dbf34(0, 0);
        sub_020cca80(1, 0, 4);
        sub_020cca80(0, 0, 4);
        o->state = 0x51f;
        break;
    case 0x51f:
        if (sub_020ccba0(0) == 1) {
            break;
        }
        if (sub_020ccba0(1) == 1) {
            break;
        }
        sub_020d2f58();
        sub_020e7100();
        o->state = 0x520;
        break;
    case 0x520:
        if (sub_020d2f78() == 0) {
            break;
        }
        if (sub_020e7120() != 0) {
            o->state = 0x521;
        }
        break;
    case 0x521:
        o->w34 = 2;
        break;
    }

    if (sub_020dc0d4(0) != 0 || o->w20 != 0) {
        return;
    }
    if (sub_020dc0d4(4) == 1) {
        o->state = 0x4b0;
        o->w20 = 1;
        o->w24 = 0;
        o->w34 = 3;
    }
    if (sub_020dc0d4(0xb) != 1) {
        return;
    }
    o->state = 0x4b0;
    o->w20 = 1;
    o->w24 = 0;
    o->w34 = 3;
}

/* 0x020D8A0C */
s32 func_arm9_020D8A0C(Work020D76B4 *o)
{
    Rec020D7A74 rec;
    u16 tmp[8];
    Box8 qa;
    Box8 qb;
    Box8 qc;
    s32 n;
    s32 i;
    u16 base;
    u16 *buf;
    u16 *r;
    s32 t;

    qa = g_arm9_0211C080;
    qb = g_arm9_0211C07C;
    qc = g_arm9_0211C074;
    if (o->w48 == -1) {
        return -1;
    }
    if (o->b4c == 0xff) {
        return -1;
    }
    if (o->b4d == 0xff) {
        return -1;
    }
    t = sub_020dc0d4(2);
    if (t == 0) {
        return -1;
    }
    n = sub_020dc194();
    buf = sub_0204a05c(0x18);
    base = 0;
    for (i = 0; i < n; i++) {
        if (sub_020dc1c8(i, &rec) == 0) {
            break;
        }
        *sub_020df8c8(rec.name.text, buf, rec.name.length) = 0xffff;
        sub_02051724(o->b4c, qa.x, qa.y, qa.w, qa.h, buf, base, 2, 0x80);
        base += qa.w * qa.h;
        qa.y += qa.h;
        if ((rec.name.kind & 0xf) == 0) {
            r = sub_0203df14(0x3a);
        } else if ((rec.name.kind & 0xf) == 1) {
            r = sub_0203df14(0x3b);
        } else {
            r = sub_0203df14(0x3c);
        }
        sub_02051724(o->b4c, qb.x, qb.y, qb.w, qb.h, r, base, 2, 0x80);
        base += qb.w * qb.h;
        qb.y += qb.h;
        *sub_0203d86c(rec.w10, 6, tmp, 0) = 0xffff;
        sub_02051724(o->b4c, qc.x, qc.y, qc.w, qc.h, tmp, base, 2, 0x82);
        base += qc.w * qc.h;
        qc.y += qc.h;
    }
    for (; i < 4; i++) {
        r = sub_0203df14(0x3d);
        sub_02051724(o->b4c, qa.x, qa.y, qa.w, qa.h, r, base, 2, 0x82);
        base += qa.w * qa.h;
        qa.y += qa.h;
        r = sub_0203df14(0x3c);
        sub_02051724(o->b4c, qb.x, qb.y, qb.w, qb.h, r, base, 2, 0x82);
        base += qb.w * qb.h;
        qb.y += qb.h;
        r = sub_0203df14(0x3e);
        sub_02051724(o->b4c, qc.x, qc.y, qc.w, qc.h, r, base, 2, 0x82);
        base += qc.w * qc.h;
        qc.y += qc.h;
    }
    sub_02051724(o->b4d, 0, 0, 0x20, 2, sub_0203df14(0x2f), 0, 0, 0x84);
    return -1;
}
