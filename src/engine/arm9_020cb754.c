/* arm9 0x020CB754-0x020CCEE8, 49 functions: the scene switch, the drifting sprites and the sprite list of the menus,
 * then small helpers for screens, keys and icons. Written by hand from the slice scene_switch_020cb754.c and
 * src\arm9\func_<ADDR>.c; functions are in ROM order.
 *   .data 0x0212CE80-0x0212CEA0, .bss 0x021F7C24-0x021F7F80
 * Edge in front: 0x020CC4C8 reaches list and count from the literal 0x021F7C24, which is the start of this file's variables; with
 * the word 0x021F7C20 of the map scene in the same file it would be that address. */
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
#include "shared/globals.h"
#include "shared/globals_d.h"
#include "shared/overlays.h"
#include "shared/overlays_h.h"
#include "shared/ov00.h"
#include "shared/ov07.h"
#include "shared/ov13.h"
#include "shared/structs_b.h"
#include "shared/structs_h.h"

/* one sprite to show, 16 bytes */
typedef struct {
    u16 id;
    s16 x;
    s16 y;
    u16 h6;
    u16 h8;
    u16 ha;
    u16 hc;
    u16 sub;            /* 0x0e: 0 = main screen */
} Item;

typedef struct {
    s32 spr;
    u16 flags;          /* 0x04 */
    u16 h6;
    u16 h8;
    u8 padA[2];
} Slot;

/* sprite object, only the members used here */
typedef struct {
    u16 a0;
    s16 x;
    u16 a4;
    s16 y;
    u8 pad8[0x12 - 8];
    s16 h12;
    u8 pad14[2];
    s16 h16;
    u8 pad18[0x84 - 0x18];
    u16 h84;
} Sprite;

typedef struct {
    u8 pad0[0x1c];
    s32 step;           /* 0x1c */
    s32 wait;           /* 0x20 */
    u8 pad24[0x64 - 0x24];
    u8 b64;
} SceneTask;

typedef struct {
    u8 pad0[0x60];
    u16 h60;
    u8 pad62[2];
    u16 step;           /* 0x64 */
    u8 pad66[0x28];
    u16 done;           /* 0x8e */
} PageTask;

typedef struct {
    u8 pad0[0x7c];
    s32 slot;           /* 0x7c */
    u8 pad80[0xc4 - 0x80];
    u16 hc4;
    u8 padc6[2];
    u8 bc8;
    u8 bc9;
    u8 padca[0xd6 - 0xca];
    u8 bd6;
    u8 bd7;
    u8 bd8;
    u8 bd9;
} MenuTask;

/* all with a value: one section, reached from one literal; sorted by size, equal sizes come out in an order of their own */
static u8 data_021F7C25 = 0;            /* the sprite list is shown */
u8 data_021F7C24 = 0;                   /* state of the scene: 0x40 = the overlay is done, 0x80 = over */
static u16 data_021F7C28 = 0;           /* step of the drifting sprites */
static u16 data_021F7C2A = 0;           /* flags of the drifting sprites */
static u16 data_021F7C26 = 0;           /* kind of the scene, 0 to 3 */
static void *data_021F7C34 = 0;         /* record for overlay 13 */
static u32 data_021F7C2C = 0;           /* entries of the sprite list */
static Item *data_021F7C30 = 0;         /* sprite list */
u16 data_021F7C38[4] = { 0 };           /* values for overlay 13 */
static u16 data_021F7C40[16] = { 0 };   /* drifting sprites: number of the sprite */
static s16 data_021F7C60[16] = { 0 };   /* direction y */
static s16 data_021F7C80[16] = { 0 };   /* direction x */
static s32 data_021F7CA0[16] = { 0 };   /* bits: the others it has hit */
static Slot data_021F7CE0[56] = { 0 };

/* icons */
static s16 data_0212CE80[6] = { 18, 19, 20, 21, 22, 21 };       /* of the stages */
static s16 data_0212CE8C[10] = { 0, 1, 2, 3, 4, 5, 6, 7, 8, 8 }; /* of the species */

