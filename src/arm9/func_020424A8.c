#include "types.h"
#include "arm9_ca.h"

extern u8 g_arm9_0214AFF8[];
extern u8 data_0214B208[];
extern s32 sub_0203e6cc(s32, s32);
extern void func_arm9_0203E960(s32, s32);

void func_arm9_020424A8(u8 *p)
{
    s32 r = sub_0203e6cc(*(s32 *)(g_arm9_0214AFF8 + 0x1c) + func_arm9_02049880(), 0);
    u8 *t;
    s16 i = 0;
    u8 *q = data_0214B208 + r * 0x88;
    while (1) {
        t = p + i;
        if (t[5] == 0xff) {
            break;
        }
        i++;
    }
    t[5] = r;
    q[4] = *(u16 *)(p + 2);
    if (*(u16 *)(p + 2) < r) {
        func_arm9_0203E960(r, 1);
    }
}

