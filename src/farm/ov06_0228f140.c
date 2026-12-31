/* Overlay 6, file 0228F140, made from src\ov06\func_<ADDR>.c: 6 functions 0x0228F140-0x0228FA88.
 * .bss 0x02298B3C (4). */
#include "types.h"
#include "shared/arm9_lib.h"
#include "shared/arm9_lib_b.h"
#include "shared/arm9_lib_c.h"
#include "shared/structs.h"
#include "shared/structs_b.h"
#include "shared/structs_c.h"
#include "shared/arm9_game.h"
#include "shared/arm9_game_b.h"
#include "shared/arm9_game_c.h"
#include "shared/overlays.h"
#include "shared/globals.h"
#include "shared/globals_b.h"
#include "shared/globals_c.h"
#include "shared/ov06.h"
#include "shared/ov14.h"
#include "shared/arm9_args.h"

/* Own data: .bss 0x02298B3C, the task id */
s32 g_02298b3c;

typedef struct { u8 pad0[0x10]; void *f10; u8 pad14[8]; s32 f1c; SaveFarm *f20; DigimonData *f24; s32 f28; s32 f2c; s32 f30; u8 f34; u8 f35; u8 pad36[2]; s32 f38; s32 f3c; s32 f40; s16 f44; } Obj0228F164;
typedef struct { u8 pad0[0x28]; s32 f28; } Obj0228F2CC;
typedef struct {
    u8 pad0[0x1c];
    s32 f1c;
    SaveFarm *f20;
    DigimonData *f24;
    s32 f28;
    s32 f2c;
    s32 f30;
    u8 f34;
    u8 pad35[3];
    s32 f38;
    s32 f3c;
    s32 f40;
    s16 f44;
    u8 pad46[2];
    s32 f48;
    s32 f4c;
    s16 f50;
    s16 f52;
    u8 f54;
} Obj0228F340;

/* Own functions (the others stand in ov06.h) */
void *func_ov06_0228F140(void);
void func_ov06_0228F200(Obj0228F164 *o);
void func_ov06_0228F2CC(void);

/* 0x0228F140 */
void *func_ov06_0228F140(void)
{
    if (g_02298b3c != 0) {
        return sub_02082478(g_02298b3c);
    }
    return 0;
}

/* 0x0228F164 */
void func_ov06_0228F164(void *farm, void *digimon)
{
    Obj0228F164 *o = sub_02082320(func_ov06_0228F340, 0x110);
    o->f10 = func_ov06_0228F2CC;
    o->f20 = farm;
    o->f24 = digimon;
    o->f28 = -1;
    o->f2c = -1;
    o->f30 = -1;
    o->f34 = 0xFF;
    o->f35 = 0;
    o->f38 = -1;
    o->f3c = 0;
    o->f40 = 0;
    o->f44 = 0;
    func_ov06_0228F200(o);
    g_02298b3c = sub_020824b8(o);
}

/* 0x0228F1E4 */
s32 func_ov06_0228F1E4(void)
{
    return g_02298b3c == 0;
}

/* 0x0228F200 */
void func_ov06_0228F200(Obj0228F164 *o)
{
    sub_0204edbc(4, -1, 0x1f);
    sub_0204edbc(5, -1, 0xf);
    sub_0204edbc(1, -1, 0xf);
    sub_0204edbc(2, -1, 0xf);
    sub_0204ef08(2, -1, 8);
    sub_0204ef08(1, -1, 9);
    o->f1c = 0;
    o->f28 = sub_0207aaa8(0x16e, 0x10, 0xc0, 10, 0);
    sub_0207d358(o->f28, 3);
    sub_02060440(0x100);
    func_ov06_0228C8A8(-1, -1, -1);
    sub_02285174(0, 0xd, 0);
}