void func_arm9_020CB790(void);
void func_arm9_020CB990(void);
void func_arm9_020CB9C8(void);
void func_arm9_020CBA20(MenuTask *o);
void func_arm9_020CBA9C(MenuTask *o);
void func_arm9_020CC1F0(void);
void func_arm9_020CC2BC(void);
void func_arm9_020CC2E4(void);
void func_arm9_020CC370(void);
void func_arm9_020CC398(void);
void func_arm9_020CC41C(void);
void func_arm9_020CC444(void);
void func_arm9_020CC730(void);

/* 0x020CB754 */
void func_arm9_020CB754(s32 v)
{
    SceneTask *p;

    data_021F7C26 = v;
    p = sub_02082320(func_arm9_020CB790, 0x119);
    p->step = 0;
    p->wait = 0;
    p->b64 = 0xff;
}

/* 0x020CB790 */
void func_arm9_020CB790(void)
{
    SceneTask *o = sub_0208245c();
    s32 v = o->wait;

    if (v > 0) {
        o->wait = v - 1;
        return;
    }
    switch (o->step) {
    case 0:
        sub_0202e110(0, 0, 4);
        sub_0202e1bc(0, 0, 4);
        data_021F7C24 = 0;
        o->step = o->step + 1;
        break;
    case 1:
        if (sub_0204cf44() != 0) {
            return;
        }
        sub_0204c19c();
        sub_0204c1b4();
        func_022036C8();
        sub_020664ac();
        o->step = o->step + 1;
        break;
    case 2:
        sub_0207ac0c();
        sub_0207ac30();
        sub_02060524();
        func_ov00_021FEE9C();
        func_02200C94();
        o->step = o->step + 1;
        break;
    case 3:
        if (data_021F7C26 == 0) {
            sub_0202a610(6);
            func_arm9_020CB990();
        } else if (data_021F7C26 == 1) {
            func_arm9_020CC2BC();
        } else if (data_021F7C26 == 2) {
            func_arm9_020CC370();
        } else if (data_021F7C26 == 3) {
            func_arm9_020CC41C();
        }
        o->step = o->step + 1;
        break;
    case 4:
        if (data_021F7C24 != 0x40) {
            return;
        }
        sub_0202a610(1);
        sub_0202a610(3);
        sub_0202de40();
        sub_0202de5c();
        func_ov00_022036F4();
        sub_0202e000(0, 0, 4);
        sub_0202e088(0, 0, 4);
        o->step = o->step + 1;
        break;
    case 5:
        if (sub_0204cf44() != 0) {
            return;
        }
        func_ov00_022034D0();
        o->step = o->step + 1;
        break;
    case 6:
        sub_020823d8(o);
        data_021F7C24 = 0x80;
        data_021F7C26 = 0;
        if (o->b64 == 0xff) {
            return;
        }
        sub_0203ebc4(o->b64);
        break;
    }
}

/* 0x020CB970 */
u8 func_arm9_020CB970(void)
{
    return data_021F7C24 == 0x80;
}

/* 0x020CB990 */
void func_arm9_020CB990(void)
{
    MenuTask *p = sub_02082320(func_arm9_020CB9C8, 0x118);

    p->bd6 = 0;
    p->bd8 = 0;
    p->bd9 = 0;
    p->hc4 = 0;
    p->bc8 = 9;
    p->bc9 = 0;
}

/* 0x020CB9C8 */
void func_arm9_020CB9C8(void)
{
    MenuTask *o = sub_0208245c();

    switch (o->bd8) {
    case 0:
        func_ov08_02287108(o);
        break;
    case 1:
        func_ov08_02287698(o);
        break;
    case 2:
        func_ov08_02287308(o);
        break;
    case 3:
        break;
    case 4:
        func_arm9_020CBA20(o);
        break;
    case 5:
        func_arm9_020CBA9C(o);
        break;
    }
}

/* 0x020CBA20 */
void func_arm9_020CBA20(MenuTask *o)
{
    if (o->bd7 == 0) {
        sub_0202a610(3);
        o->bd7++;
        sub_0204becc(0x1f);
        sub_0207d820();
    } else if (o->bd7 == 1) {
        if (func_ov11_022A4CA0() != 0) {
            o->bd7++;
        }
    } else if (o->bd7 == 2) {
        sub_0202a610(6);
        o->bd7 = 0;
        o->bd8 = 0;
    }
}

