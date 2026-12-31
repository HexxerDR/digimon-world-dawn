#include "types.h"

/* no template: store the buffer pointer in a global, clear 0x260 bytes, then fill eight words of it */
extern s32 *g_arm9_021F5264;

void func_02007528(void *p, u8 v, s32 n);

void func_arm9_0209E75C(s32 *p, s32 a, s32 b, s32 c, s32 d, s32 e, s32 f, s32 g)
{
    g_arm9_021F5264 = p;
    func_02007528(p, 0, 0x260);
    g_arm9_021F5264[0] = b;
    g_arm9_021F5264[1] = 0;
    g_arm9_021F5264[2] = c;
    g_arm9_021F5264[3] = d;
    g_arm9_021F5264[4] = e;
    g_arm9_021F5264[5] = f;
    g_arm9_021F5264[6] = g;
    g_arm9_021F5264[7] = a;
}
