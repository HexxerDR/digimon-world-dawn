/* arm9_020d90a0, 11 functions 0x020D90A0-0x020D9A2C: exchange of friend data between two consoles (the description is
 * a GUESS). Merged from src\arm9\func_<ADDR>.c. */
#include "types.h"
#include "nitro_hwreg.h"
#include "shared/arm9_lib.h"
#include "shared/arm9_lib_h.h"
#include "shared/arm9_game.h"
#include "shared/arm9_game_b.h"
#include "shared/arm9_game_c.h"
#include "shared/arm9_game_d.h"
#include "shared/arm9_game_e.h"
#include "shared/arm9_game_f.h"
#include "shared/arm9_game_g.h"
#include "shared/arm9_game_h.h"
#include "shared/arm9_game_i.h"
#include "shared/overlays.h"
#include "shared/overlays_h.h"
#include "shared/globals.h"
#include "shared/globals_h.h"
#include "shared/structs_h.h"
#include "shared/arm9_args.h"

/* What one side sends to the other: 0x1c bytes */
typedef struct FriendCard {
    FriendName name;
    FriendData data; /* 0x10 */
} FriendCard;

/* Object of the task 020D92F8 */
typedef struct ExchangeTask {
    u8 task[0x10];
    void (*unk10)(void); /* 020D92C0 */
    u8 unk14[8];
    s32 state; /* 0x1c */
    FriendCard mine; /* 0x20 */
    s32 received; /* 0x3c */
    FriendCard theirs; /* 0x40 */
} ExchangeTask;

/* Object of the task 020D9870 */
typedef struct WaitTask {
    u8 task[0x1c];
    s32 state; /* 0x1c */
} WaitTask;

ExchangeTask *func_arm9_020D90A0(void);
void func_arm9_020D90C4(void);
void func_arm9_020D915C(ExchangeTask *p);
void func_arm9_020D92C0(void);
void func_arm9_020D92F8(void);
void func_arm9_020D9870(void);
u32 func_arm9_020D99EC(void);

/* ids of the two tasks */
u32 g_arm9_021F8190[2];

/* 0x020D90A0 */
ExchangeTask *func_arm9_020D90A0(void)
{
    u32 v = g_arm9_021F8190[0];
    if (v != 0) {
        return sub_02082478(v);
    }
    return 0;
}

/* 0x020D90C4 */
void func_arm9_020D90C4(void)
{
    ExchangeTask *p = func_arm9_020D90A0();
    FriendCard *q;

    if (p == NULL) {
        return;
    }
    q = sub_020dc3ac();
    if (q == NULL) {
        return;
    }
    sub_020075bc(q, &p->theirs, 0x1c);
    p->received = 1;
}

/* 0x020D90F8 */
void func_arm9_020D90F8(void)
{
    ExchangeTask *o = sub_02082320(func_arm9_020D92F8, 0x110);
    o->unk10 = func_arm9_020D92C0;
    o->state = 0;
    func_arm9_020D915C(o);
    g_arm9_021F8190[0] = sub_020824b8(o);
}

/* 0x020D9140 */
s32 func_arm9_020D9140(void)
{
    return g_arm9_021F8190[0] == 0;
}

/* 0x020D915C */
void func_arm9_020D915C(ExchangeTask *p)
{
    s32 i;
    u16 k;
    s32 z;
    s32 y;
    s32 ok;
    s16 v;
    volatile u16 *reg;

    sub_0202de40();
    sub_0202de5c();
    sub_0202eb88(0xb);
    reg = (volatile u16 *)REG_POWCNT_ADDR;
    *reg = *reg | 0x8000;
    z = 0;
    y = 0;
    for (i = 0; i < 4; i++) {
        sub_0204b62c(i, z, z);
        sub_0204b64c(i, y, y);
    }
    sub_0204e82c(0, 1);
    sub_0204e848(0, 1);
    sub_020d3a8c(1, 0, 2);
    sub_020d3aa4(0);
    sub_0204ef08(2, -1, 0xf);
    k = 0;
    sub_02007528(&p->mine, 0, 0x1c);
    v = g_021357C8.name[0];
    while (v != -1) {
        k = k + 1;
        v = g_021357C8.name[k];
    }
    sub_020df874((u16 *)g_021357C8.name, p->mine.name.text, k);
    p->mine.name.length = k;
    ok = sub_020cc8c4() != 0;
    p->mine.name.kind = ok + 0x10;
    sub_020dca24(g_021357C8.unk20, &p->mine.data);
    sub_020d9a9c(func_arm9_020D90C4);
    p->received = 0;
    sub_020d8ddc(8, 0, 0);
    p->state = 0;
}

/* 0x020D92C0 */
void func_arm9_020D92C0(void)
{
    sub_0208245c();
    sub_020d9a9c(0);
    sub_020d8ecc();
    sub_0204f25c(2);
    sub_0202de40();
    sub_0202de5c();
    g_arm9_021F8190[0] = 0;
}

