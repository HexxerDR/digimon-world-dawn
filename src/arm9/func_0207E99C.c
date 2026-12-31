#include "types.h"
#include "arm9_j.h"

u8 *func_arm9_0207EB8C(void);

void func_arm9_0207E99C(s32 unused, s16 b)
{
    u8 *p;
    s16 q;
    p = func_arm9_0207EB8C();
    if (p == 0) {
        return;
    }
    q = (s16)(b * *(s16 *)(p + 0x36));
    *(u16 *)(p + 0x32) = (u16)(q % 0x100);
    *(s16 *)(p + 0x3a) = b;
}