/* 0x0228F2CC */
void func_ov06_0228F2CC(void)
{
    Obj0228F2CC *o = sub_0208245c();
    sub_02286090();
    func_ov06_0228CAA0();
    if (o->f28 >= 0) {
        sub_0207ad14(o->f28);
        o->f28 = -1;
    }
    sub_0204f208(4);
    sub_0204f208(5);
    sub_0204f208(1);
    sub_0204f208(2);
    sub_0204f25c(1);
    sub_0204f25c(2);
    sub_020604e8();
    g_02298b3c = 0;
}

/* 0x0228F340 */
void func_ov06_0228F340(void)
{
    Obj0228F340 *o;
    s32 r5;
    s32 r6;
    s32 r7;
    s32 r8;
    s32 rr;
    s32 res;
    u8 *q;
    s32 kind;

    o = (Obj0228F340 *)func_ov06_0228F140();
    r5 = 0;
    r6 = 0;
    r7 = func_ov06_0228CC28();

    switch (o->f1c) {
    case 0:
        if (sub_0208113c() != 0) {
            if (sub_020cc8e4(1) == 1 && sub_0208114c() != 0) {
                r8 = sub_0208118c();
                rr = sub_0208119c();
                res = sub_0202c064((u16)o->f28, (s16)r8, (s16)rr);
                if (res == 1) {
                    r6 = 1;
                } else if (r7 >= 0) {
                    if (r7 == o->f2c) {
                        r5 = 1;
                    }
                }
            }
        } else {
            if (sub_02080abc() & 2) {
                r6 = 1;
            } else if (sub_02080abc() & 1) {
                if (r7 >= 0) {
                    r5 = 1;
                }
            }
        }
        if (r5 == 1) {
            o->f34 = 0xff;
            o->f38 = func_ov06_0228CC50(r7);
            if (o->f38 != -1) {
                o->f3c = o->f20->id;
                o->f40 = o->f20->members[r7];
                o->f44 = func_ov06_02283DE0(o->f40, o->f3c);
                if (o->f28 >= 0) {
                    sub_0207c1e8(o->f28, 0x10);
                }
                sub_0202ea98(0xc4e);
                if (sub_02030c10(o->f40) & 8) {
                    o->f1c = 0xa;
                } else {
                    o->f1c = 0x1e;
                }
                break;
            }
        }
        if (r6 == 1) {
            sub_0204bfa4(3);
            sub_020823e8(g_02298b3c);
        }
        break;

    case 0xa:
        sub_0203db84(r5, sub_0203d76c(o->f40));
        o->f34 = sub_0203e578(0x1f8);
        sub_0203ebf8(o->f34, r5, (s16)sub_02032aa4(o->f40));
        sub_0203ebf8(o->f34, 1, (s16)o->f38);
        o->f1c = 0x14;
        break;

    case 0x14:
        if (sub_0203e924(o->f34) == 1) {
            break;
        }
        if (sub_0203e908(0xffff801d) == 1) {
            o->f1c = 0x2328;
        } else {
            o->f1c = 0x1e;
        }
        break;

    case 0x1e:
        func_ov06_022845C8((u16)o->f38, o->f40, o->f3c, o->f44);
        o->f1c = 0x28;
        break;

    case 0x28:
        if (func_ov06_022845AC() == 1) {
            break;
        }
        if (sub_0202eafc(0xc4e) == 0) {
            o->f1c = 0x2328;
            break;
        }
        if ((sub_02030c10(o->f40) & 0x10) == 0) {
            o->f1c = 0x2328;
            break;
        }
        sub_020cca80(r5, r5, 4);
        o->f1c = 0x32;
        break;

    case 0x32:
        if (sub_020ccba0(r5) == 1) {
            break;
        }
        func_ov06_0228CCFC();
        q = sub_02062370(o->f38);
        o->f50 = *(s16 *)(q + 2);
        o->f52 = *(s16 *)(q + 6);
        o->f48 = *(s32 *)((u8 *)sub_02032ae4(o->f40) + 4);
        sub_02034d00(sub_02032ae4(o->f40));
        o->f4c = *(s32 *)((u8 *)sub_02032ae4(o->f40) + 4);
        func_ov06_0228CAA0();
        func_ov06_0228CE1C();
        func_ov06_0228CEBC();
        o->f1c = 0x64;
        break;

    case 0x64:
        o->f54 = sub_0203e578(0xe9);
        sub_0203ebf8(o->f54, r5, (s16)sub_02030698(o->f48));
        sub_0203ebf8(o->f54, 1, (s16)sub_02030698(o->f4c));
        sub_0203ebf8(o->f54, 2, o->f50);
        sub_0203ebf8(o->f54, 3, o->f52);
        sub_020cc960(r5, r5, 4);
        o->f1c = 0x6e;
        break;

    case 0x6e:
        if (sub_0203e924(o->f54) == 1) {
            break;
        }
        func_ov06_02285FE4(o->f40);
        sub_0204f25c(1);
        sub_0204f25c(2);
        o->f1c = 0x78;
        break;

    case 0x78:
        q = sub_02032ae4(o->f40);
        sub_020588f8(*(s32 *)q);
        sub_02058898(1, 1, 8, q + 8);
        sub_02058854();
        sub_020588d4(8, 3);
        sub_020586dc();
        o->f1c = 0x82;
        break;

    case 0x82:
        if (sub_02058700() == 0) {
            break;
        }
        sub_0204ef08(2, -1, 8);
        sub_0204ef08(1, -1, 9);
        func_ov06_02285FE4(o->f40);
        sub_0205ecc8(0x83, 1);
        func_ov06_0228CE64(o->f20->items, g_021357C8.items);
        func_ov06_0228CDA8(o->f20->members, g_021357C8.digimon, 1);
        func_ov06_0228C8A8(-1, -1, -1);
        o->f1c = 0x238c;
        break;

    case 0x2328:
        func_ov06_0228CCFC();
        /* fall through */
    case 0x238c:
        switch (o->f44) {
        case 0x3a:
        case 0x3b:
            sub_0202e6c8(0x10);
            break;
        case 0x3d:
        case 0x3e:
        case 0x3f:
            sub_0202e678(o->f3c, 0x20);
            break;
        case 0x40:
        case 0x41:
        case 0x42:
        case 0x43:
        case 0x44:
        case 0x45:
        case 0x46:
        case 0x47:
        case 0x48:
        case 0x49:
            sub_0202e678(o->f3c, 0x40);
            break;
        case 0x22:
            sub_0202e5d4(o->f40, 0x80);
            break;
        case 0x23:
        case 0x24:
        case 0x25:
        case 0x26:
            sub_0202e5d4(o->f40, 0x100);
            break;
        case 0x27:
            sub_0202e5d4(o->f40, 0x200);
            break;
        case 0x4e:
            q = sub_020cd7fc(o->f40);
            if (sub_0202e610(*(s32 *)q, o->f40, 0x20) != 0) {
                *(s32 *)(q + 0x70) = o->f40;
            }
            sub_0202e5f0(o->f40, 0xffff);
            sub_0202e5d4(o->f40, 2);
            break;
        default:
            break;
        }
        if (o->f44 != 0x4e) {
            sub_0202e5d4(o->f40, 1);
        }
        o->f1c = 0x23f0;
        break;

    case 0x23f0:
        sub_0202ea98(0xc4e);
        if (o->f28 >= 0) {
            sub_0207c2bc(o->f28, 0x10);
        }
        o->f1c = 0;
        break;

    default:
        break;
    }

    if (sub_020cccd4(7) == 0 && o->f30 != r7 && sub_0202eafc(0xc4e) == 0) {
        if (r7 == -1) {
            func_ov06_02285FC4(0);
        } else {
            func_ov06_02285FC4(o->f20->members[r7]);
        }
        o->f30 = r7;
    }
    o->f2c = r7;
}
