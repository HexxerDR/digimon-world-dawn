#include "types.h"
#include "arm9_d.h"

extern u8 *sub_0208245c(void);
extern void sub_02058820(s32);
extern void sub_02056c7c(void);
extern void sub_0203e8ec(s32, s16);
extern s32 sub_02058868(void);
extern u8 *func_arm9_0203E4F4(void);
extern void func_arm9_0203E908(s32 a);
extern s32 sub_020cd158(void);
extern void sub_020cd26c(s32, u8 *);
extern void func_arm9_020823D8(u8 *);
extern u8 g_arm9_0216CF5C[];

void func_arm9_0205871C(void)
{
    u8 *o = sub_0208245c();
    s32 w = *(s32 *)(o + 0x20);

    if (w > 0) {
        *(s32 *)(o + 0x20) = w - 1;
        return;
    }
    switch (*(s32 *)(o + 0x1c)) {
    case 0:
        sub_02058820(0);
        *(s32 *)(o + 0x20) = 0x20;
        *(s32 *)(o + 0x1c) = *(s32 *)(o + 0x1c) + 1;
        return;
    case 1:
        *(s32 *)(o + 0x1c) = *(s32 *)(o + 0x1c) + 1;
        return;
    case 2:
        sub_02056c7c();
        *(s32 *)(o + 0x1c) = *(s32 *)(o + 0x1c) + 1;
        return;
    case 3:
        if (g_arm9_0216CF5C[2] != 0) {
            *(s32 *)(o + 0x1c) = *(s32 *)(o + 0x1c) + 1;
        }
        return;
    case 4:
        if (g_arm9_0216CF5C[3] == 0) {
            sub_0203e8ec(-0x7fee, 1);
            if (sub_02058868() == 3) {
                u8 *q = func_arm9_0203E4F4();
                func_arm9_0203E908(-0x7fdf);
                sub_020cd26c(sub_020cd158(), q + 0x3a);
            }
        }
        g_arm9_0216CF5C[3] = 2;
        func_arm9_020823D8(o);
        return;
    }
}
