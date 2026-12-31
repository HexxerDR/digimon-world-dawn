/* arm9 0x020D6114-0x020D760C, 13 functions: the scene that exchanges friend data with a second console over the Nintendo Wi-Fi
 * Connection. Its sister for local wireless is arm9_020d760c.
 *   .rodata 0x0211C064-0x0211C074, .bss 0x021F8180 */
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

/* The task of the scene (020D61A4) */
typedef struct {
    u8 unk0[0x10];
    void (*destroy)(void); /* 0x10 */
    u8 unk14[8];
    s32 state;             /* 0x1c */
    s32 w20;               /* number of the last error */
    s32 w24;
    s32 w28;
    s32 w2c;
    s32 w30;
    s32 w34;               /* answer of the last question */
    s32 w38;               /* what 020D621C returns */
    s32 w3c;
    s32 w40;
    s32 w44;
    s32 w48;
    s32 w4c;               /* timer */
} Work020D61A4;

/* 16 bytes of text */
typedef struct {
    u16 h[8];
} Text020D63E4;

Work020D61A4 *func_arm9_020D6114(void);
void func_arm9_020D6138(Work020D61A4 *o);
void func_arm9_020D61A4(s32 a, s32 b, s32 c);
s32 func_arm9_020D621C(void);
void func_arm9_020D6234(s32 p);
void func_arm9_020D6298(void);
s32 func_arm9_020D62B8(void);
void func_arm9_020D62D4(void);
void func_arm9_020D638C(void);
void func_arm9_020D63A8(Work020D61A4 *o);
void func_arm9_020D63C4(void);
void func_arm9_020D63E4(void);
u16 func_arm9_020D7334(s32 x);

const Text020D63E4 g_arm9_0211C064 = { { 0xffff, 0xffff, 0xffff, 0xffff, 0xffff, 0xffff, 0xffff, 0xffff } }; /* empty name */

s32 g_arm9_021F8180; /* number of the task, 0 = none */

/* 0x020D6114 */
Work020D61A4 *func_arm9_020D6114(void)
{
    if (g_arm9_021F8180 != 0) {
        return sub_02082478(g_arm9_021F8180);
    }
    return 0;
}

/* 0x020D6138 */
void func_arm9_020D6138(Work020D61A4 *o)
{
    switch (o->w3c) {
    case 0:
        if (o->w40 != 1) return;
        sub_020e731c(2, 8);
        return;
    case 1:
        if (o->w40 == 1) {
            sub_020e731c(2, 9);
            return;
        }
        if (o->w40 != 2) return;
        sub_020e731c(2, 10);
        return;
    }
}

/* 0x020D61A4 */
void func_arm9_020D61A4(s32 a, s32 b, s32 c)
{
    Work020D61A4 *o = sub_02082320(func_arm9_020D63E4, 0x110);
    o->destroy = func_arm9_020D63C4;
    o->state = 0;
    o->w20 = 0;
    o->w24 = 0;
    o->w28 = 0;
    o->w2c = 0;
    o->w30 = 0;
    o->w44 = a;
    o->w48 = c;
    o->w3c = a;
    o->w40 = b;
    func_arm9_020D63A8(o);
    g_arm9_021F8180 = sub_020824b8(o);
}

/* 0x020D621C */
s32 func_arm9_020D621C(void)
{
    Work020D61A4 *p = func_arm9_020D6114();
    if (p == NULL) {
        return 0;
    }
    return p->w38;
}

/* 0x020D6234 */
void func_arm9_020D6234(s32 p)
{
    Work020D61A4 *o = func_arm9_020D6114();
    if (o == 0) return;
    if (p == 1) {
        if (o->w24 == 1) {
            o->w28 = 1;
        }
        if (sub_020d9a54() != 0) {
            o->w24 = 1;
            o->w28 = 1;
            o->state = 800;
        }
    }
    if (p == 2 && o->w2c == 1) {
        o->w30 = 1;
    }
}

