#include "types.h"
#include "ov02_a.h"

/* 0x0222ADD0: set sub-screen blend params and queue the vblank callback */
void func_ov02_0222ADD0(s32 a, s32 b, s32 c, s32 d) {
    g_Battle->blend1[0] = a;
    g_Battle->blend1[1] = b;
    g_Battle->blend1[2] = c;
    g_Battle->blend1[3] = d;
    func_02049B28(func_ov02_02228E84);
}