/* 0x020CBA9C */
void func_arm9_020CBA9C(MenuTask *o)
{
    if (o->bd7 == 0) {
        sub_0202a610(4);
        sub_0202eb88(9);
        o->bd7 = o->bd7 + 1;
        sub_02067828();
        sub_0204becc(0x1f);
        func_ov07_02288AF4(&g_021357C8.digimon[o->slot]);
        return;
    }
    if (o->bd7 == 1) {
        if (func_ov07_02289340() != 1) {
            return;
        }
        o->bd7 = o->bd7 + 1;
        return;
    }
    if (o->bd7 != 2) {
        return;
    }
    sub_02067c30();
    sub_0202a610(1);
    sub_0202a610(6);
    o->bd7 = 0;
    o->bd8 = 0;
}

/* 0x020CBB44 */
u8 func_arm9_020CBB44(s32 a, s32 b)
{
    u8 r = 8;
    if (a < 0 && b < 0) {
        r = 12;
    } else if (a > 0 && b < 0) {
        r = 9;
    } else if (a > 0 && b > 0) {
        r = 11;
    } else if (a < 0 && b > 0) {
        r = 14;
    }
    return r;
}

/* 0x020CBB94 */
Sprite *func_arm9_020CBB94(u8 idx)
{
    if ((data_021F7C2A & 2) != 0) {
        return sub_02062370(data_021F7C40[idx]);
    }
    return sub_02062338(data_021F7C40[idx]);
}

/* 0x020CBBD8 */
void func_arm9_020CBBD8(s32 a, s16 b, s16 c, s16 d, s16 e, u16 idx, u8 f, u8 g)
{
    Sprite *o;

    if ((data_021F7C2A & 2) != 0) {
        data_021F7C40[idx] = sub_02060a74(sub_02030698(a), b, c, idx);
        o = sub_02062370(data_021F7C40[idx]);
        o->h84 = g;
        o->h12 = d;
        o->h16 = e;
        sub_02061a00(data_021F7C40[idx], 0x70);
        sub_02066c44(data_021F7C40[idx]);
        sub_02062b9c(o, f);
    } else {
        data_021F7C40[idx] = sub_02060560(sub_02030698(a), b, c, idx);
        o = sub_02062338(data_021F7C40[idx]);
        o->h84 = g;
        o->h12 = d;
        o->h16 = e;
        sub_02061958(data_021F7C40[idx], 0x70);
        sub_02066c34(data_021F7C40[idx]);
        sub_02062b9c(o, f);
    }
}

/* 0x020CBCFC */
void func_arm9_020CBCFC(void)
{
    if (data_021F7C2A & 2) {
        sub_02061c88();
        return;
    }
    sub_02061c68();
}

/* 0x020CBD24 */
u32 func_arm9_020CBD24(void)
{
    u32 i = 0;
    do {
        u32 r = sub_02082090(0x28);
        if (g_021357C8.digimon[r].id != 0) {
            return g_021357C8.digimon[r].species;
        }
    } while (i++ <= 0xc8);
    return (u16)sub_02082090(0x28);
}

/* 0x020CBD84 */
void func_arm9_020CBD84(u16 v)
{
    data_021F7C28 = 0;
    data_021F7C2A = v;
    sub_0201a154(data_021F7C40, 0, sizeof(data_021F7C40));
}

/* 0x020CBDB0 */
void func_arm9_020CBDB0(void)
{
    data_021F7C2A |= 1;
}

