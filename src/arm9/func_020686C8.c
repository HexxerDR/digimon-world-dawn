#include "types.h"
#include "arm9_cb.h"

extern s8 g_arm9_cb_0217EA10[];
extern s32 *sub_0205adf0(s32);
extern void sub_02068770(void);
extern void sub_0204e89c(s32 *, s32, s32, s32);

void func_arm9_020686C8(s32 a, s32 b)
{
    s32 *p = sub_0205adf0(0x62);
    if (g_arm9_cb_0217EA10[0] != -1) {
        sub_02068770();
    }
    g_arm9_cb_0217EA10[0] = a;
    sub_0204e89c(p, a, -1, b);
}
