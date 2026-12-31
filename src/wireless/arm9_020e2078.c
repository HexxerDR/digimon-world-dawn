/* arm9_020e2078, 16 functions 0x020E2078-0x020E3814: trade of Digimon through a farm of the partner (the description
 * is a GUESS). Merged from src\arm9\func_<ADDR>.c. */
#include "types.h"
#include "nitro_hwreg.h"
#include "shared/arm9_lib.h"
#include "shared/arm9_lib_h.h"
#include "shared/arm9_game.h"
#include "shared/arm9_game_b.h"
#include "shared/arm9_game_c.h"
#include "shared/arm9_game_f.h"
#include "shared/arm9_game_h.h"
#include "shared/globals.h"
#include "shared/structs.h"
#include "shared/structs_h.h"
#include "shared/arm9_args.h"
#include "shared/overlays.h"
#include "shared/overlays_h.h"
#include "shared/ov06.h"
#include "shared/ov14.h"

/* Object of the task 020E210C */
typedef struct LinkTask {
    u8 task[0x10];
    void (*unk10)(void); /* 020E20E8 */
    u8 unk14[8];
    s32 state; /* 0x1c */
    s32 wait; /* 0x20 */
} LinkTask;

/* Object of the task 020E2510 */
typedef struct WarnTask {
    u8 task[0x1c];
    s32 state; /* 0x1c */
    s32 reason; /* 0x20: 0 = 020340E0, 1 = 020304F4 */
} WarnTask;

/* Object of the task 020E2988 */
typedef struct TradeTask {
    u8 task[0x10];
    void (*unk10)(void); /* 020E296C */
    u8 unk14[8];
    s32 state; /* 0x1c */
    s32 farm; /* 0x20: shown farm */
    s32 farmCount; /* 0x24 */
    s32 answer; /* 0x28: -1 = none yet */
    s32 result; /* 0x2c: of 020E4620 */
    u16 *partnerName; /* 0x30 */
    DigimonData *digimon; /* 0x34: the three lists of the partner */
    SaveFarm *farms; /* 0x38 */
    SaveItem *items; /* 0x3c */
    DigimonData *taken; /* 0x40 */
    DigimonData *given; /* 0x44 */
    DigimonListState list; /* 0x48 */
    s16 species; /* 0x5c: of 02034AF8 */
    s16 unk5E; /* of 02035818 */
    u8 win; /* 0x60 */
} TradeTask;

void func_arm9_020E20D4(LinkTask *p);
void func_arm9_020E20E8(void);
void func_arm9_020E210C(void);
void func_arm9_020E2510(void);
void func_arm9_020E26A8(void);
void func_arm9_020E2744(void);
void func_arm9_020E27CC(void);
void func_arm9_020E28C0(TradeTask *o);
void func_arm9_020E296C(void);
void func_arm9_020E2988(void);

u32 g_arm9_021FA8B4; /* id of the task 020E2988 */
u32 g_arm9_021FA8AC[2]; /* ids of the tasks [0] 020E210C, [1] 020E2510 */

/* 0x020E2078 */
void func_arm9_020E2078(void)
{
    LinkTask *p = sub_02082320(func_arm9_020E210C, 0x110);
    p->unk10 = func_arm9_020E20E8;
    func_arm9_020E20D4(p);
    g_arm9_021FA8AC[0] = sub_020824b8(p);
}

/* 0x020E20B8 */
s32 func_arm9_020E20B8(void)
{
    return g_arm9_021FA8AC[0] == 0;
}

/* 0x020E20D4 */
void func_arm9_020E20D4(LinkTask *p)
{
    p->state = 100;
    p->wait = 300;
}

/* 0x020E20E8 */
void func_arm9_020E20E8(void)
{
    sub_0208245c();
    sub_0202de40();
    sub_0202de5c();
    g_arm9_021FA8AC[0] = 0;
}