/* 0x020D92F8 */
void func_arm9_020D92F8(void)
{
    ExchangeTask *p;
    s32 st;
    s32 r;
    u16 *q;
    u16 *w;

    p = sub_0208245c();
    st = p->state;
    switch (st) {
    case 0:
        sub_020d2ee8(0, 0, 0);
        sub_020cc960(1, 0, 4);
        sub_020cc960(0, 0, 4);
        p->state = 0x64;
        return;
    case 0x64:
        if (sub_020ccba0(0) == 1) return;
        if (sub_020ccba0(1) == 1) return;
        if (func_arm9_020D99EC() != 0) {
            sub_020d9a2c();
            p->state = 0x1f4;
            return;
        }
        if (sub_020d9a74() == 0) return;
        sub_020d9a84(&p->mine, 0x1c, 1);
        p->state = 0x65;
        return;
    case 0x65:
        if (sub_020d9a90() != 0) {
            p->state = 0x66;
        }
        return;
    case 0x66:
        if (func_arm9_020D99EC() != 0) {
            sub_020d9a2c();
            p->state = 0x1f4;
            return;
        }
        if (p->received != 0) {
            p->state = 0xc8;
        }
        return;
    case 0xc8:
        q = sub_0204a05c(0x14);
        w = sub_020df8c8(p->theirs.name.text, q, p->theirs.name.length);
        *w = 0xffff;
        sub_0203db84(0, q);
        sub_020d3ab4(0x33, 0);
        p->state = 0xc9;
        return;
    case 0xc9:
        if (func_arm9_020D99EC() & 1) {
            sub_020d3b34();
            sub_020d9a2c();
            p->state = 0x1f4;
            return;
        }
        r = sub_020d3ae4(1);
        if (r == -1) return;
        sub_020d3b34();
        if (r == 0) {
            p->state = 0x12c;
            return;
        }
        p->state = 0xca;
        return;
    case 0xca:
        sub_020d3ab4(0x34, -1);
        p->state = 0xcb;
        return;
    case 0xcb:
        if (func_arm9_020D99EC() & 1) {
            sub_020d3b34();
            sub_020d9a2c();
            p->state = 0x1f4;
            return;
        }
        if (sub_020d3ae4(0) == -1) return;
        sub_020d3b34();
        p->state = 0x1f4;
        return;
    case 0x12c:
        r = sub_020dcbb0(g_021357C8.unk20, p->theirs.data, &p->theirs.name);
        if (r < 0) {
            if (r != -1) {
                p->state = 0x12e;
                return;
            }
            q = sub_0204a05c(0x14);
            w = sub_020df8c8(p->theirs.name.text, q, p->theirs.name.length);
            *w = 0xffff;
            sub_0203db84(0, q);
            p->state = 0x12d;
            return;
        }
        sub_020d3ab4(0x35, -1);
        p->state = 0x12f;
        return;
    case 0x12d:
        sub_020d3ab4(0x36, -1);
        p->state = 0x12f;
        return;
    case 0x12e:
        sub_020d3ab4(0x37, -1);
        p->state = 0x12f;
        return;
    case 0x12f:
        if (func_arm9_020D99EC() & 1) {
            sub_020d3b34();
            sub_020d9a2c();
            p->state = 0x1f4;
            return;
        }
        if (sub_020d3ae4(1) == -1) return;
        sub_020d3b34();
        p->state = 0x1f4;
        return;
    case 0x1f4:
        sub_020cca80(1, 0, 4);
        sub_020cca80(0, 0, 4);
        p->state = 0x1f5;
        return;
    case 0x1f5:
        if (sub_020ccba0(0) == 1) return;
        if (sub_020ccba0(1) == 1) return;
        sub_020d2f58();
        p->state = 0x1f6;
        return;
    case 0x1f6:
        if (sub_020d2f78() == 0) return;
        sub_020823e8(g_arm9_021F8190[0]);
        return;
    default:
        return;
    }
}

/* 0x020D9758 */
void func_arm9_020D9758(void)
{
    u32 go;
    WaitTask *e;
    s32 i;
    volatile u16 *reg = (volatile u16 *)REG_POWCNT_ADDR;

    go = 1;
    if (sub_020dca74(g_021357C8.unk20) < 0x10) {
        go = 0;
    }
    if ((sub_02080aac() & 0x2000) != 0) {
        go = 1;
    }
    if (go == 0) {
        return;
    }
    e = sub_02082320(func_arm9_020D9870, 0x110);
    g_arm9_021F8190[1] = sub_020824b8(e);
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
    e->state = 0;
}

/* 0x020D9854 */
s32 func_arm9_020D9854(void)
{
    return g_arm9_021F8190[1] == 0;
}

/* 0x020D9870 */
void func_arm9_020D9870(void)
{
    WaitTask *o;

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
        sub_020d3ac4(15, -1);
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
        sub_020823e8(g_arm9_021F8190[1]);
        g_arm9_021F8190[1] = 0;
        return;
    }
}

/* 0x020D99EC */
u32 func_arm9_020D99EC(void)
{
    u32 r = 0;
    if (sub_020dc0d4(4) == 1) {
        r |= 1;
    }
    if (sub_020dc0d4(0xc) == 1) {
        r |= 2;
    }
    if (sub_020dc0d4(0xb) == 1) {
        r |= 1;
    }
    return r;
}
