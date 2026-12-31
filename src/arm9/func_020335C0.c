#include "types.h"
#include "arm9_ca.h"

extern s32 sub_02030794(void);
extern u16 sub_0207aaa8(u16, s16, s16, u16, u16);
extern void sub_0207a7f0(u16, s16, s16, u16, u16, s32);
extern void sub_0207c078(s32 a, s32 b, s32 c);
extern s16 g_arm9_02100F08[];

u16 func_arm9_020335C0(s32 a, s16 b, s16 c, u16 d, u16 e)
{
    u16 k;
    s32 i;
    i = sub_02030794();
    k = e;
    if (k == 0xffff) {
        k = 0;
        k = sub_0207aaa8(0x93, b, c, d, k);
    } else {
        sub_0207a7f0(0x93, b, c, d, 0, k);
    }
    sub_0207c078(k, g_arm9_02100F08[i], -1);
    return k;
}
