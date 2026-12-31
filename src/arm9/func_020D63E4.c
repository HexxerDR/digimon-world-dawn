#include "types.h"

typedef struct {
    u8 pad0[0x1c];
    s32 state;  /* 0x1c */
    s32 w20;
    s32 w24;
    s32 w28;
    s32 w2c;
    s32 w30;
    s32 w34;
    s32 w38;
    s32 w3c;
    s32 w40;
    s32 w44;
    s32 w48;
    s32 w4c;
} Obj020D63E4;

typedef struct {
    u16 h[8];
} Blk020D63E4;

typedef struct {
    u8 pad0[0x20];
    u8 sub[0x218];   /* 0x021357E8 */
    s16 arr[1];      /* 0x02135A00 */
} G021357C8;

extern G021357C8 g_arm9_021357C8;
extern Blk020D63E4 g_arm9_0211C064;

extern Obj020D63E4 *sub_0208245c(void);
extern void sub_020d2ee8(s32, s32, s32);
extern void sub_020e7090(s32, s32);
extern void sub_020d6138(Obj020D63E4 *);
extern void sub_020cc960(s32, s32, s32);
extern void sub_020cca80(s32, s32, s32);
extern s32 sub_020ccba0(s32);
extern void sub_020d3598(s32, s32, s32, s32);
extern s32 sub_020d3618(void);
extern void sub_020dbf34(s32, s32);
extern void sub_020dc018(s32, s32);
extern void sub_020dc28c(void *);
extern void sub_020df874(void *, void *, s32);
extern void sub_020dc204(void *, s32);
extern s32 sub_020dc0d4(s32);
extern s32 sub_020dc8f0(void *);
extern s32 sub_020dc928(void *);
extern void sub_020d3ad4(s32, s32);
extern void sub_020d3ab4(u16, s32);
extern void sub_020d3ac4(s32, s32);
extern s32 sub_020d3ae4(s32);
extern void sub_020d3b34(void);
extern s32 sub_020d3b28(void);
extern void sub_020dc86c(void *, s32);
extern void sub_020d8e5c(void);
extern void sub_020d8e94(void);
extern s32 sub_020dc960(void *);
extern void sub_020dc9b0(void *);
extern void sub_020dcf18(void *);
extern u32 sub_02080abc(void);
extern void sub_0204bfa4(s32);
extern void sub_020d2f58(void);
extern void sub_020e7100(void);
extern s32 sub_020d2f78(void);
extern s32 sub_020e7120(void);
extern void sub_020d638c(void);
extern void sub_020d62d4(void);
extern void sub_020d9ac4(void);
extern void sub_0203dbac(s16, s32, s32);
extern s32 sub_020d7334(s32);
extern s32 sub_020dc2cc(void);

void func_arm9_020D63E4(void)
{
    Obj020D63E4 *o;
    s32 v;
    u16 k;
    u16 i;
    Blk020D63E4 tmp;

    o = sub_0208245c();
    o->w38 = 0;
    switch (o->state) {
    case 0:
        sub_020d2ee8(0, 0, 0);
        sub_020e7090(2, 0);
        sub_020d6138(o);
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
        sub_020dc28c(g_arm9_021357C8.sub);
        tmp = g_arm9_0211C064;
        i = 0;
        while (g_arm9_021357C8.arr[i] != -1) {
            i++;
        }
        sub_020df874(g_arm9_021357C8.arr, &tmp, i);
        sub_020dc204(&tmp, i);
        if (sub_020dc0d4(7) == 1) {
            o->state = 0xd2;
            break;
        }
        if (sub_020dc8f0(g_arm9_021357C8.sub) == 1) {
            o->state = 0xdc;
            break;
        }
        if (sub_020dc928(g_arm9_021357C8.sub) == 0) {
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
        sub_020dc86c(g_arm9_021357C8.sub, 1);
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
        if (sub_020dc960(g_arm9_021357C8.sub) != 0) {
            o->state = 0x136;
            break;
        }
        sub_020d3b34();
        o->state = 0x190;
        break;
    case 0x136:
        sub_020dc9b0(g_arm9_021357C8.sub);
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
        sub_020d638c();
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
        sub_020d62d4();
        sub_020d8e5c();
        sub_020d2ee8(0, 0, 0);
        sub_020e7090(2, 0);
        sub_020d6138(o);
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
        sub_020d62d4();
        sub_020d8e5c();
        sub_020d2ee8(0, 0, 0);
        sub_020e7090(2, 0);
        sub_020d6138(o);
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
        sub_020d3ad4(sub_020d7334(o->w20), -1);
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
        sub_020dcf18(g_arm9_021357C8.sub);
        if (sub_020dc960(g_arm9_021357C8.sub) == 0) {
            o->state = 0x38e;
            break;
        }
        sub_020dc9b0(g_arm9_021357C8.sub);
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
