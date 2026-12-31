#include "types.h"
#include "arm9_j.h"

extern u8 g_arm9_0218A504[];

void func_arm9_02061C38(s32 a, s32 b);
void sub_0220073c(void);

void func_arm9_02066BDC(s32 a)
{
    u8 *b;
    func_arm9_02061C38(a, 2);
    b = g_arm9_0218A504;
    *(s32 *)(b + 0x3c) = 0;
    *(s32 *)(b + 0x40) = 0;
    *(s32 *)(b + 0x44) = 0;
    *(s32 *)(b + 0x48) = 0;
    *(u16 *)(b + 0x4c) = 0;
    *(u16 *)(b + 0x4e) = 0;
    sub_0220073c();
}
