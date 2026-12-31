#include "types.h"
#include "arm9_d.h"

extern u8 *sub_020623a8(s32);
extern s32 sub_02032eac(s16);
extern u8 *func_arm9_02032AE4(void);
extern s32 sub_02030698(s32);
extern void sub_02060f88(u16, s32, s32, u16, s32);
extern void func_arm9_02061AA8(s32, s32);
extern u8 *func_arm9_02062338(u32);
extern void sub_02062b9c(u8 *, s32);

void func_arm9_0203FF34(void)
{
    u8 *e = sub_020623a8(0x10);
    s32 v = *(s16 *)(e + 0x7a);

    if (sub_02032eac(0) == 0) {
        return;
    }
    sub_02060f88(sub_02030698(*(s32 *)(func_arm9_02032AE4() + 4)), *(s16 *)(e + 2), *(s16 *)(e + 6) - 1, 1, 1);
    func_arm9_02061AA8(1, 0x120);
    sub_02062b9c(func_arm9_02062338(1), v);
    if (sub_02032eac(1) == 0) {
        return;
    }
    sub_02060f88(sub_02030698(*(s32 *)(func_arm9_02032AE4() + 4)), *(s16 *)(e + 2), *(s16 *)(e + 6) - 1, 2, 2);
    func_arm9_02061AA8(2, 0x130);
    sub_02062b9c(func_arm9_02062338(2), v);
    if (sub_02032eac(2) == 0) {
        return;
    }
    sub_02060f88(sub_02030698(*(s32 *)(func_arm9_02032AE4() + 4)), *(s16 *)(e + 2), *(s16 *)(e + 6) - 1, 3, 3);
    func_arm9_02061AA8(3, 0x2140);
    sub_02062b9c(func_arm9_02062338(3), v);
}
