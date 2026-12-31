#include "types.h"
#include "arm9_ca.h"

extern s32 sub_02030794(void);
extern u16 sub_0207a944(u16, s16, s32, u16, u16);
extern void sub_0207a6a4(s32, s16, s16, u16, s32, s32);
extern void sub_0207c034(s32 a, s16 b, s32 c);
extern s16 g_arm9_02100F08[];

u16 func_arm9_02033524(s32 a, s16 b, s16 c, u16 d, u16 e)
{
    u16 k;
    s32 i;
    i = sub_02030794();
    k = e;
    if (k == 0xffff) {
        k = 0;
        k = sub_0207a944(0x93, b, c, d, k);
    } else {
        sub_0207a6a4(0x93, b, c, d, 0, k);
    }
    sub_0207c034(k, g_arm9_02100F08[i], -1);
    return k;
}

