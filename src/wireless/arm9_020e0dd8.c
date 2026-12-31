/* arm9_020e0dd8, 8 functions 0x020E0DD8-0x020E1630: exchange of the two players' profiles (the description is a
 * GUESS). Merged from src\arm9\func_<ADDR>.c. */
#include "types.h"
#include "nitro_hwreg.h"
#include "shared/arm9_lib.h"
#include "shared/arm9_lib_h.h"
#include "shared/arm9_game.h"
#include "shared/arm9_game_b.h"
#include "shared/arm9_game_f.h"
#include "shared/arm9_game_h.h"
#include "shared/globals.h"
#include "shared/structs_h.h"
#include "shared/arm9_args.h"

/* Object of the task 020E101C */
typedef struct ProfileTask {
    u8 task[0x10];
    void (*unk10)(void); /* 020E0FE4 */
    u8 unk14[8];
    s32 state; /* 0x1c */
    s32 wait; /* 0x20 */
    WirelessProfile mine; /* 0x24 */
    s32 received; /* 0x54 */
    WirelessProfile theirs; /* 0x58 */
    s32 kind; /* 0x88: argument of 020E0E30 */
} ProfileTask;

ProfileTask *func_arm9_020E0DD8(void);
void func_arm9_020E0DFC(void);
void func_arm9_020E0E9C(ProfileTask *o);
void func_arm9_020E0FE4(void);
void func_arm9_020E101C(void);
void func_arm9_020E1470(ProfileTask *o);

u32 g_arm9_021FA898;

/* 0x020E0DD8 */
ProfileTask *func_arm9_020E0DD8(void)
{
    u32 v = g_arm9_021FA898;
    if (v != 0) {
        return sub_02082478(v);
    }
    return 0;
}

/* 0x020E0DFC */
void func_arm9_020E0DFC(void)
{
    ProfileTask *p = func_arm9_020E0DD8();
    void *q;

    if (p == NULL) {
        return;
    }
    q = sub_020dc3ac();
    if (q == NULL) {
        return;
    }
    sub_020075bc(q, &p->theirs, 0x30);
    p->received = 1;
}

/* 0x020E0E30 */
void func_arm9_020E0E30(s32 a)
{
    ProfileTask *o = sub_02082320(func_arm9_020E101C, 0x110);
    o->unk10 = func_arm9_020E0FE4;
    o->state = 0;
    o->kind = a;
    func_arm9_020E0E9C(o);
    g_arm9_021FA898 = sub_020824b8(o);
}

/* 0x020E0E80 */
s32 func_arm9_020E0E80(void)
{
    return g_arm9_021FA898 == 0;
}

/* 0x020E0E9C */
void func_arm9_020E0E9C(ProfileTask *o)
{
    s32 i;
    volatile u16 *reg = (volatile u16 *)REG_POWCNT_ADDR;

    sub_0202de40();
    sub_0202de5c();
    sub_0202eb88(0xb);
    *reg = *reg | 0x8000;
    for (i = 0; i < 4; i++) {
        sub_0204b62c(i, 0, 0);
        sub_0204b64c(i, 0, 0);
    }
    sub_0204e82c(0, 1);
    sub_0204e848(0, 1);
    sub_020d3a8c(1, 0, 2);
    sub_020d3aa4(0);
    sub_0204ef08(2, -1, 0xf);
    sub_02007528(&o->mine, 0, 0x30);
    sub_020075bc(g_021357C8.name, o->mine.name, 0xc);
    o->mine.unk10 = (sub_020cc8c4() == 1) + 0x10;
    o->mine.unk14 = g_021357C8.unk234;
    o->mine.unk18 = g_021357C8.unk24C;
    sub_020075bc(g_021357C8.unk5248, o->mine.unk20, 0x10);
    o->mine.unk1C = g_021357C8.unk3A2C;
    sub_020d9a9c(func_arm9_020E0DFC);
    o->received = 0;
    sub_020d8ddc(8, 0, 0);
    o->state = 0;
}

/* 0x020E0FE4 */
void func_arm9_020E0FE4(void)
{
    sub_0208245c();
    sub_020d9a9c(0);
    sub_020d8ecc();
    sub_0204f25c(2);
    sub_0202de40();
    sub_0202de5c();
    g_arm9_021FA898 = 0;
}

