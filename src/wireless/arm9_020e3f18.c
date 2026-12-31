/* arm9 0x020E3F18-0x020E5CBC: receiving the partner's data (020E3F18 to 020E4294), the choice of a Digimon from a farm
 * (020E4558 to 020E5AD0) and the flags of the game. */
#include "types.h"
#include "nitro_hwreg.h"
#include "shared/arm9_args.h"
#include "shared/arm9_game.h"
#include "shared/arm9_game_b.h"
#include "shared/arm9_game_c.h"
#include "shared/arm9_game_e.h"
#include "shared/arm9_game_f.h"
#include "shared/arm9_game_h.h"
#include "shared/arm9_lib.h"
#include "shared/globals.h"
#include "shared/heap.h"
#include "shared/ov00.h"
#include "shared/ov06.h"
#include "shared/overlays.h"
#include "shared/structs_b.h"
#include "shared/structs_e.h"
#include "shared/structs_h.h"

/* task object of 020E4294: receives what the partner sends */
typedef struct {
    u8 pad0[0x10];
    void (*end)(void);
    u8 pad14[8];
    s32 state;
    s32 cnt;
    WirelessParty *buf;
    s32 done;
} Task020E4294;
/* task object of 020E4810: choice of a Digimon of a farm */
typedef struct {
    u8 pad0[0x10];
    void (*end)(void);
    u8 pad14[8];
    s32 state;
    s32 result;
    DigimonData **out;
    SaveFarm *farm;
    DigimonData *digimon;
    SaveItem *items;
    s16 h34;
    s16 h36;
    s8 gfx;
    u8 win;
    s8 top; /* 1 = the window stands at the top */
    u8 pad3b;
    s32 sprite;
    s8 gfx2;
    u8 win2;
    s8 step2;
    s8 choice2;
    s32 cursor2;
    s32 shown; /* member under the pen, -1 = none */
    s32 over;
    s8 gfx3;
    u8 win3;
    s8 step3;
    s8 choice3;
    s32 cursor3;
    u32 code;
} Task020E4810;
/* what 021FA95C returns (defined in ov00_021fa900): only the list at +0x10 is used here */
struct Quest {
    u8 pad0[0x10];
    s16 *flags; /* pairs of flag and on/off, ends with -1 */
};

void *func_arm9_020E3F18(void);
void func_arm9_020E3F3C(void);
void func_arm9_020E3F80(s32 a);
s32 func_arm9_020E3FD0(void);
void func_arm9_020E3FEC(Task020E4294 *p, s32 flag);
void func_arm9_020E4228(void);
void func_arm9_020E4294(void);
void func_arm9_020E4558(s32 a, DigimonData **out, void *farm, void *digimon, void *items);
u32 func_arm9_020E4620(void);
void func_arm9_020E4630(Task020E4810 *o);
void func_arm9_020E478C(void);
void func_arm9_020E4810(void);
void func_arm9_020E4F14(Task020E4810 *o);
s32 func_arm9_020E5064(Task020E4810 *o);
void func_arm9_020E5240(Task020E4810 *o);
void func_arm9_020E5294(Task020E4810 *o);
s32 func_arm9_020E5384(Task020E4810 *o);
void func_arm9_020E5668(Task020E4810 *o);
void func_arm9_020E56A4(Task020E4810 *o);
s32 func_arm9_020E5794(Task020E4810 *o);
void func_arm9_020E5A94(Task020E4810 *o);
DigimonData *func_arm9_020E5AD0(Task020E4810 *o, s32 idx);
void func_arm9_020E5B38(void);
s32 func_arm9_020E5B50(void);
void func_arm9_020E5C14(void);
void func_arm9_020E5B6C(void);
void func_arm9_020E5BB0(s32 a);
void func_arm9_020E5C54(void);

