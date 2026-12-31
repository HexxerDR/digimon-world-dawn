#include "types.h"

extern s32 func_arm9_0203DF40(u16 *, s32, s32);

void func_arm9_0203C890(u16 *a, s32 b, s32 c)
{
    s32 i = 0;
    s16 k = 0;

    do {
        k = k + func_arm9_0203DF40(a + i, b, 0);
        if (c < k) {
            while (a[i] < 0xfffd && a[i] != 0) i++;
            if (a[i] == 0) {
                a[i] = 0xfffd;
                i++;
                k = 0;
            }
        } else {
            if (a[i] == 0) i++;
            while (a[i] < 0xfffd && a[i] != 0) i++;
        }
        if (a[i] == 0xfffd) {
            i++;
            k = 0;
        }
    } while (a[i] != 0xffff && a[i] != 0xfffe);
}
