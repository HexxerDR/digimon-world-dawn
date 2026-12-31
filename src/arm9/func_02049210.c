#include "types.h"
#include "arm9_ca.h"

extern void sub_02046680(void);
extern u8 *func_arm9_0203E4F4(void);
extern u16 *sub_020ce7ec(u16);
extern void func_02200754(void);
extern void sub_020603a0(void);
extern void func_021FEDC8(void);
extern void func_02200808(u16, s32, s32);
extern void sub_0204cba0(u16, u16, u8 *);
extern void sub_0204c19c(void);
extern u16 g_arm9_02207978[];
extern u8 g_arm9_0218A4A0[];
extern u8 g_arm9_0218A4FC[];

void func_arm9_02049210(s32 a)
{
    u16 id;
    u16 *p;

    sub_02046680();
    if (*(s32 *)(func_arm9_0203E4F4() + 0x2c) != 0) {
        return;
    }
    id = func_arm9_02049800(a);
    p = sub_020ce7ec(id);
    func_02200754();
    sub_020603a0();
    func_021FEDC8();
    func_02200808(id, 0, 0);
    *(u16 *)(g_arm9_0218A4A0 + 0x5c) = g_arm9_02207978[p[2] - 1];
    sub_0204cba0(0x4000, 1, g_arm9_0218A4FC);
    sub_0204c19c();
}
