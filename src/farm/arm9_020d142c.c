/* arm9 0x020D142C-0x020D2EE8, 25 functions: the farm viewer of the sub screen (GUESS) and the text helpers behind it
 *. Built from src\arm9\func_<ADDR>.c; functions are in ROM order. */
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
#include "shared/globals.h"
#include "shared/heap.h"
#include "shared/globals_b.h"
#include "shared/globals_c.h"
#include "shared/globals_d.h"
#include "shared/globals_e.h"
#include "shared/globals_f.h"
#include "shared/globals_g.h"
#include "shared/globals_h.h"
#include "shared/overlays.h"
#include "shared/overlays_h.h"
#include "shared/ov06.h"
#include "shared/ov14.h"
#include "shared/structs.h"
#include "shared/structs_b.h"
#include "shared/structs_c.h"
#include "shared/structs_e.h"
#include "shared/structs_h.h"

/* work area of the task 020D15D0 (0x110 bytes) */
typedef struct {
    u8 unk0[0x10];
    void (*destroy)(void); /* 0x10 */
    u8 unk14[8];
    s32 state; /* 0x1c */
    s32 f20;
    s32 f24;
    s32 f28;
    s32 f2c;
    s32 f30;
    s32 f34;
    s32 f38;
    s32 f3c;
} Work020D142C;

/* offset of a sprite, two signed bytes */
typedef struct { s8 x; s8 y; } Off020D28EC;

Work020D142C *func_arm9_020D142C(void);
void func_arm9_020D1450(Work020D142C *o, u32 v);
void func_arm9_020D1470(void);
s32 func_arm9_020D14BC(void);
void func_arm9_020D14D8(Work020D142C *o);
void func_arm9_020D1548(void);
void func_arm9_020D15D0(void);
void func_arm9_020D2184(Work020D142C *o);
void func_arm9_020D22AC(Work020D142C *o);
void func_arm9_020D2488(Work020D142C *o);
void func_arm9_020D259C(Work020D142C *o);
void func_arm9_020D26B4(Work020D142C *o);
void func_arm9_020D27B0(Work020D142C *o);
void func_arm9_020D28EC(s32 a, s32 b, s32 c, s32 d);
u16 func_arm9_020D2948(u32 flags, s32 idx, s32 p3, s32 a, Box8 box, Off020D28EC off);
void func_arm9_020D2A70(u32 flags, s32 idx);
s32 func_arm9_020D2B48(void *text, s32 cnt, s32 x, Box8 box, s32 n);
s32 func_arm9_020D2BE8(u8 screen, void *text, s32 cnt, s32 x, Box8 box, s32 n);
s32 func_arm9_020D2C94(void *text, s32 x, Box8 box, s32 n);
s32 func_arm9_020D2CE8(u8 screen, void *text, s32 c, Box8 box, s32 e, s32 f);
s32 func_arm9_020D2D58(void *tbl, s32 key);
s32 func_arm9_020D2D78(u8 *tbl, s32 key);
u8 func_arm9_020D2DB4(s32 i);
s32 func_arm9_020D2DD8(void *o, s32 *out);
u16 *func_arm9_020D2E7C(void *mon);

/* .rodata */
const Box8 g_arm9_0211C050 = {0, 0, 32, 24};

/* .data */
u16 g_arm9_0212EB2C[4] = {0x006b, 0x0068, 0x001a, 0xffff};
/* per screen, per background: the key of the loaded picture, 0xffff = none */
u16 g_arm9_0212EB34[2][4] = {
    {0xffff, 0xffff, 0xffff, 0xffff},
    {0xffff, 0xffff, 0xffff, 0xffff},
};
u8 g_arm9_0212EB44[9] = {36, 37, 41, 38, 42, 39, 43, 40, 44};

/* .bss: id of the task */
u32 g_arm9_021F8144;

/* 0x020D142C */
Work020D142C *func_arm9_020D142C(void)
{
    if (g_arm9_021F8144 != 0) {
        return sub_02082478(g_arm9_021F8144);
    }
    return 0;
}

/* 0x020D1450 */
void func_arm9_020D1450(Work020D142C *o, u32 v)
{
    if (o->f20 != (v & 0x7000)) {
        o->f20 = o->state & 0x7000;
    }
    o->state = v;
}

