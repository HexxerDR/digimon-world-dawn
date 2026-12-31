#include "types.h"

extern u8 *func_arm9_02082478(s32);
extern u8 *sub_02082320(char *, s32);
extern void sub_0203d3dc(void);
extern void sub_0203e950(u8);
extern void func_arm9_0203EC50(void *);
extern void func_arm9_02042F18(void);
extern u8 g_arm9_0214AFF8[];
extern s32 g_arm9_021699FC;

void func_arm9_02042E40(u8 *p)
{
    u8 *q;
    if ((*(u16 *)(g_arm9_0214AFF8 + 0xc) & 2) == 0) {
        return;
    }
    *(s32 *)(func_arm9_02082478(g_arm9_021699FC) + 0x1c) = 0x2710;
    q = sub_02082320((char *)func_arm9_02042F18, 0x105);
    *(u16 *)(q + 0x24) = *(u16 *)(p + 2);
    sub_0203d3dc();
    sub_0203e950(*(u16 *)(p + 2));
    func_arm9_0203EC50(p);
}
