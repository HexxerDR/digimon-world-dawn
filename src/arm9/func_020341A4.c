#include "types.h"
#include "arm9_ca.h"

extern u8 g_arm9_02135A00[];
extern void func_arm9_020342E4(u8 *, u8 *);

void func_arm9_020341A4(u8 *p)
{
    *(s16 *)(p + 0x00) = -1;
    p[2] = 0xff;
    *(s16 *)(p + 0x08) = -1;
    p[0xa] = 0xff;
    *(s16 *)(p + 0x10) = -1;
    p[0x12] = 0xff;
    *(s16 *)(p + 0x18) = -1;
    p[0x1a] = 0xff;
    *(s16 *)(p + 0x20) = -1;
    p[0x22] = 0xff;
    *(s16 *)(p + 0x28) = -1;
    p[0x2a] = 0xff;
    func_arm9_020342E4(p + 0x30, g_arm9_02135A00);
}