/* 0x020CBDC8 */
s32 func_arm9_020CBDC8(void)
{
    /* as narrow as the parameters of 0x020CBBD8: the ROM hands them over without narrowing (fn+0xbc..0xdc) */
    s16 x;
    s16 y;
    u16 i;
    u16 j;
    s32 curX;
    s32 curY;
    u8 fp;
    u8 sb;
    Sprite *p;
    Sprite *q;

    for (;;) {
        if (data_021F7C28 == 0) {
            i = 0;
            do {
                x = (s16)sub_020820cc(0x100);
                y = (s16)sub_020820cc(0xc0);
                data_021F7C80[i] = -1;
                if (x < 0x80) {
                    data_021F7C80[i] = 1;
                }
                data_021F7C60[i] = -1;
                if (y < 0x60) {
                    data_021F7C60[i] = 1;
                }
                func_arm9_020CBB94((u8)i);
                fp = func_arm9_020CBB44(data_021F7C80[i], data_021F7C60[i]);
                sb = 2;
                if (data_021F7C2A & 4) {
                    sb = 0;
                }
                if (data_021F7C2A & 8) {
                    sb = 1;
                }
                if (data_021F7C2A & 0x10) {
                    sb = 2;
                }
                if (data_021F7C2A & 0x20) {
                    sb = 3;
                }
                func_arm9_020CBBD8(func_arm9_020CBD24(), x, y, data_021F7C80[i], data_021F7C60[i], (u8)i, fp, sb);
                data_021F7CA0[i] = 0;
                i++;
            } while (i < 16);
            data_021F7C28++;
        } else if (data_021F7C28 == 1) {
            i = 0;
            do {
                p = func_arm9_020CBB94((u8)i);
                if (!(p->x >= -32 && p->x <= 0x120 && p->y >= -32 && p->y <= 0xe0)) {
                    data_021F7CA0[i] = 0;
                    if (sub_02082090(0xff) > 0x80) {
                        p->x = 0x110;
                        if (sub_02082090(0xff) > 0x80) {
                            p->x = -16;
                        }
                        p->y = (s16)sub_020820cc(0xc0);
                    } else {
                        p->y = 0x110;
                        if (sub_02082090(0xff) > 0x80) {
                            p->y = -16;
                        }
                        p->x = (s16)sub_020820cc(0x100);
                    }
                    data_021F7C80[i] = -1;
                    data_021F7C60[i] = -1;
                    if (p->x < 0x80) {
                        data_021F7C80[i] = 1;
                    }
                    if (p->y < 0x60) {
                        data_021F7C60[i] = 1;
                    }
                    q = func_arm9_020CBB94((u8)i);
                    fp = func_arm9_020CBB44(data_021F7C80[i], data_021F7C60[i]);
                    sub_02066c34(data_021F7C40[i]);
                    sub_02062b9c(q, fp);
                } else {
                    q = func_arm9_020CBB94((u8)i);
                    q->x = q->x + data_021F7C80[i];
                    q->y = q->y + data_021F7C60[i];
                }
                curX = q->x;
                curY = q->y;

                for (j = 0; j < 16; j++) {
                    if (j == i) {
                        continue;
                    }
                    if (data_021F7CA0[i] & (1 << j)) {
                        continue;
                    }
                    p = func_arm9_020CBB94((u8)j);
                    if (curX > p->x - 16 && curX < p->x + 16 && curY > p->y - 16 && curY < p->y + 16) {
                        data_021F7C80[j] *= -1;
                        fp = func_arm9_020CBB44(data_021F7C80[j], data_021F7C60[j]);
                        sub_02066c34(data_021F7C40[j]);
                        sub_02062b9c(p, fp);
                        data_021F7CA0[i] |= 1 << j;
                    }
                }
                i++;
            } while (i < 16);

            if ((data_021F7C2A & 1) == 0) {
                break;
            }
            func_arm9_020CBCFC();
            data_021F7C28++;
        } else if (data_021F7C28 == 2) {
            return 1;
        } else {
            break;
        }
    }
    return 0;
}

/* 0x020CC1C4 */
void func_arm9_020CC1C4(u16 v)
{
    SceneTask *p;

    func_arm9_020CBD84(v);
    p = sub_02082320(func_arm9_020CC1F0, 0x11a);
    p->step = 0;
    p->wait = 0;
}

/* 0x020CC1F0 */
void func_arm9_020CC1F0(void)
{
    SceneTask *p;

    p = sub_0208245c();
    if (func_arm9_020CBDC8() != 1) {
        return;
    }
    sub_020823d8(p);
}

/* 0x020CC214 */
void func_arm9_020CC214(void)
{
    func_arm9_020CBDB0();
}

/* 0x020CC220: the argument is passed on in r0 */
s32 func_arm9_020CC220(s32 x)
{
    s32 *p;
    p = sub_02032db8(x);
    return *p;
}

/* 0x020CC230 */
s32 func_arm9_020CC230(s32 x, s32 want)
{
    s32 c;
    s32 r;
    for (;;) {
        if (x < 0x41) c = 0;
        else if (x < 0x61) c = 1;
        else if (x < 0xa8) c = 2;
        else if (x < 0x120) c = 3;
        else if (x < 0x191) c = 4;
        else if (x < 0x1f6) c = 5;
        if (c == want) {
            break;
        }
        r = func_arm9_020CC220(x);
        if (r == -1) {
            break;
        }
        x = r;
    }
    return x;
}