/* ---- data ---- */
/* touch boxes of the two menus; two variables (each is loaded as a whole; equal size: reverse order) */
const Box8 g_arm9_0211CCD4 = {3, 8, 0xb, 2};
const Box8 g_arm9_0211CCD0 = {0x12, 8, 0xb, 2};
/* flags of the game, -1 = end */
const s16 g_arm9_0211CCD8[45] = {
    3779, 3780, 3785, 3848, 3870, 3849, 3850, 3871,
    3872, 3851, 3873, 3855, 3874, 3875, 3875, 3877,
    3857, 3858, 3879, 3880, 3881, 3882, 3856, 3883,
    3860, 3884, 3864, 3865, 3885, 3886, 3866, 3887,
    3867, 3888, 3868, 3899, 3900, 3852, 3897, 3898,
    3869, 3861, 3862, 3863, -1,
};
u32 g_arm9_0212F9E4 = 0xffffffff; /* result of the choice */
SpriteEntry g_arm9_0212F9E8[2] = {
    {0x15f, 0x98, 0x40, 4, 0, 0, 1, 0, -1, 0},
    {0x15f, 0xe0, 0x40, 4, 0, 0, 1, 2, -1, 0},
};
SpriteEntry g_arm9_0212FA08[2] = {
    {0x15f, 0x20, 0x40, 4, 0, 0, 1, 0, -1, 0},
    {0x15f, 0x68, 0x40, 4, 0, 0, 1, 2, -1, 0},
};
/* equal size, no value: reverse order of definition */
u32 g_arm9_021FA8C8; /* id of the choosing task */
u32 g_arm9_021FA8C4; /* id of the receiving task */

/* 0x020E3F18 */
void *func_arm9_020E3F18(void)
{
    u32 v = g_arm9_021FA8C4;
    if (v != 0) {
        return sub_02082478(v);
    }
    return 0;
}

/* 0x020E3F3C */
void func_arm9_020E3F3C(void)
{
    Task020E4294 *p = func_arm9_020E3F18();
    void *d;
    if (p == 0) {
        return;
    }
    d = sub_020dc3ac();
    sub_020075bc(d, sub_020d9d14(), 0x3d6c);
    ((WirelessParty *)sub_020d9d14())->unk0 = 1;
    p->done = 1;
}

/* 0x020E3F80 */
void func_arm9_020E3F80(s32 a)
{
    Task020E4294 *o = sub_02082320((void *)func_arm9_020E4294, 0x110);
    o->end = func_arm9_020E4228;
    o->state = 0;
    func_arm9_020E3FEC(o, a);
    g_arm9_021FA8C4 = sub_020824b8(o);
}

/* 0x020E3FD0 */
s32 func_arm9_020E3FD0(void)
{
    return g_arm9_021FA8C4 == 0;
}

/* 0x020E3FEC */
void func_arm9_020E3FEC(Task020E4294 *p, s32 flag)
{
    s32 i;
    WirelessParty *o;
    s32 off;
    s32 n;
    s32 off2;
    s32 n2;
    u16 *r;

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
    o = HeapAlloc(0x3d6c, 4);
    p->buf = o;
    sub_02007528(o, 0, 0x3d6c);
    sub_020075bc(g_021357C8.digimon, p->buf->digimon, 0x37a0);
    sub_020075bc(g_021357C8.farms, p->buf->farms, 0x1e0);
    sub_020075bc(g_021357C8.items, p->buf->items, 1000);
    if (flag == 0) {
        /* the two loops count the byte offset by hand, as the matched src does: with farms[n] and digimon[n] the two
           counters take each other's registers (16 words) */
        off = n = 0;
        for (; n < 4; n++) {
            WirelessParty *b = p->buf;
            if (*(s32 *)((u8 *)b->farms + off) == 0) break;
            r = sub_0203decc(sub_020cd588((u8 *)b + 0x37a4 + off));
            sub_020cd26c((u8 *)p->buf + 0x37a4 + off, r);
            off += 0x78;
        }
        off2 = n2 = 0;
        for (; n2 < 0x28; n2++) {
            u8 *q = (u8 *)p->buf->digimon;
            if (*(s32 *)(q + off2) != 0) {
                sub_020304a0(q + off2);
                sub_02034348(sub_020342dc(q + off2));
            }
            off2 += 0x164;
        }
    }
    sub_020d9a9c((void *)func_arm9_020E3F3C);
    p->done = 0;
    sub_020d8ddc(8, 0, 0);
    p->state = 0;
}

