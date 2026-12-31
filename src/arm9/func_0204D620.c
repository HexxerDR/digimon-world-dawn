#include "types.h"
#include "arm9_ca.h"

extern u8 g_arm9_0214C480[];
extern void sub_0204d670(s16, s16, s32, s32, s16, s16, s16, u16 *, u8 *);

void func_arm9_0204D620(s32 a, s32 b, s32 c, s32 d, s16 e, s16 f, s16 g)
{
    sub_0204d670(a, b, c, d, e, f, g, g_arm9_02153DE0, g_arm9_0214C480);
}