/* 0x020CC2BC */
void func_arm9_020CC2BC(void)
{
    PageTask *p = sub_02082320(func_arm9_020CC2E4, 0x11a);

    p->h60 = 0;
    p->step = 0;
}

/* 0x020CC2E4 */
void func_arm9_020CC2E4(void)
{
    PageTask *o = sub_0208245c();

    switch (o->step) {
    case 0:
        func_ov13_022A4CA0(o, data_021F7C34);
        o->step = o->step + 1;
        break;
    case 1:
        func_ov13_022A4FAC(o);
        if (o->done != 0) {
            o->step = o->step + 1;
        }
        break;
    case 2:
        func_ov13_022A4F5C(o);
        data_021F7C24 = 0x40;
        o->step = o->step + 1;
        break;
    case 3:
        break;
    }
}

/* 0x020CC370 */
void func_arm9_020CC370(void)
{
    PageTask *p = sub_02082320(func_arm9_020CC398, 0x11a);

    p->h60 = 0;
    p->step = 0;
}

/* 0x020CC398 */
void func_arm9_020CC398(void)
{
    PageTask *o = sub_0208245c();

    switch (o->step) {
    case 0:
        func_ov13_022A6D18(o);
        o->step++;
        break;
    case 1:
        func_ov13_022A6EC8(o);
        if (o->done != 0) {
            o->step++;
        }
        break;
    case 2:
        func_ov13_022A6E78(o);
        data_021F7C24 = 0x40;
        o->step++;
        break;
    case 3:
        break;
    }
}

/* 0x020CC41C */
void func_arm9_020CC41C(void)
{
    PageTask *p = sub_02082320(func_arm9_020CC444, 0x11a);

    p->h60 = 0;
    p->step = 0;
}

/* 0x020CC444 */
void func_arm9_020CC444(void)
{
    PageTask *o = sub_0208245c();

    switch (o->step) {
    case 0:
        func_ov13_022A85D0(o);
        o->step++;
        break;
    case 1:
        func_ov13_022A8898(o);
        if (o->done != 0) {
            o->step++;
        }
        break;
    case 2:
        func_ov13_022A8848(o);
        data_021F7C24 = 0x40;
        o->step++;
        break;
    case 3:
        break;
    }
}

/* 0x020CC4C8 */
void func_arm9_020CC4C8(void *list, u32 count)
{
    u16 i;
    Item *it;
    Slot *e;

    if (data_021F7C25 != 0) {
        func_arm9_020CC730();
    }
    data_021F7C30 = list;
    data_021F7C2C = count;
    for (i = 0; i < data_021F7C2C; i++) {
        it = &data_021F7C30[i];
        if (it->sub == 0) {
            e = &data_021F7CE0[i];
            e->spr = sub_0207a944(data_021F7C30[i].id, it->x, it->y, it->h6, it->h8);
            sub_0207d260(e->spr, data_021F7C30[i].hc);
            sub_0207c034(e->spr, data_021F7C30[i].ha, -1);
            sub_0207c21c(e->spr, 0x10);
        } else {
            e = &data_021F7CE0[i];
            e->spr = sub_0207aaa8(data_021F7C30[i].id, it->x, it->y, it->h6, it->h8);
            sub_0207d298(e->spr, data_021F7C30[i].hc);
            sub_0207c078(e->spr, data_021F7C30[i].ha, -1);
            sub_0207c250(e->spr, 0x10);
        }
        e->h8 = 0xffff;
    }
    data_021F7C25 = 1;
}

