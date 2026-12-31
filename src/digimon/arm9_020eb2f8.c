/* arm9_020eb2f8: two Digimon change places between the party and the farms, 25 functions 0x020EB2F8-0x020EDB48. */
#include "types.h"
#include "nitro_hwreg.h"
#include "shared/arm9_args.h"
#include "shared/arm9_game.h"
#include "shared/arm9_game_b.h"
#include "shared/arm9_game_c.h"
#include "shared/arm9_game_h.h"
#include "shared/globals.h"
#include "shared/globals_c.h"
#include "shared/heap.h"
#include "shared/structs_e.h"
#include "shared/structs_h.h"
#include "shared/arm9_lib.h"
#include "shared/arm9_lib_c.h"
#include "shared/arm9_game_d.h"
#include "shared/overlays.h"

/* The task of the screen: two Digimon change places between the party and the farms. */
typedef struct {
    u8 pad0[0x10];
    void (*f10)(void);      /* destructor */
    u8 pad14[8];
    s32 mode;               /* 0x1c */
    s32 state;              /* 0x20 */
    DigimonData *digimon;   /* 0x24 */
    SaveFarm *farms;        /* 0x28 */
    SaveItem *items;        /* 0x2c */
    s32 sprites;            /* 0x30 */
    s8 winBase;             /* 0x34 */
    u8 win;                 /* 0x35 */
    u8 pad36[2];
    s32 cursor;             /* 0x38 */
    s32 win3c;              /* 0x3c */
    s32 win40;              /* 0x40 */
    DigimonData *mon1;      /* 0x44 */
    DigimonData *mon2;      /* 0x48 */
    DigimonListState list1; /* 0x4c */
    DigimonListState list2; /* 0x60 */
    u16 msg;                /* 0x74 */
    u8 pad76[2];
    s32 kind;               /* 0x78 */
} Task020EB2F8;

typedef struct {
    u16 v[4];
    Box8 t;
} Loc4;

/* the four messages of one question */
typedef struct {
    u16 m[4];
} Msgs020EB2F8;

void *func_arm9_020EB2F8(void);
s32 func_arm9_020EB31C(Task020EB2F8 *o, DigimonData *mon);
void func_arm9_020EB408(Task020EB2F8 *o);
void func_arm9_020EB4A0(Task020EB2F8 *o);
void func_arm9_020EB4FC(Task020EB2F8 *o);
void func_arm9_020EB640(void);
void func_arm9_020EB6C8(void);
void func_arm9_020EB710(Task020EB2F8 *o);
void func_arm9_020EB830(Task020EB2F8 *o);
void func_arm9_020EB894(Task020EB2F8 *o);
void func_arm9_020EB8BC(void);
void func_arm9_020EB8D8(void);
s32 func_arm9_020ED460(Task020EB2F8 *o);
s32 func_arm9_020ED494(Task020EB2F8 *o);
s32 func_arm9_020ED574(Task020EB2F8 *o);
BOOL func_arm9_020ED618(Task020EB2F8 *o);
BOOL func_arm9_020ED658(Task020EB2F8 *o);
s32 func_arm9_020ED698(Task020EB2F8 *o);
s32 func_arm9_020ED72C(Task020EB2F8 *o);
s32 func_arm9_020ED7C0(Task020EB2F8 *o);
void func_arm9_020ED838(Task020EB2F8 *o);
void func_arm9_020ED8A0(Task020EB2F8 *o);
void func_arm9_020ED940(Task020EB2F8 *o);

/* the menu of four rows; the definition order gives the ROM's order of the equal sizes */
const Box8 g_arm9_0211CD88 = { 2, 1, 10, 2 };             /* text box of the first row */
const Box8 g_arm9_0211CD84 = { 17, 9, 11, 2 };            /* the rows, 020CCD2C */
const Rect16 g_arm9_0211CD94 = { 19, 2, 13, 10 };
const u16 g_arm9_0211CD8C[4] = { 351, 352, 353, 355 };    /* message numbers */

Msgs020EB2F8 g_arm9_02130808[3] = {
    { { 375, 376, 377, 378 } }, { { 379, 380, 381, 382 } }, { { 383, 384, 385, 386 } },
};

SpriteEntry g_arm9_02130820[2] = {
    { 351, 144, 72, 13, 0, 0, 0, 0, -1, 0 },
    { 351, 216, 72, 13, 0, 0, 0, 2, -1, 0 },
};

u32 g_arm9_021FA8E8; /* the task */

/* 0x020EB2F8 */
void *func_arm9_020EB2F8(void)
{
    u32 v = g_arm9_021FA8E8;
    if (v != 0) {
        return sub_02082478(v);
    }
    return 0;
}

/* 0x020EB31C */
s32 func_arm9_020EB31C(Task020EB2F8 *o, DigimonData *mon)
{
    s32 r;
    if (mon == 0) {
        return -1;
    }
    if (sub_02030b2c(mon->id) != -1) {
        return 4;
    }
    r = sub_020cd834(mon->id, o->farms);
    if (r < 0) {
        r = 5;
    }
    return r;
}