/* 0x020E210C */
void func_arm9_020E210C(void)
{
    LinkTask *o;
    s32 i;

    o = sub_0208245c();
    switch (o->state) {
    case 0:
        sub_0204becc(0x1c);
        sub_0202de40();
        sub_0202de5c();
        sub_0202eb88(0xb);
        {
            volatile u16 *reg = (volatile u16 *)REG_POWCNT_ADDR;
            *reg = *reg | 0x8000;
        }
        for (i = 0; i < 4; i++) {
            sub_0204b62c(i, 0, 0);
            sub_0204b64c(i, 0, 0);
        }
        sub_0204e82c(0, 1);
        sub_0204e848(0, 1);
        sub_020d3a8c(1, 0, 2);
        sub_020d3aa4(0);
        sub_0204ef08(2, -1, 0xf);
        o->state = 1;
        break;
    case 1:
        sub_020d2ee8(0, 0, 0);
        sub_020d8ddc(8, 0, 0);
        sub_020cc960(1, 0, 4);
        sub_020cc960(0, 0, 4);
        o->state = 2;
        break;
    case 2:
        if (sub_020ccba0(0) == 1) return;
        if (sub_020ccba0(1) == 1) return;
        sub_020d3ad4(0x41, -1);
        o->state = 3;
        break;
    case 3:
        if (sub_020d99ec() != 0) {
            sub_020d9a2c();
            o->wait = 0;
        }
        if (o->wait > 0) {
            o->wait--;
            return;
        }
        sub_020d3b34();
        sub_020cca80(1, 0, 4);
        sub_020cca80(0, 0, 4);
        o->state = 4;
        break;
    case 4:
        if (sub_020ccba0(0) == 1) return;
        if (sub_020ccba0(1) == 1) return;
        sub_020d2f58();
        sub_020d8ecc();
        sub_0204f25c(2);
        sub_0202de40();
        sub_0202de5c();
        if (sub_020d99ec() == 0) {
            o->state = 100;
            return;
        }
        sub_020d9a2c();
        o->state = 400;
        break;
    case 100:
        sub_0204becc(0x1c);
        sub_020e0e30(3);
        o->state = 101;
        break;
    case 101:
        if (sub_020e0e80() == 0) return;
        if (sub_020d9a54() == 1) {
            o->state = 400;
        } else {
            o->state = 200;
        }
        break;
    case 200:
        sub_0204becc(0x1c);
        func_ov12_022A51B4(0);
        o->state = 300;
        break;
    case 300:
        if (func_ov12_022A5998() != 0) {
            o->state = 400;
        }
        break;
    case 400:
        sub_020823d8(sub_0208245c());
        break;
    }
}

/* 0x020E23EC */
void func_arm9_020E23EC(void)
{
    WarnTask *o;
    s32 i;
    s32 v = -1;

    if (sub_020340e0() > 0) {
        v = 0;
    }
    if (v == -1) {
        if (sub_020304f4() == 0x28) {
            v = 1;
        }
    }
    if (v == -1) return;
    o = sub_02082320(func_arm9_020E2510, 0x110);
    g_arm9_021FA8AC[1] = sub_020824b8(o);
    o->reason = v;
    sub_0202de40();
    sub_0202de5c();
    sub_0202eb88(0xb);
    {
        volatile u16 *reg = (volatile u16 *)REG_POWCNT_ADDR;
        *reg = *reg | 0x8000;
    }
    for (i = 0; i < 4; i++) {
        sub_0204b62c(i, 0, 0);
        sub_0204b64c(i, 0, 0);
    }
    sub_0204e82c(0, 1);
    sub_0204e848(0, 1);
    sub_020d3a8c(1, 0, 2);
    sub_020d3aa4(0);
    sub_0204ef08(2, -1, 0xf);
    o->state = 0;
}

/* 0x020E24F4 */
s32 func_arm9_020E24F4(void)
{
    if (g_arm9_021FA8AC[1] == 0) {
        return 1;
    }
    return 0;
}