/* 0x020CC61C */
void func_arm9_020CC61C(void)
{
    u16 i;

    if (data_021F7C30 == NULL || data_021F7C2C == 0) {
        return;
    }
    for (i = 0; i < data_021F7C2C; i++) {
        if (data_021F7CE0[i].flags & 1) {
            if (data_021F7C30[i].sub == 0) {
                sub_0207c284(data_021F7CE0[i].spr, 0x10);
            } else {
                sub_0207c2bc(data_021F7CE0[i].spr, 0x10);
            }
        } else {
            if (data_021F7C30[i].sub == 0) {
                sub_0207c21c(data_021F7CE0[i].spr, 0x10);
            } else {
                sub_0207c250(data_021F7CE0[i].spr, 0x10);
            }
        }
        if (data_021F7CE0[i].flags & 2) {
            data_021F7CE0[i].flags &= ~2;
            if (data_021F7C30[i].sub == 0) {
                sub_0207c034(data_021F7CE0[i].spr, data_021F7CE0[i].h6, -1);
            } else {
                sub_0207c078(data_021F7CE0[i].spr, data_021F7CE0[i].h6, -1);
            }
        }
    }
}

/* 0x020CC730 */
void func_arm9_020CC730(void)
{
    s16 i;

    for (i = 0; i < data_021F7C2C; i++) {
        if (data_021F7C30[i].sub == 0) {
            sub_0207ac54(data_021F7CE0[i].spr);
        } else {
            sub_0207ad14(data_021F7CE0[i].spr);
        }
        data_021F7CE0[i].flags = 0;
    }
    data_021F7C30 = 0;
    data_021F7C2C = 0;
    data_021F7C25 = 0;
}

/* 0x020CC7B4 */
void func_arm9_020CC7B4(u16 i, u16 v)
{
    data_021F7CE0[i].h6 = v;
    data_021F7CE0[i].flags |= 2;
}

/* 0x020CC7E0 */
void func_arm9_020CC7E0(u16 idx, s32 on)
{
    if (on != 0) {
        data_021F7CE0[idx].flags |= 1;
    } else {
        data_021F7CE0[idx].flags &= ~1;
    }
}

/* 0x020CC81C */
void func_arm9_020CC81C(u16 idx, s16 a, s16 b)
{
    if (data_021F7C30[idx].sub == 0) {
        sub_0207c37c(data_021F7CE0[idx].spr, (u16)a, (u16)b);
    } else {
        sub_0207c3c8(data_021F7CE0[idx].spr, (u16)a, (u16)b);
    }
}

/* 0x020CC888: writes 7 values from 0x021F7C38 on, past the 4 that fit before data_021F7C40 (ROM: loop to 7) */
void func_arm9_020CC888(u16 *src, void *mon)
{
    u8 i = 0;

    do {
        data_021F7C38[i] = src[i];
        i++;
    } while (i < 7);
    data_021F7C34 = mon;
}

/* 0x020CC8C4: which of the two versions of the game this is, 0 = Dawn */
s32 func_arm9_020CC8C4(void)
{
    return 0;
}

/* 0x020CC8CC */
s32 func_arm9_020CC8CC(void)
{
    s32 r = func_arm9_020CC8C4();
    return r == 0;
}

/* 0x020CC8E4: is the main screen (on = 1) the upper one? */
s32 func_arm9_020CC8E4(s32 a)
{
    if ((s32)(reg_GX_POWCNT & 0x8000) >> 15 == 1) {
        if (a != 0) {
            return 1;
        }
    } else if (a == 0) {
        return 1;
    }
    return 0;
}

/* 0x020CC924: the middle of the two, or b when that is next to b */
s32 func_arm9_020CC924(s32 a, s32 b)
{
    s32 h;
    s32 d;
    h = (s16)((a + b) / 2);
    d = h - b;
    if (d < 0) {
        d = -d;
    }
    if (d <= 1) {
        h = b;
    }
    return h;
}

/* 0x020CC948 */
s32 func_arm9_020CC948(s32 a, s32 b)
{
    s32 d = a - b;
    if (d < 0) {
        d = -d;
    }
    return d <= 1;
}

/* 0x020CC960 */
void func_arm9_020CC960(s32 f, u16 b, s32 c)
{
    if (c < 1 || c > 0x1f) {
        c = 0x1f;
    }
    if (f != 0) {
        sub_0204cca4(0, 0x100, b, 0, c);
        sub_0204cca4(0x100, 0x800, b, 0, c);
        sub_0204cca4(0x900, 0x100, b, 0, c);
        sub_0204cca4(0xa00, 0x800, b, 0, c);
    } else {
        sub_0204cd00(0, 0x100, b, 0, c);
        sub_0204cd00(0x100, 0x800, b, 0, c);
        sub_0204cd00(0x900, 0x100, b, 0, c);
        sub_0204cd00(0xa00, 0x800, b, 0, c);
    }
}

