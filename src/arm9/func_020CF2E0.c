#include "types.h"
#include "arm9_ha.h"

extern char g_arm9_020CFFC8[];
extern s32 g_arm9_021F7F80;
void sub_020cff64(u8 *);
u8 *sub_02082320(char *, s32);
s32 sub_020824b8(u8 *);

void func_arm9_020CF2E0(void)
{
    u8 *p = sub_02082320(g_arm9_020CFFC8, 0x400);
    s32 v = sub_020824b8(p);
    g_arm9_021F7F80 = v;
    sub_020cff64(p);
}
