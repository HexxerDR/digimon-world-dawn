#include "types.h"
#include "ov00_t.h"

extern s32 D_0218A4A0[];
extern struct { u8 pad[4]; u16 x; u16 pad2; u16 y; } D_022172D4;
extern u8 D_0218A8AC[];
extern void sub_0207d83c(s32);
extern void sub_0201a154(void *, s32, s32);

void func_ov00_0220062C(void)
{
    sub_0207d83c(0);
    __clear(D_0218A4A0, 100);
    *(u16 *)&D_0218A4A0[20] = 0xFFFF;
    D_0218A4A0[24] = -1;
    D_022172D4.y = 0;
    D_022172D4.x = 0;
    sub_0201a154(D_0218A8AC, -1, 0x20);
}