/* 0x020CCA80 */
void func_arm9_020CCA80(s32 f, u16 b, s32 c)
{
    if (c < 1 || c > 0x1f) {
        c = 0x1f;
    }
    if (f != 0) {
        sub_0204cd5c(0, 0x100, b, 0, c);
        sub_0204cd5c(0x100, 0x800, b, 0, c);
        sub_0204cd5c(0x900, 0x100, b, 0, c);
        sub_0204cd5c(0xa00, 0x800, b, 0, c);
    } else {
        sub_0204cdb4(0, 0x100, b, 0, c);
        sub_0204cdb4(0x100, 0x800, b, 0, c);
        sub_0204cdb4(0x900, 0x100, b, 0, c);
        sub_0204cdb4(0xa00, 0x800, b, 0, c);
    }
}

/* 0x020CCBA0 */
s32 func_arm9_020CCBA0(s32 p)
{
    if (p != 0) {
        if (sub_0204cf78(-1) == 1) {
            return 1;
        }
    } else {
        if (sub_0204cf8c(-1) == 1) {
            return 1;
        }
    }
    return 0;
}

/* 0x020CCBDC */
s32 func_arm9_020CCBDC(u32 a, s32 b)
{
    if (a == (a & sub_02080aec())) {
        if (b == 0) {
            return 1;
        }
        if (a == (a & sub_02080abc())) {
            return 1;
        }
    }
    return 0;
}

/* 0x020CCC20 */
s32 func_arm9_020CCC20(s32 f, s32 a, s32 b, s32 c, s32 d)
{
    if (c < b) {
        return -1;
    }
    if (f != 0) {
        return sub_0204d180(b + a * 16, c - b, d, 1, 10000);
    }
    return sub_0204d1b0(b + a * 16, c - b, d, 1, 10000);
}

/* 0x020CCCAC */
void func_arm9_020CCCAC(s32 a, s32 b)
{
    if (b < 0) {
        return;
    }
    if (a != 0) {
        sub_0204d430(b);
        return;
    }
    sub_0204d444(b);
}

/* 0x020CCCD4: 1 = touch screen, 2 = the direction keys, 4 = L and R */
s32 func_arm9_020CCCD4(s32 f)
{
    if ((f & 1) != 0 && sub_0208113c() != 0) {
        return 1;
    }
    if ((f & 2) != 0 && (sub_02080aac() & 0xf0) != 0) {
        return 1;
    }
    if ((f & 4) != 0 && (sub_02080aac() & 0x300) != 0) {
        return 1;
    }
    return 0;
}

/* 0x020CCD2C: the row that holds the point x, y, or -1 (its C stands in src under 0x020CCD30, behind the push of r0 to r3) */
s32 func_arm9_020CCD2C(Box8 box, s32 count, s32 x, s32 y)
{
    Box8 b;
    s32 tx;
    s32 ty;
    s32 i;

    if (x < 0 || x >= 0x100 || y < 0 || y >= 0xc0) {
        return -1;
    }
    tx = x / 8;
    ty = y / 8;
    b = *(&box);
    for (i = 0; i < count; i++) {
        if (tx >= b.x && tx < b.x + b.w && ty >= b.y && ty < b.y + b.h) {
            return i;
        }
        b.y = b.y + b.h;
    }
    return -1;
}

/* 0x020CCE24 */
s16 func_arm9_020CCE24(s32 i)
{
    if (i < 0 || i >= 10) {
        return 8;
    }
    return data_0212CE8C[i];
}

/* 0x020CCE50 */
s16 func_arm9_020CCE50(s32 a, void *mon)
{
    if (a < 0 || a >= 6) {
        return 0x11;
    }
    if (mon != 0 && (sub_02030c20(mon) & 0x10) != 0) {
        return 0x11;
    }
    return data_0212CE80[a];
}

/* 0x020CCE9C */
s32 func_arm9_020CCE9C(void *mon)
{
    if (mon == 0) {
        return -1;
    }
    if (sub_02030c20(mon) & 8) {
        return 0x10;
    }
    if (sub_02030c20(mon) & 2) {
        return 0xf;
    }
    if (sub_02030c20(mon) & 4) {
        return 0xe;
    }
    return -1;
}
