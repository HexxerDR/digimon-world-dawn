#include "types.h"
#include "arm9_j.h"

extern u8 g_arm9_0218A4A0[];

void func_arm9_02061C08(s32 a, s32 b);
void sub_02200724(void);

void func_arm9_02066BA4(s32 a)
{
    u8 *b;
    func_arm9_02061C08(a, 2);
    b = g_arm9_0218A4A0;
    *(s32 *)(b + 0x3c) = 0;
    *(s32 *)(b + 0x40) = 0;
    *(s32 *)(b + 0x44) = 0;
    *(s32 *)(b + 0x48) = 0;
    *(u16 *)(b + 0x4c) = 0;
    *(u16 *)(b + 0x4e) = 0;
    sub_02200724();
}
