/* Overlay 14, file 022A67EC, made from src\ov14\func_<ADDR>.c: 5 functions 0x022A67EC-0x022A6AF8.
 * .data 0x022A74C8 (4), .bss 0x022A754C (4). */
#include "types.h"
#include "shared/arm9_lib.h"
#include "shared/arm9_lib_b.h"
#include "shared/arm9_game.h"
#include "shared/arm9_game_b.h"
#include "shared/arm9_args.h"
#include "shared/overlays.h"
#include "shared/globals.h"
#include "shared/globals_b.h"
#include "shared/structs.h"
#include "shared/structs_b.h"
#include "shared/ov14.h"

void func_ov14_022A6868(u8 *p);
void func_ov14_022A6888(void);

s32 g_ov14_022A74C8 = -1;
s32 g_ov14_022A754C;

/* 0x022A67EC */
void func_ov14_022A67EC(void)
{
    u8 *p = (u8 *)sub_02082320(func_ov14_022A68AC, 0x110);
    *(void **)(p + 0x10) = (void *)func_ov14_022A6888;
    *(s32 *)(p + 0x1c) = 0;
    g_ov14_022A74C8 = -1;
    func_ov14_022A6868(p);
    g_ov14_022A754C = sub_020824b8(p);
}

/* 0x022A6844 */
s32 func_ov14_022A6844(void)
{
    if (g_ov14_022A754C == 0) {
        return g_ov14_022A74C8;
    }
    return -1;
}

/* 0x022A6868 */
void func_ov14_022A6868(u8 *p)
{
    *(s32 *)(p + 0x1c) = 0;
    sub_0204edbc(2, -1, 0xf);
}

/* 0x022A6888 */
void func_ov14_022A6888(void)
{
    sub_0208245c();
    sub_0204f208(2);
    g_ov14_022A754C = 0;
}

/* 0x022A68AC */
void func_ov14_022A68AC(void)
{
    u8 *p = (u8 *)sub_0208245c();
    s32 r;

    switch (*(s32 *)(p + 0x1c)) {
    case 0:
        sub_020d2ee8(8, 0, 0);
        func_ov06_0228A2D4(1, 0, 0);
        *(s32 *)(p + 0x20) = 0;
        func_ov06_0228A3CC(4, &g_021357C8.farms[*(s32 *)(p + 0x20)], g_021357C8.digimon, g_021357C8.items);
        func_ov14_022A6B1C(7, 7);
        func_ov14_022A6C08(1);
        sub_020cc960(1, 0, 4);
        sub_020cc960(0, 0, 4);
        *(s32 *)(p + 0x1c) = 10;
        break;
    case 10:
        if (sub_020ccba0(0) == 1) {
            return;
        }
        if (sub_020ccba0(1) == 1) {
            return;
        }
        func_ov14_022A6C08(2);
        *(s32 *)(p + 0x1c) = 20;
        break;
    case 20:
        r = func_ov14_022A6C70();
        if (r >= 0 && sub_020cccd4(5) == 0) {
            if (r != *(s32 *)(p + 0x20)) {
                func_ov06_0228A3CC(4, &g_021357C8.farms[r], g_021357C8.digimon, g_021357C8.items);
            }
            *(s32 *)(p + 0x20) = r;
        }
        r = func_ov14_022A6BF0();
        if (r != 0) {
            if (r == 1) {
                g_ov14_022A74C8 = 1;
            } else if (r == 2) {
                g_ov14_022A74C8 = 0;
            } else {
                g_ov14_022A74C8 = 1;
            }
            func_ov14_022A6C08(1);
            sub_020cca80(1, 0, 4);
            sub_020cca80(0, 0, 4);
            *(s32 *)(p + 0x1c) = 30;
        }
        break;
    case 30:
        if (sub_020ccba0(0) == 1) {
            return;
        }
        if (sub_020ccba0(1) == 1) {
            return;
        }
        func_ov14_022A6BB4();
        func_ov06_0228A3A0(1, 0);
        sub_020d2f58();
        *(s32 *)(p + 0x1c) = 40;
        break;
    case 40:
        if (sub_020d2f78() != 0) {
            if (func_ov06_0228A384() == 0) {
                return;
            }
            if (func_ov14_022A6BD4() != 0) {
                sub_020823d8(sub_0208245c());
            }
        }
        break;
    }
}