/* 0x020E4228 */
void func_arm9_020E4228(void)
{
    Task020E4294 *o = sub_0208245c();
    WirelessParty *p = o->buf;
    if (p != 0) {
        HeapFree(p);
        o->buf = 0;
    }
    sub_020d9a9c(0);
    sub_020d8ecc();
    sub_0204f25c(2);
    sub_0202de40();
    sub_0202de5c();
    g_arm9_021FA8C4 = 0;
}

/* 0x020E4294 */
void func_arm9_020E4294(void)
{
    Task020E4294 *o;

    o = sub_0208245c();
    if (o->state < 500) {
        if (sub_020d99ec() != 0) {
            sub_020d9a2c();
            sub_020d3b34();
            o->state = 500;
        }
    }
    switch (o->state) {
    case 0:
        sub_020d2ee8(0, 0, 0);
        sub_020cc960(1, 0, 4);
        sub_020cc960(0, 0, 4);
        o->state = 1;
        break;
    case 1:
        if (sub_020ccba0(0) == 1) return;
        if (sub_020ccba0(1) == 1) return;
        if (sub_020d9a74() != 0) {
            o->state = 100;
        }
        break;
    case 100:
        sub_0203db84(0, (u16 *)((WirelessProfile *)sub_020d9b24())->name);
        sub_020d3ad4(0x46, -1);
        o->state = 101;
        break;
    case 101:
        if (sub_020d3b28() == 1) return;
        if (sub_020d9a90() != 1) {
            o->state = 200;
        }
        break;
    case 200:
        sub_020d9a84(o->buf, 0x3d6c, 1);
        o->state = 201;
        break;
    case 201:
        if (sub_020d9a90() != 1) {
            o->state = 202;
        }
        break;
    case 202:
        if (o->done == 0) return;
        sub_020d3b34();
        o->state = 300;
        break;
    case 300:
        sub_020d3ad4(0x47, -1);
        o->cnt = 300;
        o->state = 301;
        break;
    case 301:
        if (o->cnt > 0) {
            o->cnt--;
            return;
        }
        sub_020d3b34();
        o->state = 500;
        break;
    case 500:
        sub_020cca80(1, 0, 4);
        sub_020cca80(0, 0, 4);
        o->state = 501;
        break;
    case 501:
        if (sub_020ccba0(0) == 1) return;
        if (sub_020ccba0(1) == 1) return;
        sub_020d2f58();
        o->state = 502;
        break;
    case 502:
        if (sub_020d2f78() == 0) return;
        sub_020823e8(g_arm9_021FA8C4);
        break;
    }
}

/* 0x020E4558 */
void func_arm9_020E4558(s32 a, DigimonData **out, void *farm, void *digimon, void *items)
{
    Task020E4810 *o = sub_02082320((void *)func_arm9_020E4810, 0x114);
    o->end = func_arm9_020E478C;
    o->result = a;
    o->out = out;
    o->farm = farm;
    o->digimon = digimon;
    o->items = items;
    o->result = 0;
    o->out[0] = 0;
    o->gfx = -1;
    o->win = 0xff;
    o->top = 0;
    o->sprite = -1;
    o->gfx2 = -1;
    o->win2 = 0xff;
    o->step2 = 0;
    o->cursor2 = -1;
    o->shown = -1;
    o->over = -1;
    o->gfx3 = -1;
    o->win3 = 0xff;
    o->step3 = 0;
    o->cursor3 = -1;
    o->code = 0;
    g_arm9_0212F9E4 = 0;
    func_arm9_020E4630(o);
    g_arm9_021FA8C8 = sub_020824b8(o);
}

/* 0x020E4620 */
u32 func_arm9_020E4620(void)
{
    return g_arm9_0212F9E4;
}

/* 0x020E4630 */
void func_arm9_020E4630(Task020E4810 *o)
{
    s32 i;
    volatile u16 *reg = (volatile u16 *)REG_POWCNT_ADDR;

    sub_0202de40();
    sub_0202de5c();
    sub_0202eb88(4);
    sub_0202eb88(5);
    *reg = *reg | 0x8000;
    for (i = 0; i < 4; i++) {
        sub_0204b62c(i, 0, 0);
        sub_0204b64c(i, 0, 0);
    }
    sub_0204e82c(0, 1);
    sub_0204e848(0, 1);
    sub_02060440(0x100);
    sub_0204edbc(2, -1, 0xf);
    sub_0204edbc(0, -1, 0xe);
    sub_0204edbc(4, -1, 0xd);
    sub_0204edbc(5, -1, 0xc);
    sub_0204edbc(1, -1, 0xb);
    sub_0204ef08(2, -1, 0xf);
    sub_0204ef08(0, -1, 0xe);
    sub_0204ef08(4, -1, 0xf);
    sub_0204ef08(5, -1, 0xf);
    sub_02285174(0, 2, 0);
    o->h34 = -1;
    o->h36 = -1;
    o->state = 0;
    sub_020d3a8c(1, 8, 0xc);
    sub_020d3aa4(1);
}

