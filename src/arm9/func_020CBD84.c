#include "types.h"
#include "arm9_ha.h"

extern u8 g_arm9_021F7C24[];
extern u16 g_arm9_021F7C40[];
void sub_0201A154(u8 *, s32, s32);

void func_arm9_020CBD84(u16 v)
{
    *(u16 *)(g_arm9_021F7C24 + 4) = 0;
    *(u16 *)(g_arm9_021F7C24 + 6) = v;
    sub_0201A154((u8 *)g_arm9_021F7C40, 0, 0x20);
}
