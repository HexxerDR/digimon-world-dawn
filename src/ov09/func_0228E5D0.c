#include "types.h"
#include "ov09_k.h"

void sub_0204d7f8(u16, s32);
s32 sub_0204d82c(s16);
void sub_0204ca6c(s32, s32, s32, s32);
void sub_0204c214(void);

void func_ov09_0228E5D0(s32 flag, u8 *arr, u16 row)
{
    u16 x;
    u16 i;
    x = (row << 4) + 0x900;
    sub_0204d7f8(x, 0x10);
    if (flag == 0) {
        for (i = 0; i < 5; i++) {
            if (arr[i] != 0) {
                sub_0204ca6c(0x31f, 1, 0x20, sub_0204d82c((x + 6 + i * 2)));
                sub_0204ca6c(0x31f + 0xe40, 1, 0x20, sub_0204d82c((x + 7 + i * 2)));
            } else {
                sub_0204ca6c(0x1ce7, 1, 0x20, sub_0204d82c((x + 6 + i * 2)));
                sub_0204ca6c(0x4e73, 1, 0x20, sub_0204d82c((x + 7 + i * 2)));
            }
        }
    } else {
        for (i = 0; i < 5; i++) {
            if (arr[i] != 0) {
                sub_0204ca6c(0x7f46, 1, 0x20, sub_0204d82c((x + 6 + i * 2)));
                sub_0204ca6c(0x7d00, 1, 0x20, sub_0204d82c((x + 7 + i * 2)));
            } else {
                sub_0204ca6c(0x1ce7, 1, 0x20, sub_0204d82c((x + 6 + i * 2)));
                sub_0204ca6c(0x4e73, 1, 0x20, sub_0204d82c((x + 7 + i * 2)));
            }
        }
    }
    sub_0204c214();
}
