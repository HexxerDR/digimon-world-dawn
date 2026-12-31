#include "types.h"
#include "arm9_ha.h"

void sub_020dc3c8(void);
extern s32 g_arm9_021FA820[];

void func_arm9_020DC424(void)
{
    g_arm9_021FA820[1] = (s32)sub_020dbda0(0x1c, 0x20);
    sub_020dc3c8();
}
