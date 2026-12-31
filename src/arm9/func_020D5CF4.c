#include "types.h"
#include "arm9_d.h"

extern void sub_020d9a40(void);
extern void sub_02049A70(void);
extern void sub_02049acc(void);
extern u8 *sub_02082320(void *p, s32 n);
extern void sub_020d5aa4(s32);
extern void func_arm9_0204BECC(s32);
extern void sub_020d9ad8(s32);
extern void sub_020d9b48(void);
extern void sub_020d9c34(void);
extern void func_arm9_0202EA98(s32 a);
extern void func_arm9_0202EA00(s32 a);
extern void sub_0203e534(void);
extern u8 g_arm9_020D5BB8[];
extern u8 g_arm9_020D5BC8[];

void func_arm9_020D5CF4(u8 *self)
{
    u8 *o;
    *(s32 *)(self + 0x1c) = 0;
    sub_020d9a40();
    sub_02049A70();
    sub_02049acc();
    o = sub_02082320(g_arm9_020D5BB8, 0x12f);
    *(u8 **)(self + 0x20) = o;
    *(u8 **)(o + 0x10) = g_arm9_020D5BC8;
    if (*(s32 *)(self + 0x28) == 0) {
        sub_020d5aa4(0);
    } else {
        sub_020d5aa4(1);
    }
    func_arm9_0204BECC(0x1c);
    sub_020d9ad8(0);
    if (*(s32 *)(self + 0x24) == 4) {
        sub_020d9b48();
    }
    if (*(s32 *)(self + 0x24) == 1) {
        sub_020d9c34();
    }
    if (*(s32 *)(self + 0x28) == 0) {
        func_arm9_0202EA98(0xc48);
        func_arm9_0202EA98(0xc49);
    } else if (*(s32 *)(self + 0x28) == 1) {
        func_arm9_0202EA98(0xc48);
        func_arm9_0202EA00(0xc49);
    } else if (*(s32 *)(self + 0x28) == 2) {
        func_arm9_0202EA00(0xc48);
        func_arm9_0202EA00(0xc49);
    }
    if (*(s32 *)(self + 0x24) != 0) return;
    sub_0203e534();
}
