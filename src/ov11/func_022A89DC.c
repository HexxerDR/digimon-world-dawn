#include "types.h"
#include "ov11_y.h"

extern s32 g_022A8A94;
extern s16 g_022A9118[];

s32 sub_0202a7c4(s32, s32, s32);
void sub_0202b93c(s16, s16, s16, s16, s32, s32);
u8 *sub_02082478(s32);

void func_ov11_022A89DC(u8 *obj)
{
    s32 i;
    s32 j;
    u8 *p;

    *(s32 *)(obj + 0x44) = sub_0202a7c4(0x32, 1, (s32)&g_022A8A94);
    i = 0;
    j = 0;
    do {
        sub_0202b93c(g_022A9118[j], g_022A9118[j + 1], g_022A9118[j + 2], g_022A9118[j + 3], 0,
                     *(s32 *)(obj + 0x44));
        i++;
        j += 4;
    } while (i < 2);
    p = sub_02082478(*(s32 *)(obj + 0x44));
    *(u16 *)(p + 0x50) = 1;
    *(u16 *)(p + 0x5e) = 0;
}