/* 0x020EB360 */
void func_arm9_020EB360(void *digimon, void *farms, void *items, s32 d)
{
    Task020EB2F8 *o = sub_02082320(func_arm9_020EB8D8, 0x110);
    o->f10 = func_arm9_020EB8BC;
    o->mode = d;
    o->digimon = digimon;
    o->farms = farms;
    o->items = items;
    o->winBase = o->sprites = -1;
    o->win = 0xff;
    o->cursor = 0;
    o->win3c = o->win40 = -1;
    o->mon1 = 0;
    o->mon2 = 0;
    func_arm9_020EB894(o);
    g_arm9_021FA8E8 = sub_020824b8(o);
}

/* 0x020EB3EC */
s32 func_arm9_020EB3EC(void)
{
    return g_arm9_021FA8E8 == 0;
}

/* 0x020EB408 */
void func_arm9_020EB408(Task020EB2F8 *o)
{
    sub_020d28ec(1, 3, 0x80, 0);
    if (o->win3c < 0) {
        o->win3c = sub_020ccc20(1, 0, 2, 0xf, 6);
    }
    sub_020d28ec(0, 3, 0x80, 0);
    if (o->win40 < 0) {
        o->win40 = sub_020ccc20(0, 0, 2, 0xf, 6);
    }
}

/* 0x020EB4A0 */
void func_arm9_020EB4A0(Task020EB2F8 *o)
{
    if (o->win3c >= 0) {
        sub_020cccac(1, o->win3c);
        o->win3c = -1;
    }
    sub_020d2a70(1, 3);
    if (o->win40 >= 0) {
        sub_020cccac(0, o->win40);
        o->win40 = -1;
    }
    sub_020d2a70(0, 3);
}

/* 0x020EB4FC */
void func_arm9_020EB4FC(Task020EB2F8 *o)
{
    s32 i;
    u16 acc;
    Loc4 L;

    acc = 0;
    L.t = g_arm9_0211CD88;
    L.v[0] = g_arm9_0211CD8C[0];
    L.v[1] = g_arm9_0211CD8C[1];
    L.v[2] = g_arm9_0211CD8C[2];
    L.v[3] = g_arm9_0211CD8C[3];
    sub_0204ffe4(o->win, o->winBase, g_arm9_0211CD94, 0, 0);
    if (o->mode == 1) {
        L.v[0] = 0x15e;
    }
    if (sub_02030c20(sub_020e9400()) & 6) {
        L.v[2] = 0x162;
    }
    for (i = 0; i < 4; i++) {
        sub_020517e8(o->win, L.t.x, L.t.y, L.t.w, L.t.h, sub_0203deb4(L.v[i]), acc, 12, 3, 2, 0);
        acc = L.t.w * L.t.h + acc;
        L.t.y += L.t.h;
    }
}

/* 0x020EB640 */
void func_arm9_020EB640(void)
{
    sub_0204edbc(4, -1, 0x1f);
    sub_0204edbc(5, -1, 0xf);
    sub_0204edbc(1, -1, 0xf);
    sub_0204edbc(2, -1, 0xf);
    sub_0204ef08(4, -1, 0xf);
    sub_0204ef08(5, -1, 0xf);
    sub_0204ef08(1, -1, 0xf);
    sub_0204ef08(2, -1, 0xf);
}

/* 0x020EB6C8 */
void func_arm9_020EB6C8(void)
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

/* 0x020EB710 */
void func_arm9_020EB710(Task020EB2F8 *o)
{
    WindowDesc c;
    volatile u16 *reg = (volatile u16 *)REG_POWCNT_ADDR;

    sub_0202de40();
    sub_0202de5c();
    sub_0202eb88(4);
    sub_0202eb88(5);
    *reg = *reg | 0x8000;
    sub_0204e82c(0, 1);
    sub_0204e848(0, 1);
    func_arm9_020EB640();
    sub_02060440(0x100);
    o->sprites = sub_020cf314(g_arm9_02130820, 2, 0, 1);
    sub_020cfd94(o->sprites, 0);
    sub_020cfd94(o->sprites, 1);
    o->winBase = sub_0204ed50(0x9f, -1, 0xc);
    c.unk0 = 0xd;
    c.unk4 = 0x21;
    c.unk8 = 8;
    c.unkC = o->winBase;
    c.unk10 = 0x13;
    c.unk14 = 2;
    c.unk18 = 0xd;
    c.unk1C = 0xa;
    c.unk20 = 0;
    c.unk22 = 0;
    c.unk24 = 0x50;
    c.unk26 = 0xffff;
    c.unk28 = 0xffff;
    c.unk2C = 0;
    o->win = sub_0204f510(&c);
    o->cursor = 0;
}

