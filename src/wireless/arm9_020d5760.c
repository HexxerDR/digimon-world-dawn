/* arm9 0x020D5760-0x020D5AA4, 5 functions: showing the own friend code, one task.
 * Built from src\arm9\func_<ADDR>.c; functions are in ROM order. */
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
#include "shared/structs.h"
#include "shared/structs_b.h"
#include "shared/structs_c.h"
#include "shared/structs_e.h"
#include "shared/structs_h.h"

/* work area of the task 020D58A0 */
typedef struct {
    u8 unk0[0x10];
    void (*destroy)(void); /* 0x10 */
    u8 unk14[8];
    s32 state; /* 0x1c */
    unsigned long long code; /* 0x20: 0 = none yet */
} Work020D5760;

void func_arm9_020D5760(void);
s32 func_arm9_020D57AC(void);
void func_arm9_020D57C8(Work020D5760 *o);
void func_arm9_020D5874(void);
void func_arm9_020D58A0(void);

/* .bss: id of the task */
u32 g_arm9_021F8164;

/* 0x020D5760 */
void func_arm9_020D5760(void)
{
    Work020D5760 *p = sub_02082320(func_arm9_020D58A0, 0x110);
    p->destroy = func_arm9_020D5874;
    p->code = 0;
    func_arm9_020D57C8(p);
    g_arm9_021F8164 = sub_020824b8(p);
}

/* 0x020D57AC */
s32 func_arm9_020D57AC(void)
{
    return g_arm9_021F8164 == 0;
}

/* 0x020D57C8 */
void func_arm9_020D57C8(Work020D5760 *o)
{
    s32 i;
    s16 a;
    s16 b;

    sub_0202de40();
    sub_0202de5c();
    sub_0202eb88(11);
    reg_GX_POWCNT = reg_GX_POWCNT & ~0x8000;
    i = 0;
    a = 0;
    b = 0;
    for (; i < 4; i++) {
        sub_0204b62c(i, a, a);
        sub_0204b64c(i, b, b);
    }
    sub_0204e82c(0, 1);
    sub_0204e848(0, 1);
    sub_0204edbc(2, -1, 0xf);
    o->code = sub_020dc9f8(g_021357C8.unk20);
    o->state = 0;
}

/* 0x020D5874 */
void func_arm9_020D5874(void)
{
    sub_0208245c();
    sub_0204f208(2);
    sub_0202de40();
    sub_0202de5c();
    g_arm9_021F8164 = 0;
}

/* 0x020D58A0 */
void func_arm9_020D58A0(void)
{
    Work020D5760 *o = sub_0208245c();
    u16 *buf;
    u16 *q;

    switch (o->state) {
    case 0:
        sub_020d2ee8(0, 0, 0);
        sub_020cc960(1, 0, 4);
        sub_020cc960(0, 0, 4);
        sub_0204becc(0x1c);
        o->state = 10;
        break;
    case 10:
        if (sub_020ccba0(0) == 1) return;
        if (sub_020ccba0(1) == 1) return;
        if (o->code == 0) {
            sub_0202c1ec(sub_0203df14(0), 0, 2, 0, 0x806);
        } else {
            buf = sub_0204a05c(0x1a);
            q = sub_0203d88c(o->code, 0xc, buf, 1);
            *q = 0xffff;
            sub_0203db84(0, buf);
            sub_0202c1ec(sub_0203df14(1), 0, 2, 0, 6);
        }
        o->state = 20;
        break;
    case 20:
        if (sub_0202cbc4() == -1) return;
        sub_0202cb34();
        sub_020cca80(1, 0, 4);
        sub_020cca80(0, 0, 4);
        o->state = 30;
        break;
    case 30:
        if (sub_020ccba0(0) == 1) return;
        if (sub_020ccba0(1) == 1) return;
        sub_0204bf00();
        sub_020d2f58();
        o->state = 40;
        break;
    case 40:
        if (sub_020d2f78() == 0) return;
        if (sub_0204bf88() != -1) return;
        sub_020823e8(g_arm9_021F8164);
        break;
    }
}