/* 0x020D6298 */
void func_arm9_020D6298(void)
{
    s32 v = g_arm9_021F8180;

    if (v != 0) {
        sub_020823e8(v);
    }
}

/* 0x020D62B8 */
s32 func_arm9_020D62B8(void)
{
    return g_arm9_021F8180 == 0;
}

/* 0x020D62D4 */
void func_arm9_020D62D4(void)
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
    sub_020d3a8c(1, 5, 6);
    sub_020d3aa4(0);
    sub_020d8ddc(4, 0, 0);
    sub_020d8e94();
}

/* 0x020D638C */
void func_arm9_020D638C(void)
{
    sub_020d8ecc();
    sub_0204f25c(2);
    sub_0202de40();
    sub_0202de5c();
}

/* 0x020D63A8 */
void func_arm9_020D63A8(Work020D61A4 *o)
{
    func_arm9_020D62D4();
    o->w38 = 0;
    o->state = 0;
}

/* 0x020D63C4 */
void func_arm9_020D63C4(void)
{
    sub_0208245c();
    func_arm9_020D638C();
    g_arm9_021F8180 = 0;
}

/* 0x020D63E4 */
void func_arm9_020D63E4(void)
{
    Work020D61A4 *o;
    s32 v;
    u16 k;
    u16 i;
    Text020D63E4 tmp;

    o = sub_0208245c();
    o->w38 = 0;
    switch (o->state) {
    case 0:
        sub_020d2ee8(0, 0, 0);
        sub_020e7090(2, 0);
        func_arm9_020D6138(o);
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
        sub_020d3598(0xb, 5, 6, 0);
        o->state = 0x65;
        break;
    case 0x65:
        o->w34 = sub_020d3618();
        if (o->w34 == -1) {
            break;
        }
        if (o->w34 == 1) {
            o->state = 0xc8;
        } else {
            o->state = 0x384;
        }
        break;
    case 0xc8:
        v = 0x800;
        if (o->w44 == 1) {
            v = 0x3d80;
        }
        sub_020dbf34(2, v);
        sub_020dc018(1, o->w44);
        sub_020dc28c(g_021357C8.unk20);
        tmp = g_arm9_0211C064;
        i = 0;
        while (g_021357C8.name[i] != -1) {
            i++;
        }
        sub_020df874((u16 *)g_021357C8.name, tmp.h, i);
        sub_020dc204(tmp.h, i);
        if (sub_020dc0d4(7) == 1) {
            o->state = 0xd2;
            break;
        }
        if (sub_020dc8f0(g_021357C8.unk20) == 1) {
            o->state = 0xdc;
            break;
        }
        if (sub_020dc928(g_021357C8.unk20) == 0) {
            o->state = 0xe6;
        } else {
            o->state = 0xfa;
        }
        break;
    case 0xd2:
        sub_020d3ad4(0x11, -1);
        o->state = 0xd3;
        break;
    case 0xd3:
        if (sub_020d3ae4(0) == -1) {
            break;
        }
        sub_020d3b34();
        sub_020dc018(4, 0);
        o->state = 0xd4;
        break;
    case 0xd4:
        if (sub_020dc0d4(0) != 0) {
            o->state = 0x384;
        }
        break;
    case 0xdc:
        sub_020d3ad4(0x13, 1);
        o->state = 0xdd;
        break;
    case 0xdd:
        v = sub_020d3ae4(1);
        if (v == -1) {
            break;
        }
        sub_020d3b34();
        if (v == 0) {
            o->state = 0x12c;
            break;
        }
        sub_020dc018(4, 0);
        o->state = 0xd4;
        break;
    case 0xe6:
        sub_020d3ad4(0x15, -1);
        o->state = 0xe7;
        break;
    case 0xe7:
        if (sub_020d3ae4(0) == -1) {
            break;
        }
        sub_020d3b34();
        o->state = 0xe8;
        break;
    case 0xe8:
        sub_020d3ad4(0x16, 1);
        o->state = 0xe9;
        break;
    case 0xe9:
        v = sub_020d3ae4(1);
        if (v == -1) {
            break;
        }
        sub_020d3b34();
        if (v == 0) {
            o->state = 0xea;
            break;
        }
        sub_020dc018(4, 0);
        o->state = 0xd4;
        break;
    case 0xea:
        sub_020d3ad4(0x2a, -1);
        o->state = 0xeb;
        break;
    case 0xeb:
        if (sub_020d3ae4(0) == -1) {
            break;
        }
        sub_020d3b34();
        o->state = 0xec;
        break;
    case 0xec:
        sub_020d3ab4(0x17, 1);
        o->state = 0xed;
        break;
    case 0xed:
        v = sub_020d3ae4(1);
        if (v == -1) {
            break;
        }
        sub_020d3b34();
        if (v == 0) {
            o->state = 0xee;
        } else {
            o->state = 0xe6;
        }
        break;
    case 0xee:
        sub_020dc86c(g_021357C8.unk20, 1);
        o->state = 0x12c;
        break;
    case 0xfa:
        sub_020d3ab4(0x12, 1);
        o->state = 0xfb;
        break;
    case 0xfb:
        v = sub_020d3ae4(1);
        if (v == -1) {
            break;
        }
        sub_020d3b34();
        if (v == 0) {
            o->state = 0x12c;
            break;
        }
        sub_020dc018(4, 0);
        o->state = 0xd4;
        break;
    case 0x12c:
        sub_020d8e5c();
        sub_020d3ad4(0x18, -1);
        o->state = 0x12d;
        break;
    case 0x12d:
        if (sub_020d3b28() == 1) {
            break;
        }
        sub_020dc018(7, 0);
        o->state = 0x12e;
        break;
    case 0x12e:
        if (sub_020dc0d4(8) == 0) {
            break;
        }
        if (sub_020dc960(g_021357C8.unk20) != 0) {
            o->state = 0x136;
            break;
        }
        sub_020d3b34();
        o->state = 0x190;
        break;
    case 0x136:
        sub_020dc9b0(g_021357C8.unk20);
        sub_020d3598(5, 5, 6, 0);
        o->state = 0x137;
        break;
    case 0x137:
        o->w34 = sub_020d3618();
        if (o->w34 == -1) {
            break;
        }
        if (o->w34 != 1) {
            o->state = 0x384;
            break;
        }
        sub_020d3b34();
        o->state = 0x140;
        break;
    case 0x140:
        sub_020d3ad4(0x14, -1);
        o->state = 0x141;
        break;
    case 0x141:
        if (sub_020d3ae4(0) == -1) {
            break;
        }
        sub_020d3b34();
        o->state = 0x190;
        break;
    case 0x190:
        if (sub_020dc0d4(0xa) == 1) {
            o->state = 0x19a;
        } else {
            o->state = 0x1c2;
        }
        break;
    case 0x19a:
        sub_020d3ad4(0x19, -1);
        o->state = 0x19b;
        break;
    case 0x19b:
        if (sub_020d3ae4(0) == -1) {
            break;
        }
        sub_020d3b34();
        o->state = 0x2bc;
        break;
    case 0x1c2:
        sub_020dc018(8, 0);
        o->state = 0x1c3;
        break;
    case 0x1c3:
        if (sub_020dc0d4(9) != 0) {
            o->state = 0x1f4;
        }
        break;
    case 0x1f4:
        if (o->w40 == 1) {
            sub_020dc018(0xa, o->w48);
            k = 0x2c;
        } else if (o->w40 == 2) {
            sub_020dc018(9, o->w48);
            k = 0x2b;
        }
        sub_020d3ab4(k, -1);
        o->state = 0x1f5;
        break;
    case 0x1f5:
        if (sub_020dc0d4(5) == 1) {
            sub_020d3b34();
            o->state = 0x1f9;
            break;
        }
        if (sub_02080abc() & 2) {
            sub_020d3b34();
            sub_020dc018(0xb, 0);
            o->state = 0x1f6;
        }
        break;
    case 0x1f6:
        if (sub_020dc0d4(9) != 0) {
            o->state = 0x208;
        }
        break;
    case 0x1f9:
        sub_0204bfa4(0x14);
        sub_020d3ac4(0x3f, -1);
        o->w4c = 0x78;
        o->state = 0x1fa;
        break;
    case 0x1fa:
        if (o->w4c > 0) {
            o->w4c--;
            break;
        }
        sub_020d3b34();
        o->state = 0x1fe;
        break;
    case 0x1fe:
        if (sub_020ccba0(0) == 1) {
            break;
        }
        if (sub_020ccba0(1) == 1) {
            break;
        }
        sub_020d2f58();
        sub_020e7100();
        o->state = 0x1ff;
        break;
    case 0x1ff:
        if (sub_020d2f78() == 0) {
            break;
        }
        if (sub_020e7120() == 0) {
            break;
        }
        func_arm9_020D638C();
        o->w2c = 1;
        o->w38 = 1;
        o->state = 0x258;
        break;
    case 0x208:
        sub_020d3ab4(0x1a, 1);
        o->state = 0x209;
        break;
    case 0x209:
        v = sub_020d3ae4(1);
        if (v == -1) {
            break;
        }
        sub_020d3b34();
        if (v == 0) {
            o->state = 0x2bc;
        } else {
            o->state = 0x1f4;
        }
        break;
    case 0x258:
        if (o->w30 == 0) {
            break;
        }
        func_arm9_020D62D4();
        sub_020d8e5c();
        sub_020d2ee8(0, 0, 0);
        sub_020e7090(2, 0);
        func_arm9_020D6138(o);
        sub_020cc960(1, 0, 4);
        sub_020cc960(0, 0, 4);
        o->state = 0x259;
        break;
    case 0x259:
        if (sub_020ccba0(0) == 1) {
            break;
        }
        if (sub_020ccba0(1) != 1) {
            o->state = 0x2bc;
        }
        break;
    case 0x2bc:
        sub_020d3ad4(0x1b, -1);
        o->state = 0x2bd;
        break;
    case 0x2bd:
        if (sub_020d3b28() == 1) {
            break;
        }
        sub_020dc018(4, 0);
        o->state = 0x2be;
        break;
    case 0x2be:
        if (sub_020dc0d4(0) == 0) {
            break;
        }
        sub_020d3b34();
        o->state = 0x2bf;
        break;
    case 0x2bf:
        sub_020d3ab4(0x1c, -1);
        o->state = 0x2c0;
        break;
    case 0x2c0:
        if (sub_020d3ae4(0) == -1) {
            break;
        }
        sub_020d3b34();
        sub_020d9ac4();
        o->state = 0x384;
        break;
    case 0x320:
        if (o->w28 == 0) {
            break;
        }
        sub_020d3b34();
        if (o->w2c == 1) {
            o->state = 0x321;
        } else {
            o->state = 0x32a;
        }
        break;
    case 0x321:
        func_arm9_020D62D4();
        sub_020d8e5c();
        sub_020d2ee8(0, 0, 0);
        sub_020e7090(2, 0);
        func_arm9_020D6138(o);
        sub_020cc960(1, 0, 4);
        sub_020cc960(0, 0, 4);
        o->state = 0x322;
        break;
    case 0x322:
        if (sub_020ccba0(0) == 1) {
            break;
        }
        if (sub_020ccba0(1) != 1) {
            o->state = 0x32a;
        }
        break;
    case 0x32a:
        sub_0203dbac(0, o->w20, 5);
        sub_020d3ad4(func_arm9_020D7334(o->w20), -1);
        o->state = 0x32b;
        break;
    case 0x32b:
        if (sub_020d3ae4(0) == -1) {
            break;
        }
        sub_020d3b34();
        o->state = 0x2bc;
        break;
    case 0x384:
        sub_020d8e94();
        sub_020dcf18(g_021357C8.unk20);
        if (sub_020dc960(g_021357C8.unk20) == 0) {
            o->state = 0x38e;
            break;
        }
        sub_020dc9b0(g_021357C8.unk20);
        sub_020d3598(1, 5, 6, 0);
        o->state = 0x385;
        break;
    case 0x385:
        o->w34 = sub_020d3618();
        if (o->w34 == -1) {
            break;
        }
        if (o->w34 == 1) {
            o->state = 0x38e;
        }
        break;
    case 0x38e:
        sub_020dbf34(0, 0);
        sub_020cca80(1, 0, 4);
        sub_020cca80(0, 0, 4);
        o->state = 0x38f;
        break;
    case 0x38f:
        if (sub_020ccba0(0) == 1) {
            break;
        }
        if (sub_020ccba0(1) == 1) {
            break;
        }
        sub_020d2f58();
        sub_020e7100();
        o->state = 0x390;
        break;
    case 0x390:
        if (sub_020d2f78() == 0) {
            break;
        }
        if (sub_020e7120() != 0) {
            o->state = 0x391;
        }
        break;
    case 0x391:
        o->w38 = 2;
        break;
    }

    if (sub_020dc0d4(0) != 0 || o->w24 != 0) {
        return;
    }
    if (sub_020dc0d4(4) == 1) {
        o->w20 = sub_020dc2cc();
        o->state = 0x320;
        o->w24 = 1;
        o->w28 = 0;
        o->w38 = 3;
    }
    if (sub_020dc0d4(0xb) != 1) {
        return;
    }
    o->w20 = sub_020dc2cc();
    if (o->w20 == 0) {
        o->w20 = -1;
    }
    o->state = 0x320;
    o->w24 = 1;
    o->w28 = 0;
    o->w38 = 3;
}

