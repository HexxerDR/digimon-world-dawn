/* arm9 0x020D2EE8-0x020D3598, 6 functions: the header pictures of the two screens, one task.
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

/* work area of the task 020D33FC */
typedef struct {
    u8 unk0[0x10];
    void (*destroy)(void); /* 0x10 */
    u8 unk14[8];
    s32 kind; /* 0x1c: 0 to 8 */
    u16 x0; /* 0x20 */
    u16 x1; /* 0x22 */
    s32 unk24;
    u8 gfx0[0x18]; /* 0x28 */
    u8 gfx1[0x18]; /* 0x40 */
    s32 spr0; /* 0x58 */
    s32 spr1;
    s32 spr2;
    s32 spr3;
} Work020D2EE8;

void func_arm9_020D2EE8(s32 a, s16 b, s16 c);
void func_arm9_020D2F58(void);
s32 func_arm9_020D2F78(void);
void func_arm9_020D2F94(Work020D2EE8 *s);
void func_arm9_020D33FC(void);
void func_arm9_020D3594(void);

/* .bss: id of the task */
u32 g_arm9_021F8148;

/* 0x020D2EE8 */
void func_arm9_020D2EE8(s32 a, s16 b, s16 c)
{
    Work020D2EE8 *o = sub_02082320(func_arm9_020D3594, 0x110);
    o->destroy = func_arm9_020D33FC;
    if (a >= 9) a = 9;
    else if (a <= 0) a = 0;
    o->kind = a;
    o->x0 = b;
    o->x1 = c;
    func_arm9_020D2F94(o);
    g_arm9_021F8148 = sub_020824b8(o);
}

/* 0x020D2F58 */
void func_arm9_020D2F58(void)
{
    if (g_arm9_021F8148 != 0) {
        sub_020823e8(g_arm9_021F8148);
    }
}

/* 0x020D2F78 */
s32 func_arm9_020D2F78(void)
{
    return g_arm9_021F8148 == 0;
}

/* 0x020D2F94 */
void func_arm9_020D2F94(Work020D2EE8 *s)
{
    s->unk24 = 0;

    switch ((u32)s->kind) {
    case 0:
        sub_0207f158(s->gfx0, 0xbc, 3, s->x0);
        s->spr0 = sub_0204d180((s16)((s->x0 << 4) + 1), 0xc, 6, 1, 0x2710);
        s->spr1 = sub_0204d180((s16)(((s->x0 + 1) << 4) + 1), 8, 6, 1, 0x2710);
        sub_0207f194(s->gfx1, 0xbc, 3, s->x1);
        s->spr2 = sub_0204d1b0((s16)((s->x1 << 4) + 1), 0xc, 6, 1, 0x2710);
        s->spr3 = sub_0204d1b0((s16)(((s->x1 + 1) << 4) + 1), 8, 6, 1, 0x2710);
        return;
    case 1:
        sub_0207f158(s->gfx0, 0x59, 3, s->x0);
        s->spr0 = sub_0204d180((s16)((s->x0 << 4) + 2), 0xe, 6, 1, 0x2710);
        sub_0207f194(s->gfx1, 0x59, 3, s->x1);
        s->spr2 = sub_0204d1b0((s16)((s->x1 << 4) + 2), 0xe, 6, 1, 0x2710);
        return;
    case 2:
        sub_0207f158(s->gfx0, 0xc5, 3, s->x0);
        s->spr0 = sub_020ccc20(1, s->x0, 1, 0xc, 6);
        sub_0207f194(s->gfx1, 0xc7, 3, s->x1);
        s->spr2 = sub_020ccc20(0, s->x1, 6, 9, 8);
        s->spr3 = sub_020ccc20(0, s->x1 + 1, 0xb, 0xf, 8);
        return;
    case 3:
        sub_0207f158(s->gfx0, 0xc5, 3, s->x0);
        s->spr0 = sub_020ccc20(1, s->x0, 1, 0xc, 6);
        sub_0207f194(s->gfx1, 0xc9, 3, s->x1);
        s->spr2 = sub_020ccc20(0, s->x1, 6, 9, 8);
        s->spr3 = sub_020ccc20(0, s->x1 + 1, 0xb, 0xf, 8);
        return;
    case 4:
        sub_0207f158(s->gfx0, 0x80, 3, s->x0);
        s->spr0 = sub_020ccc20(1, s->x0, 2, 0xf, 6);
        sub_0207f194(s->gfx1, 0x80, 3, s->x1);
        s->spr2 = sub_020ccc20(0, s->x1, 2, 0xf, 6);
        return;
    case 5:
        sub_0207f158(s->gfx0, 0x95, 3, s->x0);
        return;
    case 6:
        sub_0207f194(s->gfx1, 0x105, 3, s->x1);
        s->spr2 = sub_020ccc20(0, s->x1, 2, 0xf, 6);
        sub_0207f1d0(s->gfx0, 0x10b, 0, s->x0, 0, 0, 0, 0, 0x40, 0x20, 0x40, 0x20);
        return;
    case 7:
        sub_0207f158(s->gfx0, 0x108, 1, s->x0);
        sub_0207f194(s->gfx1, 0x106, 0, s->x1);
        return;
    case 8:
        sub_0207f158(s->gfx0, 0x95, 3, s->x0);
        sub_0207f194(s->gfx1, 0x95, 3, s->x1);
        return;
    default:
        return;
    }
}

/* 0x020D33FC */
void func_arm9_020D33FC(void)
{
    Work020D2EE8 *o = sub_0208245c();

    switch (o->kind) {
    case 0:
        sub_0204d430(o->spr0);
        sub_0204d430(o->spr1);
        sub_0207f990(o->gfx0);
        sub_0204d444(o->spr2);
        sub_0204d444(o->spr3);
        sub_0207f990(o->gfx1);
        break;
    case 1:
        sub_0204d430(o->spr0);
        sub_0207f990(o->gfx0);
        sub_0204d444(o->spr2);
        sub_0207f990(o->gfx1);
        break;
    case 2:
        sub_020cccac(1, o->spr0);
        sub_0207f990(o->gfx0);
        sub_020cccac(0, o->spr2);
        sub_020cccac(0, o->spr3);
        sub_0207f990(o->gfx1);
        break;
    case 3:
        sub_020cccac(1, o->spr0);
        sub_0207f990(o->gfx0);
        sub_020cccac(0, o->spr2);
        sub_020cccac(0, o->spr3);
        sub_0207f990(o->gfx1);
        break;
    case 4:
        sub_020cccac(1, o->spr0);
        sub_0207f990(o->gfx0);
        sub_020cccac(0, o->spr2);
        sub_0207f990(o->gfx1);
        break;
    case 5:
        sub_0207f990(o->gfx0);
        break;
    case 6:
        sub_020cccac(0, o->spr2);
        sub_0207f990(o->gfx1);
        sub_0207f990(o->gfx0);
        break;
    case 7:
        sub_0207f990(o->gfx0);
        sub_0207f990(o->gfx1);
        break;
    case 8:
        sub_0207f990(o->gfx0);
        sub_0207f990(o->gfx1);
        break;
    }
    g_arm9_021F8148 = 0;
}

/* 0x020D3594 */
void func_arm9_020D3594(void)
{
}