/* 0x020EB830 */
void func_arm9_020EB830(Task020EB2F8 *o)
{
    if (o->sprites >= 0) {
        sub_020cf6bc(o->sprites);
        o->sprites = -1;
    }
    if (o->win != 0xff) {
        sub_0204f99c(o->win);
        o->win = 0xff;
    }
    if (o->winBase >= 0) {
        sub_0204f4a4(o->winBase);
        o->winBase = -1;
    }
    func_arm9_020EB4A0(o);
    sub_020604e8();
    func_arm9_020EB6C8();
}

/* 0x020EB894 */
void func_arm9_020EB894(Task020EB2F8 *o)
{
    o->state = 0;
    o->list1.pages = 0x7f;
    o->list1.page = 0;
    o->list1.sort = 0;
    o->list1.cursor = 0;
    o->list1.top = 0;
    o->list1.row = 0;
}

/* 0x020EB8BC */
void func_arm9_020EB8BC(void)
{
    sub_0208245c();
    g_arm9_021FA8E8 = 0;
}

/* 0x020EB8D8 */
void func_arm9_020EB8D8(void)
{
    Task020EB2F8 *o;
    s32 sel;
    s32 flags;
    s32 res;
    u16 a;
    s32 r;
    u16 msg;

    o = func_arm9_020EB2F8();
    switch (o->state) {
    case 0:
        func_arm9_020EB710(o);
        func_arm9_020EB408(o);
    case 10:
        sub_020e905c(o->digimon, o->farms, o->items, o->list1, 7, 7, 0);
        sub_020e9330(1);
        sub_02285174(0, 1, 0);
        sub_020cc960(1, 0, 4);
        sub_020cc960(0, 0, 4);
        o->state = 1;
        return;
    case 1:
        o->state = 2;
        return;
    case 2:
        if (sub_020ccba0(0) == 1) {
            return;
        }
        if (sub_020ccba0(1) == 1) {
            return;
        }
        sub_020e9330(2);
        o->state = 3;
        return;
    case 3:
        r = sub_020e9320();
        if (r == 0) {
            return;
        }
        if (r == 2) {
            sub_020e9330(1);
            sub_020cca80(1, 0, 4);
            sub_020cca80(0, 0, 4);
            o->state = 0x2710;
            return;
        }
        if (r != 1) {
            return;
        }
        sub_0204bfa4(1);
        func_arm9_020EB4FC(o);
        sub_0204fbf8(o->win, 0x21, 8);
        o->state = 0x64;
        return;
    case 0x64:
        sub_020e9330(1);
        sub_0204fc2c(o->win, 0x10, 8, 4, 4);
        o->state = 0x65;
        return;
    case 0x65:
        if (sub_0204fc64(o->win) == 1) {
            return;
        }
        o->cursor = 0;
        sub_020cfd04(o->sprites, 0);
        sub_020cfd04(o->sprites, 1);
        sub_020cfec4(o->sprites, 0, (o->cursor << 4) + 0x48, 0);
        sub_020cfec4(o->sprites, 1, (o->cursor << 4) + 0x48, 0);
        o->state = 0x66;
        return;
    case 0x66:
        sel = o->cursor;
        flags = 0;
        if (sub_0208113c() != 0) {
            a = sub_0208118c();
            res = sub_020ccd2c(g_arm9_0211CD84, 4, a, sub_0208119c());
            if (sub_0208114c() != 0) {
                if (res == o->cursor) {
                    flags |= 1;
                }
            }
            if (flags == 0 && res >= 0 && res < 4) {
                sel = res;
            }
        } else {
            if (sub_020ccbdc(0x40, o->cursor == 0) != 0) {
                sel = (sel + 3) % 4;
            }
            if (sub_020ccbdc(0x80, o->cursor == 3) != 0) {
                sel = (sel + 5) % 4;
            }
            if (sub_02080abc() & 1) {
                flags |= 1;
            }
            if (sub_02080abc() & 2) {
                flags |= 2;
            }
        }
        if (flags & 1) {
            sub_0204bfa4(1);
            o->state = 0x67;
            return;
        }
        if (flags & 2) {
            sub_0204bfa4(3);
            o->cursor = 3;
            o->state = 0x67;
            return;
        }
        if (sel == o->cursor) {
            return;
        }
        sub_020cfec4(o->sprites, 0, (sel << 4) + 0x48, 1);
        sub_020cfec4(o->sprites, 1, (sel << 4) + 0x48, 1);
        sub_0204bfa4(0);
        o->cursor = sel;
        return;
    case 0x67:
        sub_0204fbf8(o->win, 0x21, 8);
        sub_020cfd94(o->sprites, 0);
        sub_020cfd94(o->sprites, 1);
        o->state = 0x68;
        return;
    case 0x68:
        if (sub_0204fc64(o->win) == 1) {
            return;
        }
        if (o->cursor == 0) {
            o->mon1 = sub_020e9400();
            o->mon2 = 0;
            if (o->mon1 != 0) {
                sub_0203db84(0, sub_020ccee8(o->mon1));
            }
            sub_020e9424(&o->list1);
            if (o->mode != 1) {
                r = func_arm9_020ED460(o);
                if (r >= 0) {
                    o->msg = r;
                    o->state = 0x190;
                    return;
                }
            }
            o->state = 0x1f4;
            return;
        } else if (o->cursor == 1) {
            o->state = 0x12c;
            return;
        } else if (o->cursor == 2) {
            o->mon1 = sub_020e9400();
            o->mon2 = 0;
            if (o->mon1 != 0) {
                sub_0203db84(0, sub_020ccee8(o->mon1));
            }
            sub_020e9424(&o->list1);
            o->state = 0xc8;
            return;
        } else if (o->cursor == 3) {
            o->state = 2;
        }
        return;
    case 0x2710:
        if (sub_020ccba0(0) == 1) {
            return;
        }
        if (sub_020ccba0(1) == 1) {
            return;
        }
        sub_020e92e4();
        o->state = 0x2711;
        return;
    case 0x2711:
        if (sub_020e9304() == 0) {
            return;
        }
        sub_02286090();
        func_arm9_020EB830(o);
        sub_020823e8(g_arm9_021FA8E8);
        return;
    case 0xc8:
        if (func_arm9_020ED658(o) != 0) {
            o->msg = 0x172;
            o->state = 0xdc;
            return;
        }
        if (func_arm9_020ED7C0(o) != 0) {
            o->msg = 0x171;
            o->state = 0xdc;
            return;
        }
        if (sub_02030c20(o->mon1) & 6) {
            o->kind = 1;
        } else if (sub_02030c20(o->mon1) & 0x10) {
            o->kind = 2;
        } else {
            o->kind = 0;
        }
        o->state = 0xc9;
        return;
    case 0xc9:
        sub_0202c1a8(g_arm9_02130808[o->kind].m[0], 1, 0, 0xd, 0xe, 0);
        o->state = 0xca;
        return;
    case 0xca:
        if (sub_0202cbf8() == 1) {
            return;
        }
        r = sub_0202cbc4();
        if (sub_02080abc() & 2) {
            sub_0204bfa4(3);
            r = 1;
        }
        if (r == -1) {
            return;
        }
        sub_0202cb34();
        if (r == 0) {
            o->state = 0xcb;
            return;
        }
        o->state = 2;
        return;
    case 0xcb:
        sub_0202c1a8(g_arm9_02130808[o->kind].m[1], 1, 0, 0xd, 0xe, 0);
        o->state = 0xcc;
        return;
    case 0xcc:
        if (sub_0202cbf8() == 1) {
            return;
        }
        r = sub_0202cbc4();
        if (sub_02080abc() & 2) {
            sub_0204bfa4(3);
            r = 1;
        }
        if (r == -1) {
            return;
        }
        sub_0202cb34();
        if (r == 0) {
            o->state = 0xcd;
            return;
        }
        o->state = 2;
        return;
    case 0xcd:
        sub_0202c1a8(g_arm9_02130808[o->kind].m[2], 1, 0, 0xd, 0xe, 0);
        o->state = 0xce;
        return;
    case 0xce:
        if (sub_0202cbf8() == 1) {
            return;
        }
        r = sub_0202cbc4();
        if (sub_02080abc() & 2) {
            sub_0204bfa4(3);
            r = 1;
        }
        if (r == -1) {
            return;
        }
        sub_0202cb34();
        if (r == 0) {
            o->state = 0xcf;
            return;
        }
        o->state = 2;
        return;
    case 0xcf:
        sub_0202c1a8(g_arm9_02130808[o->kind].m[3], 1, 0, 0xd, 0xe, 2);
        o->state = 0xd0;
        return;
    case 0xd0:
        if (sub_0202cbf8() == 1) {
            return;
        }
        if (sub_0202cbc4() == -1) {
            return;
        }
        sub_0202cb34();
        o->state = 0xd1;
        return;
    case 0xd1:
        func_arm9_020ED838(o);
        sub_020e92e4();
        o->state = 0xd2;
        return;
    case 0xd2:
        if (sub_020e9304() == 0) {
            return;
        }
        o->list1.cursor = 0;
        o->list1.top = 0;
        o->list1.row = 0;
        o->state = 10;
        return;
    case 0xdc:
        sub_0204bfa4(4);
        sub_0202c1a8(o->msg, 1, 0, 0xd, 0xe, 2);
        o->state = 0xdd;
        return;
    case 0xdd:
        if (sub_0202cbf8() == 1) {
            return;
        }
        if (sub_0202cbc4() == -1) {
            return;
        }
        sub_0202cb34();
        o->state = 2;
        return;
    case 0x12c:
        sub_020cca80(1, 0, 4);
        sub_020cca80(0, 0, 4);
        o->state = 0x12d;
        return;
    case 0x12d:
        if (sub_020ccba0(0) == 1) {
            return;
        }
        if (sub_020ccba0(1) == 1) {
            return;
        }
        o->mon1 = sub_020e9400();
        o->mon2 = 0;
        sub_020e9424(&o->list1);
        sub_020e92e4();
        sub_02286090();
        func_arm9_020EB830(o);
        sub_0202de40();
        sub_0202de5c();
        o->state = 0x12e;
        return;
    case 0x12e:
        if (sub_020e9304() == 0) {
            return;
        }
        sub_0202a610(2);
        sub_0202a610(4);
        sub_0205b53c(o->mon1);
        o->state = 0x12f;
        return;
    case 0x12f:
        if (sub_0205b9c0() == 0) {
            return;
        }
        sub_0202de40();
        sub_0202de5c();
        sub_0202a610(1);
        sub_0202a610(3);
        sub_0202eb88(4);
        sub_0202eb88(5);
        reg_GX_POWCNT |= 0x8000;
        sub_0204e82c(0, 1);
        sub_0204e848(0, 1);
        o->state = 0x130;
        return;
    case 0x130:
        o->state = 0;
        return;
    case 0x190:
        sub_0204bfa4(4);
        sub_0202c1a8(o->msg, 1, 0, 0xd, 0xe, 2);
        o->state = 0x191;
        return;
    case 0x191:
        if (sub_0202cbf8() == 1) {
            return;
        }
        if (sub_0202cbc4() == -1) {
            return;
        }
        sub_0202cb34();
        o->state = 2;
        return;
    case 0x1f4:
        sub_020cca80(1, 0, 4);
        sub_020cca80(0, 0, 4);
        o->state = 0x1f5;
        return;
    case 0x1f5:
        if (sub_020ccba0(0) == 1) {
            return;
        }
        if (sub_020ccba0(1) == 1) {
            return;
        }
        sub_02286090();
        sub_020e92e4();
        o->state = 0x1f6;
        return;
    case 0x1f6:
        if (sub_020e9304() == 0) {
            return;
        }
        if (o->mode == 1) {
            o->state = 0x4b0;
            return;
        }
        o->state = 0x258;
        return;
    case 0x4b0:
        func_arm9_020EB6C8();
        sub_020603f0();
        sub_020cc960(1, 0, 4);
        sub_020cc960(0, 0, 4);
        o->state = 0x4b1;
        return;
    case 0x4b1:
        if (sub_020ccba0(0) == 1) {
            return;
        }
        if (sub_020ccba0(1) == 1) {
            return;
        }
        sub_02035ed8(o->mon1, 7, 7, 7, 7, 0);
        o->state = 0x4b2;
        return;
    case 0x4b2:
        if (sub_02036c80() == 1) {
            return;
        }
        sub_020cca80(1, 0, 4);
        sub_020cca80(0, 0, 4);
        o->state = 0x4b3;
        return;
    case 0x4b3:
        if (sub_020ccba0(0) == 1) {
            return;
        }
        if (sub_020ccba0(1) == 1) {
            return;
        }
        sub_02060524();
        func_arm9_020EB640();
        o->state = 10;
        return;
    case 0x320:
        sub_020cca80(1, 0, 4);
        sub_020cca80(0, 0, 4);
        o->state = 0x321;
        return;
    case 0x321:
        if (sub_020ccba0(0) == 1) {
            return;
        }
        if (sub_020ccba0(1) == 1) {
            return;
        }
        sub_020edc08();
        sub_020e92e4();
        o->state = 0x322;
        return;
    case 0x322:
        if (sub_020e9304() == 0) {
            return;
        }
        if (sub_020edc28() != 0) {
            o->state = 10;
        }
        return;
    case 0x258:
        o->list2.pages = 0x7e;
        o->list2.page = 1;
        o->list2.sort = 0;
        o->list2.cursor = 0;
        o->list2.top = 0;
        o->list2.row = 0;
        o->list2.selected = o->mon1;
        o->state = 0x259;
        switch (func_arm9_020EB31C(o, o->mon1)) {
        case -1:
        default:
            o->list2.page = 1;
            break;
        case 0:
            o->list2.page = 2;
            break;
        case 1:
            o->list2.page = 3;
            break;
        case 2:
            o->list2.page = 4;
            break;
        case 3:
            o->list2.page = 5;
            break;
        case 4:
            o->list2.page = 1;
            break;
        case 5:
            o->list2.page = 6;
            break;
        }
        sub_020e905c(o->digimon, o->farms, o->items, o->list2, 7, 7, 0x18);
        sub_020e9330(1);
        sub_020cc960(1, 0, 4);
        sub_020cc960(0, 0, 4);
        o->state = 0x259;
        return;
    case 0x259:
        sub_020edb6c(o->mon1);
        o->state = 0x25a;
        return;
    case 0x25a:
        if (sub_020ccba0(0) == 1) {
            return;
        }
        if (sub_020ccba0(1) == 1) {
            return;
        }
        sub_020e9330(2);
        o->state = 0x25b;
        return;
    case 0x25b:
        r = sub_020e9320();
        if (r == 0) {
            return;
        }
        sub_020e9330(1);
        if (r == 2) {
            sub_0204bfa4(3);
            o->state = 0x320;
            return;
        }
        if (r != 1) {
            return;
        }
        sub_0204bfa4(1);
        o->mon2 = sub_020e9400();
        sub_020e9424(&o->list2);
        if (o->mon2 != 0) {
            sub_0203db84(1, sub_020ccee8(o->mon2));
        }
        o->state = 0x25c;
        return;
    case 0x25c:
        r = func_arm9_020ED494(o);
        if (r >= 0) {
            o->msg = r;
            o->state = 0x2bc;
            return;
        }
        if (o->mon2 == 0) {
            o->state = 0x384;
            return;
        }
        o->state = 0x3e8;
        return;
    case 0x2bc:
        sub_0204bfa4(4);
        sub_0202c1a8(o->msg, 1, 0, 0xd, 0xe, 2);
        o->state = 0x2bd;
        return;
    case 0x2bd:
        if (sub_0202cbf8() == 1) {
            return;
        }
        if (sub_0202cbc4() == -1) {
            return;
        }
        sub_0202cb34();
        o->state = 0x25a;
        return;
    case 0x384:
        switch (o->list2.page) {
        case 1:
            msg = 0x168;
            o->msg = 0x16b;
            break;
        case 2:
            sub_0203db84(2, sub_020cd308(&o->farms[0]));
            msg = 0x169;
            o->msg = 0x16c;
            break;
        case 3:
            sub_0203db84(2, sub_020cd308(&o->farms[1]));
            msg = 0x169;
            o->msg = 0x16c;
            break;
        case 4:
            sub_0203db84(2, sub_020cd308(&o->farms[2]));
            msg = 0x169;
            o->msg = 0x16c;
            break;
        case 5:
            sub_0203db84(2, sub_020cd308(&o->farms[3]));
            msg = 0x169;
            o->msg = 0x16c;
            break;
        case 6:
            msg = 0x16a;
            o->msg = 0x16d;
            break;
        case 0:
        default:
            o->msg = 0x16c;
            msg = 0x168;
            break;
        }
        sub_0202c1a8(msg, 1, 0, 0xd, 0xe, 0);
        o->state = 0x385;
        return;
    case 0x385:
        if (sub_0202cbf8() == 1) {
            return;
        }
        r = sub_0202cbc4();
        if (sub_02080abc() & 2) {
            sub_0204bfa4(3);
            r = 1;
        }
        if (r == -1) {
            return;
        }
        sub_0202cb34();
        if (r == 0) {
            if (sub_02030b2c(o->mon1->id) >= 0) {
                o->state = 0x387;
            } else {
                o->state = 0x389;
            }
        } else {
            o->state = 0x25a;
        }
        return;
    case 0x387:
        sub_0202c1a8(0x16f, 1, 0, 0xd, 0xe, 0);
        o->state = 0x388;
        return;
    case 0x388:
        if (sub_0202cbf8() == 1) {
            return;
        }
        r = sub_0202cbc4();
        if (sub_02080abc() & 2) {
            sub_0204bfa4(3);
            r = 1;
        }
        if (r == -1) {
            return;
        }
        sub_0202cb34();
        if (r == 0) {
            o->state = 0x389;
            return;
        }
        o->state = 0x25a;
        return;
    case 0x389:
        sub_0202c1a8(o->msg, 1, 0, 0xd, 0xe, 2);
        o->state = 0x38a;
        return;
    case 0x38a:
        if (sub_0202cbf8() == 1) {
            return;
        }
        if (sub_0202cbc4() == -1) {
            return;
        }
        sub_0202cb34();
        o->state = 0x38b;
        return;
    case 0x38b:
        func_arm9_020ED8A0(o);
        o->list1.cursor = 0;
        o->list1.top = 0;
        o->list1.row = 0;
        o->state = 0x320;
        return;
    case 0x3e8:
        sub_0202c1a8(0x16e, 1, 0, 0xd, 0xe, 0);
        o->state = 0x3e9;
        return;
    case 0x3e9:
        if (sub_0202cbf8() == 1) {
            return;
        }
        r = sub_0202cbc4();
        if (sub_02080abc() & 2) {
            sub_0204bfa4(3);
            r = 1;
        }
        if (r == -1) {
            return;
        }
        sub_0202cb34();
        if (r == 0) {
            if (sub_02030b2c(o->mon1->id) >= 0 || sub_02030b2c(o->mon2->id) >= 0) {
                o->state = 0x3ea;
            } else {
                o->state = 0x3ec;
            }
        } else {
            o->state = 0x25a;
        }
        return;
    case 0x3ea:
        sub_0202c1a8(0x16f, 1, 0, 0xd, 0xe, 0);
        o->state = 0x3eb;
        return;
    case 0x3eb:
        if (sub_0202cbf8() == 1) {
            return;
        }
        r = sub_0202cbc4();
        if (sub_02080abc() & 2) {
            sub_0204bfa4(3);
            r = 1;
        }
        if (r == -1) {
            return;
        }
        sub_0202cb34();
        if (r == 0) {
            o->state = 0x3ec;
            return;
        }
        o->state = 0x25a;
        return;
    case 0x3ec:
        sub_0203db84(0, sub_020ccee8(o->mon1));
        switch (func_arm9_020EB31C(o, o->mon2)) {
        case 0:
        default:
            msg = 0x16c;
            sub_0203db84(2, sub_020cd308(&o->farms[0]));
            break;
        case 1:
            msg = 0x16c;
            sub_0203db84(2, sub_020cd308(&o->farms[1]));
            break;
        case 2:
            msg = 0x16c;
            sub_0203db84(2, sub_020cd308(&o->farms[2]));
            break;
        case 3:
            msg = 0x16c;
            sub_0203db84(2, sub_020cd308(&o->farms[3]));
            break;
        case 4:
            msg = 0x16b;
            break;
        case 5:
            msg = 0x16d;
            break;
        }
        sub_0202c1a8(msg, 1, 0, 0xd, 0xe, 2);
        o->state = 0x3ed;
        return;
    case 0x3ed:
        if (sub_0202cbf8() == 1) {
            return;
        }
        if (sub_0202cbc4() == -1) {
            return;
        }
        sub_0202cb34();
        o->state = 0x3ee;
        return;
    case 0x3ee:
        sub_0203db84(0, sub_020ccee8(o->mon2));
        switch (func_arm9_020EB31C(o, o->mon1)) {
        case 0:
        default:
            msg = 0x16c;
            sub_0203db84(2, sub_020cd308(&o->farms[0]));
            break;
        case 1:
            msg = 0x16c;
            sub_0203db84(2, sub_020cd308(&o->farms[1]));
            break;
        case 2:
            msg = 0x16c;
            sub_0203db84(2, sub_020cd308(&o->farms[2]));
            break;
        case 3:
            msg = 0x16c;
            sub_0203db84(2, sub_020cd308(&o->farms[3]));
            break;
        case 4:
            msg = 0x16b;
            break;
        case 5:
            msg = 0x16d;
            break;
        }
        sub_0202c1a8(msg, 1, 0, 0xd, 0xe, 2);
        o->state = 0x3ef;
        return;
    case 0x3ef:
        if (sub_0202cbf8() == 1) {
            return;
        }
        if (sub_0202cbc4() == -1) {
            return;
        }
        sub_0202cb34();
        o->state = 0x3f0;
        return;
    case 0x3f0:
        func_arm9_020ED940(o);
        o->list1.cursor = 0;
        o->list1.top = 0;
        o->list1.row = 0;
        o->state = 0x320;
        break;
    }
}

