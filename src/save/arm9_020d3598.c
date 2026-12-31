/* arm9 0x020D3598-0x020D3A04, 5 functions: the save dialogue, one task (GUESS).
 * Built from src\arm9\func_<ADDR>.c; functions are in ROM order. */
#include "types.h"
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
#include "shared/structs.h"
#include "shared/structs_b.h"
#include "shared/structs_c.h"
#include "shared/structs_e.h"
#include "shared/structs_h.h"

/* work area of the task 020D3680 */
typedef struct {
    u8 unk0[0x10];
    void (*destroy)(void); /* 0x10 */
    u8 unk14[8];
    u32 flags; /* 0x1c */
    s32 x;     /* 0x20 */
    s32 y;     /* 0x24 */
    s32 wait;  /* 0x28: frames, 0 = wait for the player */
    s32 state; /* 0x2c */
    s32 result; /* 0x30: -1, 0, 1, 2 */
    s32 count; /* 0x34 */
    u16 color; /* 0x38 */
} Work020D3598;

void func_arm9_020D3598(s32 a, s32 b, s32 c, s32 d);
s32 func_arm9_020D3618(void);
void func_arm9_020D3634(Work020D3598 *p);
void func_arm9_020D3660(void);
void func_arm9_020D3680(void);

/* .bss: [0] id of the task, [1] its result */
s32 g_arm9_021F814C[2];

/* 0x020D3598 */
void func_arm9_020D3598(s32 a, s32 b, s32 c, s32 d)
{
    Work020D3598 *o = sub_02082320(func_arm9_020D3680, 0x110);
    o->destroy = func_arm9_020D3660;
    o->flags = a;
    o->x = b;
    o->y = c;
    o->wait = d;
    o->result = -1;
    g_arm9_021F814C[1] = -1;
    o->state = 0;
    o->count = o->wait;
    func_arm9_020D3634(o);
    g_arm9_021F814C[0] = sub_020824b8(o);
}

/* 0x020D3618 */
s32 func_arm9_020D3618(void)
{
    if (g_arm9_021F814C[0] == 0) {
        return g_arm9_021F814C[1];
    }
    return -1;
}

/* 0x020D3634 */
void func_arm9_020D3634(Work020D3598 *p)
{
    u16 v;
    if (p->flags & 1) { v = 0; } else { v = 4; }
    p->color = v;
    if (p->flags & 2) { p->state = 0; } else { p->state = 10; }
}

/* 0x020D3660 */
void func_arm9_020D3660(void)
{
    Work020D3598 *p;
    s32 v;
    p = sub_0208245c();
    v = p->result;
    g_arm9_021F814C[0] = 0;
    g_arm9_021F814C[1] = v;
}

/* 0x020D3680 */
void func_arm9_020D3680(void)
{
    Work020D3598 *o;
    s32 r;
    u16 *h;
    u32 fl;
    u16 c;

    o = sub_0208245c();
    switch (o->state) {
    case 0:
        fl = o->flags;
        if (fl & 4) {
            o->state = 10;
            return;
        }
        c = 5;
        if (fl & 8) {
            c = 6;
        }
        if ((fl & 0x20) == 0) {
            r = 1;
        } else {
            r = 0;
        }
        h = sub_0203df14(c);
        sub_0202c1ec(h, r, o->y, o->x, o->color | 0x4000);
        o->state = 1;
        return;
    case 1:
        r = sub_0202cbc4();
        if (sub_0202cbf8() == 0) {
            if (sub_02080abc() & 2) {
                r = 1;
            }
        }
        if (r == -1) {
            return;
        }
        sub_0202cb34();
        if (r == 0) {
            o->state = 10;
            return;
        }
        o->result = 0;
        o->state = 0x14;
        return;
    case 10:
        if (o->flags & 4) {
            o->state = 0xb;
            return;
        }
        h = sub_0203df14(7);
        sub_0202c1ec(h, 1, o->y, o->x, o->color | 0x4002);
        o->state = 0xb;
        return;
    case 0xb:
        if (sub_0202cbf8() == 1) {
            return;
        }
        sub_0205a928();
        sub_0205a74c();
        o->state = 0xc;
        return;
    case 0xc:
        if (sub_0205a928() != 1) {
            o->state = 1000;
            return;
        }
        if (sub_0205a7a4() == 0) {
            return;
        }
        sub_0202cb34();
        if (o->flags & 4) {
            o->state = 0xf;
            return;
        }
        o->state = 0xd;
        return;
    case 0xd:
        D_02134BF0.unk0 = g_021357C8.unk24C;
        D_02134BF0.unk4 = g_021357C8.map.unk0;
        D_02134BF0.unk6 = g_021357C8.unk3A28;
        h = sub_0203df14(8);
        sub_0202c1ec(h, 1, o->y, o->x, o->color | 0x4002);
        sub_0204bfa4(0x8a);
        o->state = 0xe;
        return;
    case 0xe:
        if (sub_0202cbf8() == 1) {
            return;
        }
        if ((o->flags & 0x10) == 0) {
            r = sub_0202cbc4();
        }
        if (o->wait > 0) {
            if (o->count <= 0) {
                r = 0;
            } else {
                o->count = o->count - 1;
            }
        }
        /* original bug: with flag 0x10 set and no wait time up, r was never set */
        if (r == -1) {
            return;
        }
        sub_0202cb34();
        o->state = 0xf;
        return;
    case 0xf:
        o->result = 1;
        o->state = 0x14;
        return;
    case 0x14:
        sub_020823e8(g_arm9_021F814C[0]);
        return;
    case 1000:
        o->result = 2;
        h = sub_0203df14(9);
        sub_0202c1ec(h, 1, o->y, o->x, o->color | 0x4002);
        o->state = 1001;
        return;
    case 1001:
        g_arm9_021F814C[1] = o->result;
        break;
    }
}