/* 0x020E478C */
void func_arm9_020E478C(void)
{
    Task020E4810 *o = sub_0208245c();
    u32 v;

    sub_02286090();
    sub_0204f208(2);
    sub_0204f208(0);
    sub_0204f208(4);
    sub_0204f208(5);
    sub_0204f208(1);
    sub_0204f25c(2);
    sub_0204f25c(0);
    sub_0204f25c(4);
    sub_0204f25c(5);
    sub_020604e8();
    v = o->code;
    o->result = v;
    g_arm9_0212F9E4 = v;
    g_arm9_021FA8C8 = 0;
}

/* 0x020E4810 */
void func_arm9_020E4810(void)
{
    Task020E4810 *o;
    s32 r5;
    s32 t;
    DigimonData *mon;

    o = sub_0208245c();
    switch (o->state) {
    case 0:
        sub_020d2ee8(5, 0, 0);
        t = sub_020cd588(o->farm);
        func_ov06_0228C7E8(t, 1, 0);
        func_ov06_0228CE64(o->farm->items, o->items);
        func_ov06_0228CDA8(o->farm->members, o->digimon, 0);
        sub_0204becc(sub_020d2db4(sub_020cd50c(o->farm)));
        sub_020cc960(1, 0, 4);
        sub_020cc960(0, 0, 4);
        o->state = 1;
        return;
    case 1:
        if (sub_020ccba0(1) == 1) return;
        if (sub_020ccba0(0) == 1) return;
        func_ov06_0228C8A8(-1, o->h34, o->h36);
        sub_02286030(0);
        func_arm9_020E4F14(o);
        o->state = 0x3e8;
        return;
    case 0x3e8:
        r5 = func_arm9_020E5064(o);
        if (r5 == 0) return;
        func_ov06_0228C9F0(0, &o->h34, &o->h36);
        func_ov06_0228CAA0();
        func_arm9_020E5240(o);
        if (r5 == 1) {
            o->shown = -1;
            o->state = 0xbb8;
            return;
        }
        if (r5 != 2) return;
        o->shown = -1;
        o->state = 0x7d0;
        return;
    case 0x7d0:
        func_arm9_020E5294(o);
        o->state = 0x7d1;
        return;
    case 0x7d1:
        if (func_arm9_020E5384(o) >= 0) o->state = 0x7d2;
        return;
    case 0x7d2:
        func_arm9_020E5668(o);
        t = o->choice2;
        if (t == 3) {
            o->state = 1;
            return;
        }
        if (t == 1) {
            o->state = 0x1388;
            return;
        }
        if (t == 0) {
            o->code = 1;
        } else if (t == 2) {
            o->code = 2;
        }
        o->state = 0x1b58;
        return;
    case 0xbb8:
        func_arm9_020E56A4(o);
        o->state = 0xbb9;
        return;
    case 0xbb9:
        if (func_arm9_020E5794(o) >= 0) o->state = 0xbba;
        return;
    case 0xbba:
        func_arm9_020E5A94(o);
        t = o->choice3;
        if (t == 2) {
            o->state = 1;
            return;
        }
        if (t == 1) {
            o->state = 0xfa0;
            return;
        }
        if (t == 0) o->state = 0xbbb;
        return;
    case 0xbbb:
        mon = func_arm9_020E5AD0(o, o->over);
        if (sub_020304f4() == 0x28) {
            o->state = 0xbc2;
            return;
        }
        if (sub_02030c20(mon) & 0x10) {
            o->state = 0xbc3;
            return;
        }
        *o->out = mon;
        o->code = 4;
        o->state = 0x1b58;
        return;
    case 0xbc2:
        sub_0204bfa4(4);
        sub_020d3ab4(0x47, -1);
        o->state = 0xbc4;
        return;
    case 0xbc3:
        sub_0204bfa4(4);
        sub_020d3ab4(0x45, -1);
        o->state = 0xbc4;
        return;
    case 0xbc4:
        if (sub_020d3b28() == 1) return;
        if (sub_020d3ae4(0) == -1) return;
        sub_020d3b34();
        o->state = 1;
        return;
    case 0xfa0:
        sub_02286090();
        func_ov06_0228CE1C();
        o->state = 0xfa1;
        return;
    case 0xfa1:
        mon = func_arm9_020E5AD0(o, o->over);
        sub_02035ed8(mon, 9, 9, 0xe, 0xa, 1);
        o->state = 0xfa2;
        return;
    case 0xfa2:
        if (sub_02036c80() == 1) return;
        sub_02285174(0, 2, 0);
        func_ov06_0228CDA8(o->farm->members, o->digimon, 0);
        o->state = 1;
        return;
    case 0x1388:
        sub_02286090();
        func_ov06_0228CE1C();
        sub_0204f25c(0);
        o->state = 0x1389;
        return;
    case 0x1389:
        sub_020384f0(7, 8, 8, 8, 1);
        o->state = 0x138a;
        return;
    case 0x138a:
        if (sub_0203913c() == 1) return;
        sub_0204ef08(0, -1, 0xe);
        sub_02285174(0, 2, 0);
        func_ov06_0228CDA8(o->farm->members, o->digimon, 0);
        o->state = 1;
        return;
    case 0x1b58:
        sub_020cca80(1, 0, 4);
        sub_020cca80(0, 0, 4);
        o->state = 0x1b59;
        return;
    case 0x1b59:
        if (sub_020ccba0(1) == 1) return;
        if (sub_020ccba0(0) == 1) return;
        func_ov06_0228CEBC();
        func_ov06_0228CE1C();
        func_ov06_0228C860();
        sub_020d2f58();
        o->state = 0x1b5a;
        return;
    case 0x1b5a:
        if (func_ov06_0228C88C() == 0) return;
        if (sub_020d2f78() != 0) o->state = 0x1b5b;
        return;
    case 0x1b5b:
        sub_020823d8(sub_0208245c());
        return;
    default:
        return;
    }
}

