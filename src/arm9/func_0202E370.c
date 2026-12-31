#include "types.h"
#include "arm9_ca.h"

extern s16 *sub_0204a05c(u32);
extern void func_arm9_0202E424(void);

void func_arm9_0202E370(s16 a, s16 b, s32 c, s32 d)
{
    s16 *p = sub_0204a05c(8);
    if (c < 0)
        c = 0;
    if (c > 100)
        c = 100;
    if (d < 0)
        d = 0;
    if (d > 100)
        d = 100;
    p[0] = a;
    p[1] = b;
    p[2] = (c << 4) / 100;
    p[3] = (d << 4) / 100;
    func_arm9_02049B38((s32)func_arm9_0202E424, (s32)p);
}


