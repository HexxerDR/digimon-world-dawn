#include "types.h"
#include "ov00_t.h"

extern s32 D_0218A504[];
extern struct { u8 pad[2]; u16 x; u8 pad2[6]; u16 y; } D_022172D4;
extern u8 D_0218A8EC[];
extern void sub_0207d83c(s32);
extern void sub_0201a154(void *, s32, s32);

void func_ov00_022006A8(void)
{
    sub_0207d83c(1);
    __clear(D_0218A504, 100);
    *(u16 *)&D_0218A504[20] = 0xFFFF;
    D_0218A504[24] = -1;
    D_022172D4.y = 0;
    D_022172D4.x = 0;
    sub_0201a154(D_0218A8EC, -1, 0x20);
}