/* 0x020D1470 */
void func_arm9_020D1470(void)
{
    Work020D142C *p = sub_02082320(func_arm9_020D15D0, 0x110);
    p->destroy = func_arm9_020D1548;
    p->f38 = -1;
    p->f3c = -1;
    func_arm9_020D14D8(p);
    g_arm9_021F8144 = sub_020824b8(p);
}

/* 0x020D14BC */
s32 func_arm9_020D14BC(void)
{
    return g_arm9_021F8144 == 0;
}

/* 0x020D14D8 */
void func_arm9_020D14D8(Work020D142C *o)
{
    o->state = 0;
    o->f20 = 0;
    sub_0202de40();
    sub_0202de5c();
    sub_0202eb88(4);
    sub_0202eb88(5);
    reg_GX_POWCNT = reg_GX_POWCNT | 0x8000;
    sub_0204edbc(2, -1, 0xf);
    sub_0204ef08(2, -1, 0xf);
    o->f24 = 0;
    o->f2c = 0;
}

/* 0x020D1548 */
void func_arm9_020D1548(void)
{
    Work020D142C *o = sub_0208245c();

    if (o->f38 >= 0) {
        sub_020cccac(1, o->f38);
        o->f38 = -1;
    }
    func_arm9_020D2A70(1, 3);
    if (o->f3c >= 0) {
        sub_020cccac(0, o->f3c);
        o->f3c = -1;
    }
    func_arm9_020D2A70(0, 3);
    sub_0204f208(2);
    sub_0204f25c(2);
    sub_0202de40();
    sub_0202de5c();
    g_arm9_021F8144 = 0;
}

