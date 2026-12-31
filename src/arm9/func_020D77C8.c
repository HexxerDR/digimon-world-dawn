#include "types.h"
#include "arm9_ha.h"

extern s32 g_arm9_021F8184;
void sub_020823e8(s32);

void func_arm9_020D77C8(void)
{
    s32 v = g_arm9_021F8184;

    if (v != 0) {
        sub_020823e8(v);
    }
}
