#include "types.h"
#include "arm9_ca.h"

extern char g_arm9_020347BC[];
extern s32 g_arm9_0213D900[];

void func_arm9_02034774(u16 a, s32 b)
{
    u8 *p = sub_02082320(g_arm9_020347BC, 0x114);
    g_arm9_0213D900[1] = sub_020824b8(p);
    *(u16 *)(p + 0x1c) = 0;
    *(u16 *)(p + 0x1e) = 0;
    *(u16 *)(p + 0x20) = a;
    *(s32 *)(p + 0x24) = b;
}