/* 0x020D15D0 */
void func_arm9_020D15D0(void)
{
    Work020D142C *o = func_arm9_020D142C();
    s32 a;
    s32 b;
    s32 v;
    s32 h;
    SaveFarm *farm;

    switch (o->state) {
    case 0:
        o->f24 = 0;
        func_arm9_020D1450(o, 0x1000);
        return;
    case 0x1000:
        sub_0204e82c(0, 1);
        func_arm9_020D28EC(1, 3, 0x80, 0);
        if (o->f38 < 0) {
            o->f38 = sub_020ccc20(1, 0, 2, 0xf, 6);
        }
        sub_0204e848(0, 1);
        func_arm9_020D28EC(0, 3, 0x80, 0);
        if (o->f3c < 0) {
            o->f3c = sub_020ccc20(0, 0, 2, 0xf, 6);
        }
        func_ov06_0229310C(o->f24);
        func_arm9_020D1450(o, 0x1001);
        return;
    case 0x1001:
        func_arm9_020D1450(o, 0x1002);
        return;
    case 0x1002:
        v = func_ov06_02293160();
        o->f30 = v;
        if ((u32)(v - 1) > 1) {
            return;
        }
        o->f24 = func_ov06_022931AC();
        func_ov06_02293170();
        func_arm9_020D1450(o, 0x1003);
        return;
    case 0x1003:
        if (func_ov06_02293190() == 0) {
            return;
        }
        if (o->f30 == 2) {
            func_arm9_020D1450(o, 0x3025);
            return;
        }
        if (o->f30 != 1) {
            return;
        }
        if (o->f24 == 0) {
            func_arm9_020D1450(o, 0x2000);
            return;
        }
        if (o->f24 != 1) {
            return;
        }
        func_arm9_020D1450(o, 0x2005);
        return;
    case 0x2005:
    case 0x2006:
    case 0x2007:
    case 0x2008:
    case 0x2009:
        func_arm9_020D27B0(o);
        return;
    case 0x2000:
        sub_0202eb88(5);
        func_arm9_020D28EC(1, 3, 0x80, 0);
        if (o->f38 < 0) {
            o->f38 = sub_020ccc20(1, 0, 2, 0xf, 6);
        }
        func_ov06_0228A2D4(3, 1, 0);
        sub_0204e848(0, 1);
        func_arm9_020D28EC(0, 3, 0x80, 0);
        if (o->f3c < 0) {
            o->f3c = sub_020ccc20(0, 0, 2, 0xf, 6);
        }
        func_ov06_0228BBE0(0xe, 0);
        func_ov06_0228BC7C(sub_020cd158(o->f2c), g_021357C8.digimon, g_021357C8.items);
        func_ov06_0228BD78(0x64);
        o->f34 = -1;
        sub_020cc960(1, 0, 4);
        sub_020cc960(0, 0, 4);
        func_arm9_020D1450(o, 0x2001);
        return;
    case 0x2001:
        if (sub_020ccba0(0) == 1) {
            return;
        }
        if (sub_020ccba0(1) == 1) {
            return;
        }
        func_ov06_0228BD78(0x65);
        func_arm9_020D1450(o, 0x2002);
    case 0x2002:
        b = sub_020cd124();
        a = func_ov06_0228BCDC();
        func_ov06_0228A3CC(a, sub_020cd158(o->f2c), g_021357C8.digimon, g_021357C8.items);
        func_ov06_0228BC7C(sub_020cd158(o->f2c), g_021357C8.digimon, g_021357C8.items);
        func_ov06_0228BCC0(o->f2c + 1, b);
        v = func_ov06_0228BD68();
        if (v == 1) {
            if (b > 1) {
                o->f2c = (o->f2c + b - 1) % b;
            }
            sub_0204bfa4(0);
        } else if (v == 2) {
            if (b > 1) {
                o->f2c = (o->f2c + b + 1) % b;
            }
            sub_0204bfa4(0);
        } else if (v == 4) {
            o->f34 = 0;
            sub_0204bfa4(1);
        } else if (v == 3) {
            o->f34 = 1;
            sub_0204bfa4(3);
        }
        if (o->f34 < 0) {
            return;
        }
        func_ov06_0228BD78(0x64);
        sub_020cca80(1, 0, 4);
        sub_020cca80(0, 0, 4);
        func_arm9_020D1450(o, 0x2003);
        return;
    case 0x2003:
        if (sub_020ccba0(1) == 1) {
            return;
        }
        if (sub_020ccba0(0) == 1) {
            return;
        }
        func_ov06_0228A3A0(1, 0);
        func_ov06_0228BCEC();
        func_arm9_020D1450(o, 0x2004);
        return;
    case 0x2004:
        if (func_ov06_0228A384() == 0) {
            return;
        }
        h = o->f38;
        if (h >= 0) {
            sub_020cccac(1, h);
            o->f38 = -1;
        }
        func_arm9_020D2A70(1, 3);
        if (o->f3c >= 0) {
            sub_020cccac(0, o->f3c);
            o->f3c = -1;
        }
        func_arm9_020D2A70(0, 3);
        if (o->f34 == 1) {
            func_arm9_020D1450(o, 0x1000);
        } else {
            func_arm9_020D1450(o, 0x3000);
        }
        return;
    case 0x3000:
        sub_0204e82c(0, 1);
        func_arm9_020D28EC(1, 3, 0x95, 0);
        func_ov06_0228BBE0(1, 1);
        func_ov06_0228BC7C(sub_020cd158(o->f2c), g_021357C8.digimon, g_021357C8.items);
        sub_0204becc(func_arm9_020D2DB4(sub_020cd50c(sub_020cd158(o->f2c))));
        sub_020cc960(1, 0, 4);
        func_arm9_020D1450(o, 0x3001);
        return;
    case 0x3001:
        func_ov06_0228C7E8(sub_020cd588(sub_020cd158(o->f2c)), 1, 0);
        farm = sub_020cd158(o->f2c);
        func_ov06_0228CE64(farm->items, g_021357C8.items);
        farm = sub_020cd158(o->f2c);
        func_ov06_0228CDA8(farm->members, g_021357C8.digimon, 1);
        func_ov06_0228CB04();
        o->f28 = 0;
        func_ov06_0228E830(0);
        sub_020cc960(0, 0, 4);
        func_arm9_020D1450(o, 0x3002);
        return;
    case 0x3002:
        if (sub_020ccba0(1) == 1) {
            return;
        }
        if (sub_020ccba0(0) == 1) {
            return;
        }
        if (func_ov06_0228E8BC() == 0) {
            return;
        }
        v = func_ov06_0228E8D8();
        o->f28 = v;
        a = v & 0xFFFF0000;
        if (a == 0) {
            sub_020cca80(1, 0, 4);
            sub_020cca80(0, 0, 4);
            func_arm9_020D1450(o, 0x3023);
            return;
        }
        if (a == 0x10000) {
            if (v == 0x10000) {
                func_arm9_020D1450(o, 0x3008);
                return;
            }
            if (v != 0x10001) {
                return;
            }
            func_arm9_020D1450(o, 0x301e);
            return;
        }
        if (a != 0x20000) {
            return;
        }
        if (v == 0x20000) {
            func_arm9_020D1450(o, 0x300d);
            return;
        }
        if (v == 0x20001) {
            func_arm9_020D1450(o, 0x3014);
            return;
        }
        if (v == 0x20002) {
            func_arm9_020D1450(o, 0x3019);
            return;
        }
        if (v != 0x20003) {
            return;
        }
        func_arm9_020D1450(o, 0x3019);
        return;
    case 0x3003:
        func_ov06_0228BCEC();
        func_arm9_020D1450(o, 0x3004);
        return;
    case 0x3004:
        func_arm9_020D1450(o, 0x3005);
        return;
    case 0x3005:
        if ((sub_02080abc() & 2) == 0) {
            return;
        }
        func_arm9_020D1450(o, 0x3006);
        return;
    case 0x3006:
        func_arm9_020D1450(o, 0x3007);
        return;
    case 0x3007:
        func_ov06_0228BBE0(1, 1);
        func_ov06_0228BC7C(sub_020cd158(o->f2c), g_021357C8.digimon, g_021357C8.items);
        func_ov06_0228E830(o->f28);
        func_arm9_020D1450(o, 0x3002);
        return;
    case 0x3008:
    case 0x3009:
    case 0x300a:
    case 0x300b:
    case 0x300c:
        func_arm9_020D2184(o);
        return;
    case 0x300d:
    case 0x300e:
    case 0x300f:
    case 0x3010:
    case 0x3011:
    case 0x3012:
    case 0x3013:
        func_arm9_020D22AC(o);
        return;
    case 0x3014:
    case 0x3015:
    case 0x3016:
    case 0x3017:
    case 0x3018:
        func_arm9_020D2488(o);
        return;
    case 0x3019:
    case 0x301a:
    case 0x301b:
    case 0x301c:
    case 0x301d:
        func_arm9_020D259C(o);
        return;
    case 0x301e:
    case 0x301f:
    case 0x3020:
    case 0x3021:
    case 0x3022:
        func_arm9_020D26B4(o);
        return;
    case 0x3023:
        if (sub_020ccba0(0) == 1) {
            return;
        }
        if (sub_020ccba0(1) == 1) {
            return;
        }
        sub_0204becc(0x1c);
        func_ov06_0228BCEC();
        func_ov06_0228CEBC();
        func_ov06_0228CE1C();
        func_ov06_0228C860();
        func_arm9_020D1450(o, 0x3024);
        return;
    case 0x3024:
        if (func_ov06_0228C88C() == 0) {
            return;
        }
        sub_0202eb88(5);
        if (o->f28 == 0) {
            func_arm9_020D1450(o, 0x2000);
            return;
        }
        if (o->f28 != 1) {
            return;
        }
        func_arm9_020D1450(o, 0x3025);
        return;
    case 0x3025:
        if (sub_020ccba0(0) == 1) {
            return;
        }
        if (sub_020ccba0(1) == 1) {
            return;
        }
        sub_0204bf00();
        h = o->f38;
        if (h >= 0) {
            sub_020cccac(1, h);
            o->f38 = -1;
        }
        func_arm9_020D2A70(1, 3);
        if (o->f3c >= 0) {
            sub_020cccac(0, o->f3c);
            o->f3c = -1;
        }
        func_arm9_020D2A70(0, 3);
        sub_020823e8(g_arm9_021F8144);
        return;
    }
}