/* 0x020E101C */
void func_arm9_020E101C(void)
{
    ProfileTask *obj;
    s32 st;
    u16 *r5;
    s32 v;
    u32 t0;
    u32 t1;
    u32 t2;
    u16 *p;
    u16 *q;

    obj = sub_0208245c();
    st = obj->state;

    switch (st) {
    case 0:
        sub_020d2ee8(0, 0, 0);
        sub_020cc960(1, 0, 4);
        sub_020cc960(0, 0, 4);
        obj->state = 0x64;
        return;

    case 0x64:
        if (sub_020ccba0(0) == 1) {
            return;
        }
        if (sub_020ccba0(1) == 1) {
            return;
        }
        if (sub_020d99ec() != 0) {
            sub_020d9a2c();
            obj->state = 0x1f4;
            return;
        }
        if (sub_020d9a74() == 0) {
            return;
        }
        sub_020d9a84(&obj->mine, 0x30, 1);
        obj->state = 0x65;
        return;

    case 0x65:
        if (sub_020d9a90() != 0) {
            obj->state = 0x66;
        }
        return;

    case 0x66:
        if (sub_020d99ec() != 0) {
            sub_020d9a2c();
            obj->state = 0x1f4;
            return;
        }
        if (obj->received == 0) {
            return;
        }
        sub_020d9ad8(&obj->theirs);
        obj->state = 0xc8;
        return;

    case 0xc8:
        r5 = sub_0204a05c(0x20);
        sub_0203db84(0, (u16 *)obj->theirs.name);
        v = obj->theirs.unk10 & 0xf;
        if (v == 0) {
            sub_0203db84(1, sub_0203df14(0x3a));
        } else if (v == 1) {
            sub_0203db84(1, sub_0203df14(0x3b));
        } else {
            sub_0203db84(1, sub_0203df14(0x3c));
        }
        sub_02033fb8(obj->theirs.unk18, &t0, &t1, &t2);
        p = sub_0203da18(t0, r5, 0);
        *p = 0xd;
        q = sub_0203d86c(t1, 2, p + 1, 1);
        *q = 0xd;
        q = sub_0203d86c(t2, 2, q + 1, 1);
        *q = 0xffff;
        sub_0203db84(2, r5);
        p = sub_0203da18(obj->theirs.unk1C, r5, 0);
        *p = 0xffff;
        sub_0203db84(3, r5);
        p = sub_0203da18(obj->theirs.unk20[2], r5, 0);
        *p = 0xffff;
        sub_0203db84(4, r5);
        p = sub_0203da18(obj->theirs.unk20[3], r5, 0);
        *p = 0xffff;
        sub_0203db84(5, r5);
        p = sub_0203da18(obj->theirs.unk20[4], r5, 0);
        *p = 0xffff;
        sub_0203db84(6, r5);
        sub_020d3ad4(0x40, -1);
        obj->wait = 0x12c;
        obj->state = 0xc9;
        return;

    case 0xc9:
        if (sub_020d99ec() != 0) {
            sub_020d9a2c();
            sub_020d3b34();
            obj->state = 0x1f4;
            return;
        }
        v = obj->wait;
        if (v > 0) {
            obj->wait = v - 1;
            return;
        }
        sub_020d3b34();
        obj->state = 0x1f4;
        return;

    case 0x1f4:
        sub_020cca80(1, 0, 4);
        sub_020cca80(0, 0, 4);
        obj->state = 0x1f5;
        return;

    case 0x1f5:
        if (sub_020ccba0(0) == 1) {
            return;
        }
        if (sub_020ccba0(1) == 1) {
            return;
        }
        sub_020d2f58();
        obj->state = 0x1f6;
        return;

    case 0x1f6:
        if (sub_020d2f78() == 0) {
            return;
        }
        if (sub_020d9a54() == 0) {
            func_arm9_020E1470(obj);
        }
        sub_020823e8(g_arm9_021FA898);
        return;

    default:
        return;
    }
}

/* 0x020E1470 */
void func_arm9_020E1470(ProfileTask *o)
{
    s32 f;

    f = 0;
    if (sub_020cc8c4() != 0) {
        if ((o->theirs.unk10 & 0xf) == 0) {
            if (sub_0202eafc(72) == 0) {
                sub_0202ea00(72);
                f = 1;
            }
        }
    } else {
        if ((o->theirs.unk10 & 0xf) == 1) {
            if (sub_0202eafc(72) == 0) {
                sub_0202ea00(72);
                f = 1;
            }
        }
    }
    if (sub_0202eafc(0xc49) != 0) {
        if (sub_0202eafc(73) == 0) {
            sub_0202ea00(73);
            f = 1;
        }
        if (o->kind == 0) {
            if (sub_0202eafc(78) == 0) {
                sub_0202ea00(78);
                f = 1;
            }
        } else if (o->kind == 1) {
            if (sub_0202eafc(79) == 0) {
                sub_0202ea00(79);
                f = 1;
            }
        }
    } else {
        if (sub_0202eafc(71) == 0) {
            sub_0202ea00(71);
            f = 1;
        }
        if (o->kind == 0) {
            if (sub_0202eafc(76) == 0) {
                sub_0202ea00(76);
                f = 1;
            }
        } else if (o->kind == 1) {
            if (sub_0202eafc(77) == 0) {
                sub_0202ea00(77);
                f = 1;
            }
        } else if (o->kind == 2) {
            if (sub_0202eafc(74) == 0) {
                sub_0202ea00(74);
                f = 1;
            }
        } else if ((u32)(o->kind - 3) <= 1) {
            if (sub_0202eafc(75) == 0) {
                sub_0202ea00(75);
                f = 1;
            }
        }
    }
    if (f != 0) {
        sub_020d9ac4();
    }
}