/* 0x020D7334 */
u16 func_arm9_020D7334(s32 x)
{
    if (x < 0) return 0x29;
    if (x == 0) return 0x28;
    if ((x >= 0x4e20 && x <= 0x4e84) || (x >= 0x4e86 && x <= 0x4e8b) || x == 0x4e8d ||
        (x >= 0x4e8f && x <= 0x5207) || (x >= 0xcb24 && x <= 0xcb83) ||
        (x >= 0xcb88 && x <= 0xcbe7) || (x >= 0xcbec && x <= 0xcc4b) ||
        (x >= 0xcc4c && x <= 0xccaf) || (x >= 0xcf08 && x <= 0xcf6b) ||
        (x >= 0xcf6c && x <= 0xcfcf) || (x >= 0xcfd0 && x <= 0xd033)) {
        return 0x1d;
    }
    if (x == 0x4e85 || (x >= 0x59d8 && x <= 0x5dbf)) return 0x1e;
    if (x == 0x4e8c) return 0x1f;
    if (x == 0x4e8e) return 0x20;
    if (x >= 0xc800 && x <= 0xc863) return 0x21;
    if (x >= 0xc350 && x <= 0xc3b3) return 0x22;
    if ((x >= 0xc738 && x <= 0xc79b) || (x >= 0xc79c && x <= 0xc79e) ||
        (x >= 0xc7a0 && x <= 0xc7ff) || (x >= 0xc800 && x <= 0xc8c7)) {
        return 0x23;
    }
    if (x == 0xc79f) return 0x24;
    if ((x >= 0xcb20 && x <= 0xcb23) || (x >= 0xcb84 && x <= 0xcb87) ||
        (x >= 0xcbe8 && x <= 0xcbeb)) {
        return 0x25;
    }
    if (x == 0x13a2e) return 0x26;
    return 0x27;
}

