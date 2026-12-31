#include "types.h"

/* no template: two global callbacks; first result gates the rest, second block only when dst != NULL */
extern s32 (*g_arm9_021F50B8)(s32, s32, s32);
extern s32 (*g_arm9_021F50B4)(s32, u8 *, s32);

void func_020075BC(u8 *a, void *b, s32 c);

s32 func_arm9_0209BA28(s32 a0, u8 *dst, s32 p2, s32 p3, s32 p5)
{
    s32 r;

    r = g_arm9_021F50B8(a0, p3, p5);
    if (r == 0) {
        return 0;
    }
    if (dst != NULL) {
        func_020075BC(dst, (void *)r, p3);
        g_arm9_021F50B4(a0, dst, p2);
    }
    return r;
}
