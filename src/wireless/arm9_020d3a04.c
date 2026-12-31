/* arm9 0x020D3A04-0x020D3BD0, 10 functions: showing a message in the box style chosen before, and a number written
 * with letters. Built from src\arm9\func_<ADDR>.c; functions are in ROM order. */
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

/* how the next message is shown */
typedef struct {
    u8 list; /* 0: text of 0203DF14, 1: of 0203DEB4, else the fixed one */
    s8 c;
    s8 d;
    u8 flags; /* bit 0 */
} MsgStyle020D3A04;

void func_arm9_020D3A04(u16 id, s32 a, u16 fl);
void func_arm9_020D3A8C(u8 a, u8 b, u8 c);
void func_arm9_020D3AA4(u8 v);
void func_arm9_020D3AB4(u16 a, s32 b);
void func_arm9_020D3AC4(u16 a, s32 b);
void func_arm9_020D3AD4(u16 a, s32 b);
s32 func_arm9_020D3AE4(s32 a);
s32 func_arm9_020D3B28(void);
void func_arm9_020D3B34(void);
unsigned long long func_arm9_020D3B40(u16 *p);

/* .data */
u16 g_arm9_0212EB50[4] = {0x0024, 0x0031, 0x0031, 0xffff};

/* .bss */
MsgStyle020D3A04 g_arm9_021F8154;

/* 0x020D3A04 */
void func_arm9_020D3A04(u16 id, s32 a, u16 fl)
{
    u16 *p;

    if ((g_arm9_021F8154.flags & 1) == 0) {
        fl = fl | 4;
    }
    if (a == -1) {
        fl = fl | 2;
    }
    if (g_arm9_021F8154.list == 0) {
        p = sub_0203df14(id);
    } else if (g_arm9_021F8154.list == 1) {
        p = sub_0203deb4(id);
    } else {
        p = g_arm9_0212EB50;
    }
    sub_0202c1ec(p, a, g_arm9_021F8154.c, g_arm9_021F8154.d, fl);
}

/* 0x020D3A8C */
void func_arm9_020D3A8C(u8 a, u8 b, u8 c)
{
    g_arm9_021F8154.flags = a;
    g_arm9_021F8154.d = b;
    g_arm9_021F8154.c = c;
}

/* 0x020D3AA4 */
void func_arm9_020D3AA4(u8 v)
{
    g_arm9_021F8154.list = v;
}

/* 0x020D3AB4 */
void func_arm9_020D3AB4(u16 a, s32 b)
{
    func_arm9_020D3A04(a, b, 0);
}

/* 0x020D3AC4 */
void func_arm9_020D3AC4(u16 a, s32 b)
{
    func_arm9_020D3A04(a, b, 0x4000);
}

/* 0x020D3AD4 */
void func_arm9_020D3AD4(u16 a, s32 b)
{
    func_arm9_020D3A04(a, b, 0x800);
}

/* 0x020D3AE4 */
s32 func_arm9_020D3AE4(s32 a)
{
    s32 r = sub_0202cbc4();
    if (a == 1 && (sub_02080abc() & 2) != 0) {
        sub_0204bfa4(3);
        r = 1;
    }
    if (r == -1) {
        r = -1;
    }
    return r;
}

/* 0x020D3B28 */
s32 func_arm9_020D3B28(void)
{
    return sub_0202cbf8();
}

/* 0x020D3B34 */
void func_arm9_020D3B34(void)
{
    sub_0202cb34();
}

/* 0x020D3B40 */
unsigned long long func_arm9_020D3B40(u16 *p)
{
    unsigned long long sum = 0;
    unsigned long long m = 100000000000ULL;
    s32 i;
    for (i = 0; i < 12; i++) {
        u16 v = p[i];
        if (v == 0xffff || v < 1 || v > 10) {
            break;
        }
        sum += m * (unsigned long long)(v - 1);
        m = m / 10;
    }
    return sum;
}