/* 0x020ED460 */
s32 func_arm9_020ED460(Task020EB2F8 *o)
{
    if (func_arm9_020ED618(o) != 0) {
        return 0x174;
    }
    if (func_arm9_020ED658(o) != 0) {
        return 0x173;
    }
    return -1;
}

/* 0x020ED494 */
s32 func_arm9_020ED494(Task020EB2F8 *o)
{
    if (func_arm9_020ED574(o) != 0) {
        switch (o->list2.page) {
        case 1:
            return 0x165;
        case 2:
        case 3:
        case 4:
        case 5:
            return 0x166;
        case 6:
            return 0x167;
        default:
            return 0x165;
        }
    }
    if (func_arm9_020ED618(o) != 0) {
        return 0x174;
    }
    if (func_arm9_020ED658(o) != 0) {
        return 0x173;
    }
    if (func_arm9_020ED698(o) != 0) {
        return 0x175;
    }
    if (func_arm9_020ED72C(o) != 0) {
        return 0x176;
    }
    if (func_arm9_020ED7C0(o) != 0) {
        return 0x170;
    }
    return -1;
}

/* 0x020ED574 */
s32 func_arm9_020ED574(Task020EB2F8 *o)
{
    s32 t;
    s32 a;
    s32 b;

    a = func_arm9_020EB31C(o, o->mon1);
    b = func_arm9_020EB31C(o, o->mon2);
    if (a == b) {
        return 1;
    }
    if (b != -1) {
        return 0;
    }
    switch (o->list2.page) {
    case 0:
        break;
    case 1:
        t = 4;
        break;
    case 2:
        t = 0;
        break;
    case 3:
        t = 1;
        break;
    case 4:
        t = 2;
        break;
    case 5:
        t = 3;
        break;
    case 6:
        t = 5;
        break;
    }
    if (a == t) {
        return 1;
    }
    return 0;
}