/* 0x020E2510 */
void func_arm9_020E2510(void)
{
    WarnTask *o;

    o = sub_0208245c();
    switch (o->state) {
    case 0:
        sub_020d2ee8(0, 0, 0);
        sub_020cc960(1, 0, 4);
        sub_020cc960(0, 0, 4);
        o->state = 10;
        return;
    case 10:
        if (sub_020ccba0(0) == 1) {
            return;
        }
        if (sub_020ccba0(1) == 1) {
            return;
        }
        if (o->reason == 0) {
            sub_020d3ab4(0x43, -1);
        } else {
            sub_020d3ab4(0x44, -1);
        }
        o->state = 20;
        return;
    case 20:
        if (sub_020d3ae4(0) == -1) {
            return;
        }
        sub_020d3b34();
        sub_020cca80(1, 0, 4);
        sub_020cca80(0, 0, 4);
        o->state = 30;
        return;
    case 30:
        if (sub_020ccba0(0) == 1) {
            return;
        }
        if (sub_020ccba0(1) == 1) {
            return;
        }
        sub_020d2f58();
        o->state = 40;
        return;
    case 40:
        if (sub_020d2f78() == 0) {
            return;
        }
        sub_0204f25c(2);
        sub_0202de40();
        sub_0202de5c();
        sub_020d9a2c();
        sub_020823e8(g_arm9_021FA8AC[1]);
        g_arm9_021FA8AC[1] = 0;
        return;
    }
}

/* 0x020E26A8 */
void func_arm9_020E26A8(void)
{
    s32 i;
    s32 x;
    s32 y;
    sub_0202de40();
    sub_0202de5c();
    sub_0202eb88(0xb);
    reg_GX_POWCNT = reg_GX_POWCNT | 0x8000;
    i = 0;
    x = i;
    y = i;
    for (; i < 4; i++) {
        sub_0204b62c(i, x, x);
        sub_0204b64c(i, y, y);
    }
    sub_0204e82c(0, 1);
    sub_0204e848(0, 1);
    sub_020d3a8c(1, 0xe, 0xd);
    sub_020d3aa4(1);
    sub_0204becc(0x1c);
}

/* 0x020E2744 */
void func_arm9_020E2744(void)
{
    sub_0204edbc(4, -1, 0x1f);
    sub_0204edbc(5, -1, 0xf);
    sub_0204edbc(1, -1, 0xe);
    sub_0204edbc(2, -1, 0xf);
    sub_0204ef08(4, -1, 0xf);
    sub_0204ef08(5, -1, 0xf);
    sub_0204ef08(1, -1, 0xe);
    sub_0204ef08(2, -1, 0xf);
}

/* 0x020E27CC */
void func_arm9_020E27CC(void)
{
    sub_0204f208(4);
    sub_0204f208(5);
    sub_0204f208(1);
    sub_0204f208(2);
    sub_0204f25c(4);
    sub_0204f25c(5);
    sub_0204f25c(1);
    sub_0204f25c(2);
}

/* 0x020E2814 */
void func_arm9_020E2814(void)
{
    TradeTask *o;
    if (sub_020d9d14() == 0) {
        return;
    }
    if (((WirelessParty *)sub_020d9d14())->unk0 != 1) {
        return;
    }
    o = sub_02082320(func_arm9_020E2988, 0x110);
    o->unk10 = func_arm9_020E296C;
    o->state = 0;
    o->farm = 0;
    o->farmCount = 0;
    o->answer = -1;
    o->result = 0;
    o->partnerName = 0;
    o->digimon = 0;
    o->farms = 0;
    o->items = 0;
    o->taken = 0;
    o->given = 0;
    func_arm9_020E28C0(o);
    g_arm9_021FA8B4 = sub_020824b8(o);
}

/* 0x020E28A4 */
s32 func_arm9_020E28A4(void)
{
    return g_arm9_021FA8B4 == 0;
}

