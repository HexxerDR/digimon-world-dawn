#include "types.h"
extern void sub_02004934(u8 *, u8 *, u32);
extern void sub_0207df58(u8 *, u8 *, u8 *);
extern void sub_0207dcd0(u8 *, u8 *);
extern u16 g_arm9_02134BE4;
extern u8 g_arm9_0212D51C[];
extern u8 g_arm9_0212D528[];
extern u8 g_arm9_0213D5AC[];
u8 *func_arm9_020CE81C(u32 v)
{
    u8 b[0x14];
    u8 a[0x40];
    if (v != g_arm9_02134BE4) {
        sub_02004934(b, g_arm9_0212D51C, v);
        sub_0207df58(a, g_arm9_0212D528, b);
        sub_0207dcd0(a, g_arm9_0213D5AC);
        g_arm9_02134BE4 = v;
    }
    return g_arm9_0213D5AC;
}
