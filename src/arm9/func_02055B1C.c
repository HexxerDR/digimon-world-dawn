#include "types.h"

extern u8 *func_arm9_02032AE4(void);
extern void sub_020558e8(u8 *, s16 *);

void func_arm9_02055B1C(s32 unused, s16 *out)
{
    s16 g[6];
    u8 *o = func_arm9_02032AE4();

    sub_020558e8(o, g);
    out[0] += g[0] - *(s32 *)(o + 0x40);
    out[1] += g[1] - *(s16 *)(o + 0x46);
    out[2] += g[2] - *(s16 *)(o + 0x48);
    out[3] += g[3] - *(s16 *)(o + 0x4a);
    out[4] += g[4] - *(s16 *)(o + 0x4c);
    out[5] += g[5] - *(s16 *)(o + 0x4e);
}
