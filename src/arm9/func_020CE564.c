#include "types.h"
#include "arm9_cb.h"

extern u8 g_arm9_021393DC[];
extern u8 g_arm9_02135A50[];
extern s32 sub_020cdf4c(s32, u8 *);
extern s32 sub_020ce040(s32, u8 *, u8 *, u8 *);

s32 func_arm9_020CE564(void)
{
    u8 a[20];
    u8 b[20];
    s32 h;
    s32 x;
    h = sub_020cd158();
    if (h == 0) {
        return 1;
    }
    x = sub_020cdf4c(h, g_arm9_021393DC);
    return sub_020ce040(h, g_arm9_02135A50, a, b) <= x;
}
