/* Overlay 14, file 022A527C, made from src\ov14\func_<ADDR>.c: 5 functions 0x022A527C-0x022A5570.
 * .data 0x022A73C4 (4), .bss 0x022A7544 (4). */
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

void func_ov14_022A52F8(u8 *p);
void func_ov14_022A533C(void);

s32 g_ov14_022A73C4 = -1;
s32 g_ov14_022A7544;
/* 0x022A527C */
void func_ov14_022A527C(void)
{
    u8 *p = (u8 *)sub_02082320(func_ov14_022A5370, 0x110);
    *(void **)(p + 0x10) = (void *)func_ov14_022A533C;
    *(s32 *)(p + 0x1c) = 0;
    g_ov14_022A73C4 = -1;
    func_ov14_022A52F8(p);
    g_ov14_022A7544 = sub_020824b8(p);
}

/* 0x022A52D4 */
s32 func_ov14_022A52D4(void)
{
    if (g_ov14_022A7544 == 0) {
        return g_ov14_022A73C4;
    }
    return -1;
}

/* 0x022A52F8 */
void func_ov14_022A52F8(u8 *p)
{
    sub_0204edbc(2, -1, 0xf);
    sub_0204ef08(2, -1, 0xf);
    sub_0204ef08(1, -1, 0xe);
    *(s32 *)(p + 0x1c) = 0;
}

/* 0x022A533C */
void func_ov14_022A533C(void)
{
    sub_0208245c();
    sub_0204f25c(1);
    sub_0204f25c(2);
    sub_0204f208(2);
    g_ov14_022A7544 = 0;
}

/* 0x022A5370 */
void func_ov14_022A5370(void)
{
    u8 *p = (u8 *)sub_0208245c();
    s32 s;
    s32 r;
    switch (*(s32 *)(p + 0x1c)) {
    case 0:
        sub_020d2ee8(8, 0, 0);
        func_ov06_02290058(0, 7, 0, 0);
        func_ov14_022A560C(7, 0);
        func_ov14_022A56EC(1);
        sub_020cc960(1, 0, 4);
        sub_020cc960(0, 0, 4);
        *(s32 *)(p + 0x1c) = 0xa;
        break;
    case 0xa:
        if (sub_020ccba0(0) == 1) {
            return;
        }
        if (sub_020ccba0(1) == 1) {
            return;
        }
        func_ov14_022A56EC(2);
        s = func_ov14_022A57A4();
        func_ov06_02290138(s);
        *(s32 *)(p + 0x20) = s;
        *(s32 *)(p + 0x1c) = 0x14;
        break;
    case 0x14:
        s = func_ov14_022A57A4();
        if (sub_020cccd4(7) == 0) {
            if (*(s32 *)(p + 0x20) != s) {
                func_ov06_02290138(s);
            }
            *(s32 *)(p + 0x20) = s;
        }
        r = func_ov14_022A56DC();
        if (r == 0) {
            return;
        }
        if (r == 1) {
            g_ov14_022A73C4 = 1;
        } else if (r == 2) {
            g_ov14_022A73C4 = 0;
        }
        func_ov14_022A56EC(1);
        sub_020cca80(1, 0, 4);
        sub_020cca80(0, 0, 4);
        *(s32 *)(p + 0x1c) = 0x1e;
        break;
    case 0x1e:
        if (sub_020ccba0(0) == 1) {
            return;
        }
        if (sub_020ccba0(1) == 1) {
            return;
        }
        func_ov06_022900EC();
        func_ov14_022A56A0();
        sub_020d2f58();
        *(s32 *)(p + 0x1c) = 0x28;
        break;
    case 0x28:
        if (func_ov06_0229010C() == 0) {
            return;
        }
        if (func_ov14_022A56C0() == 0) {
            return;
        }
        if (sub_020d2f78() == 0) {
            return;
        }
        sub_020823d8(sub_0208245c());
        break;
    }
}