/* 0x020E4F14 */
void func_arm9_020E4F14(Task020E4810 *o)
{
    WindowDesc c;
    s32 t;
    s32 k;

    o->gfx = sub_0204e95c(0x65, -1, 9);
    c.unk0 = 1;
    c.unk4 = 0;
    k = 1;
    if (o->top != 0) {
        k = 0x13;
    }
    c.unk8 = (s16)k;
    c.unkC = o->gfx;
    c.unk10 = 0;
    c.unk14 = 8;
    c.unk18 = 0x20;
    c.unk1C = 4;
    c.unk20 = 0;
    c.unk22 = 0;
    c.unk24 = 0x38;
    c.unk26 = 0xffff;
    c.unk28 = 0xffff;
    c.unk2C = 0;
    o->win = sub_0204f510(&c);
    sub_0204fbdc(o->win);
    sub_02051724(o->win, 2, 1, 0x1c, 2, sub_0203deb4(0x183), 0, 0, 0x84);
    t = sub_0207aaa8(0x21f, 0x100, (s16)(o->top == 0 ? 0xc0 : 0x28), 3, 0);
    o->sprite = t;
    sub_0207c078(o->sprite, 0, -1);
    sub_0207d298(o->sprite, 0);
    sub_0207d358(o->sprite, 3);
    o->over = -1;
}

