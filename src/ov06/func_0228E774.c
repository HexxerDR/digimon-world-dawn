#include "types.h"
#include "ov06_s.h"

extern s16 g_022983a0[4][4];
extern u8 g_0210d5d0[];
extern s32 sub_0203d714(void *, s32);
extern void sub_0207ef4c(s16, s16, s32, s32, u16);

void func_ov06_0228E774(s32 n)
{
    s32 i = 0;
    s32 x = 100;
    s32 y = 12;
    for (; i < 4; i++) {
        if (g_022983a0[n][i] >= 0) {
            s32 h = sub_0203d714(g_0210d5d0, g_022983a0[n][i]);
            if (h != 0) {
                sub_0207ef4c(n * 9 + 2, y, h, 2, x);
            }
        }
        x += 40;
        y += 2;
    }
}