/* 0x020E28C0 */
void func_arm9_020E28C0(TradeTask *o)
{
    o->partnerName = 0;
    if (((WirelessProfile *)sub_020d9b24())->unk0 == 1) {
        o->partnerName = (u16 *)((WirelessProfile *)sub_020d9b24())->name;
    }
    {
        o->digimon = ((WirelessParty *)sub_020d9d14())->digimon;
        o->farms = ((WirelessParty *)sub_020d9d14())->farms;
        o->items = ((WirelessParty *)sub_020d9d14())->items;
        o->farm = 0;
        o->farmCount = 0;
        while (o->farmCount < 4) {
            if (o->farms[o->farmCount].id == 0) {
                break;
            }
            o->farmCount = o->farmCount + 1;
        }
        o->answer = -1;
    }
    o->state = 0;
}

/* 0x020E296C */
void func_arm9_020E296C(void)
{
    sub_0208245c();
    g_arm9_021FA8B4 = 0;
}

/* 0x020E2988 */
void func_arm9_020E2988(void)
{
    TradeTask *o;
    s32 r;

    o = sub_0208245c();
    switch (o->state) {
    case 0:
        o->answer = -1;
        o->state = 0x3e8;
        return;
    case 0x3e8:
        if (o->answer != 1) {
            func_arm9_020E26A8();
            sub_0204edbc(2, -1, 0xf);
            sub_0204ef08(2, -1, 0xf);
            sub_020d2ee8(4, 0, 0);
        }
        func_ov06_0228A2D4(0x11, 2, o->partnerName);
        func_ov06_0228BBE0(0x2e, 0);
        func_ov06_0228BC7C(o->farms + o->farm, o->digimon, o->items);
        func_ov06_0228BD78(0x64);
        if (o->answer != 1) {
            sub_020cc960(1, 0, 4);
            sub_020cc960(0, 0, 4);
        }
        o->state = 0x3f2;
        return;
    case 0x3f2:
        if (sub_020ccba0(0) == 1) {
            return;
        }
        if (sub_020ccba0(1) == 1) {
            return;
        }
        func_ov06_0228BD78(0x65);
        o->answer = -1;
        o->state = 0x3fc;
        return;
    case 0x3fc:
        func_ov06_0228A3CC(func_ov06_0228BCDC(), o->farms + o->farm, o->digimon, o->items);
        func_ov06_0228BC7C(o->farms + o->farm, o->digimon, o->items);
        func_ov06_0228BCC0(o->farm + 1, o->farmCount);
        r = func_ov06_0228BD68();
        if (r == 1) {
            if (o->farmCount > 1) {
                o->farm = (o->farm + o->farmCount - 1) % o->farmCount;
            }
            sub_0204bfa4(0);
            return;
        }
        if (r == 2) {
            if (o->farmCount > 1) {
                o->farm = (o->farm + o->farmCount + 1) % o->farmCount;
            }
            sub_0204bfa4(0);
            return;
        }
        if (r == 4) {
            o->answer = 0;
            sub_0204bfa4(1);
            func_ov06_0228A3A0(1, 0);
            func_ov06_0228BCEC();
            o->state = 0x44c;
            return;
        }
        if (r == 3) {
            o->answer = 1;
            sub_0204bfa4(3);
            func_ov06_0228A3A0(1, 0);
            func_ov06_0228BCEC();
            o->state = 0x41a;
        }
        return;
    case 0x41a:
        if (func_ov06_0228A384() == 0) {
            return;
        }
        if (func_ov06_0228BD4C() == 0) {
            return;
        }
        sub_020d3ab4(0xc0, 1);
        o->state = 0x424;
        return;
    case 0x424:
        if (sub_020d3b28() == 1) {
            return;
        }
        r = sub_020d3ae4(1);
        if (r == -1) {
            return;
        }
        sub_020d3b34();
        if (r == 0) {
            o->state = 0x44c;
            return;
        }
        if (r == 1) {
            o->state = 0x3e8;
        }
        return;
    case 0x44c:
        sub_020cca80(1, 0, 4);
        sub_020cca80(0, 0, 4);
        o->state = 0x456;
        return;
    case 0x456:
        if (sub_020ccba0(1) == 1) {
            return;
        }
        if (sub_020ccba0(0) == 1) {
            return;
        }
        sub_020d2f58();
        sub_0204f208(2);
        sub_0204f25c(2);
        o->state = 0x460;
        return;
    case 0x460:
        if (sub_020d2f78() == 0) {
            return;
        }
        if (func_ov06_0228A384() == 0) {
            return;
        }
        if (func_ov06_0228BD4C() == 0) {
            return;
        }
        if (o->answer == 1) {
            o->state = 0x1f40;
            return;
        } else {
            o->state = 0x7d0;
            return;
        }
    case 0x7d0:
        o->taken = 0;
        o->given = 0;
        sub_020e4558(o->result, &o->taken, o->farms + o->farm, o->digimon, o->items);
        o->state = 0x7d1;
        return;
    case 0x7d1:
        r = sub_020e4620();
        o->result = r;
        if (r == 0) {
            return;
        }
        func_arm9_020E26A8();
        if (o->result == 1) {
            o->state = 0;
            return;
        }
        if (o->result == 2) {
            o->state = 0xbb8;
            return;
        }
        if (o->result != 4) {
            return;
        }
        if (o->taken == 0) {
            o->state = 0;
            return;
        } else {
            o->state = 0x1388;
            return;
        }
    case 0xbb8:
        func_arm9_020E26A8();
        sub_020eb360(g_021357C8.digimon, g_021357C8.farms, g_021357C8.items, 1);
        o->state = 0xbb9;
        return;
    case 0xbb9:
        if (sub_020eb3ec() != 0) {
            o->state = 0x7d0;
        }
        return;
    case 0x1388:
        func_arm9_020E26A8();
        sub_02060440(0x100);
        func_arm9_020E2744();
        sub_020d2ee8(4, 0, 0);
        o->list.pages = 0x7f;
        o->list.page = 0;
        o->list.sort = 0;
        o->list.cursor = 0;
        o->list.top = 0;
        o->list.row = 0;
        sub_020e8fec(o->list, 2, 2, 0);
        sub_020e9330(1);
        sub_02285174(0, 7, 0);
        sub_020cc960(1, 0, 4);
        sub_020cc960(0, 0, 4);
        o->state = 0x1389;
        return;
    case 0x1389:
        if (sub_020ccba0(0) == 1) {
            return;
        }
        if (sub_020ccba0(1) == 1) {
            return;
        }
        o->given = 0;
        sub_020e9330(2);
        o->state = 0x138a;
        return;
    case 0x138a:
        r = sub_020e9320();
        if (r == 0) {
            return;
        }
        sub_020e9330(1);
        o->given = 0;
        if (r == 1) {
            o->given = sub_020e9400();
        }
        if (o->given == 0) {
            o->state = 0x1392;
            return;
        }
        if (sub_02030c20(o->given) & 0x10) {
            sub_0204bfa4(4);
            o->state = 0x138d;
            return;
        }
        if ((sub_02030c20(o->given) & 4) == 0) {
            o->state = 0x138b;
            return;
        }
        sub_0204bfa4(4);
        o->state = 0x138e;
        return;
    case 0x138b:
        sub_0203db84(0, sub_020304ec(o->taken));
        sub_0203db84(1, sub_020304ec(o->given));
        sub_020d3ab4(0x185, 0);
        o->state = 0x138c;
        return;
    case 0x138c:
        if (sub_020d3b28() == 1) {
            return;
        }
        r = sub_020d3ae4(1);
        if (r == -1) {
            return;
        }
        sub_020d3b34();
        if (r == 0) {
            o->state = 0x1392;
            return;
        } else {
            o->state = 0x1389;
            return;
        }
    case 0x138d:
        sub_020d3ab4(0x45, -1);
        o->state = 0x138f;
        return;
    case 0x138e:
        sub_020d3ab4(0x46, -1);
        o->state = 0x138f;
        return;
    case 0x138f:
        if (sub_020d3b28() == 1) {
            return;
        }
        if (sub_020d3ae4(0) == -1) {
            return;
        }
        sub_020d3b34();
        o->state = 0x1389;
        return;
    case 0x1392:
        sub_020cca80(1, 0, 4);
        sub_020cca80(0, 0, 4);
        o->state = 0x1393;
        return;
    case 0x1393:
        if (sub_020ccba0(0) == 1) {
            return;
        }
        if (sub_020ccba0(1) == 1) {
            return;
        }
        sub_02286090();
        sub_020e92e4();
        sub_020d2f58();
        sub_020604e8();
        func_arm9_020E27CC();
        o->state = 0x1394;
        return;
    case 0x1394:
        if (sub_020e9304() == 0) {
            return;
        }
        if (sub_020d2f78() == 0) {
            return;
        }
        if (o->given == 0) {
            o->state = 0x7d0;
            return;
        } else {
            o->state = 0x1770;
            return;
        }
    case 0x1770:
        func_arm9_020E26A8();
        sub_020603f0();
        sub_020d2ee8(5, 0, 0);
        o->species = sub_02034af8(o->given, o->taken);
        o->unk5E = sub_02035818(o->given, o->taken);
        sub_02035970(o->species, o->unk5E, o->given, (u16 *)g_021357C8.name, o->taken, o->partnerName);
        sub_020cc960(1, 0, 4);
        sub_020cc960(0, 0, 4);
        o->state = 0x1771;
        return;
    case 0x1771:
        if (sub_020ccba0(1) == 1) {
            return;
        }
        if (sub_020ccba0(0) == 1) {
            return;
        }
        o->win = sub_0203e578(0xe8);
        sub_0203ebf8(o->win, 0, sub_02030698(o->taken->species));
        sub_0203ebf8(o->win, 1, sub_02030698(o->given->species));
        sub_0203ebf8(o->win, 2, 0);
        sub_0203ebf8(o->win, 3, 0);
        sub_0203ebf8(o->win, 4, 0);
        sub_0203ebf8(o->win, 5, 0);
        sub_0203ebf8(o->win, 6, sub_02030698(o->species));
        sub_02034774(o->unk5E, sub_0203d720(o->species));
        o->state = 0x1772;
        return;
    case 0x1772:
        if (sub_0203e924(o->win) == 1) {
            return;
        }
        sub_020cca80(1, 0, 4);
        sub_020cca80(0, 0, 4);
        o->state = 0x1773;
        return;
    case 0x1773:
        if (sub_020ccba0(0) == 1) {
            return;
        }
        if (sub_020ccba0(1) == 1) {
            return;
        }
        sub_020d2f58();
        o->state = 0x1774;
        return;
    case 0x1774:
        if (sub_020d2f78() == 0) {
            return;
        }
        sub_02060524();
        o->state = 0x1b58;
        return;
    case 0x1b58:
        func_arm9_020E26A8();
        sub_0204ef08(2, -1, 0xf);
        sub_020d2ee8(0, 0, 0);
        sub_020cc960(1, 0, 4);
        sub_020cc960(0, 0, 4);
        o->state = 0x1b59;
        return;
    case 0x1b59:
        if (sub_020ccba0(0) == 1) {
            return;
        }
        if (sub_020ccba0(1) == 1) {
            return;
        }
        sub_020d3ab4(0x186, 0);
        o->state = 0x1b5a;
        return;
    case 0x1b5a:
        if (sub_020d3b28() == 1) {
            return;
        }
        r = sub_020d3ae4(0);
        if (r == -1) {
            return;
        }
        sub_020d3b34();
        if (r == 0) {
            o->taken = 0;
            o->given = 0;
        }
        sub_020cca80(1, 0, 4);
        sub_020cca80(0, 0, 4);
        o->state = 0x1b5b;
        return;
    case 0x1b5b:
        if (sub_020ccba0(0) == 1) {
            return;
        }
        if (sub_020ccba0(1) == 1) {
            return;
        }
        sub_020d2f58();
        sub_0204f25c(2);
        o->state = 0x1b5c;
        return;
    case 0x1b5c:
        if (sub_020d2f78() == 0) {
            return;
        }
        if (o->taken == 0 && o->given == 0) {
            o->state = 0;
        } else {
            o->state = 0x1f40;
        }
        return;
    case 0x1f40:
        sub_020823e8(g_arm9_021FA8B4);
        return;
    }
}
