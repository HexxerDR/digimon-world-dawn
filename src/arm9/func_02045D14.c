#include "types.h"

extern void func_022049A0(void);
extern s32 func_arm9_0203E908(s32);
extern void sub_0203e8ec(s32, s16);
extern void func_arm9_0202EA00(s32);
extern void sub_02066cc4(u16);
extern s32 func_arm9_0202EAFC(s16);
extern void func_arm9_0203EC50(void *);
extern void sub_02066d60(u16);
extern void sub_0203D43C(void);
extern void sub_0203db5c(void);

void func_arm9_02045D14(u8 *p)
{
    func_022049A0();
    if (func_arm9_0203E908(-0x7fee) == 0x13) {
        sub_0203e8ec(-0x7fee, 2);
    }
    func_arm9_0202EA00(0xc2c);
    func_arm9_0202EA00(0xc2d);
    func_arm9_0202EA00(0xc21);
    sub_02066cc4(1);
    sub_02066cc4(2);
    sub_02066cc4(3);
    func_arm9_0202EA00(0xc27);
    if (func_arm9_0202EAFC(0xc2a) != 0) {
        *(s32 *)(p + 0x18) = *(s32 *)(p + 0x18) - 2;
        func_arm9_0203EC50(p);
        return;
    }
    sub_02066d60(0);
    sub_02066cc4(1);
    sub_02066cc4(2);
    sub_02066cc4(3);
    sub_0203D43C();
    sub_0203db5c();
}