/* 0x020D2184 */
void func_arm9_020D2184(Work020D142C *o)
{
    switch (o->state) {
    case 0x3008:
        func_ov06_0228BCEC();
        sub_0204f25c(2);
        func_arm9_020D1450(o, 0x3009);
        return;
    case 0x3009:
        if (func_ov06_0228BD4C() != 0) {
            func_ov06_0228F164(&g_021357C8.farms[o->f2c], g_021357C8.digimon);
            func_arm9_020D1450(o, 0x300a);
        }
        return;
    case 0x300a:
        if (func_ov06_0228F1E4() != 0) {
            func_arm9_020D1450(o, 0x300b);
        }
        return;
    case 0x300b:
        func_arm9_020D1450(o, 0x300c);
        return;
    case 0x300c:
        sub_0204ef08(2, -1, 0xf);
        func_ov06_0228BBE0(1, 1);
        func_ov06_0228BC7C(sub_020cd158(o->f2c), g_021357C8.digimon, g_021357C8.items);
        sub_0204e848(0, 1);
        func_ov06_0228E830(o->f28);
        func_ov06_0228CB04();
        func_arm9_020D1450(o, 0x3002);
        break;
    }
}

/* 0x020D22AC */
void func_arm9_020D22AC(Work020D142C *o)
{
    s32 r;

    switch (o->state) {
    case 0x300d:
        func_ov06_0228BCEC();
        func_arm9_020D1450(o, 0x300e);
        return;
    case 0x300e:
        if (func_ov06_0228BD4C() != 0) {
            sub_0204e848(0, 1);
            func_ov06_0228BBE0(0x12, 3);
            func_ov06_0228BC7C(sub_020cd158(o->f2c), g_021357C8.digimon, g_021357C8.items);
            func_arm9_020D1450(o, 0x300f);
        }
        return;
    case 0x300f:
        func_ov06_0228A2D4(1, 1, 0);
        func_ov06_0228A3CC(0, sub_020cd158(o->f2c), g_021357C8.digimon, g_021357C8.items);
        func_arm9_020D1450(o, 0x3010);
        return;
    case 0x3010:
        if (sub_020cccd4(3) == 0) {
            r = func_ov06_0228BCDC();
            func_ov06_0228A3CC(r, sub_020cd158(o->f2c), g_021357C8.digimon, g_021357C8.items);
        }
        if (func_ov06_0228BD68() == 3) {
            sub_0204bfa4(3);
            func_arm9_020D1450(o, 0x3011);
        }
        return;
    case 0x3011:
        func_ov06_0228A3A0(1, 0);
        func_arm9_020D1450(o, 0x3012);
        return;
    case 0x3012:
        func_ov06_0228BCEC();
        func_arm9_020D1450(o, 0x3013);
        return;
    case 0x3013:
        if (func_ov06_0228A384() != 0) {
            if (func_ov06_0228BD4C() != 0) {
                func_ov06_0228BBE0(1, 1);
                func_ov06_0228BC7C(sub_020cd158(o->f2c), g_021357C8.digimon, g_021357C8.items);
                sub_0204e848(0, 1);
                func_ov06_0228E830(o->f28);
                func_arm9_020D1450(o, 0x3002);
            }
        }
        return;
    }
}