/* 0x020E5064 */
s32 func_arm9_020E5064(Task020E4810 *o)
{
    s16 pt[2] = {0, 0};
    s32 a;
    s32 b;
    s32 c;
    s32 cur;
    u32 u;

    a = 0;
    b = 0;
    c = 0;
    cur = func_ov06_0228CC28();
    func_ov06_0228CEE0(pt);
    if (pt[1] < 0x30 && o->top != 1) {
        sub_0204fbf8(o->win, 0, 0x13);
        if (o->sprite >= 0) {
            sub_0207c3c8(o->sprite, 0x100, 0x28);
        }
        o->top = 1;
    } else if (pt[1] > 0x90 && o->top != 0) {
        sub_0204fbf8(o->win, 0, 1);
        if (o->sprite >= 0) {
            sub_0207c3c8(o->sprite, 0x100, 0xc0);
        }
        o->top = 0;
    }
    if (sub_0208113c() != 0) {
        if (sub_0208114c() != 0) {
            u = sub_0208118c();
            if (sub_0202c064(o->sprite, u, sub_0208119c()) != 0) {
                a = 1;
            } else if (cur >= 0 && cur == o->over) {
                b = 1;
            }
        }
    } else {
        if ((sub_02080abc() & 0x400) != 0) {
            a = 1;
        }
        if ((sub_02080abc() & 1) != 0) {
            if (cur >= 0 && cur == o->over) {
                b = 1;
            }
        }
    }
    if (a != 0) {
        sub_0204bfa4(1);
        c = 2;
    }
    if (b != 0) {
        sub_0204bfa4(1);
        c = 1;
    }
    if ((sub_020cccd4(7) == 0 || c != 0) && o->shown != cur) {
        if (cur == -1) {
            sub_02286030(0);
        } else {
            sub_02286030(func_arm9_020E5AD0(o, cur));
        }
        o->shown = cur;
    }
    o->over = cur;
    return c;
}

/* 0x020E5240 */
void func_arm9_020E5240(Task020E4810 *o)
{
    if (o->win != 0xff) {
        sub_0204f99c(o->win);
        o->win = 0xff;
    }
    if (o->gfx >= 0) {
        sub_0204f384(o->gfx);
        o->gfx = -1;
    }
    if (o->sprite >= 0) {
        sub_0207ad14(o->sprite);
        o->sprite = -1;
    }
}

/* 0x020E5294 */
void func_arm9_020E5294(Task020E4810 *o)
{
    WindowDesc c;

    o->gfx2 = sub_0204e95c(0x9f, -1, 0xb);
    c.unk0 = 3;
    c.unk4 = 0x20;
    c.unk8 = 7;
    c.unkC = o->gfx2;
    c.unk10 = 0x13;
    c.unk14 = 2;
    c.unk18 = 0xd;
    c.unk1C = 0xa;
    c.unk20 = 0;
    c.unk22 = 0;
    c.unk24 = 0xffff;
    c.unk26 = 0x50;
    c.unk28 = 0xffff;
    c.unk2C = 0;
    o->win2 = sub_0204f510(&c);
    sub_02051a04(o->win2, 2, 1, 0xa, 8, sub_0203deb4(0xbe), 0, 0xb, 3, 2, 0);
    o->step2 = 0;
    o->choice2 = 0;
}

/* 0x020E5384 */
s32 func_arm9_020E5384(Task020E4810 *o)
{
    s32 ret = -1;

    switch (o->step2) {
    case 0:
        sub_0204fc2c(o->win2, 0x11, 7, 2, 2);
        o->step2 = o->step2 + 1;
        break;
    case 1:
        if (sub_0204fc64(o->win2) == 1) break;
        o->cursor2 = sub_020cf314(g_arm9_0212F9E8, 2, 0, 1);
        sub_020cfec4(o->cursor2, 0, o->choice2 * 16 + 0x40, 0);
        sub_020cfec4(o->cursor2, 1, o->choice2 * 16 + 0x40, 0);
        o->step2 = o->step2 + 1;
        break;
    case 2: {
        s32 r6 = 0;
        s32 r7 = 0;
        s32 r8 = 0;
        s32 sb = o->choice2;
        s32 sl;

        if (sub_0208113c() != 0) {
            u32 x = sub_0208118c();
            u32 y = sub_0208119c();
            sl = sub_020ccd2c(g_arm9_0211CCD0, 4, x, y);
            if (sl >= 0) {
                if (sb != sl) r8 = 1;
            }
            if (sub_0208114c() != 0 && sb == sl) {
                r7 = 1;
                r8 = 0;
                sub_0204bfa4(r7);
            }
            sb = sl;
        } else if (sub_020ccbdc(0x40, sb == 0 ? 1 : r6) != 0) {
            sb = (sb + 3) % 4;
            r8 = 1;
        } else if (sub_020ccbdc(0x80, sb == 3) != 0) {
            sb = (sb + 5) % 4;
            r8 = 1;
        } else if (sub_02080abc() & 2) {
            sub_0204bfa4(3);
            o->choice2 = 3;
            r6 = 1;
        } else if (sub_02080abc() & 1) {
            sub_0204bfa4(1);
            r7 = 1;
        }
        if (r7 != 0) {
            if (o->choice2 == 3) {
                r7 = 0;
                r6 = 1;
            }
        }
        if (r8 != 0) {
            if (sb != o->choice2) {
                sub_0204bfa4(0);
                o->choice2 = sb;
                sub_020cfec4(o->cursor2, 0, o->choice2 * 16 + 0x40, 1);
                sub_020cfec4(o->cursor2, 1, o->choice2 * 16 + 0x40, 1);
            }
        } else if (r6 != 0 || r7 != 0) {
            sub_020cf6bc(o->cursor2);
            o->cursor2 = -1;
            sub_0204fc2c(o->win2, 0x20, 7, 2, 2);
            o->step2 = o->step2 + 1;
        }
        break;
    }
    case 3:
        if (sub_0204fc64(o->win2) != 1) {
            ret = o->choice2;
        }
        break;
    }
    return ret;
}

