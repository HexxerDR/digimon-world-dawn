#include "types.h"
#include "arm9_ca.h"

void func_arm9_02033D74(void)
{
    s32 i;
    s32 n;
    n = 0;
    i = 0;
    do {
        s32 *p = sub_02032B4C(i);
        i++;
        if (p[0] != 0) {
            n++;
        }
    } while (i < 0x28);
    if (data_021397E0[0x38] < n) {
        data_021397E0[0x38] = n;
    }
}