/* 0x020D2488 */
void func_arm9_020D2488(Work020D142C *o)
{
    switch (o->state) {
    case 0x3014:
        func_ov06_0228BCEC();
        func_arm9_020D1450(o, 0x3015);
        break;
    case 0x3015:
        if (func_ov06_0228BD4C() != 0) {
            if ((sub_02080aac() & 0x2000) != 0) {
                sub_02292de8(0);
            } else {
                sub_02292de8(sub_020cd158(o->f2c));
            }
            func_arm9_020D1450(o, 0x3016);
        }
        break;
    case 0x3016:
        if (sub_02292e38() == 1) {
            func_arm9_020D1450(o, 0x3017);
        }
        break;
    case 0x3017:
        func_arm9_020D1450(o, 0x3018);
        break;
    case 0x3018:
        func_ov06_0228BBE0(1, 1);
        func_ov06_0228BC7C(sub_020cd158(o->f2c), g_021357C8.digimon, g_021357C8.items);
        sub_0204e848(0, 1);
        func_ov06_0228E830(o->f28);
        func_arm9_020D1450(o, 0x3002);
        break;
    }
}

/* 0x020D259C */
void func_arm9_020D259C(Work020D142C *o)
{
    s32 f;

    switch (o->state) {
    case 0x3019:
        func_ov06_0228BCEC();
        func_arm9_020D1450(o, 0x301a);
        break;
    case 0x301a:
        if (func_ov06_0228BD4C() != 0) {
            if (o->f28 != 0x20002) {
                f = 1;
            } else {
                f = 0;
            }
            func_ov06_02289E34(sub_020cd158(o->f2c), f);
            func_arm9_020D1450(o, 0x301b);
        }
        break;
    case 0x301b:
        if (func_ov06_02289E98() == 1) {
            func_arm9_020D1450(o, 0x301c);
        }
        break;
    case 0x301c:
        func_arm9_020D1450(o, 0x301d);
        break;
    case 0x301d:
        func_ov06_0228BBE0(1, 1);
        func_ov06_0228BC7C(sub_020cd158(o->f2c), g_021357C8.digimon, g_021357C8.items);
        sub_0204e848(0, 1);
        func_ov06_0228E830(o->f28);
        func_arm9_020D1450(o, 0x3002);
        break;
    }
}