/* 0x020E5668 */
void func_arm9_020E5668(Task020E4810 *o)
{
    s32 v = o->win2;
    s8 w;

    if (v != 0xff) {
        sub_0204f99c(v);
        o->win2 = 0xff;
    }
    w = o->gfx2;
    if (w < 0) {
        return;
    }
    sub_0204f384(w);
    o->gfx2 = -1;
}

/* 0x020E56A4 */
void func_arm9_020E56A4(Task020E4810 *o)
{
    WindowDesc arg;
    u16 *t;

    o->gfx3 = sub_0204e95c(0x9f, -1, 0xb);
    arg.unk0 = 3;
    arg.unk4 = -15;
    arg.unk8 = 7;
    arg.unkC = o->gfx3;
    arg.unk10 = 0x13;
    arg.unk14 = 2;
    arg.unk18 = 0xd;
    arg.unk1C = 0xa;
    arg.unk20 = 0;
    arg.unk22 = 0;
    arg.unk24 = 0xffff;
    arg.unk26 = 0x50;
    arg.unk28 = 0xffff;
    arg.unk2C = 0;
    o->win3 = sub_0204f510(&arg);
    t = sub_0203deb4(0xbf);
    sub_02051a04(o->win3, 2, 1, 0xa, 8, t, 0, 0xb, 3, 2, 0);
    o->step3 = 0;
    o->choice3 = 0;
}

/* 0x020E5794 */
s32 func_arm9_020E5794(Task020E4810 *o)
{
    s32 ret = -1;

    switch (o->step3) {
    case 0:
        sub_0204fc2c(o->win3, 2, 7, 2, 2);
        o->step3 = o->step3 + 1;
        break;
    case 1:
        if (sub_0204fc64(o->win3) == 1) break;
        o->cursor3 = sub_020cf314(g_arm9_0212FA08, 2, 0, 1);
        sub_020cfec4(o->cursor3, 0, o->choice3 * 16 + 0x40, 0);
        sub_020cfec4(o->cursor3, 1, o->choice3 * 16 + 0x40, 0);
        o->step3 = o->step3 + 1;
        break;
    case 2: {
        s32 r6 = 0;
        s32 r7 = 0;
        s32 r8 = 0;
        s32 sb = o->choice3;
        s32 sl;

        if (sub_0208113c() != 0) {
            u32 x = sub_0208118c();
            u32 y = sub_0208119c();
            sl = sub_020ccd2c(g_arm9_0211CCD4, 3, x, y);
            if (sl >= 0) {
                if (sb != sl) r8 = 1;
            }
            if (sub_0208114c() != 0 && sb == sl) {
                r7 = 1;
                r8 = 0;
                sub_0204bfa4(r7);
            }
            sb = sl;
        } else if (sub_020ccbdc(0x40, sb == 0 ? 1 : r6) != 0) {
            sb = (sb + 2) % 3;
            r8 = 1;
        } else if (sub_020ccbdc(0x80, sb == 2) != 0) {
            sb = (sb + 4) % 3;
            r8 = 1;
        } else if (sub_02080abc() & 2) {
            sub_0204bfa4(3);
            o->choice3 = 2;
            r6 = 1;
        } else if (sub_02080abc() & 1) {
            sub_0204bfa4(1);
            r7 = 1;
        }
        if (r7 != 0) {
            if (o->choice3 == 2) {
                r7 = 0;
                r6 = 1;
            }
        }
        if (r8 != 0) {
            if (sb != o->choice3) {
                sub_0204bfa4(0);
                o->choice3 = sb;
                sub_020cfec4(o->cursor3, 0, o->choice3 * 16 + 0x40, 1);
                sub_020cfec4(o->cursor3, 1, o->choice3 * 16 + 0x40, 1);
            }
        } else if (r6 != 0 || r7 != 0) {
            sub_020cf6bc(o->cursor3);
            o->cursor3 = -1;
            sub_0204fc2c(o->win3, -15, 7, 2, 2);
            o->step3 = o->step3 + 1;
        }
        break;
    }
    case 3:
        if (sub_0204fc64(o->win3) != 1) {
            ret = o->choice3;
        }
        break;
    }
    return ret;
}

