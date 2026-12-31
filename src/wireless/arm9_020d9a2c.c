/* arm9_020d9a2c, 19 functions 0x020D9A2C-0x020D9D24: what the wireless scenes call of the session layer, and the profile,
 * pair and party that two consoles exchange (the description is a GUESS). Merged from src\arm9\func_<ADDR>.c. */
#include "types.h"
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
#include "shared/heap.h"

void func_arm9_020D9BE0(void);
void func_arm9_020D9CD0(void);

WirelessPair *g_arm9_021F819C;
WirelessParty *g_arm9_021F8198;
WirelessProfile g_arm9_021F81A0;

/* 0x020D9A2C */
void func_arm9_020D9A2C(void)
{
    sub_0202ea00(0xc47);
}

/* 0x020D9A40 */
void func_arm9_020D9A40(void)
{
    sub_0202ea98(0xc47);
}

/* 0x020D9A54 */
s32 func_arm9_020D9A54(void)
{
    return sub_0202eafc(0xc47) != 0;
}

/* 0x020D9A74 */
s32 func_arm9_020D9A74(void)
{
    return sub_020dc0d4(6);
}

/* 0x020D9A84 */
s32 func_arm9_020D9A84(const void *a, s32 b, s32 c)
{
    return sub_020dc334(a, b, c);
}

/* 0x020D9A90 */
u32 func_arm9_020D9A90(void)
{
    return sub_020dc378();
}

/* 0x020D9A9C */
void func_arm9_020D9A9C(void *fn)
{
    sub_020dc300(fn);
}

/* 0x020D9AA8 */
void *func_arm9_020D9AA8(void)
{
    return sub_020dc3ac();
}

/* 0x020D9AB4 */
s32 func_arm9_020D9AB4(void)
{
    return sub_020dc0d4(1);
}

/* 0x020D9AC4 */
void func_arm9_020D9AC4(void)
{
    g_021357C8.unk20[0x200] = 1; /* FriendRoster.changed */
}

/* 0x020D9AD8 */
void func_arm9_020D9AD8(void *p)
{
    if (p == 0) {
        sub_02007528(&g_arm9_021F81A0, 0, 0x30);
        g_arm9_021F81A0.unk0 = 0;
        return;
    }
    sub_020075bc(p, &g_arm9_021F81A0, 0x30);
    g_arm9_021F81A0.unk0 = 1;
}

/* 0x020D9B24 */
void *func_arm9_020D9B24(void)
{
    return &g_arm9_021F81A0;
}

/* 0x020D9B30 */
s32 func_arm9_020D9B30(void)
{
    s32 r = sub_020dc004();
    return r == 1;
}

/* 0x020D9B48 */
void func_arm9_020D9B48(void)
{
    if (g_arm9_021F819C != 0) {
        func_arm9_020D9BE0();
    }
    g_arm9_021F819C = HeapAlloc(0x2cc, 4);
    sub_02007528(g_arm9_021F819C, 0, 0x2cc);
    g_arm9_021F819C->unk0 = 0;
}

/* 0x020D9BE0 */
void func_arm9_020D9BE0(void)
{
    void *p = g_arm9_021F819C;
    if (p != 0) {
        HeapFree(p);
        g_arm9_021F819C = 0;
    }
}

/* 0x020D9C24 */
void *func_arm9_020D9C24(void)
{
    return g_arm9_021F819C;
}

/* 0x020D9C34 */
void func_arm9_020D9C34(void)
{
    if (g_arm9_021F8198 != 0) {
        func_arm9_020D9CD0();
    }
    g_arm9_021F8198 = HeapAlloc(0x3d6c, 4);
    sub_02007528(g_arm9_021F8198, 0, 0x3d6c);
    g_arm9_021F8198->unk0 = 0;
}

/* 0x020D9CD0 */
void func_arm9_020D9CD0(void)
{
    void *p = g_arm9_021F8198;
    if (p != 0) {
        HeapFree(p);
        g_arm9_021F8198 = 0;
    }
}

/* 0x020D9D14 */
void *func_arm9_020D9D14(void)
{
    return g_arm9_021F8198;
}