/* 0x020ED618 */
BOOL func_arm9_020ED618(Task020EB2F8 *o)
{
    if ((sub_02030c20(o->mon1) & 4) != 0) {
        return 1;
    }
    if (o->mon2 == 0) {
        return 0;
    }
    return (sub_02030c20(o->mon2) & 4) != 0;
}

/* 0x020ED658 */
BOOL func_arm9_020ED658(Task020EB2F8 *o)
{
    if ((sub_02030c20(o->mon1) & 8) != 0) {
        return 1;
    }
    if (o->mon2 == 0) {
        return 0;
    }
    return (sub_02030c20(o->mon2) & 8) != 0;
}

/* 0x020ED698 */
s32 func_arm9_020ED698(Task020EB2F8 *o)
{
    DigimonData *a = o->mon1;
    if (a == 0 || o->mon2 == 0) {
        if (o->list2.page == 1) {
            if (sub_02030c20(a) & 2) {
                return 1;
            }
        }
        return 0;
    }
    if (sub_02030c20(a) & 2) {
        if (sub_02030b2c(o->mon2->id) >= 0) {
            return 1;
        }
    }
    if (sub_02030c20(o->mon2) & 2) {
        if (sub_02030b2c(o->mon1->id) >= 0) {
            return 1;
        }
    }
    return 0;
}

