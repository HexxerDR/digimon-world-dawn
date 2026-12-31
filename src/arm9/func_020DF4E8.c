#include "types.h"
#include "arm9_ha.h"

extern void sub_020de5a4(void);
void sub_020df81c(s32);
extern u8 *g_arm9_021FA888;

void func_arm9_020DF4E8(s32 param_1)
{
    sub_020de5a4();
    if (*(s32 *)(g_arm9_021FA888 + 0x620) != 0) {
        return;
    }
    sub_020df81c(param_1);
}
