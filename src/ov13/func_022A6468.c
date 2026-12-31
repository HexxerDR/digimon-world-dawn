#include "types.h"
#include "ov13_m.h"

s32 sub_0204d82c(s16);
void sub_0204ca6c(s32, s32, s32, s32);
void sub_0204c214(void);

void func_ov13_022A6468(s32 param_1, u8 *param_2, s16 param_3, s32 param_4)
{
    u16 base = (u16)(param_3 * 0x10 + 0x900);
    u32 i;
    s32 v;
    if (param_1 == 0) {
        i = 0;
        do {
            if (param_2[i] != 0) {
                sub_0204ca6c(0x31F, 1, 0x20, sub_0204d82c((s16)(base + 6 + i * 2)));
                sub_0204ca6c(0x31F + 0xE40, 1, 0x20, sub_0204d82c((s16)(base + 7 + i * 2)));
            } else {
                sub_0204ca6c(0x1CE7, 1, 0x20, sub_0204d82c((s16)(base + 6 + i * 2)));
                sub_0204ca6c(0x4E73, 1, 0x20, sub_0204d82c((s16)(base + 7 + i * 2)));
            }
            i = (i + 1) & 0xffff;
        } while (i < 5);
    } else {
        i = 0;
        do {
            if (param_2[i] != 0) {
                sub_0204ca6c(0x7F46, 1, 0x20, sub_0204d82c((s16)(base + 6 + i * 2)));
                sub_0204ca6c(0x7D00, 1, 0x20, sub_0204d82c((s16)(base + 7 + i * 2)));
            } else {
                sub_0204ca6c(0x1CE7, 1, 0x20, sub_0204d82c((s16)(base + 6 + i * 2)));
                sub_0204ca6c(0x4E73, 1, 0x20, sub_0204d82c((s16)(base + 7 + i * 2)));
            }
            i = (i + 1) & 0xffff;
        } while (i < 5);
    }
    sub_0204c214();
}