/* 0x020ED72C */
s32 func_arm9_020ED72C(Task020EB2F8 *o)
{
    DigimonData *a = o->mon1;
    if (a == 0 || o->mon2 == 0) {
        if (o->list2.page == 1) {
            if (sub_02030c20(a) & 0x10) {
                return 1;
            }
        }
        return 0;
    }
    if (sub_02030c20(a) & 0x10) {
        if (sub_02030b2c(o->mon2->id) >= 0) {
            return 1;
        }
    }
    if (sub_02030c20(o->mon2) & 0x10) {
        if (sub_02030b2c(o->mon1->id) >= 0) {
            return 1;
        }
    }
    return 0;
}

/* 0x020ED7C0 */
s32 func_arm9_020ED7C0(Task020EB2F8 *o)
{
    if (sub_02030c34() > 1) return 0;
    if (o->mon1 != 0 && sub_02030b2c(o->mon1->id) >= 0) {
        if (o->mon2 == 0) return 1;
    }
    if (o->mon2 != 0 && sub_02030b2c(o->mon2->id) >= 0) {
        if (o->mon1 == 0) return 1;
    }
    return 0;
}

/* 0x020ED838 */
void func_arm9_020ED838(Task020EB2F8 *o)
{
    DigimonData *p = o->mon1;
    u32 f = sub_02030c20(p);
    sub_020cd744(p->id);
    sub_020309b4(p->id);
    if ((f & 0x16) == 0) sub_02033b88(p->species, 100);
    if ((f & 6) != 0) {
        sub_02030d14(sub_0202e700(2));
        sub_02030bb0(0, 4);
        return;
    }
    sub_02030d14(p->id);
}

