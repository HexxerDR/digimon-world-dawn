#include "types.h"
#include "arm9_aa.h"

extern s32 func_arm9_0202EAFC(s32 a);
extern u8 *sub_020623f4(s32);
extern s32 sub_02032EAC(s32 a);
extern u8 *func_arm9_02032AE4(void);
extern s32 sub_02030698(s32);
extern void sub_0206143c(u16, s32, s32, u16, s32);
extern void func_arm9_02061B58(s32 a, s32 b);
extern u8 *func_arm9_02062370(s32);
extern void sub_02062b9c(u8 *, s32);

void func_arm9_02040054(void)
{
    u8 *o;
    s32 v;

    if (func_arm9_0202EAFC(0xc1d) != 0) {
        return;
    }
    o = sub_020623f4(0x10);
    v = *(s16 *)(o + 0x7a);
    if (sub_02032EAC(0) == 0) {
        return;
    }
    sub_0206143c(sub_02030698(*(s32 *)(func_arm9_02032AE4() + 4)), *(s16 *)(o + 2), *(s16 *)(o + 6) - 1, 1, 1);
    func_arm9_02061B58(1, 0x120);
    sub_02062b9c(func_arm9_02062370(1), v);
    if (sub_02032EAC(1) == 0) {
        return;
    }
    sub_0206143c(sub_02030698(*(s32 *)(func_arm9_02032AE4() + 4)), *(s16 *)(o + 2), *(s16 *)(o + 6) - 1, 2, 2);
    func_arm9_02061B58(2, 0x130);
    sub_02062b9c(func_arm9_02062370(2), v);
    if (sub_02032EAC(2) == 0) {
        return;
    }
    sub_0206143c(sub_02030698(*(s32 *)(func_arm9_02032AE4() + 4)), *(s16 *)(o + 2), *(s16 *)(o + 6) - 1, 3, 3);
    func_arm9_02061B58(3, 0x2140);
    sub_02062b9c(func_arm9_02062370(3), v);
}
