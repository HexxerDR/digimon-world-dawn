#include "types.h"
#include "ov11_y.h"

extern s32 g_022A80E0;
extern s16 g_022A9128[];

s32 sub_0202a7c4(s32, s32, s32);
void sub_0202b93c(s16, s16, s16, s16, s32, s32);
u8 *sub_02082478(s32);
s32 sub_0207a944(u16, s16, s32, u16, u16);

void func_ov11_022A7FD8(u8 *obj)
{
    s32 i;
    s32 j;
    u8 *p;

    *(s32 *)(obj + 0x50) = sub_0202a7c4(0x32, 0, (s32)&g_022A80E0);
    i = 0;
    j = 0;
    do {
        sub_0202b93c(g_022A9128[j], g_022A9128[j + 1], g_022A9128[j + 2], g_022A9128[j + 3], 0,
                     *(s32 *)(obj + 0x50));
        i++;
        j += 4;
    } while (i < 2);
    p = sub_02082478(*(s32 *)(obj + 0x50));
    *(u16 *)(p + 0x50) = 0x20;
    *(u16 *)(p + 0x52) = 0x20;
    *(s32 *)(obj + 0x64) = sub_0207a944(0x161, 0xa8, 0, 4, 0);
    *(s32 *)(obj + 0x68) = sub_0207a944(0x162, 0xa8, 0x90, 4, 0);
}