/* 0x020D26B4 */
void func_arm9_020D26B4(Work020D142C *o)
{
    switch (o->state) {
    case 0x301e:
        func_ov06_0228BCEC();
        func_arm9_020D1450(o, 0x301f);
        return;
    case 0x301f:
        if (func_ov06_0228BD4C() == 0) {
            return;
        }
        func_ov06_022935A0(sub_020cd158(o->f2c));
        func_arm9_020D1450(o, 0x3020);
        return;
    case 0x3020:
        if (func_ov06_0229361C() == 0) {
            return;
        }
        func_arm9_020D1450(o, 0x3021);
        return;
    case 0x3021:
        func_arm9_020D1450(o, 0x3022);
        return;
    case 0x3022:
        func_ov06_0228BBE0(1, 1);
        func_ov06_0228BC7C(sub_020cd158(o->f2c), g_021357C8.digimon, g_021357C8.items);
        sub_0204e848(0, 1);
        func_ov06_0228E830(o->f28);
        func_arm9_020D1450(o, 0x3002);
        return;
    }
}

/* 0x020D27B0 */
void func_arm9_020D27B0(Work020D142C *o)
{
    switch (o->state) {
    case 0x2005:
        sub_0204f208(2);
        sub_0204f25c(2);
        if (o->f38 >= 0) {
            sub_020cccac(1, o->f38);
            o->f38 = -1;
        }
        func_arm9_020D2A70(1, 3);
        if (o->f3c >= 0) {
            sub_020cccac(0, o->f3c);
            o->f3c = -1;
        }
        func_arm9_020D2A70(0, 3);
        func_arm9_020D1450(o, 0x2006);
        return;
    case 0x2006:
        sub_020eb360(g_021357C8.digimon, g_021357C8.farms, g_021357C8.items, 0);
        func_arm9_020D1450(o, 0x2007);
        return;
    case 0x2007:
        if (sub_020eb3ec() != 0) {
            func_arm9_020D1450(o, 0x2008);
        }
        return;
    case 0x2008:
        sub_0204edbc(2, -1, 0xf);
        sub_0204ef08(2, -1, 0xf);
        func_arm9_020D1450(o, 0x2009);
        return;
    case 0x2009:
        func_arm9_020D1450(o, 0x1000);
        return;
    }
}

/* 0x020D28EC */
void func_arm9_020D28EC(s32 a, s32 b, s32 c, s32 d)
{
    Off020D28EC z = {0, 0};
    func_arm9_020D2948(a, b, c, d, g_arm9_0211C050, z);
}

/* 0x020D2948 */
u16 func_arm9_020D2948(u32 flags, s32 idx, s32 p3, s32 a, Box8 box, Off020D28EC off)
{
    u8 buf[0x18];
    u32 s = (flags & 1) == 0;

    if (g_arm9_0212EB34[s][idx] != 0xffff) {
        func_arm9_020D2A70(flags, idx);
    }
    sub_0204a3fc(p3, buf);
    if ((flags & 1) != 0) {
        g_arm9_0212EB34[0][idx] = sub_0204b184(buf, idx, 0xffff, a, off.x, off.y, box.w, box.h, box.x, box.y);
    } else {
        g_arm9_0212EB34[1][idx] = sub_0204b20c(buf, idx, 0xffff, a, off.x, off.y, box.w, box.h, box.x, box.y);
    }
    return g_arm9_0212EB34[s][idx];
}