/* 0x020E5A94 */
void func_arm9_020E5A94(Task020E4810 *o)
{
    s32 v = o->win3;
    s8 w;

    if (v != 0xff) {
        sub_0204f99c(v);
        o->win3 = 0xff;
    }
    w = o->gfx3;
    if (w < 0) {
        return;
    }
    sub_0204f384(w);
    o->gfx3 = -1;
}

/* 0x020E5AD0 */
DigimonData *func_arm9_020E5AD0(Task020E4810 *o, s32 idx)
{
    SaveFarm *k = o->farm;
    s32 i;
    s32 key;
    DigimonData *p;
    DigimonData *tbl;
    if (k == 0) return 0;
    if (idx < 0 || idx >= 8) return 0;
    tbl = o->digimon;
    key = k->members[idx];
    p = tbl;
    for (i = 0; i < 0x28; i++) {
        if (key == p->id) return &tbl[i];
        p++;
    }
    return 0;
}

/* 0x020E5B38 */
void func_arm9_020E5B38(void)
{
    func_ov00_021FDEFC((s16)sub_0203eba0());
}

/* 0x020E5B50 */
s32 func_arm9_020E5B50(void)
{
    return sub_020537c8(0x10) == 0;
}

/* 0x020E5B6C */
void func_arm9_020E5B6C(void)
{
    s32 i = 0;
    s32 v;
    do {
        v = g_arm9_0211CCD8[i];
        sub_0202ea00(v);
        sub_0202ea00(v + 0xcb);
        i = i + 1;
    } while (g_arm9_0211CCD8[i] != -1);
}

/* 0x020E5BB0 */
void func_arm9_020E5BB0(s32 a)
{
    s16 *p = func_ov00_021FA95C(a)->flags;
    s32 i;
    func_arm9_020E5C14();
    if (p == 0 || p[0] == -1) return;
    i = 0;
    do {
        if (p[i + 1] == 0) {
            sub_0202ea98(p[i]);
        } else {
            sub_0202ea00(p[i]);
        }
        i += 2;
    } while (p[i] != -1);
}

/* 0x020E5C14 */
void func_arm9_020E5C14(void)
{
    s32 i = 0;

    do {
        if (sub_0202eafc(i + 0xf3f) == 0) {
            sub_0202ea98(i + 0xe74);
        } else {
            sub_0202ea00(i + 0xe74);
        }
        i++;
    } while (i < 0xc9);
}

/* 0x020E5C54 */
void func_arm9_020E5C54(void)
{
    s32 i;
    for (i = 0xe74; i < 0xe74 + 0x94; i++) {
        if (sub_0202eafc(i) == 0) {
            sub_0202ea98(i + 0xcb);
        }
    }
    for (i = 0xf08; i < 0xf08 + 0x35; i++) {
        if (sub_0202eafc(i) != 0) {
            sub_0202ea00(i + 0xcb);
        }
    }
}