/* 0x020ED8A0 */
void func_arm9_020ED8A0(Task020EB2F8 *o)
{
    DigimonData *p = o->mon1;
    u32 s = o->list2.page;

    sub_020cd744(p->id);
    sub_020309b4(p->id);
    switch (s) {
    case 0:
        break;
    case 1:
        sub_02033000(p->id);
        break;
    case 2:
        sub_020cd630(&o->farms[0], p->id);
        break;
    case 3:
        sub_020cd630(&o->farms[1], p->id);
        break;
    case 4:
        sub_020cd630(&o->farms[2], p->id);
        break;
    case 5:
        sub_020cd630(&o->farms[3], p->id);
        break;
    case 6:
        break;
    }
}

/* 0x020ED940 */
void func_arm9_020ED940(Task020EB2F8 *o)
{
    DigimonData *p5;
    s32 k1;
    s32 k2;
    s32 v1;
    s32 v2;
    DigimonData *p7;
    s32 t;

    p7 = o->mon2;
    v1 = -1;
    v2 = -1;
    p5 = o->mon1;
    switch (func_arm9_020EB31C(o, p7)) {
    case 0:
    default: k1 = 2; break;
    case 1: k1 = 3; break;
    case 2: k1 = 4; break;
    case 3: k1 = 5; break;
    case 4: k1 = 1; break;
    case 5: k1 = 6; break;
    }
    switch (func_arm9_020EB31C(o, o->mon1)) {
    case 0:
    default: k2 = 2; break;
    case 1: k2 = 3; break;
    case 2: k2 = 4; break;
    case 3: k2 = 5; break;
    case 4: k2 = 1; break;
    case 5: k2 = 6; break;
    }
    sub_020cd744(p5->id);
    t = sub_02030ab0(p5->id);
    if (t != -1) v2 = t;
    sub_020cd744(p7->id);
    t = sub_02030ab0(p7->id);
    if (t != -1) v1 = t;
    switch (k1) {
    case 0: break;
    case 1: sub_020309a4(v1, p5->id); break;
    case 2: sub_020cd630(&o->farms[0], p5->id); break;
    case 3: sub_020cd630(&o->farms[1], p5->id); break;
    case 4: sub_020cd630(&o->farms[2], p5->id); break;
    case 5: sub_020cd630(&o->farms[3], p5->id); break;
    case 6: break;
    }
    switch (k2) {
    case 0: break;
    case 1: sub_020309a4(v2, p7->id); return;
    case 2: sub_020cd630(&o->farms[0], p7->id); return;
    case 3: sub_020cd630(&o->farms[1], p7->id); return;
    case 4: sub_020cd630(&o->farms[2], p7->id); return;
    case 5: sub_020cd630(&o->farms[3], p7->id); return;
    case 6: break;
    default: break;
    }
}