/* 0x020D2A70 */
void func_arm9_020D2A70(u32 flags, s32 idx)
{
    u32 s = (flags & 1) == 0;

    if (g_arm9_0212EB34[s][idx] == 0xffff) {
        return;
    }
    if ((flags & 1) != 0) {
        sub_0204b934(idx, g_arm9_0212EB34[0][idx]);
        g_arm9_0212EB34[0][idx] = 0xffff;
        sub_0204a8e0((u8)idx, 0, 0, 0x20, 0x18, 0);
    } else {
        sub_0204b99c(idx, g_arm9_0212EB34[1][idx]);
        g_arm9_0212EB34[1][idx] = 0xffff;
        sub_0204a984((u8)idx, 0, 0, 0x20, 0x18, 0);
    }
}

/* 0x020D2B48 */
s32 func_arm9_020D2B48(void *text, s32 cnt, s32 x, Box8 box, s32 n)
{
    u16 *p0 = text;
    s32 i;
    i = 0;
    for (; i < cnt; i++) {
        sub_0207f064(box.x, box.y, sub_0203deb4(p0[i]), 2, n, x, box.w);
        box.y += box.h;
        n += box.h * box.w;
    }
    return n;
}

/* 0x020D2BE8 */
s32 func_arm9_020D2BE8(u8 screen, void *text, s32 cnt, s32 x, Box8 box, s32 n)
{
    u16 *p0 = text;
    s32 i;

    for (i = 0; i < cnt; i++) {
        sub_02051724(screen, box.x, box.y, box.w, box.h, sub_0203deb4(p0[i]), (u16)n, 2, x);
        box.y += box.h;
        n += box.w * box.h;
    }
    return n;
}

/* 0x020D2C94 */
s32 func_arm9_020D2C94(void *text, s32 x, Box8 box, s32 n)
{
    sub_0207f064(box.x, box.y, text, 2, n, x, box.w);
    return box.h * box.w + n;
}

/* 0x020D2CE8 */
s32 func_arm9_020D2CE8(u8 screen, void *text, s32 c, Box8 box, s32 e, s32 f)
{
    sub_02051724(screen, box.x, box.y, box.w, box.h, text, (u16)f, e, c);
    return box.h * box.w + f;
}

/* 0x020D2D58 */
s32 func_arm9_020D2D58(void *tbl, s32 key)
{
    s32 v;
    v = func_arm9_020D2D78(tbl, key);
    if (v != -1) {
        return sub_02030698(v);
    }
    return 0xFFFF;
}

/* 0x020D2D78 */
s32 func_arm9_020D2D78(u8 *tbl, s32 key)
{
    s32 i;
    u8 *p;

    i = 0;
    p = tbl;
    do {
        if (key == *(s32 *)p) {
            return *(s32 *)(tbl + i * 0x164 + 4);
        }
        i++;
        p += 0x164;
    } while (i < 0x28);
    return -1;
}

/* 0x020D2DB4 */
u8 func_arm9_020D2DB4(s32 i)
{
    if (i < 0 || i >= 9) {
        i = 0;
    }
    return g_arm9_0212EB44[i];
}

/* 0x020D2DD8 */
s32 func_arm9_020D2DD8(void *o, s32 *out)
{
    SaveFarm *farm = o;
    SaveItem *item;
    s32 n;
    s32 i;
    s32 k;
    s32 j;
    s32 v;

    for (i = 0; i < 8; i++) {
        out[i] = 0x30;
    }
    n = 0;
    k = n;
    for (i = 0; i < 8; i++) {
        if (farm->items[i] != 0) {
            item = sub_020cdda0(g_021357C8.items, farm->items[i]);
            v = sub_020ce9c4(item->kind);
            if (v != 0x2f) {
                j = 0;
                if (n > 0) {
                    do {
                        if (v == out[j]) {
                            break;
                        }
                        j++;
                    } while (j < n);
                }
                if (j == n) {
                    out[n] = v;
                    n++;
                }
            }
        }
    }
    return n;
}

/* 0x020D2E7C */
u16 *func_arm9_020D2E7C(void *mon)
{
    DigimonData *m = mon;
    s32 r;
    if (m == 0) return g_arm9_0212EB2C;
    if (sub_02030b2c(m->id) != -1) return sub_0203deb4(0x12);
    r = sub_020cd834(m->id, g_021357C8.farms);
    if (r >= 0) return sub_020cd308(&g_021357C8.farms[r]);
    return sub_0203deb4(0x13);
}
